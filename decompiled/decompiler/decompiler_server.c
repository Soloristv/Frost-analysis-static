/*
 * decompiler.exe (unpacked memory dump) - selected functions from IDA Pro 9.5 Hex-Rays output.
 * Input: re/ida/decompiler_unpacked.exe.i64, image base 0x7FF6D7E70000, 21,956 functions.
 *
 * Functions:
 *   sub_7FF6D7E9B4F0  /decompile/batch body parser (MDB1 binary header and entries, JSON batch path)
 *   sub_7FF6D7EB962C  x-encode-key header parser (created by the probe at the xref site)
 *   sub_7FF6D7EC5CE0  x-decompile-style header parser
 *   sub_7FF6D7EC6AD0  x-decompile-flags / x-dont-reuse-var header parser
 *   sub_7FF6D7EA7020/7080/70E0/7140  MDB1 truncation error helpers
 *
 * Names printed here (sub_...) are IDA auto-names, not original symbols.
 * Not all functions are included. See README.md section 8 and probe-server.txt.
 */


/* ===== sub_7FF6D7E9B4F0  0x7FF6D7E9B4F0  size=1252 ===== */
__int64 __rust sub_7FF6D7E9B4F0(__int64 a1, __int64 a2)
{
  __int8 v2; // r15
  __int8 v3; // bl
  __int8 v4; // r13
  __int8 v5; // r14
  __int8 v6; // r12
  __int64 v7; // rdi
  __int64 v8; // rax
  __int64 v9; // rdi
  __int64 v10; // rax
  __int64 v11; // rcx
  _QWORD *v12; // rsi
  __int64 v13; // rdx
  __int64 v14; // rdi
  __int64 v15; // rcx
  __m128i v16; // xmm1
  __int64 v17; // rax
  void *v18; // rax
  __int128 v19; // kr10_16
  __int64 v20; // rax
  __m128i v22; // xmm1
  void (__rust *v23)(unsigned __int64 *, __int64, __int64); // rax
  unsigned __int64 v24; // r14
  __int64 v25; // rdi
  __int64 v26; // rsi
  __int64 v27; // rax
  __int64 v28; // r11
  __int64 v29; // rcx
  __int64 v30; // r15
  __int64 v31; // r10
  char v32; // si
  unsigned __int8 v33; // cl
  _QWORD *v34; // r8
  __int64 v35; // rcx
  __int64 v36; // rdx
  void *v37; // rax
  __int64 (__fastcall *v38)(); // rcx
  __int64 v39; // rdx
  __int64 v40; // rax
  __int64 v41; // rdi
  unsigned __int64 v42; // r8
  __int64 v43; // rax
  __int64 v44; // rsi
  __int64 v45; // rdi
  unsigned __int64 v46; // rsi
  void *v47; // rax
  int v48; // ecx
  int v49; // ecx
  int v50; // eax
  unsigned __int8 v51; // r11
  unsigned __int8 v52; // dl
  unsigned __int8 v53; // cl
  int v54; // r8d
  int v55; // r15d
  unsigned __int64 v56; // rax
  unsigned __int8 v57; // r8
  unsigned __int8 v58; // r9
  unsigned __int8 v59; // r10
  unsigned __int8 v60; // dl
  __int64 v61; // rax
  char v62; // dl
  __int64 v63; // rcx
  __int64 v64; // r9
  __int64 v65; // r10
  char v66; // r11
  int v67; // edi
  __int64 v68; // rdi
  __int64 v69; // rax
  int v70; // eax
  int v71; // eax
  int v72; // eax
  int v73; // eax
  int v74; // eax
  int v75; // eax
  int v76; // eax
  __int64 v77; // rdi
  __int64 v78; // rax
  __int64 v79; // rbx
  __int64 v80; // rsi
  unsigned __int64 v81; // r14
  _QWORD *v82; // r15
  __int64 v83; // r12
  __int64 *i; // rax
  __int64 *v85; // rdi
  __int64 v86; // r13
  __int64 v87; // rsi
  __int64 v88; // rdx
  __int64 v89; // r8
  __int64 v90; // rdx
  __int64 v91; // r14
  _QWORD *v92; // rax
  __int64 (__fastcall **v93)(); // rcx
  __int64 v94; // rax
  __m128i v95; // xmm0
  __m128i v96; // xmm1
  __m128i v97; // xmm2
  unsigned __int64 v98; // rdi
  __int64 v99; // rax
  __int64 v100; // r9
  __int64 v101; // rdi
  unsigned __int64 v102; // r11
  unsigned __int64 v103; // r10
  unsigned __int64 v104; // r14
  unsigned __int64 v105; // rcx
  __int64 v106; // rdx
  unsigned __int64 v107; // r8
  unsigned __int64 v108; // r9
  int v109; // edi
  unsigned __int64 v110; // r15
  unsigned __int64 v111; // r10
  __int64 v112; // r14
  __int64 v113; // r8
  void (__rust *v114)(_QWORD *, __int64, __int64, unsigned __int64); // rax
  __int64 v115; // r8
  __int64 v116; // rcx
  __m128i v117; // xmm0
  __m128i v118; // xmm1
  __m128i v119; // xmm2
  __int64 v120; // r8
  __int64 v121; // rdi
  __int64 *v122; // rax
  __int64 v123; // rdi
  __int64 v124; // rsi
  __int64 v125; // rax
  unsigned __int128 v126; // kr00_16
  __int64 v127; // rcx
  unsigned __int64 v128; // r8
  __int64 v129; // r8
  unsigned __int8 v130; // [rsp+40h] [rbp-40h] BYREF
  __int64 v131; // [rsp+68h] [rbp-18h]
  _QWORD v132[6]; // [rsp+70h] [rbp-10h] BYREF
  char v133; // [rsp+A0h] [rbp+20h] BYREF
  __int64 v134; // [rsp+A8h] [rbp+28h]
  __m128i v135; // [rsp+B0h] [rbp+30h] BYREF
  unsigned __int64 v136; // [rsp+C0h] [rbp+40h]
  __int64 v137; // [rsp+C8h] [rbp+48h]
  int v138; // [rsp+E0h] [rbp+60h]
  __int64 v139; // [rsp+E8h] [rbp+68h]
  _QWORD *v140; // [rsp+F0h] [rbp+70h] BYREF
  char v141; // [rsp+F8h] [rbp+78h]
  __int64 v142; // [rsp+110h] [rbp+90h]
  char v143; // [rsp+11Fh] [rbp+9Fh] BYREF
  _QWORD v144[4]; // [rsp+120h] [rbp+A0h] BYREF
  __int64 v145; // [rsp+140h] [rbp+C0h]
  __int64 v146; // [rsp+148h] [rbp+C8h]
  __m128i v147; // [rsp+150h] [rbp+D0h] BYREF
  __int64 v148; // [rsp+160h] [rbp+E0h]
  __int64 v149; // [rsp+178h] [rbp+F8h]
  __m128i v150; // [rsp+180h] [rbp+100h] BYREF
  __m128i v151[2]; // [rsp+190h] [rbp+110h]
  __m256i v152; // [rsp+1B0h] [rbp+130h] BYREF
  _QWORD v153[6]; // [rsp+1D0h] [rbp+150h]
  __m128i v154; // [rsp+200h] [rbp+180h] BYREF
  __m128i v155; // [rsp+210h] [rbp+190h]
  _QWORD v156[3]; // [rsp+220h] [rbp+1A0h]
  __int64 v157; // [rsp+238h] [rbp+1B8h]
  _QWORD v158[3]; // [rsp+240h] [rbp+1C0h] BYREF
  __int64 (__fastcall *v159)(); // [rsp+258h] [rbp+1D8h]
  _QWORD v160[3]; // [rsp+260h] [rbp+1E0h]
  char v161; // [rsp+278h] [rbp+1F8h]
  __int64 v162; // [rsp+2B8h] [rbp+238h]
  __int64 v163; // [rsp+2C0h] [rbp+240h]
  unsigned __int64 v164; // [rsp+2C8h] [rbp+248h]
  __m256i v165; // [rsp+2D0h] [rbp+250h] BYREF
  __m128i v166; // [rsp+2F0h] [rbp+270h]
  __int64 v167; // [rsp+300h] [rbp+280h]
  __int64 v168; // [rsp+348h] [rbp+2C8h]
  __int64 v169; // [rsp+350h] [rbp+2D0h]
  unsigned __int64 v170; // [rsp+360h] [rbp+2E0h]
  __int64 v171; // [rsp+368h] [rbp+2E8h]
  char v172; // [rsp+377h] [rbp+2F7h]
  __int64 v173; // [rsp+378h] [rbp+2F8h]
  __m256i v174; // [rsp+380h] [rbp+300h] BYREF
  __m128i v175; // [rsp+3A0h] [rbp+320h]
  __m128i v176; // [rsp+3B0h] [rbp+330h]
  unsigned __int128 v177; // [rsp+3C0h] [rbp+340h]
  __int128 v178; // [rsp+3D0h] [rbp+350h]
  unsigned __int64 v179; // [rsp+3F0h] [rbp+370h]
  unsigned __int64 v180; // [rsp+3F8h] [rbp+378h]
  char v181; // [rsp+405h] [rbp+385h]
  char v182; // [rsp+406h] [rbp+386h]
  char v183; // [rsp+407h] [rbp+387h]
  unsigned __int64 v184; // [rsp+408h] [rbp+388h]
  __int64 v185; // [rsp+410h] [rbp+390h]
  __int64 v186; // [rsp+420h] [rbp+3A0h]
  __int64 v187; // [rsp+428h] [rbp+3A8h]
  char v188; // [rsp+437h] [rbp+3B7h]
  __int64 v189; // [rsp+438h] [rbp+3B8h]
  char v190; // [rsp+445h] [rbp+3C5h]
  __int64 v191; // [rsp+448h] [rbp+3C8h]
  _2__QWORDs v192; // 0:rax.16

  v191 = -2;
  v131 = a1;
  v190 = 1;
  v168 = a2;
  sub_7FF6D7EC6AD0(&v174);
  v2 = v174.m256i_i8[8];
  v3 = v174.m256i_i8[9];
  v4 = v174.m256i_i8[10];
  v5 = v174.m256i_i8[11];
  v6 = v174.m256i_i8[12];
  if ( v174.m256i_i64[0] != -1 )
  {
    v165.m256i_i32[7] = v174.m256i_i32[5];
    *(__int32 *)((char *)&v165.m256i_i32[6] + 1) = *(__int32 *)((char *)&v174.m256i_i32[4] + 1);
    *(_OWORD *)&v165.m256i_u64[1] = *(_OWORD *)v174.m256i_i8;
    v165.m256i_i8[24] = v174.m256i_i8[16];
LABEL_3:
    v165.m256i_i64[0] = 1;
    v7 = v168;
    goto LABEL_26;
  }
  LOBYTE(v185) = v174.m256i_i8[14];
  LOBYTE(v164) = v174.m256i_i8[13];
  LOBYTE(v186) = v174.m256i_i8[16];
  LOBYTE(v179) = v174.m256i_i8[15];
  v174 = (__m256i)ymmword_7FF6D86303E0;
  v190 = 1;
  v8 = sub_7FF6D7E73A20(v168, &v174);
  if ( v8 != 0 )
  {
    v9 = *(_QWORD *)(v8 + 8);
    v10 = *(_QWORD *)(v8 + 16);
    if ( v10 != 0 )
    {
      v11 = 0;
      while ( (unsigned __int8)(*(_BYTE *)(v9 + v11) - 32) < 0x5Fu || *(_BYTE *)(v9 + v11) == 9 )
      {
        if ( v10 == ++v11 )
          goto LABEL_9;
      }
      goto LABEL_21;
    }
LABEL_9:
    v174.m256i_i64[0] = 0;
    v174.m256i_i64[1] = v10;
    v174.m256i_i64[2] = v9;
    v174.m256i_i64[3] = v10;
    v175.m128i_i64[0] = 0;
    v175.m128i_i64[1] = v10;
    v176.m128i_i64[0] = 0x3B0000003BLL;
    v176.m128i_i8[8] = 1;
    LOWORD(v177) = 1;
    v190 = 1;
    v12 = v158;
    sub_7FF6D7EFF1A0(v158, &v174.m256i_u64[2]);
    if ( LODWORD(v158[0]) == 1 )
    {
      v13 = v158[1] - v174.m256i_i64[0];
      v14 = v174.m256i_i64[0] + v9;
    }
    else if ( BYTE1(v177) != 0
           || (v13 = v174.m256i_i64[1] - v174.m256i_i64[0],
               ((unsigned __int8)v177 | (v174.m256i_i64[1] != v174.m256i_i64[0])) != 1) )
    {
      v14 = 0;
    }
    else
    {
      v14 = v174.m256i_i64[2] + v174.m256i_i64[0];
    }
    if ( v14 == 0 )
      v13 = 0;
    v15 = 1;
    if ( v14 != 0 )
      v15 = v14;
    v192 = start((_BYTE *)v15, v13);
    if ( v192._1 != 16 )
      goto LABEL_21;
    v16 = _mm_add_epi8((__m128i)xmmword_7FF6D861B690, *(__m128i *)v192._0);
    if ( _mm_movemask_epi8(
           _mm_cmpeq_epi8(
             _mm_or_si128(
               _mm_and_si128(
                 _mm_cmpeq_epi8(_mm_min_epu8((__m128i)xmmword_7FF6D861B6A0, v16), v16),
                 (__m128i)xmmword_7FF6D861B6B0),
               *(__m128i *)v192._0),
             (__m128i)xmmword_7FF6D861B6C0)) != 0xFFFF )
      goto LABEL_21;
    v38 = *(__int64 (__fastcall **)())(v168 + 104);
    v39 = *(_QWORD *)(v168 + 112);
    v159 = v38;
    v160[0] = v39;
    v158[0] = 0;
    *(__m128i *)&v160[1] = 0;
    v158[1] = 1;
    v158[2] = 0;
    v161 = 0x80;
    if ( v39 == 0 )
    {
LABEL_54:
      v174.m256i_i64[0] = 5;
      v43 = sub_7FF6D85C7670(v158, &v174);
      goto LABEL_55;
    }
    v40 = 0;
    v41 = 0x100002600LL;
    while ( 1 )
    {
      v42 = *((unsigned __int8 *)v38 + v40);
      if ( v42 > 0x20 || !_bittest64(&v41, (unsigned __int8)v42) )
        break;
      v160[1] = ++v40;
      if ( v39 == v40 )
        goto LABEL_54;
    }
    if ( (_DWORD)v42 != 91 )
    {
      if ( (_DWORD)v42 == 123 )
      {
        v161 = 127;
        v160[1] = v40 + 1;
        v140 = v158;
        v141 = 1;
        v147.m128i_i64[0] = -1;
        LOBYTE(v170) = -1;
        v189 = -1;
        JUMPOUT(0x7FF6D7E9F5D1LL);
      }
      v189 = sub_7FF6D85C7760(v158, &v143, &unk_7FF6D861D618);
LABEL_228:
      v43 = sub_7FF6D85C5340(v189, v158);
LABEL_55:
      v44 = v43;
      v152.m256i_i64[1] = v43;
      v45 = -1;
      if ( v158[0] == 0 )
        goto LABEL_227;
      goto LABEL_56;
    }
    v161 = 127;
    v160[1] = v40 + 1;
    v165.m256i_i64[0] = (__int64)v158;
    v165.m256i_i8[8] = 1;
    LOBYTE(v61) = sub_7FF6D7E987F0(v174.m256i_i8, &v165);
    if ( v174.m256i_i8[0] == 1 )
      goto LABEL_176;
    if ( v174.m256i_i8[1] == 1 )
    {
      LOBYTE(v61) = sub_7FF6D7E99060((__int64)&v174, v165.m256i_i64[0]);
      if ( v174.m256i_i8[0] == 1 )
      {
LABEL_176:
        v120 = v174.m256i_i64[1];
        v121 = -1;
        goto LABEL_177;
      }
      v67 = v174.m256i_u8[1];
      LOBYTE(v12) = v174.m256i_i8[2];
    }
    else
    {
      v67 = 0;
    }
    LOBYTE(v61) = sub_7FF6D7E987F0(v174.m256i_i8, &v165);
    if ( v174.m256i_i8[0] == 1 )
      goto LABEL_176;
    if ( v174.m256i_i8[1] == 1 )
    {
      sub_7FF6D7E98BD0(v174.m256i_i64, v165.m256i_i64[0]);
      v61 = v174.m256i_i64[1];
      v126 = *(_OWORD *)v174.m256i_i8;
      v187 = v126 >> 64;
      v63 = v126;
      v189 = v174.m256i_i64[0];
      if ( v174.m256i_i64[0] == -2 )
      {
        v121 = -1;
        v120 = v187;
        goto LABEL_177;
      }
      v180 = v174.m256i_u64[2];
    }
    else
    {
      v189 = -1;
    }
    LOBYTE(v61) = sub_7FF6D7E987F0(v174.m256i_i8, &v165);
    if ( v174.m256i_i8[0] == 1 )
      goto LABEL_195;
    LOBYTE(v184) = 2;
    if ( v174.m256i_i8[1] == 1 )
    {
      LOBYTE(v61) = sub_7FF6D7E98E00((__int64)&v174, v165.m256i_i64[0]);
      if ( v174.m256i_i8[0] == 1 )
        goto LABEL_195;
      LOBYTE(v184) = v174.m256i_i8[1];
    }
    LOBYTE(v61) = sub_7FF6D7E987F0(v174.m256i_i8, &v165);
    LODWORD(v173) = v67;
    if ( v174.m256i_i8[0] != 1 )
    {
      if ( v174.m256i_i8[1] == 1 )
      {
        sub_7FF6D7E992B0((__int64)&v174, v165.m256i_i64[0]);
        v120 = v174.m256i_i64[1];
        v121 = v174.m256i_i64[0];
        if ( v174.m256i_i64[0] != -1 )
        {
          v63 = v174.m256i_i64[2];
          v61 = v187;
          v62 = v173;
          v64 = v189;
          v65 = v180;
          v66 = v184;
          goto LABEL_177;
        }
        v12 = (_QWORD *)v174.m256i_i64[1];
      }
      else
      {
        v61 = sub_7FF6D85C90A0(3, &stru_7FF6D861D568);
        v12 = (_QWORD *)v61;
      }
LABEL_196:
      v121 = -1;
      v63 = v187;
      if ( v189 > 0 )
        v61 = sub_7FF6D85C3510(v187);
      v120 = (__int64)v12;
LABEL_177:
      ++v161;
      v165.m256i_i64[0] = v121;
      v165.m256i_i64[1] = v120;
      v165.m256i_i64[2] = v63;
      v165.m256i_i64[3] = v64;
      v166.m128i_i64[0] = v61;
      v166.m128i_i64[1] = v65;
      LOBYTE(v167) = v62;
      BYTE1(v167) = (_BYTE)v12;
      BYTE2(v167) = v66;
      v122 = (__int64 *)sub_7FF6D7EE4C00(v158);
      v176.m128i_i64[0] = v167;
      v175 = v166;
      v174 = v165;
      v176.m128i_i64[1] = (__int64)v122;
      v123 = 0x100002600LL;
      if ( v165.m256i_i64[0] == -1 )
      {
        v187 = v174.m256i_i64[1];
        v124 = -1;
        if ( v122 != nullptr )
        {
          v189 = (__int64)v122;
          sub_7FF6D7E895C0(v122);
          sub_7FF6D85C3510(v189);
        }
        v189 = v187;
      }
      else
      {
        v189 = (__int64)v122;
        if ( v122 != nullptr )
        {
          sub_7FF6D7E891E0(&v174);
          v124 = -1;
        }
        else
        {
          v124 = v165.m256i_i64[0];
          v189 = v174.m256i_i64[1];
          v150 = *(__m128i *)&v174.m256i_u64[2];
          v151[0] = v175;
          v151[1].m128i_i64[0] = v176.m128i_i64[0];
        }
      }
      if ( v124 != -1 )
      {
        qmemcpy(v153, v151, 24);
        *(__m128i *)&v152.m256i_u64[2] = v150;
        v152.m256i_i64[0] = v124;
        v152.m256i_i64[1] = v189;
        v155 = v150;
        qmemcpy(v156, v151, sizeof(v156));
        v154.m128i_i64[0] = v124;
        v154.m128i_i64[1] = v189;
        if ( v160[1] >= v160[0] )
        {
LABEL_224:
          v45 = v124;
          v44 = v189;
          if ( v158[0] == 0 )
          {
LABEL_57:
            if ( v45 != -1 )
            {
              qmemcpy(v160, v153, sizeof(v160));
              *(__m128i *)&v158[1] = *(__m128i *)&v152.m256i_u64[1];
              v159 = (__int64 (__fastcall *)())v152.m256i_i64[3];
              v158[0] = v45;
              v46 = v152.m256i_u64[2];
              if ( v152.m256i_i64[2] > 0xC350uLL )
              {
                v165.m256i_i64[0] = v152.m256i_i64[2];
                v174.m256i_i64[0] = (__int64)&v165;
                v174.m256i_i64[1] = (__int64)sub_7FF6D8427960;
                v174.m256i_i64[2] = (__int64)&unk_7FF6D861EA50;
                v174.m256i_i64[3] = (__int64)sub_7FF6D8427960;
                v182 = 1;
                sub_7FF6D7F03E30(&v154, &unk_7FF6D861EA58, &v174);
                *(__m128i *)&v165.m256i_u64[1] = v154;
                v165.m256i_i64[3] = v155.m128i_i64[0];
LABEL_69:
                v165.m256i_i64[0] = 1;
                sub_7FF6D7E891E0(v158);
                v7 = v168;
                goto LABEL_26;
              }
              v48 = 203;
              if ( LOBYTE(v160[2]) != 0 )
                v48 = BYTE1(v160[2]);
              LODWORD(v180) = v48;
              LOBYTE(v184) = BYTE2(v160[2]);
              v134 = (__int64)v159;
              v139 = v45;
              if ( v159 == (__int64 (__fastcall *)())-1LL )
              {
                LODWORD(v189) = 0;
                v57 = 0;
                v58 = 0;
                v59 = 0;
                LODWORD(v187) = 0;
                v60 = 0;
                v51 = 0;
                LOBYTE(v50) = 0;
                LOBYTE(v49) = 0;
              }
              else
              {
                v182 = 1;
                sub_7FF6D7EC50E0(&v174, v160[0], v160[1]);
                LOBYTE(v49) = v174.m256i_i8[8];
                LOBYTE(v50) = v174.m256i_i8[9];
                v51 = v174.m256i_u8[10];
                LODWORD(v187) = v174.m256i_u8[12];
                LODWORD(v173) = v174.m256i_u8[13];
                LODWORD(v189) = v174.m256i_u8[16];
                if ( v174.m256i_i64[0] != -1 )
                {
                  v165.m256i_i32[7] = v174.m256i_i32[5];
                  *(__int32 *)((char *)&v165.m256i_i32[6] + 1) = *(__int32 *)((char *)&v174.m256i_i32[4] + 1);
                  v165.m256i_i64[1] = v174.m256i_i64[0];
                  v165.m256i_i32[4] = v174.m256i_i32[2];
                  v165.m256i_i8[20] = v187;
                  v165.m256i_i8[21] = v173;
                  v165.m256i_i16[11] = v174.m256i_i16[7];
                  v165.m256i_i8[24] = v189;
                  goto LABEL_69;
                }
                v60 = v174.m256i_u8[11];
                v57 = v174.m256i_u8[15];
                v58 = v174.m256i_u8[14];
                v59 = v173;
              }
              v49 = (unsigned __int8)v49;
              if ( (v184 & 1) != 0 )
                v49 = 1;
              if ( (v2 & 1) != 0 )
                v49 = 1;
              LODWORD(v170) = v49;
              v50 = (unsigned __int8)v50;
              if ( (v3 & 1) != 0 )
                v50 = 1;
              LODWORD(v169) = v50;
              v70 = v51;
              if ( (v4 & 1) != 0 )
                v70 = 1;
              LODWORD(v171) = v70;
              v71 = (unsigned __int8)v187;
              if ( (v6 & 1) != 0 )
                v71 = 1;
              LODWORD(v163) = v71;
              v72 = v59;
              if ( (v164 & 1) != 0 )
                v72 = 1;
              LODWORD(v157) = v72;
              v73 = v58;
              if ( (v185 & 1) != 0 )
                v73 = 1;
              LODWORD(v145) = v73;
              v74 = v57;
              if ( (v179 & 1) != 0 )
                v74 = 1;
              LODWORD(v149) = v74;
              v75 = (unsigned __int8)v189;
              if ( (v186 & 1) != 0 )
                v75 = 1;
              LODWORD(v146) = v75;
              v76 = v60;
              if ( (v5 & 1) != 0 )
                v76 = 1;
              v138 = v76;
              v77 = 1024;
              if ( v46 < 0x400 )
                v77 = v46;
              if ( v46 != 0 )
              {
                v78 = sub_7FF6D85B2420(3LL * (unsigned int)(32 * v77), 8);
                if ( v78 == 0 )
                {
                  v182 = 1;
                  sub_7FF6D85C90FD(8, 3LL * (unsigned int)(32 * v77));
                }
                v79 = v78;
              }
              else
              {
                v79 = 8;
                v77 = 0;
              }
              v150.m128i_i64[0] = v77;
              v150.m128i_i64[1] = v79;
              v151[0].m128i_i64[0] = 0;
              v80 = 8 * v46;
              v165.m256i_i64[0] = v158[1];
              v165.m256i_i64[2] = v139;
              v173 = v158[1] + 9 * v80;
              v165.m256i_i64[3] = v173;
              v81 = 9 * v80 - 72;
              v82 = (_QWORD *)(v158[1] + 128LL);
              v83 = 0;
              v137 = v158[1];
              for ( i = (__int64 *)v158[1]; ; i = v85 )
              {
                if ( i == (__int64 *)v173 )
                {
LABEL_146:
                  if ( v139 != 0 )
                    sub_7FF6D85C3510(v137);
                  *(__m128i *)&v165.m256i_u64[1] = v150;
                  v165.m256i_i64[3] = v151[0].m128i_i64[0];
                  v165.m256i_i64[0] = 0;
                  v7 = v168;
                  if ( v134 > 0 )
                    sub_7FF6D85C3510(v160[0]);
                  goto LABEL_26;
                }
                v85 = i + 9;
                v165.m256i_i64[1] = (__int64)(i + 9);
                v186 = *i;
                if ( v186 == -2 )
                {
                  if ( (__int64 *)v173 != v85 )
                  {
                    v98 = v81 / 0x48;
                    do
                    {
                      if ( (__int64)*(v82 - 7) > 0 )
                        sub_7FF6D85C3510(*(v82 - 6));
                      if ( (__int64)*(v82 - 4) > 0 )
                        sub_7FF6D85C3510(*(v82 - 3));
                      v99 = *(v82 - 1);
                      if ( v99 != -1 && v99 != 0 )
                        sub_7FF6D85C3510(*v82);
                      v82 += 9;
                      --v98;
                    }
                    while ( v98 != 0 );
                  }
                  goto LABEL_146;
                }
                v189 = i[1];
                v86 = i[2];
                v185 = i[3];
                v164 = i[4];
                v87 = i[5];
                v179 = i[6];
                v88 = i[7];
                v89 = i[8];
                v188 = 1;
                v187 = v88;
                sub_7FF6D7E97AC0((unsigned __int64 *)&v152, v88, v89);
                if ( v152.m256i_i64[0] == -1 )
                  break;
                v184 = v81;
                v91 = v152.m256i_i64[2];
                v90 = v152.m256i_i64[1];
                if ( v152.m256i_i64[2] == v152.m256i_i64[0] )
                {
                  if ( v152.m256i_i64[0] != 0 )
                  {
                    v92 = (_QWORD *)v152.m256i_i64[1];
                    v91 = v152.m256i_i64[0];
                    if ( (v152.m256i_i8[8] & 1) != 0 )
                    {
                      v93 = off_7FF6D863BB78;
                    }
                    else
                    {
                      v92 = (_QWORD *)(v152.m256i_i64[1] | 1);
                      v93 = off_7FF6D863BB50;
                    }
                  }
                  else
                  {
                    v90 = 1;
                    v91 = 0;
                    v92 = nullptr;
                    v93 = off_7FF6D8630810;
                  }
                }
                else
                {
                  v142 = v152.m256i_i64[1];
                  v162 = v152.m256i_i64[0];
                  v92 = (_QWORD *)sub_7FF6D85B2420(24, 8);
                  if ( v92 == nullptr )
                    sub_7FF6D85C9220(8, 24);
                  v90 = v142;
                  *v92 = v142;
                  v92[1] = v162;
                  v92[2] = 1;
                  v93 = off_7FF6D8630A98;
                }
                v176.m128i_i64[0] = (__int64)v93;
                v176.m128i_i64[1] = v90;
                *(_QWORD *)&v177 = v91;
                *((_QWORD *)&v177 + 1) = v92;
                BYTE9(v178) = v180;
                LOBYTE(v178) = v170;
                BYTE1(v178) = v169;
                BYTE2(v178) = v171;
                BYTE3(v178) = v138;
                BYTE4(v178) = v163;
                BYTE5(v178) = v157;
                BYTE6(v178) = v145;
                BYTE7(v178) = v149;
                BYTE8(v178) = v146;
                v174.m256i_i64[0] = v186;
                v174.m256i_i64[1] = v189;
                v174.m256i_i64[2] = v86;
                v174.m256i_i64[3] = v185;
                v175.m128i_i64[0] = v164;
                v175.m128i_i64[1] = v87;
                v81 = v184;
                if ( v83 == v150.m128i_i64[0] )
                  goto LABEL_133;
LABEL_134:
                v94 = 96 * v83;
                *(_OWORD *)(v79 + v94 + 80) = v178;
                *(_OWORD *)(v79 + v94 + 64) = v177;
                v95 = *(__m128i *)v174.m256i_i8;
                v96 = *(__m128i *)&v174.m256i_u64[2];
                v97 = v175;
                *(__m128i *)(v79 + v94 + 48) = v176;
                *(__m128i *)(v79 + v94 + 32) = v97;
                *(__m128i *)(v79 + v94 + 16) = v96;
                *(__m128i *)(v79 + v94) = v95;
                v151[0].m128i_i64[0] = ++v83;
                if ( v179 - 1 <= 0xFFFFFFFFFFFFFFFDuLL )
                  sub_7FF6D85C3510(v187);
                v81 -= 72LL;
                v82 += 9;
              }
              v135 = *(__m128i *)&v152.m256i_u64[1];
              v147.m128i_i64[0] = (__int64)&v135;
              v147.m128i_i64[1] = (__int64)sub_7FF6D835E9B0;
              sub_7FF6D7F03E30(&v154, &unk_7FF6D861EA3F, &v147);
              v175.m128i_i64[0] = v186;
              v175.m128i_i64[1] = v189;
              v176.m128i_i64[0] = v86;
              v176.m128i_i64[1] = v185;
              *(_QWORD *)&v177 = v164;
              *((_QWORD *)&v177 + 1) = v87;
              v174.m256i_i64[3] = v155.m128i_i64[0];
              *(__m128i *)&v174.m256i_u64[1] = v154;
              v174.m256i_i64[0] = -2;
              if ( v83 != v150.m128i_i64[0] )
                goto LABEL_134;
LABEL_133:
              sub_7FF6D85C8000(&v150);
              v79 = v150.m128i_i64[1];
              goto LABEL_134;
            }
LABEL_227:
            v165.m256i_i64[0] = v44;
            v158[0] = &v165;
            v158[1] = sub_7FF6D857F4C0;
            sub_7FF6D7F03E30(&v174, &unk_7FF6D861DFAC, v158);
            qmemcpy(v158, &v174, sizeof(v158));
            v186 = v165.m256i_i64[0];
            sub_7FF6D7E895C0((__int64 *)v165.m256i_i64[0]);
            sub_7FF6D85C3510(v186);
            v135 = *(__m128i *)v158;
            qmemcpy(v144, v158, 24);
            qmemcpy(&v165.m256i_u64[1], v158, 24);
            goto LABEL_3;
          }
        }
        else
        {
          v127 = (__PAIR128__(v160[1], (unsigned __int64)v159) + __PAIR128__(1, 0)) >> 64;
          while ( 1 )
          {
            v128 = *((unsigned __int8 *)v159 + v127 - 1);
            if ( v128 > 0x20 || !_bittest64(&v123, (unsigned __int8)v128) )
              break;
            v160[1] = v127;
            v129 = v127 - v160[0] + 1;
            ++v127;
            if ( v129 == 1 )
              goto LABEL_224;
          }
          v174.m256i_i64[0] = 22;
          v44 = sub_7FF6D85C7670(v158, &v174);
          v152.m256i_i64[1] = v44;
          v152.m256i_i64[0] = -1;
          sub_7FF6D7E891E0(&v154);
          v45 = -1;
          if ( v158[0] == 0 )
            goto LABEL_227;
        }
LABEL_56:
        sub_7FF6D85C3510(v158[1]);
        goto LABEL_57;
      }
      goto LABEL_228;
    }
LABEL_195:
    v12 = (_QWORD *)v174.m256i_i64[1];
    goto LABEL_196;
  }
LABEL_21:
  v7 = v168;
  v17 = *(_QWORD *)(v168 + 104);
  if ( v17 == 0 || *(_QWORD *)(v168 + 112) <= 0xBu )
  {
    v18 = (void *)sub_7FF6D85B2420(22, 1);
    if ( v18 == nullptr )
    {
      v190 = 1;
      sub_7FF6D85C90FD(1, 22);
    }
    qmemcpy(v18, "MDB1: truncated header", 22);
    v165.m256i_i64[1] = 22;
    v165.m256i_i64[2] = (__int64)v18;
    v165.m256i_i64[3] = 22;
LABEL_25:
    v165.m256i_i64[0] = 1;
    goto LABEL_26;
  }
  if ( *(_DWORD *)v17 != 826426445 )
  {
    v37 = (void *)sub_7FF6D85B2420(99, 1);
    if ( v37 == nullptr )
    {
      v190 = 1;
      sub_7FF6D85C90FD(1, 99);
    }
    qmemcpy(
      v37,
      "MDB1: bad magic (expected an MDB1 batch body; send Content-Type: application/json for a JSON batch)",
      99);
    v165.m256i_i64[1] = 99;
    v165.m256i_i64[2] = (__int64)v37;
    v165.m256i_i64[3] = 99;
    goto LABEL_25;
  }
  v133 = *(_BYTE *)(v17 + 4);
  if ( v133 != 1 )
  {
    v174.m256i_i64[0] = (__int64)&v133;
    v174.m256i_i64[1] = (__int64)sub_7FF6D8421F10;
    v174.m256i_i64[2] = (__int64)&unk_7FF6D8621EF8;
    v174.m256i_i64[3] = (__int64)sub_7FF6D8421F10;
    v190 = 1;
    sub_7FF6D7F03E30(&v165.m256i_u64[1], &unk_7FF6D861EB7C, &v174);
    goto LABEL_3;
  }
  v32 = *(_BYTE *)(v17 + 5);
  v33 = *(_BYTE *)(v17 + 6);
  v130 = v33;
  if ( (v33 & 0xF6) != 0 )
  {
    v174.m256i_i64[0] = (__int64)&v130;
    v174.m256i_i64[1] = (__int64)sub_7FF6D8422150;
    v190 = 1;
    sub_7FF6D7F03E30(&v165.m256i_u64[1], &unk_7FF6D861EB54, &v174);
    goto LABEL_3;
  }
  if ( *(_BYTE *)(v17 + 7) != 0 )
  {
    v47 = (void *)sub_7FF6D85B2420(38, 1);
    if ( v47 == nullptr )
    {
      v190 = 1;
      sub_7FF6D85C90FD(1, 38);
    }
    qmemcpy(v47, "MDB1: reserved byte must be zero in v1", 38);
    v165.m256i_i64[1] = 38;
    v165.m256i_i64[2] = (__int64)v47;
    v165.m256i_i64[3] = 38;
    goto LABEL_25;
  }
  v52 = v33 & 1;
  v53 = v33 >> 3;
  v54 = v52;
  if ( (v2 & 1) != 0 )
    v54 = 1;
  v55 = v53;
  if ( (v5 & 1) != 0 )
    v55 = 1;
  v56 = *(unsigned int *)(v17 + 8);
  v132[0] = v56;
  if ( v56 > 0xC350 )
  {
    v174.m256i_i64[0] = (__int64)v132;
    v174.m256i_i64[1] = (__int64)sub_7FF6D8427960;
    v174.m256i_i64[2] = (__int64)&unk_7FF6D861EA50;
    v174.m256i_i64[3] = (__int64)sub_7FF6D8427960;
    v190 = 1;
    sub_7FF6D7F03E30(&v165.m256i_u64[1], &unk_7FF6D861EB0A, &v174);
    goto LABEL_3;
  }
  LODWORD(v187) = v54;
  v68 = 1024;
  if ( v56 < 0x400 )
    v68 = v56;
  if ( v56 != 0 )
  {
    v69 = sub_7FF6D85B2420(3LL * (unsigned int)(32 * v68), 8);
    if ( v69 == 0 )
    {
      v190 = 1;
      sub_7FF6D85C90FD(8, 3LL * (unsigned int)(32 * v68));
    }
  }
  else
  {
    v69 = 8;
    v68 = 0;
  }
  v147.m128i_i64[0] = v68;
  v147.m128i_i64[1] = v69;
  v148 = 0;
  v100 = v168;
  v101 = v168 + 120;
  v102 = 12;
  v103 = 0;
  v189 = 0;
  if ( v132[0] != 0 )
  {
    while ( 1 )
    {
      v104 = *(_QWORD *)(v100 + 112);
      v105 = v102 + 4;
      if ( v102 >= 0xFFFFFFFFFFFFFFFCuLL || v102 + 4 > v104 )
      {
        sub_7FF6D7EA7140(&v174);
LABEL_173:
        *(__int64 *)((char *)&v165.m256i_i64[2] + 4) = *(__int64 *)((char *)&v174.m256i_i64[1] + 4);
        v165.m256i_i32[7] = v174.m256i_i32[5];
        v165.m256i_i64[1] = v174.m256i_i64[0];
        v165.m256i_i32[4] = v174.m256i_i32[2];
        goto LABEL_183;
      }
      v184 = v103;
      v106 = *(_QWORD *)(v100 + 104);
      v107 = *(unsigned int *)(v106 + v102);
      v140 = (_QWORD *)v107;
      if ( v107 > 0x1000 )
      {
        v174.m256i_i64[0] = (__int64)&v140;
        v174.m256i_i64[1] = (__int64)sub_7FF6D8427960;
        v174.m256i_i64[2] = (__int64)&unk_7FF6D861EAE0;
        v174.m256i_i64[3] = (__int64)sub_7FF6D8427960;
        sub_7FF6D7F03E30(&v150, &unk_7FF6D861EAE8, &v174);
        *(__m128i *)&v165.m256i_u64[1] = v150;
        v125 = v151[0].m128i_i64[0];
        goto LABEL_182;
      }
      v108 = v107 + v105;
      if ( __CFADD__(v107, v105) || v107 + v105 > v104 )
      {
        sub_7FF6D7EA7020(&v174);
        goto LABEL_181;
      }
      v173 = v101;
      v109 = v55;
      v110 = v108 + 4;
      if ( v108 >= 0xFFFFFFFFFFFFFFFCuLL || v108 + 4 > v104 )
      {
        sub_7FF6D7EA7080(&v174);
        goto LABEL_173;
      }
      v111 = *(unsigned int *)(v106 + v108);
      v144[0] = v111;
      if ( v111 > 0x1000000 )
      {
        v174.m256i_i64[0] = (__int64)v144;
        v174.m256i_i64[1] = (__int64)sub_7FF6D8427960;
        v174.m256i_i64[2] = (__int64)&unk_7FF6D861EAB0;
        v174.m256i_i64[3] = (__int64)sub_7FF6D8427960;
        sub_7FF6D7F03E30(&v152, &unk_7FF6D861EAB8, &v174);
        *(__m128i *)&v165.m256i_u64[1] = *(__m128i *)v152.m256i_i8;
        v125 = v152.m256i_i64[2];
        goto LABEL_182;
      }
      v169 = v69;
      v170 = v111;
      v180 = v111 + v110;
      if ( __CFADD__(v111, v110) || v111 + v110 > v104 )
        break;
      sub_7FF6D841AC20(&v174, v105 + v106, v107);
      if ( (v174.m256i_i8[0] | (v174.m256i_i64[2] == 0)) != 0 )
      {
        v171 = -1;
      }
      else
      {
        v171 = v174.m256i_i64[2];
        if ( v174.m256i_i64[2] < 0 )
        {
          v112 = 0;
          goto LABEL_207;
        }
        v157 = v174.m256i_i64[1];
        v112 = 1;
        v163 = sub_7FF6D85B2420(v171, 1);
        if ( v163 == 0 )
        {
          v163 = v171;
LABEL_207:
          sub_7FF6D85C90FD(v112, v163);
        }
        sub_7FF6D85C520B(v163, v157, v171);
        v104 = *(_QWORD *)(v168 + 112);
        v157 = v171;
      }
      v135.m128i_i64[0] = v104;
      v165.m256i_i64[0] = v180;
      if ( v180 > v104 )
      {
        v158[0] = &v165;
        v158[1] = sub_7FF6D7EF0FE0;
        v158[2] = &v135;
        v159 = sub_7FF6D7EF0FE0;
        v183 = 1;
        sub_7FF6D85F47E0(&unk_7FF6D863D030, v158, &stru_7FF6D863D058);
      }
      if ( (_DWORD)v170 != 0 )
      {
        v113 = *(_QWORD *)(v168 + 104);
        v114 = **(void (__rust ***)(_QWORD *, __int64, __int64, unsigned __int64))(v168 + 96);
        v183 = 1;
        v114(v158, v173, v113, v104);
        v158[1] += v110;
      }
      else
      {
        v158[1] = *(_QWORD *)(v168 + 104) + v110;
        v159 = nullptr;
        v158[0] = off_7FF6D861C688;
      }
      v158[2] = v170;
      v176 = *(__m128i *)v158;
      v177 = __PAIR128__((unsigned __int64)v159, v170);
      BYTE9(v178) = v32;
      LOBYTE(v178) = v187;
      BYTE1(v178) = v3;
      BYTE2(v178) = v4;
      v55 = v109;
      BYTE3(v178) = v109;
      BYTE4(v178) = v6;
      BYTE5(v178) = v164;
      BYTE6(v178) = v185;
      BYTE7(v178) = v179;
      BYTE8(v178) = v186;
      v174.m256i_i64[0] = -1;
      v174.m256i_i64[3] = v171;
      v175.m128i_i64[0] = v163;
      v175.m128i_i64[1] = v157;
      v115 = v189;
      if ( v189 == v147.m128i_i64[0] )
      {
        sub_7FF6D85C8000(&v147);
        v169 = v147.m128i_i64[1];
        v55 = v109;
        v115 = v189;
      }
      v103 = v184 + 1;
      v116 = 96 * v115;
      v69 = v169;
      *(_OWORD *)(v169 + v116 + 80) = v178;
      *(_OWORD *)(v69 + v116 + 64) = v177;
      v117 = *(__m128i *)v174.m256i_i8;
      v118 = *(__m128i *)&v174.m256i_u64[2];
      v119 = v175;
      *(__m128i *)(v69 + v116 + 48) = v176;
      *(__m128i *)(v69 + v116 + 32) = v119;
      *(__m128i *)(v69 + v116 + 16) = v118;
      *(__m128i *)(v69 + v116) = v117;
      v148 = v115 + 1;
      v100 = v168;
      v101 = v173;
      v102 = v180;
      v189 = v115 + 1;
      if ( v103 >= v132[0] )
        goto LABEL_170;
    }
    sub_7FF6D7EA70E0(&v174);
LABEL_181:
    v125 = v174.m256i_i64[2];
    *(__m128i *)&v165.m256i_u64[1] = *(__m128i *)v174.m256i_i8;
  }
  else
  {
LABEL_170:
    if ( *(_QWORD *)(v100 + 112) == v102 )
    {
      v165.m256i_i64[3] = v148;
      *(__m128i *)&v165.m256i_u64[1] = v147;
      v165.m256i_i64[0] = 0;
      v7 = v168;
      goto LABEL_26;
    }
    v158[0] = *(_QWORD *)(v100 + 112) - v102;
    v174.m256i_i64[0] = (__int64)v158;
    v174.m256i_i64[1] = (__int64)sub_7FF6D8427960;
    v174.m256i_i64[2] = (__int64)v132;
    v174.m256i_i64[3] = (__int64)sub_7FF6D8427960;
    sub_7FF6D7F03E30(&v154, &unk_7FF6D861EA83, &v174);
    *(__m128i *)&v165.m256i_u64[1] = v154;
    v125 = v155.m128i_i64[0];
  }
LABEL_182:
  v165.m256i_i64[3] = v125;
LABEL_183:
  v165.m256i_i64[0] = 1;
  v190 = 1;
  sub_7FF6D7E7F190(&v147);
  v7 = v168;
LABEL_26:
  v19 = *(_OWORD *)&v165.m256i_u64[2];
  if ( v165.m256i_i32[0] != 1 )
  {
    v164 = v165.m256i_u64[3];
    v149 = v165.m256i_i64[2];
    v146 = v165.m256i_i64[1];
    v22 = *(__m128i *)(v7 + 112);
    *(__m128i *)v174.m256i_i8 = *(__m128i *)(v7 + 96);
    *(__m128i *)&v174.m256i_u64[2] = v22;
    v23 = *(void (__rust **)(unsigned __int64 *, __int64, __int64))(v174.m256i_i64[0] + 32);
    v181 = 1;
    v23(&v174.m256i_u64[3], v174.m256i_i64[1], v22.m128i_i64[0]);
    v24 = v164;
    v25 = 112 * v164;
    if ( v164 > 0x124924924924924LL )
    {
      v26 = 0;
      goto LABEL_30;
    }
    v134 = 112 * v164;
    if ( v164 == 0 )
    {
      v28 = 8;
      v30 = v149;
      v31 = v146;
      goto LABEL_45;
    }
    v26 = 8;
    v27 = sub_7FF6D85B2420(112 * v164, 8);
    if ( v27 == 0 )
    {
LABEL_30:
      v172 = 1;
      sub_7FF6D85C90FD(v26, v25);
    }
    v28 = v27;
    if ( v24 >= 4 )
    {
      v29 = 0;
      v34 = (_QWORD *)v27;
      v30 = v149;
      v31 = v146;
      do
      {
        *v34 = -2;
        v34[14] = -2;
        v34[28] = -2;
        v29 += 4;
        v34[42] = -2;
        v34 += 56;
      }
      while ( (v24 & 0x1FFFFFFFFFFFFFCLL) != v29 );
      if ( (v24 & 3) == 0 )
      {
LABEL_45:
        v135.m128i_i64[0] = v24;
        v135.m128i_i64[1] = v28;
        v136 = v24;
        v147.m128i_i64[0] = 0;
        v147.m128i_i64[1] = 8;
        v148 = 0;
        v165.m256i_i64[0] = v30;
        v165.m256i_i64[2] = v31;
        v165.m256i_i64[3] = v30 + 96 * v24;
        v145 = v28;
        if ( v24 != 0 )
        {
          v179 = v30 + 96 * v24;
          JUMPOUT(0x7FF6D7E9BC45LL);
        }
        JUMPOUT(0x7FF6D7E9BE59LL);
      }
    }
    else
    {
      v29 = 0;
      v30 = v149;
      v31 = v146;
    }
    v35 = 112 * v29 + v27;
    v36 = 0;
    do
    {
      *(_QWORD *)(v35 + v36) = -2;
      v36 += 112;
    }
    while ( 112 * (v24 & 3) != v36 );
    goto LABEL_45;
  }
  v20 = v131;
  *(_QWORD *)(v131 + 8) = v165.m256i_i64[1];
  *(_OWORD *)(v20 + 16) = v19;
  *(_QWORD *)v20 = -1;
  sub_7FF6D7E8B760((_QWORD *)v7);
  return (*(__int64 (__rust **)(__int64, _QWORD, _QWORD))(*(_QWORD *)(v168 + 96) + 32LL))(
           v168 + 120,
           *(_QWORD *)(v168 + 104),
           *(_QWORD *)(v168 + 112));
}



/* ===== sub_7FF6D7EC5CE0  0x7FF6D7EC5CE0  size=3263 ===== */
__int64 __rust sub_7FF6D7EC5CE0(__int64 a1, __int64 a2)
{
  __int64 result; // rax
  int v4; // edx
  __int64 v5; // rax
  int v6; // ecx
  unsigned __int8 *v7; // r14
  __int64 v8; // rax
  unsigned __int8 *v9; // rdi
  __int64 v10; // r13
  __int64 v11; // rcx
  __int64 v12; // rdx
  char *v13; // rsi
  char v14; // r15
  __int64 v15; // rbx
  __int64 v16; // rdi
  unsigned __int64 v17; // r12
  __int64 v18; // rax
  int v19; // r8d
  int v20; // r10d
  int v21; // eax
  _BYTE *v22; // rsi
  __int64 v23; // r12
  unsigned __int64 v24; // r15
  __int64 v25; // rax
  __int64 v26; // rbx
  unsigned __int64 v27; // rax
  _BYTE *v28; // rcx
  __int64 v29; // rdx
  __int64 v30; // r8
  __m128i v31; // xmm2
  __m128i v32; // xmm3
  __m128i v33; // xmm4
  __m128i v34; // xmm2
  unsigned __int64 v35; // r8
  __m128i v36; // xmm0
  __m128i v37; // xmm1
  __int64 v38; // r12
  unsigned __int64 v39; // r15
  __int64 v40; // rax
  __int64 v41; // rsi
  int v42; // edx
  unsigned __int64 v43; // rax
  __int64 v44; // r12
  __int64 v45; // rcx
  __m128i v46; // xmm2
  __m128i v47; // xmm3
  __m128i v48; // xmm4
  __m128i v49; // xmm2
  unsigned __int64 v50; // rcx
  __m128i v51; // xmm0
  __m128i v52; // xmm1
  int v53; // ecx
  __int64 v54; // r15
  int v55; // eax
  int v56; // eax
  __int64 v57; // rcx
  __int64 v58; // r8
  unsigned __int64 v59; // rax
  __int64 v60; // rcx
  __int64 v61; // r8
  __int64 v62; // rdx
  unsigned __int64 v63; // rax
  unsigned int v64; // r9d
  __int64 v65; // rcx
  bool v66; // zf
  __int64 v67; // rax
  __int64 v68; // r8
  __int64 v69; // r9
  __int64 v70; // rax
  unsigned __int64 v71; // kr00_8
  __int64 v72; // r10
  bool v73; // cf
  int v74; // eax
  int v75; // eax
  int v76; // ecx
  __int64 v77; // rcx
  unsigned __int64 v78; // r8
  __int64 v79; // rsi
  unsigned __int8 v80; // bl
  unsigned __int64 v81; // rax
  unsigned __int64 v82; // rax
  unsigned __int64 v83; // rsi
  __int64 v84; // rdi
  unsigned __int8 v85; // al
  unsigned __int64 v86; // rax
  _QWORD v87[2]; // [rsp+28h] [rbp-58h] BYREF
  unsigned __int8 *v88; // [rsp+38h] [rbp-48h]
  __int64 v89; // [rsp+40h] [rbp-40h]
  __int64 v90; // [rsp+48h] [rbp-38h]
  _QWORD *v91; // [rsp+50h] [rbp-30h] BYREF
  __int64 (__fastcall *v92)(); // [rsp+58h] [rbp-28h]
  __int64 v93; // [rsp+60h] [rbp-20h]
  unsigned __int8 *v94; // [rsp+68h] [rbp-18h]
  __int64 v95; // [rsp+70h] [rbp-10h]
  __int64 v96; // [rsp+78h] [rbp-8h]
  __int64 v97; // [rsp+80h] [rbp+0h]
  __int64 v98; // [rsp+88h] [rbp+8h]
  __int64 v99; // [rsp+90h] [rbp+10h]
  __int64 v100; // [rsp+98h] [rbp+18h] BYREF
  unsigned __int64 v101; // [rsp+A0h] [rbp+20h]
  __int64 v102; // [rsp+A8h] [rbp+28h]
  unsigned __int64 v103; // [rsp+B0h] [rbp+30h]
  __int64 v104; // [rsp+B8h] [rbp+38h]
  char v105; // [rsp+C0h] [rbp+40h]
  int v106; // [rsp+CCh] [rbp+4Ch]
  __int64 v107; // [rsp+D0h] [rbp+50h]
  int v108; // [rsp+DCh] [rbp+5Ch]
  __int64 v109; // [rsp+E0h] [rbp+60h]
  __int64 (__fastcall *v110)(); // [rsp+E8h] [rbp+68h]
  char v111; // [rsp+F6h] [rbp+76h]
  unsigned __int8 v112; // [rsp+F7h] [rbp+77h]
  __int64 v113; // [rsp+F8h] [rbp+78h]
  _2__QWORDs v114; // 0:rax.16
  _2__QWORDs v115; // 0:rax.16
  _2__QWORDs v116; // 0:rax.16

  v113 = -2;
  result = (__int64)sub_7FF6D7E73C20(a2, (__int64)"x-decompile-style", 0x11u);
  if ( result == 0 )
  {
    *(_QWORD *)(a1 + 8) = 0;
    *(_DWORD *)(a1 + 24) = 33620224;
LABEL_119:
    v79 = 0;
    goto LABEL_122;
  }
  v94 = *(unsigned __int8 **)(result + 8);
  v99 = *(_QWORD *)(result + 16);
  if ( v99 == 0 )
  {
LABEL_6:
    v89 = a1;
    v7 = v94;
    v8 = v99;
    v9 = &v94[v99];
    LOBYTE(v8) = 1;
    v97 = v8;
    v111 = 2;
    v114._0 = 0;
    v112 = 2;
    v10 = 0;
    v11 = 0;
    v98 = 0;
    LOBYTE(v4) = 1;
    v108 = v4;
    v106 = 0;
    v88 = &v94[v99];
LABEL_7:
    v12 = v10;
    v13 = (char *)v7;
    v96 = v11;
    v95 = v114._0;
    v14 = v114._0;
    while ( (v14 & 1) == 0 )
    {
      v14 = 1;
      if ( v13 == (char *)v9 )
      {
        LOBYTE(v114._0) = 1;
        v95 = v114._0;
        v15 = v12;
      }
      else
      {
        do
        {
          v18 = (unsigned __int8)*v13;
          if ( *v13 < 0 )
          {
            v19 = v18 & 0x1F;
            v20 = v13[1] & 0x3F;
            if ( (unsigned __int8)v18 <= 0xDFu )
            {
              v7 = (unsigned __int8 *)(v13 + 2);
              v18 = v20 | (unsigned int)(v19 << 6);
            }
            else
            {
              v21 = (v20 << 6) | v13[2] & 0x3F;
              if ( (unsigned __int8)*v13 < 0xF0u )
              {
                v7 = (unsigned __int8 *)(v13 + 3);
                v18 = (v19 << 12) | (unsigned int)v21;
              }
              else
              {
                v7 = (unsigned __int8 *)(v13 + 4);
                v18 = ((v19 & 7) << 18) | (v21 << 6) | v13[3] & 0x3Fu;
              }
            }
          }
          else
          {
            v7 = (unsigned __int8 *)(v13 + 1);
          }
          v10 = v12 + v7 - (unsigned __int8 *)v13;
          if ( (_DWORD)v18 == 59 || (_DWORD)v18 == 44 )
          {
            v96 = v12 + v7 - (unsigned __int8 *)v13;
            v15 = v96;
            v13 = (char *)v7;
            v16 = v10;
            v14 = 0;
            goto LABEL_9;
          }
          v13 = (char *)v7;
          v12 = v10;
        }
        while ( v7 != v9 );
        LOBYTE(v18) = 1;
        v95 = v18;
        v15 = v10;
        v13 = (char *)v7;
      }
      v16 = v11;
      v12 = v99;
LABEL_9:
      v114 = start(&v94[v11], v12 - v11);
      v17 = v114._1;
      v12 = v15;
      v11 = v16;
      v9 = v88;
      if ( v17 != 0 )
      {
        v87[0] = v114._0;
        v87[1] = v17;
        v22 = (_BYTE *)v114._0;
        v100 = v114._0;
        v101 = v17;
        v102 = 0;
        v103 = v17;
        v105 = 1;
        v104 = 0x3D0000003DLL;
        sub_7FF6D7EFF1A0(&v91, &v100);
        if ( (_DWORD)v91 != 1 )
        {
          v91 = v87;
          v92 = sub_7FF6D8382F90;
          sub_7FF6D7F03E30(&v100, &unk_7FF6D861E410, &v91);
          v54 = v100;
          v80 = v101;
          result = v102;
          v83 = v101 >> 8;
          goto LABEL_128;
        }
        v91 = v22;
        v110 = v92;
        v115 = start(&v22[v93], v17 - v93);
        v107 = v115._1;
        if ( v115._1 != 0 )
        {
          v23 = v115._0;
          v24 = v115._1;
          v25 = sub_7FF6D85B2420(v115._1, 1);
          if ( v25 == 0 )
            sub_7FF6D85C90FD(1, v24);
          v26 = v25;
          sub_7FF6D85C520B(v25, v23, v24);
          if ( v24 < 8 )
          {
            v27 = 0;
            v28 = v22;
            v29 = (__int64)v110;
            goto LABEL_40;
          }
          v28 = v22;
          v29 = (__int64)v110;
          if ( v24 < 0x20 )
          {
            v27 = 0;
            goto LABEL_37;
          }
          v27 = v24 & 0xFFFFFFFFFFFFFFE0uLL;
          v30 = 0;
          do
          {
            v31 = _mm_add_epi8(*(__m128i *)(v26 + v30), (__m128i)xmmword_7FF6D861B690);
            v32 = _mm_add_epi8(*(__m128i *)(v26 + v30 + 16), (__m128i)xmmword_7FF6D861B690);
            v33 = _mm_and_si128(
                    _mm_cmpeq_epi8(_mm_min_epu8(v31, (__m128i)xmmword_7FF6D861B6A0), v31),
                    (__m128i)xmmword_7FF6D861B6B0);
            v34 = _mm_or_si128(
                    _mm_and_si128(
                      _mm_cmpeq_epi8(_mm_min_epu8(v32, (__m128i)xmmword_7FF6D861B6A0), v32),
                      (__m128i)xmmword_7FF6D861B6B0),
                    *(__m128i *)(v26 + v30 + 16));
            *(__m128i *)(v26 + v30) = _mm_or_si128(v33, *(__m128i *)(v26 + v30));
            *(__m128i *)(v26 + v30 + 16) = v34;
            v30 += 32;
          }
          while ( v27 != v30 );
          if ( v24 != v27 )
          {
            if ( (v24 & 0x18) != 0 )
            {
LABEL_37:
              v35 = v27;
              v27 = v24 & 0xFFFFFFFFFFFFFFF8uLL;
              do
              {
                v36 = _mm_loadl_epi64((const __m128i *)(v26 + v35));
                v37 = _mm_add_epi8(v36, (__m128i)xmmword_7FF6D861B850);
                *(_QWORD *)(v26 + v35) = _mm_or_si128(
                                           _mm_andnot_si128(
                                             _mm_cmpeq_epi8(_mm_max_epu8(v37, (__m128i)xmmword_7FF6D861B6F0), v37),
                                             (__m128i)xmmword_7FF6D861B700),
                                           v36).m128i_u64[0];
                v35 += 8LL;
              }
              while ( v27 != v35 );
              goto LABEL_41;
            }
            do
            {
LABEL_40:
              *(_BYTE *)(v26 + v27) |= 32 * ((unsigned __int8)(*(_BYTE *)(v26 + v27) - 65) < 0x1Au);
              ++v27;
LABEL_41:
              ;
            }
            while ( v24 != v27 );
          }
        }
        else
        {
          v26 = 1;
          v28 = v22;
          v29 = (__int64)v110;
        }
        v116 = start(v28, v29);
        if ( v116._1 != 0 )
        {
          v38 = v116._0;
          v39 = v116._1;
          v40 = sub_7FF6D85B2420(v116._1, 1);
          if ( v40 == 0 )
          {
            v109 = v26;
            sub_7FF6D85C90FD(1, v39);
          }
          v41 = v40;
          sub_7FF6D85C520B(v40, v38, v39);
          if ( v39 < 8 )
          {
            v43 = 0;
            v44 = v107;
            goto LABEL_57;
          }
          v44 = v107;
          if ( v39 < 0x20 )
          {
            v43 = 0;
            goto LABEL_54;
          }
          v43 = v39 & 0xFFFFFFFFFFFFFFE0uLL;
          v45 = 0;
          do
          {
            v46 = _mm_add_epi8(*(__m128i *)(v41 + v45), (__m128i)xmmword_7FF6D861B690);
            v47 = _mm_add_epi8(*(__m128i *)(v41 + v45 + 16), (__m128i)xmmword_7FF6D861B690);
            v48 = _mm_and_si128(
                    _mm_cmpeq_epi8(_mm_min_epu8(v46, (__m128i)xmmword_7FF6D861B6A0), v46),
                    (__m128i)xmmword_7FF6D861B6B0);
            v49 = _mm_or_si128(
                    _mm_and_si128(
                      _mm_cmpeq_epi8(_mm_min_epu8(v47, (__m128i)xmmword_7FF6D861B6A0), v47),
                      (__m128i)xmmword_7FF6D861B6B0),
                    *(__m128i *)(v41 + v45 + 16));
            *(__m128i *)(v41 + v45) = _mm_or_si128(v48, *(__m128i *)(v41 + v45));
            *(__m128i *)(v41 + v45 + 16) = v49;
            v45 += 32;
          }
          while ( v43 != v45 );
          if ( v39 != v43 )
          {
            if ( (v39 & 0x18) != 0 )
            {
LABEL_54:
              v50 = v43;
              v43 = v39 & 0xFFFFFFFFFFFFFFF8uLL;
              do
              {
                v51 = _mm_loadl_epi64((const __m128i *)(v41 + v50));
                v52 = _mm_add_epi8(v51, (__m128i)xmmword_7FF6D861B850);
                *(_QWORD *)(v41 + v50) = _mm_or_si128(
                                           _mm_andnot_si128(
                                             _mm_cmpeq_epi8(_mm_max_epu8(v52, (__m128i)xmmword_7FF6D861B6F0), v52),
                                             (__m128i)xmmword_7FF6D861B700),
                                           v51).m128i_u64[0];
                v50 += 8LL;
              }
              while ( v43 != v50 );
              goto LABEL_58;
            }
            do
            {
LABEL_57:
              v53 = *(unsigned __int8 *)(v41 + v43);
              v42 = v53 - 65;
              *(_BYTE *)(v41 + v43++) = v53 | (32 * ((unsigned __int8)(v53 - 65) < 0x1Au));
LABEL_58:
              ;
            }
            while ( v39 != v43 );
          }
          switch ( v39 )
          {
            case 4uLL:
              if ( *(_DWORD *)v41 != 1935827316 )
                goto LABEL_81;
              v110 = (__int64 (__fastcall *)())v41;
              v109 = v26;
              sub_7FF6D7EAF810((__int64)&v100, (unsigned __int8 *)v26, v44, (__int64)&v91);
              v54 = v100;
              v111 = v101;
              if ( v100 == -1 )
                goto LABEL_80;
              v83 = ((unsigned __int64)((HIBYTE(v101) << 16) | (unsigned int)*(unsigned __int16 *)((char *)&v101 + 5)) << 32)
                  | *(unsigned int *)((char *)&v101 + 1);
              v84 = v102;
              sub_7FF6D85C3510(v110);
              v85 = v111;
              goto LABEL_134;
            case 6uLL:
              if ( (*(_DWORD *)v41 ^ 0x65646E69 | *(unsigned __int16 *)(v41 + 4) ^ 0x746E) != 0 )
              {
                if ( (*(_DWORD *)v41 ^ 0x746F7571 | *(unsigned __int16 *)(v41 + 4) ^ 0x7365) != 0 )
                  goto LABEL_81;
                if ( v44 == 4 )
                {
                  if ( *(_DWORD *)v26 != 1869903201 )
                    goto LABEL_136;
LABEL_111:
                  v108 = 0;
                  goto LABEL_81;
                }
                if ( v44 != 6 )
                {
                  if ( v44 != 9 || (*(_QWORD *)v26 ^ 0x6974616D6F747561LL | *(unsigned __int8 *)(v26 + 8) ^ 0x63LL) != 0 )
                  {
LABEL_136:
                    v110 = (__int64 (__fastcall *)())v41;
                    v109 = v26;
                    v54 = 45;
                    v86 = sub_7FF6D85B2420(45, 1);
                    if ( v86 == 0 )
                      sub_7FF6D85C90FD(1, 45);
                    v80 = v86;
                    qmemcpy((void *)v86, "style `quotes` must be auto, double or single", 45);
                    v83 = v86 >> 8;
                    sub_7FF6D85C3510(v110);
                    v84 = 45;
                    result = 45;
                    goto LABEL_126;
                  }
                  goto LABEL_111;
                }
                v74 = *(_DWORD *)v26 ^ 0x62756F64;
                if ( (v74 | *(unsigned __int16 *)(v26 + 4) ^ 0x656C) != 0 )
                {
                  v75 = *(_DWORD *)v26 ^ 0x676E6973;
                  v76 = *(unsigned __int16 *)(v26 + 4) ^ 0x656C;
                  LOBYTE(v42) = 2;
                  v108 = v42;
                  if ( (v75 | v76) != 0 )
                    goto LABEL_136;
                }
                else
                {
                  LOBYTE(v74) = 1;
                  v108 = v74;
                }
              }
              else
              {
                if ( v44 == 1 )
                {
                  v56 = *(unsigned __int8 *)v26;
                  if ( v56 == 43 || v56 == 45 )
                    goto LABEL_124;
                }
                else
                {
                  if ( v44 == 0 )
                    goto LABEL_124;
                  LOBYTE(v56) = *(_BYTE *)v26;
                }
                v57 = (_BYTE)v56 == 43;
                v58 = -v57;
                v59 = v44 - v57;
                v60 = v26 + v57;
                if ( v59 >= 0x11 )
                {
                  v68 = -(v44 + v58);
                  v69 = 0;
                  v63 = 0;
                  while ( v69 + v68 != 0 )
                  {
                    v71 = v63;
                    v70 = 10 * v63;
                    if ( is_mul_ok(0xAu, v71) )
                    {
                      v72 = (unsigned int)*(unsigned __int8 *)(v60 + v69) - 48;
                      v73 = __CFADD__(v72, v70);
                      v63 = v72 + v70;
                      if ( (unsigned int)v72 <= 9 )
                      {
                        ++v69;
                        if ( !v73 )
                          continue;
                      }
                    }
                    goto LABEL_124;
                  }
LABEL_96:
                  v65 = 16;
                  if ( v63 < 0x10 )
                    v65 = v63;
                  v66 = v63 == 0;
                  v67 = 1;
                  if ( v66 )
                    v65 = 1;
                  v90 = v65;
                }
                else
                {
                  if ( v59 != 0 )
                  {
                    v61 = -(v44 + v58);
                    v62 = 0;
                    v63 = 0;
                    while ( 1 )
                    {
                      v64 = *(unsigned __int8 *)(v60 + v62) - 48;
                      if ( v64 > 9 )
                        break;
                      v63 = v64 + 10 * v63;
                      if ( ++v62 + v61 == 0 )
                        goto LABEL_96;
                    }
LABEL_124:
                    v110 = (__int64 (__fastcall *)())v41;
                    v109 = v26;
                    v54 = 31;
                    v81 = sub_7FF6D85B2420(31, 1);
                    if ( v81 == 0 )
                      sub_7FF6D85C90FD(1, 31);
                    v80 = v81;
                    qmemcpy((void *)v81, "style `indent` must be a number", 31);
                    v83 = v81 >> 8;
                    sub_7FF6D85C3510(v110);
                    v84 = 31;
                    result = 31;
LABEL_126:
                    if ( v44 == 0 )
                      goto LABEL_128;
                    goto LABEL_127;
                  }
                  v67 = 1;
                  v90 = 1;
                }
                LOBYTE(v67) = 1;
                v98 = v67;
              }
LABEL_81:
              sub_7FF6D85C3510(v41);
              if ( v44 != 0 )
                goto LABEL_82;
              goto LABEL_83;
            case 7uLL:
              v55 = *(_DWORD *)v41 ^ 0x6C77656E;
              if ( (v55 | *(_DWORD *)(v41 + 3) ^ 0x656E696C) != 0 )
                goto LABEL_81;
              if ( v44 == 2 )
              {
                if ( *(_WORD *)v26 != 26220 )
                  goto LABEL_129;
                v106 = 0;
              }
              else if ( v44 != 4 || (LOBYTE(v55) = 1, v106 = v55, *(_DWORD *)v26 != 1718383203) )
              {
LABEL_129:
                v110 = (__int64 (__fastcall *)())v41;
                v109 = v26;
                v54 = 34;
                v82 = sub_7FF6D85B2420(34, 1);
                if ( v82 == 0 )
                  sub_7FF6D85C90FD(1, 34);
                v80 = v82;
                qmemcpy((void *)v82, "style `newline` must be lf or crlf", 34);
                v83 = v82 >> 8;
                sub_7FF6D85C3510(v110);
                v84 = 34;
                result = 34;
                goto LABEL_126;
              }
              goto LABEL_81;
            case 8uLL:
              if ( *(_QWORD *)v41 != 0x73746E656D6D6F63LL )
                goto LABEL_81;
              v110 = (__int64 (__fastcall *)())v41;
              v109 = v26;
              sub_7FF6D7EAF810((__int64)&v100, (unsigned __int8 *)v26, v44, (__int64)&v91);
              v54 = v100;
              v97 = (unsigned __int8)v101;
              if ( v100 == -1 )
                goto LABEL_80;
              v83 = ((unsigned __int64)((HIBYTE(v101) << 16) | (unsigned int)*(unsigned __int16 *)((char *)&v101 + 5)) << 32)
                  | *(unsigned int *)((char *)&v101 + 1);
              v84 = v102;
              sub_7FF6D85C3510(v110);
              result = v84;
              v80 = v97;
              if ( v107 == 0 )
                goto LABEL_128;
              goto LABEL_127;
            case 0xDuLL:
              if ( (*(_QWORD *)v41 ^ 0x656E5F6C616E6966LL | *(_QWORD *)(v41 + 5) ^ 0x656E696C77656E5FLL) != 0 )
                goto LABEL_81;
              v110 = (__int64 (__fastcall *)())v41;
              v109 = v26;
              sub_7FF6D7EAF810((__int64)&v100, (unsigned __int8 *)v26, v44, (__int64)&v91);
              v54 = v100;
              v112 = v101;
              if ( v100 != -1 )
              {
                v83 = ((unsigned __int64)((HIBYTE(v101) << 16) | (unsigned int)*(unsigned __int16 *)((char *)&v101 + 5)) << 32)
                    | *(unsigned int *)((char *)&v101 + 1);
                v84 = v102;
                sub_7FF6D85C3510(v110);
                v85 = v112;
LABEL_134:
                v80 = v85;
                result = v84;
                if ( v107 == 0 )
                {
LABEL_128:
                  a1 = v89;
                  *(_QWORD *)(v89 + 8) = v54;
                  *(_QWORD *)(a1 + 16) = (v83 << 8) | v80;
                  *(_QWORD *)(a1 + 24) = result;
                  v79 = 1;
                  goto LABEL_122;
                }
LABEL_127:
                sub_7FF6D85C3510(v109);
                result = v84;
                goto LABEL_128;
              }
LABEL_80:
              v26 = v109;
              v44 = v107;
              v41 = (__int64)v110;
              goto LABEL_81;
            default:
              goto LABEL_81;
          }
        }
        if ( v107 != 0 )
LABEL_82:
          sub_7FF6D85C3510(v26);
LABEL_83:
        v114._0 = v95;
        v11 = v96;
        goto LABEL_7;
      }
    }
    result = v111 == 0;
    v77 = 4;
    if ( (v98 & 1) != 0 )
      v77 = v90;
    v78 = (unsigned __int8)v106
        | (unsigned __int64)((unsigned __int8)v97 << 8)
        | ((unsigned __int8)v108 << 16)
        | (v112 << 24);
    a1 = v89;
    *(_QWORD *)(v89 + 8) = result;
    *(_QWORD *)(a1 + 16) = v77;
    *(_QWORD *)(a1 + 24) = v78;
    goto LABEL_119;
  }
  v5 = 0;
  while ( 1 )
  {
    v6 = v94[v5];
    v4 = v6 - 32;
    if ( (unsigned __int8)(v6 - 32) >= 0x5Fu && (_BYTE)v6 != 9 )
      break;
    if ( v99 == ++v5 )
      goto LABEL_6;
  }
  v79 = 1;
  result = sub_7FF6D85B2420(37, 1);
  if ( result == 0 )
    sub_7FF6D85C90FD(1, 37);
  qmemcpy((void *)result, "x-decompile-style must be valid UTF-8", 37);
  *(_QWORD *)(a1 + 8) = 37;
  *(_QWORD *)(a1 + 16) = result;
  *(_QWORD *)(a1 + 24) = 37;
LABEL_122:
  *(_QWORD *)a1 = v79;
  return result;
}



/* ===== sub_7FF6D7EC6AD0  0x7FF6D7EC6AD0  size=1474 ===== */
__int64 __rust sub_7FF6D7EC6AD0(__int64 a1, __int64 a2)
{
  _QWORD *v4; // rax
  _BYTE *v5; // rdx
  __int64 v6; // r8
  __int64 v7; // rax
  int v8; // r15d
  char v9; // r12
  char v10; // r13
  char v11; // r14
  __int64 result; // rax
  char v13; // bl
  char v14; // r11
  char v15; // r10
  char v16; // r9
  char v17; // r8
  int v18; // ecx
  _QWORD *v19; // rax
  _BYTE *v20; // rcx
  __int64 v21; // rdx
  __int64 v22; // rax
  unsigned __int64 v23; // r15
  __int64 v24; // rdi
  __int64 v25; // rax
  unsigned __int8 *v26; // rbx
  unsigned __int64 v27; // rax
  __int64 v28; // rcx
  __m128i v29; // xmm5
  __m128i v30; // xmm6
  __m128i v31; // xmm7
  __m128i v32; // xmm5
  unsigned __int64 v33; // rcx
  __m128i v34; // xmm3
  __m128i v35; // xmm4
  int v36; // eax
  __int64 v37; // rdi
  char v38; // bl
  char v39; // al
  _QWORD v40[2]; // [rsp+28h] [rbp-58h] BYREF
  _QWORD v41[2]; // [rsp+38h] [rbp-48h] BYREF
  _QWORD v42[2]; // [rsp+48h] [rbp-38h]
  unsigned __int64 v43; // [rsp+58h] [rbp-28h]
  __int64 v44; // [rsp+60h] [rbp-20h]
  unsigned int v45; // [rsp+68h] [rbp-18h]
  int v46; // [rsp+6Ch] [rbp-14h]
  int v47; // [rsp+70h] [rbp-10h]
  int v48; // [rsp+74h] [rbp-Ch]
  int v49; // [rsp+78h] [rbp-8h]
  int v50; // [rsp+7Ch] [rbp-4h]
  __int64 v51; // [rsp+80h] [rbp+0h] BYREF
  char v52; // [rsp+88h] [rbp+8h]
  _BYTE v53[23]; // [rsp+89h] [rbp+9h]
  _2__QWORDs v54; // 0:rax.16

  *(_QWORD *)&v53[15] = -2;
  v4 = sub_7FF6D7E73C20(a2, (__int64)"x-decompile-flags", 0x11u);
  if ( v4 == nullptr )
  {
    v45 = 0;
    v46 = 0;
    v47 = 0;
    v48 = 0;
    v49 = 0;
    v8 = 0;
    v9 = 0;
    v10 = 0;
    v11 = 0;
    goto LABEL_14;
  }
  v5 = (_BYTE *)v4[1];
  v6 = v4[2];
  if ( v6 == 0 )
  {
    v6 = 0;
LABEL_9:
    sub_7FF6D7EC50E0((__int64)&v51, v5, v6);
    result = v51;
    v11 = v52;
    v10 = v53[0];
    v9 = v53[1];
    v8 = v53[2];
    v13 = v53[3];
    v14 = v53[4];
    v15 = v53[5];
    v16 = v53[6];
    v17 = v53[7];
    if ( v51 != -1 )
    {
      v18 = *(_DWORD *)&v53[8];
      *(_DWORD *)(a1 + 20) = *(_DWORD *)&v53[11];
      *(_DWORD *)(a1 + 17) = v18;
      *(_QWORD *)a1 = result;
      *(_BYTE *)(a1 + 8) = v11;
      *(_BYTE *)(a1 + 9) = v10;
      *(_BYTE *)(a1 + 10) = v9;
      *(_BYTE *)(a1 + 11) = v8;
      *(_BYTE *)(a1 + 12) = v13;
      *(_BYTE *)(a1 + 13) = v14;
      *(_BYTE *)(a1 + 14) = v15;
      *(_BYTE *)(a1 + 15) = v16;
      *(_BYTE *)(a1 + 16) = v17;
      return result;
    }
    v49 = v53[3];
    v48 = v53[4];
    v47 = v53[5];
    v46 = v53[6];
    v45 = v53[7];
LABEL_14:
    v19 = sub_7FF6D7E73C20(a2, (__int64)&unk_7FF6D861EC37, 0x10u);
    if ( v19 == nullptr )
    {
LABEL_63:
      *(_BYTE *)(a1 + 8) = v11;
      *(_BYTE *)(a1 + 9) = v10;
      *(_BYTE *)(a1 + 10) = v9;
      *(_BYTE *)(a1 + 11) = v8;
      *(_BYTE *)(a1 + 12) = v49;
      *(_BYTE *)(a1 + 13) = v48;
      *(_BYTE *)(a1 + 14) = v47;
      *(_BYTE *)(a1 + 15) = v46;
      result = v45;
      *(_BYTE *)(a1 + 16) = v45;
      *(_QWORD *)a1 = -1;
      return result;
    }
    v20 = (_BYTE *)v19[1];
    v21 = v19[2];
    if ( v21 != 0 )
    {
      v22 = 0;
      while ( (unsigned __int8)(v20[v22] - 32) < 0x5Fu || v20[v22] == 9 )
      {
        if ( v21 == ++v22 )
        {
          v50 = v8;
          goto LABEL_21;
        }
      }
      result = sub_7FF6D85B2420(36, 1);
      if ( result == 0 )
        sub_7FF6D85C90FD(1, 36);
      qmemcpy((void *)result, "x-dont-reuse-var must be valid UTF-8", 36);
      *(_QWORD *)a1 = 36;
      *(_QWORD *)(a1 + 8) = result;
      *(_QWORD *)(a1 + 16) = 36;
      return result;
    }
    v50 = v8;
    v21 = 0;
LABEL_21:
    v41[0] = &unk_7FF6D861EC37;
    v41[1] = 16;
    v54 = start(v20, v21);
    v23 = v54._1;
    if ( v54._1 == 0 )
    {
      v44 = 1;
LABEL_55:
      v43 = v23;
      v40[0] = v41;
      v40[1] = sub_7FF6D8382F90;
      sub_7FF6D7F03E30(&v51, &unk_7FF6D861E96C, v40);
      v37 = v51;
      v38 = v52;
      qmemcpy(v42, v53, 15);
      if ( v43 == 0 )
      {
        if ( v51 == -1 )
        {
LABEL_60:
          v39 = v11;
          v11 = 1;
          if ( (v38 & 1) == 0 )
            v11 = v39;
          LOBYTE(v8) = v50;
          goto LABEL_63;
        }
LABEL_57:
        result = v42[0];
        *(_QWORD *)(a1 + 16) = *(_QWORD *)((char *)v42 + 7);
        *(_QWORD *)(a1 + 9) = result;
        *(_QWORD *)a1 = v37;
        *(_BYTE *)(a1 + 8) = v38;
        return result;
      }
LABEL_59:
      sub_7FF6D85C3510(v44);
      if ( v37 == -1 )
        goto LABEL_60;
      goto LABEL_57;
    }
    v24 = v54._0;
    v25 = sub_7FF6D85B2420(v54._1, 1);
    if ( v25 == 0 )
      sub_7FF6D85C90FD(1, v23);
    v26 = (unsigned __int8 *)v25;
    sub_7FF6D85C520B(v25, v24, v23);
    if ( v23 < 8 )
    {
      v27 = 0;
      goto LABEL_40;
    }
    if ( v23 >= 0x20 )
    {
      v27 = v23 & 0xFFFFFFFFFFFFFFE0uLL;
      v28 = 0;
      do
      {
        v29 = _mm_add_epi8(*(__m128i *)&v26[v28], (__m128i)xmmword_7FF6D861B690);
        v30 = _mm_add_epi8(*(__m128i *)&v26[v28 + 16], (__m128i)xmmword_7FF6D861B690);
        v31 = _mm_and_si128(
                _mm_cmpeq_epi8(_mm_min_epu8(v29, (__m128i)xmmword_7FF6D861B6A0), v29),
                (__m128i)xmmword_7FF6D861B6B0);
        v32 = _mm_or_si128(
                _mm_and_si128(
                  _mm_cmpeq_epi8(_mm_min_epu8(v30, (__m128i)xmmword_7FF6D861B6A0), v30),
                  (__m128i)xmmword_7FF6D861B6B0),
                *(__m128i *)&v26[v28 + 16]);
        *(__m128i *)&v26[v28] = _mm_or_si128(v31, *(__m128i *)&v26[v28]);
        *(__m128i *)&v26[v28 + 16] = v32;
        v28 += 32;
      }
      while ( v27 != v28 );
      if ( v23 == v27 )
      {
LABEL_42:
        v44 = (__int64)v26;
        switch ( v23 )
        {
          case 1uLL:
            v36 = *v26;
            v37 = -1;
            if ( v36 == 48 )
              goto LABEL_58;
            v38 = 1;
            if ( v36 != 49 )
              goto LABEL_55;
            goto LABEL_59;
          case 2uLL:
            v37 = -1;
            if ( *(_WORD *)v26 == 28271 )
              goto LABEL_52;
            if ( *(_WORD *)v26 != 28526 )
              goto LABEL_55;
            goto LABEL_58;
          case 3uLL:
            v37 = -1;
            if ( (*(_WORD *)v26 ^ 0x6579 | v26[2] ^ 0x73) == 0 )
              goto LABEL_52;
            if ( (*(_WORD *)v26 ^ 0x666F | v26[2] ^ 0x66) == 0 )
              goto LABEL_58;
            goto LABEL_55;
          case 4uLL:
            if ( *(_DWORD *)v26 != 1702195828 )
              goto LABEL_55;
LABEL_52:
            v38 = 1;
            sub_7FF6D85C3510(v44);
            goto LABEL_60;
          case 5uLL:
            if ( (*(_DWORD *)v26 ^ 0x736C6166 | v26[4] ^ 0x65) != 0 )
              goto LABEL_55;
            v37 = -1;
LABEL_58:
            v38 = 0;
            break;
          default:
            goto LABEL_55;
        }
        goto LABEL_59;
      }
      if ( (v23 & 0x18) == 0 )
      {
        do
        {
LABEL_40:
          v26[v27] |= 32 * ((unsigned __int8)(v26[v27] - 65) < 0x1Au);
          ++v27;
LABEL_41:
          ;
        }
        while ( v23 != v27 );
        goto LABEL_42;
      }
    }
    else
    {
      v27 = 0;
    }
    v33 = v27;
    v27 = v23 & 0xFFFFFFFFFFFFFFF8uLL;
    do
    {
      v34 = _mm_loadl_epi64((const __m128i *)&v26[v33]);
      v35 = _mm_add_epi8(v34, (__m128i)xmmword_7FF6D861B850);
      *(_QWORD *)&v26[v33] = _mm_or_si128(
                               _mm_andnot_si128(
                                 _mm_cmpeq_epi8(_mm_max_epu8(v35, (__m128i)xmmword_7FF6D861B6F0), v35),
                                 (__m128i)xmmword_7FF6D861B700),
                               v34).m128i_u64[0];
      v33 += 8LL;
    }
    while ( v27 != v33 );
    goto LABEL_41;
  }
  v7 = 0;
  while ( (unsigned __int8)(v5[v7] - 32) < 0x5Fu || v5[v7] == 9 )
  {
    if ( v6 == ++v7 )
      goto LABEL_9;
  }
  result = sub_7FF6D85B2420(37, 1);
  if ( result == 0 )
    sub_7FF6D85C90FD(1, 37);
  qmemcpy((void *)result, "x-decompile-flags must be valid UTF-8", 37);
  *(_QWORD *)a1 = 37;
  *(_QWORD *)(a1 + 8) = result;
  *(_QWORD *)(a1 + 16) = 37;
  return result;
}



/* ===== sub_7FF6D7EA7020  0x7FF6D7EA7020  size=92 ===== */
void *__rust sub_7FF6D7EA7020(_QWORD *a1)
{
  void *result; // rax

  result = (void *)sub_7FF6D85B2420(22, 1);
  if ( result == nullptr )
    sub_7FF6D85C90FD(1, 22);
  qmemcpy(result, "MDB1: truncated (name)", 22);
  *a1 = 22;
  a1[1] = result;
  a1[2] = 22;
  return result;
}



/* ===== sub_7FF6D7EA7080  0x7FF6D7EA7080  size=89 ===== */
void *__rust sub_7FF6D7EA7080(_QWORD *a1)
{
  void *result; // rax

  result = (void *)sub_7FF6D85B2420(29, 1);
  if ( result == nullptr )
    sub_7FF6D85C90FD(1, 29);
  qmemcpy(result, "MDB1: truncated (code length)", 29);
  *a1 = 29;
  a1[1] = result;
  a1[2] = 29;
  return result;
}



/* ===== sub_7FF6D7EA70E0  0x7FF6D7EA70E0  size=92 ===== */
void *__rust sub_7FF6D7EA70E0(_QWORD *a1)
{
  void *result; // rax

  result = (void *)sub_7FF6D85B2420(22, 1);
  if ( result == nullptr )
    sub_7FF6D85C90FD(1, 22);
  qmemcpy(result, "MDB1: truncated (code)", 22);
  *a1 = 22;
  a1[1] = result;
  a1[2] = 22;
  return result;
}



/* ===== sub_7FF6D7EA7140  0x7FF6D7EA7140  size=89 ===== */
void *__rust sub_7FF6D7EA7140(_QWORD *a1)
{
  void *result; // rax

  result = (void *)sub_7FF6D85B2420(29, 1);
  if ( result == nullptr )
    sub_7FF6D85C90FD(1, 29);
  qmemcpy(result, "MDB1: truncated (name length)", 29);
  *a1 = 29;
  a1[1] = result;
  a1[2] = 29;
  return result;
}


----- FUNCTION sub_7FF6D7EB962C 0x7FF6D7EB962C (x-encode-key) -----
void __fastcall sub_7FF6D7EB962C()
{
  __int64 v0; // rbx
  __int64 v1; // r12
  __int64 v2; // r15
  __int64 v3; // rax
  __int64 v4; // rcx
  __int64 v5; // rdx
  __int64 v6; // r14
  __int64 v7; // rax
  unsigned int v8; // r13d
  __int64 v9; // rdx
  __int64 v10; // r14
  void *v11; // r12
  __int64 v12; // rax
  __int64 v13; // rcx
  void *v14; // rax
  __int64 v15; // rdx
  _BOOL8 v16; // r8
  unsigned __int8 *v17; // rcx
  unsigned int v18; // eax
  _BOOL8 v19; // rdx
  __int64 v20; // r8
  char v21; // al
  bool v22; // al
  void *v23; // rax
  __int64 v24; // rdi
  __int64 v25; // r15
  volatile signed __int64 *v26; // r13
  __int64 v27; // rdx
  void (__rust *v28)(__int64, __int64, __int64); // rax
  __int64 v29; // r8
  __int64 v30; // rax
  __int64 v31; // rdi
  __int64 v32; // rcx
  __int128 v33; // xmm1
  _2__QWORDs v34; // 0:rax.16

  v3 = sub_7FF6D7E73C20(v1, &MEMORY[0x7FF6D861EA77], 12);
  if ( v3 != 0 )
  {
    v4 = *(_QWORD *)(v3 + 8);
    v5 = *(_QWORD *)(v3 + 16);
    v6 = *(_QWORD *)(v0 + 96);
    if ( v5 != 0 )
    {
      v7 = 0;
      while ( (unsigned __int8)(*(_BYTE *)(v4 + v7) - 32) < 0x5Fu || *(_BYTE *)(v4 + v7) == 9 )
      {
        if ( v5 == ++v7 )
          goto LABEL_11;
      }
      goto LABEL_30;
    }
    v5 = 0;
LABEL_11:
    v34 = start(v4, v5);
    if ( v34._1 == 0 )
      goto LABEL_30;
    v13 = v34._0;
    if ( v34._1 == 1 )
    {
      LODWORD(v34._0) = *(unsigned __int8 *)v34._0;
      if ( LODWORD(v34._0) == 43 || LODWORD(v34._0) == 45 )
        goto LABEL_30;
    }
    else
    {
      LOBYTE(v34._0) = *(_BYTE *)v34._0;
    }
    v16 = LOBYTE(v34._0) == 43;
    v34._0 = v34._1 - v16;
    v17 = (unsigned __int8 *)(v16 + v13);
    if ( v34._1 - v16 >= 3u )
    {
      v19 = v16 - v34._1;
      v20 = 0;
      LOBYTE(v8) = 0;
      while ( v20 + v19 != 0 )
      {
        v21 = 10 * v8;
        if ( is_mul_ok(0xAu, v8) )
        {
          LOBYTE(v8) = v17[v20] - 48 + v21;
          v22 = __CFADD__(v17[v20] - 48, v21);
          if ( (unsigned int)v17[v20] - 48 <= 9 )
          {
            ++v20;
            if ( !v22 )
              continue;
          }
        }
        goto LABEL_30;
      }
      goto LABEL_8;
    }
    if ( v34._0 == 0 )
    {
      LOBYTE(v8) = 0;
      goto LABEL_8;
    }
    v8 = *v17 - 48;
    if ( v8 > 9 )
    {
LABEL_30:
      v10 = 39;
      v23 = (void *)sub_7FF6D85B2420(39, 1);
      if ( v23 == nullptr )
      {
        *(_QWORD *)(v0 + 136) = *(_QWORD *)(v0 + 40);
        *(_QWORD *)(v0 + 144) = *(_QWORD *)(v0 + 72);
        *(_QWORD *)(v0 + 152) = *(_QWORD *)(v0 + 96);
        *(_QWORD *)(v0 + 160) = *(_QWORD *)(v0 + 56);
        sub_7FF6D85C90FD(1, 39);
      }
      v11 = v23;
      qmemcpy(v23, "x-encode-key must be an integer 0..=255", 39);
      v12 = 39;
      goto LABEL_32;
    }
    if ( v34._0 != 1 )
    {
      v18 = v17[1] - 48;
      if ( v18 <= 9 )
      {
        LOBYTE(v8) = 10 * v8 + v18;
        goto LABEL_8;
      }
      goto LABEL_30;
    }
  }
  else
  {
    LOBYTE(v8) = -53;
    v6 = *(_QWORD *)(v0 + 96);
  }
LABEL_8:
  *(_QWORD *)(v0 + 136) = *(_QWORD *)(v0 + 40);
  *(_QWORD *)(v0 + 144) = *(_QWORD *)(v0 + 72);
  *(_QWORD *)(v0 + 152) = v6;
  *(_QWORD *)(v0 + 160) = *(_QWORD *)(v0 + 56);
  sub_7FF6D7EC6AD0(v0 + 640, v1);
  v9 = v1;
  v10 = *(_QWORD *)(v0 + 640);
  v11 = *(void **)(v0 + 648);
  if ( v10 == -1 )
  {
    *(_BYTE *)(v0 + 64) = *(_BYTE *)(v0 + 656);
    *(_QWORD *)(v0 + 136) = *(_QWORD *)(v0 + 40);
    *(_QWORD *)(v0 + 144) = *(_QWORD *)(v0 + 72);
    *(_QWORD *)(v0 + 152) = *(_QWORD *)(v0 + 96);
    *(_QWORD *)(v0 + 160) = *(_QWORD *)(v0 + 56);
    sub_7FF6D7EC5CE0(v0 + 640, v9);
    v10 = *(_QWORD *)(v0 + 648);
    v14 = *(void **)(v0 + 656);
    v15 = *(_QWORD *)(v0 + 664);
    if ( *(_BYTE *)(v0 + 640) == 0 )
    {
      v32 = *(_QWORD *)(v0 + 32);
      *(_QWORD *)(v32 + 784) = v10;
      *(_QWORD *)(v32 + 792) = v14;
      *(_QWORD *)(v32 + 800) = v15;
      *(_BYTE *)(v32 + 995) = 0;
      *(_WORD *)(v32 + 993) = 0;
      *(_QWORD *)(v0 + 104) = v32 + 808;
      *(_QWORD *)(v32 + 808) = *(_QWORD *)(v0 + 96);
      *(_QWORD *)(v32 + 816) = *(_QWORD *)(v0 + 72);
      *(_QWORD *)(v32 + 824) = v2;
      v33 = *(_OWORD *)(v0 + 368);
      *(_OWORD *)(v32 + 832) = *(_OWORD *)(v0 + 352);
      *(_OWORD *)(v32 + 848) = v33;
      *(_QWORD *)(v32 + 864) = v11;
      *(_BYTE *)(v32 + 872) = *(_BYTE *)(v0 + 64);
      *(_BYTE *)(v32 + 873) = v8;
      *(_QWORD *)(v32 + 880) = *(_QWORD *)(v0 + 56);
      *(_QWORD *)(v0 + 88) = v32 + 984;
      *(_BYTE *)(v32 + 984) = 0;
      JUMPOUT(0x7FF6D7EB8DACLL);
    }
    *(_QWORD *)(v0 + 64) = v15;
    v11 = v14;
LABEL_33:
    v24 = *(_QWORD *)(v0 + 32);
    v25 = *(_QWORD *)(v0 + 40);
    v26 = *(volatile signed __int64 **)(v0 + 56);
    if ( (unsigned __int64)(*(_QWORD *)(v0 + 96) - 1LL) <= 0xFFFFFFFFFFFFFFFDuLL && *(_BYTE *)(v24 + 993) != 0 )
      sub_7FF6D85C3510(*(_QWORD *)(v0 + 72));
    *(_BYTE *)(v24 + 993) = 0;
    if ( *(_BYTE *)(v24 + 994) != 0 )
    {
      v27 = *(_QWORD *)(v0 + 360);
      v28 = *(void (__rust **)(__int64, __int64, __int64))(*(_QWORD *)(v0 + 352) + 32LL);
      v29 = *(_QWORD *)(v0 + 368);
      *(_QWORD *)(v0 + 320) = v25;
      *(_QWORD *)(v0 + 328) = v26;
      v28(v0 + 376, v27, v29);
    }
    v30 = *(_QWORD *)(v0 + 32);
    *(_BYTE *)(v30 + 994) = 0;
    *(_QWORD *)(v0 + 304) = v26;
    *(_QWORD *)(v0 + 312) = v25;
    sub_7FF6D7E8B760(v30 + 688);
    if ( *(_BYTE *)(*(_QWORD *)(v0 + 32) + 995LL) != 0 && _InterlockedDecrement64(v26) == 0 )
    {
      *(_QWORD *)(v0 + 336) = v25;
      sub_7FF6D7EE7880(v26);
    }
    *(_BYTE *)(*(_QWORD *)(v0 + 32) + 995LL) = 0;
    **(_BYTE **)(v0 + 232) = 1;
    *(_QWORD *)(v0 + 1216) = 1;
    *(_QWORD *)(v0 + 1224) = v10;
    *(_QWORD *)(v0 + 1232) = v11;
    *(_QWORD *)(v0 + 1240) = *(_QWORD *)(v0 + 64);
    sub_7FF6D7E865A0(v25);
    *(_QWORD *)(v0 + 656) = *(_QWORD *)(v0 + 1240);
    *(_OWORD *)(v0 + 640) = *(_OWORD *)(v0 + 1224);
    sub_7FF6D7EFD7A0(v0 + 1248, v0 + 640);
    v31 = *(_QWORD *)(v0 + 32);
    *(_BYTE *)(v31 + 550) = 0;
    *(_DWORD *)(v31 + 545) = 0;
    if ( _InterlockedDecrement64(*(volatile signed __int64 **)(v31 + 240)) != 0 )
      JUMPOUT(0x7FF6D7EB9276LL);
    JUMPOUT(0x7FF6D7EB926ALL);
  }
  v12 = *(_QWORD *)(v0 + 656);
LABEL_32:
  *(_QWORD *)(v0 + 64) = v12;
  goto LABEL_33;
}
