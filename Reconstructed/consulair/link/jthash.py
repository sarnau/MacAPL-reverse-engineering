def jthash(name):
    if isinstance(name, str): name = name.encode('mac_roman')
    d = 0
    for c in name:
        d = (d + c) & 0xFFFFFFFF
        d = ((d << 1) | (d >> 31)) & 0xFFFFFFFF
    while True:                      # divu.w #125 with overflow fold
        q = d // 125
        if q <= 0xFFFF: return d % 125
        d = ((d >> 16) + (d & 0xFFFF)) & 0xFFFF   # add.w: carry lost
