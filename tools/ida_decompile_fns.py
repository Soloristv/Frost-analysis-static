"""Decompile or disassemble selected functions from an IDA 9.5 database.
Run: idat.exe -A -S"re/ida_decompile_fns.py" "<db.i64>"
Env: FROST_RE_OUT, FROST_RE_FNS="0x...,0x...", FROST_RE_MODE="pseudo"|"disasm"
"""
import os

import ida_auto
import ida_funcs
import ida_hexrays
import ida_lines
import idaapi
import idautils

OUT = os.environ.get("FROST_RE_OUT", r"C:\Users\user\AppData\Local\Frost\re\ida\fns_out.txt")
FNS = [int(x.strip(), 16) for x in os.environ.get("FROST_RE_FNS", "").split(",") if x.strip()]
MODE = os.environ.get("FROST_RE_MODE", "pseudo")

ida_auto.auto_wait()
if MODE == "pseudo":
    ida_hexrays.init_hexrays_plugin()

with open(OUT, "w", encoding="utf-8", errors="replace") as fh:
    for addr in FNS:
        f = ida_funcs.get_func(addr)
        if not f:
            fh.write("\n===== no function at 0x%X =====\n" % addr)
            continue
        fh.write("\n===== %s  0x%X - 0x%X  size=%d =====\n" % (
            ida_funcs.get_func_name(f.start_ea), f.start_ea, f.end_ea, f.end_ea - f.start_ea))
        if MODE == "pseudo":
            try:
                cf = ida_hexrays.decompile(f.start_ea)
            except Exception as exc:  # noqa: BLE001
                fh.write("DECOMPILE FAILED: %r\n" % (exc,))
                cf = None
            if cf:
                fh.write(str(cf) + "\n")
                fh.flush()
                continue
        for ea in idautils.FuncItems(f.start_ea):
            fh.write("%016X  %s\n" % (ea, ida_lines.tag_remove(ida_lines.generate_disasm_line(ea, 0) or "")))
        fh.flush()
idaapi.qexit(0)
