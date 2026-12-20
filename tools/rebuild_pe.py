"""Rebuild a loadable PE from a memory dump of an unpacked image.

Usage: python rebuild_pe.py <dump.bin> <dump.json> <out.exe> [--drop .UPX0,.UPX1,.UPX2]
"""
import json
import os
import struct
import sys

SECTION_HDR = 40


def align(v, a):
    return (v + a - 1) & ~(a - 1)


def find_crt_entry(data, text_lo, text_hi):
    """MSVC x64 mainCRTStartup: sub rsp,28h ; call rel32 ; add rsp,28h ; jmp rel32"""
    hits = []
    pat = bytes.fromhex("4883ec28e8")
    for i in range(text_lo, text_hi - 24):
        if data[i:i + 5] == pat and data[i + 9:i + 13] == bytes.fromhex("4883c428e9"):
            hits.append(i)
    return hits


def main():
    dump_path, meta_path, out_path = sys.argv[1], sys.argv[2], sys.argv[3]
    drop = set()
    if "--drop" in sys.argv:
        drop = set(sys.argv[sys.argv.index("--drop") + 1].split(","))
    data = open(dump_path, "rb").read()
    meta = json.load(open(meta_path))
    base = int(meta["base"], 16)

    e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
    nsec = struct.unpack_from("<H", data, e_lfanew + 6)[0]
    opt_size = struct.unpack_from("<H", data, e_lfanew + 20)[0]
    opt = e_lfanew + 24
    magic = struct.unpack_from("<H", data, opt)[0]
    assert magic == 0x20B, hex(magic)
    size_of_headers = struct.unpack_from("<I", data, opt + 0x3C)[0]
    size_of_image = struct.unpack_from("<I", data, opt + 0x38)[0]
    dd_off = opt + 0x70

    sec_off = opt + opt_size
    sections = []
    for i in range(nsec):
        o = sec_off + i * SECTION_HDR
        name = data[o:o + 8].rstrip(b"\0").decode("latin1")
        vsize, va, rsize, rptr = struct.unpack_from("<IIII", data, o + 8)
        chars = struct.unpack_from("<I", data, o + 36)[0]
        sections.append({"name": name, "vsize": vsize, "va": va, "chars": chars, "hdr": o})

    hits = find_crt_entry(data, 0x1000, 0x666000)
    print("CRT-entry pattern hits:", [hex(h) for h in hits[:10]], "count", len(hits))

    hdr = bytearray(data[:size_of_headers])
    base_override = None
    if "--base" in sys.argv:
        base_override = int(sys.argv[sys.argv.index("--base") + 1], 0)
    ep_override = 0x645A90
    if "--ep" in sys.argv:
        ep_override = int(sys.argv[sys.argv.index("--ep") + 1], 0)
    cursor = align(size_of_headers, 0x1000)
    body = bytearray(cursor)
    kept = []
    for s in sections:
        if s["name"] in drop:
            # wipe the directory entry (mark section unused / zero sized)
            o = s["hdr"]
            struct.pack_into("<IIII", hdr, o + 8, 0, s["va"], 0, 0)
            hdr[o:o + 8] = b"\0" * 8
            continue
        raw = data[s["va"]:s["va"] + s["vsize"]]
        rsize = align(max(s["vsize"], 1), 0x1000)
        struct.pack_into("<II", hdr, s["hdr"] + 16, rsize, cursor)
        nxt = cursor + rsize
        body += raw + b"\0" * (rsize - len(raw))
        body += b"\0" * (align(nxt, 0x1000) - nxt)
        cursor = align(nxt, 0x1000)
        kept.append((s["name"], hex(s["va"]), hex(s["vsize"])))

    # clear all data directories - the in-memory header keeps the packer's
    for i in range(16):
        struct.pack_into("<II", hdr, dd_off + i * 8, 0, 0)
    struct.pack_into("<I", hdr, opt + 0x10, ep_override)
    struct.pack_into("<I", hdr, opt + 0x38, size_of_image)
    if base_override is not None:
        struct.pack_into("<Q", hdr, opt + 0x18, base_override)
        dyn = struct.unpack_from("<H", hdr, opt + 0x46)[0]
        struct.pack_into("<H", hdr, opt + 0x46, dyn & ~0x40)  # clear DYNAMIC_BASE

    out = bytes(hdr) + bytes(body[len(hdr):])
    with open(out_path, "wb") as fh:
        fh.write(out)
    print("wrote", out_path, len(out), "sections kept:", kept)


if __name__ == "__main__":
    main()
