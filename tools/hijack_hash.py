"""Reproduce the three hijack-derived artifacts and print SHA-256 / SHA-1.

Usage: python hijack_hash.py <RobloxPlayerBeta.dll (hijack)>
Resource #101 (RCDATA) is extracted with the Win32 resource API
(LOAD_LIBRARY_AS_DATAFILE, no code runs). The two restored chunks are rebuilt
with ChaCha20 + RtlDecompressBufferEx (XPRESS Huffman) as in sub_180011D00.
"""
import ctypes
import hashlib
import struct
import sys

from ctypes import wintypes

PATH = sys.argv[1]
BASE = 0x180000000
data = open(PATH, "rb").read()

# ---- PE helpers ----
e = struct.unpack_from("<I", data, 0x3C)[0]
nsec = struct.unpack_from("<H", data, e + 6)[0]
soh = struct.unpack_from("<H", data, e + 20)[0]
sec = e + 24 + soh
sections = []
for i in range(nsec):
    o = sec + 40 * i
    nm = data[o:o + 8].rstrip(b"\0").decode("latin1")
    vs, va, rs, ro = struct.unpack_from("<IIII", data, o + 8)
    sections.append((nm, va, vs, rs, ro))


def rva_bytes(rva, n):
    for nm, va, vs, rs, ro in sections:
        if va <= rva < va + max(vs, rs):
            off = ro + (rva - va)
            return data[off:off + n]
    raise ValueError(hex(rva))


def rva_str(rva):
    b = rva_bytes(rva, 200)
    return b.split(b"\0")[0].decode("latin1")


# ---- resource #101 via Win32 (data file load only) ----
k32 = ctypes.WinDLL("kernel32", use_last_error=True)
k32.LoadLibraryExW.restype = wintypes.HMODULE
k32.LoadLibraryExW.argtypes = [wintypes.LPCWSTR, wintypes.HANDLE, wintypes.DWORD]
k32.FindResourceW.restype = wintypes.HRSRC
k32.FindResourceW.argtypes = [wintypes.HMODULE, wintypes.LPCWSTR, wintypes.LPCWSTR]
k32.SizeofResource.restype = wintypes.DWORD
k32.SizeofResource.argtypes = [wintypes.HMODULE, wintypes.HRSRC]
k32.LoadResource.restype = wintypes.HGLOBAL
k32.LoadResource.argtypes = [wintypes.HMODULE, wintypes.HRSRC]
k32.LockResource.restype = ctypes.c_void_p
k32.LockResource.argtypes = [wintypes.HGLOBAL]

h = k32.LoadLibraryExW(PATH, None, 0x2)  # LOAD_LIBRARY_AS_DATAFILE
if not h:
    raise OSError(ctypes.get_last_error())
rs = k32.FindResourceW(h, ctypes.cast(101, wintypes.LPCWSTR), ctypes.cast(10, wintypes.LPCWSTR))
if not rs:
    raise OSError(ctypes.get_last_error())
rsize = k32.SizeofResource(h, rs)
ptr = k32.LockResource(k32.LoadResource(h, rs))
res = ctypes.string_at(ptr, rsize)
print("resource #101:", len(res), hashlib.sha256(res).hexdigest(), hashlib.sha1(res).hexdigest())

# ---- ChaCha20 (RFC 7539-style, 32-bit counter + 96-bit nonce) ----
def rotl(v, n):
    return ((v << n) | (v >> (32 - n))) & 0xFFFFFFFF


def qr(x, a, b, c, d):
    x[a] = (x[a] + x[b]) & 0xFFFFFFFF; x[d] = rotl(x[d] ^ x[a], 16)
    x[c] = (x[c] + x[d]) & 0xFFFFFFFF; x[b] = rotl(x[b] ^ x[c], 12)
    x[a] = (x[a] + x[b]) & 0xFFFFFFFF; x[d] = rotl(x[d] ^ x[a], 8)
    x[c] = (x[c] + x[d]) & 0xFFFFFFFF; x[b] = rotl(x[b] ^ x[c], 7)


def chacha_block(key, counter, nonce):
    st = list(struct.unpack("<4I", b"expand 32-byte k")) + list(struct.unpack("<8I", key)) + \
         [counter] + list(struct.unpack("<3I", nonce))
    x = st[:]
    for _ in range(10):
        qr(x, 0, 4, 8, 12); qr(x, 1, 5, 9, 13); qr(x, 2, 6, 10, 14); qr(x, 3, 7, 11, 15)
        qr(x, 0, 5, 10, 15); qr(x, 1, 6, 11, 12); qr(x, 2, 7, 8, 13); qr(x, 3, 4, 9, 14)
    return struct.pack("<16I", *[(a + b) & 0xFFFFFFFF for a, b in zip(x, st)])


def chacha_xor(src, offset, key, nonce):
    out = bytearray(len(src))
    pos = 0
    while pos < len(src):
        ctr = (offset + pos) >> 6
        skip = (offset + pos) & 63
        ks = chacha_block(key, ctr, nonce)
        n = min(len(src) - pos, 64 - skip)
        for i in range(n):
            out[pos + i] = src[pos + i] ^ ks[skip + i]
        pos += n
    return bytes(out)


# ---- key: two 16-byte rdata pairs XORed ----
k1 = rva_bytes(0x3AD40, 16)
k2 = rva_bytes(0x3ACB8, 16)
k3 = rva_bytes(0x3ACC8, 16)
key = bytes(a ^ b for a, b in zip(k1, k2)) + bytes(a ^ b for a, b in zip(k1, k3))

nonce = res[:12]
hdr = chacha_xor(res[12:64], 12, key, nonce)
magic, ver_flags, size1, comp1, size2, comp2, unwind, tail = struct.unpack("<IIQQQQQI", hdr)
version = ver_flags & 0xFFFF
flags = ver_flags >> 16
print("header: magic=%08X version=%d flags=%d size1=%d comp1=%d size2=%d comp2=%d unwind=%d tail=%d"
      % (magic, version, flags, size1, comp1, size2, comp2, unwind, tail))
print("expected magic 844321355 (0x3253524B); comp1+comp2+64=%d resource=%d" % (64 + comp1 + comp2, len(res)))
assert magic == 844321355 and version == 1 and tail == 0 and flags in (0, 1)
assert size1 == 0x6939000 and size2 == 0x32184C and unwind == 0x42CB1

# ---- XPRESS Huffman via ntdll ----
ntdll = ctypes.WinDLL("ntdll")
RtlGetCompressionWorkSpaceSize = ntdll.RtlGetCompressionWorkSpaceSize
RtlGetCompressionWorkSpaceSize.argtypes = [ctypes.c_ushort, ctypes.POINTER(ctypes.c_ulong), ctypes.POINTER(ctypes.c_ulong)]
RtlGetCompressionWorkSpaceSize.restype = ctypes.c_long
RtlDecompressBufferEx = ntdll.RtlDecompressBufferEx
RtlDecompressBufferEx.argtypes = [ctypes.c_ushort, ctypes.c_void_p, ctypes.c_ulong, ctypes.c_void_p,
                                  ctypes.c_ulong, ctypes.POINTER(ctypes.c_ulong), ctypes.c_void_p]
RtlDecompressBufferEx.restype = ctypes.c_long


def decompress_xpress_huffman(src, out_size):
    buf_ws = ctypes.c_ulong(0)
    frag_ws = ctypes.c_ulong(0)
    st = RtlGetCompressionWorkSpaceSize(4, ctypes.byref(buf_ws), ctypes.byref(frag_ws))
    assert st >= 0 and frag_ws.value, hex(st & 0xFFFFFFFF)
    ws = ctypes.create_string_buffer(frag_ws.value)
    dst = ctypes.create_string_buffer(out_size)
    final = ctypes.c_ulong(0)
    st = RtlDecompressBufferEx(4, dst, out_size, src, len(src), ctypes.byref(final), ws)
    print("  RtlDecompressBufferEx: status=%08X final=%d" % (st & 0xFFFFFFFF, final.value))
    assert st >= 0 and final.value == out_size
    return dst.raw


def restore_chunk(off, comp_size, out_size, expected_hex):
    enc = res[off:off + comp_size]
    dec = chacha_xor(enc, off, key, nonce)
    if flags == 1:
        out = decompress_xpress_huffman(dec, out_size)
    else:
        out = dec
    full_h = hashlib.sha256(out).hexdigest()
    # sub_1800118F0 checks only the first 0x6938CDC bytes of chunk 1
    chk_len = min(out_size, 0x6938CDC) if out_size == 0x6939000 else out_size
    chk_h = hashlib.sha256(out[:chk_len]).hexdigest()
    print("  full  sha256=%s" % full_h)
    print("  check sha256(%d)=%s expected=%s match=%s"
          % (chk_len, chk_h, expected_hex, chk_h.upper() == expected_hex.upper()))
    print("  sha1(full)=%s" % hashlib.sha1(out).hexdigest())
    print("  sha1(prefix %d)=%s" % (chk_len, hashlib.sha1(out[:chk_len]).hexdigest()))
    return out, full_h, chk_h


print("chunk 1 (+0x1000, %d bytes):" % size1)
c1, c1_full, c1_chk = restore_chunk(64, comp1, size1, "54F2B387510F3DBCADD1FF9FF6808D9E9F96F5E9E36E43AF41BDFAA0B4D35CD4")
print("chunk 2 (+0x9454000, %d bytes):" % size2)
c2, c2_full, c2_chk = restore_chunk(64 + comp1, comp2, size2, "DDE261C092A4E6DC0E81FC69511A53D5B5CD2A6D8F3FC895F42067ED3E646188")
