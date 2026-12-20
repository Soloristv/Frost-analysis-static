"""IDA 9.5 headless analysis harness.

Run:  idat.exe -A -S"ida_harness.py" -Lre\ida\<name>.log <binary>
Env:  FROST_RE_OUT  -> output directory for this binary's artifacts
      FROST_RE_NAME -> short name used for file naming

Emits:
  overview.json   segments, entrypoints, imports, exports, string inventory
  functions.tsv   every function: addr, name, size, flags
  pseudocode.c    Hex-Rays output for user (non-library) functions
"""
import json
import os
import sys
import time

import idaapi
import ida_auto
import ida_bytes
import ida_entry
import ida_funcs
import ida_hexrays
import ida_ida
import ida_idaapi
import ida_kernwin
import ida_lines
import ida_name
import ida_nalt
import ida_segment
import ida_strlist
import ida_ua
import ida_xref
import idc

OUT = os.environ.get("FROST_RE_OUT", r"C:\Users\user\AppData\Local\Frost\re\ida")
NAME = os.environ.get("FROST_RE_NAME", "out")
MAX_PSEUDO = int(os.environ.get("FROST_RE_MAX_PSEUDO", "2500"))

os.makedirs(OUT, exist_ok=True)


def jaddr(ea):
    return "0x%X" % ea


def iter_strlist():
    n = ida_strlist.get_strlist_qty()
    si = ida_strlist.string_info_t()
    for i in range(n):
        try:
            if not ida_strlist.get_strlist_item(si, i):
                continue
            ea, ln, st = si.ea, si.length, si.type
            raw = ida_bytes.get_strlit_contents(ea, ln, st) or b""
        except Exception:  # noqa: BLE001
            continue
        yield ea, ln, st, raw


def collect_strings():
    out = []
    for ea, ln, st, raw in iter_strlist():
        out.append({
            "ea": jaddr(ea),
            "len": ln,
            "type": st,
            "text": raw.decode("utf-8", "replace")[:600],
        })
    return out


def string_xref_scan():
    """Map every defined string to its code xref addresses."""
    refs = {}
    for ea, ln, st, raw in iter_strlist():
        sites = []
        cur = ida_xref.get_first_cref_to(ea)
        while cur != ida_idaapi.BADADDR and len(sites) < 64:
            sites.append(jaddr(cur))
            cur = ida_xref.get_next_cref_to(ea, cur)
        if sites:
            refs[jaddr(ea)] = sites
    return refs


def collect_functions():
    funcs = []
    for fi in range(ida_funcs.get_func_qty()):
        f = ida_funcs.getn_func(fi)
        if not f:
            continue
        funcs.append({
            "ea": f.start_ea,
            "name": ida_funcs.get_func_name(f.start_ea) or "",
            "size": f.size(),
            "flags": int(f.flags),
            "lib": bool(f.flags & ida_funcs.FUNC_LIB),
            "thunk": bool(f.flags & ida_funcs.FUNC_THUNK),
            "noret": bool(f.flags & ida_funcs.FUNC_NORET),
        })
    return funcs


def collect_imports():
    mods = []
    for i in range(ida_nalt.get_import_module_qty()):
        mod = ida_nalt.get_import_module_name(i) or ""
        names = []

        def cb(ea, name, ordinal):
            names.append((jaddr(ea), name or "#%d" % ordinal))
            return True

        ida_nalt.enum_import_names(i, cb)
        mods.append({"module": mod, "imports": names})
    return mods


def collect_exports():
    out = []
    for i in range(ida_entry.get_entry_qty()):
        ordn = ida_entry.get_entry_ordinal(i)
        ea = ida_entry.get_entry(ordn)
        nm = ida_entry.get_entry_name(ordn) or ""
        out.append({"ordinal": ordn, "ea": jaddr(ea), "name": nm})
    return out


def collect_segments():
    out = []
    for i in range(ida_segment.get_segm_qty()):
        seg = ida_segment.getnseg(i)
        if not seg:
            continue
        out.append({
            "name": ida_segment.get_segm_name(seg) or "",
            "start": jaddr(seg.start_ea),
            "end": jaddr(seg.end_ea),
            "perm": seg.perm,
            "type": seg.type,
            "bitness": seg.bitness,
        })
    return out


def decompile_all(funcs, out_path):
    if not ida_hexrays.init_hexrays_plugin():
        return {"hexrays": False, "written": 0}
    written = 0
    held = 0
    with open(out_path, "w", encoding="utf-8", errors="replace") as fh:
        for f in funcs:
            if f["lib"] or f["thunk"] or f["size"] < 8:
                continue
            if written >= MAX_PSEUDO:
                held += 1
                continue
            try:
                cf = ida_hexrays.decompile(f["ea"])
            except Exception as exc:  # noqa: BLE001
                fh.write("\n/* DECOMPILE FAILED %s: %r */\n" % (jaddr(f["ea"]), exc))
                continue
            if not cf:
                continue
            fh.write("\n/* ===== %s  %s  size=%d ===== */\n" % (f["name"], jaddr(f["ea"]), f["size"]))
            fh.write(str(cf))
            fh.write("\n")
            written += 1
    return {"hexrays": True, "written": written, "skipped": held}


def apply_symbols():
    """Rename resolved IAT slots so decompiled calls show API names."""
    path = os.environ.get("FROST_RE_SYMS", "")
    if not path or not os.path.exists(path):
        return 0
    import re as _re
    syms = json.load(open(path))
    n = 0
    for k, v in syms.items():
        nm = v[1] if isinstance(v, (list, tuple)) else str(v)
        clean = _re.sub(r"[^A-Za-z0-9_@?$]", "_", nm)
        if not clean or clean[0].isdigit():
            clean = "_" + clean
        if ida_name.set_name(int(k, 16), clean, ida_name.SN_NOWARN | ida_name.SN_FORCE):
            n += 1
    return n


def main():
    t0 = time.time()
    ida_auto.auto_wait()
    nsym = apply_symbols()
    try:
        ida_strlist.build_strlist()
    except Exception:  # noqa: BLE001
        pass

    funcs = collect_functions()
    overview = {
        "name": NAME,
        "input": ida_nalt.get_input_file_path(),
        "idb": NAME,
        "imagebase": jaddr(ida_nalt.get_imagebase()),
        "processor": ida_ida.inf_get_procname(),
        "func_count": len(funcs),
        "strings": collect_strings(),
        "string_xrefs": string_xref_scan(),
        "imports": collect_imports(),
        "entrypoints": collect_exports(),
        "segments": collect_segments(),
        "analysis_seconds": round(time.time() - t0, 1),
        "symbols_applied": nsym,
    }
    with open(os.path.join(OUT, NAME + "_overview.json"), "w", encoding="utf-8") as fh:
        json.dump(overview, fh, indent=1)

    with open(os.path.join(OUT, NAME + "_functions.tsv"), "w", encoding="utf-8") as fh:
        fh.write("ea\tname\tsize\tlib\tthunk\tflags\n")
        for f in funcs:
            fh.write("%s\t%s\t%d\t%d\t%d\t%x\n" % (
                jaddr(f["ea"]), f["name"].replace("\t", " "), f["size"],
                int(f["lib"]), int(f["thunk"]), f["flags"]))

    dec = decompile_all(funcs, os.path.join(OUT, NAME + "_pseudocode.c"))
    overview["decompiler"] = dec
    with open(os.path.join(OUT, NAME + "_overview.json"), "w", encoding="utf-8") as fh:
        json.dump(overview, fh, indent=1)
    ida_kernwin.msg("FROST_RE done %s funcs=%d strings=%d dec=%r\n" % (
        NAME, len(funcs), len(overview["strings"]), dec))
    ida_kernwin.msg("FROST_RE_EXIT\n")


main()
idaapi.qexit(0)
