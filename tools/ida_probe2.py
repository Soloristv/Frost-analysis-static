"""IDA 9.5 probe v2: find xrefs to string/data targets and dump the referring functions.

Run:
  idat.exe -A -S"re/ida_probe2.py" "re/ida/<name>.i64"

Env:
  FROST_RE_OUT     -> output text file
  FROST_RE_TARGETS -> comma separated entries: label=0xADDR (or plain 0xADDR)
  FROST_RE_MAX     -> max functions to dump per target (default 3)
  FROST_RE_MODE    -> "pseudo" (Hex-Rays, default) or "disasm"
  FROST_RE_WINDOW  -> how many bytes before/after a target to check for xrefs (default 0)
"""
import os

import ida_auto
import ida_funcs
import ida_hexrays
import ida_lines
import ida_name
import idaapi
import idautils

OUT = os.environ.get("FROST_RE_OUT", r"C:\Users\user\AppData\Local\Frost\re\ida\probe2_out.txt")
TARGETS = os.environ.get("FROST_RE_TARGETS", "")
MAXF = int(os.environ.get("FROST_RE_MAX", "3"))
MODE = os.environ.get("FROST_RE_MODE", "pseudo")
WINDOW = int(os.environ.get("FROST_RE_WINDOW", "0"))

ida_auto.auto_wait()
if MODE == "pseudo":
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


def dump_func(fh, ea, fname):
    fh.write("\n----- FUNCTION %s 0x%X -----\n" % (fname, ea))
    if MODE == "pseudo":
        try:
            cf = ida_hexrays.decompile(ea)
        except Exception as exc:  # noqa: BLE001
            fh.write("DECOMPILE FAILED: %r\n" % (exc,))
            cf = None
        if cf:
            fh.write(str(cf) + "\n")
            return
    f = ida_funcs.get_func(ea)
    if not f:
        fh.write("no function\n")
        return
    for item in idautils.FuncItems(f.start_ea):
        fh.write("%016X  %s\n" % (item, ida_lines.tag_remove(ida_lines.generate_disasm_line(item, 0) or "")))


def main():
    targets = parse_targets()
    with open(OUT, "w", encoding="utf-8", errors="replace") as fh:
        for label, addr in targets:
            fh.write("\n================ TARGET %s 0x%X ================\n" % (label, addr))
            fh.write("name=%s\n" % (ida_name.get_name(addr),))
            sites = []
            probes = [addr]
            if WINDOW:
                probes = list(range(addr - WINDOW, addr + WINDOW + 1))
            for a in probes:
                for ref in idautils.XrefsTo(a, 0):
                    if ref.frm not in [s[0] for s in sites]:
                        sites.append((ref.frm, a, ref.type))
            fh.write("sites=%d\n" % len(sites))
            funcs = []
            for frm, a, typ in sites[:12]:
                f = ida_funcs.get_func(frm)
                fname = ida_funcs.get_func_name(f.start_ea) if f else "?"
                fh.write("  xref from 0x%X -> 0x%X type=%d func=%s\n" % (frm, a, typ, fname))
                if not f:
                    try:
                        ida_funcs.add_func(frm)
                        f = ida_funcs.get_func(frm)
                        if f:
                            fname = ida_funcs.get_func_name(f.start_ea)
                            fh.write("    created function %s 0x%X\n" % (fname, f.start_ea))
                    except Exception as exc:  # noqa: BLE001
                        fh.write("    add_func failed: %r\n" % (exc,))
                if f and f.start_ea not in funcs:
                    funcs.append(f.start_ea)
            if not funcs and sites:
                funcs = []
            for ea in funcs[:MAXF]:
                dump_func(fh, ea, ida_funcs.get_func_name(ea))
            if not sites:
                # show what the bytes at the target look like, and the nearest defined names
                try:
                    disp = ida_bytes.get_strlit_contents(addr, 48, 0)
                except Exception:
                    disp = None
                fh.write("  no xrefs; bytes=%r\n" % (disp,))
            fh.flush()
    idaapi.qexit(0)


main()
