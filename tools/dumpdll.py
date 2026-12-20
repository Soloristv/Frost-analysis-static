"""Load a packed DLL in-process (LoadLibraryW runs the packer stub in DllMain),
then dump its image memory once the header looks unpacked / content present.

Usage: python dumpdll.py <dll> <out_dir>
Runs standalone on purpose: if the payload misbehaves, only this process dies.
"""
import ctypes
import json
import os
import struct
import sys
import time

k32 = ctypes.WinDLL("kernel32", use_last_error=True)
k32.LoadLibraryW.argtypes = [ctypes.c_wchar_p]
k32.LoadLibraryW.restype = ctypes.c_void_p
k32.GetModuleHandleW.argtypes = [ctypes.c_wchar_p]
k32.GetModuleHandleW.restype = ctypes.c_void_p
k32.VirtualQuery.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_size_t]
k32.VirtualQuery.restype = ctypes.c_size_t


class MEMORY_BASIC_INFORMATION(ctypes.Structure):
    _fields_ = [("BaseAddress", ctypes.c_void_p), ("AllocationBase", ctypes.c_void_p),
                ("AllocationProtect", ctypes.c_uint32), ("PartitionId", ctypes.c_uint16),
                ("RegionSize", ctypes.c_size_t), ("State", ctypes.c_uint32),
                ("Protect", ctypes.c_uint32), ("Type", ctypes.c_uint32)]


def main():
    dll = os.path.abspath(sys.argv[1])
    outdir = os.path.abspath(sys.argv[2])
    os.makedirs(outdir, exist_ok=True)
    before = set()
    base = None
    t0 = time.time()
    # LoadLibrary blocks until DllMain returns; the packer runs inside DllMain.
    h = k32.LoadLibraryW(dll)
    if not h:
        print("LoadLibrary failed", ctypes.get_last_error())
        return 1
    base = h
    hdr = ctypes.string_at(base, 0x1000)
    e_lfanew = struct.unpack_from("<I", hdr, 0x3C)[0]
    opt = e_lfanew + 24
    magic = struct.unpack_from("<H", hdr, opt)[0]
    size_of_image = struct.unpack_from("<I", hdr, opt + 0x38)[0]
    print("base", hex(base), "size_of_image", hex(size_of_image), "magic", hex(magic))
    img = ctypes.string_at(base, size_of_image)
    outp = os.path.join(outdir, os.path.basename(dll) + ".dump.bin")
    with open(outp, "wb") as fh:
        fh.write(img)
    meta = {"dll": dll, "base": hex(base), "size": size_of_image, "dump_len": len(img),
            "loaded_after_s": round(time.time() - t0, 3)}
    with open(os.path.join(outdir, os.path.basename(dll) + ".dump.json"), "w") as fh:
        json.dump(meta, fh, indent=1)
    print(json.dumps(meta))
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import winmods
    winmods.dump_modules(os.getpid(), ctypes.c_void_p(-1).value,
                         os.path.join(outdir, "Frost-Module.dll.modules.json"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
