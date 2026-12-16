//Pinned original809F75B584C6C06D16B0843903C9D98CE7E6C0BFA993EAFF883AE0C053E9F724.
//Exact normal bodies; direct calls and the two process-cell operands relocate.
//OriginalFH3 local object lifetimes are composed by the C++ owner, not copied.
NativeReplaySceneGroup* __fastcall activationSelectedGroup(NativeCameraGateBacking*);
NativeReplaySceneStage* __fastcall activationGroupStage(NativeReplaySceneGroup*,void*,std::int32_t);
std::uint8_t __fastcall activationSelectStage(NativeReplaySceneGroup*,void*,NativeReplaySceneStage*);
void __fastcall activationValidateStage(NativeCameraGateBacking*,void*,std::uint32_t);
void __fastcall activationSelectFirst(NativeCameraGateBacking*,void*,std::uint32_t);
void __fastcall activationGroupFirst(NativeReplaySceneGroup*,void*,std::uint32_t);

__declspec(naked) NativeReplaySceneGroup* __fastcall activationSelectedGroup(NativeCameraGateBacking*) {
    __asm {
        //006e085c 8b4138
        mov eax, dword ptr [ecx + 038h]
        //006e085f 83f8ff
        cmp eax, -1
        //006e0862 7407
        je activation_006e086b
        //006e0864 8b5130
        mov edx, dword ptr [ecx + 030h]
        //006e0867 8b0482
        mov eax, dword ptr [edx + eax*4]
        //006e086a c3
        ret
    activation_006e086b:
        //006e086b 33c0
        xor eax, eax
        //006e086d c3
        ret
    }
}

__declspec(naked) NativeReplaySceneStage* __fastcall activationGroupStage(NativeReplaySceneGroup*,void*,std::int32_t) {
    __asm {
        //006dfd98 57
        push edi
        //006dfd99 8b7904
        mov edi, dword ptr [ecx + 4]
        //006dfd9c 85ff
        test edi, edi
        //006dfd9e 7e11
        jle activation_006dfdb1
        //006dfda0 8b442408
        mov eax, dword ptr [esp + 8]
        //006dfda4 8b4908
        mov ecx, dword ptr [ecx + 8]
        //006dfda7 99
        cdq
        //006dfda8 f7ff
        idiv edi
        //006dfdaa 8b0491
        mov eax, dword ptr [ecx + edx*4]
        //006dfdad 5f
        pop edi
        //006dfdae c20400
        ret 4
    activation_006dfdb1:
        //006dfdb1 33c0
        xor eax, eax
        //006dfdb3 5f
        pop edi
        //006dfdb4 c20400
        ret 4
    }
}

__declspec(naked) std::uint8_t __fastcall activationSelectStage(NativeReplaySceneGroup*,void*,NativeReplaySceneStage*) {
    __asm {
        //006dfe58 57
        push edi
        //006dfe59 56
        push esi
        //006dfe5a 55
        push ebp
        //006dfe5b 53
        push ebx
        //006dfe5c 8bf1
        mov esi, ecx
        //006dfe5e 33ed
        xor ebp, ebp
        //006dfe60 8b5604
        mov edx, dword ptr [esi + 4]
        //006dfe63 85d2
        test edx, edx
        //006dfe65 7e15
        jle activation_006dfe7c
        //006dfe67 8b4608
        mov eax, dword ptr [esi + 8]
    activation_006dfe6a:
        //006dfe6a 8d5c2d00
        lea ebx, [ebp + ebp]
        //006dfe6e 8b3ca8
        mov edi, dword ptr [eax + ebp*4]
        //006dfe71 3b7c2414
        cmp edi, dword ptr [esp + 014h]
        //006dfe75 740e
        je activation_006dfe85
        //006dfe77 45
        inc ebp
        //006dfe78 3bea
        cmp ebp, edx
        //006dfe7a 7cee
        jl activation_006dfe6a
    activation_006dfe7c:
        //006dfe7c 33c0
        xor eax, eax
        //006dfe7e 5b
        pop ebx
        //006dfe7f 5d
        pop ebp
        //006dfe80 5e
        pop esi
        //006dfe81 5f
        pop edi
        //006dfe82 c20400
        ret 4
    activation_006dfe85:
        //006dfe85 8b4e10
        mov ecx, dword ptr [esi + 010h]
        //006dfe88 85c9
        test ecx, ecx
        //006dfe8a 7c0f
        jl activation_006dfe9b
        //006dfe8c 3bca
        cmp ecx, edx
        //006dfe8e 7d07
        jge activation_006dfe97
        //006dfe90 bf01000000
        mov edi, 1
        //006dfe95 eb06
        jmp activation_006dfe9d
    activation_006dfe97:
        //006dfe97 33ff
        xor edi, edi
        //006dfe99 eb02
        jmp activation_006dfe9d
    activation_006dfe9b:
        //006dfe9b 33ff
        xor edi, edi
    activation_006dfe9d:
        //006dfe9d 85ff
        test edi, edi
        //006dfe9f 7504
        jne activation_006dfea5
        //006dfea1 33ff
        xor edi, edi
        //006dfea3 eb03
        jmp activation_006dfea8
    activation_006dfea5:
        //006dfea5 8b3c88
        mov edi, dword ptr [eax + ecx*4]
    activation_006dfea8:
        //006dfea8 85ff
        test edi, edi
        //006dfeaa 7425
        je activation_006dfed1
        //006dfeac 85c9
        test ecx, ecx
        //006dfeae 7c0f
        jl activation_006dfebf
        //006dfeb0 3bca
        cmp ecx, edx
        //006dfeb2 7d07
        jge activation_006dfebb
        //006dfeb4 ba01000000
        mov edx, 1
        //006dfeb9 eb06
        jmp activation_006dfec1
    activation_006dfebb:
        //006dfebb 33d2
        xor edx, edx
        //006dfebd eb02
        jmp activation_006dfec1
    activation_006dfebf:
        //006dfebf 33d2
        xor edx, edx
    activation_006dfec1:
        //006dfec1 85d2
        test edx, edx
        //006dfec3 7504
        jne activation_006dfec9
        //006dfec5 33c9
        xor ecx, ecx
        //006dfec7 eb03
        jmp activation_006dfecc
    activation_006dfec9:
        //006dfec9 8b0c88
        mov ecx, dword ptr [eax + ecx*4]
    activation_006dfecc:
        //006dfecc 8b01
        mov eax, dword ptr [ecx]
        //006dfece ff5014
        call dword ptr [eax + 014h]
    activation_006dfed1:
        //006dfed1 896e10
        mov dword ptr [esi + 010h], ebp
        //006dfed4 83fdff
        cmp ebp, -1
        //006dfed7 7433
        je activation_006dff0c
        //006dfed9 85ed
        test ebp, ebp
        //006dfedb 7c10
        jl activation_006dfeed
        //006dfedd 3b6e04
        cmp ebp, dword ptr [esi + 4]
        //006dfee0 7d07
        jge activation_006dfee9
        //006dfee2 b801000000
        mov eax, 1
        //006dfee7 eb06
        jmp activation_006dfeef
    activation_006dfee9:
        //006dfee9 33c0
        xor eax, eax
        //006dfeeb eb02
        jmp activation_006dfeef
    activation_006dfeed:
        //006dfeed 33c0
        xor eax, eax
    activation_006dfeef:
        //006dfeef 85c0
        test eax, eax
        //006dfef1 7504
        jne activation_006dfef7
        //006dfef3 33c0
        xor eax, eax
        //006dfef5 eb06
        jmp activation_006dfefd
    activation_006dfef7:
        //006dfef7 8b4608
        mov eax, dword ptr [esi + 8]
        //006dfefa 8b0458
        mov eax, dword ptr [eax + ebx*2]
    activation_006dfefd:
        //006dfefd 85c0
        test eax, eax
        //006dfeff 740b
        je activation_006dff0c
        //006dff01 8b4608
        mov eax, dword ptr [esi + 8]
        //006dff04 8b0c58
        mov ecx, dword ptr [eax + ebx*2]
        //006dff07 8b11
        mov edx, dword ptr [ecx]
        //006dff09 ff5210
        call dword ptr [edx + 010h]
    activation_006dff0c:
        //006dff0c b801000000
        mov eax, 1
        //006dff11 5b
        pop ebx
        //006dff12 5d
        pop ebp
        //006dff13 5e
        pop esi
        //006dff14 5f
        pop edi
        //006dff15 c20400
        ret 4
    }
}

__declspec(naked) void __fastcall activationValidateStage(NativeCameraGateBacking*,void*,std::uint32_t) {
    __asm {
        //006e074c 8b542404
        mov edx, dword ptr [esp + 4]
        //006e0750 8b413c
        mov eax, dword ptr [ecx + 03ch]
        //006e0753 85c0
        test eax, eax
        //006e0755 7405
        je activation_006e075c
        //006e0757 855004
        test dword ptr [eax + 4], edx
        //006e075a 7506
        jne activation_006e0762
    activation_006e075c:
        //006e075c 52
        push edx
        //006e075d e806000000
        call activationSelectFirst
    activation_006e0762:
        //006e0762 c20400
        ret 4
    }
}

__declspec(naked) void __fastcall activationSelectFirst(NativeCameraGateBacking*,void*,std::uint32_t) {
    __asm {
        //006e0768 8b5138
        mov edx, dword ptr [ecx + 038h]
        //006e076b 83faff
        cmp edx, -1
        //006e076e 740f
        je activation_006e077f
        //006e0770 8b4130
        mov eax, dword ptr [ecx + 030h]
        //006e0773 8b0c90
        mov ecx, dword ptr [eax + edx*4]
        //006e0776 ff742404
        push dword ptr [esp + 4]
        //006e077a e805000000
        call activationGroupFirst
    activation_006e077f:
        //006e077f c20400
        ret 4
    }
}

__declspec(naked) void __fastcall activationGroupFirst(NativeReplaySceneGroup*,void*,std::uint32_t) {
    __asm {
        //006e0784 57
        push edi
        //006e0785 56
        push esi
        //006e0786 55
        push ebp
        //006e0787 8bf1
        mov esi, ecx
        //006e0789 8b4c2410
        mov ecx, dword ptr [esp + 010h]
        //006e078d 33ed
        xor ebp, ebp
        //006e078f 8b4604
        mov eax, dword ptr [esi + 4]
        //006e0792 85c0
        test eax, eax
        //006e0794 741d
        je activation_006e07b3
        //006e0796 7e14
        jle activation_006e07ac
        //006e0798 8b5608
        mov edx, dword ptr [esi + 8]
    activation_006e079b:
        //006e079b 8b3caa
        mov edi, dword ptr [edx + ebp*4]
        //006e079e 854f04
        test dword ptr [edi + 4], ecx
        //006e07a1 7515
        jne activation_006e07b8
        //006e07a3 45
        inc ebp
        //006e07a4 85ed
        test ebp, ebp
        //006e07a6 7c04
        jl activation_006e07ac
        //006e07a8 3be8
        cmp ebp, eax
        //006e07aa 7cef
        jl activation_006e079b
    activation_006e07ac:
        //006e07ac bdffffffff
        mov ebp, 0ffffffffh
        //006e07b1 eb05
        jmp activation_006e07b8
    activation_006e07b3:
        //006e07b3 bdffffffff
        mov ebp, 0ffffffffh
    activation_006e07b8:
        //006e07b8 83fdff
        cmp ebp, -1
        //006e07bb 0f8495000000
        je activation_006e0856
        //006e07c1 8b5610
        mov edx, dword ptr [esi + 010h]
        //006e07c4 3bd5
        cmp edx, ebp
        //006e07c6 0f848a000000
        je activation_006e0856
        //006e07cc 85d2
        test edx, edx
        //006e07ce 7c0f
        jl activation_006e07df
        //006e07d0 3bd0
        cmp edx, eax
        //006e07d2 7d07
        jge activation_006e07db
        //006e07d4 b901000000
        mov ecx, 1
        //006e07d9 eb06
        jmp activation_006e07e1
    activation_006e07db:
        //006e07db 33c9
        xor ecx, ecx
        //006e07dd eb02
        jmp activation_006e07e1
    activation_006e07df:
        //006e07df 33c9
        xor ecx, ecx
    activation_006e07e1:
        //006e07e1 85c9
        test ecx, ecx
        //006e07e3 7504
        jne activation_006e07e9
        //006e07e5 33c9
        xor ecx, ecx
        //006e07e7 eb06
        jmp activation_006e07ef
    activation_006e07e9:
        //006e07e9 8b4e08
        mov ecx, dword ptr [esi + 8]
        //006e07ec 8b0c91
        mov ecx, dword ptr [ecx + edx*4]
    activation_006e07ef:
        //006e07ef 85c9
        test ecx, ecx
        //006e07f1 7428
        je activation_006e081b
        //006e07f3 85d2
        test edx, edx
        //006e07f5 7c0f
        jl activation_006e0806
        //006e07f7 3bd0
        cmp edx, eax
        //006e07f9 7d07
        jge activation_006e0802
        //006e07fb b801000000
        mov eax, 1
        //006e0800 eb06
        jmp activation_006e0808
    activation_006e0802:
        //006e0802 33c0
        xor eax, eax
        //006e0804 eb02
        jmp activation_006e0808
    activation_006e0806:
        //006e0806 33c0
        xor eax, eax
    activation_006e0808:
        //006e0808 85c0
        test eax, eax
        //006e080a 7504
        jne activation_006e0810
        //006e080c 33c9
        xor ecx, ecx
        //006e080e eb06
        jmp activation_006e0816
    activation_006e0810:
        //006e0810 8b4608
        mov eax, dword ptr [esi + 8]
        //006e0813 8b0c90
        mov ecx, dword ptr [eax + edx*4]
    activation_006e0816:
        //006e0816 8b01
        mov eax, dword ptr [ecx]
        //006e0818 ff5014
        call dword ptr [eax + 014h]
    activation_006e081b:
        //006e081b 896e10
        mov dword ptr [esi + 010h], ebp
        //006e081e 83fdff
        cmp ebp, -1
        //006e0821 7433
        je activation_006e0856
        //006e0823 85ed
        test ebp, ebp
        //006e0825 7c10
        jl activation_006e0837
        //006e0827 3b6e04
        cmp ebp, dword ptr [esi + 4]
        //006e082a 7d07
        jge activation_006e0833
        //006e082c b801000000
        mov eax, 1
        //006e0831 eb06
        jmp activation_006e0839
    activation_006e0833:
        //006e0833 33c0
        xor eax, eax
        //006e0835 eb02
        jmp activation_006e0839
    activation_006e0837:
        //006e0837 33c0
        xor eax, eax
    activation_006e0839:
        //006e0839 85c0
        test eax, eax
        //006e083b 7504
        jne activation_006e0841
        //006e083d 33c0
        xor eax, eax
        //006e083f eb06
        jmp activation_006e0847
    activation_006e0841:
        //006e0841 8b4608
        mov eax, dword ptr [esi + 8]
        //006e0844 8b04a8
        mov eax, dword ptr [eax + ebp*4]
    activation_006e0847:
        //006e0847 85c0
        test eax, eax
        //006e0849 740b
        je activation_006e0856
        //006e084b 8b4608
        mov eax, dword ptr [esi + 8]
        //006e084e 8b0ca8
        mov ecx, dword ptr [eax + ebp*4]
        //006e0851 8b11
        mov edx, dword ptr [ecx]
        //006e0853 ff5210
        call dword ptr [edx + 010h]
    activation_006e0856:
        //006e0856 5d
        pop ebp
        //006e0857 5e
        pop esi
        //006e0858 5f
        pop edi
        //006e0859 c20400
        ret 4
    }
}

__declspec(naked) void __fastcall activationVehicleScratch(NativeScoreVehicle*,
    NativeScoreTransform*,float,float) {
    __asm {
        push ebp
        mov ebp,esp
        sub esp,0248h
        push ebx
        push esi
        push edi
        mov dword ptr [ebp-0244h],ecx
        mov dword ptr [ebp-0248h],edx
        mov eax,dword ptr [ebp+8]
        mov dword ptr [ebp-08ch],eax
        mov eax,dword ptr [ebp+0ch]
        mov dword ptr [ebp-090h],eax
        //00490334 d98574ffffff
        fld dword ptr [ebp - 08ch]
        //0049033a 33c0
        xor eax, eax
        //0049033c 8985c0feffff
        mov dword ptr [ebp - 0140h], eax
        //00490342 8985c4feffff
        mov dword ptr [ebp - 013ch], eax
        //00490348 8985c8feffff
        mov dword ptr [ebp - 0138h], eax
        //0049034e 8985ccfeffff
        mov dword ptr [ebp - 0134h], eax
        //00490354 8985d0feffff
        mov dword ptr [ebp - 0130h], eax
        //0049035a 8985d4feffff
        mov dword ptr [ebp - 012ch], eax
        //00490360 8985d8feffff
        mov dword ptr [ebp - 0128h], eax
        //00490366 8985dcfeffff
        mov dword ptr [ebp - 0124h], eax
        //0049036c 8985e0feffff
        mov dword ptr [ebp - 0120h], eax
        //00490372 8985e4feffff
        mov dword ptr [ebp - 011ch], eax
        //00490378 8985e8feffff
        mov dword ptr [ebp - 0118h], eax
        //0049037e 8985ecfeffff
        mov dword ptr [ebp - 0114h], eax
        //00490384 ba0000803f
        mov edx, 03f800000h
        //00490389 8995d0feffff
        mov dword ptr [ebp - 0130h], edx
        //0049038f d8158cad8f00
        fcom dword ptr [activationZero]
        //00490395 dfe0
        fnstsw ax
        //00490397 9e
        sahf
        //00490398 0f84c70a0000
        je activation_00490e65
        //0049039e d9fb
        fsincos
        //004903a0 d995c0feffff
        fst dword ptr [ebp - 0140h]
        //004903a6 d99de0feffff
        fstp dword ptr [ebp - 0120h]
        //004903ac d995c8feffff
        fst dword ptr [ebp - 0138h]
        //004903b2 d9e0
        fchs
        //004903b4 d99dd8feffff
        fstp dword ptr [ebp - 0128h]
    activation_004903ba:
        //004903ba d98570ffffff
        fld dword ptr [ebp - 090h]
        //004903c0 33c0
        xor eax, eax
        //004903c2 898590feffff
        mov dword ptr [ebp - 0170h], eax
        //004903c8 898594feffff
        mov dword ptr [ebp - 016ch], eax
        //004903ce 898598feffff
        mov dword ptr [ebp - 0168h], eax
        //004903d4 89859cfeffff
        mov dword ptr [ebp - 0164h], eax
        //004903da 8985a0feffff
        mov dword ptr [ebp - 0160h], eax
        //004903e0 8985a4feffff
        mov dword ptr [ebp - 015ch], eax
        //004903e6 8985a8feffff
        mov dword ptr [ebp - 0158h], eax
        //004903ec 8985acfeffff
        mov dword ptr [ebp - 0154h], eax
        //004903f2 8985b0feffff
        mov dword ptr [ebp - 0150h], eax
        //004903f8 8985b4feffff
        mov dword ptr [ebp - 014ch], eax
        //004903fe 8985b8feffff
        mov dword ptr [ebp - 0148h], eax
        //00490404 8985bcfeffff
        mov dword ptr [ebp - 0144h], eax
        //0049040a ba0000803f
        mov edx, 03f800000h
        //0049040f 899590feffff
        mov dword ptr [ebp - 0170h], edx
        //00490415 d8158cad8f00
        fcom dword ptr [activationZero]
        //0049041b dfe0
        fnstsw ax
        //0049041d 9e
        sahf
        //0049041e 0f842e0a0000
        je activation_00490e52
        //00490424 d9fb
        fsincos
        //00490426 d995b0feffff
        fst dword ptr [ebp - 0150h]
        //0049042c d99da0feffff
        fstp dword ptr [ebp - 0160h]
        //00490432 d995acfeffff
        fst dword ptr [ebp - 0154h]
        //00490438 d9e0
        fchs
        //0049043a d99da4feffff
        fstp dword ptr [ebp - 015ch]
    activation_00490440:
        //00490440 8b0d18189300
        mov ecx, dword ptr [ebp - 0244h]
        //00490446 e86da8ffff
        call VehicleSelectedSegment
        //0049044b 8bf0
        mov esi, eax
        //0049044d 8b1518189300
        mov edx, dword ptr [ebp - 0244h]
        //00490453 8d9d60feffff
        lea ebx, [ebp - 01a0h]
        //00490459 8bce
        mov ecx, esi
        //0049045b ffb2c4010000
        push dword ptr [edx + 01c4h]
        //00490461 53
        push ebx
        //00490462 e88909feff
        call VehicleBodyTransform
        //00490467 d98560feffff
        fld dword ptr [ebp - 01a0h]
        //0049046d d9c0
        fld st(0)
        //0049046f d986a8000000
        fld dword ptr [esi + 0a8h]
        //00490475 dcc9
        fmul st(1), st(0)
        //00490477 d9856cfeffff
        fld dword ptr [ebp - 0194h]
        //0049047d d9c0
        fld st(0)
        //0049047f d986ac000000
        fld dword ptr [esi + 0ach]
        //00490485 dcc9
        fmul st(1), st(0)
        //00490487 d9c9
        fxch st(1)
        //00490489 dec4
        faddp st(4), st(0)
        //0049048b d98578feffff
        fld dword ptr [ebp - 0188h]
        //00490491 d9c0
        fld st(0)
        //00490493 d9c1
        fld st(1)
        //00490495 d9c9
        fxch st(1)
        //00490497 d88eb0000000
        fmul dword ptr [esi + 0b0h]
        //0049049d dec6
        faddp st(6), st(0)
        //0049049f d9c3
        fld st(3)
        //004904a1 d9ce
        fxch st(6)
        //004904a3 d99dd0fdffff
        fstp dword ptr [ebp - 0230h]
        //004904a9 d9c6
        fld st(6)
        //004904ab d88eb4000000
        fmul dword ptr [esi + 0b4h]
        //004904b1 d9ce
        fxch st(6)
        //004904b3 d88eb8000000
        fmul dword ptr [esi + 0b8h]
        //004904b9 dec6
        faddp st(6), st(0)
        //004904bb d9c1
        fld st(1)
        //004904bd d88ebc000000
        fmul dword ptr [esi + 0bch]
        //004904c3 dec6
        faddp st(6), st(0)
        //004904c5 d9c6
        fld st(6)
        //004904c7 d9ce
        fxch st(6)
        //004904c9 d99ddcfdffff
        fstp dword ptr [ebp - 0224h]
        //004904cf d9c3
        fld st(3)
        //004904d1 d9ce
        fxch st(6)
        //004904d3 d88ec0000000
        fmul dword ptr [esi + 0c0h]
        //004904d9 d9ce
        fxch st(6)
        //004904db d88ec4000000
        fmul dword ptr [esi + 0c4h]
        //004904e1 dec6
        faddp st(6), st(0)
        //004904e3 d986c8000000
        fld dword ptr [esi + 0c8h]
        //004904e9 dcc9
        fmul st(1), st(0)
        //004904eb d9c9
        fxch st(1)
        //004904ed dec6
        faddp st(6), st(0)
        //004904ef d9cd
        fxch st(5)
        //004904f1 d99de8fdffff
        fstp dword ptr [ebp - 0218h]
        //004904f7 d986cc000000
        fld dword ptr [esi + 0cch]
        //004904fd dcce
        fmul st(6), st(0)
        //004904ff d9ce
        fxch st(6)
        //00490501 d88584feffff
        fadd dword ptr [ebp - 017ch]
        //00490507 d9cb
        fxch st(3)
        //00490509 d88ed0000000
        fmul dword ptr [esi + 0d0h]
        //0049050f dec3
        faddp st(3), st(0)
        //00490511 d88ed4000000
        fmul dword ptr [esi + 0d4h]
        //00490517 dec2
        faddp st(2), st(0)
        //00490519 d9c9
        fxch st(1)
        //0049051b d99df4fdffff
        fstp dword ptr [ebp - 020ch]
        //00490521 d98564feffff
        fld dword ptr [ebp - 019ch]
        //00490527 d9c0
        fld st(0)
        //00490529 decb
        fmulp st(3), st(0)
        //0049052b d98570feffff
        fld dword ptr [ebp - 0190h]
        //00490531 d9c0
        fld st(0)
        //00490533 decb
        fmulp st(3), st(0)
        //00490535 d9ca
        fxch st(2)
        //00490537 dec3
        faddp st(3), st(0)
        //00490539 d9c1
        fld st(1)
        //0049053b d9857cfeffff
        fld dword ptr [ebp - 0184h]
        //00490541 d9c0
        fld st(0)
        //00490543 d88eb0000000
        fmul dword ptr [esi + 0b0h]
        //00490549 dec5
        faddp st(5), st(0)
        //0049054b d9c3
        fld st(3)
        //0049054d d9cd
        fxch st(5)
        //0049054f d99dd4fdffff
        fstp dword ptr [ebp - 022ch]
        //00490555 d9c2
        fld st(2)
        //00490557 d88eb4000000
        fmul dword ptr [esi + 0b4h]
        //0049055d d9cd
        fxch st(5)
        //0049055f d88eb8000000
        fmul dword ptr [esi + 0b8h]
        //00490565 dec5
        faddp st(5), st(0)
        //00490567 d9c0
        fld st(0)
        //00490569 d88ebc000000
        fmul dword ptr [esi + 0bch]
        //0049056f dec5
        faddp st(5), st(0)
        //00490571 d9c2
        fld st(2)
        //00490573 d9cd
        fxch st(5)
        //00490575 d99de0fdffff
        fstp dword ptr [ebp - 0220h]
        //0049057b d9ca
        fxch st(2)
        //0049057d d8ce
        fmul st(0), st(6)
        //0049057f d9cc
        fxch st(4)
        //00490581 d88ec0000000
        fmul dword ptr [esi + 0c0h]
        //00490587 d986c4000000
        fld dword ptr [esi + 0c4h]
        //0049058d dcca
        fmul st(2), st(0)
        //0049058f d9ca
        fxch st(2)
        //00490591 dec1
        faddp st(1), st(0)
        //00490593 d9c2
        fld st(2)
        //00490595 d8ce
        fmul st(0), st(6)
        //00490597 dec1
        faddp st(1), st(0)
        //00490599 d99decfdffff
        fstp dword ptr [ebp - 0214h]
        //0049059f d9cb
        fxch st(3)
        //004905a1 d88588feffff
        fadd dword ptr [ebp - 0178h]
        //004905a7 d9ca
        fxch st(2)
        //004905a9 d88ed0000000
        fmul dword ptr [esi + 0d0h]
        //004905af dec2
        faddp st(2), st(0)
        //004905b1 d88ed4000000
        fmul dword ptr [esi + 0d4h]
        //004905b7 dec1
        faddp st(1), st(0)
        //004905b9 d99df8fdffff
        fstp dword ptr [ebp - 0208h]
        //004905bf d98568feffff
        fld dword ptr [ebp - 0198h]
        //004905c5 d98574feffff
        fld dword ptr [ebp - 018ch]
        //004905cb dcca
        fmul st(2), st(0)
        //004905cd d986a8000000
        fld dword ptr [esi + 0a8h]
        //004905d3 d8ca
        fmul st(0), st(2)
        //004905d5 d986ac000000
        fld dword ptr [esi + 0ach]
        //004905db d8ca
        fmul st(0), st(2)
        //004905dd dec1
        faddp st(1), st(0)
        //004905df d98580feffff
        fld dword ptr [ebp - 0180h]
        //004905e5 dccd
        fmul st(5), st(0)
        //004905e7 d986b0000000
        fld dword ptr [esi + 0b0h]
        //004905ed d8c9
        fmul st(0), st(1)
        //004905ef dec2
        faddp st(2), st(0)
        //004905f1 d9c9
        fxch st(1)
        //004905f3 d99dd8fdffff
        fstp dword ptr [ebp - 0228h]
        //004905f9 d986b4000000
        fld dword ptr [esi + 0b4h]
        //004905ff d8cb
        fmul st(0), st(3)
        //00490601 d986b8000000
        fld dword ptr [esi + 0b8h]
        //00490607 d8cb
        fmul st(0), st(3)
        //00490609 dec1
        faddp st(1), st(0)
        //0049060b d986bc000000
        fld dword ptr [esi + 0bch]
        //00490611 d8ca
        fmul st(0), st(2)
        //00490613 dec1
        faddp st(1), st(0)
        //00490615 d99de4fdffff
        fstp dword ptr [ebp - 021ch]
        //0049061b d986c0000000
        fld dword ptr [esi + 0c0h]
        //00490621 d8cb
        fmul st(0), st(3)
        //00490623 dec4
        faddp st(4), st(0)
        //00490625 d9cc
        fxch st(4)
        //00490627 dec3
        faddp st(3), st(0)
        //00490629 d9ca
        fxch st(2)
        //0049062b d99df0fdffff
        fstp dword ptr [ebp - 0210h]
        //00490631 decb
        fmulp st(3), st(0)
        //00490633 d9ca
        fxch st(2)
        //00490635 d8858cfeffff
        fadd dword ptr [ebp - 0174h]
        //0049063b d9ca
        fxch st(2)
        //0049063d d88ed0000000
        fmul dword ptr [esi + 0d0h]
        //00490643 dec2
        faddp st(2), st(0)
        //00490645 d88ed4000000
        fmul dword ptr [esi + 0d4h]
        //0049064b dec1
        faddp st(1), st(0)
        //0049064d d99dfcfdffff
        fstp dword ptr [ebp - 0204h]
        //00490653 8b85d0fdffff
        mov eax, dword ptr [ebp - 0230h]
        //00490659 8b95d4fdffff
        mov edx, dword ptr [ebp - 022ch]
        //0049065f 8b8dd8fdffff
        mov ecx, dword ptr [ebp - 0228h]
        //00490665 898560feffff
        mov dword ptr [ebp - 01a0h], eax
        //0049066b 8b9ddcfdffff
        mov ebx, dword ptr [ebp - 0224h]
        //00490671 8bb5e0fdffff
        mov esi, dword ptr [ebp - 0220h]
        //00490677 899564feffff
        mov dword ptr [ebp - 019ch], edx
        //0049067d 8bbde4fdffff
        mov edi, dword ptr [ebp - 021ch]
        //00490683 8b85e8fdffff
        mov eax, dword ptr [ebp - 0218h]
        //00490689 898d68feffff
        mov dword ptr [ebp - 0198h], ecx
        //0049068f 899d6cfeffff
        mov dword ptr [ebp - 0194h], ebx
        //00490695 89b570feffff
        mov dword ptr [ebp - 0190h], esi
        //0049069b 89bd74feffff
        mov dword ptr [ebp - 018ch], edi
        //004906a1 898578feffff
        mov dword ptr [ebp - 0188h], eax
        //004906a7 8b85ecfdffff
        mov eax, dword ptr [ebp - 0214h]
        //004906ad 89857cfeffff
        mov dword ptr [ebp - 0184h], eax
        //004906b3 8b85f0fdffff
        mov eax, dword ptr [ebp - 0210h]
        //004906b9 898580feffff
        mov dword ptr [ebp - 0180h], eax
        //004906bf 8b85f4fdffff
        mov eax, dword ptr [ebp - 020ch]
        //004906c5 898584feffff
        mov dword ptr [ebp - 017ch], eax
        //004906cb 8b85f8fdffff
        mov eax, dword ptr [ebp - 0208h]
        //004906d1 898588feffff
        mov dword ptr [ebp - 0178h], eax
        //004906d7 8b85fcfdffff
        mov eax, dword ptr [ebp - 0204h]
        //004906dd 89858cfeffff
        mov dword ptr [ebp - 0174h], eax
        jmp activation_004906e3
    activation_00490e52:
        //00490e52 ddd8
        fstp st(0)
        //00490e54 8995a0feffff
        mov dword ptr [ebp - 0160h], edx
        //00490e5a 8995b0feffff
        mov dword ptr [ebp - 0150h], edx
        //00490e60 e9dbf5ffff
        jmp activation_00490440
    activation_00490e65:
        //00490e65 ddd8
        fstp st(0)
        //00490e67 8995c0feffff
        mov dword ptr [ebp - 0140h], edx
        //00490e6d 8995e0feffff
        mov dword ptr [ebp - 0120h], edx
        //00490e73 e942f5ffff
        jmp activation_004903ba
    activation_004906e3:
        mov edi,dword ptr [ebp-0248h]
        lea esi,[ebp-01a0h]
        mov ecx,12
        rep movsd
        pop edi
        pop esi
        pop ebx
        mov esp,ebp
        pop ebp
        ret 8
    }
}
