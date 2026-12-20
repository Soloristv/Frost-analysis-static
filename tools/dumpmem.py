"""Launch a packed EXE and dump its image once the packer has unpacked it.

Usage: python dumpmem.py <exe> <out_dir> [timeout_sec]

Method: CreateProcess normally (no debug flags -> nothing for anti-debug to
see). Poll the first bytes of the image at RVA 0x1000 with ReadProcessMemory;
the packed file has raw size 0 there, so the first non-zero byte means the
loader has decompressed the original .text. Give it a short grace period,
suspend, dump [base, base+SizeOfImage), record RIP, kill.
"""
import ctypes
import ctypes.wintypes as wt
import json
import os
import struct
import sys
import time

k32 = ctypes.WinDLL("kernel32", use_last_error=True)
ntdll = ctypes.WinDLL("ntdll")

PROCESS_ALL = 0x1FFFFF
CREATE_SUSPENDED = 0x00000004
TH32CS_SNAPMODULE = 0x00000008
TH32CS_SNAPMODULE32 = 0x00000010
CONTEXT_FULL = 0x0010000B


class MODULEENTRY32W(ctypes.Structure):
    _fields_ = [
        ("dwSize", wt.DWORD), ("th32ModuleID", wt.DWORD), ("th32ProcessID", wt.DWORD),
        ("GlblcntUsage", wt.DWORD), ("ProccntUsage", wt.DWORD),
        ("modBaseAddr", ctypes.c_void_p), ("modBaseSize", wt.DWORD),
        ("hModule", wt.HMODULE), ("szModule", wt.WCHAR * 256),
        ("szExePath", wt.WCHAR * 260),
    ]


class PROCESSENTRY32W(ctypes.Structure):
    _fields_ = [("dwSize", wt.DWORD), ("cntUsage", wt.DWORD), ("th32ProcessID", wt.DWORD),
                ("th32DefaultHeapID", ctypes.c_size_t), ("th32ModuleID", wt.DWORD),
                ("cntThreads", wt.DWORD), ("th32ParentProcessID", wt.DWORD),
                ("pcPriClassBase", ctypes.c_long), ("dwFlags", wt.DWORD),
                ("szExeFile", wt.WCHAR * 260)]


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
k32.ReadProcessMemory.argtypes = [wt.HANDLE, ctypes.c_void_p, ctypes.c_void_p,
                                  ctypes.c_size_t, ctypes.POINTER(ctypes.c_size_t)]
k32.SuspendThread.argtypes = [wt.HANDLE]
k32.ResumeThread.argtypes = [wt.HANDLE]
k32.TerminateProcess.argtypes = [wt.HANDLE, wt.UINT]
k32.CloseHandle.argtypes = [wt.HANDLE]
k32.GetThreadContext.argtypes = [wt.HANDLE, ctypes.POINTER(CONTEXT)]
k32.CreateProcessW.argtypes = [wt.LPCWSTR, wt.LPWSTR, ctypes.c_void_p, ctypes.c_void_p,
                               wt.BOOL, wt.DWORD, ctypes.c_void_p, wt.LPCWSTR,
                               ctypes.POINTER(STARTUPINFOW), ctypes.POINTER(PROCESS_INFORMATION)]
k32.CreateProcessW.restype = wt.BOOL
k32.GetExitCodeProcess.argtypes = [wt.HANDLE, ctypes.POINTER(wt.DWORD)]


def module_base(pid, name_substr):
    snap = k32.CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid)
    if snap in (0, -1, ctypes.c_void_p(-1).value):
        return None, None
    entry = MODULEENTRY32W()
    entry.dwSize = ctypes.sizeof(entry)
    ok = k32.Module32FirstW(snap, ctypes.byref(entry))
    while ok:
        if name_substr.lower() in entry.szModule.lower() or name_substr.lower() in entry.szExePath.lower():
            k32.CloseHandle(snap)
            return entry.modBaseAddr, entry.modBaseSize
        ok = k32.Module32NextW(snap, ctypes.byref(entry))
    k32.CloseHandle(snap)
    return None, None


def read_mem(hproc, addr, size):
    buf = ctypes.create_string_buffer(size)
    got = ctypes.c_size_t(0)
    ok = k32.ReadProcessMemory(hproc, ctypes.c_void_p(addr), buf, size, ctypes.byref(got))
    if not ok:
        return None
    return buf.raw[:got.value]


def main():
    exe = os.path.abspath(sys.argv[1])
    outdir = os.path.abspath(sys.argv[2])
    timeout = float(sys.argv[3]) if len(sys.argv) > 3 else 20.0
    os.makedirs(outdir, exist_ok=True)
    si = STARTUPINFOW()
    si.cb = ctypes.sizeof(si)
    pi = PROCESS_INFORMATION()
    cmdline = ctypes.create_unicode_buffer('"%s"' % exe)
    ok = k32.CreateProcessW(exe, cmdline, None, None, False, 0, None,
                            os.path.dirname(exe), ctypes.byref(si), ctypes.byref(pi))
    if not ok:
        raise SystemExit("CreateProcess failed: %d" % ctypes.get_last_error())
    hproc, hthread, pid, tid = pi.hProcess, pi.hThread, pi.dwProcessId, pi.dwThreadId
    print("pid", pid, "tid", tid)
    t0 = time.time()
    base = size = None
    unpacked_at = None
    try:
        # wait until decompression has reached the tail of the original image
        # (.UPX0 is the last decompression target; .pdata sits just before it)
        while time.time() - t0 < timeout:
            if base is None:
                base, size = module_base(pid, os.path.basename(exe))
            if base:
                probe = read_mem(hproc, base + 0x1000, 0x40)
                rd = read_mem(hproc, base + 0x7b0000, 0x200)   # .pdata
                up = read_mem(hproc, base + 0xd6b000, 0x200)   # .UPX0 (last target)
                if (probe and any(probe) and rd and any(rd) and up and any(up)):
                    unpacked_at = time.time() - t0
                    time.sleep(0.35)
                    # loader is still running in the packer section; wait until
                    # RIP lands in the original image range (loader finished)
                    for _ in range(4000):
                        k32.SuspendThread(hthread)
                        c = CONTEXT()
                        c.ContextFlags = CONTEXT_FULL
                        k32.GetThreadContext(hthread, ctypes.byref(c))
                        k32.ResumeThread(hthread)
                        if (c.Rip - base) < 0x1100000:
                            break
                        time.sleep(0.002)
                    settle = float(os.environ.get("FROST_DUMP_SETTLE", "0"))
                    if settle > 0:
                        time.sleep(settle)
                    break
            code = wt.DWORD(0)
            k32.GetExitCodeProcess(hproc, ctypes.byref(code))
            if code.value != 259:  # STILL_ACTIVE
                print("process exited early, code", code.value)
                break
            time.sleep(0.002)
        if unpacked_at is None:
            print("never saw unpack; aborting")
            return 1
        k32.SuspendThread(hthread)
        ctx = CONTEXT()
        ctx.ContextFlags = CONTEXT_FULL
        k32.GetThreadContext(hthread, ctypes.byref(ctx))
        img = bytearray()
        off = 0
        while off < size:
            chunk = read_mem(hproc, base + off, min(0x100000, size - off))
            if chunk is None:
                break
            img += chunk
            off += len(chunk)
        out = os.path.join(outdir, os.path.basename(exe) + ".dump.bin")
        with open(out, "wb") as fh:
            fh.write(img)
        meta = {"exe": exe, "pid": pid, "base": hex(base), "size": size,
                "unpacked_after_s": round(unpacked_at, 3), "dump_len": len(img),
                "rip": hex(ctx.Rip), "rsp": hex(ctx.Rsp), "eflags": hex(ctx.EFlags),
                "rax": hex(ctx.Rax), "rbc": hex(ctx.Rbx), "rcx": hex(ctx.Rcx),
                "rdx": hex(ctx.Rdx), "rsi": hex(ctx.Rsi), "rdi": hex(ctx.Rdi)}
        with open(os.path.join(outdir, os.path.basename(exe) + ".dump.json"), "w") as fh:
            json.dump(meta, fh, indent=1)
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import winmods
        winmods.dump_modules(pid, hproc, os.path.join(outdir, os.path.basename(exe) + ".modules.json"))
        print(json.dumps(meta))
        return 0
    finally:
        k32.TerminateProcess(hproc, 0)
        k32.CloseHandle(hproc)
        k32.CloseHandle(hthread)


if __name__ == "__main__":
    sys.exit(main())
