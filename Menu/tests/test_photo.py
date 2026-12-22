"""Verify PNG chunks, checksums, channel order and orientation without Pillow."""
from pathlib import Path
import struct
import sys
import zlib


def check(path, bgra):
    png = Path(path).read_bytes()
    assert png[:8] == b'\x89PNG\r\n\x1a\n'
    pos = 8
    chunks = {}
    for tag in (b'IHDR', b'IDAT', b'IEND'):
        length, name = struct.unpack_from('>I4s', png, pos)
        assert name == tag
        chunks[tag] = png[pos+8:pos+8+length]
        assert zlib.crc32(tag+chunks[tag]) == struct.unpack_from('>I', png, pos+8+length)[0]
        pos += 12 + length
    assert pos == len(png) and not chunks[b'IEND']
    assert struct.unpack('>IIBBBBB', chunks[b'IHDR']) == (257, 3, 8, 2, 0, 0, 0)
    expected = bytearray()
    for y in range(3):
        expected.append(0)
        for x in range(257):
            v = (y*257+x) & 255
            rgb = bytes((v, y+50, 255-v))
            expected.extend(rgb[::-1] if bgra else rgb)
    assert zlib.decompress(chunks[b'IDAT']) == expected


check(sys.argv[1], False)
check(sys.argv[2], True)
print('OK: PNG encoding, bounds, checksums, RGBA/BGRA colors and row order.')
