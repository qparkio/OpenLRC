//Pinned original809F75B584C6C06D16B0843903C9D98CE7E6C0BFA993EAFF883AE0C053E9F724.
//Complete native normal bodies. Globals/direct callees relocate; no original code runs.
//Ctor/dtor FH3 lifetime is composed explicitly by the owning C++ adapter.
NativeReplaySceneGroup* __fastcall gateConstructGroup(NativeReplaySceneGroup*);
NativeReplaySceneGroup* __fastcall gateCreateGroup(NativeCameraGateBacking*,void*,std::uint32_t);
void __fastcall gateAddStage(NativeReplaySceneGroup*,void*,NativeReplaySceneStage*,std::uint32_t);
void __fastcall gateClearGroup(NativeReplaySceneGroup*);
void __fastcall gateClear(NativeCameraGateBacking*);
void __fastcall gateForward04(NativeCameraGateBacking*,void*,std::uint32_t);
NativeReplayCameraController* __fastcall gateController(NativeCameraGateBacking*);
void __fastcall gateStart(NativeCameraGateBacking*);
void __fastcall gateStop(NativeCameraGateBacking*);
void __fastcall gateForward18(NativeCameraGateBacking*,void*,std::uint32_t);
void __fastcall gateForward1C(NativeCameraGateBacking*,void*,std::uint32_t,std::uint32_t);
void __fastcall gateForward20(NativeCameraGateBacking*,void*,std::uint32_t);
std::uint32_t __fastcall gateForward2C(NativeCameraGateBacking*,void*,std::uint32_t);
void __fastcall gateForward30(NativeCameraGateBacking*);

__declspec(naked) NativeReplaySceneGroup* __fastcall gateConstructGroup(NativeReplaySceneGroup*) {
    __asm {
        //006e028c 53
        push ebx
        //006e028d 8bd9
        mov ebx, ecx
        //006e028f e8b07b0c00
        call gateRequiredScore
        //006e0294 33d2
        xor edx, edx
        //006e0296 895308
        mov dword ptr [ebx + 8], edx
        //006e0299 895304
        mov dword ptr [ebx + 4], edx
        //006e029c 8913
        mov dword ptr [ebx], edx
        //006e029e 89430c
        mov dword ptr [ebx + 0ch], eax
        //006e02a1 8bc3
        mov eax, ebx
        //006e02a3 c74310ffffffff
        mov dword ptr [ebx + 010h], 0ffffffffh
        //006e02aa 5b
        pop ebx
        //006e02ab c3
        ret
    }
}

__declspec(naked) NativeReplaySceneGroup* __fastcall gateCreateGroup(NativeCameraGateBacking*,void*,std::uint32_t) {
    __asm {
        //006e00c4 57
        push edi
        //006e00c5 56
        push esi
        //006e00c6 55
        push ebp
        //006e00c7 53
        push ebx
        //006e00c8 56
        push esi
        //006e00c9 8bd9
        mov ebx, ecx
        //006e00cb 8b0d306a9b00
        mov ecx,dword ptr [gateScoreAllocatorCell]
        mov ecx,dword ptr [ecx]
        //006e00d1 8b01
        mov eax, dword ptr [ecx]
        //006e00d3 6a14
        push 014h
        //006e00d5 ff5010
        call dword ptr [eax + 010h]
        //006e00d8 8be8
        mov ebp, eax
        //006e00da 85ed
        test ebp, ebp
        //006e00dc 7409
        je gate_006e00e7
        //006e00de 8bcd
        mov ecx, ebp
        //006e00e0 e8a7010000
        call gateConstructGroup
        //006e00e5 eb02
        jmp gate_006e00e9
    gate_006e00e7:
        //006e00e7 33ed
        xor ebp, ebp
        //Host-only containment: original null+nonzero-select is invalid.
        push dword ptr [esp+018h]
        call gateGuardNullGroup
    gate_006e00e9:
        //006e00e9 892c24
        mov dword ptr [esp], ebp
        //006e00ec 8d7b28
        lea edi, [ebx + 028h]
        //006e00ef 8b432c
        mov eax, dword ptr [ebx + 02ch]
        //006e00f2 8d6801
        lea ebp, [eax + 1]
        //006e00f5 8b7328
        mov esi, dword ptr [ebx + 028h]
        //006e00f8 3bee
        cmp ebp, esi
        //006e00fa 7f17
        jg gate_006e0113
        //006e00fc 8d2c00
        lea ebp, [eax + eax]
        //006e00ff 03ed
        add ebp, ebp
        //006e0101 036b30
        add ebp, dword ptr [ebx + 030h]
        //006e0104 8b1424
        mov edx, dword ptr [esp]
        //006e0107 895500
        mov dword ptr [ebp], edx
        //006e010a 8b6b2c
        mov ebp, dword ptr [ebx + 02ch]
        //006e010d 45
        inc ebp
        //006e010e 896b2c
        mov dword ptr [ebx + 02ch], ebp
        //006e0111 eb61
        jmp gate_006e0174
    gate_006e0113:
        //006e0113 7e1b
        jle gate_006e0130
        //006e0115 83c507
        add ebp, 7
        //006e0118 b801000080
        mov eax, 080000001h
        //006e011d f7ed
        imul ebp
        //006e011f 03d5
        add edx, ebp
        //006e0121 c1fa02
        sar edx, 2
        //006e0124 c1fd1f
        sar ebp, 01fh
        //006e0127 2bd5
        sub edx, ebp
        //006e0129 03d2
        add edx, edx
        //006e012b 03d2
        add edx, edx
        //006e012d 8d2c12
        lea ebp, [edx + edx]
    gate_006e0130:
        //006e0130 8b7334
        mov esi, dword ptr [ebx + 034h]
        //006e0133 03ed
        add ebp, ebp
        //006e0135 03ed
        add ebp, ebp
        //006e0137 8b06
        mov eax, dword ptr [esi]
        //006e0139 8bce
        mov ecx, esi
        //006e013b 55
        push ebp
        //006e013c ff7330
        push dword ptr [ebx + 030h]
        //006e013f ff5020
        call dword ptr [eax + 020h]
        //006e0142 8be8
        mov ebp, eax
        //006e0144 8b06
        mov eax, dword ptr [esi]
        //006e0146 8bce
        mov ecx, esi
        //006e0148 55
        push ebp
        //006e0149 ff5008
        call dword ptr [eax + 8]
        //006e014c 85ed
        test ebp, ebp
        //006e014e 0f84ea000000
        je gate_006e023e
        //006e0154 c1e802
        shr eax, 2
        //006e0157 8b732c
        mov esi, dword ptr [ebx + 02ch]
        //006e015a 894328
        mov dword ptr [ebx + 028h], eax
        //006e015d 8bc6
        mov eax, esi
        //006e015f 896b30
        mov dword ptr [ebx + 030h], ebp
        //006e0162 03f6
        add esi, esi
        //006e0164 03f6
        add esi, esi
        //006e0166 03f5
        add esi, ebp
        //006e0168 8b1424
        mov edx, dword ptr [esp]
        //006e016b 8916
        mov dword ptr [esi], edx
        //006e016d 8b732c
        mov esi, dword ptr [ebx + 02ch]
        //006e0170 46
        inc esi
        //006e0171 89732c
        mov dword ptr [ebx + 02ch], esi
    gate_006e0174:
        //006e0174 0fb6542418
        movzx edx, byte ptr [esp + 018h]
        //006e0179 85d2
        test edx, edx
        //006e017b 0f84b2000000
        je gate_006e0233
        //006e0181 3b4338
        cmp eax, dword ptr [ebx + 038h]
        //006e0184 0f84a9000000
        je gate_006e0233
        //006e018a 894338
        mov dword ptr [ebx + 038h], eax
        //006e018d 8b5330
        mov edx, dword ptr [ebx + 030h]
        //006e0190 8d2c00
        lea ebp, [eax + eax]
        //006e0193 8b3c82
        mov edi, dword ptr [edx + eax*4]
        //006e0196 8b7710
        mov esi, dword ptr [edi + 010h]
        //006e0199 85f6
        test esi, esi
        //006e019b 7c10
        jl gate_006e01ad
        //006e019d 3b7704
        cmp esi, dword ptr [edi + 4]
        //006e01a0 7d07
        jge gate_006e01a9
        //006e01a2 b801000000
        mov eax, 1
        //006e01a7 eb06
        jmp gate_006e01af
    gate_006e01a9:
        //006e01a9 33c0
        xor eax, eax
        //006e01ab eb02
        jmp gate_006e01af
    gate_006e01ad:
        //006e01ad 33c0
        xor eax, eax
    gate_006e01af:
        //006e01af 85c0
        test eax, eax
        //006e01b1 7504
        jne gate_006e01b7
        //006e01b3 33c0
        xor eax, eax
        //006e01b5 eb06
        jmp gate_006e01bd
    gate_006e01b7:
        //006e01b7 8b4708
        mov eax, dword ptr [edi + 8]
        //006e01ba 8b04b0
        mov eax, dword ptr [eax + esi*4]
    gate_006e01bd:
        //006e01bd 85c0
        test eax, eax
        //006e01bf 7429
        je gate_006e01ea
        //006e01c1 85f6
        test esi, esi
        //006e01c3 7c10
        jl gate_006e01d5
        //006e01c5 3b7704
        cmp esi, dword ptr [edi + 4]
        //006e01c8 7d07
        jge gate_006e01d1
        //006e01ca b801000000
        mov eax, 1
        //006e01cf eb06
        jmp gate_006e01d7
    gate_006e01d1:
        //006e01d1 33c0
        xor eax, eax
        //006e01d3 eb02
        jmp gate_006e01d7
    gate_006e01d5:
        //006e01d5 33c0
        xor eax, eax
    gate_006e01d7:
        //006e01d7 85c0
        test eax, eax
        //006e01d9 7504
        jne gate_006e01df
        //006e01db 33c9
        xor ecx, ecx
        //006e01dd eb06
        jmp gate_006e01e5
    gate_006e01df:
        //006e01df 8b4708
        mov eax, dword ptr [edi + 8]
        //006e01e2 8b0cb0
        mov ecx, dword ptr [eax + esi*4]
    gate_006e01e5:
        //006e01e5 8b01
        mov eax, dword ptr [ecx]
        //006e01e7 ff5014
        call dword ptr [eax + 014h]
    gate_006e01ea:
        //006e01ea 897710
        mov dword ptr [edi + 010h], esi
        //006e01ed 83feff
        cmp esi, -1
        //006e01f0 7433
        je gate_006e0225
        //006e01f2 85f6
        test esi, esi
        //006e01f4 7c10
        jl gate_006e0206
        //006e01f6 3b7704
        cmp esi, dword ptr [edi + 4]
        //006e01f9 7d07
        jge gate_006e0202
        //006e01fb b801000000
        mov eax, 1
        //006e0200 eb06
        jmp gate_006e0208
    gate_006e0202:
        //006e0202 33c0
        xor eax, eax
        //006e0204 eb02
        jmp gate_006e0208
    gate_006e0206:
        //006e0206 33c0
        xor eax, eax
    gate_006e0208:
        //006e0208 85c0
        test eax, eax
        //006e020a 7504
        jne gate_006e0210
        //006e020c 33c0
        xor eax, eax
        //006e020e eb06
        jmp gate_006e0216
    gate_006e0210:
        //006e0210 8b4708
        mov eax, dword ptr [edi + 8]
        //006e0213 8b04b0
        mov eax, dword ptr [eax + esi*4]
    gate_006e0216:
        //006e0216 85c0
        test eax, eax
        //006e0218 740b
        je gate_006e0225
        //006e021a 8b4708
        mov eax, dword ptr [edi + 8]
        //006e021d 8b0cb0
        mov ecx, dword ptr [eax + esi*4]
        //006e0220 8b11
        mov edx, dword ptr [ecx]
        //006e0222 ff5210
        call dword ptr [edx + 010h]
    gate_006e0225:
        //006e0225 8b4330
        mov eax, dword ptr [ebx + 030h]
        //006e0228 8b0c68
        mov ecx, dword ptr [eax + ebp*2]
        //006e022b e834000000
        call gateCurrentGroupStage
        //006e0230 89433c
        mov dword ptr [ebx + 03ch], eax
    gate_006e0233:
        //006e0233 8b0424
        mov eax, dword ptr [esp]
        //006e0236 59
        pop ecx
        //006e0237 5b
        pop ebx
        //006e0238 5d
        pop ebp
        //006e0239 5e
        pop esi
        //006e023a 5f
        pop edi
        //006e023b c20400
        ret 4
    gate_006e023e:
        //006e023e 8d4b30
        lea ecx, [ebx + 030h]
        //006e0241 8d6b2c
        lea ebp, [ebx + 02ch]
        //006e0244 8d0424
        lea eax, [esp]
        //006e0247 6a08
        push 8
        //006e0249 8bd7
        mov edx, edi
        //006e024b 50
        push eax
        //006e024c 6a04
        push 4
        //006e024e 6a01
        push 1
        //006e0250 ff732c
        push dword ptr [ebx + 02ch]
        //006e0253 ff7334
        push dword ptr [ebx + 034h]
        //006e0256 55
        push ebp
        //006e0257 e8146b0b00
        call gateInsertArray
        //006e025c e913ffffff
        jmp gate_006e0174
    }
}

__declspec(naked) void __fastcall gateAddStage(NativeReplaySceneGroup*,void*,NativeReplaySceneStage*,std::uint32_t) {
    __asm {
        //006e02ac 57
        push edi
        //006e02ad 56
        push esi
        //006e02ae 55
        push ebp
        //006e02af 53
        push ebx
        //006e02b0 8bf1
        mov esi, ecx
        //006e02b2 0fb66c2418
        movzx ebp, byte ptr [esp + 018h]
        //006e02b7 837c241400
        cmp dword ptr [esp + 014h], 0
        //006e02bc 0f841b010000
        je gate_006e03dd
        //006e02c2 8b7e04
        mov edi, dword ptr [esi + 4]
        //006e02c5 8d5f01
        lea ebx, [edi + 1]
        //006e02c8 8b06
        mov eax, dword ptr [esi]
        //006e02ca 3bd8
        cmp ebx, eax
        //006e02cc 7f17
        jg gate_006e02e5
        //006e02ce 8d043f
        lea eax, [edi + edi]
        //006e02d1 03c0
        add eax, eax
        //006e02d3 034608
        add eax, dword ptr [esi + 8]
        //006e02d6 8b5c2414
        mov ebx, dword ptr [esp + 014h]
        //006e02da 8918
        mov dword ptr [eax], ebx
        //006e02dc 8b5e04
        mov ebx, dword ptr [esi + 4]
        //006e02df 43
        inc ebx
        //006e02e0 895e04
        mov dword ptr [esi + 4], ebx
        //006e02e3 eb61
        jmp gate_006e0346
    gate_006e02e5:
        //006e02e5 7e1b
        jle gate_006e0302
        //006e02e7 83c307
        add ebx, 7
        //006e02ea b801000080
        mov eax, 080000001h
        //006e02ef f7eb
        imul ebx
        //006e02f1 03d3
        add edx, ebx
        //006e02f3 c1fa02
        sar edx, 2
        //006e02f6 c1fb1f
        sar ebx, 01fh
        //006e02f9 2bd3
        sub edx, ebx
        //006e02fb 03d2
        add edx, edx
        //006e02fd 03d2
        add edx, edx
        //006e02ff 8d1c12
        lea ebx, [edx + edx]
    gate_006e0302:
        //006e0302 8b7e0c
        mov edi, dword ptr [esi + 0ch]
        //006e0305 03db
        add ebx, ebx
        //006e0307 03db
        add ebx, ebx
        //006e0309 8b07
        mov eax, dword ptr [edi]
        //006e030b 8bcf
        mov ecx, edi
        //006e030d 53
        push ebx
        //006e030e ff7608
        push dword ptr [esi + 8]
        //006e0311 ff5020
        call dword ptr [eax + 020h]
        //006e0314 8bd8
        mov ebx, eax
        //006e0316 8b07
        mov eax, dword ptr [edi]
        //006e0318 8bcf
        mov ecx, edi
        //006e031a 53
        push ebx
        //006e031b ff5008
        call dword ptr [eax + 8]
        //006e031e 85db
        test ebx, ebx
        //006e0320 0f84be000000
        je gate_006e03e4
        //006e0326 c1e802
        shr eax, 2
        //006e0329 8906
        mov dword ptr [esi], eax
        //006e032b 895e08
        mov dword ptr [esi + 8], ebx
        //006e032e 8b4604
        mov eax, dword ptr [esi + 4]
        //006e0331 8bf8
        mov edi, eax
        //006e0333 03c0
        add eax, eax
        //006e0335 03c0
        add eax, eax
        //006e0337 03c3
        add eax, ebx
        //006e0339 8b5c2414
        mov ebx, dword ptr [esp + 014h]
        //006e033d 8918
        mov dword ptr [eax], ebx
        //006e033f 8b4604
        mov eax, dword ptr [esi + 4]
        //006e0342 40
        inc eax
        //006e0343 894604
        mov dword ptr [esi + 4], eax
    gate_006e0346:
        //006e0346 85ed
        test ebp, ebp
        //006e0348 0f848f000000
        je gate_006e03dd
        //006e034e 8b4e10
        mov ecx, dword ptr [esi + 010h]
        //006e0351 85c9
        test ecx, ecx
        //006e0353 7c10
        jl gate_006e0365
        //006e0355 3b4e04
        cmp ecx, dword ptr [esi + 4]
        //006e0358 7d07
        jge gate_006e0361
        //006e035a bb01000000
        mov ebx, 1
        //006e035f eb06
        jmp gate_006e0367
    gate_006e0361:
        //006e0361 33db
        xor ebx, ebx
        //006e0363 eb02
        jmp gate_006e0367
    gate_006e0365:
        //006e0365 33db
        xor ebx, ebx
    gate_006e0367:
        //006e0367 85db
        test ebx, ebx
        //006e0369 7504
        jne gate_006e036f
        //006e036b 33db
        xor ebx, ebx
        //006e036d eb06
        jmp gate_006e0375
    gate_006e036f:
        //006e036f 8b5e08
        mov ebx, dword ptr [esi + 8]
        //006e0372 8b1c8b
        mov ebx, dword ptr [ebx + ecx*4]
    gate_006e0375:
        //006e0375 85db
        test ebx, ebx
        //006e0377 7429
        je gate_006e03a2
        //006e0379 85c9
        test ecx, ecx
        //006e037b 7c10
        jl gate_006e038d
        //006e037d 3b4e04
        cmp ecx, dword ptr [esi + 4]
        //006e0380 7d07
        jge gate_006e0389
        //006e0382 bb01000000
        mov ebx, 1
        //006e0387 eb06
        jmp gate_006e038f
    gate_006e0389:
        //006e0389 33db
        xor ebx, ebx
        //006e038b eb02
        jmp gate_006e038f
    gate_006e038d:
        //006e038d 33db
        xor ebx, ebx
    gate_006e038f:
        //006e038f 85db
        test ebx, ebx
        //006e0391 7504
        jne gate_006e0397
        //006e0393 33c9
        xor ecx, ecx
        //006e0395 eb06
        jmp gate_006e039d
    gate_006e0397:
        //006e0397 8b5e08
        mov ebx, dword ptr [esi + 8]
        //006e039a 8b0c8b
        mov ecx, dword ptr [ebx + ecx*4]
    gate_006e039d:
        //006e039d 8b19
        mov ebx, dword ptr [ecx]
        //006e039f ff5314
        call dword ptr [ebx + 014h]
    gate_006e03a2:
        //006e03a2 897e10
        mov dword ptr [esi + 010h], edi
        //006e03a5 83ffff
        cmp edi, -1
        //006e03a8 7433
        je gate_006e03dd
        //006e03aa 85ff
        test edi, edi
        //006e03ac 7c10
        jl gate_006e03be
        //006e03ae 3b7e04
        cmp edi, dword ptr [esi + 4]
        //006e03b1 7d07
        jge gate_006e03ba
        //006e03b3 bb01000000
        mov ebx, 1
        //006e03b8 eb06
        jmp gate_006e03c0
    gate_006e03ba:
        //006e03ba 33db
        xor ebx, ebx
        //006e03bc eb02
        jmp gate_006e03c0
    gate_006e03be:
        //006e03be 33db
        xor ebx, ebx
    gate_006e03c0:
        //006e03c0 85db
        test ebx, ebx
        //006e03c2 7504
        jne gate_006e03c8
        //006e03c4 33db
        xor ebx, ebx
        //006e03c6 eb06
        jmp gate_006e03ce
    gate_006e03c8:
        //006e03c8 8b5e08
        mov ebx, dword ptr [esi + 8]
        //006e03cb 8b1cbb
        mov ebx, dword ptr [ebx + edi*4]
    gate_006e03ce:
        //006e03ce 85db
        test ebx, ebx
        //006e03d0 740b
        je gate_006e03dd
        //006e03d2 8b5608
        mov edx, dword ptr [esi + 8]
        //006e03d5 8b0cba
        mov ecx, dword ptr [edx + edi*4]
        //006e03d8 8b01
        mov eax, dword ptr [ecx]
        //006e03da ff5010
        call dword ptr [eax + 010h]
    gate_006e03dd:
        //006e03dd 5b
        pop ebx
        //006e03de 5d
        pop ebp
        //006e03df 5e
        pop esi
        //006e03e0 5f
        pop edi
        //006e03e1 c20800
        ret 8
    gate_006e03e4:
        //006e03e4 8d4e08
        lea ecx, [esi + 8]
        //006e03e7 8d5e04
        lea ebx, [esi + 4]
        //006e03ea 8d442414
        lea eax, [esp + 014h]
        //006e03ee 6a08
        push 8
        //006e03f0 8bd6
        mov edx, esi
        //006e03f2 50
        push eax
        //006e03f3 6a04
        push 4
        //006e03f5 6a01
        push 1
        //006e03f7 ff7604
        push dword ptr [esi + 4]
        //006e03fa ff760c
        push dword ptr [esi + 0ch]
        //006e03fd 53
        push ebx
        //006e03fe e86d690b00
        call gateInsertArray
        //006e0403 8bf8
        mov edi, eax
        //006e0405 e93cffffff
        jmp gate_006e0346
    }
}

__declspec(naked) void __fastcall gateClearGroup(NativeReplaySceneGroup*) {
    __asm {
        //006dfc6c 53
        push ebx
        //006dfc6d 56
        push esi
        //006dfc6e 8bd9
        mov ebx, ecx
        //006dfc70 33c9
        xor ecx, ecx
        //006dfc72 8b5304
        mov edx, dword ptr [ebx + 4]
        //006dfc75 85d2
        test edx, edx
        //006dfc77 7e43
        jle gate_006dfcbc
        //006dfc79 8b4308
        mov eax, dword ptr [ebx + 8]
        //006dfc7c 893424
        mov dword ptr [esp], esi
        //006dfc7f 8bf1
        mov esi, ecx
    gate_006dfc81:
        //006dfc81 8b0cb0
        mov ecx, dword ptr [eax + esi*4]
        //006dfc84 85c9
        test ecx, ecx
        //006dfc86 740b
        je gate_006dfc93
        //006dfc88 e8eb000000
        call gateReleaseStage
        //006dfc8d 8b5304
        mov edx, dword ptr [ebx + 4]
        //006dfc90 8b4308
        mov eax, dword ptr [ebx + 8]
    gate_006dfc93:
        //006dfc93 46
        inc esi
        //006dfc94 3bf2
        cmp esi, edx
        //006dfc96 7ce9
        jl gate_006dfc81
        //006dfc98 8b3424
        mov esi, dword ptr [esp]
    gate_006dfc9b:
        //006dfc9b 85c0
        test eax, eax
        //006dfc9d 7409
        je gate_006dfca8
        //006dfc9f 8b4b0c
        mov ecx, dword ptr [ebx + 0ch]
        //006dfca2 8b11
        mov edx, dword ptr [ecx]
        //006dfca4 50
        push eax
        //006dfca5 ff5224
        call dword ptr [edx + 024h]
    gate_006dfca8:
        //006dfca8 33c0
        xor eax, eax
        //006dfcaa 894308
        mov dword ptr [ebx + 8], eax
        //006dfcad 894304
        mov dword ptr [ebx + 4], eax
        //006dfcb0 8903
        mov dword ptr [ebx], eax
        //006dfcb2 c74310ffffffff
        mov dword ptr [ebx + 010h], 0ffffffffh
        //006dfcb9 59
        pop ecx
        //006dfcba 5b
        pop ebx
        //006dfcbb c3
        ret
    gate_006dfcbc:
        //006dfcbc 8b4308
        mov eax, dword ptr [ebx + 8]
        //006dfcbf ebda
        jmp gate_006dfc9b
    }
}

__declspec(naked) void __fastcall gateClear(NativeCameraGateBacking*) {
    __asm {
        //006e0064 53
        push ebx
        //006e0065 56
        push esi
        //006e0066 8bd9
        mov ebx, ecx
        //006e0068 33c9
        xor ecx, ecx
        //006e006a c74338ffffffff
        mov dword ptr [ebx + 038h], 0ffffffffh
        //006e0071 8b432c
        mov eax, dword ptr [ebx + 02ch]
        //006e0074 85c0
        test eax, eax
        //006e0076 7e44
        jle gate_006e00bc
        //006e0078 8b5330
        mov edx, dword ptr [ebx + 030h]
        //006e007b 893424
        mov dword ptr [esp], esi
        //006e007e 8bf1
        mov esi, ecx
    gate_006e0080:
        //006e0080 8b0cb2
        mov ecx, dword ptr [edx + esi*4]
        //006e0083 85c9
        test ecx, ecx
        //006e0085 740f
        je gate_006e0096
        //006e0087 740d
        je gate_006e0096
        //006e0089 6a01
        push 1
        //006e008b e858fbffff
        call gateDestroyGroup
        //006e0090 8b432c
        mov eax, dword ptr [ebx + 02ch]
        //006e0093 8b5330
        mov edx, dword ptr [ebx + 030h]
    gate_006e0096:
        //006e0096 46
        inc esi
        //006e0097 3bf0
        cmp esi, eax
        //006e0099 7ce5
        jl gate_006e0080
        //006e009b 8b3424
        mov esi, dword ptr [esp]
    gate_006e009e:
        //006e009e 85d2
        test edx, edx
        //006e00a0 7409
        je gate_006e00ab
        //006e00a2 8b4b34
        mov ecx, dword ptr [ebx + 034h]
        //006e00a5 8b01
        mov eax, dword ptr [ecx]
        //006e00a7 52
        push edx
        //006e00a8 ff5024
        call dword ptr [eax + 024h]
    gate_006e00ab:
        //006e00ab 33c0
        xor eax, eax
        //006e00ad 894330
        mov dword ptr [ebx + 030h], eax
        //006e00b0 89432c
        mov dword ptr [ebx + 02ch], eax
        //006e00b3 894328
        mov dword ptr [ebx + 028h], eax
        //006e00b6 89433c
        mov dword ptr [ebx + 03ch], eax
        //006e00b9 59
        pop ecx
        //006e00ba 5b
        pop ebx
        //006e00bb c3
        ret
    gate_006e00bc:
        //006e00bc 8b5330
        mov edx, dword ptr [ebx + 030h]
        //006e00bf ebdd
        jmp gate_006e009e
    }
}

__declspec(naked) void __fastcall gateForward04(NativeCameraGateBacking*,void*,std::uint32_t) {
    __asm {
        //006e0df8 8b493c
        mov ecx, dword ptr [ecx + 03ch]
        //006e0dfb 85c9
        test ecx, ecx
        //006e0dfd 7409
        je gate_006e0e08
        //006e0dff 8b01
        mov eax, dword ptr [ecx]
        //006e0e01 ff742404
        push dword ptr [esp + 4]
        //006e0e05 ff5004
        call dword ptr [eax + 4]
    gate_006e0e08:
        //006e0e08 c20400
        ret 4
    }
}

__declspec(naked) NativeReplayCameraController* __fastcall gateController(NativeCameraGateBacking*) {
    __asm {
        //006e0d44 8b493c
        mov ecx, dword ptr [ecx + 03ch]
        //006e0d47 85c9
        test ecx, ecx
        //006e0d49 7406
        je gate_006e0d51
        //006e0d4b 8b01
        mov eax, dword ptr [ecx]
        //006e0d4d ff5008
        call dword ptr [eax + 8]
        //006e0d50 c3
        ret
    gate_006e0d51:
        //006e0d51 33c0
        xor eax, eax
        //006e0d53 c3
        ret
    }
}

__declspec(naked) void __fastcall gateStart(NativeCameraGateBacking*) {
    __asm {
        //006e0d54 8b493c
        mov ecx, dword ptr [ecx + 03ch]
        //006e0d57 85c9
        test ecx, ecx
        //006e0d59 7405
        je gate_006e0d60
        //006e0d5b 8b01
        mov eax, dword ptr [ecx]
        //006e0d5d ff5010
        call dword ptr [eax + 010h]
    gate_006e0d60:
        //006e0d60 c3
        ret
    }
}

__declspec(naked) void __fastcall gateStop(NativeCameraGateBacking*) {
    __asm {
        //006e0d64 8b493c
        mov ecx, dword ptr [ecx + 03ch]
        //006e0d67 85c9
        test ecx, ecx
        //006e0d69 7405
        je gate_006e0d70
        //006e0d6b 8b01
        mov eax, dword ptr [ecx]
        //006e0d6d ff5014
        call dword ptr [eax + 014h]
    gate_006e0d70:
        //006e0d70 c3
        ret
    }
}

__declspec(naked) void __fastcall gateForward18(NativeCameraGateBacking*,void*,std::uint32_t) {
    __asm {
        //006e0d74 8b493c
        mov ecx, dword ptr [ecx + 03ch]
        //006e0d77 85c9
        test ecx, ecx
        //006e0d79 7409
        je gate_006e0d84
        //006e0d7b 8b01
        mov eax, dword ptr [ecx]
        //006e0d7d ff742404
        push dword ptr [esp + 4]
        //006e0d81 ff5018
        call dword ptr [eax + 018h]
    gate_006e0d84:
        //006e0d84 c20400
        ret 4
    }
}

__declspec(naked) void __fastcall gateForward1C(NativeCameraGateBacking*,void*,std::uint32_t,std::uint32_t) {
    __asm {
        //006e0d88 8b493c
        mov ecx, dword ptr [ecx + 03ch]
        //006e0d8b 85c9
        test ecx, ecx
        //006e0d8d 740d
        je gate_006e0d9c
        //006e0d8f 8b01
        mov eax, dword ptr [ecx]
        //006e0d91 ff742408
        push dword ptr [esp + 8]
        //006e0d95 ff742408
        push dword ptr [esp + 8]
        //006e0d99 ff501c
        call dword ptr [eax + 01ch]
    gate_006e0d9c:
        //006e0d9c c20800
        ret 8
    }
}

__declspec(naked) void __fastcall gateForward20(NativeCameraGateBacking*,void*,std::uint32_t) {
    __asm {
        //006e0da0 8b493c
        mov ecx, dword ptr [ecx + 03ch]
        //006e0da3 85c9
        test ecx, ecx
        //006e0da5 7409
        je gate_006e0db0
        //006e0da7 8b01
        mov eax, dword ptr [ecx]
        //006e0da9 ff742404
        push dword ptr [esp + 4]
        //006e0dad ff5020
        call dword ptr [eax + 020h]
    gate_006e0db0:
        //006e0db0 c20400
        ret 4
    }
}

__declspec(naked) std::uint32_t __fastcall gateForward2C(NativeCameraGateBacking*,void*,std::uint32_t) {
    __asm {
        //006e0db4 8b493c
        mov ecx, dword ptr [ecx + 03ch]
        //006e0db7 85c9
        test ecx, ecx
        //006e0db9 740c
        je gate_006e0dc7
        //006e0dbb 8b01
        mov eax, dword ptr [ecx]
        //006e0dbd ff742404
        push dword ptr [esp + 4]
        //006e0dc1 ff502c
        call dword ptr [eax + 02ch]
        //006e0dc4 c20400
        ret 4
    gate_006e0dc7:
        //006e0dc7 b801000000
        mov eax, 1
        //006e0dcc c20400
        ret 4
    }
}

__declspec(naked) void __fastcall gateForward30(NativeCameraGateBacking*) {
    __asm {
        //006e0dd0 8b493c
        mov ecx, dword ptr [ecx + 03ch]
        //006e0dd3 85c9
        test ecx, ecx
        //006e0dd5 7405
        je gate_006e0ddc
        //006e0dd7 8b01
        mov eax, dword ptr [ecx]
        //006e0dd9 ff5030
        call dword ptr [eax + 030h]
    gate_006e0ddc:
        //006e0ddc c3
        ret
    }
}
