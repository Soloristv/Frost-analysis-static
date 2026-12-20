"""Dump the disassembly listing of selected functions from an IDA 9.5 database (headless).

Run:
  idat.exe -A -S"re\\ida_disasm_fn.py" "<db.i64>"
Env:
  FROST_RE_OUT -> output text file
  FROST_RE_FN  -> comma separated function addresses (hex), e.g. 0x140014580
"""
import os

import ida_auto
import ida_funcs
import ida_lines
import idautils

OUT = os.environ.get("FROST_RE_OUT", r"C:\Users\user\AppData\Local\Frost\re\ida\disasm_fn.txt")
FNS = [int(x.strip(), 16) for x in os.environ.get("FROST_RE_FN", "").split(",") if x.strip()]

ida_auto.auto_wait()

with open(OUT, "w", encoding="utf-8", errors="replace") as fh:
    for addr in FNS:
        f = ida_funcs.get_func(addr)
        if not f:
            fh.write("no function at 0x%X\n" % addr)
            continue
        fh.write("\n===== %s  0x%X - 0x%X  size=%d =====\n" % (
            ida_funcs.get_func_name(f.start_ea), f.start_ea, f.end_ea, f.end_ea - f.start_ea))
        for ea in idautils.FuncItems(f.start_ea):
            fh.write("%016X  %s\n" % (ea, ida_lines.tag_remove(ida_lines.generate_disasm_line(ea, 0) or "")))
