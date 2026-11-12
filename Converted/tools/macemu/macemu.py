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
  - QuickDraw, Window, Menu, TextEdit, Event Manager: real records, nothing drawn;
    text drawn into windows is collected as the application's output
  - Dialog Manager: real DialogRecords and item lists; ModalDialog and alerts take
    their answers from `dialog_queue` and call the application's filterProc
  - Print Manager: the .Print driver and a printer resource file of PDEF stubs; the
    text drawn into the printing port is kept per page (`printed`)
  - SANE (_FP68K, _DecStr68K): exact arithmetic on 80-bit extended in Python

Toolbox traps that aren't implemented stop the run with their name, so that the
host grows only by what the application really calls.

It runs the Consulair compiler (C), linker (Link) and RMaker: a program that asks for its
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
TRAMP = 0x000F10                # the return address of a call into the application (call68k)
SYS_REF = 1                     # the System file's refNum (its resources: Mac.SYSTEM_RES)
PRINT_TRAP = 0xA0FD             # the trap of the fake printer's PDEF routines (Mac.os_FD)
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
    for t, n in EXTRA_TRAP_NAMES.items():
        names.setdefault(t, n)
    return names


# 128K ROM traps that the 1986 trap lists don't name
EXTRA_TRAP_NAMES = {0xA83A: '_ZoomWindow', 0xA83B: '_TrackBox'}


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
    if e + 16383 >= 0x7FFF:
        return struct.pack('>HQ', sign | 0x7FFF, 0)          # overflow: infinity
    if e + 16383 <= 0:
        return struct.pack('>HQ', sign, 0)                   # underflow: zero (no denormals)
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
    if not digits:
        raise StopRun('empty decimal record')
    if digits[0] in 'NIni':                  # infinity / NaN: a Python float
        v = float('inf') if digits[0] in 'Ii' else NaN(17)       # NANASCBIN
        return -v if sgn else v
    v = Fraction(int(digits)) * Fraction(10) ** exp
    return -v if sgn else v


def decimal_record(v, style, digits):
    """value -> SANE decimal record (float style: `digits` significant digits)"""
    if isinstance(v, float):                 # infinity / NaN
        sig = 'I' if v == v else 'N0011'
        sgn = 1 if (v < 0 or str(v).startswith('-')) else 0
        return bytes([sgn, 0, 0, 0, len(sig)]) + sig.encode() + bytes(21 - len(sig))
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
    if len(sig) > 19:
        sig = '?'                            # more digits than a decimal record holds
    return bytes([sgn, 0]) + struct.pack('>h', exp) + bytes([len(sig)]) + sig.encode() + bytes(20 - len(sig))


class NaN(float):
    """a SANE NaN: a float NaN that keeps its code (1 sqrt, 2 add, 4 div, 8 mul, 9 rem, 33 trig, 36 log, 37 power)"""
    def __new__(cls, code=0x11):
        o = float.__new__(cls, 'nan'); o.code = code & 0xFF
        return o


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
    # a 68000 has 24 address lines: the high byte of an address (a master pointer's
    # flags, for instance) is not looked at
    def r(self, a, n): return bytes(self.mu.mem_read(a & 0xFFFFFF, n))
    def w(self, a, b): self.mu.mem_write(a & 0xFFFFFF, bytes(b))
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
        w16(0x100, 0xFFFF)                   # MonkeyLives: negative, the Monkey isn't running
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
        w16(TRAMP, 0xA0FE)                   # an A-line word: returning there traps (call68k)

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
        for v in res.values():
            v[0] &= ~0x02                    # resChanged is never set in a file (Inside Mac I-112)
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
                self.w16(0xA60, 0)                   # ResErr: every Resource Manager call sets it
                return h
        if only is None and (rtype, rid) in self.SYSTEM_RES:       # the System file, last in the chain
            key = (SYS_REF, rtype, rid)
            h = self.res_handles.get(key)
            if h is None or h not in self.handles:
                h = self.new_handle(self.SYSTEM_RES[(rtype, rid)])
                self.res_handles[key] = h; self.handle_res[h] = key
            self.w16(0xA60, 0)
            return h
        self.w16(0xA60, -192 & 0xFFFF)               # resNotFound
        return 0
    # the System file has one resource: STR -8192, the printer resource file's name
    PRINTER = b'Fake Printer'
    SYSTEM_RES = {(b'STR ', -8192): bytes([len(PRINTER)]) + PRINTER}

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
        # registers; start at the first jump-table entry's move.w. A 68000 Mac runs
        # applications in supervisor mode (RMaker sets flags with ORI #4,SR)
        self.setreg(UC_M68K_REG_SR, 0x2000)
        self.setreg(A[5], a5)
        self.setreg(A[7], STACK_BASE - 4)
        self.w32(STACK_BASE - 4, EXIT_ADDR)
        self.start = a5 + jtoff + 2

    def run(self, max_insns=2_000_000_000):
        pc = self.start
        try:
            while True:
                self.smc_restart = False
                self.mu.emu_start(pc, EXIT_ADDR + 2, count=max_insns)
                if not self.smc_restart or self.stop_reason:
                    break
                pc = self.reg(UC_M68K_REG_PC)   # code ahead was rewritten: translate it anew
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
        self.mu.hook_add(UC_HOOK_MEM_WRITE, self._code_write, begin=lo, end=hi - 1)

    def _code_write(self, uc, access, a, n, v, ud):
        """A write into code: drop its translations. A 68000 has no cache, so code that
        writes an instruction and runs it at once works; Unicorn may already have
        translated the block holding it. Consulair's pbCall (CODE 1 $02C0) writes the
        trap word it executes 14 bytes on. For that case, a 16-bit A-line word written
        just ahead of the PC, stop after the write and restart, so the block is
        translated anew. (Restarting on every code write would make the compiler,
        which keeps data in its code segments, crawl.)"""
        uc.ctl_remove_cache(a, a + n)
        if n != 2 or v & 0xF000 != 0xA000:
            return
        pc = uc.reg_read(UC_M68K_REG_PC)
        if (pc, a) == getattr(self, 'smc_last', None):
            self.smc_last = None                # the restart re-ran the write: the new
            return                              # translation already holds the word
        if pc <= a < pc + 64:
            self.smc_last = (pc, a)
            self.smc_restart = True
            uc.emu_stop()

    # -------- traps
    # -------- calling the application's code from a trap (ModalDialog's filterProc)
    #
    # call68k pushes a Pascal call (result space, arguments) with TRAMP as its return
    # address and continues at the routine; when it returns to TRAMP, cont(result bytes)
    # gives the next PC: another call, or the trap's own return address.
    callbacks = ()

    def call68k(self, addr, args, rsize, cont):
        if rsize:
            self.push(bytes(rsize))
        for size, v in args:
            self.push(struct.pack('>I', v & 0xFFFFFFFF) if size == 4 else struct.pack('>H', v & 0xFFFF))
        self.push(struct.pack('>I', TRAMP))
        self.callbacks = list(self.callbacks) + [(rsize, cont)]
        return addr

    def _trampoline(self):
        cbs = list(self.callbacks)
        rsize, cont = cbs.pop()
        self.callbacks = cbs
        return cont(self.pop(rsize) if rsize else b'')

    CALLEE_SAVED = [D[3], D[4], D[5], D[6], D[7], A[2], A[3], A[4], A[5], A[6]]

    def save_regs(self): return [self.reg(r) for r in self.CALLEE_SAVED]
    def restore_regs(self, regs):
        for r, v in zip(self.CALLEE_SAVED, regs): self.setreg(r, v)

    def _interrupt(self, uc, intno, ud):
        pc = self.reg(UC_M68K_REG_PC)
        if intno != 10:
            self.stop(('exception %d at PC=%06X; ' % (intno, pc)) + self.context())
            return
        if pc == TRAMP and self.callbacks:
            try:
                newpc = self._trampoline()
            except StopRun as e:
                self.stop(str(e)); return
            if self.stop_reason:
                uc.emu_stop(); return
            self.setreg(UC_M68K_REG_PC, newpc)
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
                self.trap_ret = ret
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
                # the OS trap dispatcher returns through TST.W D0: callers branch on the CCR
                d0, sr, sp = self.reg(D[0]) & 0xFFFF, self.reg(UC_M68K_REG_SR), self.reg(A[7])
                self.mu.reg_write(UC_M68K_REG_SR, (sr & ~0x0F) | (8 if d0 & 0x8000 else 0) | (4 if d0 == 0 else 0))
                self.setreg(A[7], sp)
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
        if self.reg(D[0]) + 72 > self.free_mem():              # memFullErr, as a real Mac
            self.setreg(A[0], 0); self.setreg(D[0], -108); self.w16(0x220, -108 & 0xFFFF); return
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
        if not rsrc_fork and self.pb_name() == b'.Print':        # the printer driver: refNum -3
            self.w16(a0 + 24, -3 & 0xFFFF)
            return self.fs_done(0)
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
        if self.r16s(a0 + 24) == -3:                            # the printer driver
            return self.fs_done(0)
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
            if self.r16s(a0 + 22) not in (0, VREF, 1) and self.r16s(a0 + 22) not in self.wds:
                return self.fs_done(-35)         # nsvErr: no such volume (RMaker's Path Manager tries $8000)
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
        'MenuKey': ('w', 4), 'MenuSelect': ('l', 4), 'MoveTo': ('ww', 0),
        'MoveWindow': ('lwww', 0), 'NewMenu': ('wl', 4), 'NewRgn': ('', 4),
        'NewWindow': ('lllwwlwl', 4), 'NewDialog': ('lllwwlwll', 4), 'NoteAlert': ('wl', 2), 'ObscureCursor': ('', 0), 'OffSetRect': ('lww', 0),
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
        # for MacAPL: scrap, packages, controls, more windows, menus, QuickDraw, TextEdit
        'InfoScrap': ('', 4), 'UnlodeScrap': ('', 4), 'LodeScrap': ('', 4), 'ZeroScrap': ('', 4),
        'PutScrap': ('lll', 4), 'GetScrap': ('lll', 4), 'GetString': ('w', 4), 'NewString': ('l', 4),
        'InitPack': ('w', 0), 'InitAllPacks': ('', 0), 'GetIcon': ('w', 4), 'PlotIcon': ('ll', 0),
        'Munger': ('llllll', 4), 'NewControl': ('lllwwwwwl', 4), 'GetCtlValue': ('l', 2),
        'GetMinCtl': ('l', 2), 'GetMaxCtl': ('l', 2), 'SetMinCtl': ('lw', 0), 'SetMaxCtl': ('lw', 0),
        'GetCRefCon': ('l', 4), 'SetCRefCon': ('ll', 0), 'HideControl': ('l', 0), 'MoveControl': ('lww', 0),
        'SizeControl': ('lww', 0), 'KillControls': ('l', 0), 'GetCTitle': ('ll', 0),
        'BringToFront': ('l', 0), 'HiliteWindow': ('lw', 0), 'ShowHide': ('lw', 0), 'GrowWindow': ('lll', 4),
        'TrackBox': ('llw', 2), 'ZoomWindow': ('lww', 0), 'DrawGrowIcon': ('l', 0), 'SetWindowPic': ('ll', 0),
        'GetWindowPic': ('l', 4), 'InsertResMenu': ('llw', 0), 'SetItmMark': ('lww', 0), 'SetItmStyle': ('lww', 0),
        'InSetRect': ('lww', 0), 'PtInRect': ('ll', 2), 'EqualRect': ('ll', 2), 'EmptyRect': ('l', 2),
        'UnionRect': ('lll', 0), 'Pt2Rect': ('lll', 0), 'PinRect': ('ll', 4), 'AddPt': ('ll', 0), 'SubPt': ('ll', 0),
        'EmptyRgn': ('l', 2), 'SectRgn': ('lll', 0), 'UnionRgn': ('lll', 0), 'SetRecRgn': ('lwwww', 0),
        'SetEmptyRgn': ('l', 0), 'OfSetRgn': ('lww', 0), 'InvalRgn': ('l', 0), 'ValidRgn': ('l', 0),
        'Line': ('ww', 0), 'LineTo': ('ww', 0), 'Move': ('ww', 0), 'FrameRoundRect': ('lww', 0),
        'PaintRoundRect': ('lww', 0), 'EraseRoundRect': ('lww', 0), 'FrameOval': ('l', 0), 'PaintOval': ('l', 0),
        'EraseOval': ('l', 0), 'FillRect': ('ll', 0), 'InverRgn': ('l', 0), 'FrameRgn': ('l', 0),
        'OpenPicture': ('l', 4), 'ClosePicture': ('', 0), 'KillPicture': ('l', 0), 'SetPBits': ('l', 0),
        'SetOrigin': ('ww', 0), 'ForeColor': ('l', 0), 'BackColor': ('l', 0), 'GetPen': ('l', 0),
        'CloseDeskAcc': ('w', 0), 'TEDelete': ('l', 0), 'TECut': ('l', 0), 'TECopy': ('l', 0), 'TEPaste': ('l', 0),
        'TEClick': ('lwl', 0), 'TESetJust': ('wl', 0), 'TEGetText': ('l', 4), 'GetKeys': ('l', 0),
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
        # the application's own segment first; else GetResource through the resource
        # chain, as the Segment Loader does (MacAPL's CODE 47 comes from "MacAPL Key")
        h = self.get_resource(b'CODE', seg, only=self.app_ref) or self.get_resource(b'CODE', seg)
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
        if self.pstr(np) == self.PRINTER:
            return self.open_printer_file()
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
    def t_WriteResource(self, h):            # writing a resource clears its resChanged attribute
        key = self.handle_res.get(h)
        if key and (key[1], key[2]) in self.resfiles.get(key[0], {}):
            self.resfiles[key[0]][(key[1], key[2])][0] &= ~0x02
    def t_DetachResource(self, h):
        key = self.handle_res.pop(h, None)
        if key: self.res_handles.pop(key, None)
        self.w16(0xA60, 0)
    def t_ReleaseResource(self, h):
        key = self.handle_res.pop(h, None)
        if key: self.res_handles.pop(key, None)
        self.handles.pop(h, None)
        self.w16(0xA60, 0)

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
    def t_DrawString(self, s): self.draw(self.pstr(s))
    def t_DrawChar(self, c): self.draw(bytes([c & 0xFF]))
    def t_DrawText(self, buf, first, n): self.draw(self.r(buf + first, n))
    CHAR_W = 6                                   # every character is 6 pixels wide (StringWidth)
    def draw(self, text):
        """text drawn at the pen: to the output, or the printed page; the pen moves on"""
        v, h = self.pen()
        if self.port and self.port == self.print_port and self.print_page is not None:
            self.print_page.append(('text', v, h, text))
        else:
            self.output.append(text)
        self.set_pen(v, h + self.CHAR_W * len(text))
    # the pen: pnLoc of the current port (+48)
    def pen(self): return struct.unpack('>hh', self.r(self.port + 48, 4)) if self.port else (0, 0)
    def set_pen(self, v, h):
        if self.port: self.w(self.port + 48, struct.pack('>HH', v & 0xFFFF, h & 0xFFFF))
    def t_MoveTo(self, h, v): self.set_pen(self.s16(v), self.s16(h))
    def t_Move(self, dh, dv):
        v, h = self.pen(); self.set_pen(v + self.s16(dv), h + self.s16(dh))
    def t_LineTo(self, h, v):
        v0, h0 = self.pen(); v, h = self.s16(v), self.s16(h)
        if self.port and self.port == self.print_port and self.print_page is not None and v == v0:
            self.print_page.append(('rule', v, min(h0, h), max(h0, h)))
        self.set_pen(v, h)
    def t_Line(self, dh, dv):
        v, h = self.pen(); self.t_LineTo(h + self.s16(dh), v + self.s16(dv))
    def t_GetPen(self, p): self.w(p, self.r(self.port + 48, 4) if self.port else bytes(4))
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
    #
    # A window is a real WindowRecord (156 bytes) in the application's storage or
    # a new pointer; self.windows is the window list, front first. Nothing is
    # drawn. Showing a window queues an update event, selecting one an activate.
    windows = ()
    def make_window(self, st, bounds, title, vis, proc, behind, goaway, refcon):
        if not st: st = self.new_ptr(156)
        t, l, b, r = struct.unpack('>hhhh', bounds) if isinstance(bounds, bytes) else struct.unpack('>hhhh', self.r(bounds, 8))
        w = bytearray(156)
        struct.pack_into('>hhhh', w, 8, -t, -l, 342 - t, 512 - l)               # portBits.bounds
        struct.pack_into('>I', w, 2, SCREEN); struct.pack_into('>h', w, 6, 64)
        struct.pack_into('>hhhh', w, 16, 0, 0, b - t, r - l)                 # portRect
        struct.pack_into('>II', w, 24, self.t_NewRgn(), self.t_NewRgn())    # visRgn, clipRgn
        struct.pack_into('>hhh', w, 0x44, 0, 0, 1)                           # txFont, txFace, txMode
        struct.pack_into('>h', w, 0x4A, 12)                                  # txSize
        struct.pack_into('>h', w, 108, 8)                                    # windowKind: userKind
        w[110] = 0xFF if vis & 0xFF00 or vis & 0xFF else 0                  # visible
        w[112] = 0xFF if goaway else 0
        for off in (114, 118, 122):
            struct.pack_into('>I', w, off, self.t_NewRgn())
        struct.pack_into('>h', w, 126 + 2, proc & 0xFFFF)                    # windowDefProc (variant only)
        struct.pack_into('>I', w, 134, self.new_handle(bytes([len(title)]) + title))
        struct.pack_into('>I', w, 152, refcon)
        self.w(st, w)
        wl = [x for x in self.windows if x != st]
        if behind in (0xFFFFFFFF,):
            wl.insert(0, st)
        elif behind in wl:
            wl.insert(wl.index(behind) + 1, st)
        else:
            wl.append(st)
        self.windows = wl
        self.link_windows()
        self.window = st
        if w[110]:
            self.pending_updates = getattr(self, 'pending_updates', []) + [st]
        return st
    def link_windows(self):
        for i, x in enumerate(self.windows):
            self.w32(x + 144, self.windows[i + 1] if i + 1 < len(self.windows) else 0)
        self.w32(0x9D6, self.windows[0] if self.windows else 0)                 # WindowList
    def t_NewWindow(self, st, bounds, title, vis, proc, behind, goaway, refcon):
        title = self.pstr(title)
        self.output.append(b'[window ' + title + b']\n')
        return self.make_window(st, bounds, title, vis, proc, behind, goaway, refcon)
    def t_GetNewWindow(self, wid, st, behind):
        h = self.get_resource(b'WIND', self.s16(wid))
        if not h:
            return self.make_window(st, struct.pack('>hhhh', 40, 0, 340, 480), b'', 0x100, 0, behind, 0, 0)
        d = self.r(self.r32(h) & 0xFFFFFF, self.handles[h][0])
        proc, vis, goaway, refcon = struct.unpack('>hHHI', d[8:18])
        return self.make_window(st, d[:8], d[19:19 + d[18]], vis, proc, behind, goaway, refcon)
    def t_FrontWindow(self):
        for x in self.windows:
            if self.r8(x + 110): return x
        return 0
    def t_GetWRefCon(self, w): return self.r32(w + 152) if w else 0
    def t_SetWRefCon(self, w, v):
        if w: self.w32(w + 152, v)
    def t_SetWTitle(self, w, s):
        h = self.r32(w + 134); t = self.r(s, self.r8(s) + 1)
        if h in self.handles:
            self.set_handle_size(h, len(t)); self.w(self.r32(h) & 0xFFFFFF, t)
    def t_GetWTitle(self, w, s):
        h = self.r32(w + 134)
        p = self.r32(h) & 0xFFFFFF if h in self.handles else 0
        self.w(s, self.r(p, self.r8(p) + 1) if p else b'\0')
    def activate(self, w, on):
        self.pending_activates = getattr(self, 'pending_activates', []) + [(w, on)]
    def t_SelectWindow(self, w):
        if w not in self.windows: return
        old = self.t_FrontWindow()
        self.windows = [w] + [x for x in self.windows if x != w]; self.link_windows()
        if old != w:
            if old: self.w8(old + 111, 0); self.activate(old, False)
            self.w8(w + 111, 0xFF); self.activate(w, True)
    def t_BringToFront(self, w):
        if w in self.windows:
            self.windows = [w] + [x for x in self.windows if x != w]; self.link_windows()
    def t_SendBehind(self, w, behind):
        if w in self.windows:
            wl = [x for x in self.windows if x != w]
            wl.insert(wl.index(behind) + 1 if behind in wl else len(wl), w)
            self.windows = wl; self.link_windows()
    def t_ShowWindow(self, w):
        if w and not self.r8(w + 110):
            self.w8(w + 110, 0xFF)
            self.pending_updates = getattr(self, 'pending_updates', []) + [w]
    def t_HideWindow(self, w):
        if w: self.w8(w + 110, 0)
    def t_ShowHide(self, w, show):
        if show & 0xFF00 or show & 0xFF: self.t_ShowWindow(w)
        else: self.t_HideWindow(w)
    def t_HiliteWindow(self, w, on): self.w8(w + 111, 0xFF if on else 0)
    def t_CloseWindow(self, w):
        self.windows = [x for x in self.windows if x != w]; self.link_windows()
        self.pending_updates = [x for x in getattr(self, 'pending_updates', []) if x != w]
        self.pending_activates = [x for x in getattr(self, 'pending_activates', []) if x[0] != w]
    t_DisposWindow = t_CloseWindow
    def t_MoveWindow(self, w, h, v, front):
        h, v = self.s16(h), self.s16(v)
        pr = struct.unpack('>hhhh', self.r(w + 16, 8))
        self.w(w + 8, struct.pack('>hhhh', pr[0] - v, pr[1] - h, pr[2] - v, pr[3] - h))
        if front & 0xFF00 or front & 0xFF: self.t_SelectWindow(w)
    def t_SizeWindow(self, w, wd, ht, upd):
        t, l = struct.unpack('>hh', self.r(w + 16, 4))
        self.w(w + 16, struct.pack('>hhhh', t, l, t + self.s16(ht), l + self.s16(wd)))
    def t_FindWindow(self, pt, vw):
        self.w32(vw, 0)
        if self.menu_pick and self.pt(pt)[0] < self.r16s(0xBAA):
            return 1                                                 # inMenuBar
        return 0                                                     # inDesk: nothing is clicked
    def t_GrowWindow(self, w, pt, r): return 0
    def t_TrackBox(self, w, pt, part): return 0
    def t_ZoomWindow(self, w, part, front): pass
    def t_DrawGrowIcon(self, w): pass
    def t_SetWindowPic(self, w, pic): self.w32(w + 148, pic)
    def t_GetWindowPic(self, w): return self.r32(w + 148)

    # controls: a ControlRecord (296 bytes) in a handle, linked into the window
    def t_NewControl(self, w, bounds, title, vis, value, mn, mx, proc, refcon):
        c = self.new_handle(296)
        p = self.r32(c) & 0xFFFFFF
        t = self.pstr(title)
        self.w(p, struct.pack('>II8sBBHHHIIII', self.r32(w + 140) if w else 0, w, self.r(bounds, 8),
                              0xFF if vis & 0xFFFF else 0, 0, value & 0xFFFF, mn & 0xFFFF, mx & 0xFFFF,
                              proc & 0xFFFF, 0, 0, refcon) + bytes([len(t)]) + t)
        if w: self.w32(w + 140, c)
        return c
    def t_GetNewControl(self, cid, w):
        h = self.get_resource(b'CNTL', self.s16(cid))
        if not h: return self.t_NewControl(w, 0, 0, 0, 0, 0, 0, 0, 0)
        d = self.r(self.r32(h) & 0xFFFFFF, self.handles[h][0])
        tmp = self.new_ptr(8 + 256)
        self.w(tmp, d[:8]); self.w(tmp + 8, d[22:23 + d[22]])
        v, vis, mx, mn, proc, rc = struct.unpack('>hhhhhI', d[8:22])
        return self.t_NewControl(w, tmp, tmp + 8, vis, v, mn, mx, proc, rc)
    def ctl(self, c): return self.r32(c) & 0xFFFFFF
    def t_GetCtlValue(self, c): return self.r16(self.ctl(c) + 18)
    def t_GetMinCtl(self, c): return self.r16(self.ctl(c) + 20)
    def t_GetMaxCtl(self, c): return self.r16(self.ctl(c) + 22)
    def t_SetCtlValue(self, c, v):
        p = self.ctl(c); v, mn, mx = self.s16(v), self.r16s(p + 20), self.r16s(p + 22)
        self.w16(p + 18, max(mn, min(mx, v)) if mx >= mn else mn)
    def t_SetMinCtl(self, c, v):
        self.w16(self.ctl(c) + 20, v); self.t_SetCtlValue(c, self.r16(self.ctl(c) + 18))
    def t_SetMaxCtl(self, c, v):
        self.w16(self.ctl(c) + 22, v); self.t_SetCtlValue(c, self.r16(self.ctl(c) + 18))
    def t_GetCRefCon(self, c): return self.r32(self.ctl(c) + 36)
    def t_SetCRefCon(self, c, v): self.w32(self.ctl(c) + 36, v)
    def t_HiliteControl(self, c, v): self.w8(self.ctl(c) + 17, v)
    def t_ShowControl(self, c): self.w8(self.ctl(c) + 16, 0xFF)
    def t_HideControl(self, c): self.w8(self.ctl(c) + 16, 0)
    def t_MoveControl(self, c, h, v):
        p = self.ctl(c); t, l, b, r = struct.unpack('>hhhh', self.r(p + 8, 8)); h, v = self.s16(h), self.s16(v)
        self.w(p + 8, struct.pack('>hhhh', v, h, v + b - t, h + r - l))
    def t_SizeControl(self, c, wd, ht):
        p = self.ctl(c); t, l = struct.unpack('>hh', self.r(p + 8, 4))
        self.w(p + 8, struct.pack('>hhhh', t, l, t + self.s16(ht), l + self.s16(wd)))
    def t_DisposControl(self, c):
        p = self.ctl(c); w = self.r32(p + 4)
        if w:                                                            # unlink from the window
            a = w + 140
            while self.r32(a) and self.r32(a) != c:
                a = self.ctl(self.r32(a))
            if self.r32(a) == c: self.w32(a, self.r32(p))
        self.handles.pop(c, None)
    def t_FindControl(self, pt, w, vc): self.w32(vc, 0); return 0

    # -------- menus: MenuInfo handles (resource MENUs or NewMenu); the menu bar is a list
    menu_bar = ()
    def menu_items(self, menu):
        """[(name, icon, key, mark, style)] of a MenuInfo"""
        b = self.r(self.r32(menu) & 0xFFFFFF, self.handles[menu][0])
        p = 15 + b[14]; out = []
        while p < len(b) and b[p]:
            n = b[p]; out.append([b[p + 1:p + 1 + n]] + list(b[p + 1 + n:p + 5 + n])); p += n + 5
        return out
    def menu_store(self, menu, items):
        p = self.r32(menu) & 0xFFFFFF
        head = self.r(p, 15 + self.r8(p + 14))
        body = b''.join(bytes([len(i[0])]) + i[0] + bytes(i[1:5]) for i in items) + b'\0'
        self.set_handle_size(menu, len(head) + len(body))
        self.w(self.r32(menu) & 0xFFFFFF, head + body)
    def t_NewMenu(self, mid, title):
        t = self.pstr(title)
        return self.new_handle(struct.pack('>hhhII', mid, 0, 0, 0, 0xFFFFFFFF) + bytes([len(t)]) + t + b'\0')
    def t_GetRMenu(self, mid):
        return self.get_resource(b'MENU', self.s16(mid)) or self.t_NewMenu(mid, 0)
    def t_GetMHandle(self, mid):
        for m in self.menu_bar:
            if self.r16s(self.r32(m) & 0xFFFFFF) == self.s16(mid): return m
        return self.get_resource(b'MENU', self.s16(mid))
    def t_InsertMenu(self, menu, before):
        bar = [m for m in self.menu_bar if m != menu]
        ids = [self.r16s(self.r32(m) & 0xFFFFFF) for m in bar]
        before = self.s16(before)
        bar.insert(ids.index(before) if before in ids else len(bar), menu)
        self.menu_bar = bar
    def t_DeleteMenu(self, mid):
        self.menu_bar = [m for m in self.menu_bar if self.r16s(self.r32(m) & 0xFFFFFF) != self.s16(mid)]
    def t_ClearMenuBar(self): self.menu_bar = []
    def t_CountMItems(self, menu):
        return len(self.menu_items(menu)) if menu in self.handles else 0
    def menu_flags(self, menu, item, on):
        p = (self.r32(menu) & 0xFFFFFF) + 10
        f = self.r32(p); bit = 1 << item if item < 32 else 0
        self.w32(p, f | bit if on else f & ~bit)
    def t_EnableItem(self, menu, item):
        if menu in self.handles: self.menu_flags(menu, item, True)
    def t_DisableItem(self, menu, item):
        if menu in self.handles: self.menu_flags(menu, item, False)
    def t_AppendMenu(self, menu, data):
        items = self.menu_items(menu)
        for part in re.split(rb'[;\r]', self.pstr(data)):
            name, key, mark = part, 0, 0
            m = re.search(rb'/(.)', name)
            if m: key = m.group(1)[0]; name = name[:m.start()] + name[m.end():]
            m = re.search(rb'!(.)', name)
            if m: mark = m.group(1)[0]; name = name[:m.start()] + name[m.end():]
            off = name.startswith(b'(') ; name = name.lstrip(b'(')
            name = re.sub(rb'[<^][A-Za-z0-9]', b'', name)
            items.append([name, 0, key, mark, 0])
            if off: self.menu_flags(menu, len(items), False)
        self.menu_store(menu, items)
    def t_AddResMenu(self, menu, typ): pass                                 # no desk accessories
    def t_InsertResMenu(self, menu, typ, after): pass
    def t_GetItem(self, menu, item, sp):
        items = self.menu_items(menu) if menu in self.handles else []
        t = items[item - 1][0] if 0 < item <= len(items) else b''
        self.w(sp, bytes([len(t)]) + t)
    def t_SetItem(self, menu, item, sp):
        items = self.menu_items(menu)
        if 0 < item <= len(items):
            items[item - 1][0] = self.pstr(sp); self.menu_store(menu, items)
    def item_field(self, menu, item, k, v=None):
        items = self.menu_items(menu)
        if not 0 < item <= len(items): return 0
        if v is None: return items[item - 1][k]
        items[item - 1][k] = v & 0xFF; self.menu_store(menu, items)
    def t_CheckItem(self, menu, item, on): self.item_field(menu, item, 3, 0x12 if on & 0xFF00 or on & 0xFF else 0)
    def t_SetItmMark(self, menu, item, ch): self.item_field(menu, item, 3, ch)
    def t_GetItmMark(self, menu, item, mp): self.w16(mp, self.item_field(menu, item, 3))
    def t_SetItmStyle(self, menu, item, st): self.item_field(menu, item, 4, st)
    menu_pick = None                        # (menu ID, item, force): what MenuSelect returns next
    def t_MenuSelect(self, pt):
        pick, self.menu_pick = self.menu_pick, None
        if not pick: return 0
        mid, item, force = pick
        for m in self.menu_bar:
            p = self.r32(m) & 0xFFFFFF
            if self.r16s(p) == mid:
                flags = self.r32(p + 10)
                if force or (flags & 1 and (item >= 32 or flags & (1 << item))):
                    return (mid << 16) | item
                self.output.append(b'[menu %d item %d is disabled]\n' % (mid, item))
        return 0
    def t_MenuKey(self, ch):
        ch = bytes([ch & 0xFF]).upper()[0]
        for m in self.menu_bar:
            p = self.r32(m) & 0xFFFFFF
            flags = self.r32(p + 10)
            for k, it in enumerate(self.menu_items(m), 1):
                if it[2] and bytes([it[2]]).upper()[0] == ch and flags & 1 and (k >= 32 or flags & (1 << k)):
                    return (self.r16(p) << 16) | k
        return 0

    # -------- QuickDraw geometry
    def rect(self, a): return struct.unpack('>hhhh', self.r(a, 8))
    def pt(self, v): return self.s16(v >> 16), self.s16(v & 0xFFFF)       # (v, h) of a Point value
    def t_InSetRect(self, a, dh, dv):
        t, l, b, r = self.rect(a); dh, dv = self.s16(dh), self.s16(dv)
        self.w(a, struct.pack('>hhhh', t + dv, l + dh, b - dv, r - dh))
    def t_PtInRect(self, p, a):
        # the ROM pops the point's v into D1 and h into D0, and they stay there: the List
        # Manager (MacAPL's PACK 0, SelectRange $5A0) passes D1 on as the row of a cell
        v, h = self.pt(p); t, l, b, r = self.rect(a)
        self.setreg(D[1], (self.reg(D[1]) & 0xFFFF0000) | (v & 0xFFFF))
        self.setreg(D[0], (self.reg(D[0]) & 0xFFFF0000) | (h & 0xFFFF))
        return 0x0100 if t <= v < b and l <= h < r else 0
    def t_EqualRect(self, a, b): return 0x0100 if self.r(a, 8) == self.r(b, 8) else 0
    def t_EmptyRect(self, a):
        t, l, b, r = self.rect(a); return 0x0100 if b <= t or r <= l else 0
    def t_UnionRect(self, a, b, c):
        t1, l1, b1, r1 = self.rect(a); t2, l2, b2, r2 = self.rect(b)
        self.w(c, struct.pack('>hhhh', min(t1, t2), min(l1, l2), max(b1, b2), max(r1, r2)))
    def t_Pt2Rect(self, p1, p2, a):
        v1, h1 = self.pt(p1); v2, h2 = self.pt(p2)
        self.w(a, struct.pack('>hhhh', min(v1, v2), min(h1, h2), max(v1, v2), max(h1, h2)))
    def t_PinRect(self, a, p):
        v, h = self.pt(p); t, l, b, r = self.rect(a)
        v, h = max(t, min(b - 1, v)), max(l, min(r - 1, h))
        return ((v & 0xFFFF) << 16) | (h & 0xFFFF)
    def t_AddPt(self, src, dst):
        v, h = self.pt(src); v2, h2 = struct.unpack('>hh', self.r(dst, 4))
        self.w(dst, struct.pack('>HH', (v + v2) & 0xFFFF, (h + h2) & 0xFFFF))
    def t_SubPt(self, src, dst):
        v, h = self.pt(src); v2, h2 = struct.unpack('>hh', self.r(dst, 4))
        self.w(dst, struct.pack('>HH', (v2 - v) & 0xFFFF, (h2 - h) & 0xFFFF))
    def port_origin(self):
        p = self.port
        return struct.unpack('>hh', self.r(p + 8, 4)) if p else (0, 0)
    def t_LocalToGlobal(self, a):
        bt, bl = self.port_origin(); v, h = struct.unpack('>hh', self.r(a, 4))
        self.w(a, struct.pack('>HH', (v - bt) & 0xFFFF, (h - bl) & 0xFFFF))
    def t_GlobalToLocal(self, a):
        bt, bl = self.port_origin(); v, h = struct.unpack('>hh', self.r(a, 4))
        self.w(a, struct.pack('>HH', (v + bt) & 0xFFFF, (h + bl) & 0xFFFF))
    def t_EmptyRgn(self, rgn): return 0x0100
    def t_OpenPicture(self, a): return self.new_handle(struct.pack('>H', 10) + self.r(a, 8))
    def t_GetIcon(self, iid): return self.get_resource(b'ICON', self.s16(iid))
    def t_GetString(self, sid): return self.get_resource(b'STR ', self.s16(sid))
    def t_NewString(self, s): return self.new_handle(self.r(s, self.r8(s) + 1))

    # -------- utilities
    def t_Munger(self, h, off, p1, n1, p2, n2):
        """search h from off for p1/n1 and replace it with p2/n2 (IM I-468)"""
        sz = self.handles[h][0]
        data = self.r(self.r32(h) & 0xFFFFFF, sz)
        n1 = n1 - (1 << 32) if n1 & 0x80000000 else n1
        if p1 == 0:
            pos, n1 = off, (sz - off if n1 < 0 else n1)
        else:
            pos = data.find(self.r(p1, n1) if n1 else b'', off)
            if pos < 0: return 0xFFFFFFFF
        if p2 == 0 and n2 == 0 and p1:
            return pos                                                   # find only
        rep = self.r(p2, n2) if p2 and n2 else b''
        new = data[:pos] + rep + data[pos + max(n1, 0):]
        self.set_handle_size(h, len(new))
        if new: self.w(self.r32(h) & 0xFFFFFF, new)
        return pos + len(rep)
    def raw_Secs2Date(self):
        import datetime
        d = datetime.datetime(1904, 1, 1) + datetime.timedelta(seconds=self.reg(D[0]))
        self.w(self.reg(A[0]), struct.pack('>7h', d.year, d.month, d.day, d.hour, d.minute, d.second,
                                            d.isoweekday() % 7 + 1))
    def t_InitPack(self, n): pass
    def t_InitAllPacks(self): pass
    def package(self, n):
        """a package from the application's resource fork (MacAPL brings PACK 0, the List Manager)"""
        h = self.get_resource(b'PACK', n)
        if not h: return None
        base = self.r32(h) & 0xFFFFFF
        if n not in getattr(self, 'packs_watched', set()):
            self.packs_watched = getattr(self, 'packs_watched', set()) | {n}
            self.watch_code(base, base + self.handles[h][0])
        # the package is entered as from a JSR: the return address above the selector
        self.push(struct.pack('>I', self.trap_ret))
        return base
    def raw_Pack0(self):
        pc = self.package(0)
        if pc is None: raise StopRun('Pack0 (List Manager) is not in the resource fork; %s' % self.context())
        return pc

    # -------- events
    max_idle = 2000
    def t_GetNextEvent(self, mask, ev):
        self.idle += 1
        self.ticks += 1
        self.w32(0x16A, self.ticks)
        if self.idle > self.max_idle:
            raise StopRun('idle: the application is waiting for input')
        if self.ticks % 60 == 0:
            self.w32(0x20C, self.r32(0x20C) + 1)                 # Time, in seconds
        if self.events:
            self.w(ev, self.events.pop(0)); return 0x0100
        # window events the Window Manager owes: activates first, then updates
        acts = getattr(self, 'pending_activates', [])
        if acts and mask & 0x0100:
            w, on = acts.pop(0)
            self.w(ev, struct.pack('>HIIIH', 8, w, self.ticks, 0, 1 if on else 0)); return 0x0100
        ups = getattr(self, 'pending_updates', [])
        if ups and mask & 0x0040:
            self.w(ev, struct.pack('>HIIIH', 6, ups.pop(0), self.ticks, 0, 0)); return 0x0100
        if self.idle_hook:
            self.idle_hook(self)                                  # may queue events or stop the run
            if self.events:
                self.w(ev, self.events.pop(0)); return 0x0100
        self.w(ev, struct.pack('>HIIIH', 0, 0, self.ticks, 0, 0)); return 0
    idle_hook = None                                              # called on each null event
    def t_EventAvail(self, mask, ev): self.w(ev, bytes(16)); return 0
    def t_TickCount(self):
        self.ticks += 1; self.w32(0x16A, self.ticks); return self.ticks
    mouse_global = None                     # (v, h) of the last mouse-down a dialog answer posted
    def t_GetMouse(self, p):
        if self.mouse_global is None: self.w32(p, 0); return
        bt, bl = self.port_origin(); v, h = self.mouse_global
        self.w(p, struct.pack('>HH', (v + bt) & 0xFFFF, (h + bl) & 0xFFFF))
    def t_SystemEvent(self, ev): return 0
    def t_IsDialogEvent(self, ev): return 0
    def t_DialogSelect(self, ev, vd, vi): return 0
    def t_SysEdit(self, cmd): return 0

    # -------- Print Manager: a fake printer
    #
    # MacAPL's PrLink (CODE 12) opens the .Print driver (refNum -3 here), reads the
    # printer resource file's name from STR -8192 in the System file, opens it, and
    # calls the routines of its PDEF resources (PDEF n + offset). That file is made
    # here: each PDEF is a table of PRINT_TRAP, RTS pairs, and os_FD does the routine:
    # PDEF 0-3 PrOpenDoc, PrCloseDoc, PrOpenPage, PrClosePage; PDEF 4 PrintDefault,
    # PrStlDialog, PrJobDialog, PrStlInit, PrJobInit, PrDlgMain, PrValidate, PrJobMerge;
    # PDEF 5 PrPicFile. The page is 8 by 10.5 inches at 72 dpi; the dialogs take
    # ('print', ok) from dialog_queue, else OK. Text drawn into the printing port
    # while a page is open is kept in self.printed, a list of pages, each a list of
    # ('text', v, h, bytes) and ('rule', v, h1, h2); page_lines() lays a page out.
    print_port = None
    print_page = None
    printer_ref = None
    PAGE = (0, 0, 756, 576)                       # rPage: top, left, bottom, right
    PDEF_ROUTINES = {
        0: {0: ('PrOpenDoc', 'lll', 4), 4: ('PrCloseDoc', 'l', 0), 8: ('PrOpenPage', 'll', 0),
            12: ('PrClosePage', 'l', 0)},
        4: {0: ('PrintDefault', 'l', 0), 4: ('PrStlDialog', 'l', 2), 8: ('PrJobDialog', 'l', 2),
            12: ('PrStlInit', 'l', 4), 16: ('PrJobInit', 'l', 4), 20: ('PrDlgMain', 'll', 2),
            24: ('PrValidate', 'l', 2), 28: ('PrJobMerge', 'll', 0)},
        5: {0: ('PrPicFile', 'lllll', 0)},
        6: {0: ('PrCfgDialog', '', 0)},
    }
    for _k in (1, 2, 3):
        PDEF_ROUTINES[_k] = PDEF_ROUTINES[0]

    def open_printer_file(self):
        for ref in self.res_chain:
            if ref == self.printer_ref:
                self.cur_res = ref; self.w16(0xA60, 0); return ref
        code = struct.pack('>HH', PRINT_TRAP, 0x4E75) * 8
        res = {(b'PDEF', i): [0, None, code] for i in self.PDEF_ROUTINES}
        ref = self.open_resource_data(build_resource_fork(res), b'(printer)')
        self.printer_ref = ref
        self.cur_res = ref
        self.w16(0xA60, 0)
        return ref

    def os_FD(self, w):
        pc = self.reg(UC_M68K_REG_PC)
        for (ref, t, i), h in self.res_handles.items():
            if t == b'PDEF' and h in self.handles:
                base = self.r32(h) & 0xFFFFFF
                if base <= pc < base + self.handles[h][0]:
                    break
        else:
            raise StopRun('printer trap outside a PDEF; %s' % self.context())
        name, spec, rsize = self.PDEF_ROUTINES[i][pc - base]
        ret = self.popl()                                       # into PrLink: Pascal, the callee pops
        args = [self.popl() if c == 'l' else self.popw() for c in reversed(spec)][::-1]
        self.w16(0x944, 0)                                      # PrintErr
        v = getattr(self, 'pr_' + name, lambda *a: 0)(*args)
        if rsize: self.result(v or 0, rsize)
        self.push(struct.pack('>I', ret))
        self.setreg(D[0], 0)

    def print_defaults(self, hp, force=False):
        p = self.r32(hp) & 0xFFFFFF
        if not force and self.r16(p) == 3:
            return False
        t, l, b, r = self.PAGE
        rec = bytearray(120)
        struct.pack_into('>hhhh4h', rec, 0, 3, 0, 72, 72, t, l, b, r)          # iPrVersion, prInfo
        struct.pack_into('>4h', rec, 16, t - 18, l - 18, b + 18, r + 18)       # rPaper
        struct.pack_into('>hhh4h', rec, 32, 0, 72, 72, t, l, b, r)             # prInfoPT
        struct.pack_into('>hhh', rec, 62, 1, 9999, 1)                          # prJob: pages, copies
        self.w(p, rec)                                          # bJDocLoop 0: draft printing
        return True

    def print_dialog(self, kind, hp):
        self.print_defaults(hp)
        e = self.queue_next(('print',))
        ok = e[1] if e else True
        self.dlog(b'[%s] -> %s' % (kind, b'OK' if ok else b'Cancel'))
        return 0x0100 if ok else 0

    def pr_PrintDefault(self, hp): self.print_defaults(hp, True)
    def pr_PrValidate(self, hp): return 0x0100 if self.print_defaults(hp) else 0
    def pr_PrStlDialog(self, hp): return self.print_dialog(b'Page Setup dialog', hp)
    def pr_PrJobDialog(self, hp): return self.print_dialog(b'Print job dialog', hp)
    def pr_PrDlgMain(self, hp, init): return self.print_dialog(b'Print dialog', hp)

    def pr_PrOpenDoc(self, hp, port, iobuf):
        if not port: port = self.new_ptr(180)
        t, l, b, r = self.PAGE
        g = bytearray(108)
        struct.pack_into('>hIh4h4h', g, 0, 0, 0, 72, t, l, b, r, t, l, b, r)   # device, portBits, portRect
        struct.pack_into('>II', g, 24, self.t_NewRgn(), self.t_NewRgn())
        struct.pack_into('>hh', g, 52, 1, 1)                                   # pnSize
        struct.pack_into('>hhhh', g, 68, 0, 0, 1, 12)                          # txFont, txFace, txMode, txSize
        self.w(port, g)
        self.print_port = port
        self.printed = getattr(self, 'printed', [])
        self.t_SetPort(port)
        return port
    def pr_PrCloseDoc(self, port):
        self.print_page = None
    def pr_PrOpenPage(self, port, frame):
        self.print_page = []
        self.printed = getattr(self, 'printed', []) + [self.print_page]
        self.set_pen(0, 0)
    def pr_PrClosePage(self, port):
        self.print_page = None

    def page_lines(self, page, line_height=14):
        """a printed page as lines of text: each pen height a line (blank lines for gaps),
        each character in a 6-pixel column, a rule as hyphens"""
        rows = {}
        for item in page:
            rows.setdefault(item[1], []).append(item)
        out, last = [], None
        for v in sorted(rows):
            if last is not None and v - last > line_height * 3 // 2:
                out += [b''] * ((v - last) // line_height - 1)
            last = v
            line = bytearray()
            for item in rows[v]:
                col = max(0, item[2] // self.CHAR_W)
                text = item[3] if item[0] == 'text' else b'-' * max(1, (item[3] - item[2]) // self.CHAR_W)
                if len(line) < col: line += b' ' * (col - len(line))
                line[col:col + len(text)] = text
            out.append(bytes(line).rstrip())
        return out

    # -------- Dialog Manager
    #
    # A dialog is a real DialogRecord (170 bytes): a window (windowKind dialogKind) with
    # items (+156), textH (+160, not used: 0), editField (+164) and aDefItem (+168). The
    # item list is the DITL with each item's handle filled in: a ControlHandle for a
    # button, check box or radio button, a text handle for static and edit text, the
    # resource for an icon or picture, 0 (no proc) for a user item. Nothing is drawn.
    # Showing a dialog writes its texts (after ParamText) to the output and dialog_log.
    #
    # ModalDialog answers from dialog_queue, one entry at a time, each an event that
    # first goes to the filterProc, as the Toolbox does (with a null event before it):
    #   ('item', n)          a click in the middle of item n
    #   ('text', n, s)       select all of edit item n and type s, a key-down per character
    #   ('key', ch)          a key-down (a character code: 13 Return, 3 Enter, 9 Tab)
    #   ('list', [cells])    clicks in the List Manager list of the dialog: the first plain,
    #                        the others with Command; a cell is a row or the cell's text
    # Without a filter, or when it doesn't take the event: a click in an enabled item
    # (a control only if active) returns it, a click in an edit item makes it the edit
    # field, a key goes to the edit field (and returns it if enabled); with no filter
    # Return and Enter give item 1. With no answer left, ModalDialog stops the run.
    # Alerts take ('alert', n) when it is next in the queue, else the default item.
    # Print Manager dialogs take ('print', True/False), else OK.
    dialog_queue = ()
    dialogs = None                                  # dialog -> {'id', 'edit', 'sel', 'mark'}

    def queue_next(self, kinds):
        q = list(self.dialog_queue)
        if q and q[0][0] in kinds:
            e = q.pop(0); self.dialog_queue = q
            return e
        return None

    def dlog(self, line):
        self.dialog_log = getattr(self, 'dialog_log', []) + [line]
        self.output.append(line + b'\n')

    def param(self, text):
        for i, s in enumerate(getattr(self, 'param_text', [b''] * 4)):
            text = text.replace(b'^%d' % i, s)
        return text

    def ditl_parse(self, b):
        """[(offset in the list, handle, rect, type, data)] of an item list"""
        out, p = [], 2
        if len(b) < 2:
            return out
        n = struct.unpack('>h', b[:2])[0] + 1
        for _ in range(max(0, n)):
            if p + 14 > len(b):
                break
            ln = b[p + 13]
            out.append((p, struct.unpack('>I', b[p:p + 4])[0], b[p + 4:p + 12], b[p + 12], b[p + 14:p + 14 + ln]))
            p += 14 + ln + (ln & 1)
        return out

    def hdata(self, h):
        return self.r(self.r32(h) & 0xFFFFFF, self.handles[h][0]) if h in self.handles else b''

    def hset(self, h, data):
        self.set_handle_size(h, len(data))
        if data: self.w(self.r32(h) & 0xFFFFFF, data)

    def dlg_items(self, dlg):
        return self.ditl_parse(self.hdata(self.r32(dlg + 156)))

    def make_dialog(self, st, bounds, title, vis, proc, behind, goaway, refcon, ditl, did):
        if not st: st = self.new_ptr(170)
        mark = self.mp_next
        self.make_window(st, bounds, title, vis, proc, behind, goaway, refcon)
        self.pending_updates = [x for x in getattr(self, 'pending_updates', []) if x != st]
        self.w16(st + 108, 2)                                            # dialogKind
        items = bytearray(ditl)
        edit = -1
        for off, _, rect, typ, data in self.ditl_parse(ditl):
            t = typ & 0x7F
            h = 0
            if t & 4:                                                    # ctrlItem
                if t & 3 == 3:
                    h = self.t_GetNewControl(struct.unpack('>h', data[:2])[0], st)
                    self.w(self.ctl(h) + 8, rect)
                else:
                    tmp = self.new_ptr(8 + 256); self.w(tmp, rect); self.w(tmp + 8, bytes([len(data)]) + data)
                    h = self.t_NewControl(st, tmp, tmp + 8, 0x0100, 0, 0, 1, t & 3, 0)
            elif t & 8 or t & 16:                                        # statText, editText
                h = self.new_handle(data)
                if t & 16 and edit < 0: edit = off
            elif t & 32:
                h = self.get_resource(b'ICON', struct.unpack('>h', data[:2])[0])
            elif t & 64:
                h = self.get_resource(b'PICT', struct.unpack('>h', data[:2])[0])
            struct.pack_into('>I', items, off, h)
        self.w32(st + 156, self.new_handle(bytes(items)))
        self.w32(st + 160, 0)
        num = [k for k, it in enumerate(self.ditl_parse(ditl)) if it[0] == edit]
        self.w16(st + 164, num[0] if num else -1)
        self.w16(st + 166, 0); self.w16(st + 168, 1)
        if self.dialogs is None: self.dialogs = {}
        self.dialogs[st] = {'id': did, 'edit': num[0] + 1 if num else 0, 'sel': (0, 32767), 'mark': mark,
                            'shown': False}
        return st

    def show_dialog(self, dlg):
        """the dialog's texts to the log, when it is first drawn (as the user sees it)"""
        st = self.dialogs.get(dlg) if self.dialogs else None
        if st and not st['shown'] and self.r8(dlg + 110):
            st['shown'] = True
            self.dlog(b'[Dialog %d] %s' % (st['id'], self.dialog_text(dlg)))

    def dialog_text(self, dlg, values=False):
        parts = []
        for k, (off, h, rect, typ, data) in enumerate(self.dlg_items(dlg), 1):
            t = typ & 0x7F
            if t & 4 and h in self.handles:
                p = self.ctl(h); title = self.pstr(p + 40)
                v = self.r16s(p + 18)
                parts.append(b'<' + title + b'>' if t & 3 == 0 else
                             (b'[x] ' if v else b'[ ] ') + title if t & 3 == 1 else
                             (b'(*) ' if v else b'( ) ') + title if t & 3 == 2 else title)
            elif t & 8:
                if not values: parts.append(self.param(self.hdata(h)))
            elif t & 16:
                parts.append(b'{' + self.hdata(h) + b'}')
        return b' | '.join(parts)

    def t_GetNewDialog(self, did, st, behind):
        did = self.s16(did)
        dh = self.get_resource(b'DLOG', did)
        if not dh:
            raise StopRun('GetNewDialog: no DLOG %d; %s' % (did, self.context()))
        d = self.hdata(dh)
        proc, vis, goaway, refcon, iid = struct.unpack('>hHHIh', d[8:20])
        ih = self.get_resource(b'DITL', iid)
        if not ih:
            raise StopRun('GetNewDialog %d: no DITL %d; %s' % (did, iid, self.context()))
        return self.make_dialog(st, d[:8], d[21:21 + d[20]], vis, proc, behind, goaway, refcon, self.hdata(ih), did)
    def t_NewDialog(self, st, bounds, title, vis, proc, behind, goaway, refcon, items):
        return self.make_dialog(st, self.r(bounds, 8), self.pstr(title), vis, proc, behind, goaway, refcon,
                                self.hdata(items), 0)
    def t_CloseDialog(self, dlg):
        self.show_dialog(dlg)                                           # shown, never drawn
        self.t_CloseWindow(dlg)
        if self.dialogs: self.dialogs.pop(dlg, None)
    t_DisposDialog = t_CloseDialog
    def t_DrawDialog(self, dlg): self.show_dialog(dlg)
    def t_GetDItem(self, dlg, item, vt, vh, vbox):
        its = self.dlg_items(dlg)
        if not 0 < item <= len(its):
            self.w16(vt, 0); self.w32(vh, 0); self.w(vbox, bytes(8)); return
        off, h, rect, typ, data = its[item - 1]
        self.w16(vt, typ); self.w32(vh, h); self.w(vbox, rect)
    def t_SetDItem(self, dlg, item, typ, h, box):
        ih = self.r32(dlg + 156); its = self.dlg_items(dlg)
        if 0 < item <= len(its):
            p = (self.r32(ih) & 0xFFFFFF) + its[item - 1][0]
            self.w32(p, h); self.w(p + 4, self.r(box, 8)); self.w8(p + 12, typ)
    def t_GetIText(self, h, sp):
        t = self.hdata(h)[:255]; self.w(sp, bytes([len(t)]) + t)
    def t_SetIText(self, h, s):
        if h in self.handles: self.hset(h, self.pstr(s))
    def t_SelIText(self, dlg, item, s0, s1):
        st = (self.dialogs or {}).get(dlg)
        if st is not None:
            st['edit'] = item; st['sel'] = (s0, s1); self.w16(dlg + 164, item - 1)
    def t_ParamText(self, a, b, c, d): self.param_text = [self.pstr(x) for x in (a, b, c, d)]

    def front_dialog(self):
        for x in self.windows:
            if self.r8(x + 110) and self.dialogs and x in self.dialogs: return x
        return 0

    def raw_ModalDialog(self):
        vi = self.popl(); filt = self.popl()
        dlg = self.front_dialog()
        if not dlg:
            raise StopRun('ModalDialog with no dialog on the screen; %s' % self.context())
        self.show_dialog(dlg)
        regs, sp, ret = self.save_regs(), self.reg(A[7]), self.trap_ret
        def done():
            self.restore_regs(regs); self.setreg(A[7], sp); self.mouse_global = None
            return ret
        return self.run_gen(self.modal_gen(dlg, filt, vi), done)

    def run_gen(self, gen, done, send=None):
        """drive a generator that yields calls into the application (addr, args, rsize)"""
        try:
            req = gen.send(send)
        except StopIteration:
            return done()
        addr, args, rsize = req
        return self.call68k(addr, args, rsize, lambda res: self.run_gen(gen, done, res))

    def ev_record(self, what, msg=0, where=(0, 0), mods=0):
        return struct.pack('>HIIhhH', what, msg, self.ticks, where[0], where[1], mods | 0x0080)

    def to_global(self, dlg, v, h):
        bt, bl = struct.unpack('>hh', self.r(dlg + 8, 4))
        return v - bt, h - bl

    def dialog_events(self, dlg):
        """the events of the next answer for dialog dlg: (kind, event bytes or a function)"""
        q = list(self.dialog_queue)
        st = self.dialogs[dlg]
        if not q or q[0][0] not in ('item', 'text', 'key', 'list'):
            raise StopRun('ModalDialog (dialog %d) and no answer for it in the dialog queue; %s'
                          % (st['id'], self.context()))
        e = q.pop(0); self.dialog_queue = q
        evs = [('event', self.ev_record(0))]
        its = self.dlg_items(dlg)
        if e[0] == 'item':
            n = e[1]
            if not 0 < n <= len(its):
                raise StopRun('dialog %d has no item %d' % (st['id'], n))
            t, l, b, r = struct.unpack('>hhhh', its[n - 1][2])
            evs.append(('event', self.ev_record(1, 0, self.to_global(dlg, (t + b) // 2, (l + r) // 2))))
        elif e[0] == 'key':
            evs.append(('event', self.ev_record(3, e[1] & 0xFF)))
        elif e[0] == 'text':
            n, s = e[1], e[2]
            def focus(n=n):
                st['edit'] = n; st['sel'] = (0, 32767); self.w16(dlg + 164, n - 1)
            evs.append(('do', focus))
            evs += [('event', self.ev_record(3, c)) for c in s]
        elif e[0] == 'list':
            for k, cell in enumerate(e[1]):
                evs.append(('list', (cell, 0 if k == 0 else 0x0100)))
        return e, evs

    def modal_gen(self, dlg, filt, vi):
        st = self.dialogs[dlg]
        evbuf = getattr(self, 'ev_buf', None) or self.new_ptr(16); self.ev_buf = evbuf
        while True:
            answer, evs = self.dialog_events(dlg)
            for kind, ev in evs:
                if kind == 'do':
                    ev(); continue
                if kind == 'list':
                    ev = self.list_click_event(dlg, *ev)
                self.mouse_global = struct.unpack('>hh', ev[10:14]) if ev[:2] == b'\0\1' else None
                self.w(evbuf, ev)
                if filt:
                    res = yield (filt, [(4, dlg), (4, evbuf), (4, vi)], 2)
                    if kind == 'list':
                        self.dlog(b'[List] ' + self.list_text(self.dialog_list(dlg)))
                    if res[0]:
                        item = self.r16s(vi)
                        self.dlog(b'[Dialog %d -> %d] %s' % (st['id'], item, self.dialog_text(dlg, True)))
                        return
                item = self.dialog_standard(dlg, self.r(evbuf, 16), not filt)
                if item:
                    self.w16(vi, item)
                    self.dlog(b'[Dialog %d -> %d] %s' % (st['id'], item, self.dialog_text(dlg, True)))
                    return

    def dialog_standard(self, dlg, ev, no_filter):
        """what DialogSelect (and the standard filter) does with an event: the item hit or 0"""
        st = self.dialogs[dlg]
        what, msg, _, v, h, mods = struct.unpack('>HIIhhH', ev)
        its = self.dlg_items(dlg)
        if what == 1:
            bt, bl = struct.unpack('>hh', self.r(dlg + 8, 4))
            lv, lh = v + bt, h + bl
            for k, (off, ih, rect, typ, data) in enumerate(its, 1):
                t, l, b, r = struct.unpack('>hhhh', rect)
                if not (t <= lv < b and l <= lh < r): continue
                enabled = not typ & 0x80
                tt = typ & 0x7F
                if tt & 16:
                    st['edit'] = k; st['sel'] = (32767, 32767); self.w16(dlg + 164, k - 1)
                if tt & 4 and (ih not in self.handles or self.r8(self.ctl(ih) + 17) == 255):
                    return 0                                             # an inactive control
                return k if enabled else 0
            return 0
        if what == 3:
            ch = msg & 0xFF
            if no_filter and ch in (3, 13):
                return self.r16s(dlg + 168) or 1
            k = st['edit']
            if k and 0 < k <= len(its):
                ih = its[k - 1][1]
                txt = self.hdata(ih); s0, s1 = st['sel']
                s0, s1 = min(s0, len(txt)), min(s1, len(txt))
                if ch == 8:
                    if s0 == s1 and s0: s0 -= 1
                    txt = txt[:s0] + txt[s1:]; c = s0
                else:
                    txt = txt[:s0] + bytes([ch]) + txt[s1:]; c = s0 + 1
                self.hset(ih, txt); st['sel'] = (c, c)
                return k if not its[k - 1][3] & 0x80 else 0
        return 0

    # the List Manager list of a dialog: the newest ListRec whose port is the dialog
    def dialog_list(self, dlg):
        mark = self.dialogs[dlg]['mark']
        best = 0
        for h, (size, cap, fl) in self.handles.items():
            if h >= mark and size >= 88 and h > best and self.r32((self.r32(h) & 0xFFFFFF) + 8) == dlg:
                best = h
        return best

    def list_cells(self, lh):
        """[(row, col, text, selected)] of a ListRec"""
        p = self.r32(lh) & 0xFFFFFF
        t, l, b, r = struct.unpack('>hhhh', self.r(p + 72, 8))
        cols, rows = max(0, r - l), max(0, b - t)
        cells = self.hdata(self.r32(p + 80))
        offs = [self.r16(p + 86 + 2 * i) for i in range(rows * cols + 1)]
        out = []
        for i in range(rows * cols):
            a, z = offs[i] & 0x7FFF, offs[i + 1] & 0x7FFF
            out.append((t + i // cols, l + i % cols, cells[a:z], bool(offs[i] & 0x8000)))
        return out

    def list_text(self, lh):
        if not lh: return b'(no list)'
        return b' | '.join((b'*' if s else b'') + txt for _, _, txt, s in self.list_cells(lh)) or b'(empty)'

    def list_click_event(self, dlg, cell, mods):
        lh = self.dialog_list(dlg)
        if not lh:
            raise StopRun('a list answer, but dialog %d has no list' % self.dialogs[dlg]['id'])
        cells = self.list_cells(lh)
        if isinstance(cell, int):
            hit = [c for c in cells if c[0] == cell and c[1] == 0]
        else:
            name = cell if isinstance(cell, bytes) else cell.encode('mac_roman')
            hit = [c for c in cells if name in (c[2], c[2][1:], c[2][2:])]
        if not hit:
            raise StopRun('list answer %r: no such cell in %s' % (cell, self.list_text(lh).decode('mac_roman')))
        row, col = hit[0][0], hit[0][1]
        p = self.r32(lh) & 0xFFFFFF
        rt, rl, rb, rr = struct.unpack('>hhhh', self.r(p, 8))
        cv, ch = struct.unpack('>hh', self.r(p + 16, 4))
        vt, vl = struct.unpack('>hh', self.r(p + 20, 4))
        lv, lhh = rt + (row - vt) * cv + cv // 2, rl + (col - vl) * ch + min(5, ch // 2)
        if not (rt <= lv < rb and rl <= lhh < rr):
            raise StopRun('list answer %r: the cell is scrolled out of view' % (cell,))
        return self.ev_record(1, 0, self.to_global(dlg, lv, lhh), mods)

    # -------- alerts: no window; the texts go to the output, the answer from the queue
    def alert(self, kind, aid):
        aid = self.s16(aid)
        ah = self.get_resource(b'ALRT', aid)
        if not ah:
            self.dlog(b'[%s %d: no ALRT resource] -> -1' % (kind.encode(), aid))
            return 0xFFFF
        a = self.hdata(ah)
        stage1 = struct.unpack('>H', a[10:12])[0] & 0xF
        dh = self.get_resource(b'DITL', struct.unpack('>h', a[8:10])[0])
        parts = []
        for off, h, rect, typ, data in (self.ditl_parse(self.hdata(dh)) if dh else []):
            t = typ & 0x7F
            if t & 8: parts.append(self.param(data))
            elif t & 4: parts.append(b'<' + data + b'>')
            elif t & 16: parts.append(b'{' + data + b'}')
        if not stage1 & 4:                                              # stage 1 draws no box
            self.dlog(b'[%s %d: no box] -> -1' % (kind.encode(), aid))
            return 0xFFFF
        e = self.queue_next(('alert',))
        item = e[1] if e else 2 if stage1 & 8 else 1
        self.dlog(b'[%s %d] %s -> %d' % (kind.encode(), aid, b' | '.join(parts), item))
        return item
    def t_Alert(self, aid, f): return self.alert('Alert', aid)
    def t_StopAlert(self, aid, f): return self.alert('StopAlert', aid)
    def t_NoteAlert(self, aid, f): return self.alert('NoteAlert', aid)
    def t_CautionAlert(self, aid, f): return self.alert('CautionAlert', aid)

    # -------- TextEdit
    #
    # A real TERec in a handle (the fields an application reads directly are kept
    # up to date: teLength, hText, selStart/selEnd, nLines, lineStarts,
    # lineHeight, destRect); the text lives in hText. Lines break at CRs, and
    # unless crOnly < 0 also at the destRect width with 6-pixel characters. Text
    # inserted or typed is also appended to self.output.
    TE_HEAD = 96
    TE_LINES = 2000                         # lineStarts room allocated up front
    def te_ptr(self, te): return self.r32(te) & 0xFFFFFF
    def te_text(self, te):
        p = self.te_ptr(te); h = self.r32(p + 62)
        n = self.r16(p + 60)
        return self.r(self.r32(h) & 0xFFFFFF, n) if n else b''
    def te_sel(self, te):
        p = self.te_ptr(te)
        return self.r16(p + 32), self.r16(p + 34)
    def te_store(self, te, text, s0, s1):
        """replace the whole text and the selection, and lay out the lines"""
        text = bytes(text[:32767])
        p = self.te_ptr(te); h = self.r32(p + 62)
        if h not in self.handles:
            h = self.new_handle(b''); self.w32(p + 62, h)
        self.set_handle_size(h, len(text))
        if text: self.w(self.r32(h) & 0xFFFFFF, text)
        n = len(text)
        s0, s1 = max(0, min(n, s0)), max(0, min(n, s1))
        if s1 < s0: s0, s1 = s1, s0
        starts = self.te_layout(te, text)
        need = self.TE_HEAD + 2 * (len(starts) + 2)
        if self.handles[te][0] < need:
            self.set_handle_size(te, need + 2 * self.TE_LINES)
            p = self.te_ptr(te)
        self.w16(p + 60, n)
        self.w16(p + 32, s0); self.w16(p + 34, s1)
        self.w16(p + 94, len(starts) - 1)
        self.w(p + 96, b''.join(struct.pack('>H', x) for x in starts) + b'\0\0')
    def te_layout(self, te, text):
        """lineStarts[0..nLines]: the last one is teLength"""
        p = self.te_ptr(te)
        wrap = None
        if self.r16s(p + 72) >= 0:
            t, l, b, r = struct.unpack('>hhhh', self.r(p, 8))
            wrap = max(1, (r - l) // 6)
        starts, i, n, line = [0], 0, len(text), 0
        while i < n:
            c = text[i]
            i += 1
            if c == 0x0D:
                if i < n: starts.append(i)
                line = i
            elif wrap and i - line >= wrap and i < n and text[i] != 0x0D:
                sp = text.rfind(b' ', line, i)
                line = sp + 1 if sp >= line else i
                starts.append(line)
        if n:
            starts.append(n)                # nLines = len(starts) - 1: no empty line after a final CR
        return starts
    def t_TEInit(self):
        if not self.r32(0xAB4): self.w32(0xAB4, self.new_handle(b''))   # TEScrpHandle
        self.w16(0xAB0, 0)                                               # TEScrpLength
    def t_TENew(self, dest, view):
        te = self.new_handle(self.TE_HEAD + 2 * self.TE_LINES)
        p = self.te_ptr(te)
        port = self.port
        size = self.r16s(port + 0x4A) or 12 if port else 12
        self.w(p, self.r(dest, 8)); self.w(p + 8, self.r(view, 8))
        asc, desc, lead = 9, 2, 2
        self.w16(p + 24, asc + desc + lead); self.w16(p + 26, asc)
        self.w16(p + 72, 0)                                              # crOnly
        if port:
            self.w(p + 74, self.r(port + 0x44, 4)); self.w16(p + 78, self.r16(port + 0x48)); self.w16(p + 80, size)
        self.w32(p + 82, port)
        self.w32(p + 62, self.new_handle(b''))
        self.te_store(te, b'', 0, 0)
        self.te_list = getattr(self, 'te_list', []) + [te]
        return te
    def t_TEDispose(self, te):
        if te in self.handles:
            self.handles.pop(self.r32(self.te_ptr(te) + 62), None); self.handles.pop(te, None)
    def t_TESetText(self, t, n, te):
        txt = self.r(t, n) if n else b''
        self.te_store(te, txt, n, n)
    def t_TEGetText(self, te): return self.r32(self.te_ptr(te) + 62)
    def t_TESetSelect(self, a, b, te):
        a, b = a - (1 << 32) if a & 0x80000000 else a, b - (1 << 32) if b & 0x80000000 else b
        n = self.r16(self.te_ptr(te) + 60)
        a, b = max(0, min(n, a)), max(0, min(n, b))
        if b < a: a, b = b, a
        p = self.te_ptr(te); self.w16(p + 32, a); self.w16(p + 34, b)
    def t_TEInsert(self, t, n, te):
        n = n & 0xFFFF if n < 0x10000 else n
        ins = self.r(t, n) if n else b''
        self.output.append(ins)
        txt = self.te_text(te); s0, s1 = self.te_sel(te)
        self.te_store(te, txt[:s0] + ins + txt[s0:], s0 + n, s1 + n)
    def t_TEDelete(self, te):
        txt = self.te_text(te); s0, s1 = self.te_sel(te)
        self.te_store(te, txt[:s0] + txt[s1:], s0, s0)
    def t_TEKey(self, ch, te):
        ch &= 0xFF
        txt = self.te_text(te); s0, s1 = self.te_sel(te)
        if ch == 0x08:
            self.output.append(b'\x08')
            if s0 == s1 and s0 > 0: s0 -= 1
            self.te_store(te, txt[:s0] + txt[s1:], s0, s0)
        elif ch in (0x1C, 0x1D):                                         # left, right arrow
            k = max(0, s0 - 1) if ch == 0x1C and s0 == s1 else (s0 if ch == 0x1C else (min(len(txt), s1 + 1) if s0 == s1 else s1))
            self.te_store(te, txt, k, k)
        elif ch in (0x1E, 0x1F):                                         # up, down: ignored
            pass
        else:
            self.output.append(bytes([ch]))
            self.te_store(te, txt[:s0] + bytes([ch]) + txt[s1:], s0 + 1, s0 + 1)
    def t_TECalText(self, te):
        s0, s1 = self.te_sel(te); self.te_store(te, self.te_text(te), s0, s1)
    def t_TEScroll(self, dh, dv, te):
        p = self.te_ptr(te); dh, dv = self.s16(dh), self.s16(dv)
        t, l, b, r = struct.unpack('>hhhh', self.r(p, 8))
        self.w(p, struct.pack('>HHHH', (t + dv) & 0xFFFF, (l + dh) & 0xFFFF, (b + dv) & 0xFFFF, (r + dh) & 0xFFFF))
    def t_TEActivate(self, te): self.w16(self.te_ptr(te) + 36, 0xFFFF)
    def t_TEDeactivate(self, te): self.w16(self.te_ptr(te) + 36, 0)
    def t_TESetJust(self, j, te): self.w16(self.te_ptr(te) + 58, j)
    def t_TEClick(self, pt, ext, te): pass
    def te_scrap_set(self, data):
        h = self.r32(0xAB4)
        if h not in self.handles:
            h = self.new_handle(b''); self.w32(0xAB4, h)
        self.set_handle_size(h, len(data))
        if data: self.w(self.r32(h) & 0xFFFFFF, data)
        self.w16(0xAB0, len(data))
    def t_TECopy(self, te):
        s0, s1 = self.te_sel(te); self.te_scrap_set(self.te_text(te)[s0:s1])
    def t_TECut(self, te):
        self.t_TECopy(te); self.t_TEDelete(te)
    def t_TEPaste(self, te):
        h = self.r32(0xAB4); n = self.r16(0xAB0)
        data = self.r(self.r32(h) & 0xFFFFFF, n) if h in self.handles and n else b''
        txt = self.te_text(te); s0, s1 = self.te_sel(te)
        self.te_store(te, txt[:s0] + data + txt[s1:], s0 + len(data), s0 + len(data))
    def t_TextBox(self, t, n, box, just): self.output.append(self.r(t, n) + b'\n')

    # -------- Scrap Manager: one in-memory desk scrap (ScrapInfo at $960)
    def scrap_handle(self):
        h = self.r32(0x964)
        if h not in self.handles:
            h = self.new_handle(b''); self.w32(0x964, h); self.w32(0x960, 0)
        return h
    def t_InfoScrap(self): self.scrap_handle(); return 0x960
    def t_UnlodeScrap(self): return 0
    def t_LodeScrap(self): return 0
    def t_ZeroScrap(self):
        h = self.scrap_handle(); self.set_handle_size(h, 0); self.w32(0x960, 0)
        self.w16(0x968, self.r16(0x968) + 1); return 0
    def t_PutScrap(self, n, typ, src):
        h = self.scrap_handle(); old = self.handles[h][0]
        item = struct.pack('>II', typ, n) + self.r(src, n) + bytes(n & 1)
        self.set_handle_size(h, old + len(item)); self.w((self.r32(h) & 0xFFFFFF) + old, item)
        self.w32(0x960, old + len(item)); return 0
    def t_GetScrap(self, dest, typ, offp):
        h = self.scrap_handle()
        d = self.r(self.r32(h) & 0xFFFFFF, self.handles[h][0]); i = 0
        while i + 8 <= len(d):
            t, n = struct.unpack('>II', d[i:i + 8])
            if t == typ:
                if dest and dest in self.handles:
                    self.set_handle_size(dest, n)
                    if n: self.w(self.r32(dest) & 0xFFFFFF, d[i + 8:i + 8 + n])
                self.w32(offp, i + 8); return n
            i += 8 + n + (n & 1)
        return -102 & 0xFFFFFFFF                                         # noTypeErr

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
    def s16(self, v): v &= 0xFFFF; return v - 0x10000 if v & 0x8000 else v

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
            self.dlog(b'[Standard File: ' + name + b']')
        else:
            self.w(reply, bytes(10))             # good = false: Cancel
            self.dlog(b'[Standard File: Cancel]')
            if self.stop_at_prompt:
                raise StopRun('done: Standard File prompt with nothing left to open')
    def raw_Pack6(self):
        sel = self.popw()
        if sel in (0, 2):                        # IUDateString / IUTimeString(date, form, var s)
            res = self.popl(); self.popw(); self.popl()
            self.w(res, b'\x081/1/1990' if sel == 0 else b'\x0512:00')
            return None
        if sel == 12:                            # IUMagIDString(aPtr, bPtr, aLen, bLen): 0 = equal
            bl, al = self.popw() & 0xFFFF, self.popw() & 0xFFFF
            b, a = self.popl(), self.popl()
            self.w16(self.reg(A[7]), 0 if self.r(a, al) == self.r(b, bl) else 1)
            return None
        raise StopRun('Pack6 selector %d not implemented' % sel)
    def raw_FP68K(self): self.fp68k()
    def raw_Elems68K(self): self.elems68k()
    def raw_Pack7(self): self.decstr68k()

    # -------- SANE (FP68K). Operands are addresses; formats in bits 11-13 of the opword
    ONE_ADDR = {0x01, 0x03, 0x05, 0x07, 0x0D, 0x0F, 0x12, 0x14, 0x16, 0x17, 0x19, 0x1A, 0x1B}

    def fp_load(self, addr, f):
        if f == 0x0000:
            b = self.r(addr, 10)
            v = ext_to_fraction(b)
            if v is None:                    # infinity / NaN: a Python float
                se, mant = struct.unpack('>HQ', b)
                v = NaN((mant >> 48) & 0xFF) if mant & 0x7FFFFFFFFFFFFFFF else float('inf')
                v = -v if se & 0x8000 else v
            return v
        if f in (0x0800, 0x1000):
            v = struct.unpack('>d', self.r(addr, 8))[0] if f == 0x0800 else struct.unpack('>f', self.r(addr, 4))[0]
            return v if v != v or v in (float('inf'), float('-inf')) else Fraction(v)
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
        if isinstance(v, float):                                    # infinity / NaN
            neg = 0x8000 if str(v).startswith('-') else 0
            if f == 0x0000:
                self.w(addr, struct.pack('>HQ', neg | 0x7FFF, 0 if v == v else 0x4000000000000000 | (getattr(v, 'code', 0x11) << 48)))
            elif f == 0x0800: self.w(addr, struct.pack('>d', v))
            elif f == 0x1000: self.w(addr, struct.pack('>f', v))
            elif f == 0x2000: self.w16(addr, 0x8000)                 # integers: the most negative
            elif f == 0x2800: self.w32(addr, 0x80000000)
            elif f == 0x3000: self.w(addr, bytes([0x80]) + bytes(7))
            return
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
            if isinstance(x, float) or (oper == 0x12 and x < 0):     # infinity / NaN
                v = -x if oper == 0x0D else abs(x) if oper == 0x0F else x if oper != 0x12 or x > 0 or x != x else NaN(1)
                self.fp_store(a, 0, v); return
            if oper == 0x0D: v = -x
            elif oper == 0x0F: v = abs(x)
            elif oper == 0x14: v = Fraction(self.round_even(x))
            elif oper == 0x16: v = Fraction(int(x))                 # truncate toward zero
            elif oper == 0x12: v = fraction_sqrt(x)
            elif oper == 0x1A:                                      # logb: the binary exponent
                if x == 0: v = float('-inf')
                else:
                    e = abs(x).numerator.bit_length() - abs(x).denominator.bit_length()
                    while Fraction(2) ** e > abs(x): e -= 1
                    while Fraction(2) ** (e + 1) <= abs(x): e += 1
                    v = Fraction(e)
            else: raise StopRun('FP68K operation $%04X; %s' % (op, self.context()))
            self.fp_store(a, 0, v); return
        if oper == 0x0B:                                            # binary -> decimal
            dst = self.popl(); src = self.popl(); form = self.popl()
            self.w(dst, decimal_record(self.fp_load(src, fmt), self.r8(form), self.r16s(form + 2)))   # decform.style is a byte
            return
        dst = self.popl(); src = self.popl()
        if oper == 0x09:                                            # decimal -> binary
            self.fp_store(dst, fmt, read_decimal(self.r(src, 26))); return
        if oper == 0x0E: self.fp_store(dst, 0, self.fp_load(src, fmt)); return
        if oper == 0x10: self.fp_store(dst, fmt, self.fp_load(src, 0)); return
        if oper == 0x18:                                            # scalb: dst * 2^src (an integer)
            x, n = self.fp_load(dst, 0), self.r16s(src)
            self.fp_store(dst, 0, x if isinstance(x, float) else x * Fraction(2) ** n); return
        if oper == 0x1C:                                            # class of src into the integer dst
            x = self.fp_load(src, fmt)
            neg = (x < 0) if not isinstance(x, float) or x == x else False
            c = 2 if isinstance(x, float) and x != x else 3 if isinstance(x, float) else 4 if x == 0 else 5
            self.w16(dst, -c if neg else c); return
        if oper == 0x11:                                            # copysign: dst gets src's sign
            x, y = self.fp_load(dst, 0), self.fp_load(src, 0)
            self.fp_store(dst, 0, abs(x) if y >= 0 else -abs(x)); return
        x, y = self.fp_load(dst, 0), self.fp_load(src, fmt)
        if isinstance(x, float) or isinstance(y, float) or (oper in (0x06, 0x0C) and y == 0):
            return self.fp_special(op, dst, x, y)
        if oper == 0x00: self.fp_store(dst, 0, x + y)
        elif oper == 0x02: self.fp_store(dst, 0, x - y)
        elif oper == 0x04: self.fp_store(dst, 0, x * y)
        elif oper == 0x06: self.fp_store(dst, 0, x / y)
        elif oper == 0x0C:                                          # IEEE remainder
            n = self.round_even(x / y); self.fp_store(dst, 0, x - n * y)
        elif oper in (0x08, 0x0A):                                  # compare: CCR as CMP dst,src
            ccr = 0x04 if x == y else (0x08 | 0x01 if x < y else 0x00)
            self.set_ccr(ccr)
        else:
            raise StopRun('FP68K operation $%04X; %s' % (op, self.context()))

    def set_ccr(self, ccr):
        """set the condition codes; writing SR makes Unicorn switch stacks, so A7 is put back"""
        sp = self.reg(A[7])
        self.mu.reg_write(UC_M68K_REG_SR, (self.reg(UC_M68K_REG_SR) & ~0x1F) | ccr)
        self.setreg(A[7], sp)

    def fp_special(self, op, dst, x, y):
        """an operation with an infinity, a NaN or a zero divisor, in IEEE doubles"""
        oper = op & 0xFF
        xf, yf = float(x), float(y)
        inf = float('inf')
        nan = NaN({0x00: 2, 0x02: 2, 0x04: 8, 0x06: 4, 0x0C: 9}.get(oper, 0x11))
        if oper not in (0x08, 0x0A) and (xf != xf or yf != yf):
            self.fp_store(dst, 0, x if xf != xf else y); return       # a NaN goes through
        if oper in (0x08, 0x0A):
            ccr = 0x02 if xf != xf or yf != yf else 0x04 if xf == yf else (0x09 if xf < yf else 0x00)
            self.set_ccr(ccr); return
        if oper == 0x06 and yf == 0:
            v = nan if xf == 0 or xf != xf else (inf if (xf < 0) == str(yf).startswith('-') else -inf)
        elif oper == 0x0C:
            v = nan if yf == 0 or xf in (inf, -inf) or xf != xf or yf != yf else (x if yf in (inf, -inf) else nan)
        else:
            try:
                v = {0x00: lambda: xf + yf, 0x02: lambda: xf - yf, 0x04: lambda: xf * yf, 0x06: lambda: xf / yf}[oper]()
            except KeyError:
                raise StopRun('FP68K operation $%04X; %s' % (op, self.context()))
            if v != v: v = nan
        if v == v and v not in (inf, -inf):
            v = Fraction(v)
        self.fp_store(dst, 0, v)

    def elems68k(self):
        """SANE elementary functions, computed in IEEE doubles (not to the last extended bit)"""
        import math
        op = self.popw() & 0xFFFF
        oper = op & 0xFF
        inf = float('inf')
        nan = NaN(33 if oper in (0x18, 0x1A, 0x1C) else 34 if oper == 0x1E else 37 if oper in (0x10, 0x12) else 36)
        if op & 0x4000:
            raise StopRun('Elems68K operation $%04X (financial) not implemented; %s' % (op, self.context()))
        if op & 0x8000:                                             # x^i, x^y: dst x, src i or y
            dst = self.popl(); src = self.popl()
            y = self.fp_load(src, 0x2000 if oper == 0x10 else 0)
        else:
            dst = self.popl(); y = None
        x = self.fp_load(dst, 0)
        if oper == 0x20:                                            # randomx
            self.fp_store(dst, 0, Fraction((16807 * int(x)) % 2147483647)); return
        if oper == 0x10 and not isinstance(x, float) and not isinstance(y, float) and (x != 0 or y >= 0) and abs(y) <= 4096:
            self.fp_store(dst, 0, x ** int(y) if x != 0 or y > 0 else Fraction(1 if y == 0 else 0)); return   # exact
        def f(xf, yf):
            if oper == 0x00: return math.log(xf) if xf > 0 else (-inf if xf == 0 else nan)
            if oper == 0x02: return math.log2(xf) if xf > 0 else (-inf if xf == 0 else nan)
            if oper == 0x04: return math.log1p(xf) if xf > -1 else (-inf if xf == -1 else nan)
            if oper == 0x06: return math.log1p(xf) / math.log(2) if xf > -1 else (-inf if xf == -1 else nan)
            if oper == 0x08: return math.exp(xf)
            if oper == 0x0A: return 2.0 ** xf
            if oper == 0x0C: return math.expm1(xf)
            if oper == 0x0E: return 2.0 ** xf - 1
            if oper in (0x10, 0x12):
                if xf == 0: return inf if yf < 0 else (1.0 if yf == 0 else 0.0)
                if xf < 0 and yf != int(yf): return nan
                return xf ** yf
            if oper == 0x18: return math.sin(xf)
            if oper == 0x1A: return math.cos(xf)
            if oper == 0x1C: return math.tan(xf)
            if oper == 0x1E: return math.atan(xf)
            raise StopRun('Elems68K operation $%04X; %s' % (op, self.context()))
        try:
            v = f(float(x), float(y) if y is not None else None)
        except OverflowError:
            v = inf
        except ValueError:
            v = nan
        if isinstance(v, complex) or v != v: v = nan
        if x != x: v = x                                          # a NaN goes through
        if v == v and v not in (inf, -inf):
            v = Fraction(v)
        self.fp_store(dst, 0, v)

    def decstr68k(self):
        """Binary-Decimal Conversion Package: NumToString, StringToNum (registers)"""
        sel = self.popw()
        if sel == 0:                                               # NumToString(D0, A0)
            n = self.reg(D[0]); n = n - (1 << 32) if n & 0x80000000 else n
            s = str(n).encode(); self.w(self.reg(A[0]), bytes([len(s)]) + s); return
        if sel == 1:                                               # StringToNum(A0) -> D0
            s = self.pstr(self.reg(A[0])); neg = s[:1] == b'-'
            if s[:1] in (b'-', b'+'): s = s[1:]
            v = 0
            for c in s:                                            # no checking, like the ROM
                v = (v * 10 + c - 0x30) & 0xFFFFFFFF
            self.setreg(D[0], -v if neg else v); return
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
