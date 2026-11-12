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
from unicorn import Uc, UC_ARCH_M68K, UC_MODE_BIG_ENDIAN, UC_HOOK_INTR, UC_HOOK_CODE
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


class Mac:
    def __init__(self):
        mu = self.mu = Uc(UC_ARCH_M68K, UC_MODE_BIG_ENDIAN)
        mu.ctl_set_cpu_model(UC_CPU_M68K_M68000)
        mu.mem_map(0, 0x400000)
        mu.mem_map(0x400000, 0x500000)
        for n in range(1, 47):
            p = os.path.join(RAW, '%d.bin' % n)
            mu.mem_write(0x10000 * n, open(p, 'rb').read()[4:])
        mu.mem_write(0x2F0000, open(os.path.join(REC, 'build', 'code47.bin'), 'rb').read())
        mu.mem_write(A5BASE, open(A5WORLD, 'rb').read())
        mu.hook_add(UC_HOOK_INTR, self.trap)
        # Consulair's pbCall ($102B4) writes the trap word into its own code and
        # runs it; the emulator would run the stale word, so do the call here
        mu.hook_add(UC_HOOK_CODE, self.pbcall, begin=0x102B4, end=0x102B4)
        self.mp, self.block, self.sizes = MP_BASE, BLOCK_BASE, {}
        self.files, self.open, self.calls = {}, {}, []
        self.sfreply = None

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
        h, b = self.mp, self.block
        self.mp += 4
        self.block += (len(data) + 15) & ~7
        self.w32(h, b); self.w(b, data); self.sizes[h] = len(data)
        return h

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
            else: self.w(a0 + 32, f['type'] + f['creator'])
        elif n == 0x0D:                                  # SetFileInfo
            f = self.files[name()]; f['type'], f['creator'] = self.r(a0 + 32, 4), self.r(a0 + 36, 4)
        elif n == 0x00:                                  # Open
            ref = 10 + len(self.open); self.open[ref] = [name(), 0]; self.w16(a0 + 24, ref)
        elif n == 0x12:                                  # SetEOF
            f = self.open[self.r16(a0 + 24)]; self.files[f[0]]['data'] = self.files[f[0]]['data'][:self.r32(a0 + 28)]
        elif n in (0x02, 0x03):                          # Read, Write
            f = self.open[self.r16(a0 + 24)]
            buf, cnt = self.r32(a0 + 32), self.r32(a0 + 36)
            data = self.files[f[0]]['data']
            if n == 0x03:
                data = data[:f[1]] + self.r(buf, cnt) + data[f[1] + cnt:]
                self.files[f[0]]['data'] = data
            else:
                chunk = data[f[1]:f[1] + cnt]; self.w(buf, chunk)
                if len(chunk) < cnt: err = -39           # eofErr
                cnt = len(chunk)
            f[1] += cnt; self.w32(a0 + 40, cnt)
        elif n == 0x01:                                  # Close
            self.open.pop(self.r16(a0 + 24))
        elif n == 0x13:                                  # FlushVol
            pass
        else:
            raise RuntimeError('OS trap $%02X' % n)
        self.w16(a0 + 16, err); self.setreg(D[0], err)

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
        elif n == 0x1EA:                                 # Pack3: SFPutFile
            sel = struct.unpack('>H', self.pop(2))[0]; assert sel == 1
            reply = struct.unpack('>I', self.pop(4))[0]; self.pop(16)
            good, vref, nm = self.sfreply
            self.w(reply, bytes([good, 0]) + b'APLw' + struct.pack('>hh', vref, 0) + bytes([len(nm)]) + nm)
        else:
            raise RuntimeError('Toolbox trap $%03X' % n)

    def call(self, addr, d0=0, d1=0):
        sp = 0x3F0000 - 4
        self.w32(sp, SENTINEL)
        self.setreg(A[7], sp); self.setreg(A[5], A5); self.setreg(A[6], 0)
        self.setreg(D[0], d0); self.setreg(D[1], d1)
        self.mu.emu_start(addr, SENTINEL, count=5_000_000)
        assert self.reg(UC_M68K_REG_PC) == SENTINEL, 'did not return'
        return struct.unpack('>i', struct.pack('>I', self.reg(D[0])))[0]

    # APL values
    def value(self, typ, shape, data, name=None, sysid=0, flags=0):
        nh = self.new_handle(name + b'\0') if name else 0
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
    elif typ == 8 and sysid == 0:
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

    print('all passed' if ok else 'FAILED')
    sys.exit(0 if ok else 1)


main()
