extern "C" {
void __cdecl lrcMeshPackingHandler0069b4cc();
void __cdecl lrcMeshPackingHandler0069f48c();
void __cdecl lrcMeshPackingHandler0069f3e8();
}
void meshPackingNative0069a968();
void meshPackingNative0069ae14();
void meshPackingNative0069b4cc();
void meshPackingNative0069f48c();
void meshPackingNative0069f3e8();
alignas(8) const std::uint8_t packingData009043c8[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0};
__declspec(naked) void meshPackingNative0069a968() {
    __asm {
        //0069a968 57
        push edi
        //0069a969 56
        push esi
        //0069a96a 55
        push ebp
        //0069a96b 53
        push ebx
        //0069a96c 83ec0c
        sub esp, 0ch
        //0069a96f 8be9
        mov ebp, ecx
        //0069a971 8b5c2420
        mov ebx, dword ptr [esp + 020h]
        //0069a975 3b5d14
        cmp ebx, dword ptr [ebp + 014h]
        //0069a978 750f
        jne packing_69a989
        //0069a97a b801000000
        mov eax, 1
        //0069a97f 83c40c
        add esp, 0ch
        //0069a982 5b
        pop ebx
        //0069a983 5d
        pop ebp
        //0069a984 5e
        pop esi
        //0069a985 5f
        pop edi
        //0069a986 c20400
        ret 4
        packing_69a989:
        //0069a989 3b5d10
        cmp ebx, dword ptr [ebp + 010h]
        //0069a98c 7f05
        jg packing_69a993
        //0069a98e 895d14
        mov dword ptr [ebp + 014h], ebx
        //0069a991 eb3c
        jmp packing_69a9cf
        packing_69a993:
        //0069a993 8b7d1c
        mov edi, dword ptr [ebp + 01ch]
        //0069a996 8d049b
        lea eax, [ebx + ebx*4]
        //0069a999 03c0
        add eax, eax
        //0069a99b 03c0
        add eax, eax
        //0069a99d 8b17
        mov edx, dword ptr [edi]
        //0069a99f 8bcf
        mov ecx, edi
        //0069a9a1 50
        push eax
        //0069a9a2 ff7518
        push dword ptr [ebp + 018h]
        //0069a9a5 ff5220
        call dword ptr [edx + 020h]
        //0069a9a8 8bf0
        mov esi, eax
        //0069a9aa 8b17
        mov edx, dword ptr [edi]
        //0069a9ac 8bcf
        mov ecx, edi
        //0069a9ae 56
        push esi
        //0069a9af ff5208
        call dword ptr [edx + 8]
        //0069a9b2 8bd0
        mov edx, eax
        //0069a9b4 85f6
        test esi, esi
        //0069a9b6 0f84fb030000
        je packing_69adb7
        //0069a9bc 895d14
        mov dword ptr [ebp + 014h], ebx
        //0069a9bf b8cdcccccc
        mov eax, 0cccccccdh
        //0069a9c4 f7e2
        mul edx
        //0069a9c6 c1ea04
        shr edx, 4
        //0069a9c9 895510
        mov dword ptr [ebp + 010h], edx
        //0069a9cc 897518
        mov dword ptr [ebp + 018h], esi
        packing_69a9cf:
        //0069a9cf 8bbdd4010000
        mov edi, dword ptr [ebp + 01d4h]
        //0069a9d5 85ff
        test edi, edi
        //0069a9d7 7471
        je packing_69aa4a
        //0069a9d9 3bfb
        cmp edi, ebx
        //0069a9db 746d
        je packing_69aa4a
        //0069a9dd 3b9dd0010000
        cmp ebx, dword ptr [ebp + 01d0h]
        //0069a9e3 7f0a
        jg packing_69a9ef
        //0069a9e5 8bd3
        mov edx, ebx
        //0069a9e7 899dd4010000
        mov dword ptr [ebp + 01d4h], ebx
        //0069a9ed eb41
        jmp packing_69aa30
        packing_69a9ef:
        //0069a9ef 8b8ddc010000
        mov ecx, dword ptr [ebp + 01dch]
        //0069a9f5 8b01
        mov eax, dword ptr [ecx]
        //0069a9f7 894c2408
        mov dword ptr [esp + 8], ecx
        //0069a9fb 53
        push ebx
        //0069a9fc ffb5d8010000
        push dword ptr [ebp + 01d8h]
        //0069aa02 ff5020
        call dword ptr [eax + 020h]
        //0069aa05 8bf0
        mov esi, eax
        //0069aa07 8b4c2408
        mov ecx, dword ptr [esp + 8]
        //0069aa0b 8b11
        mov edx, dword ptr [ecx]
        //0069aa0d 56
        push esi
        //0069aa0e ff5208
        call dword ptr [edx + 8]
        //0069aa11 85f6
        test esi, esi
        //0069aa13 0f849e030000
        je packing_69adb7
        //0069aa19 899dd4010000
        mov dword ptr [ebp + 01d4h], ebx
        //0069aa1f 8bd3
        mov edx, ebx
        //0069aa21 c1e800
        shr eax, 0
        //0069aa24 8985d0010000
        mov dword ptr [ebp + 01d0h], eax
        //0069aa2a 89b5d8010000
        mov dword ptr [ebp + 01d8h], esi
        packing_69aa30:
        //0069aa30 2bd7
        sub edx, edi
        //0069aa32 85d2
        test edx, edx
        //0069aa34 7e14
        jle packing_69aa4a
        //0069aa36 8b85d8010000
        mov eax, dword ptr [ebp + 01d8h]
        //0069aa3c 03c7
        add eax, edi
        //0069aa3e 52
        push edx
        //0069aa3f 6a07
        push 7
        //0069aa41 50
        push eax
        //0069aa42 e8d9351200
        call packingFillBytes
        //0069aa47 83c40c
        add esp, 0ch
        packing_69aa4a:
        //0069aa4a 8bbd74010000
        mov edi, dword ptr [ebp + 0174h]
        //0069aa50 85ff
        test edi, edi
        //0069aa52 0f84a8000000
        je packing_69ab00
        //0069aa58 3bfb
        cmp edi, ebx
        //0069aa5a 0f84a0000000
        je packing_69ab00
        //0069aa60 3b9d70010000
        cmp ebx, dword ptr [ebp + 0170h]
        //0069aa66 7f0a
        jg packing_69aa72
        //0069aa68 8bcb
        mov ecx, ebx
        //0069aa6a 899d74010000
        mov dword ptr [ebp + 0174h], ebx
        //0069aa70 eb54
        jmp packing_69aac6
        packing_69aa72:
        //0069aa72 8b8d7c010000
        mov ecx, dword ptr [ebp + 017ch]
        //0069aa78 8d041b
        lea eax, [ebx + ebx]
        //0069aa7b 03c0
        add eax, eax
        //0069aa7d 894c2408
        mov dword ptr [esp + 8], ecx
        //0069aa81 8d1400
        lea edx, [eax + eax]
        //0069aa84 03d0
        add edx, eax
        //0069aa86 8b31
        mov esi, dword ptr [ecx]
        //0069aa88 52
        push edx
        //0069aa89 ffb578010000
        push dword ptr [ebp + 0178h]
        //0069aa8f ff5620
        call dword ptr [esi + 020h]
        //0069aa92 8bf0
        mov esi, eax
        //0069aa94 8b4c2408
        mov ecx, dword ptr [esp + 8]
        //0069aa98 8b11
        mov edx, dword ptr [ecx]
        //0069aa9a 56
        push esi
        //0069aa9b ff5208
        call dword ptr [edx + 8]
        //0069aa9e 8bd0
        mov edx, eax
        //0069aaa0 85f6
        test esi, esi
        //0069aaa2 0f840f030000
        je packing_69adb7
        //0069aaa8 899d74010000
        mov dword ptr [ebp + 0174h], ebx
        //0069aaae 8bcb
        mov ecx, ebx
        //0069aab0 b8abaaaaaa
        mov eax, 0aaaaaaabh
        //0069aab5 f7e2
        mul edx
        //0069aab7 c1ea03
        shr edx, 3
        //0069aaba 899570010000
        mov dword ptr [ebp + 0170h], edx
        //0069aac0 89b578010000
        mov dword ptr [ebp + 0178h], esi
        packing_69aac6:
        //0069aac6 8bc1
        mov eax, ecx
        //0069aac8 2bc7
        sub eax, edi
        //0069aaca 85c0
        test eax, eax
        //0069aacc 7e32
        jle packing_69ab00
        //0069aace 8d143f
        lea edx, [edi + edi]
        //0069aad1 03d2
        add edx, edx
        //0069aad3 8d0412
        lea eax, [edx + edx]
        //0069aad6 03c2
        add eax, edx
        //0069aad8 f7df
        neg edi
        //0069aada 03ff
        add edi, edi
        //0069aadc 038578010000
        add eax, dword ptr [ebp + 0178h]
        //0069aae2 03ff
        add edi, edi
        //0069aae4 8d343f
        lea esi, [edi + edi]
        //0069aae7 03f7
        add esi, edi
        //0069aae9 03c9
        add ecx, ecx
        //0069aaeb 03c9
        add ecx, ecx
        //0069aaed 8d3c09
        lea edi, [ecx + ecx]
        //0069aaf0 03f9
        add edi, ecx
        //0069aaf2 03f7
        add esi, edi
        //0069aaf4 56
        push esi
        //0069aaf5 6a00
        push 0
        //0069aaf7 50
        push eax
        //0069aaf8 e823351200
        call packingFillBytes
        //0069aafd 83c40c
        add esp, 0ch
        packing_69ab00:
        //0069ab00 8bbda4010000
        mov edi, dword ptr [ebp + 01a4h]
        //0069ab06 85ff
        test edi, edi
        //0069ab08 0f84ab000000
        je packing_69abb9
        //0069ab0e 3bfb
        cmp edi, ebx
        //0069ab10 0f84a3000000
        je packing_69abb9
        //0069ab16 3b9da0010000
        cmp ebx, dword ptr [ebp + 01a0h]
        //0069ab1c 7f0a
        jg packing_69ab28
        //0069ab1e 8bcb
        mov ecx, ebx
        //0069ab20 899da4010000
        mov dword ptr [ebp + 01a4h], ebx
        //0069ab26 eb54
        jmp packing_69ab7c
        packing_69ab28:
        //0069ab28 8b8dac010000
        mov ecx, dword ptr [ebp + 01ach]
        //0069ab2e 8d041b
        lea eax, [ebx + ebx]
        //0069ab31 03c0
        add eax, eax
        //0069ab33 894c2408
        mov dword ptr [esp + 8], ecx
        //0069ab37 8d1400
        lea edx, [eax + eax]
        //0069ab3a 03d0
        add edx, eax
        //0069ab3c 8b31
        mov esi, dword ptr [ecx]
        //0069ab3e 52
        push edx
        //0069ab3f ffb5a8010000
        push dword ptr [ebp + 01a8h]
        //0069ab45 ff5620
        call dword ptr [esi + 020h]
        //0069ab48 8bf0
        mov esi, eax
        //0069ab4a 8b4c2408
        mov ecx, dword ptr [esp + 8]
        //0069ab4e 8b11
        mov edx, dword ptr [ecx]
        //0069ab50 56
        push esi
        //0069ab51 ff5208
        call dword ptr [edx + 8]
        //0069ab54 8bd0
        mov edx, eax
        //0069ab56 85f6
        test esi, esi
        //0069ab58 0f8459020000
        je packing_69adb7
        //0069ab5e 899da4010000
        mov dword ptr [ebp + 01a4h], ebx
        //0069ab64 8bcb
        mov ecx, ebx
        //0069ab66 b8abaaaaaa
        mov eax, 0aaaaaaabh
        //0069ab6b f7e2
        mul edx
        //0069ab6d c1ea03
        shr edx, 3
        //0069ab70 8995a0010000
        mov dword ptr [ebp + 01a0h], edx
        //0069ab76 89b5a8010000
        mov dword ptr [ebp + 01a8h], esi
        packing_69ab7c:
        //0069ab7c 8bc1
        mov eax, ecx
        //0069ab7e 2bc7
        sub eax, edi
        //0069ab80 85c0
        test eax, eax
        //0069ab82 7e35
        jle packing_69abb9
        //0069ab84 8d043f
        lea eax, [edi + edi]
        //0069ab87 03c0
        add eax, eax
        //0069ab89 8d3400
        lea esi, [eax + eax]
        //0069ab8c 03f0
        add esi, eax
        //0069ab8e 8b95a8010000
        mov edx, dword ptr [ebp + 01a8h]
        //0069ab94 8d1432
        lea edx, [edx + esi]
        //0069ab97 f7df
        neg edi
        //0069ab99 03ff
        add edi, edi
        //0069ab9b 03ff
        add edi, edi
        //0069ab9d 8d043f
        lea eax, [edi + edi]
        //0069aba0 03c7
        add eax, edi
        //0069aba2 03c9
        add ecx, ecx
        //0069aba4 03c9
        add ecx, ecx
        //0069aba6 8d3c09
        lea edi, [ecx + ecx]
        //0069aba9 03f9
        add edi, ecx
        //0069abab 03c7
        add eax, edi
        //0069abad 50
        push eax
        //0069abae 6a00
        push 0
        //0069abb0 52
        push edx
        //0069abb1 e86a341200
        call packingFillBytes
        //0069abb6 83c40c
        add esp, 0ch
        packing_69abb9:
        //0069abb9 8dbdc4000000
        lea edi, [ebp + 0c4h]
        //0069abbf 8db564010000
        lea esi, [ebp + 0164h]
        //0069abc5 892c24
        mov dword ptr [esp], ebp
        packing_69abc8:
        //0069abc8 8b2f
        mov ebp, dword ptr [edi]
        //0069abca 85ed
        test ebp, ebp
        //0069abcc 0f849e000000
        je packing_69ac70
        //0069abd2 3beb
        cmp ebp, ebx
        //0069abd4 0f8496000000
        je packing_69ac70
        //0069abda 3b5ffc
        cmp ebx, dword ptr [edi - 4]
        //0069abdd 7f06
        jg packing_69abe5
        //0069abdf 8bcb
        mov ecx, ebx
        //0069abe1 891f
        mov dword ptr [edi], ebx
        //0069abe3 eb52
        jmp packing_69ac37
        packing_69abe5:
        //0069abe5 8b4f08
        mov ecx, dword ptr [edi + 8]
        //0069abe8 8d041b
        lea eax, [ebx + ebx]
        //0069abeb 03c0
        add eax, eax
        //0069abed 894c2408
        mov dword ptr [esp + 8], ecx
        //0069abf1 8d1400
        lea edx, [eax + eax]
        //0069abf4 03d0
        add edx, eax
        //0069abf6 8b01
        mov eax, dword ptr [ecx]
        //0069abf8 52
        push edx
        //0069abf9 ff7704
        push dword ptr [edi + 4]
        //0069abfc ff5020
        call dword ptr [eax + 020h]
        //0069abff 89442404
        mov dword ptr [esp + 4], eax
        //0069ac03 8b4c2408
        mov ecx, dword ptr [esp + 8]
        //0069ac07 8b01
        mov eax, dword ptr [ecx]
        //0069ac09 8b542404
        mov edx, dword ptr [esp + 4]
        //0069ac0d 52
        push edx
        //0069ac0e ff5008
        call dword ptr [eax + 8]
        //0069ac11 8bd0
        mov edx, eax
        //0069ac13 8b4c2404
        mov ecx, dword ptr [esp + 4]
        //0069ac17 85c9
        test ecx, ecx
        //0069ac19 0f848c010000
        je packing_69adab
        //0069ac1f 891f
        mov dword ptr [edi], ebx
        //0069ac21 8bcb
        mov ecx, ebx
        //0069ac23 b8abaaaaaa
        mov eax, 0aaaaaaabh
        //0069ac28 f7e2
        mul edx
        //0069ac2a c1ea03
        shr edx, 3
        //0069ac2d 8957fc
        mov dword ptr [edi - 4], edx
        //0069ac30 8b442404
        mov eax, dword ptr [esp + 4]
        //0069ac34 894704
        mov dword ptr [edi + 4], eax
        packing_69ac37:
        //0069ac37 8bc1
        mov eax, ecx
        //0069ac39 2bc5
        sub eax, ebp
        //0069ac3b 85c0
        test eax, eax
        //0069ac3d 7e31
        jle packing_69ac70
        //0069ac3f 8d442d00
        lea eax, [ebp + ebp]
        //0069ac43 03c0
        add eax, eax
        //0069ac45 8d1400
        lea edx, [eax + eax]
        //0069ac48 03d0
        add edx, eax
        //0069ac4a f7dd
        neg ebp
        //0069ac4c 03ed
        add ebp, ebp
        //0069ac4e 035704
        add edx, dword ptr [edi + 4]
        //0069ac51 03ed
        add ebp, ebp
        //0069ac53 8d442d00
        lea eax, [ebp + ebp]
        //0069ac57 03c5
        add eax, ebp
        //0069ac59 03c9
        add ecx, ecx
        //0069ac5b 03c9
        add ecx, ecx
        //0069ac5d 8d2c09
        lea ebp, [ecx + ecx]
        //0069ac60 03e9
        add ebp, ecx
        //0069ac62 03c5
        add eax, ebp
        //0069ac64 50
        push eax
        //0069ac65 6a00
        push 0
        //0069ac67 52
        push edx
        //0069ac68 e8b3331200
        call packingFillBytes
        //0069ac6d 83c40c
        add esp, 0ch
        packing_69ac70:
        //0069ac70 83c710
        add edi, 010h
        //0069ac73 3bf7
        cmp esi, edi
        //0069ac75 0f874dffffff
        ja packing_69abc8
        //0069ac7b 8b2c24
        mov ebp, dword ptr [esp]
        //0069ac7e 33ff
        xor edi, edi
        //0069ac80 8b85e4010000
        mov eax, dword ptr [ebp + 01e4h]
        //0069ac86 85c0
        test eax, eax
        //0069ac88 0f8e02010000
        jle packing_69ad90
        //0069ac8e 8d143f
        lea edx, [edi + edi]
        //0069ac91 03d2
        add edx, edx
        //0069ac93 8d34d2
        lea esi, [edx + edx*8]
        //0069ac96 892c24
        mov dword ptr [esp], ebp
        packing_69ac99:
        //0069ac99 8b1424
        mov edx, dword ptr [esp]
        //0069ac9c 8baae8010000
        mov ebp, dword ptr [edx + 01e8h]
        //0069aca2 8b5c2e04
        mov ebx, dword ptr [esi + ebp + 4]
        //0069aca6 85db
        test ebx, ebx
        //0069aca8 0f84d6000000
        je packing_69ad84
        //0069acae 8b542420
        mov edx, dword ptr [esp + 020h]
        //0069acb2 3bda
        cmp ebx, edx
        //0069acb4 0f84ca000000
        je packing_69ad84
        //0069acba 8b442420
        mov eax, dword ptr [esp + 020h]
        //0069acbe 3b042e
        cmp eax, dword ptr [esi + ebp]
        //0069acc1 7f0a
        jg packing_69accd
        //0069acc3 8b442420
        mov eax, dword ptr [esp + 020h]
        //0069acc7 89442e04
        mov dword ptr [esi + ebp + 4], eax
        //0069accb eb5d
        jmp packing_69ad2a
        packing_69accd:
        //0069accd 8b4c2e0c
        mov ecx, dword ptr [esi + ebp + 0ch]
        //0069acd1 8b442420
        mov eax, dword ptr [esp + 020h]
        //0069acd5 8d0400
        lea eax, [eax + eax]
        //0069acd8 894c2408
        mov dword ptr [esp + 8], ecx
        //0069acdc 03c0
        add eax, eax
        //0069acde 8d1400
        lea edx, [eax + eax]
        //0069ace1 03d0
        add edx, eax
        //0069ace3 8b01
        mov eax, dword ptr [ecx]
        //0069ace5 52
        push edx
        //0069ace6 ff742e08
        push dword ptr [esi + ebp + 8]
        //0069acea ff5020
        call dword ptr [eax + 020h]
        //0069aced 89442404
        mov dword ptr [esp + 4], eax
        //0069acf1 8b4c2408
        mov ecx, dword ptr [esp + 8]
        //0069acf5 8b01
        mov eax, dword ptr [ecx]
        //0069acf7 8b542404
        mov edx, dword ptr [esp + 4]
        //0069acfb 52
        push edx
        //0069acfc ff5008
        call dword ptr [eax + 8]
        //0069acff 8bd0
        mov edx, eax
        //0069ad01 8b4c2404
        mov ecx, dword ptr [esp + 4]
        //0069ad05 85c9
        test ecx, ecx
        //0069ad07 0f8492000000
        je packing_69ad9f
        //0069ad0d 8b4c2420
        mov ecx, dword ptr [esp + 020h]
        //0069ad11 b8abaaaaaa
        mov eax, 0aaaaaaabh
        //0069ad16 894c2e04
        mov dword ptr [esi + ebp + 4], ecx
        //0069ad1a f7e2
        mul edx
        //0069ad1c c1ea03
        shr edx, 3
        //0069ad1f 8b442404
        mov eax, dword ptr [esp + 4]
        //0069ad23 89142e
        mov dword ptr [esi + ebp], edx
        //0069ad26 89442e08
        mov dword ptr [esi + ebp + 8], eax
        packing_69ad2a:
        //0069ad2a 8b1424
        mov edx, dword ptr [esp]
        //0069ad2d 8b92e8010000
        mov edx, dword ptr [edx + 01e8h]
        //0069ad33 8b4c1604
        mov ecx, dword ptr [esi + edx + 4]
        //0069ad37 8bc1
        mov eax, ecx
        //0069ad39 2bc3
        sub eax, ebx
        //0069ad3b 85c0
        test eax, eax
        //0069ad3d 7e3c
        jle packing_69ad7b
        //0069ad3f 8d2c1b
        lea ebp, [ebx + ebx]
        //0069ad42 03ed
        add ebp, ebp
        //0069ad44 8d442d00
        lea eax, [ebp + ebp]
        //0069ad48 03c5
        add eax, ebp
        //0069ad4a f7db
        neg ebx
        //0069ad4c 03db
        add ebx, ebx
        //0069ad4e 03441608
        add eax, dword ptr [esi + edx + 8]
        //0069ad52 03db
        add ebx, ebx
        //0069ad54 8d141b
        lea edx, [ebx + ebx]
        //0069ad57 03d3
        add edx, ebx
        //0069ad59 03c9
        add ecx, ecx
        //0069ad5b 03c9
        add ecx, ecx
        //0069ad5d 8d1c09
        lea ebx, [ecx + ecx]
        //0069ad60 03d9
        add ebx, ecx
        //0069ad62 03d3
        add edx, ebx
        //0069ad64 52
        push edx
        //0069ad65 6a00
        push 0
        //0069ad67 50
        push eax
        //0069ad68 e8b3321200
        call packingFillBytes
        //0069ad6d 83c40c
        add esp, 0ch
        //0069ad70 8b0424
        mov eax, dword ptr [esp]
        //0069ad73 8b80e4010000
        mov eax, dword ptr [eax + 01e4h]
        //0069ad79 eb09
        jmp packing_69ad84
        packing_69ad7b:
        //0069ad7b 8b0424
        mov eax, dword ptr [esp]
        //0069ad7e 8b80e4010000
        mov eax, dword ptr [eax + 01e4h]
        packing_69ad84:
        //0069ad84 83c624
        add esi, 024h
        //0069ad87 47
        inc edi
        //0069ad88 3bf8
        cmp edi, eax
        //0069ad8a 0f8c09ffffff
        jl packing_69ac99
        packing_69ad90:
        //0069ad90 b801000000
        mov eax, 1
        //0069ad95 83c40c
        add esp, 0ch
        //0069ad98 5b
        pop ebx
        //0069ad99 5d
        pop ebp
        //0069ad9a 5e
        pop esi
        //0069ad9b 5f
        pop edi
        //0069ad9c c20400
        ret 4
        packing_69ad9f:
        //0069ad9f 33c0
        xor eax, eax
        //0069ada1 83c40c
        add esp, 0ch
        //0069ada4 5b
        pop ebx
        //0069ada5 5d
        pop ebp
        //0069ada6 5e
        pop esi
        //0069ada7 5f
        pop edi
        //0069ada8 c20400
        ret 4
        packing_69adab:
        //0069adab 33c0
        xor eax, eax
        //0069adad 83c40c
        add esp, 0ch
        //0069adb0 5b
        pop ebx
        //0069adb1 5d
        pop ebp
        //0069adb2 5e
        pop esi
        //0069adb3 5f
        pop edi
        //0069adb4 c20400
        ret 4
        packing_69adb7:
        //0069adb7 33c0
        xor eax, eax
        //0069adb9 83c40c
        add esp, 0ch
        //0069adbc 5b
        pop ebx
        //0069adbd 5d
        pop ebp
        //0069adbe 5e
        pop esi
        //0069adbf 5f
        pop edi
        //0069adc0 c20400
        ret 4
    }
}
__declspec(naked) void meshPackingNative0069ae14() {
    __asm {
        //0069ae14 57
        push edi
        //0069ae15 56
        push esi
        //0069ae16 55
        push ebp
        //0069ae17 53
        push ebx
        //0069ae18 56
        push esi
        //0069ae19 8be9
        mov ebp, ecx
        //0069ae1b 8bcd
        mov ecx, ebp
        //0069ae1d e866010000
        call packingBuildFaceNormals
        //0069ae22 85c0
        test eax, eax
        //0069ae24 7508
        jne packing_69ae2e
        packing_69ae26:
        //0069ae26 33c0
        xor eax, eax
        //0069ae28 59
        pop ecx
        //0069ae29 5b
        pop ebx
        //0069ae2a 5d
        pop ebp
        //0069ae2b 5e
        pop esi
        //0069ae2c 5f
        pop edi
        //0069ae2d c3
        ret
        packing_69ae2e:
        //0069ae2e 8b9d94010000
        mov ebx, dword ptr [ebp + 0194h]
        //0069ae34 3b9dc4010000
        cmp ebx, dword ptr [ebp + 01c4h]
        //0069ae3a 7466
        je packing_69aea2
        //0069ae3c 3b9dc0010000
        cmp ebx, dword ptr [ebp + 01c0h]
        //0069ae42 7f0e
        jg packing_69ae52
        //0069ae44 899dc4010000
        mov dword ptr [ebp + 01c4h], ebx
        //0069ae4a 8b9d94010000
        mov ebx, dword ptr [ebp + 0194h]
        //0069ae50 eb50
        jmp packing_69aea2
        packing_69ae52:
        //0069ae52 8bbdcc010000
        mov edi, dword ptr [ebp + 01cch]
        //0069ae58 8d041b
        lea eax, [ebx + ebx]
        //0069ae5b 03c0
        add eax, eax
        //0069ae5d 8d1400
        lea edx, [eax + eax]
        //0069ae60 03d0
        add edx, eax
        //0069ae62 8b37
        mov esi, dword ptr [edi]
        //0069ae64 52
        push edx
        //0069ae65 8bcf
        mov ecx, edi
        //0069ae67 ffb5c8010000
        push dword ptr [ebp + 01c8h]
        //0069ae6d ff5620
        call dword ptr [esi + 020h]
        //0069ae70 8bf0
        mov esi, eax
        //0069ae72 8b17
        mov edx, dword ptr [edi]
        //0069ae74 8bcf
        mov ecx, edi
        //0069ae76 56
        push esi
        //0069ae77 ff5208
        call dword ptr [edx + 8]
        //0069ae7a 8bd0
        mov edx, eax
        //0069ae7c 85f6
        test esi, esi
        //0069ae7e 74a6
        je packing_69ae26
        //0069ae80 899dc4010000
        mov dword ptr [ebp + 01c4h], ebx
        //0069ae86 b8abaaaaaa
        mov eax, 0aaaaaaabh
        //0069ae8b 8b9d94010000
        mov ebx, dword ptr [ebp + 0194h]
        //0069ae91 f7e2
        mul edx
        //0069ae93 c1ea03
        shr edx, 3
        //0069ae96 8995c0010000
        mov dword ptr [ebp + 01c0h], edx
        //0069ae9c 89b5c8010000
        mov dword ptr [ebp + 01c8h], esi
        packing_69aea2:
        //0069aea2 33d2
        xor edx, edx
        //0069aea4 85db
        test ebx, ebx
        //0069aea6 0f8eb5000000
        jle packing_69af61
        //0069aeac d905c8439000
        fld dword ptr [packingData009043c8]
        //0069aeb2 8d0412
        lea eax, [edx + edx]
        //0069aeb5 03c0
        add eax, eax
        //0069aeb7 8d3400
        lea esi, [eax + eax]
        //0069aeba 03f0
        add esi, eax
        packing_69aebc:
        //0069aebc d905c8439000
        fld dword ptr [packingData009043c8]
        //0069aec2 8b8598010000
        mov eax, dword ptr [ebp + 0198h]
        //0069aec8 8b3c90
        mov edi, dword ptr [eax + edx*4]
        //0069aecb d905c8439000
        fld dword ptr [packingData009043c8]
        //0069aed1 8b8588010000
        mov eax, dword ptr [ebp + 0188h]
        //0069aed7 8b1cb8
        mov ebx, dword ptr [eax + edi*4]
        //0069aeda d905c8439000
        fld dword ptr [packingData009043c8]
        //0069aee0 85db
        test ebx, ebx
        //0069aee2 7439
        je packing_69af1d
        //0069aee4 8b8db8010000
        mov ecx, dword ptr [ebp + 01b8h]
        //0069aeea 8d44b804
        lea eax, [eax + edi*4 + 4]
        //0069aeee 892c24
        mov dword ptr [esp], ebp
        packing_69aef1:
        //0069aef1 8b28
        mov ebp, dword ptr [eax]
        //0069aef3 03ed
        add ebp, ebp
        //0069aef5 03ed
        add ebp, ebp
        //0069aef7 8d7c2d00
        lea edi, [ebp + ebp]
        //0069aefb 03fd
        add edi, ebp
        //0069aefd 83c004
        add eax, 4
        //0069af00 d9ca
        fxch st(2)
        //0069af02 d8040f
        fadd dword ptr [edi + ecx]
        //0069af05 4b
        dec ebx
        //0069af06 d9c9
        fxch st(1)
        //0069af08 d8440f04
        fadd dword ptr [edi + ecx + 4]
        //0069af0c d9ca
        fxch st(2)
        //0069af0e d8440f08
        fadd dword ptr [edi + ecx + 8]
        //0069af12 d9ca
        fxch st(2)
        //0069af14 d9c9
        fxch st(1)
        //0069af16 d9ca
        fxch st(2)
        //0069af18 75d7
        jne packing_69aef1
        //0069af1a 8b2c24
        mov ebp, dword ptr [esp]
        packing_69af1d:
        //0069af1d d9c2
        fld st(2)
        //0069af1f d8c8
        fmul st(0), st(0)
        //0069af21 d9c2
        fld st(2)
        //0069af23 d8c8
        fmul st(0), st(0)
        //0069af25 dec1
        faddp st(1), st(0)
        //0069af27 d9c1
        fld st(1)
        //0069af29 d8c8
        fmul st(0), st(0)
        //0069af2b dec1
        faddp st(1), st(0)
        //0069af2d d9fa
        fsqrt
        //0069af2f d8d4
        fcom st(4)
        //0069af31 dfe0
        fnstsw ax
        //0069af33 9e
        sahf
        //0069af34 7436
        je packing_69af6c
        //0069af36 dcfb
        fdiv st(3), st(0)
        //0069af38 dcfa
        fdiv st(2), st(0)
        //0069af3a def9
        fdivp st(1), st(0)
        packing_69af3c:
        //0069af3c 8b85c8010000
        mov eax, dword ptr [ebp + 01c8h]
        //0069af42 42
        inc edx
        //0069af43 d9ca
        fxch st(2)
        //0069af45 d91c06
        fstp dword ptr [esi + eax]
        //0069af48 d95c0604
        fstp dword ptr [esi + eax + 4]
        //0069af4c d95c0608
        fstp dword ptr [esi + eax + 8]
        //0069af50 83c60c
        add esi, 0ch
        //0069af53 3b9594010000
        cmp edx, dword ptr [ebp + 0194h]
        //0069af59 0f8c5dffffff
        jl packing_69aebc
        //0069af5f ddd8
        fstp st(0)
        packing_69af61:
        //0069af61 b801000000
        mov eax, 1
        //0069af66 59
        pop ecx
        //0069af67 5b
        pop ebx
        //0069af68 5d
        pop ebp
        //0069af69 5e
        pop esi
        //0069af6a 5f
        pop edi
        //0069af6b c3
        ret
        packing_69af6c:
        //0069af6c ddd9
        fstp st(1)
        //0069af6e ddd9
        fstp st(1)
        //0069af70 ddd9
        fstp st(1)
        //0069af72 ddd8
        fstp st(0)
        //0069af74 d905c8439000
        fld dword ptr [packingData009043c8]
        //0069af7a d905c8439000
        fld dword ptr [packingData009043c8]
        //0069af80 d905c8439000
        fld dword ptr [packingData009043c8]
        //0069af86 ebb4
        jmp packing_69af3c
    }
}
__declspec(naked) void meshPackingNative0069b4cc() {
    __asm {
        //0069b4cc 55
        push ebp
        //0069b4cd 8bec
        mov ebp, esp
        //0069b4cf 6aff
        push -1
        //0069b4d1 680e4f8d00
        push offset lrcMeshPackingHandler0069b4cc
        //0069b4d6 64a100000000
        mov eax, dword ptr fs:[0]
        //0069b4dc 50
        push eax
        //0069b4dd 64892500000000
        mov dword ptr fs:[0], esp
        //0069b4e4 83ec40
        sub esp, 040h
        //0069b4e7 8965f0
        mov dword ptr [ebp - 010h], esp
        //0069b4ea 897dc8
        mov dword ptr [ebp - 038h], edi
        //0069b4ed 8975cc
        mov dword ptr [ebp - 034h], esi
        //0069b4f0 895dd0
        mov dword ptr [ebp - 030h], ebx
        //0069b4f3 894de4
        mov dword ptr [ebp - 01ch], ecx
        //0069b4f6 8b4510
        mov eax, dword ptr [ebp + 010h]
        //0069b4f9 85c0
        test eax, eax
        //0069b4fb 8945e8
        mov dword ptr [ebp - 018h], eax
        //0069b4fe 0f8ceb050000
        jl packing_69baef
        packing_69b504:
        //0069b504 8bd9
        mov ebx, ecx
        //0069b506 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b509 8b0d386a9b00
        mov ecx, dword ptr [temporaryAllocator]
        //0069b50f c783b401000000000000
        mov dword ptr [ebx + 01b4h], 0
        //0069b519 8d1c80
        lea ebx, [eax + eax*4]
        //0069b51c 03db
        add ebx, ebx
        //0069b51e 03db
        add ebx, ebx
        //0069b520 8b11
        mov edx, dword ptr [ecx]
        //0069b522 53
        push ebx
        //0069b523 ff5210
        call dword ptr [edx + 010h]
        //0069b526 8945dc
        mov dword ptr [ebp - 024h], eax
        //0069b529 85c0
        test eax, eax
        //0069b52b 0f8495050000
        je packing_69bac6
        //0069b531 8b450c
        mov eax, dword ptr [ebp + 0ch]
        //0069b534 8d0c80
        lea ecx, [eax + eax*4]
        //0069b537 03c9
        add ecx, ecx
        //0069b539 03c9
        add ecx, ecx
        //0069b53b 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069b53e 034a18
        add ecx, dword ptr [edx + 018h]
        //0069b541 53
        push ebx
        //0069b542 51
        push ecx
        //0069b543 8b5ddc
        mov ebx, dword ptr [ebp - 024h]
        //0069b546 53
        push ebx
        //0069b547 e814291200
        call packingCopyBytes
        //0069b54c 83c40c
        add esp, 0ch
        //0069b54f 33f6
        xor esi, esi
        //0069b551 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b554 85c0
        test eax, eax
        //0069b556 7e4f
        jle packing_69b5a7
        packing_69b558:
        //0069b558 8b4508
        mov eax, dword ptr [ebp + 8]
        //0069b55b 8b04b0
        mov eax, dword ptr [eax + esi*4]
        //0069b55e 3bc6
        cmp eax, esi
        //0069b560 743d
        je packing_69b59f
        //0069b562 8b7d0c
        mov edi, dword ptr [ebp + 0ch]
        //0069b565 8d143e
        lea edx, [esi + edi]
        //0069b568 8d1c92
        lea ebx, [edx + edx*4]
        //0069b56b 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069b56e 8b4a18
        mov ecx, dword ptr [edx + 018h]
        //0069b571 8d1480
        lea edx, [eax + eax*4]
        //0069b574 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //0069b577 8b3c90
        mov edi, dword ptr [eax + edx*4]
        //0069b57a 893c99
        mov dword ptr [ecx + ebx*4], edi
        //0069b57d 8b7c9004
        mov edi, dword ptr [eax + edx*4 + 4]
        //0069b581 897c9904
        mov dword ptr [ecx + ebx*4 + 4], edi
        //0069b585 8b7c9008
        mov edi, dword ptr [eax + edx*4 + 8]
        //0069b589 897c9908
        mov dword ptr [ecx + ebx*4 + 8], edi
        //0069b58d 8b7c900c
        mov edi, dword ptr [eax + edx*4 + 0ch]
        //0069b591 897c990c
        mov dword ptr [ecx + ebx*4 + 0ch], edi
        //0069b595 0fb7449010
        movzx eax, word ptr [eax + edx*4 + 010h]
        //0069b59a 6689449910
        mov word ptr [ecx + ebx*4 + 010h], ax
        packing_69b59f:
        //0069b59f 46
        inc esi
        //0069b5a0 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b5a3 3bf0
        cmp esi, eax
        //0069b5a5 7cb1
        jl packing_69b558
        packing_69b5a7:
        //0069b5a7 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //0069b5aa e87dc31000
        call packingFreeMemory
        //0069b5af 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b5b2 8d1400
        lea edx, [eax + eax]
        //0069b5b5 03d2
        add edx, edx
        //0069b5b7 8d1c12
        lea ebx, [edx + edx]
        //0069b5ba 03da
        add ebx, edx
        //0069b5bc 8b0d386a9b00
        mov ecx, dword ptr [temporaryAllocator]
        //0069b5c2 895ddc
        mov dword ptr [ebp - 024h], ebx
        //0069b5c5 8b31
        mov esi, dword ptr [ecx]
        //0069b5c7 53
        push ebx
        //0069b5c8 ff5610
        call dword ptr [esi + 010h]
        //0069b5cb 8945d8
        mov dword ptr [ebp - 028h], eax
        //0069b5ce 85c0
        test eax, eax
        //0069b5d0 0f84f0040000
        je packing_69bac6
        //0069b5d6 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b5d9 83b8d401000000
        cmp dword ptr [eax + 01d4h], 0
        //0069b5e0 0f8544010000
        jne packing_69b72a
        packing_69b5e6:
        //0069b5e6 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b5e9 83b87401000000
        cmp dword ptr [eax + 0174h], 0
        //0069b5f0 0f85af000000
        jne packing_69b6a5
        packing_69b5f6:
        //0069b5f6 33db
        xor ebx, ebx
        //0069b5f8 8b450c
        mov eax, dword ptr [ebp + 0ch]
        //0069b5fb 8d1400
        lea edx, [eax + eax]
        //0069b5fe 03d2
        add edx, edx
        //0069b600 8d0c12
        lea ecx, [edx + edx]
        //0069b603 03ca
        add ecx, edx
        //0069b605 894dd4
        mov dword ptr [ebp - 02ch], ecx
        packing_69b608:
        //0069b608 8d141b
        lea edx, [ebx + ebx]
        //0069b60b 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b60e 83bcd0c400000000
        cmp dword ptr [eax + edx*8 + 0c4h], 0
        //0069b616 8955e0
        mov dword ptr [ebp - 020h], edx
        //0069b619 750b
        jne packing_69b626
        packing_69b61b:
        //0069b61b 43
        inc ebx
        //0069b61c 83fb0a
        cmp ebx, 0ah
        //0069b61f 7ce7
        jl packing_69b608
        //0069b621 e95b010000
        jmp packing_69b781
        packing_69b626:
        //0069b626 8bb4d0c8000000
        mov esi, dword ptr [eax + edx*8 + 0c8h]
        //0069b62d 0375d4
        add esi, dword ptr [ebp - 02ch]
        //0069b630 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //0069b633 8b7dd8
        mov edi, dword ptr [ebp - 028h]
        //0069b636 51
        push ecx
        //0069b637 56
        push esi
        //0069b638 57
        push edi
        //0069b639 e822281200
        call packingCopyBytes
        //0069b63e 83c40c
        add esp, 0ch
        //0069b641 33c0
        xor eax, eax
        //0069b643 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0069b646 85d2
        test edx, edx
        //0069b648 7ed1
        jle packing_69b61b
        packing_69b64a:
        //0069b64a 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069b64d 8b3c82
        mov edi, dword ptr [edx + eax*4]
        //0069b650 3bf8
        cmp edi, eax
        //0069b652 7444
        je packing_69b698
        //0069b654 8945ec
        mov dword ptr [ebp - 014h], eax
        //0069b657 8b550c
        mov edx, dword ptr [ebp + 0ch]
        //0069b65a 8d0410
        lea eax, [eax + edx]
        //0069b65d 03c0
        add eax, eax
        //0069b65f 03c0
        add eax, eax
        //0069b661 8d3400
        lea esi, [eax + eax]
        //0069b664 03f0
        add esi, eax
        //0069b666 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //0069b669 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b66c 8b8cd0c8000000
        mov ecx, dword ptr [eax + edx*8 + 0c8h]
        //0069b673 03ff
        add edi, edi
        //0069b675 03ff
        add edi, edi
        //0069b677 8d143f
        lea edx, [edi + edi]
        //0069b67a 03d7
        add edx, edi
        //0069b67c 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0069b67f 8b3c02
        mov edi, dword ptr [edx + eax]
        //0069b682 893c0e
        mov dword ptr [esi + ecx], edi
        //0069b685 8b7c0204
        mov edi, dword ptr [edx + eax + 4]
        //0069b689 897c0e04
        mov dword ptr [esi + ecx + 4], edi
        //0069b68d 8b440208
        mov eax, dword ptr [edx + eax + 8]
        //0069b691 89440e08
        mov dword ptr [esi + ecx + 8], eax
        //0069b695 8b45ec
        mov eax, dword ptr [ebp - 014h]
        packing_69b698:
        //0069b698 40
        inc eax
        //0069b699 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0069b69c 3bc2
        cmp eax, edx
        //0069b69e 7caa
        jl packing_69b64a
        //0069b6a0 e976ffffff
        jmp packing_69b61b
        packing_69b6a5:
        //0069b6a5 8b450c
        mov eax, dword ptr [ebp + 0ch]
        //0069b6a8 8d1400
        lea edx, [eax + eax]
        //0069b6ab 03d2
        add edx, edx
        //0069b6ad 8d3412
        lea esi, [edx + edx]
        //0069b6b0 03f2
        add esi, edx
        //0069b6b2 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        //0069b6b5 03b178010000
        add esi, dword ptr [ecx + 0178h]
        //0069b6bb 8b5ddc
        mov ebx, dword ptr [ebp - 024h]
        //0069b6be 8b7dd8
        mov edi, dword ptr [ebp - 028h]
        //0069b6c1 53
        push ebx
        //0069b6c2 56
        push esi
        //0069b6c3 57
        push edi
        //0069b6c4 e897271200
        call packingCopyBytes
        //0069b6c9 83c40c
        add esp, 0ch
        //0069b6cc 33f6
        xor esi, esi
        //0069b6ce 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b6d1 85c0
        test eax, eax
        //0069b6d3 0f8e1dffffff
        jle packing_69b5f6
        packing_69b6d9:
        //0069b6d9 8b4508
        mov eax, dword ptr [ebp + 8]
        //0069b6dc 8b04b0
        mov eax, dword ptr [eax + esi*4]
        //0069b6df 3bc6
        cmp eax, esi
        //0069b6e1 743a
        je packing_69b71d
        //0069b6e3 8b7d0c
        mov edi, dword ptr [ebp + 0ch]
        //0069b6e6 8d143e
        lea edx, [esi + edi]
        //0069b6e9 03d2
        add edx, edx
        //0069b6eb 03d2
        add edx, edx
        //0069b6ed 8d1c12
        lea ebx, [edx + edx]
        //0069b6f0 03da
        add ebx, edx
        //0069b6f2 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069b6f5 8b8a78010000
        mov ecx, dword ptr [edx + 0178h]
        //0069b6fb 03c0
        add eax, eax
        //0069b6fd 03c0
        add eax, eax
        //0069b6ff 8d1400
        lea edx, [eax + eax]
        //0069b702 03d0
        add edx, eax
        //0069b704 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0069b707 8b3c02
        mov edi, dword ptr [edx + eax]
        //0069b70a 893c0b
        mov dword ptr [ebx + ecx], edi
        //0069b70d 8b7c0204
        mov edi, dword ptr [edx + eax + 4]
        //0069b711 897c0b04
        mov dword ptr [ebx + ecx + 4], edi
        //0069b715 8b440208
        mov eax, dword ptr [edx + eax + 8]
        //0069b719 89440b08
        mov dword ptr [ebx + ecx + 8], eax
        packing_69b71d:
        //0069b71d 46
        inc esi
        //0069b71e 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b721 3bf0
        cmp esi, eax
        //0069b723 7cb4
        jl packing_69b6d9
        //0069b725 e9ccfeffff
        jmp packing_69b5f6
        packing_69b72a:
        //0069b72a 8b88d8010000
        mov ecx, dword ptr [eax + 01d8h]
        //0069b730 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0069b733 034d0c
        add ecx, dword ptr [ebp + 0ch]
        //0069b736 8b5dd8
        mov ebx, dword ptr [ebp - 028h]
        //0069b739 52
        push edx
        //0069b73a 51
        push ecx
        //0069b73b 53
        push ebx
        //0069b73c e81f271200
        call packingCopyBytes
        //0069b741 83c40c
        add esp, 0ch
        //0069b744 33d2
        xor edx, edx
        //0069b746 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b749 85c0
        test eax, eax
        //0069b74b 0f8e95feffff
        jle packing_69b5e6
        packing_69b751:
        //0069b751 8b4508
        mov eax, dword ptr [ebp + 8]
        //0069b754 8b0490
        mov eax, dword ptr [eax + edx*4]
        //0069b757 3bc2
        cmp eax, edx
        //0069b759 7419
        je packing_69b774
        //0069b75b 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //0069b75e 0fb60408
        movzx eax, byte ptr [eax + ecx]
        //0069b762 8b5d0c
        mov ebx, dword ptr [ebp + 0ch]
        //0069b765 8d3c1a
        lea edi, [edx + ebx]
        //0069b768 8b75e4
        mov esi, dword ptr [ebp - 01ch]
        //0069b76b 8b8ed8010000
        mov ecx, dword ptr [esi + 01d8h]
        //0069b771 88040f
        mov byte ptr [edi + ecx], al
        packing_69b774:
        //0069b774 42
        inc edx
        //0069b775 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b778 3bd0
        cmp edx, eax
        //0069b77a 7cd5
        jl packing_69b751
        //0069b77c e965feffff
        jmp packing_69b5e6
        packing_69b781:
        //0069b781 33db
        xor ebx, ebx
        //0069b783 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b786 8bb8e4010000
        mov edi, dword ptr [eax + 01e4h]
        //0069b78c 85ff
        test edi, edi
        //0069b78e 0f8eb3000000
        jle packing_69b847
        packing_69b794:
        //0069b794 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b797 8bb0e8010000
        mov esi, dword ptr [eax + 01e8h]
        //0069b79d 8d141b
        lea edx, [ebx + ebx]
        //0069b7a0 03d2
        add edx, edx
        //0069b7a2 8d0cd2
        lea ecx, [edx + edx*8]
        //0069b7a5 837c310400
        cmp dword ptr [ecx + esi + 4], 0
        //0069b7aa 894de0
        mov dword ptr [ebp - 020h], ecx
        //0069b7ad 750a
        jne packing_69b7b9
        packing_69b7af:
        //0069b7af 43
        inc ebx
        //0069b7b0 3bdf
        cmp ebx, edi
        //0069b7b2 7ce0
        jl packing_69b794
        //0069b7b4 e98e000000
        jmp packing_69b847
        packing_69b7b9:
        //0069b7b9 8bc1
        mov eax, ecx
        //0069b7bb 8b4c3008
        mov ecx, dword ptr [eax + esi + 8]
        //0069b7bf 8b55dc
        mov edx, dword ptr [ebp - 024h]
        //0069b7c2 034dd4
        add ecx, dword ptr [ebp - 02ch]
        //0069b7c5 8b75d8
        mov esi, dword ptr [ebp - 028h]
        //0069b7c8 52
        push edx
        //0069b7c9 51
        push ecx
        //0069b7ca 56
        push esi
        //0069b7cb e890261200
        call packingCopyBytes
        //0069b7d0 83c40c
        add esp, 0ch
        //0069b7d3 33d2
        xor edx, edx
        //0069b7d5 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b7d8 85c0
        test eax, eax
        //0069b7da 0f8e01030000
        jle packing_69bae1
        packing_69b7e0:
        //0069b7e0 8b4508
        mov eax, dword ptr [ebp + 8]
        //0069b7e3 8b0490
        mov eax, dword ptr [eax + edx*4]
        //0069b7e6 3bc2
        cmp eax, edx
        //0069b7e8 7447
        je packing_69b831
        //0069b7ea 8955ec
        mov dword ptr [ebp - 014h], edx
        //0069b7ed 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        //0069b7f0 8bb9e8010000
        mov edi, dword ptr [ecx + 01e8h]
        //0069b7f6 8b4d0c
        mov ecx, dword ptr [ebp + 0ch]
        //0069b7f9 8d0c0a
        lea ecx, [edx + ecx]
        //0069b7fc 03c9
        add ecx, ecx
        //0069b7fe 03c9
        add ecx, ecx
        //0069b800 8d1409
        lea edx, [ecx + ecx]
        //0069b803 03d1
        add edx, ecx
        //0069b805 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        //0069b808 8b743908
        mov esi, dword ptr [ecx + edi + 8]
        //0069b80c 03c0
        add eax, eax
        //0069b80e 03c0
        add eax, eax
        //0069b810 8d0c00
        lea ecx, [eax + eax]
        //0069b813 03c8
        add ecx, eax
        //0069b815 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0069b818 8b3c01
        mov edi, dword ptr [ecx + eax]
        //0069b81b 893c32
        mov dword ptr [edx + esi], edi
        //0069b81e 8b7c0104
        mov edi, dword ptr [ecx + eax + 4]
        //0069b822 897c3204
        mov dword ptr [edx + esi + 4], edi
        //0069b826 8b440108
        mov eax, dword ptr [ecx + eax + 8]
        //0069b82a 89443208
        mov dword ptr [edx + esi + 8], eax
        //0069b82e 8b55ec
        mov edx, dword ptr [ebp - 014h]
        packing_69b831:
        //0069b831 42
        inc edx
        //0069b832 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b835 3bd0
        cmp edx, eax
        //0069b837 7ca7
        jl packing_69b7e0
        //0069b839 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b83c 8bb8e4010000
        mov edi, dword ptr [eax + 01e4h]
        //0069b842 e968ffffff
        jmp packing_69b7af
        packing_69b847:
        //0069b847 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //0069b84a e8ddc01000
        call packingFreeMemory
        //0069b84f 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b852 8b5014
        mov edx, dword ptr [eax + 014h]
        //0069b855 3b90a4010000
        cmp edx, dword ptr [eax + 01a4h]
        //0069b85b 0f8595000000
        jne packing_69b8f6
        //0069b861 8b0d386a9b00
        mov ecx, dword ptr [temporaryAllocator]
        //0069b867 8b11
        mov edx, dword ptr [ecx]
        //0069b869 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //0069b86c 50
        push eax
        //0069b86d ff5210
        call dword ptr [edx + 010h]
        //0069b870 8945d8
        mov dword ptr [ebp - 028h], eax
        //0069b873 85c0
        test eax, eax
        //0069b875 0f844b020000
        je packing_69bac6
        //0069b87b 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b87e 8b90a8010000
        mov edx, dword ptr [eax + 01a8h]
        //0069b884 8b4dd4
        mov ecx, dword ptr [ebp - 02ch]
        //0069b887 8d340a
        lea esi, [edx + ecx]
        //0069b88a 8b5ddc
        mov ebx, dword ptr [ebp - 024h]
        //0069b88d 8b7dd8
        mov edi, dword ptr [ebp - 028h]
        //0069b890 53
        push ebx
        //0069b891 56
        push esi
        //0069b892 57
        push edi
        //0069b893 e8c8251200
        call packingCopyBytes
        //0069b898 83c40c
        add esp, 0ch
        //0069b89b 33c9
        xor ecx, ecx
        //0069b89d 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b8a0 85c0
        test eax, eax
        //0069b8a2 0f8e60010000
        jle packing_69ba08
        packing_69b8a8:
        //0069b8a8 8b4508
        mov eax, dword ptr [ebp + 8]
        //0069b8ab 8b1488
        mov edx, dword ptr [eax + ecx*4]
        //0069b8ae 3bd1
        cmp edx, ecx
        //0069b8b0 7437
        je packing_69b8e9
        //0069b8b2 8b5d0c
        mov ebx, dword ptr [ebp + 0ch]
        //0069b8b5 8d3419
        lea esi, [ecx + ebx]
        //0069b8b8 03f6
        add esi, esi
        //0069b8ba 03f6
        add esi, esi
        //0069b8bc 8d1c36
        lea ebx, [esi + esi]
        //0069b8bf 03de
        add ebx, esi
        //0069b8c1 8b7de4
        mov edi, dword ptr [ebp - 01ch]
        //0069b8c4 8b87a8010000
        mov eax, dword ptr [edi + 01a8h]
        //0069b8ca 8d0418
        lea eax, [eax + ebx]
        //0069b8cd 03d2
        add edx, edx
        //0069b8cf 03d2
        add edx, edx
        //0069b8d1 8d1c12
        lea ebx, [edx + edx]
        //0069b8d4 03da
        add ebx, edx
        //0069b8d6 035dd8
        add ebx, dword ptr [ebp - 028h]
        //0069b8d9 8b13
        mov edx, dword ptr [ebx]
        //0069b8db 8910
        mov dword ptr [eax], edx
        //0069b8dd 8b5304
        mov edx, dword ptr [ebx + 4]
        //0069b8e0 895004
        mov dword ptr [eax + 4], edx
        //0069b8e3 8b5308
        mov edx, dword ptr [ebx + 8]
        //0069b8e6 895008
        mov dword ptr [eax + 8], edx
        packing_69b8e9:
        //0069b8e9 41
        inc ecx
        //0069b8ea 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b8ed 3bc8
        cmp ecx, eax
        //0069b8ef 7cb7
        jl packing_69b8a8
        //0069b8f1 e912010000
        jmp packing_69ba08
        packing_69b8f6:
        //0069b8f6 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b8f9 3bc2
        cmp eax, edx
        //0069b8fb 0f85e9000000
        jne packing_69b9ea
        //0069b901 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b904 83b89401000000
        cmp dword ptr [eax + 0194h], 0
        //0069b90b 0f84d9000000
        je packing_69b9ea
        //0069b911 8b15286a9b00
        mov edx, dword ptr [defaultAllocator]
        //0069b917 33c0
        xor eax, eax
        //0069b919 8945c0
        mov dword ptr [ebp - 040h], eax
        //0069b91c 8945bc
        mov dword ptr [ebp - 044h], eax
        //0069b91f 8945b8
        mov dword ptr [ebp - 048h], eax
        //0069b922 8955c4
        mov dword ptr [ebp - 03ch], edx
        //0069b925 c745b401000000
        mov dword ptr [ebp - 04ch], 1
        //0069b92c c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0069b933 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b936 3b45b8
        cmp eax, dword ptr [ebp - 048h]
        //0069b939 7f08
        jg packing_69b943
        //0069b93b 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069b93e 8945bc
        mov dword ptr [ebp - 044h], eax
        //0069b941 eb34
        jmp packing_69b977
        packing_69b943:
        //0069b943 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        //0069b946 8d1400
        lea edx, [eax + eax]
        //0069b949 03d2
        add edx, edx
        //0069b94b 8b1e
        mov ebx, dword ptr [esi]
        //0069b94d 8bce
        mov ecx, esi
        //0069b94f 52
        push edx
        //0069b950 ff75c0
        push dword ptr [ebp - 040h]
        //0069b953 ff5320
        call dword ptr [ebx + 020h]
        //0069b956 8bd8
        mov ebx, eax
        //0069b958 8b16
        mov edx, dword ptr [esi]
        //0069b95a 8bce
        mov ecx, esi
        //0069b95c 53
        push ebx
        //0069b95d ff5208
        call dword ptr [edx + 8]
        //0069b960 85db
        test ebx, ebx
        //0069b962 0f8447010000
        je packing_69baaf
        //0069b968 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0069b96b c1e802
        shr eax, 2
        //0069b96e 8955bc
        mov dword ptr [ebp - 044h], edx
        //0069b971 8945b8
        mov dword ptr [ebp - 048h], eax
        //0069b974 895dc0
        mov dword ptr [ebp - 040h], ebx
        packing_69b977:
        //0069b977 33d2
        xor edx, edx
        //0069b979 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //0069b97c 85c9
        test ecx, ecx
        //0069b97e 8955dc
        mov dword ptr [ebp - 024h], edx
        //0069b981 0f8eb6000000
        jle packing_69ba3d
        //0069b987 8bd1
        mov edx, ecx
        //0069b989 83fa06
        cmp edx, 6
        //0069b98c 0f8c8c000000
        jl packing_69ba1e
        //0069b992 8d4afa
        lea ecx, [edx - 6]
        //0069b995 894dd4
        mov dword ptr [ebp - 02ch], ecx
        packing_69b998:
        //0069b998 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //0069b99b 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069b99e 8b348a
        mov esi, dword ptr [edx + ecx*4]
        //0069b9a1 890cb3
        mov dword ptr [ebx + esi*4], ecx
        //0069b9a4 8d4101
        lea eax, [ecx + 1]
        //0069b9a7 8b7c8a04
        mov edi, dword ptr [edx + ecx*4 + 4]
        //0069b9ab 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069b9ae 8904bb
        mov dword ptr [ebx + edi*4], eax
        //0069b9b1 8d4102
        lea eax, [ecx + 2]
        //0069b9b4 8b748a08
        mov esi, dword ptr [edx + ecx*4 + 8]
        //0069b9b8 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069b9bb 8904b3
        mov dword ptr [ebx + esi*4], eax
        //0069b9be 8d4103
        lea eax, [ecx + 3]
        //0069b9c1 8b748a0c
        mov esi, dword ptr [edx + ecx*4 + 0ch]
        //0069b9c5 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069b9c8 8904b3
        mov dword ptr [ebx + esi*4], eax
        //0069b9cb 8d4104
        lea eax, [ecx + 4]
        //0069b9ce 8b5c8a10
        mov ebx, dword ptr [edx + ecx*4 + 010h]
        //0069b9d2 8b55c0
        mov edx, dword ptr [ebp - 040h]
        //0069b9d5 89049a
        mov dword ptr [edx + ebx*4], eax
        //0069b9d8 83c105
        add ecx, 5
        //0069b9db 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //0069b9de 894ddc
        mov dword ptr [ebp - 024h], ecx
        //0069b9e1 3bc8
        cmp ecx, eax
        //0069b9e3 7f36
        jg packing_69ba1b
        //0069b9e5 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069b9e8 ebae
        jmp packing_69b998
        packing_69b9ea:
        //0069b9ea b801000000
        mov eax, 1
        //0069b9ef 8b7dc8
        mov edi, dword ptr [ebp - 038h]
        //0069b9f2 8b75cc
        mov esi, dword ptr [ebp - 034h]
        //0069b9f5 8b5dd0
        mov ebx, dword ptr [ebp - 030h]
        //0069b9f8 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0069b9fb 64890d00000000
        mov dword ptr fs:[0], ecx
        //0069ba02 8be5
        mov esp, ebp
        //0069ba04 5d
        pop ebp
        //0069ba05 c20c00
        ret 0ch
        packing_69ba08:
        //0069ba08 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //0069ba0b e81cbf1000
        call packingFreeMemory
        //0069ba10 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069ba13 8b5014
        mov edx, dword ptr [eax + 014h]
        //0069ba16 e9dbfeffff
        jmp packing_69b8f6
        packing_69ba1b:
        //0069ba1b 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        packing_69ba1e:
        //0069ba1e 8b75dc
        mov esi, dword ptr [ebp - 024h]
        //0069ba21 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069ba24 8b0cb2
        mov ecx, dword ptr [edx + esi*4]
        //0069ba27 89348b
        mov dword ptr [ebx + ecx*4], esi
        //0069ba2a 46
        inc esi
        //0069ba2b 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069ba2e 8975dc
        mov dword ptr [ebp - 024h], esi
        //0069ba31 3bf0
        cmp esi, eax
        //0069ba33 7d05
        jge packing_69ba3a
        //0069ba35 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069ba38 ebe4
        jmp packing_69ba1e
        packing_69ba3a:
        //0069ba3a 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        packing_69ba3d:
        //0069ba3d 33c0
        xor eax, eax
        //0069ba3f 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069ba42 8bba94010000
        mov edi, dword ptr [edx + 0194h]
        //0069ba48 85ff
        test edi, edi
        //0069ba4a 7e46
        jle packing_69ba92
        packing_69ba4c:
        //0069ba4c 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069ba4f 8bb298010000
        mov esi, dword ptr [edx + 0198h]
        //0069ba55 8b3486
        mov esi, dword ptr [esi + eax*4]
        //0069ba58 8b9288010000
        mov edx, dword ptr [edx + 0188h]
        //0069ba5e 8b0cb2
        mov ecx, dword ptr [edx + esi*4]
        //0069ba61 46
        inc esi
        //0069ba62 85c9
        test ecx, ecx
        //0069ba64 7427
        je packing_69ba8d
        packing_69ba66:
        //0069ba66 8b3cb2
        mov edi, dword ptr [edx + esi*4]
        //0069ba69 8b1cbb
        mov ebx, dword ptr [ebx + edi*4]
        //0069ba6c 891cb2
        mov dword ptr [edx + esi*4], ebx
        //0069ba6f 46
        inc esi
        //0069ba70 49
        dec ecx
        //0069ba71 740e
        je packing_69ba81
        //0069ba73 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069ba76 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069ba79 8b9288010000
        mov edx, dword ptr [edx + 0188h]
        //0069ba7f ebe5
        jmp packing_69ba66
        packing_69ba81:
        //0069ba81 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069ba84 8bba94010000
        mov edi, dword ptr [edx + 0194h]
        //0069ba8a 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        packing_69ba8d:
        //0069ba8d 40
        inc eax
        //0069ba8e 3bc7
        cmp eax, edi
        //0069ba90 7cba
        jl packing_69ba4c
        packing_69ba92:
        //0069ba92 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0069ba99 85db
        test ebx, ebx
        //0069ba9b 0f8449ffffff
        je packing_69b9ea
        //0069baa1 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        //0069baa4 8b11
        mov edx, dword ptr [ecx]
        //0069baa6 53
        push ebx
        //0069baa7 ff5224
        call dword ptr [edx + 024h]
        //0069baaa e93bffffff
        jmp packing_69b9ea
        packing_69baaf:
        //0069baaf c745b400000000
        mov dword ptr [ebp - 04ch], 0
        //0069bab6 8b45c0
        mov eax, dword ptr [ebp - 040h]
        //0069bab9 85c0
        test eax, eax
        //0069babb 7409
        je packing_69bac6
        //0069babd 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        //0069bac0 8b11
        mov edx, dword ptr [ecx]
        //0069bac2 50
        push eax
        //0069bac3 ff5224
        call dword ptr [edx + 024h]
        packing_69bac6:
        //0069bac6 33c0
        xor eax, eax
        //0069bac8 8b7dc8
        mov edi, dword ptr [ebp - 038h]
        //0069bacb 8b75cc
        mov esi, dword ptr [ebp - 034h]
        //0069bace 8b5dd0
        mov ebx, dword ptr [ebp - 030h]
        //0069bad1 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0069bad4 64890d00000000
        mov dword ptr fs:[0], ecx
        //0069badb 8be5
        mov esp, ebp
        //0069badd 5d
        pop ebp
        //0069bade c20c00
        ret 0ch
        packing_69bae1:
        //0069bae1 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069bae4 8bb8e4010000
        mov edi, dword ptr [eax + 01e4h]
        //0069baea e9c0fcffff
        jmp packing_69b7af
        packing_69baef:
        //0069baef 8bc1
        mov eax, ecx
        //0069baf1 8b5014
        mov edx, dword ptr [eax + 014h]
        //0069baf4 2b550c
        sub edx, dword ptr [ebp + 0ch]
        //0069baf7 8955e8
        mov dword ptr [ebp - 018h], edx
        //0069bafa e905faffff
        jmp packing_69b504
    }
}
__declspec(naked) void meshPackingNative0069f48c() {
    __asm {
        //0069f48c 55
        push ebp
        //0069f48d 8bec
        mov ebp, esp
        //0069f48f 6aff
        push -1
        //0069f491 6844508d00
        push offset lrcMeshPackingHandler0069f48c
        //0069f496 64a100000000
        mov eax, dword ptr fs:[0]
        //0069f49c 50
        push eax
        //0069f49d 64892500000000
        mov dword ptr fs:[0], esp
        //0069f4a4 83ec34
        sub esp, 034h
        //0069f4a7 8965f0
        mov dword ptr [ebp - 010h], esp
        //0069f4aa 897dd0
        mov dword ptr [ebp - 030h], edi
        //0069f4ad 8975d4
        mov dword ptr [ebp - 02ch], esi
        //0069f4b0 895dd8
        mov dword ptr [ebp - 028h], ebx
        //0069f4b3 8b5d08
        mov ebx, dword ptr [ebp + 8]
        //0069f4b6 894de0
        mov dword ptr [ebp - 020h], ecx
        //0069f4b9 8b450c
        mov eax, dword ptr [ebp + 0ch]
        //0069f4bc 8b5104
        mov edx, dword ptr [ecx + 4]
        //0069f4bf 8945e8
        mov dword ptr [ebp - 018h], eax
        //0069f4c2 3b13
        cmp edx, dword ptr [ebx]
        //0069f4c4 8955e4
        mov dword ptr [ebp - 01ch], edx
        //0069f4c7 0f8fb6000000
        jg packing_69f583
        //0069f4cd 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069f4d0 8b5204
        mov edx, dword ptr [edx + 4]
        //0069f4d3 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069f4d6 3bd0
        cmp edx, eax
        //0069f4d8 7d54
        jge packing_69f52e
        //0069f4da 3bd0
        cmp edx, eax
        //0069f4dc 0f8d7e010000
        jge packing_69f660
        packing_69f4e2:
        //0069f4e2 8d0412
        lea eax, [edx + edx]
        //0069f4e5 8d3400
        lea esi, [eax + eax]
        //0069f4e8 03f6
        add esi, esi
        //0069f4ea 03f6
        add esi, esi
        //0069f4ec 8b4d08
        mov ecx, dword ptr [ebp + 8]
        //0069f4ef 8b5908
        mov ebx, dword ptr [ecx + 8]
        //0069f4f2 895dec
        mov dword ptr [ebp - 014h], ebx
        //0069f4f5 03f3
        add esi, ebx
        //0069f4f7 7428
        je packing_69f521
        //0069f4f9 c745fc01000000
        mov dword ptr [ebp - 4], 1
        //0069f500 8b1d286a9b00
        mov ebx, dword ptr [defaultAllocator]
        //0069f506 33c9
        xor ecx, ecx
        //0069f508 8b75ec
        mov esi, dword ptr [ebp - 014h]
        //0069f50b 894cc608
        mov dword ptr [esi + eax*8 + 8], ecx
        //0069f50f 894cc604
        mov dword ptr [esi + eax*8 + 4], ecx
        //0069f513 890cc6
        mov dword ptr [esi + eax*8], ecx
        //0069f516 895cc60c
        mov dword ptr [esi + eax*8 + 0ch], ebx
        //0069f51a c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        packing_69f521:
        //0069f521 42
        inc edx
        //0069f522 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069f525 3bd0
        cmp edx, eax
        //0069f527 7cb9
        jl packing_69f4e2
        //0069f529 e932010000
        jmp packing_69f660
        packing_69f52e:
        //0069f52e 3bc2
        cmp eax, edx
        //0069f530 8945ec
        mov dword ptr [ebp - 014h], eax
        //0069f533 0f8d27010000
        jge packing_69f660
        packing_69f539:
        //0069f539 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0069f53c 8d0c00
        lea ecx, [eax + eax]
        //0069f53f 03c9
        add ecx, ecx
        //0069f541 03c9
        add ecx, ecx
        //0069f543 03c9
        add ecx, ecx
        //0069f545 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069f548 034a08
        add ecx, dword ptr [edx + 8]
        //0069f54b 894dc8
        mov dword ptr [ebp - 038h], ecx
        //0069f54e c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0069f555 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0069f55c 8b45c8
        mov eax, dword ptr [ebp - 038h]
        //0069f55f 8b5008
        mov edx, dword ptr [eax + 8]
        //0069f562 85d2
        test edx, edx
        //0069f564 7409
        je packing_69f56f
        //0069f566 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //0069f569 8b01
        mov eax, dword ptr [ecx]
        //0069f56b 52
        push edx
        //0069f56c ff5024
        call dword ptr [eax + 024h]
        packing_69f56f:
        //0069f56f 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0069f572 40
        inc eax
        //0069f573 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069f576 8945ec
        mov dword ptr [ebp - 014h], eax
        //0069f579 3b4204
        cmp eax, dword ptr [edx + 4]
        //0069f57c 7cbb
        jl packing_69f539
        //0069f57e e9dd000000
        jmp packing_69f660
        packing_69f583:
        //0069f583 8b5d08
        mov ebx, dword ptr [ebp + 8]
        //0069f586 8b4b0c
        mov ecx, dword ptr [ebx + 0ch]
        //0069f589 8bc2
        mov eax, edx
        //0069f58b 894ddc
        mov dword ptr [ebp - 024h], ecx
        //0069f58e 8d1400
        lea edx, [eax + eax]
        //0069f591 03d2
        add edx, edx
        //0069f593 03d2
        add edx, edx
        //0069f595 03d2
        add edx, edx
        //0069f597 8b31
        mov esi, dword ptr [ecx]
        //0069f599 52
        push edx
        //0069f59a ff7308
        push dword ptr [ebx + 8]
        //0069f59d ff5620
        call dword ptr [esi + 020h]
        //0069f5a0 8bd8
        mov ebx, eax
        //0069f5a2 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //0069f5a5 8b11
        mov edx, dword ptr [ecx]
        //0069f5a7 53
        push ebx
        //0069f5a8 ff5208
        call dword ptr [edx + 8]
        //0069f5ab 85db
        test ebx, ebx
        //0069f5ad 0f840f040000
        je packing_69f9c2
        //0069f5b3 c1e804
        shr eax, 4
        //0069f5b6 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069f5b9 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        //0069f5bc 8902
        mov dword ptr [edx], eax
        //0069f5be 8b4204
        mov eax, dword ptr [edx + 4]
        //0069f5c1 3bc1
        cmp eax, ecx
        //0069f5c3 895a08
        mov dword ptr [edx + 8], ebx
        //0069f5c6 7d3e
        jge packing_69f606
        //0069f5c8 8bd1
        mov edx, ecx
        //0069f5ca 3bc2
        cmp eax, edx
        //0069f5cc 0f8de2030000
        jge packing_69f9b4
        packing_69f5d2:
        //0069f5d2 8d3400
        lea esi, [eax + eax]
        //0069f5d5 03f6
        add esi, esi
        //0069f5d7 03f6
        add esi, esi
        //0069f5d9 03f6
        add esi, esi
        //0069f5db 03f3
        add esi, ebx
        //0069f5dd 7413
        je packing_69f5f2
        //0069f5df 8b0d286a9b00
        mov ecx, dword ptr [defaultAllocator]
        //0069f5e5 33d2
        xor edx, edx
        //0069f5e7 895608
        mov dword ptr [esi + 8], edx
        //0069f5ea 895604
        mov dword ptr [esi + 4], edx
        //0069f5ed 8916
        mov dword ptr [esi], edx
        //0069f5ef 894e0c
        mov dword ptr [esi + 0ch], ecx
        packing_69f5f2:
        //0069f5f2 40
        inc eax
        //0069f5f3 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069f5f6 3bc2
        cmp eax, edx
        //0069f5f8 0f8db6030000
        jge packing_69f9b4
        //0069f5fe 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069f601 8b5a08
        mov ebx, dword ptr [edx + 8]
        //0069f604 ebcc
        jmp packing_69f5d2
        packing_69f606:
        //0069f606 8bd1
        mov edx, ecx
        //0069f608 3bd0
        cmp edx, eax
        //0069f60a 8955dc
        mov dword ptr [ebp - 024h], edx
        //0069f60d 0f8da1030000
        jge packing_69f9b4
        packing_69f613:
        //0069f613 8b55dc
        mov edx, dword ptr [ebp - 024h]
        //0069f616 8d0c12
        lea ecx, [edx + edx]
        //0069f619 03c9
        add ecx, ecx
        //0069f61b 03c9
        add ecx, ecx
        //0069f61d 03c9
        add ecx, ecx
        //0069f61f 03cb
        add ecx, ebx
        //0069f621 894dc0
        mov dword ptr [ebp - 040h], ecx
        //0069f624 c745fc02000000
        mov dword ptr [ebp - 4], 2
        //0069f62b c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0069f632 8b45c0
        mov eax, dword ptr [ebp - 040h]
        //0069f635 8b5008
        mov edx, dword ptr [eax + 8]
        //0069f638 85d2
        test edx, edx
        //0069f63a 7409
        je packing_69f645
        //0069f63c 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //0069f63f 8b01
        mov eax, dword ptr [ecx]
        //0069f641 52
        push edx
        //0069f642 ff5024
        call dword ptr [eax + 024h]
        packing_69f645:
        //0069f645 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //0069f648 40
        inc eax
        //0069f649 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069f64c 8945dc
        mov dword ptr [ebp - 024h], eax
        //0069f64f 3b4204
        cmp eax, dword ptr [edx + 4]
        //0069f652 0f8d5c030000
        jge packing_69f9b4
        //0069f658 8b4508
        mov eax, dword ptr [ebp + 8]
        //0069f65b 8b5808
        mov ebx, dword ptr [eax + 8]
        //0069f65e ebb3
        jmp packing_69f613
        packing_69f660:
        //0069f660 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069f663 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069f666 894204
        mov dword ptr [edx + 4], eax
        packing_69f669:
        //0069f669 33c9
        xor ecx, ecx
        //0069f66b 85c0
        test eax, eax
        //0069f66d 7e25
        jle packing_69f694
        //0069f66f c745cc00000000
        mov dword ptr [ebp - 034h], 0
        packing_69f676:
        //0069f676 03c9
        add ecx, ecx
        //0069f678 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069f67b 8b4208
        mov eax, dword ptr [edx + 8]
        //0069f67e c744c80400000000
        mov dword ptr [eax + ecx*8 + 4], 0
        //0069f686 8b4dcc
        mov ecx, dword ptr [ebp - 034h]
        //0069f689 41
        inc ecx
        //0069f68a 3b4a04
        cmp ecx, dword ptr [edx + 4]
        //0069f68d 7d05
        jge packing_69f694
        //0069f68f 894dcc
        mov dword ptr [ebp - 034h], ecx
        //0069f692 ebe2
        jmp packing_69f676
        packing_69f694:
        //0069f694 8b4510
        mov eax, dword ptr [ebp + 010h]
        //0069f697 85c0
        test eax, eax
        //0069f699 0f8c04030000
        jl packing_69f9a3
        //0069f69f 8b4510
        mov eax, dword ptr [ebp + 010h]
        //0069f6a2 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0069f6a5 8d0c10
        lea ecx, [eax + edx]
        //0069f6a8 894ddc
        mov dword ptr [ebp - 024h], ecx
        packing_69f6ab:
        //0069f6ab 8b55dc
        mov edx, dword ptr [ebp - 024h]
        //0069f6ae 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069f6b1 3bc2
        cmp eax, edx
        //0069f6b3 0f8d4e020000
        jge packing_69f907
        //0069f6b9 8945cc
        mov dword ptr [ebp - 034h], eax
        packing_69f6bc:
        //0069f6bc 8b7de8
        mov edi, dword ptr [ebp - 018h]
        //0069f6bf 8d1cbf
        lea ebx, [edi + edi*4]
        //0069f6c2 8b75e0
        mov esi, dword ptr [ebp - 020h]
        //0069f6c5 8b4618
        mov eax, dword ptr [esi + 018h]
        //0069f6c8 8b3c98
        mov edi, dword ptr [eax + ebx*4]
        //0069f6cb 03ff
        add edi, edi
        //0069f6cd 8d0c3f
        lea ecx, [edi + edi]
        //0069f6d0 03c9
        add ecx, ecx
        //0069f6d2 03c9
        add ecx, ecx
        //0069f6d4 894dec
        mov dword ptr [ebp - 014h], ecx
        //0069f6d7 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069f6da 8b7208
        mov esi, dword ptr [edx + 8]
        //0069f6dd 8d1431
        lea edx, [ecx + esi]
        //0069f6e0 8b4204
        mov eax, dword ptr [edx + 4]
        //0069f6e3 8d5801
        lea ebx, [eax + 1]
        //0069f6e6 8955e4
        mov dword ptr [ebp - 01ch], edx
        //0069f6e9 8b12
        mov edx, dword ptr [edx]
        //0069f6eb 3bda
        cmp ebx, edx
        //0069f6ed 7f19
        jg packing_69f708
        //0069f6ef 8d0c00
        lea ecx, [eax + eax]
        //0069f6f2 03c9
        add ecx, ecx
        //0069f6f4 034cfe08
        add ecx, dword ptr [esi + edi*8 + 8]
        //0069f6f8 8b55cc
        mov edx, dword ptr [ebp - 034h]
        //0069f6fb 8911
        mov dword ptr [ecx], edx
        //0069f6fd 8b5cfe04
        mov ebx, dword ptr [esi + edi*8 + 4]
        //0069f701 43
        inc ebx
        //0069f702 895cfe04
        mov dword ptr [esi + edi*8 + 4], ebx
        //0069f706 eb69
        jmp packing_69f771
        packing_69f708:
        //0069f708 7e1b
        jle packing_69f725
        //0069f70a 83c307
        add ebx, 7
        //0069f70d b801000080
        mov eax, 080000001h
        //0069f712 f7eb
        imul ebx
        //0069f714 03d3
        add edx, ebx
        //0069f716 c1fa02
        sar edx, 2
        //0069f719 c1fb1f
        sar ebx, 01fh
        //0069f71c 2bd3
        sub edx, ebx
        //0069f71e 03d2
        add edx, edx
        //0069f720 03d2
        add edx, edx
        //0069f722 8d1c12
        lea ebx, [edx + edx]
        packing_69f725:
        //0069f725 8b4cfe0c
        mov ecx, dword ptr [esi + edi*8 + 0ch]
        //0069f729 03db
        add ebx, ebx
        //0069f72b 03db
        add ebx, ebx
        //0069f72d 894de8
        mov dword ptr [ebp - 018h], ecx
        //0069f730 8b01
        mov eax, dword ptr [ecx]
        //0069f732 53
        push ebx
        //0069f733 ff74fe08
        push dword ptr [esi + edi*8 + 8]
        //0069f737 ff5020
        call dword ptr [eax + 020h]
        //0069f73a 8bd8
        mov ebx, eax
        //0069f73c 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //0069f73f 8b11
        mov edx, dword ptr [ecx]
        //0069f741 53
        push ebx
        //0069f742 ff5208
        call dword ptr [edx + 8]
        //0069f745 85db
        test ebx, ebx
        //0069f747 0f842b020000
        je packing_69f978
        //0069f74d c1e802
        shr eax, 2
        //0069f750 8b4cfe04
        mov ecx, dword ptr [esi + edi*8 + 4]
        //0069f754 8904fe
        mov dword ptr [esi + edi*8], eax
        //0069f757 8bc1
        mov eax, ecx
        //0069f759 895cfe08
        mov dword ptr [esi + edi*8 + 8], ebx
        //0069f75d 03c9
        add ecx, ecx
        //0069f75f 03c9
        add ecx, ecx
        //0069f761 03cb
        add ecx, ebx
        //0069f763 8b55cc
        mov edx, dword ptr [ebp - 034h]
        //0069f766 8911
        mov dword ptr [ecx], edx
        //0069f768 8b4cfe04
        mov ecx, dword ptr [esi + edi*8 + 4]
        //0069f76c 41
        inc ecx
        //0069f76d 894cfe04
        mov dword ptr [esi + edi*8 + 4], ecx
        packing_69f771:
        //0069f771 85c0
        test eax, eax
        //0069f773 0f8c49020000
        jl packing_69f9c2
        //0069f779 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        //0069f77c 8d1cbf
        lea ebx, [edi + edi*4]
        //0069f77f 8b75e0
        mov esi, dword ptr [ebp - 020h]
        //0069f782 8b4618
        mov eax, dword ptr [esi + 018h]
        //0069f785 8b7c9804
        mov edi, dword ptr [eax + ebx*4 + 4]
        //0069f789 03ff
        add edi, edi
        //0069f78b 8d0c3f
        lea ecx, [edi + edi]
        //0069f78e 03c9
        add ecx, ecx
        //0069f790 03c9
        add ecx, ecx
        //0069f792 894dec
        mov dword ptr [ebp - 014h], ecx
        //0069f795 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069f798 8b7208
        mov esi, dword ptr [edx + 8]
        //0069f79b 8d1431
        lea edx, [ecx + esi]
        //0069f79e 8b4204
        mov eax, dword ptr [edx + 4]
        //0069f7a1 8d5801
        lea ebx, [eax + 1]
        //0069f7a4 8955e4
        mov dword ptr [ebp - 01ch], edx
        //0069f7a7 8b12
        mov edx, dword ptr [edx]
        //0069f7a9 3bda
        cmp ebx, edx
        //0069f7ab 7f19
        jg packing_69f7c6
        //0069f7ad 8d0c00
        lea ecx, [eax + eax]
        //0069f7b0 03c9
        add ecx, ecx
        //0069f7b2 034cfe08
        add ecx, dword ptr [esi + edi*8 + 8]
        //0069f7b6 8b55cc
        mov edx, dword ptr [ebp - 034h]
        //0069f7b9 8911
        mov dword ptr [ecx], edx
        //0069f7bb 8b5cfe04
        mov ebx, dword ptr [esi + edi*8 + 4]
        //0069f7bf 43
        inc ebx
        //0069f7c0 895cfe04
        mov dword ptr [esi + edi*8 + 4], ebx
        //0069f7c4 eb69
        jmp packing_69f82f
        packing_69f7c6:
        //0069f7c6 7e1b
        jle packing_69f7e3
        //0069f7c8 83c307
        add ebx, 7
        //0069f7cb b801000080
        mov eax, 080000001h
        //0069f7d0 f7eb
        imul ebx
        //0069f7d2 03d3
        add edx, ebx
        //0069f7d4 c1fa02
        sar edx, 2
        //0069f7d7 c1fb1f
        sar ebx, 01fh
        //0069f7da 2bd3
        sub edx, ebx
        //0069f7dc 03d2
        add edx, edx
        //0069f7de 03d2
        add edx, edx
        //0069f7e0 8d1c12
        lea ebx, [edx + edx]
        packing_69f7e3:
        //0069f7e3 8b4cfe0c
        mov ecx, dword ptr [esi + edi*8 + 0ch]
        //0069f7e7 03db
        add ebx, ebx
        //0069f7e9 03db
        add ebx, ebx
        //0069f7eb 894de8
        mov dword ptr [ebp - 018h], ecx
        //0069f7ee 8b01
        mov eax, dword ptr [ecx]
        //0069f7f0 53
        push ebx
        //0069f7f1 ff74fe08
        push dword ptr [esi + edi*8 + 8]
        //0069f7f5 ff5020
        call dword ptr [eax + 020h]
        //0069f7f8 8bd8
        mov ebx, eax
        //0069f7fa 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //0069f7fd 8b11
        mov edx, dword ptr [ecx]
        //0069f7ff 53
        push ebx
        //0069f800 ff5208
        call dword ptr [edx + 8]
        //0069f803 85db
        test ebx, ebx
        //0069f805 0f8442010000
        je packing_69f94d
        //0069f80b c1e802
        shr eax, 2
        //0069f80e 8b4cfe04
        mov ecx, dword ptr [esi + edi*8 + 4]
        //0069f812 8904fe
        mov dword ptr [esi + edi*8], eax
        //0069f815 8bc1
        mov eax, ecx
        //0069f817 895cfe08
        mov dword ptr [esi + edi*8 + 8], ebx
        //0069f81b 03c9
        add ecx, ecx
        //0069f81d 03c9
        add ecx, ecx
        //0069f81f 03cb
        add ecx, ebx
        //0069f821 8b55cc
        mov edx, dword ptr [ebp - 034h]
        //0069f824 8911
        mov dword ptr [ecx], edx
        //0069f826 8b4cfe04
        mov ecx, dword ptr [esi + edi*8 + 4]
        //0069f82a 41
        inc ecx
        //0069f82b 894cfe04
        mov dword ptr [esi + edi*8 + 4], ecx
        packing_69f82f:
        //0069f82f 85c0
        test eax, eax
        //0069f831 0f8c8b010000
        jl packing_69f9c2
        //0069f837 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        //0069f83a 8d1cbf
        lea ebx, [edi + edi*4]
        //0069f83d 8b75e0
        mov esi, dword ptr [ebp - 020h]
        //0069f840 8b4618
        mov eax, dword ptr [esi + 018h]
        //0069f843 8b7c9808
        mov edi, dword ptr [eax + ebx*4 + 8]
        //0069f847 03ff
        add edi, edi
        //0069f849 8d0c3f
        lea ecx, [edi + edi]
        //0069f84c 03c9
        add ecx, ecx
        //0069f84e 03c9
        add ecx, ecx
        //0069f850 894dec
        mov dword ptr [ebp - 014h], ecx
        //0069f853 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069f856 8b7208
        mov esi, dword ptr [edx + 8]
        //0069f859 8d1431
        lea edx, [ecx + esi]
        //0069f85c 8b4204
        mov eax, dword ptr [edx + 4]
        //0069f85f 8d5801
        lea ebx, [eax + 1]
        //0069f862 8955e4
        mov dword ptr [ebp - 01ch], edx
        //0069f865 8b12
        mov edx, dword ptr [edx]
        //0069f867 3bda
        cmp ebx, edx
        //0069f869 7f19
        jg packing_69f884
        //0069f86b 8d0c00
        lea ecx, [eax + eax]
        //0069f86e 03c9
        add ecx, ecx
        //0069f870 034cfe08
        add ecx, dword ptr [esi + edi*8 + 8]
        //0069f874 8b55cc
        mov edx, dword ptr [ebp - 034h]
        //0069f877 8911
        mov dword ptr [ecx], edx
        //0069f879 8b5cfe04
        mov ebx, dword ptr [esi + edi*8 + 4]
        //0069f87d 43
        inc ebx
        //0069f87e 895cfe04
        mov dword ptr [esi + edi*8 + 4], ebx
        //0069f882 eb65
        jmp packing_69f8e9
        packing_69f884:
        //0069f884 7e1b
        jle packing_69f8a1
        //0069f886 83c307
        add ebx, 7
        //0069f889 b801000080
        mov eax, 080000001h
        //0069f88e f7eb
        imul ebx
        //0069f890 03d3
        add edx, ebx
        //0069f892 c1fa02
        sar edx, 2
        //0069f895 c1fb1f
        sar ebx, 01fh
        //0069f898 2bd3
        sub edx, ebx
        //0069f89a 03d2
        add edx, edx
        //0069f89c 03d2
        add edx, edx
        //0069f89e 8d1c12
        lea ebx, [edx + edx]
        packing_69f8a1:
        //0069f8a1 8b4cfe0c
        mov ecx, dword ptr [esi + edi*8 + 0ch]
        //0069f8a5 03db
        add ebx, ebx
        //0069f8a7 03db
        add ebx, ebx
        //0069f8a9 894de8
        mov dword ptr [ebp - 018h], ecx
        //0069f8ac 8b01
        mov eax, dword ptr [ecx]
        //0069f8ae 53
        push ebx
        //0069f8af ff74fe08
        push dword ptr [esi + edi*8 + 8]
        //0069f8b3 ff5020
        call dword ptr [eax + 020h]
        //0069f8b6 8bd8
        mov ebx, eax
        //0069f8b8 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //0069f8bb 8b11
        mov edx, dword ptr [ecx]
        //0069f8bd 53
        push ebx
        //0069f8be ff5208
        call dword ptr [edx + 8]
        //0069f8c1 85db
        test ebx, ebx
        //0069f8c3 7460
        je packing_69f925
        //0069f8c5 c1e802
        shr eax, 2
        //0069f8c8 8b4cfe04
        mov ecx, dword ptr [esi + edi*8 + 4]
        //0069f8cc 8904fe
        mov dword ptr [esi + edi*8], eax
        //0069f8cf 8bc1
        mov eax, ecx
        //0069f8d1 895cfe08
        mov dword ptr [esi + edi*8 + 8], ebx
        //0069f8d5 03c9
        add ecx, ecx
        //0069f8d7 03c9
        add ecx, ecx
        //0069f8d9 03cb
        add ecx, ebx
        //0069f8db 8b55cc
        mov edx, dword ptr [ebp - 034h]
        //0069f8de 8911
        mov dword ptr [ecx], edx
        //0069f8e0 8b4cfe04
        mov ecx, dword ptr [esi + edi*8 + 4]
        //0069f8e4 41
        inc ecx
        //0069f8e5 894cfe04
        mov dword ptr [esi + edi*8 + 4], ecx
        packing_69f8e9:
        //0069f8e9 85c0
        test eax, eax
        //0069f8eb 0f8cd1000000
        jl packing_69f9c2
        //0069f8f1 8b45cc
        mov eax, dword ptr [ebp - 034h]
        //0069f8f4 40
        inc eax
        //0069f8f5 8b55dc
        mov edx, dword ptr [ebp - 024h]
        //0069f8f8 8945e8
        mov dword ptr [ebp - 018h], eax
        //0069f8fb 3bc2
        cmp eax, edx
        //0069f8fd 7d08
        jge packing_69f907
        //0069f8ff 8945cc
        mov dword ptr [ebp - 034h], eax
        //0069f902 e9b5fdffff
        jmp packing_69f6bc
        packing_69f907:
        //0069f907 b801000000
        mov eax, 1
        //0069f90c 8b7dd0
        mov edi, dword ptr [ebp - 030h]
        //0069f90f 8b75d4
        mov esi, dword ptr [ebp - 02ch]
        //0069f912 8b5dd8
        mov ebx, dword ptr [ebp - 028h]
        //0069f915 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0069f918 64890d00000000
        mov dword ptr fs:[0], ecx
        //0069f91f 8be5
        mov esp, ebp
        //0069f921 5d
        pop ebp
        //0069f922 c20c00
        ret 0ch
        packing_69f925:
        //0069f925 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0069f928 8d4c3008
        lea ecx, [eax + esi + 8]
        //0069f92c 8d543004
        lea edx, [eax + esi + 4]
        //0069f930 8d5dcc
        lea ebx, [ebp - 034h]
        //0069f933 6a08
        push 8
        //0069f935 53
        push ebx
        //0069f936 6a04
        push 4
        //0069f938 6a01
        push 1
        //0069f93a ff74fe04
        push dword ptr [esi + edi*8 + 4]
        //0069f93e ff74fe0c
        push dword ptr [esi + edi*8 + 0ch]
        //0069f942 52
        push edx
        //0069f943 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069f946 e825740f00
        call insertArray
        //0069f94b eb9c
        jmp packing_69f8e9
        packing_69f94d:
        //0069f94d 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0069f950 8d4c3008
        lea ecx, [eax + esi + 8]
        //0069f954 8d543004
        lea edx, [eax + esi + 4]
        //0069f958 8d5dcc
        lea ebx, [ebp - 034h]
        //0069f95b 6a08
        push 8
        //0069f95d 53
        push ebx
        //0069f95e 6a04
        push 4
        //0069f960 6a01
        push 1
        //0069f962 ff74fe04
        push dword ptr [esi + edi*8 + 4]
        //0069f966 ff74fe0c
        push dword ptr [esi + edi*8 + 0ch]
        //0069f96a 52
        push edx
        //0069f96b 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069f96e e8fd730f00
        call insertArray
        //0069f973 e9b7feffff
        jmp packing_69f82f
        packing_69f978:
        //0069f978 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0069f97b 8d4c3008
        lea ecx, [eax + esi + 8]
        //0069f97f 8d543004
        lea edx, [eax + esi + 4]
        //0069f983 8d5dcc
        lea ebx, [ebp - 034h]
        //0069f986 6a08
        push 8
        //0069f988 53
        push ebx
        //0069f989 6a04
        push 4
        //0069f98b 6a01
        push 1
        //0069f98d ff74fe04
        push dword ptr [esi + edi*8 + 4]
        //0069f991 ff74fe0c
        push dword ptr [esi + edi*8 + 0ch]
        //0069f995 52
        push edx
        //0069f996 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069f999 e8d2730f00
        call insertArray
        //0069f99e e9cefdffff
        jmp packing_69f771
        packing_69f9a3:
        //0069f9a3 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //0069f9a6 8b5014
        mov edx, dword ptr [eax + 014h]
        //0069f9a9 2b55e8
        sub edx, dword ptr [ebp - 018h]
        //0069f9ac 8955dc
        mov dword ptr [ebp - 024h], edx
        //0069f9af e9f7fcffff
        jmp packing_69f6ab
        packing_69f9b4:
        //0069f9b4 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069f9b7 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069f9ba 894204
        mov dword ptr [edx + 4], eax
        //0069f9bd e9a7fcffff
        jmp packing_69f669
        packing_69f9c2:
        //0069f9c2 33c0
        xor eax, eax
        //0069f9c4 8b7dd0
        mov edi, dword ptr [ebp - 030h]
        //0069f9c7 8b75d4
        mov esi, dword ptr [ebp - 02ch]
        //0069f9ca 8b5dd8
        mov ebx, dword ptr [ebp - 028h]
        //0069f9cd 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0069f9d0 64890d00000000
        mov dword ptr fs:[0], ecx
        //0069f9d7 8be5
        mov esp, ebp
        //0069f9d9 5d
        pop ebp
        //0069f9da c20c00
        ret 0ch
    }
}
__declspec(naked) void meshPackingNative0069f3e8() {
    __asm {
        //0069f3e8 55
        push ebp
        //0069f3e9 8bec
        mov ebp, esp
        //0069f3eb 6aff
        push -1
        //0069f3ed 6818508d00
        push offset lrcMeshPackingHandler0069f3e8
        //0069f3f2 64a100000000
        mov eax, dword ptr fs:[0]
        //0069f3f8 50
        push eax
        //0069f3f9 64892500000000
        mov dword ptr fs:[0], esp
        //0069f400 83ec1c
        sub esp, 01ch
        //0069f403 8965f0
        mov dword ptr [ebp - 010h], esp
        //0069f406 897ddc
        mov dword ptr [ebp - 024h], edi
        //0069f409 8975e0
        mov dword ptr [ebp - 020h], esi
        //0069f40c 895de4
        mov dword ptr [ebp - 01ch], ebx
        //0069f40f 33c0
        xor eax, eax
        //0069f411 894de8
        mov dword ptr [ebp - 018h], ecx
        //0069f414 83790400
        cmp dword ptr [ecx + 4], 0
        //0069f418 8945ec
        mov dword ptr [ebp - 014h], eax
        //0069f41b 7e45
        jle packing_69f462
        packing_69f41d:
        //0069f41d 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0069f420 8d0c00
        lea ecx, [eax + eax]
        //0069f423 03c9
        add ecx, ecx
        //0069f425 03c9
        add ecx, ecx
        //0069f427 03c9
        add ecx, ecx
        //0069f429 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0069f42c 034a08
        add ecx, dword ptr [edx + 8]
        //0069f42f 894dd8
        mov dword ptr [ebp - 028h], ecx
        //0069f432 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0069f439 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0069f440 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0069f443 8b5008
        mov edx, dword ptr [eax + 8]
        //0069f446 85d2
        test edx, edx
        //0069f448 7409
        je packing_69f453
        //0069f44a 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //0069f44d 8b01
        mov eax, dword ptr [ecx]
        //0069f44f 52
        push edx
        //0069f450 ff5024
        call dword ptr [eax + 024h]
        packing_69f453:
        //0069f453 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0069f456 40
        inc eax
        //0069f457 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0069f45a 8945ec
        mov dword ptr [ebp - 014h], eax
        //0069f45d 3b4204
        cmp eax, dword ptr [edx + 4]
        //0069f460 7cbb
        jl packing_69f41d
        packing_69f462:
        //0069f462 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069f465 8b5008
        mov edx, dword ptr [eax + 8]
        //0069f468 85d2
        test edx, edx
        //0069f46a 7409
        je packing_69f475
        //0069f46c 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //0069f46f 8b19
        mov ebx, dword ptr [ecx]
        //0069f471 52
        push edx
        //0069f472 ff5324
        call dword ptr [ebx + 024h]
        packing_69f475:
        //0069f475 8b7ddc
        mov edi, dword ptr [ebp - 024h]
        //0069f478 8b75e0
        mov esi, dword ptr [ebp - 020h]
        //0069f47b 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        //0069f47e 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0069f481 64890d00000000
        mov dword ptr fs:[0], ecx
        //0069f488 8be5
        mov esp, ebp
        //0069f48a 5d
        pop ebp
        //0069f48b c3
        ret
    }
}
