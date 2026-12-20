/*
 * RobloxPlayerBeta.dll (Frost DLL hijack) - selected functions from IDA Pro 9.5 Hex-Rays output.
 * Input: packed PE from builds/exec-20261220-210157/RobloxPlayerBeta.dll
 * SHA-256: 2d521b72dd87f8196f77a0e5ddd82230930f4dd99511c12ad3c3c65fe624b7ce
 * Image base: 0x180000000
 *
 * Names printed here (sub_.../StartAddress) are IDA auto-names, not original symbols.
 * Not all functions are included. See README.md for the explanation of each function.
 */


/* ===== sub_180011010  0x180011010  size=100 ===== */
__int64 __fastcall sub_180011010(HMODULE a1, int a2)
{
  if ( a2 == 1 )
  {
    hModule = a1;
    DisableThreadLibraryCalls(a1);
    BaseAddress = (ULONG64)GetModuleHandleW(nullptr);
    if ( BaseAddress == 0
      || (unsigned __int8)sub_180014890() == 0
      || (unsigned __int8)sub_180014D60() == 0
      || (unsigned __int8)sub_180014C60() == 0 )
    {
      return 0;
    }
  }
  else if ( a2 == 0 )
  {
    sub_1800134B0();
    sub_180013470();
  }
  return 1;
}



/* ===== sub_180011090  0x180011090  size=400 ===== */
char __fastcall sub_180011090(__int64 a1)
{
  __int64 v2; // rsi
  __int64 v3; // rax
  __int64 v4; // rbx
  unsigned __int64 v5; // r10
  unsigned __int64 v6; // xmm2_8
  unsigned __int64 v7; // rdx
  __m128i v8; // xmm0
  __m128i v9; // xmm0
  __int64 v10; // rcx
  __m128i v11; // xmm1
  __m128i v12; // xmm1
  HANDLE CurrentProcess; // rax
  HANDLE v14; // rax
  _QWORD v16[4]; // [rsp+10h] [rbp-1048h]
  _DWORD v17[4]; // [rsp+30h] [rbp-1028h] BYREF
  _QWORD v18[512]; // [rsp+40h] [rbp-1018h] BYREF

  sub_180026080(v18, 0, 4096);
  v17[0] = 0;
  v2 = sub_180011460();
  v3 = sub_180011460();
  if ( a1 == 0 )
    return 0;
  if ( v2 != 4095 )
    return 0;
  v4 = a1 & ~v3;
  v5 = 0;
  v6 = _mm_srli_si128((__m128i)xmmword_180031C00, 8).m128i_u64[0];
  v7 = 0;
  do
  {
    v8.m128i_i64[0] = v5;
    v18[v7 / 2 + 3] = v6;
    v8.m128i_i64[1] = v5;
    v18[v7 / 2 + 7] = v6;
    v9 = _mm_slli_epi64(_mm_add_epi64(v8, (__m128i)xmmword_180031BF0), 4u);
    v7 += 16LL;
    v10 = 2 * v5;
    v18[v10] = v9.m128i_i64[0];
    v16[v7 / 2] = _mm_srli_si128(v9, 8).m128i_u64[0];
    v18[v10 + 1] = 1;
    v11.m128i_i64[0] = v5 + 2;
    v16[v7 / 2 + 3] = 1;
    v11.m128i_i64[1] = v5 + 3;
    v5 += 4LL;
    v12 = _mm_slli_epi64(v11, 4u);
    v16[v7 / 2 + 2] = v12.m128i_i64[0];
    *(_QWORD *)&v17[v7] = _mm_srli_si128(v12, 8).m128i_u64[0];
  }
  while ( v5 < 0x100 );
  CurrentProcess = GetCurrentProcess();
  if ( (unsigned int)SetProcessValidCallTargets(CurrentProcess, v4, 4096, 256, v18) != 0
    && ((v14 = GetCurrentProcess(), (unsigned int)GetProcessMitigationPolicy(v14, 7, v17, 4) == 0) || (v17[0] & 1) == 0) )
  {
    return 1;
  }
  else
  {
    return 0;
  }
}



/* ===== sub_180011220  0x180011220  size=132 ===== */
char __fastcall sub_180011220(bool *a1, _BYTE *a2)
{
  HANDLE CurrentProcess; // rax
  int ProcessMitigationPolicy; // eax
  char v6; // r8
  bool v7; // cl
  int v9; // [rsp+30h] [rbp+8h] BYREF

  v9 = 0;
  CurrentProcess = GetCurrentProcess();
  ProcessMitigationPolicy = GetProcessMitigationPolicy(CurrentProcess, 7, &v9, 4);
  v6 = v9;
  if ( a1 != nullptr )
  {
    v7 = ProcessMitigationPolicy != 0 && (v9 & 1) != 0;
    *a1 = v7;
  }
  if ( a2 != nullptr )
  {
    if ( ProcessMitigationPolicy != 0 && (v6 & 4) != 0 )
    {
      *a2 = 1;
      LOBYTE(ProcessMitigationPolicy) = 1;
    }
    else
    {
      *a2 = 0;
      LOBYTE(ProcessMitigationPolicy) = 0;
    }
  }
  return ProcessMitigationPolicy;
}



/* ===== sub_180011D00  0x180011D00  size=1856 ===== */
char sub_180011D00()
{
  HRSRC ResourceW; // rax
  HRSRC v1; // rbx
  DWORD v2; // eax
  __int64 v3; // rdi
  HGLOBAL Resource; // rax
  _OWORD *v5; // rax
  _OWORD *v6; // r15
  __int128 v7; // xmm0
  __int64 v8; // r12
  UCHAR *v9; // r14
  void *v10; // rbx
  void *v11; // rdi
  SIZE_T v12; // rsi
  LPVOID v13; // rax
  SIZE_T v14; // rdx
  UCHAR *v15; // rcx
  HANDLE CurrentProcess; // rax
  UCHAR *v18; // rsi
  int v19; // edx
  bool v20; // al
  HANDLE v21; // rax
  void *v22; // rdi
  SIZE_T v23; // r8
  BOOL v24; // eax
  __int64 v25; // rbx
  bool v26; // zf
  int v27; // eax
  HMODULE ModuleHandleW; // rax
  FARPROC PrefetchVirtualMemory; // rax
  void (__fastcall *v30)(void *, __int64, UCHAR **, _QWORD); // rax
  __int64 v31; // rdx
  HMODULE v32; // rax
  FARPROC ProcAddress; // rax
  HMODULE v34; // rax
  FARPROC DiscardVirtualMemory; // rax
  unsigned __int64 v36; // rcx
  unsigned __int64 v37; // rdx
  __int64 v38; // [rsp+28h] [rbp-D8h]
  DWORD v39; // [rsp+30h] [rbp-D0h] BYREF
  DWORD flOldProtect; // [rsp+34h] [rbp-CCh] BYREF
  ULONG CompressFragmentWorkSpaceSize; // [rsp+38h] [rbp-C8h] BYREF
  DWORD Flags; // [rsp+3Ch] [rbp-C4h] BYREF
  ULONG CompressBufferWorkSpaceSize; // [rsp+40h] [rbp-C0h] BYREF
  ULONG_PTR MaximumWorkingSetSize; // [rsp+48h] [rbp-B8h] BYREF
  ULONG_PTR MinimumWorkingSetSize; // [rsp+50h] [rbp-B0h] BYREF
  UCHAR *v46; // [rsp+58h] [rbp-A8h] BYREF
  __int64 v47; // [rsp+60h] [rbp-A0h]
  UCHAR *v48; // [rsp+68h] [rbp-98h]
  __int64 v49; // [rsp+70h] [rbp-90h]
  _DWORD v50[16]; // [rsp+80h] [rbp-80h] BYREF
  __int64 v51; // [rsp+C0h] [rbp-40h] BYREF
  int v52; // [rsp+C8h] [rbp-38h]
  __m128i v53[2]; // [rsp+D0h] [rbp-30h] BYREF

  ResourceW = FindResourceW(hModule, (LPCWSTR)0x65, (LPCWSTR)0xA);
  flOldProtect = 0;
  v1 = ResourceW;
  v39 = 0;
  CompressBufferWorkSpaceSize = 0;
  CompressFragmentWorkSpaceSize = 0;
  memset(v50, 0, sizeof(v50));
  if ( ResourceW == nullptr )
    return 0;
  v2 = SizeofResource(hModule, ResourceW);
  v3 = v2;
  if ( v2 < 0x40 )
    return 0;
  Resource = LoadResource(hModule, v1);
  if ( Resource == nullptr )
    return 0;
  v5 = LockResource(Resource);
  v6 = v5;
  if ( v5 == nullptr )
    return 0;
  qmemcpy(v50, v5, 48);
  v7 = v5[3];
  v51 = *(_QWORD *)v50;
  *(_OWORD *)&v50[12] = v7;
  v52 = v50[2];
  v53[0] = (__m128i)_mm_xor_ps((__m128)xmmword_18003AD40, (__m128)xmmword_18003ACB8);
  v53[1] = (__m128i)_mm_xor_ps((__m128)xmmword_18003AD40, (__m128)xmmword_18003ACC8);
  sub_1800126F0((unsigned int)&v50[3], (unsigned int)&v50[3], 52, (unsigned int)v53, (__int64)&v51, 12);
  if ( v50[3] != 844321355 )
    return 0;
  if ( LOWORD(v50[4]) != 1 )
    return 0;
  if ( v50[15] != 0 )
    return 0;
  if ( HIWORD(v50[4]) > 1u )
    return 0;
  if ( *(_QWORD *)&v50[5] != 110333952 )
    return 0;
  if ( *(_QWORD *)&v50[9] != 3283020 )
    return 0;
  if ( *(_QWORD *)&v50[13] != 273585 )
    return 0;
  if ( *(_QWORD *)&v50[7] == 0 )
    return 0;
  if ( *(_QWORD *)&v50[11] == 0 )
    return 0;
  v8 = (unsigned int)v3;
  if ( *(_QWORD *)&v50[11] + *(_QWORD *)&v50[7] + 64LL != v3
    || HIWORD(v50[4]) == 0 && (*(_QWORD *)&v50[7] != 110333952 || *(_QWORD *)&v50[11] != 3283020) )
  {
    return 0;
  }
  v9 = (UCHAR *)(BaseAddress + 4096);
  if ( !sub_180011680((LPVOID)(BaseAddress + 4096), 0x6939324u, 0x40u, &flOldProtect) )
    return 0;
  v10 = nullptr;
  v11 = nullptr;
  if ( HIWORD(v50[4]) == 1 )
  {
    v12 = *(_QWORD *)&v50[7];
    if ( *(_QWORD *)&v50[7] < *(_QWORD *)&v50[11] )
      v12 = *(_QWORD *)&v50[11];
    if ( RtlGetCompressionWorkSpaceSize(4u, &CompressBufferWorkSpaceSize, &CompressFragmentWorkSpaceSize) < 0 )
      goto LABEL_27;
    if ( CompressFragmentWorkSpaceSize == 0 )
      goto LABEL_27;
    v10 = VirtualAlloc(nullptr, v12, 0x3000u, 4u);
    v13 = VirtualAlloc(nullptr, CompressFragmentWorkSpaceSize, 0x3000u, 4u);
    v11 = v13;
    if ( v10 == nullptr )
      goto LABEL_27;
    if ( v13 == nullptr )
      goto LABEL_27;
    sub_1800126F0((_DWORD)v10, (_DWORD)v6 + 64, v50[7], (unsigned int)v53, (__int64)&v51, 64);
    if ( !sub_180011890((__int64)v10, v50[7], (__int64)v9, 110333952, (__int64)v11) )
      goto LABEL_27;
  }
  else
  {
    sub_1800126F0((_DWORD)v9, (_DWORD)v6 + 64, 110333952, (unsigned int)v53, (__int64)&v51, 64);
  }
  if ( !sub_1800118F0(v9, 0x6938CDCu, (__int64)"54F2B387510F3DBCADD1FF9FF6808D9E9F96F5E9E36E43AF41BDFAA0B4D35CD4")
    || (CurrentProcess = GetCurrentProcess(),
        FlushInstructionCache(CurrentProcess, v9, 0x6939000u),
        !sub_180011680(v9, 0x6939324u, 0x20u, &v39)) )
  {
LABEL_27:
    v14 = 110334756;
    v15 = v9;
LABEL_28:
    sub_180011680(v15, v14, flOldProtect, &v39);
LABEL_29:
    if ( v11 != nullptr )
      VirtualFree(v11, 0, 0x8000u);
    if ( v10 != nullptr )
      VirtualFree(v10, 0, 0x8000u);
    return 0;
  }
  v18 = (UCHAR *)(BaseAddress + 155533312);
  if ( !sub_180011680((LPVOID)(BaseAddress + 155533312), 0x32184Cu, 4u, &flOldProtect) )
    goto LABEL_29;
  v38 = *(_QWORD *)&v50[7] + 64LL;
  v19 = v50[7] + 64 + (_DWORD)v6;
  if ( HIWORD(v50[4]) == 1 )
  {
    sub_1800126F0((_DWORD)v10, v19, v50[11], (unsigned int)v53, (__int64)&v51, v38);
    if ( !sub_180011890((__int64)v10, v50[11], (__int64)v18, 3283020, (__int64)v11) )
    {
      v14 = 3283020;
      v15 = v18;
      goto LABEL_28;
    }
  }
  else
  {
    sub_1800126F0((_DWORD)v18, v19, 3283020, (unsigned int)v53, (__int64)&v51, v38);
  }
  v20 = sub_1800118F0(v18, 0x32184Cu, (__int64)"DDE261C092A4E6DC0E81FC69511A53D5B5CD2A6D8F3FC895F42067ED3E646188");
  v14 = 3283020;
  v15 = v18;
  if ( !v20 )
    goto LABEL_28;
  if ( !sub_180011680(v18, 0x32184Cu, 2u, &v39) )
    goto LABEL_29;
  if ( v11 != nullptr )
    VirtualFree(v11, 0, 0x8000u);
  if ( v10 != nullptr )
    VirtualFree(v10, 0, 0x8000u);
  v21 = GetCurrentProcess();
  MinimumWorkingSetSize = 0;
  MaximumWorkingSetSize = 0;
  Flags = 0;
  v22 = v21;
  if ( GetProcessWorkingSetSizeEx(v21, &MinimumWorkingSetSize, &MaximumWorkingSetSize, &Flags) )
  {
    v23 = MaximumWorkingSetSize;
    if ( MaximumWorkingSetSize < 0xAC5AB70 )
      v23 = 247835504;
    SetProcessWorkingSetSizeEx(v22, 0xAC5AB70u, v23, Flags);
  }
  v24 = VirtualLock(v9, 0x6939324u);
  v25 = (unsigned int)TlsIndex;
  v26 = !v24;
  v27 = *(_DWORD *)(*((_QWORD *)NtCurrentTeb()->ThreadLocalStoragePointer + (unsigned int)TlsIndex) + 4LL);
  if ( v26 )
  {
    if ( dword_180050BB0 > v27 )
    {
      sub_180016890(&dword_180050BB0);
      if ( dword_180050BB0 == -1 )
      {
        ModuleHandleW = GetModuleHandleW(L"kernelbase.dll");
        if ( ModuleHandleW != nullptr || (ModuleHandleW = GetModuleHandleW(L"kernel32.dll")) != nullptr )
          PrefetchVirtualMemory = GetProcAddress(ModuleHandleW, "PrefetchVirtualMemory");
        else
          PrefetchVirtualMemory = nullptr;
        qword_180050BA8 = (__int64)PrefetchVirtualMemory;
        sub_180016820(&dword_180050BB0);
      }
    }
    v30 = (void (__fastcall *)(void *, __int64, UCHAR **, _QWORD))qword_180050BA8;
    if ( qword_180050BA8 == 0 )
      goto LABEL_72;
    v46 = v9;
    v47 = 110334756;
    v31 = 2;
    v48 = v18;
    v49 = 3283020;
  }
  else
  {
    if ( dword_180050BC0 > v27 )
    {
      sub_180016890(&dword_180050BC0);
      if ( dword_180050BC0 == -1 )
      {
        v32 = GetModuleHandleW(L"kernelbase.dll");
        if ( v32 != nullptr || (v32 = GetModuleHandleW(L"kernel32.dll")) != nullptr )
          ProcAddress = GetProcAddress(v32, "PrefetchVirtualMemory");
        else
          ProcAddress = nullptr;
        qword_180050BB8 = (__int64)ProcAddress;
        sub_180016820(&dword_180050BC0);
      }
    }
    v30 = (void (__fastcall *)(void *, __int64, UCHAR **, _QWORD))qword_180050BB8;
    if ( qword_180050BB8 == 0 )
      goto LABEL_72;
    v46 = v18;
    v47 = 3283020;
    v31 = 1;
  }
  v30(v22, v31, &v46, 0);
LABEL_72:
  if ( dword_180050BD0 > *(_DWORD *)(*((_QWORD *)NtCurrentTeb()->ThreadLocalStoragePointer + v25) + 4LL) )
  {
    sub_180016890(&dword_180050BD0);
    if ( dword_180050BD0 == -1 )
    {
      v34 = GetModuleHandleW(L"kernelbase.dll");
      if ( v34 != nullptr || (v34 = GetModuleHandleW(L"kernel32.dll")) != nullptr )
        DiscardVirtualMemory = GetProcAddress(v34, "DiscardVirtualMemory");
      else
        DiscardVirtualMemory = nullptr;
      qword_180050BC8 = (__int64 (__fastcall *)(_QWORD, _QWORD))DiscardVirtualMemory;
      sub_180016820(&dword_180050BD0);
    }
  }
  if ( qword_180050BC8 != nullptr )
  {
    v36 = ((unsigned __int64)v6 + 4095) & 0xFFFFFFFFFFFFF000uLL;
    v37 = ((unsigned __int64)v6 + v8) & 0xFFFFFFFFFFFFF000uLL;
    if ( v37 > v36 )
      qword_180050BC8(v36, v37 - v36);
  }
  return 1;
}



/* ===== sub_1800126F0  0x1800126F0  size=684 ===== */
void __fastcall sub_1800126F0(__int64 a1, __int64 a2, unsigned __int64 a3, _OWORD *a4, int *a5, unsigned __int64 a6)
{
  unsigned __int64 v6; // rbx
  __int64 v7; // rsi
  unsigned __int64 v8; // rbp
  __int128 v12; // xmm0
  __int128 v13; // xmm1
  unsigned __int64 v14; // rdi
  unsigned __int64 v15; // rax
  unsigned __int64 v16; // r8
  unsigned __int64 v17; // rdx
  __int64 v18; // r8
  __m128 v19; // xmm0
  __m128 v20; // xmm1
  __m128 v21; // xmm0
  __m128 v22; // xmm1
  char *v23; // rcx
  __m128 v24; // xmm1
  __m128 v25; // xmm0
  __int64 v26; // xmm0_8
  __int64 v27; // xmm1_8
  __int64 v28; // rcx
  char v29; // r8
  __int64 v30; // rcx
  _OWORD *i; // [rsp+20h] [rbp-C8h]
  char v32; // [rsp+2Fh] [rbp-B9h] BYREF
  _QWORD v33[8]; // [rsp+30h] [rbp-B8h] BYREF
  _OWORD v34[3]; // [rsp+70h] [rbp-78h] BYREF
  int v35; // [rsp+A0h] [rbp-48h]
  int v36; // [rsp+A4h] [rbp-44h]
  int v37; // [rsp+A8h] [rbp-40h]
  int v38; // [rsp+ACh] [rbp-3Ch]

  v6 = 0;
  v7 = a6 & 0x3F;
  v8 = a6 >> 6;
  for ( i = a4; v6 < a3; LODWORD(v8) = v8 + 1 )
  {
    v12 = *a4;
    v13 = a4[1];
    qmemcpy(v34, "expand 32-byte k", 16);
    v14 = 64 - v7;
    if ( a3 - v6 < 64 - v7 )
      v14 = a3 - v6;
    v34[1] = v12;
    v36 = *a5;
    v37 = a5[1];
    v38 = a5[2];
    v34[2] = v13;
    v35 = v8;
    sub_180012440((__int64)v33, v34);
    if ( v14 != 0 )
    {
      v15 = 0;
      if ( v14 < 8 )
        goto LABEL_19;
      v16 = v6 + v14 + a1 - 1;
      if ( a1 + v6 <= a2 + v6 + v14 - 1 && v16 >= v6 + a2 )
        goto LABEL_19;
      if ( a1 + v6 <= (unsigned __int64)(&v32 + v7 + v14) && v16 >= (unsigned __int64)v33 + v7 )
        goto LABEL_19;
      if ( v14 < 0x40 )
        goto LABEL_20;
      do
      {
        v17 = v15 + v6;
        v18 = a1 + v15;
        v19 = *(__m128 *)(a2 + v15 + v6 + 16);
        *(__m128 *)(v6 + v18) = _mm_xor_ps(*(__m128 *)(a2 + v15 + v6), *(__m128 *)((char *)v33 + v15 + v7));
        v20 = _mm_xor_ps(*(__m128 *)((char *)&v33[2] + v15 + v7), v19);
        v21 = *(__m128 *)(a2 + v15 + v6 + 32);
        *(__m128 *)(v6 + v18 + 16) = v20;
        v22 = *(__m128 *)((char *)&v33[4] + v15 + v7);
        v23 = (char *)&v33[6] + v15;
        v15 += 64LL;
        v24 = _mm_xor_ps(v22, v21);
        v25 = *(__m128 *)(a2 + v17 + 48);
        *(__m128 *)(v6 + v18 + 32) = v24;
        *(__m128 *)(v6 + v18 + 48) = _mm_xor_ps(*(__m128 *)&v23[v7], v25);
      }
      while ( v15 < (v14 & 0xFFFFFFFFFFFFFFC0uLL) );
      if ( (v14 & 0x38) != 0 )
      {
LABEL_20:
        do
        {
          v26 = *(_QWORD *)((char *)v33 + v15 + v7);
          v27 = *(_QWORD *)(a2 + v15 + v6);
          v28 = a1 + v15;
          v15 += 8LL;
          *(_QWORD *)(v6 + v28) = v27 ^ v26;
        }
        while ( v15 < (v14 & 0xFFFFFFFFFFFFFFF8uLL) );
      }
      if ( v15 < v14 )
      {
LABEL_19:
        do
        {
          v29 = *((_BYTE *)v33 + v15 + v7) ^ *(_BYTE *)(a2 + v15 + v6);
          v30 = a1 + v15++;
          *(_BYTE *)(v6 + v30) = v29;
        }
        while ( v15 < v14 );
      }
    }
    a4 = i;
    v6 += v14;
    v7 = 0;
  }
}



/* ===== sub_180012440  0x180012440  size=685 ===== */
__int64 __fastcall sub_180012440(__int64 a1, _OWORD *a2)
{
  __int128 v2; // xmm0
  __int128 v3; // xmm1
  __int128 v4; // xmm0
  int v5; // r14d
  int v6; // r8d
  int v7; // esi
  int v8; // ebx
  int v9; // r9d
  int v10; // r11d
  int v11; // r10d
  int v12; // edi
  unsigned int v13; // r12d
  unsigned int v14; // r15d
  int v15; // edi
  int v16; // edx
  int v17; // ebx
  int v18; // r10d
  int v19; // r15d
  int v20; // r13d
  int v21; // edx
  int v22; // edi
  int v23; // r11d
  int v24; // r12d
  int v25; // r10d
  int v26; // edx
  int v27; // esi
  int v28; // r9d
  int v29; // r8d
  int v30; // r11d
  int v31; // edx
  int v32; // r14d
  int v33; // r9d
  int v34; // eax
  int v35; // ebx
  int v36; // edx
  int v37; // ecx
  int v38; // edx
  int v39; // r8d
  int v40; // eax
  int v41; // ecx
  int v42; // edx
  int v43; // r8d
  int v44; // r10d
  int v45; // eax
  int v46; // ecx
  int v47; // r8d
  int v48; // ebx
  _OWORD *v49; // rdx
  __int64 result; // rax
  __int64 v51; // r8
  int v52; // [rsp+0h] [rbp-78h]
  int v53; // [rsp+4h] [rbp-74h]
  int v54; // [rsp+8h] [rbp-70h]
  int v55; // [rsp+Ch] [rbp-6Ch]
  _DWORD v56[4]; // [rsp+10h] [rbp-68h]
  __int128 v57; // [rsp+20h] [rbp-58h]
  __int128 v58; // [rsp+30h] [rbp-48h]
  __int128 v59; // [rsp+40h] [rbp-38h]
  int v60; // [rsp+50h] [rbp-28h]
  int v61; // [rsp+54h] [rbp-24h]
  int v62; // [rsp+58h] [rbp-20h]
  _OWORD *v63; // [rsp+60h] [rbp-18h]
  __int64 v64; // [rsp+68h] [rbp-10h]

  v2 = *a2;
  v63 = a2;
  v3 = a2[1];
  v64 = a1;
  *(_OWORD *)v56 = v2;
  v55 = 10;
  v4 = a2[2];
  v57 = v3;
  v5 = HIDWORD(v3);
  v6 = DWORD2(v3);
  v7 = DWORD1(v3);
  v8 = v3;
  v59 = a2[3];
  v9 = HIDWORD(v59);
  v10 = DWORD2(v59);
  v11 = DWORD1(v59);
  v12 = v59;
  v58 = v4;
  v13 = DWORD1(v4);
  v14 = v4;
  do
  {
    v15 = __ROR4__((v8 + v56[0]) ^ v12, 16);
    v16 = __ROR4__(v8 ^ (v14 + v15), 20);
    v17 = v16 + v8 + v56[0];
    v18 = __ROR4__((v7 + v56[1]) ^ v11, 16);
    v54 = __ROR4__(v17 ^ v15, 24);
    v19 = v14 + v15 + v54;
    v20 = __ROR4__(v16 ^ v19, 25);
    v21 = __ROR4__(v7 ^ (v13 + v18), 20);
    v22 = v21 + v7 + v56[1];
    v23 = __ROR4__((v6 + v56[2]) ^ v10, 16);
    v60 = __ROR4__(v22 ^ v18, 24);
    v24 = v13 + v18 + v60;
    v25 = __ROR4__(v21 ^ v24, 25);
    v26 = __ROR4__(v6 ^ (v23 + DWORD2(v58)), 20);
    v27 = v26 + v6 + v56[2];
    v28 = __ROR4__((v5 + v56[3]) ^ v9, 16);
    v61 = __ROR4__(v27 ^ v23, 24);
    v29 = v23 + DWORD2(v58) + v61;
    v30 = __ROR4__(v26 ^ v29, 25);
    v31 = __ROR4__(v5 ^ (v28 + HIDWORD(v58)), 20);
    v32 = v31 + v5 + v56[3];
    v52 = __ROR4__(v32 ^ v28, 24);
    v33 = v28 + HIDWORD(v58) + v52;
    v53 = __ROR4__(v31 ^ v33, 25);
    v34 = v25 + v17;
    v35 = __ROR4__((v25 + v17) ^ v52, 16);
    v36 = __ROR4__(v25 ^ (v35 + v29), 20);
    v56[0] = v36 + v34;
    HIDWORD(v59) = __ROR4__((v36 + v34) ^ v35, 24);
    DWORD2(v58) = HIDWORD(v59) + v35 + v29;
    v62 = __ROR4__(v36 ^ DWORD2(v58), 25);
    DWORD1(v57) = v62;
    v37 = __ROR4__(v54 ^ (v30 + v22), 16);
    v38 = v33 + v37;
    v9 = HIDWORD(v59);
    v39 = __ROR4__(v30 ^ v38, 20);
    v56[1] = v39 + v30 + v22;
    v12 = __ROR4__(v37 ^ v56[1], 24);
    LODWORD(v59) = v12;
    HIDWORD(v58) = v38 + v12;
    DWORD2(v57) = __ROR4__(v39 ^ (v38 + v12), 25);
    v40 = v53 + v27;
    v7 = v62;
    v41 = __ROR4__(v60 ^ v40, 16);
    v42 = v41 + v19;
    v43 = __ROR4__((v41 + v19) ^ v53, 20);
    v44 = v43 + v40;
    v45 = v32 + v20;
    v56[2] = v44;
    v11 = __ROR4__(v41 ^ v44, 24);
    v46 = __ROR4__(v61 ^ (v32 + v20), 16);
    DWORD1(v59) = v11;
    v14 = v11 + v42;
    v5 = __ROR4__((v11 + v42) ^ v43, 25);
    HIDWORD(v57) = v5;
    v47 = __ROR4__(v20 ^ (v46 + v24), 20);
    v56[3] = v45 + v47;
    v10 = __ROR4__(v46 ^ (v45 + v47), 24);
    DWORD2(v59) = v10;
    v13 = v10 + v46 + v24;
    v48 = v47 ^ v13;
    v6 = DWORD2(v57);
    v8 = __ROR4__(v48, 25);
    --v55;
  }
  while ( v55 != 0 );
  v49 = v63;
  result = 0;
  v51 = v64;
  LODWORD(v57) = v8;
  *(_QWORD *)&v58 = __PAIR64__(v13, v14);
  do
  {
    *(_DWORD *)(v51 + 1 * result) = v56[result * 4] + LODWORD(v49[result]);
    *(_DWORD *)(v51 + 1 * result + 4) = v56[result * 4 + 1] + DWORD1(v49[result]);
    *(_DWORD *)(v51 + 1 * result + 8) = v56[result * 4 + 2] + DWORD2(v49[result]);
    *(_DWORD *)(v51 + 1 * result + 12) = v56[result * 4 + 3] + HIDWORD(v49[result]);
    ++result;
  }
  while ( result != 4 );
  return result * 4;
}



/* ===== sub_1800118F0  0x1800118F0  size=877 ===== */
bool __fastcall sub_1800118F0(UCHAR *a1, ULONG a2, __int64 a3)
{
  int v4; // r11d
  __int64 v5; // r10
  int v6; // edi
  unsigned __int64 v7; // rdx
  __int64 v8; // r8
  __int64 v9; // r9
  __int64 v10; // rcx
  char v11; // al
  char v12; // al
  char v13; // al
  char v14; // al
  char v15; // al
  char v16; // al
  char v17; // al
  char v18; // al
  char v19; // al
  char v20; // al
  char v21; // al
  char v22; // al
  char v23; // al
  char v24; // al
  __int64 v25; // rcx
  UCHAR v27[7]; // [rsp+19h] [rbp-40h]
  UCHAR pbOutput[32]; // [rsp+20h] [rbp-39h] BYREF
  _BYTE v29[80]; // [rsp+40h] [rbp-19h] BYREF

  if ( (unsigned __int8)sub_180013D50(a1, a2, pbOutput) == 0 )
    return false;
  v4 = 0;
  v5 = 0;
  v6 = 0;
  do
  {
    v7 = (unsigned __int64)pbOutput[v5 + 2] >> 4;
    v8 = pbOutput[v5 + 2] & 0xF;
    v9 = v6;
    v10 = pbOutput[v5] & 0xF;
    v29[v6] = a0123456789abcd[(unsigned __int64)pbOutput[v5] >> 4];
    v11 = a0123456789abcd[v10];
    LODWORD(v10) = pbOutput[v5 + 1];
    v29[v6 + 1] = v11;
    v29[v6 + 2] = a0123456789abcd[(unsigned __int64)(unsigned int)v10 >> 4];
    v29[v6 + 3] = a0123456789abcd[v10 & 0xF];
    v29[2 * v4 + 4] = a0123456789abcd[v7];
    v12 = a0123456789abcd[v8];
    LODWORD(v8) = pbOutput[v5 + 3];
    v29[v6 + 5] = v12;
    v29[2 * v4 + 6] = a0123456789abcd[(unsigned __int64)(unsigned int)v8 >> 4];
    v13 = a0123456789abcd[v8 & 0xF];
    LODWORD(v8) = pbOutput[v5 + 4];
    v29[v6 + 7] = v13;
    v29[2 * v4 + 8] = a0123456789abcd[(unsigned __int64)(unsigned int)v8 >> 4];
    v14 = a0123456789abcd[v8 & 0xF];
    LODWORD(v8) = pbOutput[v5 + 5];
    v29[v6 + 9] = v14;
    v29[2 * v4 + 10] = a0123456789abcd[(unsigned __int64)(unsigned int)v8 >> 4];
    v15 = a0123456789abcd[v8 & 0xF];
    LODWORD(v8) = pbOutput[v5 + 6];
    v29[v6 + 11] = v15;
    v29[2 * v4 + 12] = a0123456789abcd[(unsigned __int64)(unsigned int)v8 >> 4];
    v16 = a0123456789abcd[v8 & 0xF];
    LODWORD(v8) = pbOutput[v5 + 7];
    v29[v6 + 13] = v16;
    v29[2 * v4 + 14] = a0123456789abcd[(unsigned __int64)(unsigned int)v8 >> 4];
    v17 = a0123456789abcd[v8 & 0xF];
    LOBYTE(v8) = pbOutput[v5 + 8];
    v29[v6 + 15] = v17;
    v5 += 16;
    v6 += 32;
    v29[2 * v4 + 16] = a0123456789abcd[(unsigned __int64)(unsigned __int8)v8 >> 4];
    v18 = a0123456789abcd[v8 & 0xF];
    LODWORD(v8) = v27[v5];
    v29[v9 + 17] = v18;
    v29[2 * v4 + 18] = a0123456789abcd[(unsigned __int64)(unsigned int)v8 >> 4];
    v19 = a0123456789abcd[v8 & 0xF];
    LODWORD(v8) = v27[v5 + 1];
    v29[v9 + 19] = v19;
    v29[2 * v4 + 20] = a0123456789abcd[(unsigned __int64)(unsigned int)v8 >> 4];
    v20 = a0123456789abcd[v8 & 0xF];
    LODWORD(v8) = v27[v5 + 2];
    v29[v9 + 21] = v20;
    v29[2 * v4 + 22] = a0123456789abcd[(unsigned __int64)(unsigned int)v8 >> 4];
    v21 = a0123456789abcd[v8 & 0xF];
    LODWORD(v8) = v27[v5 + 3];
    v29[v9 + 23] = v21;
    v29[2 * v4 + 24] = a0123456789abcd[(unsigned __int64)(unsigned int)v8 >> 4];
    v22 = a0123456789abcd[v8 & 0xF];
    LODWORD(v8) = v27[v5 + 4];
    v29[v9 + 25] = v22;
    v29[2 * v4 + 26] = a0123456789abcd[(unsigned __int64)(unsigned int)v8 >> 4];
    v23 = a0123456789abcd[v8 & 0xF];
    LODWORD(v8) = v27[v5 + 5];
    v29[v9 + 27] = v23;
    v29[2 * v4 + 28] = a0123456789abcd[(unsigned __int64)(unsigned int)v8 >> 4];
    v24 = a0123456789abcd[v8 & 0xF];
    LODWORD(v8) = v27[v5 + 6];
    v29[v9 + 29] = v24;
    v25 = 2 * v4 + 30;
    v4 += 16;
    v29[v25] = a0123456789abcd[(unsigned __int64)(unsigned int)v8 >> 4];
    v29[v9 + 31] = a0123456789abcd[v8 & 0xF];
  }
  while ( v4 < 32 );
  v29[64] = 0;
  return (unsigned int)sub_180026550(v29, a3) == 0;
}



/* ===== sub_180011890  0x180011890  size=94 ===== */
bool __fastcall sub_180011890(__int64 a1, int a2, __int64 a3, __int64 a4, __int64 a5)
{
  _DWORD v7[6]; // [rsp+40h] [rbp-18h] BYREF

  v7[0] = 0;
  return (int)RtlDecompressBufferEx(4, a3, (unsigned int)a4, a1, a2, v7, a5) >= 0 && v7[0] == a4;
}



/* ===== sub_180014890  0x180014890  size=965 ===== */
char sub_180014890()
{
  _WORD *v0; // rax
  unsigned __int64 v1; // rax
  char v2; // r13
  char v3; // r12
  unsigned __int16 v4; // si
  ULONG64 v5; // r15
  ULONG64 v6; // r14
  ULONG64 v7; // rbx
  int v8; // eax
  int v9; // edi
  int v10; // eax
  ULONG64 v11; // rbx
  DWORD v12; // r8d
  bool v14; // [rsp+20h] [rbp-298h] BYREF
  bool v15; // [rsp+21h] [rbp-297h] BYREF
  DWORD flOldProtect; // [rsp+24h] [rbp-294h] BYREF
  DWORD v17; // [rsp+28h] [rbp-290h] BYREF
  UCHAR pbBuffer[8]; // [rsp+30h] [rbp-288h] BYREF
  __int64 v19; // [rsp+38h] [rbp-280h] BYREF
  int v20; // [rsp+40h] [rbp-278h]
  WCHAR Filename[264]; // [rsp+50h] [rbp-268h] BYREF

  sub_180026080(Filename, 0, 520);
  *(_QWORD *)pbBuffer = 0;
  if ( GetModuleFileNameW(hModule, Filename, 0x104u) - 1 > 0x102 )
    return 0;
  v0 = (_WORD *)sub_180017880(Filename, 92);
  if ( v0 != nullptr )
    *v0 = 0;
  v1 = sub_18001CDF0(Filename);
  sub_180014560((unsigned __int64 *)&qword_180050000, (__int64)Filename, v1);
  BaseAddress = (ULONG64)GetModuleHandleW(nullptr);
  QueryPerformanceCounter(&PerformanceCount);
  v15 = false;
  v14 = false;
  sub_180011220(&v15, &v14);
  if ( !sub_180011840() || (unsigned __int8)sub_180016600() == 0 )
    return 0;
  sub_1800165D0();
  sub_1800165F0();
  if ( hModule != nullptr )
    sub_180016690(hModule, *(unsigned int *)((char *)hModule + *((int *)hModule + 15) + 80));
  if ( !sub_180013570() )
    return 0;
  if ( sub_180011D00() == 0 )
    return 0;
  sub_180011C60();
  if ( (unsigned __int8)sub_180014E90(128) == 0 && !sub_180014350() )
    return 0;
  if ( (unsigned __int8)sub_180014E90(1) == 0 )
  {
    v2 = 0;
    v3 = 0;
    v4 = 0;
    v5 = BaseAddress + *(int *)(BaseAddress + 60);
    v6 = v5 + *(unsigned __int16 *)(v5 + 20);
    if ( *(_WORD *)(v5 + 6) == 0 )
      return 0;
    do
    {
      v7 = v6 + 40LL * v4;
      v8 = sub_1800264C0(v7 + 24, ".text", 8);
      v15 = v8 == 0;
      v9 = v8;
      v10 = sub_1800264C0(v7 + 24, "tempest", 8);
      v14 = v10 == 0;
      flOldProtect = 0;
      v17 = 0;
      if ( v9 == 0 || v10 == 0 )
      {
        v11 = v6 + 40LL * v4;
        if ( !VirtualProtect((LPVOID)(v11 + 60), 4u, 4u, &flOldProtect) )
          return 0;
        v12 = flOldProtect;
        *(_DWORD *)(v6 + 40LL * v4 + 60) = 1610612768;
        VirtualProtect((LPVOID)(v11 + 60), 4u, v12, &v17);
        v2 |= v15;
        v3 |= v14;
      }
      ++v4;
    }
    while ( v4 < *(_WORD *)(v5 + 6) );
    if ( v2 == 0 || v3 == 0 )
      return 0;
  }
  if ( sub_180012C10() == 0 )
    return 0;
  sub_180013080();
  if ( (unsigned __int8)sub_180014E90(2) == 0
    && (!sub_180012FE0()
     || !sub_180013010()
     || (unsigned __int8)sub_180014E90(64) == 0 && (unsigned __int8)sub_180012FD0() == 0) )
  {
    return 0;
  }
  if ( (unsigned __int8)sub_180014E90(4) == 0 && !sub_1800130C0() )
    return 0;
  QueryPerformanceCounter(&stru_180051900);
  if ( (unsigned __int8)sub_180014E90(8) == 0 && (unsigned __int8)sub_180013600() == 0 )
    return 0;
  if ( (unsigned __int8)sub_180014E90(16) == 0 && !sub_180013650(pbBuffer) )
    return 0;
  if ( (unsigned __int8)sub_180014E90(32) == 0
    && RtlAddFunctionTable((PRUNTIME_FUNCTION)(BaseAddress + 155533312), 0x42CB1u, BaseAddress) == 0 )
  {
    return 0;
  }
  v19 = 0;
  v20 = 0;
  sub_180011450((__int64)&v19, (__int64)sub_180014F90);
  if ( !sub_1800112B0(BaseAddress + 160903172)
    || sub_1800116D0(BaseAddress + 160903172, (__int64)&v19, 0xCu, 0x20u) == 0 )
  {
    return 0;
  }
  sub_180014540();
  return 1;
}



/* ===== sub_180013260  0x180013260  size=170 ===== */
int sub_180013260()
{
  unsigned __int64 i; // rax
  HANDLE Thread; // rax
  CHAR Buffer[8]; // [rsp+30h] [rbp-28h] BYREF
  CHAR Name[16]; // [rsp+38h] [rbp-20h] BYREF

  *(_QWORD *)Buffer = 0;
  for ( i = 0; i < 0xF; ++i )
    Name[i] = byte_18003D950[i] ^ 0x5B;
  LODWORD(Thread) = GetEnvironmentVariableA(Name, Buffer, 8u);
  if ( (_DWORD)Thread != 0 && Buffer[0] == 49 )
  {
    Thread = CreateThread(nullptr, 0, StartAddress, nullptr, 0, nullptr);
    if ( Thread != nullptr )
      LODWORD(Thread) = CloseHandle(Thread);
  }
  return (int)Thread;
}



/* ===== sub_180014E90  0x180014E90  size=221 ===== */
bool __fastcall sub_180014E90(int a1)
{
  int v3; // eax
  CHAR Name[16]; // [rsp+20h] [rbp-48h] BYREF
  CHAR Buffer[16]; // [rsp+30h] [rbp-38h] BYREF
  __int128 v6; // [rsp+40h] [rbp-28h]

  if ( dword_1800518BC > *(_DWORD *)(*((_QWORD *)NtCurrentTeb()->ThreadLocalStoragePointer + (unsigned int)TlsIndex)
                                   + 4LL) )
  {
    sub_180016890(&dword_1800518BC);
    if ( dword_1800518BC == -1 )
    {
      strcpy(Name, "KRIOS_SKIP");
      *(_OWORD *)Buffer = 0;
      v6 = 0;
      if ( GetEnvironmentVariableA(Name, Buffer, 0x20u) != 0 )
        v3 = sub_18001CD30(Buffer, 0, 16);
      else
        v3 = 0;
      dword_1800518B8 = v3;
      sub_180016820(&dword_1800518BC);
    }
  }
  return (a1 & dword_1800518B8) != 0;
}



/* ===== sub_180015430  0x180015430  size=215 ===== */
char sub_180015430()
{
  HANDLE Thread; // rax
  void *v1; // rbx
  CHAR Name[16]; // [rsp+30h] [rbp-38h] BYREF
  CHAR Buffer[16]; // [rsp+40h] [rbp-28h] BYREF

  strcpy(Name, "KRIOS_LUAU");
  *(_OWORD *)Buffer = 0;
  if ( GetEnvironmentVariableA(Name, Buffer, 0x10u) != 0 && (Buffer[0] | 0x20) == 0x6F && (Buffer[1] | 0x20) == 0x66 )
  {
    LOBYTE(Thread) = 1;
  }
  else
  {
    Thread = CreateThread(nullptr, 0, (LPTHREAD_START_ROUTINE)sub_180015210, nullptr, 0, nullptr);
    v1 = Thread;
    if ( Thread != nullptr )
    {
      SetThreadPriority(Thread, -1);
      CloseHandle(v1);
      LOBYTE(Thread) = 1;
    }
  }
  return (char)Thread;
}



/* ===== sub_180015510  0x180015510  size=655 ===== */
__int64 __fastcall sub_180015510(DWORD64 Parameter)
{
  int (__fastcall *v2)(HANDLE, HANDLE, __int64, _QWORD, _DWORD, HANDLE *); // rsi
  DWORD CurrentThreadId; // r14d
  HANDLE CurrentProcess; // r15
  DWORD i; // ecx
  HANDLE CurrentThread; // rbx
  HANDLE v7; // rbx
  HMODULE ModuleHandleW; // rax
  FARPROC NtGetNextThread; // rax
  HANDLE Thread[2]; // [rsp+30h] [rbp-D0h] BYREF
  CONTEXT Context; // [rsp+40h] [rbp-C0h] BYREF

  if ( Parameter != 0 )
  {
    if ( dword_180051930 > *(_DWORD *)(*((_QWORD *)NtCurrentTeb()->ThreadLocalStoragePointer + (unsigned int)TlsIndex)
                                     + 4LL) )
    {
      sub_180016890(&dword_180051930);
      if ( dword_180051930 == -1 )
      {
        ModuleHandleW = GetModuleHandleW(L"ntdll.dll");
        if ( ModuleHandleW != nullptr )
          NtGetNextThread = GetProcAddress(ModuleHandleW, "NtGetNextThread");
        else
          NtGetNextThread = nullptr;
        qword_180051928 = (__int64)NtGetNextThread;
        sub_180016820(&dword_180051930);
      }
    }
    v2 = (int (__fastcall *)(HANDLE, HANDLE, __int64, _QWORD, _DWORD, HANDLE *))qword_180051928;
    CurrentThreadId = GetCurrentThreadId();
    CurrentProcess = GetCurrentProcess();
    for ( i = 3000; ; i = 2000 )
    {
      Sleep(i);
      sub_180026080(&Context, 0, 1232);
      Context.ContextFlags = 1048592;
      CurrentThread = GetCurrentThread();
      if ( GetThreadContext(CurrentThread, &Context)
        && (Context.Dr0 | Context.Dr1 | Context.Dr2 | Context.Dr3 | Context.Dr7) == 0 )
      {
        Context.Dr0 = Parameter;
        Context.Dr6 = 0;
        Context.Dr7 = 1;
        SetThreadContext(CurrentThread, &Context);
      }
      if ( v2 != nullptr )
      {
        Thread[0] = nullptr;
        v7 = nullptr;
        if ( v2(CurrentProcess, nullptr, 2074, 0, 0, Thread) >= 0 )
        {
          do
          {
            if ( v7 != nullptr )
              CloseHandle(v7);
            v7 = Thread[0];
            if ( GetThreadId(Thread[0]) != CurrentThreadId && SuspendThread(v7) != -1 )
            {
              sub_180026080(&Context, 0, 1232);
              Context.ContextFlags = 1048592;
              if ( GetThreadContext(v7, &Context)
                && (Context.Dr0 | Context.Dr1 | Context.Dr2 | Context.Dr3 | Context.Dr7) == 0 )
              {
                Context.Dr0 = Parameter;
                Context.Dr6 = 0;
                Context.Dr7 = 1;
                SetThreadContext(v7, &Context);
              }
              ResumeThread(v7);
            }
          }
          while ( v2(CurrentProcess, v7, 2074, 0, 0, Thread) >= 0 );
          if ( v7 != nullptr )
            CloseHandle(v7);
        }
      }
    }
  }
  return 0;
}



/* ===== sub_1800157A0  0x1800157A0  size=327 ===== */
char sub_1800157A0()
{
  ULONG64 v1; // rdx
  unsigned __int16 v2; // r11
  ULONG64 v3; // r10
  unsigned __int16 v4; // cx
  void *v5; // r9
  HANDLE Thread; // rax
  void *v7; // rbx
  CHAR Name[16]; // [rsp+30h] [rbp-38h] BYREF
  CHAR Buffer[16]; // [rsp+40h] [rbp-28h] BYREF

  strcpy(Name, "KRIOS_DR");
  *(_OWORD *)Buffer = 0;
  if ( GetEnvironmentVariableA(Name, Buffer, 0x10u) != 0 && (Buffer[0] | 0x20) == 0x6F && (Buffer[1] | 0x20) == 0x66 )
    return 1;
  if ( BaseAddress == 0 )
    return 0;
  if ( *(_WORD *)BaseAddress != 23117 )
    return 0;
  v1 = BaseAddress + *(int *)(BaseAddress + 60);
  if ( *(_DWORD *)v1 != 17744 )
    return 0;
  v2 = *(_WORD *)(v1 + 6);
  v3 = v1 + *(unsigned __int16 *)(v1 + 20);
  v4 = 0;
  if ( v2 == 0 )
    return 0;
  while ( (*(_DWORD *)(v3 + 40LL * v4 + 60) & 0x60000000) != 0x40000000 || *(int *)(v3 + 40LL * v4 + 60) < 0 )
  {
    if ( ++v4 >= v2 )
      return 0;
  }
  v5 = (void *)(BaseAddress + *(unsigned int *)(v3 + 40LL * v4 + 36));
  if ( v5 == nullptr )
    return 0;
  Thread = CreateThread(nullptr, 0, (LPTHREAD_START_ROUTINE)sub_180015510, v5, 0, nullptr);
  v7 = Thread;
  if ( Thread == nullptr )
    return 0;
  SetThreadPriority(Thread, -1);
  CloseHandle(v7);
  return 1;
}



/* ===== sub_180015210  0x180015210  size=537 ===== */
void __fastcall __noreturn sub_180015210(PVOID Parameter)
{
  _QWORD *v1; // rcx
  _QWORD *v2; // rcx
  _QWORD *v3; // rcx
  __int64 v4; // rbx
  _QWORD *v5; // rbx
  unsigned __int64 v6; // rdx
  __int64 v7; // rbx
  _DWORD *v8; // rcx
  __int64 v9; // [rsp+68h] [rbp+40h] BYREF

  Sleep(0xBB8u);
  sub_180015110();
  while ( 1 )
  {
    if ( BaseAddress != 0 )
    {
      v9 = 0;
      if ( sub_1800150E0((_QWORD *)(BaseAddress + 148988776), &v9) != 0
        && (unsigned __int64)(v9 - 0x10000) <= 0x7FFFFFFCFFFFLL )
      {
        v1 = (_QWORD *)(v9 + 608);
        v9 = 0;
        if ( sub_1800150E0(v1, &v9) != 0 )
        {
          v2 = (_QWORD *)v9;
          if ( (unsigned __int64)(v9 - 0x10000) <= 0x7FFFFFFCFFFFLL )
          {
            v9 = 0;
            if ( sub_1800150E0(v2, &v9) != 0 && (unsigned __int64)(v9 - 0x10000) <= 0x7FFFFFFCFFFFLL )
            {
              v3 = (_QWORD *)(v9 + 1088);
              v9 = 0;
              if ( sub_1800150E0(v3, &v9) != 0 )
              {
                v4 = v9;
                if ( (unsigned __int64)(v9 - 0x10000) <= 0x7FFFFFFCFFFFLL && v9 != 0 )
                {
                  sub_1800150F0((_BYTE *)(v9 + 3012), 0);
                  LODWORD(v9) = 0;
                  if ( sub_1800150D0((_DWORD *)(v4 + 5608), &v9) != 0 && (unsigned int)v9 >= 3 )
                    sub_180015100((_DWORD *)(v4 + 5608), 0);
                  v5 = (_QWORD *)(v4 + 1048);
                  v9 = 0;
                  if ( sub_1800150E0(v5, &v9) != 0 && v9 != 0 )
                  {
                    v6 = (unsigned int)v5 ^ (unsigned __int64)(unsigned int)v9
                       | v9 & 0xFFFFFFFF00000000uLL ^ ((unsigned __int64)(unsigned int)v5 << 32);
                    if ( v6 - 0x10000 <= 0x7FFFFFFCFFFFLL )
                    {
                      v9 = 0;
                      if ( sub_1800150E0((_QWORD *)(v6 + (unsigned int)dword_180050020), &v9) != 0 )
                      {
                        v7 = v9;
                        if ( (unsigned __int64)(v9 - 0x10000) <= 0x7FFFFFFCFFFFLL )
                        {
                          v8 = (_DWORD *)(v9 + (unsigned int)dword_180050024);
                          LODWORD(v9) = 0;
                          if ( sub_1800150D0(v8, &v9) != 0 && (((unsigned int)v9 >> 28) & 7) != 7 )
                            sub_180015100((_DWORD *)(v7 + (unsigned int)dword_180050024), v9 & 0xFFFFFFF | 0x70000000);
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    Sleep(0x7D0u);
  }
}



/* ===== sub_180016010  0x180016010  size=1009 ===== */
void sub_180016010()
{
  __int64 v0; // rbx
  char *v1; // rsi
  char *v2; // rbx
  char *v3; // rdi
  DWORD v4; // r8d
  _DWORD *v5; // rbx
  unsigned __int64 v6; // rdi
  __int64 v7; // rdi
  _DWORD *v8; // rbx
  char *v9; // rsi
  unsigned __int64 v10; // rdi
  __int64 v11; // rdi
  _DWORD *v12; // rbx
  struct _MEMORY_BASIC_INFORMATION Buffer; // [rsp+20h] [rbp-38h] BYREF
  char *flOldProtect; // [rsp+70h] [rbp+18h] BYREF
  DWORD v15; // [rsp+78h] [rbp+20h] BYREF

  v0 = BaseAddress;
  if ( BaseAddress != 0 )
  {
    flOldProtect = nullptr;
    if ( sub_180015C40(BaseAddress, &flOldProtect) != 0 || sub_180015980(v0, &flOldProtect) != 0 )
    {
      v1 = flOldProtect;
      byte_180051934 = 1;
      v2 = flOldProtect + 3012;
      if ( flOldProtect != (char *)-3012LL )
      {
        memset(&Buffer, 0, sizeof(Buffer));
        if ( VirtualQuery(flOldProtect + 3012, &Buffer, 0x30u) == 48
          && Buffer.State == 4096
          && Buffer.RegionSize != 0
          && Buffer.Protect != 1
          && v2 >= Buffer.BaseAddress )
        {
          v3 = v2 + 1;
          if ( v2 + 1 >= v2 && v3 <= (char *)Buffer.BaseAddress + Buffer.RegionSize && *v2 == 1 )
          {
            memset(&Buffer, 0, sizeof(Buffer));
            if ( VirtualQuery(v2, &Buffer, 0x30u) == 48
              && Buffer.State == 4096
              && Buffer.RegionSize != 0
              && Buffer.Protect != 1
              && v2 >= Buffer.BaseAddress
              && v3 <= (char *)Buffer.BaseAddress + Buffer.RegionSize )
            {
              LODWORD(flOldProtect) = 0;
              v15 = 0;
              if ( sub_180011680(v2, 1u, 4u, (PDWORD)&flOldProtect) )
              {
                v4 = (unsigned int)flOldProtect;
                *v2 = 0;
                sub_180011680(v2, 1u, v4, &v15);
                _InterlockedIncrement(&dword_180051938);
              }
            }
          }
        }
      }
      v5 = v1 + 5608;
      if ( v1 != (char *)-5608LL )
      {
        memset(&Buffer, 0, sizeof(Buffer));
        if ( VirtualQuery(v1 + 5608, &Buffer, 0x30u) == 48
          && Buffer.State == 4096
          && Buffer.RegionSize != 0
          && Buffer.Protect != 1
          && v5 >= Buffer.BaseAddress
          && v1 + 5612 >= v1 + 5608
          && v1 + 5612 <= (char *)Buffer.BaseAddress + Buffer.RegionSize
          && *v5 >= 3u
          && (unsigned __int8)sub_180016470(v1 + 5608) != 0 )
        {
          _InterlockedIncrement(&dword_180051938);
        }
      }
      if ( sub_1800158F0(v1 + 1048, 8) )
      {
        v6 = ((_DWORD)v1 + 1048) ^ (unsigned int)*((_QWORD *)v1 + 131)
           | *((_QWORD *)v1 + 131) & 0xFFFFFFFF00000000uLL ^ ((unsigned __int64)(unsigned int)((_DWORD)v1 + 1048) << 32);
        if ( sub_1800158F0((char *)(v6 + 104), 8) )
        {
          v7 = *(_QWORD *)(v6 + 104);
          v8 = (_DWORD *)(v7 + 1576);
          if ( v7 != -1576 )
          {
            memset(&Buffer, 0, sizeof(Buffer));
            if ( VirtualQuery((LPCVOID)(v7 + 1576), &Buffer, 0x30u) == 48
              && Buffer.State == 4096
              && Buffer.RegionSize != 0
              && Buffer.Protect != 1
              && v8 >= Buffer.BaseAddress
              && v7 + 1580 >= (unsigned __int64)v8
              && (PVOID)(v7 + 1580) <= (char *)Buffer.BaseAddress + Buffer.RegionSize
              && (*v8 | 0x70000000) != *v8
              && (unsigned __int8)sub_180016470((LPVOID)(v7 + 1576)) != 0 )
            {
              _InterlockedIncrement(&dword_180051938);
            }
          }
        }
      }
      v9 = v1 + 1800;
      if ( sub_1800158F0(v9, 8) )
      {
        v10 = (unsigned int)v9 ^ (unsigned int)*(_QWORD *)v9
            | *(_QWORD *)v9 & 0xFFFFFFFF00000000uLL ^ ((unsigned __int64)(unsigned int)v9 << 32);
        if ( sub_1800158F0((char *)(v10 + 104), 8) )
        {
          v11 = *(_QWORD *)(v10 + 104);
          v12 = (_DWORD *)(v11 + 1576);
          if ( v11 != -1576 )
          {
            memset(&Buffer, 0, sizeof(Buffer));
            if ( VirtualQuery((LPCVOID)(v11 + 1576), &Buffer, 0x30u) == 48
              && Buffer.State == 4096
              && Buffer.RegionSize != 0
              && Buffer.Protect != 1
              && v12 >= Buffer.BaseAddress
              && v11 + 1580 >= (unsigned __int64)v12
              && (PVOID)(v11 + 1580) <= (char *)Buffer.BaseAddress + Buffer.RegionSize
              && (*v12 | 0x70000000) != *v12
              && (unsigned __int8)sub_180016470((LPVOID)(v11 + 1576)) != 0 )
            {
              _InterlockedIncrement(&dword_180051938);
            }
          }
        }
      }
    }
    else
    {
      byte_180051934 = 0;
    }
  }
}



/* ===== sub_180016410  0x180016410  size=91 ===== */
void __fastcall __noreturn sub_180016410(PVOID Parameter)
{
  unsigned int v1; // ebx
  int v2; // edi
  char v3; // si

  v1 = 0;
  v2 = 0;
  v3 = 0;
  while ( 1 )
  {
    sub_180016010();
    if ( byte_180051934 != v3 || dword_180051938 != v2 || v1 == 120 * (v1 / 0x78) )
    {
      v3 = byte_180051934;
      v2 = dword_180051938;
    }
    ++v1;
    Sleep(0xFAu);
  }
}



/* ===== sub_180016470  0x180016470  size=115 ===== */
char __fastcall sub_180016470(char *lpAddress, int a2)
{
  DWORD v4; // r8d
  DWORD flOldProtect; // [rsp+40h] [rbp+18h] BYREF
  DWORD v7; // [rsp+48h] [rbp+20h] BYREF

  if ( !sub_1800158F0(lpAddress, 4) )
    return 0;
  flOldProtect = 0;
  v7 = 0;
  if ( !sub_180011680(lpAddress, 4u, 4u, &flOldProtect) )
    return 0;
  v4 = flOldProtect;
  *(_DWORD *)lpAddress = a2;
  sub_180011680(lpAddress, 4u, v4, &v7);
  return 1;
}



/* ===== StartAddress  0x180013310  size=342 ===== */
__int64 __fastcall StartAddress(PVOID Parameter)
{
  __int64 (*v1)(void); // rbx
  int v2; // ebx
  signed __int64 v3; // rdi
  __int64 v4; // r9
  signed __int64 v5; // rcx
  __int64 v6; // r8
  __int64 v7; // rdx
  signed __int64 v8; // rax
  __int128 v10; // [rsp+20h] [rbp-828h] BYREF
  unsigned int v11; // [rsp+30h] [rbp-818h] BYREF
  _DWORD v12[255]; // [rsp+34h] [rbp-814h] BYREF
  int v13; // [rsp+430h] [rbp-418h] BYREF
  _BYTE v14[4]; // [rsp+434h] [rbp-414h] BYREF
  int v15; // [rsp+438h] [rbp-410h]

  v10 = 0;
  Sleep(0x2EE0u);
  if ( _InterlockedCompareExchange(&dword_180051800, 0, 0) == 0 )
  {
    v1 = qword_1800517F8;
    if ( qword_1800517F8 != nullptr )
    {
      DWORD2(v10) = 64;
      *(_QWORD *)&v10 = &unk_18003D910;
      sub_180026080(v14, 197, 1020);
      v13 = 1024;
      ((void (__fastcall *)(__int128 *, int *))v1)(&v10, &v13);
      v2 = v15;
      sub_180026080(v12, 197, 1020);
      v11 = 1024;
      v3 = _InterlockedCompareExchange64(&qword_180051910, 0, 0);
      ((void (__fastcall *)(__int128 *, unsigned int *))(BaseAddress + 88745264))(&v10, &v11);
      v4 = v11;
      v5 = 0;
      v6 = v12[0];
      v7 = v12[1];
      v8 = _InterlockedCompareExchange64(&qword_180051910, 0, 0);
      if ( v2 == 0 || (_DWORD)v4 != 1024 || (_DWORD)v6 != 2 || (_DWORD)v7 != 0 || (v5 = v3 + 1, v8 != v3 + 1) )
      {
        _InterlockedIncrement64((volatile signed __int64 *)(sub_180014530(v5, v7, v6, v4, v10, *((_QWORD *)&v10 + 1))
                                                          + 72));
        sub_180014540();
      }
    }
  }
  return 0;
}

