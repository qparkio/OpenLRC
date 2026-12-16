void materialSourceNative004010c4();
void materialSourceNative00525288();
void materialSourceNative005de238();
void materialSourceNative0065d044();
void materialSourceNative00697064();
void materialSourceNative006971b4();
void materialSourceNative006971d4();
void materialSourceNative00697244();
void materialSourceNative00697278();
void materialSourceNative00697dcc();
void materialSourceNative0069842c();
void materialSourceNative00698434();
void materialSourceNative00698440();
void materialSourceNative00698448();
void materialSourceNative006984a8();
void materialSourceNative006984c8();
void materialSourceNative006984e8();
void materialSourceNative00698508();
void materialSourceNative00698510();
void materialSourceNative00698578();
void materialSourceNative006985a4();
void materialSourceNative0070310c();
void materialSourceNative007a2754();
void materialSourceNative007ef7e8();
void materialSourceNative00803f64();
void materialSourceNative00806bbc();
void materialSourceNative008076ec();
__declspec(align(8)) const std::uint8_t sourceData009043b4[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0};
__declspec(align(8)) const std::uint8_t sourceData009043bc[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0};
__declspec(align(8)) const std::uint8_t sourceData009bdd44[36] = {0x76,0x65,0x72,0x69,0x66,0x79,0x20,0x66,0x61,0x69,0x6c,0x65,0x64,0x20,0x69,0x6e,0x20,0x25,0x73,0x3a,0x25,0x69,0x2c,0x25,0x73,0x28,0x29,0x20,0x3a,0xa,0x22,0x25,0x73,0x22,0xa,0x0};
__declspec(align(8)) const std::uint8_t sourceData009c6d6c[10] = {0x63,0x6c,0x61,0x73,0x73,0x6e,0x61,0x6d,0x65,0x0};
__declspec(align(8)) const std::uint8_t sourceData009fa26c[34] = {0x2e,0x2e,0x2f,0x2e,0x2e,0x5c,0x70,0x72,0x6f,0x67,0x2f,0x65,0x6e,0x67,0x69,0x6e,0x65,0x2f,0x63,0x6f,0x72,0x65,0x5c,0x6d,0x61,0x74,0x74,0x65,0x78,0x2e,0x63,0x70,0x70,0x0};
__declspec(align(8)) const std::uint8_t sourceData009fa360[22] = {0x4e,0x75,0x6c,0x6c,0x4d,0x61,0x74,0x3a,0x3a,0x73,0x65,0x74,0x63,0x6c,0x61,0x73,0x73,0x6e,0x61,0x6d,0x65,0x0};
const std::uintptr_t sourceBaseMethods[9] = {reinterpret_cast<std::uintptr_t>(&materialSourceNative00697064),reinterpret_cast<std::uintptr_t>(&materialSourceNative007ef7e8),reinterpret_cast<std::uintptr_t>(&materialSourceNative0069842c),reinterpret_cast<std::uintptr_t>(&materialSourceNative0070310c),reinterpret_cast<std::uintptr_t>(&materialSourceNative00698434),reinterpret_cast<std::uintptr_t>(&materialSourceNative00698440),reinterpret_cast<std::uintptr_t>(&materialSourceNative00525288),reinterpret_cast<std::uintptr_t>(&materialSourceNative007ef7e8),reinterpret_cast<std::uintptr_t>(&materialSourceNative005de238)};
const std::uintptr_t sourceDerivedMethods[11] = {reinterpret_cast<std::uintptr_t>(&materialSourceNative006971b4),reinterpret_cast<std::uintptr_t>(&materialSourceNative008076ec),reinterpret_cast<std::uintptr_t>(&materialSourceNative006984a8),reinterpret_cast<std::uintptr_t>(&materialSourceNative006984c8),reinterpret_cast<std::uintptr_t>(&materialSourceNative006984e8),reinterpret_cast<std::uintptr_t>(&materialSourceNative00698440),reinterpret_cast<std::uintptr_t>(&materialSourceNative00806bbc),reinterpret_cast<std::uintptr_t>(&materialSourceNative007ef7e8),reinterpret_cast<std::uintptr_t>(&materialSourceNative005de238),reinterpret_cast<std::uintptr_t>(&materialSourceNative00698508),reinterpret_cast<std::uintptr_t>(&materialSourceNative00698510)};
const std::uintptr_t sourceGroupMethods[11] = {reinterpret_cast<std::uintptr_t>(&materialSourceNative00697278),reinterpret_cast<std::uintptr_t>(&materialSourceNative007ef7e8),reinterpret_cast<std::uintptr_t>(&materialSourceNative0069842c),reinterpret_cast<std::uintptr_t>(&materialSourceNative0070310c),reinterpret_cast<std::uintptr_t>(&materialSourceNative00698434),reinterpret_cast<std::uintptr_t>(&materialSourceNative006985a4),reinterpret_cast<std::uintptr_t>(&materialSourceNative00803f64),reinterpret_cast<std::uintptr_t>(&materialSourceNative007a2754),reinterpret_cast<std::uintptr_t>(&materialSourceNative0065d044),reinterpret_cast<std::uintptr_t>(&materialSourceNative007ef7e8),reinterpret_cast<std::uintptr_t>(&materialSourceNative004010c4)};
__declspec(naked) void materialSourceNative004010c4() {
    __asm {
        //004010c4 c20400
        ret 4
    }
}
__declspec(naked) void materialSourceNative00525288() {
    __asm {
        //00525288 b801000000
        mov eax, 1
        //0052528d c3
        ret
    }
}
__declspec(naked) void materialSourceNative005de238() {
    __asm {
        //005de238 8bc1
        mov eax, ecx
        //005de23a c20400
        ret 4
    }
}
__declspec(naked) void materialSourceNative0065d044() {
    __asm {
        //0065d044 8b442404
        mov eax, dword ptr [esp + 4]
        //0065d048 85c0
        test eax, eax
        //0065d04a 7c0e
        jl source_65d05a
        //0065d04c 3b4118
        cmp eax, dword ptr [ecx + 018h]
        //0065d04f 7d09
        jge source_65d05a
        //0065d051 8b511c
        mov edx, dword ptr [ecx + 01ch]
        //0065d054 8b0482
        mov eax, dword ptr [edx + eax*4]
        //0065d057 c20400
        ret 4
        source_65d05a:
        //0065d05a 33c0
        xor eax, eax
        //0065d05c c20400
        ret 4
    }
}
__declspec(naked) void materialSourceNative00697064() {
    __asm {
        //00697064 53
        push ebx
        //00697065 8bd9
        mov ebx, ecx
        //00697067 8bcb
        mov ecx, ebx
        //00697069 e8d6010000
        call materialSourceNative00697244
        //0069706e f644240801
        test byte ptr [esp + 8], 1
        //00697073 7504
        jne source_697079
        //00697075 5b
        pop ebx
        //00697076 c20400
        ret 4
        source_697079:
        //00697079 8bcb
        mov ecx, ebx
        //0069707b e8ac081100
        call sourceFreeAny
        //00697080 5b
        pop ebx
        //00697081 c20400
        ret 4
    }
}
__declspec(naked) void materialSourceNative006971b4() {
    __asm {
        //006971b4 53
        push ebx
        //006971b5 8bd9
        mov ebx, ecx
        //006971b7 8bcb
        mov ecx, ebx
        //006971b9 e816000000
        call materialSourceNative006971d4
        //006971be f644240801
        test byte ptr [esp + 8], 1
        //006971c3 7504
        jne source_6971c9
        //006971c5 5b
        pop ebx
        //006971c6 c20400
        ret 4
        source_6971c9:
        //006971c9 8bcb
        mov ecx, ebx
        //006971cb e85c071100
        call sourceFreeAny
        //006971d0 5b
        pop ebx
        //006971d1 c20400
        ret 4
    }
}
__declspec(naked) void materialSourceNative006971d4() {
    __asm {
        //006971d4 55
        push ebp
        //006971d5 8bec
        mov ebp, esp
        //006971d7 6aff
        push -1
        //006971d9 68004c8d00
        push offset lrcMaterialSourceHandler006971d4
        //006971de 64a100000000
        mov eax, dword ptr fs:[0]
        //006971e4 50
        push eax
        //006971e5 64892500000000
        mov dword ptr fs:[0], esp
        //006971ec 83ec14
        sub esp, 014h
        //006971ef 8965f0
        mov dword ptr [ebp - 010h], esp
        //006971f2 897de4
        mov dword ptr [ebp - 01ch], edi
        //006971f5 8975e8
        mov dword ptr [ebp - 018h], esi
        //006971f8 895dec
        mov dword ptr [ebp - 014h], ebx
        //006971fb 894de0
        mov dword ptr [ebp - 020h], ecx
        //006971fe c701dca19f00
        mov dword ptr [ecx], offset sourceDerivedMethods
        //00697204 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0069720b 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        //0069720e 8b8188000000
        mov eax, dword ptr [ecx + 088h]
        //00697214 85c0
        test eax, eax
        //00697216 740f
        je source_697227
        //00697218 8b0d346a9b00
        mov ecx, dword ptr [stringAllocator]
        //0069721e 8b11
        mov edx, dword ptr [ecx]
        //00697220 50
        push eax
        //00697221 ff5224
        call dword ptr [edx + 024h]
        //00697224 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        source_697227:
        //00697227 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0069722e e811000000
        call materialSourceNative00697244
        //00697233 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //00697236 64890d00000000
        mov dword ptr fs:[0], ecx
        //0069723d 8be5
        mov esp, ebp
        //0069723f 5d
        pop ebp
        //00697240 c3
        ret
    }
}
__declspec(naked) void materialSourceNative00697244() {
    __asm {
        //00697244 53
        push ebx
        //00697245 8bd9
        mov ebx, ecx
        //00697247 8b5310
        mov edx, dword ptr [ebx + 010h]
        //0069724a c70350a19f00
        mov dword ptr [ebx], offset sourceBaseMethods
        //00697250 85d2
        test edx, edx
        //00697252 740c
        je source_697260
        //00697254 8b0d346a9b00
        mov ecx, dword ptr [stringAllocator]
        //0069725a 8b01
        mov eax, dword ptr [ecx]
        //0069725c 52
        push edx
        //0069725d ff5024
        call dword ptr [eax + 024h]
        source_697260:
        //00697260 8b430c
        mov eax, dword ptr [ebx + 0ch]
        //00697263 85c0
        test eax, eax
        //00697265 740c
        je source_697273
        //00697267 8b0d346a9b00
        mov ecx, dword ptr [stringAllocator]
        //0069726d 8b11
        mov edx, dword ptr [ecx]
        //0069726f 50
        push eax
        //00697270 ff5224
        call dword ptr [edx + 024h]
        source_697273:
        //00697273 5b
        pop ebx
        //00697274 c3
        ret
    }
}
__declspec(naked) void materialSourceNative00697278() {
    __asm {
        //00697278 55
        push ebp
        //00697279 8bec
        mov ebp, esp
        //0069727b 6aff
        push -1
        //0069727d 682e4c8d00
        push offset lrcMaterialSourceHandler00697278
        //00697282 64a100000000
        mov eax, dword ptr fs:[0]
        //00697288 50
        push eax
        //00697289 64892500000000
        mov dword ptr fs:[0], esp
        //00697290 83ec20
        sub esp, 020h
        //00697293 8965f0
        mov dword ptr [ebp - 010h], esp
        //00697296 897dd8
        mov dword ptr [ebp - 028h], edi
        //00697299 8975dc
        mov dword ptr [ebp - 024h], esi
        //0069729c 895de0
        mov dword ptr [ebp - 020h], ebx
        //0069729f 894de4
        mov dword ptr [ebp - 01ch], ecx
        //006972a2 894dd4
        mov dword ptr [ebp - 02ch], ecx
        //006972a5 c701b0a19f00
        mov dword ptr [ecx], offset sourceGroupMethods
        //006972ab c745fc00000000
        mov dword ptr [ebp - 4], 0
        //006972b2 c745fc01000000
        mov dword ptr [ebp - 4], 1
        //006972b9 33f6
        xor esi, esi
        //006972bb 8bc1
        mov eax, ecx
        //006972bd 8b4018
        mov eax, dword ptr [eax + 018h]
        //006972c0 85c0
        test eax, eax
        //006972c2 0f8e09010000
        jle source_6973d1
        //006972c8 8bd1
        mov edx, ecx
        //006972ca 8b521c
        mov edx, dword ptr [edx + 01ch]
        source_6972cd:
        //006972cd 8b1cb2
        mov ebx, dword ptr [edx + esi*4]
        //006972d0 85db
        test ebx, ebx
        //006972d2 7414
        je source_6972e8
        //006972d4 8b4308
        mov eax, dword ptr [ebx + 8]
        //006972d7 48
        dec eax
        //006972d8 85c0
        test eax, eax
        //006972da 894308
        mov dword ptr [ebx + 8], eax
        //006972dd 7e5d
        jle source_69733c
        //006972df 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //006972e2 8b4218
        mov eax, dword ptr [edx + 018h]
        //006972e5 8b521c
        mov edx, dword ptr [edx + 01ch]
        source_6972e8:
        //006972e8 46
        inc esi
        //006972e9 3bf0
        cmp esi, eax
        //006972eb 7ce0
        jl source_6972cd
        source_6972ed:
        //006972ed c745fc00000000
        mov dword ptr [ebp - 4], 0
        //006972f4 85d2
        test edx, edx
        //006972f6 740c
        je source_697304
        //006972f8 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //006972fb 8b4820
        mov ecx, dword ptr [eax + 020h]
        //006972fe 8b19
        mov ebx, dword ptr [ecx]
        //00697300 52
        push edx
        //00697301 ff5324
        call dword ptr [ebx + 024h]
        source_697304:
        //00697304 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0069730b 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        //0069730e e831ffffff
        call materialSourceNative00697244
        //00697313 f6450801
        test byte ptr [ebp + 8], 1
        //00697317 7519
        jne source_697332
        source_697319:
        //00697319 8b7dd8
        mov edi, dword ptr [ebp - 028h]
        //0069731c 8b75dc
        mov esi, dword ptr [ebp - 024h]
        //0069731f 8b5de0
        mov ebx, dword ptr [ebp - 020h]
        //00697322 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //00697325 64890d00000000
        mov dword ptr fs:[0], ecx
        //0069732c 8be5
        mov esp, ebp
        //0069732e 5d
        pop ebp
        //0069732f c20400
        ret 4
        source_697332:
        //00697332 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        //00697335 e8f2051100
        call sourceFreeAny
        //0069733a ebdd
        jmp source_697319
        source_69733c:
        //0069733c 33ff
        xor edi, edi
        //0069733e a1c4149a00
        push edx
        mov edx,dword ptr [materialSourcePoolCell]
        mov eax, dword ptr [edx + 04h]
        pop edx
        //00697343 85c0
        test eax, eax
        //00697345 8945ec
        mov dword ptr [ebp - 014h], eax
        //00697348 7e23
        jle source_69736d
        //0069734a a1c8149a00
        push edx
        mov edx,dword ptr [materialSourcePoolCell]
        mov eax, dword ptr [edx + 08h]
        pop edx
        //0069734f 8945e8
        mov dword ptr [ebp - 018h], eax
        source_697352:
        //00697352 8d043f
        lea eax, [edi + edi]
        //00697355 03c0
        add eax, eax
        //00697357 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0069735a 8d1402
        lea edx, [edx + eax]
        //0069735d 3b1a
        cmp ebx, dword ptr [edx]
        //0069735f 7430
        je source_697391
        //00697361 47
        inc edi
        //00697362 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00697365 3bf8
        cmp edi, eax
        //00697367 7ce9
        jl source_697352
        source_697369:
        //00697369 85db
        test ebx, ebx
        //0069736b 7416
        je source_697383
        source_69736d:
        //0069736d 8b03
        mov eax, dword ptr [ebx]
        //0069736f 8bcb
        mov ecx, ebx
        //00697371 6a01
        push 1
        //00697373 ff10
        call dword ptr [eax]
        //00697375 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //00697378 8b4218
        mov eax, dword ptr [edx + 018h]
        //0069737b 8b521c
        mov edx, dword ptr [edx + 01ch]
        //0069737e e965ffffff
        jmp source_6972e8
        source_697383:
        //00697383 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //00697386 8b4218
        mov eax, dword ptr [edx + 018h]
        //00697389 8b521c
        mov edx, dword ptr [edx + 01ch]
        //0069738c e957ffffff
        jmp source_6972e8
        source_697391:
        //00697391 8b4dec
        mov ecx, dword ptr [ebp - 014h]
        //00697394 2bcf
        sub ecx, edi
        //00697396 49
        dec ecx
        //00697397 85c9
        test ecx, ecx
        //00697399 7e2b
        jle source_6973c6
        //0069739b 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //0069739e 8d440104
        lea eax, [ecx + eax + 4]
        //006973a2 8b4dec
        mov ecx, dword ptr [ebp - 014h]
        //006973a5 8d4c09fe
        lea ecx, [ecx + ecx - 2]
        //006973a9 03c9
        add ecx, ecx
        //006973ab f7df
        neg edi
        //006973ad 03ff
        add edi, edi
        //006973af 03ff
        add edi, edi
        //006973b1 03cf
        add ecx, edi
        //006973b3 51
        push ecx
        //006973b4 50
        push eax
        //006973b5 52
        push edx
        //006973b6 e8a56a1200
        call sourceCopyBytes
        //006973bb 83c40c
        add esp, 0ch
        //006973be a1c4149a00
        push edx
        mov edx,dword ptr [materialSourcePoolCell]
        mov eax, dword ptr [edx + 04h]
        pop edx
        //006973c3 8945ec
        mov dword ptr [ebp - 014h], eax
        source_6973c6:
        //006973c6 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //006973c9 48
        dec eax
        //006973ca a3c4149a00
        push edx
        mov edx,dword ptr [materialSourcePoolCell]
        mov dword ptr [edx + 04h], eax
        pop edx
        //006973cf eb98
        jmp source_697369
        source_6973d1:
        //006973d1 8bc1
        mov eax, ecx
        //006973d3 8b501c
        mov edx, dword ptr [eax + 01ch]
        //006973d6 e912ffffff
        jmp source_6972ed
    }
}
__declspec(naked) void materialSourceNative00697dcc() {
    __asm {
        //00697dcc 56
        push esi
        //00697dcd 53
        push ebx
        //00697dce 56
        push esi
        //00697dcf 8bd9
        mov ebx, ecx
        //00697dd1 85db
        test ebx, ebx
        //00697dd3 740b
        je source_697de0
        //00697dd5 8b4308
        mov eax, dword ptr [ebx + 8]
        //00697dd8 48
        dec eax
        //00697dd9 85c0
        test eax, eax
        //00697ddb 894308
        mov dword ptr [ebx + 8], eax
        //00697dde 7e04
        jle source_697de4
        source_697de0:
        //00697de0 59
        pop ecx
        //00697de1 5b
        pop ebx
        //00697de2 5e
        pop esi
        //00697de3 c3
        ret
        source_697de4:
        //00697de4 33d2
        xor edx, edx
        //00697de6 a1c4149a00
        push edx
        mov edx,dword ptr [materialSourcePoolCell]
        mov eax, dword ptr [edx + 04h]
        pop edx
        //00697deb 85c0
        test eax, eax
        //00697ded 7e25
        jle source_697e14
        //00697def 8b35c8149a00
        push eax
        mov eax,dword ptr [materialSourcePoolCell]
        mov esi, dword ptr [eax + 08h]
        pop eax
        //00697df5 8d0c12
        lea ecx, [edx + edx]
        //00697df8 03c9
        add ecx, ecx
        //00697dfa 893c24
        mov dword ptr [esp], edi
        source_697dfd:
        //00697dfd 8d3c0e
        lea edi, [esi + ecx]
        //00697e00 3b1c96
        cmp ebx, dword ptr [esi + edx*4]
        //00697e03 7419
        je source_697e1e
        //00697e05 83c104
        add ecx, 4
        //00697e08 42
        inc edx
        //00697e09 3bd0
        cmp edx, eax
        //00697e0b 7cf0
        jl source_697dfd
        //00697e0d 8b3c24
        mov edi, dword ptr [esp]
        source_697e10:
        //00697e10 85db
        test ebx, ebx
        //00697e12 74cc
        je source_697de0
        source_697e14:
        //00697e14 8b03
        mov eax, dword ptr [ebx]
        //00697e16 8bcb
        mov ecx, ebx
        //00697e18 6a01
        push 1
        //00697e1a ff10
        call dword ptr [eax]
        //00697e1c ebc2
        jmp source_697de0
        source_697e1e:
        //00697e1e 8bf7
        mov esi, edi
        //00697e20 8b3c24
        mov edi, dword ptr [esp]
        //00697e23 8bc8
        mov ecx, eax
        //00697e25 2bca
        sub ecx, edx
        //00697e27 49
        dec ecx
        //00697e28 85c9
        test ecx, ecx
        //00697e2a 7e21
        jle source_697e4d
        //00697e2c 8d4e04
        lea ecx, [esi + 4]
        //00697e2f 8d4400fe
        lea eax, [eax + eax - 2]
        //00697e33 03c0
        add eax, eax
        //00697e35 f7da
        neg edx
        //00697e37 03d2
        add edx, edx
        //00697e39 03d2
        add edx, edx
        //00697e3b 03c2
        add eax, edx
        //00697e3d 50
        push eax
        //00697e3e 51
        push ecx
        //00697e3f 56
        push esi
        //00697e40 e81b601200
        call sourceCopyBytes
        //00697e45 83c40c
        add esp, 0ch
        //00697e48 a1c4149a00
        push edx
        mov edx,dword ptr [materialSourcePoolCell]
        mov eax, dword ptr [edx + 04h]
        pop edx
        source_697e4d:
        //00697e4d 48
        dec eax
        //00697e4e a3c4149a00
        push edx
        mov edx,dword ptr [materialSourcePoolCell]
        mov dword ptr [edx + 04h], eax
        pop edx
        //00697e53 ebbb
        jmp source_697e10
    }
}
__declspec(naked) void materialSourceNative0069842c() {
    __asm {
        //0069842c b8ffff0000
        mov eax, 0ffffh
        //00698431 c20400
        ret 4
    }
}
__declspec(naked) void materialSourceNative00698434() {
    __asm {
        //00698434 d905b4439000
        fld dword ptr [sourceData009043b4]
        //0069843a c20400
        ret 4
    }
}
__declspec(naked) void materialSourceNative00698440() {
    __asm {
        //00698440 8b4104
        mov eax, dword ptr [ecx + 4]
        //00698443 c20400
        ret 4
    }
}
__declspec(naked) void materialSourceNative00698448() {
    __asm {
        //00698448 33c0
        xor eax, eax
        //0069844a baffff0000
        mov edx, 0ffffh
        //0069844f 894104
        mov dword ptr [ecx + 4], eax
        //00698452 c7410801000000
        mov dword ptr [ecx + 8], 1
        //00698459 894110
        mov dword ptr [ecx + 010h], eax
        //0069845c 89410c
        mov dword ptr [ecx + 0ch], eax
        //0069845f c701dca19f00
        mov dword ptr [ecx], offset sourceDerivedMethods
        //00698465 898188000000
        mov dword ptr [ecx + 088h], eax
        //0069846b 66895114
        mov word ptr [ecx + 014h], dx
        //0069846f 894124
        mov dword ptr [ecx + 024h], eax
        //00698472 66895116
        mov word ptr [ecx + 016h], dx
        //00698476 894128
        mov dword ptr [ecx + 028h], eax
        //00698479 66895118
        mov word ptr [ecx + 018h], dx
        //0069847d 89412c
        mov dword ptr [ecx + 02ch], eax
        //00698480 6689511a
        mov word ptr [ecx + 01ah], dx
        //00698484 894130
        mov dword ptr [ecx + 030h], eax
        //00698487 6689511c
        mov word ptr [ecx + 01ch], dx
        //0069848b 894134
        mov dword ptr [ecx + 034h], eax
        //0069848e 6689511e
        mov word ptr [ecx + 01eh], dx
        //00698492 894138
        mov dword ptr [ecx + 038h], eax
        //00698495 66895120
        mov word ptr [ecx + 020h], dx
        //00698499 89413c
        mov dword ptr [ecx + 03ch], eax
        //0069849c 66895122
        mov word ptr [ecx + 022h], dx
        //006984a0 894140
        mov dword ptr [ecx + 040h], eax
        //006984a3 8bc1
        mov eax, ecx
        //006984a5 c3
        ret
    }
}
__declspec(naked) void materialSourceNative006984a8() {
    __asm {
        //006984a8 8b442404
        mov eax, dword ptr [esp + 4]
        //006984ac 85c0
        test eax, eax
        //006984ae 7c05
        jl source_6984b5
        //006984b0 83f808
        cmp eax, 8
        //006984b3 7c08
        jl source_6984bd
        source_6984b5:
        //006984b5 b8ffff0000
        mov eax, 0ffffh
        //006984ba c20400
        ret 4
        source_6984bd:
        //006984bd 0fb7444114
        movzx eax, word ptr [ecx + eax*2 + 014h]
        //006984c2 c20400
        ret 4
    }
}
__declspec(naked) void materialSourceNative006984c8() {
    __asm {
        //006984c8 8b542404
        mov edx, dword ptr [esp + 4]
        //006984cc 85d2
        test edx, edx
        //006984ce 7c05
        jl source_6984d5
        //006984d0 83fa08
        cmp edx, 8
        //006984d3 7c03
        jl source_6984d8
        source_6984d5:
        //006984d5 c20800
        ret 8
        source_6984d8:
        //006984d8 0fb7442408
        movzx eax, word ptr [esp + 8]
        //006984dd 6689445114
        mov word ptr [ecx + edx*2 + 014h], ax
        //006984e2 c20800
        ret 8
    }
}
__declspec(naked) void materialSourceNative006984e8() {
    __asm {
        //006984e8 8b442404
        mov eax, dword ptr [esp + 4]
        //006984ec 85c0
        test eax, eax
        //006984ee 7c05
        jl source_6984f5
        //006984f0 83f808
        cmp eax, 8
        //006984f3 7c09
        jl source_6984fe
        source_6984f5:
        //006984f5 d905bc439000
        fld dword ptr [sourceData009043bc]
        //006984fb c20400
        ret 4
        source_6984fe:
        //006984fe d9448124
        fld dword ptr [ecx + eax*4 + 024h]
        //00698502 c20400
        ret 4
    }
}
__declspec(naked) void materialSourceNative00698508() {
    __asm {
        //00698508 8b8188000000
        mov eax, dword ptr [ecx + 088h]
        //0069850e c3
        ret
    }
}
__declspec(naked) void materialSourceNative00698510() {
    __asm {
        //00698510 55
        push ebp
        //00698511 8be9
        mov ebp, ecx
        //00698513 8b9588000000
        mov edx, dword ptr [ebp + 088h]
        //00698519 85d2
        test edx, edx
        //0069851b 740c
        je source_698529
        //0069851d 8b0d346a9b00
        mov ecx, dword ptr [stringAllocator]
        //00698523 8b01
        mov eax, dword ptr [ecx]
        //00698525 52
        push edx
        //00698526 ff5024
        call dword ptr [eax + 024h]
        source_698529:
        //00698529 8b4c2408
        mov ecx, dword ptr [esp + 8]
        //0069852d 8b15346a9b00
        mov edx, dword ptr [stringAllocator]
        //00698533 e83cf91000
        call sourceDuplicateString
        //00698538 898588000000
        mov dword ptr [ebp + 088h], eax
        //0069853e 85c0
        test eax, eax
        //00698540 7404
        je source_698546
        //00698542 5d
        pop ebp
        //00698543 c20400
        ret 4
        source_698546:
        //00698546 b96ca29f00
        mov ecx, offset sourceData009fa26c
        //0069854b ba7f000000
        mov edx, 07fh
        //00698550 e807c00f00
        call sourceDiagnosticContext
        //00698555 686c6d9c00
        push offset sourceData009c6d6c
        //0069855a 6860a39f00
        push offset sourceData009fa360
        //0069855f 6a7f
        push 07fh
        //00698561 686ca29f00
        push offset sourceData009fa26c
        //00698566 6844dd9b00
        push offset sourceData009bdd44
        //0069856b e82cbd0f00
        call sourceDiagnosticImmediate
        //00698570 83c414
        add esp, 014h
        //00698573 5d
        pop ebp
        //00698574 c20400
        ret 4
    }
}
__declspec(naked) void materialSourceNative00698578() {
    __asm {
        //00698578 33d2
        xor edx, edx
        //0069857a 895104
        mov dword ptr [ecx + 4], edx
        //0069857d c7410801000000
        mov dword ptr [ecx + 8], 1
        //00698584 895110
        mov dword ptr [ecx + 010h], edx
        //00698587 89510c
        mov dword ptr [ecx + 0ch], edx
        //0069858a c701b0a19f00
        mov dword ptr [ecx], offset sourceGroupMethods
        //00698590 a1306a9b00
        mov eax, dword ptr [scoreAllocator]
        //00698595 89511c
        mov dword ptr [ecx + 01ch], edx
        //00698598 895118
        mov dword ptr [ecx + 018h], edx
        //0069859b 895114
        mov dword ptr [ecx + 014h], edx
        //0069859e 894120
        mov dword ptr [ecx + 020h], eax
        //006985a1 8bc1
        mov eax, ecx
        //006985a3 c3
        ret
    }
}
__declspec(naked) void materialSourceNative006985a4() {
    __asm {
        //006985a4 0fb7542404
        movzx edx, word ptr [esp + 4]
        //006985a9 3b5118
        cmp edx, dword ptr [ecx + 018h]
        //006985ac 7c05
        jl source_6985b3
        source_6985ae:
        //006985ae 33c0
        xor eax, eax
        //006985b0 c20400
        ret 4
        source_6985b3:
        //006985b3 8b411c
        mov eax, dword ptr [ecx + 01ch]
        //006985b6 8b0490
        mov eax, dword ptr [eax + edx*4]
        //006985b9 85c0
        test eax, eax
        //006985bb 74f1
        je source_6985ae
        //006985bd 8b4004
        mov eax, dword ptr [eax + 4]
        //006985c0 c20400
        ret 4
    }
}
__declspec(naked) void materialSourceNative0070310c() {
    __asm {
        //0070310c c20800
        ret 8
    }
}
__declspec(naked) void materialSourceNative007a2754() {
    __asm {
        //007a2754 8b4118
        mov eax, dword ptr [ecx + 018h]
        //007a2757 c3
        ret
    }
}
__declspec(naked) void materialSourceNative007ef7e8() {
    __asm {
        //007ef7e8 33c0
        xor eax, eax
        //007ef7ea c3
        ret
    }
}
__declspec(naked) void materialSourceNative00803f64() {
    __asm {
        //00803f64 b802000000
        mov eax, 2
        //00803f69 c3
        ret
    }
}
__declspec(naked) void materialSourceNative00806bbc() {
    __asm {
        //00806bbc b803000000
        mov eax, 3
        //00806bc1 c3
        ret
    }
}
__declspec(naked) void materialSourceNative008076ec() {
    __asm {
        //008076ec b808000000
        mov eax, 8
        //008076f1 c3
        ret
    }
}
