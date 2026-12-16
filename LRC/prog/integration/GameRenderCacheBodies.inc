extern "C" {
void __cdecl lrcRenderCacheHandler0064f188();
void __cdecl lrcRenderCacheHandler0064f364();
void __cdecl lrcRenderCacheHandler00650058();
void __cdecl lrcRenderCacheHandler00650114();
void __cdecl lrcRenderCacheHandler0065cbb0();
}
void cacheNative0064c0e0();
void cacheNative0064c1c4();
void cacheNative0064c1d0();
void cacheNative0064ce08();
void cacheNative0064f030();
void cacheNative0064f068();
void cacheNative0064f08c();
void cacheNative0064f134();
void cacheNative0064f160();
void cacheNative0064f170();
void cacheNative0064f180();
void cacheNative0064f188();
void cacheNative0064f364();
void cacheNative0064f3c0();
void cacheNative0064f3d0();
void cacheNative0064f3d8();
void cacheNative0064fc1c();
void cacheNative0064fdc8();
void cacheNative0064fee8();
void cacheNative0064ffe8();
void cacheNative00650058();
void cacheNative00650114();
void cacheNative00664f9c();
void cacheNative0065cbb0();
const std::uint8_t cacheData009be0b8[19] = {0x44,0x72,0x69,0x76,0x65,0x72,0x33,0x64,0x20,0x65,0x72,0x72,0x6f,0x72,0x3a,0xa,0x25,0x73,0x0};
const std::uint8_t cacheData009f2844[41] = {0x2e,0x2e,0x2f,0x2e,0x2e,0x5c,0x70,0x72,0x6f,0x67,0x2f,0x65,0x6e,0x67,0x69,0x6e,0x65,0x2f,0x53,0x68,0x61,0x64,0x65,0x72,0x73,0x5c,0x53,0x68,0x61,0x64,0x65,0x72,0x4d,0x65,0x73,0x68,0x2e,0x63,0x70,0x70,0x0};
const std::uint8_t cacheData009f2fb0[41] = {0x2e,0x2e,0x2f,0x2e,0x2e,0x5c,0x70,0x72,0x6f,0x67,0x2f,0x65,0x6e,0x67,0x69,0x6e,0x65,0x2f,0x53,0x68,0x61,0x64,0x65,0x72,0x73,0x5c,0x52,0x45,0x6c,0x65,0x6d,0x43,0x61,0x63,0x68,0x65,0x2e,0x63,0x70,0x70,0x0};
const std::uint8_t cacheData009f2fdc[33] = {0x63,0x61,0x6e,0x6e,0x6f,0x74,0x20,0x61,0x64,0x64,0x49,0x74,0x65,0x6d,0x20,0x2d,0x20,0x63,0x61,0x63,0x68,0x65,0x20,0x64,0x69,0x73,0x61,0x62,0x6c,0x65,0x64,0x21,0x0};
const std::uint8_t cacheData009f5504[38] = {0x2e,0x2e,0x2f,0x2e,0x2e,0x5c,0x70,0x72,0x6f,0x67,0x2f,0x65,0x6e,0x67,0x69,0x6e,0x65,0x2f,0x53,0x68,0x61,0x64,0x65,0x72,0x73,0x5c,0x73,0x68,0x61,0x64,0x65,0x72,0x73,0x2e,0x63,0x70,0x70,0x0};
__declspec(naked) void cacheNative0064c0e0() {
    __asm {
        //0064c0e0 57
        push edi
        //0064c0e1 55
        push ebp
        //0064c0e2 8be9
        mov ebp, ecx
        //0064c0e4 8b0d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov ecx, dword ptr [edx]
        pop edx
        //0064c0ea 8b01
        mov eax, dword ptr [ecx]
        //0064c0ec 6a00
        push 0
        //0064c0ee ff7510
        push dword ptr [ebp + 010h]
        //0064c0f1 ff903c010000
        call dword ptr [eax + 013ch]
        //0064c0f7 85c0
        test eax, eax
        //0064c0f9 0f8495000000
        je cache_64c194
        cache_64c0ff:
        //0064c0ff 8b3d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov edi, dword ptr [edx]
        pop edx
        //0064c105 8bcd
        mov ecx, ebp
        //0064c107 e8b8000000
        call cacheNative0064c1c4
        //0064c10c 8b17
        mov edx, dword ptr [edi]
        //0064c10e 8bcf
        mov ecx, edi
        //0064c110 50
        push eax
        //0064c111 ff9248010000
        call dword ptr [edx + 0148h]
        //0064c117 85c0
        test eax, eax
        //0064c119 744f
        je cache_64c16a
        cache_64c11b:
        //0064c11b 8b3d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov edi, dword ptr [edx]
        pop edx
        //0064c121 8bcd
        mov ecx, ebp
        //0064c123 e8a8000000
        call cacheNative0064c1d0
        //0064c128 8b17
        mov edx, dword ptr [edi]
        //0064c12a 8bcf
        mov ecx, edi
        //0064c12c 50
        push eax
        //0064c12d ff750c
        push dword ptr [ebp + 0ch]
        //0064c130 6a00
        push 0
        //0064c132 ff9238010000
        call dword ptr [edx + 0138h]
        //0064c138 85c0
        test eax, eax
        //0064c13a 7403
        je cache_64c13f
        //0064c13c 5d
        pop ebp
        //0064c13d 5f
        pop edi
        //0064c13e c3
        ret
        cache_64c13f:
        //0064c13f b944289f00
        mov ecx, offset cacheData009f2844
        //0064c144 bada040000
        mov edx, 04dah
        //0064c149 e80e841400
        call cacheDiagnosticContext
        //0064c14e 8b0d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov ecx, dword ptr [edx]
        pop edx
        //0064c154 8b01
        mov eax, dword ptr [ecx]
        //0064c156 ff5010
        call dword ptr [eax + 010h]
        //0064c159 50
        push eax
        //0064c15a 68b8e09b00
        push offset cacheData009be0b8
        //0064c15f e838811400
        call cacheDiagnosticFatal
        //0064c164 83c408
        add esp, 8
        //0064c167 5d
        pop ebp
        //0064c168 5f
        pop edi
        //0064c169 c3
        ret
        cache_64c16a:
        //0064c16a b944289f00
        mov ecx, offset cacheData009f2844
        //0064c16f bad9040000
        mov edx, 04d9h
        //0064c174 e8e3831400
        call cacheDiagnosticContext
        //0064c179 8b0d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov ecx, dword ptr [edx]
        pop edx
        //0064c17f 8b01
        mov eax, dword ptr [ecx]
        //0064c181 ff5010
        call dword ptr [eax + 010h]
        //0064c184 50
        push eax
        //0064c185 68b8e09b00
        push offset cacheData009be0b8
        //0064c18a e80d811400
        call cacheDiagnosticFatal
        //0064c18f 83c408
        add esp, 8
        //0064c192 eb87
        jmp cache_64c11b
        cache_64c194:
        //0064c194 b944289f00
        mov ecx, offset cacheData009f2844
        //0064c199 bad8040000
        mov edx, 04d8h
        //0064c19e e8b9831400
        call cacheDiagnosticContext
        //0064c1a3 8b0d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov ecx, dword ptr [edx]
        pop edx
        //0064c1a9 8b01
        mov eax, dword ptr [ecx]
        //0064c1ab ff5010
        call dword ptr [eax + 010h]
        //0064c1ae 50
        push eax
        //0064c1af 68b8e09b00
        push offset cacheData009be0b8
        //0064c1b4 e8e3801400
        call cacheDiagnosticFatal
        //0064c1b9 83c408
        add esp, 8
        //0064c1bc e93effffff
        jmp cache_64c0ff
    }
}
__declspec(naked) void cacheNative0064c1c4() {
    __asm {
        //0064c1c4 8b4914
        mov ecx, dword ptr [ecx + 014h]
        //0064c1c7 e8e48a0100
        call cacheDeclarationHandle
        //0064c1cc c3
        ret
    }
}
__declspec(naked) void cacheNative0064c1d0() {
    __asm {
        //0064c1d0 8b4914
        mov ecx, dword ptr [ecx + 014h]
        //0064c1d3 e8e88a0100
        call cacheDeclarationStride
        //0064c1d8 c3
        ret
    }
}
__declspec(naked) void cacheNative0064ce08() {
    __asm {
        //0064ce08 53
        push ebx
        //0064ce09 83ec14
        sub esp, 014h
        //0064ce0c e86f230000
        call cacheNative0064f180
        //0064ce11 0fb6c0
        movzx eax, al
        //0064ce14 85c0
        test eax, eax
        //0064ce16 0f84e6000000
        je cache_64cf02
        //0064ce1c 33d2
        xor edx, edx
        //0064ce1e 8b44241c
        mov eax, dword ptr [esp + 01ch]
        //0064ce22 8b4004
        mov eax, dword ptr [eax + 4]
        //0064ce25 85c0
        test eax, eax
        //0064ce27 0f8ec6010000
        jle cache_64cff3
        //0064ce2d 8d1c12
        lea ebx, [edx + edx]
        //0064ce30 03db
        add ebx, ebx
        //0064ce32 03db
        add ebx, ebx
        //0064ce34 03db
        add ebx, ebx
        //0064ce36 03db
        add ebx, ebx
        //0064ce38 89742408
        mov dword ptr [esp + 8], esi
        //0064ce3c 897c2404
        mov dword ptr [esp + 4], edi
        //0064ce40 892c24
        mov dword ptr [esp], ebp
        //0064ce43 8bea
        mov ebp, edx
        cache_64ce45:
        //0064ce45 8b74241c
        mov esi, dword ptr [esp + 01ch]
        //0064ce49 8b7608
        mov esi, dword ptr [esi + 8]
        //0064ce4c 8d0c33
        lea ecx, [ebx + esi]
        //0064ce4f 894c240c
        mov dword ptr [esp + 0ch], ecx
        //0064ce53 833900
        cmp dword ptr [ecx], 0
        //0064ce56 0f848a000000
        je cache_64cee6
        //0064ce5c 8b443308
        mov eax, dword ptr [ebx + esi + 8]
        //0064ce60 8b4810
        mov ecx, dword ptr [eax + 010h]
        //0064ce63 8b39
        mov edi, dword ptr [ecx]
        //0064ce65 ff5724
        call dword ptr [edi + 024h]
        //0064ce68 f6c402
        test ah, 2
        //0064ce6b 740e
        je cache_64ce7b
        //0064ce6d 8b443308
        mov eax, dword ptr [ebx + esi + 8]
        //0064ce71 8b4810
        mov ecx, dword ptr [eax + 010h]
        //0064ce74 8b39
        mov edi, dword ptr [ecx]
        //0064ce76 ff5710
        call dword ptr [edi + 010h]
        //0064ce79 eb0c
        jmp cache_64ce87
        cache_64ce7b:
        //0064ce7b 8b443308
        mov eax, dword ptr [ebx + esi + 8]
        //0064ce7f 8b4810
        mov ecx, dword ptr [eax + 010h]
        //0064ce82 8b39
        mov edi, dword ptr [ecx]
        //0064ce84 ff5710
        call dword ptr [edi + 010h]
        cache_64ce87:
        //0064ce87 8b443308
        mov eax, dword ptr [ebx + esi + 8]
        //0064ce8b 8b4814
        mov ecx, dword ptr [eax + 014h]
        //0064ce8e e82d7e0100
        call cacheDeclarationStride
        //0064ce93 8b443308
        mov eax, dword ptr [ebx + esi + 8]
        //0064ce97 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //0064ce9a 8b39
        mov edi, dword ptr [ecx]
        //0064ce9c ff5710
        call dword ptr [edi + 010h]
        //0064ce9f e8e4220000
        call cacheNative0064f188
        //0064cea4 8bf8
        mov edi, eax
        //0064cea6 8b44240c
        mov eax, dword ptr [esp + 0ch]
        //0064ceaa 8907
        mov dword ptr [edi], eax
        //0064ceac 8b4c3304
        mov ecx, dword ptr [ebx + esi + 4]
        //0064ceb0 8b31
        mov esi, dword ptr [ecx]
        //0064ceb2 ff562c
        call dword ptr [esi + 02ch]
        //0064ceb5 83f8ff
        cmp eax, -1
        //0064ceb8 7409
        je cache_64cec3
        //0064ceba 8b35c44f9300
        push edx
        mov edx,dword ptr [cacheGlobal00934fc4]
        mov esi, dword ptr [edx]
        pop edx
        //0064cec0 897760
        mov dword ptr [edi + 060h], esi
        cache_64cec3:
        //0064cec3 8bcf
        mov ecx, edi
        //0064cec5 e8c2210000
        call cacheNative0064f08c
        //0064ceca 0fb6c0
        movzx eax, al
        //0064cecd 85c0
        test eax, eax
        //0064cecf 7409
        je cache_64ceda
        //0064ced1 8b44241c
        mov eax, dword ptr [esp + 01ch]
        //0064ced5 8b4004
        mov eax, dword ptr [eax + 4]
        //0064ced8 eb0c
        jmp cache_64cee6
        cache_64ceda:
        //0064ceda e8e1240000
        call cacheNative0064f3c0
        //0064cedf 8b44241c
        mov eax, dword ptr [esp + 01ch]
        //0064cee3 8b4004
        mov eax, dword ptr [eax + 4]
        cache_64cee6:
        //0064cee6 83c320
        add ebx, 020h
        //0064cee9 45
        inc ebp
        //0064ceea 3be8
        cmp ebp, eax
        //0064ceec 0f8c53ffffff
        jl cache_64ce45
        //0064cef2 8b742408
        mov esi, dword ptr [esp + 8]
        //0064cef6 8b7c2404
        mov edi, dword ptr [esp + 4]
        //0064cefa 8b2c24
        mov ebp, dword ptr [esp]
        //0064cefd e9f1000000
        jmp cache_64cff3
        cache_64cf02:
        //0064cf02 33c9
        xor ecx, ecx
        //0064cf04 33d2
        xor edx, edx
        //0064cf06 8b44241c
        mov eax, dword ptr [esp + 01ch]
        //0064cf0a 8b4004
        mov eax, dword ptr [eax + 4]
        //0064cf0d 85c0
        test eax, eax
        //0064cf0f 0f8ede000000
        jle cache_64cff3
        //0064cf15 8d1c12
        lea ebx, [edx + edx]
        //0064cf18 03db
        add ebx, ebx
        //0064cf1a 03db
        add ebx, ebx
        //0064cf1c 03db
        add ebx, ebx
        //0064cf1e 03db
        add ebx, ebx
        //0064cf20 894c240c
        mov dword ptr [esp + 0ch], ecx
        //0064cf24 89742408
        mov dword ptr [esp + 8], esi
        //0064cf28 897c2404
        mov dword ptr [esp + 4], edi
        //0064cf2c 892c24
        mov dword ptr [esp], ebp
        //0064cf2f 8bea
        mov ebp, edx
        cache_64cf31:
        //0064cf31 8b4c241c
        mov ecx, dword ptr [esp + 01ch]
        //0064cf35 8b7108
        mov esi, dword ptr [ecx + 8]
        //0064cf38 8b0c33
        mov ecx, dword ptr [ebx + esi]
        //0064cf3b 85c9
        test ecx, ecx
        //0064cf3d 0f8499000000
        je cache_64cfdc
        //0064cf43 8b7c3308
        mov edi, dword ptr [ebx + esi + 8]
        //0064cf47 8b44240c
        mov eax, dword ptr [esp + 0ch]
        //0064cf4b 3bf8
        cmp edi, eax
        //0064cf4d 7471
        je cache_64cfc0
        //0064cf4f 897c240c
        mov dword ptr [esp + 0ch], edi
        //0064cf53 8b0d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov ecx, dword ptr [edx]
        pop edx
        //0064cf59 8b01
        mov eax, dword ptr [ecx]
        //0064cf5b 6a00
        push 0
        //0064cf5d ff7710
        push dword ptr [edi + 010h]
        //0064cf60 ff903c010000
        call dword ptr [eax + 013ch]
        //0064cf66 85c0
        test eax, eax
        //0064cf68 0f84e6000000
        je cache_64d054
        cache_64cf6e:
        //0064cf6e a10c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov eax, dword ptr [edx]
        pop edx
        //0064cf73 8bcf
        mov ecx, edi
        //0064cf75 89442410
        mov dword ptr [esp + 010h], eax
        //0064cf79 e846f2ffff
        call cacheNative0064c1c4
        //0064cf7e 8bd0
        mov edx, eax
        //0064cf80 8b4c2410
        mov ecx, dword ptr [esp + 010h]
        //0064cf84 8b01
        mov eax, dword ptr [ecx]
        //0064cf86 52
        push edx
        //0064cf87 ff9048010000
        call dword ptr [eax + 0148h]
        //0064cf8d 85c0
        test eax, eax
        //0064cf8f 0f8492000000
        je cache_64d027
        cache_64cf95:
        //0064cf95 a10c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov eax, dword ptr [edx]
        pop edx
        //0064cf9a 8bcf
        mov ecx, edi
        //0064cf9c 89442410
        mov dword ptr [esp + 010h], eax
        //0064cfa0 e82bf2ffff
        call cacheNative0064c1d0
        //0064cfa5 8bd0
        mov edx, eax
        //0064cfa7 8b4c2410
        mov ecx, dword ptr [esp + 010h]
        //0064cfab 8b01
        mov eax, dword ptr [ecx]
        //0064cfad 52
        push edx
        //0064cfae ff770c
        push dword ptr [edi + 0ch]
        //0064cfb1 6a00
        push 0
        //0064cfb3 ff9038010000
        call dword ptr [eax + 0138h]
        //0064cfb9 85c0
        test eax, eax
        //0064cfbb 743d
        je cache_64cffa
        //0064cfbd 8b0c33
        mov ecx, dword ptr [ebx + esi]
        cache_64cfc0:
        //0064cfc0 8b01
        mov eax, dword ptr [ecx]
        //0064cfc2 ff74331c
        push dword ptr [ebx + esi + 01ch]
        //0064cfc6 ff743318
        push dword ptr [ebx + esi + 018h]
        //0064cfca ff743314
        push dword ptr [ebx + esi + 014h]
        //0064cfce ff743310
        push dword ptr [ebx + esi + 010h]
        //0064cfd2 ff5024
        call dword ptr [eax + 024h]
        //0064cfd5 8b44241c
        mov eax, dword ptr [esp + 01ch]
        //0064cfd9 8b4004
        mov eax, dword ptr [eax + 4]
        cache_64cfdc:
        //0064cfdc 83c320
        add ebx, 020h
        //0064cfdf 45
        inc ebp
        //0064cfe0 3be8
        cmp ebp, eax
        //0064cfe2 0f8c49ffffff
        jl cache_64cf31
        //0064cfe8 8b742408
        mov esi, dword ptr [esp + 8]
        //0064cfec 8b7c2404
        mov edi, dword ptr [esp + 4]
        //0064cff0 8b2c24
        mov ebp, dword ptr [esp]
        cache_64cff3:
        //0064cff3 83c414
        add esp, 014h
        //0064cff6 5b
        pop ebx
        //0064cff7 c20400
        ret 4
        cache_64cffa:
        //0064cffa b944289f00
        mov ecx, offset cacheData009f2844
        //0064cfff bada040000
        mov edx, 04dah
        //0064d004 e853751400
        call cacheDiagnosticContext
        //0064d009 8b0d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov ecx, dword ptr [edx]
        pop edx
        //0064d00f 8b01
        mov eax, dword ptr [ecx]
        //0064d011 ff5010
        call dword ptr [eax + 010h]
        //0064d014 50
        push eax
        //0064d015 68b8e09b00
        push offset cacheData009be0b8
        //0064d01a e87d721400
        call cacheDiagnosticFatal
        //0064d01f 83c408
        add esp, 8
        //0064d022 8b0c33
        mov ecx, dword ptr [ebx + esi]
        //0064d025 eb99
        jmp cache_64cfc0
        cache_64d027:
        //0064d027 b944289f00
        mov ecx, offset cacheData009f2844
        //0064d02c bad9040000
        mov edx, 04d9h
        //0064d031 e826751400
        call cacheDiagnosticContext
        //0064d036 8b0d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov ecx, dword ptr [edx]
        pop edx
        //0064d03c 8b01
        mov eax, dword ptr [ecx]
        //0064d03e ff5010
        call dword ptr [eax + 010h]
        //0064d041 50
        push eax
        //0064d042 68b8e09b00
        push offset cacheData009be0b8
        //0064d047 e850721400
        call cacheDiagnosticFatal
        //0064d04c 83c408
        add esp, 8
        //0064d04f e941ffffff
        jmp cache_64cf95
        cache_64d054:
        //0064d054 b944289f00
        mov ecx, offset cacheData009f2844
        //0064d059 bad8040000
        mov edx, 04d8h
        //0064d05e e8f9741400
        call cacheDiagnosticContext
        //0064d063 8b0d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov ecx, dword ptr [edx]
        pop edx
        //0064d069 8b01
        mov eax, dword ptr [ecx]
        //0064d06b ff5010
        call dword ptr [eax + 010h]
        //0064d06e 50
        push eax
        //0064d06f 68b8e09b00
        push offset cacheData009be0b8
        //0064d074 e823721400
        call cacheDiagnosticFatal
        //0064d079 83c408
        add esp, 8
        //0064d07c e9edfeffff
        jmp cache_64cf6e
    }
}
__declspec(naked) void cacheNative0064f030() {
    __asm {
        //0064f030 0fb615c4b59200
        push eax
        mov eax,dword ptr [cacheGlobal0092b5c4]
        movzx edx, byte ptr [eax]
        pop eax
        //0064f037 0fb6c1
        movzx eax, cl
        //0064f03a 3bc2
        cmp eax, edx
        //0064f03c 7424
        je cache_64f062
        //0064f03e 880dc4b59200
        push edx
        mov edx,dword ptr [cacheGlobal0092b5c4]
        mov byte ptr [edx], cl
        pop edx
        //0064f044 0fb6c9
        movzx ecx, cl
        //0064f047 85c9
        test ecx, ecx
        //0064f049 740c
        je cache_64f057
        //0064f04b e818000000
        call cacheNative0064f068
        //0064f050 0fb60dc4b59200
        push edx
        mov edx,dword ptr [cacheGlobal0092b5c4]
        movzx ecx, byte ptr [edx]
        pop edx
        cache_64f057:
        //0064f057 85c9
        test ecx, ecx
        //0064f059 b800000000
        mov eax, 0
        //0064f05e 0f94c0
        sete al
        //0064f061 c3
        ret
        cache_64f062:
        //0064f062 8bc2
        mov eax, edx
        //0064f064 c3
        ret
    }
}
__declspec(naked) void cacheNative0064f068() {
    __asm {
        //0064f068 33c0
        xor eax, eax
        //0064f06a a3a8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348a8]
        mov dword ptr [edx], eax
        pop edx
        //0064f06f a2ac489300
        push edx
        mov edx,dword ptr [cacheGlobal009348ac]
        mov byte ptr [edx], al
        pop edx
        //0064f074 a3e0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348e0]
        mov dword ptr [edx], eax
        pop edx
        //0064f079 a3e4489300
        push edx
        mov edx,dword ptr [cacheGlobal009348e4]
        mov dword ptr [edx], eax
        pop edx
        //0064f07e c705c8b59200ffffffff
        push edx
        mov edx,dword ptr [cacheGlobal0092b5c8]
        mov dword ptr [edx], 0ffffffffh
        pop edx
        //0064f088 c3
        ret
    }
}
__declspec(naked) void cacheNative0064f08c() {
    __asm {
        //0064f08c 56
        push esi
        //0064f08d 8bf1
        mov esi, ecx
        //0064f08f 8b16
        mov edx, dword ptr [esi]
        //0064f091 8b0a
        mov ecx, dword ptr [edx]
        //0064f093 8b01
        mov eax, dword ptr [ecx]
        //0064f095 8d5640
        lea edx, [esi + 040h]
        //0064f098 52
        push edx
        //0064f099 ff501c
        call dword ptr [eax + 01ch]
        //0064f09c 0fb6c0
        movzx eax, al
        //0064f09f 85c0
        test eax, eax
        //0064f0a1 0f8488000000
        je cache_64f12f
        //0064f0a7 0fb605ac489300
        push edx
        mov edx,dword ptr [cacheGlobal009348ac]
        movzx eax, byte ptr [edx]
        pop edx
        //0064f0ae 8b15e0489300
        push eax
        mov eax,dword ptr [cacheGlobal009348e0]
        mov edx, dword ptr [eax]
        pop eax
        //0064f0b4 85d2
        test edx, edx
        //0064f0b6 88463c
        mov byte ptr [esi + 03ch], al
        //0064f0b9 895638
        mov dword ptr [esi + 038h], edx
        //0064f0bc 7461
        je cache_64f11f
        //0064f0be a1b0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348b0]
        mov eax, dword ptr [edx]
        pop edx
        //0064f0c3 894608
        mov dword ptr [esi + 8], eax
        //0064f0c6 8b15b4489300
        push eax
        mov eax,dword ptr [cacheGlobal009348b4]
        mov edx, dword ptr [eax]
        pop eax
        //0064f0cc 89560c
        mov dword ptr [esi + 0ch], edx
        //0064f0cf a1b8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348b8]
        mov eax, dword ptr [edx]
        pop edx
        //0064f0d4 894610
        mov dword ptr [esi + 010h], eax
        //0064f0d7 a1bc489300
        push edx
        mov edx,dword ptr [cacheGlobal009348bc]
        mov eax, dword ptr [edx]
        pop edx
        //0064f0dc 894614
        mov dword ptr [esi + 014h], eax
        //0064f0df a1c0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348c0]
        mov eax, dword ptr [edx]
        pop edx
        //0064f0e4 894618
        mov dword ptr [esi + 018h], eax
        //0064f0e7 a1c4489300
        push edx
        mov edx,dword ptr [cacheGlobal009348c4]
        mov eax, dword ptr [edx]
        pop edx
        //0064f0ec 89461c
        mov dword ptr [esi + 01ch], eax
        //0064f0ef a1c8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348c8]
        mov eax, dword ptr [edx]
        pop edx
        //0064f0f4 894620
        mov dword ptr [esi + 020h], eax
        //0064f0f7 a1cc489300
        push edx
        mov edx,dword ptr [cacheGlobal009348cc]
        mov eax, dword ptr [edx]
        pop edx
        //0064f0fc 894624
        mov dword ptr [esi + 024h], eax
        //0064f0ff a1d0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348d0]
        mov eax, dword ptr [edx]
        pop edx
        //0064f104 894628
        mov dword ptr [esi + 028h], eax
        //0064f107 a1d4489300
        push edx
        mov edx,dword ptr [cacheGlobal009348d4]
        mov eax, dword ptr [edx]
        pop edx
        //0064f10c 89462c
        mov dword ptr [esi + 02ch], eax
        //0064f10f a1d8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348d8]
        mov eax, dword ptr [edx]
        pop edx
        //0064f114 894630
        mov dword ptr [esi + 030h], eax
        //0064f117 a1dc489300
        push edx
        mov edx,dword ptr [cacheGlobal009348dc]
        mov eax, dword ptr [edx]
        pop edx
        //0064f11c 894634
        mov dword ptr [esi + 034h], eax
        cache_64f11f:
        //0064f11f 8b15c8b59200
        push eax
        mov eax,dword ptr [cacheGlobal0092b5c8]
        mov edx, dword ptr [eax]
        pop eax
        //0064f125 b801000000
        mov eax, 1
        //0064f12a 895604
        mov dword ptr [esi + 4], edx
        //0064f12d 5e
        pop esi
        //0064f12e c3
        ret
        cache_64f12f:
        //0064f12f 33c0
        xor eax, eax
        //0064f131 5e
        pop esi
        //0064f132 c3
        ret
    }
}
__declspec(naked) void cacheNative0064f134() {
    __asm {
        //0064f134 33c0
        xor eax, eax
        //0064f136 a388489300
        push edx
        mov edx,dword ptr [cacheGlobal00934888]
        mov dword ptr [edx], eax
        pop edx
        //0064f13b a38c489300
        push edx
        mov edx,dword ptr [cacheGlobal0093488c]
        mov dword ptr [edx], eax
        pop edx
        //0064f140 a390489300
        push edx
        mov edx,dword ptr [cacheGlobal00934890]
        mov dword ptr [edx], eax
        pop edx
        //0064f145 a394489300
        push edx
        mov edx,dword ptr [cacheGlobal00934894]
        mov dword ptr [edx], eax
        pop edx
        //0064f14a a398489300
        push edx
        mov edx,dword ptr [cacheGlobal00934898]
        mov dword ptr [edx], eax
        pop edx
        //0064f14f a39c489300
        push edx
        mov edx,dword ptr [cacheGlobal0093489c]
        mov dword ptr [edx], eax
        pop edx
        //0064f154 a3a0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348a0]
        mov dword ptr [edx], eax
        pop edx
        //0064f159 a3a4489300
        push edx
        mov edx,dword ptr [cacheGlobal009348a4]
        mov dword ptr [edx], eax
        pop edx
        //0064f15e c3
        ret
    }
}
__declspec(naked) void cacheNative0064f160() {
    __asm {
        //0064f160 83058848930001
        push edx
        mov edx,dword ptr [cacheGlobal00934888]
        add dword ptr [edx], 1
        pop edx
        //0064f167 83158c48930000
        push edx
        mov edx,dword ptr [cacheGlobal0093488c]
        adc dword ptr [edx], 0
        pop edx
        //0064f16e c3
        ret
    }
}
__declspec(naked) void cacheNative0064f170() {
    __asm {
        //0064f170 83059048930001
        push edx
        mov edx,dword ptr [cacheGlobal00934890]
        add dword ptr [edx], 1
        pop edx
        //0064f177 83159448930000
        push edx
        mov edx,dword ptr [cacheGlobal00934894]
        adc dword ptr [edx], 0
        pop edx
        //0064f17e c3
        ret
    }
}
__declspec(naked) void cacheNative0064f180() {
    __asm {
        //0064f180 0fb605c4b59200
        push edx
        mov edx,dword ptr [cacheGlobal0092b5c4]
        movzx eax, byte ptr [edx]
        pop edx
        //0064f187 c3
        ret
    }
}
__declspec(naked) void cacheNative0064f188() {
    __asm {
        //0064f188 55
        push ebp
        //0064f189 8bec
        mov ebp, esp
        //0064f18b 6aff
        push -1
        //0064f18d 6858f36400
        push offset lrcRenderCacheHandler0064f188
        //0064f192 64a100000000
        mov eax, dword ptr fs:[0]
        //0064f198 50
        push eax
        //0064f199 64892500000000
        mov dword ptr fs:[0], esp
        //0064f1a0 83ec14
        sub esp, 014h
        //0064f1a3 8965f0
        mov dword ptr [ebp - 010h], esp
        //0064f1a6 897de0
        mov dword ptr [ebp - 020h], edi
        //0064f1a9 8975e4
        mov dword ptr [ebp - 01ch], esi
        //0064f1ac 895de8
        mov dword ptr [ebp - 018h], ebx
        //0064f1af 0fb605c4b59200
        push edx
        mov edx,dword ptr [cacheGlobal0092b5c4]
        movzx eax, byte ptr [edx]
        pop edx
        //0064f1b6 85c0
        test eax, eax
        //0064f1b8 0f847b010000
        je cache_64f339
        cache_64f1be:
        //0064f1be a1a8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348a8]
        mov eax, dword ptr [edx]
        pop edx
        //0064f1c3 3b05ec489300
        push edx
        mov edx,dword ptr [cacheGlobal009348ec]
        cmp eax, dword ptr [edx]
        pop edx
        //0064f1c9 7434
        je cache_64f1ff
        cache_64f1cb:
        //0064f1cb 8d5001
        lea edx, [eax + 1]
        //0064f1ce 8d0c00
        lea ecx, [eax + eax]
        //0064f1d1 03c9
        add ecx, ecx
        //0064f1d3 8915a8489300
        push eax
        mov eax,dword ptr [cacheGlobal009348a8]
        mov dword ptr [eax], edx
        pop eax
        //0064f1d9 2bc8
        sub ecx, eax
        //0064f1db 8d04c8
        lea eax, [eax + ecx*8]
        //0064f1de 03c0
        add eax, eax
        //0064f1e0 03c0
        add eax, eax
        //0064f1e2 8b7de0
        mov edi, dword ptr [ebp - 020h]
        //0064f1e5 0305f0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f0]
        add eax, dword ptr [edx]
        pop edx
        //0064f1eb 8b75e4
        mov esi, dword ptr [ebp - 01ch]
        //0064f1ee 8b5de8
        mov ebx, dword ptr [ebp - 018h]
        //0064f1f1 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0064f1f4 64890d00000000
        mov dword ptr fs:[0], ecx
        //0064f1fb 8be5
        mov esp, ebp
        //0064f1fd 5d
        pop ebp
        //0064f1fe c3
        ret
        cache_64f1ff:
        //0064f1ff 8b0dec489300
        push edx
        mov edx,dword ptr [cacheGlobal009348ec]
        mov ecx, dword ptr [edx]
        pop edx
        //0064f205 8d5101
        lea edx, [ecx + 1]
        //0064f208 8b1de8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348e8]
        mov ebx, dword ptr [edx]
        pop edx
        //0064f20e 3bd3
        cmp edx, ebx
        //0064f210 7f08
        jg cache_64f21a
        //0064f212 8915ec489300
        push eax
        mov eax,dword ptr [cacheGlobal009348ec]
        mov dword ptr [eax], edx
        pop eax
        //0064f218 eb73
        jmp cache_64f28d
        cache_64f21a:
        //0064f21a 81c380000000
        add ebx, 080h
        //0064f220 3bd3
        cmp edx, ebx
        //0064f222 8b35f0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f0]
        mov esi, dword ptr [edx]
        pop edx
        //0064f228 7f02
        jg cache_64f22c
        //0064f22a 8bd3
        mov edx, ebx
        cache_64f22c:
        //0064f22c 8b1df4489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f4]
        mov ebx, dword ptr [edx]
        pop edx
        //0064f232 8d0412
        lea eax, [edx + edx]
        //0064f235 03c0
        add eax, eax
        //0064f237 2bc2
        sub eax, edx
        //0064f239 8d14c2
        lea edx, [edx + eax*8]
        //0064f23c 03d2
        add edx, edx
        //0064f23e 03d2
        add edx, edx
        //0064f240 8b3b
        mov edi, dword ptr [ebx]
        //0064f242 52
        push edx
        //0064f243 8bcb
        mov ecx, ebx
        //0064f245 56
        push esi
        //0064f246 ff571c
        call dword ptr [edi + 01ch]
        //0064f249 8bf8
        mov edi, eax
        //0064f24b 8b13
        mov edx, dword ptr [ebx]
        //0064f24d 8bcb
        mov ecx, ebx
        //0064f24f 56
        push esi
        //0064f250 ff5208
        call dword ptr [edx + 8]
        //0064f253 8bd0
        mov edx, eax
        //0064f255 81e7ff000000
        and edi, 0ffh
        //0064f25b 85ff
        test edi, edi
        //0064f25d 0f8491000000
        je cache_64f2f4
        //0064f263 8b0dec489300
        push edx
        mov edx,dword ptr [cacheGlobal009348ec]
        mov ecx, dword ptr [edx]
        pop edx
        //0064f269 b81f85eb51
        mov eax, 051eb851fh
        //0064f26e 8d5901
        lea ebx, [ecx + 1]
        //0064f271 f7e2
        mul edx
        //0064f273 c1ea05
        shr edx, 5
        //0064f276 8915e8489300
        push eax
        mov eax,dword ptr [cacheGlobal009348e8]
        mov dword ptr [eax], edx
        pop eax
        //0064f27c a1a8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348a8]
        mov eax, dword ptr [edx]
        pop edx
        //0064f281 893df0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f0]
        mov dword ptr [edx], edi
        pop edx
        //0064f287 891dec489300
        push edx
        mov edx,dword ptr [cacheGlobal009348ec]
        mov dword ptr [edx], ebx
        pop edx
        cache_64f28d:
        //0064f28d 8d5101
        lea edx, [ecx + 1]
        //0064f290 3bca
        cmp ecx, edx
        //0064f292 0f8d33ffffff
        jge cache_64f1cb
        cache_64f298:
        //0064f298 8d1c09
        lea ebx, [ecx + ecx]
        //0064f29b 03db
        add ebx, ebx
        //0064f29d 2bd9
        sub ebx, ecx
        //0064f29f 8d34d9
        lea esi, [ecx + ebx*8]
        //0064f2a2 8d3c36
        lea edi, [esi + esi]
        //0064f2a5 03ff
        add edi, edi
        //0064f2a7 8b1df0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f0]
        mov ebx, dword ptr [edx]
        pop edx
        //0064f2ad 03fb
        add edi, ebx
        //0064f2af 7439
        je cache_64f2ea
        //0064f2b1 8955ec
        mov dword ptr [ebp - 014h], edx
        //0064f2b4 33d2
        xor edx, edx
        //0064f2b6 8914b3
        mov dword ptr [ebx + esi*4], edx
        //0064f2b9 8b3d286a9b00
        mov edi, dword ptr [defaultAllocator]
        //0064f2bf c744b304ffffffff
        mov dword ptr [ebx + esi*4 + 4], 0ffffffffh
        //0064f2c7 8954b338
        mov dword ptr [ebx + esi*4 + 038h], edx
        //0064f2cb 8854b33c
        mov byte ptr [ebx + esi*4 + 03ch], dl
        //0064f2cf 8954b348
        mov dword ptr [ebx + esi*4 + 048h], edx
        //0064f2d3 8954b344
        mov dword ptr [ebx + esi*4 + 044h], edx
        //0064f2d7 8954b340
        mov dword ptr [ebx + esi*4 + 040h], edx
        //0064f2db 897cb34c
        mov dword ptr [ebx + esi*4 + 04ch], edi
        //0064f2df 8854b35c
        mov byte ptr [ebx + esi*4 + 05ch], dl
        //0064f2e3 8954b360
        mov dword ptr [ebx + esi*4 + 060h], edx
        //0064f2e7 8b55ec
        mov edx, dword ptr [ebp - 014h]
        cache_64f2ea:
        //0064f2ea 41
        inc ecx
        //0064f2eb 3bca
        cmp ecx, edx
        //0064f2ed 7ca9
        jl cache_64f298
        //0064f2ef e9d7feffff
        jmp cache_64f1cb
        cache_64f2f4:
        //0064f2f4 6880000000
        push 080h
        //0064f2f9 b9f0489300
        mov ecx, dword ptr [cacheGlobal009348f0]
        //0064f2fe bae8489300
        mov edx, dword ptr [cacheGlobal009348e8]
        //0064f303 6a00
        push 0
        //0064f305 6a64
        push 064h
        //0064f307 6a01
        push 1
        //0064f309 ff35ec489300
        push eax
        mov eax,dword ptr [cacheGlobal009348ec]
        mov eax,dword ptr [eax]
        xchg eax,dword ptr [esp]
        //0064f30f ff35f4489300
        push eax
        mov eax,dword ptr [cacheGlobal009348f4]
        mov eax,dword ptr [eax]
        xchg eax,dword ptr [esp]
        //0064f315 68ec489300
        push dword ptr [cacheGlobal009348ec]
        //0064f31a e8517a1400
        call lrc_score_host::insertArray
        //0064f31f 8bc8
        mov ecx, eax
        //0064f321 85c9
        test ecx, ecx
        //0064f323 7c0a
        jl cache_64f32f
        //0064f325 a1a8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348a8]
        mov eax, dword ptr [edx]
        pop edx
        //0064f32a e95effffff
        jmp cache_64f28d
        cache_64f32f:
        //0064f32f a1a8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348a8]
        mov eax, dword ptr [edx]
        pop edx
        //0064f334 e992feffff
        jmp cache_64f1cb
        cache_64f339:
        //0064f339 b9b02f9f00
        mov ecx, offset cacheData009f2fb0
        //0064f33e ba0a010000
        mov edx, 010ah
        //0064f343 e814521400
        call cacheDiagnosticContext
        //0064f348 68dc2f9f00
        push offset cacheData009f2fdc
        //0064f34d e84a4f1400
        call cacheDiagnosticFatal
        //0064f352 59
        pop ecx
        //0064f353 e966feffff
        jmp cache_64f1be
    }
}
__declspec(naked) void cacheNative0064f364() {
    __asm {
        //0064f364 55
        push ebp
        //0064f365 8bec
        mov ebp, esp
        //0064f367 6aff
        push -1
        //0064f369 6878018d00
        push offset lrcRenderCacheHandler0064f364
        //0064f36e 64a100000000
        mov eax, dword ptr fs:[0]
        //0064f374 50
        push eax
        //0064f375 64892500000000
        mov dword ptr fs:[0], esp
        //0064f37c 83ec14
        sub esp, 014h
        //0064f37f 8965f0
        mov dword ptr [ebp - 010h], esp
        //0064f382 897de4
        mov dword ptr [ebp - 01ch], edi
        //0064f385 8975e8
        mov dword ptr [ebp - 018h], esi
        //0064f388 895dec
        mov dword ptr [ebp - 014h], ebx
        //0064f38b 894de0
        mov dword ptr [ebp - 020h], ecx
        //0064f38e c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0064f395 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0064f39c 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //0064f39f 8b5008
        mov edx, dword ptr [eax + 8]
        //0064f3a2 85d2
        test edx, edx
        //0064f3a4 7409
        je cache_64f3af
        //0064f3a6 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //0064f3a9 8b01
        mov eax, dword ptr [ecx]
        //0064f3ab 52
        push edx
        //0064f3ac ff5024
        call dword ptr [eax + 024h]
        cache_64f3af:
        //0064f3af 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0064f3b2 64890d00000000
        mov dword ptr fs:[0], ecx
        //0064f3b9 8be5
        mov esp, ebp
        //0064f3bb 5d
        pop ebp
        //0064f3bc c3
        ret
    }
}
__declspec(naked) void cacheNative0064f3c0() {
    __asm {
        //0064f3c0 a1a8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348a8]
        mov eax, dword ptr [edx]
        pop edx
        //0064f3c5 85c0
        test eax, eax
        //0064f3c7 7e06
        jle cache_64f3cf
        //0064f3c9 48
        dec eax
        //0064f3ca a3a8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348a8]
        mov dword ptr [edx], eax
        pop edx
        cache_64f3cf:
        //0064f3cf c3
        ret
    }
}
__declspec(naked) void cacheNative0064f3d0() {
    __asm {
        //0064f3d0 ff05c8b59200
        push edx
        mov edx,dword ptr [cacheGlobal0092b5c8]
        inc dword ptr [edx]
        pop edx
        //0064f3d6 c3
        ret
    }
}
__declspec(naked) void cacheNative0064f3d8() {
    __asm {
        //0064f3d8 57
        push edi
        //0064f3d9 56
        push esi
        //0064f3da 55
        push ebp
        //0064f3db 53
        push ebx
        //0064f3dc 83ec34
        sub esp, 034h
        //0064f3df 0fb605c4b59200
        push edx
        mov edx,dword ptr [cacheGlobal0092b5c4]
        movzx eax, byte ptr [edx]
        pop edx
        //0064f3e6 85c0
        test eax, eax
        //0064f3e8 0f84fa000000
        je cache_64f4e8
        //0064f3ee 8b1da8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348a8]
        mov ebx, dword ptr [edx]
        pop edx
        //0064f3f4 85db
        test ebx, ebx
        //0064f3f6 0f84ec000000
        je cache_64f4e8
        //0064f3fc 8bc3
        mov eax, ebx
        //0064f3fe 8b35f0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f0]
        mov esi, dword ptr [edx]
        pop edx
        //0064f404 99
        cdq
        //0064f405 011da0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348a0]
        add dword ptr [edx], ebx
        pop edx
        //0064f40b 1115a4489300
        push eax
        mov eax,dword ptr [cacheGlobal009348a4]
        adc dword ptr [eax], edx
        pop eax
        //0064f411 3b1df8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f8]
        cmp ebx, dword ptr [edx]
        pop edx
        //0064f417 7f0e
        jg cache_64f427
        //0064f419 891dfc489300
        push edx
        mov edx,dword ptr [cacheGlobal009348fc]
        mov dword ptr [edx], ebx
        pop edx
        //0064f41f 8b2d00499300
        push edx
        mov edx,dword ptr [cacheGlobal00934900]
        mov ebp, dword ptr [edx]
        pop edx
        //0064f425 eb3f
        jmp cache_64f466
        cache_64f427:
        //0064f427 8b3d04499300
        push edx
        mov edx,dword ptr [cacheGlobal00934904]
        mov edi, dword ptr [edx]
        pop edx
        //0064f42d 8d141b
        lea edx, [ebx + ebx]
        //0064f430 03d2
        add edx, edx
        //0064f432 8b2f
        mov ebp, dword ptr [edi]
        //0064f434 8bcf
        mov ecx, edi
        //0064f436 52
        push edx
        //0064f437 ff3500499300
        push eax
        mov eax,dword ptr [cacheGlobal00934900]
        mov eax,dword ptr [eax]
        xchg eax,dword ptr [esp]
        //0064f43d ff5520
        call dword ptr [ebp + 020h]
        //0064f440 8be8
        mov ebp, eax
        //0064f442 8b17
        mov edx, dword ptr [edi]
        //0064f444 8bcf
        mov ecx, edi
        //0064f446 55
        push ebp
        //0064f447 ff5208
        call dword ptr [edx + 8]
        //0064f44a 85ed
        test ebp, ebp
        //0064f44c 0f84be070000
        je cache_64fc10
        //0064f452 891dfc489300
        push edx
        mov edx,dword ptr [cacheGlobal009348fc]
        mov dword ptr [edx], ebx
        pop edx
        //0064f458 c1e802
        shr eax, 2
        //0064f45b a3f8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f8]
        mov dword ptr [edx], eax
        pop edx
        //0064f460 892d00499300
        push edx
        mov edx,dword ptr [cacheGlobal00934900]
        mov dword ptr [edx], ebp
        pop edx
        cache_64f466:
        //0064f466 33c0
        xor eax, eax
        //0064f468 85db
        test ebx, ebx
        //0064f46a 0f8ea9000000
        jle cache_64f519
        //0064f470 83fb06
        cmp ebx, 6
        //0064f473 0f8c91000000
        jl cache_64f50a
        //0064f479 8d7bfa
        lea edi, [ebx - 6]
        //0064f47c 8d5001
        lea edx, [eax + 1]
        //0064f47f 8d4802
        lea ecx, [eax + 2]
        //0064f482 8954241c
        mov dword ptr [esp + 01ch], edx
        //0064f486 8d5004
        lea edx, [eax + 4]
        //0064f489 894c2418
        mov dword ptr [esp + 018h], ecx
        //0064f48d 8d4803
        lea ecx, [eax + 3]
        //0064f490 893424
        mov dword ptr [esp], esi
        //0064f493 8b742418
        mov esi, dword ptr [esp + 018h]
        //0064f497 895c2404
        mov dword ptr [esp + 4], ebx
        //0064f49b 8b5c241c
        mov ebx, dword ptr [esp + 01ch]
        //0064f49f eb06
        jmp cache_64f4a7
        cache_64f4a1:
        //0064f4a1 8b2d00499300
        push edx
        mov edx,dword ptr [cacheGlobal00934900]
        mov ebp, dword ptr [edx]
        pop edx
        cache_64f4a7:
        //0064f4a7 89448500
        mov dword ptr [ebp + eax*4], eax
        //0064f4ab 8b2d00499300
        push edx
        mov edx,dword ptr [cacheGlobal00934900]
        mov ebp, dword ptr [edx]
        pop edx
        //0064f4b1 895c8504
        mov dword ptr [ebp + eax*4 + 4], ebx
        //0064f4b5 8b2d00499300
        push edx
        mov edx,dword ptr [cacheGlobal00934900]
        mov ebp, dword ptr [edx]
        pop edx
        //0064f4bb 83c305
        add ebx, 5
        //0064f4be 89748508
        mov dword ptr [ebp + eax*4 + 8], esi
        //0064f4c2 8b2d00499300
        push edx
        mov edx,dword ptr [cacheGlobal00934900]
        mov ebp, dword ptr [edx]
        pop edx
        //0064f4c8 83c605
        add esi, 5
        //0064f4cb 894c850c
        mov dword ptr [ebp + eax*4 + 0ch], ecx
        //0064f4cf 8b2d00499300
        push edx
        mov edx,dword ptr [cacheGlobal00934900]
        mov ebp, dword ptr [edx]
        pop edx
        //0064f4d5 83c105
        add ecx, 5
        //0064f4d8 89548510
        mov dword ptr [ebp + eax*4 + 010h], edx
        //0064f4dc 83c205
        add edx, 5
        //0064f4df 83c005
        add eax, 5
        //0064f4e2 3bc7
        cmp eax, edi
        //0064f4e4 7ebb
        jle cache_64f4a1
        //0064f4e6 eb0d
        jmp cache_64f4f5
        cache_64f4e8:
        //0064f4e8 e8bbee0100
        call cacheClearBindings
        //0064f4ed 83c434
        add esp, 034h
        //0064f4f0 5b
        pop ebx
        //0064f4f1 5d
        pop ebp
        //0064f4f2 5e
        pop esi
        //0064f4f3 5f
        pop edi
        //0064f4f4 c3
        ret
        cache_64f4f5:
        //0064f4f5 8b3424
        mov esi, dword ptr [esp]
        //0064f4f8 8b5c2404
        mov ebx, dword ptr [esp + 4]
        //0064f4fc 8b2d00499300
        push edx
        mov edx,dword ptr [cacheGlobal00934900]
        mov ebp, dword ptr [edx]
        pop edx
        //0064f502 eb06
        jmp cache_64f50a
        cache_64f504:
        //0064f504 8b2d00499300
        push edx
        mov edx,dword ptr [cacheGlobal00934900]
        mov ebp, dword ptr [edx]
        pop edx
        cache_64f50a:
        //0064f50a 89448500
        mov dword ptr [ebp + eax*4], eax
        //0064f50e 40
        inc eax
        //0064f50f 3bc3
        cmp eax, ebx
        //0064f511 7cf1
        jl cache_64f504
        //0064f513 8b2d00499300
        push edx
        mov edx,dword ptr [cacheGlobal00934900]
        mov ebp, dword ptr [edx]
        pop edx
        cache_64f519:
        //0064f519 8b1dfc489300
        push edx
        mov edx,dword ptr [cacheGlobal009348fc]
        mov ebx, dword ptr [edx]
        pop edx
        //0064f51f 85ed
        test ebp, ebp
        //0064f521 0f845b010000
        je cache_64f682
        //0064f527 83fb02
        cmp ebx, 2
        //0064f52a 0f8c52010000
        jl cache_64f682
        //0064f530 89742430
        mov dword ptr [esp + 030h], esi
        //0064f534 bf01000000
        mov edi, 1
        //0064f539 8bf3
        mov esi, ebx
        //0064f53b 8b4d00
        mov ecx, dword ptr [ebp]
        //0064f53e 8bc3
        mov eax, ebx
        //0064f540 d1f8
        sar eax, 1
        //0064f542 8b548500
        mov edx, dword ptr [ebp + eax*4]
        //0064f546 83fb01
        cmp ebx, 1
        //0064f549 895500
        mov dword ptr [ebp], edx
        //0064f54c 894c8500
        mov dword ptr [ebp + eax*4], ecx
        //0064f550 8b5500
        mov edx, dword ptr [ebp]
        //0064f553 0f8ed0000000
        jle cache_64f629
        //0064f559 8d0c12
        lea ecx, [edx + edx]
        //0064f55c 03c9
        add ecx, ecx
        //0064f55e 2bca
        sub ecx, edx
        //0064f560 8d14ca
        lea edx, [edx + ecx*8]
        //0064f563 03d2
        add edx, edx
        //0064f565 03d2
        add edx, edx
        //0064f567 895c242c
        mov dword ptr [esp + 02ch], ebx
        //0064f56b 89542428
        mov dword ptr [esp + 028h], edx
        cache_64f56f:
        //0064f56f 8d143f
        lea edx, [edi + edi]
        //0064f572 8b1df0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f0]
        mov ebx, dword ptr [edx]
        pop edx
        //0064f578 89542424
        mov dword ptr [esp + 024h], edx
        //0064f57c 8b54bd00
        mov edx, dword ptr [ebp + edi*4]
        //0064f580 8d0c12
        lea ecx, [edx + edx]
        //0064f583 89542420
        mov dword ptr [esp + 020h], edx
        //0064f587 03c9
        add ecx, ecx
        //0064f589 2bca
        sub ecx, edx
        //0064f58b 895c2418
        mov dword ptr [esp + 018h], ebx
        //0064f58f 8d0cca
        lea ecx, [edx + ecx*8]
        //0064f592 03c9
        add ecx, ecx
        //0064f594 03c9
        add ecx, ecx
        //0064f596 03cb
        add ecx, ebx
        //0064f598 8b542428
        mov edx, dword ptr [esp + 028h]
        //0064f59c 8d141a
        lea edx, [edx + ebx]
        //0064f59f 8954241c
        mov dword ptr [esp + 01ch], edx
        //0064f5a3 e820080000
        call cacheNative0064fdc8
        //0064f5a8 85c0
        test eax, eax
        //0064f5aa 0f8e5a060000
        jle cache_64fc0a
        //0064f5b0 4e
        dec esi
        //0064f5b1 3bfe
        cmp edi, esi
        //0064f5b3 0f8d48060000
        jge cache_64fc01
        //0064f5b9 8b5cb500
        mov ebx, dword ptr [ebp + esi*4]
        //0064f5bd 8d141b
        lea edx, [ebx + ebx]
        //0064f5c0 03d2
        add edx, edx
        //0064f5c2 2bd3
        sub edx, ebx
        //0064f5c4 8d0cd3
        lea ecx, [ebx + edx*8]
        //0064f5c7 03c9
        add ecx, ecx
        //0064f5c9 03c9
        add ecx, ecx
        //0064f5cb 8b54241c
        mov edx, dword ptr [esp + 01ch]
        //0064f5cf 034c2418
        add ecx, dword ptr [esp + 018h]
        //0064f5d3 e8f0070000
        call cacheNative0064fdc8
        //0064f5d8 85c0
        test eax, eax
        //0064f5da 7c2e
        jl cache_64f60a
        cache_64f5dc:
        //0064f5dc 4e
        dec esi
        //0064f5dd 3bfe
        cmp edi, esi
        //0064f5df 7d25
        jge cache_64f606
        //0064f5e1 8b5cb500
        mov ebx, dword ptr [ebp + esi*4]
        //0064f5e5 8d141b
        lea edx, [ebx + ebx]
        //0064f5e8 03d2
        add edx, edx
        //0064f5ea 2bd3
        sub edx, ebx
        //0064f5ec 8d0cd3
        lea ecx, [ebx + edx*8]
        //0064f5ef 03c9
        add ecx, ecx
        //0064f5f1 03c9
        add ecx, ecx
        //0064f5f3 8b54241c
        mov edx, dword ptr [esp + 01ch]
        //0064f5f7 034c2418
        add ecx, dword ptr [esp + 018h]
        //0064f5fb e8c8070000
        call cacheNative0064fdc8
        //0064f600 85c0
        test eax, eax
        //0064f602 7dd8
        jge cache_64f5dc
        //0064f604 eb04
        jmp cache_64f60a
        cache_64f606:
        //0064f606 8b5cb500
        mov ebx, dword ptr [ebp + esi*4]
        cache_64f60a:
        //0064f60a 8b542424
        mov edx, dword ptr [esp + 024h]
        //0064f60e 8b4c2420
        mov ecx, dword ptr [esp + 020h]
        //0064f612 895c5500
        mov dword ptr [ebp + edx*2], ebx
        //0064f616 894cb500
        mov dword ptr [ebp + esi*4], ecx
        cache_64f61a:
        //0064f61a 3bfe
        cmp edi, esi
        //0064f61c 0f8c4dffffff
        jl cache_64f56f
        //0064f622 8b5c242c
        mov ebx, dword ptr [esp + 02ch]
        //0064f626 8b5500
        mov edx, dword ptr [ebp]
        cache_64f629:
        //0064f629 8d47ff
        lea eax, [edi - 1]
        //0064f62c 8b4cbdfc
        mov ecx, dword ptr [ebp + edi*4 - 4]
        //0064f630 83f801
        cmp eax, 1
        //0064f633 894d00
        mov dword ptr [ebp], ecx
        //0064f636 8954bdfc
        mov dword ptr [ebp + edi*4 - 4], edx
        //0064f63a 7e32
        jle cache_64f66e
        //0064f63c 2bde
        sub ebx, esi
        //0064f63e 83fb01
        cmp ebx, 1
        //0064f641 7f0d
        jg cache_64f650
        //0064f643 50
        push eax
        //0064f644 55
        push ebp
        //0064f645 8d4c2438
        lea ecx, [esp + 038h]
        //0064f649 e8ce050000
        call cacheNative0064fc1c
        //0064f64e eb32
        jmp cache_64f682
        cache_64f650:
        //0064f650 50
        push eax
        //0064f651 55
        push ebp
        //0064f652 8d4c2438
        lea ecx, [esp + 038h]
        //0064f656 e8c1050000
        call cacheNative0064fc1c
        //0064f65b 03f6
        add esi, esi
        //0064f65d 03f6
        add esi, esi
        //0064f65f 03ee
        add ebp, esi
        //0064f661 53
        push ebx
        //0064f662 55
        push ebp
        //0064f663 8d4c2438
        lea ecx, [esp + 038h]
        //0064f667 e8b0050000
        call cacheNative0064fc1c
        //0064f66c eb14
        jmp cache_64f682
        cache_64f66e:
        //0064f66e 8d1436
        lea edx, [esi + esi]
        //0064f671 03d2
        add edx, edx
        //0064f673 03ea
        add ebp, edx
        //0064f675 2bde
        sub ebx, esi
        //0064f677 53
        push ebx
        //0064f678 55
        push ebp
        //0064f679 8d4c2438
        lea ecx, [esp + 038h]
        //0064f67d e89a050000
        call cacheNative0064fc1c
        cache_64f682:
        //0064f682 b9ffffffff
        mov ecx, 0ffffffffh
        //0064f687 33db
        xor ebx, ebx
        //0064f689 33ed
        xor ebp, ebp
        //0064f68b 890dd0b59200
        push edx
        mov edx,dword ptr [cacheGlobal0092b5d0]
        mov dword ptr [edx], ecx
        pop edx
        //0064f691 33d2
        xor edx, edx
        //0064f693 b8ffffffff
        mov eax, 0ffffffffh
        //0064f698 890dd4b59200
        push edx
        mov edx,dword ptr [cacheGlobal0092b5d4]
        mov dword ptr [edx], ecx
        pop edx
        //0064f69e 33c9
        xor ecx, ecx
        //0064f6a0 33f6
        xor esi, esi
        //0064f6a2 891d08499300
        push edx
        mov edx,dword ptr [cacheGlobal00934908]
        mov dword ptr [edx], ebx
        pop edx
        //0064f6a8 33ff
        xor edi, edi
        //0064f6aa c605ccb5920001
        push edx
        mov edx,dword ptr [cacheGlobal0092b5cc]
        mov byte ptr [edx], 1
        pop edx
        //0064f6b1 881dac489300
        push edx
        mov edx,dword ptr [cacheGlobal009348ac]
        mov byte ptr [edx], bl
        pop edx
        //0064f6b7 89542418
        mov dword ptr [esp + 018h], edx
        //0064f6bb baffffffff
        mov edx, 0ffffffffh
        //0064f6c0 89442414
        mov dword ptr [esp + 014h], eax
        //0064f6c4 33c0
        xor eax, eax
        //0064f6c6 89742410
        mov dword ptr [esp + 010h], esi
        //0064f6ca 33f6
        xor esi, esi
        //0064f6cc 897c240c
        mov dword ptr [esp + 0ch], edi
        //0064f6d0 33ff
        xor edi, edi
        //0064f6d2 897c2408
        mov dword ptr [esp + 8], edi
        //0064f6d6 33ff
        xor edi, edi
        //0064f6d8 893c24
        mov dword ptr [esp], edi
        //0064f6db 8b3dc44f9300
        push edx
        mov edx,dword ptr [cacheGlobal00934fc4]
        mov edi, dword ptr [edx]
        pop edx
        //0064f6e1 897c241c
        mov dword ptr [esp + 01ch], edi
        //0064f6e5 8b3da8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348a8]
        mov edi, dword ptr [edx]
        pop edx
        //0064f6eb 85ff
        test edi, edi
        //0064f6ed 891dc44f9300
        push edx
        mov edx,dword ptr [cacheGlobal00934fc4]
        mov dword ptr [edx], ebx
        pop edx
        //0064f6f3 bb00000000
        mov ebx, 0
        //0064f6f8 897c2404
        mov dword ptr [esp + 4], edi
        //0064f6fc 0f8edf040000
        jle cache_64fbe1
        //0064f702 8b0df0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f0]
        mov ecx, dword ptr [edx]
        pop edx
        //0064f708 8b3d00499300
        push edx
        mov edx,dword ptr [cacheGlobal00934900]
        mov edi, dword ptr [edx]
        pop edx
        //0064f70e 897c2424
        mov dword ptr [esp + 024h], edi
        //0064f712 894c2420
        mov dword ptr [esp + 020h], ecx
        cache_64f716:
        //0064f716 8b4c2424
        mov ecx, dword ptr [esp + 024h]
        //0064f71a 8b3c99
        mov edi, dword ptr [ecx + ebx*4]
        //0064f71d 8d0c3f
        lea ecx, [edi + edi]
        //0064f720 03c9
        add ecx, ecx
        //0064f722 2bcf
        sub ecx, edi
        //0064f724 8d0ccf
        lea ecx, [edi + ecx*8]
        //0064f727 03c9
        add ecx, ecx
        //0064f729 03c9
        add ecx, ecx
        //0064f72b 034c2420
        add ecx, dword ptr [esp + 020h]
        //0064f72f 85ed
        test ebp, ebp
        //0064f731 894c2428
        mov dword ptr [esp + 028h], ecx
        //0064f735 0f8401020000
        je cache_64f93c
        //0064f73b 8b0c24
        mov ecx, dword ptr [esp]
        //0064f73e 890d0c499300
        push edx
        mov edx,dword ptr [cacheGlobal0093490c]
        mov dword ptr [edx], ecx
        pop edx
        //0064f744 893510499300
        push edx
        mov edx,dword ptr [cacheGlobal00934910]
        mov dword ptr [edx], esi
        pop edx
        //0064f74a a314499300
        push edx
        mov edx,dword ptr [cacheGlobal00934914]
        mov dword ptr [edx], eax
        pop edx
        //0064f74f 8915d8b59200
        push eax
        mov eax,dword ptr [cacheGlobal0092b5d8]
        mov dword ptr [eax], edx
        pop eax
        //0064f755 0fb605c0b59200
        push edx
        mov edx,dword ptr [cacheGlobal0092b5c0]
        movzx eax, byte ptr [edx]
        pop edx
        //0064f75c 85c0
        test eax, eax
        //0064f75e 750c
        jne cache_64f76c
        //0064f760 8b4538
        mov eax, dword ptr [ebp + 038h]
        //0064f763 8944242c
        mov dword ptr [esp + 02ch], eax
        //0064f767 e98e000000
        jmp cache_64f7fa
        cache_64f76c:
        //0064f76c 8b4538
        mov eax, dword ptr [ebp + 038h]
        //0064f76f 8b542428
        mov edx, dword ptr [esp + 028h]
        //0064f773 3b4238
        cmp eax, dword ptr [edx + 038h]
        //0064f776 8944242c
        mov dword ptr [esp + 02ch], eax
        //0064f77a 7513
        jne cache_64f78f
        //0064f77c 8bc2
        mov eax, edx
        //0064f77e 8b10
        mov edx, dword ptr [eax]
        //0064f780 8b4a08
        mov ecx, dword ptr [edx + 8]
        //0064f783 8b4500
        mov eax, dword ptr [ebp]
        //0064f786 3b4808
        cmp ecx, dword ptr [eax + 8]
        //0064f789 0f84de030000
        je cache_64fb6d
        cache_64f78f:
        //0064f78f 33c0
        xor eax, eax
        cache_64f791:
        //0064f791 85c0
        test eax, eax
        //0064f793 7465
        je cache_64f7fa
        //0064f795 8b4c2408
        mov ecx, dword ptr [esp + 8]
        //0064f799 41
        inc ecx
        //0064f79a 8b542410
        mov edx, dword ptr [esp + 010h]
        //0064f79e 894c2408
        mov dword ptr [esp + 8], ecx
        //0064f7a2 8b442428
        mov eax, dword ptr [esp + 028h]
        //0064f7a6 890c24
        mov dword ptr [esp], ecx
        //0064f7a9 8b08
        mov ecx, dword ptr [eax]
        //0064f7ab 8b4114
        mov eax, dword ptr [ecx + 014h]
        //0064f7ae 03542414
        add edx, dword ptr [esp + 014h]
        //0064f7b2 8b7110
        mov esi, dword ptr [ecx + 010h]
        //0064f7b5 03c6
        add eax, esi
        //0064f7b7 89542410
        mov dword ptr [esp + 010h], edx
        //0064f7bb 3bd0
        cmp edx, eax
        //0064f7bd 7f04
        jg cache_64f7c3
        //0064f7bf 89442410
        mov dword ptr [esp + 010h], eax
        cache_64f7c3:
        //0064f7c3 8b442414
        mov eax, dword ptr [esp + 014h]
        //0064f7c7 3bc6
        cmp eax, esi
        //0064f7c9 7c04
        jl cache_64f7cf
        //0064f7cb 89742414
        mov dword ptr [esp + 014h], esi
        cache_64f7cf:
        //0064f7cf 8b542414
        mov edx, dword ptr [esp + 014h]
        //0064f7d3 8b442410
        mov eax, dword ptr [esp + 010h]
        //0064f7d7 2bc2
        sub eax, edx
        //0064f7d9 8b74240c
        mov esi, dword ptr [esp + 0ch]
        //0064f7dd 43
        inc ebx
        //0064f7de 89442410
        mov dword ptr [esp + 010h], eax
        //0064f7e2 03711c
        add esi, dword ptr [ecx + 01ch]
        //0064f7e5 8b4c2404
        mov ecx, dword ptr [esp + 4]
        //0064f7e9 3bd9
        cmp ebx, ecx
        //0064f7eb 8974240c
        mov dword ptr [esp + 0ch], esi
        //0064f7ef 0f8c21ffffff
        jl cache_64f716
        //0064f7f5 e98f010000
        jmp cache_64f989
        cache_64f7fa:
        //0064f7fa 8b7500
        mov esi, dword ptr [ebp]
        //0064f7fd 8d5508
        lea edx, [ebp + 8]
        //0064f800 8b4c242c
        mov ecx, dword ptr [esp + 02ch]
        //0064f804 e81fec0100
        call cacheSetTransform
        //0064f809 0fb6c0
        movzx eax, al
        //0064f80c 85c0
        test eax, eax
        //0064f80e 7407
        je cache_64f817
        //0064f810 c605ccb5920001
        push edx
        mov edx,dword ptr [cacheGlobal0092b5cc]
        mov byte ptr [edx], 1
        pop edx
        cache_64f817:
        //0064f817 0fb6453c
        movzx eax, byte ptr [ebp + 03ch]
        //0064f81b 0fb615ac489300
        push eax
        mov eax,dword ptr [cacheGlobal009348ac]
        movzx edx, byte ptr [eax]
        pop eax
        //0064f822 3bc2
        cmp eax, edx
        //0064f824 740a
        je cache_64f830
        //0064f826 a2ac489300
        push edx
        mov edx,dword ptr [cacheGlobal009348ac]
        mov byte ptr [edx], al
        pop edx
        //0064f82b e8b8060000
        call cacheNative0064fee8
        cache_64f830:
        //0064f830 8b4e08
        mov ecx, dword ptr [esi + 8]
        //0064f833 3b0d08499300
        push edx
        mov edx,dword ptr [cacheGlobal00934908]
        cmp ecx, dword ptr [edx]
        pop edx
        //0064f839 740b
        je cache_64f846
        //0064f83b 890d08499300
        push edx
        mov edx,dword ptr [cacheGlobal00934908]
        mov dword ptr [edx], ecx
        pop edx
        //0064f841 e89ac8ffff
        call cacheNative0064c0e0
        cache_64f846:
        //0064f846 8b442418
        mov eax, dword ptr [esp + 018h]
        //0064f84a 85c0
        test eax, eax
        //0064f84c 0f840d030000
        je cache_64fb5f
        //0064f852 0fb605ccb59200
        push edx
        mov edx,dword ptr [cacheGlobal0092b5cc]
        movzx eax, byte ptr [edx]
        pop edx
        //0064f859 8bc8
        mov ecx, eax
        //0064f85b 85c9
        test ecx, ecx
        //0064f85d 7578
        jne cache_64f8d7
        //0064f85f b801000000
        mov eax, 1
        //0064f864 0fb6555c
        movzx edx, byte ptr [ebp + 05ch]
        //0064f868 85d2
        test edx, edx
        //0064f86a 755f
        jne cache_64f8cb
        //0064f86c 8b542418
        mov edx, dword ptr [esp + 018h]
        //0064f870 8b4a58
        mov ecx, dword ptr [edx + 058h]
        //0064f873 3b4d58
        cmp ecx, dword ptr [ebp + 058h]
        //0064f876 740e
        je cache_64f886
        //0064f878 c605ccb5920001
        push edx
        mov edx,dword ptr [cacheGlobal0092b5cc]
        mov byte ptr [edx], 1
        pop edx
        //0064f87f b901000000
        mov ecx, 1
        //0064f884 eb51
        jmp cache_64f8d7
        cache_64f886:
        //0064f886 8d7d40
        lea edi, [ebp + 040h]
        //0064f889 8b5544
        mov edx, dword ptr [ebp + 044h]
        //0064f88c 8b442418
        mov eax, dword ptr [esp + 018h]
        //0064f890 8d4840
        lea ecx, [eax + 040h]
        //0064f893 3b5044
        cmp edx, dword ptr [eax + 044h]
        //0064f896 7407
        je cache_64f89f
        //0064f898 b801000000
        mov eax, 1
        //0064f89d eb23
        jmp cache_64f8c2
        cache_64f89f:
        //0064f89f c605ccb5920001
        push edx
        mov edx,dword ptr [cacheGlobal0092b5cc]
        mov byte ptr [edx], 1
        pop edx
        //0064f8a6 52
        push edx
        //0064f8a7 ff7108
        push dword ptr [ecx + 8]
        //0064f8aa ff7708
        push dword ptr [edi + 8]
        //0064f8ad e836071800
        call cacheCompareBytes
        //0064f8b2 83c40c
        add esp, 0ch
        //0064f8b5 85c0
        test eax, eax
        //0064f8b7 7407
        je cache_64f8c0
        //0064f8b9 b801000000
        mov eax, 1
        //0064f8be eb02
        jmp cache_64f8c2
        cache_64f8c0:
        //0064f8c0 33c0
        xor eax, eax
        cache_64f8c2:
        //0064f8c2 a2ccb59200
        push edx
        mov edx,dword ptr [cacheGlobal0092b5cc]
        mov byte ptr [edx], al
        pop edx
        //0064f8c7 8bc8
        mov ecx, eax
        //0064f8c9 eb0c
        jmp cache_64f8d7
        cache_64f8cb:
        //0064f8cb c605ccb5920001
        push edx
        mov edx,dword ptr [cacheGlobal0092b5cc]
        mov byte ptr [edx], 1
        pop edx
        //0064f8d2 b901000000
        mov ecx, 1
        cache_64f8d7:
        //0064f8d7 33d2
        xor edx, edx
        //0064f8d9 85c9
        test ecx, ecx
        //0064f8db 7512
        jne cache_64f8ef
        //0064f8dd 8b4d60
        mov ecx, dword ptr [ebp + 060h]
        //0064f8e0 3b0dc44f9300
        push edx
        mov edx,dword ptr [cacheGlobal00934fc4]
        cmp ecx, dword ptr [edx]
        pop edx
        //0064f8e6 740a
        je cache_64f8f2
        //0064f8e8 ba01000000
        mov edx, 1
        //0064f8ed eb03
        jmp cache_64f8f2
        cache_64f8ef:
        //0064f8ef 8b4d60
        mov ecx, dword ptr [ebp + 060h]
        cache_64f8f2:
        //0064f8f2 890dc44f9300
        push edx
        mov edx,dword ptr [cacheGlobal00934fc4]
        mov dword ptr [edx], ecx
        pop edx
        //0064f8f8 8b0e
        mov ecx, dword ptr [esi]
        //0064f8fa 8b39
        mov edi, dword ptr [ecx]
        //0064f8fc 896c2418
        mov dword ptr [esp + 018h], ebp
        //0064f900 83c540
        add ebp, 040h
        //0064f903 83059848930001
        push edx
        mov edx,dword ptr [cacheGlobal00934898]
        add dword ptr [edx], 1
        pop edx
        //0064f90a 83159c48930000
        push edx
        mov edx,dword ptr [cacheGlobal0093489c]
        adc dword ptr [edx], 0
        pop edx
        //0064f911 55
        push ebp
        //0064f912 52
        push edx
        //0064f913 50
        push eax
        //0064f914 ff3510499300
        push eax
        mov eax,dword ptr [cacheGlobal00934910]
        mov eax,dword ptr [eax]
        xchg eax,dword ptr [esp]
        //0064f91a ff7618
        push dword ptr [esi + 018h]
        //0064f91d ff3514499300
        push eax
        mov eax,dword ptr [cacheGlobal00934914]
        mov eax,dword ptr [eax]
        xchg eax,dword ptr [esp]
        //0064f923 ff35d8b59200
        push eax
        mov eax,dword ptr [cacheGlobal0092b5d8]
        mov eax,dword ptr [eax]
        xchg eax,dword ptr [esp]
        //0064f929 ff5720
        call dword ptr [edi + 020h]
        //0064f92c c605ccb5920000
        push edx
        mov edx,dword ptr [cacheGlobal0092b5cc]
        mov byte ptr [edx], 0
        pop edx
        //0064f933 a1a8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348a8]
        mov eax, dword ptr [edx]
        pop edx
        //0064f938 89442404
        mov dword ptr [esp + 4], eax
        cache_64f93c:
        //0064f93c 8b6c2428
        mov ebp, dword ptr [esp + 028h]
        //0064f940 8b4d00
        mov ecx, dword ptr [ebp]
        //0064f943 8b510c
        mov edx, dword ptr [ecx + 0ch]
        //0064f946 42
        inc edx
        //0064f947 8b4114
        mov eax, dword ptr [ecx + 014h]
        //0064f94a 89542408
        mov dword ptr [esp + 8], edx
        //0064f94e 8b711c
        mov esi, dword ptr [ecx + 01ch]
        //0064f951 43
        inc ebx
        //0064f952 891424
        mov dword ptr [esp], edx
        //0064f955 8b5110
        mov edx, dword ptr [ecx + 010h]
        //0064f958 8b7c2404
        mov edi, dword ptr [esp + 4]
        //0064f95c 89542414
        mov dword ptr [esp + 014h], edx
        //0064f960 3bdf
        cmp ebx, edi
        //0064f962 89442410
        mov dword ptr [esp + 010h], eax
        //0064f966 8974240c
        mov dword ptr [esp + 0ch], esi
        //0064f96a 0f8db1010000
        jge cache_64fb21
        //0064f970 8b0df0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f0]
        mov ecx, dword ptr [edx]
        pop edx
        //0064f976 8b3d00499300
        push edx
        mov edx,dword ptr [cacheGlobal00934900]
        mov edi, dword ptr [edx]
        pop edx
        //0064f97c 894c2420
        mov dword ptr [esp + 020h], ecx
        //0064f980 897c2424
        mov dword ptr [esp + 024h], edi
        //0064f984 e98dfdffff
        jmp cache_64f716
        cache_64f989:
        //0064f989 8b4c242c
        mov ecx, dword ptr [esp + 02ch]
        //0064f98d 8b442408
        mov eax, dword ptr [esp + 8]
        //0064f991 8bd6
        mov edx, esi
        //0064f993 a30c499300
        push edx
        mov edx,dword ptr [cacheGlobal0093490c]
        mov dword ptr [edx], eax
        pop edx
        //0064f998 8b5c2410
        mov ebx, dword ptr [esp + 010h]
        //0064f99c 8b742414
        mov esi, dword ptr [esp + 014h]
        //0064f9a0 891510499300
        push eax
        mov eax,dword ptr [cacheGlobal00934910]
        mov dword ptr [eax], edx
        pop eax
        //0064f9a6 891d14499300
        push edx
        mov edx,dword ptr [cacheGlobal00934914]
        mov dword ptr [edx], ebx
        pop edx
        //0064f9ac 8935d8b59200
        push edx
        mov edx,dword ptr [cacheGlobal0092b5d8]
        mov dword ptr [edx], esi
        pop edx
        cache_64f9b2:
        //0064f9b2 8b5d00
        mov ebx, dword ptr [ebp]
        //0064f9b5 8d5508
        lea edx, [ebp + 8]
        //0064f9b8 e86bea0100
        call cacheSetTransform
        //0064f9bd 0fb6c0
        movzx eax, al
        //0064f9c0 85c0
        test eax, eax
        //0064f9c2 7407
        je cache_64f9cb
        //0064f9c4 c605ccb5920001
        push edx
        mov edx,dword ptr [cacheGlobal0092b5cc]
        mov byte ptr [edx], 1
        pop edx
        cache_64f9cb:
        //0064f9cb 0fb6553c
        movzx edx, byte ptr [ebp + 03ch]
        //0064f9cf 0fb605ac489300
        push edx
        mov edx,dword ptr [cacheGlobal009348ac]
        movzx eax, byte ptr [edx]
        pop edx
        //0064f9d6 3bd0
        cmp edx, eax
        //0064f9d8 740b
        je cache_64f9e5
        //0064f9da 8815ac489300
        push edx
        mov edx,dword ptr [cacheGlobal009348ac]
        mov byte ptr [edx], dl
        pop edx
        //0064f9e0 e803050000
        call cacheNative0064fee8
        cache_64f9e5:
        //0064f9e5 8b4b08
        mov ecx, dword ptr [ebx + 8]
        //0064f9e8 3b0d08499300
        push edx
        mov edx,dword ptr [cacheGlobal00934908]
        cmp ecx, dword ptr [edx]
        pop edx
        //0064f9ee 740b
        je cache_64f9fb
        //0064f9f0 890d08499300
        push edx
        mov edx,dword ptr [cacheGlobal00934908]
        mov dword ptr [edx], ecx
        pop edx
        //0064f9f6 e8e5c6ffff
        call cacheNative0064c0e0
        cache_64f9fb:
        //0064f9fb 8b442418
        mov eax, dword ptr [esp + 018h]
        //0064f9ff 85c0
        test eax, eax
        //0064fa01 0f840c010000
        je cache_64fb13
        //0064fa07 0fb615ccb59200
        push eax
        mov eax,dword ptr [cacheGlobal0092b5cc]
        movzx edx, byte ptr [eax]
        pop eax
        //0064fa0e 8bca
        mov ecx, edx
        //0064fa10 85c9
        test ecx, ecx
        //0064fa12 7575
        jne cache_64fa89
        //0064fa14 ba01000000
        mov edx, 1
        //0064fa19 0fb6455c
        movzx eax, byte ptr [ebp + 05ch]
        //0064fa1d 85c0
        test eax, eax
        //0064fa1f 755c
        jne cache_64fa7d
        //0064fa21 8b442418
        mov eax, dword ptr [esp + 018h]
        //0064fa25 8b4858
        mov ecx, dword ptr [eax + 058h]
        //0064fa28 3b4d58
        cmp ecx, dword ptr [ebp + 058h]
        //0064fa2b 740e
        je cache_64fa3b
        //0064fa2d c605ccb5920001
        push edx
        mov edx,dword ptr [cacheGlobal0092b5cc]
        mov byte ptr [edx], 1
        pop edx
        //0064fa34 b901000000
        mov ecx, 1
        //0064fa39 eb4e
        jmp cache_64fa89
        cache_64fa3b:
        //0064fa3b 8d7540
        lea esi, [ebp + 040h]
        //0064fa3e 8b5544
        mov edx, dword ptr [ebp + 044h]
        //0064fa41 8d4840
        lea ecx, [eax + 040h]
        //0064fa44 3b5044
        cmp edx, dword ptr [eax + 044h]
        //0064fa47 7407
        je cache_64fa50
        //0064fa49 ba01000000
        mov edx, 1
        //0064fa4e eb23
        jmp cache_64fa73
        cache_64fa50:
        //0064fa50 c605ccb5920001
        push edx
        mov edx,dword ptr [cacheGlobal0092b5cc]
        mov byte ptr [edx], 1
        pop edx
        //0064fa57 52
        push edx
        //0064fa58 ff7108
        push dword ptr [ecx + 8]
        //0064fa5b ff7608
        push dword ptr [esi + 8]
        //0064fa5e e885051800
        call cacheCompareBytes
        //0064fa63 83c40c
        add esp, 0ch
        //0064fa66 85c0
        test eax, eax
        //0064fa68 7407
        je cache_64fa71
        //0064fa6a ba01000000
        mov edx, 1
        //0064fa6f eb02
        jmp cache_64fa73
        cache_64fa71:
        //0064fa71 33d2
        xor edx, edx
        cache_64fa73:
        //0064fa73 8815ccb59200
        push edx
        mov edx,dword ptr [cacheGlobal0092b5cc]
        mov byte ptr [edx], dl
        pop edx
        //0064fa79 8bca
        mov ecx, edx
        //0064fa7b eb0c
        jmp cache_64fa89
        cache_64fa7d:
        //0064fa7d c605ccb5920001
        push edx
        mov edx,dword ptr [cacheGlobal0092b5cc]
        mov byte ptr [edx], 1
        pop edx
        //0064fa84 b901000000
        mov ecx, 1
        cache_64fa89:
        //0064fa89 33c0
        xor eax, eax
        //0064fa8b 85c9
        test ecx, ecx
        //0064fa8d 7512
        jne cache_64faa1
        //0064fa8f 8b4d60
        mov ecx, dword ptr [ebp + 060h]
        //0064fa92 3b0dc44f9300
        push edx
        mov edx,dword ptr [cacheGlobal00934fc4]
        cmp ecx, dword ptr [edx]
        pop edx
        //0064fa98 740a
        je cache_64faa4
        //0064fa9a b801000000
        mov eax, 1
        //0064fa9f eb03
        jmp cache_64faa4
        cache_64faa1:
        //0064faa1 8b4d60
        mov ecx, dword ptr [ebp + 060h]
        cache_64faa4:
        //0064faa4 890dc44f9300
        push edx
        mov edx,dword ptr [cacheGlobal00934fc4]
        mov dword ptr [edx], ecx
        pop edx
        //0064faaa 8b0b
        mov ecx, dword ptr [ebx]
        //0064faac 8b31
        mov esi, dword ptr [ecx]
        //0064faae 83059848930001
        push edx
        mov edx,dword ptr [cacheGlobal00934898]
        add dword ptr [edx], 1
        pop edx
        //0064fab5 83159c48930000
        push edx
        mov edx,dword ptr [cacheGlobal0093489c]
        adc dword ptr [edx], 0
        pop edx
        //0064fabc 83c540
        add ebp, 040h
        //0064fabf 55
        push ebp
        //0064fac0 50
        push eax
        //0064fac1 52
        push edx
        //0064fac2 ff3510499300
        push eax
        mov eax,dword ptr [cacheGlobal00934910]
        mov eax,dword ptr [eax]
        xchg eax,dword ptr [esp]
        //0064fac8 ff7318
        push dword ptr [ebx + 018h]
        //0064facb ff3514499300
        push eax
        mov eax,dword ptr [cacheGlobal00934914]
        mov eax,dword ptr [eax]
        xchg eax,dword ptr [esp]
        //0064fad1 ff35d8b59200
        push eax
        mov eax,dword ptr [cacheGlobal0092b5d8]
        mov eax,dword ptr [eax]
        xchg eax,dword ptr [esp]
        //0064fad7 ff5620
        call dword ptr [esi + 020h]
        //0064fada c605ccb5920000
        push edx
        mov edx,dword ptr [cacheGlobal0092b5cc]
        mov byte ptr [edx], 0
        pop edx
        //0064fae1 0fb60dac489300
        push edx
        mov edx,dword ptr [cacheGlobal009348ac]
        movzx ecx, byte ptr [edx]
        pop edx
        cache_64fae8:
        //0064fae8 85c9
        test ecx, ecx
        //0064faea 740c
        je cache_64faf8
        //0064faec c605ac48930000
        push edx
        mov edx,dword ptr [cacheGlobal009348ac]
        mov byte ptr [edx], 0
        pop edx
        //0064faf3 e8f0030000
        call cacheNative0064fee8
        cache_64faf8:
        //0064faf8 e86bf5ffff
        call cacheNative0064f068
        //0064fafd e8a6e80100
        call cacheClearBindings
        //0064fb02 8b44241c
        mov eax, dword ptr [esp + 01ch]
        //0064fb06 a3c44f9300
        push edx
        mov edx,dword ptr [cacheGlobal00934fc4]
        mov dword ptr [edx], eax
        pop edx
        //0064fb0b 83c434
        add esp, 034h
        //0064fb0e 5b
        pop ebx
        //0064fb0f 5d
        pop ebp
        //0064fb10 5e
        pop esi
        //0064fb11 5f
        pop edi
        //0064fb12 c3
        ret
        cache_64fb13:
        //0064fb13 0fb615ccb59200
        push eax
        mov eax,dword ptr [cacheGlobal0092b5cc]
        movzx edx, byte ptr [eax]
        pop eax
        //0064fb1a 8bca
        mov ecx, edx
        //0064fb1c e968ffffff
        jmp cache_64fa89
        cache_64fb21:
        //0064fb21 8bf5
        mov esi, ebp
        //0064fb23 8b442408
        mov eax, dword ptr [esp + 8]
        //0064fb27 8b54240c
        mov edx, dword ptr [esp + 0ch]
        //0064fb2b a30c499300
        push edx
        mov edx,dword ptr [cacheGlobal0093490c]
        mov dword ptr [edx], eax
        pop edx
        //0064fb30 8b4c2410
        mov ecx, dword ptr [esp + 010h]
        //0064fb34 8b5c2414
        mov ebx, dword ptr [esp + 014h]
        //0064fb38 891510499300
        push eax
        mov eax,dword ptr [cacheGlobal00934910]
        mov dword ptr [eax], edx
        pop eax
        //0064fb3e 85f6
        test esi, esi
        //0064fb40 890d14499300
        push edx
        mov edx,dword ptr [cacheGlobal00934914]
        mov dword ptr [edx], ecx
        pop edx
        //0064fb46 891dd8b59200
        push edx
        mov edx,dword ptr [cacheGlobal0092b5d8]
        mov dword ptr [edx], ebx
        pop edx
        //0064fb4c 7408
        je cache_64fb56
        //0064fb4e 8b4e38
        mov ecx, dword ptr [esi + 038h]
        //0064fb51 e95cfeffff
        jmp cache_64f9b2
        cache_64fb56:
        //0064fb56 0fb60dac489300
        push edx
        mov edx,dword ptr [cacheGlobal009348ac]
        movzx ecx, byte ptr [edx]
        pop edx
        //0064fb5d eb89
        jmp cache_64fae8
        cache_64fb5f:
        //0064fb5f 0fb605ccb59200
        push edx
        mov edx,dword ptr [cacheGlobal0092b5cc]
        movzx eax, byte ptr [edx]
        pop edx
        //0064fb66 8bc8
        mov ecx, eax
        //0064fb68 e96afdffff
        jmp cache_64f8d7
        cache_64fb6d:
        //0064fb6d 8b4c2408
        mov ecx, dword ptr [esp + 8]
        //0064fb71 3b4a0c
        cmp ecx, dword ptr [edx + 0ch]
        //0064fb74 0f8515fcffff
        jne cache_64f78f
        //0064fb7a 8b4c2428
        mov ecx, dword ptr [esp + 028h]
        //0064fb7e 0fb6713c
        movzx esi, byte ptr [ecx + 03ch]
        //0064fb82 0fb67d3c
        movzx edi, byte ptr [ebp + 03ch]
        //0064fb86 3bf7
        cmp esi, edi
        //0064fb88 0f8501fcffff
        jne cache_64f78f
        //0064fb8e 8b12
        mov edx, dword ptr [edx]
        //0064fb90 8b08
        mov ecx, dword ptr [eax]
        //0064fb92 8b420c
        mov eax, dword ptr [edx + 0ch]
        //0064fb95 3b410c
        cmp eax, dword ptr [ecx + 0ch]
        //0064fb98 0f85f1fbffff
        jne cache_64f78f
        //0064fb9e 3bd1
        cmp edx, ecx
        //0064fba0 0f85e9fbffff
        jne cache_64f78f
        //0064fba6 8b442428
        mov eax, dword ptr [esp + 028h]
        //0064fbaa 8b4044
        mov eax, dword ptr [eax + 044h]
        //0064fbad 8d5540
        lea edx, [ebp + 040h]
        //0064fbb0 3b4544
        cmp eax, dword ptr [ebp + 044h]
        //0064fbb3 0f85d6fbffff
        jne cache_64f78f
        //0064fbb9 50
        push eax
        //0064fbba ff7208
        push dword ptr [edx + 8]
        //0064fbbd 8b442430
        mov eax, dword ptr [esp + 030h]
        //0064fbc1 ff7048
        push dword ptr [eax + 048h]
        //0064fbc4 e81f041800
        call cacheCompareBytes
        //0064fbc9 83c40c
        add esp, 0ch
        //0064fbcc 85c0
        test eax, eax
        //0064fbce 750a
        jne cache_64fbda
        //0064fbd0 b801000000
        mov eax, 1
        //0064fbd5 e9b7fbffff
        jmp cache_64f791
        cache_64fbda:
        //0064fbda 33c0
        xor eax, eax
        //0064fbdc e9b0fbffff
        jmp cache_64f791
        cache_64fbe1:
        //0064fbe1 33c0
        xor eax, eax
        //0064fbe3 a30c499300
        push edx
        mov edx,dword ptr [cacheGlobal0093490c]
        mov dword ptr [edx], eax
        pop edx
        //0064fbe8 a310499300
        push edx
        mov edx,dword ptr [cacheGlobal00934910]
        mov dword ptr [edx], eax
        pop edx
        //0064fbed a314499300
        push edx
        mov edx,dword ptr [cacheGlobal00934914]
        mov dword ptr [edx], eax
        pop edx
        //0064fbf2 c705d8b59200ffffffff
        push edx
        mov edx,dword ptr [cacheGlobal0092b5d8]
        mov dword ptr [edx], 0ffffffffh
        pop edx
        //0064fbfc e9e7feffff
        jmp cache_64fae8
        cache_64fc01:
        //0064fc01 8b5cb500
        mov ebx, dword ptr [ebp + esi*4]
        //0064fc05 e900faffff
        jmp cache_64f60a
        cache_64fc0a:
        //0064fc0a 47
        inc edi
        //0064fc0b e90afaffff
        jmp cache_64f61a
        cache_64fc10:
        //0064fc10 8b2d00499300
        push edx
        mov edx,dword ptr [cacheGlobal00934900]
        mov ebp, dword ptr [edx]
        pop edx
        //0064fc16 e94bf8ffff
        jmp cache_64f466
    }
}
__declspec(naked) void cacheNative0064fc1c() {
    __asm {
        //0064fc1c 57
        push edi
        //0064fc1d 56
        push esi
        //0064fc1e 55
        push ebp
        //0064fc1f 53
        push ebx
        //0064fc20 83ec24
        sub esp, 024h
        //0064fc23 8b542438
        mov edx, dword ptr [esp + 038h]
        //0064fc27 8b44243c
        mov eax, dword ptr [esp + 03ch]
        //0064fc2b 8bf0
        mov esi, eax
        //0064fc2d 890c24
        mov dword ptr [esp], ecx
        //0064fc30 8bda
        mov ebx, edx
        cache_64fc32:
        //0064fc32 83fe01
        cmp esi, 1
        //0064fc35 0f8e6e010000
        jle cache_64fda9
        //0064fc3b ba01000000
        mov edx, 1
        //0064fc40 8bee
        mov ebp, esi
        //0064fc42 8b3b
        mov edi, dword ptr [ebx]
        //0064fc44 8bc6
        mov eax, esi
        //0064fc46 d1f8
        sar eax, 1
        //0064fc48 8b0c83
        mov ecx, dword ptr [ebx + eax*4]
        //0064fc4b 890b
        mov dword ptr [ebx], ecx
        //0064fc4d 83fe01
        cmp esi, 1
        //0064fc50 893c83
        mov dword ptr [ebx + eax*4], edi
        //0064fc53 8b03
        mov eax, dword ptr [ebx]
        //0064fc55 0f8e0b010000
        jle cache_64fd66
        //0064fc5b 8d0c00
        lea ecx, [eax + eax]
        //0064fc5e 03c9
        add ecx, ecx
        //0064fc60 2bc8
        sub ecx, eax
        //0064fc62 8d0cc8
        lea ecx, [eax + ecx*8]
        //0064fc65 03c9
        add ecx, ecx
        //0064fc67 03c9
        add ecx, ecx
        //0064fc69 894c2408
        mov dword ptr [esp + 8], ecx
        //0064fc6d 8954240c
        mov dword ptr [esp + 0ch], edx
        //0064fc71 89742404
        mov dword ptr [esp + 4], esi
        cache_64fc75:
        //0064fc75 8b44240c
        mov eax, dword ptr [esp + 0ch]
        //0064fc79 8d3400
        lea esi, [eax + eax]
        //0064fc7c 03f6
        add esi, esi
        //0064fc7e 03f3
        add esi, ebx
        //0064fc80 8b3e
        mov edi, dword ptr [esi]
        //0064fc82 8d043f
        lea eax, [edi + edi]
        //0064fc85 89742410
        mov dword ptr [esp + 010h], esi
        //0064fc89 8b35f0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f0]
        mov esi, dword ptr [edx]
        pop edx
        //0064fc8f 03c0
        add eax, eax
        //0064fc91 897c2414
        mov dword ptr [esp + 014h], edi
        //0064fc95 2bc7
        sub eax, edi
        //0064fc97 8d0cc7
        lea ecx, [edi + eax*8]
        //0064fc9a 8974241c
        mov dword ptr [esp + 01ch], esi
        //0064fc9e 03c9
        add ecx, ecx
        //0064fca0 03c9
        add ecx, ecx
        //0064fca2 03ce
        add ecx, esi
        //0064fca4 8b442408
        mov eax, dword ptr [esp + 8]
        //0064fca8 8d1430
        lea edx, [eax + esi]
        //0064fcab 89542418
        mov dword ptr [esp + 018h], edx
        //0064fcaf e814010000
        call cacheNative0064fdc8
        //0064fcb4 85c0
        test eax, eax
        //0064fcb6 0f8e03010000
        jle cache_64fdbf
        //0064fcbc 4d
        dec ebp
        //0064fcbd 8b44240c
        mov eax, dword ptr [esp + 0ch]
        //0064fcc1 3bc5
        cmp eax, ebp
        //0064fcc3 0f8dea000000
        jge cache_64fdb3
        //0064fcc9 8d742d00
        lea esi, [ebp + ebp]
        //0064fccd 03f6
        add esi, esi
        //0064fccf 03f3
        add esi, ebx
        //0064fcd1 8b3e
        mov edi, dword ptr [esi]
        //0064fcd3 8d043f
        lea eax, [edi + edi]
        //0064fcd6 03c0
        add eax, eax
        //0064fcd8 2bc7
        sub eax, edi
        //0064fcda 8d0cc7
        lea ecx, [edi + eax*8]
        //0064fcdd 03c9
        add ecx, ecx
        //0064fcdf 03c9
        add ecx, ecx
        //0064fce1 8b542418
        mov edx, dword ptr [esp + 018h]
        //0064fce5 034c241c
        add ecx, dword ptr [esp + 01ch]
        //0064fce9 e8da000000
        call cacheNative0064fdc8
        //0064fcee 85c0
        test eax, eax
        //0064fcf0 7c54
        jl cache_64fd46
        //0064fcf2 8d742d00
        lea esi, [ebp + ebp]
        //0064fcf6 03f6
        add esi, esi
        //0064fcf8 895c2420
        mov dword ptr [esp + 020h], ebx
        cache_64fcfc:
        //0064fcfc 83c6fc
        add esi, -4
        //0064fcff 4d
        dec ebp
        //0064fd00 8b44240c
        mov eax, dword ptr [esp + 0ch]
        //0064fd04 3bc5
        cmp eax, ebp
        //0064fd06 7d30
        jge cache_64fd38
        //0064fd08 8b5c2420
        mov ebx, dword ptr [esp + 020h]
        //0064fd0c 8d1c33
        lea ebx, [ebx + esi]
        //0064fd0f 8b3b
        mov edi, dword ptr [ebx]
        //0064fd11 8d043f
        lea eax, [edi + edi]
        //0064fd14 03c0
        add eax, eax
        //0064fd16 2bc7
        sub eax, edi
        //0064fd18 8d0cc7
        lea ecx, [edi + eax*8]
        //0064fd1b 03c9
        add ecx, ecx
        //0064fd1d 03c9
        add ecx, ecx
        //0064fd1f 034c241c
        add ecx, dword ptr [esp + 01ch]
        //0064fd23 8b542418
        mov edx, dword ptr [esp + 018h]
        //0064fd27 e89c000000
        call cacheNative0064fdc8
        //0064fd2c 85c0
        test eax, eax
        //0064fd2e 7dcc
        jge cache_64fcfc
        //0064fd30 8bf3
        mov esi, ebx
        //0064fd32 8b5c2420
        mov ebx, dword ptr [esp + 020h]
        //0064fd36 eb0e
        jmp cache_64fd46
        cache_64fd38:
        //0064fd38 8b5c2420
        mov ebx, dword ptr [esp + 020h]
        //0064fd3c 8d742d00
        lea esi, [ebp + ebp]
        //0064fd40 03f6
        add esi, esi
        //0064fd42 03f3
        add esi, ebx
        //0064fd44 8b3e
        mov edi, dword ptr [esi]
        cache_64fd46:
        //0064fd46 8b442410
        mov eax, dword ptr [esp + 010h]
        //0064fd4a 8b4c2414
        mov ecx, dword ptr [esp + 014h]
        //0064fd4e 8938
        mov dword ptr [eax], edi
        //0064fd50 890e
        mov dword ptr [esi], ecx
        cache_64fd52:
        //0064fd52 8b44240c
        mov eax, dword ptr [esp + 0ch]
        //0064fd56 3bc5
        cmp eax, ebp
        //0064fd58 0f8c17ffffff
        jl cache_64fc75
        //0064fd5e 8bd0
        mov edx, eax
        //0064fd60 8b742404
        mov esi, dword ptr [esp + 4]
        //0064fd64 8b03
        mov eax, dword ptr [ebx]
        cache_64fd66:
        //0064fd66 8d7aff
        lea edi, [edx - 1]
        //0064fd69 8b4c93fc
        mov ecx, dword ptr [ebx + edx*4 - 4]
        //0064fd6d 83ff01
        cmp edi, 1
        //0064fd70 890b
        mov dword ptr [ebx], ecx
        //0064fd72 894493fc
        mov dword ptr [ebx + edx*4 - 4], eax
        //0064fd76 7e24
        jle cache_64fd9c
        //0064fd78 2bf5
        sub esi, ebp
        //0064fd7a 83fe01
        cmp esi, 1
        //0064fd7d 7f07
        jg cache_64fd86
        //0064fd7f 8bf7
        mov esi, edi
        //0064fd81 e9acfeffff
        jmp cache_64fc32
        cache_64fd86:
        //0064fd86 57
        push edi
        //0064fd87 53
        push ebx
        //0064fd88 8b4c2408
        mov ecx, dword ptr [esp + 8]
        //0064fd8c e88bfeffff
        call cacheNative0064fc1c
        //0064fd91 03ed
        add ebp, ebp
        //0064fd93 03ed
        add ebp, ebp
        //0064fd95 03dd
        add ebx, ebp
        //0064fd97 e996feffff
        jmp cache_64fc32
        cache_64fd9c:
        //0064fd9c 2bf5
        sub esi, ebp
        //0064fd9e 03ed
        add ebp, ebp
        //0064fda0 03ed
        add ebp, ebp
        //0064fda2 03dd
        add ebx, ebp
        //0064fda4 e989feffff
        jmp cache_64fc32
        cache_64fda9:
        //0064fda9 83c424
        add esp, 024h
        //0064fdac 5b
        pop ebx
        //0064fdad 5d
        pop ebp
        //0064fdae 5e
        pop esi
        //0064fdaf 5f
        pop edi
        //0064fdb0 c20800
        ret 8
        cache_64fdb3:
        //0064fdb3 8d742d00
        lea esi, [ebp + ebp]
        //0064fdb7 03f6
        add esi, esi
        //0064fdb9 03f3
        add esi, ebx
        //0064fdbb 8b3e
        mov edi, dword ptr [esi]
        //0064fdbd eb87
        jmp cache_64fd46
        cache_64fdbf:
        //0064fdbf ff44240c
        inc dword ptr [esp + 0ch]
        //0064fdc3 eb8d
        jmp cache_64fd52
    }
}
__declspec(naked) void cacheNative0064fdc8() {
    __asm {
        //0064fdc8 57
        push edi
        //0064fdc9 56
        push esi
        //0064fdca 55
        push ebp
        //0064fdcb 53
        push ebx
        //0064fdcc 83ec08
        sub esp, 8
        //0064fdcf 8bda
        mov ebx, edx
        //0064fdd1 8b5104
        mov edx, dword ptr [ecx + 4]
        //0064fdd4 85d2
        test edx, edx
        //0064fdd6 7c0b
        jl cache_64fde3
        //0064fdd8 8b4304
        mov eax, dword ptr [ebx + 4]
        //0064fddb 2bd0
        sub edx, eax
        //0064fddd 0f85da000000
        jne cache_64febd
        cache_64fde3:
        //0064fde3 8b39
        mov edi, dword ptr [ecx]
        //0064fde5 8b33
        mov esi, dword ptr [ebx]
        //0064fde7 b83f06e763
        mov eax, 063e7063fh
        //0064fdec 897c2404
        mov dword ptr [esp + 4], edi
        //0064fdf0 8b3f
        mov edi, dword ptr [edi]
        //0064fdf2 8b6f0c
        mov ebp, dword ptr [edi + 0ch]
        //0064fdf5 893424
        mov dword ptr [esp], esi
        //0064fdf8 8b36
        mov esi, dword ptr [esi]
        //0064fdfa 2b6e0c
        sub ebp, dword ptr [esi + 0ch]
        //0064fdfd f7ed
        imul ebp
        //0064fdff c1fa06
        sar edx, 6
        //0064fe02 c1fd1f
        sar ebp, 01fh
        //0064fe05 2bd5
        sub edx, ebp
        //0064fe07 85d2
        test edx, edx
        //0064fe09 0f85a4000000
        jne cache_64feb3
        //0064fe0f 2bfe
        sub edi, esi
        //0064fe11 b8abaaaa2a
        mov eax, 02aaaaaabh
        //0064fe16 f7ef
        imul edi
        //0064fe18 d1fa
        sar edx, 1
        //0064fe1a c1ff1f
        sar edi, 01fh
        //0064fe1d 2bd7
        sub edx, edi
        //0064fe1f 85d2
        test edx, edx
        //0064fe21 0f85a0000000
        jne cache_64fec7
        //0064fe27 0fb6515c
        movzx edx, byte ptr [ecx + 05ch]
        //0064fe2b 0fb6435c
        movzx eax, byte ptr [ebx + 05ch]
        //0064fe2f 2bd0
        sub edx, eax
        //0064fe31 0f85a4000000
        jne cache_64fedb
        //0064fe37 8b6958
        mov ebp, dword ptr [ecx + 058h]
        //0064fe3a b8abaaaa2a
        mov eax, 02aaaaaabh
        //0064fe3f 2b6b58
        sub ebp, dword ptr [ebx + 058h]
        //0064fe42 f7ed
        imul ebp
        //0064fe44 c1fa03
        sar edx, 3
        //0064fe47 c1fd1f
        sar ebp, 01fh
        //0064fe4a 2bd5
        sub edx, ebp
        //0064fe4c 85d2
        test edx, edx
        //0064fe4e 7559
        jne cache_64fea9
        //0064fe50 8b4144
        mov eax, dword ptr [ecx + 044h]
        //0064fe53 85c0
        test eax, eax
        //0064fe55 7418
        je cache_64fe6f
        //0064fe57 3b4344
        cmp eax, dword ptr [ebx + 044h]
        //0064fe5a 7513
        jne cache_64fe6f
        //0064fe5c 50
        push eax
        //0064fe5d ff7348
        push dword ptr [ebx + 048h]
        //0064fe60 ff7148
        push dword ptr [ecx + 048h]
        //0064fe63 e880011800
        call cacheCompareBytes
        //0064fe68 83c40c
        add esp, 0ch
        //0064fe6b 85c0
        test eax, eax
        //0064fe6d 7532
        jne cache_64fea1
        cache_64fe6f:
        //0064fe6f 8b4c2404
        mov ecx, dword ptr [esp + 4]
        //0064fe73 8b6908
        mov ebp, dword ptr [ecx + 8]
        //0064fe76 8b1c24
        mov ebx, dword ptr [esp]
        //0064fe79 2b6b08
        sub ebp, dword ptr [ebx + 8]
        //0064fe7c b8abaaaa2a
        mov eax, 02aaaaaabh
        //0064fe81 f7ed
        imul ebp
        //0064fe83 c1fa02
        sar edx, 2
        //0064fe86 c1fd1f
        sar ebp, 01fh
        //0064fe89 2bd5
        sub edx, ebp
        //0064fe8b 85d2
        test edx, edx
        //0064fe8d 7542
        jne cache_64fed1
        //0064fe8f 8bd1
        mov edx, ecx
        //0064fe91 8b420c
        mov eax, dword ptr [edx + 0ch]
        //0064fe94 8bcb
        mov ecx, ebx
        //0064fe96 2b410c
        sub eax, dword ptr [ecx + 0ch]
        //0064fe99 83c408
        add esp, 8
        //0064fe9c 5b
        pop ebx
        //0064fe9d 5d
        pop ebp
        //0064fe9e 5e
        pop esi
        //0064fe9f 5f
        pop edi
        //0064fea0 c3
        ret
        cache_64fea1:
        //0064fea1 83c408
        add esp, 8
        //0064fea4 5b
        pop ebx
        //0064fea5 5d
        pop ebp
        //0064fea6 5e
        pop esi
        //0064fea7 5f
        pop edi
        //0064fea8 c3
        ret
        cache_64fea9:
        //0064fea9 8bc2
        mov eax, edx
        //0064feab 83c408
        add esp, 8
        //0064feae 5b
        pop ebx
        //0064feaf 5d
        pop ebp
        //0064feb0 5e
        pop esi
        //0064feb1 5f
        pop edi
        //0064feb2 c3
        ret
        cache_64feb3:
        //0064feb3 8bc2
        mov eax, edx
        //0064feb5 83c408
        add esp, 8
        //0064feb8 5b
        pop ebx
        //0064feb9 5d
        pop ebp
        //0064feba 5e
        pop esi
        //0064febb 5f
        pop edi
        //0064febc c3
        ret
        cache_64febd:
        //0064febd 8bc2
        mov eax, edx
        //0064febf 83c408
        add esp, 8
        //0064fec2 5b
        pop ebx
        //0064fec3 5d
        pop ebp
        //0064fec4 5e
        pop esi
        //0064fec5 5f
        pop edi
        //0064fec6 c3
        ret
        cache_64fec7:
        //0064fec7 8bc2
        mov eax, edx
        //0064fec9 83c408
        add esp, 8
        //0064fecc 5b
        pop ebx
        //0064fecd 5d
        pop ebp
        //0064fece 5e
        pop esi
        //0064fecf 5f
        pop edi
        //0064fed0 c3
        ret
        cache_64fed1:
        //0064fed1 8bc2
        mov eax, edx
        //0064fed3 83c408
        add esp, 8
        //0064fed6 5b
        pop ebx
        //0064fed7 5d
        pop ebp
        //0064fed8 5e
        pop esi
        //0064fed9 5f
        pop edi
        //0064feda c3
        ret
        cache_64fedb:
        //0064fedb 8bc2
        mov eax, edx
        //0064fedd 83c408
        add esp, 8
        //0064fee0 5b
        pop ebx
        //0064fee1 5d
        pop ebp
        //0064fee2 5e
        pop esi
        //0064fee3 5f
        pop edi
        //0064fee4 c3
        ret
    }
}
__declspec(naked) void cacheNative0064fee8() {
    __asm {
        //0064fee8 0fb605ac489300
        push edx
        mov edx,dword ptr [cacheGlobal009348ac]
        movzx eax, byte ptr [edx]
        pop edx
        //0064feef 85c0
        test eax, eax
        //0064fef1 742c
        je cache_64ff1f
        //0064fef3 8b0d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov ecx, dword ptr [edx]
        pop edx
        //0064fef9 8b01
        mov eax, dword ptr [ecx]
        //0064fefb ba01000000
        mov edx, 1
        //0064ff00 6a03
        push 3
        //0064ff02 52
        push edx
        //0064ff03 52
        push edx
        //0064ff04 ff90fc010000
        call dword ptr [eax + 01fch]
        //0064ff0a 8b0d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov ecx, dword ptr [edx]
        pop edx
        //0064ff10 8b01
        mov eax, dword ptr [ecx]
        //0064ff12 6a00
        push 0
        //0064ff14 6a01
        push 1
        //0064ff16 6a08
        push 8
        //0064ff18 ff90f0010000
        call dword ptr [eax + 01f0h]
        //0064ff1e c3
        ret
        cache_64ff1f:
        //0064ff1f 8b0d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov ecx, dword ptr [edx]
        pop edx
        //0064ff25 8b01
        mov eax, dword ptr [ecx]
        //0064ff27 ba01000000
        mov edx, 1
        //0064ff2c 52
        push edx
        //0064ff2d 52
        push edx
        //0064ff2e 52
        push edx
        //0064ff2f ff90fc010000
        call dword ptr [eax + 01fch]
        //0064ff35 c3
        ret
    }
}
__declspec(naked) void cacheNative0064ffe8() {
    __asm {
        //0064ffe8 33c0
        xor eax, eax
        //0064ffea a318499300
        push edx
        mov edx,dword ptr [cacheGlobal00934918]
        mov dword ptr [edx], eax
        pop edx
        //0064ffef c7051c49930001000000
        push edx
        mov edx,dword ptr [cacheGlobal0093491c]
        mov dword ptr [edx], 1
        pop edx
        //0064fff9 a320499300
        push edx
        mov edx,dword ptr [cacheGlobal00934920]
        mov dword ptr [edx], eax
        pop edx
        //0064fffe e8297e1500
        call cacheRequiredAllocator
        //00650003 33d2
        xor edx, edx
        //00650005 8915f0489300
        push eax
        mov eax,dword ptr [cacheGlobal009348f0]
        mov dword ptr [eax], edx
        pop eax
        //0065000b 8915ec489300
        push eax
        mov eax,dword ptr [cacheGlobal009348ec]
        mov dword ptr [eax], edx
        pop eax
        //00650011 8915e8489300
        push eax
        mov eax,dword ptr [cacheGlobal009348e8]
        mov dword ptr [eax], edx
        pop eax
        //00650017 a3f4489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f4]
        mov dword ptr [edx], eax
        pop edx
        //0065001c 6858006500
        push offset cacheNative00650058
        //00650021 e85ae21600
        call cacheRegisterExit
        //00650026 33c0
        xor eax, eax
        //00650028 8b15286a9b00
        mov edx, dword ptr [defaultAllocator]
        //0065002e a3e0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348e0]
        mov dword ptr [edx], eax
        pop edx
        //00650033 a300499300
        push edx
        mov edx,dword ptr [cacheGlobal00934900]
        mov dword ptr [edx], eax
        pop edx
        //00650038 a3fc489300
        push edx
        mov edx,dword ptr [cacheGlobal009348fc]
        mov dword ptr [edx], eax
        pop edx
        //0065003d a3f8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f8]
        mov dword ptr [edx], eax
        pop edx
        //00650042 891504499300
        push eax
        mov eax,dword ptr [cacheGlobal00934904]
        mov dword ptr [eax], edx
        pop eax
        //00650048 6814016500
        push offset cacheNative00650114
        //0065004d e82ee21600
        call cacheRegisterExit
        //00650052 83c408
        add esp, 8
        //00650055 c3
        ret
    }
}
__declspec(naked) void cacheNative00650058() {
    __asm {
        //00650058 55
        push ebp
        //00650059 8bec
        mov ebp, esp
        //0065005b 6aff
        push -1
        //0065005d 68a6018d00
        push offset lrcRenderCacheHandler00650058
        //00650062 64a100000000
        mov eax, dword ptr fs:[0]
        //00650068 50
        push eax
        //00650069 64892500000000
        mov dword ptr fs:[0], esp
        //00650070 83ec20
        sub esp, 020h
        //00650073 8965f0
        mov dword ptr [ebp - 010h], esp
        //00650076 897de0
        mov dword ptr [ebp - 020h], edi
        //00650079 8975e4
        mov dword ptr [ebp - 01ch], esi
        //0065007c 895de8
        mov dword ptr [ebp - 018h], ebx
        //0065007f 33c0
        xor eax, eax
        //00650081 833dec48930000
        push edx
        mov edx,dword ptr [cacheGlobal009348ec]
        cmp dword ptr [edx], 0
        pop edx
        //00650088 8945ec
        mov dword ptr [ebp - 014h], eax
        //0065008b 7e5a
        jle cache_6500e7
        cache_65008d:
        //0065008d 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00650090 8d1400
        lea edx, [eax + eax]
        //00650093 03d2
        add edx, edx
        //00650095 2bd0
        sub edx, eax
        //00650097 8d0cd0
        lea ecx, [eax + edx*8]
        //0065009a 03c9
        add ecx, ecx
        //0065009c 03c9
        add ecx, ecx
        //0065009e 030df0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f0]
        add ecx, dword ptr [edx]
        pop edx
        //006500a4 894ddc
        mov dword ptr [ebp - 024h], ecx
        //006500a7 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //006500ae 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //006500b1 83c040
        add eax, 040h
        //006500b4 8945d4
        mov dword ptr [ebp - 02ch], eax
        //006500b7 c745fc01000000
        mov dword ptr [ebp - 4], 1
        //006500be c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //006500c5 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //006500c8 8b5008
        mov edx, dword ptr [eax + 8]
        //006500cb 85d2
        test edx, edx
        //006500cd 7409
        je cache_6500d8
        //006500cf 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //006500d2 8b01
        mov eax, dword ptr [ecx]
        //006500d4 52
        push edx
        //006500d5 ff5024
        call dword ptr [eax + 024h]
        cache_6500d8:
        //006500d8 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //006500db 40
        inc eax
        //006500dc 3b05ec489300
        push edx
        mov edx,dword ptr [cacheGlobal009348ec]
        cmp eax, dword ptr [edx]
        pop edx
        //006500e2 8945ec
        mov dword ptr [ebp - 014h], eax
        //006500e5 7ca6
        jl cache_65008d
        cache_6500e7:
        //006500e7 a1f0489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f0]
        mov eax, dword ptr [edx]
        pop edx
        //006500ec 85c0
        test eax, eax
        //006500ee 740c
        je cache_6500fc
        //006500f0 8b0df4489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f4]
        mov ecx, dword ptr [edx]
        pop edx
        //006500f6 8b11
        mov edx, dword ptr [ecx]
        //006500f8 50
        push eax
        //006500f9 ff5224
        call dword ptr [edx + 024h]
        cache_6500fc:
        //006500fc 8b7de0
        mov edi, dword ptr [ebp - 020h]
        //006500ff 8b75e4
        mov esi, dword ptr [ebp - 01ch]
        //00650102 8b5de8
        mov ebx, dword ptr [ebp - 018h]
        //00650105 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //00650108 64890d00000000
        mov dword ptr fs:[0], ecx
        //0065010f 8be5
        mov esp, ebp
        //00650111 5d
        pop ebp
        //00650112 c3
        ret
    }
}
__declspec(naked) void cacheNative00650114() {
    __asm {
        //00650114 55
        push ebp
        //00650115 8bec
        mov ebp, esp
        //00650117 6aff
        push -1
        //00650119 68c0018d00
        push offset lrcRenderCacheHandler00650114
        //0065011e 64a100000000
        mov eax, dword ptr fs:[0]
        //00650124 50
        push eax
        //00650125 64892500000000
        mov dword ptr fs:[0], esp
        //0065012c 83ec14
        sub esp, 014h
        //0065012f 8965f0
        mov dword ptr [ebp - 010h], esp
        //00650132 897de4
        mov dword ptr [ebp - 01ch], edi
        //00650135 8975e8
        mov dword ptr [ebp - 018h], esi
        //00650138 895dec
        mov dword ptr [ebp - 014h], ebx
        //0065013b c745e0f8489300
        push edx
        mov edx,dword ptr [cacheGlobal009348f8]
        mov dword ptr [ebp - 020h], edx
        pop edx
        //00650142 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //00650149 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //00650150 a100499300
        push edx
        mov edx,dword ptr [cacheGlobal00934900]
        mov eax, dword ptr [edx]
        pop edx
        //00650155 85c0
        test eax, eax
        //00650157 740c
        je cache_650165
        //00650159 8b0d04499300
        push edx
        mov edx,dword ptr [cacheGlobal00934904]
        mov ecx, dword ptr [edx]
        pop edx
        //0065015f 8b11
        mov edx, dword ptr [ecx]
        //00650161 50
        push eax
        //00650162 ff5224
        call dword ptr [edx + 024h]
        cache_650165:
        //00650165 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //00650168 64890d00000000
        mov dword ptr fs:[0], ecx
        //0065016f 8be5
        mov esp, ebp
        //00650171 5d
        pop ebp
        //00650172 c3
        ret
    }
}
__declspec(naked) void cacheNative00664f9c() {
    __asm {
        //00664f9c 57
        push edi
        //00664f9d 53
        push ebx
        //00664f9e 8bf9
        mov edi, ecx
        //00664fa0 0fb65c240c
        movzx ebx, byte ptr [esp + 0ch]
        //00664fa5 8b5704
        mov edx, dword ptr [edi + 4]
        //00664fa8 85d2
        test edx, edx
        //00664faa 7502
        jne cache_664fae
        //00664fac 33db
        xor ebx, ebx
        cache_664fae:
        //00664fae 85db
        test ebx, ebx
        //00664fb0 7419
        je cache_664fcb
        //00664fb2 8b0d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov ecx, dword ptr [edx]
        pop edx
        //00664fb8 8b01
        mov eax, dword ptr [ecx]
        //00664fba 6a00
        push 0
        //00664fbc 52
        push edx
        //00664fbd ff903c010000
        call dword ptr [eax + 013ch]
        //00664fc3 85c0
        test eax, eax
        //00664fc5 0f84b8000000
        je cache_665083
        cache_664fcb:
        //00664fcb 8b0d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov ecx, dword ptr [edx]
        pop edx
        //00664fd1 8b01
        mov eax, dword ptr [ecx]
        //00664fd3 ff770c
        push dword ptr [edi + 0ch]
        //00664fd6 ff9048010000
        call dword ptr [eax + 0148h]
        //00664fdc 85c0
        test eax, eax
        //00664fde 7476
        je cache_665056
        cache_664fe0:
        //00664fe0 8b0d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov ecx, dword ptr [edx]
        pop edx
        //00664fe6 8b01
        mov eax, dword ptr [ecx]
        //00664fe8 ff7710
        push dword ptr [edi + 010h]
        //00664feb ff7708
        push dword ptr [edi + 8]
        //00664fee 6a00
        push 0
        //00664ff0 ff9038010000
        call dword ptr [eax + 0138h]
        //00664ff6 85c0
        test eax, eax
        //00664ff8 7432
        je cache_66502c
        cache_664ffa:
        //00664ffa 85db
        test ebx, ebx
        //00664ffc 7418
        je cache_665016
        //00664ffe 8b0f
        mov ecx, dword ptr [edi]
        //00665000 8b01
        mov eax, dword ptr [ecx]
        //00665002 ff7720
        push dword ptr [edi + 020h]
        //00665005 ff771c
        push dword ptr [edi + 01ch]
        //00665008 ff7718
        push dword ptr [edi + 018h]
        //0066500b ff7714
        push dword ptr [edi + 014h]
        //0066500e ff5024
        call dword ptr [eax + 024h]
        //00665011 5b
        pop ebx
        //00665012 5f
        pop edi
        //00665013 c20400
        ret 4
        cache_665016:
        //00665016 8b0f
        mov ecx, dword ptr [edi]
        //00665018 8b01
        mov eax, dword ptr [ecx]
        //0066501a ff7720
        push dword ptr [edi + 020h]
        //0066501d 6aff
        push -1
        //0066501f 6a00
        push 0
        //00665021 ff7714
        push dword ptr [edi + 014h]
        //00665024 ff5024
        call dword ptr [eax + 024h]
        //00665027 5b
        pop ebx
        //00665028 5f
        pop edi
        //00665029 c20400
        ret 4
        cache_66502c:
        //0066502c b904559f00
        mov ecx, offset cacheData009f5504
        //00665031 ba0d010000
        mov edx, 010dh
        //00665036 e821f51200
        call cacheDiagnosticContext
        //0066503b 8b0d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov ecx, dword ptr [edx]
        pop edx
        //00665041 8b01
        mov eax, dword ptr [ecx]
        //00665043 ff5010
        call dword ptr [eax + 010h]
        //00665046 50
        push eax
        //00665047 68b8e09b00
        push offset cacheData009be0b8
        //0066504c e84bf21200
        call cacheDiagnosticFatal
        //00665051 83c408
        add esp, 8
        //00665054 eba4
        jmp cache_664ffa
        cache_665056:
        //00665056 b904559f00
        mov ecx, offset cacheData009f5504
        //0066505b ba0c010000
        mov edx, 010ch
        //00665060 e8f7f41200
        call cacheDiagnosticContext
        //00665065 8b0d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov ecx, dword ptr [edx]
        pop edx
        //0066506b 8b01
        mov eax, dword ptr [ecx]
        //0066506d ff5010
        call dword ptr [eax + 010h]
        //00665070 50
        push eax
        //00665071 68b8e09b00
        push offset cacheData009be0b8
        //00665076 e821f21200
        call cacheDiagnosticFatal
        //0066507b 83c408
        add esp, 8
        //0066507e e95dffffff
        jmp cache_664fe0
        cache_665083:
        //00665083 b904559f00
        mov ecx, offset cacheData009f5504
        //00665088 ba0a010000
        mov edx, 010ah
        //0066508d e8caf41200
        call cacheDiagnosticContext
        //00665092 8b0d0c569b00
        push edx
        mov edx,dword ptr [cacheGlobal009b560c]
        mov ecx, dword ptr [edx]
        pop edx
        //00665098 8b01
        mov eax, dword ptr [ecx]
        //0066509a ff5010
        call dword ptr [eax + 010h]
        //0066509d 50
        push eax
        //0066509e 68b8e09b00
        push offset cacheData009be0b8
        //006650a3 e8f4f11200
        call cacheDiagnosticFatal
        //006650a8 83c408
        add esp, 8
        //006650ab e91bffffff
        jmp cache_664fcb
    }
}
__declspec(naked) void cacheNative0065cbb0() {
    __asm {
        //0065cbb0 55
        push ebp
        //0065cbb1 8bec
        mov ebp, esp
        //0065cbb3 6aff
        push -1
        //0065cbb5 6868108d00
        push offset lrcRenderCacheHandler0065cbb0
        //0065cbba 64a100000000
        mov eax, dword ptr fs:[0]
        //0065cbc0 50
        push eax
        //0065cbc1 64892500000000
        mov dword ptr fs:[0], esp
        //0065cbc8 83ec14
        sub esp, 014h
        //0065cbcb 8965f0
        mov dword ptr [ebp - 010h], esp
        //0065cbce 897de4
        mov dword ptr [ebp - 01ch], edi
        //0065cbd1 8975e8
        mov dword ptr [ebp - 018h], esi
        //0065cbd4 895dec
        mov dword ptr [ebp - 014h], ebx
        //0065cbd7 894de0
        mov dword ptr [ebp - 020h], ecx
        //0065cbda c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0065cbe1 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0065cbe8 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //0065cbeb 8b08
        mov ecx, dword ptr [eax]
        //0065cbed 85c9
        test ecx, ecx
        //0065cbef c70000000000
        mov dword ptr [eax], 0
        //0065cbf5 7405
        je cache_65cbfc
        //0065cbf7 e808b50200
        call cacheReleaseElementReference
        cache_65cbfc:
        //0065cbfc 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0065cbff 64890d00000000
        mov dword ptr fs:[0], ecx
        //0065cc06 8be5
        mov esp, ebp
        //0065cc08 5d
        pop ebp
        //0065cc09 c3
        ret
    }
}
