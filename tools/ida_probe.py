"""IDA 9.5 targeted probe: xrefs to strings/addresses + decompile referencing functions.

Run:
  idat.exe -A -S"re\ida_probe.py" "re\ida\<name>.exe.i64"

Env:
  FROST_RE_OUT     -> output text file
  FROST_RE_TARGETS -> comma separated entries: label=0xADDR, or 0xADDR
  FROST_RE_MAX     -> max functions to decompile per target (default 4)
"""
import os
import re

import ida_auto
import ida_bytes
import ida_funcs
import ida_hexrays
import ida_kernwin
import ida_name
import ida_ua
import idaapi
import idc
import idautils

OUT = os.environ.get("FROST_RE_OUT", r"C:\Users\user\AppData\Local\Frost\re\ida\probe_out.txt")
TARGETS = os.environ.get("FROST_RE_TARGETS", "")
MAXF = int(os.environ.get("FROST_RE_MAX", "4"))

ida_auto.auto_wait()
ida_hexrays.init_hexrays_plugin()


def parse_targets():
    out = []
    for part in TARGETS.split(","):
        part = part.strip()
        if not part:
            continue
        if "=" in part:
            label, addr = part.split("=", 1)
            out.append((label, int(addr, 16)))
        else:
            out.append(("", int(part, 16)))
    return out


def probe(addr):
    lines = []
    try:
        b = ida_bytes.get_bytes(addr, 64)
    except Exception:
        b = b""
    disp = (b[:48].split(b"\x00")[0].decode("utf-8", "replace") if b else "")
    lines.append("addr=0x%X bytes=%r text=%r" % (addr, (b[:16].hex() if b else ""), disp))
    try:
        lines.append("name=%s flags=0x%X" % (ida_name.get_name(addr), ida_bytes.get_flags(addr)))
    except Exception:
        pass
    funcs = []
    for ref in idautils.XrefsTo(addr, 0):
        f = ida_funcs.get_func(ref.frm)
        fname = ida_funcs.get_func_name(f.start_ea) if f else "?"
        lines.append("  xref from 0x%X type=%d func=%s" % (ref.frm, ref.type, fname))
        if f and f.start_ea not in [x[0] for x in funcs]:
            funcs.append((f.start_ea, fname))
    # also search for movabs imm64 and lea rip references by scanning .text
    try:
        text_start = ida_segment.get_segm_by_name(".text")
    except Exception:
        text_start = None
    return lines, funcs


def main():
    targets = parse_targets()
    with open(OUT, "w", encoding="utf-8", errors="replace") as fh:
        for label, addr in targets:
            fh.write("\n================ TARGET %s 0x%X ================\n" % (label, addr))
            lines, funcs = probe(addr)
            for ln in lines:
                fh.write(ln + "\n")
            for i, (ea, fname) in enumerate(funcs):
                if i >= MAXF:
                    break
                fh.write("\n----- FUNCTION %s 0x%X -----\n" % (fname, ea))
                try:
                    cf = ida_hexrays.decompile(ea)
                    if cf:
                        fh.write(str(cf) + "\n")
                except Exception as exc:
                    fh.write("DECOMPILE FAILED: %r\n" % (exc,))
            fh.flush()
    ida_kernwin.msg("FROST_PROBE done targets=%d\n" % len(targets))


main()
idaapi.qexit(0)
