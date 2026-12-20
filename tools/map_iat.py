"""Resolve pointer slots in an unpacked image dump to module exports.

Usage: python map_iat.py <dump.bin> <modules.json> <out.json> [base_hex]
"""
import json
import struct
import sys


def main():
    dump, mods_path, out = sys.argv[1], sys.argv[2], sys.argv[3]
    data = open(dump, "rb").read()
    mods = json.load(open(mods_path))
    lookup = {}
    for m in mods:
        base = int(m["base"], 16) if isinstance(m["base"], str) else int(m["base"])
        for rva, nm in m["exports"].items():
            lookup[base + int(rva)] = (m["name"], nm)
    base = int(sys.argv[4], 16) if len(sys.argv) > 4 else None
    if base is None:
        side = json.load(open(dump.replace(".dump.bin", ".dump.json")))
        base = int(side["base"], 16)
    hits = {}
    for off in range(0, len(data) - 8, 8):
        v = struct.unpack_from("<Q", data, off)[0]
        if v in lookup:
            hits[base + off] = lookup[v]
    json.dump({hex(k): v for k, v in hits.items()}, open(out, "w"), indent=0)
    from collections import Counter
    print(len(hits), "slots;", Counter(v[0] for v in hits.values()).most_common(8))


if __name__ == "__main__":
    main()
