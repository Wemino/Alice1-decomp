import hashlib
import struct
import sys
from pathlib import Path

SRC = Path(__file__).resolve().parent / "src"

LOADING = [
    ("loading_image.h", "GIMP_IMAGE", 128, 128, 0x12E7C8, 30168),
    ("loading_en.h", "EN_LOADING", 256, 32, 0x135DA8, 4654),
    ("loading_fr.h", "FR_LOADING", 256, 32, 0x136FD8, 6406),
    ("loading_es.h", "ES_LOADING", 256, 32, 0x1388E0, 6500),
    ("loading_de.h", "DE_LOADING", 256, 32, 0x13A248, 7905),
]

GIMP_HEADER = r"""#define %(name)s_WIDTH (%(width)d)
#define %(name)s_HEIGHT (%(height)d)
#define %(name)s_BYTES_PER_PIXEL (4)
#define %(name)s_RLE_PIXEL_DATA ((unsigned char*) %(name)s_rle_pixel_data)
#define %(name)s_RUN_LENGTH_DECODE(image_buf, rle_data, size, bpp) do \
{ unsigned int __bpp; unsigned char *__ip; const unsigned char *__il, *__rd; \
  __bpp = (bpp); __ip = (image_buf); __il = __ip + (size) * __bpp; \
  __rd = (rle_data); if (__bpp > 3) { \
    while (__ip < __il) { unsigned int __l = *(__rd++); \
      if (__l & 128) { __l = __l - 128; \
        do { memcpy (__ip, __rd, 4); __ip += 4; } while (--__l); __rd += 4; \
      } else { __l *= 4; memcpy (__ip, __rd, __l); \
               __ip += __l; __rd += __l; } } \
  } else { \
    while (__ip < __il) { unsigned int __l = *(__rd++); \
      if (__l & 128) { __l = __l - 128; \
        do { memcpy (__ip, __rd, 3); __ip += 3; } while (--__l); __rd += 3; \
      } else { __l *= 3; memcpy (__ip, __rd, __l); \
               __ip += __l; __rd += __l; } } \
  } } while (0)
static const unsigned char %(name)s_rle_pixel_data[%(size)d + 1] =
"""


def c_string(data):
    lines, line, octal = [], '"', False
    for byte in data:
        char = chr(byte)
        if byte < 32 or byte > 126 or (octal and char in "01234567"):
            token = "\\%o" % byte
            octal = True
        else:
            token = "\\" + char if char in '"\\?' else char
            octal = False
        if len(line) + len(token) > 77:
            lines.append(line + '"')
            line = '"'
        line += token
    return "(" + "\n".join(lines + [line + '");']) + "\n"


def write(path, data):
    path.write_bytes(data)
    print("wrote", path.relative_to(SRC.parent))


if len(sys.argv) != 2:
    sys.exit("usage: extract_assets.py alice.exe")
exe = Path(sys.argv[1]).read_bytes()
if hashlib.sha256(exe).hexdigest() != "08bcbe4b549633b24c90a1ab36bf516bd8873432c68b37248c98ee4225506e50":
    sys.exit("%s is not the alice.exe from 2011" % sys.argv[1])

for filename, name, width, height, offset, size in LOADING:
    header = GIMP_HEADER % dict(name=name, width=width, height=height, size=size)
    text = header + c_string(exe[offset:offset + size])
    write(SRC / "renderer" / filename, text.replace("\n", "\r\n").encode("latin-1"))

dib = exe[0x162FC0:0x162FC0 + 205866]
header = struct.pack("<2sIHHI", b"BM", 14 + len(dib), 0, 0, 14 + 40 + 256 * 4)
write(SRC / "win32" / "background.bmp", header + dib)

group = exe[0x195CC0:0x195CC0 + 18]
image = exe[0x1953EC:0x1953EC + 2216]
write(SRC / "win32" / "qe3.ico", group + struct.pack("<I", len(group) + 4) + image)