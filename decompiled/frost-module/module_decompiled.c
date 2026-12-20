/*
 * Frost-Module.dll (unpacked memory dump) - selected functions from IDA Pro 9.5 Hex-Rays output.
 * Input: re/ida/Frost_Module_unpacked.dll.i64, image base 0x7FFB7AAF0000, 6,989 functions.
 * SHA-256 of the packed DLL: ab8bb2779a788b16d51b047e612681714700bbf272db8aefab046f43f43554d5
 *
 * Functions:
 *   sub_7FFB7AE69F80  Luau compiler hook: compiles "local function call(f, ...) return f(...) end return call",
 *                     stores it as "=_fmm_q" and reads/writes _fmm_q.caps
 *   sub_7FFB7B00E4D0  Luau call site: reads "_fmm_q:1: " marker and forwards to _fmm_q.caps
 *   sub_7FFB7AF7AB00  resolves GetExtendedTcpTable from iphlpapi.dll and enumerates TCP table (AF parameter)
 *
 * Names printed here (sub_...) are IDA auto-names, not original symbols.
 * Not all functions are included. See README.md section 7 and the other files in this folder.
 */


----- FUNCTION sub_7FFB7AE69F80 0x7FFB7AE69F80 -----
__int64 __fastcall sub_7FFB7AE69F80(__int64 a1)
{
  __int64 v2; // rdi
  __int64 v3; // rdx
  __int64 v4; // rcx
  __int64 v5; // rsi
  unsigned __int64 v6; // r8
  unsigned __int64 v7; // rcx
  __int64 v8; // r14
  __int64 v9; // rax
  __int64 v10; // rax
  __int64 v12; // rsi
  char v13; // r15
  __int64 v14; // rax
  __int64 v15; // r8
  __int64 v16; // rdx
  __int64 v17; // rdx
  __int64 v18; // rcx
  char v19; // al
  char v20; // al
  __int64 v21; // rcx
  __int64 *v22; // rdi
  __int64 v23; // rax
  __int64 v24; // rcx
  __int64 *v25; // r8
  int v26; // eax
  __int64 v27; // rcx
  __int64 v28; // rcx
  __int64 v29; // rdi
  __int64 v30; // rcx
  __int64 v31; // rdi
  char v32; // al
  __int64 v33; // rcx
  __int64 *v34; // r15
  __int64 v35; // rdi
  __int64 v36; // rax
  __int64 v37; // rdx
  __int64 v38; // r8
  char v39; // al
  __int64 v40; // rdx
  __int64 v41; // rcx
  __int64 v42; // rcx
  char v43; // al
  __int64 v44; // rcx
  _OWORD *v45; // rdx
  _OWORD *v46; // rcx
  __int64 v47; // rax
  __int64 v48; // rdi
  __int128 *v49; // rsi
  __int64 v50; // rdx
  __int64 v51; // r8
  unsigned __int64 v52; // rdi
  char v53; // al
  unsigned __int64 v54; // rdx
  unsigned __int64 v55; // rcx
  _DWORD *v56; // rax
  int v57; // r8d
  _OWORD *v58; // rax
  unsigned int v59; // esi
  __int64 v60; // rax
  __int64 v61; // rdx
  _QWORD *v62; // rax
  __int64 v63; // r8
  __int64 v64; // rdx
  __int64 v65; // r8
  __int64 v66; // rcx
  _QWORD *v67; // rax
  const char *v68; // rax
  _QWORD *v69; // rax
  const char *v70; // rax
  __int64 v71; // [rsp+30h] [rbp-59h] BYREF
  unsigned __int64 v72; // [rsp+38h] [rbp-51h]
  __int64 v73[4]; // [rsp+40h] [rbp-49h] BYREF
  __int64 v74[2]; // [rsp+60h] [rbp-29h] BYREF
  __int64 v75; // [rsp+70h] [rbp-19h]
  unsigned __int64 v76; // [rsp+78h] [rbp-11h]
  __int128 v77; // [rsp+80h] [rbp-9h] BYREF
  __int64 v78; // [rsp+90h] [rbp+7h]
  __int64 v79; // [rsp+98h] [rbp+Fh]
  __int128 *v80; // [rsp+F0h] [rbp+67h] BYREF

  v2 = *(_QWORD *)(a1 + 64);
  v3 = **(_QWORD **)(v2 + 8);
  v4 = *(_QWORD *)(qword_7FFB7B3D0638
                 + 16
                 * (qword_7FFB7B3D0650
                  & (0x100000001B3LL
                   * (HIBYTE(v3)
                    ^ (0x100000001B3LL
                     * (BYTE6(v3)
                      ^ (0x100000001B3LL
                       * (BYTE5(v3)
                        ^ (0x100000001B3LL
                         * (BYTE4(v3)
                          ^ (0x100000001B3LL
                           * (BYTE3(v3)
                            ^ (0x100000001B3LL
                             * (BYTE2(v3)
                              ^ (0x100000001B3LL
                               * (BYTE1(v3) ^ (0x100000001B3LL * ((unsigned __int8)v3 ^ 0xCBF29CE484222325uLL)))))))))))))))))
                 + 8);
  if ( v4 != qword_7FFB7B3D0628 )
  {
    if ( v3 == *(_QWORD *)(v4 + 16) )
      goto LABEL_7;
    while ( v4 != *(_QWORD *)(qword_7FFB7B3D0638
                            + 16
                            * (qword_7FFB7B3D0650
                             & (0x100000001B3LL
                              * ((unsigned __int8)HIBYTE(**(_QWORD **)(v2 + 8))
                               ^ (0x100000001B3LL
                                * ((unsigned __int8)BYTE6(**(_QWORD **)(v2 + 8))
                                 ^ (0x100000001B3LL
                                  * ((unsigned __int8)((unsigned __int16)WORD2(**(_QWORD **)(v2 + 8)) >> 8)
                                   ^ (0x100000001B3LL
                                    * ((unsigned __int8)BYTE4(**(_QWORD **)(v2 + 8))
                                     ^ (0x100000001B3LL
                                      * (BYTE3(**(_QWORD **)(v2 + 8))
                                       ^ (0x100000001B3LL
                                        * ((unsigned __int8)BYTE2(**(_QWORD **)(v2 + 8))
                                         ^ (0x100000001B3LL
                                          * ((unsigned __int8)BYTE1(**(_QWORD **)(v2 + 8))
                                           ^ (0x100000001B3LL * ((unsigned __int8)v3 ^ 0xCBF29CE484222325uLL)))))))))))))))))) )
    {
      v4 = *(_QWORD *)(v4 + 8);
      if ( v3 == *(_QWORD *)(v4 + 16) )
        goto LABEL_7;
    }
  }
  v4 = 0;
LABEL_7:
  v5 = qword_7FFB7B3D0628;
  if ( v4 != 0 )
    v5 = v4;
  if ( v5 == qword_7FFB7B3D0628 || *(_DWORD *)(v5 + 28) == -1 )
  {
    sub_7FFB7AFFDD50(a1, v3, "C");
    v67 = (_QWORD *)sub_7FFB7AB97900(v66, (__int64)v73);
    v68 = (const char *)sub_7FFB7AB8CA60(v67);
    sub_7FFB7AE63CD0(a1, v68);
  }
  if ( *(_BYTE *)(v5 + 32) != 0 )
  {
    v6 = *(_QWORD *)(a1 + 24);
    v7 = *(_QWORD *)(a1 + 48);
    v8 = (__int64)(v6 - v7) >> 4;
    if ( (int)v8 >= 2 )
    {
      v9 = *(_QWORD *)(a1 + 48);
      if ( v7 >= v6 )
        v9 = qword_7FFB7B3C64D8;
      if ( v9 != qword_7FFB7B3C64D8 && *(_DWORD *)(v9 + 12) == 8 )
      {
        v10 = v7 + 16;
        if ( v7 + 16 >= v6 )
          v10 = qword_7FFB7B3C64D8;
        if ( v10 != qword_7FFB7B3C64D8 && *(_DWORD *)(v10 + 12) == 5 )
        {
          sub_7FFB7AE3F3A0(a1, 4294957296LL);
          sub_7FFB7ACBAB30(a1, 1);
          if ( (unsigned int)sub_7FFB7AE025B0(a1, (unsigned int)v8, 0xFFFFFFFFLL) == 0 )
            return (__int64)(*(_QWORD *)(a1 + 24) - *(_QWORD *)(a1 + 48)) >> 4;
LABEL_109:
          sub_7FFB7AD67AD0(a1);
        }
      }
    }
    sub_7FFB7AE3F3A0(a1, 4294957296LL);
    sub_7FFB7ACBAB30(a1, 1);
    v12 = a1 + 32;
    if ( qword_7FFB7B380928 != 0 && *(_QWORD *)v12 == *(_QWORD *)(qword_7FFB7B380928 + 32) )
    {
      v13 = 1;
      if ( qword_7FFB7B3CFC28 == *(_QWORD *)v12 && dword_7FFB7B370F18 != -1 )
      {
        sub_7FFB7AE3F3A0(a1, 4294957296LL);
        v14 = *(_QWORD *)(a1 + 24);
        v15 = v14 - 16;
        if ( *(_DWORD *)(v14 - 4) == 7 && *(_BYTE *)(*(_QWORD *)v15 + 5LL) == 0 )
        {
          v16 = *(_QWORD *)(*(_QWORD *)v15 + 24LL) + 104LL;
          if ( v16 != *(_QWORD *)v16 )
          {
            v17 = *(_QWORD *)v16 ^ v16;
            v18 = 0;
            while ( 1 )
            {
              v19 = *(_BYTE *)(v17 + v18++ + 24);
              if ( v19 != aFmmQ[v18 - 1] )
                break;
              if ( v18 == 8 )
                goto LABEL_71;
            }
          }
        }
        *(_QWORD *)(a1 + 24) = v15;
        v12 = a1 + 32;
      }
    }
    else
    {
      v13 = 0;
    }
    v20 = *(_BYTE *)(a1 + 2);
    if ( (v20 & 4) != 0 )
    {
      *(_BYTE *)(a1 + 2) = v20 & 0xFB;
      v21 = *(_QWORD *)v12;
      *(_QWORD *)(a1 + 96) = *(_QWORD *)(*(_QWORD *)v12 + 40LL);
      *(_QWORD *)(v21 + 40) = a1;
    }
    if ( (unsigned __int64)(*(_QWORD *)(a1 + 24) + 16LL) > *(_QWORD *)(*(_QWORD *)(a1 + 64) + 16LL)
      && (unsigned int)sub_7FFB7AE1FA20(a1, 1) == 0 )
    {
      sub_7FFB7AC00740(a1, (__int64)"stack overflow");
      sub_7FFB7AD67AD0(a1);
    }
    v22 = (__int64 *)sub_7FFB7B078220(a1, 4294957296LL);
    v23 = sub_7FFB7AD1BEB0(a1, (__int64)"_fmm_q.caps", 0xBu);
    *(_OWORD *)*(_QWORD *)(a1 + 24) = *(_OWORD *)sub_7FFB7AB8EDC0(*v22, v23);
    v24 = *(_QWORD *)(a1 + 24);
    *(_QWORD *)(a1 + 24) = v24 + 16;
    if ( *(_DWORD *)(v24 + 12) == 7 )
    {
      if ( v13 != 0 )
      {
        qword_7FFB7B3CFC28 = *(_QWORD *)v12;
        dword_7FFB7B370F18 = sub_7FFB7ABE2E40((_QWORD *)a1, 0xFFFFFFFFLL);
      }
      goto LABEL_71;
    }
    *(_QWORD *)(a1 + 24) = v24;
    v80 = &v77;
    v77 = 0;
    v78 = 0;
    v79 = 0;
    *(_QWORD *)&v77 = sub_7FFB7ADF8FB0(64);
    v78 = 57;
    v79 = 63;
    strcpy((char *)v77, "local function call(f, ...) return f(...) end return call");
    sub_7FFB7AD95230(v74, (__int64 *)&v77);
    v25 = v74;
    if ( v76 > 0xF )
      v25 = (__int64 *)v74[0];
    v26 = sub_7FFB7AD2E030(a1, (__int64)"=_fmm_q", (__int64)v25, v75);
    v27 = *(_QWORD *)(a1 + 24) - 16LL;
    if ( v26 != 0 )
    {
      *(_QWORD *)(a1 + 24) = v27;
      if ( v76 > 0xF )
      {
        v28 = v74[0];
        if ( v76 + 1 >= 0x1000 )
        {
          if ( (unsigned __int64)(v74[0] - *(_QWORD *)(v74[0] - 8) - 8) > 0x1F )
            goto LABEL_49;
          v28 = *(_QWORD *)(v74[0] - 8);
        }
        sub_7FFB7ACC1440(v28);
      }
      v75 = 0;
      v76 = 15;
      LOBYTE(v74[0]) = 0;
      v69 = (_QWORD *)sub_7FFB7AFFE390(v27, v73);
      v70 = (const char *)sub_7FFB7AB8CA60(v69);
      sub_7FFB7AE63CD0(a1, v70);
    }
    sub_7FFB7AE5C910(*(_QWORD *)(*(_QWORD *)v27 + 24LL), &qword_7FFB7B36F450);
    sub_7FFB7AB9B970(a1, *(_QWORD *)(a1 + 24) - 16LL, 1u);
    v29 = (__int64)(*(_QWORD *)(a1 + 24) - *(_QWORD *)(a1 + 48)) >> 4;
    sub_7FFB7ABDC8D0(a1, 0, 0);
    sub_7FFB7AB9C380((_QWORD *)a1, (unsigned int)v29);
    v30 = *(_QWORD *)(*(_QWORD *)(a1 + 24) - 16LL);
    v80 = (__int128 *)v30;
    if ( v30 != 0 )
    {
      v31 = 0;
      if ( *(_BYTE *)(v30 + 5) == 0 )
        v31 = *(_QWORD *)(v30 + 24);
      *(_QWORD *)sub_7FFB7AE2DBE0(v30, &v80) = v31;
    }
    v32 = *(_BYTE *)(a1 + 2);
    if ( (v32 & 4) != 0 )
    {
      *(_BYTE *)(a1 + 2) = v32 & 0xFB;
      v33 = *(_QWORD *)v12;
      *(_QWORD *)(a1 + 96) = *(_QWORD *)(*(_QWORD *)v12 + 40LL);
      *(_QWORD *)(v33 + 40) = a1;
    }
    if ( (unsigned __int64)(*(_QWORD *)(a1 + 24) + 16LL) > *(_QWORD *)(*(_QWORD *)(a1 + 64) + 16LL)
      && (unsigned int)sub_7FFB7AE1FA20(a1, 1) == 0 )
    {
      sub_7FFB7AC00740(a1, (__int64)"stack overflow");
      sub_7FFB7AD67AD0(a1);
    }
    *(_OWORD *)*(_QWORD *)(a1 + 24) = *(_OWORD *)(*(_QWORD *)(a1 + 24) - 16LL);
    *(_QWORD *)(a1 + 24) += 16LL;
    v34 = (__int64 *)sub_7FFB7B078220(a1, 4294957296LL);
    if ( *(_BYTE *)(*v34 + 6) != 0 )
      sub_7FFB7ADDFE30(a1);
    v35 = *(_QWORD *)(a1 + 24);
    v36 = sub_7FFB7AD1BEB0(a1, (__int64)"_fmm_q.caps", 0xBu);
    *(_OWORD *)sub_7FFB7ABCBD60(a1, *v34, v36) = *(_OWORD *)(v35 - 16);
    v37 = *(_QWORD *)(a1 + 24);
    if ( *(int *)(v37 - 4) >= 5 )
    {
      v38 = *v34;
      v39 = *(_BYTE *)(*v34 + 2);
      if ( (v39 & 4) != 0 )
      {
        v40 = *(_QWORD *)(v37 - 16);
        if ( (*(_BYTE *)(v40 + 2) & 3) != 0 )
        {
          v41 = *(_QWORD *)v12;
          if ( *(_BYTE *)(*(_QWORD *)v12 + 17LL) == 2 )
          {
            sub_7FFB7B082750(v41, v40);
          }
          else
          {
            *(_BYTE *)(v38 + 2) = v39 & 0xFB;
            *(_QWORD *)(v38 + 24) = *(_QWORD *)(v41 + 40);
            *(_QWORD *)(v41 + 40) = v38;
          }
        }
      }
    }
    *(_QWORD *)(a1 + 24) -= 16LL;
    if ( v76 > 0xF )
    {
      v42 = v74[0];
      if ( v76 + 1 >= 0x1000 )
      {
        if ( (unsigned __int64)(v74[0] - *(_QWORD *)(v74[0] - 8) - 8) > 0x1F )
LABEL_49:
          __fastfail(5u);
        v42 = *(_QWORD *)(v74[0] - 8);
      }
      sub_7FFB7ACC1440(v42);
    }
    v75 = 0;
    v76 = 15;
    LOBYTE(v74[0]) = 0;
LABEL_71:
    v43 = *(_BYTE *)(a1 + 2);
    if ( (v43 & 4) != 0 )
    {
      *(_BYTE *)(a1 + 2) = v43 & 0xFB;
      v44 = *(_QWORD *)v12;
      *(_QWORD *)(a1 + 96) = *(_QWORD *)(*(_QWORD *)v12 + 40LL);
      *(_QWORD *)(v44 + 40) = a1;
    }
    v45 = *(_OWORD **)(a1 + 48);
    v46 = *(_OWORD **)(a1 + 24);
    if ( v45 >= v46 )
      v45 = (_OWORD *)qword_7FFB7B3C64D8;
    for ( ; v46 > v45; --v46 )
      *v46 = *(v46 - 1);
    *v45 = *(_OWORD *)*(_QWORD *)(a1 + 24);
    if ( (unsigned int)sub_7FFB7AE025B0(a1, (unsigned int)(v8 + 1), 0xFFFFFFFFLL) == 0 )
      return (__int64)(*(_QWORD *)(a1 + 24) - *(_QWORD *)(a1 + 48)) >> 4;
    v80 = nullptr;
    if ( (unsigned int)sub_7FFB7ADFC8C0(a1, 0xFFFFFFFFLL) == 5 )
    {
      v47 = sub_7FFB7AB1F520(a1, -1, &v80);
      v48 = v47;
      if ( v47 != 0 )
      {
        v49 = v80;
        if ( (unsigned __int64)v80 >= 0xA
          && *(_QWORD *)v47 == *(_QWORD *)"_fmm_q:1: "
          && *(_WORD *)(v47 + 8) == *(_WORD *)": " )
        {
          sub_7FFB7AD2A060(a1, 1);
          sub_7FFB7AC339E0(a1, v48 + 10, (__int64)v49 - 10);
          sub_7FFB7AB3E4A0(a1, v50, v51);
        }
      }
    }
    goto LABEL_109;
  }
  v52 = 0xAAAAAAAAAAAAAAABuLL * ((v2 - *(_QWORD *)(a1 + 128)) >> 4);
  if ( (unsigned int)sub_7FFB7AD8A0D0(a1) == -1 )
  {
    v59 = sub_7FFB7AFFDA10(a1);
    if ( v59 == -1 )
    {
      v71 = a1;
      v72 = v52;
      ((void (__fastcall *)(void *, __int64 *, __int64 *))loc_7FFB7ACA4440)(&unk_7FFB7B3D0760, v73, &v71);
    }
    return v59;
  }
  else
  {
    sub_7FFB7AE3F3A0(a1, 4294957296LL);
    sub_7FFB7ACBAB30(a1, 1);
    sub_7FFB7AE3F3A0(a1, 4294957296LL);
    sub_7FFB7ACBAB30(a1, 1);
    sub_7FFB7AB9B970(a1, *(_QWORD *)(a1 + 48), 0xFFFFFFFF);
    v53 = *(_BYTE *)(a1 + 3);
    if ( v53 != 127 && v53 != 1 && v53 != 6 )
    {
      v54 = *(_QWORD *)(a1 + 24);
      v55 = *(_QWORD *)(a1 + 48);
      if ( (unsigned int)((__int64)(v54 - v55) >> 4) != -1 )
      {
        v56 = *(_DWORD **)(a1 + 48);
        if ( v55 >= v54 )
          v56 = (_DWORD *)qword_7FFB7B3C64D8;
        v57 = v56[3];
        if ( v57 != 0 && (v57 != 1 || *v56 != 0) )
        {
          if ( v55 >= v54 )
            v55 = qword_7FFB7B3C64D8;
          v58 = (_OWORD *)(v55 + 16);
          if ( v55 + 16 < v54 )
          {
            do
            {
              *(v58 - 1) = *v58;
              ++v58;
            }
            while ( (unsigned __int64)v58 < *(_QWORD *)(a1 + 24) );
          }
          *(_QWORD *)(a1 + 24) -= 16LL;
          return (__int64)(*(_QWORD *)(a1 + 24) - *(_QWORD *)(a1 + 48)) >> 4;
        }
        sub_7FFB7ACE8F20((_QWORD *)a1, 2);
        sub_7FFB7ABF3E00(a1, 1);
        v80 = nullptr;
        if ( (unsigned int)sub_7FFB7ADFC8C0(a1, 1) == 5 )
        {
          v60 = sub_7FFB7AB1F520(a1, 1, &v80);
          if ( v60 != 0
            && (unsigned __int64)v80 >= 0xA
            && *(_QWORD *)v60 == *(_QWORD *)"_fmm_q:1: "
            && *(_WORD *)(v60 + 8) == *(_WORD *)": " )
          {
            sub_7FFB7AC3D7B0(v73, v60 + 10, (unsigned __int64)v80 - 10);
            sub_7FFB7ACE8F20((_QWORD *)a1, 0);
            sub_7FFB7AD2A060(a1, 1);
            sub_7FFB7ABC0030(v73, v61);
            v62 = sub_7FFB7AB8CA60(v73);
            sub_7FFB7AC339E0(a1, (__int64)v62, v63);
            sub_7FFB7AB3E4A0(a1, v64, v65);
            sub_7FFB7AB41880(v73);
          }
        }
        goto LABEL_109;
      }
    }
    v71 = a1;
    v72 = v52;
    ((void (__fastcall *)(void *, __int64 *, __int64 *))loc_7FFB7ACA4440)(&unk_7FFB7B3D0760, v73, &v71);
    v71 = a1;
    v72 = v52;
    ((void (__fastcall *)(void *, __int64 *, __int64 *))loc_7FFB7ACA4440)(&unk_7FFB7B3D08B0, v73, &v71);
    return 0xFFFFFFFFLL;
  }
}



----- FUNCTION sub_7FFB7B00E4D0 0x7FFB7B00E4D0 -----
__int64 __fastcall sub_7FFB7B00E4D0(__int64 a1)
{
  __int64 v2; // rbx
  __int64 v3; // rsi
  char v4; // al
  __int64 v5; // rcx
  unsigned int v6; // r15d
  char v7; // al
  __int64 v8; // rcx
  _OWORD *v9; // rdx
  _OWORD *v10; // rcx
  __int64 v11; // rcx
  __int64 v12; // rbx
  char v13; // al
  __int64 v14; // rcx
  _OWORD *v15; // rdx
  _OWORD *v16; // rcx
  __int64 v18; // rax
  __int64 v19; // rbp
  unsigned __int64 v20; // r14
  int v21; // esi
  __int64 v22; // rbx
  __int64 v23; // rcx
  __int64 v24; // rcx
  _QWORD *v25; // rax
  _QWORD *v26; // rax
  const char *v27; // rax
  __int64 v28; // rdx
  __int64 v29; // r8
  _BYTE v30[32]; // [rsp+20h] [rbp-198h] BYREF
  _BYTE v31[376]; // [rsp+40h] [rbp-178h] BYREF
  unsigned __int64 v32; // [rsp+1C0h] [rbp+8h] BYREF
  __int64 v33; // [rsp+1C8h] [rbp+10h] BYREF
  char v34; // [rsp+1D0h] [rbp+18h] BYREF

  v2 = *(_QWORD *)(a1 + 24);
  v3 = *(_QWORD *)(a1 + 48);
  v4 = *(_BYTE *)(a1 + 2);
  if ( (v4 & 4) != 0 )
  {
    *(_BYTE *)(a1 + 2) = v4 & 0xFB;
    v5 = *(_QWORD *)(a1 + 32);
    *(_QWORD *)(a1 + 96) = *(_QWORD *)(v5 + 40);
    *(_QWORD *)(v5 + 40) = a1;
  }
  v6 = 1;
  if ( (unsigned __int64)(*(_QWORD *)(a1 + 24) + 16LL) > *(_QWORD *)(*(_QWORD *)(a1 + 64) + 16LL)
    && (unsigned int)sub_7FFB7AE1FA20(a1, 1) == 0 )
  {
    sub_7FFB7AC00740(a1, (__int64)"stack overflow");
    sub_7FFB7AD67AD0(a1);
  }
  *(_OWORD *)*(_QWORD *)(a1 + 24) = *(_OWORD *)sub_7FFB7B078220(a1, 4294957293LL);
  *(_QWORD *)(a1 + 24) += 16LL;
  v7 = *(_BYTE *)(a1 + 2);
  if ( (v7 & 4) != 0 )
  {
    *(_BYTE *)(a1 + 2) = v7 & 0xFB;
    v8 = *(_QWORD *)(a1 + 32);
    *(_QWORD *)(a1 + 96) = *(_QWORD *)(v8 + 40);
    *(_QWORD *)(v8 + 40) = a1;
  }
  v9 = *(_OWORD **)(a1 + 48);
  v10 = *(_OWORD **)(a1 + 24);
  if ( v9 >= v10 )
    v9 = (_OWORD *)qword_7FFB7B3C64D8;
  for ( ; v10 > v9; --v10 )
    *v10 = *(v10 - 1);
  *v9 = *(_OWORD *)*(_QWORD *)(a1 + 24);
  if ( (unsigned __int8)sub_7FFB7B00DFF0(a1) == 0 )
  {
    v26 = (_QWORD *)sub_7FFB7B00E440(v11, v30);
    v27 = (const char *)sub_7FFB7AB8CA60(v26);
    sub_7FFB7AE63CD0(a1, v27);
  }
  v12 = (v2 - v3) >> 4;
  v13 = *(_BYTE *)(a1 + 2);
  if ( (v13 & 4) != 0 )
  {
    *(_BYTE *)(a1 + 2) = v13 & 0xFB;
    v14 = *(_QWORD *)(a1 + 32);
    *(_QWORD *)(a1 + 96) = *(_QWORD *)(v14 + 40);
    *(_QWORD *)(v14 + 40) = a1;
  }
  v15 = *(_OWORD **)(a1 + 48);
  v16 = *(_OWORD **)(a1 + 24);
  if ( v15 >= v16 )
    v15 = (_OWORD *)qword_7FFB7B3C64D8;
  for ( ; v16 > v15; --v16 )
    *v16 = *(v16 - 1);
  *v15 = *(_OWORD *)*(_QWORD *)(a1 + 24);
  if ( (unsigned int)sub_7FFB7AE025B0(a1, (unsigned int)(v12 + 1), 0xFFFFFFFFLL) != 0 )
  {
    v32 = 0;
    if ( (unsigned int)sub_7FFB7ADFC8C0(a1, 0xFFFFFFFFLL) != 5 )
      goto LABEL_38;
    v18 = sub_7FFB7AB1F520(a1, -1, &v32);
    v19 = v18;
    if ( v18 == 0 )
      goto LABEL_38;
    v20 = v32;
    if ( v32 < 0xA || *(_QWORD *)v18 != *(_QWORD *)"_fmm_q:1: " || *(_WORD *)(v18 + 8) != *(_WORD *)": " )
      goto LABEL_38;
    v21 = 1;
    if ( (unsigned int)sub_7FFB7AE65920(a1, 1, "f", v31) == 0 )
      goto LABEL_37;
    while ( (unsigned int)sub_7FFB7ADFC8C0(a1, 0xFFFFFFFFLL) == 7 )
    {
      v33 = *(_QWORD *)(*(_QWORD *)(a1 + 24) - 16LL);
      v22 = v33;
      sub_7FFB7ACE8F20((_QWORD *)a1, -2);
      if ( v22 == 0 )
        goto LABEL_30;
      sub_7FFB7AC72830(v23, &v32, (unsigned __int8 *)&v33);
LABEL_31:
      v25 = (_QWORD *)sub_7FFB7AE4C250(v24, &v34);
      if ( !sub_7FFB7ABA9700(&v32, v25) && *(_BYTE *)(sub_7FFB7AC06340(&v32) + 16) != 0 )
      {
        v6 = v21 + 1;
LABEL_37:
        sub_7FFB7AD2A060(a1, v6);
        sub_7FFB7AC339E0(a1, v19 + 10, v20 - 10);
        sub_7FFB7AB3E4A0(a1, v28, v29);
LABEL_38:
        sub_7FFB7AD67AD0(a1);
      }
      if ( (unsigned int)sub_7FFB7AE65920(a1, (unsigned int)++v21, "f", v31) == 0 )
        goto LABEL_37;
    }
    v33 = 0;
    sub_7FFB7ACE8F20((_QWORD *)a1, -2);
LABEL_30:
    sub_7FFB7AE4C250(v23, &v32);
    goto LABEL_31;
  }
  return (__int64)(*(_QWORD *)(a1 + 24) - *(_QWORD *)(a1 + 48)) >> 4;
}



----- FUNCTION sub_7FFB7AF7AB00 0x7FFB7AF7AB00 -----
__int64 *__fastcall sub_7FFB7AF7AB00(__int64 *a1, unsigned int a2)
{
  __int64 (__fastcall *v3)(__int64, char *, _QWORD, _QWORD, int, _DWORD, __int64); // r10
  __int64 v4; // rdi
  int v5; // r13d
  __int64 v6; // r14
  __int64 v7; // rbx
  __int64 v8; // rcx
  int v9; // eax
  __int64 v10; // rsi
  __int64 v11; // rcx
  unsigned __int64 v12; // rdx
  __int64 v13; // r14
  __int64 v14; // rcx
  __int64 v15; // rsi
  __int64 v16; // rcx
  char v19; // zf
  __int64 v20; // rax
  char v21; // cf
  __int64 v22; // [rsp+30h] [rbp-20h] BYREF
  __m128i v23; // [rsp+38h] [rbp-18h]
  __int64 v24; // [rsp+48h] [rbp-8h]
  unsigned int v25; // [rsp+98h] [rbp+48h]
  __int64 v26; // [rsp+A8h] [rbp+58h]

  v25 = a2;
  LODWORD(v22) = 0;
  if ( dword_7FFB7B3D0B80 > *(_DWORD *)(*((_QWORD *)NtCurrentTeb()->ThreadLocalStoragePointer
                                        + (unsigned int)dword_7FFB7B37E13C)
                                      + 16LL) )
  {
    ((void (__fastcall *)(int *))loc_7FFB7B1028B0)(&dword_7FFB7B3D0B80);
    if ( dword_7FFB7B3D0B80 == -1 )
    {
      _RAX = MEMORY[0x7FFB7B4BAEAA](L"iphlpapi.dll");
      __asm { repne test rax, rax }
      if ( v19 )
      {
        v20 = 0;
      }
      else
      {
        v20 = MEMORY[0x7FFB7B58E97F](_RAX, "GetExtendedTcpTable");
        LOBYTE(v20) = v20 - (v21 - 112);
      }
      qword_7FFB7B3D0B98 = v20;
      sub_7FFB7B102840(&dword_7FFB7B3D0B80);
    }
    a2 = v25;
  }
  v3 = (__int64 (__fastcall *)(__int64, char *, _QWORD, _QWORD, int, _DWORD, __int64))qword_7FFB7B3D0B98;
  v26 = qword_7FFB7B3D0B98;
  if ( qword_7FFB7B3D0B98 != 0 )
  {
    v23 = 0;
    v4 = 0;
    v24 = 0;
    HIDWORD(v22) = 0;
    v5 = 0;
    v6 = 0;
    v7 = 0;
    while ( 1 )
    {
      v8 = v7;
      if ( v7 == v6 )
        v8 = 0;
      v9 = v3(v8, (char *)&v22 + 4, 0, a2, 3, 0, v22);
      if ( v9 == 0 )
      {
        v24 = 0;
        v23 = 0u;
        *a1 = v7;
        a1[1] = v6;
        a1[2] = v4;
        return a1;
      }
      if ( v9 != 122 )
        break;
      v10 = HIDWORD(v22);
      if ( HIDWORD(v22) <= (unsigned __int64)(v4 - v7) )
      {
        if ( HIDWORD(v22) <= (unsigned __int64)(v6 - v7) )
        {
          sub_7FFB7B16AFD6(v7, 0, HIDWORD(v22));
          v6 = v10 + v7;
        }
        else
        {
          sub_7FFB7B16AFD6(v7, 0, v6 - v7);
          v15 = v10 - (v6 - v7);
          sub_7FFB7B16AFD6(v6, 0, v15);
          v6 += v15;
        }
      }
      else
      {
        v11 = v4 - v7;
        v12 = (unsigned __int64)(v4 - v7) >> 1;
        if ( v4 - v7 <= 0x7FFFFFFFFFFFFFFFLL - v12 )
        {
          v13 = v12 + v11;
          if ( v12 + v11 < HIDWORD(v22) )
            v13 = HIDWORD(v22);
        }
        else
        {
          v13 = 0x7FFFFFFFFFFFFFFFLL;
        }
        if ( v7 != 0 )
        {
          if ( (unsigned __int64)(v4 - v7) < 0x1000 )
          {
            v14 = v7;
          }
          else
          {
            v14 = *(_QWORD *)(v7 - 8);
            if ( (unsigned __int64)(v7 - v14 - 8) > 0x1F )
              __fastfail(5u);
          }
          sub_7FFB7ACC1440(v14);
          v23 = 0;
          v24 = 0;
        }
        v7 = sub_7FFB7ADF8FB0(v13);
        v23.m128i_i64[0] = v7;
        v23.m128i_i64[1] = v7;
        v4 = v7 + v13;
        v24 = v7 + v13;
        sub_7FFB7B16AFD6(v7, 0, v10);
        v6 = v7 + v10;
      }
      v23.m128i_i64[1] = v6;
      if ( ++v5 >= 4 )
        break;
      v3 = (__int64 (__fastcall *)(__int64, char *, _QWORD, _QWORD, int, _DWORD, __int64))v26;
      a2 = v25;
    }
    *a1 = 0;
    a1[1] = 0;
    a1[2] = 0;
    if ( v7 != 0 )
    {
      if ( (unsigned __int64)(v4 - v7) < 0x1000 )
      {
        v16 = v7;
      }
      else
      {
        v16 = *(_QWORD *)(v7 - 8);
        if ( (unsigned __int64)(v7 - v16 - 8) > 0x1F )
          __fastfail(5u);
      }
      sub_7FFB7ACC1440(v16);
      v23 = 0;
      v24 = 0;
    }
  }
  else
  {
    *a1 = 0;
    a1[1] = 0;
    a1[2] = 0;
  }
  return a1;
}

