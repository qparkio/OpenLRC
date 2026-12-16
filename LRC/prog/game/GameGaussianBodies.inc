static const char gaussianText009be0b8[] = "\x44\x72\x69\x76\x65\x72\x33\x64\x20\x65\x72\x72\x6f\x72\x3a\x0a\x25\x73";
static const char gaussianText009f45d8[] = "\x2e\x2e\x2f\x2e\x2e\x5c\x70\x72\x6f\x67\x2f\x65\x6e\x67\x69\x6e\x65\x2f\x53\x68\x61\x64\x65\x72\x73\x5c\x47\x65\x6e\x65\x72\x61\x6c\x46\x69\x6c\x74\x65\x72\x53\x68\x61\x64\x65\x72\x2e\x63\x70\x70";
static const std::uint32_t gaussianTemplate0092b680[3] = {0x20000000u,0x40010000u,0xffffffffu};
//0065A2CC CRT writes: preserve the initialized template used by0065B2F2.
static const std::uint32_t gaussianTemplate0092b6a0[52] = {0x1u,0x101u,0x4u,0x0u,0x0u,0x20u,0x0u,0x5u,0x1eu,0x0u,0x0u,0x0u,0x3f800000u,0x3f800000u,0x5u,0x1eu,0x1u,0x3f000000u,0xbf000000u,0x3f000000u,0x3f000000u,0x11u,0x1fu,0x0u,0x1au,0x1bu,0x20u,0x0u,0x11u,0x1fu,0x0u,0x1cu,0x1du,0x1eu,0x0u,0x11u,0x24u,0x1fu,0x0u,0xeu,0x1fu,0x0u,0x1fu,0x0u,0x1eu,0x1u,0x1eu,0x1u,0x1cu,0x1du,0x1au,0x1bu};
__declspec(naked) void __cdecl gaussianNative00659eb0() {
    __asm {
        gaussian_00659eb0:
        //00659eb0 53
        push ebx
        gaussian_00659eb1:
        //00659eb1 8bd9
        mov ebx, ecx
        gaussian_00659eb3:
        //00659eb3 c70300000000
        mov dword ptr [ebx], 0
        gaussian_00659eb9:
        //00659eb9 e886df1400
        call gaussianScoreAllocator
        gaussian_00659ebe:
        //00659ebe 33d2
        xor edx, edx
        gaussian_00659ec0:
        //00659ec0 895310
        mov dword ptr [ebx + 010h], edx
        gaussian_00659ec3:
        //00659ec3 89530c
        mov dword ptr [ebx + 0ch], edx
        gaussian_00659ec6:
        //00659ec6 895308
        mov dword ptr [ebx + 8], edx
        gaussian_00659ec9:
        //00659ec9 894314
        mov dword ptr [ebx + 014h], eax
        gaussian_00659ecc:
        //00659ecc 8bc3
        mov eax, ebx
        gaussian_00659ece:
        //00659ece c74318ffffffff
        mov dword ptr [ebx + 018h], 0ffffffffh
        gaussian_00659ed5:
        //00659ed5 5b
        pop ebx
        gaussian_00659ed6:
        //00659ed6 c3
        ret
    }
}
__declspec(naked) void __cdecl gaussianNative00659f54() {
    __asm {
        gaussian_00659f54:
        //00659f54 55
        push ebp
        gaussian_00659f55:
        //00659f55 8bec
        mov ebp, esp
        gaussian_00659f57:
        //00659f57 6aff
        push -1
        gaussian_00659f59:
        //00659f59 68360e8d00
        push offset lrcGaussianHandler00659f54
        gaussian_00659f5e:
        //00659f5e 64a100000000
        mov eax, dword ptr fs:[0]
        gaussian_00659f64:
        //00659f64 50
        push eax
        gaussian_00659f65:
        //00659f65 64892500000000
        mov dword ptr fs:[0], esp
        gaussian_00659f6c:
        //00659f6c 83ec14
        sub esp, 014h
        gaussian_00659f6f:
        //00659f6f 8965f0
        mov dword ptr [ebp - 010h], esp
        gaussian_00659f72:
        //00659f72 897de4
        mov dword ptr [ebp - 01ch], edi
        gaussian_00659f75:
        //00659f75 8975e8
        mov dword ptr [ebp - 018h], esi
        gaussian_00659f78:
        //00659f78 895dec
        mov dword ptr [ebp - 014h], ebx
        gaussian_00659f7b:
        //00659f7b 894de0
        mov dword ptr [ebp - 020h], ecx
        gaussian_00659f7e:
        //00659f7e c745fc00000000
        mov dword ptr [ebp - 4], 0
        gaussian_00659f85:
        //00659f85 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        gaussian_00659f88:
        //00659f88 e87b000000
        call gaussianNative0065a008
        gaussian_00659f8d:
        //00659f8d c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        gaussian_00659f94:
        //00659f94 8b7de0
        mov edi, dword ptr [ebp - 020h]
        gaussian_00659f97:
        //00659f97 33f6
        xor esi, esi
        gaussian_00659f99:
        //00659f99 8b570c
        mov edx, dword ptr [edi + 0ch]
        gaussian_00659f9c:
        //00659f9c 85d2
        test edx, edx
        gaussian_00659f9e:
        //00659f9e 7e60
        jle gaussian_0065a000
        gaussian_00659fa0:
        //00659fa0 8b4710
        mov eax, dword ptr [edi + 010h]
        gaussian_00659fa3:
        //00659fa3 8d1c36
        lea ebx, [esi + esi]
        gaussian_00659fa6:
        //00659fa6 03db
        add ebx, ebx
        gaussian_00659fa8:
        //00659fa8 03db
        add ebx, ebx
        gaussian_00659faa:
        //00659faa 03d8
        add ebx, eax
        gaussian_00659fac:
        //00659fac 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_00659fb2:
        //00659fb2 85c9
        test ecx, ecx
        gaussian_00659fb4:
        //00659fb4 7421
        je gaussian_00659fd7
        gaussian_00659fb6:
        //00659fb6 8b01
        mov eax, dword ptr [ecx]
        gaussian_00659fb8:
        //00659fb8 ff7304
        push dword ptr [ebx + 4]
        gaussian_00659fbb:
        //00659fbb ff9070010000
        call dword ptr [eax + 0170h]
        gaussian_00659fc1:
        //00659fc1 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_00659fc7:
        //00659fc7 8b01
        mov eax, dword ptr [ecx]
        gaussian_00659fc9:
        //00659fc9 ff33
        push dword ptr [ebx]
        gaussian_00659fcb:
        //00659fcb ff90bc000000
        call dword ptr [eax + 0bch]
        gaussian_00659fd1:
        //00659fd1 8b570c
        mov edx, dword ptr [edi + 0ch]
        gaussian_00659fd4:
        //00659fd4 8b4710
        mov eax, dword ptr [edi + 010h]
        gaussian_00659fd7:
        //00659fd7 46
        inc esi
        gaussian_00659fd8:
        //00659fd8 3bf2
        cmp esi, edx
        gaussian_00659fda:
        //00659fda 7cc7
        jl gaussian_00659fa3
        gaussian_00659fdc:
        //00659fdc 85c0
        test eax, eax
        gaussian_00659fde:
        //00659fde 7409
        je gaussian_00659fe9
        gaussian_00659fe0:
        //00659fe0 8b4f14
        mov ecx, dword ptr [edi + 014h]
        gaussian_00659fe3:
        //00659fe3 8b11
        mov edx, dword ptr [ecx]
        gaussian_00659fe5:
        //00659fe5 50
        push eax
        gaussian_00659fe6:
        //00659fe6 ff5224
        call dword ptr [edx + 024h]
        gaussian_00659fe9:
        //00659fe9 8b7de4
        mov edi, dword ptr [ebp - 01ch]
        gaussian_00659fec:
        //00659fec 8b75e8
        mov esi, dword ptr [ebp - 018h]
        gaussian_00659fef:
        //00659fef 8b5dec
        mov ebx, dword ptr [ebp - 014h]
        gaussian_00659ff2:
        //00659ff2 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        gaussian_00659ff5:
        //00659ff5 64890d00000000
        mov dword ptr fs:[0], ecx
        gaussian_00659ffc:
        //00659ffc 8be5
        mov esp, ebp
        gaussian_00659ffe:
        //00659ffe 5d
        pop ebp
        gaussian_00659fff:
        //00659fff c3
        ret
        gaussian_0065a000:
        //0065a000 8b4710
        mov eax, dword ptr [edi + 010h]
        gaussian_0065a003:
        //0065a003 ebd7
        jmp gaussian_00659fdc
    }
}
__declspec(naked) void __cdecl gaussianNative0065a008() {
    __asm {
        gaussian_0065a008:
        //0065a008 56
        push esi
        gaussian_0065a009:
        //0065a009 53
        push ebx
        gaussian_0065a00a:
        //0065a00a 83ec08
        sub esp, 8
        gaussian_0065a00d:
        //0065a00d 8bd9
        mov ebx, ecx
        gaussian_0065a00f:
        //0065a00f c70300000000
        mov dword ptr [ebx], 0
        gaussian_0065a015:
        //0065a015 33d2
        xor edx, edx
        gaussian_0065a017:
        //0065a017 8b4b0c
        mov ecx, dword ptr [ebx + 0ch]
        gaussian_0065a01a:
        //0065a01a 85c9
        test ecx, ecx
        gaussian_0065a01c:
        //0065a01c 0f8eec000000
        jle gaussian_0065a10e
        gaussian_0065a022:
        //0065a022 8b4310
        mov eax, dword ptr [ebx + 010h]
        gaussian_0065a025:
        //0065a025 8d3412
        lea esi, [edx + edx]
        gaussian_0065a028:
        //0065a028 03f6
        add esi, esi
        gaussian_0065a02a:
        //0065a02a 03f6
        add esi, esi
        gaussian_0065a02c:
        //0065a02c 897c2404
        mov dword ptr [esp + 4], edi
        gaussian_0065a030:
        //0065a030 892c24
        mov dword ptr [esp], ebp
        gaussian_0065a033:
        //0065a033 8bea
        mov ebp, edx
        gaussian_0065a035:
        //0065a035 8bd1
        mov edx, ecx
        gaussian_0065a037:
        //0065a037 8d3c30
        lea edi, [eax + esi]
        gaussian_0065a03a:
        //0065a03a 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065a040:
        //0065a040 85c9
        test ecx, ecx
        gaussian_0065a042:
        //0065a042 7421
        je gaussian_0065a065
        gaussian_0065a044:
        //0065a044 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065a046:
        //0065a046 ff7704
        push dword ptr [edi + 4]
        gaussian_0065a049:
        //0065a049 ff9070010000
        call dword ptr [eax + 0170h]
        gaussian_0065a04f:
        //0065a04f 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065a055:
        //0065a055 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065a057:
        //0065a057 ff37
        push dword ptr [edi]
        gaussian_0065a059:
        //0065a059 ff90bc000000
        call dword ptr [eax + 0bch]
        gaussian_0065a05f:
        //0065a05f 8b530c
        mov edx, dword ptr [ebx + 0ch]
        gaussian_0065a062:
        //0065a062 8b4310
        mov eax, dword ptr [ebx + 010h]
        gaussian_0065a065:
        //0065a065 83c608
        add esi, 8
        gaussian_0065a068:
        //0065a068 45
        inc ebp
        gaussian_0065a069:
        //0065a069 3bea
        cmp ebp, edx
        gaussian_0065a06b:
        //0065a06b 7cca
        jl gaussian_0065a037
        gaussian_0065a06d:
        //0065a06d 8b7c2404
        mov edi, dword ptr [esp + 4]
        gaussian_0065a071:
        //0065a071 8b2c24
        mov ebp, dword ptr [esp]
        gaussian_0065a074:
        //0065a074 85c0
        test eax, eax
        gaussian_0065a076:
        //0065a076 7409
        je gaussian_0065a081
        gaussian_0065a078:
        //0065a078 8b4b14
        mov ecx, dword ptr [ebx + 014h]
        gaussian_0065a07b:
        //0065a07b 8b11
        mov edx, dword ptr [ecx]
        gaussian_0065a07d:
        //0065a07d 50
        push eax
        gaussian_0065a07e:
        //0065a07e ff5224
        call dword ptr [edx + 024h]
        gaussian_0065a081:
        //0065a081 33c0
        xor eax, eax
        gaussian_0065a083:
        //0065a083 894310
        mov dword ptr [ebx + 010h], eax
        gaussian_0065a086:
        //0065a086 89430c
        mov dword ptr [ebx + 0ch], eax
        gaussian_0065a089:
        //0065a089 894308
        mov dword ptr [ebx + 8], eax
        gaussian_0065a08c:
        //0065a08c 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065a092:
        //0065a092 85c9
        test ecx, ecx
        gaussian_0065a094:
        //0065a094 7412
        je gaussian_0065a0a8
        gaussian_0065a096:
        //0065a096 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065a098:
        //0065a098 ff7318
        push dword ptr [ebx + 018h]
        gaussian_0065a09b:
        //0065a09b ff9058020000
        call dword ptr [eax + 0258h]
        gaussian_0065a0a1:
        //0065a0a1 c74318ffffffff
        mov dword ptr [ebx + 018h], 0ffffffffh
        gaussian_0065a0a8:
        //0065a0a8 8b15544e9300
        push eax
        mov eax,dword ptr [gaussianReferencesCell]
        mov edx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065a0ae:
        //0065a0ae 4a
        dec edx
        gaussian_0065a0af:
        //0065a0af 7549
        jne gaussian_0065a0fa
        gaussian_0065a0b1:
        //0065a0b1 8915544e9300
        push eax
        mov eax,dword ptr [gaussianReferencesCell]
        mov dword ptr [eax + 00h], edx
        pop eax
        gaussian_0065a0b7:
        //0065a0b7 a10c569b00
        push edx
        mov edx,dword ptr [gaussianDriverCell]
        mov eax, dword ptr [edx + 00h]
        pop edx
        gaussian_0065a0bc:
        //0065a0bc 85c0
        test eax, eax
        gaussian_0065a0be:
        //0065a0be 741e
        je gaussian_0065a0de
        gaussian_0065a0c0:
        //0065a0c0 8b0d504e9300
        push eax
        mov eax,dword ptr [gaussianVerticesCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065a0c6:
        //0065a0c6 85c9
        test ecx, ecx
        gaussian_0065a0c8:
        //0065a0c8 740a
        je gaussian_0065a0d4
        gaussian_0065a0ca:
        //0065a0ca 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065a0cc:
        //0065a0cc ff5004
        call dword ptr [eax + 4]
        gaussian_0065a0cf:
        //0065a0cf a10c569b00
        push edx
        mov edx,dword ptr [gaussianDriverCell]
        mov eax, dword ptr [edx + 00h]
        pop edx
        gaussian_0065a0d4:
        //0065a0d4 c705504e930000000000
        push eax
        mov eax,dword ptr [gaussianVerticesCell]
        mov dword ptr [eax + 00h], 0
        pop eax
        gaussian_0065a0de:
        //0065a0de 8b10
        mov edx, dword ptr [eax]
        gaussian_0065a0e0:
        //0065a0e0 8bc8
        mov ecx, eax
        gaussian_0065a0e2:
        //0065a0e2 ff3570b79200
        push eax
        mov eax,dword ptr [gaussianVertexProgramCell]
        mov eax,dword ptr [eax + 00h]
        xchg eax,dword ptr [esp]
        gaussian_0065a0e8:
        //0065a0e8 ff9244010000
        call dword ptr [edx + 0144h]
        gaussian_0065a0ee:
        //0065a0ee c70570b79200ffffffff
        push eax
        mov eax,dword ptr [gaussianVertexProgramCell]
        mov dword ptr [eax + 00h], 0ffffffffh
        pop eax
        gaussian_0065a0f8:
        //0065a0f8 eb0e
        jmp gaussian_0065a108
        gaussian_0065a0fa:
        //0065a0fa 33c0
        xor eax, eax
        gaussian_0065a0fc:
        //0065a0fc 85d2
        test edx, edx
        gaussian_0065a0fe:
        //0065a0fe 7d02
        jge gaussian_0065a102
        gaussian_0065a100:
        //0065a100 8bd0
        mov edx, eax
        gaussian_0065a102:
        //0065a102 8915544e9300
        push eax
        mov eax,dword ptr [gaussianReferencesCell]
        mov dword ptr [eax + 00h], edx
        pop eax
        gaussian_0065a108:
        //0065a108 83c408
        add esp, 8
        gaussian_0065a10b:
        //0065a10b 5b
        pop ebx
        gaussian_0065a10c:
        //0065a10c 5e
        pop esi
        gaussian_0065a10d:
        //0065a10d c3
        ret
        gaussian_0065a10e:
        //0065a10e 8b4310
        mov eax, dword ptr [ebx + 010h]
        gaussian_0065a111:
        //0065a111 e95effffff
        jmp gaussian_0065a074
    }
}
__declspec(naked) void __cdecl gaussianNative0065a118() {
    __asm {
        gaussian_0065a118:
        //0065a118 57
        push edi
        gaussian_0065a119:
        //0065a119 55
        push ebp
        gaussian_0065a11a:
        //0065a11a 81eca4000000
        sub esp, 0a4h
        gaussian_0065a120:
        //0065a120 8be9
        mov ebp, ecx
        gaussian_0065a122:
        //0065a122 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065a128:
        //0065a128 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065a12a:
        //0065a12a 33d2
        xor edx, edx
        gaussian_0065a12c:
        //0065a12c 52
        push edx
        gaussian_0065a12d:
        //0065a12d 52
        push edx
        gaussian_0065a12e:
        //0065a12e ffb424bc000000
        push dword ptr [esp + 0bch]
        gaussian_0065a135:
        //0065a135 ff90e0000000
        call dword ptr [eax + 0e0h]
        gaussian_0065a13b:
        //0065a13b 33c0
        xor eax, eax
        gaussian_0065a13d:
        //0065a13d 837d0400
        cmp dword ptr [ebp + 4], 0
        gaussian_0065a141:
        //0065a141 7e1b
        jle gaussian_0065a15e
        gaussian_0065a143:
        //0065a143 8bf8
        mov edi, eax
        gaussian_0065a145:
        //0065a145 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065a14b:
        //0065a14b 8b11
        mov edx, dword ptr [ecx]
        gaussian_0065a14d:
        //0065a14d ffb424b0000000
        push dword ptr [esp + 0b0h]
        gaussian_0065a154:
        //0065a154 57
        push edi
        gaussian_0065a155:
        //0065a155 ff5258
        call dword ptr [edx + 058h]
        gaussian_0065a158:
        //0065a158 47
        inc edi
        gaussian_0065a159:
        //0065a159 3b7d04
        cmp edi, dword ptr [ebp + 4]
        gaussian_0065a15c:
        //0065a15c 7ce7
        jl gaussian_0065a145
        gaussian_0065a15e:
        //0065a15e 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065a164:
        //0065a164 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065a166:
        //0065a166 ff3570b79200
        push eax
        mov eax,dword ptr [gaussianVertexProgramCell]
        mov eax,dword ptr [eax + 00h]
        xchg eax,dword ptr [esp]
        gaussian_0065a16c:
        //0065a16c ff9048010000
        call dword ptr [eax + 0148h]
        gaussian_0065a172:
        //0065a172 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065a178:
        //0065a178 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065a17a:
        //0065a17a 6a08
        push 8
        gaussian_0065a17c:
        //0065a17c ff35504e9300
        push eax
        mov eax,dword ptr [gaussianVerticesCell]
        mov eax,dword ptr [eax + 00h]
        xchg eax,dword ptr [esp]
        gaussian_0065a182:
        //0065a182 6a00
        push 0
        gaussian_0065a184:
        //0065a184 ff9038010000
        call dword ptr [eax + 0138h]
        gaussian_0065a18a:
        //0065a18a 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065a190:
        //0065a190 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065a192:
        //0065a192 ff7518
        push dword ptr [ebp + 018h]
        gaussian_0065a195:
        //0065a195 ff905c020000
        call dword ptr [eax + 025ch]
        gaussian_0065a19b:
        //0065a19b 33d2
        xor edx, edx
        gaussian_0065a19d:
        //0065a19d 33c0
        xor eax, eax
        gaussian_0065a19f:
        //0065a19f 837d0c00
        cmp dword ptr [ebp + 0ch], 0
        gaussian_0065a1a3:
        //0065a1a3 0f8e08010000
        jle gaussian_0065a2b1
        gaussian_0065a1a9:
        //0065a1a9 895c240c
        mov dword ptr [esp + 0ch], ebx
        gaussian_0065a1ad:
        //0065a1ad 8bda
        mov ebx, edx
        gaussian_0065a1af:
        //0065a1af 89742410
        mov dword ptr [esp + 010h], esi
        gaussian_0065a1b3:
        //0065a1b3 8bf5
        mov esi, ebp
        gaussian_0065a1b5:
        //0065a1b5 8be8
        mov ebp, eax
        gaussian_0065a1b7:
        //0065a1b7 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065a1bd:
        //0065a1bd 8b7e10
        mov edi, dword ptr [esi + 010h]
        gaussian_0065a1c0:
        //0065a1c0 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065a1c2:
        //0065a1c2 ff74ef04
        push dword ptr [edi + ebp*8 + 4]
        gaussian_0065a1c6:
        //0065a1c6 ff906c010000
        call dword ptr [eax + 016ch]
        gaussian_0065a1cc:
        //0065a1cc 8b0e
        mov ecx, dword ptr [esi]
        gaussian_0065a1ce:
        //0065a1ce 2bcb
        sub ecx, ebx
        gaussian_0065a1d0:
        //0065a1d0 8b7e04
        mov edi, dword ptr [esi + 4]
        gaussian_0065a1d3:
        //0065a1d3 3bf9
        cmp edi, ecx
        gaussian_0065a1d5:
        //0065a1d5 7c02
        jl gaussian_0065a1d9
        gaussian_0065a1d7:
        //0065a1d7 8bf9
        mov edi, ecx
        gaussian_0065a1d9:
        //0065a1d9 33c9
        xor ecx, ecx
        gaussian_0065a1db:
        //0065a1db 85ff
        test edi, edi
        gaussian_0065a1dd:
        //0065a1dd 7e72
        jle gaussian_0065a251
        gaussian_0065a1df:
        //0065a1df 8d141b
        lea edx, [ebx + ebx]
        gaussian_0065a1e2:
        //0065a1e2 03d2
        add edx, edx
        gaussian_0065a1e4:
        //0065a1e4 03d2
        add edx, edx
        gaussian_0065a1e6:
        //0065a1e6 039424b8000000
        add edx, dword ptr [esp + 0b8h]
        gaussian_0065a1ed:
        //0065a1ed 8d0409
        lea eax, [ecx + ecx]
        gaussian_0065a1f0:
        //0065a1f0 03c0
        add eax, eax
        gaussian_0065a1f2:
        //0065a1f2 03c0
        add eax, eax
        gaussian_0065a1f4:
        //0065a1f4 03c0
        add eax, eax
        gaussian_0065a1f6:
        //0065a1f6 896c2408
        mov dword ptr [esp + 8], ebp
        gaussian_0065a1fa:
        //0065a1fa 895c2404
        mov dword ptr [esp + 4], ebx
        gaussian_0065a1fe:
        //0065a1fe 893424
        mov dword ptr [esp], esi
        gaussian_0065a201:
        //0065a201 33f6
        xor esi, esi
        gaussian_0065a203:
        //0065a203 8b1cca
        mov ebx, dword ptr [edx + ecx*8]
        gaussian_0065a206:
        //0065a206 8b6cca04
        mov ebp, dword ptr [edx + ecx*8 + 4]
        gaussian_0065a20a:
        //0065a20a 41
        inc ecx
        gaussian_0065a20b:
        //0065a20b 899c2494000000
        mov dword ptr [esp + 094h], ebx
        gaussian_0065a212:
        //0065a212 89ac2498000000
        mov dword ptr [esp + 098h], ebp
        gaussian_0065a219:
        //0065a219 89b4249c000000
        mov dword ptr [esp + 09ch], esi
        gaussian_0065a220:
        //0065a220 89b424a0000000
        mov dword ptr [esp + 0a0h], esi
        gaussian_0065a227:
        //0065a227 895c0414
        mov dword ptr [esp + eax + 014h], ebx
        gaussian_0065a22b:
        //0065a22b 896c0418
        mov dword ptr [esp + eax + 018h], ebp
        gaussian_0065a22f:
        //0065a22f c744041c00000000
        mov dword ptr [esp + eax + 01ch], 0
        gaussian_0065a237:
        //0065a237 c744042000000000
        mov dword ptr [esp + eax + 020h], 0
        gaussian_0065a23f:
        //0065a23f 83c010
        add eax, 010h
        gaussian_0065a242:
        //0065a242 3bcf
        cmp ecx, edi
        gaussian_0065a244:
        //0065a244 7cbd
        jl gaussian_0065a203
        gaussian_0065a246:
        //0065a246 8b6c2408
        mov ebp, dword ptr [esp + 8]
        gaussian_0065a24a:
        //0065a24a 8b5c2404
        mov ebx, dword ptr [esp + 4]
        gaussian_0065a24e:
        //0065a24e 8b3424
        mov esi, dword ptr [esp]
        gaussian_0065a251:
        //0065a251 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065a257:
        //0065a257 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065a259:
        //0065a259 8d542414
        lea edx, [esp + 014h]
        gaussian_0065a25d:
        //0065a25d 57
        push edi
        gaussian_0065a25e:
        //0065a25e 52
        push edx
        gaussian_0065a25f:
        //0065a25f 6a02
        push 2
        gaussian_0065a261:
        //0065a261 ff9054020000
        call dword ptr [eax + 0254h]
        gaussian_0065a267:
        //0065a267 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065a26d:
        //0065a26d 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065a26f:
        //0065a26f 8d141b
        lea edx, [ebx + ebx]
        gaussian_0065a272:
        //0065a272 03d2
        add edx, edx
        gaussian_0065a274:
        //0065a274 03d2
        add edx, edx
        gaussian_0065a276:
        //0065a276 03d2
        add edx, edx
        gaussian_0065a278:
        //0065a278 039424bc000000
        add edx, dword ptr [esp + 0bch]
        gaussian_0065a27f:
        //0065a27f 57
        push edi
        gaussian_0065a280:
        //0065a280 52
        push edx
        gaussian_0065a281:
        //0065a281 6a00
        push 0
        gaussian_0065a283:
        //0065a283 ff90c8000000
        call dword ptr [eax + 0c8h]
        gaussian_0065a289:
        //0065a289 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065a28f:
        //0065a28f 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065a291:
        //0065a291 6a02
        push 2
        gaussian_0065a293:
        //0065a293 6a00
        push 0
        gaussian_0065a295:
        //0065a295 6a05
        push 5
        gaussian_0065a297:
        //0065a297 ff9050010000
        call dword ptr [eax + 0150h]
        gaussian_0065a29d:
        //0065a29d 03df
        add ebx, edi
        gaussian_0065a29f:
        //0065a29f 45
        inc ebp
        gaussian_0065a2a0:
        //0065a2a0 3b6e0c
        cmp ebp, dword ptr [esi + 0ch]
        gaussian_0065a2a3:
        //0065a2a3 0f8c0effffff
        jl gaussian_0065a1b7
        gaussian_0065a2a9:
        //0065a2a9 8b5c240c
        mov ebx, dword ptr [esp + 0ch]
        gaussian_0065a2ad:
        //0065a2ad 8b742410
        mov esi, dword ptr [esp + 010h]
        gaussian_0065a2b1:
        //0065a2b1 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065a2b7:
        //0065a2b7 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065a2b9:
        //0065a2b9 6a01
        push 1
        gaussian_0065a2bb:
        //0065a2bb ff90d8010000
        call dword ptr [eax + 01d8h]
        gaussian_0065a2c1:
        //0065a2c1 81c4a4000000
        add esp, 0a4h
        gaussian_0065a2c7:
        //0065a2c7 5d
        pop ebp
        gaussian_0065a2c8:
        //0065a2c8 5f
        pop edi
        gaussian_0065a2c9:
        //0065a2c9 c21000
        ret 010h
    }
}
__declspec(naked) void __cdecl gaussianNative0065a354() {
    __asm {
        gaussian_0065a354:
        //0065a354 55
        push ebp
        gaussian_0065a355:
        //0065a355 8bec
        mov ebp, esp
        gaussian_0065a357:
        //0065a357 6aff
        push -1
        gaussian_0065a359:
        //0065a359 685e0e8d00
        push offset lrcGaussianHandler0065a354
        gaussian_0065a35e:
        //0065a35e 64a100000000
        mov eax, dword ptr fs:[0]
        gaussian_0065a364:
        //0065a364 50
        push eax
        gaussian_0065a365:
        //0065a365 64892500000000
        mov dword ptr fs:[0], esp
        gaussian_0065a36c:
        //0065a36c 81ecc8000000
        sub esp, 0c8h
        gaussian_0065a372:
        //0065a372 8965f0
        mov dword ptr [ebp - 010h], esp
        gaussian_0065a375:
        //0065a375 897dd0
        mov dword ptr [ebp - 030h], edi
        gaussian_0065a378:
        //0065a378 8975d4
        mov dword ptr [ebp - 02ch], esi
        gaussian_0065a37b:
        //0065a37b 895dd8
        mov dword ptr [ebp - 028h], ebx
        gaussian_0065a37e:
        //0065a37e 894de4
        mov dword ptr [ebp - 01ch], ecx
        gaussian_0065a381:
        //0065a381 8b5d08
        mov ebx, dword ptr [ebp + 8]
        gaussian_0065a384:
        //0065a384 a1544e9300
        push edx
        mov edx,dword ptr [gaussianReferencesCell]
        mov eax, dword ptr [edx + 00h]
        pop edx
        gaussian_0065a389:
        //0065a389 85c0
        test eax, eax
        gaussian_0065a38b:
        //0065a38b 0f84091d0000
        je gaussian_0065c09a
        gaussian_0065a391:
        //0065a391 83c002
        add eax, 2
        gaussian_0065a394:
        //0065a394 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        gaussian_0065a397:
        //0065a397 a3544e9300
        push edx
        mov edx,dword ptr [gaussianReferencesCell]
        mov dword ptr [edx + 00h], eax
        pop edx
        gaussian_0065a39c:
        //0065a39c e867fcffff
        call gaussianNative0065a008
        gaussian_0065a3a1:
        //0065a3a1 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        gaussian_0065a3a4:
        //0065a3a4 8d4dc0
        lea ecx, [ebp - 040h]
        gaussian_0065a3a7:
        //0065a3a7 8918
        mov dword ptr [eax], ebx
        gaussian_0065a3a9:
        //0065a3a9 c7400400000000
        mov dword ptr [eax + 4], 0
        gaussian_0065a3b0:
        //0065a3b0 ff35286a9b00
        push eax
        mov eax,dword ptr [gaussianDefaultAllocatorCell]
        mov eax,dword ptr [eax + 00h]
        xchg eax,dword ptr [esp]
        gaussian_0065a3b6:
        //0065a3b6 e8d9610500
        call gaussianNative006b0594
        gaussian_0065a3bb:
        //0065a3bb c745fc00000000
        mov dword ptr [ebp - 4], 0
        gaussian_0065a3c2:
        //0065a3c2 8b55c4
        mov edx, dword ptr [ebp - 03ch]
        gaussian_0065a3c5:
        //0065a3c5 8d4264
        lea eax, [edx + 064h]
        gaussian_0065a3c8:
        //0065a3c8 3b45c0
        cmp eax, dword ptr [ebp - 040h]
        gaussian_0065a3cb:
        //0065a3cb 7e2e
        jle gaussian_0065a3fb
        gaussian_0065a3cd:
        //0065a3cd 8b75cc
        mov esi, dword ptr [ebp - 034h]
        gaussian_0065a3d0:
        //0065a3d0 8d8412c8000000
        lea eax, [edx + edx + 0c8h]
        gaussian_0065a3d7:
        //0065a3d7 03c0
        add eax, eax
        gaussian_0065a3d9:
        //0065a3d9 8b16
        mov edx, dword ptr [esi]
        gaussian_0065a3db:
        //0065a3db 8bce
        mov ecx, esi
        gaussian_0065a3dd:
        //0065a3dd 50
        push eax
        gaussian_0065a3de:
        //0065a3de ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065a3e1:
        //0065a3e1 ff5220
        call dword ptr [edx + 020h]
        gaussian_0065a3e4:
        //0065a3e4 8bd8
        mov ebx, eax
        gaussian_0065a3e6:
        //0065a3e6 8b16
        mov edx, dword ptr [esi]
        gaussian_0065a3e8:
        //0065a3e8 8bce
        mov ecx, esi
        gaussian_0065a3ea:
        //0065a3ea 53
        push ebx
        gaussian_0065a3eb:
        //0065a3eb ff5208
        call dword ptr [edx + 8]
        gaussian_0065a3ee:
        //0065a3ee 85db
        test ebx, ebx
        gaussian_0065a3f0:
        //0065a3f0 7409
        je gaussian_0065a3fb
        gaussian_0065a3f2:
        //0065a3f2 c1e802
        shr eax, 2
        gaussian_0065a3f5:
        //0065a3f5 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065a3f8:
        //0065a3f8 895dc8
        mov dword ptr [ebp - 038h], ebx
        gaussian_0065a3fb:
        //0065a3fb 33c0
        xor eax, eax
        gaussian_0065a3fd:
        //0065a3fd 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        gaussian_0065a400:
        //0065a400 833a00
        cmp dword ptr [edx], 0
        gaussian_0065a403:
        //0065a403 8945e8
        mov dword ptr [ebp - 018h], eax
        gaussian_0065a406:
        //0065a406 0f8e660e0000
        jle gaussian_0065b272
        gaussian_0065a40c:
        //0065a40c 8bc2
        mov eax, edx
        gaussian_0065a40e:
        //0065a40e 8d5008
        lea edx, [eax + 8]
        gaussian_0065a411:
        //0065a411 8955dc
        mov dword ptr [ebp - 024h], edx
        gaussian_0065a414:
        //0065a414 c745c400000000
        mov dword ptr [ebp - 03ch], 0
        gaussian_0065a41b:
        //0065a41b 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a41e:
        //0065a41e c78578ffffff01000000
        mov dword ptr [ebp - 088h], 1
        gaussian_0065a428:
        //0065a428 85c0
        test eax, eax
        gaussian_0065a42a:
        //0065a42a 7e17
        jle gaussian_0065a443
        gaussian_0065a42c:
        //0065a42c 8b55c8
        mov edx, dword ptr [ebp - 038h]
        gaussian_0065a42f:
        //0065a42f 8b8578ffffff
        mov eax, dword ptr [ebp - 088h]
        gaussian_0065a435:
        //0065a435 8902
        mov dword ptr [edx], eax
        gaussian_0065a437:
        //0065a437 8b55c4
        mov edx, dword ptr [ebp - 03ch]
        gaussian_0065a43a:
        //0065a43a 42
        inc edx
        gaussian_0065a43b:
        //0065a43b 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a43e:
        //0065a43e 8955c4
        mov dword ptr [ebp - 03ch], edx
        gaussian_0065a441:
        //0065a441 eb54
        jmp gaussian_0065a497
        gaussian_0065a443:
        //0065a443 ba01000000
        mov edx, 1
        gaussian_0065a448:
        //0065a448 7f05
        jg gaussian_0065a44f
        gaussian_0065a44a:
        //0065a44a ba08000000
        mov edx, 8
        gaussian_0065a44f:
        //0065a44f 8b75cc
        mov esi, dword ptr [ebp - 034h]
        gaussian_0065a452:
        //0065a452 03d2
        add edx, edx
        gaussian_0065a454:
        //0065a454 03d2
        add edx, edx
        gaussian_0065a456:
        //0065a456 8b06
        mov eax, dword ptr [esi]
        gaussian_0065a458:
        //0065a458 8bce
        mov ecx, esi
        gaussian_0065a45a:
        //0065a45a 52
        push edx
        gaussian_0065a45b:
        //0065a45b ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065a45e:
        //0065a45e ff5020
        call dword ptr [eax + 020h]
        gaussian_0065a461:
        //0065a461 8bd8
        mov ebx, eax
        gaussian_0065a463:
        //0065a463 8b16
        mov edx, dword ptr [esi]
        gaussian_0065a465:
        //0065a465 8bce
        mov ecx, esi
        gaussian_0065a467:
        //0065a467 53
        push ebx
        gaussian_0065a468:
        //0065a468 ff5208
        call dword ptr [edx + 8]
        gaussian_0065a46b:
        //0065a46b 85db
        test ebx, ebx
        gaussian_0065a46d:
        //0065a46d 0f84fa1b0000
        je gaussian_0065c06d
        gaussian_0065a473:
        //0065a473 c1e802
        shr eax, 2
        gaussian_0065a476:
        //0065a476 8b55c4
        mov edx, dword ptr [ebp - 03ch]
        gaussian_0065a479:
        //0065a479 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065a47c:
        //0065a47c 895dc8
        mov dword ptr [ebp - 038h], ebx
        gaussian_0065a47f:
        //0065a47f 03d2
        add edx, edx
        gaussian_0065a481:
        //0065a481 03d2
        add edx, edx
        gaussian_0065a483:
        //0065a483 03da
        add ebx, edx
        gaussian_0065a485:
        //0065a485 8b9578ffffff
        mov edx, dword ptr [ebp - 088h]
        gaussian_0065a48b:
        //0065a48b 8913
        mov dword ptr [ebx], edx
        gaussian_0065a48d:
        //0065a48d 8b55c4
        mov edx, dword ptr [ebp - 03ch]
        gaussian_0065a490:
        //0065a490 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a493:
        //0065a493 42
        inc edx
        gaussian_0065a494:
        //0065a494 8955c4
        mov dword ptr [ebp - 03ch], edx
        gaussian_0065a497:
        //0065a497 c78574ffffff01000000
        mov dword ptr [ebp - 08ch], 1
        gaussian_0065a4a1:
        //0065a4a1 8d4a01
        lea ecx, [edx + 1]
        gaussian_0065a4a4:
        //0065a4a4 3bc8
        cmp ecx, eax
        gaussian_0065a4a6:
        //0065a4a6 7f1b
        jg gaussian_0065a4c3
        gaussian_0065a4a8:
        //0065a4a8 03d2
        add edx, edx
        gaussian_0065a4aa:
        //0065a4aa 03d2
        add edx, edx
        gaussian_0065a4ac:
        //0065a4ac 0355c8
        add edx, dword ptr [ebp - 038h]
        gaussian_0065a4af:
        //0065a4af 8b8574ffffff
        mov eax, dword ptr [ebp - 08ch]
        gaussian_0065a4b5:
        //0065a4b5 8902
        mov dword ptr [edx], eax
        gaussian_0065a4b7:
        //0065a4b7 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        gaussian_0065a4ba:
        //0065a4ba 41
        inc ecx
        gaussian_0065a4bb:
        //0065a4bb 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a4be:
        //0065a4be 894dc4
        mov dword ptr [ebp - 03ch], ecx
        gaussian_0065a4c1:
        //0065a4c1 eb65
        jmp gaussian_0065a528
        gaussian_0065a4c3:
        //0065a4c3 7e1b
        jle gaussian_0065a4e0
        gaussian_0065a4c5:
        //0065a4c5 83c107
        add ecx, 7
        gaussian_0065a4c8:
        //0065a4c8 b801000080
        mov eax, 080000001h
        gaussian_0065a4cd:
        //0065a4cd f7e9
        imul ecx
        gaussian_0065a4cf:
        //0065a4cf 03d1
        add edx, ecx
        gaussian_0065a4d1:
        //0065a4d1 c1fa02
        sar edx, 2
        gaussian_0065a4d4:
        //0065a4d4 c1f91f
        sar ecx, 01fh
        gaussian_0065a4d7:
        //0065a4d7 2bd1
        sub edx, ecx
        gaussian_0065a4d9:
        //0065a4d9 03d2
        add edx, edx
        gaussian_0065a4db:
        //0065a4db 03d2
        add edx, edx
        gaussian_0065a4dd:
        //0065a4dd 8d0c12
        lea ecx, [edx + edx]
        gaussian_0065a4e0:
        //0065a4e0 8b75cc
        mov esi, dword ptr [ebp - 034h]
        gaussian_0065a4e3:
        //0065a4e3 03c9
        add ecx, ecx
        gaussian_0065a4e5:
        //0065a4e5 03c9
        add ecx, ecx
        gaussian_0065a4e7:
        //0065a4e7 8b06
        mov eax, dword ptr [esi]
        gaussian_0065a4e9:
        //0065a4e9 51
        push ecx
        gaussian_0065a4ea:
        //0065a4ea ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065a4ed:
        //0065a4ed 8bce
        mov ecx, esi
        gaussian_0065a4ef:
        //0065a4ef ff5020
        call dword ptr [eax + 020h]
        gaussian_0065a4f2:
        //0065a4f2 8bd8
        mov ebx, eax
        gaussian_0065a4f4:
        //0065a4f4 8b16
        mov edx, dword ptr [esi]
        gaussian_0065a4f6:
        //0065a4f6 8bce
        mov ecx, esi
        gaussian_0065a4f8:
        //0065a4f8 53
        push ebx
        gaussian_0065a4f9:
        //0065a4f9 ff5208
        call dword ptr [edx + 8]
        gaussian_0065a4fc:
        //0065a4fc 85db
        test ebx, ebx
        gaussian_0065a4fe:
        //0065a4fe 0f843c1b0000
        je gaussian_0065c040
        gaussian_0065a504:
        //0065a504 c1e802
        shr eax, 2
        gaussian_0065a507:
        //0065a507 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        gaussian_0065a50a:
        //0065a50a 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065a50d:
        //0065a50d 895dc8
        mov dword ptr [ebp - 038h], ebx
        gaussian_0065a510:
        //0065a510 03c9
        add ecx, ecx
        gaussian_0065a512:
        //0065a512 03c9
        add ecx, ecx
        gaussian_0065a514:
        //0065a514 03d9
        add ebx, ecx
        gaussian_0065a516:
        //0065a516 8b9574ffffff
        mov edx, dword ptr [ebp - 08ch]
        gaussian_0065a51c:
        //0065a51c 8913
        mov dword ptr [ebx], edx
        gaussian_0065a51e:
        //0065a51e 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        gaussian_0065a521:
        //0065a521 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a524:
        //0065a524 41
        inc ecx
        gaussian_0065a525:
        //0065a525 894dc4
        mov dword ptr [ebp - 03ch], ecx
        gaussian_0065a528:
        //0065a528 33d2
        xor edx, edx
        gaussian_0065a52a:
        //0065a52a 8955ec
        mov dword ptr [ebp - 014h], edx
        gaussian_0065a52d:
        //0065a52d 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        gaussian_0065a530:
        //0065a530 8b55e8
        mov edx, dword ptr [ebp - 018h]
        gaussian_0065a533:
        //0065a533 3b13
        cmp edx, dword ptr [ebx]
        gaussian_0065a535:
        //0065a535 0f8daa010000
        jge gaussian_0065a6e5
        gaussian_0065a53b:
        //0065a53b c745980e000000
        mov dword ptr [ebp - 068h], 0eh
        gaussian_0065a542:
        //0065a542 8d7101
        lea esi, [ecx + 1]
        gaussian_0065a545:
        //0065a545 3bf0
        cmp esi, eax
        gaussian_0065a547:
        //0065a547 7f18
        jg gaussian_0065a561
        gaussian_0065a549:
        //0065a549 03c9
        add ecx, ecx
        gaussian_0065a54b:
        //0065a54b 03c9
        add ecx, ecx
        gaussian_0065a54d:
        //0065a54d 034dc8
        add ecx, dword ptr [ebp - 038h]
        gaussian_0065a550:
        //0065a550 8b4598
        mov eax, dword ptr [ebp - 068h]
        gaussian_0065a553:
        //0065a553 8901
        mov dword ptr [ecx], eax
        gaussian_0065a555:
        //0065a555 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065a558:
        //0065a558 46
        inc esi
        gaussian_0065a559:
        //0065a559 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a55c:
        //0065a55c 8975c4
        mov dword ptr [ebp - 03ch], esi
        gaussian_0065a55f:
        //0065a55f eb62
        jmp gaussian_0065a5c3
        gaussian_0065a561:
        //0065a561 7e1b
        jle gaussian_0065a57e
        gaussian_0065a563:
        //0065a563 83c607
        add esi, 7
        gaussian_0065a566:
        //0065a566 b801000080
        mov eax, 080000001h
        gaussian_0065a56b:
        //0065a56b f7ee
        imul esi
        gaussian_0065a56d:
        //0065a56d 03d6
        add edx, esi
        gaussian_0065a56f:
        //0065a56f c1fa02
        sar edx, 2
        gaussian_0065a572:
        //0065a572 c1fe1f
        sar esi, 01fh
        gaussian_0065a575:
        //0065a575 2bd6
        sub edx, esi
        gaussian_0065a577:
        //0065a577 03d2
        add edx, edx
        gaussian_0065a579:
        //0065a579 03d2
        add edx, edx
        gaussian_0065a57b:
        //0065a57b 8d3412
        lea esi, [edx + edx]
        gaussian_0065a57e:
        //0065a57e 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        gaussian_0065a581:
        //0065a581 03f6
        add esi, esi
        gaussian_0065a583:
        //0065a583 03f6
        add esi, esi
        gaussian_0065a585:
        //0065a585 8b07
        mov eax, dword ptr [edi]
        gaussian_0065a587:
        //0065a587 8bcf
        mov ecx, edi
        gaussian_0065a589:
        //0065a589 56
        push esi
        gaussian_0065a58a:
        //0065a58a ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065a58d:
        //0065a58d ff5020
        call dword ptr [eax + 020h]
        gaussian_0065a590:
        //0065a590 8bd8
        mov ebx, eax
        gaussian_0065a592:
        //0065a592 8b17
        mov edx, dword ptr [edi]
        gaussian_0065a594:
        //0065a594 8bcf
        mov ecx, edi
        gaussian_0065a596:
        //0065a596 53
        push ebx
        gaussian_0065a597:
        //0065a597 ff5208
        call dword ptr [edx + 8]
        gaussian_0065a59a:
        //0065a59a 85db
        test ebx, ebx
        gaussian_0065a59c:
        //0065a59c 0f84bf170000
        je gaussian_0065bd61
        gaussian_0065a5a2:
        //0065a5a2 c1e802
        shr eax, 2
        gaussian_0065a5a5:
        //0065a5a5 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065a5a8:
        //0065a5a8 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065a5ab:
        //0065a5ab 895dc8
        mov dword ptr [ebp - 038h], ebx
        gaussian_0065a5ae:
        //0065a5ae 03f6
        add esi, esi
        gaussian_0065a5b0:
        //0065a5b0 03f6
        add esi, esi
        gaussian_0065a5b2:
        //0065a5b2 03de
        add ebx, esi
        gaussian_0065a5b4:
        //0065a5b4 8b5598
        mov edx, dword ptr [ebp - 068h]
        gaussian_0065a5b7:
        //0065a5b7 8913
        mov dword ptr [ebx], edx
        gaussian_0065a5b9:
        //0065a5b9 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065a5bc:
        //0065a5bc 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a5bf:
        //0065a5bf 46
        inc esi
        gaussian_0065a5c0:
        //0065a5c0 8975c4
        mov dword ptr [ebp - 03ch], esi
        gaussian_0065a5c3:
        //0065a5c3 c745940e000000
        mov dword ptr [ebp - 06ch], 0eh
        gaussian_0065a5ca:
        //0065a5ca 8d5e01
        lea ebx, [esi + 1]
        gaussian_0065a5cd:
        //0065a5cd 3bd8
        cmp ebx, eax
        gaussian_0065a5cf:
        //0065a5cf 7f18
        jg gaussian_0065a5e9
        gaussian_0065a5d1:
        //0065a5d1 03f6
        add esi, esi
        gaussian_0065a5d3:
        //0065a5d3 03f6
        add esi, esi
        gaussian_0065a5d5:
        //0065a5d5 0375c8
        add esi, dword ptr [ebp - 038h]
        gaussian_0065a5d8:
        //0065a5d8 8b4594
        mov eax, dword ptr [ebp - 06ch]
        gaussian_0065a5db:
        //0065a5db 8906
        mov dword ptr [esi], eax
        gaussian_0065a5dd:
        //0065a5dd 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065a5e0:
        //0065a5e0 43
        inc ebx
        gaussian_0065a5e1:
        //0065a5e1 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a5e4:
        //0065a5e4 895dc4
        mov dword ptr [ebp - 03ch], ebx
        gaussian_0065a5e7:
        //0065a5e7 eb62
        jmp gaussian_0065a64b
        gaussian_0065a5e9:
        //0065a5e9 7e1b
        jle gaussian_0065a606
        gaussian_0065a5eb:
        //0065a5eb 83c307
        add ebx, 7
        gaussian_0065a5ee:
        //0065a5ee b801000080
        mov eax, 080000001h
        gaussian_0065a5f3:
        //0065a5f3 f7eb
        imul ebx
        gaussian_0065a5f5:
        //0065a5f5 03d3
        add edx, ebx
        gaussian_0065a5f7:
        //0065a5f7 c1fa02
        sar edx, 2
        gaussian_0065a5fa:
        //0065a5fa c1fb1f
        sar ebx, 01fh
        gaussian_0065a5fd:
        //0065a5fd 2bd3
        sub edx, ebx
        gaussian_0065a5ff:
        //0065a5ff 03d2
        add edx, edx
        gaussian_0065a601:
        //0065a601 03d2
        add edx, edx
        gaussian_0065a603:
        //0065a603 8d1c12
        lea ebx, [edx + edx]
        gaussian_0065a606:
        //0065a606 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        gaussian_0065a609:
        //0065a609 03db
        add ebx, ebx
        gaussian_0065a60b:
        //0065a60b 03db
        add ebx, ebx
        gaussian_0065a60d:
        //0065a60d 8b07
        mov eax, dword ptr [edi]
        gaussian_0065a60f:
        //0065a60f 8bcf
        mov ecx, edi
        gaussian_0065a611:
        //0065a611 53
        push ebx
        gaussian_0065a612:
        //0065a612 ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065a615:
        //0065a615 ff5020
        call dword ptr [eax + 020h]
        gaussian_0065a618:
        //0065a618 8bf0
        mov esi, eax
        gaussian_0065a61a:
        //0065a61a 8b17
        mov edx, dword ptr [edi]
        gaussian_0065a61c:
        //0065a61c 8bcf
        mov ecx, edi
        gaussian_0065a61e:
        //0065a61e 56
        push esi
        gaussian_0065a61f:
        //0065a61f ff5208
        call dword ptr [edx + 8]
        gaussian_0065a622:
        //0065a622 85f6
        test esi, esi
        gaussian_0065a624:
        //0065a624 0f840d170000
        je gaussian_0065bd37
        gaussian_0065a62a:
        //0065a62a c1e802
        shr eax, 2
        gaussian_0065a62d:
        //0065a62d 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065a630:
        //0065a630 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065a633:
        //0065a633 8975c8
        mov dword ptr [ebp - 038h], esi
        gaussian_0065a636:
        //0065a636 03db
        add ebx, ebx
        gaussian_0065a638:
        //0065a638 03db
        add ebx, ebx
        gaussian_0065a63a:
        //0065a63a 03f3
        add esi, ebx
        gaussian_0065a63c:
        //0065a63c 8b5594
        mov edx, dword ptr [ebp - 06ch]
        gaussian_0065a63f:
        //0065a63f 8916
        mov dword ptr [esi], edx
        gaussian_0065a641:
        //0065a641 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065a644:
        //0065a644 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a647:
        //0065a647 43
        inc ebx
        gaussian_0065a648:
        //0065a648 895dc4
        mov dword ptr [ebp - 03ch], ebx
        gaussian_0065a64b:
        //0065a64b 8b55ec
        mov edx, dword ptr [ebp - 014h]
        gaussian_0065a64e:
        //0065a64e 8d4b01
        lea ecx, [ebx + 1]
        gaussian_0065a651:
        //0065a651 3bc8
        cmp ecx, eax
        gaussian_0065a653:
        //0065a653 895590
        mov dword ptr [ebp - 070h], edx
        gaussian_0065a656:
        //0065a656 7f18
        jg gaussian_0065a670
        gaussian_0065a658:
        //0065a658 03db
        add ebx, ebx
        gaussian_0065a65a:
        //0065a65a 03db
        add ebx, ebx
        gaussian_0065a65c:
        //0065a65c 035dc8
        add ebx, dword ptr [ebp - 038h]
        gaussian_0065a65f:
        //0065a65f 8b4590
        mov eax, dword ptr [ebp - 070h]
        gaussian_0065a662:
        //0065a662 8903
        mov dword ptr [ebx], eax
        gaussian_0065a664:
        //0065a664 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        gaussian_0065a667:
        //0065a667 41
        inc ecx
        gaussian_0065a668:
        //0065a668 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a66b:
        //0065a66b 894dc4
        mov dword ptr [ebp - 03ch], ecx
        gaussian_0065a66e:
        //0065a66e eb62
        jmp gaussian_0065a6d2
        gaussian_0065a670:
        //0065a670 7e1b
        jle gaussian_0065a68d
        gaussian_0065a672:
        //0065a672 83c107
        add ecx, 7
        gaussian_0065a675:
        //0065a675 b801000080
        mov eax, 080000001h
        gaussian_0065a67a:
        //0065a67a f7e9
        imul ecx
        gaussian_0065a67c:
        //0065a67c 03d1
        add edx, ecx
        gaussian_0065a67e:
        //0065a67e c1fa02
        sar edx, 2
        gaussian_0065a681:
        //0065a681 c1f91f
        sar ecx, 01fh
        gaussian_0065a684:
        //0065a684 2bd1
        sub edx, ecx
        gaussian_0065a686:
        //0065a686 03d2
        add edx, edx
        gaussian_0065a688:
        //0065a688 03d2
        add edx, edx
        gaussian_0065a68a:
        //0065a68a 8d0c12
        lea ecx, [edx + edx]
        gaussian_0065a68d:
        //0065a68d 8b75cc
        mov esi, dword ptr [ebp - 034h]
        gaussian_0065a690:
        //0065a690 03c9
        add ecx, ecx
        gaussian_0065a692:
        //0065a692 03c9
        add ecx, ecx
        gaussian_0065a694:
        //0065a694 8b06
        mov eax, dword ptr [esi]
        gaussian_0065a696:
        //0065a696 51
        push ecx
        gaussian_0065a697:
        //0065a697 ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065a69a:
        //0065a69a 8bce
        mov ecx, esi
        gaussian_0065a69c:
        //0065a69c ff5020
        call dword ptr [eax + 020h]
        gaussian_0065a69f:
        //0065a69f 8bd8
        mov ebx, eax
        gaussian_0065a6a1:
        //0065a6a1 8b16
        mov edx, dword ptr [esi]
        gaussian_0065a6a3:
        //0065a6a3 8bce
        mov ecx, esi
        gaussian_0065a6a5:
        //0065a6a5 53
        push ebx
        gaussian_0065a6a6:
        //0065a6a6 ff5208
        call dword ptr [edx + 8]
        gaussian_0065a6a9:
        //0065a6a9 85db
        test ebx, ebx
        gaussian_0065a6ab:
        //0065a6ab 0f845c160000
        je gaussian_0065bd0d
        gaussian_0065a6b1:
        //0065a6b1 c1e802
        shr eax, 2
        gaussian_0065a6b4:
        //0065a6b4 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        gaussian_0065a6b7:
        //0065a6b7 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065a6ba:
        //0065a6ba 895dc8
        mov dword ptr [ebp - 038h], ebx
        gaussian_0065a6bd:
        //0065a6bd 03c9
        add ecx, ecx
        gaussian_0065a6bf:
        //0065a6bf 03c9
        add ecx, ecx
        gaussian_0065a6c1:
        //0065a6c1 03d9
        add ebx, ecx
        gaussian_0065a6c3:
        //0065a6c3 8b5590
        mov edx, dword ptr [ebp - 070h]
        gaussian_0065a6c6:
        //0065a6c6 8913
        mov dword ptr [ebx], edx
        gaussian_0065a6c8:
        //0065a6c8 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        gaussian_0065a6cb:
        //0065a6cb 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a6ce:
        //0065a6ce 41
        inc ecx
        gaussian_0065a6cf:
        //0065a6cf 894dc4
        mov dword ptr [ebp - 03ch], ecx
        gaussian_0065a6d2:
        //0065a6d2 8b55ec
        mov edx, dword ptr [ebp - 014h]
        gaussian_0065a6d5:
        //0065a6d5 42
        inc edx
        gaussian_0065a6d6:
        //0065a6d6 8955ec
        mov dword ptr [ebp - 014h], edx
        gaussian_0065a6d9:
        //0065a6d9 ff45e8
        inc dword ptr [ebp - 018h]
        gaussian_0065a6dc:
        //0065a6dc 83fa04
        cmp edx, 4
        gaussian_0065a6df:
        //0065a6df 0f8c48feffff
        jl gaussian_0065a52d
        gaussian_0065a6e5:
        //0065a6e5 8b75e4
        mov esi, dword ptr [ebp - 01ch]
        gaussian_0065a6e8:
        //0065a6e8 8b5e04
        mov ebx, dword ptr [esi + 4]
        gaussian_0065a6eb:
        //0065a6eb 8b55ec
        mov edx, dword ptr [ebp - 014h]
        gaussian_0065a6ee:
        //0065a6ee 3bda
        cmp ebx, edx
        gaussian_0065a6f0:
        //0065a6f0 7f02
        jg gaussian_0065a6f4
        gaussian_0065a6f2:
        //0065a6f2 8bda
        mov ebx, edx
        gaussian_0065a6f4:
        //0065a6f4 895e04
        mov dword ptr [esi + 4], ebx
        gaussian_0065a6f7:
        //0065a6f7 8d7101
        lea esi, [ecx + 1]
        gaussian_0065a6fa:
        //0065a6fa 3bf0
        cmp esi, eax
        gaussian_0065a6fc:
        //0065a6fc c78570ffffff08000000
        mov dword ptr [ebp - 090h], 8
        gaussian_0065a706:
        //0065a706 7f1b
        jg gaussian_0065a723
        gaussian_0065a708:
        //0065a708 03c9
        add ecx, ecx
        gaussian_0065a70a:
        //0065a70a 03c9
        add ecx, ecx
        gaussian_0065a70c:
        //0065a70c 034dc8
        add ecx, dword ptr [ebp - 038h]
        gaussian_0065a70f:
        //0065a70f 8b8570ffffff
        mov eax, dword ptr [ebp - 090h]
        gaussian_0065a715:
        //0065a715 8901
        mov dword ptr [ecx], eax
        gaussian_0065a717:
        //0065a717 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065a71a:
        //0065a71a 46
        inc esi
        gaussian_0065a71b:
        //0065a71b 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a71e:
        //0065a71e 8975c4
        mov dword ptr [ebp - 03ch], esi
        gaussian_0065a721:
        //0065a721 eb65
        jmp gaussian_0065a788
        gaussian_0065a723:
        //0065a723 7e1b
        jle gaussian_0065a740
        gaussian_0065a725:
        //0065a725 83c607
        add esi, 7
        gaussian_0065a728:
        //0065a728 b801000080
        mov eax, 080000001h
        gaussian_0065a72d:
        //0065a72d f7ee
        imul esi
        gaussian_0065a72f:
        //0065a72f 03d6
        add edx, esi
        gaussian_0065a731:
        //0065a731 c1fa02
        sar edx, 2
        gaussian_0065a734:
        //0065a734 c1fe1f
        sar esi, 01fh
        gaussian_0065a737:
        //0065a737 2bd6
        sub edx, esi
        gaussian_0065a739:
        //0065a739 03d2
        add edx, edx
        gaussian_0065a73b:
        //0065a73b 03d2
        add edx, edx
        gaussian_0065a73d:
        //0065a73d 8d3412
        lea esi, [edx + edx]
        gaussian_0065a740:
        //0065a740 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        gaussian_0065a743:
        //0065a743 03f6
        add esi, esi
        gaussian_0065a745:
        //0065a745 03f6
        add esi, esi
        gaussian_0065a747:
        //0065a747 8b07
        mov eax, dword ptr [edi]
        gaussian_0065a749:
        //0065a749 8bcf
        mov ecx, edi
        gaussian_0065a74b:
        //0065a74b 56
        push esi
        gaussian_0065a74c:
        //0065a74c ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065a74f:
        //0065a74f ff5020
        call dword ptr [eax + 020h]
        gaussian_0065a752:
        //0065a752 8bd8
        mov ebx, eax
        gaussian_0065a754:
        //0065a754 8b17
        mov edx, dword ptr [edi]
        gaussian_0065a756:
        //0065a756 8bcf
        mov ecx, edi
        gaussian_0065a758:
        //0065a758 53
        push ebx
        gaussian_0065a759:
        //0065a759 ff5208
        call dword ptr [edx + 8]
        gaussian_0065a75c:
        //0065a75c 85db
        test ebx, ebx
        gaussian_0065a75e:
        //0065a75e 0f84af180000
        je gaussian_0065c013
        gaussian_0065a764:
        //0065a764 c1e802
        shr eax, 2
        gaussian_0065a767:
        //0065a767 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065a76a:
        //0065a76a 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065a76d:
        //0065a76d 895dc8
        mov dword ptr [ebp - 038h], ebx
        gaussian_0065a770:
        //0065a770 03f6
        add esi, esi
        gaussian_0065a772:
        //0065a772 03f6
        add esi, esi
        gaussian_0065a774:
        //0065a774 03de
        add ebx, esi
        gaussian_0065a776:
        //0065a776 8b9570ffffff
        mov edx, dword ptr [ebp - 090h]
        gaussian_0065a77c:
        //0065a77c 8913
        mov dword ptr [ebx], edx
        gaussian_0065a77e:
        //0065a77e 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065a781:
        //0065a781 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a784:
        //0065a784 46
        inc esi
        gaussian_0065a785:
        //0065a785 8975c4
        mov dword ptr [ebp - 03ch], esi
        gaussian_0065a788:
        //0065a788 c7856cffffff24000000
        mov dword ptr [ebp - 094h], 024h
        gaussian_0065a792:
        //0065a792 8d5e01
        lea ebx, [esi + 1]
        gaussian_0065a795:
        //0065a795 3bd8
        cmp ebx, eax
        gaussian_0065a797:
        //0065a797 7f1b
        jg gaussian_0065a7b4
        gaussian_0065a799:
        //0065a799 03f6
        add esi, esi
        gaussian_0065a79b:
        //0065a79b 03f6
        add esi, esi
        gaussian_0065a79d:
        //0065a79d 0375c8
        add esi, dword ptr [ebp - 038h]
        gaussian_0065a7a0:
        //0065a7a0 8b856cffffff
        mov eax, dword ptr [ebp - 094h]
        gaussian_0065a7a6:
        //0065a7a6 8906
        mov dword ptr [esi], eax
        gaussian_0065a7a8:
        //0065a7a8 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065a7ab:
        //0065a7ab 43
        inc ebx
        gaussian_0065a7ac:
        //0065a7ac 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a7af:
        //0065a7af 895dc4
        mov dword ptr [ebp - 03ch], ebx
        gaussian_0065a7b2:
        //0065a7b2 eb65
        jmp gaussian_0065a819
        gaussian_0065a7b4:
        //0065a7b4 7e1b
        jle gaussian_0065a7d1
        gaussian_0065a7b6:
        //0065a7b6 83c307
        add ebx, 7
        gaussian_0065a7b9:
        //0065a7b9 b801000080
        mov eax, 080000001h
        gaussian_0065a7be:
        //0065a7be f7eb
        imul ebx
        gaussian_0065a7c0:
        //0065a7c0 03d3
        add edx, ebx
        gaussian_0065a7c2:
        //0065a7c2 c1fa02
        sar edx, 2
        gaussian_0065a7c5:
        //0065a7c5 c1fb1f
        sar ebx, 01fh
        gaussian_0065a7c8:
        //0065a7c8 2bd3
        sub edx, ebx
        gaussian_0065a7ca:
        //0065a7ca 03d2
        add edx, edx
        gaussian_0065a7cc:
        //0065a7cc 03d2
        add edx, edx
        gaussian_0065a7ce:
        //0065a7ce 8d1c12
        lea ebx, [edx + edx]
        gaussian_0065a7d1:
        //0065a7d1 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        gaussian_0065a7d4:
        //0065a7d4 03db
        add ebx, ebx
        gaussian_0065a7d6:
        //0065a7d6 03db
        add ebx, ebx
        gaussian_0065a7d8:
        //0065a7d8 8b07
        mov eax, dword ptr [edi]
        gaussian_0065a7da:
        //0065a7da 8bcf
        mov ecx, edi
        gaussian_0065a7dc:
        //0065a7dc 53
        push ebx
        gaussian_0065a7dd:
        //0065a7dd ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065a7e0:
        //0065a7e0 ff5020
        call dword ptr [eax + 020h]
        gaussian_0065a7e3:
        //0065a7e3 8bf0
        mov esi, eax
        gaussian_0065a7e5:
        //0065a7e5 8b17
        mov edx, dword ptr [edi]
        gaussian_0065a7e7:
        //0065a7e7 8bcf
        mov ecx, edi
        gaussian_0065a7e9:
        //0065a7e9 56
        push esi
        gaussian_0065a7ea:
        //0065a7ea ff5208
        call dword ptr [edx + 8]
        gaussian_0065a7ed:
        //0065a7ed 85f6
        test esi, esi
        gaussian_0065a7ef:
        //0065a7ef 0f84f1170000
        je gaussian_0065bfe6
        gaussian_0065a7f5:
        //0065a7f5 c1e802
        shr eax, 2
        gaussian_0065a7f8:
        //0065a7f8 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065a7fb:
        //0065a7fb 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065a7fe:
        //0065a7fe 8975c8
        mov dword ptr [ebp - 038h], esi
        gaussian_0065a801:
        //0065a801 03db
        add ebx, ebx
        gaussian_0065a803:
        //0065a803 03db
        add ebx, ebx
        gaussian_0065a805:
        //0065a805 03f3
        add esi, ebx
        gaussian_0065a807:
        //0065a807 8b956cffffff
        mov edx, dword ptr [ebp - 094h]
        gaussian_0065a80d:
        //0065a80d 8916
        mov dword ptr [esi], edx
        gaussian_0065a80f:
        //0065a80f 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065a812:
        //0065a812 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a815:
        //0065a815 43
        inc ebx
        gaussian_0065a816:
        //0065a816 895dc4
        mov dword ptr [ebp - 03ch], ebx
        gaussian_0065a819:
        //0065a819 c78568ffffff00000000
        mov dword ptr [ebp - 098h], 0
        gaussian_0065a823:
        //0065a823 8d7301
        lea esi, [ebx + 1]
        gaussian_0065a826:
        //0065a826 3bf0
        cmp esi, eax
        gaussian_0065a828:
        //0065a828 7f1b
        jg gaussian_0065a845
        gaussian_0065a82a:
        //0065a82a 03db
        add ebx, ebx
        gaussian_0065a82c:
        //0065a82c 03db
        add ebx, ebx
        gaussian_0065a82e:
        //0065a82e 035dc8
        add ebx, dword ptr [ebp - 038h]
        gaussian_0065a831:
        //0065a831 8b8568ffffff
        mov eax, dword ptr [ebp - 098h]
        gaussian_0065a837:
        //0065a837 8903
        mov dword ptr [ebx], eax
        gaussian_0065a839:
        //0065a839 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065a83c:
        //0065a83c 46
        inc esi
        gaussian_0065a83d:
        //0065a83d 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a840:
        //0065a840 8975c4
        mov dword ptr [ebp - 03ch], esi
        gaussian_0065a843:
        //0065a843 eb65
        jmp gaussian_0065a8aa
        gaussian_0065a845:
        //0065a845 7e1b
        jle gaussian_0065a862
        gaussian_0065a847:
        //0065a847 83c607
        add esi, 7
        gaussian_0065a84a:
        //0065a84a b801000080
        mov eax, 080000001h
        gaussian_0065a84f:
        //0065a84f f7ee
        imul esi
        gaussian_0065a851:
        //0065a851 03d6
        add edx, esi
        gaussian_0065a853:
        //0065a853 c1fa02
        sar edx, 2
        gaussian_0065a856:
        //0065a856 c1fe1f
        sar esi, 01fh
        gaussian_0065a859:
        //0065a859 2bd6
        sub edx, esi
        gaussian_0065a85b:
        //0065a85b 03d2
        add edx, edx
        gaussian_0065a85d:
        //0065a85d 03d2
        add edx, edx
        gaussian_0065a85f:
        //0065a85f 8d3412
        lea esi, [edx + edx]
        gaussian_0065a862:
        //0065a862 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        gaussian_0065a865:
        //0065a865 03f6
        add esi, esi
        gaussian_0065a867:
        //0065a867 03f6
        add esi, esi
        gaussian_0065a869:
        //0065a869 8b07
        mov eax, dword ptr [edi]
        gaussian_0065a86b:
        //0065a86b 8bcf
        mov ecx, edi
        gaussian_0065a86d:
        //0065a86d 56
        push esi
        gaussian_0065a86e:
        //0065a86e ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065a871:
        //0065a871 ff5020
        call dword ptr [eax + 020h]
        gaussian_0065a874:
        //0065a874 8bd8
        mov ebx, eax
        gaussian_0065a876:
        //0065a876 8b17
        mov edx, dword ptr [edi]
        gaussian_0065a878:
        //0065a878 8bcf
        mov ecx, edi
        gaussian_0065a87a:
        //0065a87a 53
        push ebx
        gaussian_0065a87b:
        //0065a87b ff5208
        call dword ptr [edx + 8]
        gaussian_0065a87e:
        //0065a87e 85db
        test ebx, ebx
        gaussian_0065a880:
        //0065a880 0f8433170000
        je gaussian_0065bfb9
        gaussian_0065a886:
        //0065a886 c1e802
        shr eax, 2
        gaussian_0065a889:
        //0065a889 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065a88c:
        //0065a88c 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065a88f:
        //0065a88f 895dc8
        mov dword ptr [ebp - 038h], ebx
        gaussian_0065a892:
        //0065a892 03f6
        add esi, esi
        gaussian_0065a894:
        //0065a894 03f6
        add esi, esi
        gaussian_0065a896:
        //0065a896 03de
        add ebx, esi
        gaussian_0065a898:
        //0065a898 8b9568ffffff
        mov edx, dword ptr [ebp - 098h]
        gaussian_0065a89e:
        //0065a89e 8913
        mov dword ptr [ebx], edx
        gaussian_0065a8a0:
        //0065a8a0 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065a8a3:
        //0065a8a3 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a8a6:
        //0065a8a6 46
        inc esi
        gaussian_0065a8a7:
        //0065a8a7 8975c4
        mov dword ptr [ebp - 03ch], esi
        gaussian_0065a8aa:
        //0065a8aa c78564ffffff0e000000
        mov dword ptr [ebp - 09ch], 0eh
        gaussian_0065a8b4:
        //0065a8b4 8d5e01
        lea ebx, [esi + 1]
        gaussian_0065a8b7:
        //0065a8b7 3bd8
        cmp ebx, eax
        gaussian_0065a8b9:
        //0065a8b9 7f1b
        jg gaussian_0065a8d6
        gaussian_0065a8bb:
        //0065a8bb 03f6
        add esi, esi
        gaussian_0065a8bd:
        //0065a8bd 03f6
        add esi, esi
        gaussian_0065a8bf:
        //0065a8bf 0375c8
        add esi, dword ptr [ebp - 038h]
        gaussian_0065a8c2:
        //0065a8c2 8b8564ffffff
        mov eax, dword ptr [ebp - 09ch]
        gaussian_0065a8c8:
        //0065a8c8 8906
        mov dword ptr [esi], eax
        gaussian_0065a8ca:
        //0065a8ca 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065a8cd:
        //0065a8cd 43
        inc ebx
        gaussian_0065a8ce:
        //0065a8ce 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a8d1:
        //0065a8d1 895dc4
        mov dword ptr [ebp - 03ch], ebx
        gaussian_0065a8d4:
        //0065a8d4 eb65
        jmp gaussian_0065a93b
        gaussian_0065a8d6:
        //0065a8d6 7e1b
        jle gaussian_0065a8f3
        gaussian_0065a8d8:
        //0065a8d8 83c307
        add ebx, 7
        gaussian_0065a8db:
        //0065a8db b801000080
        mov eax, 080000001h
        gaussian_0065a8e0:
        //0065a8e0 f7eb
        imul ebx
        gaussian_0065a8e2:
        //0065a8e2 03d3
        add edx, ebx
        gaussian_0065a8e4:
        //0065a8e4 c1fa02
        sar edx, 2
        gaussian_0065a8e7:
        //0065a8e7 c1fb1f
        sar ebx, 01fh
        gaussian_0065a8ea:
        //0065a8ea 2bd3
        sub edx, ebx
        gaussian_0065a8ec:
        //0065a8ec 03d2
        add edx, edx
        gaussian_0065a8ee:
        //0065a8ee 03d2
        add edx, edx
        gaussian_0065a8f0:
        //0065a8f0 8d1c12
        lea ebx, [edx + edx]
        gaussian_0065a8f3:
        //0065a8f3 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        gaussian_0065a8f6:
        //0065a8f6 03db
        add ebx, ebx
        gaussian_0065a8f8:
        //0065a8f8 03db
        add ebx, ebx
        gaussian_0065a8fa:
        //0065a8fa 8b07
        mov eax, dword ptr [edi]
        gaussian_0065a8fc:
        //0065a8fc 8bcf
        mov ecx, edi
        gaussian_0065a8fe:
        //0065a8fe 53
        push ebx
        gaussian_0065a8ff:
        //0065a8ff ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065a902:
        //0065a902 ff5020
        call dword ptr [eax + 020h]
        gaussian_0065a905:
        //0065a905 8bf0
        mov esi, eax
        gaussian_0065a907:
        //0065a907 8b17
        mov edx, dword ptr [edi]
        gaussian_0065a909:
        //0065a909 8bcf
        mov ecx, edi
        gaussian_0065a90b:
        //0065a90b 56
        push esi
        gaussian_0065a90c:
        //0065a90c ff5208
        call dword ptr [edx + 8]
        gaussian_0065a90f:
        //0065a90f 85f6
        test esi, esi
        gaussian_0065a911:
        //0065a911 0f8475160000
        je gaussian_0065bf8c
        gaussian_0065a917:
        //0065a917 c1e802
        shr eax, 2
        gaussian_0065a91a:
        //0065a91a 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065a91d:
        //0065a91d 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065a920:
        //0065a920 8975c8
        mov dword ptr [ebp - 038h], esi
        gaussian_0065a923:
        //0065a923 03db
        add ebx, ebx
        gaussian_0065a925:
        //0065a925 03db
        add ebx, ebx
        gaussian_0065a927:
        //0065a927 03f3
        add esi, ebx
        gaussian_0065a929:
        //0065a929 8b9564ffffff
        mov edx, dword ptr [ebp - 09ch]
        gaussian_0065a92f:
        //0065a92f 8916
        mov dword ptr [esi], edx
        gaussian_0065a931:
        //0065a931 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065a934:
        //0065a934 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a937:
        //0065a937 43
        inc ebx
        gaussian_0065a938:
        //0065a938 895dc4
        mov dword ptr [ebp - 03ch], ebx
        gaussian_0065a93b:
        //0065a93b c78560ffffff00000000
        mov dword ptr [ebp - 0a0h], 0
        gaussian_0065a945:
        //0065a945 8d7301
        lea esi, [ebx + 1]
        gaussian_0065a948:
        //0065a948 3bf0
        cmp esi, eax
        gaussian_0065a94a:
        //0065a94a 7f1b
        jg gaussian_0065a967
        gaussian_0065a94c:
        //0065a94c 03db
        add ebx, ebx
        gaussian_0065a94e:
        //0065a94e 03db
        add ebx, ebx
        gaussian_0065a950:
        //0065a950 035dc8
        add ebx, dword ptr [ebp - 038h]
        gaussian_0065a953:
        //0065a953 8b8560ffffff
        mov eax, dword ptr [ebp - 0a0h]
        gaussian_0065a959:
        //0065a959 8903
        mov dword ptr [ebx], eax
        gaussian_0065a95b:
        //0065a95b 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065a95e:
        //0065a95e 46
        inc esi
        gaussian_0065a95f:
        //0065a95f 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a962:
        //0065a962 8975c4
        mov dword ptr [ebp - 03ch], esi
        gaussian_0065a965:
        //0065a965 eb65
        jmp gaussian_0065a9cc
        gaussian_0065a967:
        //0065a967 7e1b
        jle gaussian_0065a984
        gaussian_0065a969:
        //0065a969 83c607
        add esi, 7
        gaussian_0065a96c:
        //0065a96c b801000080
        mov eax, 080000001h
        gaussian_0065a971:
        //0065a971 f7ee
        imul esi
        gaussian_0065a973:
        //0065a973 03d6
        add edx, esi
        gaussian_0065a975:
        //0065a975 c1fa02
        sar edx, 2
        gaussian_0065a978:
        //0065a978 c1fe1f
        sar esi, 01fh
        gaussian_0065a97b:
        //0065a97b 2bd6
        sub edx, esi
        gaussian_0065a97d:
        //0065a97d 03d2
        add edx, edx
        gaussian_0065a97f:
        //0065a97f 03d2
        add edx, edx
        gaussian_0065a981:
        //0065a981 8d3412
        lea esi, [edx + edx]
        gaussian_0065a984:
        //0065a984 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        gaussian_0065a987:
        //0065a987 03f6
        add esi, esi
        gaussian_0065a989:
        //0065a989 03f6
        add esi, esi
        gaussian_0065a98b:
        //0065a98b 8b07
        mov eax, dword ptr [edi]
        gaussian_0065a98d:
        //0065a98d 8bcf
        mov ecx, edi
        gaussian_0065a98f:
        //0065a98f 56
        push esi
        gaussian_0065a990:
        //0065a990 ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065a993:
        //0065a993 ff5020
        call dword ptr [eax + 020h]
        gaussian_0065a996:
        //0065a996 8bd8
        mov ebx, eax
        gaussian_0065a998:
        //0065a998 8b17
        mov edx, dword ptr [edi]
        gaussian_0065a99a:
        //0065a99a 8bcf
        mov ecx, edi
        gaussian_0065a99c:
        //0065a99c 53
        push ebx
        gaussian_0065a99d:
        //0065a99d ff5208
        call dword ptr [edx + 8]
        gaussian_0065a9a0:
        //0065a9a0 85db
        test ebx, ebx
        gaussian_0065a9a2:
        //0065a9a2 0f84b7150000
        je gaussian_0065bf5f
        gaussian_0065a9a8:
        //0065a9a8 c1e802
        shr eax, 2
        gaussian_0065a9ab:
        //0065a9ab 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065a9ae:
        //0065a9ae 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065a9b1:
        //0065a9b1 895dc8
        mov dword ptr [ebp - 038h], ebx
        gaussian_0065a9b4:
        //0065a9b4 03f6
        add esi, esi
        gaussian_0065a9b6:
        //0065a9b6 03f6
        add esi, esi
        gaussian_0065a9b8:
        //0065a9b8 03de
        add ebx, esi
        gaussian_0065a9ba:
        //0065a9ba 8b9560ffffff
        mov edx, dword ptr [ebp - 0a0h]
        gaussian_0065a9c0:
        //0065a9c0 8913
        mov dword ptr [ebx], edx
        gaussian_0065a9c2:
        //0065a9c2 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065a9c5:
        //0065a9c5 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a9c8:
        //0065a9c8 46
        inc esi
        gaussian_0065a9c9:
        //0065a9c9 8975c4
        mov dword ptr [ebp - 03ch], esi
        gaussian_0065a9cc:
        //0065a9cc c7855cffffff25000000
        mov dword ptr [ebp - 0a4h], 025h
        gaussian_0065a9d6:
        //0065a9d6 8d5e01
        lea ebx, [esi + 1]
        gaussian_0065a9d9:
        //0065a9d9 3bd8
        cmp ebx, eax
        gaussian_0065a9db:
        //0065a9db 7f1b
        jg gaussian_0065a9f8
        gaussian_0065a9dd:
        //0065a9dd 03f6
        add esi, esi
        gaussian_0065a9df:
        //0065a9df 03f6
        add esi, esi
        gaussian_0065a9e1:
        //0065a9e1 0375c8
        add esi, dword ptr [ebp - 038h]
        gaussian_0065a9e4:
        //0065a9e4 8b855cffffff
        mov eax, dword ptr [ebp - 0a4h]
        gaussian_0065a9ea:
        //0065a9ea 8906
        mov dword ptr [esi], eax
        gaussian_0065a9ec:
        //0065a9ec 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065a9ef:
        //0065a9ef 43
        inc ebx
        gaussian_0065a9f0:
        //0065a9f0 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065a9f3:
        //0065a9f3 895dc4
        mov dword ptr [ebp - 03ch], ebx
        gaussian_0065a9f6:
        //0065a9f6 eb65
        jmp gaussian_0065aa5d
        gaussian_0065a9f8:
        //0065a9f8 7e1b
        jle gaussian_0065aa15
        gaussian_0065a9fa:
        //0065a9fa 83c307
        add ebx, 7
        gaussian_0065a9fd:
        //0065a9fd b801000080
        mov eax, 080000001h
        gaussian_0065aa02:
        //0065aa02 f7eb
        imul ebx
        gaussian_0065aa04:
        //0065aa04 03d3
        add edx, ebx
        gaussian_0065aa06:
        //0065aa06 c1fa02
        sar edx, 2
        gaussian_0065aa09:
        //0065aa09 c1fb1f
        sar ebx, 01fh
        gaussian_0065aa0c:
        //0065aa0c 2bd3
        sub edx, ebx
        gaussian_0065aa0e:
        //0065aa0e 03d2
        add edx, edx
        gaussian_0065aa10:
        //0065aa10 03d2
        add edx, edx
        gaussian_0065aa12:
        //0065aa12 8d1c12
        lea ebx, [edx + edx]
        gaussian_0065aa15:
        //0065aa15 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        gaussian_0065aa18:
        //0065aa18 03db
        add ebx, ebx
        gaussian_0065aa1a:
        //0065aa1a 03db
        add ebx, ebx
        gaussian_0065aa1c:
        //0065aa1c 8b07
        mov eax, dword ptr [edi]
        gaussian_0065aa1e:
        //0065aa1e 8bcf
        mov ecx, edi
        gaussian_0065aa20:
        //0065aa20 53
        push ebx
        gaussian_0065aa21:
        //0065aa21 ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065aa24:
        //0065aa24 ff5020
        call dword ptr [eax + 020h]
        gaussian_0065aa27:
        //0065aa27 8bf0
        mov esi, eax
        gaussian_0065aa29:
        //0065aa29 8b17
        mov edx, dword ptr [edi]
        gaussian_0065aa2b:
        //0065aa2b 8bcf
        mov ecx, edi
        gaussian_0065aa2d:
        //0065aa2d 56
        push esi
        gaussian_0065aa2e:
        //0065aa2e ff5208
        call dword ptr [edx + 8]
        gaussian_0065aa31:
        //0065aa31 85f6
        test esi, esi
        gaussian_0065aa33:
        //0065aa33 0f84f9140000
        je gaussian_0065bf32
        gaussian_0065aa39:
        //0065aa39 c1e802
        shr eax, 2
        gaussian_0065aa3c:
        //0065aa3c 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065aa3f:
        //0065aa3f 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065aa42:
        //0065aa42 8975c8
        mov dword ptr [ebp - 038h], esi
        gaussian_0065aa45:
        //0065aa45 03db
        add ebx, ebx
        gaussian_0065aa47:
        //0065aa47 03db
        add ebx, ebx
        gaussian_0065aa49:
        //0065aa49 03f3
        add esi, ebx
        gaussian_0065aa4b:
        //0065aa4b 8b955cffffff
        mov edx, dword ptr [ebp - 0a4h]
        gaussian_0065aa51:
        //0065aa51 8916
        mov dword ptr [esi], edx
        gaussian_0065aa53:
        //0065aa53 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065aa56:
        //0065aa56 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065aa59:
        //0065aa59 43
        inc ebx
        gaussian_0065aa5a:
        //0065aa5a 895dc4
        mov dword ptr [ebp - 03ch], ebx
        gaussian_0065aa5d:
        //0065aa5d c78558ffffff00000000
        mov dword ptr [ebp - 0a8h], 0
        gaussian_0065aa67:
        //0065aa67 8d4b01
        lea ecx, [ebx + 1]
        gaussian_0065aa6a:
        //0065aa6a 3bc8
        cmp ecx, eax
        gaussian_0065aa6c:
        //0065aa6c 7f1b
        jg gaussian_0065aa89
        gaussian_0065aa6e:
        //0065aa6e 03db
        add ebx, ebx
        gaussian_0065aa70:
        //0065aa70 03db
        add ebx, ebx
        gaussian_0065aa72:
        //0065aa72 035dc8
        add ebx, dword ptr [ebp - 038h]
        gaussian_0065aa75:
        //0065aa75 8b8558ffffff
        mov eax, dword ptr [ebp - 0a8h]
        gaussian_0065aa7b:
        //0065aa7b 8903
        mov dword ptr [ebx], eax
        gaussian_0065aa7d:
        //0065aa7d 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        gaussian_0065aa80:
        //0065aa80 41
        inc ecx
        gaussian_0065aa81:
        //0065aa81 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065aa84:
        //0065aa84 894dc4
        mov dword ptr [ebp - 03ch], ecx
        gaussian_0065aa87:
        //0065aa87 eb65
        jmp gaussian_0065aaee
        gaussian_0065aa89:
        //0065aa89 7e1b
        jle gaussian_0065aaa6
        gaussian_0065aa8b:
        //0065aa8b 83c107
        add ecx, 7
        gaussian_0065aa8e:
        //0065aa8e b801000080
        mov eax, 080000001h
        gaussian_0065aa93:
        //0065aa93 f7e9
        imul ecx
        gaussian_0065aa95:
        //0065aa95 03d1
        add edx, ecx
        gaussian_0065aa97:
        //0065aa97 c1fa02
        sar edx, 2
        gaussian_0065aa9a:
        //0065aa9a c1f91f
        sar ecx, 01fh
        gaussian_0065aa9d:
        //0065aa9d 2bd1
        sub edx, ecx
        gaussian_0065aa9f:
        //0065aa9f 03d2
        add edx, edx
        gaussian_0065aaa1:
        //0065aaa1 03d2
        add edx, edx
        gaussian_0065aaa3:
        //0065aaa3 8d0c12
        lea ecx, [edx + edx]
        gaussian_0065aaa6:
        //0065aaa6 8b75cc
        mov esi, dword ptr [ebp - 034h]
        gaussian_0065aaa9:
        //0065aaa9 03c9
        add ecx, ecx
        gaussian_0065aaab:
        //0065aaab 03c9
        add ecx, ecx
        gaussian_0065aaad:
        //0065aaad 8b06
        mov eax, dword ptr [esi]
        gaussian_0065aaaf:
        //0065aaaf 51
        push ecx
        gaussian_0065aab0:
        //0065aab0 ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065aab3:
        //0065aab3 8bce
        mov ecx, esi
        gaussian_0065aab5:
        //0065aab5 ff5020
        call dword ptr [eax + 020h]
        gaussian_0065aab8:
        //0065aab8 8bd8
        mov ebx, eax
        gaussian_0065aaba:
        //0065aaba 8b16
        mov edx, dword ptr [esi]
        gaussian_0065aabc:
        //0065aabc 8bce
        mov ecx, esi
        gaussian_0065aabe:
        //0065aabe 53
        push ebx
        gaussian_0065aabf:
        //0065aabf ff5208
        call dword ptr [edx + 8]
        gaussian_0065aac2:
        //0065aac2 85db
        test ebx, ebx
        gaussian_0065aac4:
        //0065aac4 0f843b140000
        je gaussian_0065bf05
        gaussian_0065aaca:
        //0065aaca c1e802
        shr eax, 2
        gaussian_0065aacd:
        //0065aacd 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        gaussian_0065aad0:
        //0065aad0 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065aad3:
        //0065aad3 895dc8
        mov dword ptr [ebp - 038h], ebx
        gaussian_0065aad6:
        //0065aad6 03c9
        add ecx, ecx
        gaussian_0065aad8:
        //0065aad8 03c9
        add ecx, ecx
        gaussian_0065aada:
        //0065aada 03d9
        add ebx, ecx
        gaussian_0065aadc:
        //0065aadc 8b9558ffffff
        mov edx, dword ptr [ebp - 0a8h]
        gaussian_0065aae2:
        //0065aae2 8913
        mov dword ptr [ebx], edx
        gaussian_0065aae4:
        //0065aae4 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        gaussian_0065aae7:
        //0065aae7 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065aaea:
        //0065aaea 41
        inc ecx
        gaussian_0065aaeb:
        //0065aaeb 894dc4
        mov dword ptr [ebp - 03ch], ecx
        gaussian_0065aaee:
        //0065aaee ba01000000
        mov edx, 1
        gaussian_0065aaf3:
        //0065aaf3 8b5dec
        mov ebx, dword ptr [ebp - 014h]
        gaussian_0065aaf6:
        //0065aaf6 83fb01
        cmp ebx, 1
        gaussian_0065aaf9:
        //0065aaf9 8955e0
        mov dword ptr [ebp - 020h], edx
        gaussian_0065aafc:
        //0065aafc 0f8ed8040000
        jle gaussian_0065afda
        gaussian_0065ab02:
        //0065ab02 c745bc07000000
        mov dword ptr [ebp - 044h], 7
        gaussian_0065ab09:
        //0065ab09 8d7101
        lea esi, [ecx + 1]
        gaussian_0065ab0c:
        //0065ab0c 3bf0
        cmp esi, eax
        gaussian_0065ab0e:
        //0065ab0e 7f18
        jg gaussian_0065ab28
        gaussian_0065ab10:
        //0065ab10 03c9
        add ecx, ecx
        gaussian_0065ab12:
        //0065ab12 03c9
        add ecx, ecx
        gaussian_0065ab14:
        //0065ab14 034dc8
        add ecx, dword ptr [ebp - 038h]
        gaussian_0065ab17:
        //0065ab17 8b45bc
        mov eax, dword ptr [ebp - 044h]
        gaussian_0065ab1a:
        //0065ab1a 8901
        mov dword ptr [ecx], eax
        gaussian_0065ab1c:
        //0065ab1c 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065ab1f:
        //0065ab1f 46
        inc esi
        gaussian_0065ab20:
        //0065ab20 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065ab23:
        //0065ab23 8975c4
        mov dword ptr [ebp - 03ch], esi
        gaussian_0065ab26:
        //0065ab26 eb62
        jmp gaussian_0065ab8a
        gaussian_0065ab28:
        //0065ab28 7e1b
        jle gaussian_0065ab45
        gaussian_0065ab2a:
        //0065ab2a 83c607
        add esi, 7
        gaussian_0065ab2d:
        //0065ab2d b801000080
        mov eax, 080000001h
        gaussian_0065ab32:
        //0065ab32 f7ee
        imul esi
        gaussian_0065ab34:
        //0065ab34 03d6
        add edx, esi
        gaussian_0065ab36:
        //0065ab36 c1fa02
        sar edx, 2
        gaussian_0065ab39:
        //0065ab39 c1fe1f
        sar esi, 01fh
        gaussian_0065ab3c:
        //0065ab3c 2bd6
        sub edx, esi
        gaussian_0065ab3e:
        //0065ab3e 03d2
        add edx, edx
        gaussian_0065ab40:
        //0065ab40 03d2
        add edx, edx
        gaussian_0065ab42:
        //0065ab42 8d3412
        lea esi, [edx + edx]
        gaussian_0065ab45:
        //0065ab45 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        gaussian_0065ab48:
        //0065ab48 03f6
        add esi, esi
        gaussian_0065ab4a:
        //0065ab4a 03f6
        add esi, esi
        gaussian_0065ab4c:
        //0065ab4c 8b07
        mov eax, dword ptr [edi]
        gaussian_0065ab4e:
        //0065ab4e 8bcf
        mov ecx, edi
        gaussian_0065ab50:
        //0065ab50 56
        push esi
        gaussian_0065ab51:
        //0065ab51 ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065ab54:
        //0065ab54 ff5020
        call dword ptr [eax + 020h]
        gaussian_0065ab57:
        //0065ab57 8bd8
        mov ebx, eax
        gaussian_0065ab59:
        //0065ab59 8b17
        mov edx, dword ptr [edi]
        gaussian_0065ab5b:
        //0065ab5b 8bcf
        mov ecx, edi
        gaussian_0065ab5d:
        //0065ab5d 53
        push ebx
        gaussian_0065ab5e:
        //0065ab5e ff5208
        call dword ptr [edx + 8]
        gaussian_0065ab61:
        //0065ab61 85db
        test ebx, ebx
        gaussian_0065ab63:
        //0065ab63 0f8472130000
        je gaussian_0065bedb
        gaussian_0065ab69:
        //0065ab69 c1e802
        shr eax, 2
        gaussian_0065ab6c:
        //0065ab6c 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065ab6f:
        //0065ab6f 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065ab72:
        //0065ab72 895dc8
        mov dword ptr [ebp - 038h], ebx
        gaussian_0065ab75:
        //0065ab75 03f6
        add esi, esi
        gaussian_0065ab77:
        //0065ab77 03f6
        add esi, esi
        gaussian_0065ab79:
        //0065ab79 03de
        add ebx, esi
        gaussian_0065ab7b:
        //0065ab7b 8b55bc
        mov edx, dword ptr [ebp - 044h]
        gaussian_0065ab7e:
        //0065ab7e 8913
        mov dword ptr [ebx], edx
        gaussian_0065ab80:
        //0065ab80 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065ab83:
        //0065ab83 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065ab86:
        //0065ab86 46
        inc esi
        gaussian_0065ab87:
        //0065ab87 8975c4
        mov dword ptr [ebp - 03ch], esi
        gaussian_0065ab8a:
        //0065ab8a c745b824000000
        mov dword ptr [ebp - 048h], 024h
        gaussian_0065ab91:
        //0065ab91 8d5e01
        lea ebx, [esi + 1]
        gaussian_0065ab94:
        //0065ab94 3bd8
        cmp ebx, eax
        gaussian_0065ab96:
        //0065ab96 7f18
        jg gaussian_0065abb0
        gaussian_0065ab98:
        //0065ab98 03f6
        add esi, esi
        gaussian_0065ab9a:
        //0065ab9a 03f6
        add esi, esi
        gaussian_0065ab9c:
        //0065ab9c 0375c8
        add esi, dword ptr [ebp - 038h]
        gaussian_0065ab9f:
        //0065ab9f 8b45b8
        mov eax, dword ptr [ebp - 048h]
        gaussian_0065aba2:
        //0065aba2 8906
        mov dword ptr [esi], eax
        gaussian_0065aba4:
        //0065aba4 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065aba7:
        //0065aba7 43
        inc ebx
        gaussian_0065aba8:
        //0065aba8 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065abab:
        //0065abab 895dc4
        mov dword ptr [ebp - 03ch], ebx
        gaussian_0065abae:
        //0065abae eb62
        jmp gaussian_0065ac12
        gaussian_0065abb0:
        //0065abb0 7e1b
        jle gaussian_0065abcd
        gaussian_0065abb2:
        //0065abb2 83c307
        add ebx, 7
        gaussian_0065abb5:
        //0065abb5 b801000080
        mov eax, 080000001h
        gaussian_0065abba:
        //0065abba f7eb
        imul ebx
        gaussian_0065abbc:
        //0065abbc 03d3
        add edx, ebx
        gaussian_0065abbe:
        //0065abbe c1fa02
        sar edx, 2
        gaussian_0065abc1:
        //0065abc1 c1fb1f
        sar ebx, 01fh
        gaussian_0065abc4:
        //0065abc4 2bd3
        sub edx, ebx
        gaussian_0065abc6:
        //0065abc6 03d2
        add edx, edx
        gaussian_0065abc8:
        //0065abc8 03d2
        add edx, edx
        gaussian_0065abca:
        //0065abca 8d1c12
        lea ebx, [edx + edx]
        gaussian_0065abcd:
        //0065abcd 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        gaussian_0065abd0:
        //0065abd0 03db
        add ebx, ebx
        gaussian_0065abd2:
        //0065abd2 03db
        add ebx, ebx
        gaussian_0065abd4:
        //0065abd4 8b07
        mov eax, dword ptr [edi]
        gaussian_0065abd6:
        //0065abd6 8bcf
        mov ecx, edi
        gaussian_0065abd8:
        //0065abd8 53
        push ebx
        gaussian_0065abd9:
        //0065abd9 ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065abdc:
        //0065abdc ff5020
        call dword ptr [eax + 020h]
        gaussian_0065abdf:
        //0065abdf 8bf0
        mov esi, eax
        gaussian_0065abe1:
        //0065abe1 8b17
        mov edx, dword ptr [edi]
        gaussian_0065abe3:
        //0065abe3 8bcf
        mov ecx, edi
        gaussian_0065abe5:
        //0065abe5 56
        push esi
        gaussian_0065abe6:
        //0065abe6 ff5208
        call dword ptr [edx + 8]
        gaussian_0065abe9:
        //0065abe9 85f6
        test esi, esi
        gaussian_0065abeb:
        //0065abeb 0f84c0120000
        je gaussian_0065beb1
        gaussian_0065abf1:
        //0065abf1 c1e802
        shr eax, 2
        gaussian_0065abf4:
        //0065abf4 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065abf7:
        //0065abf7 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065abfa:
        //0065abfa 8975c8
        mov dword ptr [ebp - 038h], esi
        gaussian_0065abfd:
        //0065abfd 03db
        add ebx, ebx
        gaussian_0065abff:
        //0065abff 03db
        add ebx, ebx
        gaussian_0065ac01:
        //0065ac01 03f3
        add esi, ebx
        gaussian_0065ac03:
        //0065ac03 8b55b8
        mov edx, dword ptr [ebp - 048h]
        gaussian_0065ac06:
        //0065ac06 8916
        mov dword ptr [esi], edx
        gaussian_0065ac08:
        //0065ac08 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065ac0b:
        //0065ac0b 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065ac0e:
        //0065ac0e 43
        inc ebx
        gaussian_0065ac0f:
        //0065ac0f 895dc4
        mov dword ptr [ebp - 03ch], ebx
        gaussian_0065ac12:
        //0065ac12 c745b400000000
        mov dword ptr [ebp - 04ch], 0
        gaussian_0065ac19:
        //0065ac19 8d7301
        lea esi, [ebx + 1]
        gaussian_0065ac1c:
        //0065ac1c 3bf0
        cmp esi, eax
        gaussian_0065ac1e:
        //0065ac1e 7f18
        jg gaussian_0065ac38
        gaussian_0065ac20:
        //0065ac20 03db
        add ebx, ebx
        gaussian_0065ac22:
        //0065ac22 03db
        add ebx, ebx
        gaussian_0065ac24:
        //0065ac24 035dc8
        add ebx, dword ptr [ebp - 038h]
        gaussian_0065ac27:
        //0065ac27 8b45b4
        mov eax, dword ptr [ebp - 04ch]
        gaussian_0065ac2a:
        //0065ac2a 8903
        mov dword ptr [ebx], eax
        gaussian_0065ac2c:
        //0065ac2c 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065ac2f:
        //0065ac2f 46
        inc esi
        gaussian_0065ac30:
        //0065ac30 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065ac33:
        //0065ac33 8975c4
        mov dword ptr [ebp - 03ch], esi
        gaussian_0065ac36:
        //0065ac36 eb62
        jmp gaussian_0065ac9a
        gaussian_0065ac38:
        //0065ac38 7e1b
        jle gaussian_0065ac55
        gaussian_0065ac3a:
        //0065ac3a 83c607
        add esi, 7
        gaussian_0065ac3d:
        //0065ac3d b801000080
        mov eax, 080000001h
        gaussian_0065ac42:
        //0065ac42 f7ee
        imul esi
        gaussian_0065ac44:
        //0065ac44 03d6
        add edx, esi
        gaussian_0065ac46:
        //0065ac46 c1fa02
        sar edx, 2
        gaussian_0065ac49:
        //0065ac49 c1fe1f
        sar esi, 01fh
        gaussian_0065ac4c:
        //0065ac4c 2bd6
        sub edx, esi
        gaussian_0065ac4e:
        //0065ac4e 03d2
        add edx, edx
        gaussian_0065ac50:
        //0065ac50 03d2
        add edx, edx
        gaussian_0065ac52:
        //0065ac52 8d3412
        lea esi, [edx + edx]
        gaussian_0065ac55:
        //0065ac55 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        gaussian_0065ac58:
        //0065ac58 03f6
        add esi, esi
        gaussian_0065ac5a:
        //0065ac5a 03f6
        add esi, esi
        gaussian_0065ac5c:
        //0065ac5c 8b07
        mov eax, dword ptr [edi]
        gaussian_0065ac5e:
        //0065ac5e 8bcf
        mov ecx, edi
        gaussian_0065ac60:
        //0065ac60 56
        push esi
        gaussian_0065ac61:
        //0065ac61 ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065ac64:
        //0065ac64 ff5020
        call dword ptr [eax + 020h]
        gaussian_0065ac67:
        //0065ac67 8bd8
        mov ebx, eax
        gaussian_0065ac69:
        //0065ac69 8b17
        mov edx, dword ptr [edi]
        gaussian_0065ac6b:
        //0065ac6b 8bcf
        mov ecx, edi
        gaussian_0065ac6d:
        //0065ac6d 53
        push ebx
        gaussian_0065ac6e:
        //0065ac6e ff5208
        call dword ptr [edx + 8]
        gaussian_0065ac71:
        //0065ac71 85db
        test ebx, ebx
        gaussian_0065ac73:
        //0065ac73 0f840e120000
        je gaussian_0065be87
        gaussian_0065ac79:
        //0065ac79 c1e802
        shr eax, 2
        gaussian_0065ac7c:
        //0065ac7c 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065ac7f:
        //0065ac7f 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065ac82:
        //0065ac82 895dc8
        mov dword ptr [ebp - 038h], ebx
        gaussian_0065ac85:
        //0065ac85 03f6
        add esi, esi
        gaussian_0065ac87:
        //0065ac87 03f6
        add esi, esi
        gaussian_0065ac89:
        //0065ac89 03de
        add ebx, esi
        gaussian_0065ac8b:
        //0065ac8b 8b55b4
        mov edx, dword ptr [ebp - 04ch]
        gaussian_0065ac8e:
        //0065ac8e 8913
        mov dword ptr [ebx], edx
        gaussian_0065ac90:
        //0065ac90 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065ac93:
        //0065ac93 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065ac96:
        //0065ac96 46
        inc esi
        gaussian_0065ac97:
        //0065ac97 8975c4
        mov dword ptr [ebp - 03ch], esi
        gaussian_0065ac9a:
        //0065ac9a c745b00e000000
        mov dword ptr [ebp - 050h], 0eh
        gaussian_0065aca1:
        //0065aca1 8d5e01
        lea ebx, [esi + 1]
        gaussian_0065aca4:
        //0065aca4 3bd8
        cmp ebx, eax
        gaussian_0065aca6:
        //0065aca6 7f18
        jg gaussian_0065acc0
        gaussian_0065aca8:
        //0065aca8 03f6
        add esi, esi
        gaussian_0065acaa:
        //0065acaa 03f6
        add esi, esi
        gaussian_0065acac:
        //0065acac 0375c8
        add esi, dword ptr [ebp - 038h]
        gaussian_0065acaf:
        //0065acaf 8b45b0
        mov eax, dword ptr [ebp - 050h]
        gaussian_0065acb2:
        //0065acb2 8906
        mov dword ptr [esi], eax
        gaussian_0065acb4:
        //0065acb4 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065acb7:
        //0065acb7 43
        inc ebx
        gaussian_0065acb8:
        //0065acb8 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065acbb:
        //0065acbb 895dc4
        mov dword ptr [ebp - 03ch], ebx
        gaussian_0065acbe:
        //0065acbe eb62
        jmp gaussian_0065ad22
        gaussian_0065acc0:
        //0065acc0 7e1b
        jle gaussian_0065acdd
        gaussian_0065acc2:
        //0065acc2 83c307
        add ebx, 7
        gaussian_0065acc5:
        //0065acc5 b801000080
        mov eax, 080000001h
        gaussian_0065acca:
        //0065acca f7eb
        imul ebx
        gaussian_0065accc:
        //0065accc 03d3
        add edx, ebx
        gaussian_0065acce:
        //0065acce c1fa02
        sar edx, 2
        gaussian_0065acd1:
        //0065acd1 c1fb1f
        sar ebx, 01fh
        gaussian_0065acd4:
        //0065acd4 2bd3
        sub edx, ebx
        gaussian_0065acd6:
        //0065acd6 03d2
        add edx, edx
        gaussian_0065acd8:
        //0065acd8 03d2
        add edx, edx
        gaussian_0065acda:
        //0065acda 8d1c12
        lea ebx, [edx + edx]
        gaussian_0065acdd:
        //0065acdd 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        gaussian_0065ace0:
        //0065ace0 03db
        add ebx, ebx
        gaussian_0065ace2:
        //0065ace2 03db
        add ebx, ebx
        gaussian_0065ace4:
        //0065ace4 8b07
        mov eax, dword ptr [edi]
        gaussian_0065ace6:
        //0065ace6 8bcf
        mov ecx, edi
        gaussian_0065ace8:
        //0065ace8 53
        push ebx
        gaussian_0065ace9:
        //0065ace9 ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065acec:
        //0065acec ff5020
        call dword ptr [eax + 020h]
        gaussian_0065acef:
        //0065acef 8bf0
        mov esi, eax
        gaussian_0065acf1:
        //0065acf1 8b17
        mov edx, dword ptr [edi]
        gaussian_0065acf3:
        //0065acf3 8bcf
        mov ecx, edi
        gaussian_0065acf5:
        //0065acf5 56
        push esi
        gaussian_0065acf6:
        //0065acf6 ff5208
        call dword ptr [edx + 8]
        gaussian_0065acf9:
        //0065acf9 85f6
        test esi, esi
        gaussian_0065acfb:
        //0065acfb 0f845c110000
        je gaussian_0065be5d
        gaussian_0065ad01:
        //0065ad01 c1e802
        shr eax, 2
        gaussian_0065ad04:
        //0065ad04 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065ad07:
        //0065ad07 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065ad0a:
        //0065ad0a 8975c8
        mov dword ptr [ebp - 038h], esi
        gaussian_0065ad0d:
        //0065ad0d 03db
        add ebx, ebx
        gaussian_0065ad0f:
        //0065ad0f 03db
        add ebx, ebx
        gaussian_0065ad11:
        //0065ad11 03f3
        add esi, ebx
        gaussian_0065ad13:
        //0065ad13 8b55b0
        mov edx, dword ptr [ebp - 050h]
        gaussian_0065ad16:
        //0065ad16 8916
        mov dword ptr [esi], edx
        gaussian_0065ad18:
        //0065ad18 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065ad1b:
        //0065ad1b 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065ad1e:
        //0065ad1e 43
        inc ebx
        gaussian_0065ad1f:
        //0065ad1f 895dc4
        mov dword ptr [ebp - 03ch], ebx
        gaussian_0065ad22:
        //0065ad22 8b55e0
        mov edx, dword ptr [ebp - 020h]
        gaussian_0065ad25:
        //0065ad25 8d7301
        lea esi, [ebx + 1]
        gaussian_0065ad28:
        //0065ad28 3bf0
        cmp esi, eax
        gaussian_0065ad2a:
        //0065ad2a 8955ac
        mov dword ptr [ebp - 054h], edx
        gaussian_0065ad2d:
        //0065ad2d 7f18
        jg gaussian_0065ad47
        gaussian_0065ad2f:
        //0065ad2f 03db
        add ebx, ebx
        gaussian_0065ad31:
        //0065ad31 03db
        add ebx, ebx
        gaussian_0065ad33:
        //0065ad33 035dc8
        add ebx, dword ptr [ebp - 038h]
        gaussian_0065ad36:
        //0065ad36 8b45ac
        mov eax, dword ptr [ebp - 054h]
        gaussian_0065ad39:
        //0065ad39 8903
        mov dword ptr [ebx], eax
        gaussian_0065ad3b:
        //0065ad3b 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065ad3e:
        //0065ad3e 46
        inc esi
        gaussian_0065ad3f:
        //0065ad3f 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065ad42:
        //0065ad42 8975c4
        mov dword ptr [ebp - 03ch], esi
        gaussian_0065ad45:
        //0065ad45 eb62
        jmp gaussian_0065ada9
        gaussian_0065ad47:
        //0065ad47 7e1b
        jle gaussian_0065ad64
        gaussian_0065ad49:
        //0065ad49 83c607
        add esi, 7
        gaussian_0065ad4c:
        //0065ad4c b801000080
        mov eax, 080000001h
        gaussian_0065ad51:
        //0065ad51 f7ee
        imul esi
        gaussian_0065ad53:
        //0065ad53 03d6
        add edx, esi
        gaussian_0065ad55:
        //0065ad55 c1fa02
        sar edx, 2
        gaussian_0065ad58:
        //0065ad58 c1fe1f
        sar esi, 01fh
        gaussian_0065ad5b:
        //0065ad5b 2bd6
        sub edx, esi
        gaussian_0065ad5d:
        //0065ad5d 03d2
        add edx, edx
        gaussian_0065ad5f:
        //0065ad5f 03d2
        add edx, edx
        gaussian_0065ad61:
        //0065ad61 8d3412
        lea esi, [edx + edx]
        gaussian_0065ad64:
        //0065ad64 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        gaussian_0065ad67:
        //0065ad67 03f6
        add esi, esi
        gaussian_0065ad69:
        //0065ad69 03f6
        add esi, esi
        gaussian_0065ad6b:
        //0065ad6b 8b07
        mov eax, dword ptr [edi]
        gaussian_0065ad6d:
        //0065ad6d 8bcf
        mov ecx, edi
        gaussian_0065ad6f:
        //0065ad6f 56
        push esi
        gaussian_0065ad70:
        //0065ad70 ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065ad73:
        //0065ad73 ff5020
        call dword ptr [eax + 020h]
        gaussian_0065ad76:
        //0065ad76 8bd8
        mov ebx, eax
        gaussian_0065ad78:
        //0065ad78 8b17
        mov edx, dword ptr [edi]
        gaussian_0065ad7a:
        //0065ad7a 8bcf
        mov ecx, edi
        gaussian_0065ad7c:
        //0065ad7c 53
        push ebx
        gaussian_0065ad7d:
        //0065ad7d ff5208
        call dword ptr [edx + 8]
        gaussian_0065ad80:
        //0065ad80 85db
        test ebx, ebx
        gaussian_0065ad82:
        //0065ad82 0f84ab100000
        je gaussian_0065be33
        gaussian_0065ad88:
        //0065ad88 c1e802
        shr eax, 2
        gaussian_0065ad8b:
        //0065ad8b 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065ad8e:
        //0065ad8e 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065ad91:
        //0065ad91 895dc8
        mov dword ptr [ebp - 038h], ebx
        gaussian_0065ad94:
        //0065ad94 03f6
        add esi, esi
        gaussian_0065ad96:
        //0065ad96 03f6
        add esi, esi
        gaussian_0065ad98:
        //0065ad98 03de
        add ebx, esi
        gaussian_0065ad9a:
        //0065ad9a 8b55ac
        mov edx, dword ptr [ebp - 054h]
        gaussian_0065ad9d:
        //0065ad9d 8913
        mov dword ptr [ebx], edx
        gaussian_0065ad9f:
        //0065ad9f 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065ada2:
        //0065ada2 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065ada5:
        //0065ada5 46
        inc esi
        gaussian_0065ada6:
        //0065ada6 8975c4
        mov dword ptr [ebp - 03ch], esi
        gaussian_0065ada9:
        //0065ada9 c745a825000000
        mov dword ptr [ebp - 058h], 025h
        gaussian_0065adb0:
        //0065adb0 8d5e01
        lea ebx, [esi + 1]
        gaussian_0065adb3:
        //0065adb3 3bd8
        cmp ebx, eax
        gaussian_0065adb5:
        //0065adb5 7f18
        jg gaussian_0065adcf
        gaussian_0065adb7:
        //0065adb7 03f6
        add esi, esi
        gaussian_0065adb9:
        //0065adb9 03f6
        add esi, esi
        gaussian_0065adbb:
        //0065adbb 0375c8
        add esi, dword ptr [ebp - 038h]
        gaussian_0065adbe:
        //0065adbe 8b45a8
        mov eax, dword ptr [ebp - 058h]
        gaussian_0065adc1:
        //0065adc1 8906
        mov dword ptr [esi], eax
        gaussian_0065adc3:
        //0065adc3 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065adc6:
        //0065adc6 43
        inc ebx
        gaussian_0065adc7:
        //0065adc7 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065adca:
        //0065adca 895dc4
        mov dword ptr [ebp - 03ch], ebx
        gaussian_0065adcd:
        //0065adcd eb62
        jmp gaussian_0065ae31
        gaussian_0065adcf:
        //0065adcf 7e1b
        jle gaussian_0065adec
        gaussian_0065add1:
        //0065add1 83c307
        add ebx, 7
        gaussian_0065add4:
        //0065add4 b801000080
        mov eax, 080000001h
        gaussian_0065add9:
        //0065add9 f7eb
        imul ebx
        gaussian_0065addb:
        //0065addb 03d3
        add edx, ebx
        gaussian_0065addd:
        //0065addd c1fa02
        sar edx, 2
        gaussian_0065ade0:
        //0065ade0 c1fb1f
        sar ebx, 01fh
        gaussian_0065ade3:
        //0065ade3 2bd3
        sub edx, ebx
        gaussian_0065ade5:
        //0065ade5 03d2
        add edx, edx
        gaussian_0065ade7:
        //0065ade7 03d2
        add edx, edx
        gaussian_0065ade9:
        //0065ade9 8d1c12
        lea ebx, [edx + edx]
        gaussian_0065adec:
        //0065adec 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        gaussian_0065adef:
        //0065adef 03db
        add ebx, ebx
        gaussian_0065adf1:
        //0065adf1 03db
        add ebx, ebx
        gaussian_0065adf3:
        //0065adf3 8b07
        mov eax, dword ptr [edi]
        gaussian_0065adf5:
        //0065adf5 8bcf
        mov ecx, edi
        gaussian_0065adf7:
        //0065adf7 53
        push ebx
        gaussian_0065adf8:
        //0065adf8 ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065adfb:
        //0065adfb ff5020
        call dword ptr [eax + 020h]
        gaussian_0065adfe:
        //0065adfe 8bf0
        mov esi, eax
        gaussian_0065ae00:
        //0065ae00 8b17
        mov edx, dword ptr [edi]
        gaussian_0065ae02:
        //0065ae02 8bcf
        mov ecx, edi
        gaussian_0065ae04:
        //0065ae04 56
        push esi
        gaussian_0065ae05:
        //0065ae05 ff5208
        call dword ptr [edx + 8]
        gaussian_0065ae08:
        //0065ae08 85f6
        test esi, esi
        gaussian_0065ae0a:
        //0065ae0a 0f84f90f0000
        je gaussian_0065be09
        gaussian_0065ae10:
        //0065ae10 c1e802
        shr eax, 2
        gaussian_0065ae13:
        //0065ae13 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065ae16:
        //0065ae16 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065ae19:
        //0065ae19 8975c8
        mov dword ptr [ebp - 038h], esi
        gaussian_0065ae1c:
        //0065ae1c 03db
        add ebx, ebx
        gaussian_0065ae1e:
        //0065ae1e 03db
        add ebx, ebx
        gaussian_0065ae20:
        //0065ae20 03f3
        add esi, ebx
        gaussian_0065ae22:
        //0065ae22 8b55a8
        mov edx, dword ptr [ebp - 058h]
        gaussian_0065ae25:
        //0065ae25 8916
        mov dword ptr [esi], edx
        gaussian_0065ae27:
        //0065ae27 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065ae2a:
        //0065ae2a 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065ae2d:
        //0065ae2d 43
        inc ebx
        gaussian_0065ae2e:
        //0065ae2e 895dc4
        mov dword ptr [ebp - 03ch], ebx
        gaussian_0065ae31:
        //0065ae31 8b55e0
        mov edx, dword ptr [ebp - 020h]
        gaussian_0065ae34:
        //0065ae34 8d7301
        lea esi, [ebx + 1]
        gaussian_0065ae37:
        //0065ae37 3bf0
        cmp esi, eax
        gaussian_0065ae39:
        //0065ae39 8955a4
        mov dword ptr [ebp - 05ch], edx
        gaussian_0065ae3c:
        //0065ae3c 7f18
        jg gaussian_0065ae56
        gaussian_0065ae3e:
        //0065ae3e 03db
        add ebx, ebx
        gaussian_0065ae40:
        //0065ae40 03db
        add ebx, ebx
        gaussian_0065ae42:
        //0065ae42 035dc8
        add ebx, dword ptr [ebp - 038h]
        gaussian_0065ae45:
        //0065ae45 8b45a4
        mov eax, dword ptr [ebp - 05ch]
        gaussian_0065ae48:
        //0065ae48 8903
        mov dword ptr [ebx], eax
        gaussian_0065ae4a:
        //0065ae4a 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065ae4d:
        //0065ae4d 46
        inc esi
        gaussian_0065ae4e:
        //0065ae4e 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065ae51:
        //0065ae51 8975c4
        mov dword ptr [ebp - 03ch], esi
        gaussian_0065ae54:
        //0065ae54 eb62
        jmp gaussian_0065aeb8
        gaussian_0065ae56:
        //0065ae56 7e1b
        jle gaussian_0065ae73
        gaussian_0065ae58:
        //0065ae58 83c607
        add esi, 7
        gaussian_0065ae5b:
        //0065ae5b b801000080
        mov eax, 080000001h
        gaussian_0065ae60:
        //0065ae60 f7ee
        imul esi
        gaussian_0065ae62:
        //0065ae62 03d6
        add edx, esi
        gaussian_0065ae64:
        //0065ae64 c1fa02
        sar edx, 2
        gaussian_0065ae67:
        //0065ae67 c1fe1f
        sar esi, 01fh
        gaussian_0065ae6a:
        //0065ae6a 2bd6
        sub edx, esi
        gaussian_0065ae6c:
        //0065ae6c 03d2
        add edx, edx
        gaussian_0065ae6e:
        //0065ae6e 03d2
        add edx, edx
        gaussian_0065ae70:
        //0065ae70 8d3412
        lea esi, [edx + edx]
        gaussian_0065ae73:
        //0065ae73 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        gaussian_0065ae76:
        //0065ae76 03f6
        add esi, esi
        gaussian_0065ae78:
        //0065ae78 03f6
        add esi, esi
        gaussian_0065ae7a:
        //0065ae7a 8b07
        mov eax, dword ptr [edi]
        gaussian_0065ae7c:
        //0065ae7c 8bcf
        mov ecx, edi
        gaussian_0065ae7e:
        //0065ae7e 56
        push esi
        gaussian_0065ae7f:
        //0065ae7f ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065ae82:
        //0065ae82 ff5020
        call dword ptr [eax + 020h]
        gaussian_0065ae85:
        //0065ae85 8bd8
        mov ebx, eax
        gaussian_0065ae87:
        //0065ae87 8b17
        mov edx, dword ptr [edi]
        gaussian_0065ae89:
        //0065ae89 8bcf
        mov ecx, edi
        gaussian_0065ae8b:
        //0065ae8b 53
        push ebx
        gaussian_0065ae8c:
        //0065ae8c ff5208
        call dword ptr [edx + 8]
        gaussian_0065ae8f:
        //0065ae8f 85db
        test ebx, ebx
        gaussian_0065ae91:
        //0065ae91 0f84480f0000
        je gaussian_0065bddf
        gaussian_0065ae97:
        //0065ae97 c1e802
        shr eax, 2
        gaussian_0065ae9a:
        //0065ae9a 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065ae9d:
        //0065ae9d 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065aea0:
        //0065aea0 895dc8
        mov dword ptr [ebp - 038h], ebx
        gaussian_0065aea3:
        //0065aea3 03f6
        add esi, esi
        gaussian_0065aea5:
        //0065aea5 03f6
        add esi, esi
        gaussian_0065aea7:
        //0065aea7 03de
        add ebx, esi
        gaussian_0065aea9:
        //0065aea9 8b55a4
        mov edx, dword ptr [ebp - 05ch]
        gaussian_0065aeac:
        //0065aeac 8913
        mov dword ptr [ebx], edx
        gaussian_0065aeae:
        //0065aeae 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065aeb1:
        //0065aeb1 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065aeb4:
        //0065aeb4 46
        inc esi
        gaussian_0065aeb5:
        //0065aeb5 8975c4
        mov dword ptr [ebp - 03ch], esi
        gaussian_0065aeb8:
        //0065aeb8 c745a024000000
        mov dword ptr [ebp - 060h], 024h
        gaussian_0065aebf:
        //0065aebf 8d5e01
        lea ebx, [esi + 1]
        gaussian_0065aec2:
        //0065aec2 3bd8
        cmp ebx, eax
        gaussian_0065aec4:
        //0065aec4 7f18
        jg gaussian_0065aede
        gaussian_0065aec6:
        //0065aec6 03f6
        add esi, esi
        gaussian_0065aec8:
        //0065aec8 03f6
        add esi, esi
        gaussian_0065aeca:
        //0065aeca 0375c8
        add esi, dword ptr [ebp - 038h]
        gaussian_0065aecd:
        //0065aecd 8b45a0
        mov eax, dword ptr [ebp - 060h]
        gaussian_0065aed0:
        //0065aed0 8906
        mov dword ptr [esi], eax
        gaussian_0065aed2:
        //0065aed2 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065aed5:
        //0065aed5 43
        inc ebx
        gaussian_0065aed6:
        //0065aed6 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065aed9:
        //0065aed9 895dc4
        mov dword ptr [ebp - 03ch], ebx
        gaussian_0065aedc:
        //0065aedc eb62
        jmp gaussian_0065af40
        gaussian_0065aede:
        //0065aede 7e1b
        jle gaussian_0065aefb
        gaussian_0065aee0:
        //0065aee0 83c307
        add ebx, 7
        gaussian_0065aee3:
        //0065aee3 b801000080
        mov eax, 080000001h
        gaussian_0065aee8:
        //0065aee8 f7eb
        imul ebx
        gaussian_0065aeea:
        //0065aeea 03d3
        add edx, ebx
        gaussian_0065aeec:
        //0065aeec c1fa02
        sar edx, 2
        gaussian_0065aeef:
        //0065aeef c1fb1f
        sar ebx, 01fh
        gaussian_0065aef2:
        //0065aef2 2bd3
        sub edx, ebx
        gaussian_0065aef4:
        //0065aef4 03d2
        add edx, edx
        gaussian_0065aef6:
        //0065aef6 03d2
        add edx, edx
        gaussian_0065aef8:
        //0065aef8 8d1c12
        lea ebx, [edx + edx]
        gaussian_0065aefb:
        //0065aefb 8b7dcc
        mov edi, dword ptr [ebp - 034h]
        gaussian_0065aefe:
        //0065aefe 03db
        add ebx, ebx
        gaussian_0065af00:
        //0065af00 03db
        add ebx, ebx
        gaussian_0065af02:
        //0065af02 8b07
        mov eax, dword ptr [edi]
        gaussian_0065af04:
        //0065af04 8bcf
        mov ecx, edi
        gaussian_0065af06:
        //0065af06 53
        push ebx
        gaussian_0065af07:
        //0065af07 ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065af0a:
        //0065af0a ff5020
        call dword ptr [eax + 020h]
        gaussian_0065af0d:
        //0065af0d 8bf0
        mov esi, eax
        gaussian_0065af0f:
        //0065af0f 8b17
        mov edx, dword ptr [edi]
        gaussian_0065af11:
        //0065af11 8bcf
        mov ecx, edi
        gaussian_0065af13:
        //0065af13 56
        push esi
        gaussian_0065af14:
        //0065af14 ff5208
        call dword ptr [edx + 8]
        gaussian_0065af17:
        //0065af17 85f6
        test esi, esi
        gaussian_0065af19:
        //0065af19 0f84960e0000
        je gaussian_0065bdb5
        gaussian_0065af1f:
        //0065af1f c1e802
        shr eax, 2
        gaussian_0065af22:
        //0065af22 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065af25:
        //0065af25 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065af28:
        //0065af28 8975c8
        mov dword ptr [ebp - 038h], esi
        gaussian_0065af2b:
        //0065af2b 03db
        add ebx, ebx
        gaussian_0065af2d:
        //0065af2d 03db
        add ebx, ebx
        gaussian_0065af2f:
        //0065af2f 03f3
        add esi, ebx
        gaussian_0065af31:
        //0065af31 8b55a0
        mov edx, dword ptr [ebp - 060h]
        gaussian_0065af34:
        //0065af34 8916
        mov dword ptr [esi], edx
        gaussian_0065af36:
        //0065af36 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065af39:
        //0065af39 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065af3c:
        //0065af3c 43
        inc ebx
        gaussian_0065af3d:
        //0065af3d 895dc4
        mov dword ptr [ebp - 03ch], ebx
        gaussian_0065af40:
        //0065af40 c7459c00000000
        mov dword ptr [ebp - 064h], 0
        gaussian_0065af47:
        //0065af47 8d4b01
        lea ecx, [ebx + 1]
        gaussian_0065af4a:
        //0065af4a 3bc8
        cmp ecx, eax
        gaussian_0065af4c:
        //0065af4c 7f18
        jg gaussian_0065af66
        gaussian_0065af4e:
        //0065af4e 03db
        add ebx, ebx
        gaussian_0065af50:
        //0065af50 03db
        add ebx, ebx
        gaussian_0065af52:
        //0065af52 035dc8
        add ebx, dword ptr [ebp - 038h]
        gaussian_0065af55:
        //0065af55 8b459c
        mov eax, dword ptr [ebp - 064h]
        gaussian_0065af58:
        //0065af58 8903
        mov dword ptr [ebx], eax
        gaussian_0065af5a:
        //0065af5a 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        gaussian_0065af5d:
        //0065af5d 41
        inc ecx
        gaussian_0065af5e:
        //0065af5e 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065af61:
        //0065af61 894dc4
        mov dword ptr [ebp - 03ch], ecx
        gaussian_0065af64:
        //0065af64 eb62
        jmp gaussian_0065afc8
        gaussian_0065af66:
        //0065af66 7e1b
        jle gaussian_0065af83
        gaussian_0065af68:
        //0065af68 83c107
        add ecx, 7
        gaussian_0065af6b:
        //0065af6b b801000080
        mov eax, 080000001h
        gaussian_0065af70:
        //0065af70 f7e9
        imul ecx
        gaussian_0065af72:
        //0065af72 03d1
        add edx, ecx
        gaussian_0065af74:
        //0065af74 c1fa02
        sar edx, 2
        gaussian_0065af77:
        //0065af77 c1f91f
        sar ecx, 01fh
        gaussian_0065af7a:
        //0065af7a 2bd1
        sub edx, ecx
        gaussian_0065af7c:
        //0065af7c 03d2
        add edx, edx
        gaussian_0065af7e:
        //0065af7e 03d2
        add edx, edx
        gaussian_0065af80:
        //0065af80 8d0c12
        lea ecx, [edx + edx]
        gaussian_0065af83:
        //0065af83 8b75cc
        mov esi, dword ptr [ebp - 034h]
        gaussian_0065af86:
        //0065af86 03c9
        add ecx, ecx
        gaussian_0065af88:
        //0065af88 03c9
        add ecx, ecx
        gaussian_0065af8a:
        //0065af8a 8b06
        mov eax, dword ptr [esi]
        gaussian_0065af8c:
        //0065af8c 51
        push ecx
        gaussian_0065af8d:
        //0065af8d ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065af90:
        //0065af90 8bce
        mov ecx, esi
        gaussian_0065af92:
        //0065af92 ff5020
        call dword ptr [eax + 020h]
        gaussian_0065af95:
        //0065af95 8bd8
        mov ebx, eax
        gaussian_0065af97:
        //0065af97 8b16
        mov edx, dword ptr [esi]
        gaussian_0065af99:
        //0065af99 8bce
        mov ecx, esi
        gaussian_0065af9b:
        //0065af9b 53
        push ebx
        gaussian_0065af9c:
        //0065af9c ff5208
        call dword ptr [edx + 8]
        gaussian_0065af9f:
        //0065af9f 85db
        test ebx, ebx
        gaussian_0065afa1:
        //0065afa1 0f84e40d0000
        je gaussian_0065bd8b
        gaussian_0065afa7:
        //0065afa7 c1e802
        shr eax, 2
        gaussian_0065afaa:
        //0065afaa 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        gaussian_0065afad:
        //0065afad 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065afb0:
        //0065afb0 895dc8
        mov dword ptr [ebp - 038h], ebx
        gaussian_0065afb3:
        //0065afb3 03c9
        add ecx, ecx
        gaussian_0065afb5:
        //0065afb5 03c9
        add ecx, ecx
        gaussian_0065afb7:
        //0065afb7 03d9
        add ebx, ecx
        gaussian_0065afb9:
        //0065afb9 8b559c
        mov edx, dword ptr [ebp - 064h]
        gaussian_0065afbc:
        //0065afbc 8913
        mov dword ptr [ebx], edx
        gaussian_0065afbe:
        //0065afbe 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        gaussian_0065afc1:
        //0065afc1 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065afc4:
        //0065afc4 41
        inc ecx
        gaussian_0065afc5:
        //0065afc5 894dc4
        mov dword ptr [ebp - 03ch], ecx
        gaussian_0065afc8:
        //0065afc8 8b55e0
        mov edx, dword ptr [ebp - 020h]
        gaussian_0065afcb:
        //0065afcb 42
        inc edx
        gaussian_0065afcc:
        //0065afcc 8b5dec
        mov ebx, dword ptr [ebp - 014h]
        gaussian_0065afcf:
        //0065afcf 8955e0
        mov dword ptr [ebp - 020h], edx
        gaussian_0065afd2:
        //0065afd2 3bd3
        cmp edx, ebx
        gaussian_0065afd4:
        //0065afd4 0f8c28fbffff
        jl gaussian_0065ab02
        gaussian_0065afda:
        //0065afda c78554ffffff03000000
        mov dword ptr [ebp - 0ach], 3
        gaussian_0065afe4:
        //0065afe4 8d5901
        lea ebx, [ecx + 1]
        gaussian_0065afe7:
        //0065afe7 3bd8
        cmp ebx, eax
        gaussian_0065afe9:
        //0065afe9 7f18
        jg gaussian_0065b003
        gaussian_0065afeb:
        //0065afeb 03c9
        add ecx, ecx
        gaussian_0065afed:
        //0065afed 03c9
        add ecx, ecx
        gaussian_0065afef:
        //0065afef 034dc8
        add ecx, dword ptr [ebp - 038h]
        gaussian_0065aff2:
        //0065aff2 8b8554ffffff
        mov eax, dword ptr [ebp - 0ach]
        gaussian_0065aff8:
        //0065aff8 8901
        mov dword ptr [ecx], eax
        gaussian_0065affa:
        //0065affa 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065affd:
        //0065affd 43
        inc ebx
        gaussian_0065affe:
        //0065affe 895dc4
        mov dword ptr [ebp - 03ch], ebx
        gaussian_0065b001:
        //0065b001 eb62
        jmp gaussian_0065b065
        gaussian_0065b003:
        //0065b003 7e1b
        jle gaussian_0065b020
        gaussian_0065b005:
        //0065b005 83c307
        add ebx, 7
        gaussian_0065b008:
        //0065b008 b801000080
        mov eax, 080000001h
        gaussian_0065b00d:
        //0065b00d f7eb
        imul ebx
        gaussian_0065b00f:
        //0065b00f 03d3
        add edx, ebx
        gaussian_0065b011:
        //0065b011 c1fa02
        sar edx, 2
        gaussian_0065b014:
        //0065b014 c1fb1f
        sar ebx, 01fh
        gaussian_0065b017:
        //0065b017 2bd3
        sub edx, ebx
        gaussian_0065b019:
        //0065b019 03d2
        add edx, edx
        gaussian_0065b01b:
        //0065b01b 03d2
        add edx, edx
        gaussian_0065b01d:
        //0065b01d 8d1c12
        lea ebx, [edx + edx]
        gaussian_0065b020:
        //0065b020 8b75cc
        mov esi, dword ptr [ebp - 034h]
        gaussian_0065b023:
        //0065b023 03db
        add ebx, ebx
        gaussian_0065b025:
        //0065b025 03db
        add ebx, ebx
        gaussian_0065b027:
        //0065b027 8b06
        mov eax, dword ptr [esi]
        gaussian_0065b029:
        //0065b029 8bce
        mov ecx, esi
        gaussian_0065b02b:
        //0065b02b 53
        push ebx
        gaussian_0065b02c:
        //0065b02c ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065b02f:
        //0065b02f ff5020
        call dword ptr [eax + 020h]
        gaussian_0065b032:
        //0065b032 8bd8
        mov ebx, eax
        gaussian_0065b034:
        //0065b034 8b16
        mov edx, dword ptr [esi]
        gaussian_0065b036:
        //0065b036 8bce
        mov ecx, esi
        gaussian_0065b038:
        //0065b038 53
        push ebx
        gaussian_0065b039:
        //0065b039 ff5208
        call dword ptr [edx + 8]
        gaussian_0065b03c:
        //0065b03c 85db
        test ebx, ebx
        gaussian_0065b03e:
        //0065b03e 0f84a20c0000
        je gaussian_0065bce6
        gaussian_0065b044:
        //0065b044 c1e802
        shr eax, 2
        gaussian_0065b047:
        //0065b047 8b55c4
        mov edx, dword ptr [ebp - 03ch]
        gaussian_0065b04a:
        //0065b04a 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065b04d:
        //0065b04d 895dc8
        mov dword ptr [ebp - 038h], ebx
        gaussian_0065b050:
        //0065b050 03d2
        add edx, edx
        gaussian_0065b052:
        //0065b052 03d2
        add edx, edx
        gaussian_0065b054:
        //0065b054 03da
        add ebx, edx
        gaussian_0065b056:
        //0065b056 8b9554ffffff
        mov edx, dword ptr [ebp - 0ach]
        gaussian_0065b05c:
        //0065b05c 8913
        mov dword ptr [ebx], edx
        gaussian_0065b05e:
        //0065b05e 8b55c4
        mov edx, dword ptr [ebp - 03ch]
        gaussian_0065b061:
        //0065b061 42
        inc edx
        gaussian_0065b062:
        //0065b062 8955c4
        mov dword ptr [ebp - 03ch], edx
        gaussian_0065b065:
        //0065b065 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        gaussian_0065b068:
        //0065b068 8b420c
        mov eax, dword ptr [edx + 0ch]
        gaussian_0065b06b:
        //0065b06b 8b5208
        mov edx, dword ptr [edx + 8]
        gaussian_0065b06e:
        //0065b06e 8945e0
        mov dword ptr [ebp - 020h], eax
        gaussian_0065b071:
        //0065b071 8d4001
        lea eax, [eax + 1]
        gaussian_0065b074:
        //0065b074 3bc2
        cmp eax, edx
        gaussian_0065b076:
        //0065b076 7f08
        jg gaussian_0065b080
        gaussian_0065b078:
        //0065b078 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        gaussian_0065b07b:
        //0065b07b 89420c
        mov dword ptr [edx + 0ch], eax
        gaussian_0065b07e:
        //0065b07e eb51
        jmp gaussian_0065b0d1
        gaussian_0065b080:
        //0065b080 83c208
        add edx, 8
        gaussian_0065b083:
        //0065b083 3bc2
        cmp eax, edx
        gaussian_0065b085:
        //0065b085 7f02
        jg gaussian_0065b089
        gaussian_0065b087:
        //0065b087 8bc2
        mov eax, edx
        gaussian_0065b089:
        //0065b089 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        gaussian_0065b08c:
        //0065b08c 8b7214
        mov esi, dword ptr [edx + 014h]
        gaussian_0065b08f:
        //0065b08f 8b5a10
        mov ebx, dword ptr [edx + 010h]
        gaussian_0065b092:
        //0065b092 03c0
        add eax, eax
        gaussian_0065b094:
        //0065b094 03c0
        add eax, eax
        gaussian_0065b096:
        //0065b096 895de0
        mov dword ptr [ebp - 020h], ebx
        gaussian_0065b099:
        //0065b099 03c0
        add eax, eax
        gaussian_0065b09b:
        //0065b09b 8b3e
        mov edi, dword ptr [esi]
        gaussian_0065b09d:
        //0065b09d 50
        push eax
        gaussian_0065b09e:
        //0065b09e 8bce
        mov ecx, esi
        gaussian_0065b0a0:
        //0065b0a0 53
        push ebx
        gaussian_0065b0a1:
        //0065b0a1 ff571c
        call dword ptr [edi + 01ch]
        gaussian_0065b0a4:
        //0065b0a4 8bd8
        mov ebx, eax
        gaussian_0065b0a6:
        //0065b0a6 8b3e
        mov edi, dword ptr [esi]
        gaussian_0065b0a8:
        //0065b0a8 8b55e0
        mov edx, dword ptr [ebp - 020h]
        gaussian_0065b0ab:
        //0065b0ab 8bce
        mov ecx, esi
        gaussian_0065b0ad:
        //0065b0ad 52
        push edx
        gaussian_0065b0ae:
        //0065b0ae ff5708
        call dword ptr [edi + 8]
        gaussian_0065b0b1:
        //0065b0b1 0fb6db
        movzx ebx, bl
        gaussian_0065b0b4:
        //0065b0b4 85db
        test ebx, ebx
        gaussian_0065b0b6:
        //0065b0b6 0f84f70b0000
        je gaussian_0065bcb3
        gaussian_0065b0bc:
        //0065b0bc 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        gaussian_0065b0bf:
        //0065b0bf 8b510c
        mov edx, dword ptr [ecx + 0ch]
        gaussian_0065b0c2:
        //0065b0c2 c1e803
        shr eax, 3
        gaussian_0065b0c5:
        //0065b0c5 8955e0
        mov dword ptr [ebp - 020h], edx
        gaussian_0065b0c8:
        //0065b0c8 894108
        mov dword ptr [ecx + 8], eax
        gaussian_0065b0cb:
        //0065b0cb 895910
        mov dword ptr [ecx + 010h], ebx
        gaussian_0065b0ce:
        //0065b0ce ff410c
        inc dword ptr [ecx + 0ch]
        gaussian_0065b0d1:
        //0065b0d1 8b55e0
        mov edx, dword ptr [ebp - 020h]
        gaussian_0065b0d4:
        //0065b0d4 8d4a01
        lea ecx, [edx + 1]
        gaussian_0065b0d7:
        //0065b0d7 3bd1
        cmp edx, ecx
        gaussian_0065b0d9:
        //0065b0d9 7d23
        jge gaussian_0065b0fe
        gaussian_0065b0db:
        //0065b0db 8d0412
        lea eax, [edx + edx]
        gaussian_0065b0de:
        //0065b0de 8d3400
        lea esi, [eax + eax]
        gaussian_0065b0e1:
        //0065b0e1 03f6
        add esi, esi
        gaussian_0065b0e3:
        //0065b0e3 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        gaussian_0065b0e6:
        //0065b0e6 8b7b10
        mov edi, dword ptr [ebx + 010h]
        gaussian_0065b0e9:
        //0065b0e9 03f7
        add esi, edi
        gaussian_0065b0eb:
        //0065b0eb 740c
        je gaussian_0065b0f9
        gaussian_0065b0ed:
        //0065b0ed bbffffffff
        mov ebx, 0ffffffffh
        gaussian_0065b0f2:
        //0065b0f2 891c87
        mov dword ptr [edi + eax*4], ebx
        gaussian_0065b0f5:
        //0065b0f5 895c8704
        mov dword ptr [edi + eax*4 + 4], ebx
        gaussian_0065b0f9:
        //0065b0f9 42
        inc edx
        gaussian_0065b0fa:
        //0065b0fa 3bd1
        cmp edx, ecx
        gaussian_0065b0fc:
        //0065b0fc 7cdd
        jl gaussian_0065b0db
        gaussian_0065b0fe:
        //0065b0fe 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065b104:
        //0065b104 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065b106:
        //0065b106 ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065b109:
        //0065b109 ff75c8
        push dword ptr [ebp - 038h]
        gaussian_0065b10c:
        //0065b10c ff90b8000000
        call dword ptr [eax + 0b8h]
        gaussian_0065b112:
        //0065b112 8b7de0
        mov edi, dword ptr [ebp - 020h]
        gaussian_0065b115:
        //0065b115 8d343f
        lea esi, [edi + edi]
        gaussian_0065b118:
        //0065b118 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        gaussian_0065b11b:
        //0065b11b 8b5a10
        mov ebx, dword ptr [edx + 010h]
        gaussian_0065b11e:
        //0065b11e 8904fb
        mov dword ptr [ebx + edi*8], eax
        gaussian_0065b121:
        //0065b121 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065b127:
        //0065b127 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065b129:
        //0065b129 ff5020
        call dword ptr [eax + 020h]
        gaussian_0065b12c:
        //0065b12c 83787400
        cmp dword ptr [eax + 074h], 0
        gaussian_0065b130:
        //0065b130 7410
        je gaussian_0065b142
        gaussian_0065b132:
        //0065b132 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        gaussian_0065b135:
        //0065b135 8b5010
        mov edx, dword ptr [eax + 010h]
        gaussian_0065b138:
        //0065b138 833cb2ff
        cmp dword ptr [edx + esi*4], -1
        gaussian_0065b13c:
        //0065b13c 0f84440b0000
        je gaussian_0065bc86
        gaussian_0065b142:
        //0065b142 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065b148:
        //0065b148 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065b14a:
        //0065b14a ff9064010000
        call dword ptr [eax + 0164h]
        gaussian_0065b150:
        //0065b150 0fb6c0
        movzx eax, al
        gaussian_0065b153:
        //0065b153 85c0
        test eax, eax
        gaussian_0065b155:
        //0065b155 0f84fe0a0000
        je gaussian_0065bc59
        gaussian_0065b15b:
        //0065b15b 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065b161:
        //0065b161 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        gaussian_0065b164:
        //0065b164 8b5010
        mov edx, dword ptr [eax + 010h]
        gaussian_0065b167:
        //0065b167 8b19
        mov ebx, dword ptr [ecx]
        gaussian_0065b169:
        //0065b169 ff34b2
        push dword ptr [edx + esi*4]
        gaussian_0065b16c:
        //0065b16c ff93c0000000
        call dword ptr [ebx + 0c0h]
        gaussian_0065b172:
        //0065b172 8bc7
        mov eax, edi
        gaussian_0065b174:
        //0065b174 85c0
        test eax, eax
        gaussian_0065b176:
        //0065b176 7444
        je gaussian_0065b1bc
        gaussian_0065b178:
        //0065b178 83f801
        cmp eax, 1
        gaussian_0065b17b:
        //0065b17b 0f84d7000000
        je gaussian_0065b258
        gaussian_0065b181:
        //0065b181 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065b187:
        //0065b187 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065b189:
        //0065b189 ff9068010000
        call dword ptr [eax + 0168h]
        gaussian_0065b18f:
        //0065b18f 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        gaussian_0065b192:
        //0065b192 8b5110
        mov edx, dword ptr [ecx + 010h]
        gaussian_0065b195:
        //0065b195 8944b204
        mov dword ptr [edx + esi*4 + 4], eax
        gaussian_0065b199:
        //0065b199 8b4110
        mov eax, dword ptr [ecx + 010h]
        gaussian_0065b19c:
        //0065b19c 8b5cb004
        mov ebx, dword ptr [eax + esi*4 + 4]
        gaussian_0065b1a0:
        //0065b1a0 83fbff
        cmp ebx, -1
        gaussian_0065b1a3:
        //0065b1a3 0f84830a0000
        je gaussian_0065bc2c
        gaussian_0065b1a9:
        //0065b1a9 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        gaussian_0065b1ac:
        //0065b1ac 8b45e8
        mov eax, dword ptr [ebp - 018h]
        gaussian_0065b1af:
        //0065b1af 3b02
        cmp eax, dword ptr [edx]
        gaussian_0065b1b1:
        //0065b1b1 0f8c5df2ffff
        jl gaussian_0065a414
        gaussian_0065b1b7:
        //0065b1b7 e9b6000000
        jmp gaussian_0065b272
        gaussian_0065b1bc:
        //0065b1bc 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065b1c2:
        //0065b1c2 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065b1c4:
        //0065b1c4 6a00
        push 0
        gaussian_0065b1c6:
        //0065b1c6 ff90b0010000
        call dword ptr [eax + 01b0h]
        gaussian_0065b1cc:
        //0065b1cc 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065b1d2:
        //0065b1d2 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065b1d4:
        //0065b1d4 ff5020
        call dword ptr [eax + 020h]
        gaussian_0065b1d7:
        //0065b1d7 f7400400040000
        test dword ptr [eax + 4], 0400h
        gaussian_0065b1de:
        //0065b1de 7410
        je gaussian_0065b1f0
        gaussian_0065b1e0:
        //0065b1e0 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065b1e6:
        //0065b1e6 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065b1e8:
        //0065b1e8 6a00
        push 0
        gaussian_0065b1ea:
        //0065b1ea ff90b8010000
        call dword ptr [eax + 01b8h]
        gaussian_0065b1f0:
        //0065b1f0 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065b1f6:
        //0065b1f6 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065b1f8:
        //0065b1f8 6a00
        push 0
        gaussian_0065b1fa:
        //0065b1fa ff90c0010000
        call dword ptr [eax + 01c0h]
        gaussian_0065b200:
        //0065b200 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065b206:
        //0065b206 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065b208:
        //0065b208 6a01
        push 1
        gaussian_0065b20a:
        //0065b20a ff90c8010000
        call dword ptr [eax + 01c8h]
        gaussian_0065b210:
        //0065b210 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065b216:
        //0065b216 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065b218:
        //0065b218 6a00
        push 0
        gaussian_0065b21a:
        //0065b21a ff90d8010000
        call dword ptr [eax + 01d8h]
        gaussian_0065b220:
        //0065b220 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065b226:
        //0065b226 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065b228:
        //0065b228 6a00
        push 0
        gaussian_0065b22a:
        //0065b22a ff9094010000
        call dword ptr [eax + 0194h]
        gaussian_0065b230:
        //0065b230 33db
        xor ebx, ebx
        gaussian_0065b232:
        //0065b232 8b45ec
        mov eax, dword ptr [ebp - 014h]
        gaussian_0065b235:
        //0065b235 85c0
        test eax, eax
        gaussian_0065b237:
        //0065b237 0f8e44ffffff
        jle gaussian_0065b181
        gaussian_0065b23d:
        //0065b23d 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065b243:
        //0065b243 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065b245:
        //0065b245 6a00
        push 0
        gaussian_0065b247:
        //0065b247 53
        push ebx
        gaussian_0065b248:
        //0065b248 ff5060
        call dword ptr [eax + 060h]
        gaussian_0065b24b:
        //0065b24b 43
        inc ebx
        gaussian_0065b24c:
        //0065b24c 8b45ec
        mov eax, dword ptr [ebp - 014h]
        gaussian_0065b24f:
        //0065b24f 3bd8
        cmp ebx, eax
        gaussian_0065b251:
        //0065b251 7cea
        jl gaussian_0065b23d
        gaussian_0065b253:
        //0065b253 e929ffffff
        jmp gaussian_0065b181
        gaussian_0065b258:
        //0065b258 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065b25e:
        //0065b25e 8b11
        mov edx, dword ptr [ecx]
        gaussian_0065b260:
        //0065b260 b802000000
        mov eax, 2
        gaussian_0065b265:
        //0065b265 50
        push eax
        gaussian_0065b266:
        //0065b266 50
        push eax
        gaussian_0065b267:
        //0065b267 ff92ac010000
        call dword ptr [edx + 01ach]
        gaussian_0065b26d:
        //0065b26d e90fffffff
        jmp gaussian_0065b181
        gaussian_0065b272:
        //0065b272 8b45c8
        mov eax, dword ptr [ebp - 038h]
        gaussian_0065b275:
        //0065b275 85c0
        test eax, eax
        gaussian_0065b277:
        //0065b277 7409
        je gaussian_0065b282
        gaussian_0065b279:
        //0065b279 8b4dcc
        mov ecx, dword ptr [ebp - 034h]
        gaussian_0065b27c:
        //0065b27c 8b11
        mov edx, dword ptr [ecx]
        gaussian_0065b27e:
        //0065b27e 50
        push eax
        gaussian_0065b27f:
        //0065b27f ff5224
        call dword ptr [edx + 024h]
        gaussian_0065b282:
        //0065b282 b800000000
        mov eax, 0
        gaussian_0065b287:
        //0065b287 8b15286a9b00
        push eax
        mov eax,dword ptr [gaussianDefaultAllocatorCell]
        mov edx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065b28d:
        //0065b28d 8945c8
        mov dword ptr [ebp - 038h], eax
        gaussian_0065b290:
        //0065b290 8945c4
        mov dword ptr [ebp - 03ch], eax
        gaussian_0065b293:
        //0065b293 8945c0
        mov dword ptr [ebp - 040h], eax
        gaussian_0065b296:
        //0065b296 894588
        mov dword ptr [ebp - 078h], eax
        gaussian_0065b299:
        //0065b299 894584
        mov dword ptr [ebp - 07ch], eax
        gaussian_0065b29c:
        //0065b29c 894580
        mov dword ptr [ebp - 080h], eax
        gaussian_0065b29f:
        //0065b29f 89558c
        mov dword ptr [ebp - 074h], edx
        gaussian_0065b2a2:
        //0065b2a2 c745fc01000000
        mov dword ptr [ebp - 4], 1
        gaussian_0065b2a9:
        //0065b2a9 8b4d84
        mov ecx, dword ptr [ebp - 07ch]
        gaussian_0065b2ac:
        //0065b2ac 8d5164
        lea edx, [ecx + 064h]
        gaussian_0065b2af:
        //0065b2af 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b2b2:
        //0065b2b2 3bd0
        cmp edx, eax
        gaussian_0065b2b4:
        //0065b2b4 7f05
        jg gaussian_0065b2bb
        gaussian_0065b2b6:
        //0065b2b6 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b2b9:
        //0065b2b9 eb30
        jmp gaussian_0065b2eb
        gaussian_0065b2bb:
        //0065b2bb 8b5d8c
        mov ebx, dword ptr [ebp - 074h]
        gaussian_0065b2be:
        //0065b2be 03d2
        add edx, edx
        gaussian_0065b2c0:
        //0065b2c0 03d2
        add edx, edx
        gaussian_0065b2c2:
        //0065b2c2 8b03
        mov eax, dword ptr [ebx]
        gaussian_0065b2c4:
        //0065b2c4 8bcb
        mov ecx, ebx
        gaussian_0065b2c6:
        //0065b2c6 52
        push edx
        gaussian_0065b2c7:
        //0065b2c7 ff7588
        push dword ptr [ebp - 078h]
        gaussian_0065b2ca:
        //0065b2ca ff5020
        call dword ptr [eax + 020h]
        gaussian_0065b2cd:
        //0065b2cd 8bf8
        mov edi, eax
        gaussian_0065b2cf:
        //0065b2cf 8b13
        mov edx, dword ptr [ebx]
        gaussian_0065b2d1:
        //0065b2d1 8bcb
        mov ecx, ebx
        gaussian_0065b2d3:
        //0065b2d3 57
        push edi
        gaussian_0065b2d4:
        //0065b2d4 ff5208
        call dword ptr [edx + 8]
        gaussian_0065b2d7:
        //0065b2d7 85ff
        test edi, edi
        gaussian_0065b2d9:
        //0065b2d9 0f843f090000
        je gaussian_0065bc1e
        gaussian_0065b2df:
        //0065b2df c1e802
        shr eax, 2
        gaussian_0065b2e2:
        //0065b2e2 8b4d84
        mov ecx, dword ptr [ebp - 07ch]
        gaussian_0065b2e5:
        //0065b2e5 894580
        mov dword ptr [ebp - 080h], eax
        gaussian_0065b2e8:
        //0065b2e8 897d88
        mov dword ptr [ebp - 078h], edi
        gaussian_0065b2eb:
        //0065b2eb 8d5934
        lea ebx, [ecx + 034h]
        gaussian_0065b2ee:
        //0065b2ee 3bd8
        cmp ebx, eax
        gaussian_0065b2f0:
        //0065b2f0 7f33
        jg gaussian_0065b325
        gaussian_0065b2f2:
        //0065b2f2 baa0b69200
        mov edx, offset gaussianTemplate0092b6a0
        gaussian_0065b2f7:
        //0065b2f7 85d2
        test edx, edx
        gaussian_0065b2f9:
        //0065b2f9 7425
        je gaussian_0065b320
        gaussian_0065b2fb:
        //0065b2fb 03c9
        add ecx, ecx
        gaussian_0065b2fd:
        //0065b2fd 03c9
        add ecx, ecx
        gaussian_0065b2ff:
        //0065b2ff 03f9
        add edi, ecx
        gaussian_0065b301:
        //0065b301 68d0000000
        push 0d0h
        gaussian_0065b306:
        //0065b306 68a0b69200
        push offset gaussianTemplate0092b6a0
        gaussian_0065b30b:
        //0065b30b 57
        push edi
        gaussian_0065b30c:
        //0065b30c e84f2b1600
        call gaussianMoveMemory
        gaussian_0065b311:
        //0065b311 83c40c
        add esp, 0ch
        gaussian_0065b314:
        //0065b314 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b317:
        //0065b317 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065b31a:
        //0065b31a 83c334
        add ebx, 034h
        gaussian_0065b31d:
        //0065b31d 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b320:
        //0065b320 895d84
        mov dword ptr [ebp - 07ch], ebx
        gaussian_0065b323:
        //0065b323 eb7c
        jmp gaussian_0065b3a1
        gaussian_0065b325:
        //0065b325 7e1b
        jle gaussian_0065b342
        gaussian_0065b327:
        //0065b327 83c307
        add ebx, 7
        gaussian_0065b32a:
        //0065b32a b801000080
        mov eax, 080000001h
        gaussian_0065b32f:
        //0065b32f f7eb
        imul ebx
        gaussian_0065b331:
        //0065b331 03d3
        add edx, ebx
        gaussian_0065b333:
        //0065b333 c1fa02
        sar edx, 2
        gaussian_0065b336:
        //0065b336 c1fb1f
        sar ebx, 01fh
        gaussian_0065b339:
        //0065b339 2bd3
        sub edx, ebx
        gaussian_0065b33b:
        //0065b33b 03d2
        add edx, edx
        gaussian_0065b33d:
        //0065b33d 03d2
        add edx, edx
        gaussian_0065b33f:
        //0065b33f 8d1c12
        lea ebx, [edx + edx]
        gaussian_0065b342:
        //0065b342 8b758c
        mov esi, dword ptr [ebp - 074h]
        gaussian_0065b345:
        //0065b345 03db
        add ebx, ebx
        gaussian_0065b347:
        //0065b347 03db
        add ebx, ebx
        gaussian_0065b349:
        //0065b349 8b16
        mov edx, dword ptr [esi]
        gaussian_0065b34b:
        //0065b34b 8bce
        mov ecx, esi
        gaussian_0065b34d:
        //0065b34d 53
        push ebx
        gaussian_0065b34e:
        //0065b34e 57
        push edi
        gaussian_0065b34f:
        //0065b34f ff5220
        call dword ptr [edx + 020h]
        gaussian_0065b352:
        //0065b352 8bf8
        mov edi, eax
        gaussian_0065b354:
        //0065b354 8b16
        mov edx, dword ptr [esi]
        gaussian_0065b356:
        //0065b356 8bce
        mov ecx, esi
        gaussian_0065b358:
        //0065b358 57
        push edi
        gaussian_0065b359:
        //0065b359 ff5208
        call dword ptr [edx + 8]
        gaussian_0065b35c:
        //0065b35c 85ff
        test edi, edi
        gaussian_0065b35e:
        //0065b35e 0f848c080000
        je gaussian_0065bbf0
        gaussian_0065b364:
        //0065b364 c1e802
        shr eax, 2
        gaussian_0065b367:
        //0065b367 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065b36a:
        //0065b36a baa0b69200
        mov edx, offset gaussianTemplate0092b6a0
        gaussian_0065b36f:
        //0065b36f 894580
        mov dword ptr [ebp - 080h], eax
        gaussian_0065b372:
        //0065b372 85d2
        test edx, edx
        gaussian_0065b374:
        //0065b374 897d88
        mov dword ptr [ebp - 078h], edi
        gaussian_0065b377:
        //0065b377 7422
        je gaussian_0065b39b
        gaussian_0065b379:
        //0065b379 03db
        add ebx, ebx
        gaussian_0065b37b:
        //0065b37b 03db
        add ebx, ebx
        gaussian_0065b37d:
        //0065b37d 03fb
        add edi, ebx
        gaussian_0065b37f:
        //0065b37f 68d0000000
        push 0d0h
        gaussian_0065b384:
        //0065b384 68a0b69200
        push offset gaussianTemplate0092b6a0
        gaussian_0065b389:
        //0065b389 57
        push edi
        gaussian_0065b38a:
        //0065b38a e8d12a1600
        call gaussianMoveMemory
        gaussian_0065b38f:
        //0065b38f 83c40c
        add esp, 0ch
        gaussian_0065b392:
        //0065b392 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b395:
        //0065b395 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065b398:
        //0065b398 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b39b:
        //0065b39b 83c334
        add ebx, 034h
        gaussian_0065b39e:
        //0065b39e 895d84
        mov dword ptr [ebp - 07ch], ebx
        gaussian_0065b3a1:
        //0065b3a1 c7857cffffff00000000
        mov dword ptr [ebp - 084h], 0
        gaussian_0065b3ab:
        //0065b3ab 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        gaussian_0065b3ae:
        //0065b3ae 837a0400
        cmp dword ptr [edx + 4], 0
        gaussian_0065b3b2:
        //0065b3b2 0f8e67050000
        jle gaussian_0065b91f
        gaussian_0065b3b8:
        //0065b3b8 c78550ffffff06000000
        mov dword ptr [ebp - 0b0h], 6
        gaussian_0065b3c2:
        //0065b3c2 8d7301
        lea esi, [ebx + 1]
        gaussian_0065b3c5:
        //0065b3c5 3bf0
        cmp esi, eax
        gaussian_0065b3c7:
        //0065b3c7 7f1d
        jg gaussian_0065b3e6
        gaussian_0065b3c9:
        //0065b3c9 03db
        add ebx, ebx
        gaussian_0065b3cb:
        //0065b3cb 03db
        add ebx, ebx
        gaussian_0065b3cd:
        //0065b3cd 03fb
        add edi, ebx
        gaussian_0065b3cf:
        //0065b3cf 8b9550ffffff
        mov edx, dword ptr [ebp - 0b0h]
        gaussian_0065b3d5:
        //0065b3d5 8917
        mov dword ptr [edi], edx
        gaussian_0065b3d7:
        //0065b3d7 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b3da:
        //0065b3da 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065b3dd:
        //0065b3dd 46
        inc esi
        gaussian_0065b3de:
        //0065b3de 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b3e1:
        //0065b3e1 897584
        mov dword ptr [ebp - 07ch], esi
        gaussian_0065b3e4:
        //0065b3e4 eb66
        jmp gaussian_0065b44c
        gaussian_0065b3e6:
        //0065b3e6 7e1b
        jle gaussian_0065b403
        gaussian_0065b3e8:
        //0065b3e8 83c607
        add esi, 7
        gaussian_0065b3eb:
        //0065b3eb b801000080
        mov eax, 080000001h
        gaussian_0065b3f0:
        //0065b3f0 f7ee
        imul esi
        gaussian_0065b3f2:
        //0065b3f2 03d6
        add edx, esi
        gaussian_0065b3f4:
        //0065b3f4 c1fa02
        sar edx, 2
        gaussian_0065b3f7:
        //0065b3f7 c1fe1f
        sar esi, 01fh
        gaussian_0065b3fa:
        //0065b3fa 2bd6
        sub edx, esi
        gaussian_0065b3fc:
        //0065b3fc 03d2
        add edx, edx
        gaussian_0065b3fe:
        //0065b3fe 03d2
        add edx, edx
        gaussian_0065b400:
        //0065b400 8d3412
        lea esi, [edx + edx]
        gaussian_0065b403:
        //0065b403 8b5d8c
        mov ebx, dword ptr [ebp - 074h]
        gaussian_0065b406:
        //0065b406 03f6
        add esi, esi
        gaussian_0065b408:
        //0065b408 03f6
        add esi, esi
        gaussian_0065b40a:
        //0065b40a 8b13
        mov edx, dword ptr [ebx]
        gaussian_0065b40c:
        //0065b40c 8bcb
        mov ecx, ebx
        gaussian_0065b40e:
        //0065b40e 56
        push esi
        gaussian_0065b40f:
        //0065b40f 57
        push edi
        gaussian_0065b410:
        //0065b410 ff5220
        call dword ptr [edx + 020h]
        gaussian_0065b413:
        //0065b413 8bf8
        mov edi, eax
        gaussian_0065b415:
        //0065b415 8b13
        mov edx, dword ptr [ebx]
        gaussian_0065b417:
        //0065b417 8bcb
        mov ecx, ebx
        gaussian_0065b419:
        //0065b419 57
        push edi
        gaussian_0065b41a:
        //0065b41a ff5208
        call dword ptr [edx + 8]
        gaussian_0065b41d:
        //0065b41d 85ff
        test edi, edi
        gaussian_0065b41f:
        //0065b41f 0f849b070000
        je gaussian_0065bbc0
        gaussian_0065b425:
        //0065b425 c1e802
        shr eax, 2
        gaussian_0065b428:
        //0065b428 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065b42b:
        //0065b42b 894580
        mov dword ptr [ebp - 080h], eax
        gaussian_0065b42e:
        //0065b42e 897d88
        mov dword ptr [ebp - 078h], edi
        gaussian_0065b431:
        //0065b431 03f6
        add esi, esi
        gaussian_0065b433:
        //0065b433 03f6
        add esi, esi
        gaussian_0065b435:
        //0065b435 03fe
        add edi, esi
        gaussian_0065b437:
        //0065b437 8b9550ffffff
        mov edx, dword ptr [ebp - 0b0h]
        gaussian_0065b43d:
        //0065b43d 8917
        mov dword ptr [edi], edx
        gaussian_0065b43f:
        //0065b43f 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b442:
        //0065b442 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065b445:
        //0065b445 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b448:
        //0065b448 46
        inc esi
        gaussian_0065b449:
        //0065b449 897584
        mov dword ptr [ebp - 07ch], esi
        gaussian_0065b44c:
        //0065b44c c7854cffffff26000000
        mov dword ptr [ebp - 0b4h], 026h
        gaussian_0065b456:
        //0065b456 8d5601
        lea edx, [esi + 1]
        gaussian_0065b459:
        //0065b459 3bd0
        cmp edx, eax
        gaussian_0065b45b:
        //0065b45b 8955ec
        mov dword ptr [ebp - 014h], edx
        gaussian_0065b45e:
        //0065b45e 7f20
        jg gaussian_0065b480
        gaussian_0065b460:
        //0065b460 03f6
        add esi, esi
        gaussian_0065b462:
        //0065b462 03f6
        add esi, esi
        gaussian_0065b464:
        //0065b464 03fe
        add edi, esi
        gaussian_0065b466:
        //0065b466 8b954cffffff
        mov edx, dword ptr [ebp - 0b4h]
        gaussian_0065b46c:
        //0065b46c 8917
        mov dword ptr [edi], edx
        gaussian_0065b46e:
        //0065b46e 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b471:
        //0065b471 8b5584
        mov edx, dword ptr [ebp - 07ch]
        gaussian_0065b474:
        //0065b474 42
        inc edx
        gaussian_0065b475:
        //0065b475 8955ec
        mov dword ptr [ebp - 014h], edx
        gaussian_0065b478:
        //0065b478 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b47b:
        //0065b47b 895584
        mov dword ptr [ebp - 07ch], edx
        gaussian_0065b47e:
        //0065b47e eb79
        jmp gaussian_0065b4f9
        gaussian_0065b480:
        //0065b480 3bd0
        cmp edx, eax
        gaussian_0065b482:
        //0065b482 7e20
        jle gaussian_0065b4a4
        gaussian_0065b484:
        //0065b484 8bca
        mov ecx, edx
        gaussian_0065b486:
        //0065b486 83c107
        add ecx, 7
        gaussian_0065b489:
        //0065b489 b801000080
        mov eax, 080000001h
        gaussian_0065b48e:
        //0065b48e f7e9
        imul ecx
        gaussian_0065b490:
        //0065b490 03d1
        add edx, ecx
        gaussian_0065b492:
        //0065b492 c1fa02
        sar edx, 2
        gaussian_0065b495:
        //0065b495 c1f91f
        sar ecx, 01fh
        gaussian_0065b498:
        //0065b498 2bd1
        sub edx, ecx
        gaussian_0065b49a:
        //0065b49a 03d2
        add edx, edx
        gaussian_0065b49c:
        //0065b49c 03d2
        add edx, edx
        gaussian_0065b49e:
        //0065b49e 8d1c12
        lea ebx, [edx + edx]
        gaussian_0065b4a1:
        //0065b4a1 895dec
        mov dword ptr [ebp - 014h], ebx
        gaussian_0065b4a4:
        //0065b4a4 8b5d8c
        mov ebx, dword ptr [ebp - 074h]
        gaussian_0065b4a7:
        //0065b4a7 8b55ec
        mov edx, dword ptr [ebp - 014h]
        gaussian_0065b4aa:
        //0065b4aa 03d2
        add edx, edx
        gaussian_0065b4ac:
        //0065b4ac 03d2
        add edx, edx
        gaussian_0065b4ae:
        //0065b4ae 8b33
        mov esi, dword ptr [ebx]
        gaussian_0065b4b0:
        //0065b4b0 8bcb
        mov ecx, ebx
        gaussian_0065b4b2:
        //0065b4b2 52
        push edx
        gaussian_0065b4b3:
        //0065b4b3 57
        push edi
        gaussian_0065b4b4:
        //0065b4b4 ff5620
        call dword ptr [esi + 020h]
        gaussian_0065b4b7:
        //0065b4b7 8bf8
        mov edi, eax
        gaussian_0065b4b9:
        //0065b4b9 8b13
        mov edx, dword ptr [ebx]
        gaussian_0065b4bb:
        //0065b4bb 8bcb
        mov ecx, ebx
        gaussian_0065b4bd:
        //0065b4bd 57
        push edi
        gaussian_0065b4be:
        //0065b4be ff5208
        call dword ptr [edx + 8]
        gaussian_0065b4c1:
        //0065b4c1 85ff
        test edi, edi
        gaussian_0065b4c3:
        //0065b4c3 0f84c4060000
        je gaussian_0065bb8d
        gaussian_0065b4c9:
        //0065b4c9 c1e802
        shr eax, 2
        gaussian_0065b4cc:
        //0065b4cc 8b5584
        mov edx, dword ptr [ebp - 07ch]
        gaussian_0065b4cf:
        //0065b4cf 894580
        mov dword ptr [ebp - 080h], eax
        gaussian_0065b4d2:
        //0065b4d2 897d88
        mov dword ptr [ebp - 078h], edi
        gaussian_0065b4d5:
        //0065b4d5 8955ec
        mov dword ptr [ebp - 014h], edx
        gaussian_0065b4d8:
        //0065b4d8 03d2
        add edx, edx
        gaussian_0065b4da:
        //0065b4da 03d2
        add edx, edx
        gaussian_0065b4dc:
        //0065b4dc 03fa
        add edi, edx
        gaussian_0065b4de:
        //0065b4de 8b8d4cffffff
        mov ecx, dword ptr [ebp - 0b4h]
        gaussian_0065b4e4:
        //0065b4e4 890f
        mov dword ptr [edi], ecx
        gaussian_0065b4e6:
        //0065b4e6 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b4e9:
        //0065b4e9 8b5584
        mov edx, dword ptr [ebp - 07ch]
        gaussian_0065b4ec:
        //0065b4ec 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b4ef:
        //0065b4ef 8955ec
        mov dword ptr [ebp - 014h], edx
        gaussian_0065b4f2:
        //0065b4f2 42
        inc edx
        gaussian_0065b4f3:
        //0065b4f3 8955ec
        mov dword ptr [ebp - 014h], edx
        gaussian_0065b4f6:
        //0065b4f6 895584
        mov dword ptr [ebp - 07ch], edx
        gaussian_0065b4f9:
        //0065b4f9 8d5a01
        lea ebx, [edx + 1]
        gaussian_0065b4fc:
        //0065b4fc 3bd8
        cmp ebx, eax
        gaussian_0065b4fe:
        //0065b4fe 7f1d
        jg gaussian_0065b51d
        gaussian_0065b500:
        //0065b500 03d2
        add edx, edx
        gaussian_0065b502:
        //0065b502 03d2
        add edx, edx
        gaussian_0065b504:
        //0065b504 03fa
        add edi, edx
        gaussian_0065b506:
        //0065b506 8b8d7cffffff
        mov ecx, dword ptr [ebp - 084h]
        gaussian_0065b50c:
        //0065b50c 890f
        mov dword ptr [edi], ecx
        gaussian_0065b50e:
        //0065b50e 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b511:
        //0065b511 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065b514:
        //0065b514 43
        inc ebx
        gaussian_0065b515:
        //0065b515 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b518:
        //0065b518 895d84
        mov dword ptr [ebp - 07ch], ebx
        gaussian_0065b51b:
        //0065b51b eb66
        jmp gaussian_0065b583
        gaussian_0065b51d:
        //0065b51d 7e1b
        jle gaussian_0065b53a
        gaussian_0065b51f:
        //0065b51f 83c307
        add ebx, 7
        gaussian_0065b522:
        //0065b522 b801000080
        mov eax, 080000001h
        gaussian_0065b527:
        //0065b527 f7eb
        imul ebx
        gaussian_0065b529:
        //0065b529 03d3
        add edx, ebx
        gaussian_0065b52b:
        //0065b52b c1fa02
        sar edx, 2
        gaussian_0065b52e:
        //0065b52e c1fb1f
        sar ebx, 01fh
        gaussian_0065b531:
        //0065b531 2bd3
        sub edx, ebx
        gaussian_0065b533:
        //0065b533 03d2
        add edx, edx
        gaussian_0065b535:
        //0065b535 03d2
        add edx, edx
        gaussian_0065b537:
        //0065b537 8d1c12
        lea ebx, [edx + edx]
        gaussian_0065b53a:
        //0065b53a 8b758c
        mov esi, dword ptr [ebp - 074h]
        gaussian_0065b53d:
        //0065b53d 03db
        add ebx, ebx
        gaussian_0065b53f:
        //0065b53f 03db
        add ebx, ebx
        gaussian_0065b541:
        //0065b541 8b16
        mov edx, dword ptr [esi]
        gaussian_0065b543:
        //0065b543 8bce
        mov ecx, esi
        gaussian_0065b545:
        //0065b545 53
        push ebx
        gaussian_0065b546:
        //0065b546 57
        push edi
        gaussian_0065b547:
        //0065b547 ff5220
        call dword ptr [edx + 020h]
        gaussian_0065b54a:
        //0065b54a 8bf8
        mov edi, eax
        gaussian_0065b54c:
        //0065b54c 8b16
        mov edx, dword ptr [esi]
        gaussian_0065b54e:
        //0065b54e 8bce
        mov ecx, esi
        gaussian_0065b550:
        //0065b550 57
        push edi
        gaussian_0065b551:
        //0065b551 ff5208
        call dword ptr [edx + 8]
        gaussian_0065b554:
        //0065b554 85ff
        test edi, edi
        gaussian_0065b556:
        //0065b556 0f8401060000
        je gaussian_0065bb5d
        gaussian_0065b55c:
        //0065b55c c1e802
        shr eax, 2
        gaussian_0065b55f:
        //0065b55f 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065b562:
        //0065b562 894580
        mov dword ptr [ebp - 080h], eax
        gaussian_0065b565:
        //0065b565 897d88
        mov dword ptr [ebp - 078h], edi
        gaussian_0065b568:
        //0065b568 03db
        add ebx, ebx
        gaussian_0065b56a:
        //0065b56a 03db
        add ebx, ebx
        gaussian_0065b56c:
        //0065b56c 03fb
        add edi, ebx
        gaussian_0065b56e:
        //0065b56e 8b957cffffff
        mov edx, dword ptr [ebp - 084h]
        gaussian_0065b574:
        //0065b574 8917
        mov dword ptr [edi], edx
        gaussian_0065b576:
        //0065b576 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b579:
        //0065b579 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065b57c:
        //0065b57c 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b57f:
        //0065b57f 43
        inc ebx
        gaussian_0065b580:
        //0065b580 895d84
        mov dword ptr [ebp - 07ch], ebx
        gaussian_0065b583:
        //0065b583 c78548ffffff1a000000
        mov dword ptr [ebp - 0b8h], 01ah
        gaussian_0065b58d:
        //0065b58d 8d7301
        lea esi, [ebx + 1]
        gaussian_0065b590:
        //0065b590 3bf0
        cmp esi, eax
        gaussian_0065b592:
        //0065b592 7f1d
        jg gaussian_0065b5b1
        gaussian_0065b594:
        //0065b594 03db
        add ebx, ebx
        gaussian_0065b596:
        //0065b596 03db
        add ebx, ebx
        gaussian_0065b598:
        //0065b598 03fb
        add edi, ebx
        gaussian_0065b59a:
        //0065b59a 8b9548ffffff
        mov edx, dword ptr [ebp - 0b8h]
        gaussian_0065b5a0:
        //0065b5a0 8917
        mov dword ptr [edi], edx
        gaussian_0065b5a2:
        //0065b5a2 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b5a5:
        //0065b5a5 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065b5a8:
        //0065b5a8 46
        inc esi
        gaussian_0065b5a9:
        //0065b5a9 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b5ac:
        //0065b5ac 897584
        mov dword ptr [ebp - 07ch], esi
        gaussian_0065b5af:
        //0065b5af eb66
        jmp gaussian_0065b617
        gaussian_0065b5b1:
        //0065b5b1 7e1b
        jle gaussian_0065b5ce
        gaussian_0065b5b3:
        //0065b5b3 83c607
        add esi, 7
        gaussian_0065b5b6:
        //0065b5b6 b801000080
        mov eax, 080000001h
        gaussian_0065b5bb:
        //0065b5bb f7ee
        imul esi
        gaussian_0065b5bd:
        //0065b5bd 03d6
        add edx, esi
        gaussian_0065b5bf:
        //0065b5bf c1fa02
        sar edx, 2
        gaussian_0065b5c2:
        //0065b5c2 c1fe1f
        sar esi, 01fh
        gaussian_0065b5c5:
        //0065b5c5 2bd6
        sub edx, esi
        gaussian_0065b5c7:
        //0065b5c7 03d2
        add edx, edx
        gaussian_0065b5c9:
        //0065b5c9 03d2
        add edx, edx
        gaussian_0065b5cb:
        //0065b5cb 8d3412
        lea esi, [edx + edx]
        gaussian_0065b5ce:
        //0065b5ce 8b5d8c
        mov ebx, dword ptr [ebp - 074h]
        gaussian_0065b5d1:
        //0065b5d1 03f6
        add esi, esi
        gaussian_0065b5d3:
        //0065b5d3 03f6
        add esi, esi
        gaussian_0065b5d5:
        //0065b5d5 8b13
        mov edx, dword ptr [ebx]
        gaussian_0065b5d7:
        //0065b5d7 8bcb
        mov ecx, ebx
        gaussian_0065b5d9:
        //0065b5d9 56
        push esi
        gaussian_0065b5da:
        //0065b5da 57
        push edi
        gaussian_0065b5db:
        //0065b5db ff5220
        call dword ptr [edx + 020h]
        gaussian_0065b5de:
        //0065b5de 8bf8
        mov edi, eax
        gaussian_0065b5e0:
        //0065b5e0 8b13
        mov edx, dword ptr [ebx]
        gaussian_0065b5e2:
        //0065b5e2 8bcb
        mov ecx, ebx
        gaussian_0065b5e4:
        //0065b5e4 57
        push edi
        gaussian_0065b5e5:
        //0065b5e5 ff5208
        call dword ptr [edx + 8]
        gaussian_0065b5e8:
        //0065b5e8 85ff
        test edi, edi
        gaussian_0065b5ea:
        //0065b5ea 0f843d050000
        je gaussian_0065bb2d
        gaussian_0065b5f0:
        //0065b5f0 c1e802
        shr eax, 2
        gaussian_0065b5f3:
        //0065b5f3 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065b5f6:
        //0065b5f6 894580
        mov dword ptr [ebp - 080h], eax
        gaussian_0065b5f9:
        //0065b5f9 897d88
        mov dword ptr [ebp - 078h], edi
        gaussian_0065b5fc:
        //0065b5fc 03f6
        add esi, esi
        gaussian_0065b5fe:
        //0065b5fe 03f6
        add esi, esi
        gaussian_0065b600:
        //0065b600 03fe
        add edi, esi
        gaussian_0065b602:
        //0065b602 8b9548ffffff
        mov edx, dword ptr [ebp - 0b8h]
        gaussian_0065b608:
        //0065b608 8917
        mov dword ptr [edi], edx
        gaussian_0065b60a:
        //0065b60a 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b60d:
        //0065b60d 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065b610:
        //0065b610 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b613:
        //0065b613 46
        inc esi
        gaussian_0065b614:
        //0065b614 897584
        mov dword ptr [ebp - 07ch], esi
        gaussian_0065b617:
        //0065b617 c78544ffffff1b000000
        mov dword ptr [ebp - 0bch], 01bh
        gaussian_0065b621:
        //0065b621 8d5e01
        lea ebx, [esi + 1]
        gaussian_0065b624:
        //0065b624 3bd8
        cmp ebx, eax
        gaussian_0065b626:
        //0065b626 7f1d
        jg gaussian_0065b645
        gaussian_0065b628:
        //0065b628 03f6
        add esi, esi
        gaussian_0065b62a:
        //0065b62a 03f6
        add esi, esi
        gaussian_0065b62c:
        //0065b62c 03fe
        add edi, esi
        gaussian_0065b62e:
        //0065b62e 8b9544ffffff
        mov edx, dword ptr [ebp - 0bch]
        gaussian_0065b634:
        //0065b634 8917
        mov dword ptr [edi], edx
        gaussian_0065b636:
        //0065b636 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b639:
        //0065b639 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065b63c:
        //0065b63c 43
        inc ebx
        gaussian_0065b63d:
        //0065b63d 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b640:
        //0065b640 895d84
        mov dword ptr [ebp - 07ch], ebx
        gaussian_0065b643:
        //0065b643 eb66
        jmp gaussian_0065b6ab
        gaussian_0065b645:
        //0065b645 7e1b
        jle gaussian_0065b662
        gaussian_0065b647:
        //0065b647 83c307
        add ebx, 7
        gaussian_0065b64a:
        //0065b64a b801000080
        mov eax, 080000001h
        gaussian_0065b64f:
        //0065b64f f7eb
        imul ebx
        gaussian_0065b651:
        //0065b651 03d3
        add edx, ebx
        gaussian_0065b653:
        //0065b653 c1fa02
        sar edx, 2
        gaussian_0065b656:
        //0065b656 c1fb1f
        sar ebx, 01fh
        gaussian_0065b659:
        //0065b659 2bd3
        sub edx, ebx
        gaussian_0065b65b:
        //0065b65b 03d2
        add edx, edx
        gaussian_0065b65d:
        //0065b65d 03d2
        add edx, edx
        gaussian_0065b65f:
        //0065b65f 8d1c12
        lea ebx, [edx + edx]
        gaussian_0065b662:
        //0065b662 8b758c
        mov esi, dword ptr [ebp - 074h]
        gaussian_0065b665:
        //0065b665 03db
        add ebx, ebx
        gaussian_0065b667:
        //0065b667 03db
        add ebx, ebx
        gaussian_0065b669:
        //0065b669 8b16
        mov edx, dword ptr [esi]
        gaussian_0065b66b:
        //0065b66b 8bce
        mov ecx, esi
        gaussian_0065b66d:
        //0065b66d 53
        push ebx
        gaussian_0065b66e:
        //0065b66e 57
        push edi
        gaussian_0065b66f:
        //0065b66f ff5220
        call dword ptr [edx + 020h]
        gaussian_0065b672:
        //0065b672 8bf8
        mov edi, eax
        gaussian_0065b674:
        //0065b674 8b16
        mov edx, dword ptr [esi]
        gaussian_0065b676:
        //0065b676 8bce
        mov ecx, esi
        gaussian_0065b678:
        //0065b678 57
        push edi
        gaussian_0065b679:
        //0065b679 ff5208
        call dword ptr [edx + 8]
        gaussian_0065b67c:
        //0065b67c 85ff
        test edi, edi
        gaussian_0065b67e:
        //0065b67e 0f8479040000
        je gaussian_0065bafd
        gaussian_0065b684:
        //0065b684 c1e802
        shr eax, 2
        gaussian_0065b687:
        //0065b687 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065b68a:
        //0065b68a 894580
        mov dword ptr [ebp - 080h], eax
        gaussian_0065b68d:
        //0065b68d 897d88
        mov dword ptr [ebp - 078h], edi
        gaussian_0065b690:
        //0065b690 03db
        add ebx, ebx
        gaussian_0065b692:
        //0065b692 03db
        add ebx, ebx
        gaussian_0065b694:
        //0065b694 03fb
        add edi, ebx
        gaussian_0065b696:
        //0065b696 8b9544ffffff
        mov edx, dword ptr [ebp - 0bch]
        gaussian_0065b69c:
        //0065b69c 8917
        mov dword ptr [edi], edx
        gaussian_0065b69e:
        //0065b69e 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b6a1:
        //0065b6a1 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065b6a4:
        //0065b6a4 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b6a7:
        //0065b6a7 43
        inc ebx
        gaussian_0065b6a8:
        //0065b6a8 895d84
        mov dword ptr [ebp - 07ch], ebx
        gaussian_0065b6ab:
        //0065b6ab c78540ffffff1f000000
        mov dword ptr [ebp - 0c0h], 01fh
        gaussian_0065b6b5:
        //0065b6b5 8d7301
        lea esi, [ebx + 1]
        gaussian_0065b6b8:
        //0065b6b8 3bf0
        cmp esi, eax
        gaussian_0065b6ba:
        //0065b6ba 7f1d
        jg gaussian_0065b6d9
        gaussian_0065b6bc:
        //0065b6bc 03db
        add ebx, ebx
        gaussian_0065b6be:
        //0065b6be 03db
        add ebx, ebx
        gaussian_0065b6c0:
        //0065b6c0 03fb
        add edi, ebx
        gaussian_0065b6c2:
        //0065b6c2 8b9540ffffff
        mov edx, dword ptr [ebp - 0c0h]
        gaussian_0065b6c8:
        //0065b6c8 8917
        mov dword ptr [edi], edx
        gaussian_0065b6ca:
        //0065b6ca 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b6cd:
        //0065b6cd 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065b6d0:
        //0065b6d0 46
        inc esi
        gaussian_0065b6d1:
        //0065b6d1 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b6d4:
        //0065b6d4 897584
        mov dword ptr [ebp - 07ch], esi
        gaussian_0065b6d7:
        //0065b6d7 eb66
        jmp gaussian_0065b73f
        gaussian_0065b6d9:
        //0065b6d9 7e1b
        jle gaussian_0065b6f6
        gaussian_0065b6db:
        //0065b6db 83c607
        add esi, 7
        gaussian_0065b6de:
        //0065b6de b801000080
        mov eax, 080000001h
        gaussian_0065b6e3:
        //0065b6e3 f7ee
        imul esi
        gaussian_0065b6e5:
        //0065b6e5 03d6
        add edx, esi
        gaussian_0065b6e7:
        //0065b6e7 c1fa02
        sar edx, 2
        gaussian_0065b6ea:
        //0065b6ea c1fe1f
        sar esi, 01fh
        gaussian_0065b6ed:
        //0065b6ed 2bd6
        sub edx, esi
        gaussian_0065b6ef:
        //0065b6ef 03d2
        add edx, edx
        gaussian_0065b6f1:
        //0065b6f1 03d2
        add edx, edx
        gaussian_0065b6f3:
        //0065b6f3 8d3412
        lea esi, [edx + edx]
        gaussian_0065b6f6:
        //0065b6f6 8b5d8c
        mov ebx, dword ptr [ebp - 074h]
        gaussian_0065b6f9:
        //0065b6f9 03f6
        add esi, esi
        gaussian_0065b6fb:
        //0065b6fb 03f6
        add esi, esi
        gaussian_0065b6fd:
        //0065b6fd 8b13
        mov edx, dword ptr [ebx]
        gaussian_0065b6ff:
        //0065b6ff 8bcb
        mov ecx, ebx
        gaussian_0065b701:
        //0065b701 56
        push esi
        gaussian_0065b702:
        //0065b702 57
        push edi
        gaussian_0065b703:
        //0065b703 ff5220
        call dword ptr [edx + 020h]
        gaussian_0065b706:
        //0065b706 8bf8
        mov edi, eax
        gaussian_0065b708:
        //0065b708 8b13
        mov edx, dword ptr [ebx]
        gaussian_0065b70a:
        //0065b70a 8bcb
        mov ecx, ebx
        gaussian_0065b70c:
        //0065b70c 57
        push edi
        gaussian_0065b70d:
        //0065b70d ff5208
        call dword ptr [edx + 8]
        gaussian_0065b710:
        //0065b710 85ff
        test edi, edi
        gaussian_0065b712:
        //0065b712 0f84b5030000
        je gaussian_0065bacd
        gaussian_0065b718:
        //0065b718 c1e802
        shr eax, 2
        gaussian_0065b71b:
        //0065b71b 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065b71e:
        //0065b71e 894580
        mov dword ptr [ebp - 080h], eax
        gaussian_0065b721:
        //0065b721 897d88
        mov dword ptr [ebp - 078h], edi
        gaussian_0065b724:
        //0065b724 03f6
        add esi, esi
        gaussian_0065b726:
        //0065b726 03f6
        add esi, esi
        gaussian_0065b728:
        //0065b728 03fe
        add edi, esi
        gaussian_0065b72a:
        //0065b72a 8b9540ffffff
        mov edx, dword ptr [ebp - 0c0h]
        gaussian_0065b730:
        //0065b730 8917
        mov dword ptr [edi], edx
        gaussian_0065b732:
        //0065b732 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b735:
        //0065b735 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065b738:
        //0065b738 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b73b:
        //0065b73b 46
        inc esi
        gaussian_0065b73c:
        //0065b73c 897584
        mov dword ptr [ebp - 07ch], esi
        gaussian_0065b73f:
        //0065b73f c7853cffffff00000000
        mov dword ptr [ebp - 0c4h], 0
        gaussian_0065b749:
        //0065b749 8d5e01
        lea ebx, [esi + 1]
        gaussian_0065b74c:
        //0065b74c 3bd8
        cmp ebx, eax
        gaussian_0065b74e:
        //0065b74e 7f1d
        jg gaussian_0065b76d
        gaussian_0065b750:
        //0065b750 03f6
        add esi, esi
        gaussian_0065b752:
        //0065b752 03f6
        add esi, esi
        gaussian_0065b754:
        //0065b754 03fe
        add edi, esi
        gaussian_0065b756:
        //0065b756 8b953cffffff
        mov edx, dword ptr [ebp - 0c4h]
        gaussian_0065b75c:
        //0065b75c 8917
        mov dword ptr [edi], edx
        gaussian_0065b75e:
        //0065b75e 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b761:
        //0065b761 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065b764:
        //0065b764 43
        inc ebx
        gaussian_0065b765:
        //0065b765 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b768:
        //0065b768 895d84
        mov dword ptr [ebp - 07ch], ebx
        gaussian_0065b76b:
        //0065b76b eb66
        jmp gaussian_0065b7d3
        gaussian_0065b76d:
        //0065b76d 7e1b
        jle gaussian_0065b78a
        gaussian_0065b76f:
        //0065b76f 83c307
        add ebx, 7
        gaussian_0065b772:
        //0065b772 b801000080
        mov eax, 080000001h
        gaussian_0065b777:
        //0065b777 f7eb
        imul ebx
        gaussian_0065b779:
        //0065b779 03d3
        add edx, ebx
        gaussian_0065b77b:
        //0065b77b c1fa02
        sar edx, 2
        gaussian_0065b77e:
        //0065b77e c1fb1f
        sar ebx, 01fh
        gaussian_0065b781:
        //0065b781 2bd3
        sub edx, ebx
        gaussian_0065b783:
        //0065b783 03d2
        add edx, edx
        gaussian_0065b785:
        //0065b785 03d2
        add edx, edx
        gaussian_0065b787:
        //0065b787 8d1c12
        lea ebx, [edx + edx]
        gaussian_0065b78a:
        //0065b78a 8b758c
        mov esi, dword ptr [ebp - 074h]
        gaussian_0065b78d:
        //0065b78d 03db
        add ebx, ebx
        gaussian_0065b78f:
        //0065b78f 03db
        add ebx, ebx
        gaussian_0065b791:
        //0065b791 8b16
        mov edx, dword ptr [esi]
        gaussian_0065b793:
        //0065b793 8bce
        mov ecx, esi
        gaussian_0065b795:
        //0065b795 53
        push ebx
        gaussian_0065b796:
        //0065b796 57
        push edi
        gaussian_0065b797:
        //0065b797 ff5220
        call dword ptr [edx + 020h]
        gaussian_0065b79a:
        //0065b79a 8bf8
        mov edi, eax
        gaussian_0065b79c:
        //0065b79c 8b16
        mov edx, dword ptr [esi]
        gaussian_0065b79e:
        //0065b79e 8bce
        mov ecx, esi
        gaussian_0065b7a0:
        //0065b7a0 57
        push edi
        gaussian_0065b7a1:
        //0065b7a1 ff5208
        call dword ptr [edx + 8]
        gaussian_0065b7a4:
        //0065b7a4 85ff
        test edi, edi
        gaussian_0065b7a6:
        //0065b7a6 0f84f1020000
        je gaussian_0065ba9d
        gaussian_0065b7ac:
        //0065b7ac c1e802
        shr eax, 2
        gaussian_0065b7af:
        //0065b7af 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065b7b2:
        //0065b7b2 894580
        mov dword ptr [ebp - 080h], eax
        gaussian_0065b7b5:
        //0065b7b5 897d88
        mov dword ptr [ebp - 078h], edi
        gaussian_0065b7b8:
        //0065b7b8 03db
        add ebx, ebx
        gaussian_0065b7ba:
        //0065b7ba 03db
        add ebx, ebx
        gaussian_0065b7bc:
        //0065b7bc 03fb
        add edi, ebx
        gaussian_0065b7be:
        //0065b7be 8b953cffffff
        mov edx, dword ptr [ebp - 0c4h]
        gaussian_0065b7c4:
        //0065b7c4 8917
        mov dword ptr [edi], edx
        gaussian_0065b7c6:
        //0065b7c6 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b7c9:
        //0065b7c9 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065b7cc:
        //0065b7cc 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b7cf:
        //0065b7cf 43
        inc ebx
        gaussian_0065b7d0:
        //0065b7d0 895d84
        mov dword ptr [ebp - 07ch], ebx
        gaussian_0065b7d3:
        //0065b7d3 c78538ffffff1e000000
        mov dword ptr [ebp - 0c8h], 01eh
        gaussian_0065b7dd:
        //0065b7dd 8d7301
        lea esi, [ebx + 1]
        gaussian_0065b7e0:
        //0065b7e0 3bf0
        cmp esi, eax
        gaussian_0065b7e2:
        //0065b7e2 7f1d
        jg gaussian_0065b801
        gaussian_0065b7e4:
        //0065b7e4 03db
        add ebx, ebx
        gaussian_0065b7e6:
        //0065b7e6 03db
        add ebx, ebx
        gaussian_0065b7e8:
        //0065b7e8 03fb
        add edi, ebx
        gaussian_0065b7ea:
        //0065b7ea 8b9538ffffff
        mov edx, dword ptr [ebp - 0c8h]
        gaussian_0065b7f0:
        //0065b7f0 8917
        mov dword ptr [edi], edx
        gaussian_0065b7f2:
        //0065b7f2 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b7f5:
        //0065b7f5 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065b7f8:
        //0065b7f8 46
        inc esi
        gaussian_0065b7f9:
        //0065b7f9 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b7fc:
        //0065b7fc 897584
        mov dword ptr [ebp - 07ch], esi
        gaussian_0065b7ff:
        //0065b7ff eb66
        jmp gaussian_0065b867
        gaussian_0065b801:
        //0065b801 7e1b
        jle gaussian_0065b81e
        gaussian_0065b803:
        //0065b803 83c607
        add esi, 7
        gaussian_0065b806:
        //0065b806 b801000080
        mov eax, 080000001h
        gaussian_0065b80b:
        //0065b80b f7ee
        imul esi
        gaussian_0065b80d:
        //0065b80d 03d6
        add edx, esi
        gaussian_0065b80f:
        //0065b80f c1fa02
        sar edx, 2
        gaussian_0065b812:
        //0065b812 c1fe1f
        sar esi, 01fh
        gaussian_0065b815:
        //0065b815 2bd6
        sub edx, esi
        gaussian_0065b817:
        //0065b817 03d2
        add edx, edx
        gaussian_0065b819:
        //0065b819 03d2
        add edx, edx
        gaussian_0065b81b:
        //0065b81b 8d3412
        lea esi, [edx + edx]
        gaussian_0065b81e:
        //0065b81e 8b5d8c
        mov ebx, dword ptr [ebp - 074h]
        gaussian_0065b821:
        //0065b821 03f6
        add esi, esi
        gaussian_0065b823:
        //0065b823 03f6
        add esi, esi
        gaussian_0065b825:
        //0065b825 8b13
        mov edx, dword ptr [ebx]
        gaussian_0065b827:
        //0065b827 8bcb
        mov ecx, ebx
        gaussian_0065b829:
        //0065b829 56
        push esi
        gaussian_0065b82a:
        //0065b82a 57
        push edi
        gaussian_0065b82b:
        //0065b82b ff5220
        call dword ptr [edx + 020h]
        gaussian_0065b82e:
        //0065b82e 8bf8
        mov edi, eax
        gaussian_0065b830:
        //0065b830 8b13
        mov edx, dword ptr [ebx]
        gaussian_0065b832:
        //0065b832 8bcb
        mov ecx, ebx
        gaussian_0065b834:
        //0065b834 57
        push edi
        gaussian_0065b835:
        //0065b835 ff5208
        call dword ptr [edx + 8]
        gaussian_0065b838:
        //0065b838 85ff
        test edi, edi
        gaussian_0065b83a:
        //0065b83a 0f842d020000
        je gaussian_0065ba6d
        gaussian_0065b840:
        //0065b840 c1e802
        shr eax, 2
        gaussian_0065b843:
        //0065b843 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065b846:
        //0065b846 894580
        mov dword ptr [ebp - 080h], eax
        gaussian_0065b849:
        //0065b849 897d88
        mov dword ptr [ebp - 078h], edi
        gaussian_0065b84c:
        //0065b84c 03f6
        add esi, esi
        gaussian_0065b84e:
        //0065b84e 03f6
        add esi, esi
        gaussian_0065b850:
        //0065b850 03fe
        add edi, esi
        gaussian_0065b852:
        //0065b852 8b9538ffffff
        mov edx, dword ptr [ebp - 0c8h]
        gaussian_0065b858:
        //0065b858 8917
        mov dword ptr [edi], edx
        gaussian_0065b85a:
        //0065b85a 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b85d:
        //0065b85d 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065b860:
        //0065b860 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b863:
        //0065b863 46
        inc esi
        gaussian_0065b864:
        //0065b864 897584
        mov dword ptr [ebp - 07ch], esi
        gaussian_0065b867:
        //0065b867 8b8d7cffffff
        mov ecx, dword ptr [ebp - 084h]
        gaussian_0065b86d:
        //0065b86d 83c102
        add ecx, 2
        gaussian_0065b870:
        //0065b870 8d5e01
        lea ebx, [esi + 1]
        gaussian_0065b873:
        //0065b873 898d34ffffff
        mov dword ptr [ebp - 0cch], ecx
        gaussian_0065b879:
        //0065b879 3bd8
        cmp ebx, eax
        gaussian_0065b87b:
        //0065b87b 7f23
        jg gaussian_0065b8a0
        gaussian_0065b87d:
        //0065b87d 03f6
        add esi, esi
        gaussian_0065b87f:
        //0065b87f 03f6
        add esi, esi
        gaussian_0065b881:
        //0065b881 03fe
        add edi, esi
        gaussian_0065b883:
        //0065b883 8b9534ffffff
        mov edx, dword ptr [ebp - 0cch]
        gaussian_0065b889:
        //0065b889 8917
        mov dword ptr [edi], edx
        gaussian_0065b88b:
        //0065b88b 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b88e:
        //0065b88e 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065b891:
        //0065b891 43
        inc ebx
        gaussian_0065b892:
        //0065b892 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b895:
        //0065b895 8b8d7cffffff
        mov ecx, dword ptr [ebp - 084h]
        gaussian_0065b89b:
        //0065b89b 895d84
        mov dword ptr [ebp - 07ch], ebx
        gaussian_0065b89e:
        //0065b89e eb6c
        jmp gaussian_0065b90c
        gaussian_0065b8a0:
        //0065b8a0 7e1b
        jle gaussian_0065b8bd
        gaussian_0065b8a2:
        //0065b8a2 83c307
        add ebx, 7
        gaussian_0065b8a5:
        //0065b8a5 b801000080
        mov eax, 080000001h
        gaussian_0065b8aa:
        //0065b8aa f7eb
        imul ebx
        gaussian_0065b8ac:
        //0065b8ac 03d3
        add edx, ebx
        gaussian_0065b8ae:
        //0065b8ae c1fa02
        sar edx, 2
        gaussian_0065b8b1:
        //0065b8b1 c1fb1f
        sar ebx, 01fh
        gaussian_0065b8b4:
        //0065b8b4 2bd3
        sub edx, ebx
        gaussian_0065b8b6:
        //0065b8b6 03d2
        add edx, edx
        gaussian_0065b8b8:
        //0065b8b8 03d2
        add edx, edx
        gaussian_0065b8ba:
        //0065b8ba 8d1c12
        lea ebx, [edx + edx]
        gaussian_0065b8bd:
        //0065b8bd 8b758c
        mov esi, dword ptr [ebp - 074h]
        gaussian_0065b8c0:
        //0065b8c0 03db
        add ebx, ebx
        gaussian_0065b8c2:
        //0065b8c2 03db
        add ebx, ebx
        gaussian_0065b8c4:
        //0065b8c4 8b16
        mov edx, dword ptr [esi]
        gaussian_0065b8c6:
        //0065b8c6 8bce
        mov ecx, esi
        gaussian_0065b8c8:
        //0065b8c8 53
        push ebx
        gaussian_0065b8c9:
        //0065b8c9 57
        push edi
        gaussian_0065b8ca:
        //0065b8ca ff5220
        call dword ptr [edx + 020h]
        gaussian_0065b8cd:
        //0065b8cd 8bf8
        mov edi, eax
        gaussian_0065b8cf:
        //0065b8cf 8b16
        mov edx, dword ptr [esi]
        gaussian_0065b8d1:
        //0065b8d1 8bce
        mov ecx, esi
        gaussian_0065b8d3:
        //0065b8d3 57
        push edi
        gaussian_0065b8d4:
        //0065b8d4 ff5208
        call dword ptr [edx + 8]
        gaussian_0065b8d7:
        //0065b8d7 85ff
        test edi, edi
        gaussian_0065b8d9:
        //0065b8d9 0f8458010000
        je gaussian_0065ba37
        gaussian_0065b8df:
        //0065b8df c1e802
        shr eax, 2
        gaussian_0065b8e2:
        //0065b8e2 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065b8e5:
        //0065b8e5 894580
        mov dword ptr [ebp - 080h], eax
        gaussian_0065b8e8:
        //0065b8e8 897d88
        mov dword ptr [ebp - 078h], edi
        gaussian_0065b8eb:
        //0065b8eb 03db
        add ebx, ebx
        gaussian_0065b8ed:
        //0065b8ed 03db
        add ebx, ebx
        gaussian_0065b8ef:
        //0065b8ef 03fb
        add edi, ebx
        gaussian_0065b8f1:
        //0065b8f1 8b9534ffffff
        mov edx, dword ptr [ebp - 0cch]
        gaussian_0065b8f7:
        //0065b8f7 8917
        mov dword ptr [edi], edx
        gaussian_0065b8f9:
        //0065b8f9 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b8fc:
        //0065b8fc 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065b8ff:
        //0065b8ff 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065b902:
        //0065b902 43
        inc ebx
        gaussian_0065b903:
        //0065b903 8b8d7cffffff
        mov ecx, dword ptr [ebp - 084h]
        gaussian_0065b909:
        //0065b909 895d84
        mov dword ptr [ebp - 07ch], ebx
        gaussian_0065b90c:
        //0065b90c 41
        inc ecx
        gaussian_0065b90d:
        //0065b90d 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        gaussian_0065b910:
        //0065b910 3b4a04
        cmp ecx, dword ptr [edx + 4]
        gaussian_0065b913:
        //0065b913 898d7cffffff
        mov dword ptr [ebp - 084h], ecx
        gaussian_0065b919:
        //0065b919 0f8c99faffff
        jl gaussian_0065b3b8
        gaussian_0065b91f:
        //0065b91f c78530ffffff03000000
        mov dword ptr [ebp - 0d0h], 3
        gaussian_0065b929:
        //0065b929 8d7301
        lea esi, [ebx + 1]
        gaussian_0065b92c:
        //0065b92c 3bf0
        cmp esi, eax
        gaussian_0065b92e:
        //0065b92e 7f1a
        jg gaussian_0065b94a
        gaussian_0065b930:
        //0065b930 03db
        add ebx, ebx
        gaussian_0065b932:
        //0065b932 03db
        add ebx, ebx
        gaussian_0065b934:
        //0065b934 03fb
        add edi, ebx
        gaussian_0065b936:
        //0065b936 8b9530ffffff
        mov edx, dword ptr [ebp - 0d0h]
        gaussian_0065b93c:
        //0065b93c 8917
        mov dword ptr [edi], edx
        gaussian_0065b93e:
        //0065b93e 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b941:
        //0065b941 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065b944:
        //0065b944 46
        inc esi
        gaussian_0065b945:
        //0065b945 897584
        mov dword ptr [ebp - 07ch], esi
        gaussian_0065b948:
        //0065b948 eb63
        jmp gaussian_0065b9ad
        gaussian_0065b94a:
        //0065b94a 7e1b
        jle gaussian_0065b967
        gaussian_0065b94c:
        //0065b94c 83c607
        add esi, 7
        gaussian_0065b94f:
        //0065b94f b801000080
        mov eax, 080000001h
        gaussian_0065b954:
        //0065b954 f7ee
        imul esi
        gaussian_0065b956:
        //0065b956 03d6
        add edx, esi
        gaussian_0065b958:
        //0065b958 c1fa02
        sar edx, 2
        gaussian_0065b95b:
        //0065b95b c1fe1f
        sar esi, 01fh
        gaussian_0065b95e:
        //0065b95e 2bd6
        sub edx, esi
        gaussian_0065b960:
        //0065b960 03d2
        add edx, edx
        gaussian_0065b962:
        //0065b962 03d2
        add edx, edx
        gaussian_0065b964:
        //0065b964 8d3412
        lea esi, [edx + edx]
        gaussian_0065b967:
        //0065b967 8b5d8c
        mov ebx, dword ptr [ebp - 074h]
        gaussian_0065b96a:
        //0065b96a 03f6
        add esi, esi
        gaussian_0065b96c:
        //0065b96c 03f6
        add esi, esi
        gaussian_0065b96e:
        //0065b96e 8b13
        mov edx, dword ptr [ebx]
        gaussian_0065b970:
        //0065b970 8bcb
        mov ecx, ebx
        gaussian_0065b972:
        //0065b972 56
        push esi
        gaussian_0065b973:
        //0065b973 57
        push edi
        gaussian_0065b974:
        //0065b974 ff5220
        call dword ptr [edx + 020h]
        gaussian_0065b977:
        //0065b977 8bf8
        mov edi, eax
        gaussian_0065b979:
        //0065b979 8b13
        mov edx, dword ptr [ebx]
        gaussian_0065b97b:
        //0065b97b 8bcb
        mov ecx, ebx
        gaussian_0065b97d:
        //0065b97d 57
        push edi
        gaussian_0065b97e:
        //0065b97e ff5208
        call dword ptr [edx + 8]
        gaussian_0065b981:
        //0065b981 85ff
        test edi, edi
        gaussian_0065b983:
        //0065b983 0f8481000000
        je gaussian_0065ba0a
        gaussian_0065b989:
        //0065b989 c1e802
        shr eax, 2
        gaussian_0065b98c:
        //0065b98c 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065b98f:
        //0065b98f 894580
        mov dword ptr [ebp - 080h], eax
        gaussian_0065b992:
        //0065b992 897d88
        mov dword ptr [ebp - 078h], edi
        gaussian_0065b995:
        //0065b995 03f6
        add esi, esi
        gaussian_0065b997:
        //0065b997 03f6
        add esi, esi
        gaussian_0065b999:
        //0065b999 03fe
        add edi, esi
        gaussian_0065b99b:
        //0065b99b 8b9530ffffff
        mov edx, dword ptr [ebp - 0d0h]
        gaussian_0065b9a1:
        //0065b9a1 8917
        mov dword ptr [edi], edx
        gaussian_0065b9a3:
        //0065b9a3 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065b9a6:
        //0065b9a6 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065b9a9:
        //0065b9a9 46
        inc esi
        gaussian_0065b9aa:
        //0065b9aa 897584
        mov dword ptr [ebp - 07ch], esi
        gaussian_0065b9ad:
        //0065b9ad 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065b9b3:
        //0065b9b3 8b11
        mov edx, dword ptr [ecx]
        gaussian_0065b9b5:
        //0065b9b5 56
        push esi
        gaussian_0065b9b6:
        //0065b9b6 57
        push edi
        gaussian_0065b9b7:
        //0065b9b7 ff9250020000
        call dword ptr [edx + 0250h]
        gaussian_0065b9bd:
        //0065b9bd 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        gaussian_0065b9c0:
        //0065b9c0 894218
        mov dword ptr [edx + 018h], eax
        gaussian_0065b9c3:
        //0065b9c3 c745fc00000000
        mov dword ptr [ebp - 4], 0
        gaussian_0065b9ca:
        //0065b9ca 8b4588
        mov eax, dword ptr [ebp - 078h]
        gaussian_0065b9cd:
        //0065b9cd 85c0
        test eax, eax
        gaussian_0065b9cf:
        //0065b9cf 7409
        je gaussian_0065b9da
        gaussian_0065b9d1:
        //0065b9d1 8b4d8c
        mov ecx, dword ptr [ebp - 074h]
        gaussian_0065b9d4:
        //0065b9d4 8b11
        mov edx, dword ptr [ecx]
        gaussian_0065b9d6:
        //0065b9d6 50
        push eax
        gaussian_0065b9d7:
        //0065b9d7 ff5224
        call dword ptr [edx + 024h]
        gaussian_0065b9da:
        //0065b9da c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        gaussian_0065b9e1:
        //0065b9e1 8b45c8
        mov eax, dword ptr [ebp - 038h]
        gaussian_0065b9e4:
        //0065b9e4 85c0
        test eax, eax
        gaussian_0065b9e6:
        //0065b9e6 7409
        je gaussian_0065b9f1
        gaussian_0065b9e8:
        //0065b9e8 8b4dcc
        mov ecx, dword ptr [ebp - 034h]
        gaussian_0065b9eb:
        //0065b9eb 8b11
        mov edx, dword ptr [ecx]
        gaussian_0065b9ed:
        //0065b9ed 50
        push eax
        gaussian_0065b9ee:
        //0065b9ee ff5224
        call dword ptr [edx + 024h]
        gaussian_0065b9f1:
        //0065b9f1 8b7dd0
        mov edi, dword ptr [ebp - 030h]
        gaussian_0065b9f4:
        //0065b9f4 8b75d4
        mov esi, dword ptr [ebp - 02ch]
        gaussian_0065b9f7:
        //0065b9f7 8b5dd8
        mov ebx, dword ptr [ebp - 028h]
        gaussian_0065b9fa:
        //0065b9fa 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        gaussian_0065b9fd:
        //0065b9fd 64890d00000000
        mov dword ptr fs:[0], ecx
        gaussian_0065ba04:
        //0065ba04 8be5
        mov esp, ebp
        gaussian_0065ba06:
        //0065ba06 5d
        pop ebp
        gaussian_0065ba07:
        //0065ba07 c20400
        ret 4
        gaussian_0065ba0a:
        //0065ba0a 8d5d84
        lea ebx, [ebp - 07ch]
        gaussian_0065ba0d:
        //0065ba0d 8d8530ffffff
        lea eax, [ebp - 0d0h]
        gaussian_0065ba13:
        //0065ba13 8d4d88
        lea ecx, [ebp - 078h]
        gaussian_0065ba16:
        //0065ba16 6a08
        push 8
        gaussian_0065ba18:
        //0065ba18 8d5580
        lea edx, [ebp - 080h]
        gaussian_0065ba1b:
        //0065ba1b 50
        push eax
        gaussian_0065ba1c:
        //0065ba1c 6a04
        push 4
        gaussian_0065ba1e:
        //0065ba1e 6a01
        push 1
        gaussian_0065ba20:
        //0065ba20 ff7584
        push dword ptr [ebp - 07ch]
        gaussian_0065ba23:
        //0065ba23 ff758c
        push dword ptr [ebp - 074h]
        gaussian_0065ba26:
        //0065ba26 53
        push ebx
        gaussian_0065ba27:
        //0065ba27 e844b31300
        call insertArray
        gaussian_0065ba2c:
        //0065ba2c 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065ba2f:
        //0065ba2f 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065ba32:
        //0065ba32 e976ffffff
        jmp gaussian_0065b9ad
        gaussian_0065ba37:
        //0065ba37 8d5d84
        lea ebx, [ebp - 07ch]
        gaussian_0065ba3a:
        //0065ba3a 8d8534ffffff
        lea eax, [ebp - 0cch]
        gaussian_0065ba40:
        //0065ba40 8d4d88
        lea ecx, [ebp - 078h]
        gaussian_0065ba43:
        //0065ba43 6a08
        push 8
        gaussian_0065ba45:
        //0065ba45 8d5580
        lea edx, [ebp - 080h]
        gaussian_0065ba48:
        //0065ba48 50
        push eax
        gaussian_0065ba49:
        //0065ba49 6a04
        push 4
        gaussian_0065ba4b:
        //0065ba4b 6a01
        push 1
        gaussian_0065ba4d:
        //0065ba4d ff7584
        push dword ptr [ebp - 07ch]
        gaussian_0065ba50:
        //0065ba50 ff758c
        push dword ptr [ebp - 074h]
        gaussian_0065ba53:
        //0065ba53 53
        push ebx
        gaussian_0065ba54:
        //0065ba54 e817b31300
        call insertArray
        gaussian_0065ba59:
        //0065ba59 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065ba5c:
        //0065ba5c 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065ba5f:
        //0065ba5f 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065ba62:
        //0065ba62 8b8d7cffffff
        mov ecx, dword ptr [ebp - 084h]
        gaussian_0065ba68:
        //0065ba68 e99ffeffff
        jmp gaussian_0065b90c
        gaussian_0065ba6d:
        //0065ba6d 8d5d84
        lea ebx, [ebp - 07ch]
        gaussian_0065ba70:
        //0065ba70 8d8538ffffff
        lea eax, [ebp - 0c8h]
        gaussian_0065ba76:
        //0065ba76 8d4d88
        lea ecx, [ebp - 078h]
        gaussian_0065ba79:
        //0065ba79 6a08
        push 8
        gaussian_0065ba7b:
        //0065ba7b 8d5580
        lea edx, [ebp - 080h]
        gaussian_0065ba7e:
        //0065ba7e 50
        push eax
        gaussian_0065ba7f:
        //0065ba7f 6a04
        push 4
        gaussian_0065ba81:
        //0065ba81 6a01
        push 1
        gaussian_0065ba83:
        //0065ba83 ff7584
        push dword ptr [ebp - 07ch]
        gaussian_0065ba86:
        //0065ba86 ff758c
        push dword ptr [ebp - 074h]
        gaussian_0065ba89:
        //0065ba89 53
        push ebx
        gaussian_0065ba8a:
        //0065ba8a e8e1b21300
        call insertArray
        gaussian_0065ba8f:
        //0065ba8f 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065ba92:
        //0065ba92 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065ba95:
        //0065ba95 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065ba98:
        //0065ba98 e9cafdffff
        jmp gaussian_0065b867
        gaussian_0065ba9d:
        //0065ba9d 8d5d84
        lea ebx, [ebp - 07ch]
        gaussian_0065baa0:
        //0065baa0 8d853cffffff
        lea eax, [ebp - 0c4h]
        gaussian_0065baa6:
        //0065baa6 8d4d88
        lea ecx, [ebp - 078h]
        gaussian_0065baa9:
        //0065baa9 6a08
        push 8
        gaussian_0065baab:
        //0065baab 8d5580
        lea edx, [ebp - 080h]
        gaussian_0065baae:
        //0065baae 50
        push eax
        gaussian_0065baaf:
        //0065baaf 6a04
        push 4
        gaussian_0065bab1:
        //0065bab1 6a01
        push 1
        gaussian_0065bab3:
        //0065bab3 ff7584
        push dword ptr [ebp - 07ch]
        gaussian_0065bab6:
        //0065bab6 ff758c
        push dword ptr [ebp - 074h]
        gaussian_0065bab9:
        //0065bab9 53
        push ebx
        gaussian_0065baba:
        //0065baba e8b1b21300
        call insertArray
        gaussian_0065babf:
        //0065babf 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065bac2:
        //0065bac2 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065bac5:
        //0065bac5 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065bac8:
        //0065bac8 e906fdffff
        jmp gaussian_0065b7d3
        gaussian_0065bacd:
        //0065bacd 8d5d84
        lea ebx, [ebp - 07ch]
        gaussian_0065bad0:
        //0065bad0 8d8540ffffff
        lea eax, [ebp - 0c0h]
        gaussian_0065bad6:
        //0065bad6 8d4d88
        lea ecx, [ebp - 078h]
        gaussian_0065bad9:
        //0065bad9 6a08
        push 8
        gaussian_0065badb:
        //0065badb 8d5580
        lea edx, [ebp - 080h]
        gaussian_0065bade:
        //0065bade 50
        push eax
        gaussian_0065badf:
        //0065badf 6a04
        push 4
        gaussian_0065bae1:
        //0065bae1 6a01
        push 1
        gaussian_0065bae3:
        //0065bae3 ff7584
        push dword ptr [ebp - 07ch]
        gaussian_0065bae6:
        //0065bae6 ff758c
        push dword ptr [ebp - 074h]
        gaussian_0065bae9:
        //0065bae9 53
        push ebx
        gaussian_0065baea:
        //0065baea e881b21300
        call insertArray
        gaussian_0065baef:
        //0065baef 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065baf2:
        //0065baf2 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065baf5:
        //0065baf5 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065baf8:
        //0065baf8 e942fcffff
        jmp gaussian_0065b73f
        gaussian_0065bafd:
        //0065bafd 8d5d84
        lea ebx, [ebp - 07ch]
        gaussian_0065bb00:
        //0065bb00 8d8544ffffff
        lea eax, [ebp - 0bch]
        gaussian_0065bb06:
        //0065bb06 8d4d88
        lea ecx, [ebp - 078h]
        gaussian_0065bb09:
        //0065bb09 6a08
        push 8
        gaussian_0065bb0b:
        //0065bb0b 8d5580
        lea edx, [ebp - 080h]
        gaussian_0065bb0e:
        //0065bb0e 50
        push eax
        gaussian_0065bb0f:
        //0065bb0f 6a04
        push 4
        gaussian_0065bb11:
        //0065bb11 6a01
        push 1
        gaussian_0065bb13:
        //0065bb13 ff7584
        push dword ptr [ebp - 07ch]
        gaussian_0065bb16:
        //0065bb16 ff758c
        push dword ptr [ebp - 074h]
        gaussian_0065bb19:
        //0065bb19 53
        push ebx
        gaussian_0065bb1a:
        //0065bb1a e851b21300
        call insertArray
        gaussian_0065bb1f:
        //0065bb1f 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065bb22:
        //0065bb22 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065bb25:
        //0065bb25 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065bb28:
        //0065bb28 e97efbffff
        jmp gaussian_0065b6ab
        gaussian_0065bb2d:
        //0065bb2d 8d5d84
        lea ebx, [ebp - 07ch]
        gaussian_0065bb30:
        //0065bb30 8d8548ffffff
        lea eax, [ebp - 0b8h]
        gaussian_0065bb36:
        //0065bb36 8d4d88
        lea ecx, [ebp - 078h]
        gaussian_0065bb39:
        //0065bb39 6a08
        push 8
        gaussian_0065bb3b:
        //0065bb3b 8d5580
        lea edx, [ebp - 080h]
        gaussian_0065bb3e:
        //0065bb3e 50
        push eax
        gaussian_0065bb3f:
        //0065bb3f 6a04
        push 4
        gaussian_0065bb41:
        //0065bb41 6a01
        push 1
        gaussian_0065bb43:
        //0065bb43 ff7584
        push dword ptr [ebp - 07ch]
        gaussian_0065bb46:
        //0065bb46 ff758c
        push dword ptr [ebp - 074h]
        gaussian_0065bb49:
        //0065bb49 53
        push ebx
        gaussian_0065bb4a:
        //0065bb4a e821b21300
        call insertArray
        gaussian_0065bb4f:
        //0065bb4f 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065bb52:
        //0065bb52 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065bb55:
        //0065bb55 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065bb58:
        //0065bb58 e9bafaffff
        jmp gaussian_0065b617
        gaussian_0065bb5d:
        //0065bb5d 8d5d84
        lea ebx, [ebp - 07ch]
        gaussian_0065bb60:
        //0065bb60 8d857cffffff
        lea eax, [ebp - 084h]
        gaussian_0065bb66:
        //0065bb66 8d4d88
        lea ecx, [ebp - 078h]
        gaussian_0065bb69:
        //0065bb69 6a08
        push 8
        gaussian_0065bb6b:
        //0065bb6b 8d5580
        lea edx, [ebp - 080h]
        gaussian_0065bb6e:
        //0065bb6e 50
        push eax
        gaussian_0065bb6f:
        //0065bb6f 6a04
        push 4
        gaussian_0065bb71:
        //0065bb71 6a01
        push 1
        gaussian_0065bb73:
        //0065bb73 ff7584
        push dword ptr [ebp - 07ch]
        gaussian_0065bb76:
        //0065bb76 ff758c
        push dword ptr [ebp - 074h]
        gaussian_0065bb79:
        //0065bb79 53
        push ebx
        gaussian_0065bb7a:
        //0065bb7a e8f1b11300
        call insertArray
        gaussian_0065bb7f:
        //0065bb7f 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065bb82:
        //0065bb82 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065bb85:
        //0065bb85 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065bb88:
        //0065bb88 e9f6f9ffff
        jmp gaussian_0065b583
        gaussian_0065bb8d:
        //0065bb8d 8d5d84
        lea ebx, [ebp - 07ch]
        gaussian_0065bb90:
        //0065bb90 8d854cffffff
        lea eax, [ebp - 0b4h]
        gaussian_0065bb96:
        //0065bb96 8d4d88
        lea ecx, [ebp - 078h]
        gaussian_0065bb99:
        //0065bb99 6a08
        push 8
        gaussian_0065bb9b:
        //0065bb9b 8d5580
        lea edx, [ebp - 080h]
        gaussian_0065bb9e:
        //0065bb9e 50
        push eax
        gaussian_0065bb9f:
        //0065bb9f 6a04
        push 4
        gaussian_0065bba1:
        //0065bba1 6a01
        push 1
        gaussian_0065bba3:
        //0065bba3 ff7584
        push dword ptr [ebp - 07ch]
        gaussian_0065bba6:
        //0065bba6 ff758c
        push dword ptr [ebp - 074h]
        gaussian_0065bba9:
        //0065bba9 53
        push ebx
        gaussian_0065bbaa:
        //0065bbaa e8c1b11300
        call insertArray
        gaussian_0065bbaf:
        //0065bbaf 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065bbb2:
        //0065bbb2 8b5584
        mov edx, dword ptr [ebp - 07ch]
        gaussian_0065bbb5:
        //0065bbb5 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065bbb8:
        //0065bbb8 8955ec
        mov dword ptr [ebp - 014h], edx
        gaussian_0065bbbb:
        //0065bbbb e939f9ffff
        jmp gaussian_0065b4f9
        gaussian_0065bbc0:
        //0065bbc0 8d5d84
        lea ebx, [ebp - 07ch]
        gaussian_0065bbc3:
        //0065bbc3 8d8550ffffff
        lea eax, [ebp - 0b0h]
        gaussian_0065bbc9:
        //0065bbc9 8d4d88
        lea ecx, [ebp - 078h]
        gaussian_0065bbcc:
        //0065bbcc 6a08
        push 8
        gaussian_0065bbce:
        //0065bbce 8d5580
        lea edx, [ebp - 080h]
        gaussian_0065bbd1:
        //0065bbd1 50
        push eax
        gaussian_0065bbd2:
        //0065bbd2 6a04
        push 4
        gaussian_0065bbd4:
        //0065bbd4 6a01
        push 1
        gaussian_0065bbd6:
        //0065bbd6 ff7584
        push dword ptr [ebp - 07ch]
        gaussian_0065bbd9:
        //0065bbd9 ff758c
        push dword ptr [ebp - 074h]
        gaussian_0065bbdc:
        //0065bbdc 53
        push ebx
        gaussian_0065bbdd:
        //0065bbdd e88eb11300
        call insertArray
        gaussian_0065bbe2:
        //0065bbe2 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065bbe5:
        //0065bbe5 8b7584
        mov esi, dword ptr [ebp - 07ch]
        gaussian_0065bbe8:
        //0065bbe8 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065bbeb:
        //0065bbeb e95cf8ffff
        jmp gaussian_0065b44c
        gaussian_0065bbf0:
        //0065bbf0 8d4584
        lea eax, [ebp - 07ch]
        gaussian_0065bbf3:
        //0065bbf3 8d4d88
        lea ecx, [ebp - 078h]
        gaussian_0065bbf6:
        //0065bbf6 8d5580
        lea edx, [ebp - 080h]
        gaussian_0065bbf9:
        //0065bbf9 6a08
        push 8
        gaussian_0065bbfb:
        //0065bbfb 68a0b69200
        push offset gaussianTemplate0092b6a0
        gaussian_0065bc00:
        //0065bc00 6a04
        push 4
        gaussian_0065bc02:
        //0065bc02 6a34
        push 034h
        gaussian_0065bc04:
        //0065bc04 ff7584
        push dword ptr [ebp - 07ch]
        gaussian_0065bc07:
        //0065bc07 ff758c
        push dword ptr [ebp - 074h]
        gaussian_0065bc0a:
        //0065bc0a 50
        push eax
        gaussian_0065bc0b:
        //0065bc0b e860b11300
        call insertArray
        gaussian_0065bc10:
        //0065bc10 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065bc13:
        //0065bc13 8b5d84
        mov ebx, dword ptr [ebp - 07ch]
        gaussian_0065bc16:
        //0065bc16 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065bc19:
        //0065bc19 e983f7ffff
        jmp gaussian_0065b3a1
        gaussian_0065bc1e:
        //0065bc1e 8b7d88
        mov edi, dword ptr [ebp - 078h]
        gaussian_0065bc21:
        //0065bc21 8b4d84
        mov ecx, dword ptr [ebp - 07ch]
        gaussian_0065bc24:
        //0065bc24 8b4580
        mov eax, dword ptr [ebp - 080h]
        gaussian_0065bc27:
        //0065bc27 e9bff6ffff
        jmp gaussian_0065b2eb
        gaussian_0065bc2c:
        //0065bc2c b9d8459f00
        mov ecx, offset gaussianText009f45d8
        gaussian_0065bc31:
        //0065bc31 baa6000000
        mov edx, 0a6h
        gaussian_0065bc36:
        //0065bc36 e821891300
        call gaussianDiagnosticContext
        gaussian_0065bc3b:
        //0065bc3b 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065bc41:
        //0065bc41 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065bc43:
        //0065bc43 ff5010
        call dword ptr [eax + 010h]
        gaussian_0065bc46:
        //0065bc46 50
        push eax
        gaussian_0065bc47:
        //0065bc47 68b8e09b00
        push offset gaussianText009be0b8
        gaussian_0065bc4c:
        //0065bc4c e84b861300
        call gaussianDiagnosticFatal
        gaussian_0065bc51:
        //0065bc51 83c408
        add esp, 8
        gaussian_0065bc54:
        //0065bc54 e950f5ffff
        jmp gaussian_0065b1a9
        gaussian_0065bc59:
        //0065bc59 b9d8459f00
        mov ecx, offset gaussianText009f45d8
        gaussian_0065bc5e:
        //0065bc5e ba8d000000
        mov edx, 08dh
        gaussian_0065bc63:
        //0065bc63 e8f4881300
        call gaussianDiagnosticContext
        gaussian_0065bc68:
        //0065bc68 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065bc6e:
        //0065bc6e 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065bc70:
        //0065bc70 ff5010
        call dword ptr [eax + 010h]
        gaussian_0065bc73:
        //0065bc73 50
        push eax
        gaussian_0065bc74:
        //0065bc74 68b8e09b00
        push offset gaussianText009be0b8
        gaussian_0065bc79:
        //0065bc79 e81e861300
        call gaussianDiagnosticFatal
        gaussian_0065bc7e:
        //0065bc7e 83c408
        add esp, 8
        gaussian_0065bc81:
        //0065bc81 e9d5f4ffff
        jmp gaussian_0065b15b
        gaussian_0065bc86:
        //0065bc86 b9d8459f00
        mov ecx, offset gaussianText009f45d8
        gaussian_0065bc8b:
        //0065bc8b ba8b000000
        mov edx, 08bh
        gaussian_0065bc90:
        //0065bc90 e8c7881300
        call gaussianDiagnosticContext
        gaussian_0065bc95:
        //0065bc95 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065bc9b:
        //0065bc9b 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065bc9d:
        //0065bc9d ff5010
        call dword ptr [eax + 010h]
        gaussian_0065bca0:
        //0065bca0 50
        push eax
        gaussian_0065bca1:
        //0065bca1 68b8e09b00
        push offset gaussianText009be0b8
        gaussian_0065bca6:
        //0065bca6 e8f1851300
        call gaussianDiagnosticFatal
        gaussian_0065bcab:
        //0065bcab 83c408
        add esp, 8
        gaussian_0065bcae:
        //0065bcae e98ff4ffff
        jmp gaussian_0065b142
        gaussian_0065bcb3:
        //0065bcb3 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        gaussian_0065bcb6:
        //0065bcb6 8d4b10
        lea ecx, [ebx + 010h]
        gaussian_0065bcb9:
        //0065bcb9 8d730c
        lea esi, [ebx + 0ch]
        gaussian_0065bcbc:
        //0065bcbc b808000000
        mov eax, 8
        gaussian_0065bcc1:
        //0065bcc1 8b55dc
        mov edx, dword ptr [ebp - 024h]
        gaussian_0065bcc4:
        //0065bcc4 50
        push eax
        gaussian_0065bcc5:
        //0065bcc5 6a00
        push 0
        gaussian_0065bcc7:
        //0065bcc7 50
        push eax
        gaussian_0065bcc8:
        //0065bcc8 6a01
        push 1
        gaussian_0065bcca:
        //0065bcca ff730c
        push dword ptr [ebx + 0ch]
        gaussian_0065bccd:
        //0065bccd ff7314
        push dword ptr [ebx + 014h]
        gaussian_0065bcd0:
        //0065bcd0 56
        push esi
        gaussian_0065bcd1:
        //0065bcd1 e89ab01300
        call insertArray
        gaussian_0065bcd6:
        //0065bcd6 8945e0
        mov dword ptr [ebp - 020h], eax
        gaussian_0065bcd9:
        //0065bcd9 85c0
        test eax, eax
        gaussian_0065bcdb:
        //0065bcdb 0f8c1df4ffff
        jl gaussian_0065b0fe
        gaussian_0065bce1:
        //0065bce1 e9ebf3ffff
        jmp gaussian_0065b0d1
        gaussian_0065bce6:
        //0065bce6 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065bce9:
        //0065bce9 8d8554ffffff
        lea eax, [ebp - 0ach]
        gaussian_0065bcef:
        //0065bcef 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065bcf2:
        //0065bcf2 6a08
        push 8
        gaussian_0065bcf4:
        //0065bcf4 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065bcf7:
        //0065bcf7 50
        push eax
        gaussian_0065bcf8:
        //0065bcf8 6a04
        push 4
        gaussian_0065bcfa:
        //0065bcfa 6a01
        push 1
        gaussian_0065bcfc:
        //0065bcfc ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065bcff:
        //0065bcff ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065bd02:
        //0065bd02 53
        push ebx
        gaussian_0065bd03:
        //0065bd03 e868b01300
        call insertArray
        gaussian_0065bd08:
        //0065bd08 e958f3ffff
        jmp gaussian_0065b065
        gaussian_0065bd0d:
        //0065bd0d 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065bd10:
        //0065bd10 8d4590
        lea eax, [ebp - 070h]
        gaussian_0065bd13:
        //0065bd13 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065bd16:
        //0065bd16 6a08
        push 8
        gaussian_0065bd18:
        //0065bd18 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065bd1b:
        //0065bd1b 50
        push eax
        gaussian_0065bd1c:
        //0065bd1c 6a04
        push 4
        gaussian_0065bd1e:
        //0065bd1e 6a01
        push 1
        gaussian_0065bd20:
        //0065bd20 ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065bd23:
        //0065bd23 ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065bd26:
        //0065bd26 53
        push ebx
        gaussian_0065bd27:
        //0065bd27 e844b01300
        call insertArray
        gaussian_0065bd2c:
        //0065bd2c 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        gaussian_0065bd2f:
        //0065bd2f 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065bd32:
        //0065bd32 e99be9ffff
        jmp gaussian_0065a6d2
        gaussian_0065bd37:
        //0065bd37 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065bd3a:
        //0065bd3a 8d4594
        lea eax, [ebp - 06ch]
        gaussian_0065bd3d:
        //0065bd3d 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065bd40:
        //0065bd40 6a08
        push 8
        gaussian_0065bd42:
        //0065bd42 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065bd45:
        //0065bd45 50
        push eax
        gaussian_0065bd46:
        //0065bd46 6a04
        push 4
        gaussian_0065bd48:
        //0065bd48 6a01
        push 1
        gaussian_0065bd4a:
        //0065bd4a ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065bd4d:
        //0065bd4d ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065bd50:
        //0065bd50 53
        push ebx
        gaussian_0065bd51:
        //0065bd51 e81ab01300
        call insertArray
        gaussian_0065bd56:
        //0065bd56 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065bd59:
        //0065bd59 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065bd5c:
        //0065bd5c e9eae8ffff
        jmp gaussian_0065a64b
        gaussian_0065bd61:
        //0065bd61 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065bd64:
        //0065bd64 8d4598
        lea eax, [ebp - 068h]
        gaussian_0065bd67:
        //0065bd67 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065bd6a:
        //0065bd6a 6a08
        push 8
        gaussian_0065bd6c:
        //0065bd6c 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065bd6f:
        //0065bd6f 50
        push eax
        gaussian_0065bd70:
        //0065bd70 6a04
        push 4
        gaussian_0065bd72:
        //0065bd72 6a01
        push 1
        gaussian_0065bd74:
        //0065bd74 ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065bd77:
        //0065bd77 ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065bd7a:
        //0065bd7a 53
        push ebx
        gaussian_0065bd7b:
        //0065bd7b e8f0af1300
        call insertArray
        gaussian_0065bd80:
        //0065bd80 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065bd83:
        //0065bd83 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065bd86:
        //0065bd86 e938e8ffff
        jmp gaussian_0065a5c3
        gaussian_0065bd8b:
        //0065bd8b 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065bd8e:
        //0065bd8e 8d459c
        lea eax, [ebp - 064h]
        gaussian_0065bd91:
        //0065bd91 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065bd94:
        //0065bd94 6a08
        push 8
        gaussian_0065bd96:
        //0065bd96 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065bd99:
        //0065bd99 50
        push eax
        gaussian_0065bd9a:
        //0065bd9a 6a04
        push 4
        gaussian_0065bd9c:
        //0065bd9c 6a01
        push 1
        gaussian_0065bd9e:
        //0065bd9e ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065bda1:
        //0065bda1 ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065bda4:
        //0065bda4 53
        push ebx
        gaussian_0065bda5:
        //0065bda5 e8c6af1300
        call insertArray
        gaussian_0065bdaa:
        //0065bdaa 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        gaussian_0065bdad:
        //0065bdad 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065bdb0:
        //0065bdb0 e913f2ffff
        jmp gaussian_0065afc8
        gaussian_0065bdb5:
        //0065bdb5 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065bdb8:
        //0065bdb8 8d45a0
        lea eax, [ebp - 060h]
        gaussian_0065bdbb:
        //0065bdbb 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065bdbe:
        //0065bdbe 6a08
        push 8
        gaussian_0065bdc0:
        //0065bdc0 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065bdc3:
        //0065bdc3 50
        push eax
        gaussian_0065bdc4:
        //0065bdc4 6a04
        push 4
        gaussian_0065bdc6:
        //0065bdc6 6a01
        push 1
        gaussian_0065bdc8:
        //0065bdc8 ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065bdcb:
        //0065bdcb ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065bdce:
        //0065bdce 53
        push ebx
        gaussian_0065bdcf:
        //0065bdcf e89caf1300
        call insertArray
        gaussian_0065bdd4:
        //0065bdd4 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065bdd7:
        //0065bdd7 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065bdda:
        //0065bdda e961f1ffff
        jmp gaussian_0065af40
        gaussian_0065bddf:
        //0065bddf 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065bde2:
        //0065bde2 8d45a4
        lea eax, [ebp - 05ch]
        gaussian_0065bde5:
        //0065bde5 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065bde8:
        //0065bde8 6a08
        push 8
        gaussian_0065bdea:
        //0065bdea 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065bded:
        //0065bded 50
        push eax
        gaussian_0065bdee:
        //0065bdee 6a04
        push 4
        gaussian_0065bdf0:
        //0065bdf0 6a01
        push 1
        gaussian_0065bdf2:
        //0065bdf2 ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065bdf5:
        //0065bdf5 ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065bdf8:
        //0065bdf8 53
        push ebx
        gaussian_0065bdf9:
        //0065bdf9 e872af1300
        call insertArray
        gaussian_0065bdfe:
        //0065bdfe 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065be01:
        //0065be01 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065be04:
        //0065be04 e9aff0ffff
        jmp gaussian_0065aeb8
        gaussian_0065be09:
        //0065be09 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065be0c:
        //0065be0c 8d45a8
        lea eax, [ebp - 058h]
        gaussian_0065be0f:
        //0065be0f 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065be12:
        //0065be12 6a08
        push 8
        gaussian_0065be14:
        //0065be14 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065be17:
        //0065be17 50
        push eax
        gaussian_0065be18:
        //0065be18 6a04
        push 4
        gaussian_0065be1a:
        //0065be1a 6a01
        push 1
        gaussian_0065be1c:
        //0065be1c ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065be1f:
        //0065be1f ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065be22:
        //0065be22 53
        push ebx
        gaussian_0065be23:
        //0065be23 e848af1300
        call insertArray
        gaussian_0065be28:
        //0065be28 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065be2b:
        //0065be2b 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065be2e:
        //0065be2e e9feefffff
        jmp gaussian_0065ae31
        gaussian_0065be33:
        //0065be33 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065be36:
        //0065be36 8d45ac
        lea eax, [ebp - 054h]
        gaussian_0065be39:
        //0065be39 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065be3c:
        //0065be3c 6a08
        push 8
        gaussian_0065be3e:
        //0065be3e 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065be41:
        //0065be41 50
        push eax
        gaussian_0065be42:
        //0065be42 6a04
        push 4
        gaussian_0065be44:
        //0065be44 6a01
        push 1
        gaussian_0065be46:
        //0065be46 ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065be49:
        //0065be49 ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065be4c:
        //0065be4c 53
        push ebx
        gaussian_0065be4d:
        //0065be4d e81eaf1300
        call insertArray
        gaussian_0065be52:
        //0065be52 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065be55:
        //0065be55 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065be58:
        //0065be58 e94cefffff
        jmp gaussian_0065ada9
        gaussian_0065be5d:
        //0065be5d 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065be60:
        //0065be60 8d45b0
        lea eax, [ebp - 050h]
        gaussian_0065be63:
        //0065be63 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065be66:
        //0065be66 6a08
        push 8
        gaussian_0065be68:
        //0065be68 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065be6b:
        //0065be6b 50
        push eax
        gaussian_0065be6c:
        //0065be6c 6a04
        push 4
        gaussian_0065be6e:
        //0065be6e 6a01
        push 1
        gaussian_0065be70:
        //0065be70 ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065be73:
        //0065be73 ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065be76:
        //0065be76 53
        push ebx
        gaussian_0065be77:
        //0065be77 e8f4ae1300
        call insertArray
        gaussian_0065be7c:
        //0065be7c 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065be7f:
        //0065be7f 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065be82:
        //0065be82 e99beeffff
        jmp gaussian_0065ad22
        gaussian_0065be87:
        //0065be87 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065be8a:
        //0065be8a 8d45b4
        lea eax, [ebp - 04ch]
        gaussian_0065be8d:
        //0065be8d 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065be90:
        //0065be90 6a08
        push 8
        gaussian_0065be92:
        //0065be92 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065be95:
        //0065be95 50
        push eax
        gaussian_0065be96:
        //0065be96 6a04
        push 4
        gaussian_0065be98:
        //0065be98 6a01
        push 1
        gaussian_0065be9a:
        //0065be9a ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065be9d:
        //0065be9d ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065bea0:
        //0065bea0 53
        push ebx
        gaussian_0065bea1:
        //0065bea1 e8caae1300
        call insertArray
        gaussian_0065bea6:
        //0065bea6 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065bea9:
        //0065bea9 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065beac:
        //0065beac e9e9edffff
        jmp gaussian_0065ac9a
        gaussian_0065beb1:
        //0065beb1 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065beb4:
        //0065beb4 8d45b8
        lea eax, [ebp - 048h]
        gaussian_0065beb7:
        //0065beb7 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065beba:
        //0065beba 6a08
        push 8
        gaussian_0065bebc:
        //0065bebc 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065bebf:
        //0065bebf 50
        push eax
        gaussian_0065bec0:
        //0065bec0 6a04
        push 4
        gaussian_0065bec2:
        //0065bec2 6a01
        push 1
        gaussian_0065bec4:
        //0065bec4 ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065bec7:
        //0065bec7 ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065beca:
        //0065beca 53
        push ebx
        gaussian_0065becb:
        //0065becb e8a0ae1300
        call insertArray
        gaussian_0065bed0:
        //0065bed0 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065bed3:
        //0065bed3 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065bed6:
        //0065bed6 e937edffff
        jmp gaussian_0065ac12
        gaussian_0065bedb:
        //0065bedb 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065bede:
        //0065bede 8d45bc
        lea eax, [ebp - 044h]
        gaussian_0065bee1:
        //0065bee1 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065bee4:
        //0065bee4 6a08
        push 8
        gaussian_0065bee6:
        //0065bee6 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065bee9:
        //0065bee9 50
        push eax
        gaussian_0065beea:
        //0065beea 6a04
        push 4
        gaussian_0065beec:
        //0065beec 6a01
        push 1
        gaussian_0065beee:
        //0065beee ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065bef1:
        //0065bef1 ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065bef4:
        //0065bef4 53
        push ebx
        gaussian_0065bef5:
        //0065bef5 e876ae1300
        call insertArray
        gaussian_0065befa:
        //0065befa 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065befd:
        //0065befd 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065bf00:
        //0065bf00 e985ecffff
        jmp gaussian_0065ab8a
        gaussian_0065bf05:
        //0065bf05 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065bf08:
        //0065bf08 8d8558ffffff
        lea eax, [ebp - 0a8h]
        gaussian_0065bf0e:
        //0065bf0e 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065bf11:
        //0065bf11 6a08
        push 8
        gaussian_0065bf13:
        //0065bf13 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065bf16:
        //0065bf16 50
        push eax
        gaussian_0065bf17:
        //0065bf17 6a04
        push 4
        gaussian_0065bf19:
        //0065bf19 6a01
        push 1
        gaussian_0065bf1b:
        //0065bf1b ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065bf1e:
        //0065bf1e ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065bf21:
        //0065bf21 53
        push ebx
        gaussian_0065bf22:
        //0065bf22 e849ae1300
        call insertArray
        gaussian_0065bf27:
        //0065bf27 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        gaussian_0065bf2a:
        //0065bf2a 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065bf2d:
        //0065bf2d e9bcebffff
        jmp gaussian_0065aaee
        gaussian_0065bf32:
        //0065bf32 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065bf35:
        //0065bf35 8d855cffffff
        lea eax, [ebp - 0a4h]
        gaussian_0065bf3b:
        //0065bf3b 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065bf3e:
        //0065bf3e 6a08
        push 8
        gaussian_0065bf40:
        //0065bf40 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065bf43:
        //0065bf43 50
        push eax
        gaussian_0065bf44:
        //0065bf44 6a04
        push 4
        gaussian_0065bf46:
        //0065bf46 6a01
        push 1
        gaussian_0065bf48:
        //0065bf48 ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065bf4b:
        //0065bf4b ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065bf4e:
        //0065bf4e 53
        push ebx
        gaussian_0065bf4f:
        //0065bf4f e81cae1300
        call insertArray
        gaussian_0065bf54:
        //0065bf54 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065bf57:
        //0065bf57 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065bf5a:
        //0065bf5a e9feeaffff
        jmp gaussian_0065aa5d
        gaussian_0065bf5f:
        //0065bf5f 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065bf62:
        //0065bf62 8d8560ffffff
        lea eax, [ebp - 0a0h]
        gaussian_0065bf68:
        //0065bf68 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065bf6b:
        //0065bf6b 6a08
        push 8
        gaussian_0065bf6d:
        //0065bf6d 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065bf70:
        //0065bf70 50
        push eax
        gaussian_0065bf71:
        //0065bf71 6a04
        push 4
        gaussian_0065bf73:
        //0065bf73 6a01
        push 1
        gaussian_0065bf75:
        //0065bf75 ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065bf78:
        //0065bf78 ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065bf7b:
        //0065bf7b 53
        push ebx
        gaussian_0065bf7c:
        //0065bf7c e8efad1300
        call insertArray
        gaussian_0065bf81:
        //0065bf81 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065bf84:
        //0065bf84 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065bf87:
        //0065bf87 e940eaffff
        jmp gaussian_0065a9cc
        gaussian_0065bf8c:
        //0065bf8c 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065bf8f:
        //0065bf8f 8d8564ffffff
        lea eax, [ebp - 09ch]
        gaussian_0065bf95:
        //0065bf95 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065bf98:
        //0065bf98 6a08
        push 8
        gaussian_0065bf9a:
        //0065bf9a 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065bf9d:
        //0065bf9d 50
        push eax
        gaussian_0065bf9e:
        //0065bf9e 6a04
        push 4
        gaussian_0065bfa0:
        //0065bfa0 6a01
        push 1
        gaussian_0065bfa2:
        //0065bfa2 ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065bfa5:
        //0065bfa5 ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065bfa8:
        //0065bfa8 53
        push ebx
        gaussian_0065bfa9:
        //0065bfa9 e8c2ad1300
        call insertArray
        gaussian_0065bfae:
        //0065bfae 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065bfb1:
        //0065bfb1 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065bfb4:
        //0065bfb4 e982e9ffff
        jmp gaussian_0065a93b
        gaussian_0065bfb9:
        //0065bfb9 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065bfbc:
        //0065bfbc 8d8568ffffff
        lea eax, [ebp - 098h]
        gaussian_0065bfc2:
        //0065bfc2 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065bfc5:
        //0065bfc5 6a08
        push 8
        gaussian_0065bfc7:
        //0065bfc7 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065bfca:
        //0065bfca 50
        push eax
        gaussian_0065bfcb:
        //0065bfcb 6a04
        push 4
        gaussian_0065bfcd:
        //0065bfcd 6a01
        push 1
        gaussian_0065bfcf:
        //0065bfcf ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065bfd2:
        //0065bfd2 ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065bfd5:
        //0065bfd5 53
        push ebx
        gaussian_0065bfd6:
        //0065bfd6 e895ad1300
        call insertArray
        gaussian_0065bfdb:
        //0065bfdb 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065bfde:
        //0065bfde 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065bfe1:
        //0065bfe1 e9c4e8ffff
        jmp gaussian_0065a8aa
        gaussian_0065bfe6:
        //0065bfe6 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065bfe9:
        //0065bfe9 8d856cffffff
        lea eax, [ebp - 094h]
        gaussian_0065bfef:
        //0065bfef 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065bff2:
        //0065bff2 6a08
        push 8
        gaussian_0065bff4:
        //0065bff4 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065bff7:
        //0065bff7 50
        push eax
        gaussian_0065bff8:
        //0065bff8 6a04
        push 4
        gaussian_0065bffa:
        //0065bffa 6a01
        push 1
        gaussian_0065bffc:
        //0065bffc ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065bfff:
        //0065bfff ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065c002:
        //0065c002 53
        push ebx
        gaussian_0065c003:
        //0065c003 e868ad1300
        call insertArray
        gaussian_0065c008:
        //0065c008 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        gaussian_0065c00b:
        //0065c00b 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065c00e:
        //0065c00e e906e8ffff
        jmp gaussian_0065a819
        gaussian_0065c013:
        //0065c013 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065c016:
        //0065c016 8d8570ffffff
        lea eax, [ebp - 090h]
        gaussian_0065c01c:
        //0065c01c 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065c01f:
        //0065c01f 6a08
        push 8
        gaussian_0065c021:
        //0065c021 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065c024:
        //0065c024 50
        push eax
        gaussian_0065c025:
        //0065c025 6a04
        push 4
        gaussian_0065c027:
        //0065c027 6a01
        push 1
        gaussian_0065c029:
        //0065c029 ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065c02c:
        //0065c02c ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065c02f:
        //0065c02f 53
        push ebx
        gaussian_0065c030:
        //0065c030 e83bad1300
        call insertArray
        gaussian_0065c035:
        //0065c035 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        gaussian_0065c038:
        //0065c038 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065c03b:
        //0065c03b e948e7ffff
        jmp gaussian_0065a788
        gaussian_0065c040:
        //0065c040 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065c043:
        //0065c043 8d8574ffffff
        lea eax, [ebp - 08ch]
        gaussian_0065c049:
        //0065c049 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065c04c:
        //0065c04c 6a08
        push 8
        gaussian_0065c04e:
        //0065c04e 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065c051:
        //0065c051 50
        push eax
        gaussian_0065c052:
        //0065c052 6a04
        push 4
        gaussian_0065c054:
        //0065c054 6a01
        push 1
        gaussian_0065c056:
        //0065c056 ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065c059:
        //0065c059 ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065c05c:
        //0065c05c 53
        push ebx
        gaussian_0065c05d:
        //0065c05d e80ead1300
        call insertArray
        gaussian_0065c062:
        //0065c062 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        gaussian_0065c065:
        //0065c065 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065c068:
        //0065c068 e9bbe4ffff
        jmp gaussian_0065a528
        gaussian_0065c06d:
        //0065c06d 8d5dc4
        lea ebx, [ebp - 03ch]
        gaussian_0065c070:
        //0065c070 8d8578ffffff
        lea eax, [ebp - 088h]
        gaussian_0065c076:
        //0065c076 8d4dc8
        lea ecx, [ebp - 038h]
        gaussian_0065c079:
        //0065c079 6a08
        push 8
        gaussian_0065c07b:
        //0065c07b 8d55c0
        lea edx, [ebp - 040h]
        gaussian_0065c07e:
        //0065c07e 50
        push eax
        gaussian_0065c07f:
        //0065c07f 6a04
        push 4
        gaussian_0065c081:
        //0065c081 6a01
        push 1
        gaussian_0065c083:
        //0065c083 ff75c4
        push dword ptr [ebp - 03ch]
        gaussian_0065c086:
        //0065c086 ff75cc
        push dword ptr [ebp - 034h]
        gaussian_0065c089:
        //0065c089 53
        push ebx
        gaussian_0065c08a:
        //0065c08a e8e1ac1300
        call insertArray
        gaussian_0065c08f:
        //0065c08f 8b55c4
        mov edx, dword ptr [ebp - 03ch]
        gaussian_0065c092:
        //0065c092 8b45c0
        mov eax, dword ptr [ebp - 040h]
        gaussian_0065c095:
        //0065c095 e9fde3ffff
        jmp gaussian_0065a497
        gaussian_0065c09a:
        //0065c09a 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065c0a0:
        //0065c0a0 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065c0a2:
        //0065c0a2 6880b69200
        push offset gaussianTemplate0092b680
        gaussian_0065c0a7:
        //0065c0a7 ff9040010000
        call dword ptr [eax + 0140h]
        gaussian_0065c0ad:
        //0065c0ad a370b79200
        push edx
        mov edx,dword ptr [gaussianVertexProgramCell]
        mov dword ptr [edx + 00h], eax
        pop edx
        gaussian_0065c0b2:
        //0065c0b2 83f8ff
        cmp eax, -1
        gaussian_0065c0b5:
        //0065c0b5 0f8420010000
        je gaussian_0065c1db
        gaussian_0065c0bb:
        //0065c0bb 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065c0c1:
        //0065c0c1 8b11
        mov edx, dword ptr [ecx]
        gaussian_0065c0c3:
        //0065c0c3 33c0
        xor eax, eax
        gaussian_0065c0c5:
        //0065c0c5 50
        push eax
        gaussian_0065c0c6:
        //0065c0c6 6a20
        push 020h
        gaussian_0065c0c8:
        //0065c0c8 50
        push eax
        gaussian_0065c0c9:
        //0065c0c9 ff92cc000000
        call dword ptr [edx + 0cch]
        gaussian_0065c0cf:
        //0065c0cf a3504e9300
        push edx
        mov edx,dword ptr [gaussianVerticesCell]
        mov dword ptr [edx + 00h], eax
        pop edx
        gaussian_0065c0d4:
        //0065c0d4 85c0
        test eax, eax
        gaussian_0065c0d6:
        //0065c0d6 0f84cd000000
        je gaussian_0065c1a9
        gaussian_0065c0dc:
        //0065c0dc 8b38
        mov edi, dword ptr [eax]
        gaussian_0065c0de:
        //0065c0de 33f6
        xor esi, esi
        gaussian_0065c0e0:
        //0065c0e0 8d952cffffff
        lea edx, [ebp - 0d4h]
        gaussian_0065c0e6:
        //0065c0e6 6a04
        push 4
        gaussian_0065c0e8:
        //0065c0e8 8bc8
        mov ecx, eax
        gaussian_0065c0ea:
        //0065c0ea 52
        push edx
        gaussian_0065c0eb:
        //0065c0eb 56
        push esi
        gaussian_0065c0ec:
        //0065c0ec 56
        push esi
        gaussian_0065c0ed:
        //0065c0ed ff5714
        call dword ptr [edi + 014h]
        gaussian_0065c0f0:
        //0065c0f0 85c0
        test eax, eax
        gaussian_0065c0f2:
        //0065c0f2 0f8484000000
        je gaussian_0065c17c
        gaussian_0065c0f8:
        //0065c0f8 8b852cffffff
        mov eax, dword ptr [ebp - 0d4h]
        gaussian_0065c0fe:
        //0065c0fe be000080bf
        mov esi, 0bf800000h
        gaussian_0065c103:
        //0065c103 8930
        mov dword ptr [eax], esi
        gaussian_0065c105:
        //0065c105 897004
        mov dword ptr [eax + 4], esi
        gaussian_0065c108:
        //0065c108 8b952cffffff
        mov edx, dword ptr [ebp - 0d4h]
        gaussian_0065c10e:
        //0065c10e b80000803f
        mov eax, 03f800000h
        gaussian_0065c113:
        //0065c113 894208
        mov dword ptr [edx + 8], eax
        gaussian_0065c116:
        //0065c116 89720c
        mov dword ptr [edx + 0ch], esi
        gaussian_0065c119:
        //0065c119 8bbd2cffffff
        mov edi, dword ptr [ebp - 0d4h]
        gaussian_0065c11f:
        //0065c11f 897710
        mov dword ptr [edi + 010h], esi
        gaussian_0065c122:
        //0065c122 894714
        mov dword ptr [edi + 014h], eax
        gaussian_0065c125:
        //0065c125 8b952cffffff
        mov edx, dword ptr [ebp - 0d4h]
        gaussian_0065c12b:
        //0065c12b 894218
        mov dword ptr [edx + 018h], eax
        gaussian_0065c12e:
        //0065c12e 8b0d504e9300
        push eax
        mov eax,dword ptr [gaussianVerticesCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065c134:
        //0065c134 89421c
        mov dword ptr [edx + 01ch], eax
        gaussian_0065c137:
        //0065c137 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065c139:
        //0065c139 ff5018
        call dword ptr [eax + 018h]
        gaussian_0065c13c:
        //0065c13c 85c0
        test eax, eax
        gaussian_0065c13e:
        //0065c13e 740a
        je gaussian_0065c14a
        gaussian_0065c140:
        //0065c140 a1544e9300
        push edx
        mov edx,dword ptr [gaussianReferencesCell]
        mov eax, dword ptr [edx + 00h]
        pop edx
        gaussian_0065c145:
        //0065c145 e947e2ffff
        jmp gaussian_0065a391
        gaussian_0065c14a:
        //0065c14a b9d8459f00
        mov ecx, offset gaussianText009f45d8
        gaussian_0065c14f:
        //0065c14f ba47000000
        mov edx, 047h
        gaussian_0065c154:
        //0065c154 e803841300
        call gaussianDiagnosticContext
        gaussian_0065c159:
        //0065c159 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065c15f:
        //0065c15f 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065c161:
        //0065c161 ff5010
        call dword ptr [eax + 010h]
        gaussian_0065c164:
        //0065c164 50
        push eax
        gaussian_0065c165:
        //0065c165 68b8e09b00
        push offset gaussianText009be0b8
        gaussian_0065c16a:
        //0065c16a e82d811300
        call gaussianDiagnosticFatal
        gaussian_0065c16f:
        //0065c16f 83c408
        add esp, 8
        gaussian_0065c172:
        //0065c172 a1544e9300
        push edx
        mov edx,dword ptr [gaussianReferencesCell]
        mov eax, dword ptr [edx + 00h]
        pop edx
        gaussian_0065c177:
        //0065c177 e915e2ffff
        jmp gaussian_0065a391
        gaussian_0065c17c:
        //0065c17c b9d8459f00
        mov ecx, offset gaussianText009f45d8
        gaussian_0065c181:
        //0065c181 ba42000000
        mov edx, 042h
        gaussian_0065c186:
        //0065c186 e8d1831300
        call gaussianDiagnosticContext
        gaussian_0065c18b:
        //0065c18b 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065c191:
        //0065c191 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065c193:
        //0065c193 ff5010
        call dword ptr [eax + 010h]
        gaussian_0065c196:
        //0065c196 50
        push eax
        gaussian_0065c197:
        //0065c197 68b8e09b00
        push offset gaussianText009be0b8
        gaussian_0065c19c:
        //0065c19c e8fb801300
        call gaussianDiagnosticFatal
        gaussian_0065c1a1:
        //0065c1a1 83c408
        add esp, 8
        gaussian_0065c1a4:
        //0065c1a4 e94fffffff
        jmp gaussian_0065c0f8
        gaussian_0065c1a9:
        //0065c1a9 b9d8459f00
        mov ecx, offset gaussianText009f45d8
        gaussian_0065c1ae:
        //0065c1ae ba3f000000
        mov edx, 03fh
        gaussian_0065c1b3:
        //0065c1b3 e8a4831300
        call gaussianDiagnosticContext
        gaussian_0065c1b8:
        //0065c1b8 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065c1be:
        //0065c1be 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065c1c0:
        //0065c1c0 ff5010
        call dword ptr [eax + 010h]
        gaussian_0065c1c3:
        //0065c1c3 50
        push eax
        gaussian_0065c1c4:
        //0065c1c4 68b8e09b00
        push offset gaussianText009be0b8
        gaussian_0065c1c9:
        //0065c1c9 e8ce801300
        call gaussianDiagnosticFatal
        gaussian_0065c1ce:
        //0065c1ce 83c408
        add esp, 8
        gaussian_0065c1d1:
        //0065c1d1 a1504e9300
        push edx
        mov edx,dword ptr [gaussianVerticesCell]
        mov eax, dword ptr [edx + 00h]
        pop edx
        gaussian_0065c1d6:
        //0065c1d6 e901ffffff
        jmp gaussian_0065c0dc
        gaussian_0065c1db:
        //0065c1db b9d8459f00
        mov ecx, offset gaussianText009f45d8
        gaussian_0065c1e0:
        //0065c1e0 ba3b000000
        mov edx, 03bh
        gaussian_0065c1e5:
        //0065c1e5 e872831300
        call gaussianDiagnosticContext
        gaussian_0065c1ea:
        //0065c1ea 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_0065c1f0:
        //0065c1f0 8b01
        mov eax, dword ptr [ecx]
        gaussian_0065c1f2:
        //0065c1f2 ff5010
        call dword ptr [eax + 010h]
        gaussian_0065c1f5:
        //0065c1f5 50
        push eax
        gaussian_0065c1f6:
        //0065c1f6 68b8e09b00
        push offset gaussianText009be0b8
        gaussian_0065c1fb:
        //0065c1fb e89c801300
        call gaussianDiagnosticFatal
        gaussian_0065c200:
        //0065c200 83c408
        add esp, 8
        gaussian_0065c203:
        //0065c203 e9b3feffff
        jmp gaussian_0065c0bb
    }
}
__declspec(naked) void __cdecl gaussianNative00659ed8() {
    __asm {
        gaussian_00659ed8:
        //00659ed8 56
        push esi
        gaussian_00659ed9:
        //00659ed9 53
        push ebx
        gaussian_00659eda:
        //00659eda 83ec08
        sub esp, 8
        gaussian_00659edd:
        //00659edd 8bd9
        mov ebx, ecx
        gaussian_00659edf:
        //00659edf 33d2
        xor edx, edx
        gaussian_00659ee1:
        //00659ee1 8b4b04
        mov ecx, dword ptr [ebx + 4]
        gaussian_00659ee4:
        //00659ee4 85c9
        test ecx, ecx
        gaussian_00659ee6:
        //00659ee6 7e65
        jle gaussian_00659f4d
        gaussian_00659ee8:
        //00659ee8 8b4308
        mov eax, dword ptr [ebx + 8]
        gaussian_00659eeb:
        //00659eeb 8d3412
        lea esi, [edx + edx]
        gaussian_00659eee:
        //00659eee 03f6
        add esi, esi
        gaussian_00659ef0:
        //00659ef0 03f6
        add esi, esi
        gaussian_00659ef2:
        //00659ef2 897c2404
        mov dword ptr [esp + 4], edi
        gaussian_00659ef6:
        //00659ef6 892c24
        mov dword ptr [esp], ebp
        gaussian_00659ef9:
        //00659ef9 8bea
        mov ebp, edx
        gaussian_00659efb:
        //00659efb 8bd1
        mov edx, ecx
        gaussian_00659efd:
        //00659efd 8d3c30
        lea edi, [eax + esi]
        gaussian_00659f00:
        //00659f00 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_00659f06:
        //00659f06 85c9
        test ecx, ecx
        gaussian_00659f08:
        //00659f08 7421
        je gaussian_00659f2b
        gaussian_00659f0a:
        //00659f0a 8b01
        mov eax, dword ptr [ecx]
        gaussian_00659f0c:
        //00659f0c ff7704
        push dword ptr [edi + 4]
        gaussian_00659f0f:
        //00659f0f ff9070010000
        call dword ptr [eax + 0170h]
        gaussian_00659f15:
        //00659f15 8b0d0c569b00
        push eax
        mov eax,dword ptr [gaussianDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        gaussian_00659f1b:
        //00659f1b 8b01
        mov eax, dword ptr [ecx]
        gaussian_00659f1d:
        //00659f1d ff37
        push dword ptr [edi]
        gaussian_00659f1f:
        //00659f1f ff90bc000000
        call dword ptr [eax + 0bch]
        gaussian_00659f25:
        //00659f25 8b5304
        mov edx, dword ptr [ebx + 4]
        gaussian_00659f28:
        //00659f28 8b4308
        mov eax, dword ptr [ebx + 8]
        gaussian_00659f2b:
        //00659f2b 83c608
        add esi, 8
        gaussian_00659f2e:
        //00659f2e 45
        inc ebp
        gaussian_00659f2f:
        //00659f2f 3bea
        cmp ebp, edx
        gaussian_00659f31:
        //00659f31 7cca
        jl gaussian_00659efd
        gaussian_00659f33:
        //00659f33 8b7c2404
        mov edi, dword ptr [esp + 4]
        gaussian_00659f37:
        //00659f37 8b2c24
        mov ebp, dword ptr [esp]
        gaussian_00659f3a:
        //00659f3a 85c0
        test eax, eax
        gaussian_00659f3c:
        //00659f3c 7409
        je gaussian_00659f47
        gaussian_00659f3e:
        //00659f3e 8b4b0c
        mov ecx, dword ptr [ebx + 0ch]
        gaussian_00659f41:
        //00659f41 8b11
        mov edx, dword ptr [ecx]
        gaussian_00659f43:
        //00659f43 50
        push eax
        gaussian_00659f44:
        //00659f44 ff5224
        call dword ptr [edx + 024h]
        gaussian_00659f47:
        //00659f47 83c408
        add esp, 8
        gaussian_00659f4a:
        //00659f4a 5b
        pop ebx
        gaussian_00659f4b:
        //00659f4b 5e
        pop esi
        gaussian_00659f4c:
        //00659f4c c3
        ret
        gaussian_00659f4d:
        //00659f4d 8b4308
        mov eax, dword ptr [ebx + 8]
        gaussian_00659f50:
        //00659f50 ebe8
        jmp gaussian_00659f3a
    }
}
__declspec(naked) void __cdecl gaussianNative006b0594() {
    __asm {
        gaussian_006b0594:
        //006b0594 8b442404
        mov eax, dword ptr [esp + 4]
        gaussian_006b0598:
        //006b0598 33d2
        xor edx, edx
        gaussian_006b059a:
        //006b059a 895108
        mov dword ptr [ecx + 8], edx
        gaussian_006b059d:
        //006b059d 895104
        mov dword ptr [ecx + 4], edx
        gaussian_006b05a0:
        //006b05a0 8911
        mov dword ptr [ecx], edx
        gaussian_006b05a2:
        //006b05a2 89410c
        mov dword ptr [ecx + 0ch], eax
        gaussian_006b05a5:
        //006b05a5 8bc1
        mov eax, ecx
        gaussian_006b05a7:
        //006b05a7 c20400
        ret 4
    }
}
