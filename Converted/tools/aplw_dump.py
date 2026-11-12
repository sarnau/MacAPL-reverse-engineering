#!/usr/bin/env python3
"""Dump a MacAPL 2.11 workspace file ('APLw', the data fork).

Follows Extracted/MacAPL/workspace-format.md, which describes the format as
MacAPL's loader (CODE 44) reads it, and checks what the loader requires:
the version, the name ids, and constants at even offsets.

usage: aplw_dump.py FILE [--quiet]
"""
import struct, sys

ELEM = [0, 1, 4, 10, 1, 1, 4, 8, 4, 4, 4, 12, 4, 1, 1, 0]       # gElemSize
TYPES = {0: 'none', 1: 'char', 2: 'int', 3: 'float', 4: 'bytebool', 5: 'tokens', 6: 'nested',
         7: 'symtab', 8: 'function', 9: 'workspace', 10: 'valuestack', 11: 'execstack',
         12: 'pict', 13: 'bits', 14: 'picturebits', 15: '?'}


def apl_text(b):
    """APL-font bytes for display: quad and quote-quad as such, other non-ASCII as \\xNN"""
    glyph = {0xC2: '⎕', 0xB2: '⍞', 0xC7: '⍝', 0xD2: '←'}
    return ''.join(glyph.get(c, chr(c) if 32 <= c < 127 else '\\x%02X' % c) for c in b)


class Reader:
    def __init__(self, data, quiet):
        self.d, self.pos, self.quiet, self.problems = data, 0, quiet, []
        self.records = 0

    def say(self, depth, text):
        if not self.quiet:
            print('  ' * depth + text)

    def record(self):
        if self.pos + 8 > len(self.d):
            raise EOFError('record head past the end at %d' % self.pos)
        rid, size = struct.unpack_from('>II', self.d, self.pos)
        start = self.pos + 8
        if start + size > len(self.d):
            raise EOFError('block of %d bytes past the end at %d' % (size, start))
        self.pos = start + size
        self.records += 1
        return rid, self.d[start:start + size], start

    def tree(self, depth, what):
        rid, b, at = self.record()
        size, flags, _, _, name, typ, rank, sysid = struct.unpack_from('>IBBHIBBH', b)
        data_at = 0x10 + ((4 * rank) & 0xFF)
        count = (size - 0x10 - ((4 * rank) & 0xFF)) // ELEM[typ] if ELEM[typ] else 0
        shape = struct.unpack_from('>%dI' % rank, b, 0x10) if rank and 0x10 + 4 * rank <= len(b) else ()
        nm = ''
        if name:
            nid, nb, _ = self.record()
            if nid != name:
                self.problems.append('name id %08X != name field %08X at %d' % (nid, name, at))
            nm = apl_text(nb)
        self.say(depth, '%s: %s%s %s count %d%s%s' % (
            what, TYPES[typ], ' "%s"' % nm if name else '', 'shape %s' % (shape,) if rank else 'scalar',
            count, ' sysid %d' % sysid if sysid else '', ' (%d bytes at %d)' % (len(b), at)))
        data = b[data_at:size]
        if typ == 5:
            i, n = 0, count
            while i < n:
                if data[i] == 0x25:
                    if (data_at + i + 1) & 1:
                        self.problems.append('constant slot at an odd offset at %d' % (at + data_at + i + 1))
                    if i + 5 >= n:
                        self.problems.append('constant in the last 5 bytes at %d' % (at + data_at + i))
                    self.tree(depth + 1, 'constant at +%d' % i)
                    i += 6
                else:
                    i += 1
        elif typ == 7:
            for k in range(count):
                self.tree(depth + 1, 'entry %d' % k)
        elif typ == 8 and sysid == 0:
            if count == 1 or (count == 0):
                self.problems.append('user function with count %d at %d: the loader can\'t read it' % (count, at))
            self.tree(depth + 1, 'locals')
            if count - 2 > 0:
                _, hb, _ = self.record()
                self.say(depth + 1, 'header: %d bytes "%s"' % (len(hb), apl_text(hb)))
                for k in range(count - 2):
                    self.tree(depth + 1, 'line %d' % (k + 1))
        elif typ == 9:
            for part in ('symbols', 'control stack', 'value stack'):
                self.tree(depth + 1, part)
        elif typ == 12:
            _, pb, _ = self.record()
            self.say(depth + 1, 'picture: %d bytes' % len(pb))


def main():
    path = sys.argv[1]
    quiet = '--quiet' in sys.argv
    d = open(path, 'rb').read()
    version = struct.unpack_from('>h', d, 0)[0]
    print('%s: %d bytes, version %d%s' % (path, len(d), version, '' if version == 6 else ' (the loader wants 6)'))
    r = Reader(d, quiet)
    r.pos = 26
    r.tree(0, 'workspace')
    print('%d records; the tree ends at %d of %d bytes' % (r.records, r.pos, len(d)))
    for p in r.problems:
        print('PROBLEM:', p)
    sys.exit(1 if r.problems or version != 6 else 0)


main()
