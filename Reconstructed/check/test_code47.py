#!/usr/bin/env python3
"""Round-trip test of CODE 47 against MacAPL's own loader, on an emulated 68000.

MacAPL's CODE segments are loaded at $10000 x n and its A5 world (with the jump
table in loaded form, from the Ghidra project) at $7FED44, A5 = $800000, so the
real jump table reaches CODE 47 at $2F0000. A small workspace is built in an
emulated heap, saved by calling JT334/JT333 exactly as MacAPL does
(jsr $A92(A5) / jsr $A8A(A5)), and the file is read back with MacAPL's own
WS_ReadValueTree (CODE 44, $2C0158). The Toolbox and File Manager traps are
emulated in Python. The test compares the two object graphs.

usage: make test-key   (or python3 check/test_code47.py after make key; needs the unicorn module)
"""
import os, struct, sys
from unicorn import Uc, UC_ARCH_M68K, UC_MODE_BIG_ENDIAN, UC_HOOK_INTR, UC_HOOK_CODE, UC_HOOK_MEM_READ
from unicorn.m68k_const import *

HERE = os.path.dirname(os.path.abspath(__file__))
REC = os.path.dirname(HERE)
ROOT = os.path.dirname(REC)
RAW = os.path.join(ROOT, 'Extracted', 'MacAPL', 'raw', 'CODE')
A5WORLD = os.path.join(ROOT, 'Extracted', 'MacAPL', 'ghidra', 'A5World.bin')
A5, A5BASE = 0x800000, 0x7FED44
SENTINEL = 0x3FFF00
MP_BASE, BLOCK_BASE = 0x500000, 0x600000

D = [UC_M68K_REG_D0 + i for i in range(8)]
A = [UC_M68K_REG_A0 + i for i in range(8)]


def ext_from_int(i):
    """an integer as a SANE extended (10 bytes)"""
    if i == 0: return bytes(10)
    sign, m = (0x8000 if i < 0 else 0), abs(i)
    e = m.bit_length() - 1
    return struct.pack('>HQ', sign | (16383 + e), m << (63 - e))


def ext_to_float(b):
    se, m = struct.unpack('>HQ', b)
    if se & 0x7FFF == 0 and m == 0: return 0.0
    v = m * 2.0 ** ((se & 0x7FFF) - 16383 - 63)
    return -v if se & 0x8000 else v


class Mac:
    def __init__(self):
        mu = self.mu = Uc(UC_ARCH_M68K, UC_MODE_BIG_ENDIAN)
        mu.ctl_set_cpu_model(UC_CPU_M68K_M68000)
        mu.mem_map(0, 0x400000)
        mu.mem_map(0x400000, 0x500000)
        for n in range(1, 47):
            p = os.path.join(RAW, '%d.bin' % n)
            mu.mem_write(0x10000 * n, open(p, 'rb').read()[4:])
        mu.mem_write(0x2F0000, open(os.environ.get('CODE47_BIN', os.path.join(REC, 'build', 'code47.bin')), 'rb').read())
        mu.mem_write(A5BASE, open(A5WORLD, 'rb').read())
        mu.hook_add(UC_HOOK_INTR, self.trap)
        # Consulair's pbCall ($102B4) writes the trap word into its own code and
        # runs it; the emulator would run the stale word, so do the call here
        mu.hook_add(UC_HOOK_CODE, self.pbcall, begin=0x102B4, end=0x102B4)
        self.mp, self.block, self.sizes, self.caps = MP_BASE, BLOCK_BASE, {}, {}
        self.files, self.open, self.calls = {}, {}, []
        self.sfreply = None
        self.output = b''
        self.disposed, self.bad_dispose = set(), []
        self.strings = {}                                # MacAPL's own STR resources (Pascal strings)
        sdir = os.path.join(ROOT, 'Extracted', 'MacAPL', 'raw', 'STR_')
        for fn in os.listdir(sdir):
            self.strings[int(fn.split('_')[0])] = open(os.path.join(sdir, fn), 'rb').read()

    # memory helpers
    def r(self, a, n): return bytes(self.mu.mem_read(a, n))
    def w(self, a, b): self.mu.mem_write(a, b)
    def r16(self, a): return struct.unpack('>h', self.r(a, 2))[0]
    def r32(self, a): return struct.unpack('>I', self.r(a, 4))[0]
    def w16(self, a, v): self.w(a, struct.pack('>H', v & 0xFFFF))
    def w32(self, a, v): self.w(a, struct.pack('>I', v & 0xFFFFFFFF))
    def reg(self, r): return self.mu.reg_read(r)
    def setreg(self, r, v): self.mu.reg_write(r, v & 0xFFFFFFFF)
    def pstr(self, a): return self.r(a + 1, self.r(a, 1)[0])

    def new_handle(self, data):
        """A handle with room to grow in place (MacAPL grows locked handles)"""
        h, b = self.mp, self.block
        cap = (len(data) + 256 + 7) & ~7
        self.mp += 4
        self.block += cap
        self.w32(h, b); self.w(b, data); self.sizes[h] = len(data); self.caps[h] = cap
        return h

    def set_handle_size(self, h, n):
        if n > self.caps[h]:                             # move the block
            old = self.r(self.r32(h), self.sizes[h])
            b, cap = self.block, (n + 256 + 7) & ~7
            self.block += cap
            self.w(b, old); self.w32(h, b); self.caps[h] = cap
        self.sizes[h] = n

    def watch_reads(self, ranges):
        """record every read the emulated 68000 makes in [start, end) ranges, with its PC"""
        self.reads = []
        for lo, hi in ranges:
            self.mu.hook_add(UC_HOOK_MEM_READ, lambda uc, acc, a, n, v, ud: self.reads.append(
                (self.reg(UC_M68K_REG_PC), a)), begin=lo, end=hi - 1)

    def pbcall(self, uc, addr, size, ud):
        self.setreg(A[0], self.reg(D[0]))
        self.os(self.reg(D[2]) & 0xFF)
        ret = struct.unpack('>I', self.pop(4))[0]
        self.setreg(UC_M68K_REG_PC, ret)

    def pop(self, n):
        sp = self.reg(A[7]); v = self.r(sp, n); self.setreg(A[7], sp + n); return v

    # the traps CODE 47 and the loader use
    def trap(self, uc, intno, ud):
        pc = self.reg(UC_M68K_REG_PC)
        w = struct.unpack('>H', self.r(pc, 2))[0]
        if intno != 10 or w & 0xF000 != 0xA000:
            raise RuntimeError('exception %d at %06X' % (intno, pc))
        if w & 0x0800:
            self.toolbox(w & 0x3FF)
        else:
            self.os(w & 0xFF)
        self.setreg(UC_M68K_REG_PC, pc + 2)

    def os(self, n):
        a0 = self.reg(A[0])
        self.calls.append('OS$%02X' % n)
        if n == 0x25:                                    # GetHandleSize
            self.setreg(D[0], self.sizes[a0]); return
        if n == 0x24:                                    # SetHandleSize
            self.set_handle_size(a0, self.reg(D[0])); self.setreg(D[0], 0); return
        if n == 0x23:                                    # DisposeHandle
            if a0 not in self.sizes: self.bad_dispose.append(a0)
            else: del self.sizes[a0]; self.disposed.add(a0)
            self.setreg(D[0], 0); return
        if n == 0x22:                                    # NewHandle
            h = self.new_handle(bytes(self.reg(D[0])))
            self.setreg(A[0], h); self.setreg(D[0], 0); return
        if n in (0x29, 0x2A):                            # HLock, HUnlock
            self.setreg(D[0], 0); return
        if n == 0x2E:                                    # BlockMove
            self.w(self.reg(A[1]), self.r(a0, self.reg(D[0]))); self.setreg(D[0], 0); return
        err = 0
        name = lambda: self.pstr(self.r32(a0 + 18))
        if n == 0x08:                                    # Create
            if name() in self.files: err = -48           # dupFNErr
            else: self.files[name()] = {'data': b'', 'type': b'????', 'creator': b'????'}
        elif n == 0x0C:                                  # GetFileInfo
            f = self.files.get(name())
            if f is None: err = -43
            else: self.w(a0 + 32, f['type'] + f['creator']); self.w32(a0 + 76, 0xA0000000)   # ioFlMdDat
        elif n == 0x0D:                                  # SetFileInfo
            f = self.files[name()]; f['type'], f['creator'] = self.r(a0 + 32, 4), self.r(a0 + 36, 4)
        elif n == 0x00:                                  # Open
            ref = 10 + len(self.open); self.open[ref] = [name(), 0]; self.w16(a0 + 24, ref)
        elif n == 0x12:                                  # SetEOF
            f = self.open[self.r16(a0 + 24)]; self.files[f[0]]['data'] = self.files[f[0]]['data'][:self.r32(a0 + 28)]
        elif n == 0x44:                                  # SetFPos
            f = self.open[self.r16(a0 + 24)]; f[1] = self.position(a0, f)
            self.w32(a0 + 46, f[1])
        elif n in (0x02, 0x03):                          # Read, Write
            f = self.open[self.r16(a0 + 24)]
            buf, cnt = self.r32(a0 + 32), self.r32(a0 + 36)
            data = self.files[f[0]]['data']
            f[1] = self.position(a0, f)
            if n == 0x03:
                data = data[:f[1]] + self.r(buf, cnt) + data[f[1] + cnt:]
                self.files[f[0]]['data'] = data
            else:
                chunk = data[f[1]:f[1] + cnt]; self.w(buf, chunk)
                if len(chunk) < cnt: err = -39           # eofErr
                cnt = len(chunk)
            f[1] += cnt; self.w32(a0 + 40, cnt); self.w32(a0 + 46, f[1])   # ioPosOffset = the new mark
        elif n == 0x01:                                  # Close
            self.open.pop(self.r16(a0 + 24))
        elif n == 0x13:                                  # FlushVol
            pass
        else:
            raise RuntimeError('OS trap $%02X' % n)
        self.w16(a0 + 16, err); self.setreg(D[0], err)

    def position(self, a0, f):
        """The position a Read/Write/SetFPos starts at (ioPosMode, ioPosOffset)"""
        mode, off = self.r16(a0 + 44) & 3, struct.unpack('>i', self.r(a0 + 46, 4))[0]
        return [f[1], off, len(self.files[f[0]]['data']) + off, f[1] + off][mode]

    def te_append(self, te, text):
        """TextEdit, as far as MacAPL's output reads it: hText (+$3E), teLength (+$3C), the selection"""
        p = self.r32(te); ht = self.r32(p + 0x3E); old = self.sizes[ht]
        self.set_handle_size(ht, old + len(text)); self.w(self.r32(ht) + old, text)
        n = old + len(text); self.w16(p + 0x3C, n); self.w16(p + 0x20, n); self.w16(p + 0x22, n)
        self.output += text

    def popl(self): return struct.unpack('>I', self.pop(4))[0]
    def popw(self): return struct.unpack('>h', self.pop(2))[0]
    def result(self, v, n=4): self.w(self.reg(A[7]), struct.pack('>I' if n == 4 else '>H', v & (0xFFFFFFFF if n == 4 else 0xFFFF)))

    def toolbox(self, n):
        self.calls.append('TB$%03X' % n)
        if n == 0x1B9:                                   # GetCursor(id): CursHandle
            self.pop(2); self.w32(self.reg(A[7]), self.new_handle(bytes(68)))
        elif n == 0x051:                                 # SetCursor
            self.pop(4)
        elif n == 0x050:                                 # InitCursor
            pass
        elif n == 0x11A:                                 # SetWTitle(w, title)
            t = struct.unpack('>I', self.pop(4))[0]; self.pop(4); self.title = self.pstr(t)
        elif n == 0x1BA:                                 # GetString(id): StringHandle
            sid = self.popw(); self.result(self.new_handle(self.strings[sid]))
        elif n in (0x1A3, 0x073, 0x070, 0x11F, 0x115, 0x1D0, 0x128, 0x1F1):
            self.pop(4)                                  # ReleaseResource SetPort LocalToGlobal SelectWindow ShowWindow TECalText InvalRect UnloadSeg
        elif n == 0x087:                                 # TextFont
            self.pop(2)
        elif n == 0x1BD:                                 # GetNewWindow(id, storage, behind): WindowPtr
            self.pop(4); st = self.popl(); self.popw()
            self.w(st + 16, struct.pack('>hhhh', 0, 0, 300, 500)); self.result(st)
        elif n == 0x118:                                 # SetWRefCon(w, refCon)
            self.pop(8)
        elif n == 0x11B:                                 # MoveWindow(w, h, v, front)
            self.pop(10)
        elif n == 0x1D2:                                 # TENew(dest, view): TEHandle, with an empty hText
            self.pop(8); te = self.new_handle(bytes(0x200))
            self.w32(self.r32(te) + 0x3E, self.new_handle(b'')); self.result(te)
        elif n == 0x154:                                 # NewControl(...): ControlHandle
            self.pop(26); self.result(self.new_handle(bytes(0x40)))
        elif n == 0x1DE:                                 # TEInsert(text, length, h)
            te = self.popl(); ln = self.popl(); t = self.popl(); self.te_append(te, self.r(t, ln))
        elif n == 0x1DC:                                 # TEKey(key, h)
            te = self.popl(); self.te_append(te, bytes([self.popw() & 0xFF]))
        elif n == 0x1D1:                                 # TESetSelect(start, end, h)
            self.pop(12)
        elif n == 0x1DD:                                 # TEScroll(dh, dv, h)
            self.pop(8)
        elif n == 0x124:                                 # FrontWindow: WindowPtr
            self.result(0)
        elif n == 0x1EF:                                 # PtrAndHand: A0 ptr, A1 handle, D0 length
            h, ln = self.reg(A[1]), self.reg(D[0])
            old = self.sizes[h]; self.set_handle_size(h, old + ln)
            self.w(self.r32(h) + old, self.r(self.reg(A[0]), ln)); self.setreg(D[0], 0)
        elif n == 0x1E3:                                 # PtrToHand: A0 ptr, D0 length -> A0 handle
            h = self.new_handle(self.r(self.reg(A[0]), self.reg(D[0]))); self.setreg(A[0], h); self.setreg(D[0], 0)
        elif n in (0x05D, 0x05E, 0x05F):                 # BitTst / BitSet / BitClr(ptr, bitNum)
            bit = self.popl(); ptr = self.popl()
            a, m = ptr + bit // 8, 0x80 >> (bit % 8); b = self.r(a, 1)[0]
            if n == 0x05D: self.result(0x100 if b & m else 0, 2)
            else: self.w(a, bytes([b | m if n == 0x05E else b & ~m]))
        elif n == 0x1EB:                                 # Pack4 (FP68K): opword, dst, src
            self.fp68k()
        elif n == 0x1ED:                                 # Pack6 (International Utilities)
            sel = self.popw(); res = self.popl(); self.pop(2); self.pop(4)
            self.w(res, b'\x081/1/1989' if sel == 0 else b'\x0512:00')
        elif n == 0x1EA:                                 # Pack3: SFPutFile
            sel = struct.unpack('>H', self.pop(2))[0]; assert sel == 1
            reply = struct.unpack('>I', self.pop(4))[0]; self.pop(16)
            good, vref, nm = self.sfreply
            self.w(reply, bytes([good, 0]) + b'APLw' + struct.pack('>hh', vref, 0) + bytes([len(nm)]) + nm)
        else:
            raise RuntimeError('Toolbox trap $%03X' % n)

    def fp68k(self):
        """The SANE conversions MacAPL's own code needs here, through Python"""
        op = self.popw() & 0xFFFF; dst = self.popl(); src = self.popl()
        fmt, oper = op & 0x3800, op & 0x00FF
        if oper == 0x0E and fmt == 0x2800:               # FL2X: long -> extended
            self.w(dst, ext_from_int(struct.unpack('>i', self.r(src, 4))[0]))
        elif oper == 0x0E and fmt == 0x2000:             # FI2X: integer -> extended
            self.w(dst, ext_from_int(self.r16(src)))
        elif oper == 0x0E and fmt == 0x0000:             # FX2X
            self.w(dst, self.r(src, 10))
        elif oper == 0x10 and fmt == 0x2800:             # FX2L
            self.w(dst, struct.pack('>i', round(ext_to_float(self.r(src, 10)))))
        else:
            raise RuntimeError('FP68K opword $%04X' % op)

    def call(self, addr, *dregs):
        sp = 0x3F0000 - 4
        self.w32(sp, SENTINEL)
        self.setreg(A[7], sp); self.setreg(A[5], A5); self.setreg(A[6], 0)
        for i, v in enumerate(dregs): self.setreg(D[i], v)
        self.mu.emu_start(addr, SENTINEL, count=50_000_000)
        assert self.reg(UC_M68K_REG_PC) == SENTINEL, 'did not return'
        return struct.unpack('>i', struct.pack('>I', self.reg(D[0])))[0]

    # APL values
    def value(self, typ, shape, data, name=None, sysid=0, flags=0):
        nh = self.new_handle(name) if name else 0
        hdr = struct.pack('>IBBHIBBH', 0x10 + 4 * len(shape) + len(data), flags, 0, 0, nh, typ, len(shape), sysid)
        return self.new_handle(hdr + b''.join(struct.pack('>I', s) for s in shape) + data)


def task(m, field, size=None):
    return A5 - 0xED0 + field                            # gTasks[0]


def build_workspace(m, nested=False):
    v = m.value
    ints = lambda *x: b''.join(struct.pack('>i', i) for i in x)
    x = v(2, [3], ints(1, 2, 3), b'X')
    s = v(1, [5], b'hello', b'S')
    c = v(3, [], bytes.fromhex('3FFF C90F DAA2 2168 C000'.replace(' ', '')), b'C')
    io = v(2, [], ints(1), b'\xC2IO', sysid=1)
    k = v(2, [], ints(42))                               # a constant inside a line
    loc = v(2, [], ints(7), b'A')
    locals_ = v(7, [1], struct.pack('>II', loc, 0x41000000))
    hdr = m.new_handle(b'\x01Z\x00\x01B;A')
    line1 = v(5, [10], b'&A&\xd2@%' + struct.pack('>I', k) + b'%')
    line2 = v(5, [3], b'&B&')
    f = v(8, [4], struct.pack('>IIII', locals_, hdr, line1, line2), b'F')
    pic = m.new_handle(struct.pack('>Hhhhh', 30, 0, 0, 16, 16) + bytes(20))   # a PicHandle
    pict = v(12, [], struct.pack('>I', pic), b'P')
    sysfn = v(8, [0], b'', b'\xC2FX', sysid=0x20)                          # a system function
    bits = v(13, [2, 16], struct.pack('>IHhhhh', 0, 2, 0, 0, 2, 16) + b'\xAA\x55\x0F\xF0')
    entries = [x, s, c, io, f, pict, sysfn, bits]
    if nested:
        entries.append(v(6, [1], struct.pack('>I', x), b'N'))
    syms = v(7, [len(entries)], b''.join(struct.pack('>II', e, 0) for e in entries), b'$Wsy')
    item = struct.pack('>IhIBB', line1, 1, 0, 0, 0)
    execs = v(11, [1], item, b'$WSI')
    vals = v(10, [0], b'', b'$Wos')
    root = v(9, [3], struct.pack('>III', syms, execs, vals))
    m.w32(task(m, 0x00), root)                           # wsRoot
    m.w32(task(m, 0x04), 0x00123456)                     # window
    m.w16(A5 - 0xED2, 0)                                 # gCurTask
    m.w(A5 - 0x1240, b'\0')                              # gErrorJustReported
    m.w(task(m, 0x198), b'\x40')                         # flags: TF_MODIFIED
    m.w32(task(m, 0x13E), 1)                             # quadIO, as the variable holds it
    return root


def tree(m, h, kind='value'):
    """A canonical form of the graph at handle h: handles replaced by subtrees"""
    if kind == 'plain':
        return ('plain', m.r(m.r32(h), m.sizes[h]))
    b = m.r(m.r32(h), m.sizes[h])
    size, flags, flags2, _, name, typ, rank, sysid = struct.unpack('>IBBHIBBH', b[:16])
    shape = struct.unpack('>%dI' % rank, b[16:16 + 4 * rank])
    data = b[16 + 4 * rank:size]
    node = {'type': typ, 'shape': shape, 'sysid': sysid, 'flags2': flags2,
            'name': m.r(m.r32(name), m.sizes[name]) if name else None}
    if typ == 5:
        out, kids, i = bytearray(), [], 0
        while i < len(data):
            if data[i] == 0x25 and i + 5 < len(data):
                kids.append(tree(m, struct.unpack('>I', data[i + 1:i + 5])[0])); out += b'%<h>%'; i += 6
            else:
                out.append(data[i]); i += 1
        node['data'], node['kids'] = bytes(out), kids
    elif typ == 7:
        node['kids'] = [(tree(m, struct.unpack('>I', data[j:j + 4])[0]), data[j + 4:j + 8]) for j in range(0, len(data), 8)]
    elif typ == 8 and sysid == 0 and len(data) >= 8:
        hs = struct.unpack('>%dI' % (len(data) // 4), data)
        node['kids'] = [tree(m, hs[0]), tree(m, hs[1], 'plain')] + [tree(m, x) for x in hs[2:]]
    elif typ == 9:
        node['kids'] = [tree(m, x) for x in struct.unpack('>III', data)]
    elif typ == 12:
        node['kids'] = [tree(m, struct.unpack('>I', data[:4])[0], 'plain')]
    else:
        node['data'] = data
    return node


def read_back(m, data):
    """Load the saved bytes with MacAPL's own WS_ReadValueTree"""
    m.files[b'readback'] = {'data': data, 'type': b'APLw', 'creator': b'APLi'}
    m.open[99] = [b'readback', 26]                       # past the 26-byte header
    pb, slot = 0x3E0000, 0x3E0100
    m.w(pb, bytes(80)); m.w16(pb + 24, 99); m.w32(slot, 0)
    err = m.call(0x2C0158, pb, slot)
    return err, m.r32(slot)


# ---- a workspace made by MacAPL itself, loaded by LoadWorkspaceFile

SCRATCH = 0x3D0000
ARROW, LAMP, CR = b'\xd2', b'\xc7', b'\r'
QUADS = {b'\xc2PW': 0x150, b'\xc2RL': 0x154, b'\xc2IO': 0x13E, b'\xc2CT': 0x142, b'\xc2PP': 0x14C, b'\xc2PICT': 0x16E}


class Session:
    """Drive MacAPL's own routines: NewWorkspace, NewValue, DefineName, CompileFunctionText"""
    def __init__(self, m):
        self.m, self.scratch = m, SCRATCH
        m.w(A5 - 0xED0, bytes(4 * 0x19A))                # every task slot free
        err = m.call(0x2B0000)                           # NewWorkspace
        assert err == 0, 'NewWorkspace: %d' % err

    def mem(self, data):
        a = self.scratch; self.scratch += (len(data) + 8) & ~3
        self.m.w(a, data); return a

    def new_value(self, name, typ, rank, count):
        res = self.mem(bytes(4))
        err = self.m.call(0x50334, res, self.mem(name + b'\0') if name else 0, typ, rank, count)
        assert err == 0, 'NewValue: %d' % err
        return self.m.r32(res)

    def define(self, h):
        err = self.m.call(0x51D26, 0, h, 0, 0)           # DefineName(NULL, value)
        assert err == 0, 'DefineName: %d' % err

    def variable(self, name, typ, shape, data):
        h = self.new_value(name, typ, len(shape), len(data) // {1: 1, 2: 4}[typ])
        p = self.m.r32(h)
        for i, n in enumerate(shape): self.m.w32(p + 16 + 4 * i, n)
        self.m.w(p + 16 + 4 * len(shape), data)
        self.define(h)
        return h

    def function(self, text):
        t = self.new_value(None, 1, 1, len(text))
        p = self.m.r32(t); self.m.w32(p + 16, len(text)); self.m.w(p + 20, text)
        fn, line = self.mem(bytes(4)), self.mem(bytes(4))
        err = self.m.call(0x160000, t, fn, line, 0)      # CompileFunctionText
        assert err == 0, 'CompileFunctionText: %d at line %d' % (err, self.m.r32(line))
        self.define(self.m.r32(fn))
        return self.m.r32(fn)


def handles(m, h, kind='value', out=None):
    """every handle in the graph at h, followed the way the loader follows it"""
    out = set() if out is None else out
    if h == 0 or h in out:
        return out
    out.add(h)
    if kind == 'plain':
        return out
    p = m.r32(h)
    size, _, _, _, name, typ, rank, sysid = struct.unpack('>IBBHIBBH', m.r(p, 16))
    data = m.r(p + 16 + 4 * rank, size - 16 - 4 * rank)
    if name: out.add(name)
    if typ == 5:
        i = 0
        while i < len(data):
            if data[i] == 0x25 and i + 5 < len(data):
                handles(m, struct.unpack('>I', data[i + 1:i + 5])[0], out=out); i += 6
            else: i += 1
    elif typ == 7:
        for j in range(0, len(data), 8): handles(m, struct.unpack('>I', data[j:j + 4])[0], out=out)
    elif typ == 8 and sysid == 0 and len(data) >= 8:
        hs = struct.unpack('>%dI' % (len(data) // 4), data)
        handles(m, hs[0], out=out); handles(m, hs[1], 'plain', out)
        for x in hs[2:]: handles(m, x, out=out)
    elif typ == 9:
        for x in struct.unpack('>III', data): handles(m, x, out=out)
    elif typ == 12:
        handles(m, struct.unpack('>I', data[:4])[0], 'plain', out)
    return out


def globals_of(m, root):
    """name -> tree, for the global symbol table of the workspace at root"""
    syms = m.r32(m.r32(root) + 0x14)
    t = tree(m, syms)
    return {k[0]['name']: k[0] for k in t['kids']}


def made_by_macapl(m, extra=None):
    s = Session(m)
    s.variable(b'V', 2, [3], struct.pack('>3i', 1, 2, 3))
    s.variable(b'S', 1, [5], b'hello')
    # a function with a result, an argument, a local, a label, a string
    # constant (with a % in it: the constant is a value of its own) and a comment
    s.function(b'Z' + ARROW + b'F X;A' + CR + b"A" + ARROW + b"'a%b'" + CR
               + b'L1:Z' + ARROW + b'A ' + LAMP + b' no percent here' + CR)
    # the empty function the Edit Object dialog defines for a new name
    if not os.environ.get('NO_EMPTY_FUNCTION'):
        s.define(s.new_value(b'P', 8, 1, 0))
    if extra: extra(s)
    return s


def task_quads(m, slot):
    t = A5 - 0xED0 + 0x19A * slot
    return {n: m.r(t + off, {b'\xc2RL': 10, b'\xc2CT': 10, b'\xc2PICT': 12}.get(n, 4)) for n, off in QUADS.items()}


def save_and_load(m, name):
    """JT334 on the current task, then LoadWorkspaceFile into a free slot"""
    t = A5 - 0xED0 + 0x19A * m.r16(A5 - 0xED2)
    m.w16(t + 0xDA, 0xFFFF); m.w(t + 0xDE, bytes([len(name)]) + name)
    err = m.call(A5 + 0xA92)
    if err != 0:
        return err, None
    reply = SCRATCH + 0xF000
    m.w(reply, bytes([1, 0]) + b'APLw' + struct.pack('>hh', -1, 0) + bytes([len(name)]) + name + bytes(63 - len(name)))
    m.output = b''
    err = m.call(0x2C0484, reply, 0)                     # LoadWorkspaceFile(reply, no quad-LX)
    return err, m.r16(A5 - 0xED2)


def test_macapl_workspace(check):
    print("A workspace made by MacAPL's own code, loaded by LoadWorkspaceFile:")
    m = Mac()
    # the task record's quadTT (+$15E) and reserved_18E, in all four slots: nothing may read them
    slots = [A5 - 0xED0 + 0x19A * k for k in range(4)]
    m.watch_reads([(t + 0x15E, t + 0x162) for t in slots] + [(t + 0x18E, t + 0x190) for t in slots])
    made_by_macapl(m)
    t0 = A5 - 0xED0
    m.w(t0 + 0x154, ext_from_int(987654321))             # quad-RL after some rolls
    m.w(t0 + 0x16E, struct.pack('>6h', 10, 20, -30, 40, 0, 2))   # quad-PICT as assigned
    root0 = m.r32(t0)
    before = globals_of(m, root0)
    err, slot = save_and_load(m, b'WS')
    check(err == 0, 'saved and loaded without error (got %d)' % err)
    if err:
        return
    check(slot == 1, 'into the next free task slot')
    root1 = m.r32(A5 - 0xED0 + 0x19A * slot)
    after = globals_of(m, root1)
    check(b'P' not in after, 'the empty function P is left out')
    check(set(after) == set(before) - {b'P'}, 'every other global is there (%d)' % len(after))
    same = [n for n in after if n not in QUADS and after[n] == before[n]]
    check(len(same) == len(after) - len(QUADS), 'and equal to the saved one, function F included (%d of %d)'
          % (len(same), len(after) - len(QUADS)))
    syms1 = tree(m, m.r32(m.r32(root1) + 0x14))
    check(syms1['shape'] == (len(syms1['kids']),), 'the global table\'s count matches its entries')
    found = 0
    for n, node in after.items():                       # MacAPL's LookupName (a binary search) in the loaded task
        res = SCRATCH + 0xE000
        nm = SCRATCH + 0xE100; m.w(nm, n)
        if m.call(0x51AB0, 0, nm, len(n), res, 0, 0) == 0 and tree(m, m.r32(res)) == node:
            found += 1
    check(found == len(after), "MacAPL's LookupName finds every global of the loaded workspace (%d)" % found)
    q0, q1 = task_quads(m, 0), task_quads(m, slot)
    check(q0 == q1, 'quad-PW RL IO CT PP PICT come back into the task record as they were')
    check(m.r(A5 - 0xED0 + 0x19A * slot + 0x154, 10) == ext_from_int(987654321), 'quad-RL is the current seed, not the variable')
    w1 = tree(m, root1)
    check(w1['kids'][1]['shape'] == (0,) and w1['kids'][2]['shape'] == (0,)
          and w1['kids'][1]['name'] == b'$WSI' and w1['kids'][2]['name'] == b'$Wos', 'both stacks empty, with their names')
    check(m.output == b'Saved 1/1/1989 12:00\r', 'LoadWorkspaceFile prints "Saved" and the date, as after any load')

    # the loaded workspace saved again must load back identical, quad variables included
    err, slot2 = save_and_load(m, b'WS2')
    root2 = m.r32(A5 - 0xED0 + 0x19A * slot2) if err == 0 else 0
    check(err == 0 and tree(m, root2) == tree(m, root1), 'saved again and reloaded: identical')

    tt = tree(m, global_handle(m, slot, b'\xc2TT'))
    check(tt['data'] == struct.pack('>i', 60), 'the quad-TT variable comes back holding 60, like any variable')

    # nothing in the loaded graph may still be a handle of the saving session
    check(not handles(m, root0) & handles(m, root1), 'the loaded graph shares no handle with the saved one (%d handles)'
          % len(handles(m, root1)))
    # MacAPL's DisposeValue frees the saving session's workspace, then the loaded
    # one: a stale handle in the loaded one would be freed twice
    m.bad_dispose = []
    m.call(0x50B6E, root0)
    m.call(0x50B6E, root1)
    check(not m.bad_dispose, "MacAPL's DisposeValue frees both, and no handle twice")
    check(not m.reads, "nothing read the task's quadTT or reserved_18E in all of this (%s)"
          % ', '.join('%06X reads %06X' % r for r in m.reads[:4]) if m.reads else
          "nothing read the task's quadTT or reserved_18E in all of this")


def test_refusals(check):
    print('What the loader cannot restore is refused before the file is made:')
    for what, extra in [
            ('a function with only its header line', lambda s: s.function(b'Z' + ARROW + b'H X' + CR)),
            ('a % in a comment', lambda s: s.function(b'G' + CR + LAMP + b' 10% off' + CR))]:
        m = Mac()
        try:
            made_by_macapl(m, extra)
        except AssertionError as e:
            check(False, '%s: %s' % (what, e)); continue
        err, _ = save_and_load(m, b'WS')
        check(err == 17 and b'WS' not in m.files, '%s: NOT IN THIS VERSION, no file (got %d)' % (what, err))


# ---- the loader's own faults, with files written straight from the format
# (Extracted/MacAPL/workspace-format.md), since CODE 47 refuses to write them

def serialize(m, h, dummy):
    """the value tree at h, record by record, in the order the loader reads it"""
    out = bytearray()
    def rec(hh, data): out.extend(struct.pack('>II', hh, len(data)) + data)
    def tree(hh):
        p = m.r32(hh); b = m.r(p, m.sizes[hh])
        size, _, _, _, name, typ, rank, sysid = struct.unpack('>IBBHIBBH', b[:16])
        rec(hh, b)
        if name: rec(name, m.r(m.r32(name), m.sizes[name]))
        d0 = 16 + 4 * rank; data = b[d0:size]
        if typ == 5:                                 # every % starts a constant, as the loader sees it
            i = 0
            while i < len(data):
                if data[i] == 0x25:
                    c = struct.unpack('>I', data[i + 1:i + 5])[0]
                    tree(c if c in m.sizes else dummy); i += 6
                else: i += 1
        elif typ == 7:
            for j in range(0, len(data), 8): tree(struct.unpack('>I', data[j:j + 4])[0])
        elif typ == 8 and sysid == 0:
            n = len(data) // 4
            tree(struct.unpack('>I', b[0x14:0x18])[0] if len(b) >= 0x18 else dummy)
            if n - 2 > 0:
                hdr = struct.unpack('>I', data[4:8])[0]; rec(hdr, m.r(m.r32(hdr), m.sizes[hdr]))
                for k in range(2, n): tree(struct.unpack('>I', data[4 * k:4 * k + 4])[0])
        elif typ == 9:
            for k in range(3): tree(struct.unpack('>I', b[0x14 + 4 * k:0x18 + 4 * k])[0])
        elif typ == 12:
            pic = struct.unpack('>I', data[:4])[0]; rec(pic, m.r(m.r32(pic), m.sizes[pic]))
    tree(h)
    return bytes(struct.pack('>H', 6) + bytes(24) + out)


def load_file(m, data):
    m.files[b'raw'] = {'data': data, 'type': b'APLw', 'creator': b'APLi'}
    reply = SCRATCH + 0xF000
    m.w(reply, bytes([1, 0]) + b'APLw' + struct.pack('>hh', -1, 0) + b'\x03raw' + bytes(60))
    return m.call(0x2C0484, reply, 0)


def global_handle(m, slot, name):
    """the handle of a global of task slot's workspace, by name"""
    syms = m.r32(m.r32(m.r32(A5 - 0xED0 + 0x19A * slot)) + 0x14)
    p = m.r32(syms); n = (m.r32(p) - 0x14) // 8
    for k in range(n):
        h = m.r32(p + 0x14 + 8 * k); nm = m.r32(m.r32(h) + 8)
        if nm and m.r(m.r32(nm), m.sizes[nm]) == name:
            return h


def test_loader_faults(check):
    print("The loader's own faults, on files written from the format:")
    def setup(extra):
        m = Mac(); s = Session(m); extra(s)
        dummy = m.value(2, [], struct.pack('>i', 0))
        return m, s, serialize(m, m.r32(A5 - 0xED0), dummy)

    # a function with only its header line: the header isn't read
    m, s, data = setup(lambda s: s.function(b'Z' + ARROW + b'H X' + CR))
    saved = global_handle(m, 0, b'H')
    err = load_file(m, data)
    loaded = global_handle(m, 1, b'H')
    check(err == 0 and loaded != saved and m.r32(m.r32(loaded) + 0x18) == m.r32(m.r32(saved) + 0x18),
          "header-only function: loads (got %d), but its header slot holds the saving session's handle" % err)

    # a % in a comment: four comment bytes are replaced by a handle
    m, s, data = setup(lambda s: s.function(b'G' + CR + LAMP + b' 10% off!' + CR))
    err = load_file(m, data)
    line = tree(m, global_handle(m, 1, b'G'))['kids'][2]['data']
    check(err == 0 and b'10% off!' not in line and b'10%<h>%' in line,
          'a %% in a comment: loads (got %d), and the 4 bytes after it are now a handle: %r' % (err, line))

    # the empty function from Edit Object: the locals land past its block
    m, s, data = setup(lambda s: s.define(s.new_value(b'P', 8, 1, 0)))
    try:
        err = load_file(m, data)
        check(err != 0, 'the empty function: the load fails (got %d)' % err)
    except Exception as e:
        check(True, 'the empty function: the load crashes the emulated 68000 (%s)' % type(e).__name__)


def main():
    ok = True

    def check(cond, what):
        nonlocal ok
        print(('  ok    ' if cond else '  FAIL  ') + what)
        ok = ok and cond

    print('Save to an existing file (JT334, via jsr $A92(A5)):')
    m = Mac()
    root = build_workspace(m)
    m.w16(task(m, 0xDA), 0xFFFF)                         # fileVRefNum: has a file
    m.w(task(m, 0xDE), b'\x04Test')
    err = m.call(A5 + 0xA92)
    f = m.files.get(b'Test')
    check(err == 0, 'returns errNone (got %d)' % err)
    check(f is not None and f['type'] == b'APLw' and f['creator'] == b'APLi', "file 'Test' of type APLw, creator APLi")
    check(f is not None and f['data'][:2] == b'\x00\x06' and len(f['data']) > 26, 'header word 6, then the object graph')
    check(m.r(task(m, 0x198), 1)[0] & 0x40 == 0, 'TF_MODIFIED cleared')
    check(m.r(A5 - 0x1240, 1)[0] == 0, 'gErrorJustReported left clear')
    if f:
        before = tree(m, root)
        err, newroot = read_back(m, f['data'])
        check(err == 0, "MacAPL's WS_ReadValueTree reads it back without error (got %d)" % err)
        after = tree(m, newroot)
        before['kids'][1]['shape'] = (0,); before['kids'][1]['data'] = b''   # the exec stack is saved empty
        check(after == before, 'the graph read back equals the saved one (exec stack emptied)')
        print('   %d bytes written; traps: %s' % (len(f['data']), ' '.join(sorted(set(m.calls)))))

    print('Save As with Standard File (JT333, via jsr $A8A(A5)):')
    m = Mac(); build_workspace(m)
    m.sfreply = (1, -2, b'New WS')
    err = m.call(A5 + 0xA8A)
    check(err == 0 and b'New WS' in m.files, "returns errNone and writes 'New WS'")
    check(m.r(task(m, 0xD4), 74) == bytes([1, 0]) + b'APLw' + struct.pack('>hh', -2, 0) + b'\x06New WS' + bytes(57),
          'the reply is copied to the task record (+$D4), as after a load')
    check(getattr(m, 'title', None) == b'New WS', 'the window is retitled')

    print('Save As cancelled:')
    m = Mac(); build_workspace(m)
    m.sfreply = (0, 0, b'')
    err = m.call(A5 + 0xA8A)
    check(err == 0 and not m.files, 'returns errNone and writes nothing')
    check(m.r(A5 - 0x1240, 1)[0] == 0xFF, 'sets gErrorJustReported, so Close and Quit stop')

    print('A nested array is refused:')
    m = Mac(); build_workspace(m, nested=True)
    m.w16(task(m, 0xDA), 0xFFFF); m.w(task(m, 0xDE), b'\x04Test')
    err = m.call(A5 + 0xA92)
    check(err == 17 and not m.files, 'NOT IN THIS VERSION (17), before any file is made (got %d)' % err)
    check(m.r(A5 - 0x1240, 1)[0] == 0xFF, 'and gErrorJustReported is set')

    for test in (test_macapl_workspace, test_refusals, test_loader_faults):
        try:
            test(check)
        except Exception as e:                           # a crash in the emulated code is a failure too
            check(False, 'stopped: %s: %s' % (type(e).__name__, e))

    print('all passed' if ok else 'FAILED')
    sys.exit(0 if ok else 1)


main()
