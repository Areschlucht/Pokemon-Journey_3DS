"""Pack Journey's walking sprites for all species currently defined in dex.h.
Run after dex.py with the same Journey 1.0.3 ROM path.
"""
from pathlib import Path
import re
import struct
import sys
from smol import unpack

rom = Path(sys.argv[1]).read_bytes()
def ptr(pos):
    address = struct.unpack_from('<I', rom, pos)[0] - 0x8000000
    assert 0 < address < len(rom)
    return address

def color(c):
    return ((c & 31) << 11) | ((c & 992) << 1) | ((c >> 10) & 31)

catalog = Path('dex.h').read_text().split('static const struct Species')[1].split('static const struct Move')[0]
species = [int(n) for n in re.findall(r'^\[(\d+)\]=', catalog, re.M)]
assert len(set(species)) == len(species) and species
data = bytearray(1550 * 4)
for n in species:
    base = 0xabb624 + 264 * (n - 1)
    assert 0 < n < 1550 and rom[base + 180:base + 184] == bytes([32, 0, 32, 0])
    tiles = unpack(rom, ptr(ptr(base + 200)))
    assert len(tiles) in (3072, 4096)
    colors = struct.unpack_from('<16H', rom, ptr(base + 244))
    # Encoded offsets are aligned, bit 0 means the right-facing art is unique.
    struct.pack_into('<I', data, 4 * n, len(data) | int(len(tiles) == 4096))
    data.extend(struct.pack('<16H', *map(color, colors)))
    data.extend(tiles)
Path('romfs/follow.bin').write_bytes(data)
print(len(species), 'followers,', len(data), 'bytes')
