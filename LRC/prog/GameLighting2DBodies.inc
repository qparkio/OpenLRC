void lightingNative00421d80();
void lightingNative00421efc();
void lightingNative004221b0();
void lightingNative004231ec();
void lightingNative0042320c();
void lightingNative004235a0();
void lightingNative00423708();
void lightingNative00421f5c();
void lightingNative004220bc();
void lightingNative00421bb8();
void lightingNative00420b08();
void lightingNative00423fd0();
__declspec(align(8)) const unsigned char lightingData008f9858[8] = {0x0,0x0,0xc8,0x42,0x0,0x0,0x7f,0x43};
__declspec(align(8)) const unsigned char lightingData008f985c[8] = {0x0,0x0,0x7f,0x43,0x0,0x0,0x0,0x0};
__declspec(align(8)) const unsigned char lightingData008f9860[8] = {0x0,0x0,0x0,0x0,0xcd,0xcc,0x4c,0x3e};
__declspec(align(8)) const unsigned char lightingData0092a620[8] = {0x32,0x44,0x4c,0x4d,0x0,0x0,0x80,0x3f};
__declspec(align(8)) const unsigned char lightingData009bc520[1] = {0x0};
__declspec(align(8)) const unsigned char lightingData009bd62c[4] = {0x74,0x65,0x78,0x0};
__declspec(align(8)) const unsigned char lightingData009bf238[22] = {0x72,0x65,0x73,0x6f,0x75,0x72,0x63,0x65,0x73,0x2f,0x67,0x61,0x6d,0x65,0x2f,0x66,0x78,0x2e,0x63,0x66,0x67,0x0};
__declspec(align(8)) const unsigned char lightingData009bf250[10] = {0x70,0x72,0x6f,0x6a,0x65,0x63,0x74,0x6f,0x72,0x0};
__declspec(align(8)) const unsigned char lightingData009bf25c[18] = {0x70,0x72,0x6f,0x6a,0x65,0x63,0x74,0x6f,0x72,0x5f,0x74,0x65,0x78,0x74,0x75,0x72,0x65,0x0};
__declspec(align(8)) const unsigned char lightingData009bf270[29] = {0x2e,0x2e,0x2f,0x2e,0x2e,0x5c,0x4c,0x52,0x43,0x2f,0x70,0x72,0x6f,0x67,0x5c,0x70,0x72,0x6f,0x6a,0x65,0x63,0x74,0x6f,0x72,0x2e,0x63,0x70,0x70,0x0};
__declspec(align(8)) const unsigned char lightingData009bf290[16] = {0x70,0x72,0x6f,0x6a,0x65,0x63,0x74,0x6f,0x72,0x5f,0x70,0x6f,0x77,0x65,0x72,0x0};
__declspec(align(8)) const unsigned char lightingData009bf2a0[10] = {0x70,0x6f,0x77,0x65,0x72,0x5f,0x74,0x65,0x78,0x0};
__declspec(align(8)) const unsigned char lightingData009bf2ac[12] = {0x70,0x72,0x6f,0x6a,0x65,0x63,0x74,0x6f,0x72,0x5f,0x78,0x0};
__declspec(align(8)) const unsigned char lightingData009bf2b8[12] = {0x70,0x72,0x6f,0x6a,0x65,0x63,0x74,0x6f,0x72,0x5f,0x79,0x0};
__declspec(align(8)) const unsigned char lightingData009bf2c4[12] = {0x70,0x72,0x6f,0x6a,0x65,0x63,0x74,0x6f,0x72,0x5f,0x7a,0x0};
__declspec(align(8)) const unsigned char lightingData009bf2d0[15] = {0x70,0x72,0x6f,0x6a,0x65,0x63,0x74,0x6f,0x72,0x5f,0x74,0x79,0x70,0x65,0x0};
__declspec(align(8)) const unsigned char lightingData009bf2e0[12] = {0x70,0x72,0x6f,0x6a,0x65,0x63,0x74,0x6f,0x72,0x5f,0x6b,0x0};
__declspec(align(8)) const unsigned char lightingData009bf2ec[15] = {0x70,0x72,0x6f,0x6a,0x65,0x63,0x74,0x6f,0x72,0x5f,0x66,0x61,0x64,0x65,0x0};
__declspec(align(8)) const unsigned char lightingData009bf2fc[14] = {0x70,0x72,0x6f,0x6a,0x65,0x63,0x74,0x6f,0x72,0x5f,0x70,0x6f,0x73,0x0};
__declspec(align(8)) const unsigned char lightingData009bf524[11] = {0x6c,0x74,0x67,0x72,0x69,0x64,0x2e,0x6c,0x32,0x64,0x0};
__declspec(naked) void lightingNative00421d80() {
    __asm {
        //00421d80 55
        push ebp
        //00421d81 8bec
        mov ebp, esp
        //00421d83 6aff
        push -1
        //00421d85 689e568a00
        push offset lrcLightingHandler00421d80
        //00421d8a 64a100000000
        mov eax, dword ptr fs:[0]
        //00421d90 50
        push eax
        //00421d91 64892500000000
        mov dword ptr fs:[0], esp
        //00421d98 83ec2c
        sub esp, 02ch
        //00421d9b 8965f0
        mov dword ptr [ebp - 010h], esp
        //00421d9e 897ddc
        mov dword ptr [ebp - 024h], edi
        //00421da1 8975e0
        mov dword ptr [ebp - 020h], esi
        //00421da4 895de4
        mov dword ptr [ebp - 01ch], ebx
        //00421da7 894de8
        mov dword ptr [ebp - 018h], ecx
        //00421daa 894dc8
        mov dword ptr [ebp - 038h], ecx
        //00421dad c745fc00000000
        mov dword ptr [ebp - 4], 0
        //00421db4 8bc1
        mov eax, ecx
        //00421db6 8945d0
        mov dword ptr [ebp - 030h], eax
        //00421db9 c745fc01000000
        mov dword ptr [ebp - 4], 1
        //00421dc0 c745fc02000000
        mov dword ptr [ebp - 4], 2
        //00421dc7 c745fc03000000
        mov dword ptr [ebp - 4], 3
        //00421dce 8d90a0000000
        lea edx, [eax + 0a0h]
        //00421dd4 8955d8
        mov dword ptr [ebp - 028h], edx
        //00421dd7 c745fc04000000
        mov dword ptr [ebp - 4], 4
        //00421dde 33ff
        xor edi, edi
        //00421de0 8b5dd8
        mov ebx, dword ptr [ebp - 028h]
        //00421de3 8b4b04
        mov ecx, dword ptr [ebx + 4]
        //00421de6 85c9
        test ecx, ecx
        //00421de8 0f8e03010000
        jle lighting_421ef1
        //00421dee 8b4308
        mov eax, dword ptr [ebx + 8]
        lighting_421df1:
        //00421df1 8d143f
        lea edx, [edi + edi]
        //00421df4 03d2
        add edx, edx
        //00421df6 03d0
        add edx, eax
        //00421df8 833a00
        cmp dword ptr [edx], 0
        //00421dfb 743b
        je lighting_421e38
        //00421dfd 8b32
        mov esi, dword ptr [edx]
        //00421dff 8b4314
        mov eax, dword ptr [ebx + 014h]
        //00421e02 d1f8
        sar eax, 1
        //00421e04 8945ec
        mov dword ptr [ebp - 014h], eax
        //00421e07 83f801
        cmp eax, 1
        //00421e0a 0f84c4000000
        je lighting_421ed4
        //00421e10 33db
        xor ebx, ebx
        lighting_421e12:
        //00421e12 8b0c9e
        mov ecx, dword ptr [esi + ebx*4]
        //00421e15 85c9
        test ecx, ecx
        //00421e17 7409
        je lighting_421e22
        //00421e19 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00421e1c 50
        push eax
        //00421e1d e8da000000
        call lightingNative00421efc
        lighting_421e22:
        //00421e22 43
        inc ebx
        //00421e23 83fb04
        cmp ebx, 4
        //00421e26 7cea
        jl lighting_421e12
        lighting_421e28:
        //00421e28 8bce
        mov ecx, esi
        //00421e2a e8fd5a3800
        call lightingFreeAny
        //00421e2f 8b5dd8
        mov ebx, dword ptr [ebp - 028h]
        //00421e32 8b4b04
        mov ecx, dword ptr [ebx + 4]
        //00421e35 8b4308
        mov eax, dword ptr [ebx + 8]
        lighting_421e38:
        //00421e38 47
        inc edi
        //00421e39 3bf9
        cmp edi, ecx
        //00421e3b 7cb4
        jl lighting_421df1
        lighting_421e3d:
        //00421e3d 85c0
        test eax, eax
        //00421e3f 7409
        je lighting_421e4a
        //00421e41 8b4b0c
        mov ecx, dword ptr [ebx + 0ch]
        //00421e44 8b11
        mov edx, dword ptr [ecx]
        //00421e46 50
        push eax
        //00421e47 ff5224
        call dword ptr [edx + 024h]
        lighting_421e4a:
        //00421e4a 33c0
        xor eax, eax
        //00421e4c 894308
        mov dword ptr [ebx + 8], eax
        //00421e4f 894304
        mov dword ptr [ebx + 4], eax
        //00421e52 8903
        mov dword ptr [ebx], eax
        //00421e54 c745fc02000000
        mov dword ptr [ebp - 4], 2
        //00421e5b 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //00421e5e 8b5008
        mov edx, dword ptr [eax + 8]
        //00421e61 85d2
        test edx, edx
        //00421e63 7409
        je lighting_421e6e
        //00421e65 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //00421e68 8b01
        mov eax, dword ptr [ecx]
        //00421e6a 52
        push edx
        //00421e6b ff5024
        call dword ptr [eax + 024h]
        lighting_421e6e:
        //00421e6e c745fc01000000
        mov dword ptr [ebp - 4], 1
        //00421e75 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //00421e78 8b908c000000
        mov edx, dword ptr [eax + 08ch]
        //00421e7e 85d2
        test edx, edx
        //00421e80 740c
        je lighting_421e8e
        //00421e82 8b8890000000
        mov ecx, dword ptr [eax + 090h]
        //00421e88 8b19
        mov ebx, dword ptr [ecx]
        //00421e8a 52
        push edx
        //00421e8b ff5324
        call dword ptr [ebx + 024h]
        lighting_421e8e:
        //00421e8e c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //00421e95 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //00421e98 8b507c
        mov edx, dword ptr [eax + 07ch]
        //00421e9b 85d2
        test edx, edx
        //00421e9d 740c
        je lighting_421eab
        //00421e9f 8b8880000000
        mov ecx, dword ptr [eax + 080h]
        //00421ea5 8b19
        mov ebx, dword ptr [ecx]
        //00421ea7 52
        push edx
        //00421ea8 ff5324
        call dword ptr [ebx + 024h]
        lighting_421eab:
        //00421eab f6450801
        test byte ptr [ebp + 8], 1
        //00421eaf 7519
        jne lighting_421eca
        lighting_421eb1:
        //00421eb1 8b7ddc
        mov edi, dword ptr [ebp - 024h]
        //00421eb4 8b75e0
        mov esi, dword ptr [ebp - 020h]
        //00421eb7 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        //00421eba 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //00421ebd 64890d00000000
        mov dword ptr fs:[0], ecx
        //00421ec4 8be5
        mov esp, ebp
        //00421ec6 5d
        pop ebp
        //00421ec7 c20400
        ret 4
        lighting_421eca:
        //00421eca 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //00421ecd e85a5a3800
        call lightingFreeAny
        //00421ed2 ebdd
        jmp lighting_421eb1
        lighting_421ed4:
        //00421ed4 33db
        xor ebx, ebx
        lighting_421ed6:
        //00421ed6 8b0c9e
        mov ecx, dword ptr [esi + ebx*4]
        //00421ed9 85c9
        test ecx, ecx
        //00421edb 7409
        je lighting_421ee6
        //00421edd 7407
        je lighting_421ee6
        //00421edf 6a01
        push 1
        //00421ee1 e8ca020000
        call lightingNative004221b0
        lighting_421ee6:
        //00421ee6 43
        inc ebx
        //00421ee7 83fb04
        cmp ebx, 4
        //00421eea 7cea
        jl lighting_421ed6
        //00421eec e937ffffff
        jmp lighting_421e28
        lighting_421ef1:
        //00421ef1 8b4308
        mov eax, dword ptr [ebx + 8]
        //00421ef4 e944ffffff
        jmp lighting_421e3d
    }
}
__declspec(naked) void lightingNative00421efc() {
    __asm {
        //00421efc 56
        push esi
        //00421efd 53
        push ebx
        //00421efe 56
        push esi
        //00421eff 8bc1
        mov eax, ecx
        //00421f01 8b4c2410
        mov ecx, dword ptr [esp + 010h]
        //00421f05 d1f9
        sar ecx, 1
        //00421f07 83f901
        cmp ecx, 1
        //00421f0a 7430
        je lighting_421f3c
        //00421f0c 33d2
        xor edx, edx
        //00421f0e 8bda
        mov ebx, edx
        //00421f10 8bf1
        mov esi, ecx
        //00421f12 893c24
        mov dword ptr [esp], edi
        //00421f15 8bf8
        mov edi, eax
        lighting_421f17:
        //00421f17 8b0c9f
        mov ecx, dword ptr [edi + ebx*4]
        //00421f1a 43
        inc ebx
        //00421f1b 85c9
        test ecx, ecx
        //00421f1d 7406
        je lighting_421f25
        //00421f1f 56
        push esi
        //00421f20 e8d7ffffff
        call lightingNative00421efc
        lighting_421f25:
        //00421f25 83fb04
        cmp ebx, 4
        //00421f28 7ced
        jl lighting_421f17
        //00421f2a 8bc7
        mov eax, edi
        //00421f2c 8b3c24
        mov edi, dword ptr [esp]
        lighting_421f2f:
        //00421f2f 8bc8
        mov ecx, eax
        //00421f31 e8f6593800
        call lightingFreeAny
        //00421f36 59
        pop ecx
        //00421f37 5b
        pop ebx
        //00421f38 5e
        pop esi
        //00421f39 c20400
        ret 4
        lighting_421f3c:
        //00421f3c 33d2
        xor edx, edx
        //00421f3e 8bf0
        mov esi, eax
        //00421f40 8bda
        mov ebx, edx
        lighting_421f42:
        //00421f42 8b0c9e
        mov ecx, dword ptr [esi + ebx*4]
        //00421f45 43
        inc ebx
        //00421f46 85c9
        test ecx, ecx
        //00421f48 7409
        je lighting_421f53
        //00421f4a 7407
        je lighting_421f53
        //00421f4c 6a01
        push 1
        //00421f4e e85d020000
        call lightingNative004221b0
        lighting_421f53:
        //00421f53 83fb04
        cmp ebx, 4
        //00421f56 7cea
        jl lighting_421f42
        //00421f58 8bc6
        mov eax, esi
        //00421f5a ebd3
        jmp lighting_421f2f
    }
}
__declspec(naked) void lightingNative004221b0() {
    __asm {
        //004221b0 55
        push ebp
        //004221b1 8bec
        mov ebp, esp
        //004221b3 6aff
        push -1
        //004221b5 682c578a00
        push offset lrcLightingHandler004221b0
        //004221ba 64a100000000
        mov eax, dword ptr fs:[0]
        //004221c0 50
        push eax
        //004221c1 64892500000000
        mov dword ptr fs:[0], esp
        //004221c8 83ec18
        sub esp, 018h
        //004221cb 8965f0
        mov dword ptr [ebp - 010h], esp
        //004221ce 897de0
        mov dword ptr [ebp - 020h], edi
        //004221d1 8975e4
        mov dword ptr [ebp - 01ch], esi
        //004221d4 895de8
        mov dword ptr [ebp - 018h], ebx
        //004221d7 894dec
        mov dword ptr [ebp - 014h], ecx
        //004221da 894ddc
        mov dword ptr [ebp - 024h], ecx
        //004221dd c745fc00000000
        mov dword ptr [ebp - 4], 0
        //004221e4 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //004221eb 8bc1
        mov eax, ecx
        //004221ed 8b5008
        mov edx, dword ptr [eax + 8]
        //004221f0 85d2
        test edx, edx
        //004221f2 7409
        je lighting_4221fd
        //004221f4 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //004221f7 8b19
        mov ebx, dword ptr [ecx]
        //004221f9 52
        push edx
        //004221fa ff5324
        call dword ptr [ebx + 024h]
        lighting_4221fd:
        //004221fd f6450801
        test byte ptr [ebp + 8], 1
        //00422201 7513
        jne lighting_422216
        lighting_422203:
        //00422203 8b5de8
        mov ebx, dword ptr [ebp - 018h]
        //00422206 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //00422209 64890d00000000
        mov dword ptr fs:[0], ecx
        //00422210 8be5
        mov esp, ebp
        //00422212 5d
        pop ebp
        //00422213 c20400
        ret 4
        lighting_422216:
        //00422216 8b4dec
        mov ecx, dword ptr [ebp - 014h]
        //00422219 e80e573800
        call lightingFreeAny
        //0042221e ebe3
        jmp lighting_422203
    }
}
__declspec(naked) void lightingNative004231ec() {
    __asm {
        //004231ec 8b0da0069300
        push eax
        mov eax, dword ptr [lightingOwnerCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //004231f2 85c9
        test ecx, ecx
        //004231f4 7413
        je lighting_423209
        //004231f6 7407
        je lighting_4231ff
        //004231f8 6a01
        push 1
        //004231fa e881ebffff
        call lightingNative00421d80
        lighting_4231ff:
        //004231ff c705a006930000000000
        push eax
        mov eax, dword ptr [lightingOwnerCell]
        mov dword ptr [eax + 00h], 0
        pop eax
        lighting_423209:
        //00423209 c3
        ret
    }
}
__declspec(naked) void lightingNative0042320c() {
    __asm {
        //0042320c 81ecbc000000
        sub esp, 0bch
        //00423212 8b0da0069300
        push eax
        mov eax, dword ptr [lightingOwnerCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //00423218 85c9
        test ecx, ecx
        //0042321a 0f8429030000
        je lighting_423549
        //00423220 0fb605a4069300
        push edx
        mov edx, dword ptr [lightingEnabledCell]
        movzx eax, byte ptr [edx + 00h]
        pop edx
        //00423227 85c0
        test eax, eax
        //00423229 0f841a030000
        je lighting_423549
        //0042322f 33d2
        xor edx, edx
        //00423231 83797800
        cmp dword ptr [ecx + 078h], 0
        //00423235 0f8e0e030000
        jle lighting_423549
        //0042323b 895c241c
        mov dword ptr [esp + 01ch], ebx
        //0042323f 89742420
        mov dword ptr [esp + 020h], esi
        //00423243 897c2424
        mov dword ptr [esp + 024h], edi
        //00423247 896c2428
        mov dword ptr [esp + 028h], ebp
        lighting_42324b:
        //0042324b 8b717c
        mov esi, dword ptr [ecx + 07ch]
        //0042324e 8d1c12
        lea ebx, [edx + edx]
        //00423251 03db
        add ebx, ebx
        //00423253 2bda
        sub ebx, edx
        //00423255 8d2c1b
        lea ebp, [ebx + ebx]
        //00423258 03ed
        add ebp, ebp
        //0042325a 03ed
        add ebp, ebp
        //0042325c 2beb
        sub ebp, ebx
        //0042325e 03ed
        add ebp, ebp
        //00423260 8d7c2d00
        lea edi, [ebp + ebp]
        //00423264 03ff
        add edi, edi
        //00423266 03ff
        add edi, edi
        //00423268 03f7
        add esi, edi
        //0042326a d905c0999700
        push eax
        mov eax, dword ptr [lightingCameraCell]
        fld dword ptr [eax + 00h]
        pop eax
        //00423270 d826
        fsub dword ptr [esi]
        //00423272 d8c8
        fmul st(0), st(0)
        //00423274 d905c4999700
        push eax
        mov eax, dword ptr [lightingCameraCell]
        fld dword ptr [eax + 04h]
        pop eax
        //0042327a d86604
        fsub dword ptr [esi + 4]
        //0042327d d905c8999700
        push eax
        mov eax, dword ptr [lightingCameraCell]
        fld dword ptr [eax + 08h]
        pop eax
        //00423283 d9c9
        fxch st(1)
        //00423285 d8c8
        fmul st(0), st(0)
        //00423287 dec2
        faddp st(2), st(0)
        //00423289 d86608
        fsub dword ptr [esi + 8]
        //0042328c d8c8
        fmul st(0), st(0)
        //0042328e dec1
        faddp st(1), st(0)
        //00423290 d81d58988f00
        fcomp dword ptr [lightingData008f9858]
        //00423296 dfe0
        fnstsw ax
        //00423298 9e
        sahf
        //00423299 0f8390020000
        jae lighting_42352f
        //0042329f 33c0
        xor eax, eax
        //004232a1 33db
        xor ebx, ebx
        //004232a3 897c242c
        mov dword ptr [esp + 02ch], edi
        //004232a7 896c2430
        mov dword ptr [esp + 030h], ebp
        //004232ab 89542418
        mov dword ptr [esp + 018h], edx
        //004232af 8be8
        mov ebp, eax
        //004232b1 894c2434
        mov dword ptr [esp + 034h], ecx
        //004232b5 eb0b
        jmp lighting_4232c2
        lighting_4232b7:
        //004232b7 8b542434
        mov edx, dword ptr [esp + 034h]
        //004232bb 8b727c
        mov esi, dword ptr [edx + 07ch]
        //004232be 0374242c
        add esi, dword ptr [esp + 02ch]
        lighting_4232c2:
        //004232c2 895c2438
        mov dword ptr [esp + 038h], ebx
        //004232c6 8b7c1e0c
        mov edi, dword ptr [esi + ebx + 0ch]
        //004232ca b9ff000000
        mov ecx, 0ffh
        //004232cf d9441e0c
        fld dword ptr [esi + ebx + 0ch]
        //004232d3 897c2440
        mov dword ptr [esp + 040h], edi
        //004232d7 8b541e10
        mov edx, dword ptr [esi + ebx + 010h]
        //004232db d9441e10
        fld dword ptr [esi + ebx + 010h]
        //004232df 89542444
        mov dword ptr [esp + 044h], edx
        //004232e3 8b541e14
        mov edx, dword ptr [esi + ebx + 014h]
        //004232e7 d9441e14
        fld dword ptr [esi + ebx + 014h]
        //004232eb 89542448
        mov dword ptr [esp + 048h], edx
        //004232ef 8b541e18
        mov edx, dword ptr [esi + ebx + 018h]
        //004232f3 8954244c
        mov dword ptr [esp + 04ch], edx
        //004232f7 8b541e1c
        mov edx, dword ptr [esi + ebx + 01ch]
        //004232fb 89542450
        mov dword ptr [esp + 050h], edx
        //004232ff 8b541e20
        mov edx, dword ptr [esi + ebx + 020h]
        //00423303 89542454
        mov dword ptr [esp + 054h], edx
        //00423307 8b541e24
        mov edx, dword ptr [esi + ebx + 024h]
        //0042330b 89542458
        mov dword ptr [esp + 058h], edx
        //0042330f 8b541e28
        mov edx, dword ptr [esi + ebx + 028h]
        //00423313 8954245c
        mov dword ptr [esp + 05ch], edx
        //00423317 8b541e2c
        mov edx, dword ptr [esi + ebx + 02ch]
        //0042331b 89542460
        mov dword ptr [esp + 060h], edx
        //0042331f 8b541e30
        mov edx, dword ptr [esi + ebx + 030h]
        //00423323 89542464
        mov dword ptr [esp + 064h], edx
        //00423327 8b541e34
        mov edx, dword ptr [esi + ebx + 034h]
        //0042332b 89542468
        mov dword ptr [esp + 068h], edx
        //0042332f 8b541e38
        mov edx, dword ptr [esi + ebx + 038h]
        //00423333 8954246c
        mov dword ptr [esp + 06ch], edx
        //00423337 8b541e3c
        mov edx, dword ptr [esi + ebx + 03ch]
        //0042333b 89542470
        mov dword ptr [esp + 070h], edx
        //0042333f 8b541e40
        mov edx, dword ptr [esi + ebx + 040h]
        //00423343 89542474
        mov dword ptr [esp + 074h], edx
        //00423347 8b541e44
        mov edx, dword ptr [esi + ebx + 044h]
        //0042334b 89542478
        mov dword ptr [esp + 078h], edx
        //0042334f 8b541e48
        mov edx, dword ptr [esi + ebx + 048h]
        //00423353 8954247c
        mov dword ptr [esp + 07ch], edx
        //00423357 8b541e4c
        mov edx, dword ptr [esi + ebx + 04ch]
        //0042335b 89942480000000
        mov dword ptr [esp + 080h], edx
        //00423362 8b541e50
        mov edx, dword ptr [esi + ebx + 050h]
        //00423366 89942484000000
        mov dword ptr [esp + 084h], edx
        //0042336d 8b541e54
        mov edx, dword ptr [esi + ebx + 054h]
        //00423371 89942488000000
        mov dword ptr [esp + 088h], edx
        //00423378 8b541e58
        mov edx, dword ptr [esi + ebx + 058h]
        //0042337c 8994248c000000
        mov dword ptr [esp + 08ch], edx
        //00423383 8b541e5c
        mov edx, dword ptr [esi + ebx + 05ch]
        //00423387 89942490000000
        mov dword ptr [esp + 090h], edx
        //0042338e 8b541e60
        mov edx, dword ptr [esi + ebx + 060h]
        //00423392 89942494000000
        mov dword ptr [esp + 094h], edx
        //00423399 8b541e64
        mov edx, dword ptr [esi + ebx + 064h]
        //0042339d 89942498000000
        mov dword ptr [esp + 098h], edx
        //004233a4 8b541e68
        mov edx, dword ptr [esi + ebx + 068h]
        //004233a8 8994249c000000
        mov dword ptr [esp + 09ch], edx
        //004233af 8b541e6c
        mov edx, dword ptr [esi + ebx + 06ch]
        //004233b3 899424a0000000
        mov dword ptr [esp + 0a0h], edx
        //004233ba 8b541e70
        mov edx, dword ptr [esi + ebx + 070h]
        //004233be 899424a4000000
        mov dword ptr [esp + 0a4h], edx
        //004233c5 8b741e74
        mov esi, dword ptr [esi + ebx + 074h]
        //004233c9 baff000000
        mov edx, 0ffh
        //004233ce 89b424a8000000
        mov dword ptr [esp + 0a8h], esi
        //004233d5 d9055c988f00
        fld dword ptr [lightingData008f985c]
        //004233db dccb
        fmul st(3), st(0)
        //004233dd dcca
        fmul st(2), st(0)
        //004233df d9cb
        fxch st(3)
        //004233e1 d93c24
        fnstcw word ptr [esp]
        //004233e4 0fb70424
        movzx eax, word ptr [esp]
        //004233e8 0d000c0000
        or eax, 0c00h
        //004233ed 89442408
        mov dword ptr [esp + 8], eax
        //004233f1 d96c2408
        fldcw word ptr [esp + 8]
        //004233f5 db5c2410
        fistp dword ptr [esp + 010h]
        //004233f9 d92c24
        fldcw word ptr [esp]
        //004233fc 8b5c2410
        mov ebx, dword ptr [esp + 010h]
        //00423400 81fbff000000
        cmp ebx, 0ffh
        //00423406 7e02
        jle lighting_42340a
        //00423408 8bda
        mov ebx, edx
        lighting_42340a:
        //0042340a 33d2
        xor edx, edx
        //0042340c 85db
        test ebx, ebx
        //0042340e 7f02
        jg lighting_423412
        //00423410 8bda
        mov ebx, edx
        lighting_423412:
        //00423412 deca
        fmulp st(2), st(0)
        //00423414 d93c24
        fnstcw word ptr [esp]
        //00423417 0fb70424
        movzx eax, word ptr [esp]
        //0042341b 0d000c0000
        or eax, 0c00h
        //00423420 89442408
        mov dword ptr [esp + 8], eax
        //00423424 d96c2408
        fldcw word ptr [esp + 8]
        //00423428 db5c2410
        fistp dword ptr [esp + 010h]
        //0042342c d92c24
        fldcw word ptr [esp]
        //0042342f 8b542410
        mov edx, dword ptr [esp + 010h]
        //00423433 81faff000000
        cmp edx, 0ffh
        //00423439 7e02
        jle lighting_42343d
        //0042343b 8bd1
        mov edx, ecx
        lighting_42343d:
        //0042343d 85d2
        test edx, edx
        //0042343f b900000000
        mov ecx, 0
        //00423444 7f02
        jg lighting_423448
        //00423446 8bd1
        mov edx, ecx
        lighting_423448:
        //00423448 8954243c
        mov dword ptr [esp + 03ch], edx
        //0042344c baff000000
        mov edx, 0ffh
        //00423451 d93c24
        fnstcw word ptr [esp]
        //00423454 0fb70424
        movzx eax, word ptr [esp]
        //00423458 0d000c0000
        or eax, 0c00h
        //0042345d 89442408
        mov dword ptr [esp + 8], eax
        //00423461 d96c2408
        fldcw word ptr [esp + 8]
        //00423465 db5c2410
        fistp dword ptr [esp + 010h]
        //00423469 d92c24
        fldcw word ptr [esp]
        //0042346c 8b442410
        mov eax, dword ptr [esp + 010h]
        //00423470 3dff000000
        cmp eax, 0ffh
        //00423475 7e02
        jle lighting_423479
        //00423477 8bc2
        mov eax, edx
        lighting_423479:
        //00423479 85c0
        test eax, eax
        //0042347b ba00000000
        mov edx, 0
        //00423480 7f02
        jg lighting_423484
        //00423482 8bc2
        mov eax, edx
        lighting_423484:
        //00423484 8b542434
        mov edx, dword ptr [esp + 034h]
        //00423488 8b4a7c
        mov ecx, dword ptr [edx + 07ch]
        //0042348b d984aa94000000
        fld dword ptr [edx + ebp*4 + 094h]
        //00423492 8b542430
        mov edx, dword ptr [esp + 030h]
        //00423496 d90560988f00
        fld dword ptr [lightingData008f9860]
        //0042349c d904d1
        fld dword ptr [ecx + edx*8]
        //0042349f d8c1
        fadd st(0), st(1)
        //004234a1 d9ca
        fxch st(2)
        //004234a3 d844d104
        fadd dword ptr [ecx + edx*8 + 4]
        //004234a7 d944d108
        fld dword ptr [ecx + edx*8 + 8]
        //004234ab dec2
        faddp st(2), st(0)
        //004234ad 8b54243c
        mov edx, dword ptr [esp + 03ch]
        //004234b1 d9ca
        fxch st(2)
        //004234b3 d99c24ac000000
        fstp dword ptr [esp + 0ach]
        //004234ba b901000000
        mov ecx, 1
        //004234bf d9c9
        fxch st(1)
        //004234c1 d99c24b0000000
        fstp dword ptr [esp + 0b0h]
        //004234c8 d99c24b4000000
        fstp dword ptr [esp + 0b4h]
        //004234cf 888424b8000000
        mov byte ptr [esp + 0b8h], al
        //004234d6 889424b9000000
        mov byte ptr [esp + 0b9h], dl
        //004234dd 889c24ba000000
        mov byte ptr [esp + 0bah], bl
        //004234e4 baff000000
        mov edx, 0ffh
        //004234e9 889424bb000000
        mov byte ptr [esp + 0bbh], dl
        //004234f0 ffb424b8000000
        push dword ptr [esp + 0b8h]
        //004234f7 68cdcc4c3e
        push 03e4ccccdh
        //004234fc ffb424bc000000
        push dword ptr [esp + 0bch]
        //00423503 ffb424bc000000
        push dword ptr [esp + 0bch]
        //0042350a ffb424bc000000
        push dword ptr [esp + 0bch]
        //00423511 8b5c244c
        mov ebx, dword ptr [esp + 04ch]
        //00423515 e856b62500
        call EngineDrawDebugSphere0067eb70
        //0042351a 83c36c
        add ebx, 06ch
        //0042351d 45
        inc ebp
        //0042351e 83fd03
        cmp ebp, 3
        //00423521 0f8c90fdffff
        jl lighting_4232b7
        //00423527 8b542418
        mov edx, dword ptr [esp + 018h]
        //0042352b 8b4c2434
        mov ecx, dword ptr [esp + 034h]
        lighting_42352f:
        //0042352f 42
        inc edx
        //00423530 3b5178
        cmp edx, dword ptr [ecx + 078h]
        //00423533 0f8c12fdffff
        jl lighting_42324b
        //00423539 8b5c241c
        mov ebx, dword ptr [esp + 01ch]
        //0042353d 8b742420
        mov esi, dword ptr [esp + 020h]
        //00423541 8b7c2424
        mov edi, dword ptr [esp + 024h]
        //00423545 8b6c2428
        mov ebp, dword ptr [esp + 028h]
        lighting_423549:
        //00423549 81c4bc000000
        add esp, 0bch
        //0042354f c3
        ret
    }
}
__declspec(naked) void lightingNative004235a0() {
    __asm {
        //004235a0 55
        push ebp
        //004235a1 8bec
        mov ebp, esp
        //004235a3 6aff
        push -1
        //004235a5 6874578a00
        push offset lrcLightingHandler004235a0
        //004235aa 64a100000000
        mov eax, dword ptr fs:[0]
        //004235b0 50
        push eax
        //004235b1 64892500000000
        mov dword ptr fs:[0], esp
        //004235b8 83ec28
        sub esp, 028h
        //004235bb 8965f0
        mov dword ptr [ebp - 010h], esp
        //004235be 897dd8
        mov dword ptr [ebp - 028h], edi
        //004235c1 8975dc
        mov dword ptr [ebp - 024h], esi
        //004235c4 895de0
        mov dword ptr [ebp - 020h], ebx
        //004235c7 894dec
        mov dword ptr [ebp - 014h], ecx
        //004235ca 8b4510
        mov eax, dword ptr [ebp + 010h]
        //004235cd d1f8
        sar eax, 1
        //004235cf 83f801
        cmp eax, 1
        //004235d2 8945e8
        mov dword ptr [ebp - 018h], eax
        //004235d5 0f84cc000000
        je lighting_4236a7
        //004235db 8b4508
        mov eax, dword ptr [ebp + 8]
        //004235de 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //004235e1 85c2
        test edx, eax
        //004235e3 7407
        je lighting_4235ec
        //004235e5 b901000000
        mov ecx, 1
        //004235ea eb02
        jmp lighting_4235ee
        lighting_4235ec:
        //004235ec 33c9
        xor ecx, ecx
        lighting_4235ee:
        //004235ee 8b550c
        mov edx, dword ptr [ebp + 0ch]
        //004235f1 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //004235f4 85c2
        test edx, eax
        //004235f6 740a
        je lighting_423602
        //004235f8 b801000000
        mov eax, 1
        //004235fd 8945e4
        mov dword ptr [ebp - 01ch], eax
        //00423600 eb05
        jmp lighting_423607
        lighting_423602:
        //00423602 33c0
        xor eax, eax
        //00423604 8945e4
        mov dword ptr [ebp - 01ch], eax
        lighting_423607:
        //00423607 03c9
        add ecx, ecx
        //00423609 03c9
        add ecx, ecx
        //0042360b 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0042360e 03c1
        add eax, ecx
        //00423610 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //00423613 8945ec
        mov dword ptr [ebp - 014h], eax
        //00423616 8b04d0
        mov eax, dword ptr [eax + edx*8]
        //00423619 85c0
        test eax, eax
        //0042361b 7429
        je lighting_423646
        lighting_42361d:
        //0042361d 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //00423620 8b5d0c
        mov ebx, dword ptr [ebp + 0ch]
        //00423623 8b7508
        mov esi, dword ptr [ebp + 8]
        //00423626 52
        push edx
        //00423627 8bc8
        mov ecx, eax
        //00423629 53
        push ebx
        //0042362a 56
        push esi
        //0042362b e870ffffff
        call lightingNative004235a0
        //00423630 8b75dc
        mov esi, dword ptr [ebp - 024h]
        //00423633 8b5de0
        mov ebx, dword ptr [ebp - 020h]
        //00423636 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //00423639 64890d00000000
        mov dword ptr fs:[0], ecx
        //00423640 8be5
        mov esp, ebp
        //00423642 5d
        pop ebp
        //00423643 c20c00
        ret 0ch
        lighting_423646:
        //00423646 c745d400000000
        mov dword ptr [ebp - 02ch], 0
        //0042364d 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //00423653 8b01
        mov eax, dword ptr [ecx]
        //00423655 6a10
        push 010h
        //00423657 ff5010
        call lightingAllocateNode
        //0042365a 8945cc
        mov dword ptr [ebp - 034h], eax
        //0042365d c745d000000000
        mov dword ptr [ebp - 030h], 0
        //00423664 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0042366b 85c0
        test eax, eax
        //0042366d 7421
        je lighting_423690
        //0042366f ba01000000
        mov edx, 1
        //00423674 33db
        xor ebx, ebx
        //00423676 8955d4
        mov dword ptr [ebp - 02ch], edx
        //00423679 8955d0
        mov dword ptr [ebp - 030h], edx
        //0042367c 8918
        mov dword ptr [eax], ebx
        //0042367e 895804
        mov dword ptr [eax + 4], ebx
        //00423681 895808
        mov dword ptr [eax + 8], ebx
        //00423684 89580c
        mov dword ptr [eax + 0ch], ebx
        //00423687 c745d400000000
        mov dword ptr [ebp - 02ch], 0
        //0042368e eb02
        jmp lighting_423692
        lighting_423690:
        //00423690 33c0
        xor eax, eax
        lighting_423692:
        //00423692 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        //00423695 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //00423698 8904da
        mov dword ptr [edx + ebx*8], eax
        //0042369b c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //004236a2 e976ffffff
        jmp lighting_42361d
        lighting_4236a7:
        //004236a7 8b4508
        mov eax, dword ptr [ebp + 8]
        //004236aa 83e001
        and eax, 1
        //004236ad 8b5d0c
        mov ebx, dword ptr [ebp + 0ch]
        //004236b0 83e301
        and ebx, 1
        //004236b3 03c0
        add eax, eax
        //004236b5 03c0
        add eax, eax
        //004236b7 8bd1
        mov edx, ecx
        //004236b9 03d0
        add edx, eax
        //004236bb 8b04da
        mov eax, dword ptr [edx + ebx*8]
        //004236be 85c0
        test eax, eax
        //004236c0 8955ec
        mov dword ptr [ebp - 014h], edx
        //004236c3 7413
        je lighting_4236d8
        lighting_4236c5:
        //004236c5 8b5de0
        mov ebx, dword ptr [ebp - 020h]
        //004236c8 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //004236cb 64890d00000000
        mov dword ptr fs:[0], ecx
        //004236d2 8be5
        mov esp, ebp
        //004236d4 5d
        pop ebp
        //004236d5 c20c00
        ret 0ch
        lighting_4236d8:
        //004236d8 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //004236de 8b01
        mov eax, dword ptr [ecx]
        //004236e0 6a10
        push 010h
        //004236e2 ff5010
        call lightingAllocateNode
        //004236e5 85c0
        test eax, eax
        //004236e7 7415
        je lighting_4236fe
        //004236e9 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //004236ef 33d2
        xor edx, edx
        //004236f1 895008
        mov dword ptr [eax + 8], edx
        //004236f4 895004
        mov dword ptr [eax + 4], edx
        //004236f7 8910
        mov dword ptr [eax], edx
        //004236f9 89480c
        mov dword ptr [eax + 0ch], ecx
        //004236fc eb02
        jmp lighting_423700
        lighting_4236fe:
        //004236fe 33c0
        xor eax, eax
        lighting_423700:
        //00423700 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //00423703 8904da
        mov dword ptr [edx + ebx*8], eax
        //00423706 ebbd
        jmp lighting_4236c5
    }
}
__declspec(naked) void lightingNative00423708() {
    __asm {
        //00423708 55
        push ebp
        //00423709 8bec
        mov ebp, esp
        //0042370b 6aff
        push -1
        //0042370d 6820588a00
        push offset lrcLightingHandler00423708
        //00423712 64a100000000
        mov eax, dword ptr fs:[0]
        //00423718 50
        push eax
        //00423719 64892500000000
        mov dword ptr fs:[0], esp
        //00423720 81ec84000000
        sub esp, 084h
        //00423726 8965f0
        mov dword ptr [ebp - 010h], esp
        //00423729 897dc8
        mov dword ptr [ebp - 038h], edi
        //0042372c 8975cc
        mov dword ptr [ebp - 034h], esi
        //0042372f 895dd0
        mov dword ptr [ebp - 030h], ebx
        //00423732 894de8
        mov dword ptr [ebp - 018h], ecx
        //00423735 8b0da0069300
        push eax
        mov eax, dword ptr [lightingOwnerCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042373b 85c9
        test ecx, ecx
        //0042373d 7413
        je lighting_423752
        //0042373f 7407
        je lighting_423748
        //00423741 6a01
        push 1
        //00423743 e838e6ffff
        call lightingNative00421d80
        lighting_423748:
        //00423748 c705a006930000000000
        push eax
        mov eax, dword ptr [lightingOwnerCell]
        mov dword ptr [eax + 00h], 0
        pop eax
        lighting_423752:
        //00423752 c745c400000000
        mov dword ptr [ebp - 03ch], 0
        //00423759 8b0d386a9b00
        mov ecx, dword ptr [temporaryAllocator]
        //0042375f 8b01
        mov eax, dword ptr [ecx]
        //00423761 68d4000000
        push 0d4h
        //00423766 ff5010
        call lightingAllocateOwner
        //00423769 8945ec
        mov dword ptr [ebp - 014h], eax
        //0042376c 8945a0
        mov dword ptr [ebp - 060h], eax
        //0042376f c745b800000000
        mov dword ptr [ebp - 048h], 0
        //00423776 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0042377d 85c0
        test eax, eax
        //0042377f 0f849e010000
        je lighting_423923
        //00423785 b801000000
        mov eax, 1
        //0042378a 8b75ec
        mov esi, dword ptr [ebp - 014h]
        //0042378d 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //00423793 8945c4
        mov dword ptr [ebp - 03ch], eax
        //00423796 33d2
        xor edx, edx
        //00423798 8945b8
        mov dword ptr [ebp - 048h], eax
        //0042379b 8975c0
        mov dword ptr [ebp - 040h], esi
        //0042379e 89567c
        mov dword ptr [esi + 07ch], edx
        //004237a1 895678
        mov dword ptr [esi + 078h], edx
        //004237a4 895674
        mov dword ptr [esi + 074h], edx
        //004237a7 898e80000000
        mov dword ptr [esi + 080h], ecx
        //004237ad c745fc01000000
        mov dword ptr [ebp - 4], 1
        //004237b4 8b15306a9b00
        mov edx, dword ptr [scoreAllocator]
        //004237ba 33c0
        xor eax, eax
        //004237bc 8bce
        mov ecx, esi
        //004237be 89818c000000
        mov dword ptr [ecx + 08ch], eax
        //004237c4 898188000000
        mov dword ptr [ecx + 088h], eax
        //004237ca 898184000000
        mov dword ptr [ecx + 084h], eax
        //004237d0 899190000000
        mov dword ptr [ecx + 090h], edx
        //004237d6 c745fc02000000
        mov dword ptr [ebp - 4], 2
        //004237dd 8bc1
        mov eax, ecx
        //004237df 8d90a0000000
        lea edx, [eax + 0a0h]
        //004237e5 895598
        mov dword ptr [ebp - 068h], edx
        //004237e8 e857463800
        call lightingRequiredScoreAllocator
        //004237ed 8b4d98
        mov ecx, dword ptr [ebp - 068h]
        //004237f0 ba00000000
        mov edx, 0
        //004237f5 895108
        mov dword ptr [ecx + 8], edx
        //004237f8 895104
        mov dword ptr [ecx + 4], edx
        //004237fb 8911
        mov dword ptr [ecx], edx
        //004237fd 89410c
        mov dword ptr [ecx + 0ch], eax
        //00423800 c745fc03000000
        mov dword ptr [ebp - 4], 3
        //00423807 8b4598
        mov eax, dword ptr [ebp - 068h]
        //0042380a c7401001000000
        mov dword ptr [eax + 010h], 1
        //00423811 8b5598
        mov edx, dword ptr [ebp - 068h]
        //00423814 c7421402000000
        mov dword ptr [edx + 014h], 2
        //0042381b 8b4d98
        mov ecx, dword ptr [ebp - 068h]
        //0042381e 8b5910
        mov ebx, dword ptr [ecx + 010h]
        //00423821 83fb05
        cmp ebx, 5
        //00423824 894de4
        mov dword ptr [ebp - 01ch], ecx
        //00423827 745f
        je lighting_423888
        //00423829 33f6
        xor esi, esi
        //0042382b 8bc1
        mov eax, ecx
        //0042382d 8b5004
        mov edx, dword ptr [eax + 4]
        //00423830 85d2
        test edx, edx
        //00423832 0f8e1e020000
        jle lighting_423a56
        //00423838 8b4008
        mov eax, dword ptr [eax + 8]
        lighting_42383b:
        //0042383b 8b1cb0
        mov ebx, dword ptr [eax + esi*4]
        //0042383e 85db
        test ebx, ebx
        //00423840 743c
        je lighting_42387e
        //00423842 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //00423845 8b5014
        mov edx, dword ptr [eax + 014h]
        //00423848 d1fa
        sar edx, 1
        //0042384a 8955e0
        mov dword ptr [ebp - 020h], edx
        //0042384d 83fa01
        cmp edx, 1
        //00423850 0f84b2010000
        je lighting_423a08
        //00423856 33ff
        xor edi, edi
        lighting_423858:
        //00423858 8b0cbb
        mov ecx, dword ptr [ebx + edi*4]
        //0042385b 85c9
        test ecx, ecx
        //0042385d 7409
        je lighting_423868
        //0042385f 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //00423862 50
        push eax
        //00423863 e894e6ffff
        call lightingNative00421efc
        lighting_423868:
        //00423868 47
        inc edi
        //00423869 83ff04
        cmp edi, 4
        //0042386c 7cea
        jl lighting_423858
        lighting_42386e:
        //0042386e 8bcb
        mov ecx, ebx
        //00423870 e8b7403800
        call lightingFreeAny
        //00423875 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //00423878 8b5004
        mov edx, dword ptr [eax + 4]
        //0042387b 8b4008
        mov eax, dword ptr [eax + 8]
        lighting_42387e:
        //0042387e 46
        inc esi
        //0042387f 3bf2
        cmp esi, edx
        //00423881 7cb8
        jl lighting_42383b
        //00423883 e99d010000
        jmp lighting_423a25
        lighting_423888:
        //00423888 c745fc02000000
        mov dword ptr [ebp - 4], 2
        //0042388f 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00423892 8d8894000000
        lea ecx, [eax + 094h]
        //00423898 33d2
        xor edx, edx
        //0042389a c74004cdcccc3d
        mov dword ptr [eax + 4], 03dcccccdh
        //004238a1 8911
        mov dword ptr [ecx], edx
        //004238a3 895104
        mov dword ptr [ecx + 4], edx
        //004238a6 895108
        mov dword ptr [ecx + 8], edx
        //004238a9 33d2
        xor edx, edx
        //004238ab 8d4808
        lea ecx, [eax + 8]
        //004238ae c70000000043
        mov dword ptr [eax], 043000000h
        //004238b4 c780b8000000ffffffff
        mov dword ptr [eax + 0b8h], 0ffffffffh
        //004238be 8990bc000000
        mov dword ptr [eax + 0bch], edx
        //004238c4 8990c0000000
        mov dword ptr [eax + 0c0h], edx
        //004238ca 8911
        mov dword ptr [ecx], edx
        //004238cc 895104
        mov dword ptr [ecx + 4], edx
        //004238cf 895108
        mov dword ptr [ecx + 8], edx
        //004238d2 89510c
        mov dword ptr [ecx + 0ch], edx
        //004238d5 895110
        mov dword ptr [ecx + 010h], edx
        //004238d8 895114
        mov dword ptr [ecx + 014h], edx
        //004238db 895118
        mov dword ptr [ecx + 018h], edx
        //004238de 89511c
        mov dword ptr [ecx + 01ch], edx
        //004238e1 895120
        mov dword ptr [ecx + 020h], edx
        //004238e4 895124
        mov dword ptr [ecx + 024h], edx
        //004238e7 895128
        mov dword ptr [ecx + 028h], edx
        //004238ea 89512c
        mov dword ptr [ecx + 02ch], edx
        //004238ed 895130
        mov dword ptr [ecx + 030h], edx
        //004238f0 895134
        mov dword ptr [ecx + 034h], edx
        //004238f3 895138
        mov dword ptr [ecx + 038h], edx
        //004238f6 89513c
        mov dword ptr [ecx + 03ch], edx
        //004238f9 895140
        mov dword ptr [ecx + 040h], edx
        //004238fc 895144
        mov dword ptr [ecx + 044h], edx
        //004238ff 895148
        mov dword ptr [ecx + 048h], edx
        //00423902 89514c
        mov dword ptr [ecx + 04ch], edx
        //00423905 895150
        mov dword ptr [ecx + 050h], edx
        //00423908 895154
        mov dword ptr [ecx + 054h], edx
        //0042390b 895158
        mov dword ptr [ecx + 058h], edx
        //0042390e 89515c
        mov dword ptr [ecx + 05ch], edx
        //00423911 895160
        mov dword ptr [ecx + 060h], edx
        //00423914 895164
        mov dword ptr [ecx + 064h], edx
        //00423917 895168
        mov dword ptr [ecx + 068h], edx
        //0042391a c745c400000000
        mov dword ptr [ebp - 03ch], 0
        //00423921 eb05
        jmp lighting_423928
        lighting_423923:
        //00423923 33c0
        xor eax, eax
        //00423925 8945ec
        mov dword ptr [ebp - 014h], eax
        lighting_423928:
        //00423928 a3a0069300
        push edx
        mov edx, dword ptr [lightingOwnerCell]
        mov dword ptr [edx + 00h], eax
        pop edx
        //0042392d c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //00423934 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //00423937 8b11
        mov edx, dword ptr [ecx]
        //00423939 8d45b4
        lea eax, [ebp - 04ch]
        //0042393c 6a04
        push 4
        //0042393e 50
        push eax
        //0042393f ff5204
        call dword ptr [edx + 4]
        //00423942 8d75b4
        lea esi, [ebp - 04ch]
        //00423945 bf20a69200
        mov edi, offset lightingData0092a620
        //0042394a b904000000
        mov ecx, 4
        //0042394f 33c0
        xor eax, eax
        //00423951 85c9
        test ecx, ecx
        //00423953 7411
        je lighting_423966
        lighting_423955:
        //00423955 8a06
        mov al, byte ptr [esi]
        //00423957 2a07
        sub al, byte ptr [edi]
        //00423959 750b
        jne lighting_423966
        //0042395b 83c601
        add esi, 1
        //0042395e 83c701
        add edi, 1
        //00423961 83e901
        sub ecx, 1
        //00423964 75ef
        jne lighting_423955
        lighting_423966:
        //00423966 0f97c0
        seta al
        //00423969 0f92c1
        setb cl
        //0042396c 2ac1
        sub al, cl
        //0042396e 0fbec0
        movsx eax, al
        //00423971 85c0
        test eax, eax
        //00423973 7404
        je lighting_423979
        //00423975 33c0
        xor eax, eax
        //00423977 eb57
        jmp lighting_4239d0
        lighting_423979:
        //00423979 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //0042397c 8b11
        mov edx, dword ptr [ecx]
        //0042397e 8d458c
        lea eax, [ebp - 074h]
        //00423981 6a04
        push 4
        //00423983 50
        push eax
        //00423984 ff5204
        call dword ptr [edx + 4]
        //00423987 8b458c
        mov eax, dword ptr [ebp - 074h]
        //0042398a 3d00060000
        cmp eax, 0600h
        //0042398f 7d04
        jge lighting_423995
        //00423991 33c0
        xor eax, eax
        //00423993 eb3b
        jmp lighting_4239d0
        lighting_423995:
        //00423995 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //00423998 8b11
        mov edx, dword ptr [ecx]
        //0042399a 8d4584
        lea eax, [ebp - 07ch]
        //0042399d 6a04
        push 4
        //0042399f 50
        push eax
        //004239a0 ff5204
        call dword ptr [edx + 4]
        //004239a3 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //004239a6 8b11
        mov edx, dword ptr [ecx]
        //004239a8 8d4580
        lea eax, [ebp - 080h]
        //004239ab 6a04
        push 4
        //004239ad 50
        push eax
        //004239ae ff5204
        call dword ptr [edx + 4]
        //004239b1 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //004239b4 8b11
        mov edx, dword ptr [ecx]
        //004239b6 8d857cffffff
        lea eax, [ebp - 084h]
        //004239bc 6a04
        push 4
        //004239be 50
        push eax
        //004239bf ff5204
        call dword ptr [edx + 4]
        //004239c2 8b4584
        mov eax, dword ptr [ebp - 07ch]
        //004239c5 83f803
        cmp eax, 3
        //004239c8 0f848d000000
        je lighting_423a5b
        lighting_4239ce:
        //004239ce 33c0
        xor eax, eax
        lighting_4239d0:
        //004239d0 85c0
        test eax, eax
        //004239d2 751d
        jne lighting_4239f1
        //004239d4 8b0da0069300
        push eax
        mov eax, dword ptr [lightingOwnerCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //004239da 85c9
        test ecx, ecx
        //004239dc 7413
        je lighting_4239f1
        //004239de 7407
        je lighting_4239e7
        //004239e0 6a01
        push 1
        //004239e2 e899e3ffff
        call lightingNative00421d80
        lighting_4239e7:
        //004239e7 c705a006930000000000
        push eax
        mov eax, dword ptr [lightingOwnerCell]
        mov dword ptr [eax + 00h], 0
        pop eax
        lighting_4239f1:
        //004239f1 8b7dc8
        mov edi, dword ptr [ebp - 038h]
        //004239f4 8b75cc
        mov esi, dword ptr [ebp - 034h]
        //004239f7 8b5dd0
        mov ebx, dword ptr [ebp - 030h]
        //004239fa 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //004239fd 64890d00000000
        mov dword ptr fs:[0], ecx
        //00423a04 8be5
        mov esp, ebp
        //00423a06 5d
        pop ebp
        //00423a07 c3
        ret
        lighting_423a08:
        //00423a08 33ff
        xor edi, edi
        lighting_423a0a:
        //00423a0a 8b0cbb
        mov ecx, dword ptr [ebx + edi*4]
        //00423a0d 85c9
        test ecx, ecx
        //00423a0f 7409
        je lighting_423a1a
        //00423a11 7407
        je lighting_423a1a
        //00423a13 6a01
        push 1
        //00423a15 e896e7ffff
        call lightingNative004221b0
        lighting_423a1a:
        //00423a1a 47
        inc edi
        //00423a1b 83ff04
        cmp edi, 4
        //00423a1e 7cea
        jl lighting_423a0a
        //00423a20 e949feffff
        jmp lighting_42386e
        lighting_423a25:
        //00423a25 85c0
        test eax, eax
        //00423a27 740c
        je lighting_423a35
        //00423a29 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //00423a2c 8b4a0c
        mov ecx, dword ptr [edx + 0ch]
        //00423a2f 8b19
        mov ebx, dword ptr [ecx]
        //00423a31 50
        push eax
        //00423a32 ff5324
        call dword ptr [ebx + 024h]
        lighting_423a35:
        //00423a35 33c0
        xor eax, eax
        //00423a37 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        //00423a3a ba05000000
        mov edx, 5
        //00423a3f 894108
        mov dword ptr [ecx + 8], eax
        //00423a42 894104
        mov dword ptr [ecx + 4], eax
        //00423a45 8901
        mov dword ptr [ecx], eax
        //00423a47 895110
        mov dword ptr [ecx + 010h], edx
        //00423a4a c7411420000000
        mov dword ptr [ecx + 014h], 020h
        //00423a51 e932feffff
        jmp lighting_423888
        lighting_423a56:
        //00423a56 8b4008
        mov eax, dword ptr [eax + 8]
        //00423a59 ebca
        jmp lighting_423a25
        lighting_423a5b:
        //00423a5b 8b5580
        mov edx, dword ptr [ebp - 080h]
        //00423a5e 85d2
        test edx, edx
        //00423a60 0f8c68ffffff
        jl lighting_4239ce
        //00423a66 8b8d7cffffff
        mov ecx, dword ptr [ebp - 084h]
        //00423a6c 85c9
        test ecx, ecx
        //00423a6e 0f8c5affffff
        jl lighting_4239ce
        //00423a74 81fa00001000
        cmp edx, 0100000h
        //00423a7a 0f8f4effffff
        jg lighting_4239ce
        //00423a80 81f900001000
        cmp ecx, 0100000h
        //00423a86 0f8f42ffffff
        jg lighting_4239ce
        //00423a8c 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //00423a8f 8b31
        mov esi, dword ptr [ecx]
        //00423a91 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //00423a94 8d9a94000000
        lea ebx, [edx + 094h]
        //00423a9a 03c0
        add eax, eax
        //00423a9c 03c0
        add eax, eax
        //00423a9e 50
        push eax
        //00423a9f 53
        push ebx
        //00423aa0 ff5604
        call dword ptr [esi + 4]
        //00423aa3 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //00423aa6 8b19
        mov ebx, dword ptr [ecx]
        //00423aa8 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00423aab 8d5008
        lea edx, [eax + 8]
        //00423aae 6a6c
        push 06ch
        //00423ab0 52
        push edx
        //00423ab1 ff5304
        call dword ptr [ebx + 4]
        //00423ab4 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00423ab7 8d5874
        lea ebx, [eax + 074h]
        //00423aba 8b407c
        mov eax, dword ptr [eax + 07ch]
        //00423abd 85c0
        test eax, eax
        //00423abf 7409
        je lighting_423aca
        //00423ac1 8b4b0c
        mov ecx, dword ptr [ebx + 0ch]
        //00423ac4 8b11
        mov edx, dword ptr [ecx]
        //00423ac6 50
        push eax
        //00423ac7 ff5224
        call dword ptr [edx + 024h]
        lighting_423aca:
        //00423aca 33f6
        xor esi, esi
        //00423acc 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00423acf 897308
        mov dword ptr [ebx + 8], esi
        //00423ad2 897304
        mov dword ptr [ebx + 4], esi
        //00423ad5 8933
        mov dword ptr [ebx], esi
        //00423ad7 8db084000000
        lea esi, [eax + 084h]
        //00423add 8b808c000000
        mov eax, dword ptr [eax + 08ch]
        //00423ae3 85c0
        test eax, eax
        //00423ae5 7409
        je lighting_423af0
        //00423ae7 8b4e0c
        mov ecx, dword ptr [esi + 0ch]
        //00423aea 8b11
        mov edx, dword ptr [ecx]
        //00423aec 50
        push eax
        //00423aed ff5224
        call dword ptr [edx + 024h]
        lighting_423af0:
        //00423af0 33db
        xor ebx, ebx
        //00423af2 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //00423af5 8d4274
        lea eax, [edx + 074h]
        //00423af8 895e08
        mov dword ptr [esi + 8], ebx
        //00423afb 895e04
        mov dword ptr [esi + 4], ebx
        //00423afe 891e
        mov dword ptr [esi], ebx
        //00423b00 8b5d80
        mov ebx, dword ptr [ebp - 080h]
        //00423b03 3b5a74
        cmp ebx, dword ptr [edx + 074h]
        //00423b06 8945d4
        mov dword ptr [ebp - 02ch], eax
        //00423b09 7f05
        jg lighting_423b10
        //00423b0b 895804
        mov dword ptr [eax + 4], ebx
        //00423b0e eb58
        jmp lighting_423b68
        lighting_423b10:
        //00423b10 8bd0
        mov edx, eax
        //00423b12 8b4a0c
        mov ecx, dword ptr [edx + 0ch]
        //00423b15 8d041b
        lea eax, [ebx + ebx]
        //00423b18 894ddc
        mov dword ptr [ebp - 024h], ecx
        //00423b1b 03c0
        add eax, eax
        //00423b1d 2bc3
        sub eax, ebx
        //00423b1f 8d3c00
        lea edi, [eax + eax]
        //00423b22 03ff
        add edi, edi
        //00423b24 03ff
        add edi, edi
        //00423b26 2bf8
        sub edi, eax
        //00423b28 03ff
        add edi, edi
        //00423b2a 03ff
        add edi, edi
        //00423b2c 03ff
        add edi, edi
        //00423b2e 03ff
        add edi, edi
        //00423b30 8b01
        mov eax, dword ptr [ecx]
        //00423b32 57
        push edi
        //00423b33 ff7208
        push dword ptr [edx + 8]
        //00423b36 ff5020
        call dword ptr [eax + 020h]
        //00423b39 8945d8
        mov dword ptr [ebp - 028h], eax
        //00423b3c 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //00423b3f 8b11
        mov edx, dword ptr [ecx]
        //00423b41 50
        push eax
        //00423b42 ff5208
        call dword ptr [edx + 8]
        //00423b45 8bf8
        mov edi, eax
        //00423b47 8b55d8
        mov edx, dword ptr [ebp - 028h]
        //00423b4a 85d2
        test edx, edx
        //00423b4c 741a
        je lighting_423b68
        //00423b4e 8b4dd4
        mov ecx, dword ptr [ebp - 02ch]
        //00423b51 c1ef04
        shr edi, 4
        //00423b54 b819866118
        mov eax, 018618619h
        //00423b59 f7e7
        mul edi
        //00423b5b d1ea
        shr edx, 1
        //00423b5d 895904
        mov dword ptr [ecx + 4], ebx
        //00423b60 8b5dd8
        mov ebx, dword ptr [ebp - 028h]
        //00423b63 8911
        mov dword ptr [ecx], edx
        //00423b65 895908
        mov dword ptr [ecx + 8], ebx
        lighting_423b68:
        //00423b68 8bbd7cffffff
        mov edi, dword ptr [ebp - 084h]
        //00423b6e 3b3e
        cmp edi, dword ptr [esi]
        //00423b70 7f05
        jg lighting_423b77
        //00423b72 897e04
        mov dword ptr [esi + 4], edi
        //00423b75 eb43
        jmp lighting_423bba
        lighting_423b77:
        //00423b77 8b4e0c
        mov ecx, dword ptr [esi + 0ch]
        //00423b7a 8d043f
        lea eax, [edi + edi]
        //00423b7d 03c0
        add eax, eax
        //00423b7f 894dd8
        mov dword ptr [ebp - 028h], ecx
        //00423b82 2bc7
        sub eax, edi
        //00423b84 03c0
        add eax, eax
        //00423b86 03c0
        add eax, eax
        //00423b88 2bc7
        sub eax, edi
        //00423b8a 03c0
        add eax, eax
        //00423b8c 03c0
        add eax, eax
        //00423b8e 8b11
        mov edx, dword ptr [ecx]
        //00423b90 50
        push eax
        //00423b91 ff7608
        push dword ptr [esi + 8]
        //00423b94 ff5220
        call dword ptr [edx + 020h]
        //00423b97 8bd8
        mov ebx, eax
        //00423b99 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //00423b9c 8b11
        mov edx, dword ptr [ecx]
        //00423b9e 53
        push ebx
        //00423b9f ff5208
        call dword ptr [edx + 8]
        //00423ba2 8bd0
        mov edx, eax
        //00423ba4 85db
        test ebx, ebx
        //00423ba6 7412
        je lighting_423bba
        //00423ba8 897e04
        mov dword ptr [esi + 4], edi
        //00423bab b8a38b2eba
        mov eax, 0ba2e8ba3h
        //00423bb0 f7e2
        mul edx
        //00423bb2 c1ea05
        shr edx, 5
        //00423bb5 8916
        mov dword ptr [esi], edx
        //00423bb7 895e08
        mov dword ptr [esi + 8], ebx
        lighting_423bba:
        //00423bba 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //00423bbd 8b01
        mov eax, dword ptr [ecx]
        //00423bbf 8b5580
        mov edx, dword ptr [ebp - 080h]
        //00423bc2 8d1c12
        lea ebx, [edx + edx]
        //00423bc5 03db
        add ebx, ebx
        //00423bc7 2bda
        sub ebx, edx
        //00423bc9 8d3c1b
        lea edi, [ebx + ebx]
        //00423bcc 03ff
        add edi, edi
        //00423bce 03ff
        add edi, edi
        //00423bd0 2bfb
        sub edi, ebx
        //00423bd2 03ff
        add edi, edi
        //00423bd4 03ff
        add edi, edi
        //00423bd6 03ff
        add edi, edi
        //00423bd8 03ff
        add edi, edi
        //00423bda 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //00423bdd 57
        push edi
        //00423bde ff7208
        push dword ptr [edx + 8]
        //00423be1 ff5004
        call dword ptr [eax + 4]
        //00423be4 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //00423be7 8b19
        mov ebx, dword ptr [ecx]
        //00423be9 8b857cffffff
        mov eax, dword ptr [ebp - 084h]
        //00423bef 8d1400
        lea edx, [eax + eax]
        //00423bf2 03d2
        add edx, edx
        //00423bf4 2bd0
        sub edx, eax
        //00423bf6 03d2
        add edx, edx
        //00423bf8 03d2
        add edx, edx
        //00423bfa 2bd0
        sub edx, eax
        //00423bfc 03d2
        add edx, edx
        //00423bfe 03d2
        add edx, edx
        //00423c00 52
        push edx
        //00423c01 ff7608
        push dword ptr [esi + 8]
        //00423c04 ff5304
        call dword ptr [ebx + 4]
        //00423c07 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //00423c0a 8b11
        mov edx, dword ptr [ecx]
        //00423c0c 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00423c0f 6a04
        push 4
        //00423c11 50
        push eax
        //00423c12 ff5204
        call dword ptr [edx + 4]
        //00423c15 8145eca0000000
        add dword ptr [ebp - 014h], 0a0h
        lighting_423c1c:
        //00423c1c 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //00423c1f 8b11
        mov edx, dword ptr [ecx]
        //00423c21 8d45ac
        lea eax, [ebp - 054h]
        //00423c24 6a04
        push 4
        //00423c26 50
        push eax
        //00423c27 ff5204
        call dword ptr [edx + 4]
        //00423c2a 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //00423c2d 8b11
        mov edx, dword ptr [ecx]
        //00423c2f 8d45a8
        lea eax, [ebp - 058h]
        //00423c32 6a04
        push 4
        //00423c34 50
        push eax
        //00423c35 ff5204
        call dword ptr [edx + 4]
        //00423c38 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //00423c3b 8b11
        mov edx, dword ptr [ecx]
        //00423c3d 8d45b0
        lea eax, [ebp - 050h]
        //00423c40 6a04
        push 4
        //00423c42 50
        push eax
        //00423c43 ff5204
        call dword ptr [edx + 4]
        //00423c46 8b45ac
        mov eax, dword ptr [ebp - 054h]
        //00423c49 85c0
        test eax, eax
        //00423c4b 8945e0
        mov dword ptr [ebp - 020h], eax
        //00423c4e 751a
        jne lighting_423c6a
        //00423c50 8b45a8
        mov eax, dword ptr [ebp - 058h]
        //00423c53 85c0
        test eax, eax
        //00423c55 8945d8
        mov dword ptr [ebp - 028h], eax
        //00423c58 7516
        jne lighting_423c70
        //00423c5a 837db000
        cmp dword ptr [ebp - 050h], 0
        //00423c5e 7510
        jne lighting_423c70
        //00423c60 b801000000
        mov eax, 1
        //00423c65 e966fdffff
        jmp lighting_4239d0
        lighting_423c6a:
        //00423c6a 8b45a8
        mov eax, dword ptr [ebp - 058h]
        //00423c6d 8945d8
        mov dword ptr [ebp - 028h], eax
        lighting_423c70:
        //00423c70 8b75ec
        mov esi, dword ptr [ebp - 014h]
        //00423c73 8b5614
        mov edx, dword ptr [esi + 014h]
        //00423c76 4a
        dec edx
        //00423c77 8bca
        mov ecx, edx
        //00423c79 f7d1
        not ecx
        //00423c7b 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //00423c7e 23c1
        and eax, ecx
        //00423c80 33db
        xor ebx, ebx
        //00423c82 8945e4
        mov dword ptr [ebp - 01ch], eax
        //00423c85 234dd8
        and ecx, dword ptr [ebp - 028h]
        //00423c88 894dd4
        mov dword ptr [ebp - 02ch], ecx
        //00423c8b 8b4e04
        mov ecx, dword ptr [esi + 4]
        //00423c8e 85c9
        test ecx, ecx
        //00423c90 895ddc
        mov dword ptr [ebp - 024h], ebx
        //00423c93 7e1f
        jle lighting_423cb4
        //00423c95 8bc6
        mov eax, esi
        //00423c97 8b4008
        mov eax, dword ptr [eax + 8]
        lighting_423c9a:
        //00423c9a 8b5ddc
        mov ebx, dword ptr [ebp - 024h]
        //00423c9d 8b3498
        mov esi, dword ptr [eax + ebx*4]
        //00423ca0 85f6
        test esi, esi
        //00423ca2 743d
        je lighting_423ce1
        //00423ca4 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        //00423ca7 3b5e10
        cmp ebx, dword ptr [esi + 010h]
        //00423caa 7535
        jne lighting_423ce1
        //00423cac 8b5dd4
        mov ebx, dword ptr [ebp - 02ch]
        //00423caf 3b5e14
        cmp ebx, dword ptr [esi + 014h]
        //00423cb2 752d
        jne lighting_423ce1
        lighting_423cb4:
        //00423cb4 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //00423cb7 3bc1
        cmp eax, ecx
        //00423cb9 0f8c02030000
        jl lighting_423fc1
        //00423cbf 33c0
        xor eax, eax
        //00423cc1 85c9
        test ecx, ecx
        //00423cc3 8945dc
        mov dword ptr [ebp - 024h], eax
        //00423cc6 7e26
        jle lighting_423cee
        //00423cc8 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00423ccb 8b5008
        mov edx, dword ptr [eax + 8]
        lighting_423cce:
        //00423cce 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //00423cd1 833c8200
        cmp dword ptr [edx + eax*4], 0
        //00423cd5 7417
        je lighting_423cee
        //00423cd7 40
        inc eax
        //00423cd8 3bc1
        cmp eax, ecx
        //00423cda 8945dc
        mov dword ptr [ebp - 024h], eax
        //00423cdd 7cef
        jl lighting_423cce
        //00423cdf eb0d
        jmp lighting_423cee
        lighting_423ce1:
        //00423ce1 8b5ddc
        mov ebx, dword ptr [ebp - 024h]
        //00423ce4 43
        inc ebx
        //00423ce5 3bd9
        cmp ebx, ecx
        //00423ce7 895ddc
        mov dword ptr [ebp - 024h], ebx
        //00423cea 7cae
        jl lighting_423c9a
        //00423cec ebc6
        jmp lighting_423cb4
        lighting_423cee:
        //00423cee 3bc1
        cmp eax, ecx
        //00423cf0 0f8c80000000
        jl lighting_423d76
        //00423cf6 8d5101
        lea edx, [ecx + 1]
        //00423cf9 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00423cfc 8b00
        mov eax, dword ptr [eax]
        //00423cfe 3bd0
        cmp edx, eax
        //00423d00 7f0e
        jg lighting_423d10
        //00423d02 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00423d05 8b5808
        mov ebx, dword ptr [eax + 8]
        //00423d08 895004
        mov dword ptr [eax + 4], edx
        //00423d0b 894ddc
        mov dword ptr [ebp - 024h], ecx
        //00423d0e eb5c
        jmp lighting_423d6c
        lighting_423d10:
        //00423d10 7e1a
        jle lighting_423d2c
        //00423d12 83c108
        add ecx, 8
        //00423d15 b801000080
        mov eax, 080000001h
        //00423d1a f7e9
        imul ecx
        //00423d1c 03d1
        add edx, ecx
        //00423d1e c1fa02
        sar edx, 2
        //00423d21 c1f91f
        sar ecx, 01fh
        //00423d24 2bd1
        sub edx, ecx
        //00423d26 03d2
        add edx, edx
        //00423d28 03d2
        add edx, edx
        //00423d2a 03d2
        add edx, edx
        lighting_423d2c:
        //00423d2c 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00423d2f 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //00423d32 03d2
        add edx, edx
        //00423d34 894ddc
        mov dword ptr [ebp - 024h], ecx
        //00423d37 03d2
        add edx, edx
        //00423d39 8b19
        mov ebx, dword ptr [ecx]
        //00423d3b 52
        push edx
        //00423d3c ff7008
        push dword ptr [eax + 8]
        //00423d3f ff5320
        call dword ptr [ebx + 020h]
        //00423d42 8bd8
        mov ebx, eax
        //00423d44 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //00423d47 8b11
        mov edx, dword ptr [ecx]
        //00423d49 53
        push ebx
        //00423d4a ff5208
        call dword ptr [edx + 8]
        //00423d4d 85db
        test ebx, ebx
        //00423d4f 0f8441020000
        je lighting_423f96
        //00423d55 c1e802
        shr eax, 2
        //00423d58 8b75ec
        mov esi, dword ptr [ebp - 014h]
        //00423d5b 8b5604
        mov edx, dword ptr [esi + 4]
        //00423d5e 8906
        mov dword ptr [esi], eax
        //00423d60 8d4a01
        lea ecx, [edx + 1]
        //00423d63 895e08
        mov dword ptr [esi + 8], ebx
        //00423d66 8955dc
        mov dword ptr [ebp - 024h], edx
        //00423d69 894e04
        mov dword ptr [esi + 4], ecx
        lighting_423d6c:
        //00423d6c 8b55dc
        mov edx, dword ptr [ebp - 024h]
        //00423d6f c7049300000000
        mov dword ptr [ebx + edx*4], 0
        lighting_423d76:
        //00423d76 c745a400000000
        mov dword ptr [ebp - 05ch], 0
        //00423d7d 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //00423d83 8b01
        mov eax, dword ptr [ecx]
        //00423d85 6a18
        push 018h
        //00423d87 ff5010
        call lightingAllocateRoot
        //00423d8a 894588
        mov dword ptr [ebp - 078h], eax
        //00423d8d c7459000000000
        mov dword ptr [ebp - 070h], 0
        //00423d94 c745fc04000000
        mov dword ptr [ebp - 4], 4
        //00423d9b 85c0
        test eax, eax
        //00423d9d 742d
        je lighting_423dcc
        //00423d9f ba01000000
        mov edx, 1
        //00423da4 33c9
        xor ecx, ecx
        //00423da6 8955a4
        mov dword ptr [ebp - 05ch], edx
        //00423da9 895590
        mov dword ptr [ebp - 070h], edx
        //00423dac 8908
        mov dword ptr [eax], ecx
        //00423dae 894804
        mov dword ptr [eax + 4], ecx
        //00423db1 894808
        mov dword ptr [eax + 8], ecx
        //00423db4 89480c
        mov dword ptr [eax + 0ch], ecx
        //00423db7 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //00423dba 8b4dd4
        mov ecx, dword ptr [ebp - 02ch]
        //00423dbd 895010
        mov dword ptr [eax + 010h], edx
        //00423dc0 894814
        mov dword ptr [eax + 014h], ecx
        //00423dc3 c745a400000000
        mov dword ptr [ebp - 05ch], 0
        //00423dca eb02
        jmp lighting_423dce
        lighting_423dcc:
        //00423dcc 33c0
        xor eax, eax
        lighting_423dce:
        //00423dce 8b5ddc
        mov ebx, dword ptr [ebp - 024h]
        //00423dd1 03db
        add ebx, ebx
        //00423dd3 03db
        add ebx, ebx
        //00423dd5 895ddc
        mov dword ptr [ebp - 024h], ebx
        //00423dd8 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //00423ddb 8b4a08
        mov ecx, dword ptr [edx + 8]
        //00423dde 890419
        mov dword ptr [ecx + ebx], eax
        //00423de1 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //00423de8 8bc2
        mov eax, edx
        //00423dea 8b5014
        mov edx, dword ptr [eax + 014h]
        //00423ded 4a
        dec edx
        lighting_423dee:
        //00423dee 8b7dec
        mov edi, dword ptr [ebp - 014h]
        //00423df1 8b5f08
        mov ebx, dword ptr [edi + 8]
        //00423df4 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //00423df7 8b3418
        mov esi, dword ptr [eax + ebx]
        //00423dfa 8b4f10
        mov ecx, dword ptr [edi + 010h]
        //00423dfd 8975e4
        mov dword ptr [ebp - 01ch], esi
        //00423e00 2155e0
        and dword ptr [ebp - 020h], edx
        //00423e03 2155d8
        and dword ptr [ebp - 028h], edx
        //00423e06 ba01000000
        mov edx, 1
        //00423e0b d3e2
        shl edx, cl
        //00423e0d d1fa
        sar edx, 1
        //00423e0f 83fa01
        cmp edx, 1
        //00423e12 8955d4
        mov dword ptr [ebp - 02ch], edx
        //00423e15 0f841e010000
        je lighting_423f39
        //00423e1b 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //00423e1e 85c2
        test edx, eax
        //00423e20 7407
        je lighting_423e29
        //00423e22 b901000000
        mov ecx, 1
        //00423e27 eb02
        jmp lighting_423e2b
        lighting_423e29:
        //00423e29 33c9
        xor ecx, ecx
        lighting_423e2b:
        //00423e2b 8b55d8
        mov edx, dword ptr [ebp - 028h]
        //00423e2e 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //00423e31 85c2
        test edx, eax
        //00423e33 740a
        je lighting_423e3f
        //00423e35 b801000000
        mov eax, 1
        //00423e3a 8945dc
        mov dword ptr [ebp - 024h], eax
        //00423e3d eb05
        jmp lighting_423e44
        lighting_423e3f:
        //00423e3f 33c0
        xor eax, eax
        //00423e41 8945dc
        mov dword ptr [ebp - 024h], eax
        lighting_423e44:
        //00423e44 03c9
        add ecx, ecx
        //00423e46 03c9
        add ecx, ecx
        //00423e48 8bc6
        mov eax, esi
        //00423e4a 03c1
        add eax, ecx
        //00423e4c 8b55dc
        mov edx, dword ptr [ebp - 024h]
        //00423e4f 8945e4
        mov dword ptr [ebp - 01ch], eax
        //00423e52 8b04d0
        mov eax, dword ptr [eax + edx*8]
        //00423e55 85c0
        test eax, eax
        //00423e57 746d
        je lighting_423ec6
        lighting_423e59:
        //00423e59 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //00423e5c 8b5dd8
        mov ebx, dword ptr [ebp - 028h]
        //00423e5f 8b75e0
        mov esi, dword ptr [ebp - 020h]
        //00423e62 52
        push edx
        //00423e63 8bc8
        mov ecx, eax
        //00423e65 53
        push ebx
        //00423e66 56
        push esi
        //00423e67 e834f7ffff
        call lightingNative004235a0
        //00423e6c 8bf8
        mov edi, eax
        lighting_423e6e:
        //00423e6e 8b75b0
        mov esi, dword ptr [ebp - 050h]
        //00423e71 3b37
        cmp esi, dword ptr [edi]
        //00423e73 7f08
        jg lighting_423e7d
        //00423e75 897704
        mov dword ptr [edi + 4], esi
        //00423e78 8b5f08
        mov ebx, dword ptr [edi + 8]
        //00423e7b eb2e
        jmp lighting_423eab
        lighting_423e7d:
        //00423e7d 8b4f0c
        mov ecx, dword ptr [edi + 0ch]
        //00423e80 8d1436
        lea edx, [esi + esi]
        //00423e83 03d2
        add edx, edx
        //00423e85 894ddc
        mov dword ptr [ebp - 024h], ecx
        //00423e88 8b19
        mov ebx, dword ptr [ecx]
        //00423e8a 52
        push edx
        //00423e8b ff7708
        push dword ptr [edi + 8]
        //00423e8e ff5320
        call dword ptr [ebx + 020h]
        //00423e91 8bd8
        mov ebx, eax
        //00423e93 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //00423e96 8b11
        mov edx, dword ptr [ecx]
        //00423e98 53
        push ebx
        //00423e99 ff5208
        call dword ptr [edx + 8]
        //00423e9c 85db
        test ebx, ebx
        //00423e9e 7421
        je lighting_423ec1
        //00423ea0 897704
        mov dword ptr [edi + 4], esi
        //00423ea3 c1e802
        shr eax, 2
        //00423ea6 8907
        mov dword ptr [edi], eax
        //00423ea8 895f08
        mov dword ptr [edi + 8], ebx
        lighting_423eab:
        //00423eab 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //00423eae 8b31
        mov esi, dword ptr [ecx]
        //00423eb0 8b55b0
        mov edx, dword ptr [ebp - 050h]
        //00423eb3 03d2
        add edx, edx
        //00423eb5 03d2
        add edx, edx
        //00423eb7 52
        push edx
        //00423eb8 53
        push ebx
        //00423eb9 ff5604
        call dword ptr [esi + 4]
        //00423ebc e95bfdffff
        jmp lighting_423c1c
        lighting_423ec1:
        //00423ec1 8b5f08
        mov ebx, dword ptr [edi + 8]
        //00423ec4 ebe5
        jmp lighting_423eab
        lighting_423ec6:
        //00423ec6 c78578ffffff00000000
        mov dword ptr [ebp - 088h], 0
        //00423ed0 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //00423ed6 8b01
        mov eax, dword ptr [ecx]
        //00423ed8 6a10
        push 010h
        //00423eda ff5010
        call lightingAllocateNode
        //00423edd 898570ffffff
        mov dword ptr [ebp - 090h], eax
        //00423ee3 c78574ffffff00000000
        mov dword ptr [ebp - 08ch], 0
        //00423eed c745fc05000000
        mov dword ptr [ebp - 4], 5
        //00423ef4 85c0
        test eax, eax
        //00423ef6 742a
        je lighting_423f22
        //00423ef8 ba01000000
        mov edx, 1
        //00423efd 33db
        xor ebx, ebx
        //00423eff 899578ffffff
        mov dword ptr [ebp - 088h], edx
        //00423f05 899574ffffff
        mov dword ptr [ebp - 08ch], edx
        //00423f0b 8918
        mov dword ptr [eax], ebx
        //00423f0d 895804
        mov dword ptr [eax + 4], ebx
        //00423f10 895808
        mov dword ptr [eax + 8], ebx
        //00423f13 89580c
        mov dword ptr [eax + 0ch], ebx
        //00423f16 c78578ffffff00000000
        mov dword ptr [ebp - 088h], 0
        //00423f20 eb02
        jmp lighting_423f24
        lighting_423f22:
        //00423f22 33c0
        xor eax, eax
        lighting_423f24:
        //00423f24 8b5ddc
        mov ebx, dword ptr [ebp - 024h]
        //00423f27 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //00423f2a 8904da
        mov dword ptr [edx + ebx*8], eax
        //00423f2d c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //00423f34 e920ffffff
        jmp lighting_423e59
        lighting_423f39:
        //00423f39 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //00423f3c 83e001
        and eax, 1
        //00423f3f 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //00423f42 83e101
        and ecx, 1
        //00423f45 03c0
        add eax, eax
        //00423f47 03c0
        add eax, eax
        //00423f49 894dd8
        mov dword ptr [ebp - 028h], ecx
        //00423f4c 8bd6
        mov edx, esi
        //00423f4e 03d0
        add edx, eax
        //00423f50 8955e4
        mov dword ptr [ebp - 01ch], edx
        //00423f53 8b3cca
        mov edi, dword ptr [edx + ecx*8]
        //00423f56 85ff
        test edi, edi
        //00423f58 0f8510ffffff
        jne lighting_423e6e
        //00423f5e 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //00423f64 8b01
        mov eax, dword ptr [ecx]
        //00423f66 6a10
        push 010h
        //00423f68 ff5010
        call lightingAllocateNode
        //00423f6b 8bf8
        mov edi, eax
        //00423f6d 85ff
        test edi, edi
        //00423f6f 7415
        je lighting_423f86
        //00423f71 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //00423f77 33d2
        xor edx, edx
        //00423f79 895708
        mov dword ptr [edi + 8], edx
        //00423f7c 895704
        mov dword ptr [edi + 4], edx
        //00423f7f 8917
        mov dword ptr [edi], edx
        //00423f81 894f0c
        mov dword ptr [edi + 0ch], ecx
        //00423f84 eb02
        jmp lighting_423f88
        lighting_423f86:
        //00423f86 33ff
        xor edi, edi
        lighting_423f88:
        //00423f88 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //00423f8b 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //00423f8e 893cca
        mov dword ptr [edx + ecx*8], edi
        //00423f91 e9d8feffff
        jmp lighting_423e6e
        lighting_423f96:
        //00423f96 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //00423f99 8d4a08
        lea ecx, [edx + 8]
        //00423f9c 8d4204
        lea eax, [edx + 4]
        //00423f9f 6a08
        push 8
        //00423fa1 6a00
        push 0
        //00423fa3 6a04
        push 4
        //00423fa5 6a01
        push 1
        //00423fa7 ff7204
        push dword ptr [edx + 4]
        //00423faa ff720c
        push dword ptr [edx + 0ch]
        //00423fad 50
        push eax
        //00423fae e8bd2d3700
        call insertArray
        //00423fb3 8945dc
        mov dword ptr [ebp - 024h], eax
        //00423fb6 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00423fb9 8b5808
        mov ebx, dword ptr [eax + 8]
        //00423fbc e9abfdffff
        jmp lighting_423d6c
        lighting_423fc1:
        //00423fc1 03c0
        add eax, eax
        //00423fc3 03c0
        add eax, eax
        //00423fc5 8945dc
        mov dword ptr [ebp - 024h], eax
        //00423fc8 e921feffff
        jmp lighting_423dee
    }
}
__declspec(naked) void lightingNative00421f5c() {
    __asm {
        //00421f5c 55
        push ebp
        //00421f5d 8bec
        mov ebp, esp
        //00421f5f 6aff
        push -1
        //00421f61 68f4568a00
        push offset lrcLightingHandler00421f5c
        //00421f66 64a100000000
        mov eax, dword ptr fs:[0]
        //00421f6c 50
        push eax
        //00421f6d 64892500000000
        mov dword ptr fs:[0], esp
        //00421f74 83ec1c
        sub esp, 01ch
        //00421f77 8965f0
        mov dword ptr [ebp - 010h], esp
        //00421f7a 897de0
        mov dword ptr [ebp - 020h], edi
        //00421f7d 8975e4
        mov dword ptr [ebp - 01ch], esi
        //00421f80 895de8
        mov dword ptr [ebp - 018h], ebx
        //00421f83 894ddc
        mov dword ptr [ebp - 024h], ecx
        //00421f86 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //00421f8d c745fc01000000
        mov dword ptr [ebp - 4], 1
        //00421f94 c745fc02000000
        mov dword ptr [ebp - 4], 2
        //00421f9b 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //00421f9e 05a0000000
        add eax, 0a0h
        //00421fa3 8945d8
        mov dword ptr [ebp - 028h], eax
        //00421fa6 c745fc03000000
        mov dword ptr [ebp - 4], 3
        //00421fad 33ff
        xor edi, edi
        //00421faf 8b5dd8
        mov ebx, dword ptr [ebp - 028h]
        //00421fb2 8b4b04
        mov ecx, dword ptr [ebx + 4]
        //00421fb5 85c9
        test ecx, ecx
        //00421fb7 0f8ef4000000
        jle lighting_4220b1
        //00421fbd 8b4308
        mov eax, dword ptr [ebx + 8]
        lighting_421fc0:
        //00421fc0 8d143f
        lea edx, [edi + edi]
        //00421fc3 03d2
        add edx, edx
        //00421fc5 03d0
        add edx, eax
        //00421fc7 833a00
        cmp dword ptr [edx], 0
        //00421fca 743b
        je lighting_422007
        //00421fcc 8b32
        mov esi, dword ptr [edx]
        //00421fce 8b4314
        mov eax, dword ptr [ebx + 014h]
        //00421fd1 d1f8
        sar eax, 1
        //00421fd3 8945ec
        mov dword ptr [ebp - 014h], eax
        //00421fd6 83f801
        cmp eax, 1
        //00421fd9 0f84b5000000
        je lighting_422094
        //00421fdf 33db
        xor ebx, ebx
        lighting_421fe1:
        //00421fe1 8b0c9e
        mov ecx, dword ptr [esi + ebx*4]
        //00421fe4 85c9
        test ecx, ecx
        //00421fe6 7409
        je lighting_421ff1
        //00421fe8 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00421feb 50
        push eax
        //00421fec e80bffffff
        call lightingNative00421efc
        lighting_421ff1:
        //00421ff1 43
        inc ebx
        //00421ff2 83fb04
        cmp ebx, 4
        //00421ff5 7cea
        jl lighting_421fe1
        lighting_421ff7:
        //00421ff7 8bce
        mov ecx, esi
        //00421ff9 e82e593800
        call lightingFreeAny
        //00421ffe 8b5dd8
        mov ebx, dword ptr [ebp - 028h]
        //00422001 8b4b04
        mov ecx, dword ptr [ebx + 4]
        //00422004 8b4308
        mov eax, dword ptr [ebx + 8]
        lighting_422007:
        //00422007 47
        inc edi
        //00422008 3bf9
        cmp edi, ecx
        //0042200a 7cb4
        jl lighting_421fc0
        lighting_42200c:
        //0042200c 85c0
        test eax, eax
        //0042200e 7409
        je lighting_422019
        //00422010 8b4b0c
        mov ecx, dword ptr [ebx + 0ch]
        //00422013 8b11
        mov edx, dword ptr [ecx]
        //00422015 50
        push eax
        //00422016 ff5224
        call dword ptr [edx + 024h]
        lighting_422019:
        //00422019 33c0
        xor eax, eax
        //0042201b 894308
        mov dword ptr [ebx + 8], eax
        //0042201e 894304
        mov dword ptr [ebx + 4], eax
        //00422021 8903
        mov dword ptr [ebx], eax
        //00422023 c745fc01000000
        mov dword ptr [ebp - 4], 1
        //0042202a 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0042202d 8b5008
        mov edx, dword ptr [eax + 8]
        //00422030 85d2
        test edx, edx
        //00422032 7409
        je lighting_42203d
        //00422034 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //00422037 8b01
        mov eax, dword ptr [ecx]
        //00422039 52
        push edx
        //0042203a ff5024
        call dword ptr [eax + 024h]
        lighting_42203d:
        //0042203d c745fc00000000
        mov dword ptr [ebp - 4], 0
        //00422044 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //00422047 8d8184000000
        lea eax, [ecx + 084h]
        //0042204d 8b918c000000
        mov edx, dword ptr [ecx + 08ch]
        //00422053 85d2
        test edx, edx
        //00422055 740c
        je lighting_422063
        //00422057 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //0042205a 8b01
        mov eax, dword ptr [ecx]
        //0042205c 52
        push edx
        //0042205d ff5024
        call dword ptr [eax + 024h]
        //00422060 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        lighting_422063:
        //00422063 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0042206a 8d4174
        lea eax, [ecx + 074h]
        //0042206d 8b517c
        mov edx, dword ptr [ecx + 07ch]
        //00422070 85d2
        test edx, edx
        //00422072 7409
        je lighting_42207d
        //00422074 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //00422077 8b01
        mov eax, dword ptr [ecx]
        //00422079 52
        push edx
        //0042207a ff5024
        call dword ptr [eax + 024h]
        lighting_42207d:
        //0042207d 8b7de0
        mov edi, dword ptr [ebp - 020h]
        //00422080 8b75e4
        mov esi, dword ptr [ebp - 01ch]
        //00422083 8b5de8
        mov ebx, dword ptr [ebp - 018h]
        //00422086 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //00422089 64890d00000000
        mov dword ptr fs:[0], ecx
        //00422090 8be5
        mov esp, ebp
        //00422092 5d
        pop ebp
        //00422093 c3
        ret
        lighting_422094:
        //00422094 33db
        xor ebx, ebx
        lighting_422096:
        //00422096 8b0c9e
        mov ecx, dword ptr [esi + ebx*4]
        //00422099 85c9
        test ecx, ecx
        //0042209b 7409
        je lighting_4220a6
        //0042209d 7407
        je lighting_4220a6
        //0042209f 6a01
        push 1
        //004220a1 e80a010000
        call lightingNative004221b0
        lighting_4220a6:
        //004220a6 43
        inc ebx
        //004220a7 83fb04
        cmp ebx, 4
        //004220aa 7cea
        jl lighting_422096
        //004220ac e946ffffff
        jmp lighting_421ff7
        lighting_4220b1:
        //004220b1 8b4308
        mov eax, dword ptr [ebx + 8]
        //004220b4 e953ffffff
        jmp lighting_42200c
    }
}
__declspec(naked) void lightingNative004220bc() {
    __asm {
        //004220bc 55
        push ebp
        //004220bd 8bec
        mov ebp, esp
        //004220bf 6aff
        push -1
        //004220c1 6810578a00
        push offset lrcLightingHandler004220bc
        //004220c6 64a100000000
        mov eax, dword ptr fs:[0]
        //004220cc 50
        push eax
        //004220cd 64892500000000
        mov dword ptr fs:[0], esp
        //004220d4 83ec18
        sub esp, 018h
        //004220d7 8965f0
        mov dword ptr [ebp - 010h], esp
        //004220da 897de0
        mov dword ptr [ebp - 020h], edi
        //004220dd 8975e4
        mov dword ptr [ebp - 01ch], esi
        //004220e0 895de8
        mov dword ptr [ebp - 018h], ebx
        //004220e3 894ddc
        mov dword ptr [ebp - 024h], ecx
        //004220e6 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //004220ed 33ff
        xor edi, edi
        //004220ef 8b5ddc
        mov ebx, dword ptr [ebp - 024h]
        //004220f2 8b4b04
        mov ecx, dword ptr [ebx + 4]
        //004220f5 85c9
        test ecx, ecx
        //004220f7 0f8ead000000
        jle lighting_4221aa
        //004220fd 8b4308
        mov eax, dword ptr [ebx + 8]
        lighting_422100:
        //00422100 8d143f
        lea edx, [edi + edi]
        //00422103 03d2
        add edx, edx
        //00422105 03d0
        add edx, eax
        //00422107 833a00
        cmp dword ptr [edx], 0
        //0042210a 7437
        je lighting_422143
        //0042210c 8b32
        mov esi, dword ptr [edx]
        //0042210e 8b4314
        mov eax, dword ptr [ebx + 014h]
        //00422111 d1f8
        sar eax, 1
        //00422113 8945ec
        mov dword ptr [ebp - 014h], eax
        //00422116 83f801
        cmp eax, 1
        //00422119 7475
        je lighting_422190
        //0042211b 33db
        xor ebx, ebx
        lighting_42211d:
        //0042211d 8b0c9e
        mov ecx, dword ptr [esi + ebx*4]
        //00422120 85c9
        test ecx, ecx
        //00422122 7409
        je lighting_42212d
        //00422124 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00422127 50
        push eax
        //00422128 e8cffdffff
        call lightingNative00421efc
        lighting_42212d:
        //0042212d 43
        inc ebx
        //0042212e 83fb04
        cmp ebx, 4
        //00422131 7cea
        jl lighting_42211d
        lighting_422133:
        //00422133 8bce
        mov ecx, esi
        //00422135 e8f2573800
        call lightingFreeAny
        //0042213a 8b5ddc
        mov ebx, dword ptr [ebp - 024h]
        //0042213d 8b4b04
        mov ecx, dword ptr [ebx + 4]
        //00422140 8b4308
        mov eax, dword ptr [ebx + 8]
        lighting_422143:
        //00422143 47
        inc edi
        //00422144 3bf9
        cmp edi, ecx
        //00422146 7cb8
        jl lighting_422100
        lighting_422148:
        //00422148 85c0
        test eax, eax
        //0042214a 7409
        je lighting_422155
        //0042214c 8b4b0c
        mov ecx, dword ptr [ebx + 0ch]
        //0042214f 8b11
        mov edx, dword ptr [ecx]
        //00422151 50
        push eax
        //00422152 ff5224
        call dword ptr [edx + 024h]
        lighting_422155:
        //00422155 33c0
        xor eax, eax
        //00422157 894308
        mov dword ptr [ebx + 8], eax
        //0042215a 894304
        mov dword ptr [ebx + 4], eax
        //0042215d 8903
        mov dword ptr [ebx], eax
        //0042215f c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //00422166 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //00422169 8b5008
        mov edx, dword ptr [eax + 8]
        //0042216c 85d2
        test edx, edx
        //0042216e 7409
        je lighting_422179
        //00422170 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //00422173 8b01
        mov eax, dword ptr [ecx]
        //00422175 52
        push edx
        //00422176 ff5024
        call dword ptr [eax + 024h]
        lighting_422179:
        //00422179 8b7de0
        mov edi, dword ptr [ebp - 020h]
        //0042217c 8b75e4
        mov esi, dword ptr [ebp - 01ch]
        //0042217f 8b5de8
        mov ebx, dword ptr [ebp - 018h]
        //00422182 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //00422185 64890d00000000
        mov dword ptr fs:[0], ecx
        //0042218c 8be5
        mov esp, ebp
        //0042218e 5d
        pop ebp
        //0042218f c3
        ret
        lighting_422190:
        //00422190 33db
        xor ebx, ebx
        lighting_422192:
        //00422192 8b0c9e
        mov ecx, dword ptr [esi + ebx*4]
        //00422195 85c9
        test ecx, ecx
        //00422197 7409
        je lighting_4221a2
        //00422199 7407
        je lighting_4221a2
        //0042219b 6a01
        push 1
        //0042219d e80e000000
        call lightingNative004221b0
        lighting_4221a2:
        //004221a2 43
        inc ebx
        //004221a3 83fb04
        cmp ebx, 4
        //004221a6 7cea
        jl lighting_422192
        //004221a8 eb89
        jmp lighting_422133
        lighting_4221aa:
        //004221aa 8b4308
        mov eax, dword ptr [ebx + 8]
        //004221ad eb99
        jmp lighting_422148
    }
}
__declspec(naked) void lightingNative00421bb8() {
    __asm {
        //00421bb8 55
        push ebp
        //00421bb9 8bec
        mov ebp, esp
        //00421bbb 6aff
        push -1
        //00421bbd 6838568a00
        push offset lrcLightingHandler00421bb8
        //00421bc2 64a100000000
        mov eax, dword ptr fs:[0]
        //00421bc8 50
        push eax
        //00421bc9 64892500000000
        mov dword ptr fs:[0], esp
        //00421bd0 83ec68
        sub esp, 068h
        //00421bd3 8965f0
        mov dword ptr [ebp - 010h], esp
        //00421bd6 897de4
        mov dword ptr [ebp - 01ch], edi
        //00421bd9 8975e8
        mov dword ptr [ebp - 018h], esi
        //00421bdc 895dec
        mov dword ptr [ebp - 014h], ebx
        //00421bdf 8d4d8c
        lea ecx, [ebp - 074h]
        //00421be2 6850f29b00
        push offset lightingData009bf250
        //00421be7 6838f29b00
        push offset lightingData009bf238
        //00421bec e8e75f3700
        call lightingIniConstruct
        //00421bf1 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //00421bf8 b95cf29b00
        mov ecx, offset lightingData009bf25c
        //00421bfd e8164f2200
        call lightingShaderName
        //00421c02 a368069300
        push edx
        mov edx, dword ptr [lightingTextureCells]
        mov dword ptr [edx + 00h], eax
        pop edx
        //00421c07 8d4d8c
        lea ecx, [ebp - 074h]
        //00421c0a 6a00
        push 0
        //00421c0c 682cd69b00
        push offset lightingData009bd62c
        //00421c11 e89e753700
        call lightingIniString
        //00421c16 50
        push eax
        //00421c17 b970f29b00
        mov ecx, offset lightingData009bf270
        //00421c1c ba8b000000
        mov edx, 08bh
        //00421c21 e876c32600
        call lightingRegisterTexture
        //00421c26 a36c069300
        push edx
        mov edx, dword ptr [lightingTextureCells]
        mov dword ptr [edx + 04h], eax
        pop edx
        //00421c2b b990f29b00
        mov ecx, offset lightingData009bf290
        //00421c30 e8e34e2200
        call lightingShaderName
        //00421c35 a370069300
        push edx
        mov edx, dword ptr [lightingTextureCells]
        mov dword ptr [edx + 08h], eax
        pop edx
        //00421c3a 8d4d8c
        lea ecx, [ebp - 074h]
        //00421c3d 6a00
        push 0
        //00421c3f 68a0f29b00
        push offset lightingData009bf2a0
        //00421c44 e86b753700
        call lightingIniString
        //00421c49 50
        push eax
        //00421c4a b970f29b00
        mov ecx, offset lightingData009bf270
        //00421c4f ba8e000000
        mov edx, 08eh
        //00421c54 e843c32600
        call lightingRegisterTexture
        //00421c59 a374069300
        push edx
        mov edx, dword ptr [lightingTextureCells]
        mov dword ptr [edx + 0ch], eax
        pop edx
        //00421c5e b9acf29b00
        mov ecx, offset lightingData009bf2ac
        //00421c63 e8b04e2200
        call lightingShaderName
        //00421c68 a308a69200
        push edx
        mov edx, dword ptr [lightingShaderCells]
        mov dword ptr [edx + 00h], eax
        pop edx
        //00421c6d b9b8f29b00
        mov ecx, offset lightingData009bf2b8
        //00421c72 e8a14e2200
        call lightingShaderName
        //00421c77 a30ca69200
        push edx
        mov edx, dword ptr [lightingShaderCells]
        mov dword ptr [edx + 04h], eax
        pop edx
        //00421c7c b9c4f29b00
        mov ecx, offset lightingData009bf2c4
        //00421c81 e8924e2200
        call lightingShaderName
        //00421c86 a310a69200
        push edx
        mov edx, dword ptr [lightingShaderCells]
        mov dword ptr [edx + 08h], eax
        pop edx
        //00421c8b b9d0f29b00
        mov ecx, offset lightingData009bf2d0
        //00421c90 e8834e2200
        call lightingShaderName
        //00421c95 a304a69200
        push edx
        mov edx, dword ptr [lightingFlagShaderCell]
        mov dword ptr [edx + 00h], eax
        pop edx
        //00421c9a b9e0f29b00
        mov ecx, offset lightingData009bf2e0
        //00421c9f e8744e2200
        call lightingShaderName
        //00421ca4 a314a69200
        push edx
        mov edx, dword ptr [lightingShaderCells]
        mov dword ptr [edx + 0ch], eax
        pop edx
        //00421ca9 b9ecf29b00
        mov ecx, offset lightingData009bf2ec
        //00421cae e8654e2200
        call lightingShaderName
        //00421cb3 a31ca69200
        push edx
        mov edx, dword ptr [lightingShaderCells]
        mov dword ptr [edx + 014h], eax
        pop edx
        //00421cb8 b9fcf29b00
        mov ecx, offset lightingData009bf2fc
        //00421cbd e8564e2200
        call lightingShaderName
        //00421cc2 a318a69200
        push edx
        mov edx, dword ptr [lightingShaderCells]
        mov dword ptr [edx + 010h], eax
        pop edx
        //00421cc7 8b0d68069300
        push eax
        mov eax, dword ptr [lightingTextureCells]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //00421ccd 8b156c069300
        push eax
        mov eax, dword ptr [lightingTextureCells]
        mov edx, dword ptr [eax + 04h]
        pop eax
        //00421cd3 e8a81f2300
        call lightingSetShaderTexture
        //00421cd8 8b0d70069300
        push eax
        mov eax, dword ptr [lightingTextureCells]
        mov ecx, dword ptr [eax + 08h]
        pop eax
        //00421cde 8b1574069300
        push eax
        mov eax, dword ptr [lightingTextureCells]
        mov edx, dword ptr [eax + 0ch]
        pop eax
        //00421ce4 e8971f2300
        call lightingSetShaderTexture
        //00421ce9 33c0
        xor eax, eax
        //00421ceb 8945b4
        mov dword ptr [ebp - 04ch], eax
        //00421cee 8945b8
        mov dword ptr [ebp - 048h], eax
        //00421cf1 8945bc
        mov dword ptr [ebp - 044h], eax
        //00421cf4 8945c0
        mov dword ptr [ebp - 040h], eax
        //00421cf7 8945c4
        mov dword ptr [ebp - 03ch], eax
        //00421cfa 8945c8
        mov dword ptr [ebp - 038h], eax
        //00421cfd 8945cc
        mov dword ptr [ebp - 034h], eax
        //00421d00 8945d0
        mov dword ptr [ebp - 030h], eax
        //00421d03 8945d4
        mov dword ptr [ebp - 02ch], eax
        //00421d06 8945d8
        mov dword ptr [ebp - 028h], eax
        //00421d09 8945dc
        mov dword ptr [ebp - 024h], eax
        //00421d0c 8945e0
        mov dword ptr [ebp - 020h], eax
        //00421d0f b80000803f
        mov eax, 03f800000h
        //00421d14 ba3333333f
        mov edx, 03f333333h
        //00421d19 8d4db4
        lea ecx, [ebp - 04ch]
        //00421d1c 8945d4
        mov dword ptr [ebp - 02ch], eax
        //00421d1f 8945c4
        mov dword ptr [ebp - 03ch], eax
        //00421d22 8945b4
        mov dword ptr [ebp - 04ch], eax
        //00421d25 c745d800c00044
        mov dword ptr [ebp - 028h], 04400c000h
        //00421d2c c745dc0000d0c0
        mov dword ptr [ebp - 024h], 0c0d00000h
        //00421d33 c745e00000fa43
        mov dword ptr [ebp - 020h], 043fa0000h
        //00421d3a 6800004843
        push 043480000h
        //00421d3f 6800002041
        push 041200000h
        //00421d44 680000e040
        push 040e00000h
        //00421d49 52
        push edx
        //00421d4a 52
        push edx
        //00421d4b e89cefffff
        call SetupGameVehicleProjector
        //00421d50 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //00421d57 8d4d8c
        lea ecx, [ebp - 074h]
        //00421d5a e861603700
        call lightingIniRelease
        //00421d5f 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //00421d62 64890d00000000
        mov dword ptr fs:[0], ecx
        //00421d69 8be5
        mov esp, ebp
        //00421d6b 5d
        pop ebp
        //00421d6c c3
        ret
    }
}
__declspec(naked) void lightingNative00420b08() {
    __asm {
        //00420b08 8b0d68069300
        push eax
        mov eax, dword ptr [lightingTextureCells]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //00420b0e c7056c069300ffffffff
        push eax
        mov eax, dword ptr [lightingTextureCells]
        mov dword ptr [eax + 04h], 0ffffffffh
        pop eax
        //00420b18 baffffffff
        mov edx, 0ffffffffh
        //00420b1d e85e312300
        call lightingSetShaderTexture
        //00420b22 b8ffffffff
        mov eax, 0ffffffffh
        //00420b27 8b0d70069300
        push eax
        mov eax, dword ptr [lightingTextureCells]
        mov ecx, dword ptr [eax + 08h]
        pop eax
        //00420b2d baffffffff
        mov edx, 0ffffffffh
        //00420b32 a368069300
        push edx
        mov edx, dword ptr [lightingTextureCells]
        mov dword ptr [edx + 00h], eax
        pop edx
        //00420b37 a374069300
        push edx
        mov edx, dword ptr [lightingTextureCells]
        mov dword ptr [edx + 0ch], eax
        pop edx
        //00420b3c e83f312300
        call lightingSetShaderTexture
        //00420b41 c70570069300ffffffff
        push eax
        mov eax, dword ptr [lightingTextureCells]
        mov dword ptr [eax + 08h], 0ffffffffh
        pop eax
        //00420b4b 8b0d04a69200
        push eax
        mov eax, dword ptr [lightingFlagShaderCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //00420b51 33d2
        xor edx, edx
        //00420b53 e8f42f2300
        call lightingSetShaderInteger
        //00420b58 c3
        ret
    }
}
__declspec(naked) void lightingNative00423fd0() {
    __asm {
        //00423fd0 55
        push ebp
        //00423fd1 8bec
        mov ebp, esp
        //00423fd3 6aff
        push -1
        //00423fd5 6842598a00
        push offset lrcLightingHandler00423fd0
        //00423fda 64a100000000
        mov eax, dword ptr fs:[0]
        //00423fe0 50
        push eax
        //00423fe1 64892500000000
        mov dword ptr fs:[0], esp
        //00423fe8 81ecd4000000
        sub esp, 0d4h
        //00423fee 8965f0
        mov dword ptr [ebp - 010h], esp
        //00423ff1 897dc8
        mov dword ptr [ebp - 038h], edi
        //00423ff4 8975cc
        mov dword ptr [ebp - 034h], esi
        //00423ff7 895dd0
        mov dword ptr [ebp - 030h], ebx
        //00423ffa 894de8
        mov dword ptr [ebp - 018h], ecx
        //00423ffd 8b0da0069300
        push eax
        mov eax, dword ptr [lightingOwnerCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //00424003 85c9
        test ecx, ecx
        //00424005 7413
        je lighting_42401a
        //00424007 7407
        je lighting_424010
        //00424009 6a01
        push 1
        //0042400b e870ddffff
        call lightingNative00421d80
        lighting_424010:
        //00424010 c705a006930000000000
        push eax
        mov eax, dword ptr [lightingOwnerCell]
        mov dword ptr [eax + 00h], 0
        pop eax
        lighting_42401a:
        //0042401a 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0042401d 85c0
        test eax, eax
        //0042401f 0f841a040000
        je lighting_42443f
        //00424025 8d45a4
        lea eax, [ebp - 05ch]
        //00424028 8b0d346a9b00
        mov ecx, dword ptr [stringAllocator]
        //0042402e ba00000000
        mov edx, 0
        //00424033 898540ffffff
        mov dword ptr [ebp - 0c0h], eax
        //00424039 8955ac
        mov dword ptr [ebp - 054h], edx
        //0042403c 8955a8
        mov dword ptr [ebp - 058h], edx
        //0042403f 8955a4
        mov dword ptr [ebp - 05ch], edx
        //00424042 894db0
        mov dword ptr [ebp - 050h], ecx
        //00424045 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0042404c 8b7de8
        mov edi, dword ptr [ebp - 018h]
        //0042404f 33c0
        xor eax, eax
        //00424051 8a37
        mov dh, byte ptr [edi]
        //00424053 8bcf
        mov ecx, edi
        //00424055 84f6
        test dh, dh
        //00424057 7408
        je lighting_424061
        lighting_424059:
        //00424059 41
        inc ecx
        //0042405a 40
        inc eax
        //0042405b 8a11
        mov dl, byte ptr [ecx]
        //0042405d 84d2
        test dl, dl
        //0042405f 75f8
        jne lighting_424059
        lighting_424061:
        //00424061 8bf8
        mov edi, eax
        //00424063 47
        inc edi
        //00424064 3b7da4
        cmp edi, dword ptr [ebp - 05ch]
        //00424067 7f08
        jg lighting_424071
        //00424069 897da8
        mov dword ptr [ebp - 058h], edi
        //0042406c 8b5dac
        mov ebx, dword ptr [ebp - 054h]
        //0042406f eb28
        jmp lighting_424099
        lighting_424071:
        //00424071 8b75b0
        mov esi, dword ptr [ebp - 050h]
        //00424074 8b16
        mov edx, dword ptr [esi]
        //00424076 8bce
        mov ecx, esi
        //00424078 57
        push edi
        //00424079 ff75ac
        push dword ptr [ebp - 054h]
        //0042407c ff5220
        call dword ptr [edx + 020h]
        //0042407f 8bd8
        mov ebx, eax
        //00424081 8b16
        mov edx, dword ptr [esi]
        //00424083 8bce
        mov ecx, esi
        //00424085 53
        push ebx
        //00424086 ff5208
        call dword ptr [edx + 8]
        //00424089 85db
        test ebx, ebx
        //0042408b 741a
        je lighting_4240a7
        //0042408d 897da8
        mov dword ptr [ebp - 058h], edi
        //00424090 c1e800
        shr eax, 0
        //00424093 8945a4
        mov dword ptr [ebp - 05ch], eax
        //00424096 895dac
        mov dword ptr [ebp - 054h], ebx
        lighting_424099:
        //00424099 57
        push edi
        //0042409a 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0042409d 52
        push edx
        //0042409e 53
        push ebx
        //0042409f e8bc9d3900
        call lightingCopyMemory
        //004240a4 83c40c
        add esp, 0ch
        lighting_4240a7:
        //004240a7 c745b401000000
        mov dword ptr [ebp - 04ch], 1
        //004240ae c745fc01000000
        mov dword ptr [ebp - 4], 1
        //004240b5 8d4da4
        lea ecx, [ebp - 05ch]
        //004240b8 e8fbc83700
        call lightingAppendDirectorySeparator
        //004240bd 6824f59b00
        push offset lightingData009bf524
        //004240c2 8d4da4
        lea ecx, [ebp - 05ch]
        //004240c5 e89e193700
        call lightingAppendString
        //004240ca c745c400000000
        mov dword ptr [ebp - 03ch], 0
        //004240d1 8b0d386a9b00
        mov ecx, dword ptr [temporaryAllocator]
        //004240d7 8b01
        mov eax, dword ptr [ecx]
        //004240d9 68d4000000
        push 0d4h
        //004240de ff5010
        call lightingAllocateOwner
        //004240e1 8945ec
        mov dword ptr [ebp - 014h], eax
        //004240e4 894588
        mov dword ptr [ebp - 078h], eax
        //004240e7 c745b800000000
        mov dword ptr [ebp - 048h], 0
        //004240ee c745fc02000000
        mov dword ptr [ebp - 4], 2
        //004240f5 85c0
        test eax, eax
        //004240f7 0f849e010000
        je lighting_42429b
        //004240fd b801000000
        mov eax, 1
        //00424102 8b75ec
        mov esi, dword ptr [ebp - 014h]
        //00424105 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //0042410b 8945c4
        mov dword ptr [ebp - 03ch], eax
        //0042410e 33d2
        xor edx, edx
        //00424110 8945b8
        mov dword ptr [ebp - 048h], eax
        //00424113 8975c0
        mov dword ptr [ebp - 040h], esi
        //00424116 89567c
        mov dword ptr [esi + 07ch], edx
        //00424119 895678
        mov dword ptr [esi + 078h], edx
        //0042411c 895674
        mov dword ptr [esi + 074h], edx
        //0042411f 898e80000000
        mov dword ptr [esi + 080h], ecx
        //00424125 c745fc03000000
        mov dword ptr [ebp - 4], 3
        //0042412c 8b15306a9b00
        mov edx, dword ptr [scoreAllocator]
        //00424132 33c0
        xor eax, eax
        //00424134 8bce
        mov ecx, esi
        //00424136 89818c000000
        mov dword ptr [ecx + 08ch], eax
        //0042413c 898188000000
        mov dword ptr [ecx + 088h], eax
        //00424142 898184000000
        mov dword ptr [ecx + 084h], eax
        //00424148 899190000000
        mov dword ptr [ecx + 090h], edx
        //0042414e c745fc04000000
        mov dword ptr [ebp - 4], 4
        //00424155 8bc1
        mov eax, ecx
        //00424157 8d90a0000000
        lea edx, [eax + 0a0h]
        //0042415d 895580
        mov dword ptr [ebp - 080h], edx
        //00424160 e8df3c3800
        call lightingRequiredScoreAllocator
        //00424165 8b4d80
        mov ecx, dword ptr [ebp - 080h]
        //00424168 ba00000000
        mov edx, 0
        //0042416d 895108
        mov dword ptr [ecx + 8], edx
        //00424170 895104
        mov dword ptr [ecx + 4], edx
        //00424173 8911
        mov dword ptr [ecx], edx
        //00424175 89410c
        mov dword ptr [ecx + 0ch], eax
        //00424178 c745fc05000000
        mov dword ptr [ebp - 4], 5
        //0042417f 8b4580
        mov eax, dword ptr [ebp - 080h]
        //00424182 c7401001000000
        mov dword ptr [eax + 010h], 1
        //00424189 8b5580
        mov edx, dword ptr [ebp - 080h]
        //0042418c c7421402000000
        mov dword ptr [edx + 014h], 2
        //00424193 8b4d80
        mov ecx, dword ptr [ebp - 080h]
        //00424196 8b5910
        mov ebx, dword ptr [ecx + 010h]
        //00424199 83fb05
        cmp ebx, 5
        //0042419c 894de8
        mov dword ptr [ebp - 018h], ecx
        //0042419f 745f
        je lighting_424200
        //004241a1 33f6
        xor esi, esi
        //004241a3 8bc1
        mov eax, ecx
        //004241a5 8b5004
        mov edx, dword ptr [eax + 4]
        //004241a8 85d2
        test edx, edx
        //004241aa 0f8e32030000
        jle lighting_4244e2
        //004241b0 8b4008
        mov eax, dword ptr [eax + 8]
        lighting_4241b3:
        //004241b3 8b1cb0
        mov ebx, dword ptr [eax + esi*4]
        //004241b6 85db
        test ebx, ebx
        //004241b8 743c
        je lighting_4241f6
        //004241ba 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //004241bd 8b5014
        mov edx, dword ptr [eax + 014h]
        //004241c0 d1fa
        sar edx, 1
        //004241c2 8955e4
        mov dword ptr [ebp - 01ch], edx
        //004241c5 83fa01
        cmp edx, 1
        //004241c8 0f84c6020000
        je lighting_424494
        //004241ce 33ff
        xor edi, edi
        lighting_4241d0:
        //004241d0 8b0cbb
        mov ecx, dword ptr [ebx + edi*4]
        //004241d3 85c9
        test ecx, ecx
        //004241d5 7409
        je lighting_4241e0
        //004241d7 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //004241da 50
        push eax
        //004241db e81cddffff
        call lightingNative00421efc
        lighting_4241e0:
        //004241e0 47
        inc edi
        //004241e1 83ff04
        cmp edi, 4
        //004241e4 7cea
        jl lighting_4241d0
        lighting_4241e6:
        //004241e6 8bcb
        mov ecx, ebx
        //004241e8 e83f373800
        call lightingFreeAny
        //004241ed 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //004241f0 8b5004
        mov edx, dword ptr [eax + 4]
        //004241f3 8b4008
        mov eax, dword ptr [eax + 8]
        lighting_4241f6:
        //004241f6 46
        inc esi
        //004241f7 3bf2
        cmp esi, edx
        //004241f9 7cb8
        jl lighting_4241b3
        //004241fb e9b1020000
        jmp lighting_4244b1
        lighting_424200:
        //00424200 c745fc04000000
        mov dword ptr [ebp - 4], 4
        //00424207 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0042420a 8d8894000000
        lea ecx, [eax + 094h]
        //00424210 33d2
        xor edx, edx
        //00424212 c74004cdcccc3d
        mov dword ptr [eax + 4], 03dcccccdh
        //00424219 8911
        mov dword ptr [ecx], edx
        //0042421b 895104
        mov dword ptr [ecx + 4], edx
        //0042421e 895108
        mov dword ptr [ecx + 8], edx
        //00424221 33d2
        xor edx, edx
        //00424223 8d4808
        lea ecx, [eax + 8]
        //00424226 c70000000043
        mov dword ptr [eax], 043000000h
        //0042422c c780b8000000ffffffff
        mov dword ptr [eax + 0b8h], 0ffffffffh
        //00424236 8990bc000000
        mov dword ptr [eax + 0bch], edx
        //0042423c 8990c0000000
        mov dword ptr [eax + 0c0h], edx
        //00424242 8911
        mov dword ptr [ecx], edx
        //00424244 895104
        mov dword ptr [ecx + 4], edx
        //00424247 895108
        mov dword ptr [ecx + 8], edx
        //0042424a 89510c
        mov dword ptr [ecx + 0ch], edx
        //0042424d 895110
        mov dword ptr [ecx + 010h], edx
        //00424250 895114
        mov dword ptr [ecx + 014h], edx
        //00424253 895118
        mov dword ptr [ecx + 018h], edx
        //00424256 89511c
        mov dword ptr [ecx + 01ch], edx
        //00424259 895120
        mov dword ptr [ecx + 020h], edx
        //0042425c 895124
        mov dword ptr [ecx + 024h], edx
        //0042425f 895128
        mov dword ptr [ecx + 028h], edx
        //00424262 89512c
        mov dword ptr [ecx + 02ch], edx
        //00424265 895130
        mov dword ptr [ecx + 030h], edx
        //00424268 895134
        mov dword ptr [ecx + 034h], edx
        //0042426b 895138
        mov dword ptr [ecx + 038h], edx
        //0042426e 89513c
        mov dword ptr [ecx + 03ch], edx
        //00424271 895140
        mov dword ptr [ecx + 040h], edx
        //00424274 895144
        mov dword ptr [ecx + 044h], edx
        //00424277 895148
        mov dword ptr [ecx + 048h], edx
        //0042427a 89514c
        mov dword ptr [ecx + 04ch], edx
        //0042427d 895150
        mov dword ptr [ecx + 050h], edx
        //00424280 895154
        mov dword ptr [ecx + 054h], edx
        //00424283 895158
        mov dword ptr [ecx + 058h], edx
        //00424286 89515c
        mov dword ptr [ecx + 05ch], edx
        //00424289 895160
        mov dword ptr [ecx + 060h], edx
        //0042428c 895164
        mov dword ptr [ecx + 064h], edx
        //0042428f 895168
        mov dword ptr [ecx + 068h], edx
        //00424292 c745c400000000
        mov dword ptr [ebp - 03ch], 0
        //00424299 eb05
        jmp lighting_4242a0
        lighting_42429b:
        //0042429b 33c0
        xor eax, eax
        //0042429d 8945ec
        mov dword ptr [ebp - 014h], eax
        lighting_4242a0:
        //004242a0 a3a0069300
        push edx
        mov edx, dword ptr [lightingOwnerCell]
        mov dword ptr [edx + 00h], eax
        pop edx
        //004242a5 c745fc01000000
        mov dword ptr [ebp - 4], 1
        //004242ac 8b4dac
        mov ecx, dword ptr [ebp - 054h]
        //004242af 85c9
        test ecx, ecx
        //004242b1 0f8408080000
        je lighting_424abf
        //004242b7 837da800
        cmp dword ptr [ebp - 058h], 0
        //004242bb 0f8efe070000
        jle lighting_424abf
        lighting_4242c1:
        //004242c1 ba01000000
        mov edx, 1
        //004242c6 e889883700
        call lightingOpenFile
        //004242cb 8945e8
        mov dword ptr [ebp - 018h], eax
        //004242ce 85c0
        test eax, eax
        //004242d0 0f84df070000
        je lighting_424ab5
        //004242d6 8d8d50ffffff
        lea ecx, [ebp - 0b0h]
        //004242dc 50
        push eax
        //004242dd e876e43700
        call lightingFileInputConstruct
        //004242e2 c745fc06000000
        mov dword ptr [ebp - 4], 6
        //004242e9 8b9550ffffff
        mov edx, dword ptr [ebp - 0b0h]
        //004242ef 8d4598
        lea eax, [ebp - 068h]
        //004242f2 8d8d50ffffff
        lea ecx, [ebp - 0b0h]
        //004242f8 6a04
        push 4
        //004242fa 50
        push eax
        //004242fb ff5204
        call dword ptr [edx + 4]
        //004242fe 8d7598
        lea esi, [ebp - 068h]
        //00424301 bf20a69200
        mov edi, offset lightingData0092a620
        //00424306 b904000000
        mov ecx, 4
        //0042430b 33c0
        xor eax, eax
        //0042430d 85c9
        test ecx, ecx
        //0042430f 7411
        je lighting_424322
        lighting_424311:
        //00424311 8a06
        mov al, byte ptr [esi]
        //00424313 2a07
        sub al, byte ptr [edi]
        //00424315 750b
        jne lighting_424322
        //00424317 83c601
        add esi, 1
        //0042431a 83c701
        add edi, 1
        //0042431d 83e901
        sub ecx, 1
        //00424320 75ef
        jne lighting_424311
        lighting_424322:
        //00424322 0f97c0
        seta al
        //00424325 0f92c1
        setb cl
        //00424328 2ac1
        sub al, cl
        //0042432a 0fbec0
        movsx eax, al
        //0042432d 85c0
        test eax, eax
        //0042432f 740a
        je lighting_42433b
        //00424331 33c0
        xor eax, eax
        //00424333 8945e4
        mov dword ptr [ebp - 01ch], eax
        //00424336 e988000000
        jmp lighting_4243c3
        lighting_42433b:
        //0042433b 8b9550ffffff
        mov edx, dword ptr [ebp - 0b0h]
        //00424341 8d8548ffffff
        lea eax, [ebp - 0b8h]
        //00424347 8d8d50ffffff
        lea ecx, [ebp - 0b0h]
        //0042434d 6a04
        push 4
        //0042434f 50
        push eax
        //00424350 ff5204
        call dword ptr [edx + 4]
        //00424353 8b8548ffffff
        mov eax, dword ptr [ebp - 0b8h]
        //00424359 3d00060000
        cmp eax, 0600h
        //0042435e 7d07
        jge lighting_424367
        //00424360 33c0
        xor eax, eax
        //00424362 8945e4
        mov dword ptr [ebp - 01ch], eax
        //00424365 eb5c
        jmp lighting_4243c3
        lighting_424367:
        //00424367 8b9550ffffff
        mov edx, dword ptr [ebp - 0b0h]
        //0042436d 8d8534ffffff
        lea eax, [ebp - 0cch]
        //00424373 8d8d50ffffff
        lea ecx, [ebp - 0b0h]
        //00424379 6a04
        push 4
        //0042437b 50
        push eax
        //0042437c ff5204
        call dword ptr [edx + 4]
        //0042437f 8b9550ffffff
        mov edx, dword ptr [ebp - 0b0h]
        //00424385 8d8530ffffff
        lea eax, [ebp - 0d0h]
        //0042438b 8d8d50ffffff
        lea ecx, [ebp - 0b0h]
        //00424391 6a04
        push 4
        //00424393 50
        push eax
        //00424394 ff5204
        call dword ptr [edx + 4]
        //00424397 8b9550ffffff
        mov edx, dword ptr [ebp - 0b0h]
        //0042439d 8d852cffffff
        lea eax, [ebp - 0d4h]
        //004243a3 8d8d50ffffff
        lea ecx, [ebp - 0b0h]
        //004243a9 6a04
        push 4
        //004243ab 50
        push eax
        //004243ac ff5204
        call dword ptr [edx + 4]
        //004243af 8b8d34ffffff
        mov ecx, dword ptr [ebp - 0cch]
        //004243b5 83f903
        cmp ecx, 3
        //004243b8 0f8429010000
        je lighting_4244e7
        lighting_4243be:
        //004243be 33c0
        xor eax, eax
        //004243c0 8945e4
        mov dword ptr [ebp - 01ch], eax
        lighting_4243c3:
        //004243c3 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //004243c6 e8758b3700
        call lightingCloseFile
        //004243cb 8d8550ffffff
        lea eax, [ebp - 0b0h]
        //004243d1 8945a0
        mov dword ptr [ebp - 060h], eax
        //004243d4 c745fc09000000
        mov dword ptr [ebp - 4], 9
        //004243db c745fc01000000
        mov dword ptr [ebp - 4], 1
        //004243e2 8d8d50ffffff
        lea ecx, [ebp - 0b0h]
        //004243e8 e8a3d63700
        call lightingFileInputDestroy
        lighting_4243ed:
        //004243ed 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //004243f0 85c0
        test eax, eax
        //004243f2 7562
        jne lighting_424456
        //004243f4 8b0da0069300
        push eax
        mov eax, dword ptr [lightingOwnerCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //004243fa 85c9
        test ecx, ecx
        //004243fc 7413
        je lighting_424411
        //004243fe 7407
        je lighting_424407
        //00424400 6a01
        push 1
        //00424402 e879d9ffff
        call lightingNative00421d80
        lighting_424407:
        //00424407 c705a006930000000000
        push eax
        mov eax, dword ptr [lightingOwnerCell]
        mov dword ptr [eax + 00h], 0
        pop eax
        lighting_424411:
        //00424411 c745b400000000
        mov dword ptr [ebp - 04ch], 0
        //00424418 8d45a4
        lea eax, [ebp - 05ch]
        //0042441b 898578ffffff
        mov dword ptr [ebp - 088h], eax
        //00424421 c745fc0a000000
        mov dword ptr [ebp - 4], 0ah
        //00424428 c745fc01000000
        mov dword ptr [ebp - 4], 1
        //0042442f 8b45ac
        mov eax, dword ptr [ebp - 054h]
        //00424432 85c0
        test eax, eax
        //00424434 7409
        je lighting_42443f
        //00424436 8b4db0
        mov ecx, dword ptr [ebp - 050h]
        //00424439 8b11
        mov edx, dword ptr [ecx]
        //0042443b 50
        push eax
        //0042443c ff5224
        call dword ptr [edx + 024h]
        lighting_42443f:
        //0042443f 8b7dc8
        mov edi, dword ptr [ebp - 038h]
        //00424442 8b75cc
        mov esi, dword ptr [ebp - 034h]
        //00424445 8b5dd0
        mov ebx, dword ptr [ebp - 030h]
        //00424448 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0042444b 64890d00000000
        mov dword ptr fs:[0], ecx
        //00424452 8be5
        mov esp, ebp
        //00424454 5d
        pop ebp
        //00424455 c3
        ret
        lighting_424456:
        //00424456 8d45a4
        lea eax, [ebp - 05ch]
        //00424459 898570ffffff
        mov dword ptr [ebp - 090h], eax
        //0042445f c745fc0b000000
        mov dword ptr [ebp - 4], 0bh
        //00424466 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0042446d 8b45ac
        mov eax, dword ptr [ebp - 054h]
        //00424470 85c0
        test eax, eax
        //00424472 7409
        je lighting_42447d
        //00424474 8b4db0
        mov ecx, dword ptr [ebp - 050h]
        //00424477 8b11
        mov edx, dword ptr [ecx]
        //00424479 50
        push eax
        //0042447a ff5224
        call dword ptr [edx + 024h]
        lighting_42447d:
        //0042447d 8b7dc8
        mov edi, dword ptr [ebp - 038h]
        //00424480 8b75cc
        mov esi, dword ptr [ebp - 034h]
        //00424483 8b5dd0
        mov ebx, dword ptr [ebp - 030h]
        //00424486 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //00424489 64890d00000000
        mov dword ptr fs:[0], ecx
        //00424490 8be5
        mov esp, ebp
        //00424492 5d
        pop ebp
        //00424493 c3
        ret
        lighting_424494:
        //00424494 33ff
        xor edi, edi
        lighting_424496:
        //00424496 8b0cbb
        mov ecx, dword ptr [ebx + edi*4]
        //00424499 85c9
        test ecx, ecx
        //0042449b 7409
        je lighting_4244a6
        //0042449d 7407
        je lighting_4244a6
        //0042449f 6a01
        push 1
        //004244a1 e80addffff
        call lightingNative004221b0
        lighting_4244a6:
        //004244a6 47
        inc edi
        //004244a7 83ff04
        cmp edi, 4
        //004244aa 7cea
        jl lighting_424496
        //004244ac e935fdffff
        jmp lighting_4241e6
        lighting_4244b1:
        //004244b1 85c0
        test eax, eax
        //004244b3 740c
        je lighting_4244c1
        //004244b5 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //004244b8 8b4a0c
        mov ecx, dword ptr [edx + 0ch]
        //004244bb 8b19
        mov ebx, dword ptr [ecx]
        //004244bd 50
        push eax
        //004244be ff5324
        call dword ptr [ebx + 024h]
        lighting_4244c1:
        //004244c1 33c0
        xor eax, eax
        //004244c3 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //004244c6 ba05000000
        mov edx, 5
        //004244cb 894108
        mov dword ptr [ecx + 8], eax
        //004244ce 894104
        mov dword ptr [ecx + 4], eax
        //004244d1 8901
        mov dword ptr [ecx], eax
        //004244d3 895110
        mov dword ptr [ecx + 010h], edx
        //004244d6 c7411420000000
        mov dword ptr [ecx + 014h], 020h
        //004244dd e91efdffff
        jmp lighting_424200
        lighting_4244e2:
        //004244e2 8b4008
        mov eax, dword ptr [eax + 8]
        //004244e5 ebca
        jmp lighting_4244b1
        lighting_4244e7:
        //004244e7 8b8530ffffff
        mov eax, dword ptr [ebp - 0d0h]
        //004244ed 85c0
        test eax, eax
        //004244ef 0f8cc9feffff
        jl lighting_4243be
        //004244f5 8b952cffffff
        mov edx, dword ptr [ebp - 0d4h]
        //004244fb 85d2
        test edx, edx
        //004244fd 0f8cbbfeffff
        jl lighting_4243be
        //00424503 3d00001000
        cmp eax, 0100000h
        //00424508 0f8fb0feffff
        jg lighting_4243be
        //0042450e 81fa00001000
        cmp edx, 0100000h
        //00424514 0f8fa4feffff
        jg lighting_4243be
        //0042451a 8b9d50ffffff
        mov ebx, dword ptr [ebp - 0b0h]
        //00424520 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00424523 8d9094000000
        lea edx, [eax + 094h]
        //00424529 03c9
        add ecx, ecx
        //0042452b 03c9
        add ecx, ecx
        //0042452d 51
        push ecx
        //0042452e 8d8d50ffffff
        lea ecx, [ebp - 0b0h]
        //00424534 52
        push edx
        //00424535 ff5304
        call dword ptr [ebx + 4]
        //00424538 8b9d50ffffff
        mov ebx, dword ptr [ebp - 0b0h]
        //0042453e 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00424541 8d5008
        lea edx, [eax + 8]
        //00424544 6a6c
        push 06ch
        //00424546 8d8d50ffffff
        lea ecx, [ebp - 0b0h]
        //0042454c 52
        push edx
        //0042454d ff5304
        call dword ptr [ebx + 4]
        //00424550 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00424553 8d5874
        lea ebx, [eax + 074h]
        //00424556 8b407c
        mov eax, dword ptr [eax + 07ch]
        //00424559 85c0
        test eax, eax
        //0042455b 7409
        je lighting_424566
        //0042455d 8b4b0c
        mov ecx, dword ptr [ebx + 0ch]
        //00424560 8b11
        mov edx, dword ptr [ecx]
        //00424562 50
        push eax
        //00424563 ff5224
        call dword ptr [edx + 024h]
        lighting_424566:
        //00424566 33f6
        xor esi, esi
        //00424568 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0042456b 897308
        mov dword ptr [ebx + 8], esi
        //0042456e 897304
        mov dword ptr [ebx + 4], esi
        //00424571 8933
        mov dword ptr [ebx], esi
        //00424573 8db084000000
        lea esi, [eax + 084h]
        //00424579 8b808c000000
        mov eax, dword ptr [eax + 08ch]
        //0042457f 85c0
        test eax, eax
        //00424581 7409
        je lighting_42458c
        //00424583 8b4e0c
        mov ecx, dword ptr [esi + 0ch]
        //00424586 8b11
        mov edx, dword ptr [ecx]
        //00424588 50
        push eax
        //00424589 ff5224
        call dword ptr [edx + 024h]
        lighting_42458c:
        //0042458c 33db
        xor ebx, ebx
        //0042458e 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //00424591 8d4274
        lea eax, [edx + 074h]
        //00424594 895e08
        mov dword ptr [esi + 8], ebx
        //00424597 895e04
        mov dword ptr [esi + 4], ebx
        //0042459a 891e
        mov dword ptr [esi], ebx
        //0042459c 8b9d30ffffff
        mov ebx, dword ptr [ebp - 0d0h]
        //004245a2 3b5a74
        cmp ebx, dword ptr [edx + 074h]
        //004245a5 8945dc
        mov dword ptr [ebp - 024h], eax
        //004245a8 7f05
        jg lighting_4245af
        //004245aa 895804
        mov dword ptr [eax + 4], ebx
        //004245ad eb58
        jmp lighting_424607
        lighting_4245af:
        //004245af 8bd0
        mov edx, eax
        //004245b1 8b4a0c
        mov ecx, dword ptr [edx + 0ch]
        //004245b4 8d041b
        lea eax, [ebx + ebx]
        //004245b7 894dd8
        mov dword ptr [ebp - 028h], ecx
        //004245ba 03c0
        add eax, eax
        //004245bc 2bc3
        sub eax, ebx
        //004245be 8d3c00
        lea edi, [eax + eax]
        //004245c1 03ff
        add edi, edi
        //004245c3 03ff
        add edi, edi
        //004245c5 2bf8
        sub edi, eax
        //004245c7 03ff
        add edi, edi
        //004245c9 03ff
        add edi, edi
        //004245cb 03ff
        add edi, edi
        //004245cd 03ff
        add edi, edi
        //004245cf 8b01
        mov eax, dword ptr [ecx]
        //004245d1 57
        push edi
        //004245d2 ff7208
        push dword ptr [edx + 8]
        //004245d5 ff5020
        call dword ptr [eax + 020h]
        //004245d8 8945d4
        mov dword ptr [ebp - 02ch], eax
        //004245db 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //004245de 8b11
        mov edx, dword ptr [ecx]
        //004245e0 50
        push eax
        //004245e1 ff5208
        call dword ptr [edx + 8]
        //004245e4 8bf8
        mov edi, eax
        //004245e6 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //004245e9 85d2
        test edx, edx
        //004245eb 741a
        je lighting_424607
        //004245ed 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //004245f0 c1ef04
        shr edi, 4
        //004245f3 b819866118
        mov eax, 018618619h
        //004245f8 f7e7
        mul edi
        //004245fa d1ea
        shr edx, 1
        //004245fc 895904
        mov dword ptr [ecx + 4], ebx
        //004245ff 8b5dd4
        mov ebx, dword ptr [ebp - 02ch]
        //00424602 8911
        mov dword ptr [ecx], edx
        //00424604 895908
        mov dword ptr [ecx + 8], ebx
        lighting_424607:
        //00424607 8bbd2cffffff
        mov edi, dword ptr [ebp - 0d4h]
        //0042460d 3b3e
        cmp edi, dword ptr [esi]
        //0042460f 7f05
        jg lighting_424616
        //00424611 897e04
        mov dword ptr [esi + 4], edi
        //00424614 eb43
        jmp lighting_424659
        lighting_424616:
        //00424616 8b4e0c
        mov ecx, dword ptr [esi + 0ch]
        //00424619 8d043f
        lea eax, [edi + edi]
        //0042461c 03c0
        add eax, eax
        //0042461e 894dd8
        mov dword ptr [ebp - 028h], ecx
        //00424621 2bc7
        sub eax, edi
        //00424623 03c0
        add eax, eax
        //00424625 03c0
        add eax, eax
        //00424627 2bc7
        sub eax, edi
        //00424629 03c0
        add eax, eax
        //0042462b 03c0
        add eax, eax
        //0042462d 8b11
        mov edx, dword ptr [ecx]
        //0042462f 50
        push eax
        //00424630 ff7608
        push dword ptr [esi + 8]
        //00424633 ff5220
        call dword ptr [edx + 020h]
        //00424636 8bd8
        mov ebx, eax
        //00424638 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //0042463b 8b11
        mov edx, dword ptr [ecx]
        //0042463d 53
        push ebx
        //0042463e ff5208
        call dword ptr [edx + 8]
        //00424641 8bd0
        mov edx, eax
        //00424643 85db
        test ebx, ebx
        //00424645 7412
        je lighting_424659
        //00424647 897e04
        mov dword ptr [esi + 4], edi
        //0042464a b8a38b2eba
        mov eax, 0ba2e8ba3h
        //0042464f f7e2
        mul edx
        //00424651 c1ea05
        shr edx, 5
        //00424654 8916
        mov dword ptr [esi], edx
        //00424656 895e08
        mov dword ptr [esi + 8], ebx
        lighting_424659:
        //00424659 8b8550ffffff
        mov eax, dword ptr [ebp - 0b0h]
        //0042465f 8b9530ffffff
        mov edx, dword ptr [ebp - 0d0h]
        //00424665 8d1c12
        lea ebx, [edx + edx]
        //00424668 03db
        add ebx, ebx
        //0042466a 2bda
        sub ebx, edx
        //0042466c 8d3c1b
        lea edi, [ebx + ebx]
        //0042466f 03ff
        add edi, edi
        //00424671 03ff
        add edi, edi
        //00424673 2bfb
        sub edi, ebx
        //00424675 03ff
        add edi, edi
        //00424677 03ff
        add edi, edi
        //00424679 03ff
        add edi, edi
        //0042467b 03ff
        add edi, edi
        //0042467d 8b55dc
        mov edx, dword ptr [ebp - 024h]
        //00424680 8d8d50ffffff
        lea ecx, [ebp - 0b0h]
        //00424686 57
        push edi
        //00424687 ff7208
        push dword ptr [edx + 8]
        //0042468a ff5004
        call dword ptr [eax + 4]
        //0042468d 8b9d50ffffff
        mov ebx, dword ptr [ebp - 0b0h]
        //00424693 8b852cffffff
        mov eax, dword ptr [ebp - 0d4h]
        //00424699 8d1400
        lea edx, [eax + eax]
        //0042469c 03d2
        add edx, edx
        //0042469e 2bd0
        sub edx, eax
        //004246a0 03d2
        add edx, edx
        //004246a2 03d2
        add edx, edx
        //004246a4 2bd0
        sub edx, eax
        //004246a6 03d2
        add edx, edx
        //004246a8 03d2
        add edx, edx
        //004246aa 8d8d50ffffff
        lea ecx, [ebp - 0b0h]
        //004246b0 52
        push edx
        //004246b1 ff7608
        push dword ptr [esi + 8]
        //004246b4 ff5304
        call dword ptr [ebx + 4]
        //004246b7 8b9550ffffff
        mov edx, dword ptr [ebp - 0b0h]
        //004246bd 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //004246c0 8d8d50ffffff
        lea ecx, [ebp - 0b0h]
        //004246c6 6a04
        push 4
        //004246c8 50
        push eax
        //004246c9 ff5204
        call dword ptr [edx + 4]
        //004246cc 8145eca0000000
        add dword ptr [ebp - 014h], 0a0h
        lighting_4246d3:
        //004246d3 8b9550ffffff
        mov edx, dword ptr [ebp - 0b0h]
        //004246d9 8d4590
        lea eax, [ebp - 070h]
        //004246dc 8d8d50ffffff
        lea ecx, [ebp - 0b0h]
        //004246e2 6a04
        push 4
        //004246e4 50
        push eax
        //004246e5 ff5204
        call dword ptr [edx + 4]
        //004246e8 8b9550ffffff
        mov edx, dword ptr [ebp - 0b0h]
        //004246ee 8d458c
        lea eax, [ebp - 074h]
        //004246f1 8d8d50ffffff
        lea ecx, [ebp - 0b0h]
        //004246f7 6a04
        push 4
        //004246f9 50
        push eax
        //004246fa ff5204
        call dword ptr [edx + 4]
        //004246fd 8b9550ffffff
        mov edx, dword ptr [ebp - 0b0h]
        //00424703 8d4594
        lea eax, [ebp - 06ch]
        //00424706 8d8d50ffffff
        lea ecx, [ebp - 0b0h]
        //0042470c 6a04
        push 4
        //0042470e 50
        push eax
        //0042470f ff5204
        call dword ptr [edx + 4]
        //00424712 8b4590
        mov eax, dword ptr [ebp - 070h]
        //00424715 85c0
        test eax, eax
        //00424717 8945e0
        mov dword ptr [ebp - 020h], eax
        //0042471a 751d
        jne lighting_424739
        //0042471c 8b458c
        mov eax, dword ptr [ebp - 074h]
        //0042471f 85c0
        test eax, eax
        //00424721 8945d8
        mov dword ptr [ebp - 028h], eax
        //00424724 7519
        jne lighting_42473f
        //00424726 837d9400
        cmp dword ptr [ebp - 06ch], 0
        //0042472a 7513
        jne lighting_42473f
        //0042472c b801000000
        mov eax, 1
        //00424731 8945e4
        mov dword ptr [ebp - 01ch], eax
        //00424734 e98afcffff
        jmp lighting_4243c3
        lighting_424739:
        //00424739 8b458c
        mov eax, dword ptr [ebp - 074h]
        //0042473c 8945d8
        mov dword ptr [ebp - 028h], eax
        lighting_42473f:
        //0042473f 8b75ec
        mov esi, dword ptr [ebp - 014h]
        //00424742 8b5614
        mov edx, dword ptr [esi + 014h]
        //00424745 4a
        dec edx
        //00424746 8bca
        mov ecx, edx
        //00424748 f7d1
        not ecx
        //0042474a 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //0042474d 23c1
        and eax, ecx
        //0042474f 33db
        xor ebx, ebx
        //00424751 8945e4
        mov dword ptr [ebp - 01ch], eax
        //00424754 234dd8
        and ecx, dword ptr [ebp - 028h]
        //00424757 894dd4
        mov dword ptr [ebp - 02ch], ecx
        //0042475a 8b4e04
        mov ecx, dword ptr [esi + 4]
        //0042475d 85c9
        test ecx, ecx
        //0042475f 895ddc
        mov dword ptr [ebp - 024h], ebx
        //00424762 7e1f
        jle lighting_424783
        //00424764 8bc6
        mov eax, esi
        //00424766 8b4008
        mov eax, dword ptr [eax + 8]
        lighting_424769:
        //00424769 8b5ddc
        mov ebx, dword ptr [ebp - 024h]
        //0042476c 8b3498
        mov esi, dword ptr [eax + ebx*4]
        //0042476f 85f6
        test esi, esi
        //00424771 743d
        je lighting_4247b0
        //00424773 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        //00424776 3b5e10
        cmp ebx, dword ptr [esi + 010h]
        //00424779 7535
        jne lighting_4247b0
        //0042477b 8b5dd4
        mov ebx, dword ptr [ebp - 02ch]
        //0042477e 3b5e14
        cmp ebx, dword ptr [esi + 014h]
        //00424781 752d
        jne lighting_4247b0
        lighting_424783:
        //00424783 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //00424786 3bc1
        cmp eax, ecx
        //00424788 0f8c1b030000
        jl lighting_424aa9
        //0042478e 33c0
        xor eax, eax
        //00424790 85c9
        test ecx, ecx
        //00424792 8945dc
        mov dword ptr [ebp - 024h], eax
        //00424795 7e26
        jle lighting_4247bd
        //00424797 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0042479a 8b5008
        mov edx, dword ptr [eax + 8]
        lighting_42479d:
        //0042479d 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //004247a0 833c8200
        cmp dword ptr [edx + eax*4], 0
        //004247a4 7417
        je lighting_4247bd
        //004247a6 40
        inc eax
        //004247a7 3bc1
        cmp eax, ecx
        //004247a9 8945dc
        mov dword ptr [ebp - 024h], eax
        //004247ac 7cef
        jl lighting_42479d
        //004247ae eb0d
        jmp lighting_4247bd
        lighting_4247b0:
        //004247b0 8b5ddc
        mov ebx, dword ptr [ebp - 024h]
        //004247b3 43
        inc ebx
        //004247b4 3bd9
        cmp ebx, ecx
        //004247b6 895ddc
        mov dword ptr [ebp - 024h], ebx
        //004247b9 7cae
        jl lighting_424769
        //004247bb ebc6
        jmp lighting_424783
        lighting_4247bd:
        //004247bd 3bc1
        cmp eax, ecx
        //004247bf 0f8c80000000
        jl lighting_424845
        //004247c5 8d5101
        lea edx, [ecx + 1]
        //004247c8 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //004247cb 8b00
        mov eax, dword ptr [eax]
        //004247cd 3bd0
        cmp edx, eax
        //004247cf 7f0e
        jg lighting_4247df
        //004247d1 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //004247d4 8b5808
        mov ebx, dword ptr [eax + 8]
        //004247d7 895004
        mov dword ptr [eax + 4], edx
        //004247da 894ddc
        mov dword ptr [ebp - 024h], ecx
        //004247dd eb5c
        jmp lighting_42483b
        lighting_4247df:
        //004247df 7e1a
        jle lighting_4247fb
        //004247e1 83c108
        add ecx, 8
        //004247e4 b801000080
        mov eax, 080000001h
        //004247e9 f7e9
        imul ecx
        //004247eb 03d1
        add edx, ecx
        //004247ed c1fa02
        sar edx, 2
        //004247f0 c1f91f
        sar ecx, 01fh
        //004247f3 2bd1
        sub edx, ecx
        //004247f5 03d2
        add edx, edx
        //004247f7 03d2
        add edx, edx
        //004247f9 03d2
        add edx, edx
        lighting_4247fb:
        //004247fb 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //004247fe 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //00424801 03d2
        add edx, edx
        //00424803 894ddc
        mov dword ptr [ebp - 024h], ecx
        //00424806 03d2
        add edx, edx
        //00424808 8b19
        mov ebx, dword ptr [ecx]
        //0042480a 52
        push edx
        //0042480b ff7008
        push dword ptr [eax + 8]
        //0042480e ff5320
        call dword ptr [ebx + 020h]
        //00424811 8bd8
        mov ebx, eax
        //00424813 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //00424816 8b11
        mov edx, dword ptr [ecx]
        //00424818 53
        push ebx
        //00424819 ff5208
        call dword ptr [edx + 8]
        //0042481c 85db
        test ebx, ebx
        //0042481e 0f845a020000
        je lighting_424a7e
        //00424824 c1e802
        shr eax, 2
        //00424827 8b75ec
        mov esi, dword ptr [ebp - 014h]
        //0042482a 8b5604
        mov edx, dword ptr [esi + 4]
        //0042482d 8906
        mov dword ptr [esi], eax
        //0042482f 8d4a01
        lea ecx, [edx + 1]
        //00424832 895e08
        mov dword ptr [esi + 8], ebx
        //00424835 8955dc
        mov dword ptr [ebp - 024h], edx
        //00424838 894e04
        mov dword ptr [esi + 4], ecx
        lighting_42483b:
        //0042483b 8b55dc
        mov edx, dword ptr [ebp - 024h]
        //0042483e c7049300000000
        mov dword ptr [ebx + edx*4], 0
        lighting_424845:
        //00424845 c78568ffffff00000000
        mov dword ptr [ebp - 098h], 0
        //0042484f 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //00424855 8b01
        mov eax, dword ptr [ecx]
        //00424857 6a18
        push 018h
        //00424859 ff5010
        call lightingAllocateRoot
        //0042485c 898538ffffff
        mov dword ptr [ebp - 0c8h], eax
        //00424862 c7854cffffff00000000
        mov dword ptr [ebp - 0b4h], 0
        //0042486c c745fc07000000
        mov dword ptr [ebp - 4], 7
        //00424873 85c0
        test eax, eax
        //00424875 7436
        je lighting_4248ad
        //00424877 ba01000000
        mov edx, 1
        //0042487c 33c9
        xor ecx, ecx
        //0042487e 899568ffffff
        mov dword ptr [ebp - 098h], edx
        //00424884 89954cffffff
        mov dword ptr [ebp - 0b4h], edx
        //0042488a 8908
        mov dword ptr [eax], ecx
        //0042488c 894804
        mov dword ptr [eax + 4], ecx
        //0042488f 894808
        mov dword ptr [eax + 8], ecx
        //00424892 89480c
        mov dword ptr [eax + 0ch], ecx
        //00424895 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //00424898 8b4dd4
        mov ecx, dword ptr [ebp - 02ch]
        //0042489b 895010
        mov dword ptr [eax + 010h], edx
        //0042489e 894814
        mov dword ptr [eax + 014h], ecx
        //004248a1 c78568ffffff00000000
        mov dword ptr [ebp - 098h], 0
        //004248ab eb02
        jmp lighting_4248af
        lighting_4248ad:
        //004248ad 33c0
        xor eax, eax
        lighting_4248af:
        //004248af 8b5ddc
        mov ebx, dword ptr [ebp - 024h]
        //004248b2 03db
        add ebx, ebx
        //004248b4 03db
        add ebx, ebx
        //004248b6 895ddc
        mov dword ptr [ebp - 024h], ebx
        //004248b9 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //004248bc 8b4a08
        mov ecx, dword ptr [edx + 8]
        //004248bf 890419
        mov dword ptr [ecx + ebx], eax
        //004248c2 c745fc06000000
        mov dword ptr [ebp - 4], 6
        //004248c9 8bc2
        mov eax, edx
        //004248cb 8b5014
        mov edx, dword ptr [eax + 014h]
        //004248ce 4a
        dec edx
        lighting_4248cf:
        //004248cf 8b7dec
        mov edi, dword ptr [ebp - 014h]
        //004248d2 8b5f08
        mov ebx, dword ptr [edi + 8]
        //004248d5 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //004248d8 8b3418
        mov esi, dword ptr [eax + ebx]
        //004248db 8b4f10
        mov ecx, dword ptr [edi + 010h]
        //004248de 8975e4
        mov dword ptr [ebp - 01ch], esi
        //004248e1 2155e0
        and dword ptr [ebp - 020h], edx
        //004248e4 2155d8
        and dword ptr [ebp - 028h], edx
        //004248e7 ba01000000
        mov edx, 1
        //004248ec d3e2
        shl edx, cl
        //004248ee d1fa
        sar edx, 1
        //004248f0 83fa01
        cmp edx, 1
        //004248f3 8955d4
        mov dword ptr [ebp - 02ch], edx
        //004248f6 0f8425010000
        je lighting_424a21
        //004248fc 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //004248ff 85c2
        test edx, eax
        //00424901 7407
        je lighting_42490a
        //00424903 b901000000
        mov ecx, 1
        //00424908 eb02
        jmp lighting_42490c
        lighting_42490a:
        //0042490a 33c9
        xor ecx, ecx
        lighting_42490c:
        //0042490c 8b55d8
        mov edx, dword ptr [ebp - 028h]
        //0042490f 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //00424912 85c2
        test edx, eax
        //00424914 740a
        je lighting_424920
        //00424916 b801000000
        mov eax, 1
        //0042491b 8945dc
        mov dword ptr [ebp - 024h], eax
        //0042491e eb05
        jmp lighting_424925
        lighting_424920:
        //00424920 33c0
        xor eax, eax
        //00424922 8945dc
        mov dword ptr [ebp - 024h], eax
        lighting_424925:
        //00424925 03c9
        add ecx, ecx
        //00424927 03c9
        add ecx, ecx
        //00424929 8bc6
        mov eax, esi
        //0042492b 03c1
        add eax, ecx
        //0042492d 8b55dc
        mov edx, dword ptr [ebp - 024h]
        //00424930 8945e4
        mov dword ptr [ebp - 01ch], eax
        //00424933 8b04d0
        mov eax, dword ptr [eax + edx*8]
        //00424936 85c0
        test eax, eax
        //00424938 7474
        je lighting_4249ae
        lighting_42493a:
        //0042493a 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //0042493d 8b5dd8
        mov ebx, dword ptr [ebp - 028h]
        //00424940 8b75e0
        mov esi, dword ptr [ebp - 020h]
        //00424943 52
        push edx
        //00424944 8bc8
        mov ecx, eax
        //00424946 53
        push ebx
        //00424947 56
        push esi
        //00424948 e853ecffff
        call lightingNative004235a0
        //0042494d 8bf8
        mov edi, eax
        lighting_42494f:
        //0042494f 8b7594
        mov esi, dword ptr [ebp - 06ch]
        //00424952 3b37
        cmp esi, dword ptr [edi]
        //00424954 7f08
        jg lighting_42495e
        //00424956 897704
        mov dword ptr [edi + 4], esi
        //00424959 8b5f08
        mov ebx, dword ptr [edi + 8]
        //0042495c eb2e
        jmp lighting_42498c
        lighting_42495e:
        //0042495e 8b4f0c
        mov ecx, dword ptr [edi + 0ch]
        //00424961 8d1436
        lea edx, [esi + esi]
        //00424964 03d2
        add edx, edx
        //00424966 894ddc
        mov dword ptr [ebp - 024h], ecx
        //00424969 8b19
        mov ebx, dword ptr [ecx]
        //0042496b 52
        push edx
        //0042496c ff7708
        push dword ptr [edi + 8]
        //0042496f ff5320
        call dword ptr [ebx + 020h]
        //00424972 8bd8
        mov ebx, eax
        //00424974 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //00424977 8b11
        mov edx, dword ptr [ecx]
        //00424979 53
        push ebx
        //0042497a ff5208
        call dword ptr [edx + 8]
        //0042497d 85db
        test ebx, ebx
        //0042497f 7428
        je lighting_4249a9
        //00424981 897704
        mov dword ptr [edi + 4], esi
        //00424984 c1e802
        shr eax, 2
        //00424987 8907
        mov dword ptr [edi], eax
        //00424989 895f08
        mov dword ptr [edi + 8], ebx
        lighting_42498c:
        //0042498c 8bb550ffffff
        mov esi, dword ptr [ebp - 0b0h]
        //00424992 8b5594
        mov edx, dword ptr [ebp - 06ch]
        //00424995 03d2
        add edx, edx
        //00424997 03d2
        add edx, edx
        //00424999 8d8d50ffffff
        lea ecx, [ebp - 0b0h]
        //0042499f 52
        push edx
        //004249a0 53
        push ebx
        //004249a1 ff5604
        call dword ptr [esi + 4]
        //004249a4 e92afdffff
        jmp lighting_4246d3
        lighting_4249a9:
        //004249a9 8b5f08
        mov ebx, dword ptr [edi + 8]
        //004249ac ebde
        jmp lighting_42498c
        lighting_4249ae:
        //004249ae c78528ffffff00000000
        mov dword ptr [ebp - 0d8h], 0
        //004249b8 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //004249be 8b01
        mov eax, dword ptr [ecx]
        //004249c0 6a10
        push 010h
        //004249c2 ff5010
        call lightingAllocateNode
        //004249c5 898520ffffff
        mov dword ptr [ebp - 0e0h], eax
        //004249cb c78524ffffff00000000
        mov dword ptr [ebp - 0dch], 0
        //004249d5 c745fc08000000
        mov dword ptr [ebp - 4], 8
        //004249dc 85c0
        test eax, eax
        //004249de 742a
        je lighting_424a0a
        //004249e0 ba01000000
        mov edx, 1
        //004249e5 33db
        xor ebx, ebx
        //004249e7 899528ffffff
        mov dword ptr [ebp - 0d8h], edx
        //004249ed 899524ffffff
        mov dword ptr [ebp - 0dch], edx
        //004249f3 8918
        mov dword ptr [eax], ebx
        //004249f5 895804
        mov dword ptr [eax + 4], ebx
        //004249f8 895808
        mov dword ptr [eax + 8], ebx
        //004249fb 89580c
        mov dword ptr [eax + 0ch], ebx
        //004249fe c78528ffffff00000000
        mov dword ptr [ebp - 0d8h], 0
        //00424a08 eb02
        jmp lighting_424a0c
        lighting_424a0a:
        //00424a0a 33c0
        xor eax, eax
        lighting_424a0c:
        //00424a0c 8b5ddc
        mov ebx, dword ptr [ebp - 024h]
        //00424a0f 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //00424a12 8904da
        mov dword ptr [edx + ebx*8], eax
        //00424a15 c745fc06000000
        mov dword ptr [ebp - 4], 6
        //00424a1c e919ffffff
        jmp lighting_42493a
        lighting_424a21:
        //00424a21 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //00424a24 83e001
        and eax, 1
        //00424a27 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //00424a2a 83e101
        and ecx, 1
        //00424a2d 03c0
        add eax, eax
        //00424a2f 03c0
        add eax, eax
        //00424a31 894dd8
        mov dword ptr [ebp - 028h], ecx
        //00424a34 8bd6
        mov edx, esi
        //00424a36 03d0
        add edx, eax
        //00424a38 8955e4
        mov dword ptr [ebp - 01ch], edx
        //00424a3b 8b3cca
        mov edi, dword ptr [edx + ecx*8]
        //00424a3e 85ff
        test edi, edi
        //00424a40 0f8509ffffff
        jne lighting_42494f
        //00424a46 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //00424a4c 8b01
        mov eax, dword ptr [ecx]
        //00424a4e 6a10
        push 010h
        //00424a50 ff5010
        call lightingAllocateNode
        //00424a53 8bf8
        mov edi, eax
        //00424a55 85ff
        test edi, edi
        //00424a57 7415
        je lighting_424a6e
        //00424a59 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //00424a5f 33d2
        xor edx, edx
        //00424a61 895708
        mov dword ptr [edi + 8], edx
        //00424a64 895704
        mov dword ptr [edi + 4], edx
        //00424a67 8917
        mov dword ptr [edi], edx
        //00424a69 894f0c
        mov dword ptr [edi + 0ch], ecx
        //00424a6c eb02
        jmp lighting_424a70
        lighting_424a6e:
        //00424a6e 33ff
        xor edi, edi
        lighting_424a70:
        //00424a70 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //00424a73 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //00424a76 893cca
        mov dword ptr [edx + ecx*8], edi
        //00424a79 e9d1feffff
        jmp lighting_42494f
        lighting_424a7e:
        //00424a7e 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //00424a81 8d4a08
        lea ecx, [edx + 8]
        //00424a84 8d4204
        lea eax, [edx + 4]
        //00424a87 6a08
        push 8
        //00424a89 6a00
        push 0
        //00424a8b 6a04
        push 4
        //00424a8d 6a01
        push 1
        //00424a8f ff7204
        push dword ptr [edx + 4]
        //00424a92 ff720c
        push dword ptr [edx + 0ch]
        //00424a95 50
        push eax
        //00424a96 e8d5223700
        call insertArray
        //00424a9b 8945dc
        mov dword ptr [ebp - 024h], eax
        //00424a9e 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00424aa1 8b5808
        mov ebx, dword ptr [eax + 8]
        //00424aa4 e992fdffff
        jmp lighting_42483b
        lighting_424aa9:
        //00424aa9 03c0
        add eax, eax
        //00424aab 03c0
        add eax, eax
        //00424aad 8945dc
        mov dword ptr [ebp - 024h], eax
        //00424ab0 e91afeffff
        jmp lighting_4248cf
        lighting_424ab5:
        //00424ab5 33c0
        xor eax, eax
        //00424ab7 8945e4
        mov dword ptr [ebp - 01ch], eax
        //00424aba e92ef9ffff
        jmp lighting_4243ed
        lighting_424abf:
        //00424abf b920c59b00
        mov ecx, offset lightingData009bc520
        //00424ac4 e9f8f7ffff
        jmp lighting_4242c1
    }
}
