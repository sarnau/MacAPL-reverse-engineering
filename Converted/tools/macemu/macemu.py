#!/usr/bin/env python3
"""A headless 68000 Macintosh for running one 1986-era application to completion.

Enough of the Mac to launch a Consulair Mac C 5.0 tool (the compiler, the linker)
from a MacBinary file, hand it documents through the Finder start-up information,
and let it read and write files in a host directory. The 68000 is Unicorn; the
operating system and Toolbox are Python:

  - Segment Loader: CODE 0 jump table in an A5 world, CODE n loaded on _LoadSeg
  - Memory Manager: handles and pointers in one heap (never compacted)
  - Resource Manager: the application's own resource fork, plus extra files
  - File Manager (MFS and HFS calls): one volume, mapped to a host directory
  - QuickDraw, Window, Menu, Dialog, TextEdit, Event Manager: stubs; text drawn
    into windows is collected as the application's output
  - SANE (_FP68K, _DecStr68K): exact arithmetic on 80-bit extended in Python

Toolbox traps that aren't implemented stop the run with their name, so that the
host grows only by what the application really calls.

It runs the Consulair compiler (C) and linker (Link): a program that asks for its
file through Standard File gets it from `sf_queue`. Resource forks are host files
NAME.rsrc; Resource Manager writes (AddResource, UpdateResFile, ...) are saved there.
"""
import os, re, struct, sys
from fractions import Fraction
from unicorn import (Uc, UC_ARCH_M68K, UC_MODE_BIG_ENDIAN, UC_HOOK_INTR, UC_HOOK_MEM_WRITE,
                     UC_HOOK_CODE, UcError)
from unicorn.m68k_const import *

HERE = os.path.dirname(os.path.abspath(__file__))
D = [UC_M68K_REG_D0 + i for i in range(8)]
A = [UC_M68K_REG_A0 + i for i in range(8)]

RAM = 0x800000                  # 8 MB
HEAP_LO, HEAP_HI = 0x020000, 0x5F0000
STACK_BASE = 0x6F0000           # CurStackBase; the A5 world sits above it
SCREEN = 0x7A0000               # 512 x 342 x 1 bit
EXIT_ADDR = 0x000F00            # returning here ends the run (ExitToShell)
VREF = -1                       # the one volume


# ---------------------------------------------------------------- files

def read_macbinary(path):
    """(name, type, creator, data fork, resource fork) of a MacBinary file"""
    d = open(path, 'rb').read()
    n = d[1]
    dl, rl = struct.unpack('>II', d[83:91])
    roff = 128 + ((dl + 127) & ~127)
    return d[2:2 + n], d[65:69], d[69:73], d[128:128 + dl], d[roff:roff + rl]


def parse_resource_fork(fork):
    """{(type, id): [attrs, name, data]}"""
    out = {}
    if len(fork) < 16:
        return out
    doff, moff, dlen, mlen = struct.unpack('>IIII', fork[:16])
    m = fork[moff:moff + mlen]
    tl, nl = struct.unpack('>HH', m[24:28])
    n = struct.unpack('>h', m[tl:tl + 2])[0] + 1
    for i in range(n):
        t, c, ro = struct.unpack('>4sHH', m[tl + 2 + 8 * i:tl + 10 + 8 * i])
        for j in range(c + 1):
            rid, no, ao, _ = struct.unpack('>hhII', m[tl + ro + 12 * j:tl + ro + 12 * j + 12])
            off, attr = ao & 0xFFFFFF, ao >> 24
            ln = struct.unpack('>I', fork[doff + off:doff + off + 4])[0]
            name = None
            if no != -1:
                p = nl + no
                name = m[p + 1:p + 1 + m[p]]
            out[(t, rid)] = [attr, name, fork[doff + off + 4:doff + off + 4 + ln]]
    return out


def build_resource_fork(res):
    """{(type, id): [attrs, name, data]} -> the bytes of a resource fork"""
    data, offs = b'', {}
    for key in sorted(res, key=lambda k: (k[0], k[1])):
        offs[key] = len(data)
        d = res[key][2]
        data += struct.pack('>I', len(d)) + d
    types = {}
    for key in sorted(res, key=lambda k: (k[0], k[1])):
        types.setdefault(key[0], []).append(key)
    names = b''
    typelist = struct.pack('>h', len(types) - 1)
    reflists = b''
    base = 2 + 8 * len(types)
    for t, keys in types.items():
        typelist += t + struct.pack('>hH', len(keys) - 1, base + len(reflists))
        for k in keys:
            attrs, name = res[k][0], res[k][1]
            no = -1
            if name is not None:
                no = len(names); names += bytes([len(name)]) + name
            reflists += struct.pack('>hhIi', k[1], no, (attrs << 24) | offs[k], 0)
    tl_off = 28
    nl_off = tl_off + len(typelist) + len(reflists)
    mapd = bytes(16) + bytes(4) + bytes(2) + struct.pack('>HHH', 0, tl_off, nl_off) + typelist + reflists + names
    head = struct.pack('>IIII', 256, 256 + len(data), len(data), len(mapd))
    return head + bytes(240) + data + head + mapd[16:]


def trap_names():
    names = {}
    aux = os.environ.get('CONSULAIR_AUX', os.path.expanduser(
        '~/Downloads/Gato/other-versions/mac/consulair/files/Mac C Auxiliary'))
    for fn in ('SysTraps.Txt.data', 'QuickTraps.Txt.data', 'ToolTraps.Txt.data', 'PackMacs.Txt.data'):
        p = os.path.join(aux, fn)
        if os.path.exists(p):
            for m in re.finditer(r'\.TRAP\s+(_\w+)\s+\$(A[0-9A-Fa-f]{3})', open(p, 'rb').read().decode('mac_roman')):
                names.setdefault(int(m.group(2), 16), m.group(1))
    return names


class Volume:
    """A host directory as an HFS volume: directories are folders, dirID 2 = root"""
    def __init__(self, root, name=b'MacC'):
        self.root, self.name = os.path.abspath(root), name
        self.dirs = {2: self.root}           # dirID -> host path
        self.next_dir = 100
        self.meta = {}                       # host path -> [type, creator]
        mp = os.path.join(self.root, '.finderinfo')
        if os.path.exists(mp):
            for line in open(mp, encoding='latin-1'):
                p, t, c = line.rstrip('\n').split('\t')
                self.meta[os.path.join(self.root, p)] = [t.encode('latin-1'), c.encode('latin-1')]

    def save_meta(self):
        with open(os.path.join(self.root, '.finderinfo'), 'w', encoding='latin-1') as f:
            for p, (t, c) in sorted(self.meta.items()):
                f.write('%s\t%s\t%s\n' % (os.path.relpath(p, self.root), t.decode('latin-1'), c.decode('latin-1')))

    def dir_id(self, host):
        for k, v in self.dirs.items():
            if v == host:
                return k
        self.next_dir += 1
        self.dirs[self.next_dir] = host
        return self.next_dir

    def resolve(self, name, dirid=2):
        """a Mac name (b'x', b':a:b', b'Vol:a:b') relative to dirID -> host path"""
        base = self.dirs.get(dirid, self.root)
        s = name.decode('mac_roman')
        if ':' in s and not s.startswith(':'):
            vol, _, rest = s.partition(':')
            base, s = self.root, rest
        if s.endswith(':') and len(s) > 1:
            s = s[:-1]                       # a trailing colon only marks a folder
        parts = s.split(':')
        if parts and parts[0] == '':
            parts = parts[1:]                # a leading colon: relative; each further empty part: the parent
        p = base
        for part in parts:
            if part == '':
                p = os.path.dirname(p) if p != self.root else p
            else:
                # case-insensitive match, like HFS
                cand = os.path.join(p, part)
                if not os.path.exists(cand) and os.path.isdir(p):
                    for e in os.listdir(p):
                        if e.lower() == part.lower():
                            cand = os.path.join(p, e)
                            break
                p = cand
        return p


# ---------------------------------------------------------------- SANE extended

def ext_to_fraction(b):
    se, m = struct.unpack('>HQ', b)
    e = se & 0x7FFF
    if e == 0x7FFF:
        return None                          # infinity / NaN
    v = Fraction(m) * Fraction(2) ** (e - 16383 - 63)
    return -v if se & 0x8000 else v


def fraction_to_ext(v):
    """round to nearest even, 64-bit mantissa"""
    if v == 0:
        return bytes(10)
    sign = 0x8000 if v < 0 else 0
    v = abs(v)
    e = v.numerator.bit_length() - v.denominator.bit_length()
    while Fraction(2) ** e > v:
        e -= 1
    while Fraction(2) ** (e + 1) <= v:
        e += 1
    scaled = v / Fraction(2) ** (e - 63)           # in [2^63, 2^64)
    q, r = divmod(scaled.numerator, scaled.denominator)
    rem = Fraction(r, scaled.denominator)
    if rem > Fraction(1, 2) or (rem == Fraction(1, 2) and q & 1):
        q += 1
    if q >> 64:
        q >>= 1
        e += 1
    return struct.pack('>HQ', sign | (e + 16383), q)


# ---------------------------------------------------------------- the machine

def fraction_to_float_exact(v):
    """nearest double (Python's float() of a Fraction rounds correctly)"""
    return float(v)


def fraction_sqrt(x):
    """square root, exact to well past 64 bits, as a Fraction"""
    from math import isqrt
    if x <= 0:
        return Fraction(0)
    scale = 1 << 200
    return Fraction(isqrt(x.numerator * scale * scale // x.denominator), scale)


def read_decimal(b):
    """SANE decimal record: sgn (word, high byte), exp (word), sig (Pascal string of digits)"""
    sgn, exp = b[0], struct.unpack('>h', b[2:4])[0]
    digits = b[5:5 + b[4]].decode('latin-1')
    if not digits or digits[0] in 'NIni':
        raise StopRun('decimal NaN/infinity: %r' % digits)
    v = Fraction(int(digits)) * Fraction(10) ** exp
    return -v if sgn else v


def decimal_record(v, style, digits):
    """value -> SANE decimal record (float style: `digits` significant digits)"""
    sgn = 1 if v < 0 else 0
    v = abs(v)
    if v == 0:
        sig, exp = '0', 0
    elif style == 0:                                     # FLOATDECIMAL
        n = max(1, min(digits, 19))
        e = len(str(v.numerator // v.denominator)) - 1 if v >= 1 else -len(str(v.denominator // v.numerator))
        while Fraction(10) ** e > v: e -= 1
        while Fraction(10) ** (e + 1) <= v: e += 1
        q = Mac.round_even(v / Fraction(10) ** (e - n + 1))
        if q >= 10 ** n: q //= 10; e += 1
        sig, exp = str(q), e - n + 1
    else:                                                # FIXEDDECIMAL: `digits` after the point
        q = Mac.round_even(v * Fraction(10) ** digits)
        sig, exp = str(q), -digits
    sig = sig[:20]
    return bytes([sgn, 0]) + struct.pack('>h', exp) + bytes([len(sig)]) + sig.encode() + bytes(20 - len(sig))


class StopRun(Exception):
    pass


class Mac:
    def __init__(self, app_path, volume_dir, verbose=False):
        self.verbose = verbose
        self.names = trap_names()
        self.vol = Volume(volume_dir)
        name, ftype, creator, data, rsrc = read_macbinary(app_path)
        self.app_name = name
        self.mu = mu = Uc(UC_ARCH_M68K, UC_MODE_BIG_ENDIAN)
        mu.ctl_set_cpu_model(UC_CPU_M68K_M68000)
        mu.mem_map(0, RAM)
        mu.hook_add(UC_HOOK_INTR, self._interrupt)
        self.code_ranges = []
        self.output = []                     # text the application drew
        self.trace = []
        # heap
        self.mp_next = HEAP_LO
        self.mp_end = HEAP_LO + 0x20000
        self.blk_next = self.mp_end
        self.handles = {}                    # handle -> [size, capacity, flags]
        self.ptrs = {}                       # pointer -> size
        self.block_owner = {}                # block address -> handle
        # resource files: refNum -> {(type,id): [attrs, name, data]}, and loaded handles
        self.resfiles = {}
        self.res_handles = {}                # (refnum, type, id) -> handle
        self.handle_res = {}                 # handle -> (refnum, type, id)
        self.res_chain = []                  # search order, most recent first
        self.app_ref = self.open_resource_data(rsrc, b'(application)')
        self.cur_res = self.app_ref
        # files
        self.fcbs = {}                       # refNum -> [host path, mark, data bytearray, writable, dirty]
        self.next_ref = 30
        self.cur_dir = 2
        self.events = []
        self.idle = 0
        self.ticks = 0
        self.lowmem()

    # -------- memory helpers
    def r(self, a, n): return bytes(self.mu.mem_read(a, n))
    def w(self, a, b): self.mu.mem_write(a, bytes(b))
    def r8(self, a): return self.r(a, 1)[0]
    def r16(self, a): return struct.unpack('>H', self.r(a, 2))[0]
    def r16s(self, a): return struct.unpack('>h', self.r(a, 2))[0]
    def r32(self, a): return struct.unpack('>I', self.r(a, 4))[0]
    def r32s(self, a): return struct.unpack('>i', self.r(a, 4))[0]
    def w8(self, a, v): self.w(a, bytes([v & 0xFF]))
    def w16(self, a, v): self.w(a, struct.pack('>H', v & 0xFFFF))
    def w32(self, a, v): self.w(a, struct.pack('>I', v & 0xFFFFFFFF))
    def reg(self, r): return self.mu.reg_read(r)
    def setreg(self, r, v): self.mu.reg_write(r, v & 0xFFFFFFFF)
    def pstr(self, a): return self.r(a + 1, self.r8(a)) if a else b''
    def cstr(self, a):
        out = bytearray()
        while True:
            c = self.r8(a + len(out))
            if c == 0:
                return bytes(out)
            out.append(c)

    def push(self, b):
        sp = self.reg(A[7]) - len(b)
        self.setreg(A[7], sp)
        self.w(sp, b)

    def pop(self, n):
        sp = self.reg(A[7])
        v = self.r(sp, n)
        self.setreg(A[7], sp + n)
        return v

    def popl(self): return struct.unpack('>I', self.pop(4))[0]
    def popw(self): return struct.unpack('>h', self.pop(2))[0]
    def popb(self): return self.pop(2)[0]           # a Pascal byte/Boolean takes a word
    def result(self, v, n=4):
        a = self.reg(A[7])
        if n == 4: self.w32(a, v)
        elif n == 2: self.w16(a, v)
        else: self.w8(a, v)

    # -------- low memory
    def lowmem(self):
        w32, w16 = self.w32, self.w16
        w32(0x108, RAM)                      # MemTop
        w32(0x31A, 0x00FFFFFF)               # Lo3Bytes
        w32(0xA06, 0xFFFFFFFF)               # MinusOne
        w32(0xA02, 0x00010001)               # OneOne
        w16(0x28E, 0x7FFF)                   # ROM85: 128K ROM
        w16(0x3F6, 94)                       # FSFCBLen: HFS present
        w32(0x824, SCREEN)                   # ScrnBase
        w16(0x106, 64)                       # ScreenRow
        w16(0xBAA, 20)                       # MBarHeight
        w32(0x20C, 0xA0000000)               # Time
        w16(0x210, 1)                        # BootDrive
        w16(0x214, -VREF & 0xFFFF)           # SFSaveDisk
        w32(0x398, 2)                        # CurDirStore
        w32(0x3F8, 0)                        # DefVCBPtr etc. stay 0
        nm = self.app_name[:31]
        self.w(0x910, bytes([len(nm)]) + nm)  # CurApName
        w16(0x900, self.app_ref)             # CurApRefNum
        w16(0xA5A, self.app_ref)             # CurMap
        # zones: one fake zone header for ApplZone/TheZone/SysZone
        zone = 0x1F00
        w32(zone, HEAP_HI)                   # bkLim
        w32(0x2AA, zone); w32(0x118, zone); w32(0x2A6, zone)
        w32(0x130, HEAP_HI)                  # ApplLimit
        w32(0x114, HEAP_HI)                  # HeapEnd
        w32(0x10C, STACK_BASE)               # BufPtr (set again at launch)
        # an exit trampoline: _ExitToShell
        w16(EXIT_ADDR, 0xA9F4)

    # -------- Memory Manager
    def new_handle(self, data_or_size, clear=True):
        data = bytes(data_or_size) if not isinstance(data_or_size, int) else bytes(data_or_size)
        size = len(data)
        if self.mp_next + 4 > self.mp_end:
            raise StopRun('out of master pointers')
        h = self.mp_next
        self.mp_next += 4
        cap = (size + 64 + 7) & ~7
        b = self.blk_next
        self.blk_next += cap + 8
        if self.blk_next > HEAP_HI:
            raise StopRun('heap full')
        self.w(b, data)
        self.w32(h, b)
        self.handles[h] = [size, cap, 0]
        self.block_owner[b] = h
        return h

    def set_handle_size(self, h, n):
        size, cap, fl = self.handles[h]
        if n > cap:
            old = self.r(self.r32(h) & 0xFFFFFF, size)
            cap = (n + n // 2 + 64 + 7) & ~7
            b = self.blk_next
            self.blk_next += cap + 8
            if self.blk_next > HEAP_HI:
                raise StopRun('heap full')
            self.w(b, old)
            del self.block_owner[self.r32(h) & 0xFFFFFF]
            self.w32(h, b)
            self.block_owner[b] = h
        elif n > size:
            self.w((self.r32(h) & 0xFFFFFF) + size, bytes(n - size))
        self.handles[h] = [n, cap, fl]

    def new_ptr(self, size):
        b = self.blk_next
        self.blk_next += ((size + 7) & ~7) + 8
        if self.blk_next > HEAP_HI:
            raise StopRun('heap full')
        self.w(b, bytes(size))
        self.ptrs[b] = size
        return b

    def free_mem(self):
        return HEAP_HI - self.blk_next

    # -------- Resource Manager
    def open_resource_data(self, fork, label, path=None):
        ref = 2 + 2 * len(self.resfiles)
        self.resfiles[ref] = parse_resource_fork(fork)
        self.res_chain.insert(0, ref)
        if not hasattr(self, 'res_paths'):
            self.res_paths = {}
        if path:
            self.res_paths[ref] = path
        return ref

    def flush_resfile(self, ref):
        """write a resource file opened or created here back to its host .rsrc file"""
        path = getattr(self, 'res_paths', {}).get(ref)
        if not path:
            return
        res = self.resfiles[ref]
        for (rref, t, i), h in list(self.res_handles.items()):
            if rref == ref and (t, i) in res and h in self.handles:
                res[(t, i)][2] = self.r(self.r32(h) & 0xFFFFFF, self.handles[h][0])
        open(path, 'wb').write(build_resource_fork(res))

    def get_resource(self, rtype, rid=None, name=None, only=None):
        files = [only] if only is not None else self.res_chain[self.res_chain.index(self.cur_res):] \
            if self.cur_res in self.res_chain else self.res_chain
        for ref in files:
            res = self.resfiles[ref]
            for (t, i), v in res.items():
                if t != rtype or (rid is not None and i != rid) or (name is not None and v[1] != name):
                    continue
                key = (ref, t, i)
                h = self.res_handles.get(key)
                if h is None or h not in self.handles:
                    h = self.new_handle(v[2])
                    self.res_handles[key] = h
                    self.handle_res[h] = key
                return h
        return 0

    # -------- launch
    def launch(self, documents=()):
        res = self.resfiles[self.app_ref]
        jt = res[(b'CODE', 0)][2]
        above, below, jtlen, jtoff = struct.unpack('>IIII', jt[:16])
        a5 = (STACK_BASE + below + 0xFF) & ~0xFF
        self.a5 = a5
        self.w(a5 - below, bytes(below))
        self.w(a5 + jtoff, jt[16:16 + jtlen])
        self.w(a5 + 32 - 32, bytes(32))       # application parameters (A5+0..31) zero
        self.w32(0x904, a5)                  # CurrentA5
        self.w32(0x908, STACK_BASE)          # CurStackBase
        self.w32(0x10C, a5 - below)          # BufPtr
        self.jt_off, self.jt_len = jtoff, jtlen
        self.seg_addr = {}
        # Finder start-up information: message 0 (open), the documents
        info = struct.pack('>hh', 0, len(documents))
        for d in documents:
            name = d.encode('mac_roman')
            t, c = self.vol.meta.get(self.vol.resolve(name), [b'TEXT', b'????'])
            ent = struct.pack('>h4sBB', VREF, t, 0, 0) + bytes([len(name)]) + name
            if len(ent) & 1:
                ent += b'\0'
            info += ent
        self.w32(0xAEC, self.new_handle(info))   # AppParmHandle
        # registers; start at the first jump-table entry's move.w
        self.setreg(A[5], a5)
        self.setreg(A[7], STACK_BASE - 4)
        self.w32(STACK_BASE - 4, EXIT_ADDR)
        self.start = a5 + jtoff + 2

    def run(self, max_insns=2_000_000_000):
        pc = self.start
        try:
            self.mu.emu_start(pc, EXIT_ADDR + 2, count=max_insns)
        except StopRun as e:
            return str(e)
        except UcError as e:
            return 'CPU fault: %s at PC=%06X' % (e, self.reg(UC_M68K_REG_PC))
        if self.stop_reason:
            return self.stop_reason
        return 'instruction limit at PC=%06X' % self.reg(UC_M68K_REG_PC)

    stop_reason = None

    # -------- self-modifying code: drop translations when code is written
    def watch_code(self, lo, hi):
        self.mu.hook_add(UC_HOOK_MEM_WRITE, lambda uc, acc, a, n, v, ud: uc.ctl_remove_cache(a, a + n),
                         begin=lo, end=hi - 1)

    # -------- traps
    def _interrupt(self, uc, intno, ud):
        pc = self.reg(UC_M68K_REG_PC)
        if intno != 10:
            self.stop(('exception %d at PC=%06X; ' % (intno, pc)) + self.context())
            return
        w = self.r16(pc)
        try:
            if w & 0x0800:
                n = w & 0x3FF
                autopop = w & 0x0400
                self.log('TB', w)
                # auto-pop: the trap was reached through a jsr to glue, so the glue's
                # return address sits above the arguments; return straight to it
                ret = self.popl() if autopop else pc + 2
                newpc = self.toolbox(n, pc)
                if self.stop_reason:
                    uc.emu_stop(); return
                self.setreg(UC_M68K_REG_PC, newpc if newpc is not None else ret)
            else:
                n = w & 0xFF
                self.log('OS', w)
                h = getattr(self, 'os_%02X' % n, None)
                if h is None:
                    self.stop('OS trap $%04X %s not implemented; %s' % (w, self.names.get(0xA000 | n, '?'), self.context()))
                    return
                saved_a0 = self.reg(A[0])
                newpc = h(w)
                if self.stop_reason:
                    uc.emu_stop(); return
                self.setreg(UC_M68K_REG_PC, newpc if newpc is not None else pc + 2)
        except StopRun as e:
            self.stop(str(e))

    def stop(self, why):
        self.stop_reason = why
        self.mu.emu_stop()

    def log(self, kind, w):
        if self.verbose:
            print('  %s $%04X %s @%06X' % (kind, w, self.names.get(w & 0xF9FF if kind == 'OS' else w & 0xFBFF, self.names.get(w & 0xF0FF, '')),
                                          self.reg(UC_M68K_REG_PC)))
        self.trace.append(w)

    def context(self):
        return 'PC=%06X A5=%06X SP=%06X' % (self.reg(UC_M68K_REG_PC), self.reg(A[5]), self.reg(A[7]))

    # ================================================================ OS traps (registers)

    def os_00(self, w): return self.fs_open(w, False)          # Open
    def os_01(self, w): return self.fs_close(w)                # Close
    def os_02(self, w): return self.fs_rw(w, False)            # Read
    def os_03(self, w): return self.fs_rw(w, True)             # Write
    def os_04(self, w): return self.fs_done(0)                 # Control
    def os_05(self, w): return self.fs_done(0)                 # Status
    def os_07(self, w): return self.fs_getvinfo(w)             # GetVolInfo
    def os_08(self, w): return self.fs_create(w)               # Create
    def os_09(self, w): return self.fs_delete(w)               # Delete
    def os_0A(self, w): return self.fs_open(w, True)           # OpenRF
    def os_0C(self, w): return self.fs_getfinfo(w)             # GetFileInfo
    def os_0D(self, w): return self.fs_setfinfo(w)             # SetFileInfo
    def os_10(self, w): return self.fs_done(0)                 # Allocate
    def os_11(self, w): return self.fs_geteof(w)               # GetEOF
    def os_12(self, w): return self.fs_seteof(w)               # SetEOF
    def os_13(self, w): return self.fs_done(0)                 # FlushVol
    def os_14(self, w): return self.fs_getvol(w)               # GetVol
    def os_15(self, w): return self.fs_done(0)                 # SetVol
    def os_17(self, w): return self.fs_done(0)                 # Eject
    def os_18(self, w): return self.fs_getfpos(w)              # GetFPos
    def os_44(self, w): return self.fs_setfpos(w)              # SetFPos
    def os_45(self, w): return self.fs_done(0)                 # FlushFile
    def os_60(self, w): return self.fs_hfs(w)                  # HFSDispatch

    def os_1A(self, w): self.setreg(A[0], self.r32(0x118)); self.setreg(D[0], 0)    # GetZone
    def os_1B(self, w): self.setreg(D[0], 0)                                         # SetZone
    def os_1E(self, w):                                        # NewPtr
        self.setreg(A[0], self.new_ptr(self.reg(D[0]))); self.setreg(D[0], 0); self.w16(0x220, 0)
    def os_1F(self, w):                                        # DisposPtr
        self.setreg(D[0], 0)
    def os_20(self, w): self.setreg(D[0], 0)                   # SetPtrSize (always fits: no)
    def os_21(self, w): self.setreg(D[0], self.ptrs.get(self.reg(A[0]), 0))    # GetPtrSize
    def os_22(self, w):                                        # NewHandle
        self.setreg(A[0], self.new_handle(self.reg(D[0]))); self.setreg(D[0], 0); self.w16(0x220, 0)
    def os_23(self, w):                                        # DisposHandle
        h = self.reg(A[0]); self.handles.pop(h, None); self.setreg(D[0], 0); self.w16(0x220, 0)
    def os_24(self, w):                                        # SetHandleSize
        self.set_handle_size(self.reg(A[0]), self.reg(D[0])); self.setreg(D[0], 0); self.w16(0x220, 0)
    def os_25(self, w):                                        # GetHandleSize
        h = self.reg(A[0]); self.setreg(D[0], self.handles[h][0] if h in self.handles else -109)
    def os_26(self, w): self.setreg(A[0], self.r32(0x118)); self.setreg(D[0], 0)   # HandleZone
    def os_27(self, w):                                        # ReallocHandle
        h = self.reg(A[0]); n = self.reg(D[0])
        b = self.blk_next; self.blk_next += n + 8; self.w32(h, b); self.handles[h] = [n, n, 0]
        self.block_owner[b] = h; self.setreg(D[0], 0)
    def os_28(self, w):                                        # RecoverHandle
        self.setreg(A[0], self.block_owner.get(self.reg(A[0]) & 0xFFFFFF, 0)); self.setreg(D[0], 0)
    def os_29(self, w): self.setreg(D[0], 0)                   # HLock
    def os_2A(self, w): self.setreg(D[0], 0)                   # HUnlock
    def os_2B(self, w): self.setreg(D[0], 0)                   # EmptyHandle
    def os_2C(self, w): pass                                   # InitApplZone
    def os_2D(self, w): pass                                   # SetApplLimit
    def os_2E(self, w):                                        # BlockMove
        n = self.reg(D[0])
        if n: self.w(self.reg(A[1]), self.r(self.reg(A[0]), n))
        self.setreg(D[0], 0)
    def os_32(self, w): self.setreg(D[0], 0)                   # FlushEvents
    def os_36(self, w): pass                                   # MoreMasters
    def os_19(self, w): self.setreg(D[0], 0)                   # InitQueue
    def os_1C(self, w): self.setreg(D[0], self.free_mem())     # FreeMem
    def os_1D(self, w): self.setreg(D[0], self.free_mem()); self.setreg(A[0], self.free_mem())  # MaxMem
    def os_40(self, w):                                        # ResrvMem
        self.setreg(D[0], 0)
    def os_46(self, w): pass                                   # GetTrapAddress: never used for real here
    def os_48(self, w): self.setreg(D[0], 0)                   # PurgeSpace
    def os_49(self, w): self.setreg(D[0], 0)                   # HPurge
    def os_4A(self, w): self.setreg(D[0], 0)                   # HNoPurge
    def os_4B(self, w): self.setreg(D[0], 0)                   # SetGrowZone
    def os_4C(self, w): self.setreg(D[0], self.free_mem())     # CompactMem
    def os_4D(self, w): self.setreg(D[0], 0)                   # PurgeMem
    def os_62(self, w): self.setreg(D[0], 0)                   # MaxApplZone ($A063)
    def os_63(self, w): self.setreg(D[0], 0)                   # MaxApplZone
    def os_64(self, w): self.setreg(D[0], 0)                   # MoveHHi
    def os_69(self, w): self.setreg(D[0], 0)                   # HGetState
    def os_6A(self, w): self.setreg(D[0], 0)                   # HSetState
    def os_75(self, w): pass                                   # TickCount via OS? (not used)
    def os_3C(self, w): self.setreg(D[0], 0)                   # CmpString... (unused)
    def os_51(self, w): self.setreg(D[0], 0)                   # ReadXPRam
    def os_55(self, w): self.setreg(D[0], 0)                   # StripAddress
    def os_3B(self, w):                                        # Delay
        self.ticks += self.reg(A[0]); self.setreg(D[0], self.ticks)
    def os_3A(self, w): self.setreg(D[0], 0)                   # PostEvent? not used
    def os_2F(self, w): self.setreg(D[0], 0)                   # PostEvent
    def os_30(self, w):                                        # OSEventAvail
        self.setreg(D[0], -1 & 0xFFFF)
    def os_31(self, w):                                        # GetOSEvent
        self.w(self.reg(A[0]), bytes(16)); self.setreg(D[0], 0xFFFF)
    def os_38(self, w):                                        # WriteParam
        self.setreg(D[0], 0)
    def os_39(self, w): self.setreg(D[0], 0)                   # ReadDateTime
    def os_3D(self, w): self.setreg(D[0], 0)                   # DrvrInstall
    def os_3E(self, w): self.setreg(D[0], 0)                   # DrvrRemove
    def os_2C_(self, w): pass

    # -------- File Manager
    def fs_done(self, err):
        a0 = self.reg(A[0])
        self.w16(a0 + 16, err)
        self.setreg(D[0], err & 0xFFFF if err >= 0 else err)
        return None

    def pb_name(self):
        a0 = self.reg(A[0])
        return self.pstr(self.r32(a0 + 18))

    def pb_path(self, hfs_dir=None):
        a0 = self.reg(A[0])
        name = self.pb_name()
        dirid = 2
        vref = self.r16s(a0 + 22)
        if hfs_dir is not None:
            dirid = hfs_dir or (self.wd_dir(vref))
        else:
            dirid = self.wd_dir(vref)
        return self.vol.resolve(name, dirid)

    def wd_dir(self, vref):
        """working-directory refNums: 0 / the volume = the current directory"""
        if vref in (0, VREF, 1):
            return self.cur_dir
        return self.wds.get(vref, self.cur_dir) if hasattr(self, 'wds') else self.cur_dir

    def fs_open(self, w, rsrc_fork):
        a0 = self.reg(A[0])
        hfs = w & 0x0200
        path = self.pb_path(self.r32(a0 + 48) if hfs else None)
        if rsrc_fork:
            if os.path.isfile(path) and not os.path.exists(path + '.rsrc'):
                open(path + '.rsrc', 'wb').close()   # every file has a resource fork, maybe empty
            path = path + '.rsrc'
        if not os.path.isfile(path):
            if self.verbose: print('    open failed:', path)
            return self.fs_done(-43)
        ref = self.next_ref
        self.next_ref += 2
        perm = self.r8(a0 + 27)
        self.fcbs[ref] = [path, 0, bytearray(open(path, 'rb').read()), True, False]
        self.w16(a0 + 24, ref)
        if self.verbose: print('    open', path, '->', ref)
        return self.fs_done(0)

    def fs_close(self, w):
        a0 = self.reg(A[0])
        ref = self.r16(a0 + 24)
        f = self.fcbs.pop(ref, None)
        if f is None:
            return self.fs_done(-51)
        if f[4]:
            open(f[0], 'wb').write(f[2])
        return self.fs_done(0)

    def fcb(self):
        return self.fcbs.get(self.r16(self.reg(A[0]) + 24))

    def position(self, a0, f):
        mode = self.r16(a0 + 44) & 3
        off = self.r32s(a0 + 46)
        return [f[1], off, len(f[2]) + off, f[1] + off][mode]

    def fs_rw(self, w, write):
        a0 = self.reg(A[0])
        f = self.fcb()
        if f is None:
            return self.fs_done(-51)
        pos = self.position(a0, f)
        buf, cnt = self.r32(a0 + 32), self.r32(a0 + 36)
        err = 0
        if write:
            data = self.r(buf, cnt)
            if pos > len(f[2]):
                f[2].extend(bytes(pos - len(f[2])))
            f[2][pos:pos + cnt] = data
            f[4] = True
        else:
            mode = self.r16(a0 + 44)
            chunk = bytes(f[2][pos:pos + cnt])
            if mode & 0x80:                          # newline mode
                nl = (mode >> 8) & 0xFF
                k = chunk.find(bytes([nl]))
                if k >= 0:
                    chunk = chunk[:k + 1]
            self.w(buf, chunk)
            if len(chunk) < cnt and not (mode & 0x80 and chunk.endswith(bytes([(mode >> 8) & 0xFF]))):
                err = -39
            cnt = len(chunk)
        f[1] = pos + cnt
        self.w32(a0 + 40, cnt)
        self.w32(a0 + 46, f[1])
        return self.fs_done(err)

    def fs_geteof(self, w):
        f = self.fcb()
        if f is None: return self.fs_done(-51)
        self.w32(self.reg(A[0]) + 28, len(f[2])); return self.fs_done(0)

    def fs_seteof(self, w):
        f = self.fcb()
        if f is None: return self.fs_done(-51)
        n = self.r32(self.reg(A[0]) + 28)
        if n < len(f[2]): del f[2][n:]
        else: f[2].extend(bytes(n - len(f[2])))
        f[4] = True
        return self.fs_done(0)

    def fs_getfpos(self, w):
        f = self.fcb()
        if f is None: return self.fs_done(-51)
        self.w32(self.reg(A[0]) + 46, f[1]); return self.fs_done(0)

    def fs_setfpos(self, w):
        a0 = self.reg(A[0]); f = self.fcb()
        if f is None: return self.fs_done(-51)
        f[1] = self.position(a0, f); self.w32(a0 + 46, f[1])
        return self.fs_done(0 if f[1] <= len(f[2]) else -39)

    def fs_create(self, w):
        a0 = self.reg(A[0])
        path = self.pb_path(self.r32(a0 + 48) if w & 0x0200 else None)
        if os.path.exists(path):
            return self.fs_done(-48)
        open(path, 'wb').close()
        self.vol.meta[path] = [b'????', b'????']
        self.vol.save_meta()
        if self.verbose: print('    create', path)
        return self.fs_done(0)

    def fs_delete(self, w):
        a0 = self.reg(A[0])
        path = self.pb_path(self.r32(a0 + 48) if w & 0x0200 else None)
        if not os.path.exists(path):
            return self.fs_done(-43)
        os.remove(path)
        return self.fs_done(0)

    def fs_getfinfo(self, w):
        a0 = self.reg(A[0])
        idx = self.r16s(a0 + 28)
        hfs = w & 0x0200
        if idx > 0:
            d = self.vol.dirs.get(self.r32(a0 + 48) if hfs else self.cur_dir, self.vol.root)
            files = sorted(e for e in os.listdir(d) if not e.startswith('.') and os.path.isfile(os.path.join(d, e)))
            if idx > len(files):
                return self.fs_done(-43)
            path = os.path.join(d, files[idx - 1])
            np = self.r32(a0 + 18)
            if np:
                nm = files[idx - 1].encode('mac_roman')
                self.w(np, bytes([len(nm)]) + nm)
        else:
            path = self.pb_path(self.r32(a0 + 48) if hfs else None)
        if self.verbose: print('    getfinfo %r vref %d dir %d -> %s %s' % (self.pb_name(), self.r16s(a0 + 22), self.r32(a0 + 48) if hfs else -1, path, os.path.isfile(path)))
        if not os.path.isfile(path):
            return self.fs_done(-43)
        t, c = self.vol.meta.get(path, [b'TEXT', b'????'])
        size = os.path.getsize(path)
        rsize = os.path.getsize(path + '.rsrc') if os.path.exists(path + '.rsrc') else 0
        self.w8(a0 + 30, 0)
        self.w(a0 + 32, t + c + bytes(8))
        self.w32(a0 + 48, 1000 + abs(hash(path)) % 10000)
        self.w16(a0 + 52, 0)
        self.w32(a0 + 54, size); self.w32(a0 + 58, (size + 511) & ~511)
        self.w16(a0 + 62, 0)
        self.w32(a0 + 64, rsize); self.w32(a0 + 68, (rsize + 511) & ~511)
        self.w32(a0 + 72, 0xA0000000); self.w32(a0 + 76, 0xA0000000)
        return self.fs_done(0)

    def fs_setfinfo(self, w):
        a0 = self.reg(A[0])
        path = self.pb_path(self.r32(a0 + 48) if w & 0x0200 else None)
        if not os.path.isfile(path):
            return self.fs_done(-43)
        self.vol.meta[path] = [self.r(a0 + 32, 4), self.r(a0 + 36, 4)]
        self.vol.save_meta()
        return self.fs_done(0)

    def fs_getvinfo(self, w):
        a0 = self.reg(A[0])
        idx = self.r16s(a0 + 28)
        if idx > 1:
            return self.fs_done(-35)             # nsvErr: there is one volume
        if idx == 0 and self.r16s(a0 + 22) not in (0, VREF) and self.r16s(a0 + 22) not in getattr(self, 'wds', {}):
            return self.fs_done(-35)
        np = self.r32(a0 + 18)
        if np:
            self.w(np, bytes([len(self.vol.name)]) + self.vol.name)
        self.w16(a0 + 22, VREF & 0xFFFF)
        self.w32(a0 + 30, 0xA0000000)
        self.w32(a0 + 34, 0xA0000000)
        self.w16(a0 + 38, 0)
        self.w16(a0 + 40, len(os.listdir(self.vol.root)))
        self.w16(a0 + 42, 0)
        self.w16(a0 + 44, 1600)
        self.w32(a0 + 46, 512)
        self.w32(a0 + 50, 512)
        self.w16(a0 + 54, 0)
        self.w32(a0 + 56, 1000)
        self.w16(a0 + 60, 1500)
        if w & 0x0200:                       # HGetVInfo: more fields
            self.w32(a0 + 64, 0)
        return self.fs_done(0)

    def fs_getvol(self, w):
        a0 = self.reg(A[0])
        np = self.r32(a0 + 18)
        if np:
            self.w(np, bytes([len(self.vol.name)]) + self.vol.name)
        self.w16(a0 + 22, VREF & 0xFFFF)
        if w & 0x0200:
            self.w32(a0 + 48, self.cur_dir)
        return self.fs_done(0)

    def fs_hfs(self, w):
        sel = self.reg(D[0]) & 0xFFFF
        a0 = self.reg(A[0])
        if self.verbose: print('    HFS sel %d name %r vref %d dir %d idx %d' % (sel, self.pb_name(), self.r16s(a0 + 22), self.r32(a0 + 48), self.r16s(a0 + 28)))
        if sel == 1:                             # OpenWD
            if not hasattr(self, 'wds'): self.wds = {}
            # directory 0: relative to the working directory in ioVRefNum (a header in
            # Includes/ that #includes another opens a WD on Includes/ first)
            dirid = self.r32(a0 + 48) or self.wd_dir(self.r16s(a0 + 22))
            name = self.pb_name()
            if name:
                dirid = self.vol.dir_id(self.vol.resolve(name, dirid))
            ref = -32000 + len(self.wds)
            self.wds[ref] = dirid
            self.w16(a0 + 22, ref & 0xFFFF)
            return self.fs_done(0)
        if sel == 2:                             # CloseWD
            return self.fs_done(0)
        if sel == 7:                             # GetWDInfo
            vref = self.r16s(a0 + 22)
            self.w16(a0 + 32, VREF & 0xFFFF)
            self.w32(a0 + 48, self.wd_dir(vref))
            self.w32(a0 + 28, 0)
            return self.fs_done(0)
        if sel == 9:                             # GetCatInfo
            idx = self.r16s(a0 + 28)
            dirid = self.r32(a0 + 48) or self.wd_dir(self.r16s(a0 + 22))
            if idx < 0:
                path = self.vol.dirs.get(dirid, self.vol.root)
            elif idx > 0:
                d = self.vol.dirs.get(dirid, self.vol.root)
                ents = sorted(e for e in os.listdir(d) if not e.startswith('.') and not e.endswith('.rsrc'))
                if idx > len(ents): return self.fs_done(-43)
                path = os.path.join(d, ents[idx - 1])
            else:
                path = self.vol.resolve(self.pb_name(), dirid)
            if not os.path.exists(path): return self.fs_done(-43)
            np = self.r32(a0 + 18)
            if np and idx != 0:
                nm = os.path.basename(path).encode('mac_roman') if path != self.vol.root else self.vol.name
                self.w(np, bytes([len(nm)]) + nm)
            if os.path.isdir(path):
                self.w8(a0 + 30, 0x10)
                self.w32(a0 + 48, self.vol.dir_id(path))
                self.w16(a0 + 52, len(os.listdir(path)))
                parent = os.path.dirname(path)
                self.w32(a0 + 100, self.vol.dir_id(parent) if path != self.vol.root else 1)
            else:
                self.w8(a0 + 30, 0)
                t, c = self.vol.meta.get(path, [b'TEXT', b'????'])
                self.w(a0 + 32, t + c + bytes(8))
                self.w32(a0 + 48, 1000 + abs(hash(path)) % 10000)
                size = os.path.getsize(path)
                self.w32(a0 + 54, size); self.w32(a0 + 58, (size + 511) & ~511)
                self.w32(a0 + 100, self.vol.dir_id(os.path.dirname(path)))
            return self.fs_done(0)
        if sel == 10:                            # SetCatInfo
            return self.fs_done(0)
        raise StopRun('HFSDispatch selector %d not implemented; %s' % (sel, self.context()))

    # ================================================================ Toolbox traps (Pascal stack)
    #
    # SIG: name -> (argument sizes in Pascal order, result size). w = a 2-byte
    # argument (INTEGER, CHAR, BOOLEAN), l = a 4-byte one (LONGINT, pointer, VAR,
    # Point). A handler t_Name(*args) returns the result; without one the call
    # is a no-op that returns 0. raw_Name handlers do their own stack work.

    SIG = {
        'AddResMenu': ('ll', 0), 'AddResource': ('llwl', 0), 'Alert': ('wl', 2), 'AppendMenu': ('ll', 0),
        'BackPat': ('l', 0), 'BeginUpDate': ('l', 0), 'Button': ('', 2), 'CautionAlert': ('wl', 2),
        'ChangedResource': ('l', 0), 'CharWidth': ('w', 2), 'CheckItem': ('lww', 0), 'ClipRect': ('l', 0),
        'CloseDialog': ('l', 0), 'ClosePort': ('l', 0), 'CloseResFile': ('w', 0), 'CloseWindow': ('l', 0),
        'CopyBits': ('llllwl', 0), 'CopyRgn': ('ll', 0), 'CountMItems': ('l', 2), 'CountResources': ('l', 2),
        'CountTypes': ('', 2), 'CreateResFile': ('l', 0), 'CurResFile': ('', 2), 'DetachResource': ('l', 0),
        'DialogSelect': ('lll', 2), 'DiffRgn': ('lll', 0), 'DisableItem': ('lw', 0), 'DisposControl': ('l', 0),
        'DisposDialog': ('l', 0), 'DisposMenu': ('l', 0), 'DisposRgn': ('l', 0), 'DisposWindow': ('l', 0),
        'DragWindow': ('lll', 0), 'DrawChar': ('w', 0), 'DrawControls': ('l', 0), 'DrawDialog': ('l', 0),
        'DrawMenuBar': ('', 0), 'DrawPicture': ('ll', 0), 'DrawString': ('l', 0), 'DrawText': ('lww', 0),
        'EnableItem': ('lw', 0), 'EndUpDate': ('l', 0), 'EraseRect': ('l', 0), 'EraseRgn': ('l', 0),
        'EventAvail': ('wl', 2), 'FindControl': ('lll', 2), 'FindWindow': ('ll', 2), 'FrameRect': ('l', 0),
        'FrontWindow': ('', 4), 'Get1Resource': ('lw', 4), 'GetAppParms': ('lll', 0), 'GetClip': ('l', 0),
        'GetCursor': ('w', 4), 'GetDItem': ('lwlll', 0), 'GetFNum': ('ll', 0), 'GetFontInfo': ('l', 0),
        'GetIText': ('ll', 0), 'GetIndResource': ('lw', 4), 'GetIndType': ('lw', 0), 'GetItem': ('lwl', 0),
        'GetItmMark': ('lwl', 0), 'GetMHandle': ('w', 4), 'GetMouse': ('l', 0), 'GetNamedResource': ('ll', 4),
        'GetNewControl': ('wl', 4), 'GetNewDialog': ('wll', 4), 'GetNewWindow': ('wll', 4),
        'GetNextEvent': ('wl', 2), 'GetPenState': ('l', 0), 'GetPort': ('l', 0), 'GetRMenu': ('w', 4),
        'GetResAttrs': ('l', 2), 'GetResInfo': ('llll', 0), 'GetResource': ('lw', 4), 'GetWMgrPort': ('l', 0),
        'GetWRefCon': ('l', 4), 'GetWTitle': ('ll', 0), 'GlobalToLocal': ('l', 0), 'HideCursor': ('', 0),
        'HideWindow': ('l', 0), 'HiliteControl': ('lw', 0), 'HiliteMenu': ('w', 0), 'HomeResFile': ('l', 2),
        'InitCursor': ('', 0), 'InitDialogs': ('l', 0), 'InitFonts': ('', 0), 'InitGraf': ('l', 0),
        'InitMenus': ('', 0), 'InitWindows': ('', 0), 'InsertMenu': ('lw', 0), 'InvalRect': ('l', 0),
        'InverRect': ('l', 0), 'IsDialogEvent': ('l', 2), 'LoadResource': ('l', 0), 'LocalToGlobal': ('l', 0),
        'MenuKey': ('w', 4), 'MenuSelect': ('l', 4), 'ModalDialog': ('ll', 0), 'MoveTo': ('ww', 0),
        'MoveWindow': ('lwww', 0), 'NewMenu': ('wl', 4), 'NewRgn': ('', 4),
        'NewWindow': ('lllwwlwl', 4), 'NoteAlert': ('wl', 2), 'ObscureCursor': ('', 0), 'OffSetRect': ('lww', 0),
        'OpenDeskAcc': ('l', 2), 'OpenPort': ('l', 0), 'OpenResFile': ('l', 2), 'PaintRect': ('l', 0),
        'PaintRgn': ('l', 0), 'ParamText': ('llll', 0), 'PenMode': ('w', 0), 'PenNormal': ('', 0),
        'PenPat': ('l', 0), 'PenSize': ('ww', 0), 'PicComment': ('wwl', 0), 'PortSize': ('ww', 0),
        'RectRgn': ('ll', 0), 'ReleaseResource': ('l', 0), 'ResError': ('', 2), 'RmveResource': ('l', 0),
        'ScrollRect': ('lwwl', 0), 'SectRect': ('lll', 2), 'SelIText': ('lwww', 0), 'SelectWindow': ('l', 0),
        'SendBehind': ('ll', 0), 'SetCTitle': ('ll', 0), 'SetClip': ('l', 0), 'SetCtlValue': ('lw', 0),
        'SetCursor': ('l', 0), 'SetDItem': ('lwwll', 0), 'SetIText': ('ll', 0), 'SetItem': ('lwl', 0),
        'SetPenState': ('l', 0), 'SetPort': ('l', 0), 'SetPt': ('lww', 0), 'SetRect': ('lwwww', 0),
        'SetResAttrs': ('lw', 0), 'SetResLoad': ('w', 0), 'SetWRefCon': ('ll', 0), 'SetWTitle': ('ll', 0),
        'ShowControl': ('l', 0), 'ShowCursor': ('', 0), 'ShowWindow': ('l', 0), 'SizeRsrc': ('l', 4),
        'SizeWindow': ('lwww', 0), 'StillDown': ('', 2), 'StopAlert': ('wl', 2), 'StringWidth': ('l', 2),
        'SysBeep': ('w', 0), 'SysEdit': ('w', 2), 'SystemClick': ('ll', 0), 'SystemEvent': ('l', 2),
        'SystemTask': ('', 0), 'TEActivate': ('l', 0), 'TECalText': ('l', 0), 'TEDeactivate': ('l', 0),
        'TEDispose': ('l', 0), 'TEIdle': ('l', 0), 'TEInit': ('', 0), 'TEInsert': ('lll', 0), 'TEKey': ('wl', 0),
        'TENew': ('ll', 4), 'TEScroll': ('wwl', 0), 'TESetSelect': ('lll', 0), 'TESetText': ('lll', 0),
        'TEUpdate': ('ll', 0), 'TextBox': ('lllw', 0), 'TextFace': ('w', 0), 'TextFont': ('w', 0),
        'TextMode': ('w', 0), 'TextSize': ('w', 0), 'TextWidth': ('lww', 2), 'TickCount': ('', 4),
        'TrackControl': ('lll', 2), 'TrackGoAway': ('ll', 2), 'UnLoadSeg': ('l', 0), 'UpdateResFile': ('w', 0),
        'UseResFile': ('w', 0), 'ValidRect': ('l', 0), 'WaitMouseUp': ('', 2), 'WriteResource': ('l', 0),
        'ChangedResData': ('l', 0),
        'BitTst': ('ll', 2), 'BitSet': ('ll', 0), 'BitClr': ('ll', 0), 'HiWord': ('l', 2), 'LoWord': ('l', 2),
        'FlashMenuBar': ('w', 0), 'SetMFlash': ('w', 0), 'DeleteMenu': ('w', 0), 'ClearMenuBar': ('', 0),
        'Secs2Date': None, 'StdText': ('wll', 0),
        'FixRatio': ('ww', 4), 'FixMul': ('ll', 4), 'FixRound': ('l', 2),
    }

    def toolbox(self, n, pc):
        name = self.names.get(0xA800 | n, '')[1:]
        raw = getattr(self, 'raw_' + name, None)
        if raw is not None:
            return raw()
        sig = self.SIG.get(name)
        if sig is None:
            raise StopRun('Toolbox trap $%04X _%s not implemented; %s' % (0xA800 | n, name or '?', self.context()))
        args_spec, rsize = sig
        vals = []
        for c in reversed(args_spec):
            vals.append(self.popl() if c == 'l' else self.popw())
        vals.reverse()
        h = getattr(self, 't_' + name, None)
        v = h(*vals) if h else 0
        if rsize:
            self.result(v or 0, rsize)
        return None

    # -------- Segment Loader (raw: re-executes the jump-table entry)
    def raw_LoadSeg(self):
        seg = self.popw()
        h = self.get_resource(b'CODE', seg, only=self.app_ref)
        if not h:
            raise StopRun('CODE %d missing' % seg)
        base = self.r32(h) & 0xFFFFFF
        size = self.handles[h][0]
        if seg not in self.seg_addr:
            self.seg_addr[seg] = base
            self.watch_code(base, base + size)
        first, count = struct.unpack('>HH', self.r(base, 4))
        for k in range(count):
            e = self.a5 + self.jt_off + first + 8 * k
            off = self.r16(e)
            self.w(e, struct.pack('>HHI', seg, 0x4EF9, base + 4 + off))
            self.mu.ctl_remove_cache(e, e + 8)       # Unicorn would run the old entry
        return self.reg(UC_M68K_REG_PC) - 4

    def raw_ExitToShell(self):
        self.stop_reason = 'exited'
        self.mu.emu_stop()
        return EXIT_ADDR

    def raw_Launch(self):
        raise StopRun('Launch of %r (transfer to another application)' % self.pstr(self.r32(self.reg(A[0]))))

    # -------- Resource Manager
    def t_GetResource(self, t, rid):
        h = self.get_resource(struct.pack('>I', t), self.s16(rid))
        self.w16(0xA60, 0 if h else -192)
        return h
    def t_Get1Resource(self, t, rid):
        h = self.get_resource(struct.pack('>I', t), self.s16(rid), only=self.cur_res)
        self.w16(0xA60, 0 if h else -192)
        return h
    def t_GetNamedResource(self, t, np):
        h = self.get_resource(struct.pack('>I', t), name=self.pstr(np))
        self.w16(0xA60, 0 if h else -192)
        return h
    def t_HomeResFile(self, h): return self.handle_res.get(h, (self.app_ref,))[0]
    def t_CurResFile(self): return self.cur_res
    def t_UseResFile(self, ref):
        ref = self.s16(ref)
        if ref in self.resfiles: self.cur_res = ref
        elif ref == 0: self.cur_res = self.res_chain[-1]
    def t_ResError(self): return self.r16(0xA60)
    def t_SizeRsrc(self, h): return self.handles.get(h, [0])[0]
    def t_CountResources(self, t):
        t = struct.pack('>I', t)
        return len({i for ref in self.res_chain for (tt, i) in self.resfiles[ref] if tt == t})
    def t_GetIndResource(self, t, idx):
        t = struct.pack('>I', t)
        ids = sorted({i for ref in self.res_chain for (tt, i) in self.resfiles[ref] if tt == t})
        return self.get_resource(t, ids[idx - 1]) if 0 < idx <= len(ids) else 0
    def t_GetResInfo(self, h, idp, tp, np):
        ref, t, i = self.handle_res.get(h, (0, b'????', 0))
        if idp: self.w16(idp, i)
        if tp: self.w(tp, t)
        if np:
            nm = self.resfiles.get(ref, {}).get((t, i), [0, None])[1] or b''
            self.w(np, bytes([len(nm)]) + nm)
    def t_OpenResFile(self, np):
        path = self.vol.resolve(self.pstr(np), self.cur_dir) + '.rsrc'
        if not os.path.exists(path):
            self.w16(0xA60, -193 & 0xFFFF); return 0xFFFF
        for ref, pth in getattr(self, 'res_paths', {}).items():
            if pth == path and ref in self.res_chain:
                self.cur_res = ref; self.w16(0xA60, 0); return ref
        ref = self.open_resource_data(open(path, 'rb').read(), path, path)
        self.cur_res = ref
        self.w16(0xA60, 0)
        return ref
    def t_CreateResFile(self, np):
        base = self.vol.resolve(self.pstr(np), self.cur_dir)
        if not os.path.exists(base):
            open(base, 'wb').close()
        if not os.path.exists(base + '.rsrc'):
            open(base + '.rsrc', 'wb').write(build_resource_fork({}))
        self.w16(0xA60, 0)
    def t_CloseResFile(self, ref):
        ref = self.s16(ref)
        self.flush_resfile(ref)
        if ref in self.res_chain and ref != self.app_ref:
            self.res_chain.remove(ref)
            if self.cur_res == ref:
                self.cur_res = self.res_chain[0]
    def t_UpdateResFile(self, ref): self.flush_resfile(self.s16(ref))
    def t_AddResource(self, h, t, rid, np):
        t = struct.pack('>I', t); rid = self.s16(rid)
        name = self.pstr(np) if np else None
        if name == b'': name = None
        data = self.r(self.r32(h) & 0xFFFFFF, self.handles[h][0]) if h in self.handles else b''
        self.resfiles[self.cur_res][(t, rid)] = [0, name, data]
        self.res_handles[(self.cur_res, t, rid)] = h
        self.handle_res[h] = (self.cur_res, t, rid)
        self.w16(0xA60, 0)
    def t_SetResAttrs(self, h, attrs):
        key = self.handle_res.get(h)
        if key: self.resfiles[key[0]][(key[1], key[2])][0] = attrs & 0xFF
    def t_GetResAttrs(self, h):
        key = self.handle_res.get(h)
        return self.resfiles[key[0]][(key[1], key[2])][0] if key else 0
    def t_RmveResource(self, h):
        key = self.handle_res.pop(h, None)
        if key:
            self.resfiles[key[0]].pop((key[1], key[2]), None)
            self.res_handles.pop(key, None)
    def t_ChangedResource(self, h): pass
    def t_ChangedResData(self, h): pass
    def t_WriteResource(self, h): pass
    def t_DetachResource(self, h):
        key = self.handle_res.pop(h, None)
        if key: self.res_handles.pop(key, None)

    # -------- QuickDraw: stubs; text collected
    def t_InitGraf(self, p):
        self.qd_thePort = p
        sb = p - 116                             # screenBits
        self.w32(sb, SCREEN); self.w16(sb + 4, 64); self.w(sb + 6, struct.pack('>hhhh', 0, 0, 342, 512))
        self.port = self.new_ptr(108)
        self.w(self.port + 16, struct.pack('>hhhh', 0, 0, 342, 512))
        self.w32(p, self.port)
    def t_OpenPort(self, p):
        self.w(p + 16, struct.pack('>hhhh', 0, 0, 342, 512)); self.port = p
        self.w32(self.qd_thePort, p)
    def t_SetPort(self, p):
        self.port = p
        self.w32(self.qd_thePort, p)
    def t_GetPort(self, vp): self.w32(vp, self.port)
    def t_GetWMgrPort(self, vp): self.w32(vp, self.port)
    def t_DrawString(self, s): self.output.append(self.pstr(s))
    def t_DrawChar(self, c): self.output.append(bytes([c & 0xFF]))
    def t_DrawText(self, buf, first, n): self.output.append(self.r(buf + first, n))
    def t_StringWidth(self, s): return 6 * self.r8(s)
    def t_CharWidth(self, c): return 6
    def t_TextWidth(self, buf, first, n): return 6 * n
    def t_GetFontInfo(self, p): self.w(p, struct.pack('>hhhh', 9, 2, 6, 2))
    def t_GetFNum(self, np, vp): self.w16(vp, 0)
    def t_SetRect(self, p, l, t, r, b): self.w(p, struct.pack('>HHHH', t & 0xFFFF, l & 0xFFFF, b & 0xFFFF, r & 0xFFFF))
    def t_OffSetRect(self, p, dh, dv):
        t, l, b, r = struct.unpack('>hhhh', self.r(p, 8)); dh, dv = self.s16(dh), self.s16(dv)
        self.w(p, struct.pack('>HHHH', (t + dv) & 0xFFFF, (l + dh) & 0xFFFF, (b + dv) & 0xFFFF, (r + dh) & 0xFFFF))
    def t_SetPt(self, p, h, v): self.w(p, struct.pack('>HH', v & 0xFFFF, h & 0xFFFF))
    def t_SectRect(self, a, b, c):
        t1, l1, b1, r1 = struct.unpack('>hhhh', self.r(a, 8)); t2, l2, b2, r2 = struct.unpack('>hhhh', self.r(b, 8))
        t, l, bb, rr = max(t1, t2), max(l1, l2), min(b1, b2), min(r1, r2)
        if t >= bb or l >= rr:
            self.w(c, bytes(8)); return 0
        self.w(c, struct.pack('>hhhh', t, l, bb, rr)); return 0x0100
    def t_NewRgn(self): return self.new_handle(struct.pack('>Hhhhh', 10, 0, 0, 0, 0))
    def t_GetPenState(self, p): self.w(p, bytes(18))
    def t_GetClip(self, r): pass

    # -------- windows and controls
    def t_NewWindow(self, st, bounds, title, vis, proc, behind, goaway, refcon):
        if not st: st = self.new_ptr(156)
        self.w(st + 16, struct.pack('>hhhh', 0, 0, 300, 480))
        self.window = st
        self.output.append(b'[window ' + self.pstr(title) + b']\n')
        return st
    def t_GetNewWindow(self, wid, st, behind):
        if not st: st = self.new_ptr(156)
        self.w(st + 16, struct.pack('>hhhh', 0, 0, 300, 480))
        self.window = st
        return st
    def t_FrontWindow(self): return getattr(self, 'window', 0)
    def t_GetWRefCon(self, w): return 0
    def t_FindWindow(self, pt, vw): self.w32(vw, 0); return 0
    def t_GetNewControl(self, cid, w): return self.new_handle(0x40)
    def t_FindControl(self, pt, w, vc): self.w32(vc, 0); return 0

    # -------- menus
    def t_GetRMenu(self, mid):
        return self.get_resource(b'MENU', self.s16(mid)) or self.new_handle(64)
    def t_NewMenu(self, mid, title): return self.new_handle(64)
    def t_GetMHandle(self, mid): return self.get_resource(b'MENU', self.s16(mid))
    def t_CountMItems(self, menu):
        if not menu or menu not in self.handles: return 0
        b = self.r(self.r32(menu) & 0xFFFFFF, self.handles[menu][0])
        p = 15 + b[14]; n = 0
        while p < len(b) and b[p]:
            p += b[p] + 5; n += 1
        return n
    def t_MenuSelect(self, pt): return 0
    def t_MenuKey(self, ch): return 0
    def t_GetItem(self, menu, item, sp): self.w8(sp, 0)
    def t_GetItmMark(self, menu, item, mp): self.w16(mp, 0)

    # -------- events
    max_idle = 2000
    def t_GetNextEvent(self, mask, ev):
        self.idle += 1
        self.ticks += 1
        self.w32(0x16A, self.ticks)
        if self.idle > self.max_idle:
            raise StopRun('idle: the application is waiting for input')
        if self.events:
            self.w(ev, self.events.pop(0)); return 0x0100
        self.w(ev, struct.pack('>HIIIH', 0, 0, self.ticks, 0, 0)); return 0
    def t_EventAvail(self, mask, ev): self.w(ev, bytes(16)); return 0
    def t_TickCount(self):
        self.ticks += 1; self.w32(0x16A, self.ticks); return self.ticks
    def t_GetMouse(self, p): self.w32(p, 0)
    def t_SystemEvent(self, ev): return 0
    def t_IsDialogEvent(self, ev): return 0
    def t_DialogSelect(self, ev, vd, vi): return 0
    def t_SysEdit(self, cmd): return 0

    # -------- dialogs and alerts
    def t_GetNewDialog(self, did, st, behind):
        if not st: st = self.new_ptr(170)
        self.w(st + 16, struct.pack('>hhhh', 0, 0, 200, 400))
        self.dialog_id = self.s16(did)
        return st
    def t_GetDItem(self, dlg, item, vt, vh, vbox):
        self.w16(vt, 0); self.w32(vh, self.new_handle(16)); self.w(vbox, bytes(8))
    def t_GetIText(self, h, sp): self.w8(sp, 0)
    def t_SetIText(self, h, s): self.output.append(b'[text] ' + self.pstr(s) + b'\n')
    def t_ModalDialog(self, filt, vi):
        raise StopRun('ModalDialog (dialog %s) needs a user; %s' % (getattr(self, 'dialog_id', '?'), self.context()))
    def t_ParamText(self, a, b, c, d): self.param_text = [self.pstr(x) for x in (a, b, c, d)]
    def alert(self, kind, aid):
        aid = self.s16(aid)
        text = b''
        ah = self.get_resource(b'ALRT', aid)
        if ah:
            dh = self.get_resource(b'DITL', self.r16s((self.r32(ah) & 0xFFFFFF) + 8))
            if dh:
                b = self.r(self.r32(dh) & 0xFFFFFF, self.handles[dh][0])
                c = struct.unpack('>h', b[:2])[0] + 1; p = 2
                for _ in range(c):
                    ln = b[p + 13]
                    if b[p + 12] & 0x7F == 8: text += b[p + 14:p + 14 + ln] + b' '
                    p += 14 + ln + (ln & 1)
        for i, s in enumerate(getattr(self, 'param_text', [b''] * 4)):
            text = text.replace(b'^%d' % i, s)
        self.output.append(b'[%s %d] %s\n' % (kind.encode(), aid, text))
        return 1
    def t_Alert(self, aid, f): return self.alert('Alert', aid)
    def t_StopAlert(self, aid, f): return self.alert('StopAlert', aid)
    def t_NoteAlert(self, aid, f): return self.alert('NoteAlert', aid)
    def t_CautionAlert(self, aid, f): return self.alert('CautionAlert', aid)

    # -------- TextEdit
    def t_TENew(self, dest, view):
        te = self.new_handle(0x68 + 64)
        self.w32((self.r32(te) & 0xFFFFFF) + 0x3E, self.new_handle(b''))
        return te
    def t_TEInsert(self, t, n, te): self.output.append(self.r(t, n))
    def t_TEKey(self, ch, te): self.output.append(bytes([ch & 0xFF]))
    def t_TextBox(self, t, n, box, just): self.output.append(self.r(t, n) + b'\n')

    # -------- utilities
    def t_BitTst(self, p, bit): return 0x0100 if self.r8(p + bit // 8) & (0x80 >> (bit % 8)) else 0
    def t_BitSet(self, p, bit): a = p + bit // 8; self.w8(a, self.r8(a) | (0x80 >> (bit % 8)))
    def t_BitClr(self, p, bit): a = p + bit // 8; self.w8(a, self.r8(a) & ~(0x80 >> (bit % 8)))
    def t_FixRatio(self, n, d):
        n, d = self.s16(n), self.s16(d)
        return 0x7FFFFFFF if d == 0 else int(n * 65536 / d) & 0xFFFFFFFF
    def t_FixMul(self, a, b):
        a = a - (1 << 32) if a & 0x80000000 else a
        b = b - (1 << 32) if b & 0x80000000 else b
        return (a * b >> 16) & 0xFFFFFFFF
    def t_FixRound(self, x):
        x = x - (1 << 32) if x & 0x80000000 else x
        return ((x + 0x8000) >> 16) & 0xFFFF
    def t_HiWord(self, x): return x >> 16
    def t_LoWord(self, x): return x & 0xFFFF
    def t_GetAppParms(self, np, rp, pp):
        nm = self.app_name; self.w(np, bytes([len(nm)]) + nm); self.w16(rp, self.app_ref)
        self.w32(pp, self.r32(0xAEC))
    def s16(self, v): return v - 0x10000 if v & 0x8000 else v

    # register-based utilities in the Toolbox range
    def raw_PtrAndHand(self):
        h, n = self.reg(A[1]), self.reg(D[0])
        old = self.handles[h][0]; self.set_handle_size(h, old + n)
        self.w((self.r32(h) & 0xFFFFFF) + old, self.r(self.reg(A[0]), n)); self.setreg(D[0], 0)
    def raw_PtrToHand(self):
        self.setreg(A[0], self.new_handle(self.r(self.reg(A[0]), self.reg(D[0])))); self.setreg(D[0], 0)
    def raw_PtrToXHand(self):
        h = self.reg(A[1]); n = self.reg(D[0]); self.set_handle_size(h, n)
        self.w(self.r32(h) & 0xFFFFFF, self.r(self.reg(A[0]), n)); self.setreg(A[0], h); self.setreg(D[0], 0)
    def raw_HandToHand(self):
        h = self.reg(A[0])
        self.setreg(A[0], self.new_handle(self.r(self.r32(h) & 0xFFFFFF, self.handles[h][0]))); self.setreg(D[0], 0)
    def raw_HandAndHand(self):
        a, b = self.reg(A[0]), self.reg(A[1]); na, nb = self.handles[a][0], self.handles[b][0]
        self.set_handle_size(b, na + nb)
        self.w((self.r32(b) & 0xFFFFFF) + nb, self.r(self.r32(a) & 0xFFFFFF, na)); self.setreg(D[0], 0)

    # -------- packages
    sf_queue = ()
    stop_at_prompt = True

    def raw_Pack3(self):
        """Standard File: answers from self.sf_queue (names), then Cancel"""
        sel = self.popw()
        if sel in (2, 4):                        # SFGetFile / SFPGetFile
            if sel == 4: self.popl(); self.popw()                    # filterProc, dlgID
            reply = self.popl(); self.popl(); self.popl(); self.popw(); self.popl(); self.popl(); self.popl()
        elif sel in (1, 3):                      # SFPutFile / SFPPutFile
            if sel == 3: self.popl(); self.popw()
            reply = self.popl(); self.popl(); self.popl(); self.popl(); self.popl()
        else:
            raise StopRun('Standard File selector %d; %s' % (sel, self.context()))
        q = list(self.sf_queue)
        if q:
            name = q.pop(0).encode('mac_roman'); self.sf_queue = q
            t = self.vol.meta.get(self.vol.resolve(name), [b'TEXT', b''])[0]
            self.w(reply, bytes([1, 0]) + t + struct.pack('>hh', VREF, 0) + bytes([len(name)]) + name)
            self.output.append(b'[Standard File: ' + name + b']\n')
        else:
            self.w(reply, bytes(10))             # good = false: Cancel
            self.output.append(b'[Standard File: Cancel]\n')
            if self.stop_at_prompt:
                raise StopRun('done: Standard File prompt with nothing left to open')
    def raw_Pack6(self):
        sel = self.popw()
        if sel in (0, 2):                        # IUDateString / IUTimeString(date, form, var s)
            res = self.popl(); self.popw(); self.popl()
            self.w(res, b'\x081/1/1990' if sel == 0 else b'\x0512:00')
            return None
        raise StopRun('Pack6 selector %d not implemented' % sel)
    def raw_FP68K(self): self.fp68k()
    def raw_Elems68K(self): raise StopRun('Elems68K reached; %s' % self.context())
    def raw_Pack7(self): self.decstr68k()

    # -------- SANE (FP68K). Operands are addresses; formats in bits 11-13 of the opword
    ONE_ADDR = {0x01, 0x03, 0x05, 0x07, 0x0D, 0x0F, 0x12, 0x14, 0x16, 0x17, 0x19, 0x1A, 0x1B}

    def fp_load(self, addr, f):
        if f == 0x0000: return ext_to_fraction(self.r(addr, 10))
        if f == 0x0800: return Fraction(struct.unpack('>d', self.r(addr, 8))[0])
        if f == 0x1000: return Fraction(struct.unpack('>f', self.r(addr, 4))[0])
        if f == 0x2000: return Fraction(self.r16s(addr))
        if f == 0x2800: return Fraction(self.r32s(addr))
        if f == 0x3000: return Fraction(struct.unpack('>q', self.r(addr, 8))[0])
        raise StopRun('FP68K format %04X' % f)

    @staticmethod
    def round_even(v):
        q, r = divmod(v.numerator, v.denominator)
        rem = Fraction(r, v.denominator)
        return q + (1 if rem > Fraction(1, 2) or (rem == Fraction(1, 2) and q & 1) else 0)

    def fp_store(self, addr, f, v):
        if f == 0x0000: self.w(addr, fraction_to_ext(v)); return
        if f == 0x0800: self.w(addr, struct.pack('>d', float(fraction_to_float_exact(v)))); return
        if f == 0x1000: self.w(addr, struct.pack('>f', float(v))); return
        iv = self.round_even(v)
        if f == 0x2000: self.w16(addr, iv); return
        if f == 0x2800: self.w32(addr, iv); return
        if f == 0x3000: self.w(addr, struct.pack('>q', iv)); return
        raise StopRun('FP68K format %04X' % f)

    def fp68k(self):
        op = self.popw() & 0xFFFF
        oper, fmt = op & 0x00FF, op & 0x3800
        if oper in self.ONE_ADDR:
            a = self.popl()
            if oper in (0x01, 0x05, 0x19): return                 # SetEnv, SetHalt, ProcExit
            if oper in (0x03, 0x07, 0x17): self.w16(a, 0); return   # GetEnv, GetHalt, ProcEntry
            if oper == 0x1B: self.w16(a, 0); return                 # TestXcp: none raised
            x = self.fp_load(a, 0)
            if oper == 0x0D: v = -x
            elif oper == 0x0F: v = abs(x)
            elif oper == 0x14: v = Fraction(self.round_even(x))
            elif oper == 0x16: v = Fraction(int(x))                 # truncate toward zero
            elif oper == 0x12: v = fraction_sqrt(x)
            else: raise StopRun('FP68K operation $%04X; %s' % (op, self.context()))
            self.fp_store(a, 0, v); return
        if oper == 0x0B:                                            # binary -> decimal
            dst = self.popl(); src = self.popl(); form = self.popl()
            self.w(dst, decimal_record(self.fp_load(src, fmt), self.r16(form), self.r16s(form + 2)))
            return
        dst = self.popl(); src = self.popl()
        if oper == 0x09:                                            # decimal -> binary
            self.fp_store(dst, fmt, read_decimal(self.r(src, 26))); return
        if oper == 0x0E: self.fp_store(dst, 0, self.fp_load(src, fmt)); return
        if oper == 0x10: self.fp_store(dst, fmt, self.fp_load(src, 0)); return
        if oper == 0x11:                                            # copysign: dst gets src's sign
            x, y = self.fp_load(dst, 0), self.fp_load(src, 0)
            self.fp_store(dst, 0, abs(x) if y >= 0 else -abs(x)); return
        x, y = self.fp_load(dst, 0), self.fp_load(src, fmt)
        if oper == 0x00: self.fp_store(dst, 0, x + y)
        elif oper == 0x02: self.fp_store(dst, 0, x - y)
        elif oper == 0x04: self.fp_store(dst, 0, x * y)
        elif oper == 0x06: self.fp_store(dst, 0, x / y)
        elif oper == 0x0C:                                          # IEEE remainder
            n = self.round_even(x / y); self.fp_store(dst, 0, x - n * y)
        elif oper in (0x08, 0x0A):                                  # compare: CCR as CMP dst,src
            ccr = 0x04 if x == y else (0x08 | 0x01 if x < y else 0x00)
            self.mu.reg_write(UC_M68K_REG_SR, (self.reg(UC_M68K_REG_SR) & ~0x1F) | ccr)
        else:
            raise StopRun('FP68K operation $%04X; %s' % (op, self.context()))

    def decstr68k(self):
        sel = self.popw()
        raise StopRun('Pack7 selector %d not implemented; %s' % (sel, self.context()))


def main():
    import argparse
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('app', help='the application, as MacBinary')
    ap.add_argument('volume', help='host directory used as the Mac volume')
    ap.add_argument('documents', nargs='*', help='files handed over as Finder start-up documents')
    ap.add_argument('-v', '--verbose', action='store_true')
    a = ap.parse_args()
    m = Mac(a.app, a.volume, a.verbose)
    m.launch(a.documents)
    why = m.run()
    out = b''.join(m.output).replace(b'\r', b'\n').decode('mac_roman')
    print(out)
    print('--- stopped:', why)


if __name__ == '__main__':
    main()
