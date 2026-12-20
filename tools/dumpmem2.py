"""Launch a packed EXE, catch the OEP transfer, dump image + loaded-module export map.

Usage: python dumpmem2.py <exe> <out_dir> [timeout_sec]

The packer runs obfuscated loader code out of its own section (.UPX2) and a
relocated block in .UPX0; the original code lives in .text. Polling the main
thread's RIP and dumping the first time RIP lands in the original .text range
gives an image that is freshly unpacked and has not yet run CRT initialisation.
"""
import ctypes
import ctypes.wintypes as wt
import json
import os
import struct
import sys
import time

k32 = ctypes.WinDLL("kernel32", use_last_error=True)

TH32CS_SNAPMODULE = 0x00000008
TH32CS_SNAPMODULE32 = 0x00000010
TH32CS_SNAPTHREAD = 0x00000004
CONTEXT_FULL = 0x0010000B


class MODULEENTRY32W(ctypes.Structure):
    _fields_ = [("dwSize", wt.DWORD), ("th32ModuleID", wt.DWORD), ("th32ProcessID", wt.DWORD),
                ("GlblcntUsage", wt.DWORD), ("ProccntUsage", wt.DWORD),
                ("modBaseAddr", ctypes.c_void_p), ("modBaseSize", wt.DWORD),
                ("hModule", wt.HMODULE), ("szModule", wt.WCHAR * 256),
                ("szExePath", wt.WCHAR * 260)]


class THREADENTRY32(ctypes.Structure):
    _fields_ = [("dwSize", wt.DWORD), ("cntUsage", wt.DWORD), ("th32ThreadID", wt.DWORD),
                ("th32OwnerProcessID", wt.DWORD), ("tpBasePri", ctypes.c_long),
                ("tpDeltaPri", ctypes.c_long), ("dwFlags", wt.DWORD)]


class STARTUPINFOW(ctypes.Structure):
    _fields_ = [("cb", wt.DWORD), ("lpReserved", wt.LPWSTR), ("lpDesktop", wt.LPWSTR),
                ("lpTitle", wt.LPWSTR), ("dwX", wt.DWORD), ("dwY", wt.DWORD),
                ("dwXSize", wt.DWORD), ("dwYSize", wt.DWORD), ("dwXCountChars", wt.DWORD),
                ("dwYCountChars", wt.DWORD), ("dwFillAttribute", wt.DWORD),
                ("dwFlags", wt.DWORD), ("wShowWindow", wt.WORD), ("cbReserved2", wt.WORD),
                ("lpReserved2", ctypes.POINTER(ctypes.c_byte)), ("hStdInput", wt.HANDLE),
                ("hStdOutput", wt.HANDLE), ("hStdError", wt.HANDLE)]


class PROCESS_INFORMATION(ctypes.Structure):
    _fields_ = [("hProcess", wt.HANDLE), ("hThread", wt.HANDLE),
                ("dwProcessId", wt.DWORD), ("dwThreadId", wt.DWORD)]


class M128A(ctypes.Structure):
    _fields_ = [("Low", ctypes.c_uint64), ("High", ctypes.c_int64)]


class CONTEXT(ctypes.Structure):
    _fields_ = [
        ("P1Home", ctypes.c_uint64), ("P2Home", ctypes.c_uint64), ("P3Home", ctypes.c_uint64),
        ("P4Home", ctypes.c_uint64), ("P5Home", ctypes.c_uint64), ("P6Home", ctypes.c_uint64),
        ("ContextFlags", wt.DWORD), ("MxCsr", wt.DWORD),
        ("SegCs", wt.WORD), ("SegDs", wt.WORD), ("SegEs", wt.WORD), ("SegFs", wt.WORD),
        ("SegGs", wt.WORD), ("SegSs", wt.WORD), ("EFlags", wt.DWORD),
        ("Dr0", ctypes.c_uint64), ("Dr1", ctypes.c_uint64), ("Dr2", ctypes.c_uint64),
        ("Dr3", ctypes.c_uint64), ("Dr6", ctypes.c_uint64), ("Dr7", ctypes.c_uint64),
        ("Rax", ctypes.c_uint64), ("Rcx", ctypes.c_uint64), ("Rdx", ctypes.c_uint64),
        ("Rbx", ctypes.c_uint64), ("Rsp", ctypes.c_uint64), ("Rbp", ctypes.c_uint64),
        ("Rsi", ctypes.c_uint64), ("Rdi", ctypes.c_uint64), ("R8", ctypes.c_uint64),
        ("R9", ctypes.c_uint64), ("R10", ctypes.c_uint64), ("R11", ctypes.c_uint64),
        ("R12", ctypes.c_uint64), ("R13", ctypes.c_uint64), ("R14", ctypes.c_uint64),
        ("R15", ctypes.c_uint64), ("Rip", ctypes.c_uint64),
        ("FltSave", ctypes.c_byte * 512), ("VectorRegister", M128A * 26),
        ("VectorControl", ctypes.c_uint64), ("DebugControl", ctypes.c_uint64),
        ("LastBranchToRip", ctypes.c_uint64), ("LastBranchFromRip", ctypes.c_uint64),
        ("LastExceptionToRip", ctypes.c_uint64), ("LastExceptionFromRip", ctypes.c_uint64),
    ]


k32.OpenProcess.restype = wt.HANDLE
k32.OpenProcess.argtypes = [wt.DWORD, wt.BOOL, wt.DWORD]
k32.CreateToolhelp32Snapshot.restype = wt.HANDLE
k32.CreateToolhelp32Snapshot.argtypes = [wt.DWORD, wt.DWORD]
k32.Module32FirstW.argtypes = [wt.HANDLE, ctypes.POINTER(MODULEENTRY32W)]
k32.Module32NextW.argtypes = [wt.HANDLE, ctypes.POINTER(MODULEENTRY32W)]
k32.Thread32First.argtypes = [wt.HANDLE, ctypes.POINTER(THREADENTRY32)]
k32.Thread32Next.argtypes = [wt.HANDLE, ctypes.POINTER(THREADENTRY32)]
k32.ReadProcessMemory.argtypes = [wt.HANDLE, ctypes.c_void_p, ctypes.c_void_p,
                                  ctypes.c_size_t, ctypes.POINTER(ctypes.c_size_t)]
k32.SuspendThread.argtypes = [wt.HANDLE]
k32.ResumeThread.argtypes = [wt.HANDLE]
k32.OpenThread.argtypes = [wt.DWORD, wt.BOOL, wt.DWORD]
k32.OpenThread.restype = wt.HANDLE
k32.TerminateProcess.argtypes = [wt.HANDLE, wt.UINT]
k32.CloseHandle.argtypes = [wt.HANDLE]
k32.GetThreadContext.argtypes = [wt.HANDLE, ctypes.POINTER(CONTEXT)]
k32.CreateProcessW.argtypes = [wt.LPCWSTR, wt.LPWSTR, ctypes.c_void_p, ctypes.c_void_p,
                               wt.BOOL, wt.DWORD, ctypes.c_void_p, wt.LPCWSTR,
                               ctypes.POINTER(STARTUPINFOW), ctypes.POINTER(PROCESS_INFORMATION)]
k32.CreateProcessW.restype = wt.BOOL
k32.GetExitCodeProcess.argtypes = [wt.HANDLE, ctypes.POINTER(wt.DWORD)]
k32.IsWow64Process.argtypes = [wt.HANDLE, ctypes.POINTER(wt.BOOL)]


def read_mem(hproc, addr, size):
    buf = ctypes.create_string_buffer(size)
    got = ctypes.c_size_t(0)
    ok = k32.ReadProcessMemory(hproc, ctypes.c_void_p(addr), buf, size, ctypes.byref(got))
    if not ok:
        return None
    return buf.raw[:got.value]


def list_modules(pid):
    snap = k32.CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid)
    if snap in (0, -1, ctypes.c_void_p(-1).value):
        return []
    me = MODULEENTRY32W()
    me.dwSize = ctypes.sizeof(me)
    out = []
    ok = k32.Module32FirstW(snap, ctypes.byref(me))
    while ok:
        out.append((me.szModule, me.szExePath, me.modBaseAddr or 0, me.modBaseSize))
        ok = k32.Module32NextW(snap, ctypes.byref(me))
    k32.CloseHandle(snap)
    return out


def module_exports(hproc, base):
    """Read a module's export table from live memory -> {rva: name}."""
    hdr = read_mem(hproc, base, 0x1000)
    if not hdr or hdr[:2] != b"MZ":
        return {}
    e_lfanew = struct.unpack_from("<I", hdr, 0x3C)[0]
    if e_lfanew + 0x108 > len(hdr):
        more = read_mem(hproc, base + len(hdr), e_lfanew + 0x108 - len(hdr))
        if not more:
            return {}
        hdr = hdr + more
    if hdr[e_lfanew:e_lfanew + 4] != b"PE\0\0":
        return {}
    opt = e_lfanew + 24
    magic = struct.unpack_from("<H", hdr, opt)[0]
    ddoff = opt + (0x70 if magic == 0x20B else 0x60)
    exp_rva, exp_size = struct.unpack_from("<II", hdr, ddoff)
    if not exp_rva:
        return {}
    ed = read_mem(hproc, base + exp_rva, 40)
    if not ed:
        return {}
    n_funcs = struct.unpack_from("<I", ed, 0x14)[0]
    n_names = struct.unpack_from("<I", ed, 0x18)[0]
    a_funcs = struct.unpack_from("<I", ed, 0x1C)[0]
    a_names = struct.unpack_from("<I", ed, 0x20)[0]
    a_ords = struct.unpack_from("<I", ed, 0x24)[0]
    funcs = read_mem(hproc, base + a_funcs, min(n_funcs, 65536) * 4)
    names = read_mem(hproc, base + a_names, min(n_names, 65536) * 4)
    ords = read_mem(hproc, base + a_ords, min(n_names, 65536) * 2)
    out = {}
    if not (funcs and names and ords):
        return {}
    for i in range(min(n_names, 65536)):
        nrva = struct.unpack_from("<I", names, i * 4)[0]
        ordi = struct.unpack_from("<H", ords, i * 2)[0]
        if ordi >= len(funcs) // 4:
            continue
        frva = struct.unpack_from("<I", funcs, ordi * 4)[0]
        nm = read_mem(hproc, base + nrva, 128)
        if nm:
            nm = nm.split(b"\0", 1)[0].decode("latin-1", "replace")
            if nm and frva and frva not in out:
                out[frva] = nm
    return out


def main():
    exe = os.path.abspath(sys.argv[1])
    outdir = os.path.abspath(sys.argv[2])
    timeout = float(sys.argv[3]) if len(sys.argv) > 3 else 20.0
    text_lo, text_hi = 0x1000, 0xD6B000  # original code range (before packer sections)
    if len(sys.argv) > 5:
        text_lo, text_hi = int(sys.argv[4], 0), int(sys.argv[5], 0)
    os.makedirs(outdir, exist_ok=True)
    si = STARTUPINFOW()
    si.cb = ctypes.sizeof(si)
    pi = PROCESS_INFORMATION()
    cmdline = ctypes.create_unicode_buffer('"%s"' % exe)
    if not k32.CreateProcessW(exe, cmdline, None, None, False, 0, None,
                              os.path.dirname(exe), ctypes.byref(si), ctypes.byref(pi)):
        raise SystemExit("CreateProcess failed: %d" % ctypes.get_last_error())
    hproc, hthread, pid = pi.hProcess, pi.hThread, pi.dwProcessId
    print("pid", pid)
    t0 = time.time()
    base = size = None
    oep_rip = None
    try:
        while time.time() - t0 < timeout:
            if base is None:
                for nm, path, b, s in list_modules(pid):
                    if os.path.basename(exe).lower() == nm.lower():
                        base, size = b, s
                        break
            if base:
                c = CONTEXT()
                c.ContextFlags = CONTEXT_FULL
                k32.SuspendThread(hthread)
                k32.GetThreadContext(hthread, ctypes.byref(c))
                k32.ResumeThread(hthread)
                if base + text_lo <= c.Rip < base + text_hi and time.time() - t0 > 0.05:
                    oep_rip = c.Rip
                    oep_ctx = {"rsp": hex(c.Rsp), "rbp": hex(c.Rbp), "rax": hex(c.Rax),
                               "rcx": hex(c.Rcx), "rdx": hex(c.Rdx), "eflags": hex(c.EFlags)}
                    break
            code = wt.DWORD(0)
            k32.GetExitCodeProcess(hproc, ctypes.byref(code))
            if code.value != 259:
                print("exited early", code.value)
                break
            time.sleep(0.0005)
        if not oep_rip:
            print("no OEP hit")
            return 1
        k32.SuspendThread(hthread)
        # suspend everything else too
        snap = k32.CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0)
        te = THREADENTRY32()
        te.dwSize = ctypes.sizeof(te)
        others = []
        if k32.Thread32First(snap, ctypes.byref(te)):
            while True:
                if te.th32OwnerProcessID == pid and te.th32ThreadID != pi.dwThreadId:
                    ht = k32.OpenThread(0x0002, False, te.th32ThreadID)  # THREAD_SUSPEND_RESUME
                    if ht:
                        k32.SuspendThread(ht)
                        others.append(ht)
                if not k32.Thread32Next(snap, ctypes.byref(te)):
                    break
        k32.CloseHandle(snap)
        ctx = CONTEXT()
        ctx.ContextFlags = CONTEXT_FULL
        k32.GetThreadContext(hthread, ctypes.byref(ctx))

        img = bytearray()
        off = 0
        while off < size:
            chunk = read_mem(hproc, base + off, min(0x200000, size - off))
            if chunk is None:
                break
            img += chunk
            off += len(chunk)

        mods = []
        for nm, path, b, s in list_modules(pid):
            exps = module_exports(hproc, b) if s < 0x8000000 else {}
            mods.append({"name": nm, "path": path, "base": b, "size": s, "exports": exps})

        outp = os.path.join(outdir, os.path.basename(exe) + ".dump.bin")
        with open(outp, "wb") as fh:
            fh.write(img)
        meta = {"exe": exe, "pid": pid, "base": hex(base), "size": size,
                "oep_hit_after_s": round(time.time() - t0, 3), "dump_len": len(img),
                "oep_rip_first": hex(oep_rip), "oep_ctx": oep_ctx,
                "rip": hex(ctx.Rip), "rsp": hex(ctx.Rsp), "eflags": hex(ctx.EFlags),
                "rax": hex(ctx.Rax), "rbx": hex(ctx.Rbx), "rcx": hex(ctx.Rcx),
                "rdx": hex(ctx.Rdx), "rsi": hex(ctx.Rsi), "rdi": hex(ctx.Rdi),
                "rbp": hex(ctx.Rbp), "r8": hex(ctx.R8), "r9": hex(ctx.R9)}
        with open(os.path.join(outdir, os.path.basename(exe) + ".dump.json"), "w") as fh:
            json.dump(meta, fh, indent=1)
        with open(os.path.join(outdir, os.path.basename(exe) + ".modules.json"), "w") as fh:
            json.dump(mods, fh)
        print(json.dumps(meta))
        print("modules:", len(mods), "exports:", sum(len(m["exports"]) for m in mods))
        return 0
    finally:
        k32.TerminateProcess(hproc, 0)
        k32.CloseHandle(hproc)
        k32.CloseHandle(hthread)


if __name__ == "__main__":
    sys.exit(main())
