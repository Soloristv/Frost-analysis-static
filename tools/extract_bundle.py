"""Extract the .NET single-file bundle payload from FrostSetup.exe.

The apphost carries a trailing index: for each entry
    int64 offset, int64 size, int64 compressed_size, uint8 type, uint8 name_len, char[name_len] name
Offsets are absolute file offsets. compressed_size == 0 means stored.
type: 0 = content, 1 = assembly, 2 = native binary, 3 = deps.json, 4 = runtimeconfig.json
"""
import os
import struct
import sys
import zlib

SRC = r"C:\Users\user\AppData\Local\Frost\FrostSetup.exe"
OUT = r"C:\Users\user\AppData\Local\Frost\re\bundle"


def parse_index(data):
    end = len(data)
    for start in range(end - 200000, end - 100):
        records = []
        pos = start
        while pos < end:
            if pos + 26 > end:
                records = None
                break
            off, size, csize = struct.unpack_from("<qqq", data, pos)
            pos += 24
            etype = data[pos]
            name_len = data[pos + 1]
            pos += 2
            name = data[pos:pos + name_len]
            if not (3 <= name_len <= 200) or not all(32 <= c < 127 for c in name):
                records = None
                break
            if not (0 < off < end and 0 < size < end and 0 <= csize <= size):
                records = None
                break
            records.append((off, size, csize, etype, name.decode()))
            pos += name_len
        if not records or len(records) < 100:
            continue
        chained = sum(1 for a, b in zip(records, records[1:])
                      if a[0] + (a[2] or a[1]) == b[0])
        if chained >= len(records) - 2:
            return start, records
    raise SystemExit("bundle index not found")


def main():
    data = open(SRC, "rb").read()
    start, records = parse_index(data)
    print(f"index at 0x{start:x}, {len(records)} entries")
    os.makedirs(OUT, exist_ok=True)
    manifest = []
    for off, size, csize, etype, name in records:
        blob = data[off:off + (csize or size)]
        if csize:
            blob = zlib.decompress(blob, -15)
        assert len(blob) == size, (name, len(blob), size)
        dest = os.path.join(OUT, name.replace("/", os.sep))
        os.makedirs(os.path.dirname(dest) or OUT, exist_ok=True)
        with open(dest, "wb") as fh:
            fh.write(blob)
        manifest.append((name, etype, size, csize))
    with open(os.path.join(OUT, "_manifest.tsv"), "w", encoding="utf-8") as fh:
        for name, etype, size, csize in manifest:
            fh.write(f"{etype}\t{size}\t{csize}\t{name}\n")
    print(f"extracted {len(manifest)} files, "
          f"{sum(m[2] for m in manifest)} bytes")


if __name__ == "__main__":
    main()
