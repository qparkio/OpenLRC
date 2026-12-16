void reftexNative0042a490();
void reftexNative0042a5b0();
void reftexNative0042a6fc();
void reftexNative0042a74c();
void reftexNative0042a764();
void reftexNative0042a7d0();
void reftexNative0042ac34();
void reftexNative0042aec4();
void reftexNative0042b210();
void reftexNative0042b9b0();
__declspec(align(8)) const std::uint8_t reftexData008f9958[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0};
__declspec(align(8)) const std::uint8_t reftexData008f9960[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0xf0,0x3f};
__declspec(align(8)) const std::uint8_t reftexData008f9968[8] = {0x9a,0x99,0x99,0x99,0x99,0x99,0xc9,0x3f};
__declspec(align(8)) const std::uint8_t reftexData008f9970[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0x22,0x40};
__declspec(align(8)) const std::uint8_t reftexData008f9978[8] = {0x0,0x0,0x0,0xa2,0x94,0x1a,0x6d,0x42};
__declspec(align(8)) const std::uint8_t reftexData008f9980[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0xe0,0x3f};
__declspec(align(8)) const std::uint8_t reftexData008f9988[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0xf0,0x3f};
__declspec(align(8)) const std::uint8_t reftexData008f9990[5] = {0x72,0x74,0x65,0x78,0x0};
__declspec(align(8)) const std::uint8_t reftexData008f999c[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0};
__declspec(align(8)) const std::uint8_t reftexData008f99a0[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0x80,0x3f};
__declspec(align(8)) const std::uint8_t reftexData008f99a4[8] = {0x0,0x0,0x80,0x3f,0x0,0x0,0x0,0x0};
__declspec(align(8)) const std::uint8_t reftexData008f99a8[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0x80,0xbf};
__declspec(align(8)) const std::uint8_t reftexData008f99ac[8] = {0x0,0x0,0x80,0xbf,0x0,0x0,0x0,0x0};
__declspec(align(8)) const std::uint8_t reftexData008f99b0[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0x80,0xbf};
__declspec(align(8)) const std::uint8_t reftexData008f99c0[8] = {0x0,0x0,0x0,0x40,0x0,0x0,0x0,0x0};
__declspec(align(8)) const std::uint8_t reftexData008f99c4[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0x80,0xbf};
__declspec(align(8)) const std::uint8_t reftexData008f99cc[8] = {0x0,0x0,0x80,0x3f,0x0,0x0,0xc8,0x42};
__declspec(align(8)) const std::uint8_t reftexData008f99d4[8] = {0x0,0x0,0x0,0x40,0xcd,0xcc,0xcc,0x3d};
__declspec(align(8)) const std::uint8_t reftexData009be0b8[19] = {0x44,0x72,0x69,0x76,0x65,0x72,0x33,0x64,0x20,0x65,0x72,0x72,0x6f,0x72,0x3a,0xa,0x25,0x73,0x0};
__declspec(align(8)) const std::uint8_t reftexData009bff80[4] = {0x75,0x73,0x65,0x0};
__declspec(align(8)) const std::uint8_t reftexData009c0210[11] = {0x72,0x65,0x66,0x6c,0x65,0x63,0x74,0x69,0x6f,0x6e,0x0};
__declspec(align(8)) const std::uint8_t reftexData009c021c[26] = {0x2e,0x2e,0x2f,0x2e,0x2e,0x5c,0x4c,0x52,0x43,0x2f,0x70,0x72,0x6f,0x67,0x5c,0x72,0x65,0x66,0x74,0x65,0x78,0x2e,0x63,0x70,0x70,0x0};
__declspec(align(8)) const std::uint8_t reftexData009c0238[12] = {0x65,0x6e,0x76,0x69,0x72,0x6f,0x6e,0x6d,0x65,0x6e,0x74,0x0};
__declspec(naked) void reftexNative0042a490() {
    __asm {
        //0042a490 56
        push esi
        //0042a491 83ec08
        sub esp, 8
        //0042a494 8bf1
        mov esi, ecx
        //0042a496 8bce
        mov ecx, esi
        //0042a498 6810029c00
        push offset reftexData009c0210
        //0042a49d e806ec3600
        call reftexIniSelect
        //0042a4a2 6a00
        push 0
        //0042a4a4 8bce
        mov ecx, esi
        //0042a4a6 6880ff9b00
        push offset reftexData009bff80
        //0042a4ab e8d4ee3600
        call reftexIniBoolean
        //0042a4b0 85c0
        test eax, eax
        //0042a4b2 7505
        jne reftex_42a4b9
        //0042a4b4 83c408
        add esp, 8
        //0042a4b7 5e
        pop esi
        //0042a4b8 c3
        ret
        reftex_42a4b9:
        //0042a4b9 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042a4bf 8b01
        mov eax, dword ptr [ecx]
        //0042a4c1 8d3424
        lea esi, [esp]
        //0042a4c4 8d542404
        lea edx, [esp + 4]
        //0042a4c8 52
        push edx
        //0042a4c9 56
        push esi
        //0042a4ca ff90ec000000
        call dword ptr [eax + 0ech]
        //0042a4d0 85c0
        test eax, eax
        //0042a4d2 0f84ab000000
        je reftex_42a583
        reftex_42a4d8:
        //0042a4d8 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042a4de 8b01
        mov eax, dword ptr [ecx]
        //0042a4e0 ff5020
        call dword ptr [eax + 020h]
        //0042a4e3 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042a4e9 f6400440
        test byte ptr [eax + 4], 040h
        //0042a4ed 7407
        je reftex_42a4f6
        //0042a4ef b800200000
        mov eax, 02000h
        //0042a4f4 eb02
        jmp reftex_42a4f8
        reftex_42a4f6:
        //0042a4f6 33c0
        xor eax, eax
        reftex_42a4f8:
        //0042a4f8 8b11
        mov edx, dword ptr [ecx]
        //0042a4fa 0d36100000
        or eax, 01036h
        //0042a4ff 6a01
        push 1
        //0042a501 50
        push eax
        //0042a502 ff74240c
        push dword ptr [esp + 0ch]
        //0042a506 ff74240c
        push dword ptr [esp + 0ch]
        //0042a50a 6a00
        push 0
        //0042a50c ff5248
        call dword ptr [edx + 048h]
        //0042a50f a37c089300
        push edx
        mov edx,dword ptr [reftexTextureCell]
        mov dword ptr [edx + 00h], eax
        pop edx
        //0042a514 85c0
        test eax, eax
        //0042a516 743c
        je reftex_42a554
        reftex_42a518:
        //0042a518 8b10
        mov edx, dword ptr [eax]
        //0042a51a 8bc8
        mov ecx, eax
        //0042a51c 6a03
        push 3
        //0042a51e ff5218
        call dword ptr [edx + 018h]
        //0042a521 b990998f00
        mov ecx, offset reftexData008f9990
        //0042a526 e8edc52100
        call reftexShaderVariable
        //0042a52b a328a69200
        push edx
        mov edx,dword ptr [reftexShaderVariableCell]
        mov dword ptr [edx + 00h], eax
        pop edx
        //0042a530 b91c029c00
        mov ecx, offset reftexData009c021c
        //0042a535 ba49000000
        mov edx, 049h
        //0042a53a ff357c089300
        push eax
        mov eax,dword ptr [reftexTextureCell]
        mov eax, dword ptr [eax + 00h]
        xchg eax,dword ptr [esp]
        //0042a540 6890998f00
        push offset reftexData008f9990
        //0042a545 e8823a2600
        call reftexRegisterTexture
        //0042a54a a32ca69200
        push edx
        mov edx,dword ptr [reftexTextureIdCell]
        mov dword ptr [edx + 00h], eax
        pop edx
        //0042a54f 83c408
        add esp, 8
        //0042a552 5e
        pop esi
        //0042a553 c3
        ret
        reftex_42a554:
        //0042a554 b91c029c00
        mov ecx, offset reftexData009c021c
        //0042a559 ba43000000
        mov edx, 043h
        //0042a55e e8f99f3600
        call reftexDiagnosticContext
        //0042a563 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042a569 8b01
        mov eax, dword ptr [ecx]
        //0042a56b ff5010
        call dword ptr [eax + 010h]
        //0042a56e 50
        push eax
        //0042a56f 68b8e09b00
        push offset reftexData009be0b8
        //0042a574 e8239d3600
        call reftexDiagnosticImmediate
        //0042a579 83c408
        add esp, 8
        //0042a57c a17c089300
        push edx
        mov edx,dword ptr [reftexTextureCell]
        mov eax, dword ptr [edx + 00h]
        pop edx
        //0042a581 eb95
        jmp reftex_42a518
        reftex_42a583:
        //0042a583 b91c029c00
        mov ecx, offset reftexData009c021c
        //0042a588 ba3b000000
        mov edx, 03bh
        //0042a58d e8ca9f3600
        call reftexDiagnosticContext
        //0042a592 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042a598 8b01
        mov eax, dword ptr [ecx]
        //0042a59a ff5010
        call dword ptr [eax + 010h]
        //0042a59d 50
        push eax
        //0042a59e 68b8e09b00
        push offset reftexData009be0b8
        //0042a5a3 e8f49c3600
        call reftexDiagnosticImmediate
        //0042a5a8 83c408
        add esp, 8
        //0042a5ab e928ffffff
        jmp reftex_42a4d8
    }
}
__declspec(naked) void reftexNative0042a5b0() {
    __asm {
        //0042a5b0 57
        push edi
        //0042a5b1 53
        push ebx
        //0042a5b2 83ec14
        sub esp, 014h
        //0042a5b5 8b7c2420
        mov edi, dword ptr [esp + 020h]
        //0042a5b9 833d7c08930000
        push eax
        mov eax,dword ptr [reftexTextureCell]
        cmp dword ptr [eax + 00h], 0
        pop eax
        //0042a5c0 0f84cd000000
        je reftex_42a693
        //0042a5c6 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042a5cc 8b01
        mov eax, dword ptr [ecx]
        //0042a5ce ff5020
        call dword ptr [eax + 020h]
        //0042a5d1 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042a5d7 8b11
        mov edx, dword ptr [ecx]
        //0042a5d9 8d0424
        lea eax, [esp]
        //0042a5dc 50
        push eax
        //0042a5dd ff92e8000000
        call dword ptr [edx + 0e8h]
        //0042a5e3 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042a5e9 8b01
        mov eax, dword ptr [ecx]
        //0042a5eb 6a01
        push 1
        //0042a5ed 6a00
        push 0
        //0042a5ef ff357c089300
        push eax
        mov eax,dword ptr [reftexTextureCell]
        mov eax, dword ptr [eax + 00h]
        xchg eax,dword ptr [esp]
        //0042a5f5 ff90e0000000
        call dword ptr [eax + 0e0h]
        //0042a5fb 85c0
        test eax, eax
        //0042a5fd 0f84cc000000
        je reftex_42a6cf
        reftex_42a603:
        //0042a603 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042a609 33c0
        xor eax, eax
        //0042a60b 8b11
        mov edx, dword ptr [ecx]
        //0042a60d 88442410
        mov byte ptr [esp + 010h], al
        //0042a611 88442411
        mov byte ptr [esp + 011h], al
        //0042a615 88442412
        mov byte ptr [esp + 012h], al
        //0042a619 88442413
        mov byte ptr [esp + 013h], al
        //0042a61d 50
        push eax
        //0042a61e 680000803f
        push 03f800000h
        //0042a623 ff742418
        push dword ptr [esp + 018h]
        //0042a627 6a03
        push 3
        //0042a629 ff9228010000
        call dword ptr [edx + 0128h]
        //0042a62f 85c0
        test eax, eax
        //0042a631 746f
        je reftex_42a6a2
        reftex_42a633:
        //0042a633 33db
        xor ebx, ebx
        //0042a635 e83e070b00
        call reftexLocalPlayer
        //0042a63a 85c0
        test eax, eax
        //0042a63c 7406
        je reftex_42a644
        //0042a63e 8b98bc000000
        mov ebx, dword ptr [eax + 0bch]
        reftex_42a644:
        //0042a644 8b0dc01e9300
        push eax
        mov eax,dword ptr [reftexModeCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042a64a 8b01
        mov eax, dword ptr [ecx]
        //0042a64c ff5004
        call dword ptr [eax + 4]
        //0042a64f 83f801
        cmp eax, 1
        //0042a652 7447
        je reftex_42a69b
        reftex_42a654:
        //0042a654 e89f8b2700
        call reftexDrawSceneFlares
        //0042a659 57
        push edi
        //0042a65a 33c9
        xor ecx, ecx
        //0042a65c e84f130000
        call reftexNative0042b9b0
        //0042a661 8bcb
        mov ecx, ebx
        //0042a663 33d2
        xor edx, edx
        //0042a665 e8a60b0000
        call reftexNative0042b210
        //0042a66a 8bcb
        mov ecx, ebx
        //0042a66c ba01000000
        mov edx, 1
        //0042a671 e89a0b0000
        call reftexNative0042b210
        //0042a676 57
        push edi
        //0042a677 b901000000
        mov ecx, 1
        //0042a67c e82f130000
        call reftexNative0042b9b0
        //0042a681 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042a687 8b11
        mov edx, dword ptr [ecx]
        //0042a689 8d0424
        lea eax, [esp]
        //0042a68c 50
        push eax
        //0042a68d ff92d4000000
        call dword ptr [edx + 0d4h]
        reftex_42a693:
        //0042a693 83c414
        add esp, 014h
        //0042a696 5b
        pop ebx
        //0042a697 5f
        pop edi
        //0042a698 c20400
        ret 4
        reftex_42a69b:
        //0042a69b e824080000
        call reftexNative0042aec4
        //0042a6a0 ebb2
        jmp reftex_42a654
        reftex_42a6a2:
        //0042a6a2 b91c029c00
        mov ecx, offset reftexData009c021c
        //0042a6a7 ba54000000
        mov edx, 054h
        //0042a6ac e8ab9e3600
        call reftexDiagnosticContext
        //0042a6b1 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042a6b7 8b01
        mov eax, dword ptr [ecx]
        //0042a6b9 ff5010
        call dword ptr [eax + 010h]
        //0042a6bc 50
        push eax
        //0042a6bd 68b8e09b00
        push offset reftexData009be0b8
        //0042a6c2 e8d59b3600
        call reftexDiagnosticImmediate
        //0042a6c7 83c408
        add esp, 8
        //0042a6ca e964ffffff
        jmp reftex_42a633
        reftex_42a6cf:
        //0042a6cf b91c029c00
        mov ecx, offset reftexData009c021c
        //0042a6d4 ba53000000
        mov edx, 053h
        //0042a6d9 e87e9e3600
        call reftexDiagnosticContext
        //0042a6de 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042a6e4 8b01
        mov eax, dword ptr [ecx]
        //0042a6e6 ff5010
        call dword ptr [eax + 010h]
        //0042a6e9 50
        push eax
        //0042a6ea 68b8e09b00
        push offset reftexData009be0b8
        //0042a6ef e8a89b3600
        call reftexDiagnosticImmediate
        //0042a6f4 83c408
        add esp, 8
        //0042a6f7 e907ffffff
        jmp reftex_42a603
    }
}
__declspec(naked) void reftexNative0042a6fc() {
    __asm {
        //0042a6fc 8b0d28a69200
        push eax
        mov eax,dword ptr [reftexShaderVariableCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042a702 83f9ff
        cmp ecx, -1
        //0042a705 740a
        je reftex_42a711
        //0042a707 baffffffff
        mov edx, 0ffffffffh
        //0042a70c e86f952200
        call reftexSetTexture
        reftex_42a711:
        //0042a711 ff352ca69200
        push eax
        mov eax,dword ptr [reftexTextureIdCell]
        mov eax, dword ptr [eax + 00h]
        xchg eax,dword ptr [esp]
        //0042a717 b91c029c00
        mov ecx, offset reftexData009c021c
        //0042a71c ba6c000000
        mov edx, 06ch
        //0042a721 e8fe392600
        call reftexUnregisterTexture
        //0042a726 8b0d7c089300
        push eax
        mov eax,dword ptr [reftexTextureCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042a72c 85c9
        test ecx, ecx
        //0042a72e 7405
        je reftex_42a735
        //0042a730 8b01
        mov eax, dword ptr [ecx]
        //0042a732 ff5004
        call dword ptr [eax + 4]
        reftex_42a735:
        //0042a735 c7057c08930000000000
        push eax
        mov eax,dword ptr [reftexTextureCell]
        mov dword ptr [eax + 00h], 0
        pop eax
        //0042a73f c70528a69200ffffffff
        push eax
        mov eax,dword ptr [reftexShaderVariableCell]
        mov dword ptr [eax + 00h], 0ffffffffh
        pop eax
        //0042a749 c3
        ret
    }
}
__declspec(naked) void reftexNative0042a74c() {
    __asm {
        //0042a74c 8b0d28a69200
        push eax
        mov eax,dword ptr [reftexShaderVariableCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042a752 83f9ff
        cmp ecx, -1
        //0042a755 740b
        je reftex_42a762
        //0042a757 8b152ca69200
        push eax
        mov eax,dword ptr [reftexTextureIdCell]
        mov edx, dword ptr [eax + 00h]
        pop eax
        //0042a75d e81e952200
        call reftexSetTexture
        reftex_42a762:
        //0042a762 c3
        ret
    }
}
__declspec(naked) void reftexNative0042a764() {
    __asm {
        //0042a764 8b1588089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        mov edx, dword ptr [eax + 08h]
        pop eax
        //0042a76a 85d2
        test edx, edx
        //0042a76c 740c
        je reftex_42a77a
        //0042a76e 8b0d8c089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        mov ecx, dword ptr [eax + 0ch]
        pop eax
        //0042a774 8b01
        mov eax, dword ptr [ecx]
        //0042a776 52
        push edx
        //0042a777 ff5024
        call dword ptr [eax + 024h]
        reftex_42a77a:
        //0042a77a c3
        ret
    }
}
__declspec(naked) void reftexNative0042a7d0() {
    __asm {
        //0042a7d0 55
        push ebp
        //0042a7d1 8bec
        mov ebp, esp
        //0042a7d3 83e4f8
        and esp, 0fffffff8h
        //0042a7d6 57
        push edi
        //0042a7d7 56
        push esi
        //0042a7d8 53
        push ebx
        //0042a7d9 83ec34
        sub esp, 034h
        //0042a7dc 8bf2
        mov esi, edx
        //0042a7de 8b0d386a9b00
        mov ecx, dword ptr [temporaryAllocator]
        //0042a7e4 8b01
        mov eax, dword ptr [ecx]
        //0042a7e6 6a0c
        push 0ch
        //0042a7e8 ff5010
        call dword ptr [eax + 010h]
        //0042a7eb 8bd8
        mov ebx, eax
        //0042a7ed 8b0d386a9b00
        mov ecx, dword ptr [temporaryAllocator]
        //0042a7f3 8b39
        mov edi, dword ptr [ecx]
        //0042a7f5 6a0c
        push 0ch
        //0042a7f7 ff5710
        call dword ptr [edi + 010h]
        //0042a7fa 8bc8
        mov ecx, eax
        //0042a7fc bf02000000
        mov edi, 2
        //0042a801 8b5508
        mov edx, dword ptr [ebp + 8]
        //0042a804 d9059c998f00
        fld dword ptr [reftexData008f999c]
        //0042a80a dd0560998f00
        fld qword ptr [reftexData008f9960]
        reftex_42a810:
        //0042a810 33c0
        xor eax, eax
        //0042a812 8904b9
        mov dword ptr [ecx + edi*4], eax
        //0042a815 8b04be
        mov eax, dword ptr [esi + edi*4]
        //0042a818 8b04b8
        mov eax, dword ptr [eax + edi*4]
        //0042a81b 8904ba
        mov dword ptr [edx + edi*4], eax
        //0042a81e 8904bb
        mov dword ptr [ebx + edi*4], eax
        //0042a821 b802000000
        mov eax, 2
        //0042a826 893424
        mov dword ptr [esp], esi
        //0042a829 8b750c
        mov esi, dword ptr [ebp + 0ch]
        reftex_42a82c:
        //0042a82c 3bf8
        cmp edi, eax
        //0042a82e 7508
        jne reftex_42a838
        //0042a830 dd0560998f00
        fld qword ptr [reftexData008f9960]
        //0042a836 eb06
        jmp reftex_42a83e
        reftex_42a838:
        //0042a838 dd0558998f00
        fld qword ptr [reftexData008f9958]
        reftex_42a83e:
        //0042a83e 8b14be
        mov edx, dword ptr [esi + edi*4]
        //0042a841 d91c82
        fstp dword ptr [edx + eax*4]
        //0042a844 48
        dec eax
        //0042a845 85c0
        test eax, eax
        //0042a847 7de3
        jge reftex_42a82c
        //0042a849 8b5508
        mov edx, dword ptr [ebp + 8]
        //0042a84c 8b3424
        mov esi, dword ptr [esp]
        //0042a84f 4f
        dec edi
        //0042a850 85ff
        test edi, edi
        //0042a852 7dbc
        jge reftex_42a810
        //0042a854 33ff
        xor edi, edi
        //0042a856 33d2
        xor edx, edx
        //0042a858 dd0580998f00
        fld qword ptr [reftexData008f9980]
        //0042a85e dd0568998f00
        fld qword ptr [reftexData008f9968]
        //0042a864 dd0570998f00
        fld qword ptr [reftexData008f9970]
        //0042a86a 897c240c
        mov dword ptr [esp + 0ch], edi
        //0042a86e 893424
        mov dword ptr [esp], esi
        //0042a871 33f6
        xor esi, esi
        //0042a873 8b7d08
        mov edi, dword ptr [ebp + 8]
        //0042a876 ddda
        fstp st(2)
        reftex_42a878:
        //0042a878 d9059c998f00
        fld dword ptr [reftexData008f999c]
        //0042a87e b801000000
        mov eax, 1
        //0042a883 894c2404
        mov dword ptr [esp + 4], ecx
        //0042a887 895c2408
        mov dword ptr [esp + 8], ebx
        //0042a88b 8b1c24
        mov ebx, dword ptr [esp]
        reftex_42a88e:
        //0042a88e 83f802
        cmp eax, 2
        //0042a891 7d1c
        jge reftex_42a8af
        //0042a893 8b3c83
        mov edi, dword ptr [ebx + eax*4]
        //0042a896 8d4f0c
        lea ecx, [edi + 0ch]
        //0042a899 8d7c8704
        lea edi, [edi + eax*4 + 4]
        //0042a89d eb02
        jmp reftex_42a8a1
        reftex_42a89f:
        //0042a89f dec1
        faddp st(1), st(0)
        reftex_42a8a1:
        //0042a8a1 d941fc
        fld dword ptr [ecx - 4]
        //0042a8a4 d9e1
        fabs
        //0042a8a6 83c1fc
        add ecx, -4
        //0042a8a9 3bcf
        cmp ecx, edi
        //0042a8ab 77f2
        ja reftex_42a89f
        //0042a8ad dec1
        faddp st(1), st(0)
        reftex_42a8af:
        //0042a8af 48
        dec eax
        //0042a8b0 85c0
        test eax, eax
        //0042a8b2 7dda
        jge reftex_42a88e
        //0042a8b4 8b4c2404
        mov ecx, dword ptr [esp + 4]
        //0042a8b8 8b5c2408
        mov ebx, dword ptr [esp + 8]
        //0042a8bc 8b7d08
        mov edi, dword ptr [ebp + 8]
        //0042a8bf d8d4
        fcom st(4)
        //0042a8c1 dfe0
        fnstsw ax
        //0042a8c3 9e
        sahf
        //0042a8c4 0f8458030000
        je reftex_42ac22
        //0042a8ca 83fa03
        cmp edx, 3
        //0042a8cd 7d06
        jge reftex_42a8d5
        //0042a8cf d8c9
        fmul st(0), st(1)
        //0042a8d1 d8f2
        fdiv st(0), st(2)
        //0042a8d3 eb08
        jmp reftex_42a8dd
        reftex_42a8d5:
        //0042a8d5 ddd8
        fstp st(0)
        //0042a8d7 dd0558998f00
        fld qword ptr [reftexData008f9958]
        reftex_42a8dd:
        //0042a8dd 33c0
        xor eax, eax
        //0042a8df 8b750c
        mov esi, dword ptr [ebp + 0ch]
        //0042a8e2 89542418
        mov dword ptr [esp + 018h], edx
        //0042a8e6 894c2404
        mov dword ptr [esp + 4], ecx
        //0042a8ea 895c2408
        mov dword ptr [esp + 8], ebx
        //0042a8ee dd5c2420
        fstp qword ptr [esp + 020h]
        //0042a8f2 ddd9
        fstp st(1)
        //0042a8f4 ddd8
        fstp st(0)
        //0042a8f6 ddd9
        fstp st(1)
        reftex_42a8f8:
        //0042a8f8 8d5001
        lea edx, [eax + 1]
        //0042a8fb 8bca
        mov ecx, edx
        //0042a8fd 83fa03
        cmp edx, 3
        //0042a900 0f8d89020000
        jge reftex_42ab8f
        //0042a906 8d1c00
        lea ebx, [eax + eax]
        //0042a909 89542410
        mov dword ptr [esp + 010h], edx
        //0042a90d 89442414
        mov dword ptr [esp + 014h], eax
        reftex_42a911:
        //0042a911 8b1424
        mov edx, dword ptr [esp]
        //0042a914 8b7c2414
        mov edi, dword ptr [esp + 014h]
        //0042a918 8b3cba
        mov edi, dword ptr [edx + edi*4]
        //0042a91b 8d1409
        lea edx, [ecx + ecx]
        //0042a91e 8b442418
        mov eax, dword ptr [esp + 018h]
        //0042a922 83f803
        cmp eax, 3
        //0042a925 d9048f
        fld dword ptr [edi + ecx*4]
        //0042a928 d9c0
        fld st(0)
        //0042a92a d9e1
        fabs
        //0042a92c dd0578998f00
        fld qword ptr [reftexData008f9978]
        //0042a932 d8c9
        fmul st(0), st(1)
        //0042a934 7c34
        jl reftex_42a96a
        //0042a936 8b4508
        mov eax, dword ptr [ebp + 8]
        //0042a939 d90458
        fld dword ptr [eax + ebx*2]
        //0042a93c d9e1
        fabs
        //0042a93e d8d9
        fcomp st(1)
        //0042a940 dfe0
        fnstsw ax
        //0042a942 9e
        sahf
        //0042a943 7625
        jbe reftex_42a96a
        //0042a945 8b4508
        mov eax, dword ptr [ebp + 8]
        //0042a948 d90450
        fld dword ptr [eax + edx*2]
        //0042a94b d9e1
        fabs
        //0042a94d d8d9
        fcomp st(1)
        //0042a94f dfe0
        fnstsw ax
        //0042a951 9e
        sahf
        //0042a952 7616
        jbe reftex_42a96a
        //0042a954 ddda
        fstp st(2)
        //0042a956 ddd8
        fstp st(0)
        //0042a958 ddd8
        fstp st(0)
        //0042a95a 33c0
        xor eax, eax
        //0042a95c 89048f
        mov dword ptr [edi + ecx*4], eax
        //0042a95f 41
        inc ecx
        //0042a960 83f903
        cmp ecx, 3
        //0042a963 7cac
        jl reftex_42a911
        //0042a965 e9af020000
        jmp reftex_42ac19
        reftex_42a96a:
        //0042a96a ddd8
        fstp st(0)
        //0042a96c dc5c2420
        fcomp qword ptr [esp + 020h]
        //0042a970 dfe0
        fnstsw ax
        //0042a972 9e
        sahf
        //0042a973 0f8602020000
        jbe reftex_42ab7b
        //0042a979 8b7d08
        mov edi, dword ptr [ebp + 8]
        //0042a97c d90457
        fld dword ptr [edi + edx*2]
        //0042a97f d8245f
        fsub dword ptr [edi + ebx*2]
        //0042a982 dc0d80998f00
        fmul qword ptr [reftexData008f9980]
        //0042a988 d8f1
        fdiv st(0), st(1)
        //0042a98a d9c0
        fld st(0)
        //0042a98c d9e1
        fabs
        //0042a98e d9c1
        fld st(1)
        //0042a990 d8c8
        fmul st(0), st(0)
        //0042a992 d8c4
        fadd st(0), st(4)
        //0042a994 d9fa
        fsqrt
        //0042a996 dec1
        faddp st(1), st(0)
        //0042a998 d8fb
        fdivr st(0), st(3)
        //0042a99a d9c9
        fxch st(1)
        //0042a99c d81d9c998f00
        fcomp dword ptr [reftexData008f999c]
        //0042a9a2 dfe0
        fnstsw ax
        //0042a9a4 9e
        sahf
        //0042a9a5 7302
        jae reftex_42a9a9
        //0042a9a7 d9e0
        fchs
        reftex_42a9a9:
        //0042a9a9 895c2428
        mov dword ptr [esp + 028h], ebx
        //0042a9ad d9c0
        fld st(0)
        //0042a9af d8c8
        fmul st(0), st(0)
        //0042a9b1 d8c3
        fadd st(0), st(3)
        //0042a9b3 d9e8
        fld1
        //0042a9b5 d9c9
        fxch st(1)
        //0042a9b7 d9fa
        fsqrt
        //0042a9b9 def9
        fdivp st(1), st(0)
        //0042a9bb d9c1
        fld st(1)
        //0042a9bd d8c9
        fmul st(0), st(1)
        //0042a9bf d9c9
        fxch st(1)
        //0042a9c1 d8c4
        fadd st(0), st(4)
        //0042a9c3 d8f9
        fdivr st(0), st(1)
        //0042a9c5 d9cb
        fxch st(3)
        //0042a9c7 deca
        fmulp st(2), st(0)
        //0042a9c9 8b442404
        mov eax, dword ptr [esp + 4]
        //0042a9cd 8b7d08
        mov edi, dword ptr [ebp + 8]
        //0042a9d0 d90458
        fld dword ptr [eax + ebx*2]
        //0042a9d3 d8e2
        fsub st(0), st(2)
        //0042a9d5 d91c58
        fstp dword ptr [eax + ebx*2]
        //0042a9d8 8b5c2414
        mov ebx, dword ptr [esp + 014h]
        //0042a9dc 85db
        test ebx, ebx
        //0042a9de d90450
        fld dword ptr [eax + edx*2]
        //0042a9e1 d8c2
        fadd st(0), st(2)
        //0042a9e3 d91c50
        fstp dword ptr [eax + edx*2]
        //0042a9e6 8b0424
        mov eax, dword ptr [esp]
        //0042a9e9 d9049f
        fld dword ptr [edi + ebx*4]
        //0042a9ec d8e2
        fsub st(0), st(2)
        //0042a9ee d91c9f
        fstp dword ptr [edi + ebx*4]
        //0042a9f1 d9048f
        fld dword ptr [edi + ecx*4]
        //0042a9f4 dec2
        faddp st(2), st(0)
        //0042a9f6 d9c9
        fxch st(1)
        //0042a9f8 d91c8f
        fstp dword ptr [edi + ecx*4]
        //0042a9fb 8b3c98
        mov edi, dword ptr [eax + ebx*4]
        //0042a9fe b800000000
        mov eax, 0
        //0042aa03 8b5c2428
        mov ebx, dword ptr [esp + 028h]
        //0042aa07 890457
        mov dword ptr [edi + edx*2], eax
        //0042aa0a 0f8efc010000
        jle reftex_42ac0c
        //0042aa10 d9c0
        fld st(0)
        //0042aa12 d9e0
        fchs
        //0042aa14 d9c2
        fld st(2)
        //0042aa16 d9e0
        fchs
        //0042aa18 8b0424
        mov eax, dword ptr [esp]
        //0042aa1b 8b7c2414
        mov edi, dword ptr [esp + 014h]
        //0042aa1f 8d3cb8
        lea edi, [eax + edi*4]
        reftex_42aa22:
        //0042aa22 8b30
        mov esi, dword ptr [eax]
        //0042aa24 d9c3
        fld st(3)
        //0042aa26 d9045e
        fld dword ptr [esi + ebx*2]
        //0042aa29 dcc9
        fmul st(1), st(0)
        //0042aa2b d90456
        fld dword ptr [esi + edx*2]
        //0042aa2e dcc2
        fadd st(2), st(0)
        //0042aa30 d9ca
        fxch st(2)
        //0042aa32 d8cc
        fmul st(0), st(4)
        //0042aa34 d8c1
        fadd st(0), st(1)
        //0042aa36 d91c5e
        fstp dword ptr [esi + ebx*2]
        //0042aa39 d9c2
        fld st(2)
        //0042aa3b d8ca
        fmul st(0), st(2)
        //0042aa3d dec1
        faddp st(1), st(0)
        //0042aa3f d8cc
        fmul st(0), st(4)
        //0042aa41 dec1
        faddp st(1), st(0)
        //0042aa43 8b30
        mov esi, dword ptr [eax]
        //0042aa45 d91c56
        fstp dword ptr [esi + edx*2]
        //0042aa48 83c004
        add eax, 4
        //0042aa4b 3bc7
        cmp eax, edi
        //0042aa4d 72d3
        jb reftex_42aa22
        //0042aa4f 8b750c
        mov esi, dword ptr [ebp + 0ch]
        reftex_42aa52:
        //0042aa52 8b7c2410
        mov edi, dword ptr [esp + 010h]
        //0042aa56 3bf9
        cmp edi, ecx
        //0042aa58 7d44
        jge reftex_42aa9e
        //0042aa5a 895c2428
        mov dword ptr [esp + 028h], ebx
        //0042aa5e 8b0424
        mov eax, dword ptr [esp]
        reftex_42aa61:
        //0042aa61 8b5c2414
        mov ebx, dword ptr [esp + 014h]
        //0042aa65 8b1c98
        mov ebx, dword ptr [eax + ebx*4]
        //0042aa68 8b34b8
        mov esi, dword ptr [eax + edi*4]
        //0042aa6b d904bb
        fld dword ptr [ebx + edi*4]
        //0042aa6e d9c4
        fld st(4)
        //0042aa70 d8c9
        fmul st(0), st(1)
        //0042aa72 d90456
        fld dword ptr [esi + edx*2]
        //0042aa75 dcc1
        fadd st(1), st(0)
        //0042aa77 d9c9
        fxch st(1)
        //0042aa79 d8cc
        fmul st(0), st(4)
        //0042aa7b d8c2
        fadd st(0), st(2)
        //0042aa7d d91cbb
        fstp dword ptr [ebx + edi*4]
        //0042aa80 d9c2
        fld st(2)
        //0042aa82 d8c9
        fmul st(0), st(1)
        //0042aa84 dec2
        faddp st(2), st(0)
        //0042aa86 d9c9
        fxch st(1)
        //0042aa88 d8cc
        fmul st(0), st(4)
        //0042aa8a dec1
        faddp st(1), st(0)
        //0042aa8c 8b1cb8
        mov ebx, dword ptr [eax + edi*4]
        //0042aa8f d91c53
        fstp dword ptr [ebx + edx*2]
        //0042aa92 47
        inc edi
        //0042aa93 3bf9
        cmp edi, ecx
        //0042aa95 7cca
        jl reftex_42aa61
        //0042aa97 8b5c2428
        mov ebx, dword ptr [esp + 028h]
        //0042aa9b 8b750c
        mov esi, dword ptr [ebp + 0ch]
        reftex_42aa9e:
        //0042aa9e 8d7901
        lea edi, [ecx + 1]
        //0042aaa1 8bc7
        mov eax, edi
        //0042aaa3 83ff03
        cmp edi, 3
        //0042aaa6 7d57
        jge reftex_42aaff
        //0042aaa8 897c242c
        mov dword ptr [esp + 02ch], edi
        //0042aaac 89542430
        mov dword ptr [esp + 030h], edx
        //0042aab0 895c2428
        mov dword ptr [esp + 028h], ebx
        //0042aab4 8b542414
        mov edx, dword ptr [esp + 014h]
        //0042aab8 8b1c24
        mov ebx, dword ptr [esp]
        reftex_42aabb:
        //0042aabb 8b3c93
        mov edi, dword ptr [ebx + edx*4]
        //0042aabe 8b348b
        mov esi, dword ptr [ebx + ecx*4]
        //0042aac1 d9c3
        fld st(3)
        //0042aac3 d90487
        fld dword ptr [edi + eax*4]
        //0042aac6 dcc9
        fmul st(1), st(0)
        //0042aac8 d90486
        fld dword ptr [esi + eax*4]
        //0042aacb dcc2
        fadd st(2), st(0)
        //0042aacd d9ca
        fxch st(2)
        //0042aacf d8cc
        fmul st(0), st(4)
        //0042aad1 d8c1
        fadd st(0), st(1)
        //0042aad3 d91c87
        fstp dword ptr [edi + eax*4]
        //0042aad6 d9c2
        fld st(2)
        //0042aad8 d8ca
        fmul st(0), st(2)
        //0042aada dec1
        faddp st(1), st(0)
        //0042aadc d8cc
        fmul st(0), st(4)
        //0042aade dec1
        faddp st(1), st(0)
        //0042aae0 8b348b
        mov esi, dword ptr [ebx + ecx*4]
        //0042aae3 d91c86
        fstp dword ptr [esi + eax*4]
        //0042aae6 40
        inc eax
        //0042aae7 83f803
        cmp eax, 3
        //0042aaea 7ccf
        jl reftex_42aabb
        //0042aaec 89542414
        mov dword ptr [esp + 014h], edx
        //0042aaf0 8b7c242c
        mov edi, dword ptr [esp + 02ch]
        //0042aaf4 8b542430
        mov edx, dword ptr [esp + 030h]
        //0042aaf8 8b5c2428
        mov ebx, dword ptr [esp + 028h]
        //0042aafc 8b750c
        mov esi, dword ptr [ebp + 0ch]
        reftex_42aaff:
        //0042aaff 8b06
        mov eax, dword ptr [esi]
        //0042ab01 d9c3
        fld st(3)
        //0042ab03 d90458
        fld dword ptr [eax + ebx*2]
        //0042ab06 dcc9
        fmul st(1), st(0)
        //0042ab08 d90450
        fld dword ptr [eax + edx*2]
        //0042ab0b dcc2
        fadd st(2), st(0)
        //0042ab0d d9ca
        fxch st(2)
        //0042ab0f d8cc
        fmul st(0), st(4)
        //0042ab11 d8c1
        fadd st(0), st(1)
        //0042ab13 d91c58
        fstp dword ptr [eax + ebx*2]
        //0042ab16 d9c2
        fld st(2)
        //0042ab18 d8ca
        fmul st(0), st(2)
        //0042ab1a dec1
        faddp st(1), st(0)
        //0042ab1c d8cc
        fmul st(0), st(4)
        //0042ab1e dec1
        faddp st(1), st(0)
        //0042ab20 8b0e
        mov ecx, dword ptr [esi]
        //0042ab22 d91c51
        fstp dword ptr [ecx + edx*2]
        //0042ab25 8b4604
        mov eax, dword ptr [esi + 4]
        //0042ab28 d9c3
        fld st(3)
        //0042ab2a d90458
        fld dword ptr [eax + ebx*2]
        //0042ab2d dcc9
        fmul st(1), st(0)
        //0042ab2f d90450
        fld dword ptr [eax + edx*2]
        //0042ab32 dcc2
        fadd st(2), st(0)
        //0042ab34 d9ca
        fxch st(2)
        //0042ab36 d8cc
        fmul st(0), st(4)
        //0042ab38 d8c1
        fadd st(0), st(1)
        //0042ab3a d91c58
        fstp dword ptr [eax + ebx*2]
        //0042ab3d d9c2
        fld st(2)
        //0042ab3f d8ca
        fmul st(0), st(2)
        //0042ab41 dec1
        faddp st(1), st(0)
        //0042ab43 d8cc
        fmul st(0), st(4)
        //0042ab45 dec1
        faddp st(1), st(0)
        //0042ab47 8b4604
        mov eax, dword ptr [esi + 4]
        //0042ab4a d91c50
        fstp dword ptr [eax + edx*2]
        //0042ab4d 8b4608
        mov eax, dword ptr [esi + 8]
        //0042ab50 d90458
        fld dword ptr [eax + ebx*2]
        //0042ab53 dccc
        fmul st(4), st(0)
        //0042ab55 d90450
        fld dword ptr [eax + edx*2]
        //0042ab58 dcc5
        fadd st(5), st(0)
        //0042ab5a d9cd
        fxch st(5)
        //0042ab5c decb
        fmulp st(3), st(0)
        //0042ab5e dcc2
        fadd st(2), st(0)
        //0042ab60 d9c9
        fxch st(1)
        //0042ab62 d8cc
        fmul st(0), st(4)
        //0042ab64 dec1
        faddp st(1), st(0)
        //0042ab66 d9c9
        fxch st(1)
        //0042ab68 d91c58
        fstp dword ptr [eax + ebx*2]
        //0042ab6b dec9
        fmulp st(1), st(0)
        //0042ab6d dec1
        faddp st(1), st(0)
        //0042ab6f 8b4608
        mov eax, dword ptr [esi + 8]
        //0042ab72 d91c50
        fstp dword ptr [eax + edx*2]
        //0042ab75 ff44240c
        inc dword ptr [esp + 0ch]
        //0042ab79 eb05
        jmp reftex_42ab80
        reftex_42ab7b:
        //0042ab7b ddd8
        fstp st(0)
        //0042ab7d 8d7901
        lea edi, [ecx + 1]
        reftex_42ab80:
        //0042ab80 8bcf
        mov ecx, edi
        //0042ab82 83ff03
        cmp edi, 3
        //0042ab85 0f8c86fdffff
        jl reftex_42a911
        //0042ab8b 8b542410
        mov edx, dword ptr [esp + 010h]
        reftex_42ab8f:
        //0042ab8f 8bc2
        mov eax, edx
        //0042ab91 83fa02
        cmp edx, 2
        //0042ab94 0f8c5efdffff
        jl reftex_42a8f8
        //0042ab9a 8b542418
        mov edx, dword ptr [esp + 018h]
        //0042ab9e 33f6
        xor esi, esi
        //0042aba0 8b4c2404
        mov ecx, dword ptr [esp + 4]
        //0042aba4 8b5c2408
        mov ebx, dword ptr [esp + 8]
        //0042aba8 8b7d08
        mov edi, dword ptr [ebp + 8]
        //0042abab b802000000
        mov eax, 2
        //0042abb0 dd0570998f00
        fld qword ptr [reftexData008f9970]
        //0042abb6 dd0568998f00
        fld qword ptr [reftexData008f9968]
        //0042abbc d9059c998f00
        fld dword ptr [reftexData008f999c]
        reftex_42abc2:
        //0042abc2 d90483
        fld dword ptr [ebx + eax*4]
        //0042abc5 d80481
        fadd dword ptr [ecx + eax*4]
        //0042abc8 d91483
        fst dword ptr [ebx + eax*4]
        //0042abcb d91c87
        fstp dword ptr [edi + eax*4]
        //0042abce 893481
        mov dword ptr [ecx + eax*4], esi
        //0042abd1 48
        dec eax
        //0042abd2 85c0
        test eax, eax
        //0042abd4 7dec
        jge reftex_42abc2
        //0042abd6 42
        inc edx
        //0042abd7 83fa32
        cmp edx, 032h
        //0042abda d9cb
        fxch st(3)
        //0042abdc d9ca
        fxch st(2)
        //0042abde d9c9
        fxch st(1)
        //0042abe0 0f8c92fcffff
        jl reftex_42a878
        //0042abe6 ddda
        fstp st(2)
        //0042abe8 ddda
        fstp st(2)
        //0042abea ddd9
        fstp st(1)
        //0042abec ddd8
        fstp st(0)
        //0042abee 8b7c240c
        mov edi, dword ptr [esp + 0ch]
        reftex_42abf2:
        //0042abf2 e835cd3700
        call reftexFreeAny
        //0042abf7 8bcb
        mov ecx, ebx
        //0042abf9 e82ecd3700
        call reftexFreeAny
        //0042abfe 8bc7
        mov eax, edi
        //0042ac00 83c434
        add esp, 034h
        //0042ac03 5b
        pop ebx
        //0042ac04 5e
        pop esi
        //0042ac05 5f
        pop edi
        //0042ac06 8be5
        mov esp, ebp
        //0042ac08 5d
        pop ebp
        //0042ac09 c20800
        ret 8
        reftex_42ac0c:
        //0042ac0c d9c0
        fld st(0)
        //0042ac0e d9e0
        fchs
        //0042ac10 d9c2
        fld st(2)
        //0042ac12 d9e0
        fchs
        //0042ac14 e939feffff
        jmp reftex_42aa52
        reftex_42ac19:
        //0042ac19 8b542410
        mov edx, dword ptr [esp + 010h]
        //0042ac1d e96dffffff
        jmp reftex_42ab8f
        reftex_42ac22:
        //0042ac22 dddb
        fstp st(3)
        //0042ac24 dddb
        fstp st(3)
        //0042ac26 ddd8
        fstp st(0)
        //0042ac28 ddd9
        fstp st(1)
        //0042ac2a ddd8
        fstp st(0)
        //0042ac2c 8b7c240c
        mov edi, dword ptr [esp + 0ch]
        //0042ac30 ebc0
        jmp reftex_42abf2
    }
}
__declspec(naked) void reftexNative0042ac34() {
    __asm {
        //0042ac34 57
        push edi
        //0042ac35 56
        push esi
        //0042ac36 55
        push ebp
        //0042ac37 53
        push ebx
        //0042ac38 81ec8c000000
        sub esp, 08ch
        //0042ac3e 8bda
        mov ebx, edx
        //0042ac40 8bb424a0000000
        mov esi, dword ptr [esp + 0a0h]
        //0042ac47 8b6904
        mov ebp, dword ptr [ecx + 4]
        //0042ac4a 83fd03
        cmp ebp, 3
        //0042ac4d 7d0f
        jge reftex_42ac5e
        //0042ac4f 33c0
        xor eax, eax
        //0042ac51 81c48c000000
        add esp, 08ch
        //0042ac57 5b
        pop ebx
        //0042ac58 5d
        pop ebp
        //0042ac59 5e
        pop esi
        //0042ac5a 5f
        pop edi
        //0042ac5b c20400
        ret 4
        reftex_42ac5e:
        //0042ac5e d905a0998f00
        fld dword ptr [reftexData008f99a0]
        //0042ac64 33c0
        xor eax, eax
        //0042ac66 8d55ff
        lea edx, [ebp - 1]
        //0042ac69 d95c2414
        fstp dword ptr [esp + 014h]
        //0042ac6d d905a0998f00
        fld dword ptr [reftexData008f99a0]
        //0042ac73 d905a0998f00
        fld dword ptr [reftexData008f99a0]
        //0042ac79 d905a0998f00
        fld dword ptr [reftexData008f99a0]
        //0042ac7f 8954241c
        mov dword ptr [esp + 01ch], edx
        //0042ac83 85d2
        test edx, edx
        //0042ac85 7c44
        jl reftex_42accb
        //0042ac87 894608
        mov dword ptr [esi + 8], eax
        //0042ac8a 8d3c12
        lea edi, [edx + edx]
        //0042ac8d 03ff
        add edi, edi
        //0042ac8f 894604
        mov dword ptr [esi + 4], eax
        //0042ac92 8906
        mov dword ptr [esi], eax
        //0042ac94 8d043f
        lea eax, [edi + edi]
        //0042ac97 03c7
        add eax, edi
        //0042ac99 eb09
        jmp reftex_42aca4
        reftex_42ac9b:
        //0042ac9b d95608
        fst dword ptr [esi + 8]
        //0042ac9e d9ca
        fxch st(2)
        //0042aca0 d9c9
        fxch st(1)
        //0042aca2 d9ca
        fxch st(2)
        reftex_42aca4:
        //0042aca4 8b7908
        mov edi, dword ptr [ecx + 8]
        //0042aca7 4a
        dec edx
        //0042aca8 d9ca
        fxch st(2)
        //0042acaa d80438
        fadd dword ptr [eax + edi]
        //0042acad d916
        fst dword ptr [esi]
        //0042acaf d9c9
        fxch st(1)
        //0042acb1 d8443804
        fadd dword ptr [eax + edi + 4]
        //0042acb5 d95604
        fst dword ptr [esi + 4]
        //0042acb8 d9ca
        fxch st(2)
        //0042acba d8443808
        fadd dword ptr [eax + edi + 8]
        //0042acbe 83c0f4
        add eax, -0ch
        //0042acc1 85d2
        test edx, edx
        //0042acc3 7dd6
        jge reftex_42ac9b
        //0042acc5 d9ca
        fxch st(2)
        //0042acc7 d9c9
        fxch st(1)
        //0042acc9 d9ca
        fxch st(2)
        reftex_42accb:
        //0042accb 892c24
        mov dword ptr [esp], ebp
        //0042acce 8b44241c
        mov eax, dword ptr [esp + 01ch]
        //0042acd2 85c0
        test eax, eax
        //0042acd4 db0424
        fild dword ptr [esp]
        //0042acd7 dcfb
        fdiv st(3), st(0)
        //0042acd9 dcfa
        fdiv st(2), st(0)
        //0042acdb d9cb
        fxch st(3)
        //0042acdd d916
        fst dword ptr [esi]
        //0042acdf d9cb
        fxch st(3)
        //0042ace1 def9
        fdivp st(1), st(0)
        //0042ace3 d9c9
        fxch st(1)
        //0042ace5 d95604
        fst dword ptr [esi + 4]
        //0042ace8 d9c9
        fxch st(1)
        //0042acea d95608
        fst dword ptr [esi + 8]
        //0042aced d905a0998f00
        fld dword ptr [reftexData008f99a0]
        //0042acf3 d905a0998f00
        fld dword ptr [reftexData008f99a0]
        //0042acf9 d905a0998f00
        fld dword ptr [reftexData008f99a0]
        //0042acff d905a0998f00
        fld dword ptr [reftexData008f99a0]
        //0042ad05 d905a0998f00
        fld dword ptr [reftexData008f99a0]
        //0042ad0b 0f8ca6010000
        jl reftex_42aeb7
        //0042ad11 8b6908
        mov ebp, dword ptr [ecx + 8]
        //0042ad14 8d0c00
        lea ecx, [eax + eax]
        //0042ad17 03c9
        add ecx, ecx
        //0042ad19 8d3409
        lea esi, [ecx + ecx]
        //0042ad1c 03f1
        add esi, ecx
        //0042ad1e 8d44350c
        lea eax, [ebp + esi + 0ch]
        //0042ad22 8b54241c
        mov edx, dword ptr [esp + 01ch]
        //0042ad26 d9cc
        fxch st(4)
        //0042ad28 d95c2418
        fstp dword ptr [esp + 018h]
        //0042ad2c d9cc
        fxch st(4)
        //0042ad2e d95c2408
        fstp dword ptr [esp + 8]
        //0042ad32 d9cc
        fxch st(4)
        //0042ad34 d95c240c
        fstp dword ptr [esp + 0ch]
        //0042ad38 d9cc
        fxch st(4)
        //0042ad3a d95c2410
        fstp dword ptr [esp + 010h]
        reftex_42ad3e:
        //0042ad3e d940f4
        fld dword ptr [eax - 0ch]
        //0042ad41 4a
        dec edx
        //0042ad42 d8642410
        fsub dword ptr [esp + 010h]
        //0042ad46 d9c0
        fld st(0)
        //0042ad48 d8c8
        fmul st(0), st(0)
        //0042ad4a d940f8
        fld dword ptr [eax - 8]
        //0042ad4d d9c9
        fxch st(1)
        //0042ad4f dec3
        faddp st(3), st(0)
        //0042ad51 d9c1
        fld st(1)
        //0042ad53 d9c9
        fxch st(1)
        //0042ad55 d864240c
        fsub dword ptr [esp + 0ch]
        //0042ad59 dcc9
        fmul st(1), st(0)
        //0042ad5b d9c9
        fxch st(1)
        //0042ad5d dec4
        faddp st(4), st(0)
        //0042ad5f d940fc
        fld dword ptr [eax - 4]
        //0042ad62 83c0f4
        add eax, -0ch
        //0042ad65 85d2
        test edx, edx
        //0042ad67 d8642408
        fsub dword ptr [esp + 8]
        //0042ad6b dcca
        fmul st(2), st(0)
        //0042ad6d d9ca
        fxch st(2)
        //0042ad6f dec5
        faddp st(5), st(0)
        //0042ad71 d9c0
        fld st(0)
        //0042ad73 d8c8
        fmul st(0), st(0)
        //0042ad75 dec6
        faddp st(6), st(0)
        //0042ad77 d8c9
        fmul st(0), st(1)
        //0042ad79 d9c9
        fxch st(1)
        //0042ad7b d8c8
        fmul st(0), st(0)
        //0042ad7d d9442418
        fld dword ptr [esp + 018h]
        //0042ad81 dec2
        faddp st(2), st(0)
        //0042ad83 d9c9
        fxch st(1)
        //0042ad85 d95c2418
        fstp dword ptr [esp + 018h]
        //0042ad89 d9442414
        fld dword ptr [esp + 014h]
        //0042ad8d dec1
        faddp st(1), st(0)
        //0042ad8f d95c2414
        fstp dword ptr [esp + 014h]
        //0042ad93 7da9
        jge reftex_42ad3e
        //0042ad95 d9442418
        fld dword ptr [esp + 018h]
        //0042ad99 d9c9
        fxch st(1)
        //0042ad9b d9ca
        fxch st(2)
        //0042ad9d d9cb
        fxch st(3)
        //0042ad9f d9cc
        fxch st(4)
        reftex_42ada1:
        //0042ada1 d9ca
        fxch st(2)
        //0042ada3 d95c2474
        fstp dword ptr [esp + 074h]
        //0042ada7 8d442474
        lea eax, [esp + 074h]
        //0042adab 8d6c2468
        lea ebp, [esp + 068h]
        //0042adaf d9ca
        fxch st(2)
        //0042adb1 d9542478
        fst dword ptr [esp + 078h]
        //0042adb5 8d74245c
        lea esi, [esp + 05ch]
        //0042adb9 8d7c2438
        lea edi, [esp + 038h]
        //0042adbd d9cb
        fxch st(3)
        //0042adbf d954247c
        fst dword ptr [esp + 07ch]
        //0042adc3 8d8c2480000000
        lea ecx, [esp + 080h]
        //0042adca d9cb
        fxch st(3)
        //0042adcc d95c2468
        fstp dword ptr [esp + 068h]
        //0042add0 d95c246c
        fstp dword ptr [esp + 06ch]
        //0042add4 d9542470
        fst dword ptr [esp + 070h]
        //0042add8 d9c9
        fxch st(1)
        //0042adda d95c245c
        fstp dword ptr [esp + 05ch]
        //0042adde d95c2460
        fstp dword ptr [esp + 060h]
        //0042ade2 d9442414
        fld dword ptr [esp + 014h]
        //0042ade6 d95c2464
        fstp dword ptr [esp + 064h]
        //0042adea 89442450
        mov dword ptr [esp + 050h], eax
        //0042adee 896c2454
        mov dword ptr [esp + 054h], ebp
        //0042adf2 8d44242c
        lea eax, [esp + 02ch]
        //0042adf6 89742458
        mov dword ptr [esp + 058h], esi
        //0042adfa 897c2444
        mov dword ptr [esp + 044h], edi
        //0042adfe 89442448
        mov dword ptr [esp + 048h], eax
        //0042ae02 8d442420
        lea eax, [esp + 020h]
        //0042ae06 8944244c
        mov dword ptr [esp + 04ch], eax
        //0042ae0a 8d442444
        lea eax, [esp + 044h]
        //0042ae0e 50
        push eax
        //0042ae0f 51
        push ecx
        //0042ae10 b903000000
        mov ecx, 3
        //0042ae15 8d542458
        lea edx, [esp + 058h]
        //0042ae19 e8b2f9ffff
        call reftexNative0042a7d0
        //0042ae1e d9842480000000
        fld dword ptr [esp + 080h]
        //0042ae25 d9842484000000
        fld dword ptr [esp + 084h]
        //0042ae2c d8d1
        fcom st(1)
        //0042ae2e dfe0
        fnstsw ax
        //0042ae30 9e
        sahf
        //0042ae31 723a
        jb reftex_42ae6d
        //0042ae33 ddd8
        fstp st(0)
        //0042ae35 d89c2488000000
        fcomp dword ptr [esp + 088h]
        //0042ae3c dfe0
        fnstsw ax
        //0042ae3e 9e
        sahf
        //0042ae3f 7716
        ja reftex_42ae57
        //0042ae41 8b442438
        mov eax, dword ptr [esp + 038h]
        //0042ae45 8b4c242c
        mov ecx, dword ptr [esp + 02ch]
        //0042ae49 8b6c2420
        mov ebp, dword ptr [esp + 020h]
        //0042ae4d 8903
        mov dword ptr [ebx], eax
        //0042ae4f 894b04
        mov dword ptr [ebx + 4], ecx
        //0042ae52 896b08
        mov dword ptr [ebx + 8], ebp
        //0042ae55 eb4e
        jmp reftex_42aea5
        reftex_42ae57:
        //0042ae57 8b442440
        mov eax, dword ptr [esp + 040h]
        //0042ae5b 8b4c2434
        mov ecx, dword ptr [esp + 034h]
        //0042ae5f 8b6c2428
        mov ebp, dword ptr [esp + 028h]
        //0042ae63 8903
        mov dword ptr [ebx], eax
        //0042ae65 894b04
        mov dword ptr [ebx + 4], ecx
        //0042ae68 896b08
        mov dword ptr [ebx + 8], ebp
        //0042ae6b eb38
        jmp reftex_42aea5
        reftex_42ae6d:
        //0042ae6d ddd9
        fstp st(1)
        //0042ae6f d89c2488000000
        fcomp dword ptr [esp + 088h]
        //0042ae76 dfe0
        fnstsw ax
        //0042ae78 9e
        sahf
        //0042ae79 7716
        ja reftex_42ae91
        //0042ae7b 8b44243c
        mov eax, dword ptr [esp + 03ch]
        //0042ae7f 8b4c2430
        mov ecx, dword ptr [esp + 030h]
        //0042ae83 8b6c2424
        mov ebp, dword ptr [esp + 024h]
        //0042ae87 8903
        mov dword ptr [ebx], eax
        //0042ae89 894b04
        mov dword ptr [ebx + 4], ecx
        //0042ae8c 896b08
        mov dword ptr [ebx + 8], ebp
        //0042ae8f eb14
        jmp reftex_42aea5
        reftex_42ae91:
        //0042ae91 8b442440
        mov eax, dword ptr [esp + 040h]
        //0042ae95 8b4c2434
        mov ecx, dword ptr [esp + 034h]
        //0042ae99 8b6c2428
        mov ebp, dword ptr [esp + 028h]
        //0042ae9d 8903
        mov dword ptr [ebx], eax
        //0042ae9f 894b04
        mov dword ptr [ebx + 4], ecx
        //0042aea2 896b08
        mov dword ptr [ebx + 8], ebp
        reftex_42aea5:
        //0042aea5 b801000000
        mov eax, 1
        //0042aeaa 81c48c000000
        add esp, 08ch
        //0042aeb0 5b
        pop ebx
        //0042aeb1 5d
        pop ebp
        //0042aeb2 5e
        pop esi
        //0042aeb3 5f
        pop edi
        //0042aeb4 c20400
        ret 4
        reftex_42aeb7:
        //0042aeb7 dddd
        fstp st(5)
        //0042aeb9 dddd
        fstp st(5)
        //0042aebb dddd
        fstp st(5)
        //0042aebd e9dffeffff
        jmp reftex_42ada1
    }
}
__declspec(naked) void reftexNative0042aec4() {
    __asm {
        //0042aec4 57
        push edi
        //0042aec5 56
        push esi
        //0042aec6 55
        push ebp
        //0042aec7 53
        push ebx
        //0042aec8 81ec90000000
        sub esp, 090h
        //0042aece 33c0
        xor eax, eax
        //0042aed0 833d8c149a0000
        push eax
        mov eax,dword ptr [reftexRenderModulesCell]
        cmp dword ptr [eax + 04h], 0
        pop eax
        //0042aed7 7e4d
        jle reftex_42af26
        //0042aed9 8be8
        mov ebp, eax
        reftex_42aedb:
        //0042aedb 8d5c2d00
        lea ebx, [ebp + ebp]
        //0042aedf 8b1590149a00
        push eax
        mov eax,dword ptr [reftexRenderModulesCell]
        mov edx, dword ptr [eax + 08h]
        pop eax
        //0042aee5 8b0caa
        mov ecx, dword ptr [edx + ebp*4]
        //0042aee8 8b31
        mov esi, dword ptr [ecx]
        //0042aeea ff5618
        call dword ptr [esi + 018h]
        //0042aeed 8bf8
        mov edi, eax
        //0042aeef be38029c00
        mov esi, offset reftexData009c0238
        reftex_42aef4:
        //0042aef4 8a17
        mov dl, byte ptr [edi]
        //0042aef6 3a16
        cmp dl, byte ptr [esi]
        //0042aef8 751a
        jne reftex_42af14
        //0042aefa 0ad2
        or dl, dl
        //0042aefc 7412
        je reftex_42af10
        //0042aefe 8a5701
        mov dl, byte ptr [edi + 1]
        //0042af01 3a5601
        cmp dl, byte ptr [esi + 1]
        //0042af04 750e
        jne reftex_42af14
        //0042af06 83c702
        add edi, 2
        //0042af09 83c602
        add esi, 2
        //0042af0c 0ad2
        or dl, dl
        //0042af0e 75e4
        jne reftex_42aef4
        reftex_42af10:
        //0042af10 33c0
        xor eax, eax
        //0042af12 eb05
        jmp reftex_42af19
        reftex_42af14:
        //0042af14 1bc0
        sbb eax, eax
        //0042af16 83c801
        or eax, 1
        reftex_42af19:
        //0042af19 85c0
        test eax, eax
        //0042af1b 7414
        je reftex_42af31
        //0042af1d 45
        inc ebp
        //0042af1e 3b2d8c149a00
        push eax
        mov eax,dword ptr [reftexRenderModulesCell]
        cmp ebp, dword ptr [eax + 04h]
        pop eax
        //0042af24 7cb5
        jl reftex_42aedb
        reftex_42af26:
        //0042af26 81c490000000
        add esp, 090h
        //0042af2c 5b
        pop ebx
        //0042af2d 5d
        pop ebp
        //0042af2e 5e
        pop esi
        //0042af2f 5f
        pop edi
        //0042af30 c3
        ret
        reftex_42af31:
        //0042af31 8bfb
        mov edi, ebx
        //0042af33 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042af39 8b01
        mov eax, dword ptr [ecx]
        //0042af3b ff90d0010000
        call dword ptr [eax + 01d0h]
        //0042af41 33c0
        xor eax, eax
        //0042af43 89442460
        mov dword ptr [esp + 060h], eax
        //0042af47 89442464
        mov dword ptr [esp + 064h], eax
        //0042af4b 89442468
        mov dword ptr [esp + 068h], eax
        //0042af4f 8944246c
        mov dword ptr [esp + 06ch], eax
        //0042af53 89442470
        mov dword ptr [esp + 070h], eax
        //0042af57 89442474
        mov dword ptr [esp + 074h], eax
        //0042af5b 89442478
        mov dword ptr [esp + 078h], eax
        //0042af5f 8944247c
        mov dword ptr [esp + 07ch], eax
        //0042af63 89842480000000
        mov dword ptr [esp + 080h], eax
        //0042af6a 89842484000000
        mov dword ptr [esp + 084h], eax
        //0042af71 89842488000000
        mov dword ptr [esp + 088h], eax
        //0042af78 8984248c000000
        mov dword ptr [esp + 08ch], eax
        //0042af7f d905a4998f00
        fld dword ptr [reftexData008f99a4]
        //0042af85 ba0000803f
        mov edx, 03f800000h
        //0042af8a 33c0
        xor eax, eax
        //0042af8c 89942480000000
        mov dword ptr [esp + 080h], edx
        //0042af93 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042af99 89542460
        mov dword ptr [esp + 060h], edx
        //0042af9d 8d1424
        lea edx, [esp]
        //0042afa0 8944246c
        mov dword ptr [esp + 06ch], eax
        //0042afa4 c7442470000080bf
        mov dword ptr [esp + 070h], 0bf800000h
        //0042afac 89442474
        mov dword ptr [esp + 074h], eax
        //0042afb0 d905cc999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 0ch]
        pop eax
        //0042afb6 d905d8999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 018h]
        pop eax
        //0042afbc d9c1
        fld st(1)
        //0042afbe d8cb
        fmul st(0), st(3)
        //0042afc0 d905e4999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 024h]
        pop eax
        //0042afc6 d9c2
        fld st(2)
        //0042afc8 d9c3
        fld st(3)
        //0042afca d9c9
        fxch st(1)
        //0042afcc d84c2464
        fmul dword ptr [esp + 064h]
        //0042afd0 dec3
        faddp st(3), st(0)
        //0042afd2 d9c1
        fld st(1)
        //0042afd4 d84c2468
        fmul dword ptr [esp + 068h]
        //0042afd8 dec3
        faddp st(3), st(0)
        //0042afda d9c3
        fld st(3)
        //0042afdc d9cb
        fxch st(3)
        //0042afde d95c2430
        fstp dword ptr [esp + 030h]
        //0042afe2 d9c4
        fld st(4)
        //0042afe4 8b442430
        mov eax, dword ptr [esp + 030h]
        //0042afe8 d905a8998f00
        fld dword ptr [reftexData008f99a8]
        //0042afee dcc9
        fmul st(1), st(0)
        //0042aff0 d9cc
        fxch st(4)
        //0042aff2 d80dac998f00
        fmul dword ptr [reftexData008f99ac]
        //0042aff8 dec1
        faddp st(1), st(0)
        //0042affa d9c2
        fld st(2)
        //0042affc d8cc
        fmul st(0), st(4)
        //0042affe dec1
        faddp st(1), st(0)
        //0042b000 d95c243c
        fstp dword ptr [esp + 03ch]
        //0042b004 d9c4
        fld st(4)
        //0042b006 d84c2478
        fmul dword ptr [esp + 078h]
        //0042b00a d944247c
        fld dword ptr [esp + 07ch]
        //0042b00e dcca
        fmul st(2), st(0)
        //0042b010 d9ca
        fxch st(2)
        //0042b012 dec1
        faddp st(1), st(0)
        //0042b014 d9c2
        fld st(2)
        //0042b016 d8cf
        fmul st(0), st(7)
        //0042b018 dec1
        faddp st(1), st(0)
        //0042b01a d95c2448
        fstp dword ptr [esp + 048h]
        //0042b01e d9cc
        fxch st(4)
        //0042b020 d88c2484000000
        fmul dword ptr [esp + 084h]
        //0042b027 d805f0999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fadd dword ptr [eax + 030h]
        pop eax
        //0042b02d d9cb
        fxch st(3)
        //0042b02f d88c2488000000
        fmul dword ptr [esp + 088h]
        //0042b036 dec3
        faddp st(3), st(0)
        //0042b038 d88c248c000000
        fmul dword ptr [esp + 08ch]
        //0042b03f dec2
        faddp st(2), st(0)
        //0042b041 d9c9
        fxch st(1)
        //0042b043 d95c2454
        fstp dword ptr [esp + 054h]
        //0042b047 d905d0999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 010h]
        pop eax
        //0042b04d d9c0
        fld st(0)
        //0042b04f decc
        fmulp st(4), st(0)
        //0042b051 d905dc999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 01ch]
        pop eax
        //0042b057 d9c0
        fld st(0)
        //0042b059 d84c2464
        fmul dword ptr [esp + 064h]
        //0042b05d dec5
        faddp st(5), st(0)
        //0042b05f d905e8999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 028h]
        pop eax
        //0042b065 d9c0
        fld st(0)
        //0042b067 d84c2468
        fmul dword ptr [esp + 068h]
        //0042b06b dec6
        faddp st(6), st(0)
        //0042b06d d9c2
        fld st(2)
        //0042b06f d9ce
        fxch st(6)
        //0042b071 d95c2434
        fstp dword ptr [esp + 034h]
        //0042b075 d9cb
        fxch st(3)
        //0042b077 dccd
        fmul st(5), st(0)
        //0042b079 d9c1
        fld st(1)
        //0042b07b d905ac998f00
        fld dword ptr [reftexData008f99ac]
        //0042b081 dcc9
        fmul st(1), st(0)
        //0042b083 d9c9
        fxch st(1)
        //0042b085 dec7
        faddp st(7), st(0)
        //0042b087 d9c4
        fld st(4)
        //0042b089 d8ca
        fmul st(0), st(2)
        //0042b08b dec7
        faddp st(7), st(0)
        //0042b08d d9ce
        fxch st(6)
        //0042b08f d95c2440
        fstp dword ptr [esp + 040h]
        //0042b093 d9c2
        fld st(2)
        //0042b095 d9c2
        fld st(2)
        //0042b097 d9c9
        fxch st(1)
        //0042b099 d84c2478
        fmul dword ptr [esp + 078h]
        //0042b09d d9ce
        fxch st(6)
        //0042b09f dec9
        fmulp st(1), st(0)
        //0042b0a1 dec5
        faddp st(5), st(0)
        //0042b0a3 d9c3
        fld st(3)
        //0042b0a5 d905a4998f00
        fld dword ptr [reftexData008f99a4]
        //0042b0ab dcc9
        fmul st(1), st(0)
        //0042b0ad d9c9
        fxch st(1)
        //0042b0af dec6
        faddp st(6), st(0)
        //0042b0b1 d9cd
        fxch st(5)
        //0042b0b3 d95c244c
        fstp dword ptr [esp + 04ch]
        //0042b0b7 d9ca
        fxch st(2)
        //0042b0b9 d88c2484000000
        fmul dword ptr [esp + 084h]
        //0042b0c0 d805f4999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fadd dword ptr [eax + 034h]
        pop eax
        //0042b0c6 d9c9
        fxch st(1)
        //0042b0c8 d88c2488000000
        fmul dword ptr [esp + 088h]
        //0042b0cf dec1
        faddp st(1), st(0)
        //0042b0d1 d9ca
        fxch st(2)
        //0042b0d3 d88c248c000000
        fmul dword ptr [esp + 08ch]
        //0042b0da dec2
        faddp st(2), st(0)
        //0042b0dc d9c9
        fxch st(1)
        //0042b0de d95c2458
        fstp dword ptr [esp + 058h]
        //0042b0e2 d905d4999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 014h]
        pop eax
        //0042b0e8 d9c0
        fld st(0)
        //0042b0ea d8cb
        fmul st(0), st(3)
        //0042b0ec d905e0999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 020h]
        pop eax
        //0042b0f2 dccd
        fmul st(5), st(0)
        //0042b0f4 d9442464
        fld dword ptr [esp + 064h]
        //0042b0f8 d8c9
        fmul st(0), st(1)
        //0042b0fa dec2
        faddp st(2), st(0)
        //0042b0fc d905ec999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 02ch]
        pop eax
        //0042b102 dccd
        fmul st(5), st(0)
        //0042b104 d9442468
        fld dword ptr [esp + 068h]
        //0042b108 d8c9
        fmul st(0), st(1)
        //0042b10a dec3
        faddp st(3), st(0)
        //0042b10c d9ca
        fxch st(2)
        //0042b10e d95c2438
        fstp dword ptr [esp + 038h]
        //0042b112 d9c2
        fld st(2)
        //0042b114 d8cc
        fmul st(0), st(4)
        //0042b116 dec6
        faddp st(6), st(0)
        //0042b118 d9c9
        fxch st(1)
        //0042b11a dccb
        fmul st(3), st(0)
        //0042b11c d9cb
        fxch st(3)
        //0042b11e dec5
        faddp st(5), st(0)
        //0042b120 d9cc
        fxch st(4)
        //0042b122 d95c2444
        fstp dword ptr [esp + 044h]
        //0042b126 d9442478
        fld dword ptr [esp + 078h]
        //0042b12a d8c9
        fmul st(0), st(1)
        //0042b12c d944247c
        fld dword ptr [esp + 07ch]
        //0042b130 d8cd
        fmul st(0), st(5)
        //0042b132 dec1
        faddp st(1), st(0)
        //0042b134 dec3
        faddp st(3), st(0)
        //0042b136 d9ca
        fxch st(2)
        //0042b138 d95c2450
        fstp dword ptr [esp + 050h]
        //0042b13c d9c9
        fxch st(1)
        //0042b13e d88c2484000000
        fmul dword ptr [esp + 084h]
        //0042b145 d805f8999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fadd dword ptr [eax + 038h]
        pop eax
        //0042b14b d9ca
        fxch st(2)
        //0042b14d d88c2488000000
        fmul dword ptr [esp + 088h]
        //0042b154 dec2
        faddp st(2), st(0)
        //0042b156 d88c248c000000
        fmul dword ptr [esp + 08ch]
        //0042b15d dec1
        faddp st(1), st(0)
        //0042b15f d95c245c
        fstp dword ptr [esp + 05ch]
        //0042b163 890424
        mov dword ptr [esp], eax
        //0042b166 8b442434
        mov eax, dword ptr [esp + 034h]
        //0042b16a 89442404
        mov dword ptr [esp + 4], eax
        //0042b16e 8b442438
        mov eax, dword ptr [esp + 038h]
        //0042b172 89442408
        mov dword ptr [esp + 8], eax
        //0042b176 8b44243c
        mov eax, dword ptr [esp + 03ch]
        //0042b17a 8944240c
        mov dword ptr [esp + 0ch], eax
        //0042b17e 8b442440
        mov eax, dword ptr [esp + 040h]
        //0042b182 89442410
        mov dword ptr [esp + 010h], eax
        //0042b186 8b442444
        mov eax, dword ptr [esp + 044h]
        //0042b18a 89442414
        mov dword ptr [esp + 014h], eax
        //0042b18e 8b442448
        mov eax, dword ptr [esp + 048h]
        //0042b192 89442418
        mov dword ptr [esp + 018h], eax
        //0042b196 8b44244c
        mov eax, dword ptr [esp + 04ch]
        //0042b19a 8944241c
        mov dword ptr [esp + 01ch], eax
        //0042b19e 8b442450
        mov eax, dword ptr [esp + 050h]
        //0042b1a2 89442420
        mov dword ptr [esp + 020h], eax
        //0042b1a6 8b442454
        mov eax, dword ptr [esp + 054h]
        //0042b1aa 89442424
        mov dword ptr [esp + 024h], eax
        //0042b1ae 8b442458
        mov eax, dword ptr [esp + 058h]
        //0042b1b2 89442428
        mov dword ptr [esp + 028h], eax
        //0042b1b6 8b44245c
        mov eax, dword ptr [esp + 05ch]
        //0042b1ba 8944242c
        mov dword ptr [esp + 02ch], eax
        //0042b1be 8b01
        mov eax, dword ptr [ecx]
        //0042b1c0 52
        push edx
        //0042b1c1 6a02
        push 2
        //0042b1c3 ff9000010000
        call dword ptr [eax + 0100h]
        //0042b1c9 e86a1f2200
        call EngineBeginRenderCall0064d138
        //0042b1ce a190149a00
        push edx
        mov edx,dword ptr [reftexRenderModulesCell]
        mov eax, dword ptr [edx + 08h]
        pop edx
        //0042b1d3 8b0c78
        mov ecx, dword ptr [eax + edi*2]
        //0042b1d6 8b11
        mov edx, dword ptr [ecx]
        //0042b1d8 ff5208
        call dword ptr [edx + 8]
        //0042b1db e80c262200
        call EngineEndRenderCall0064d7ec
        //0042b1e0 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042b1e6 8b01
        mov eax, dword ptr [ecx]
        //0042b1e8 68cc999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        lea eax,[eax+0ch]
        xchg eax,dword ptr [esp]
        //0042b1ed 6a02
        push 2
        //0042b1ef ff9000010000
        call dword ptr [eax + 0100h]
        //0042b1f5 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042b1fb 8b01
        mov eax, dword ptr [ecx]
        //0042b1fd ff90d0010000
        call dword ptr [eax + 01d0h]
        //0042b203 81c490000000
        add esp, 090h
        //0042b209 5b
        pop ebx
        //0042b20a 5d
        pop ebp
        //0042b20b 5e
        pop esi
        //0042b20c 5f
        pop edi
        //0042b20d c3
        ret
    }
}
__declspec(naked) void reftexNative0042b210() {
    __asm {
        //0042b210 55
        push ebp
        //0042b211 8bec
        mov ebp, esp
        //0042b213 6aff
        push -1
        //0042b215 68e2618a00
        push offset lrcRefTexHandler0042b210
        //0042b21a 64a100000000
        mov eax, dword ptr fs:[0]
        //0042b220 50
        push eax
        //0042b221 64892500000000
        mov dword ptr fs:[0], esp
        //0042b228 81ec7c010000
        sub esp, 017ch
        //0042b22e 8965f0
        mov dword ptr [ebp - 010h], esp
        //0042b231 897dac
        mov dword ptr [ebp - 054h], edi
        //0042b234 8975b0
        mov dword ptr [ebp - 050h], esi
        //0042b237 895db4
        mov dword ptr [ebp - 04ch], ebx
        //0042b23a 8955b8
        mov dword ptr [ebp - 048h], edx
        //0042b23d 894dbc
        mov dword ptr [ebp - 044h], ecx
        //0042b240 33c0
        xor eax, eax
        //0042b242 8b15286a9b00
        mov edx, dword ptr [defaultAllocator]
        //0042b248 894584
        mov dword ptr [ebp - 07ch], eax
        //0042b24b c74588000080bf
        mov dword ptr [ebp - 078h], 0bf800000h
        //0042b252 89458c
        mov dword ptr [ebp - 074h], eax
        //0042b255 8945a4
        mov dword ptr [ebp - 05ch], eax
        //0042b258 894598
        mov dword ptr [ebp - 068h], eax
        //0042b25b 894594
        mov dword ptr [ebp - 06ch], eax
        //0042b25e 894590
        mov dword ptr [ebp - 070h], eax
        //0042b261 89559c
        mov dword ptr [ebp - 064h], edx
        //0042b264 c745a801000000
        mov dword ptr [ebp - 058h], 1
        //0042b26b c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0042b272 8bc1
        mov eax, ecx
        //0042b274 85c0
        test eax, eax
        //0042b276 0f840f070000
        je reftex_42b98b
        //0042b27c 8b11
        mov edx, dword ptr [ecx]
        //0042b27e 8d856cffffff
        lea eax, [ebp - 094h]
        //0042b284 50
        push eax
        //0042b285 ff5234
        call dword ptr [edx + 034h]
        //0042b288 8b856cffffff
        mov eax, dword ptr [ebp - 094h]
        //0042b28e 8b9d70ffffff
        mov ebx, dword ptr [ebp - 090h]
        //0042b294 8bb574ffffff
        mov esi, dword ptr [ebp - 08ch]
        //0042b29a 898578ffffff
        mov dword ptr [ebp - 088h], eax
        //0042b2a0 8d55a0
        lea edx, [ebp - 060h]
        //0042b2a3 8d8d60ffffff
        lea ecx, [ebp - 0a0h]
        //0042b2a9 899d7cffffff
        mov dword ptr [ebp - 084h], ebx
        //0042b2af 8d7da4
        lea edi, [ebp - 05ch]
        //0042b2b2 897580
        mov dword ptr [ebp - 080h], esi
        //0042b2b5 c745a00000c842
        mov dword ptr [ebp - 060h], 042c80000h
        //0042b2bc 57
        push edi
        //0042b2bd 51
        push ecx
        //0042b2be 52
        push edx
        //0042b2bf 8d8d78ffffff
        lea ecx, [ebp - 088h]
        //0042b2c5 8d5584
        lea edx, [ebp - 07ch]
        //0042b2c8 e85fc90300
        call TracePhysicalGroundNormal
        //0042b2cd 0fb6c0
        movzx eax, al
        //0042b2d0 85c0
        test eax, eax
        //0042b2d2 752e
        jne reftex_42b302
        //0042b2d4 c745a800000000
        mov dword ptr [ebp - 058h], 0
        //0042b2db 8b4598
        mov eax, dword ptr [ebp - 068h]
        //0042b2de 85c0
        test eax, eax
        //0042b2e0 7409
        je reftex_42b2eb
        //0042b2e2 8b4d9c
        mov ecx, dword ptr [ebp - 064h]
        //0042b2e5 8b11
        mov edx, dword ptr [ecx]
        //0042b2e7 50
        push eax
        //0042b2e8 ff5224
        call dword ptr [edx + 024h]
        reftex_42b2eb:
        //0042b2eb 8b7dac
        mov edi, dword ptr [ebp - 054h]
        //0042b2ee 8b75b0
        mov esi, dword ptr [ebp - 050h]
        //0042b2f1 8b5db4
        mov ebx, dword ptr [ebp - 04ch]
        //0042b2f4 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0042b2f7 64890d00000000
        mov dword ptr fs:[0], ecx
        //0042b2fe 8be5
        mov esp, ebp
        //0042b300 5d
        pop ebp
        //0042b301 c3
        ret
        reftex_42b302:
        //0042b302 c7855cffffff0000c842
        mov dword ptr [ebp - 0a4h], 042c80000h
        //0042b30c 8d9d5cffffff
        lea ebx, [ebp - 0a4h]
        //0042b312 8d45a4
        lea eax, [ebp - 05ch]
        //0042b315 50
        push eax
        //0042b316 8d8d78ffffff
        lea ecx, [ebp - 088h]
        //0042b31c 8d9560ffffff
        lea edx, [ebp - 0a0h]
        //0042b322 53
        push ebx
        //0042b323 e820c90300
        call reftexTraceGround
        //0042b328 0fb6c0
        movzx eax, al
        //0042b32b 85c0
        test eax, eax
        //0042b32d 752e
        jne reftex_42b35d
        //0042b32f c745a800000000
        mov dword ptr [ebp - 058h], 0
        //0042b336 8b4598
        mov eax, dword ptr [ebp - 068h]
        //0042b339 85c0
        test eax, eax
        //0042b33b 7409
        je reftex_42b346
        //0042b33d 8b4d9c
        mov ecx, dword ptr [ebp - 064h]
        //0042b340 8b11
        mov edx, dword ptr [ecx]
        //0042b342 50
        push eax
        //0042b343 ff5224
        call dword ptr [edx + 024h]
        reftex_42b346:
        //0042b346 8b7dac
        mov edi, dword ptr [ebp - 054h]
        //0042b349 8b75b0
        mov esi, dword ptr [ebp - 050h]
        //0042b34c 8b5db4
        mov ebx, dword ptr [ebp - 04ch]
        //0042b34f 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0042b352 64890d00000000
        mov dword ptr fs:[0], ecx
        //0042b359 8be5
        mov esp, ebp
        //0042b35b 5d
        pop ebp
        //0042b35c c3
        ret
        reftex_42b35d:
        //0042b35d d9855cffffff
        fld dword ptr [ebp - 0a4h]
        //0042b363 d98560ffffff
        fld dword ptr [ebp - 0a0h]
        //0042b369 d9c0
        fld st(0)
        //0042b36b d8ca
        fmul st(0), st(2)
        //0042b36d d9c1
        fld st(1)
        //0042b36f d98564ffffff
        fld dword ptr [ebp - 09ch]
        //0042b375 d9c0
        fld st(0)
        //0042b377 d8cd
        fmul st(0), st(5)
        //0042b379 d98568ffffff
        fld dword ptr [ebp - 098h]
        //0042b37f dcce
        fmul st(6), st(0)
        //0042b381 d9cb
        fxch st(3)
        //0042b383 d8c8
        fmul st(0), st(0)
        //0042b385 d9cc
        fxch st(4)
        //0042b387 d88578ffffff
        fadd dword ptr [ebp - 088h]
        //0042b38d d9c2
        fld st(2)
        //0042b38f d8c8
        fmul st(0), st(0)
        //0042b391 d9ca
        fxch st(2)
        //0042b393 d8857cffffff
        fadd dword ptr [ebp - 084h]
        //0042b399 d9ca
        fxch st(2)
        //0042b39b dec5
        faddp st(5), st(0)
        //0042b39d d9c3
        fld st(3)
        //0042b39f d9cf
        fxch st(7)
        //0042b3a1 d84580
        fadd dword ptr [ebp - 080h]
        //0042b3a4 d9cf
        fxch st(7)
        //0042b3a6 d8c8
        fmul st(0), st(0)
        //0042b3a8 dec5
        faddp st(5), st(0)
        //0042b3aa d9cc
        fxch st(4)
        //0042b3ac d9fa
        fsqrt
        //0042b3ae d905b0998f00
        fld dword ptr [reftexData008f99b0]
        //0042b3b4 d8d1
        fcom st(1)
        //0042b3b6 dfe0
        fnstsw ax
        //0042b3b8 9e
        sahf
        //0042b3b9 0f84ad050000
        je reftex_42b96c
        //0042b3bf ddd8
        fstp st(0)
        //0042b3c1 dcfd
        fdiv st(5), st(0)
        //0042b3c3 dcfa
        fdiv st(2), st(0)
        //0042b3c5 defb
        fdivp st(3), st(0)
        reftex_42b3c7:
        //0042b3c7 33c0
        xor eax, eax
        //0042b3c9 8985d8feffff
        mov dword ptr [ebp - 0128h], eax
        //0042b3cf 8985dcfeffff
        mov dword ptr [ebp - 0124h], eax
        //0042b3d5 8985e0feffff
        mov dword ptr [ebp - 0120h], eax
        //0042b3db 8985e4feffff
        mov dword ptr [ebp - 011ch], eax
        //0042b3e1 8985e8feffff
        mov dword ptr [ebp - 0118h], eax
        //0042b3e7 8985ecfeffff
        mov dword ptr [ebp - 0114h], eax
        //0042b3ed 8985f0feffff
        mov dword ptr [ebp - 0110h], eax
        //0042b3f3 8985f4feffff
        mov dword ptr [ebp - 010ch], eax
        //0042b3f9 8985f8feffff
        mov dword ptr [ebp - 0108h], eax
        //0042b3ff 8985fcfeffff
        mov dword ptr [ebp - 0104h], eax
        //0042b405 898500ffffff
        mov dword ptr [ebp - 0100h], eax
        //0042b40b 898504ffffff
        mov dword ptr [ebp - 0fch], eax
        //0042b411 b80000803f
        mov eax, 03f800000h
        //0042b416 d9cb
        fxch st(3)
        //0042b418 d8cc
        fmul st(0), st(4)
        //0042b41a d9c9
        fxch st(1)
        //0042b41c dccb
        fmul st(3), st(0)
        //0042b41e 8985f8feffff
        mov dword ptr [ebp - 0108h], eax
        //0042b424 d9cb
        fxch st(3)
        //0042b426 dec1
        faddp st(1), st(0)
        //0042b428 d9c9
        fxch st(1)
        //0042b42a dccc
        fmul st(4), st(0)
        //0042b42c 8985e8feffff
        mov dword ptr [ebp - 0118h], eax
        //0042b432 d9cc
        fxch st(4)
        //0042b434 dec1
        faddp st(1), st(0)
        //0042b436 d9c2
        fld st(2)
        //0042b438 8985d8feffff
        mov dword ptr [ebp - 0128h], eax
        //0042b43e d8c9
        fmul st(0), st(1)
        //0042b440 d9c2
        fld st(2)
        //0042b442 d8ca
        fmul st(0), st(2)
        //0042b444 d9ca
        fxch st(2)
        //0042b446 d8cd
        fmul st(0), st(5)
        //0042b448 33d2
        xor edx, edx
        //0042b44a 89952cffffff
        mov dword ptr [ebp - 0d4h], edx
        //0042b450 899530ffffff
        mov dword ptr [ebp - 0d0h], edx
        //0042b456 899534ffffff
        mov dword ptr [ebp - 0cch], edx
        //0042b45c 899538ffffff
        mov dword ptr [ebp - 0c8h], edx
        //0042b462 89953cffffff
        mov dword ptr [ebp - 0c4h], edx
        //0042b468 899540ffffff
        mov dword ptr [ebp - 0c0h], edx
        //0042b46e 899544ffffff
        mov dword ptr [ebp - 0bch], edx
        //0042b474 899548ffffff
        mov dword ptr [ebp - 0b8h], edx
        //0042b47a 89954cffffff
        mov dword ptr [ebp - 0b4h], edx
        //0042b480 899550ffffff
        mov dword ptr [ebp - 0b0h], edx
        //0042b486 899554ffffff
        mov dword ptr [ebp - 0ach], edx
        //0042b48c 899558ffffff
        mov dword ptr [ebp - 0a8h], edx
        //0042b492 d95dc0
        fstp dword ptr [ebp - 040h]
        //0042b495 d9c3
        fld st(3)
        //0042b497 d8c8
        fmul st(0), st(0)
        //0042b499 c7852cffffff0000803f
        mov dword ptr [ebp - 0d4h], 03f800000h
        //0042b4a3 d9c3
        fld st(3)
        //0042b4a5 d8cd
        fmul st(0), st(5)
        //0042b4a7 d9c9
        fxch st(1)
        //0042b4a9 d955c4
        fst dword ptr [ebp - 03ch]
        //0042b4ac d9c6
        fld st(6)
        //0042b4ae d8ce
        fmul st(0), st(6)
        //0042b4b0 d9ca
        fxch st(2)
        //0042b4b2 d955c8
        fst dword ptr [ebp - 038h]
        //0042b4b5 d9cb
        fxch st(3)
        //0042b4b7 d9e0
        fchs
        //0042b4b9 d9cc
        fxch st(4)
        //0042b4bb d9e0
        fchs
        //0042b4bd d9ca
        fxch st(2)
        //0042b4bf d955cc
        fst dword ptr [ebp - 034h]
        //0042b4c2 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042b4c8 d9c9
        fxch st(1)
        //0042b4ca d99d20ffffff
        fstp dword ptr [ebp - 0e0h]
        //0042b4d0 d9c6
        fld st(6)
        //0042b4d2 d8cd
        fmul st(0), st(5)
        //0042b4d4 d9cb
        fxch st(3)
        //0042b4d6 d99d24ffffff
        fstp dword ptr [ebp - 0dch]
        //0042b4dc d9c4
        fld st(4)
        //0042b4de d8c8
        fmul st(0), st(0)
        //0042b4e0 d9c9
        fxch st(1)
        //0042b4e2 d99d28ffffff
        fstp dword ptr [ebp - 0d8h]
        //0042b4e8 8b8520ffffff
        mov eax, dword ptr [ebp - 0e0h]
        //0042b4ee d9c5
        fld st(5)
        //0042b4f0 89852cffffff
        mov dword ptr [ebp - 0d4h], eax
        //0042b4f6 8b9524ffffff
        mov edx, dword ptr [ebp - 0dch]
        //0042b4fc 8b9d28ffffff
        mov ebx, dword ptr [ebp - 0d8h]
        //0042b502 899530ffffff
        mov dword ptr [ebp - 0d0h], edx
        //0042b508 d8cd
        fmul st(0), st(5)
        //0042b50a d9ce
        fxch st(6)
        //0042b50c d8cf
        fmul st(0), st(7)
        //0042b50e 899d34ffffff
        mov dword ptr [ebp - 0cch], ebx
        //0042b514 d9cd
        fxch st(5)
        //0042b516 d8cf
        fmul st(0), st(7)
        //0042b518 d9cf
        fxch st(7)
        //0042b51a d8c8
        fmul st(0), st(0)
        //0042b51c d9ce
        fxch st(6)
        //0042b51e d99514ffffff
        fst dword ptr [ebp - 0ech]
        //0042b524 d9c9
        fxch st(1)
        //0042b526 d99518ffffff
        fst dword ptr [ebp - 0e8h]
        //0042b52c d9cb
        fxch st(3)
        //0042b52e d9951cffffff
        fst dword ptr [ebp - 0e4h]
        //0042b534 8bb514ffffff
        mov esi, dword ptr [ebp - 0ech]
        //0042b53a 8bbd18ffffff
        mov edi, dword ptr [ebp - 0e8h]
        //0042b540 89b538ffffff
        mov dword ptr [ebp - 0c8h], esi
        //0042b546 8b851cffffff
        mov eax, dword ptr [ebp - 0e4h]
        //0042b54c 89bd3cffffff
        mov dword ptr [ebp - 0c4h], edi
        //0042b552 898540ffffff
        mov dword ptr [ebp - 0c0h], eax
        //0042b558 d9cd
        fxch st(5)
        //0042b55a d99508ffffff
        fst dword ptr [ebp - 0f8h]
        //0042b560 d9cf
        fxch st(7)
        //0042b562 d9950cffffff
        fst dword ptr [ebp - 0f4h]
        //0042b568 d9ce
        fxch st(6)
        //0042b56a d99510ffffff
        fst dword ptr [ebp - 0f0h]
        //0042b570 8b8508ffffff
        mov eax, dword ptr [ebp - 0f8h]
        //0042b576 898544ffffff
        mov dword ptr [ebp - 0bch], eax
        //0042b57c d9cc
        fxch st(4)
        //0042b57e d955d0
        fst dword ptr [ebp - 030h]
        //0042b581 d99d50ffffff
        fstp dword ptr [ebp - 0b0h]
        //0042b587 d9c9
        fxch st(1)
        //0042b589 d955d4
        fst dword ptr [ebp - 02ch]
        //0042b58c d99d54ffffff
        fstp dword ptr [ebp - 0ach]
        //0042b592 d945c0
        fld dword ptr [ebp - 040h]
        //0042b595 d9e0
        fchs
        //0042b597 d955c0
        fst dword ptr [ebp - 040h]
        //0042b59a d99d58ffffff
        fstp dword ptr [ebp - 0a8h]
        //0042b5a0 d905c0998f00
        fld dword ptr [reftexData008f99c0]
        //0042b5a6 d945c4
        fld dword ptr [ebp - 03ch]
        //0042b5a9 d8c9
        fmul st(0), st(1)
        //0042b5ab d9c9
        fxch st(1)
        //0042b5ad dcca
        fmul st(2), st(0)
        //0042b5af d9c9
        fxch st(1)
        //0042b5b1 d95dc4
        fstp dword ptr [ebp - 03ch]
        //0042b5b4 dcca
        fmul st(2), st(0)
        //0042b5b6 dccc
        fmul st(4), st(0)
        //0042b5b8 d945c8
        fld dword ptr [ebp - 038h]
        //0042b5bb d8c9
        fmul st(0), st(1)
        //0042b5bd d9c9
        fxch st(1)
        //0042b5bf dccf
        fmul st(7), st(0)
        //0042b5c1 d9c9
        fxch st(1)
        //0042b5c3 d95dc8
        fstp dword ptr [ebp - 038h]
        //0042b5c6 dccd
        fmul st(5), st(0)
        //0042b5c8 dccb
        fmul st(3), st(0)
        //0042b5ca d945cc
        fld dword ptr [ebp - 034h]
        //0042b5cd d8c9
        fmul st(0), st(1)
        //0042b5cf d9cc
        fxch st(4)
        //0042b5d1 d95dd8
        fstp dword ptr [ebp - 028h]
        //0042b5d4 d945d0
        fld dword ptr [ebp - 030h]
        //0042b5d7 d8c9
        fmul st(0), st(1)
        //0042b5d9 d95dd0
        fstp dword ptr [ebp - 030h]
        //0042b5dc d945d4
        fld dword ptr [ebp - 02ch]
        //0042b5df d8c9
        fmul st(0), st(1)
        //0042b5e1 d95dd4
        fstp dword ptr [ebp - 02ch]
        //0042b5e4 d945c0
        fld dword ptr [ebp - 040h]
        //0042b5e7 dec9
        fmulp st(1), st(0)
        //0042b5e9 d945c4
        fld dword ptr [ebp - 03ch]
        //0042b5ec d8add8feffff
        fsubr dword ptr [ebp - 0128h]
        //0042b5f2 d955c4
        fst dword ptr [ebp - 03ch]
        //0042b5f5 d99da8feffff
        fstp dword ptr [ebp - 0158h]
        //0042b5fb d945c8
        fld dword ptr [ebp - 038h]
        //0042b5fe d8addcfeffff
        fsubr dword ptr [ebp - 0124h]
        //0042b604 d955c8
        fst dword ptr [ebp - 038h]
        //0042b607 d995acfeffff
        fst dword ptr [ebp - 0154h]
        //0042b60d d9cc
        fxch st(4)
        //0042b60f d8ade0feffff
        fsubr dword ptr [ebp - 0120h]
        //0042b615 d995b0feffff
        fst dword ptr [ebp - 0150h]
        //0042b61b d9ca
        fxch st(2)
        //0042b61d d8ade4feffff
        fsubr dword ptr [ebp - 011ch]
        //0042b623 d955dc
        fst dword ptr [ebp - 024h]
        //0042b626 d995b4feffff
        fst dword ptr [ebp - 014ch]
        //0042b62c d9cb
        fxch st(3)
        //0042b62e d8ade8feffff
        fsubr dword ptr [ebp - 0118h]
        //0042b634 d955e0
        fst dword ptr [ebp - 020h]
        //0042b637 d995b8feffff
        fst dword ptr [ebp - 0148h]
        //0042b63d d9cd
        fxch st(5)
        //0042b63f d8adecfeffff
        fsubr dword ptr [ebp - 0114h]
        //0042b645 d955e4
        fst dword ptr [ebp - 01ch]
        //0042b648 d99dbcfeffff
        fstp dword ptr [ebp - 0144h]
        //0042b64e d9ce
        fxch st(6)
        //0042b650 d8adf0feffff
        fsubr dword ptr [ebp - 0110h]
        //0042b656 d955e8
        fst dword ptr [ebp - 018h]
        //0042b659 d99dc0feffff
        fstp dword ptr [ebp - 0140h]
        //0042b65f d9cc
        fxch st(4)
        //0042b661 d8adf4feffff
        fsubr dword ptr [ebp - 010ch]
        //0042b667 d955ec
        fst dword ptr [ebp - 014h]
        //0042b66a d99dc4feffff
        fstp dword ptr [ebp - 013ch]
        //0042b670 d945d8
        fld dword ptr [ebp - 028h]
        //0042b673 d8adf8feffff
        fsubr dword ptr [ebp - 0108h]
        //0042b679 d955d8
        fst dword ptr [ebp - 028h]
        //0042b67c d99dc8feffff
        fstp dword ptr [ebp - 0138h]
        //0042b682 d945d0
        fld dword ptr [ebp - 030h]
        //0042b685 d8adfcfeffff
        fsubr dword ptr [ebp - 0104h]
        //0042b68b d955d0
        fst dword ptr [ebp - 030h]
        //0042b68e d99dccfeffff
        fstp dword ptr [ebp - 0134h]
        //0042b694 d945d4
        fld dword ptr [ebp - 02ch]
        //0042b697 d8ad00ffffff
        fsubr dword ptr [ebp - 0100h]
        //0042b69d d955d4
        fst dword ptr [ebp - 02ch]
        //0042b6a0 d99dd0feffff
        fstp dword ptr [ebp - 0130h]
        //0042b6a6 d9cc
        fxch st(4)
        //0042b6a8 d8ad04ffffff
        fsubr dword ptr [ebp - 0fch]
        //0042b6ae d955c0
        fst dword ptr [ebp - 040h]
        //0042b6b1 d99dd4feffff
        fstp dword ptr [ebp - 012ch]
        //0042b6b7 d905cc999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 0ch]
        pop eax
        //0042b6bd d9c0
        fld st(0)
        //0042b6bf d84dc4
        fmul dword ptr [ebp - 03ch]
        //0042b6c2 d905d8999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 018h]
        pop eax
        //0042b6c8 d9c0
        fld st(0)
        //0042b6ca decc
        fmulp st(4), st(0)
        //0042b6cc d9cb
        fxch st(3)
        //0042b6ce dec1
        faddp st(1), st(0)
        //0042b6d0 d905e4999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 024h]
        pop eax
        //0042b6d6 d9c0
        fld st(0)
        //0042b6d8 d8ce
        fmul st(0), st(6)
        //0042b6da dec2
        faddp st(2), st(0)
        //0042b6dc d9c9
        fxch st(1)
        //0042b6de d99d78feffff
        fstp dword ptr [ebp - 0188h]
        //0042b6e4 d9c1
        fld st(1)
        //0042b6e6 d8ce
        fmul st(0), st(6)
        //0042b6e8 d9c3
        fld st(3)
        //0042b6ea decd
        fmulp st(5), st(0)
        //0042b6ec dec4
        faddp st(4), st(0)
        //0042b6ee d9c0
        fld st(0)
        //0042b6f0 d9c1
        fld st(1)
        //0042b6f2 8b8578feffff
        mov eax, dword ptr [ebp - 0188h]
        //0042b6f8 d9c9
        fxch st(1)
        //0042b6fa d84de4
        fmul dword ptr [ebp - 01ch]
        //0042b6fd dec5
        faddp st(5), st(0)
        //0042b6ff d9c2
        fld st(2)
        //0042b701 d9cd
        fxch st(5)
        //0042b703 d99d84feffff
        fstp dword ptr [ebp - 017ch]
        //0042b709 d9c3
        fld st(3)
        //0042b70b d9cd
        fxch st(5)
        //0042b70d d84de8
        fmul dword ptr [ebp - 018h]
        //0042b710 d9cd
        fxch st(5)
        //0042b712 d84dec
        fmul dword ptr [ebp - 014h]
        //0042b715 dec5
        faddp st(5), st(0)
        //0042b717 d945d8
        fld dword ptr [ebp - 028h]
        //0042b71a dcc9
        fmul st(1), st(0)
        //0042b71c d9c9
        fxch st(1)
        //0042b71e dec5
        faddp st(5), st(0)
        //0042b720 d9cc
        fxch st(4)
        //0042b722 d99d90feffff
        fstp dword ptr [ebp - 0170h]
        //0042b728 d9c9
        fxch st(1)
        //0042b72a d84dd0
        fmul dword ptr [ebp - 030h]
        //0042b72d d805f0999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fadd dword ptr [eax + 030h]
        pop eax
        //0042b733 d9ca
        fxch st(2)
        //0042b735 d84dd4
        fmul dword ptr [ebp - 02ch]
        //0042b738 dec2
        faddp st(2), st(0)
        //0042b73a d84dc0
        fmul dword ptr [ebp - 040h]
        //0042b73d dec1
        faddp st(1), st(0)
        //0042b73f d99d9cfeffff
        fstp dword ptr [ebp - 0164h]
        //0042b745 d905d0999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 010h]
        pop eax
        //0042b74b d9c0
        fld st(0)
        //0042b74d d84dc4
        fmul dword ptr [ebp - 03ch]
        //0042b750 d905dc999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 01ch]
        pop eax
        //0042b756 d9c0
        fld st(0)
        //0042b758 d84dc8
        fmul dword ptr [ebp - 038h]
        //0042b75b dec2
        faddp st(2), st(0)
        //0042b75d d905e8999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 028h]
        pop eax
        //0042b763 d9c0
        fld st(0)
        //0042b765 d8ce
        fmul st(0), st(6)
        //0042b767 dec3
        faddp st(3), st(0)
        //0042b769 d9ca
        fxch st(2)
        //0042b76b d99d7cfeffff
        fstp dword ptr [ebp - 0184h]
        //0042b771 d9c2
        fld st(2)
        //0042b773 dece
        fmulp st(6), st(0)
        //0042b775 d9c0
        fld st(0)
        //0042b777 d9c1
        fld st(1)
        //0042b779 d9c9
        fxch st(1)
        //0042b77b d84de0
        fmul dword ptr [ebp - 020h]
        //0042b77e dec7
        faddp st(7), st(0)
        //0042b780 d9c2
        fld st(2)
        //0042b782 d84de4
        fmul dword ptr [ebp - 01ch]
        //0042b785 dec7
        faddp st(7), st(0)
        //0042b787 d9ce
        fxch st(6)
        //0042b789 d99d88feffff
        fstp dword ptr [ebp - 0178h]
        //0042b78f d9c2
        fld st(2)
        //0042b791 d84de8
        fmul dword ptr [ebp - 018h]
        //0042b794 d945ec
        fld dword ptr [ebp - 014h]
        //0042b797 dccf
        fmul st(7), st(0)
        //0042b799 d9cf
        fxch st(7)
        //0042b79b dec1
        faddp st(1), st(0)
        //0042b79d d9c2
        fld st(2)
        //0042b79f d8cd
        fmul st(0), st(5)
        //0042b7a1 dec1
        faddp st(1), st(0)
        //0042b7a3 d99d94feffff
        fstp dword ptr [ebp - 016ch]
        //0042b7a9 d945d0
        fld dword ptr [ebp - 030h]
        //0042b7ac dccb
        fmul st(3), st(0)
        //0042b7ae d9cb
        fxch st(3)
        //0042b7b0 d805f4999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fadd dword ptr [eax + 034h]
        pop eax
        //0042b7b6 d9c9
        fxch st(1)
        //0042b7b8 d84dd4
        fmul dword ptr [ebp - 02ch]
        //0042b7bb dec1
        faddp st(1), st(0)
        //0042b7bd d9c9
        fxch st(1)
        //0042b7bf d84dc0
        fmul dword ptr [ebp - 040h]
        //0042b7c2 dec1
        faddp st(1), st(0)
        //0042b7c4 d99da0feffff
        fstp dword ptr [ebp - 0160h]
        //0042b7ca d905d4999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 014h]
        pop eax
        //0042b7d0 d945c4
        fld dword ptr [ebp - 03ch]
        //0042b7d3 d8c9
        fmul st(0), st(1)
        //0042b7d5 d905e0999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 020h]
        pop eax
        //0042b7db dcce
        fmul st(6), st(0)
        //0042b7dd d945c8
        fld dword ptr [ebp - 038h]
        //0042b7e0 d8c9
        fmul st(0), st(1)
        //0042b7e2 dec2
        faddp st(2), st(0)
        //0042b7e4 d905ec999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 02ch]
        pop eax
        //0042b7ea dcce
        fmul st(6), st(0)
        //0042b7ec d9ce
        fxch st(6)
        //0042b7ee dec2
        faddp st(2), st(0)
        //0042b7f0 d9c9
        fxch st(1)
        //0042b7f2 d99d80feffff
        fstp dword ptr [ebp - 0180h]
        //0042b7f8 d9cb
        fxch st(3)
        //0042b7fa d8cc
        fmul st(0), st(4)
        //0042b7fc d945dc
        fld dword ptr [ebp - 024h]
        //0042b7ff d8ca
        fmul st(0), st(2)
        //0042b801 d945e0
        fld dword ptr [ebp - 020h]
        //0042b804 d8cd
        fmul st(0), st(5)
        //0042b806 dec1
        faddp st(1), st(0)
        //0042b808 d945e4
        fld dword ptr [ebp - 01ch]
        //0042b80b d8ce
        fmul st(0), st(6)
        //0042b80d dec1
        faddp st(1), st(0)
        //0042b80f d99d8cfeffff
        fstp dword ptr [ebp - 0174h]
        //0042b815 d945e8
        fld dword ptr [ebp - 018h]
        //0042b818 d8ca
        fmul st(0), st(2)
        //0042b81a dec6
        faddp st(6), st(0)
        //0042b81c dec5
        faddp st(5), st(0)
        //0042b81e d9cc
        fxch st(4)
        //0042b820 d99d98feffff
        fstp dword ptr [ebp - 0168h]
        //0042b826 decb
        fmulp st(3), st(0)
        //0042b828 d9ca
        fxch st(2)
        //0042b82a d805f8999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fadd dword ptr [eax + 038h]
        pop eax
        //0042b830 d9ca
        fxch st(2)
        //0042b832 d84dd4
        fmul dword ptr [ebp - 02ch]
        //0042b835 dec2
        faddp st(2), st(0)
        //0042b837 d84dc0
        fmul dword ptr [ebp - 040h]
        //0042b83a dec1
        faddp st(1), st(0)
        //0042b83c d99da4feffff
        fstp dword ptr [ebp - 015ch]
        //0042b842 89852cffffff
        mov dword ptr [ebp - 0d4h], eax
        //0042b848 8b857cfeffff
        mov eax, dword ptr [ebp - 0184h]
        //0042b84e 898530ffffff
        mov dword ptr [ebp - 0d0h], eax
        //0042b854 8b8580feffff
        mov eax, dword ptr [ebp - 0180h]
        //0042b85a 898534ffffff
        mov dword ptr [ebp - 0cch], eax
        //0042b860 8b8584feffff
        mov eax, dword ptr [ebp - 017ch]
        //0042b866 898538ffffff
        mov dword ptr [ebp - 0c8h], eax
        //0042b86c 8b8588feffff
        mov eax, dword ptr [ebp - 0178h]
        //0042b872 89853cffffff
        mov dword ptr [ebp - 0c4h], eax
        //0042b878 8b858cfeffff
        mov eax, dword ptr [ebp - 0174h]
        //0042b87e 898540ffffff
        mov dword ptr [ebp - 0c0h], eax
        //0042b884 8b8590feffff
        mov eax, dword ptr [ebp - 0170h]
        //0042b88a 898544ffffff
        mov dword ptr [ebp - 0bch], eax
        //0042b890 8b8594feffff
        mov eax, dword ptr [ebp - 016ch]
        //0042b896 898548ffffff
        mov dword ptr [ebp - 0b8h], eax
        //0042b89c 8b8598feffff
        mov eax, dword ptr [ebp - 0168h]
        //0042b8a2 89854cffffff
        mov dword ptr [ebp - 0b4h], eax
        //0042b8a8 8b859cfeffff
        mov eax, dword ptr [ebp - 0164h]
        //0042b8ae 898550ffffff
        mov dword ptr [ebp - 0b0h], eax
        //0042b8b4 8b85a0feffff
        mov eax, dword ptr [ebp - 0160h]
        //0042b8ba 898554ffffff
        mov dword ptr [ebp - 0ach], eax
        //0042b8c0 8b85a4feffff
        mov eax, dword ptr [ebp - 015ch]
        //0042b8c6 898558ffffff
        mov dword ptr [ebp - 0a8h], eax
        //0042b8cc 8b01
        mov eax, dword ptr [ecx]
        //0042b8ce ff90d0010000
        call dword ptr [eax + 01d0h]
        //0042b8d4 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042b8da 8b11
        mov edx, dword ptr [ecx]
        //0042b8dc 8d852cffffff
        lea eax, [ebp - 0d4h]
        //0042b8e2 50
        push eax
        //0042b8e3 6a02
        push 2
        //0042b8e5 ff9200010000
        call dword ptr [edx + 0100h]
        //0042b8eb e848182200
        call EngineBeginRenderCall0064d138
        //0042b8f0 8b45b8
        mov eax, dword ptr [ebp - 048h]
        //0042b8f3 0fb6c0
        movzx eax, al
        //0042b8f6 85c0
        test eax, eax
        //0042b8f8 740f
        je reftex_42b909
        //0042b8fa 8b4dbc
        mov ecx, dword ptr [ebp - 044h]
        //0042b8fd 8b01
        mov eax, dword ptr [ecx]
        //0042b8ff 680000803f
        push 03f800000h
        //0042b904 ff5070
        call dword ptr [eax + 070h]
        //0042b907 eb0d
        jmp reftex_42b916
        reftex_42b909:
        //0042b909 8b4dbc
        mov ecx, dword ptr [ebp - 044h]
        //0042b90c 8b01
        mov eax, dword ptr [ecx]
        //0042b90e 680000803f
        push 03f800000h
        //0042b913 ff500c
        call dword ptr [eax + 0ch]
        reftex_42b916:
        //0042b916 e8d11e2200
        call EngineEndRenderCall0064d7ec
        //0042b91b 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042b921 8b01
        mov eax, dword ptr [ecx]
        //0042b923 68cc999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        lea eax,[eax+0ch]
        xchg eax,dword ptr [esp]
        //0042b928 6a02
        push 2
        //0042b92a ff9000010000
        call dword ptr [eax + 0100h]
        //0042b930 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042b936 8b01
        mov eax, dword ptr [ecx]
        //0042b938 ff90d0010000
        call dword ptr [eax + 01d0h]
        //0042b93e c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0042b945 8b4598
        mov eax, dword ptr [ebp - 068h]
        //0042b948 85c0
        test eax, eax
        //0042b94a 7409
        je reftex_42b955
        //0042b94c 8b4d9c
        mov ecx, dword ptr [ebp - 064h]
        //0042b94f 8b11
        mov edx, dword ptr [ecx]
        //0042b951 50
        push eax
        //0042b952 ff5224
        call dword ptr [edx + 024h]
        reftex_42b955:
        //0042b955 8b7dac
        mov edi, dword ptr [ebp - 054h]
        //0042b958 8b75b0
        mov esi, dword ptr [ebp - 050h]
        //0042b95b 8b5db4
        mov ebx, dword ptr [ebp - 04ch]
        //0042b95e 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0042b961 64890d00000000
        mov dword ptr fs:[0], ecx
        //0042b968 8be5
        mov esp, ebp
        //0042b96a 5d
        pop ebp
        //0042b96b c3
        ret
        reftex_42b96c:
        //0042b96c ddd9
        fstp st(1)
        //0042b96e ddda
        fstp st(2)
        //0042b970 dddc
        fstp st(4)
        //0042b972 ddd9
        fstp st(1)
        //0042b974 d905b0998f00
        fld dword ptr [reftexData008f99b0]
        //0042b97a d905b0998f00
        fld dword ptr [reftexData008f99b0]
        //0042b980 d9c9
        fxch st(1)
        //0042b982 d9ca
        fxch st(2)
        //0042b984 d9cc
        fxch st(4)
        //0042b986 e93cfaffff
        jmp reftex_42b3c7
        reftex_42b98b:
        //0042b98b c745a800000000
        mov dword ptr [ebp - 058h], 0
        //0042b992 8b4598
        mov eax, dword ptr [ebp - 068h]
        //0042b995 85c0
        test eax, eax
        //0042b997 7409
        je reftex_42b9a2
        //0042b999 8b4d9c
        mov ecx, dword ptr [ebp - 064h]
        //0042b99c 8b11
        mov edx, dword ptr [ecx]
        //0042b99e 50
        push eax
        //0042b99f ff5224
        call dword ptr [edx + 024h]
        reftex_42b9a2:
        //0042b9a2 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0042b9a5 64890d00000000
        mov dword ptr fs:[0], ecx
        //0042b9ac 8be5
        mov esp, ebp
        //0042b9ae 5d
        pop ebp
        //0042b9af c3
        ret
    }
}
__declspec(naked) void reftexNative0042b9b0() {
    __asm {
        //0042b9b0 53
        push ebx
        //0042b9b1 81ecfc010000
        sub esp, 01fch
        //0042b9b7 8bd9
        mov ebx, ecx
        //0042b9b9 33c0
        xor eax, eax
        //0042b9bb 898424d0010000
        mov dword ptr [esp + 01d0h], eax
        //0042b9c2 c78424d4010000000080bf
        mov dword ptr [esp + 01d4h], 0bf800000h
        //0042b9cd 898424d8010000
        mov dword ptr [esp + 01d8h], eax
        //0042b9d4 898424dc010000
        mov dword ptr [esp + 01dch], eax
        //0042b9db 0fb60578089300
        push edx
        mov edx,dword ptr [reftexScratchInitializedCell]
        movzx eax, byte ptr [edx + 00h]
        pop edx
        //0042b9e2 a801
        test al, 1
        //0042b9e4 7532
        jne reftex_42ba18
        //0042b9e6 0d01ffffff
        or eax, 0ffffff01h
        //0042b9eb 8b15306a9b00
        mov edx, dword ptr [scoreAllocator]
        //0042b9f1 a278089300
        push edx
        mov edx,dword ptr [reftexScratchInitializedCell]
        mov byte ptr [edx + 00h], al
        pop edx
        //0042b9f6 33c0
        xor eax, eax
        //0042b9f8 a388089300
        push edx
        mov edx,dword ptr [reftexPlanePointsCell]
        mov dword ptr [edx + 08h], eax
        pop edx
        //0042b9fd a384089300
        push edx
        mov edx,dword ptr [reftexPlanePointsCell]
        mov dword ptr [edx + 04h], eax
        pop edx
        //0042ba02 a380089300
        push edx
        mov edx,dword ptr [reftexPlanePointsCell]
        mov dword ptr [edx + 00h], eax
        pop edx
        //0042ba07 89158c089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        mov dword ptr [eax + 0ch], edx
        pop eax
        //0042ba0d 6864a74200
        push offset reftexNative0042a764
        //0042ba12 e869283900
        call reftexRegisterExit
        //0042ba17 59
        pop ecx
        reftex_42ba18:
        //0042ba18 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042ba1e 8b01
        mov eax, dword ptr [ecx]
        //0042ba20 ff90d0010000
        call dword ptr [eax + 01d0h]
        //0042ba26 33c0
        xor eax, eax
        //0042ba28 833d1013930000
        push eax
        mov eax,dword ptr [reftexVehiclesCell]
        cmp dword ptr [eax + 04h], 0
        pop eax
        //0042ba2f 0f8edb010000
        jle reftex_42bc10
        //0042ba35 8974240c
        mov dword ptr [esp + 0ch], esi
        //0042ba39 8bf0
        mov esi, eax
        //0042ba3b 897c2408
        mov dword ptr [esp + 8], edi
        //0042ba3f 8bfb
        mov edi, ebx
        reftex_42ba41:
        //0042ba41 8b1514139300
        push eax
        mov eax,dword ptr [reftexVehiclesCell]
        mov edx, dword ptr [eax + 08h]
        pop eax
        //0042ba47 8b0cb2
        mov ecx, dword ptr [edx + esi*4]
        //0042ba4a 8b11
        mov edx, dword ptr [ecx]
        //0042ba4c 6800000010
        push 010000000h
        //0042ba51 ff5278
        call dword ptr [edx + 078h]
        //0042ba54 0fb6c0
        movzx eax, al
        //0042ba57 85c0
        test eax, eax
        //0042ba59 0f849c010000
        je reftex_42bbfb
        //0042ba5f 8b1514139300
        push eax
        mov eax,dword ptr [reftexVehiclesCell]
        mov edx, dword ptr [eax + 08h]
        pop eax
        //0042ba65 8b1cb2
        mov ebx, dword ptr [edx + esi*4]
        //0042ba68 85db
        test ebx, ebx
        //0042ba6a 0f848b010000
        je reftex_42bbfb
        //0042ba70 8b03
        mov eax, dword ptr [ebx]
        //0042ba72 8d942488010000
        lea edx, [esp + 0188h]
        //0042ba79 8bcb
        mov ecx, ebx
        //0042ba7b 52
        push edx
        //0042ba7c ff10
        call dword ptr [eax]
        //0042ba7e 8b9424ac010000
        mov edx, dword ptr [esp + 01ach]
        //0042ba85 899424f0010000
        mov dword ptr [esp + 01f0h], edx
        //0042ba8c 8b9424b0010000
        mov edx, dword ptr [esp + 01b0h]
        //0042ba93 899424f4010000
        mov dword ptr [esp + 01f4h], edx
        //0042ba9a 8b9424b4010000
        mov edx, dword ptr [esp + 01b4h]
        //0042baa1 899424f8010000
        mov dword ptr [esp + 01f8h], edx
        //0042baa8 d905cc999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 0ch]
        pop eax
        //0042baae d88c24ac010000
        fmul dword ptr [esp + 01ach]
        //0042bab5 d805f0999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fadd dword ptr [eax + 030h]
        pop eax
        //0042babb d905d8999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 018h]
        pop eax
        //0042bac1 d88c24b0010000
        fmul dword ptr [esp + 01b0h]
        //0042bac8 dec1
        faddp st(1), st(0)
        //0042baca d905e4999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 024h]
        pop eax
        //0042bad0 d88c24b4010000
        fmul dword ptr [esp + 01b4h]
        //0042bad7 dec1
        faddp st(1), st(0)
        //0042bad9 d99424e0010000
        fst dword ptr [esp + 01e0h]
        //0042bae0 d905d0999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 010h]
        pop eax
        //0042bae6 d9c9
        fxch st(1)
        //0042bae8 d8c8
        fmul st(0), st(0)
        //0042baea d9c9
        fxch st(1)
        //0042baec d88c24f0010000
        fmul dword ptr [esp + 01f0h]
        //0042baf3 d805f4999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fadd dword ptr [eax + 034h]
        pop eax
        //0042baf9 d905dc999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 01ch]
        pop eax
        //0042baff d88c24f4010000
        fmul dword ptr [esp + 01f4h]
        //0042bb06 dec1
        faddp st(1), st(0)
        //0042bb08 d905e8999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 028h]
        pop eax
        //0042bb0e d88c24f8010000
        fmul dword ptr [esp + 01f8h]
        //0042bb15 dec1
        faddp st(1), st(0)
        //0042bb17 d99424e4010000
        fst dword ptr [esp + 01e4h]
        //0042bb1e d8c8
        fmul st(0), st(0)
        //0042bb20 dec1
        faddp st(1), st(0)
        //0042bb22 d905d4999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 014h]
        pop eax
        //0042bb28 d88c24f0010000
        fmul dword ptr [esp + 01f0h]
        //0042bb2f d805f8999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fadd dword ptr [eax + 038h]
        pop eax
        //0042bb35 d905e0999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 020h]
        pop eax
        //0042bb3b d88c24f4010000
        fmul dword ptr [esp + 01f4h]
        //0042bb42 dec1
        faddp st(1), st(0)
        //0042bb44 d905ec999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 02ch]
        pop eax
        //0042bb4a d88c24f8010000
        fmul dword ptr [esp + 01f8h]
        //0042bb51 dec1
        faddp st(1), st(0)
        //0042bb53 d9c0
        fld st(0)
        //0042bb55 d8c8
        fmul st(0), st(0)
        //0042bb57 d9c9
        fxch st(1)
        //0042bb59 d99424e8010000
        fst dword ptr [esp + 01e8h]
        //0042bb60 d9c9
        fxch st(1)
        //0042bb62 dec2
        faddp st(2), st(0)
        //0042bb64 d98328010000
        fld dword ptr [ebx + 0128h]
        //0042bb6a d8d2
        fcom st(2)
        //0042bb6c dfe0
        fnstsw ax
        //0042bb6e 9e
        sahf
        //0042bb6f 727a
        jb reftex_42bbeb
        //0042bb71 d98320010000
        fld dword ptr [ebx + 0120h]
        //0042bb77 d9e0
        fchs
        //0042bb79 d8da
        fcomp st(2)
        //0042bb7b d9c9
        fxch st(1)
        //0042bb7d ddd8
        fstp st(0)
        //0042bb7f dfe0
        fnstsw ax
        //0042bb81 9e
        sahf
        //0042bb82 7357
        jae reftex_42bbdb
        //0042bb84 d905cc998f00
        fld dword ptr [reftexData008f99cc]
        //0042bb8a dd5c2418
        fstp qword ptr [esp + 018h]
        //0042bb8e d98334010000
        fld dword ptr [ebx + 0134h]
        //0042bb94 d8d2
        fcom st(2)
        //0042bb96 dfe0
        fnstsw ax
        //0042bb98 9e
        sahf
        //0042bb99 7318
        jae reftex_42bbb3
        //0042bb9b dcea
        fsub st(2), st(0)
        //0042bb9d dce9
        fsub st(1), st(0)
        //0042bb9f d9c9
        fxch st(1)
        //0042bba1 dcfa
        fdiv st(2), st(0)
        //0042bba3 d9ca
        fxch st(2)
        //0042bba5 dc2d88998f00
        fsubr qword ptr [reftexData008f9988]
        //0042bbab dd542418
        fst qword ptr [esp + 018h]
        //0042bbaf d9ca
        fxch st(2)
        //0042bbb1 d9c9
        fxch st(1)
        reftex_42bbb3:
        //0042bbb3 ddd9
        fstp st(1)
        //0042bbb5 ddd8
        fstp st(0)
        //0042bbb7 ddd8
        fstp st(0)
        //0042bbb9 c7836401000002000000
        mov dword ptr [ebx + 0164h], 2
        //0042bbc3 8b13
        mov edx, dword ptr [ebx]
        //0042bbc5 8bcb
        mov ecx, ebx
        //0042bbc7 ff5254
        call dword ptr [edx + 054h]
        //0042bbca dd442418
        fld qword ptr [esp + 018h]
        //0042bbce d81dcc998f00
        fcomp dword ptr [reftexData008f99cc]
        //0042bbd4 dfe0
        fnstsw ax
        //0042bbd6 9e
        sahf
        //0042bbd7 7522
        jne reftex_42bbfb
        //0042bbd9 eb69
        jmp reftex_42bc44
        reftex_42bbdb:
        //0042bbdb ddd9
        fstp st(1)
        //0042bbdd ddd8
        fstp st(0)
        //0042bbdf c7836401000001000000
        mov dword ptr [ebx + 0164h], 1
        //0042bbe9 eb10
        jmp reftex_42bbfb
        reftex_42bbeb:
        //0042bbeb ddda
        fstp st(2)
        //0042bbed ddd8
        fstp st(0)
        //0042bbef ddd8
        fstp st(0)
        //0042bbf1 c7836401000000000000
        mov dword ptr [ebx + 0164h], 0
        reftex_42bbfb:
        //0042bbfb 46
        inc esi
        //0042bbfc 3b3510139300
        push eax
        mov eax,dword ptr [reftexVehiclesCell]
        cmp esi, dword ptr [eax + 04h]
        pop eax
        //0042bc02 0f8c39feffff
        jl reftex_42ba41
        //0042bc08 8b74240c
        mov esi, dword ptr [esp + 0ch]
        //0042bc0c 8b7c2408
        mov edi, dword ptr [esp + 8]
        reftex_42bc10:
        //0042bc10 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042bc16 8b01
        mov eax, dword ptr [ecx]
        //0042bc18 68cc999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        lea eax,[eax+0ch]
        xchg eax,dword ptr [esp]
        //0042bc1d 6a02
        push 2
        //0042bc1f ff9000010000
        call dword ptr [eax + 0100h]
        //0042bc25 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042bc2b 8b01
        mov eax, dword ptr [ecx]
        //0042bc2d ff90d0010000
        call dword ptr [eax + 01d0h]
        //0042bc33 c60530a6920000
        push eax
        mov eax,dword ptr [reftexForcePlaneCell]
        mov byte ptr [eax + 00h], 0
        pop eax
        //0042bc3a 81c4fc010000
        add esp, 01fch
        //0042bc40 5b
        pop ebx
        //0042bc41 c20400
        ret 4
        reftex_42bc44:
        //0042bc44 8b1588089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        mov edx, dword ptr [eax + 08h]
        pop eax
        //0042bc4a 85d2
        test edx, edx
        //0042bc4c 740c
        je reftex_42bc5a
        //0042bc4e 8b0d8c089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        mov ecx, dword ptr [eax + 0ch]
        pop eax
        //0042bc54 8b01
        mov eax, dword ptr [ecx]
        //0042bc56 52
        push edx
        //0042bc57 ff5024
        call dword ptr [eax + 024h]
        reftex_42bc5a:
        //0042bc5a 33c9
        xor ecx, ecx
        //0042bc5c 8b1514139300
        push eax
        mov eax,dword ptr [reftexVehiclesCell]
        mov edx, dword ptr [eax + 08h]
        pop eax
        //0042bc62 890d88089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        mov dword ptr [eax + 08h], ecx
        pop eax
        //0042bc68 890d84089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        mov dword ptr [eax + 04h], ecx
        pop eax
        //0042bc6e 890d80089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        mov dword ptr [eax + 00h], ecx
        pop eax
        //0042bc74 33c9
        xor ecx, ecx
        //0042bc76 8b04b2
        mov eax, dword ptr [edx + esi*4]
        //0042bc79 05ec010000
        add eax, 01ech
        //0042bc7e 8b5004
        mov edx, dword ptr [eax + 4]
        //0042bc81 85d2
        test edx, edx
        //0042bc83 0f8eb4000000
        jle reftex_42bd3d
        //0042bc89 8d1c09
        lea ebx, [ecx + ecx]
        //0042bc8c 03db
        add ebx, ebx
        //0042bc8e 2bd9
        sub ebx, ecx
        //0042bc90 8d1c99
        lea ebx, [ecx + ebx*4]
        //0042bc93 8d1c99
        lea ebx, [ecx + ebx*4]
        //0042bc96 03db
        add ebx, ebx
        //0042bc98 03db
        add ebx, ebx
        //0042bc9a 03db
        add ebx, ebx
        //0042bc9c 893c24
        mov dword ptr [esp], edi
        //0042bc9f 8bf9
        mov edi, ecx
        //0042bca1 896c2404
        mov dword ptr [esp + 4], ebp
        reftex_42bca5:
        //0042bca5 8b6808
        mov ebp, dword ptr [eax + 8]
        //0042bca8 83bc2be400000000
        cmp dword ptr [ebx + ebp + 0e4h], 0
        //0042bcb0 7c75
        jl reftex_42bd27
        //0042bcb2 8b4008
        mov eax, dword ptr [eax + 8]
        //0042bcb5 8b6c0364
        mov ebp, dword ptr [ebx + eax + 064h]
        //0042bcb9 8b540368
        mov edx, dword ptr [ebx + eax + 068h]
        //0042bcbd 8b44036c
        mov eax, dword ptr [ebx + eax + 06ch]
        //0042bcc1 89ac24c4010000
        mov dword ptr [esp + 01c4h], ebp
        //0042bcc8 899424c8010000
        mov dword ptr [esp + 01c8h], edx
        //0042bccf 8dac24ec010000
        lea ebp, [esp + 01ech]
        //0042bcd6 8d94247c010000
        lea edx, [esp + 017ch]
        //0042bcdd 898424cc010000
        mov dword ptr [esp + 01cch], eax
        //0042bce4 8d8424dc010000
        lea eax, [esp + 01dch]
        //0042bceb c78424ec0100000000c842
        mov dword ptr [esp + 01ech], 042c80000h
        //0042bcf6 50
        push eax
        //0042bcf7 52
        push edx
        //0042bcf8 55
        push ebp
        //0042bcf9 8d8c24d0010000
        lea ecx, [esp + 01d0h]
        //0042bd00 8d9424dc010000
        lea edx, [esp + 01dch]
        //0042bd07 e820bf0300
        call TracePhysicalGroundNormal
        //0042bd0c 0fb6c0
        movzx eax, al
        //0042bd0f 85c0
        test eax, eax
        //0042bd11 0f8544080000
        jne reftex_42c55b
        //0042bd17 a114139300
        push edx
        mov edx,dword ptr [reftexVehiclesCell]
        mov eax, dword ptr [edx + 08h]
        pop edx
        //0042bd1c 8b04b0
        mov eax, dword ptr [eax + esi*4]
        //0042bd1f 05ec010000
        add eax, 01ech
        //0042bd24 8b5004
        mov edx, dword ptr [eax + 4]
        reftex_42bd27:
        //0042bd27 81c3a8010000
        add ebx, 01a8h
        //0042bd2d 47
        inc edi
        //0042bd2e 3bfa
        cmp edi, edx
        //0042bd30 0f8c6fffffff
        jl reftex_42bca5
        //0042bd36 8b3c24
        mov edi, dword ptr [esp]
        //0042bd39 8b6c2404
        mov ebp, dword ptr [esp + 4]
        reftex_42bd3d:
        //0042bd3d 8d94243c010000
        lea edx, [esp + 013ch]
        //0042bd44 b980089300
        mov ecx,dword ptr [reftexPlanePointsCell]
        lea ecx,[ecx+00h]
        //0042bd49 52
        push edx
        //0042bd4a 8d9424bc010000
        lea edx, [esp + 01bch]
        //0042bd51 e8deeeffff
        call reftexNative0042ac34
        //0042bd56 0fb6c0
        movzx eax, al
        //0042bd59 85c0
        test eax, eax
        //0042bd5b 0f849afeffff
        je reftex_42bbfb
        //0042bd61 0fb61530a69200
        push eax
        mov eax,dword ptr [reftexForcePlaneCell]
        movzx edx, byte ptr [eax + 00h]
        pop eax
        //0042bd68 85d2
        test edx, edx
        //0042bd6a 0f8502010000
        jne reftex_42be72
        //0042bd70 8b1514139300
        push eax
        mov eax,dword ptr [reftexVehiclesCell]
        mov edx, dword ptr [eax + 08h]
        pop eax
        //0042bd76 8b0cb2
        mov ecx, dword ptr [edx + esi*4]
        //0042bd79 d98140010000
        fld dword ptr [ecx + 0140h]
        //0042bd7f d98144010000
        fld dword ptr [ecx + 0144h]
        //0042bd85 d98148010000
        fld dword ptr [ecx + 0148h]
        //0042bd8b d90524a69200
        push eax
        mov eax,dword ptr [reftexSmoothingCell]
        fld dword ptr [eax + 00h]
        pop eax
        //0042bd91 d88c2404020000
        fmul dword ptr [esp + 0204h]
        //0042bd98 d905cc998f00
        fld dword ptr [reftexData008f99cc]
        //0042bd9e d8d1
        fcom st(1)
        //0042bda0 dfe0
        fnstsw ax
        //0042bda2 9e
        sahf
        //0042bda3 7302
        jae reftex_42bda7
        //0042bda5 ddd1
        fst st(1)
        reftex_42bda7:
        //0042bda7 ddd8
        fstp st(0)
        //0042bda9 d984243c010000
        fld dword ptr [esp + 013ch]
        //0042bdb0 d8a14c010000
        fsub dword ptr [ecx + 014ch]
        //0042bdb6 d8c9
        fmul st(0), st(1)
        //0042bdb8 d9842440010000
        fld dword ptr [esp + 0140h]
        //0042bdbf d8a150010000
        fsub dword ptr [ecx + 0150h]
        //0042bdc5 d9842444010000
        fld dword ptr [esp + 0144h]
        //0042bdcc d9c9
        fxch st(1)
        //0042bdce d8cb
        fmul st(0), st(3)
        //0042bdd0 d9c9
        fxch st(1)
        //0042bdd2 d8a154010000
        fsub dword ptr [ecx + 0154h]
        //0042bdd8 d8cb
        fmul st(0), st(3)
        //0042bdda d9ca
        fxch st(2)
        //0042bddc d8814c010000
        fadd dword ptr [ecx + 014ch]
        //0042bde2 d9c9
        fxch st(1)
        //0042bde4 d88150010000
        fadd dword ptr [ecx + 0150h]
        //0042bdea d9ca
        fxch st(2)
        //0042bdec d88154010000
        fadd dword ptr [ecx + 0154h]
        //0042bdf2 d9c9
        fxch st(1)
        //0042bdf4 d99c243c010000
        fstp dword ptr [esp + 013ch]
        //0042bdfb d9c9
        fxch st(1)
        //0042bdfd d99c2440010000
        fstp dword ptr [esp + 0140h]
        //0042be04 d99c2444010000
        fstp dword ptr [esp + 0144h]
        //0042be0b d98424b8010000
        fld dword ptr [esp + 01b8h]
        //0042be12 d8e4
        fsub st(0), st(4)
        //0042be14 d8c9
        fmul st(0), st(1)
        //0042be16 d98424bc010000
        fld dword ptr [esp + 01bch]
        //0042be1d d8e4
        fsub st(0), st(4)
        //0042be1f d8ca
        fmul st(0), st(2)
        //0042be21 d98424c0010000
        fld dword ptr [esp + 01c0h]
        //0042be28 d8e4
        fsub st(0), st(4)
        //0042be2a decb
        fmulp st(3), st(0)
        //0042be2c d9c9
        fxch st(1)
        //0042be2e dec5
        faddp st(5), st(0)
        //0042be30 dec3
        faddp st(3), st(0)
        //0042be32 dec1
        faddp st(1), st(0)
        //0042be34 d9c2
        fld st(2)
        //0042be36 d8c8
        fmul st(0), st(0)
        //0042be38 d9c2
        fld st(2)
        //0042be3a d8c8
        fmul st(0), st(0)
        //0042be3c dec1
        faddp st(1), st(0)
        //0042be3e d9c1
        fld st(1)
        //0042be40 d8c8
        fmul st(0), st(0)
        //0042be42 dec1
        faddp st(1), st(0)
        //0042be44 d9fa
        fsqrt
        //0042be46 d815c4998f00
        fcom dword ptr [reftexData008f99c4]
        //0042be4c dfe0
        fnstsw ax
        //0042be4e 9e
        sahf
        //0042be4f 0f84de060000
        je reftex_42c533
        //0042be55 dcfb
        fdiv st(3), st(0)
        //0042be57 dcfa
        fdiv st(2), st(0)
        //0042be59 def9
        fdivp st(1), st(0)
        //0042be5b d9ca
        fxch st(2)
        //0042be5d d99c24b8010000
        fstp dword ptr [esp + 01b8h]
        //0042be64 d99c24bc010000
        fstp dword ptr [esp + 01bch]
        //0042be6b d99c24c0010000
        fstp dword ptr [esp + 01c0h]
        reftex_42be72:
        //0042be72 33d2
        xor edx, edx
        //0042be74 899424b8000000
        mov dword ptr [esp + 0b8h], edx
        //0042be7b 899424bc000000
        mov dword ptr [esp + 0bch], edx
        //0042be82 899424c0000000
        mov dword ptr [esp + 0c0h], edx
        //0042be89 899424c4000000
        mov dword ptr [esp + 0c4h], edx
        //0042be90 899424c8000000
        mov dword ptr [esp + 0c8h], edx
        //0042be97 899424cc000000
        mov dword ptr [esp + 0cch], edx
        //0042be9e 899424d0000000
        mov dword ptr [esp + 0d0h], edx
        //0042bea5 899424d4000000
        mov dword ptr [esp + 0d4h], edx
        //0042beac 899424d8000000
        mov dword ptr [esp + 0d8h], edx
        //0042beb3 899424dc000000
        mov dword ptr [esp + 0dch], edx
        //0042beba 899424e0000000
        mov dword ptr [esp + 0e0h], edx
        //0042bec1 899424e4000000
        mov dword ptr [esp + 0e4h], edx
        //0042bec8 ba0000803f
        mov edx, 03f800000h
        //0042becd 33c9
        xor ecx, ecx
        //0042becf 899424d8000000
        mov dword ptr [esp + 0d8h], edx
        //0042bed6 899424c8000000
        mov dword ptr [esp + 0c8h], edx
        //0042bedd 899424b8000000
        mov dword ptr [esp + 0b8h], edx
        //0042bee4 d98424b8010000
        fld dword ptr [esp + 01b8h]
        //0042beeb d98424bc010000
        fld dword ptr [esp + 01bch]
        //0042bef2 d98424c0010000
        fld dword ptr [esp + 01c0h]
        //0042bef9 d984243c010000
        fld dword ptr [esp + 013ch]
        //0042bf00 d8cb
        fmul st(0), st(3)
        //0042bf02 d9842440010000
        fld dword ptr [esp + 0140h]
        //0042bf09 d8cb
        fmul st(0), st(3)
        //0042bf0b dec1
        faddp st(1), st(0)
        //0042bf0d d9842444010000
        fld dword ptr [esp + 0144h]
        //0042bf14 d8ca
        fmul st(0), st(2)
        //0042bf16 dec1
        faddp st(1), st(0)
        //0042bf18 dccb
        fmul st(3), st(0)
        //0042bf1a dcca
        fmul st(2), st(0)
        //0042bf1c dec9
        fmulp st(1), st(0)
        //0042bf1e 898c244c010000
        mov dword ptr [esp + 014ch], ecx
        //0042bf25 898c2450010000
        mov dword ptr [esp + 0150h], ecx
        //0042bf2c 898c2454010000
        mov dword ptr [esp + 0154h], ecx
        //0042bf33 898c2458010000
        mov dword ptr [esp + 0158h], ecx
        //0042bf3a 898c245c010000
        mov dword ptr [esp + 015ch], ecx
        //0042bf41 898c2460010000
        mov dword ptr [esp + 0160h], ecx
        //0042bf48 898c2464010000
        mov dword ptr [esp + 0164h], ecx
        //0042bf4f 898c2468010000
        mov dword ptr [esp + 0168h], ecx
        //0042bf56 898c246c010000
        mov dword ptr [esp + 016ch], ecx
        //0042bf5d 898c2470010000
        mov dword ptr [esp + 0170h], ecx
        //0042bf64 898c2474010000
        mov dword ptr [esp + 0174h], ecx
        //0042bf6b 898c2478010000
        mov dword ptr [esp + 0178h], ecx
        //0042bf72 d95c2418
        fstp dword ptr [esp + 018h]
        //0042bf76 8b9c24b8010000
        mov ebx, dword ptr [esp + 01b8h]
        //0042bf7d d9c9
        fxch st(1)
        //0042bf7f d9e0
        fchs
        //0042bf81 c784244c0100000000803f
        mov dword ptr [esp + 014ch], 03f800000h
        //0042bf8c d9c9
        fxch st(1)
        //0042bf8e d9e0
        fchs
        //0042bf90 d98424b8010000
        fld dword ptr [esp + 01b8h]
        //0042bf97 d9c0
        fld st(0)
        //0042bf99 d8c8
        fmul st(0), st(0)
        //0042bf9b d9542420
        fst dword ptr [esp + 020h]
        //0042bf9f d98424bc010000
        fld dword ptr [esp + 01bch]
        //0042bfa6 d9c0
        fld st(0)
        //0042bfa8 d8cb
        fmul st(0), st(3)
        //0042bfaa d9542424
        fst dword ptr [esp + 024h]
        //0042bfae d98424c0010000
        fld dword ptr [esp + 01c0h]
        //0042bfb5 d9c0
        fld st(0)
        //0042bfb7 d8cd
        fmul st(0), st(5)
        //0042bfb9 d9542428
        fst dword ptr [esp + 028h]
        //0042bfbd d9cc
        fxch st(4)
        //0042bfbf d99c2430010000
        fstp dword ptr [esp + 0130h]
        //0042bfc6 d9c9
        fxch st(1)
        //0042bfc8 d99c2434010000
        fstp dword ptr [esp + 0134h]
        //0042bfcf d9c3
        fld st(3)
        //0042bfd1 d8ca
        fmul st(0), st(2)
        //0042bfd3 d9cb
        fxch st(3)
        //0042bfd5 d99c2438010000
        fstp dword ptr [esp + 0138h]
        //0042bfdc 8b942430010000
        mov edx, dword ptr [esp + 0130h]
        //0042bfe3 d9c1
        fld st(1)
        //0042bfe5 8994244c010000
        mov dword ptr [esp + 014ch], edx
        //0042bfec 8b942434010000
        mov edx, dword ptr [esp + 0134h]
        //0042bff3 d8c8
        fmul st(0), st(0)
        //0042bff5 89942450010000
        mov dword ptr [esp + 0150h], edx
        //0042bffc 8b942438010000
        mov edx, dword ptr [esp + 0138h]
        //0042c003 d9c1
        fld st(1)
        //0042c005 89942454010000
        mov dword ptr [esp + 0154h], edx
        //0042c00c d8cb
        fmul st(0), st(3)
        //0042c00e d9ca
        fxch st(2)
        //0042c010 dccd
        fmul st(5), st(0)
        //0042c012 d9cc
        fxch st(4)
        //0042c014 d9942424010000
        fst dword ptr [esp + 0124h]
        //0042c01b d9cb
        fxch st(3)
        //0042c01d d8cc
        fmul st(0), st(4)
        //0042c01f d9cc
        fxch st(4)
        //0042c021 d8c8
        fmul st(0), st(0)
        //0042c023 d9c9
        fxch st(1)
        //0042c025 d9942428010000
        fst dword ptr [esp + 0128h]
        //0042c02c d9ca
        fxch st(2)
        //0042c02e d994242c010000
        fst dword ptr [esp + 012ch]
        //0042c035 8b942424010000
        mov edx, dword ptr [esp + 0124h]
        //0042c03c 89942458010000
        mov dword ptr [esp + 0158h], edx
        //0042c043 8b942428010000
        mov edx, dword ptr [esp + 0128h]
        //0042c04a 8994245c010000
        mov dword ptr [esp + 015ch], edx
        //0042c051 8b94242c010000
        mov edx, dword ptr [esp + 012ch]
        //0042c058 89942460010000
        mov dword ptr [esp + 0160h], edx
        //0042c05f d9cd
        fxch st(5)
        //0042c061 d9942418010000
        fst dword ptr [esp + 0118h]
        //0042c068 d9cc
        fxch st(4)
        //0042c06a d994241c010000
        fst dword ptr [esp + 011ch]
        //0042c071 d9c9
        fxch st(1)
        //0042c073 d9942420010000
        fst dword ptr [esp + 0120h]
        //0042c07a 8b942418010000
        mov edx, dword ptr [esp + 0118h]
        //0042c081 89942464010000
        mov dword ptr [esp + 0164h], edx
        //0042c088 d9cf
        fxch st(7)
        //0042c08a d954242c
        fst dword ptr [esp + 02ch]
        //0042c08e d99c2470010000
        fstp dword ptr [esp + 0170h]
        //0042c095 d9cd
        fxch st(5)
        //0042c097 d9542430
        fst dword ptr [esp + 030h]
        //0042c09b d99c2474010000
        fstp dword ptr [esp + 0174h]
        //0042c0a2 d9442418
        fld dword ptr [esp + 018h]
        //0042c0a6 d9e0
        fchs
        //0042c0a8 d9542418
        fst dword ptr [esp + 018h]
        //0042c0ac d99c2478010000
        fstp dword ptr [esp + 0178h]
        //0042c0b3 d905d4998f00
        fld dword ptr [reftexData008f99d4]
        //0042c0b9 d9442420
        fld dword ptr [esp + 020h]
        //0042c0bd d8c9
        fmul st(0), st(1)
        //0042c0bf d9c9
        fxch st(1)
        //0042c0c1 dccb
        fmul st(3), st(0)
        //0042c0c3 d9c9
        fxch st(1)
        //0042c0c5 d9542420
        fst dword ptr [esp + 020h]
        //0042c0c9 d9c9
        fxch st(1)
        //0042c0cb dcca
        fmul st(2), st(0)
        //0042c0cd dccd
        fmul st(5), st(0)
        //0042c0cf d9c9
        fxch st(1)
        //0042c0d1 d99c24e8000000
        fstp dword ptr [esp + 0e8h]
        //0042c0d8 dccb
        fmul st(3), st(0)
        //0042c0da dccd
        fmul st(5), st(0)
        //0042c0dc d9442424
        fld dword ptr [esp + 024h]
        //0042c0e0 d8c9
        fmul st(0), st(1)
        //0042c0e2 d9c9
        fxch st(1)
        //0042c0e4 dccf
        fmul st(7), st(0)
        //0042c0e6 d9c9
        fxch st(1)
        //0042c0e8 d9542424
        fst dword ptr [esp + 024h]
        //0042c0ec d99c24ec000000
        fstp dword ptr [esp + 0ech]
        //0042c0f3 d9442428
        fld dword ptr [esp + 028h]
        //0042c0f7 d8c9
        fmul st(0), st(1)
        //0042c0f9 d99424f0000000
        fst dword ptr [esp + 0f0h]
        //0042c100 d9cb
        fxch st(3)
        //0042c102 d99424f4000000
        fst dword ptr [esp + 0f4h]
        //0042c109 d9ca
        fxch st(2)
        //0042c10b d99424f8000000
        fst dword ptr [esp + 0f8h]
        //0042c112 d9cd
        fxch st(5)
        //0042c114 d99424fc000000
        fst dword ptr [esp + 0fch]
        //0042c11b d9cc
        fxch st(4)
        //0042c11d d9942400010000
        fst dword ptr [esp + 0100h]
        //0042c124 d9ce
        fxch st(6)
        //0042c126 d9942404010000
        fst dword ptr [esp + 0104h]
        //0042c12d d9cf
        fxch st(7)
        //0042c12f d9542434
        fst dword ptr [esp + 034h]
        //0042c133 d99c2408010000
        fstp dword ptr [esp + 0108h]
        //0042c13a d944242c
        fld dword ptr [esp + 02ch]
        //0042c13e d8c9
        fmul st(0), st(1)
        //0042c140 d954242c
        fst dword ptr [esp + 02ch]
        //0042c144 d99c240c010000
        fstp dword ptr [esp + 010ch]
        //0042c14b d9442430
        fld dword ptr [esp + 030h]
        //0042c14f d8c9
        fmul st(0), st(1)
        //0042c151 d9542430
        fst dword ptr [esp + 030h]
        //0042c155 d99c2410010000
        fstp dword ptr [esp + 0110h]
        //0042c15c d9442418
        fld dword ptr [esp + 018h]
        //0042c160 dec9
        fmulp st(1), st(0)
        //0042c162 d9942414010000
        fst dword ptr [esp + 0114h]
        //0042c169 d98424b8000000
        fld dword ptr [esp + 0b8h]
        //0042c170 d8642420
        fsub dword ptr [esp + 020h]
        //0042c174 d9542438
        fst dword ptr [esp + 038h]
        //0042c178 d99c2488000000
        fstp dword ptr [esp + 088h]
        //0042c17f d98424bc000000
        fld dword ptr [esp + 0bch]
        //0042c186 d8642424
        fsub dword ptr [esp + 024h]
        //0042c18a d9542420
        fst dword ptr [esp + 020h]
        //0042c18e d99c248c000000
        fstp dword ptr [esp + 08ch]
        //0042c195 d98424c0000000
        fld dword ptr [esp + 0c0h]
        //0042c19c dee3
        fsubrp st(3), st(0)
        //0042c19e d9ca
        fxch st(2)
        //0042c1a0 d9942490000000
        fst dword ptr [esp + 090h]
        //0042c1a7 d98424c4000000
        fld dword ptr [esp + 0c4h]
        //0042c1ae dee2
        fsubrp st(2), st(0)
        //0042c1b0 d9c9
        fxch st(1)
        //0042c1b2 d9542428
        fst dword ptr [esp + 028h]
        //0042c1b6 d9942494000000
        fst dword ptr [esp + 094h]
        //0042c1bd d98424c8000000
        fld dword ptr [esp + 0c8h]
        //0042c1c4 dee5
        fsubrp st(5), st(0)
        //0042c1c6 d9cc
        fxch st(4)
        //0042c1c8 d9542424
        fst dword ptr [esp + 024h]
        //0042c1cc d9942498000000
        fst dword ptr [esp + 098h]
        //0042c1d3 d98424cc000000
        fld dword ptr [esp + 0cch]
        //0042c1da dee4
        fsubrp st(4), st(0)
        //0042c1dc d9cb
        fxch st(3)
        //0042c1de d954243c
        fst dword ptr [esp + 03ch]
        //0042c1e2 d99c249c000000
        fstp dword ptr [esp + 09ch]
        //0042c1e9 d98424d0000000
        fld dword ptr [esp + 0d0h]
        //0042c1f0 dee5
        fsubrp st(5), st(0)
        //0042c1f2 d9cc
        fxch st(4)
        //0042c1f4 d9542440
        fst dword ptr [esp + 040h]
        //0042c1f8 d99c24a0000000
        fstp dword ptr [esp + 0a0h]
        //0042c1ff d98424d4000000
        fld dword ptr [esp + 0d4h]
        //0042c206 dee5
        fsubrp st(5), st(0)
        //0042c208 d9cc
        fxch st(4)
        //0042c20a d9542444
        fst dword ptr [esp + 044h]
        //0042c20e d99c24a4000000
        fstp dword ptr [esp + 0a4h]
        //0042c215 d98424d8000000
        fld dword ptr [esp + 0d8h]
        //0042c21c d8642434
        fsub dword ptr [esp + 034h]
        //0042c220 d9542448
        fst dword ptr [esp + 048h]
        //0042c224 d99c24a8000000
        fstp dword ptr [esp + 0a8h]
        //0042c22b d98424dc000000
        fld dword ptr [esp + 0dch]
        //0042c232 d864242c
        fsub dword ptr [esp + 02ch]
        //0042c236 d9542434
        fst dword ptr [esp + 034h]
        //0042c23a d99c24ac000000
        fstp dword ptr [esp + 0ach]
        //0042c241 d98424e0000000
        fld dword ptr [esp + 0e0h]
        //0042c248 d8642430
        fsub dword ptr [esp + 030h]
        //0042c24c d954242c
        fst dword ptr [esp + 02ch]
        //0042c250 d99c24b0000000
        fstp dword ptr [esp + 0b0h]
        //0042c257 d98424e4000000
        fld dword ptr [esp + 0e4h]
        //0042c25e dee4
        fsubrp st(4), st(0)
        //0042c260 d9cb
        fxch st(3)
        //0042c262 d9542430
        fst dword ptr [esp + 030h]
        //0042c266 d99c24b4000000
        fstp dword ptr [esp + 0b4h]
        //0042c26d d905cc999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 0ch]
        pop eax
        //0042c273 d9c0
        fld st(0)
        //0042c275 d84c2438
        fmul dword ptr [esp + 038h]
        //0042c279 d905d8999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 018h]
        pop eax
        //0042c27f d9c0
        fld st(0)
        //0042c281 d84c2420
        fmul dword ptr [esp + 020h]
        //0042c285 dec2
        faddp st(2), st(0)
        //0042c287 d905e4999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 024h]
        pop eax
        //0042c28d d9c0
        fld st(0)
        //0042c28f d8ce
        fmul st(0), st(6)
        //0042c291 dec3
        faddp st(3), st(0)
        //0042c293 d9ca
        fxch st(2)
        //0042c295 d95c2458
        fstp dword ptr [esp + 058h]
        //0042c299 d9c2
        fld st(2)
        //0042c29b d8cc
        fmul st(0), st(4)
        //0042c29d d9c1
        fld st(1)
        //0042c29f decf
        fmulp st(7), st(0)
        //0042c2a1 dec6
        faddp st(6), st(0)
        //0042c2a3 d9c1
        fld st(1)
        //0042c2a5 d9c2
        fld st(2)
        //0042c2a7 8b542458
        mov edx, dword ptr [esp + 058h]
        //0042c2ab d9c9
        fxch st(1)
        //0042c2ad d84c243c
        fmul dword ptr [esp + 03ch]
        //0042c2b1 dec7
        faddp st(7), st(0)
        //0042c2b3 d9c3
        fld st(3)
        //0042c2b5 d9cf
        fxch st(7)
        //0042c2b7 d95c2464
        fstp dword ptr [esp + 064h]
        //0042c2bb d9c1
        fld st(1)
        //0042c2bd d9cf
        fxch st(7)
        //0042c2bf d84c2440
        fmul dword ptr [esp + 040h]
        //0042c2c3 d9cf
        fxch st(7)
        //0042c2c5 d84c2444
        fmul dword ptr [esp + 044h]
        //0042c2c9 dec7
        faddp st(7), st(0)
        //0042c2cb d9442448
        fld dword ptr [esp + 048h]
        //0042c2cf dcc9
        fmul st(1), st(0)
        //0042c2d1 d9c9
        fxch st(1)
        //0042c2d3 dec7
        faddp st(7), st(0)
        //0042c2d5 d9ce
        fxch st(6)
        //0042c2d7 d95c2470
        fstp dword ptr [esp + 070h]
        //0042c2db d9ca
        fxch st(2)
        //0042c2dd d84c2434
        fmul dword ptr [esp + 034h]
        //0042c2e1 d805f0999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fadd dword ptr [eax + 030h]
        pop eax
        //0042c2e7 d9ca
        fxch st(2)
        //0042c2e9 d84c242c
        fmul dword ptr [esp + 02ch]
        //0042c2ed dec2
        faddp st(2), st(0)
        //0042c2ef d84c2430
        fmul dword ptr [esp + 030h]
        //0042c2f3 dec1
        faddp st(1), st(0)
        //0042c2f5 d95c247c
        fstp dword ptr [esp + 07ch]
        //0042c2f9 d905d0999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 010h]
        pop eax
        //0042c2ff d9c0
        fld st(0)
        //0042c301 d84c2438
        fmul dword ptr [esp + 038h]
        //0042c305 d905dc999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 01ch]
        pop eax
        //0042c30b d9c0
        fld st(0)
        //0042c30d d84c2420
        fmul dword ptr [esp + 020h]
        //0042c311 dec2
        faddp st(2), st(0)
        //0042c313 d905e8999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 028h]
        pop eax
        //0042c319 d9c0
        fld st(0)
        //0042c31b d8ce
        fmul st(0), st(6)
        //0042c31d dec3
        faddp st(3), st(0)
        //0042c31f d9ca
        fxch st(2)
        //0042c321 d95c245c
        fstp dword ptr [esp + 05ch]
        //0042c325 d9c2
        fld st(2)
        //0042c327 decc
        fmulp st(4), st(0)
        //0042c329 d9c0
        fld st(0)
        //0042c32b d9c1
        fld st(1)
        //0042c32d d9c9
        fxch st(1)
        //0042c32f d84c2424
        fmul dword ptr [esp + 024h]
        //0042c333 dec5
        faddp st(5), st(0)
        //0042c335 d9c2
        fld st(2)
        //0042c337 d84c243c
        fmul dword ptr [esp + 03ch]
        //0042c33b dec5
        faddp st(5), st(0)
        //0042c33d d9cc
        fxch st(4)
        //0042c33f d95c2468
        fstp dword ptr [esp + 068h]
        //0042c343 d9c2
        fld st(2)
        //0042c345 d84c2440
        fmul dword ptr [esp + 040h]
        //0042c349 d9442444
        fld dword ptr [esp + 044h]
        //0042c34d dccd
        fmul st(5), st(0)
        //0042c34f d9cd
        fxch st(5)
        //0042c351 dec1
        faddp st(1), st(0)
        //0042c353 d9c2
        fld st(2)
        //0042c355 d8cf
        fmul st(0), st(7)
        //0042c357 dec1
        faddp st(1), st(0)
        //0042c359 d95c2474
        fstp dword ptr [esp + 074h]
        //0042c35d d9442434
        fld dword ptr [esp + 034h]
        //0042c361 dccb
        fmul st(3), st(0)
        //0042c363 d9cb
        fxch st(3)
        //0042c365 d805f4999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fadd dword ptr [eax + 034h]
        pop eax
        //0042c36b d9c9
        fxch st(1)
        //0042c36d d84c242c
        fmul dword ptr [esp + 02ch]
        //0042c371 dec1
        faddp st(1), st(0)
        //0042c373 d9c9
        fxch st(1)
        //0042c375 d84c2430
        fmul dword ptr [esp + 030h]
        //0042c379 dec1
        faddp st(1), st(0)
        //0042c37b d99c2480000000
        fstp dword ptr [esp + 080h]
        //0042c382 d905d4999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 014h]
        pop eax
        //0042c388 d9442438
        fld dword ptr [esp + 038h]
        //0042c38c d8c9
        fmul st(0), st(1)
        //0042c38e d905e0999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 020h]
        pop eax
        //0042c394 dccc
        fmul st(4), st(0)
        //0042c396 d9442420
        fld dword ptr [esp + 020h]
        //0042c39a d8c9
        fmul st(0), st(1)
        //0042c39c dec2
        faddp st(2), st(0)
        //0042c39e d905ec999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fld dword ptr [eax + 02ch]
        pop eax
        //0042c3a4 dcce
        fmul st(6), st(0)
        //0042c3a6 d9ce
        fxch st(6)
        //0042c3a8 dec2
        faddp st(2), st(0)
        //0042c3aa d9c9
        fxch st(1)
        //0042c3ac d95c2460
        fstp dword ptr [esp + 060h]
        //0042c3b0 d9cc
        fxch st(4)
        //0042c3b2 dccd
        fmul st(5), st(0)
        //0042c3b4 d9442428
        fld dword ptr [esp + 028h]
        //0042c3b8 d8ca
        fmul st(0), st(2)
        //0042c3ba d9442424
        fld dword ptr [esp + 024h]
        //0042c3be d8ce
        fmul st(0), st(6)
        //0042c3c0 dec1
        faddp st(1), st(0)
        //0042c3c2 d944243c
        fld dword ptr [esp + 03ch]
        //0042c3c6 d8ca
        fmul st(0), st(2)
        //0042c3c8 dec1
        faddp st(1), st(0)
        //0042c3ca d95c246c
        fstp dword ptr [esp + 06ch]
        //0042c3ce d9442440
        fld dword ptr [esp + 040h]
        //0042c3d2 d8ca
        fmul st(0), st(2)
        //0042c3d4 dec4
        faddp st(4), st(0)
        //0042c3d6 d9cd
        fxch st(5)
        //0042c3d8 dec3
        faddp st(3), st(0)
        //0042c3da d9ca
        fxch st(2)
        //0042c3dc d95c2478
        fstp dword ptr [esp + 078h]
        //0042c3e0 dec9
        fmulp st(1), st(0)
        //0042c3e2 d805f8999700
        push eax
        mov eax,dword ptr [reftexCameraCell]
        fadd dword ptr [eax + 038h]
        pop eax
        //0042c3e8 d9c9
        fxch st(1)
        //0042c3ea d84c242c
        fmul dword ptr [esp + 02ch]
        //0042c3ee dec1
        faddp st(1), st(0)
        //0042c3f0 d9c9
        fxch st(1)
        //0042c3f2 d84c2430
        fmul dword ptr [esp + 030h]
        //0042c3f6 dec1
        faddp st(1), st(0)
        //0042c3f8 d99c2484000000
        fstp dword ptr [esp + 084h]
        //0042c3ff 8994244c010000
        mov dword ptr [esp + 014ch], edx
        //0042c406 8b54245c
        mov edx, dword ptr [esp + 05ch]
        //0042c40a 89942450010000
        mov dword ptr [esp + 0150h], edx
        //0042c411 8b542460
        mov edx, dword ptr [esp + 060h]
        //0042c415 89942454010000
        mov dword ptr [esp + 0154h], edx
        //0042c41c 8b542464
        mov edx, dword ptr [esp + 064h]
        //0042c420 89942458010000
        mov dword ptr [esp + 0158h], edx
        //0042c427 8b542468
        mov edx, dword ptr [esp + 068h]
        //0042c42b 8994245c010000
        mov dword ptr [esp + 015ch], edx
        //0042c432 8b54246c
        mov edx, dword ptr [esp + 06ch]
        //0042c436 89942460010000
        mov dword ptr [esp + 0160h], edx
        //0042c43d 8b542470
        mov edx, dword ptr [esp + 070h]
        //0042c441 89942464010000
        mov dword ptr [esp + 0164h], edx
        //0042c448 8b542474
        mov edx, dword ptr [esp + 074h]
        //0042c44c 89942468010000
        mov dword ptr [esp + 0168h], edx
        //0042c453 8b542478
        mov edx, dword ptr [esp + 078h]
        //0042c457 8994246c010000
        mov dword ptr [esp + 016ch], edx
        //0042c45e 8b54247c
        mov edx, dword ptr [esp + 07ch]
        //0042c462 89942470010000
        mov dword ptr [esp + 0170h], edx
        //0042c469 8b942480000000
        mov edx, dword ptr [esp + 080h]
        //0042c470 89942474010000
        mov dword ptr [esp + 0174h], edx
        //0042c477 8b942484000000
        mov edx, dword ptr [esp + 084h]
        //0042c47e 89942478010000
        mov dword ptr [esp + 0178h], edx
        //0042c485 8b1514139300
        push eax
        mov eax,dword ptr [reftexVehiclesCell]
        mov edx, dword ptr [eax + 08h]
        pop eax
        //0042c48b 8b04b2
        mov eax, dword ptr [edx + esi*4]
        //0042c48e 899840010000
        mov dword ptr [eax + 0140h], ebx
        //0042c494 8b8c24bc010000
        mov ecx, dword ptr [esp + 01bch]
        //0042c49b 898844010000
        mov dword ptr [eax + 0144h], ecx
        //0042c4a1 8b8c24c0010000
        mov ecx, dword ptr [esp + 01c0h]
        //0042c4a8 898848010000
        mov dword ptr [eax + 0148h], ecx
        //0042c4ae 8b0cb2
        mov ecx, dword ptr [edx + esi*4]
        //0042c4b1 8b94243c010000
        mov edx, dword ptr [esp + 013ch]
        //0042c4b8 89914c010000
        mov dword ptr [ecx + 014ch], edx
        //0042c4be 8b942440010000
        mov edx, dword ptr [esp + 0140h]
        //0042c4c5 899150010000
        mov dword ptr [ecx + 0150h], edx
        //0042c4cb 8b942444010000
        mov edx, dword ptr [esp + 0144h]
        //0042c4d2 899154010000
        mov dword ptr [ecx + 0154h], edx
        //0042c4d8 8b0d0c569b00
        push eax
        mov eax,dword ptr [reftexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042c4de 8b01
        mov eax, dword ptr [ecx]
        //0042c4e0 8d94244c010000
        lea edx, [esp + 014ch]
        //0042c4e7 52
        push edx
        //0042c4e8 6a02
        push 2
        //0042c4ea ff9000010000
        call dword ptr [eax + 0100h]
        //0042c4f0 e8430c2200
        call EngineBeginRenderCall0064d138
        //0042c4f5 8bd7
        mov edx, edi
        //0042c4f7 81e2ff000000
        and edx, 0ffh
        //0042c4fd 85d2
        test edx, edx
        //0042c4ff 7415
        je reftex_42c516
        //0042c501 8b1514139300
        push eax
        mov eax,dword ptr [reftexVehiclesCell]
        mov edx, dword ptr [eax + 08h]
        pop eax
        //0042c507 8b0cb2
        mov ecx, dword ptr [edx + esi*4]
        //0042c50a 8b11
        mov edx, dword ptr [ecx]
        //0042c50c 680000803f
        push 03f800000h
        //0042c511 ff5260
        call dword ptr [edx + 060h]
        //0042c514 eb13
        jmp reftex_42c529
        reftex_42c516:
        //0042c516 8b1514139300
        push eax
        mov eax,dword ptr [reftexVehiclesCell]
        mov edx, dword ptr [eax + 08h]
        pop eax
        //0042c51c 8b0cb2
        mov ecx, dword ptr [edx + esi*4]
        //0042c51f 8b11
        mov edx, dword ptr [ecx]
        //0042c521 680000803f
        push 03f800000h
        //0042c526 ff525c
        call dword ptr [edx + 05ch]
        reftex_42c529:
        //0042c529 e8be122200
        call EngineEndRenderCall0064d7ec
        //0042c52e e9c8f6ffff
        jmp reftex_42bbfb
        reftex_42c533:
        //0042c533 dddb
        fstp st(3)
        //0042c535 ddd8
        fstp st(0)
        //0042c537 ddd8
        fstp st(0)
        //0042c539 ddd8
        fstp st(0)
        //0042c53b 33d2
        xor edx, edx
        //0042c53d 33c9
        xor ecx, ecx
        //0042c53f 899424c0010000
        mov dword ptr [esp + 01c0h], edx
        //0042c546 33d2
        xor edx, edx
        //0042c548 898c24bc010000
        mov dword ptr [esp + 01bch], ecx
        //0042c54f 899424b8010000
        mov dword ptr [esp + 01b8h], edx
        //0042c556 e917f9ffff
        jmp reftex_42be72
        reftex_42c55b:
        //0042c55b c78424480100000000c842
        mov dword ptr [esp + 0148h], 042c80000h
        //0042c566 8dac2448010000
        lea ebp, [esp + 0148h]
        //0042c56d 8d8424dc010000
        lea eax, [esp + 01dch]
        //0042c574 50
        push eax
        //0042c575 55
        push ebp
        //0042c576 8d8c24cc010000
        lea ecx, [esp + 01cch]
        //0042c57d 8d942484010000
        lea edx, [esp + 0184h]
        //0042c584 e8bfb60300
        call reftexTraceGround
        //0042c589 0fb6c0
        movzx eax, al
        //0042c58c 85c0
        test eax, eax
        //0042c58e 7515
        jne reftex_42c5a5
        //0042c590 a114139300
        push edx
        mov edx,dword ptr [reftexVehiclesCell]
        mov eax, dword ptr [edx + 08h]
        pop edx
        //0042c595 8b04b0
        mov eax, dword ptr [eax + esi*4]
        //0042c598 05ec010000
        add eax, 01ech
        //0042c59d 8b5004
        mov edx, dword ptr [eax + 4]
        //0042c5a0 e982f7ffff
        jmp reftex_42bd27
        reftex_42c5a5:
        //0042c5a5 d9842448010000
        fld dword ptr [esp + 0148h]
        //0042c5ac 8b0d84089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        mov ecx, dword ptr [eax + 04h]
        pop eax
        //0042c5b2 8d5101
        lea edx, [ecx + 1]
        //0042c5b5 d984247c010000
        fld dword ptr [esp + 017ch]
        //0042c5bc d8c9
        fmul st(0), st(1)
        //0042c5be a180089300
        push edx
        mov edx,dword ptr [reftexPlanePointsCell]
        mov eax, dword ptr [edx + 00h]
        pop edx
        //0042c5c3 d9842480010000
        fld dword ptr [esp + 0180h]
        //0042c5ca d8ca
        fmul st(0), st(2)
        //0042c5cc 3bd0
        cmp edx, eax
        //0042c5ce d9842484010000
        fld dword ptr [esp + 0184h]
        //0042c5d5 decb
        fmulp st(3), st(0)
        //0042c5d7 d9c9
        fxch st(1)
        //0042c5d9 d88424c4010000
        fadd dword ptr [esp + 01c4h]
        //0042c5e0 d9c9
        fxch st(1)
        //0042c5e2 d88424c8010000
        fadd dword ptr [esp + 01c8h]
        //0042c5e9 d9ca
        fxch st(2)
        //0042c5eb d88424cc010000
        fadd dword ptr [esp + 01cch]
        //0042c5f2 d9c9
        fxch st(1)
        //0042c5f4 d95c244c
        fstp dword ptr [esp + 04ch]
        //0042c5f8 d9c9
        fxch st(1)
        //0042c5fa d95c2450
        fstp dword ptr [esp + 050h]
        //0042c5fe d95c2454
        fstp dword ptr [esp + 054h]
        //0042c602 7f45
        jg reftex_42c649
        //0042c604 03c9
        add ecx, ecx
        //0042c606 03c9
        add ecx, ecx
        //0042c608 8d0409
        lea eax, [ecx + ecx]
        //0042c60b 03c1
        add eax, ecx
        //0042c60d 030588089300
        push edx
        mov edx,dword ptr [reftexPlanePointsCell]
        add eax, dword ptr [edx + 08h]
        pop edx
        //0042c613 8b54244c
        mov edx, dword ptr [esp + 04ch]
        //0042c617 8b6c2450
        mov ebp, dword ptr [esp + 050h]
        //0042c61b 8910
        mov dword ptr [eax], edx
        //0042c61d 8b542454
        mov edx, dword ptr [esp + 054h]
        //0042c621 896804
        mov dword ptr [eax + 4], ebp
        //0042c624 895008
        mov dword ptr [eax + 8], edx
        //0042c627 8b1584089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        mov edx, dword ptr [eax + 04h]
        pop eax
        //0042c62d 42
        inc edx
        //0042c62e 891584089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        mov dword ptr [eax + 04h], edx
        pop eax
        //0042c634 a114139300
        push edx
        mov edx,dword ptr [reftexVehiclesCell]
        mov eax, dword ptr [edx + 08h]
        pop edx
        //0042c639 8b04b0
        mov eax, dword ptr [eax + esi*4]
        //0042c63c 05ec010000
        add eax, 01ech
        //0042c641 8b5004
        mov edx, dword ptr [eax + 4]
        //0042c644 e9def6ffff
        jmp reftex_42bd27
        reftex_42c649:
        //0042c649 7e1a
        jle reftex_42c665
        //0042c64b 83c108
        add ecx, 8
        //0042c64e b801000080
        mov eax, 080000001h
        //0042c653 f7e9
        imul ecx
        //0042c655 03d1
        add edx, ecx
        //0042c657 c1fa02
        sar edx, 2
        //0042c65a c1f91f
        sar ecx, 01fh
        //0042c65d 2bd1
        sub edx, ecx
        //0042c65f 03d2
        add edx, edx
        //0042c661 03d2
        add edx, edx
        //0042c663 03d2
        add edx, edx
        reftex_42c665:
        //0042c665 8b0d8c089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        mov ecx, dword ptr [eax + 0ch]
        pop eax
        //0042c66b 03d2
        add edx, edx
        //0042c66d 03d2
        add edx, edx
        //0042c66f 894c2410
        mov dword ptr [esp + 010h], ecx
        //0042c673 8d0412
        lea eax, [edx + edx]
        //0042c676 03c2
        add eax, edx
        //0042c678 8b11
        mov edx, dword ptr [ecx]
        //0042c67a 50
        push eax
        //0042c67b ff3588089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        mov eax, dword ptr [eax + 08h]
        xchg eax,dword ptr [esp]
        //0042c681 ff5220
        call dword ptr [edx + 020h]
        //0042c684 8be8
        mov ebp, eax
        //0042c686 8b4c2410
        mov ecx, dword ptr [esp + 010h]
        //0042c68a 8b11
        mov edx, dword ptr [ecx]
        //0042c68c 55
        push ebp
        //0042c68d ff5208
        call dword ptr [edx + 8]
        //0042c690 8bd0
        mov edx, eax
        //0042c692 85ed
        test ebp, ebp
        //0042c694 745b
        je reftex_42c6f1
        //0042c696 b8abaaaaaa
        mov eax, 0aaaaaaabh
        //0042c69b f7e2
        mul edx
        //0042c69d c1ea03
        shr edx, 3
        //0042c6a0 a184089300
        push edx
        mov edx,dword ptr [reftexPlanePointsCell]
        mov eax, dword ptr [edx + 04h]
        pop edx
        //0042c6a5 891580089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        mov dword ptr [eax + 00h], edx
        pop eax
        //0042c6ab 892d88089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        mov dword ptr [eax + 08h], ebp
        pop eax
        //0042c6b1 03c0
        add eax, eax
        //0042c6b3 03c0
        add eax, eax
        //0042c6b5 8d1400
        lea edx, [eax + eax]
        //0042c6b8 03d0
        add edx, eax
        //0042c6ba 03ea
        add ebp, edx
        //0042c6bc 8b54244c
        mov edx, dword ptr [esp + 04ch]
        //0042c6c0 895500
        mov dword ptr [ebp], edx
        //0042c6c3 8b542450
        mov edx, dword ptr [esp + 050h]
        //0042c6c7 895504
        mov dword ptr [ebp + 4], edx
        //0042c6ca 8b542454
        mov edx, dword ptr [esp + 054h]
        //0042c6ce 895508
        mov dword ptr [ebp + 8], edx
        //0042c6d1 a184089300
        push edx
        mov edx,dword ptr [reftexPlanePointsCell]
        mov eax, dword ptr [edx + 04h]
        pop edx
        //0042c6d6 40
        inc eax
        //0042c6d7 a384089300
        push edx
        mov edx,dword ptr [reftexPlanePointsCell]
        mov dword ptr [edx + 04h], eax
        pop edx
        //0042c6dc a114139300
        push edx
        mov edx,dword ptr [reftexVehiclesCell]
        mov eax, dword ptr [edx + 08h]
        pop edx
        //0042c6e1 8b04b0
        mov eax, dword ptr [eax + esi*4]
        //0042c6e4 05ec010000
        add eax, 01ech
        //0042c6e9 8b5004
        mov edx, dword ptr [eax + 4]
        //0042c6ec e936f6ffff
        jmp reftex_42bd27
        reftex_42c6f1:
        //0042c6f1 8d44244c
        lea eax, [esp + 04ch]
        //0042c6f5 b988089300
        mov ecx,dword ptr [reftexPlanePointsCell]
        lea ecx,[ecx+08h]
        //0042c6fa ba80089300
        mov edx,dword ptr [reftexPlanePointsCell]
        lea edx,[edx+00h]
        //0042c6ff 6a08
        push 8
        //0042c701 50
        push eax
        //0042c702 6a0c
        push 0ch
        //0042c704 6a01
        push 1
        //0042c706 ff3584089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        mov eax, dword ptr [eax + 04h]
        xchg eax,dword ptr [esp]
        //0042c70c ff358c089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        mov eax, dword ptr [eax + 0ch]
        xchg eax,dword ptr [esp]
        //0042c712 6884089300
        push eax
        mov eax,dword ptr [reftexPlanePointsCell]
        lea eax,[eax+04h]
        xchg eax,dword ptr [esp]
        //0042c717 e854a63600
        call insertArray
        //0042c71c a114139300
        push edx
        mov edx,dword ptr [reftexVehiclesCell]
        mov eax, dword ptr [edx + 08h]
        pop edx
        //0042c721 8b04b0
        mov eax, dword ptr [eax + esi*4]
        //0042c724 05ec010000
        add eax, 01ech
        //0042c729 8b5004
        mov edx, dword ptr [eax + 4]
        //0042c72c e9f6f5ffff
        jmp reftex_42bd27
    }
}
