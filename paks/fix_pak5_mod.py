import struct
import sys

FOLDERS = {
    "CardGuard/CardGuard_club": "cardguard_club",
    "CardGuard/CardGuard_Diamond": "cardguard_diamond",
    "CardGuard/CardGuard_Heart": "cardguard_heart",
    "CardGuard/CardGuard_Spade": "cardguard_spade",
    "Cheshire_Cat": "cheshire",
    "MorckTurtle": "mock_turtle",
}



def rename(lengths, start, name, new):
    pad = len(name) - len(new)
    extra = struct.unpack_from("<H", data, lengths + 2)[0]
    struct.pack_into("<HH", data, lengths, len(new), extra + pad)
    data[start:start + len(name)] = new.encode() + (struct.pack("<HH", 0, pad - 4) + bytes(pad - 4) if pad else b"")


if len(sys.argv) != 2:
    sys.exit("usage: fix_pak5_mod.py pak5_mod.pk3")

with open(sys.argv[1], "r+b") as f:
    data = bytearray(f.read())
    end = data.rfind(b"PK\x05\x06")
    count, pos = struct.unpack_from("<H4xI", data, end + 10)
    for _ in range(count):
        name_len, extra_len, comment_len = struct.unpack_from("<3H", data, pos + 28)
        local = struct.unpack_from("<I", data, pos + 42)[0]
        name = data[pos + 46:pos + 46 + name_len].decode()
        new = name
        for old, folder in FOLDERS.items():
            new = new.replace("/%s/" % old, "/%s/" % folder)
        if new != name:
            print("renamed", name, "to", new)
            rename(pos + 28, pos + 46, name, new)
            rename(local + 26, local + 30, name, new)
        pos += 46 + name_len + extra_len + comment_len
    f.seek(0)
    f.write(data)
