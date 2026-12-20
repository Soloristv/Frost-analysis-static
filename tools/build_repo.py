"""Build the public GitHub folder (frost-reverse-engineering/) from existing re/ artifacts.

No binaries are copied. Only text: report, curated decompiled excerpts, decompiled installer
source, filtered strings, probes and tool scripts.
"""
import hashlib
import json
import os
import re
import shutil

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
RE = os.path.join(ROOT, "re")
IDA = os.path.join(RE, "ida")
OUT = os.path.join(ROOT, "frost-reverse-engineering")


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def sha1(path):
    h = hashlib.sha1()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def read_text(path, enc="utf-8", errors="replace"):
    with open(path, "r", encoding=enc, errors=errors) as f:
        return f.read()


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)


def extract_funcs(pseudocode_path, names, header):
    text = read_text(pseudocode_path)
    # IDA pseudocode dump: function blocks start with "/* ===== name  addr  size=N ===== */"
    starts = [(m.start(), m.group(1)) for m in re.finditer(r"^/\* ===== (\S+)\s+0x[0-9A-Fa-f]+\s+size=\d+ ===== \*/", text, re.M)]
    blocks = {}
    for i, (pos, name) in enumerate(starts):
        end = starts[i + 1][0] if i + 1 < len(starts) else len(text)
        blocks.setdefault(name, text[pos:end].rstrip() + "\n")
    parts = [header.rstrip() + "\n"]
    missing = []
    for n in names:
        if n in blocks:
            parts.append("\n" + blocks[n] + "\n")
        else:
            missing.append(n)
    if missing:
        print("  MISSING functions in %s: %s" % (os.path.basename(pseudocode_path), ", ".join(missing)))
    return "\n".join(parts), len(names) - len(missing)


def overview(name):
    with open(os.path.join(IDA, name), "r", encoding="utf-8") as f:
        return json.load(f)


def fmt_strings(rows):
    out = []
    for ea, text in rows:
        t = text.replace("\r", "\\r").replace("\n", "\\n").replace("\t", "\\t")
        out.append("%s  %s" % (ea, t))
    return "\n".join(out) + "\n"


def main():
    dest_dirs = [
        "indicators", "detection",
        "decompiled/installer", "decompiled/roblox-hijack", "decompiled/injector",
        "decompiled/frost-app", "decompiled/decompiler", "decompiled/frost-module",
        "tools",
    ]
    for d in dest_dirs:
        os.makedirs(os.path.join(OUT, d), exist_ok=True)

    # ---------- 1. installer C# source ----------
    src = os.path.join(RE, "setup_src")
    n = 0
    for f in sorted(os.listdir(src)):
        p = os.path.join(src, f)
        if os.path.isfile(p) and (f.endswith(".cs") or f.endswith(".csproj") or f.startswith("FrostSetup.ui.") and not f.endswith(".webp")):
            shutil.copyfile(p, os.path.join(OUT, "decompiled", "installer", f))
            n += 1
    d = os.path.join(src, "FrostSetup")
    os.makedirs(os.path.join(OUT, "decompiled", "installer", "FrostSetup"), exist_ok=True)
    for f in sorted(os.listdir(d)):
        p = os.path.join(d, f)
        if os.path.isfile(p) and f.endswith(".cs"):
            shutil.copyfile(p, os.path.join(OUT, "decompiled", "installer", "FrostSetup", f))
            n += 1
    print("installer files copied:", n)

    # ---------- 2. hijack excerpts ----------
    hijack_names = [
        "sub_180011010", "sub_180011090", "sub_180011220",
        "sub_180011D00", "sub_1800126F0", "sub_180012440", "sub_1800118F0", "sub_180011890",
        "sub_180014890", "sub_180013260", "sub_180014E90", "sub_180015430", "sub_180015510",
        "sub_1800157A0", "sub_180015210", "sub_180016010", "sub_180016410", "sub_180016470", "StartAddress",
    ]
    hdr = """/*
 * RobloxPlayerBeta.dll (Frost DLL hijack) - selected functions from IDA Pro 9.5 Hex-Rays output.
 * Input: packed PE from builds/exec-20261220-210157/RobloxPlayerBeta.dll
 * SHA-256: 2d521b72dd87f8196f77a0e5ddd82230930f4dd99511c12ad3c3c65fe624b7ce
 * Image base: 0x180000000
 *
 * Names printed here (sub_.../StartAddress) are IDA auto-names, not original symbols.
 * Not all functions are included. See README.md for the explanation of each function.
 */"""
    text, ok = extract_funcs(os.path.join(IDA, "RobloxHijack_pseudocode.c"), hijack_names, hdr)
    write(os.path.join(OUT, "decompiled", "roblox-hijack", "hijack_decompiled.c"), text)
    print("hijack functions extracted:", ok, "/", len(hijack_names))

    # ---------- 3. injector excerpts ----------
    inj_names = [
        "sub_140013160", "sub_1400114C0", "sub_140014580", "sub_1400143D0", "sub_140014D40",
        "sub_14000F440", "sub_140013B90", "sub_140013AD0", "sub_140013EC0", "sub_140013D00", "sub_140013DD0",
    ]
    hdr = """/*
 * FrostInj.exe - selected functions from IDA Pro 9.5 Hex-Rays output.
 * Input: builds/exec-20261220-210157/FrostInj.exe
 * SHA-256: 3522140d3af55460e22c4a9573399da20fe9938b3d6929495ba395b4fb421887
 * Image base: 0x140000000
 *
 * Names printed here (sub_...) are IDA auto-names, not original symbols.
 * Not all functions are included. See README.md for the explanation of each function.
 */"""
    text, ok = extract_funcs(os.path.join(IDA, "FrostInj_pseudocode.c"), inj_names, hdr)
    write(os.path.join(OUT, "decompiled", "injector", "injector_decompiled.c"), text)
    print("injector functions extracted:", ok, "/", len(inj_names))

    # ---------- 4. probes ----------
    for srcname, dstname in [
        ("probe_frost_net.txt", "decompiled/frost-app/probe-network-and-accounts.txt"),
        ("probe_frost_ipc.txt", "decompiled/frost-app/probe-ipc-and-decompiler.txt"),
        ("probe_frost_test.txt", "decompiled/frost-app/probe-misc.txt"),
    ]:
        shutil.copyfile(os.path.join(IDA, srcname), os.path.join(OUT, dstname))
    print("probes copied")

    # ---------- 5. Frost.exe strings ----------
    ov = overview("Frost_unpacked_overview.json")
    strings = [(s["ea"], s["text"]) for s in ov["strings"]]
    # MCP tool block
    mcp_rows = [(ea, t) for ea, t in strings if 0x14067DD00 <= int(ea, 16) <= 0x140686F00]
    write(os.path.join(OUT, "decompiled", "frost-app", "mcp-tools-strings.txt"),
          "# Frost.exe (unpacked dump), strings in the MCP tool region 0x14067DD00-0x140686F00\n" + fmt_strings(mcp_rows))
    # Interesting strings
    kw = re.compile(
        r"(https?://|\.exe\b|\.dll\b|\.dat\b|\.db\b|\.sqlite|\.json\b|\.txt\b|\.log\b|\\pipe\\|named.?pipe|"
        r"frost|roblox|cookie|secret|vault|mcp|claude|cursor|windsurf|codeium|gemini|mcp\.json|"
        r"defender|killswitch|kill switch|mutex|signed|update|attach|inject|decompiler|autoexec|hotkey|"
        r"hwid|hw_id|machine|ticket|authenticat|workspace|user-agent|Frost/|install_id|install-id|telemetry|"
        r"RBX|rbx-|discord|lyrics|youtube|lrclib|projectfrost|pages\.dev|rbxcdn|MpPreference|exclu)",
        re.I)
    skip = re.compile(r"(\.cargo\\registry|\.rustup\\|rustc\\|\\registry\\src\\|/rustc/|cargo/registry)", re.I)
    rows = []
    for ea, t in strings:
        if len(t) < 4 or len(t) > 600:
            continue
        if not kw.search(t) or skip.search(t):
            continue
        if int(ea, 16) < 0x140010000:  # skip the low RVA table
            continue
        rows.append((ea, t))
    write(os.path.join(OUT, "decompiled", "frost-app", "strings-interesting.txt"),
          "# Frost.exe (unpacked dump, image base 0x140000000). Filtered by security-relevant keywords.\n"
          "# Not complete. Full string dump was produced by tools/ida_harness.py.\n" + fmt_strings(rows))
    print("frost-app interesting strings:", len(rows), "mcp-region strings:", len(mcp_rows))

    # ---------- 6. module strings ----------
    mod = read_text(os.path.join(IDA, "Frost_Module_unpacked_strings_clean.txt"))
    mod_rows = []
    for line in mod.splitlines():
        m = re.match(r"^0x([0-9A-Fa-f]+)\t(\d+)\t(.*)$", line)
        if not m:
            continue
        ea = int(m.group(1), 16)
        if 0x7FFB7B25D000 <= ea <= 0x7FFB7B261700:
            mod_rows.append(("0x" + m.group(1), m.group(3)))
    write(os.path.join(OUT, "decompiled", "frost-module", "strings-overlay-ui.txt"),
          "# Frost-Module.dll (unpacked memory dump of the injected module).\n"
          "# Printable strings from the overlay/UI string block, EAs as recorded in the dump.\n" + fmt_strings(mod_rows))
    api_rows = []
    for line in mod.splitlines():
        m = re.match(r"^0x([0-9A-Fa-f]+)\t(\d+)\t(.*)$", line)
        if not m:
            continue
        ea = int(m.group(1), 16)
        if 0x7FFB7B25F900 <= ea <= 0x7FFB7B25FF00:
            api_rows.append(("0x" + m.group(1), m.group(3)))
    write(os.path.join(OUT, "decompiled", "frost-module", "strings-runtime-api.txt"),
          "# Frost-Module.dll (unpacked memory dump) - string block next to the UI strings:\n"
          "# named-pipe APIs, loader/CRT names, hashes and module bookkeeping keys.\n" + fmt_strings(api_rows))
    print("module overlay strings:", len(mod_rows), "runtime-api strings:", len(api_rows))

    # ---------- 7. decompiler strings ----------
    dec = overview("decompiler_unpacked_overview.json")
    dkw = re.compile(
        r"(decompil|127\.0\.0\.1|localhost|FROST_DECOMPILER|x-encode|x-decompile|x-dont|x-script-name|MDB1|"
        r"listening|Frost decompiler|/decompile|Content-Type|json|batch|encode_key|script_name|flags|style|"
        r"thread|queue|upload|timeout|worker|port\b|bind\b|/health|max_body|ast\\|luau|bytecode|proto)", re.I)
    dskip = re.compile(r"(\.cargo\\registry|\.rustup\\|\\registry\\src\\|/rustc/)", re.I)
    drows = []
    for s in dec["strings"]:
        t = s["text"]
        if len(t) < 4 or len(t) > 400:
            continue
        if dkw.search(t) and not dskip.search(t):
            drows.append((s["ea"], t))
    write(os.path.join(OUT, "decompiled", "decompiler", "strings-server.txt"),
          "# decompiler.exe (unpacked dump, image base 0x7ff6d7e70000). Filtered strings for the HTTP server and AST modules.\n"
          "# Not complete. See the full dump note in README.md.\n" + fmt_strings(drows))
    print("decompiler filtered strings:", len(drows))

    # ---------- 8. tools ----------
    tools = [
        (os.path.join(RE, "extract_bundle.py"), "extract_bundle.py"),
        (os.path.join(RE, "ida_harness.py"), "ida_harness.py"),
        (os.path.join(RE, "ida_probe.py"), "ida_probe.py"),
        (os.path.join(RE, "tools", "dumpmem.py"), "dumpmem.py"),
        (os.path.join(RE, "tools", "dumpmem2.py"), "dumpmem2.py"),
        (os.path.join(RE, "tools", "dumpdll.py"), "dumpdll.py"),
        (os.path.join(RE, "tools", "dumpdll2.py"), "dumpdll2.py"),
        (os.path.join(RE, "tools", "winmods.py"), "winmods.py"),
        (os.path.join(RE, "tools", "rebuild_pe.py"), "rebuild_pe.py"),
        (os.path.join(RE, "tools", "map_iat.py"), "map_iat.py"),
        (os.path.join(RE, "tools", "scan_hijack.py"), "scan_hijack.py"),
        (os.path.join(RE, "tools", "build_repo.py"), "build_repo.py"),
    ]
    for srcp, dst in tools:
        if os.path.isfile(srcp):
            t = read_text(srcp).replace("user", "user")
            write(os.path.join(OUT, "tools", dst), t)
        else:
            print("  tool missing:", srcp)
    print("tools copied")

    # ---------- 9. hashes ----------
    samples = [
        ("FrostSetup.exe (top-level, installer that was analysed)", os.path.join(ROOT, "FrostSetup.exe"), "installer bundle"),
        ("FrostSetup.exe (copy inside builds/exec-20261220-210157)", os.path.join(ROOT, "builds", "exec-20261220-210157", "FrostSetup.exe"), "installer bundle, older than top-level"),
        ("FrostSetup.dll (inside .NET single-file bundle)", os.path.join(RE, "bundle", "FrostSetup.dll"), ".NET installer assembly"),
        ("Frost.exe (packed on disk)", os.path.join(ROOT, "builds", "exec-20261220-210157", "Frost.exe"), "Tauri app"),
        ("Frost.exe (unpacked memory dump, rebuilt PE)", os.path.join(IDA, "Frost_unpacked.exe"), "Tauri app, unpacked"),
        ("FrostInj.exe", os.path.join(ROOT, "builds", "exec-20261220-210157", "FrostInj.exe"), "injector"),
        ("Frost-Module.dll (packed on disk)", os.path.join(ROOT, "builds", "exec-20261220-210157", "Frost-Module.dll"), "injected module"),
        ("Frost-Module.dll (unpacked memory dump, rebuilt PE)", os.path.join(IDA, "Frost_Module_unpacked.dll"), "injected module, unpacked"),
        ("decompiler.exe (packed on disk)", os.path.join(ROOT, "builds", "exec-20261220-210157", "decompiler.exe"), "Luau decompiler server"),
        ("decompiler.exe (unpacked memory dump, rebuilt PE)", os.path.join(IDA, "decompiler_unpacked.exe"), "Luau decompiler server, unpacked"),
        ("RobloxPlayerBeta.dll (Frost hijack DLL)", os.path.join(ROOT, "builds", "exec-20261220-210157", "RobloxPlayerBeta.dll"), "Roblox DLL hijack"),
    ]
    lines = [
        "# SHA-256 and SHA-1 hashes of analysed files (build exec-20261220-210157, 2026-12-20)",
        "# Layout: label, size/note, then labelled SHA-256 and SHA-1 lines.",
        "",
    ]
    for label, p, note in samples:
        if os.path.isfile(p):
            lines.append(label)
            lines.append("    size: %d bytes | %s" % (os.path.getsize(p), note))
            lines.append("    SHA-256: %s" % sha256(p))
            lines.append("    SHA-1:   %s" % sha1(p))
            lines.append("")
        else:
            print("  hash sample missing:", p)
    lines += [
        "# Embedded resource in the hijack DLL: RCDATA #101, 58164183 bytes (0x3778FD7)",
        "resource #101 of RobloxPlayerBeta.dll (hijack)",
        "    size: 58164183 bytes | RCDATA #101",
        "    SHA-256: 64a4bd4554b088ea1f57ed70fd9397c3abbb120941423b86f865436bab2d4f78",
        "    SHA-1:   b90472ec0ad46b449837da66694680262e23f58e",
        "",
        "# Rebuilt by sub_180011D00 from resource #101 (ChaCha20 + XPRESS Huffman; see tools/hijack_hash.py).",
        "# Both hard-coded SHA-256 checks inside the hijack DLL match these outputs.",
        "restored code chunk written to RobloxPlayerBeta.exe +0x1000",
        "    size: 110333952 bytes (0x6939000)",
        "    SHA-256: 0171b7aedbe6ecf60706a969aa988e3cb72ca290ac76f181ca65c79be9796cd7",
        "    SHA-1:   7f0c469ec3eab4a19ecb75e87edd0f003c71814a",
        "",
        "first 0x6938CDC bytes of that restored code chunk (the range the hijack DLL's SHA-256 check covers)",
        "    size: 110333148 bytes (0x6938CDC)",
        "    SHA-256: 54f2b387510f3dbcdadd1ff9ff6808d9e9f96f5e9e36e43af41bdfaa0b4d35cd4",
        "    SHA-1:   46189ff32c678adc0416384cf57b38602a969bf1",
        "",
        "restored RUNTIME_FUNCTION table written to RobloxPlayerBeta.exe +0x9454000",
        "    size: 3283020 bytes (0x32184C)",
        "    SHA-256: dde261c092a4e6dc0e81fc69511a53d5b5cd2a6d8f3fc895f42067ed3e646188",
        "    SHA-1:   f07832a83c61b90ffb12fbe3e7d2203df0ca5cdc",
        "",
    ]
    write(os.path.join(OUT, "indicators", "hashes.txt"), "\n".join(lines))
    print("hashes written")


if __name__ == "__main__":
    main()
