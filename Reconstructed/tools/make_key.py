#!/usr/bin/env python3
"""Wrap build/code47.bin into resource 'CODE' 47 and write the "MacAPL Key" file, with
the ALRT 326 ("Save changes?") the application asks the key file for.

The CODE header is the one MacAPL's jump table implies: the first entry's offset
in the table ($0A68 = 8 x 333, JT333) and the number of entries (2, JT333 and
JT334). The resource is purgeable, like MacAPL's own segments.

usage: make_key.py code47.bin outdir      (make key does this)

Writes, into outdir:
  MacAPL Key        empty data fork, the resources in the native macOS resource
                    fork, Finder type 'rsrc' and creator 'RSED'
  MacAPL Key.rsrc   the resource fork as a plain file
  MacAPL Key.bin    MacBinary II, for copying into an emulator
"""
import os, struct, subprocess, sys, time

NAME = 'MacAPL Key'
FTYPE, FCREATOR = b'rsrc', b'RSED'
JT_FIRST, JT_COUNT = 8 * 333, 2
# ALRT 326, "Save changes?": CloseWorkspace (CODE 6) calls Alert(326) when the key file
# is there, but MacAPL has no ALRT 326 (only its item list, DITL 327 "Chg"), so the key
# file must have carried it. Reconstructed: rect (80,130)-(196,380), DITL 327, stages
# $4444 (item 1, Yes, the default in every stage). Without it the alert never appears
# and Close drops the changes.
ALRT_326 = bytes.fromhex('0050008200c4017c0147') + b'\x44\x44'


def resource_fork(resources):
    """resources: [(type, id, attrs, data)] -> the bytes of a resource fork"""
    data = b''
    offsets = []
    for t, rid, attrs, d in resources:
        offsets.append(len(data))
        data += struct.pack('>I', len(d)) + d
    types = {}
    for i, (t, rid, attrs, d) in enumerate(resources):
        types.setdefault(t, []).append((rid, attrs, offsets[i]))
    ntypes = len(types)
    typelist = struct.pack('>h', ntypes - 1)
    reflists = b''
    reflist_base = 2 + 8 * ntypes
    for t, refs in types.items():
        typelist += t + struct.pack('>hH', len(refs) - 1, reflist_base + len(reflists))
        for rid, attrs, off in refs:
            reflists += struct.pack('>hhIi', rid, -1, (attrs << 24) | off, 0)
    data_off = 256
    map_off = data_off + len(data)
    typelist_off = 28
    namelist_off = typelist_off + len(typelist) + len(reflists)
    mapdata = (b'\0' * 16 + b'\0' * 4 + b'\0' * 2 + struct.pack('>HHH', 0, typelist_off, namelist_off)
               + typelist + reflists)
    head = struct.pack('>IIII', data_off, map_off, len(data), len(mapdata))
    mapdata = head + mapdata[16:]
    return head + b'\0' * (data_off - 16) + data + mapdata


def crc16_xmodem(b):
    crc = 0
    for x in b:
        crc ^= x << 8
        for _ in range(8):
            crc = ((crc << 1) ^ 0x1021) & 0xFFFF if crc & 0x8000 else (crc << 1) & 0xFFFF
    return crc


def macbinary(name, ftype, creator, data, rsrc):
    now = int(time.time()) + 2082844800          # seconds since 1904
    h = bytearray(128)
    nb = name.encode('mac_roman')
    h[1] = len(nb); h[2:2 + len(nb)] = nb
    h[65:69] = ftype; h[69:73] = creator
    struct.pack_into('>II', h, 83, len(data), len(rsrc))
    struct.pack_into('>II', h, 91, now, now)
    h[122] = h[123] = 129                        # MacBinary II
    struct.pack_into('>H', h, 124, crc16_xmodem(bytes(h[:124])))
    pad = lambda b: b + b'\0' * (-len(b) % 128)
    return bytes(h) + pad(data) + pad(rsrc)


def main():
    code = open(sys.argv[1], 'rb').read()
    out = sys.argv[2]
    # the two entry points must be branches at $0000 and $0010
    assert code[0:2] == b'\x60\x00' and code[0x10:0x12] == b'\x60\x00', 'entry branches missing'
    seg = struct.pack('>HH', JT_FIRST, JT_COUNT) + code
    fork = resource_fork([(b'CODE', 47, 0x20, seg), (b'ALRT', 326, 0x20, ALRT_326)])

    rsrc_path = os.path.join(out, NAME + '.rsrc')
    open(rsrc_path, 'wb').write(fork)
    open(os.path.join(out, NAME + '.bin'), 'wb').write(macbinary(NAME, FTYPE, FCREATOR, b'', fork))
    key = os.path.join(out, NAME)
    open(key, 'wb').close()
    try:
        open(key + '/..namedfork/rsrc', 'wb').write(fork)
        fi = FTYPE + FCREATOR + b'\0' * 24
        subprocess.run(['xattr', '-wx', 'com.apple.FinderInfo', fi.hex(), key], check=True)
    except OSError:
        print('no native resource fork here; use the .rsrc or .bin file')
    print('CODE 47: %d bytes of code; %s: %d-byte resource fork' % (len(code), NAME, len(fork)))


main()
