"""Report xrefs to an address range in an IDA database.
Run: idat.exe -A -S"re/ida_range.py" "<db.i64>"
Env: FROST_RE_OUT, FROST_RE_RANGES = "0xSTART-0xEND,0xSTART-0xEND"
"""
import os

import ida_auto
import ida_funcs
import ida_name
import idautils

OUT = os.environ.get("FROST_RE_OUT", r"C:\Users\user\AppData\Local\Frost\re\ida\range_out.txt")
RANGES = os.environ.get("FROST_RE_RANGES", "")

ida_auto.auto_wait()

ranges = []
for part in RANGES.split(","):
    part = part.strip()
    if "-" in part:
        a, b = part.split("-", 1)
        ranges.append((int(a, 16), int(b, 16)))

with open(OUT, "w", encoding="utf-8", errors="replace") as fh:
    for a, b in ranges:
        fh.write("\n=== range 0x%X - 0x%X ===\n" % (a, b))
        count = 0
        for ea in range(a, b):
            for ref in idautils.XrefsTo(ea, 0):
                f = ida_funcs.get_func(ref.frm)
                fname = ida_funcs.get_func_name(f.start_ea) if f else "?"
                nm = ida_name.get_name(ea) or ""
                fh.write("from 0x%X type=%d func=%s%s -> 0x%X\n" % (
                    ref.frm, ref.type, fname, (" %s" % nm) if nm else "", ea))
                count += 1
                if count > 4000:
                    break
            if count > 4000:
                break
        fh.write("total=%d\n" % count)
        fh.flush()

import idaapi
idaapi.qexit(0)
