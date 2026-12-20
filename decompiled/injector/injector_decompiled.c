/*
 * FrostInj.exe - selected functions from IDA Pro 9.5 Hex-Rays output.
 * Input: builds/exec-20261220-210157/FrostInj.exe
 * SHA-256: 3522140d3af55460e22c4a9573399da20fe9938b3d6929495ba395b4fb421887
 * Image base: 0x140000000
 *
 * Names printed here (sub_...) are IDA auto-names, not original symbols.
 * Not all functions are included. See README.md for the explanation of each function.
 */


/* ===== sub_140013160  0x140013160  size=2086 ===== */
__int64 sub_140013160()
{
  const WCHAR *CommandLineW; // rax
  LPWSTR *v1; // rax
  int v2; // r15d
  DWORD v3; // esi
  char v4; // r13
  char v5; // r12
  int v6; // edi
  LPWSTR *i; // r14
  __int64 v8; // rcx
  LPWSTR v9; // r9
  __int64 v10; // rcx
  __int64 v11; // rcx
  WCHAR v12; // ax
  unsigned int v13; // eax
  void *v14; // rcx
  WCHAR *v15; // rbx
  unsigned int v16; // edi
  void *v17; // rcx
  const char *v18; // r8
  DWORD v19; // ebx
  void *v20; // r14
  DWORD LastError; // eax
  __int64 v22; // rdi
  void *v23; // rcx
  const CHAR *v24; // rdx
  HANDLE Toolhelp32Snapshot; // rax
  void *v26; // rdi
  HANDLE v27; // rax
  void *v28; // rbx
  __int64 v29; // rax
  int v30; // r15d
  __int64 v31; // rdi
  int v32; // r13d
  __int64 *v33; // r14
  __int64 *v34; // rbx
  __int64 v35; // rsi
  __int64 v36; // r12
  void *v37; // rcx
  int v38; // esi
  __int64 v39; // r14
  int v40; // edi
  __int64 v41; // rbx
  HANDLE v42; // rax
  void *v43; // rdi
  HANDLE v44; // rax
  void *v45; // rbx
  char v46; // bl
  void *v47; // rcx
  DWORD v48; // eax
  WCHAR *v49; // rcx
  int v51; // [rsp+20h] [rbp-59h]
  DWORD v52; // [rsp+24h] [rbp-55h]
  HANDLE hProcess; // [rsp+28h] [rbp-51h]
  __int64 v54; // [rsp+30h] [rbp-49h]
  __int64 v55; // [rsp+38h] [rbp-41h]
  DWORD te[8]; // [rsp+40h] [rbp-39h] BYREF
  int pNumArgs; // [rsp+60h] [rbp-19h] BYREF
  WCHAR pObjectName[8]; // [rsp+68h] [rbp-11h] BYREF
  __int64 v59; // [rsp+78h] [rbp-1h]
  unsigned __int64 v60; // [rsp+80h] [rbp+7h]

  SetConsoleTitleA("FrostInj");
  pNumArgs = 0;
  CommandLineW = GetCommandLineW();
  v1 = CommandLineToArgvW(CommandLineW, &pNumArgs);
  v2 = pNumArgs;
  v3 = 0;
  v4 = 0;
  v5 = 0;
  v6 = 1;
  for ( i = v1; v6 < v2; ++v6 )
  {
    v8 = 0;
    v9 = i[v6];
    while ( v9[v8] == aInjectOnly[v8] && v9[v8 + 1] == aInjectOnly[v8 + 1] )
    {
      v8 += 2;
      if ( v8 == 14 )
      {
        v4 = 1;
        goto LABEL_20;
      }
    }
    v10 = -1;
    do
    {
      if ( v9[v10 + 1] != aUnlock[v10 + 1] )
        break;
      v10 += 2;
      if ( v10 == 9 )
      {
        v5 = 1;
        goto LABEL_20;
      }
    }
    while ( v9[v10] == aUnlock[v10] );
    v11 = 0;
    while ( 1 )
    {
      v12 = v9[v11++];
      if ( v12 != aPid[v11 - 1] )
        break;
      if ( v11 == 6 )
      {
        if ( v6 + 1 < v2 )
        {
          v13 = wcstoul(i[++v6], nullptr, 10);
          goto LABEL_19;
        }
        break;
      }
    }
    if ( *v9 == 45 )
      continue;
    v13 = wcstoul(i[v6], nullptr, 10);
LABEL_19:
    v3 = v13;
LABEL_20:
    ;
  }
  if ( i != nullptr )
    LocalFree(i);
  memset(te, 0, sizeof(te));
  sub_14000FBB0(te, "Frost-Module.dll", 0x10u);
  sub_140010F00((__int64)pObjectName, (WCHAR *)te);
  if ( *(_QWORD *)&te[6] > 0xFu )
  {
    v14 = *(void **)te;
    if ( (unsigned __int64)(*(_QWORD *)&te[6] + 1LL) >= 0x1000 )
    {
      if ( (unsigned __int64)(*(_QWORD *)te - *(_QWORD *)(*(_QWORD *)te - 8LL) - 8LL) > 0x1F )
        goto LABEL_114;
      v14 = *(void **)(*(_QWORD *)te - 8LL);
    }
    j_j_free(v14);
  }
  if ( v5 != 0 )
  {
    if ( v59 != 0 && (unsigned __int8)sub_140015370(pObjectName) != 0 )
    {
      v15 = pObjectName;
      if ( v60 > 7 )
        v15 = *(WCHAR **)pObjectName;
      v16 = 0;
      sub_140010020("[*] %ls released\n", v15);
    }
    else
    {
      v16 = 1;
      sub_140010020("[!] could not release %s\n", "Frost-Module.dll");
    }
    goto LABEL_108;
  }
  sub_140015370(pObjectName);
  if ( v3 == 0 )
  {
    memset(te, 0, sizeof(te));
    sub_14000FBB0(te, "RobloxPlayerBeta.exe", 0x14u);
    v3 = sub_140013D00((char *)te);
    if ( *(_QWORD *)&te[6] > 0xFu )
    {
      v17 = *(void **)te;
      if ( (unsigned __int64)(*(_QWORD *)&te[6] + 1LL) >= 0x1000 )
      {
        if ( (unsigned __int64)(*(_QWORD *)te - *(_QWORD *)(*(_QWORD *)te - 8LL) - 8LL) > 0x1F )
          goto LABEL_114;
        v17 = *(void **)(*(_QWORD *)te - 8LL);
      }
      j_j_free(v17);
    }
    if ( v3 == 0 )
    {
      MessageBoxA(nullptr, "Roblox not found!", "FrostInj", 0x10u);
LABEL_102:
      std::istream::get(std::cin);
      v16 = 1;
      goto LABEL_108;
    }
  }
  v18 = (const char *)&unk_14001CF88;
  v19 = v3;
  if ( v4 != 0 )
    v18 = " (inject only)";
  v52 = v3;
  sub_140010020("[*] target pid %lu%s\n", v3, v18);
  hProcess = OpenProcess(0x47Au, false, v3);
  v20 = hProcess;
  if ( hProcess == nullptr )
  {
    LastError = GetLastError();
    sub_140010020("[!] OpenProcess failed (%lu), run as admin\n", LastError);
    MessageBoxA(nullptr, "Failed to open Roblox, run as admin.", "FrostInj", 0x10u);
    goto LABEL_102;
  }
  if ( v4 == 0 )
  {
    memset(te, 0, sizeof(te));
    sub_14000FBB0(te, "RobloxPlayerBeta.exe", 0x14u);
    v22 = sub_140013DD0(te, hProcess);
    v54 = v22;
    if ( *(_QWORD *)&te[6] > 0xFu )
    {
      v23 = *(void **)te;
      if ( (unsigned __int64)(*(_QWORD *)&te[6] + 1LL) >= 0x1000 )
      {
        if ( (unsigned __int64)(*(_QWORD *)te - *(_QWORD *)(*(_QWORD *)te - 8LL) - 8LL) > 0x1F )
          goto LABEL_114;
        v23 = *(void **)(*(_QWORD *)te - 8LL);
      }
      j_j_free(v23);
    }
    if ( v22 == 0 )
    {
      sub_140010020("[!] client module not found in target\n");
      v24 = "Client module not found!";
LABEL_101:
      MessageBoxA(nullptr, v24, "FrostInj", 0x10u);
      CloseHandle(v20);
      goto LABEL_102;
    }
    sub_14000F440();
    te[0] = 28;
    memset(&te[1], 0, 24);
    Toolhelp32Snapshot = CreateToolhelp32Snapshot(4u, 0);
    v26 = Toolhelp32Snapshot;
    if ( Toolhelp32Snapshot != (HANDLE)-1LL )
    {
      if ( Thread32First(Toolhelp32Snapshot, (LPTHREADENTRY32)te) )
      {
        do
        {
          if ( te[3] == v19 )
          {
            v27 = OpenThread(2u, false, te[2]);
            v28 = v27;
            if ( v27 != nullptr )
            {
              SuspendThread(v27);
              CloseHandle(v28);
            }
            v19 = v3;
          }
        }
        while ( Thread32Next(v26, (LPTHREADENTRY32)te) );
      }
      CloseHandle(v26);
    }
    v29 = qword_1400243A0;
    v30 = 0;
    v31 = qword_140024398;
    v32 = 0;
    v51 = 0;
    v55 = qword_1400243A0;
    if ( qword_140024398 != qword_1400243A0 )
    {
      do
      {
        v33 = *(__int64 **)(v31 + 16);
        v34 = *(__int64 **)(v31 + 8);
        if ( v34 != v33 )
        {
          do
          {
            v35 = *v34;
            if ( (unsigned __int8)sub_140013B90(hProcess, (LPVOID)(*v34 + v54)) != 0 )
            {
              ++v30;
            }
            else
            {
              ++v51;
              sub_140010020("[!] %s @ 0x%llX: signature mismatch, skipped\n", *(const char **)v31, v35);
            }
            ++v34;
          }
          while ( v34 != v33 );
          v29 = v55;
        }
        v31 += 80;
      }
      while ( v31 != v29 );
      v32 = v51;
      v20 = hProcess;
    }
    memset(te, 0, sizeof(te));
    sub_14000FBB0(te, "RobloxPlayerBeta.dll", 0x14u);
    v36 = sub_140013DD0(te, v20);
    if ( *(_QWORD *)&te[6] > 0xFu )
    {
      v37 = *(void **)te;
      if ( (unsigned __int64)(*(_QWORD *)&te[6] + 1LL) >= 0x1000 )
      {
        if ( (unsigned __int64)(*(_QWORD *)te - *(_QWORD *)(*(_QWORD *)te - 8LL) - 8LL) > 0x1F )
          goto LABEL_114;
        v37 = *(void **)(*(_QWORD *)te - 8LL);
      }
      j_j_free(v37);
    }
    v38 = 0;
    if ( v36 != 0 )
    {
      v39 = *((_QWORD *)&xmmword_140024350 + 1);
      v40 = 0;
      v41 = xmmword_140024350;
      if ( (_QWORD)xmmword_140024350 != *((_QWORD *)&xmmword_140024350 + 1) )
      {
        do
        {
          if ( (unsigned __int8)sub_140013AD0(hProcess, (LPVOID)(v36 + *(_QWORD *)(v41 + 8))) != 0 )
          {
            ++v38;
          }
          else
          {
            ++v40;
            sub_140010020("[!] hyperion %s @ 0x%llX: write failed\n", *(const char **)v41, *(_QWORD *)(v41 + 8));
          }
          v41 += 40;
        }
        while ( v41 != v39 );
        v32 = v51;
      }
      sub_140010020("[*] hyperion base 0x%llX, %d patched, %d failed\n", v36, v38, v40);
      v20 = hProcess;
    }
    te[0] = 28;
    memset(&te[1], 0, 24);
    v42 = CreateToolhelp32Snapshot(4u, 0);
    v43 = v42;
    if ( v42 != (HANDLE)-1LL )
    {
      if ( Thread32First(v42, (LPTHREADENTRY32)te) )
      {
        do
        {
          if ( te[3] == v52 )
          {
            v44 = OpenThread(2u, false, te[2]);
            v45 = v44;
            if ( v44 != nullptr )
            {
              ResumeThread(v44);
              CloseHandle(v45);
            }
          }
        }
        while ( Thread32Next(v43, (LPTHREADENTRY32)te) );
      }
      CloseHandle(v43);
    }
    sub_140010020("[*] base 0x%llX, %d patched, %d skipped\n", v54, v30, v32);
    if ( (v38 | v30) == 0 )
      sub_140010020("[!] nothing was patched, the target's own checks are still live\n");
  }
  v16 = 0;
  memset(te, 0, sizeof(te));
  sub_14000FBB0(te, "Frost-Module.dll", 0x10u);
  v46 = sub_1400114C0((WCHAR *)te, v20);
  if ( *(_QWORD *)&te[6] > 0xFu )
  {
    v47 = *(void **)te;
    if ( (unsigned __int64)(*(_QWORD *)&te[6] + 1LL) >= 0x1000 )
    {
      if ( (unsigned __int64)(*(_QWORD *)te - *(_QWORD *)(*(_QWORD *)te - 8LL) - 8LL) > 0x1F )
        goto LABEL_114;
      v47 = *(void **)(*(_QWORD *)te - 8LL);
    }
    j_j_free(v47);
  }
  if ( v46 == 0 )
  {
    sub_140010020("[!] injection failed\n");
    v24 = "Failed to Inject!";
    goto LABEL_101;
  }
  if ( v59 != 0 && (unsigned __int8)sub_140015370(pObjectName) != 0 )
  {
    sub_140010020("[*] module file locked (run with --unlock to release)\n");
  }
  else
  {
    v48 = GetLastError();
    sub_140010020("[!] could not lock the module file (%lu)\n", v48);
  }
  sub_140010020("[*] done\n");
  CloseHandle(v20);
LABEL_108:
  if ( v60 > 7 )
  {
    v49 = *(WCHAR **)pObjectName;
    if ( 2 * v60 + 2 < 0x1000 )
    {
LABEL_112:
      j_j_free(v49);
      return v16;
    }
    if ( (unsigned __int64)(*(_QWORD *)pObjectName - *(_QWORD *)(*(_QWORD *)pObjectName - 8LL) - 8LL) <= 0x1F )
    {
      v49 = *(WCHAR **)(*(_QWORD *)pObjectName - 8LL);
      goto LABEL_112;
    }
LABEL_114:
    __fastfail(5u);
  }
  return v16;
}



/* ===== sub_1400114C0  0x1400114C0  size=1343 ===== */
char __fastcall sub_1400114C0(WCHAR *a1, void *a2)
{
  WCHAR *v3; // rdi
  char v5; // bl
  LPCVOID *v6; // rdx
  const void *v7; // rsi
  void *v8; // rcx
  __int64 v9; // rsi
  void *v10; // rcx
  void *v11; // r15
  DWORD LastError; // eax
  SIZE_T v13; // r9
  LPCVOID *v14; // r8
  DWORD v15; // eax
  void *v16; // r12
  DWORD v17; // eax
  unsigned int v18; // esi
  const void *v19; // r14
  void *v20; // rdx
  DWORD v21; // eax
  void *v22; // rcx
  void *v23; // rcx
  char Str2[16]; // [rsp+30h] [rbp-49h] BYREF
  __int64 v25; // [rsp+40h] [rbp-39h]
  unsigned __int64 v26; // [rsp+48h] [rbp-31h]
  DWORD flOldProtect; // [rsp+50h] [rbp-29h] BYREF
  LPCVOID v28[2]; // [rsp+58h] [rbp-21h] BYREF
  __int64 v29; // [rsp+68h] [rbp-11h]
  SIZE_T NumberOfBytesWritten; // [rsp+70h] [rbp-9h] BYREF
  LPCVOID lpBuffer[2]; // [rsp+78h] [rbp-1h] BYREF
  __int64 v32; // [rsp+88h] [rbp+Fh]
  unsigned __int64 v33; // [rsp+90h] [rbp+17h]

  v3 = a1;
  if ( a2 == nullptr )
    return 0;
  sub_140010F00((__int64)lpBuffer, a1);
  if ( v32 == 0 )
  {
    if ( *((_QWORD *)v3 + 3) > 0xFu )
      v3 = *(WCHAR **)v3;
    sub_140010020("[!] %s was not found next to the injector\n", (const char *)v3);
    v5 = 0;
    goto LABEL_60;
  }
  v6 = lpBuffer;
  if ( v33 > 7 )
    v6 = (LPCVOID *)lpBuffer[0];
  sub_140010020("[*] module %ls\n", (const wchar_t *)v6);
  *(_OWORD *)Str2 = 0;
  v25 = 0;
  v26 = 0;
  sub_14000FBB0(Str2, "kernel32.dll", 0xCu);
  v7 = (const void *)sub_140013DD0(Str2, a2);
  if ( v26 > 0xF )
  {
    v8 = *(void **)Str2;
    if ( v26 + 1 >= 0x1000 )
    {
      if ( (unsigned __int64)(*(_QWORD *)Str2 - *(_QWORD *)(*(_QWORD *)Str2 - 8LL) - 8LL) > 0x1F )
        goto LABEL_57;
      v8 = *(void **)(*(_QWORD *)Str2 - 8LL);
    }
    j_j_free(v8);
  }
  if ( v7 != nullptr )
  {
    *(_OWORD *)Str2 = 0;
    v25 = 0;
    v26 = 0;
    sub_14000FBB0(Str2, "LoadLibraryW", 0xCu);
    v9 = sub_140013EC0(v7, Str2, a2);
    if ( v26 > 0xF )
    {
      v10 = *(void **)Str2;
      if ( v26 + 1 >= 0x1000 )
      {
        if ( (unsigned __int64)(*(_QWORD *)Str2 - *(_QWORD *)(*(_QWORD *)Str2 - 8LL) - 8LL) > 0x1F )
          goto LABEL_57;
        v10 = *(void **)(*(_QWORD *)Str2 - 8LL);
      }
      j_j_free(v10);
    }
    if ( v9 == 0 )
    {
      sub_140010020("[!] LoadLibraryW not resolved in target\n");
      v5 = 0;
      goto LABEL_60;
    }
    v11 = VirtualAllocEx(a2, nullptr, 0x1000u, 0x3000u, 4u);
    if ( v11 == nullptr )
    {
      LastError = GetLastError();
      sub_140010020("[!] VirtualAllocEx path page failed (%lu)\n", LastError);
      v5 = 0;
      goto LABEL_60;
    }
    v13 = 2 * v32 + 2;
    if ( v13 > 0x1000 )
    {
      sub_140010020("[!] module path too long\n");
LABEL_33:
      VirtualFreeEx(a2, v11, 0, 0x8000u);
      v5 = 0;
      goto LABEL_60;
    }
    v14 = lpBuffer;
    if ( v33 > 7 )
      v14 = (LPCVOID *)lpBuffer[0];
    if ( !WriteProcessMemory(a2, v11, v14, v13, nullptr) )
    {
      v15 = GetLastError();
      sub_140010020("[!] writing module path failed (%lu)\n", v15);
      goto LABEL_33;
    }
    v16 = VirtualAllocEx(a2, nullptr, 0x1000u, 0x3000u, 4u);
    if ( v16 == nullptr )
    {
      v17 = GetLastError();
      sub_140010020("[!] VirtualAllocEx stub page failed (%lu)\n", v17);
      goto LABEL_33;
    }
    *(_OWORD *)v28 = 0;
    v29 = 0;
    sub_1400111C0((__int64)v28, (__int64)v11, v9);
    NumberOfBytesWritten = 0;
    if ( WriteProcessMemory(a2, v16, v28[0], (char *)v28[1] - (char *)v28[0], &NumberOfBytesWritten)
      && NumberOfBytesWritten == (char *)v28[1] - (char *)v28[0] )
    {
      flOldProtect = 0;
      VirtualProtectEx(a2, v16, 0x1000u, 0x20u, &flOldProtect);
      if ( (unsigned __int8)sub_140014D40(a2, v16) != 0 )
      {
        v18 = 0;
        while ( 1 )
        {
          v19 = (const void *)sub_140013DD0(v3, a2);
          if ( v19 != nullptr )
            break;
          if ( WaitForSingleObject(a2, 0) == 0 )
          {
            VirtualFreeEx(a2, v11, 0, 0x8000u);
            sub_140010020("[!] target exited during injection\n");
            v20 = v16;
            goto LABEL_53;
          }
          Sleep(0xAu);
          v18 += 10;
          if ( v18 >= 0x3A98 )
          {
            VirtualFreeEx(a2, v11, 0, 0x8000u);
            if ( *((_QWORD *)v3 + 3) > 0xFu )
              v3 = *(WCHAR **)v3;
            sub_140010020("[!] %s did not load within %lu ms\n", (const char *)v3, 15000);
            v20 = v16;
            goto LABEL_53;
          }
        }
        VirtualFreeEx(a2, v11, 0, 0x8000u);
        if ( *((_QWORD *)v3 + 3) > 0xFu )
          v3 = *(WCHAR **)v3;
        sub_140010020("[*] %s loaded at 0x%llX\n", (const char *)v3, v19);
        if ( (unsigned __int8)sub_140014580(a2, v19) == 0 )
        {
          sub_140010020("[!] pairing attestation failed - module is not trusted\n");
          v20 = v16;
          goto LABEL_53;
        }
        Sleep(0x1F4u);
        VirtualFreeEx(a2, v16, 0, 0x8000u);
        v5 = 1;
LABEL_54:
        if ( v28[0] == nullptr )
          goto LABEL_60;
        if ( v29 - (unsigned __int64)v28[0] < 0x1000 )
        {
          v22 = (void *)v28[0];
        }
        else
        {
          v22 = *((void **)v28[0] - 1);
          if ( (unsigned __int64)((char *)v28[0] - (char *)v22 - 8) > 0x1F )
LABEL_57:
            __fastfail(5u);
        }
        j_j_free(v22);
        *(__m128i *)v28 = 0;
        v29 = 0;
        goto LABEL_60;
      }
      sub_140010020("[!] no usable thread pool queue in target\n");
    }
    else
    {
      v21 = GetLastError();
      sub_140010020("[!] writing stub failed (%lu)\n", v21);
    }
    VirtualFreeEx(a2, v16, 0, 0x8000u);
    v20 = v11;
LABEL_53:
    VirtualFreeEx(a2, v20, 0, 0x8000u);
    v5 = 0;
    goto LABEL_54;
  }
  sub_140010020("[!] kernel32 not resolved in target\n");
  v5 = 0;
LABEL_60:
  if ( v33 > 7 )
  {
    v23 = (void *)lpBuffer[0];
    if ( 2 * v33 + 2 >= 0x1000 )
    {
      if ( (unsigned __int64)lpBuffer[0] - *((_QWORD *)lpBuffer[0] - 1) - 8 > 0x1F )
        __fastfail(5u);
      v23 = *((void **)lpBuffer[0] - 1);
    }
    j_j_free(v23);
  }
  return v5;
}



/* ===== sub_140014580  0x140014580  size=1077 ===== */
bool __fastcall sub_140014580(HANDLE hProcess, char *lpBaseAddress)
{
  char *v4; // rbx
  void *v5; // rcx
  __int64 v7; // r9
  void *v8; // r14
  DWORD LastError; // eax
  void *v10; // r15
  HANDLE v11; // rcx
  HANDLE RemoteThread; // rax
  void *v13; // rsi
  DWORD v14; // eax
  DWORD v15; // ebx
  bool v16; // si
  __int64 v17; // rbx
  unsigned __int64 i; // rcx
  unsigned __int64 j; // rdx
  __int64 v20; // rax
  __int64 *v21; // rcx
  __int64 *p_Buffer; // rax
  const char *v23; // rcx
  void *v24; // rcx
  char Str2[16]; // [rsp+40h] [rbp-49h] BYREF
  __int64 v26; // [rsp+50h] [rbp-39h]
  unsigned __int64 v27; // [rsp+58h] [rbp-31h]
  SIZE_T NumberOfBytesRead[2]; // [rsp+60h] [rbp-29h] BYREF
  DWORD ExitCode; // [rsp+70h] [rbp-19h] BYREF
  DWORD flOldProtect; // [rsp+74h] [rbp-15h] BYREF
  SIZE_T NumberOfBytesWritten; // [rsp+78h] [rbp-11h] BYREF
  LPCVOID lpBuffer[2]; // [rsp+80h] [rbp-9h] BYREF
  __int64 v33; // [rsp+90h] [rbp+7h]
  __int64 v34; // [rsp+98h] [rbp+Fh] BYREF
  int v35; // [rsp+A0h] [rbp+17h]
  __int16 v36; // [rsp+A4h] [rbp+1Bh]
  __int64 Buffer; // [rsp+A8h] [rbp+1Fh] BYREF
  int v38; // [rsp+B0h] [rbp+27h]
  __int16 v39; // [rsp+B4h] [rbp+2Bh]

  if ( hProcess == nullptr || lpBaseAddress == nullptr )
    return false;
  *(_OWORD *)Str2 = 0;
  v26 = 0;
  v27 = 0;
  sub_14000FBB0(Str2, "FROSTWL", 7u);
  v4 = sub_140013EC0(lpBaseAddress, Str2, hProcess);
  if ( v27 > 0xF )
  {
    v5 = *(void **)Str2;
    if ( v27 + 1 >= 0x1000 )
    {
      if ( (unsigned __int64)(*(_QWORD *)Str2 - *(_QWORD *)(*(_QWORD *)Str2 - 8LL) - 8LL) > 0x1F )
        goto LABEL_40;
      v5 = *(void **)(*(_QWORD *)Str2 - 8LL);
    }
    j_j_free(v5);
  }
  if ( v4 == nullptr )
  {
    sub_140010020("[!] pairing: FROSTWL export not found in module\n");
    return false;
  }
  v8 = VirtualAllocEx(hProcess, nullptr, 0x1000u, 0x3000u, 4u);
  if ( v8 == nullptr )
  {
    LastError = GetLastError();
    sub_140010020("[!] pairing: VirtualAllocEx(output) failed (%lu)\n", LastError);
    return false;
  }
  *(_OWORD *)lpBuffer = 0;
  v33 = 0;
  sub_1400143D0(lpBuffer, (unsigned __int64)v8, (unsigned __int64)v4, v7);
  v10 = VirtualAllocEx(hProcess, nullptr, 0x1000u, 0x3000u, 4u);
  v11 = hProcess;
  if ( v10 == nullptr )
    goto LABEL_34;
  NumberOfBytesWritten = 0;
  if ( !WriteProcessMemory(hProcess, v10, lpBuffer[0], (char *)lpBuffer[1] - (char *)lpBuffer[0], &NumberOfBytesWritten)
    || NumberOfBytesWritten != (char *)lpBuffer[1] - (char *)lpBuffer[0] )
  {
    VirtualFreeEx(hProcess, v10, 0, 0x8000u);
    v11 = hProcess;
LABEL_34:
    VirtualFreeEx(v11, v8, 0, 0x8000u);
    goto LABEL_35;
  }
  flOldProtect = 0;
  VirtualProtectEx(hProcess, v10, 0x1000u, 0x20u, &flOldProtect);
  RemoteThread = CreateRemoteThread(hProcess, nullptr, 0, (LPTHREAD_START_ROUTINE)v10, nullptr, 0, nullptr);
  v13 = RemoteThread;
  if ( RemoteThread == nullptr )
  {
    VirtualFreeEx(hProcess, v10, 0, 0x8000u);
    VirtualFreeEx(hProcess, v8, 0, 0x8000u);
    v14 = GetLastError();
    sub_140010020("[!] pairing: CreateRemoteThread failed (%lu)\n", v14);
LABEL_35:
    v16 = false;
    goto LABEL_36;
  }
  v15 = WaitForSingleObject(RemoteThread, 0x1388u);
  ExitCode = 0;
  GetExitCodeThread(v13, &ExitCode);
  CloseHandle(v13);
  v16 = false;
  if ( v15 == 0 && ExitCode == 14 )
  {
    Buffer = 0;
    v38 = 0;
    v39 = 0;
    NumberOfBytesRead[0] = 0;
    v17 = 14;
    if ( ReadProcessMemory(hProcess, v8, &Buffer, 0xEu, NumberOfBytesRead) && NumberOfBytesRead[0] == 14 )
    {
      v34 = 0;
      v35 = 0;
      v36 = 0;
      qmemcpy(NumberOfBytesRead, "frost-pair-tok", 14);
      for ( i = 0; i < 0xE; ++i )
      {
        *((_BYTE *)&v34 + i) = *((_BYTE *)NumberOfBytesRead + i);
        *((_BYTE *)NumberOfBytesRead + i) = 0;
      }
      LODWORD(NumberOfBytesRead[0]) = 0;
      for ( j = 0; j < 0xE; ++j )
        LODWORD(NumberOfBytesRead[0]) |= (unsigned __int8)(*((_BYTE *)&Buffer + j) ^ *((_BYTE *)&v34 + j));
      v16 = LODWORD(NumberOfBytesRead[0]) == 0;
      v20 = 14;
      v21 = &v34;
      do
      {
        *(_BYTE *)v21 = 0;
        v21 = (__int64 *)((char *)v21 + 1);
        --v20;
      }
      while ( v20 != 0 );
    }
    p_Buffer = &Buffer;
    do
    {
      *(_BYTE *)p_Buffer = 0;
      p_Buffer = (__int64 *)((char *)p_Buffer + 1);
      --v17;
    }
    while ( v17 != 0 );
  }
  VirtualFreeEx(hProcess, v10, 0, 0x8000u);
  VirtualFreeEx(hProcess, v8, 0, 0x8000u);
  v23 = "[!] pairing: FROSTWL mismatch (module is not the one this build pairs with)\n";
  if ( v16 )
    v23 = "[*] pairing: FROSTWL ok\n";
  sub_140010020(v23);
LABEL_36:
  if ( lpBuffer[0] != nullptr )
  {
    if ( v33 - (unsigned __int64)lpBuffer[0] >= 0x1000 )
    {
      v24 = *((void **)lpBuffer[0] - 1);
      if ( (unsigned __int64)((char *)lpBuffer[0] - (char *)v24 - 8) <= 0x1F )
      {
        j_j_free(v24);
        return v16;
      }
LABEL_40:
      __fastfail(5u);
    }
    j_j_free((void *)lpBuffer[0]);
  }
  return v16;
}



/* ===== sub_1400143D0  0x1400143D0  size=424 ===== */
_QWORD *__fastcall sub_1400143D0(_QWORD *a1, unsigned __int64 a2, unsigned __int64 a3, __int64 a4)
{
  __int64 v7; // r9
  _BYTE *v8; // rdx
  _BYTE *v9; // rdx
  __int64 v10; // r9
  _BYTE *v11; // rdx
  _BYTE *v12; // rdx
  __int64 v13; // r9
  _BYTE *v14; // rdx
  _QWORD *v16; // [rsp+28h] [rbp-8h] BYREF
  int v17; // [rsp+68h] [rbp+38h] BYREF
  char v18; // [rsp+6Ch] [rbp+3Ch]

  *(_OWORD *)a1 = 0;
  *a1 = 0;
  a1[1] = 0;
  a1[2] = 0;
  sub_140011A00((__int64)a1, 0x20u, a3, a4);
  v16 = a1;
  v17 = 686588744;
  sub_140011E30((__int64)a1, (_BYTE *)a1[1], &v17, 4u);
  LOBYTE(v17) = 72;
  v8 = (_BYTE *)a1[1];
  if ( v8 == (_BYTE *)a1[2] )
  {
    sub_140012680(a1, v8, &v17, v7);
  }
  else
  {
    *v8 = 72;
    ++a1[1];
  }
  LOBYTE(v17) = -71;
  v9 = (_BYTE *)a1[1];
  if ( v9 == (_BYTE *)a1[2] )
  {
    sub_140012680(a1, v9, &v17, v7);
  }
  else
  {
    *v9 = -71;
    ++a1[1];
  }
  sub_140011350((__int64 *)&v16, a2);
  v17 = 3770;
  v18 = 0;
  sub_140011E30((__int64)a1, (_BYTE *)a1[1], &v17, 5u);
  LOBYTE(v17) = 72;
  v11 = (_BYTE *)a1[1];
  if ( v11 == (_BYTE *)a1[2] )
  {
    sub_140012680(a1, v11, &v17, v10);
  }
  else
  {
    *v11 = 72;
    ++a1[1];
  }
  LOBYTE(v17) = -72;
  v12 = (_BYTE *)a1[1];
  if ( v12 == (_BYTE *)a1[2] )
  {
    sub_140012680(a1, v12, &v17, v10);
  }
  else
  {
    *v12 = -72;
    ++a1[1];
  }
  sub_140011350((__int64 *)&v16, a3);
  LOWORD(v17) = -12033;
  sub_140011E30((__int64)a1, (_BYTE *)a1[1], &v17, 2u);
  v17 = 683967304;
  sub_140011E30((__int64)a1, (_BYTE *)a1[1], &v17, 4u);
  LOBYTE(v17) = -61;
  v14 = (_BYTE *)a1[1];
  if ( v14 == (_BYTE *)a1[2] )
  {
    sub_140012680(a1, v14, &v17, v13);
  }
  else
  {
    *v14 = -61;
    ++a1[1];
  }
  return a1;
}



/* ===== sub_140014D40  0x140014D40  size=1056 ===== */
char __fastcall sub_140014D40(void *a1, __int64 a2)
{
  HANDLE v3; // r13
  SIZE_T RegionSize; // rcx
  char *BaseAddress; // r14
  char *v7; // r15
  _QWORD *v8; // rax
  SIZE_T v9; // rdi
  SIZE_T v10; // rcx
  char *v11; // rbx
  __int64 v12; // rdx
  char *v13; // rsi
  __int64 v14; // rax
  bool v15; // bl
  DWORD v16; // eax
  char v17; // bl
  void *v18; // rcx
  __int64 v19; // rax
  DWORD LastError; // eax
  HMODULE ModuleHandleA; // rax
  NTSTATUS (__stdcall *NtSetIoCompletion)(HANDLE, PVOID, PVOID, NTSTATUS, ULONG); // rax
  int v23; // edi
  struct _MEMORY_BASIC_INFORMATION Buffer; // [rsp+38h] [rbp-C8h] BYREF
  _QWORD v26[2]; // [rsp+70h] [rbp-90h] BYREF
  __m128i v27; // [rsp+80h] [rbp-80h]
  __m128i v28; // [rsp+90h] [rbp-70h]
  __int64 v29; // [rsp+A0h] [rbp-60h]
  __int64 v30; // [rsp+A8h] [rbp-58h]
  __int64 v31; // [rsp+B0h] [rbp-50h]
  SIZE_T NumberOfBytesRead; // [rsp+C0h] [rbp-40h] BYREF
  void *Block[2]; // [rsp+C8h] [rbp-38h] BYREF
  __int64 v34; // [rsp+D8h] [rbp-28h]
  _BYTE v35[4096]; // [rsp+E0h] [rbp-20h] BYREF

  if ( a1 == nullptr || a2 == 0 )
    return 0;
  v3 = sub_140014B10(a1);
  if ( v3 == nullptr )
  {
    sub_140010020("[!] no IoCompletion handle in target\n");
    return 0;
  }
  *(__m128i *)Block = 0;
  v34 = 0;
  if ( !sub_1400149C0(a1, Block) )
  {
    sub_140010020("[!] module list unavailable, refusing to guess at a cave\n");
LABEL_33:
    CloseHandle(v3);
LABEL_34:
    v17 = 0;
    goto LABEL_35;
  }
  memset(&Buffer, 0, sizeof(Buffer));
  if ( VirtualQueryEx(a1, nullptr, &Buffer, 0x30u) == 48 )
  {
    do
    {
      RegionSize = Buffer.RegionSize;
      BaseAddress = (char *)Buffer.BaseAddress;
      v7 = (char *)Buffer.BaseAddress + Buffer.RegionSize;
      if ( Buffer.State == 4096 && Buffer.Type == 0x20000 && Buffer.Protect == 4 && Buffer.RegionSize >= 0x48 )
      {
        v8 = Block[0];
        if ( Block[0] == Block[1] )
        {
LABEL_17:
          v9 = 0;
          do
          {
            v10 = RegionSize - v9;
            NumberOfBytesRead = 0;
            v11 = &BaseAddress[v9];
            if ( v10 > 0x1000 )
              v10 = 4096;
            if ( !ReadProcessMemory(a1, &BaseAddress[v9], v35, v10, &NumberOfBytesRead) || NumberOfBytesRead < 0x48 )
              break;
            v12 = 0;
            do
            {
              v13 = &v11[v12];
              if ( (((_BYTE)v12 + (_BYTE)v11) & 7) == 0 )
              {
                v14 = 0;
                while ( v35[v14 + v12] == 0 )
                {
                  if ( (unsigned __int64)++v14 >= 0x48 )
                  {
                    if ( v13 == nullptr )
                      goto LABEL_42;
                    v15 = false;
                    goto LABEL_29;
                  }
                }
              }
              v19 = v12++;
            }
            while ( v19 + 73 <= NumberOfBytesRead );
            v9 += 4096LL;
            RegionSize = Buffer.RegionSize;
          }
          while ( v9 < Buffer.RegionSize );
        }
        else
        {
          while ( Buffer.BaseAddress >= (PVOID)v8[1] || *v8 >= (unsigned __int64)v7 )
          {
            v8 += 2;
            if ( v8 == Block[1] )
              goto LABEL_17;
          }
        }
      }
    }
    while ( VirtualQueryEx(a1, v7, &Buffer, 0x30u) == 48 );
  }
LABEL_42:
  v13 = (char *)VirtualAllocEx(a1, nullptr, 0x48u, 0x3000u, 4u);
  v15 = v13 != nullptr;
  if ( v13 == nullptr )
  {
    LastError = GetLastError();
    sub_140010020("[!] no TP_DIRECT storage in target (%lu)\n", LastError);
    goto LABEL_33;
  }
LABEL_29:
  v26[0] = 0;
  v26[1] = 0;
  v27 = 0;
  v28 = 0;
  v29 = 0;
  v31 = 0;
  v30 = a2;
  if ( !WriteProcessMemory(a1, v13, v26, 0x48u, nullptr) )
  {
    v16 = GetLastError();
    sub_140010020("[!] writing TP_DIRECT failed (%lu)\n", v16);
    goto LABEL_31;
  }
  ModuleHandleA = GetModuleHandleA("ntdll.dll");
  if ( ModuleHandleA == nullptr
    || (NtSetIoCompletion = (NTSTATUS (__stdcall *)(HANDLE, PVOID, PVOID, NTSTATUS, ULONG))GetProcAddress(
                                                                                             ModuleHandleA,
                                                                                             "NtSetIoCompletion")) == nullptr )
  {
LABEL_31:
    if ( v15 )
      VirtualFreeEx(a1, v13, 0, 0x8000u);
    goto LABEL_33;
  }
  v23 = ((__int64 (__fastcall *)(HANDLE, char *, _QWORD, _QWORD, _QWORD))NtSetIoCompletion)(v3, v13, 0, 0, 0);
  CloseHandle(v3);
  if ( v23 < 0 )
  {
    sub_140010020("[!] NtSetIoCompletion failed (0x%08lX)\n", v23);
    if ( v15 )
      VirtualFreeEx(a1, v13, 0, 0x8000u);
    goto LABEL_34;
  }
  v17 = 1;
LABEL_35:
  if ( Block[0] == nullptr )
    return v17;
  if ( ((v34 - (unsigned __int64)Block[0]) & 0xFFFFFFFFFFFFFFF0uLL) < 0x1000 )
  {
    j_j_free(Block[0]);
    return v17;
  }
  v18 = *((void **)Block[0] - 1);
  if ( (unsigned __int64)((char *)Block[0] - (char *)v18 - 8) > 0x1F )
    __fastfail(5u);
  j_j_free(v18);
  return v17;
}



/* ===== sub_14000F440  0x14000F440  size=1425 ===== */
__int64 sub_14000F440()
{
  _QWORD *v0; // rbx
  int v1; // esi
  void *v2; // rcx
  DWORD CurrentProcessId; // r14d
  __int64 v4; // r12
  const void *v5; // r13
  unsigned __int64 v6; // r14
  unsigned __int64 v7; // rdi
  char v8; // si
  int *v9; // r15
  unsigned __int64 v10; // rdi
  size_t v11; // rdi
  __int64 v12; // rax
  void *v13; // rax
  int *v14; // rdi
  int v15; // ebx
  _QWORD *v16; // r14
  unsigned __int64 v17; // rbx
  char *v18; // rdi
  size_t v19; // rbx
  HANDLE Thread; // rax
  __int64 v21; // rax
  void *v22; // rcx
  HANDLE *v23; // rdi
  HANDLE *v24; // rbx
  __int64 v25; // rdi
  __int64 v26; // rsi
  HANDLE *v27; // rcx
  _BYTE *v28; // rcx
  __int64 v29; // rdi
  void *v30; // rax
  char v32[4]; // [rsp+30h] [rbp-D0h] BYREF
  int v33; // [rsp+34h] [rbp-CCh]
  DWORD v34; // [rsp+38h] [rbp-C8h]
  int *v35; // [rsp+40h] [rbp-C0h]
  char String2[24]; // [rsp+48h] [rbp-B8h] BYREF
  unsigned __int64 v37; // [rsp+60h] [rbp-A0h]
  unsigned __int64 v38; // [rsp+68h] [rbp-98h]
  _QWORD v39[2]; // [rsp+70h] [rbp-90h] BYREF
  struct _MEMORY_BASIC_INFORMATION Buffer; // [rsp+80h] [rbp-80h] BYREF
  void *Src[2]; // [rsp+B0h] [rbp-50h] BYREF
  _BYTE *v42; // [rsp+C0h] [rbp-40h]
  int v43; // [rsp+C8h] [rbp-38h] BYREF
  _QWORD v44[3]; // [rsp+D0h] [rbp-30h] BYREF
  __int128 v45; // [rsp+E8h] [rbp-18h] BYREF
  __int64 v46; // [rsp+F8h] [rbp-8h]

  v0 = nullptr;
  memset(String2, 0, sizeof(String2));
  v37 = 0;
  sub_14000FBB0(String2, "RobloxPlayerBeta.exe", 20);
  v1 = sub_140013D00(String2);
  v33 = v1;
  if ( v37 > 0xF )
  {
    v2 = *(void **)String2;
    if ( v37 + 1 >= 0x1000 )
    {
      if ( (unsigned __int64)(*(_QWORD *)String2 - *(_QWORD *)(*(_QWORD *)String2 - 8LL) - 8LL) > 0x1F )
        goto LABEL_76;
      v2 = *(void **)(*(_QWORD *)String2 - 8LL);
    }
    j_j_free(v2);
  }
  CurrentProcessId = GetCurrentProcessId();
  v34 = CurrentProcessId;
  v45 = 0;
  v46 = 0;
  sub_14000EE80((__int64)&v45);
  memset(String2, 0, sizeof(String2));
  memset(&Buffer, 0, sizeof(Buffer));
  if ( VirtualQuery(sub_14000EC60, &Buffer, 0x30u) != 0 )
  {
    v6 = 1024;
    if ( (char *)Buffer.BaseAddress + Buffer.RegionSize - (_QWORD)sub_14000EC60 < (PVOID)0x400 )
      v6 = (unsigned __int64)Buffer.BaseAddress + Buffer.RegionSize - (_QWORD)sub_14000EC60;
    memset(v44, 0, sizeof(v44));
    sub_140011A00(v44, v6);
    v7 = 0;
    if ( v6 != 0 )
    {
      do
      {
        v8 = *((_BYTE *)sub_14000EC60 + v7);
        v32[0] = v8;
        if ( v44[1] == v44[2] )
          sub_140012680(v44, v44[1], v32);
        else
          *(_BYTE *)v44[1]++ = v8;
        if ( v7 + 2 < v6
          && v8 == -52
          && *((_BYTE *)sub_14000EC60 + v7 + 1) == 0xCC
          && *((_BYTE *)sub_14000EC60 + v7 + 2) == 0xCC )
        {
          break;
        }
        ++v7;
      }
      while ( v7 < v6 );
      v1 = v33;
      v0 = nullptr;
    }
    v4 = v44[2];
    v38 = v44[1];
    v5 = (const void *)v44[0];
    qmemcpy(String2, v44, sizeof(String2));
    CurrentProcessId = v34;
  }
  else
  {
    memset(String2, 0, sizeof(String2));
    v4 = 0;
    v38 = _mm_srli_si128((__m128i)0LL, 8).m128i_u64[0];
    v5 = nullptr;
  }
  v43 = 0;
  *(__m128i *)Src = 0;
  v42 = nullptr;
  v35 = *((int **)&v45 + 1);
  v9 = (int *)v45;
  v10 = (__int64)(*((_QWORD *)&v45 + 1) - v45) >> 2;
  if ( v10 != 0 )
  {
    if ( v10 > 0x1FFFFFFFFFFFFFFFLL )
      sub_14000FAC0();
    v11 = 8 * v10;
    if ( v11 != 0 )
    {
      if ( v11 < 0x1000 )
      {
        v0 = (_QWORD *)sub_140015B70(v11);
      }
      else
      {
        if ( v11 + 39 < v11 )
          sub_14000EAB0();
        v12 = sub_140015B70(v11 + 39);
        if ( v12 == 0 )
          goto LABEL_56;
        v0 = (_QWORD *)((v12 + 39) & 0xFFFFFFFFFFFFFFE0uLL);
        *(v0 - 1) = v12;
      }
    }
    memcpy(v0, Src[0], (char *)Src[1] - (char *)Src[0]);
    if ( Src[0] == nullptr )
    {
LABEL_35:
      Src[0] = v0;
      Src[1] = v0;
      v42 = &v0[v11 / 8];
      v14 = *((int **)&v45 + 1);
      v35 = *((int **)&v45 + 1);
      v9 = (int *)v45;
      goto LABEL_37;
    }
    if ( (unsigned __int64)(8 * ((v42 - (char *)Src[0]) >> 3)) < 0x1000 )
    {
      v13 = Src[0];
LABEL_34:
      j_j_free(v13);
      goto LABEL_35;
    }
    v13 = *((void **)Src[0] - 1);
    if ( (unsigned __int64)((char *)Src[0] - (char *)v13 - 8) <= 0x1F )
      goto LABEL_34;
LABEL_56:
    __fastfail(5u);
  }
  v0 = Src[0];
  v14 = v35;
LABEL_37:
  if ( v9 != v14 )
  {
    while ( 1 )
    {
      v15 = *v9;
      if ( *v9 != v1 && v15 != CurrentProcessId )
      {
        v16 = (_QWORD *)sub_140015B70(0x28u);
        v39[1] = v16;
        *(_DWORD *)v16 = v15;
        *((_DWORD *)v16 + 1) = v1;
        v16[1] = 0;
        v16[2] = 0;
        v16[3] = 0;
        v17 = v38;
        if ( (const void *)v38 != v5 )
        {
          sub_14000EBD0(v16 + 1, v38 - (_QWORD)v5);
          v18 = (char *)v16[1];
          v19 = v17 - (_QWORD)v5;
          memcpy(v18, v5, v19);
          v16[2] = &v18[v19];
          v14 = v35;
        }
        v16[4] = &v43;
        Thread = CreateThread(nullptr, 0, (LPTHREAD_START_ROUTINE)StartAddress, v16, 0, nullptr);
        v39[0] = Thread;
        if ( Thread != nullptr )
        {
          if ( Src[1] == v42 )
          {
            sub_14000FCB0(Src, Src[1], v39);
          }
          else
          {
            *(_QWORD *)Src[1] = Thread;
            Src[1] = (char *)Src[1] + 8;
          }
        }
        else
        {
          v21 = v16[1];
          if ( v21 != 0 )
          {
            if ( (unsigned __int64)(v16[3] - v21) < 0x1000 )
            {
              v22 = (void *)v16[1];
            }
            else
            {
              v22 = *(void **)(v21 - 8);
              if ( (unsigned __int64)(v21 - (_QWORD)v22 - 8) > 0x1F )
                goto LABEL_56;
            }
            j_j_free(v22);
            v16[1] = 0;
            v16[2] = 0;
            v16[3] = 0;
          }
          j_j_free(v16);
        }
        v1 = v33;
      }
      if ( ++v9 == v14 )
        break;
      CurrentProcessId = v34;
    }
    v0 = Src[0];
  }
  WaitForMultipleObjects(((char *)Src[1] - (char *)v0) >> 3, (const HANDLE *)v0, true, 0xFFFFFFFF);
  v23 = (HANDLE *)Src[1];
  v24 = (HANDLE *)Src[0];
  if ( Src[0] != Src[1] )
  {
    do
      CloseHandle(*v24++);
    while ( v24 != v23 );
    v24 = (HANDLE *)Src[0];
  }
  v25 = *((_QWORD *)&v45 + 1);
  v26 = v45;
  if ( v24 != nullptr )
  {
    if ( (unsigned __int64)(8 * ((v42 - (_BYTE *)v24) >> 3)) < 0x1000 )
    {
      v27 = v24;
    }
    else
    {
      v27 = (HANDLE *)*(v24 - 1);
      if ( (unsigned __int64)((char *)v24 - (char *)v27 - 8) > 0x1F )
        __fastfail(5u);
    }
    j_j_free(v27);
    *(__m128i *)Src = 0;
    v42 = nullptr;
  }
  if ( v5 != nullptr )
  {
    if ( (unsigned __int64)(v4 - (_QWORD)v5) < 0x1000 )
    {
      v28 = v5;
    }
    else
    {
      v28 = *((_BYTE **)v5 - 1);
      if ( (unsigned __int64)((_BYTE *)v5 - v28 - 8) > 0x1F )
        __fastfail(5u);
    }
    j_j_free(v28);
  }
  v29 = v25 - v26;
  if ( (_QWORD)v45 != 0 )
  {
    if ( (unsigned __int64)(4 * ((v46 - (__int64)v45) >> 2)) < 0x1000 )
    {
      v30 = (void *)v45;
    }
    else
    {
      v30 = *(void **)(v45 - 8);
      if ( (unsigned __int64)(v45 - (_QWORD)v30 - 8) > 0x1F )
LABEL_76:
        __fastfail(5u);
    }
    j_j_free(v30);
  }
  return (unsigned int)(v29 >> 2);
}



/* ===== sub_140013B90  0x140013B90  size=368 ===== */
__int64 __fastcall sub_140013B90(HANDLE hProcess, LPVOID lpAddress, __int64 a3, __int64 a4)
{
  __int64 v4; // rdi
  size_t v9; // rdi
  __int64 v10; // rbx
  BOOL v11; // eax
  __int64 v12; // rbx
  size_t v13; // rdi
  const void *v14; // rcx
  unsigned __int8 v15; // di
  bool v16; // al
  void *v17; // rcx
  __m128i lpBuffer; // [rsp+30h] [rbp-68h] BYREF
  __int64 v20; // [rsp+40h] [rbp-58h]
  SIZE_T NumberOfBytesRead; // [rsp+48h] [rbp-50h] BYREF

  v4 = *(_QWORD *)(a3 + 8);
  v20 = 0;
  lpBuffer = 0;
  v9 = v4 - *(_QWORD *)a3;
  if ( v9 != 0 )
  {
    sub_14000EBD0((unsigned __int64 *)&lpBuffer, v9);
    v10 = lpBuffer.m128i_i64[0] + v9;
    memset((void *)lpBuffer.m128i_i64[0], 0, v9);
    lpBuffer.m128i_i64[1] = v10;
  }
  else
  {
    v10 = lpBuffer.m128i_i64[1];
  }
  NumberOfBytesRead = 0;
  v11 = ReadProcessMemory(
          hProcess,
          lpAddress,
          (LPVOID)lpBuffer.m128i_i64[0],
          v10 - lpBuffer.m128i_i64[0],
          &NumberOfBytesRead);
  v12 = lpBuffer.m128i_i64[0];
  if ( !v11 )
    goto LABEL_13;
  v13 = lpBuffer.m128i_i64[1] - lpBuffer.m128i_i64[0];
  if ( NumberOfBytesRead != lpBuffer.m128i_i64[1] - lpBuffer.m128i_i64[0] )
    goto LABEL_13;
  v14 = (const void *)lpBuffer.m128i_i64[0];
  if ( v13 == *(_QWORD *)(a4 + 8) - *(_QWORD *)a4 )
  {
    if ( memcmp((const void *)lpBuffer.m128i_i64[0], *(const void **)a4, lpBuffer.m128i_i64[1] - lpBuffer.m128i_i64[0]) == 0 )
    {
      v15 = 1;
      goto LABEL_14;
    }
    v14 = (const void *)v12;
  }
  if ( v13 == *(_QWORD *)(a3 + 8) - *(_QWORD *)a3 && memcmp(v14, *(const void **)a3, v13) == 0 )
  {
    v16 = sub_140013AD0(hProcess, lpAddress, (const void **)a4);
    v12 = lpBuffer.m128i_i64[0];
    v15 = v16;
  }
  else
  {
LABEL_13:
    v15 = 0;
  }
LABEL_14:
  if ( v12 != 0 )
  {
    if ( (unsigned __int64)(v20 - v12) < 0x1000 )
    {
      v17 = (void *)v12;
    }
    else
    {
      v17 = *(void **)(v12 - 8);
      if ( (unsigned __int64)(v12 - (_QWORD)v17 - 8) > 0x1F )
        __fastfail(5u);
    }
    j_j_free(v17);
  }
  return v15;
}



/* ===== sub_140013AD0  0x140013AD0  size=184 ===== */
BOOL __fastcall sub_140013AD0(HANDLE hProcess, LPVOID lpAddress, const void **a3)
{
  BOOL result; // eax
  const void *v7; // r8
  SIZE_T v8; // r9
  BOOL v9; // eax
  SIZE_T v10; // r8
  bool v11; // bl
  DWORD flOldProtect; // [rsp+30h] [rbp-38h] BYREF
  SIZE_T NumberOfBytesWritten; // [rsp+38h] [rbp-30h] BYREF

  result = VirtualProtectEx(hProcess, lpAddress, (_BYTE *)a3[1] - (_BYTE *)*a3, 0x40u, &flOldProtect);
  if ( result )
  {
    v7 = *a3;
    v8 = (_BYTE *)a3[1] - (_BYTE *)*a3;
    NumberOfBytesWritten = 0;
    v9 = WriteProcessMemory(hProcess, lpAddress, v7, v8, &NumberOfBytesWritten);
    v10 = (_BYTE *)a3[1] - (_BYTE *)*a3;
    v11 = v9 && NumberOfBytesWritten == v10;
    VirtualProtectEx(hProcess, lpAddress, v10, flOldProtect, &flOldProtect);
    return v11;
  }
  return result;
}



/* ===== sub_140013EC0  0x140013EC0  size=1181 ===== */
char *__fastcall sub_140013EC0(char *lpBaseAddress, char *Str2, HANDLE hProcess)
{
  __int64 v6; // rdx
  __int64 v7; // r8
  __int64 v8; // r9
  unsigned int v9; // eax
  size_t v10; // rdi
  _QWORD *v11; // rax
  size_t v12; // rcx
  __int64 v13; // rax
  __int64 v14; // rcx
  char *v15; // rbx
  size_t v16; // rdi
  _QWORD *v17; // rax
  size_t v18; // rcx
  __int64 v19; // rax
  __int64 v20; // rcx
  char *v21; // rbx
  size_t v22; // rdi
  _QWORD *v23; // rbx
  size_t v24; // rcx
  __int64 v25; // rax
  char *v26; // r13
  __int64 v27; // rsi
  unsigned __int64 v28; // rdi
  char *v29; // rcx
  const char *v30; // rdx
  char *v31; // rdi
  unsigned __int64 v32; // rcx
  _BYTE *v33; // rcx
  void *v34; // rcx
  void *v35; // rax
  unsigned __int64 v37; // [rsp+30h] [rbp-D0h]
  char v38[20]; // [rsp+38h] [rbp-C8h] BYREF
  unsigned int v39; // [rsp+4Ch] [rbp-B4h]
  unsigned int v40; // [rsp+50h] [rbp-B0h]
  int v41; // [rsp+54h] [rbp-ACh]
  int v42; // [rsp+58h] [rbp-A8h]
  int v43; // [rsp+5Ch] [rbp-A4h]
  char Buffer[60]; // [rsp+60h] [rbp-A0h] BYREF
  int v45; // [rsp+9Ch] [rbp-64h]
  LPVOID lpBuffer[2]; // [rsp+A0h] [rbp-60h]
  char *v47; // [rsp+B0h] [rbp-50h]
  LPVOID Block[2]; // [rsp+B8h] [rbp-48h]
  char *v49; // [rsp+C8h] [rbp-38h]
  char v50[136]; // [rsp+D0h] [rbp-30h] BYREF
  int v51; // [rsp+158h] [rbp+58h]
  int v52; // [rsp+15Ch] [rbp+5Ch]
  char Str1[256]; // [rsp+1E0h] [rbp+E0h] BYREF

  if ( !ReadProcessMemory(hProcess, lpBaseAddress, Buffer, 0x40u, nullptr)
    || !ReadProcessMemory(hProcess, &lpBaseAddress[v45], v50, 0x108u, nullptr)
    || v51 == 0
    || v52 == 0
    || !ReadProcessMemory(hProcess, &lpBaseAddress[v51], v38, 0x28u, nullptr) )
  {
    return nullptr;
  }
  v9 = v40;
  *(__m128i *)lpBuffer = 0;
  v47 = nullptr;
  if ( v40 != 0 )
  {
    v10 = 4LL * v40;
    if ( v10 != 0 )
    {
      if ( v10 < 0x1000 )
      {
        v11 = (_QWORD *)sub_140015B70(4LL * v40);
      }
      else
      {
        v12 = v10 + 39;
        if ( v10 + 39 < v10 )
          sub_14000EAB0(v12, v6, v7, v8);
        v13 = sub_140015B70(v12);
        v14 = v13;
        if ( v13 == 0 )
          goto LABEL_65;
        v11 = (_QWORD *)((v13 + 39) & 0xFFFFFFFFFFFFFFE0uLL);
        *(v11 - 1) = v14;
      }
    }
    else
    {
      v11 = nullptr;
    }
    lpBuffer[0] = v11;
    v15 = (char *)v11 + v10;
    v47 = (char *)v11 + v10;
    memset(v11, 0, v10);
    lpBuffer[1] = v15;
    v9 = v40;
  }
  *(__m128i *)Block = 0;
  v49 = nullptr;
  if ( v9 != 0 )
  {
    v16 = 2LL * v9;
    if ( v16 != 0 )
    {
      if ( v16 < 0x1000 )
      {
        v17 = (_QWORD *)sub_140015B70(v16);
      }
      else
      {
        v18 = v16 + 39;
        if ( v16 + 39 < v16 )
          sub_14000EAB0(v18, v6, v7, v8);
        v19 = sub_140015B70(v18);
        v20 = v19;
        if ( v19 == 0 )
LABEL_58:
          __fastfail(5u);
        v17 = (_QWORD *)((v19 + 39) & 0xFFFFFFFFFFFFFFE0uLL);
        *(v17 - 1) = v20;
      }
    }
    else
    {
      v17 = nullptr;
    }
    Block[0] = v17;
    v21 = (char *)v17 + v16;
    v49 = (char *)v17 + v16;
    memset(v17, 0, v16);
    Block[1] = v21;
  }
  if ( v39 != 0 )
  {
    v22 = 4LL * v39;
    if ( v22 != 0 )
    {
      if ( v22 < 0x1000 )
      {
        v23 = (_QWORD *)sub_140015B70(v22);
      }
      else
      {
        v24 = v22 + 39;
        if ( v22 + 39 < v22 )
          sub_14000EAB0(v24, v6, v7, v8);
        v25 = sub_140015B70(v24);
        if ( v25 == 0 )
LABEL_52:
          __fastfail(5u);
        v23 = (_QWORD *)((v25 + 39) & 0xFFFFFFFFFFFFFFE0uLL);
        *(v23 - 1) = v25;
      }
    }
    else
    {
      v23 = nullptr;
    }
    v26 = (char *)v23 + v22;
    memset(v23, 0, v22);
  }
  else
  {
    v26 = nullptr;
    v23 = nullptr;
  }
  if ( !ReadProcessMemory(
          hProcess,
          &lpBaseAddress[v42],
          lpBuffer[0],
          ((char *)lpBuffer[1] - (char *)lpBuffer[0]) & 0xFFFFFFFFFFFFFFFCuLL,
          nullptr) )
    goto LABEL_47;
  if ( !ReadProcessMemory(
          hProcess,
          &lpBaseAddress[v43],
          Block[0],
          2 * (((char *)Block[1] - (char *)Block[0]) >> 1),
          nullptr) )
    goto LABEL_47;
  v27 = v26 - (char *)v23;
  v37 = (v26 - (char *)v23) >> 2;
  if ( !ReadProcessMemory(hProcess, &lpBaseAddress[v41], v23, 4 * v37, nullptr) )
    goto LABEL_47;
  v28 = 0;
  v29 = (char *)lpBuffer[0];
  if ( ((char *)lpBuffer[1] - (char *)lpBuffer[0]) >> 2 != 0 )
  {
    while ( 1 )
    {
      if ( ReadProcessMemory(hProcess, &lpBaseAddress[*(unsigned int *)&v29[4 * v28]], Str1, 0x100u, nullptr) )
      {
        v30 = *((_QWORD *)Str2 + 3) <= 0xFu ? Str2 : *(const char **)Str2;
        if ( strcmp(Str1, v30) == 0 )
          break;
      }
      ++v28;
      v29 = (char *)lpBuffer[0];
      if ( v28 >= ((char *)lpBuffer[1] - (char *)lpBuffer[0]) >> 2 )
        goto LABEL_44;
    }
    v32 = *((unsigned __int16 *)Block[0] + v28);
    if ( v32 < v37 )
    {
      v31 = &lpBaseAddress[*((unsigned int *)v23 + v32)];
LABEL_48:
      v29 = (char *)lpBuffer[0];
      goto LABEL_49;
    }
LABEL_47:
    v31 = nullptr;
    v27 = v26 - (char *)v23;
    goto LABEL_48;
  }
LABEL_44:
  v31 = nullptr;
LABEL_49:
  if ( v23 != nullptr )
  {
    if ( (unsigned __int64)(4 * (v27 >> 2)) < 0x1000 )
    {
      v33 = v23;
    }
    else
    {
      v33 = (_BYTE *)*(v23 - 1);
      if ( (unsigned __int64)((char *)v23 - v33 - 8) > 0x1F )
        goto LABEL_52;
    }
    j_j_free(v33);
    v29 = (char *)lpBuffer[0];
  }
  if ( Block[0] != nullptr )
  {
    if ( (unsigned __int64)(2 * ((v49 - (char *)Block[0]) >> 1)) < 0x1000 )
    {
      v34 = Block[0];
    }
    else
    {
      v34 = *((void **)Block[0] - 1);
      if ( (unsigned __int64)((char *)Block[0] - (char *)v34 - 8) > 0x1F )
        goto LABEL_58;
    }
    j_j_free(v34);
    *(__m128i *)Block = 0;
    v49 = nullptr;
    v29 = (char *)lpBuffer[0];
  }
  if ( v29 != nullptr )
  {
    if ( (unsigned __int64)(4 * ((v47 - v29) >> 2)) >= 0x1000 )
    {
      v35 = *((void **)v29 - 1);
      if ( (unsigned __int64)(v29 - (_BYTE *)v35 - 8) <= 0x1F )
      {
        j_j_free(v35);
        return v31;
      }
LABEL_65:
      __fastfail(5u);
    }
    j_j_free(v29);
  }
  return v31;
}



/* ===== sub_140013D00  0x140013D00  size=206 ===== */
__int64 __fastcall sub_140013D00(char *String2)
{
  HANDLE Toolhelp32Snapshot; // rdi
  const char *v3; // rdx
  DWORD th32ProcessID; // ebx
  PROCESSENTRY32 pe; // [rsp+20h] [rbp-148h] BYREF

  Toolhelp32Snapshot = CreateToolhelp32Snapshot(2u, 0);
  if ( Toolhelp32Snapshot == (HANDLE)-1LL )
    return 0;
  memset(&pe.cntUsage, 0, 0x12Cu);
  pe.dwSize = 304;
  if ( !Process32First(Toolhelp32Snapshot, &pe) )
  {
LABEL_8:
    CloseHandle(Toolhelp32Snapshot);
    return 0;
  }
  while ( 1 )
  {
    v3 = *((_QWORD *)String2 + 3) <= 0xFu ? String2 : *(const char **)String2;
    if ( stricmp(pe.szExeFile, v3) == 0 )
      break;
    if ( !Process32Next(Toolhelp32Snapshot, &pe) )
      goto LABEL_8;
  }
  th32ProcessID = pe.th32ProcessID;
  CloseHandle(Toolhelp32Snapshot);
  return th32ProcessID;
}



/* ===== sub_140013DD0  0x140013DD0  size=240 ===== */
HMODULE __fastcall sub_140013DD0(_QWORD *a1, void *a2)
{
  __int64 v4; // rbx
  const char *v5; // rdx
  DWORD cbNeeded[4]; // [rsp+30h] [rbp-2148h] BYREF
  HMODULE hModule[1024]; // [rsp+40h] [rbp-2138h] BYREF
  CHAR BaseName[272]; // [rsp+2040h] [rbp-138h] BYREF

  if ( a2 == nullptr )
    return nullptr;
  if ( !K32EnumProcessModulesEx(a2, hModule, 0x2000u, cbNeeded, 3u) )
    return nullptr;
  v4 = 0;
  if ( cbNeeded[0] >> 3 == 0 )
    return nullptr;
  while ( 1 )
  {
    if ( K32GetModuleBaseNameA(a2, hModule[v4], BaseName, 0x104u) != 0 )
    {
      v5 = a1[3] <= 0xFu ? (const char *)a1 : (const char *)*a1;
      if ( stricmp(BaseName, v5) == 0 )
        break;
    }
    v4 = (unsigned int)(v4 + 1);
    if ( (unsigned int)v4 >= cbNeeded[0] >> 3 )
      return nullptr;
  }
  return hModule[v4];
}

