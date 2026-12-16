alignas(8) static const unsigned char previewConstant_904b10[] = {0x00, 0x00, 0x00, 0xbf};
alignas(8) static const unsigned char previewConstant_904b14[] = {0x00, 0x00, 0x00, 0x40};
alignas(8) static const unsigned char previewConstant_8fc62c[] = {0x00, 0x00, 0x34, 0x43};
alignas(8) static const unsigned char previewConstant_8fc630[] = {0xdb, 0x0f, 0x49, 0x40};
__declspec(naked) void __fastcall advancePreviewPosition(const NativeScoreVector*, const NativeScoreVector*, float, float) {
    __asm {
        //00536e98
        fld dword ptr [ecx + 0]
        //00536e9e
        fld dword ptr [edx + 0]
        //00536ea4
        fsub st(0), st(1)
        //00536ea6
        fld dword ptr [ecx + 4]
        //00536eac
        fld dword ptr [edx + 4]
        //00536eb2
        fsub st(0), st(1)
        //00536eb4
        fld dword ptr [ecx + 8]
        //00536eba
        fld dword ptr [edx + 8]
        //00536ec0
        fsub st(0), st(1)
        //00536ec2
        fld dword ptr [esp + 8]
        //00536ec8
        fmul dword ptr [esp + 4]
        //00536ecc
        fcom st(5)
        //00536ece
        fnstsw ax
        //00536ed0
        sahf
        //00536ed1
        jae preview_536edb
        //00536ed3
        fstp st(5)
        //00536ed5
        fld st(4)
        //00536ed7
        fxch st(5)
        //00536ed9
        jmp preview_536eec
        preview_536edb:
        //00536edb
        fld st(0)
        //00536edd
        fchs
        //00536edf
        fcom st(6)
        //00536ee1
        fnstsw ax
        //00536ee3
        sahf
        //00536ee4
        fxch st(6)
        //00536ee6
        ja preview_536eea
        //00536ee8
        fst st(6)
        preview_536eea:
        //00536eea
        fstp st(0)
        preview_536eec:
        //00536eec
        fcom st(3)
        //00536eee
        fnstsw ax
        //00536ef0
        sahf
        //00536ef1
        jae preview_536efb
        //00536ef3
        fstp st(3)
        //00536ef5
        fld st(2)
        //00536ef7
        fxch st(3)
        //00536ef9
        jmp preview_536f0c
        preview_536efb:
        //00536efb
        fld st(0)
        //00536efd
        fchs
        //00536eff
        fcom st(4)
        //00536f01
        fnstsw ax
        //00536f03
        sahf
        //00536f04
        fxch st(4)
        //00536f06
        ja preview_536f0a
        //00536f08
        fst st(4)
        preview_536f0a:
        //00536f0a
        fstp st(0)
        preview_536f0c:
        //00536f0c
        fcom st(1)
        //00536f0e
        fnstsw ax
        //00536f10
        sahf
        //00536f11
        jae preview_536f17
        //00536f13
        fstp st(1)
        //00536f15
        jmp preview_536f26
        preview_536f17:
        //00536f17
        fchs
        //00536f19
        fcom st(1)
        //00536f1b
        fnstsw ax
        //00536f1d
        sahf
        //00536f1e
        fxch st(1)
        //00536f20
        ja preview_536f24
        //00536f22
        fst st(1)
        preview_536f24:
        //00536f24
        fstp st(0)
        preview_536f26:
        //00536f26
        fxch st(4)
        //00536f28
        faddp st(5), st(0)
        //00536f2a
        fxch st(1)
        //00536f2c
        faddp st(2), st(0)
        //00536f2e
        faddp st(2), st(0)
        fxch st(2)
        fstp dword ptr [ecx]
        fxch st(1)
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
        ret 8
    }
}
__declspec(naked) void __fastcall previewPoseMatrix(const NativeScoreVector*, const float*, NativeScoreTransform*) {
    __asm {
        //006f0ff8
        push edi
        //006f0ff9
        push esi
        //006f0ffa
        sub esp, 030h
        //006f0ffd
        mov eax, edx
        //006f0fff
        mov esi, dword ptr [ecx]
        //006f1001
        mov edi, dword ptr [ecx + 4]
        //006f1004
        mov edx, dword ptr [ecx + 8]
        //006f1007
        fld dword ptr [eax]
        //006f1009
        fld dword ptr [eax + 4]
        //006f100c
        fld st(1)
        //006f100e
        fmul st(0), st(0)
        //006f1010
        fld dword ptr [eax + 8]
        //006f1013
        fld st(0)
        //006f1015
        fld st(4)
        //006f1017
        fld dword ptr [eax + 0ch]
        //006f101a
        fld st(0)
        //006f101c
        fmul st(0), st(0)
        //006f101e
        fxch st(5)
        //006f1020
        fadd dword ptr [previewConstant_904b10]
        //006f1026
        fadd st(0), st(5)
        //006f1028
        fxch st(1)
        //006f102a
        fmul st(3), st(0)
        //006f102c
        fxch st(1)
        //006f102e
        fmul dword ptr [previewConstant_904b14]
        //006f1034
        fxch st(2)
        //006f1036
        fmul st(0), st(6)
        //006f1038
        fsub st(0), st(3)
        //006f103a
        fxch st(2)
        //006f103c
        fstp dword ptr [esp]
        //006f103f
        fld st(6)
        //006f1041
        fmul st(0), st(4)
        //006f1043
        fxch st(2)
        //006f1045
        fmul dword ptr [previewConstant_904b14]
        //006f104b
        mov ecx, dword ptr [esp]
        //006f104e
        mov eax, dword ptr [esp + 03ch]
        //006f1052
        fstp dword ptr [esp + 0ch]
        //006f1056
        fld st(5)
        //006f1058
        fmul st(0), st(1)
        //006f105a
        fadd st(2), st(0)
        //006f105c
        fxch st(1)
        //006f105e
        fmul st(0), st(7)
        //006f1060
        fxch st(2)
        //006f1062
        fmul dword ptr [previewConstant_904b14]
        //006f1068
        fstp dword ptr [esp + 018h]
        //006f106c
        fld st(5)
        //006f106e
        fmul st(0), st(7)
        //006f1070
        faddp st(3), st(0)
        //006f1072
        fxch st(2)
        //006f1074
        fmul dword ptr [previewConstant_904b14]
        //006f107a
        fld st(5)
        //006f107c
        fmul st(0), st(0)
        //006f107e
        fxch st(1)
        //006f1080
        fstp dword ptr [esp + 4]
        //006f1084
        fxch st(3)
        //006f1086
        fmul st(6), st(0)
        //006f1088
        fxch st(2)
        //006f108a
        fsubp st(6), st(0)
        //006f108c
        fxch st(2)
        //006f108e
        fadd dword ptr [previewConstant_904b10]
        //006f1094
        fadd st(0), st(3)
        //006f1096
        fmul dword ptr [previewConstant_904b14]
        //006f109c
        fstp dword ptr [esp + 010h]
        //006f10a0
        fld st(3)
        //006f10a2
        fmul st(0), st(1)
        //006f10a4
        fsub st(0), st(2)
        //006f10a6
        fmul dword ptr [previewConstant_904b14]
        //006f10ac
        fxch st(1)
        //006f10ae
        fmul st(4), st(0)
        //006f10b0
        fxch st(2)
        //006f10b2
        faddp st(4), st(0)
        //006f10b4
        fstp dword ptr [esp + 01ch]
        //006f10b8
        fmul st(0), st(0)
        //006f10ba
        fxch st(3)
        //006f10bc
        fmul dword ptr [previewConstant_904b14]
        //006f10c2
        fstp dword ptr [esp + 8]
        //006f10c6
        fxch st(1)
        //006f10c8
        fmul dword ptr [previewConstant_904b14]
        //006f10ce
        fstp dword ptr [esp + 014h]
        //006f10d2
        fxch st(1)
        //006f10d4
        fadd dword ptr [previewConstant_904b10]
        //006f10da
        faddp st(1), st(0)
        //006f10dc
        fmul dword ptr [previewConstant_904b14]
        //006f10e2
        fstp dword ptr [esp + 020h]
        //006f10e6
        mov dword ptr [esp + 024h], esi
        //006f10ea
        mov dword ptr [esp + 028h], edi
        //006f10ee
        mov dword ptr [esp + 02ch], edx
        //006f10f2
        mov dword ptr [eax], ecx
        //006f10f4
        mov ecx, dword ptr [esp + 4]
        //006f10f8
        mov dword ptr [eax + 4], ecx
        //006f10fb
        mov ecx, dword ptr [esp + 8]
        //006f10ff
        mov dword ptr [eax + 8], ecx
        //006f1102
        mov ecx, dword ptr [esp + 0ch]
        //006f1106
        mov dword ptr [eax + 0ch], ecx
        //006f1109
        mov ecx, dword ptr [esp + 010h]
        //006f110d
        mov dword ptr [eax + 010h], ecx
        //006f1110
        mov ecx, dword ptr [esp + 014h]
        //006f1114
        mov dword ptr [eax + 014h], ecx
        //006f1117
        mov ecx, dword ptr [esp + 018h]
        //006f111b
        mov dword ptr [eax + 018h], ecx
        //006f111e
        mov ecx, dword ptr [esp + 01ch]
        //006f1122
        mov dword ptr [eax + 01ch], ecx
        //006f1125
        mov ecx, dword ptr [esp + 020h]
        //006f1129
        mov dword ptr [eax + 020h], ecx
        //006f112c
        mov dword ptr [eax + 024h], esi
        //006f112f
        mov dword ptr [eax + 028h], edi
        //006f1132
        mov dword ptr [eax + 02ch], edx
        //006f1135
        add esp, 030h
        //006f1138
        pop esi
        //006f1139
        pop edi
        //006f113a
        ret 4
    }
}
__declspec(naked) std::uint32_t __fastcall previewDispatch(NativeNewGamePreviewObject*, void*, NativeNewGamePreviewPosition*, float, const char*, NativeScoreVector*, float*, float*) {
    __asm {
        //006f1298
        push edi
        //006f1299
        push esi
        //006f129a
        push ebx
        //006f129b
        sub esp, 018h
        //006f129e
        mov eax, ecx
        //006f12a0
        mov esi, dword ptr [esp + 028h]
        //006f12a4
        xor edx, edx
        //006f12a6
        xor ebx, ebx
        //006f12a8
        mov dword ptr [esi + 4], 0
        //006f12af
        mov ecx, dword ptr [eax + 4]
        //006f12b2
        test ecx, ecx
        //006f12b4
        jle preview_6f12f0
        //006f12b6
        lea edx, [ebx + ebx]
        //006f12b9
        add edx, edx
        //006f12bb
        sub edx, ebx
        //006f12bd
        add edx, edx
        //006f12bf
        add edx, edx
        //006f12c1
        add edx, edx
        //006f12c3
        add edx, edx
        //006f12c5
        add edx, edx
        //006f12c7
        mov esi, edx
        //006f12c9
        mov dword ptr [esp], ebp
        //006f12cc
        mov ebp, eax
        preview_6f12ce:
        //006f12ce
        mov eax, dword ptr [ebp + 8]
        //006f12d1
        mov edi, dword ptr [esi + eax + 04ch]
        //006f12d5
        cmp edi, 3
        //006f12d8
        je preview_6f1404
        preview_6f12de:
        //006f12de
        add esi, 060h
        //006f12e1
        inc ebx
        //006f12e2
        cmp ebx, ecx
        //006f12e4
        jl preview_6f12ce
        //006f12e6
        mov esi, dword ptr [esp + 028h]
        //006f12ea
        mov ebp, dword ptr [esp]
        //006f12ed
        mov edx, dword ptr [esi + 4]
        preview_6f12f0:
        //006f12f0
        cmp edx, 1
        //006f12f3
        jle preview_6f1307
        push offset previewControllerCompare
        //006f12fa
        mov ecx, dword ptr [esi + 8]
        //006f12fd
        push 4
        call previewSortControllers
        //006f1304
        mov edx, dword ptr [esi + 4]
        preview_6f1307:
        //006f1307
        test edx, edx
        //006f1309
        jle preview_6f1393
        push eax
        mov eax, dword ptr [previewScratchPositionCell]
        mov dword ptr [eax], esi
        pop eax
        //006f1315
        cmp dword ptr [esi + 010h], 0
        //006f1319
        je preview_6f1333
        //006f131b
        mov eax, dword ptr [esi + 8]
        //006f131e
        mov ecx, dword ptr [eax]
        //006f1320
        mov edx, dword ptr [ecx]
        //006f1322
        call dword ptr [edx + 0ch]
        //006f1325
        mov ebx, eax
        //006f1327
        mov ecx, dword ptr [esi + 010h]
        //006f132a
        mov edx, dword ptr [ecx]
        //006f132c
        call dword ptr [edx + 0ch]
        //006f132f
        cmp ebx, eax
        //006f1331
        jle preview_6f1344
        preview_6f1333:
        //006f1333
        mov eax, dword ptr [esi + 8]
        //006f1336
        mov ecx, dword ptr [eax]
        //006f1338
        mov edx, dword ptr [ecx]
        //006f133a
        call dword ptr [edx + 010h]
        //006f133d
        movzx eax, al
        //006f1340
        test eax, eax
        //006f1342
        jne preview_6f1389
        preview_6f1344:
        //006f1344
        xor ebx, ebx
        //006f1346
        mov eax, dword ptr [esi + 4]
        //006f1349
        test eax, eax
        //006f134b
        jle preview_6f1361
        preview_6f134d:
        //006f134d
        mov edx, dword ptr [esi + 8]
        //006f1350
        mov ecx, dword ptr [esi + 010h]
        //006f1353
        cmp ecx, dword ptr [edx + ebx*4]
        //006f1356
        je preview_6f13e9
        preview_6f135c:
        //006f135c
        inc ebx
        //006f135d
        cmp ebx, eax
        //006f135f
        jl preview_6f134d
        preview_6f1361:
        //006f1361
        xor ebx, ebx
        //006f1363
        test eax, eax
        //006f1365
        jle preview_6f1382
        preview_6f1367:
        //006f1367
        lea edi, [ebx + ebx]
        //006f136a
        mov edx, dword ptr [esi + 8]
        //006f136d
        mov ecx, dword ptr [edx + ebx*4]
        //006f1370
        mov edx, dword ptr [ecx]
        //006f1372
        call dword ptr [edx + 010h]
        //006f1375
        movzx eax, al
        //006f1378
        test eax, eax
        //006f137a
        jne preview_6f13dc
        //006f137c
        inc ebx
        //006f137d
        cmp ebx, dword ptr [esi + 4]
        //006f1380
        jl preview_6f1367
        preview_6f1382:
        //006f1382
        xor ebx, ebx
        //006f1384
        mov eax, dword ptr [esi + 010h]
        //006f1387
        jmp preview_6f1398
        preview_6f1389:
        //006f1389
        mov eax, dword ptr [esi + 8]
        //006f138c
        mov ebx, dword ptr [eax]
        //006f138e
        mov eax, dword ptr [esi + 010h]
        //006f1391
        jmp preview_6f1398
        preview_6f1393:
        //006f1393
        xor ebx, ebx
        //006f1395
        mov eax, dword ptr [esi + 010h]
        preview_6f1398:
        push eax
        mov eax, dword ptr [previewScratchPositionCell]
        mov dword ptr [eax], esi
        pop eax
        //006f139e
        test ebx, ebx
        //006f13a0
        je preview_6f1582
        //006f13a6
        cmp ebx, eax
        //006f13a8
        je preview_6f13b0
        //006f13aa
        mov eax, dword ptr [ebx]
        //006f13ac
        mov ecx, ebx
        //006f13ae
        call dword ptr [eax]
        preview_6f13b0:
        //006f13b0
        mov dword ptr [esi + 010h], ebx
        //006f13b3
        mov eax, dword ptr [ebx]
        //006f13b5
        lea esi, [esi + 014h]
        //006f13b8
        push dword ptr [esp + 03ch]
        //006f13bc
        mov ecx, ebx
        //006f13be
        push dword ptr [esp + 03ch]
        //006f13c2
        push dword ptr [esp + 03ch]
        //006f13c6
        push esi
        //006f13c7
        push dword ptr [esp + 03ch]
        //006f13cb
        call dword ptr [eax + 4]
        //006f13ce
        mov eax, 1
        //006f13d3
        add esp, 018h
        //006f13d6
        pop ebx
        //006f13d7
        pop esi
        //006f13d8
        pop edi
        //006f13d9
        ret 018h
        preview_6f13dc:
        //006f13dc
        mov eax, edi
        //006f13de
        mov edx, dword ptr [esi + 8]
        //006f13e1
        mov ebx, dword ptr [edx + eax*2]
        //006f13e4
        mov eax, dword ptr [esi + 010h]
        //006f13e7
        jmp preview_6f1398
        preview_6f13e9:
        //006f13e9
        mov eax, dword ptr [ecx]
        //006f13eb
        call dword ptr [eax + 010h]
        //006f13ee
        movzx eax, al
        //006f13f1
        test eax, eax
        //006f13f3
        jne preview_6f13fd
        //006f13f5
        mov eax, dword ptr [esi + 4]
        //006f13f8
        jmp preview_6f135c
        preview_6f13fd:
        //006f13fd
        mov eax, dword ptr [esi + 010h]
        //006f1400
        mov ebx, eax
        //006f1402
        jmp preview_6f1398
        preview_6f1404:
        //006f1404
        mov ecx, dword ptr [esi + eax + 8]
        //006f1408
        test ecx, ecx
        //006f140a
        je preview_6f1578
        //006f1410
        cmp dword ptr [esi + eax + 4], 0
        //006f1415
        jle preview_6f1578
        preview_6f141b:
        //006f141b
        push dword ptr [esp + 030h]
        //006f141f
        push ecx
        //006f1420
        call _stricmp
        //006f1425
        add esp, 8
        //006f1428
        test eax, eax
        //006f142a
        je preview_6f1434
        //006f142c
        mov ecx, dword ptr [ebp + 4]
        //006f142f
        jmp preview_6f12de
        preview_6f1434:
        //006f1434
        mov ecx, dword ptr [ebp + 8]
        //006f1437
        mov edi, dword ptr [esi + ecx + 054h]
        //006f143b
        mov ecx, dword ptr [esi + ecx + 058h]
        //006f143f
        mov dword ptr [esp + 8], ecx
        //006f1443
        test edi, edi
        //006f1445
        jle preview_6f1570
        //006f144b
        mov ecx, dword ptr [esp + 028h]
        //006f144f
        mov eax, dword ptr [ecx + 4]
        //006f1452
        lea edx, [edi + eax]
        //006f1455
        mov ecx, dword ptr [ecx]
        //006f1457
        cmp edx, ecx
        //006f1459
        jg preview_6f149a
        //006f145b
        mov ecx, dword ptr [esp + 8]
        //006f145f
        test ecx, ecx
        //006f1461
        je preview_6f148b
        //006f1463
        add eax, eax
        //006f1465
        add eax, eax
        //006f1467
        mov ecx, dword ptr [esp + 028h]
        //006f146b
        add eax, dword ptr [ecx + 8]
        //006f146e
        lea ecx, [edi + edi]
        //006f1471
        add ecx, ecx
        //006f1473
        push ecx
        //006f1474
        mov ecx, dword ptr [esp + 0ch]
        //006f1478
        push ecx
        //006f1479
        push eax
        //006f147a
        call previewCopyBytes
        //006f147f
        add esp, 0ch
        //006f1482
        mov ecx, dword ptr [esp + 028h]
        //006f1486
        mov edx, dword ptr [ecx + 4]
        //006f1489
        add edx, edi
        preview_6f148b:
        //006f148b
        mov ecx, dword ptr [esp + 028h]
        //006f148f
        mov dword ptr [ecx + 4], edx
        //006f1492
        mov ecx, dword ptr [ebp + 4]
        //006f1495
        jmp preview_6f12de
        preview_6f149a:
        //006f149a
        jle preview_6f14b9
        //006f149c
        lea ecx, [edi + eax + 0fh]
        //006f14a0
        mov eax, 080000001h
        //006f14a5
        imul ecx
        //006f14a7
        add edx, ecx
        //006f14a9
        sar edx, 3
        //006f14ac
        sar ecx, 01fh
        //006f14af
        sub edx, ecx
        //006f14b1
        add edx, edx
        //006f14b3
        add edx, edx
        //006f14b5
        add edx, edx
        //006f14b7
        add edx, edx
        preview_6f14b9:
        //006f14b9
        mov dword ptr [esp + 010h], edi
        //006f14bd
        mov edi, dword ptr [esp + 028h]
        //006f14c1
        mov ecx, dword ptr [edi + 0ch]
        //006f14c4
        mov dword ptr [esp + 4], ecx
        //006f14c8
        add edx, edx
        //006f14ca
        add edx, edx
        //006f14cc
        mov eax, dword ptr [ecx]
        //006f14ce
        push edx
        //006f14cf
        push dword ptr [edi + 8]
        //006f14d2
        mov edi, dword ptr [esp + 018h]
        //006f14d6
        call dword ptr [eax + 020h]
        //006f14d9
        mov dword ptr [esp + 0ch], eax
        //006f14dd
        mov ecx, dword ptr [esp + 4]
        //006f14e1
        mov eax, dword ptr [ecx]
        //006f14e3
        mov edx, dword ptr [esp + 0ch]
        //006f14e7
        push edx
        //006f14e8
        call dword ptr [eax + 8]
        //006f14eb
        mov edx, eax
        //006f14ed
        mov ecx, dword ptr [esp + 0ch]
        //006f14f1
        test ecx, ecx
        //006f14f3
        je preview_6f1540
        //006f14f5
        shr edx, 2
        //006f14f8
        mov eax, dword ptr [esp + 028h]
        //006f14fc
        mov dword ptr [eax], edx
        //006f14fe
        mov dword ptr [eax + 8], ecx
        //006f1501
        mov eax, dword ptr [eax + 4]
        //006f1504
        mov ecx, dword ptr [esp + 8]
        //006f1508
        test ecx, ecx
        //006f150a
        je preview_6f152f
        //006f150c
        add eax, eax
        //006f150e
        add eax, eax
        //006f1510
        lea ecx, [edi + edi]
        //006f1513
        add eax, dword ptr [esp + 0ch]
        //006f1517
        add ecx, ecx
        //006f1519
        push ecx
        //006f151a
        mov ecx, dword ptr [esp + 0ch]
        //006f151e
        push ecx
        //006f151f
        push eax
        //006f1520
        call previewCopyBytes
        //006f1525
        add esp, 0ch
        //006f1528
        mov ecx, dword ptr [esp + 028h]
        //006f152c
        mov eax, dword ptr [ecx + 4]
        preview_6f152f:
        //006f152f
        add edi, eax
        //006f1531
        mov ecx, dword ptr [esp + 028h]
        //006f1535
        mov dword ptr [ecx + 4], edi
        //006f1538
        mov ecx, dword ptr [ebp + 4]
        //006f153b
        jmp preview_6f12de
        preview_6f1540:
        //006f1540
        mov dword ptr [esp + 014h], esi
        //006f1544
        mov edx, dword ptr [esp + 028h]
        //006f1548
        lea ecx, [edx + 8]
        //006f154b
        lea eax, [edx + 4]
        //006f154e
        push 010h
        //006f1550
        mov esi, dword ptr [esp + 0ch]
        //006f1554
        push esi
        //006f1555
        push 4
        //006f1557
        push edi
        //006f1558
        push dword ptr [edx + 4]
        //006f155b
        push dword ptr [edx + 0ch]
        //006f155e
        push eax
        //006f155f
        mov esi, dword ptr [esp + 030h]
        //006f1563
        call previewInsertArray
        //006f1568
        mov ecx, dword ptr [ebp + 4]
        //006f156b
        jmp preview_6f12de
        preview_6f1570:
        //006f1570
        mov ecx, dword ptr [ebp + 4]
        //006f1573
        jmp preview_6f12de
        preview_6f1578:
        //006f1578
        mov ecx, 09bc520h
        //006f157d
        jmp preview_6f141b
        preview_6f1582:
        //006f1582
        mov dword ptr [esi + 010h], 0
        //006f1589
        xor eax, eax
        //006f158b
        add esp, 018h
        //006f158e
        pop ebx
        //006f158f
        pop esi
        //006f1590
        pop edi
        //006f1591
        ret 018h
    }
}
