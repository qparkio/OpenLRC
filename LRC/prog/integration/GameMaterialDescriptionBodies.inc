const std::uint8_t descriptorData009bc520[1] = {0x0};
const std::uint8_t descriptorData009c1584[9] = {0x6c,0x69,0x67,0x68,0x74,0x69,0x6e,0x67,0x0};
const std::uint8_t descriptorData009f3540[6] = {0x5b,0x71,0x5d,0xd,0xa,0x0};
const std::uint8_t descriptorData009f3548[2] = {0x71,0x0};
const std::uint8_t descriptorData009f354c[7] = {0x76,0x6c,0x74,0x6d,0x61,0x70,0x0};
const std::uint8_t descriptorData009f3554[9] = {0x6c,0x69,0x67,0x68,0x74,0x6d,0x61,0x70,0x0};
const std::uint8_t descriptorData009f3560[15] = {0x72,0x65,0x61,0x6c,0x5f,0x74,0x77,0x6f,0x5f,0x73,0x69,0x64,0x65,0x64,0x0};
__declspec(naked) void descriptorNative00650dd4() {
    __asm {
        //00650dd4 55
        push ebp
        //00650dd5 8bec
        mov ebp, esp
        //00650dd7 6aff
        push -1
        //00650dd9 6832048d00
        push offset lrcMaterialDescriptionHandler00650dd4
        //00650dde 64a100000000
        mov eax, dword ptr fs:[0]
        //00650de4 50
        push eax
        //00650de5 64892500000000
        mov dword ptr fs:[0], esp
        //00650dec 81ecc4000000
        sub esp, 0c4h
        //00650df2 8965f0
        mov dword ptr [ebp - 010h], esp
        //00650df5 897ddc
        mov dword ptr [ebp - 024h], edi
        //00650df8 8975e0
        mov dword ptr [ebp - 020h], esi
        //00650dfb 895de4
        mov dword ptr [ebp - 01ch], ebx
        //00650dfe 8955e8
        mov dword ptr [ebp - 018h], edx
        //00650e01 85c9
        test ecx, ecx
        //00650e03 894dec
        mov dword ptr [ebp - 014h], ecx
        //00650e06 0f84d7000000
        je descriptor_650ee3
        //00650e0c 8b01
        mov eax, dword ptr [ecx]
        //00650e0e ff5024
        call dword ptr [eax + 024h]
        //00650e11 8bc8
        mov ecx, eax
        //00650e13 e8ec100200
        call FindGameMaterialShaderClass
        //00650e18 85c0
        test eax, eax
        //00650e1a 0f84c3000000
        je descriptor_650ee3
        //00650e20 ba00000000
        mov edx, 0
        //00650e25 8955c4
        mov dword ptr [ebp - 03ch], edx
        //00650e28 8955c8
        mov dword ptr [ebp - 038h], edx
        //00650e2b c745fc00000000
        mov dword ptr [ebp - 4], 0
        //00650e32 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //00650e35 8b5dec
        mov ebx, dword ptr [ebp - 014h]
        //00650e38 8d8d30ffffff
        lea ecx, [ebp - 0d0h]
        //00650e3e 52
        push edx
        //00650e3f 53
        push ebx
        //00650e40 50
        push eax
        //00650e41 e8921c0000
        call ConstructGameMaterialDescription
        //00650e46 c745d800000000
        mov dword ptr [ebp - 028h], 0
        //00650e4d 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //00650e53 8b01
        mov eax, dword ptr [ecx]
        //00650e55 68c4000000
        push 0c4h
        //00650e5a ff5010
        call dword ptr [eax + 010h]
        //00650e5d 8945ec
        mov dword ptr [ebp - 014h], eax
        //00650e60 8945cc
        mov dword ptr [ebp - 034h], eax
        //00650e63 c745d400000000
        mov dword ptr [ebp - 02ch], 0
        //00650e6a c745fc01000000
        mov dword ptr [ebp - 4], 1
        //00650e71 85c0
        test eax, eax
        //00650e73 7423
        je descriptor_650e98
        //00650e75 b801000000
        mov eax, 1
        //00650e7a 8d9530ffffff
        lea edx, [ebp - 0d0h]
        //00650e80 8b4dec
        mov ecx, dword ptr [ebp - 014h]
        //00650e83 8945d8
        mov dword ptr [ebp - 028h], eax
        //00650e86 8945d4
        mov dword ptr [ebp - 02ch], eax
        //00650e89 52
        push edx
        //00650e8a e865000000
        call ConstructGameShaderMaterialAt
        //00650e8f c745d800000000
        mov dword ptr [ebp - 028h], 0
        //00650e96 eb05
        jmp descriptor_650e9d
        descriptor_650e98:
        //00650e98 33c0
        xor eax, eax
        //00650e9a 8945ec
        mov dword ptr [ebp - 014h], eax
        descriptor_650e9d:
        //00650e9d 8d8530ffffff
        lea eax, [ebp - 0d0h]
        //00650ea3 8945d0
        mov dword ptr [ebp - 030h], eax
        //00650ea6 c745fc02000000
        mov dword ptr [ebp - 4], 2
        //00650ead c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //00650eb4 8b45c4
        mov eax, dword ptr [ebp - 03ch]
        //00650eb7 85c0
        test eax, eax
        //00650eb9 740c
        je descriptor_650ec7
        //00650ebb 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //00650ec1 8b11
        mov edx, dword ptr [ecx]
        //00650ec3 50
        push eax
        //00650ec4 ff5224
        call dword ptr [edx + 024h]
        descriptor_650ec7:
        //00650ec7 33d2
        xor edx, edx
        //00650ec9 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00650ecc 8955c4
        mov dword ptr [ebp - 03ch], edx
        //00650ecf 8955c8
        mov dword ptr [ebp - 038h], edx
        //00650ed2 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        //00650ed5 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //00650ed8 64890d00000000
        mov dword ptr fs:[0], ecx
        //00650edf 8be5
        mov esp, ebp
        //00650ee1 5d
        pop ebp
        //00650ee2 c3
        ret
        descriptor_650ee3:
        //00650ee3 33c0
        xor eax, eax
        //00650ee5 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //00650ee8 64890d00000000
        mov dword ptr fs:[0], ecx
        //00650eef 8be5
        mov esp, ebp
        //00650ef1 5d
        pop ebp
        //00650ef2 c3
        ret
    }
}
__declspec(naked) void descriptorNative00652ad8() {
    __asm {
        //00652ad8 55
        push ebp
        //00652ad9 8bec
        mov ebp, esp
        //00652adb 6aff
        push -1
        //00652add 6860068d00
        push offset lrcMaterialDescriptionHandler00652ad8
        //00652ae2 64a100000000
        mov eax, dword ptr fs:[0]
        //00652ae8 50
        push eax
        //00652ae9 64892500000000
        mov dword ptr fs:[0], esp
        //00652af0 83ec6c
        sub esp, 06ch
        //00652af3 8965f0
        mov dword ptr [ebp - 010h], esp
        //00652af6 897ddc
        mov dword ptr [ebp - 024h], edi
        //00652af9 8975e0
        mov dword ptr [ebp - 020h], esi
        //00652afc 895de4
        mov dword ptr [ebp - 01ch], ebx
        //00652aff 8b4508
        mov eax, dword ptr [ebp + 8]
        //00652b02 894dec
        mov dword ptr [ebp - 014h], ecx
        //00652b05 0fb67510
        movzx esi, byte ptr [ebp + 010h]
        //00652b09 33db
        xor ebx, ebx
        //00652b0b 8901
        mov dword ptr [ecx], eax
        //00652b0d b8ffffffff
        mov eax, 0ffffffffh
        //00652b12 66898188000000
        mov word ptr [ecx + 088h], ax
        //00652b19 c6818a00000003
        mov byte ptr [ecx + 08ah], 3
        //00652b20 c6818b00000000
        mov byte ptr [ecx + 08bh], 0
        descriptor_652b27:
        //00652b27 8b4d0c
        mov ecx, dword ptr [ebp + 0ch]
        //00652b2a 8b01
        mov eax, dword ptr [ecx]
        //00652b2c 53
        push ebx
        //00652b2d ff5008
        call dword ptr [eax + 8]
        //00652b30 0fb7c8
        movzx ecx, ax
        //00652b33 8bd6
        mov edx, esi
        //00652b35 e82eb60300
        call descriptorRegisterTexture
        //00652b3a 8b7dec
        mov edi, dword ptr [ebp - 014h]
        //00652b3d 8b4d0c
        mov ecx, dword ptr [ebp + 0ch]
        //00652b40 89449f48
        mov dword ptr [edi + ebx*4 + 048h], eax
        //00652b44 8b01
        mov eax, dword ptr [ecx]
        //00652b46 53
        push ebx
        //00652b47 ff5010
        call dword ptr [eax + 010h]
        //00652b4a 8bc7
        mov eax, edi
        //00652b4c d95c9868
        fstp dword ptr [eax + ebx*4 + 068h]
        //00652b50 43
        inc ebx
        //00652b51 83fb08
        cmp ebx, 8
        //00652b54 7cd1
        jl descriptor_652b27
        //00652b56 8b4d0c
        mov ecx, dword ptr [ebp + 0ch]
        //00652b59 8b01
        mov eax, dword ptr [ecx]
        //00652b5b ff5018
        call dword ptr [eax + 018h]
        //00652b5e 83f803
        cmp eax, 3
        //00652b61 7571
        jne descriptor_652bd4
        //00652b63 8bcf
        mov ecx, edi
        //00652b65 8d5104
        lea edx, [ecx + 4]
        //00652b68 8b5d0c
        mov ebx, dword ptr [ebp + 0ch]
        //00652b6b 8d4344
        lea eax, [ebx + 044h]
        //00652b6e 8b30
        mov esi, dword ptr [eax]
        //00652b70 8b7804
        mov edi, dword ptr [eax + 4]
        //00652b73 8932
        mov dword ptr [edx], esi
        //00652b75 8b4808
        mov ecx, dword ptr [eax + 8]
        //00652b78 897a04
        mov dword ptr [edx + 4], edi
        //00652b7b 894a08
        mov dword ptr [edx + 8], ecx
        //00652b7e 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //00652b81 894a0c
        mov dword ptr [edx + 0ch], ecx
        //00652b84 8b4810
        mov ecx, dword ptr [eax + 010h]
        //00652b87 894a10
        mov dword ptr [edx + 010h], ecx
        //00652b8a 8b4814
        mov ecx, dword ptr [eax + 014h]
        //00652b8d 894a14
        mov dword ptr [edx + 014h], ecx
        //00652b90 8b4818
        mov ecx, dword ptr [eax + 018h]
        //00652b93 894a18
        mov dword ptr [edx + 018h], ecx
        //00652b96 8b481c
        mov ecx, dword ptr [eax + 01ch]
        //00652b99 894a1c
        mov dword ptr [edx + 01ch], ecx
        //00652b9c 8b4820
        mov ecx, dword ptr [eax + 020h]
        //00652b9f 894a20
        mov dword ptr [edx + 020h], ecx
        //00652ba2 8b4824
        mov ecx, dword ptr [eax + 024h]
        //00652ba5 894a24
        mov dword ptr [edx + 024h], ecx
        //00652ba8 8b4828
        mov ecx, dword ptr [eax + 028h]
        //00652bab 894a28
        mov dword ptr [edx + 028h], ecx
        //00652bae 8b482c
        mov ecx, dword ptr [eax + 02ch]
        //00652bb1 894a2c
        mov dword ptr [edx + 02ch], ecx
        //00652bb4 8b4830
        mov ecx, dword ptr [eax + 030h]
        //00652bb7 894a30
        mov dword ptr [edx + 030h], ecx
        //00652bba 8b4834
        mov ecx, dword ptr [eax + 034h]
        //00652bbd 894a34
        mov dword ptr [edx + 034h], ecx
        //00652bc0 8b4838
        mov ecx, dword ptr [eax + 038h]
        //00652bc3 894a38
        mov dword ptr [edx + 038h], ecx
        //00652bc6 8b483c
        mov ecx, dword ptr [eax + 03ch]
        //00652bc9 8b4040
        mov eax, dword ptr [eax + 040h]
        //00652bcc 894a3c
        mov dword ptr [edx + 03ch], ecx
        //00652bcf 894240
        mov dword ptr [edx + 040h], eax
        //00652bd2 eb3f
        jmp descriptor_652c13
        descriptor_652bd4:
        //00652bd4 b80000803f
        mov eax, 03f800000h
        //00652bd9 8bcf
        mov ecx, edi
        //00652bdb ba00000000
        mov edx, 0
        //00652be0 894114
        mov dword ptr [ecx + 014h], eax
        //00652be3 894118
        mov dword ptr [ecx + 018h], eax
        //00652be6 89411c
        mov dword ptr [ecx + 01ch], eax
        //00652be9 894120
        mov dword ptr [ecx + 020h], eax
        //00652bec 894104
        mov dword ptr [ecx + 4], eax
        //00652bef 894108
        mov dword ptr [ecx + 8], eax
        //00652bf2 89410c
        mov dword ptr [ecx + 0ch], eax
        //00652bf5 894110
        mov dword ptr [ecx + 010h], eax
        //00652bf8 894124
        mov dword ptr [ecx + 024h], eax
        //00652bfb 894128
        mov dword ptr [ecx + 028h], eax
        //00652bfe 89412c
        mov dword ptr [ecx + 02ch], eax
        //00652c01 894130
        mov dword ptr [ecx + 030h], eax
        //00652c04 895134
        mov dword ptr [ecx + 034h], edx
        //00652c07 895138
        mov dword ptr [ecx + 038h], edx
        //00652c0a 89513c
        mov dword ptr [ecx + 03ch], edx
        //00652c0d 895140
        mov dword ptr [ecx + 040h], edx
        //00652c10 895144
        mov dword ptr [ecx + 044h], edx
        descriptor_652c13:
        //00652c13 8d45c8
        lea eax, [ebp - 038h]
        //00652c16 8b0d346a9b00
        mov ecx, dword ptr [stringAllocator]
        //00652c1c ba00000000
        mov edx, 0
        //00652c21 8945c0
        mov dword ptr [ebp - 040h], eax
        //00652c24 8955d0
        mov dword ptr [ebp - 030h], edx
        //00652c27 8955cc
        mov dword ptr [ebp - 034h], edx
        //00652c2a 8955c8
        mov dword ptr [ebp - 038h], edx
        //00652c2d 894dd4
        mov dword ptr [ebp - 02ch], ecx
        //00652c30 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //00652c37 b840359f00
        mov eax, offset descriptorData009f3540
        //00652c3c 85c0
        test eax, eax
        //00652c3e 0f8456000000
        je descriptor_652c9a
        //00652c44 8b45c8
        mov eax, dword ptr [ebp - 038h]
        //00652c47 83f806
        cmp eax, 6
        //00652c4a 7c0c
        jl descriptor_652c58
        //00652c4c c745cc06000000
        mov dword ptr [ebp - 034h], 6
        //00652c53 8b5dd0
        mov ebx, dword ptr [ebp - 030h]
        //00652c56 eb31
        jmp descriptor_652c89
        descriptor_652c58:
        //00652c58 8b75d4
        mov esi, dword ptr [ebp - 02ch]
        //00652c5b 8b06
        mov eax, dword ptr [esi]
        //00652c5d 8bce
        mov ecx, esi
        //00652c5f 6a06
        push 6
        //00652c61 ff75d0
        push dword ptr [ebp - 030h]
        //00652c64 ff5020
        call dword ptr [eax + 020h]
        //00652c67 8bd8
        mov ebx, eax
        //00652c69 8b16
        mov edx, dword ptr [esi]
        //00652c6b 8bce
        mov ecx, esi
        //00652c6d 53
        push ebx
        //00652c6e ff5208
        call dword ptr [edx + 8]
        //00652c71 85db
        test ebx, ebx
        //00652c73 0f8421000000
        je descriptor_652c9a
        //00652c79 c745cc06000000
        mov dword ptr [ebp - 034h], 6
        //00652c80 c1e800
        shr eax, 0
        //00652c83 8945c8
        mov dword ptr [ebp - 038h], eax
        //00652c86 895dd0
        mov dword ptr [ebp - 030h], ebx
        descriptor_652c89:
        //00652c89 b940359f00
        mov ecx, offset descriptorData009f3540
        //00652c8e 8b11
        mov edx, dword ptr [ecx]
        //00652c90 0fb77104
        movzx esi, word ptr [ecx + 4]
        //00652c94 8913
        mov dword ptr [ebx], edx
        //00652c96 66897304
        mov word ptr [ebx + 4], si
        descriptor_652c9a:
        //00652c9a c745fc01000000
        mov dword ptr [ebp - 4], 1
        //00652ca1 8b450c
        mov eax, dword ptr [ebp + 0ch]
        //00652ca4 8d4dc8
        lea ecx, [ebp - 038h]
        //00652ca7 ff7010
        push dword ptr [eax + 010h]
        //00652caa e8b92d1400
        call descriptorAppendString
        //00652caf 8d4d88
        lea ecx, [ebp - 078h]
        //00652cb2 e87d4c1400
        call ConstructPhysicalIni
        //00652cb7 c745fc02000000
        mov dword ptr [ebp - 4], 2
        //00652cbe 8b45d0
        mov eax, dword ptr [ebp - 030h]
        //00652cc1 85c0
        test eax, eax
        //00652cc3 0f842b030000
        je descriptor_652ff4
        //00652cc9 837dcc00
        cmp dword ptr [ebp - 034h], 0
        //00652ccd 0f8e21030000
        jle descriptor_652ff4
        descriptor_652cd3:
        //00652cd3 6848359f00
        push offset descriptorData009f3548
        //00652cd8 8d4d88
        lea ecx, [ebp - 078h]
        //00652cdb 50
        push eax
        //00652cdc e833641400
        call LoadAndSelectPhysicalIni
        //00652ce1 6820c59b00
        push offset descriptorData009bc520
        //00652ce6 8d4d88
        lea ecx, [ebp - 078h]
        //00652ce9 6884159c00
        push offset descriptorData009c1584
        //00652cee e8c1641400
        call PhysicalIniString
        //00652cf3 8bd8
        mov ebx, eax
        //00652cf5 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //00652cf8 c6828c00000000
        mov byte ptr [edx + 08ch], 0
        //00652cff 6854359f00
        push offset descriptorData009f3554
        //00652d04 53
        push ebx
        //00652d05 e8c3b81700
        call descriptorCompare
        //00652d0a 83c408
        add esp, 8
        //00652d0d 85c0
        test eax, eax
        //00652d0f 750c
        jne descriptor_652d1d
        //00652d11 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00652d14 c6808c00000001
        mov byte ptr [eax + 08ch], 1
        //00652d1b eb1c
        jmp descriptor_652d39
        descriptor_652d1d:
        //00652d1d 684c359f00
        push offset descriptorData009f354c
        //00652d22 53
        push ebx
        //00652d23 e8a5b81700
        call descriptorCompare
        //00652d28 83c408
        add esp, 8
        //00652d2b 85c0
        test eax, eax
        //00652d2d 750a
        jne descriptor_652d39
        //00652d2f 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00652d32 c6808c00000002
        mov byte ptr [eax + 08ch], 2
        descriptor_652d39:
        //00652d39 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00652d3c 8b18
        mov ebx, dword ptr [eax]
        //00652d3e 8b5b4c
        mov ebx, dword ptr [ebx + 04ch]
        //00652d41 8b8094000000
        mov eax, dword ptr [eax + 094h]
        //00652d47 85c0
        test eax, eax
        //00652d49 740c
        je descriptor_652d57
        //00652d4b 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //00652d51 8b11
        mov edx, dword ptr [ecx]
        //00652d53 50
        push eax
        //00652d54 ff5224
        call dword ptr [edx + 024h]
        descriptor_652d57:
        //00652d57 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00652d5a 85db
        test ebx, ebx
        //00652d5c c7809400000000000000
        mov dword ptr [eax + 094h], 0
        //00652d66 899898000000
        mov dword ptr [eax + 098h], ebx
        //00652d6c 7e23
        jle descriptor_652d91
        //00652d6e 03db
        add ebx, ebx
        //00652d70 03db
        add ebx, ebx
        //00652d72 03db
        add ebx, ebx
        //00652d74 03db
        add ebx, ebx
        //00652d76 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //00652d7c 8b01
        mov eax, dword ptr [ecx]
        //00652d7e 53
        push ebx
        //00652d7f ff5010
        call dword ptr [eax + 010h]
        //00652d82 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //00652d85 8b9a98000000
        mov ebx, dword ptr [edx + 098h]
        //00652d8b 898294000000
        mov dword ptr [edx + 094h], eax
        descriptor_652d91:
        //00652d91 33f6
        xor esi, esi
        descriptor_652d93:
        //00652d93 3bf3
        cmp esi, ebx
        //00652d95 0f8d0c010000
        jge descriptor_652ea7
        //00652d9b 8b4dec
        mov ecx, dword ptr [ebp - 014h]
        //00652d9e 8b01
        mov eax, dword ptr [ecx]
        //00652da0 8d0c36
        lea ecx, [esi + esi]
        //00652da3 03c9
        add ecx, ecx
        //00652da5 2bce
        sub ecx, esi
        //00652da7 03c9
        add ecx, ecx
        //00652da9 03c9
        add ecx, ecx
        //00652dab 2bce
        sub ecx, esi
        //00652dad 8d3c09
        lea edi, [ecx + ecx]
        //00652db0 03ff
        add edi, edi
        //00652db2 8b5050
        mov edx, dword ptr [eax + 050h]
        //00652db5 0fb6448a28
        movzx eax, byte ptr [edx + ecx*4 + 028h]
        //00652dba 85c0
        test eax, eax
        //00652dbc 0f85df000000
        jne descriptor_652ea1
        //00652dc2 8d0436
        lea eax, [esi + esi]
        //00652dc5 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //00652dc8 33db
        xor ebx, ebx
        //00652dca 8945e8
        mov dword ptr [ebp - 018h], eax
        //00652dcd 8d0400
        lea eax, [eax + eax]
        //00652dd0 03c0
        add eax, eax
        //00652dd2 03c0
        add eax, eax
        //00652dd4 038294000000
        add eax, dword ptr [edx + 094h]
        //00652dda 8918
        mov dword ptr [eax], ebx
        //00652ddc 895804
        mov dword ptr [eax + 4], ebx
        //00652ddf 895808
        mov dword ptr [eax + 8], ebx
        //00652de2 89580c
        mov dword ptr [eax + 0ch], ebx
        //00652de5 8b02
        mov eax, dword ptr [edx]
        //00652de7 8b5050
        mov edx, dword ptr [eax + 050h]
        //00652dea 8d1c17
        lea ebx, [edi + edx]
        //00652ded 8b4314
        mov eax, dword ptr [ebx + 014h]
        //00652df0 83f802
        cmp eax, 2
        //00652df3 0f8473010000
        je descriptor_652f6c
        //00652df9 85c0
        test eax, eax
        //00652dfb 746b
        je descriptor_652e68
        //00652dfd 83f801
        cmp eax, 1
        //00652e00 753b
        jne descriptor_652e3d
        //00652e02 8b448a08
        mov eax, dword ptr [edx + ecx*4 + 8]
        //00652e06 85c0
        test eax, eax
        //00652e08 0f844a010000
        je descriptor_652f58
        //00652e0e 837c8a0400
        cmp dword ptr [edx + ecx*4 + 4], 0
        //00652e13 0f8e3f010000
        jle descriptor_652f58
        descriptor_652e19:
        //00652e19 ff748a18
        push dword ptr [edx + ecx*4 + 018h]
        //00652e1d 8d4d88
        lea ecx, [ebp - 078h]
        //00652e20 50
        push eax
        //00652e21 e8ba661400
        call PhysicalIniReal
        //00652e26 8b4dec
        mov ecx, dword ptr [ebp - 014h]
        //00652e29 8b8194000000
        mov eax, dword ptr [ecx + 094h]
        //00652e2f 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //00652e32 d91cd0
        fstp dword ptr [eax + edx*8]
        //00652e35 8b9998000000
        mov ebx, dword ptr [ecx + 098h]
        //00652e3b eb64
        jmp descriptor_652ea1
        descriptor_652e3d:
        //00652e3d 83f803
        cmp eax, 3
        //00652e40 751b
        jne descriptor_652e5d
        //00652e42 8b448a18
        mov eax, dword ptr [edx + ecx*4 + 018h]
        //00652e46 8b5dec
        mov ebx, dword ptr [ebp - 014h]
        //00652e49 8b9394000000
        mov edx, dword ptr [ebx + 094h]
        //00652e4f 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //00652e52 8904ca
        mov dword ptr [edx + ecx*8], eax
        //00652e55 8b9b98000000
        mov ebx, dword ptr [ebx + 098h]
        //00652e5b eb44
        jmp descriptor_652ea1
        descriptor_652e5d:
        //00652e5d 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00652e60 8b9898000000
        mov ebx, dword ptr [eax + 098h]
        //00652e66 eb39
        jmp descriptor_652ea1
        descriptor_652e68:
        //00652e68 8b448a08
        mov eax, dword ptr [edx + ecx*4 + 8]
        //00652e6c 85c0
        test eax, eax
        //00652e6e 0f84ee000000
        je descriptor_652f62
        //00652e74 837c8a0400
        cmp dword ptr [edx + ecx*4 + 4], 0
        //00652e79 0f8ee3000000
        jle descriptor_652f62
        descriptor_652e7f:
        //00652e7f ff748a18
        push dword ptr [edx + ecx*4 + 018h]
        //00652e83 8d4d88
        lea ecx, [ebp - 078h]
        //00652e86 50
        push eax
        //00652e87 e804661400
        call PhysicalIniInt
        //00652e8c 8b5dec
        mov ebx, dword ptr [ebp - 014h]
        //00652e8f 8b9394000000
        mov edx, dword ptr [ebx + 094h]
        //00652e95 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //00652e98 8904ca
        mov dword ptr [edx + ecx*8], eax
        //00652e9b 8b9b98000000
        mov ebx, dword ptr [ebx + 098h]
        descriptor_652ea1:
        //00652ea1 46
        inc esi
        //00652ea2 e9ecfeffff
        jmp descriptor_652d93
        descriptor_652ea7:
        //00652ea7 33c0
        xor eax, eax
        //00652ea9 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //00652eac 0fb6928c000000
        movzx edx, byte ptr [edx + 08ch]
        //00652eb3 83fa01
        cmp edx, 1
        //00652eb6 0f8421010000
        je descriptor_652fdd
        //00652ebc 83fa02
        cmp edx, 2
        //00652ebf 0f8401010000
        je descriptor_652fc6
        //00652ec5 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //00652ec8 c7829000000000000000
        mov dword ptr [edx + 090h], 0
        descriptor_652ed2:
        //00652ed2 8b550c
        mov edx, dword ptr [ebp + 0ch]
        //00652ed5 f6420420
        test byte ptr [edx + 4], 020h
        //00652ed9 740c
        je descriptor_652ee7
        //00652edb 83c804
        or eax, 4
        //00652ede 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //00652ee1 898290000000
        mov dword ptr [edx + 090h], eax
        descriptor_652ee7:
        //00652ee7 6a00
        push 0
        //00652ee9 8d4d88
        lea ecx, [ebp - 078h]
        //00652eec 6860359f00
        push offset descriptorData009f3560
        //00652ef1 e88e641400
        call PhysicalIniBool
        //00652ef6 85c0
        test eax, eax
        //00652ef8 7412
        je descriptor_652f0c
        //00652efa 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //00652efd 8b8290000000
        mov eax, dword ptr [edx + 090h]
        //00652f03 83c808
        or eax, 8
        //00652f06 898290000000
        mov dword ptr [edx + 090h], eax
        descriptor_652f0c:
        //00652f0c c745fc01000000
        mov dword ptr [ebp - 4], 1
        //00652f13 8d4d88
        lea ecx, [ebp - 078h]
        //00652f16 e8a54e1400
        call DestroyPhysicalIni
        //00652f1b 8d45c8
        lea eax, [ebp - 038h]
        //00652f1e 8945d8
        mov dword ptr [ebp - 028h], eax
        //00652f21 c745fc03000000
        mov dword ptr [ebp - 4], 3
        //00652f28 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //00652f2f 8b45d0
        mov eax, dword ptr [ebp - 030h]
        //00652f32 85c0
        test eax, eax
        //00652f34 7409
        je descriptor_652f3f
        //00652f36 8b4dd4
        mov ecx, dword ptr [ebp - 02ch]
        //00652f39 8b11
        mov edx, dword ptr [ecx]
        //00652f3b 50
        push eax
        //00652f3c ff5224
        call dword ptr [edx + 024h]
        descriptor_652f3f:
        //00652f3f 8b7ddc
        mov edi, dword ptr [ebp - 024h]
        //00652f42 8b75e0
        mov esi, dword ptr [ebp - 020h]
        //00652f45 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        //00652f48 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //00652f4b 64890d00000000
        mov dword ptr fs:[0], ecx
        //00652f52 8be5
        mov esp, ebp
        //00652f54 5d
        pop ebp
        //00652f55 c20c00
        ret 0ch
        descriptor_652f58:
        //00652f58 b820c59b00
        mov eax, offset descriptorData009bc520
        //00652f5d e9b7feffff
        jmp descriptor_652e19
        descriptor_652f62:
        //00652f62 b820c59b00
        mov eax, offset descriptorData009bc520
        //00652f67 e913ffffff
        jmp descriptor_652e7f
        descriptor_652f6c:
        //00652f6c 8b448a08
        mov eax, dword ptr [edx + ecx*4 + 8]
        //00652f70 85c0
        test eax, eax
        //00652f72 744b
        je descriptor_652fbf
        //00652f74 837c8a0400
        cmp dword ptr [edx + ecx*4 + 4], 0
        //00652f79 7e44
        jle descriptor_652fbf
        descriptor_652f7b:
        //00652f7b 8d5db0
        lea ebx, [ebp - 050h]
        //00652f7e 8d543a18
        lea edx, [edx + edi + 018h]
        //00652f82 8d4d88
        lea ecx, [ebp - 078h]
        //00652f85 52
        push edx
        //00652f86 50
        push eax
        //00652f87 53
        push ebx
        //00652f88 e8136d1400
        call PhysicalIniColor4
        //00652f8d 8b4dec
        mov ecx, dword ptr [ebp - 014h]
        //00652f90 8b8194000000
        mov eax, dword ptr [ecx + 094h]
        //00652f96 8b5db0
        mov ebx, dword ptr [ebp - 050h]
        //00652f99 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //00652f9c 891cd0
        mov dword ptr [eax + edx*8], ebx
        //00652f9f 8b7db4
        mov edi, dword ptr [ebp - 04ch]
        //00652fa2 897cd004
        mov dword ptr [eax + edx*8 + 4], edi
        //00652fa6 8b5db8
        mov ebx, dword ptr [ebp - 048h]
        //00652fa9 895cd008
        mov dword ptr [eax + edx*8 + 8], ebx
        //00652fad 8b5dbc
        mov ebx, dword ptr [ebp - 044h]
        //00652fb0 895cd00c
        mov dword ptr [eax + edx*8 + 0ch], ebx
        //00652fb4 8b9998000000
        mov ebx, dword ptr [ecx + 098h]
        //00652fba e9e2feffff
        jmp descriptor_652ea1
        descriptor_652fbf:
        //00652fbf b820c59b00
        mov eax, offset descriptorData009bc520
        //00652fc4 ebb5
        jmp descriptor_652f7b
        descriptor_652fc6:
        //00652fc6 b802000000
        mov eax, 2
        //00652fcb 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //00652fce c7829000000002000000
        mov dword ptr [edx + 090h], 2
        //00652fd8 e9f5feffff
        jmp descriptor_652ed2
        descriptor_652fdd:
        //00652fdd b801000000
        mov eax, 1
        //00652fe2 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //00652fe5 c7829000000001000000
        mov dword ptr [edx + 090h], 1
        //00652fef e9defeffff
        jmp descriptor_652ed2
        descriptor_652ff4:
        //00652ff4 b820c59b00
        mov eax, offset descriptorData009bc520
        //00652ff9 e9d5fcffff
        jmp descriptor_652cd3
    }
}
