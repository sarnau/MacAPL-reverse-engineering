"""Compare an application linked by the Consulair Linker with MacAPL, resource by resource.

The jump table's order follows the linker's symbol hash of the original names (see
jtpredict.py), which the reconstruction doesn't have, so CODE 0 and every jump-table
offset in the code are compared through what they point at: a 16-bit word that differs
counts as equal when both are jump-table offsets of entries for the same segment and
offset. Everything else must be identical.

    python3 Reconstructed/consulair/link/compare_link.py LINKED.rsrc [SEG ...]
"""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
RAW = os.path.join(ROOT, 'Extracted', 'MacAPL', 'raw', 'CODE')
sys.path.insert(0, HERE)
import resfork


def jt(code0):
    n = struct.unpack('>L', code0[8:12])[0] // 8
    return {32 + 8 * i: struct.unpack('>HxxHxx', code0[16 + 8 * i:24 + 8 * i])[::-1] for i in range(n)}


def target(t, v):
    """an A5 offset that is a jump-table entry -> (segment, offset); also the entry+2 a jsr uses"""
    if v in t:
        return ('entry',) + t[v]
    if v - 2 in t:
        return ('call',) + t[v - 2]
    return None


def compare(mine, mac, tm, tc):
    """[(offset, mine word, MacAPL word)] that no jump-table mapping explains; the
    segment header's first word (its first entry's offset) is compared the same way"""
    bad, i = [], 0
    if len(mine) != len(mac):
        return [('length', len(mine), len(mac))]
    while i < len(mine):
        if mine[i] == mac[i]:
            i += 1
            continue
        j = i & ~1
        a, b = struct.unpack('>H', mine[j:j + 2])[0], struct.unpack('>H', mac[j:j + 2])[0]
        ta, tb = target(tm, a), target(tc, b)
        if j == 2 and ta is None:             # the header's first-entry offset (word at +2)
            ta, tb = target(tm, a + 32), target(tc, b + 32)
        if ta is None or ta != tb:
            bad.append((j, a, b))
        i = j + 2
    return bad


def main():
    r = resfork.read(sys.argv[1])
    segs = [int(x) for x in sys.argv[2:]] or sorted(k[1] for k in r if k[0] == 'CODE')
    c0 = open(os.path.join(RAW, '0.bin'), 'rb').read()
    tm, tc = jt(r[('CODE', 0)]), jt(c0)
    total = 0
    for n in segs:
        p = os.path.join(RAW, '%d.bin' % n)
        if not os.path.exists(p):
            print('CODE %d: not in MacAPL' % n)
            continue
        mine, mac = r[('CODE', n)], open(p, 'rb').read()
        if n == 0:
            hdr = mine[:16] == c0[:16]
            same = sorted(tm.values()) == sorted(tc.values())
            print('CODE 0: header %s; entries %s' % ('identical' if hdr else 'differs: %s vs %s' % (mine[:16].hex(), c0[:16].hex()),
                  'the same set (%d)' % len(tc) if same else 'differ: %d only here, %d only in MacAPL' % (
                      len(set(tm.values()) - set(tc.values())), len(set(tc.values()) - set(tm.values())))))
            continue
        bad = compare(mine, mac, tm, tc)
        total += len(bad)
        print('CODE %d: %s' % (n, 'identical through the jump table' if not bad else
              '%d difference%s, first %s' % (len(bad), 's' * (len(bad) > 1),
              ', '.join(b[0] if isinstance(b[0], str) else '$%X: %04X vs %04X' % b for b in bad[:4]))))
    return total


if __name__ == '__main__':
    main()
