//Pinned original809F75B584C6C06D16B0843903C9D98CE7E6C0BFA993EAFF883AE0C053E9F724.
//Exact six native group/gate leaf bodies; direct calls relocate.
//Private reuse from the frozen activation leaf package; no state or lifecycle owner.
NativeReplaySceneGroup* __fastcall raceCameraSelectedGroup(NativeCameraGateBacking*);
NativeReplaySceneStage* __fastcall raceCameraGroupStage(NativeReplaySceneGroup*,void*,std::int32_t);
std::uint8_t __fastcall raceCameraSelectStage(NativeReplaySceneGroup*,void*,NativeReplaySceneStage*);
void __fastcall raceCameraValidateStage(NativeCameraGateBacking*,void*,std::uint32_t);
void __fastcall raceCameraSelectFirst(NativeCameraGateBacking*,void*,std::uint32_t);
void __fastcall raceCameraGroupFirst(NativeReplaySceneGroup*,void*,std::uint32_t);

__declspec(naked) NativeReplaySceneGroup* __fastcall raceCameraSelectedGroup(NativeCameraGateBacking*) {
    __asm {
        //006e085c 8b4138
        mov eax, dword ptr [ecx + 038h]
        //006e085f 83f8ff
        cmp eax, -1
        //006e0862 7407
        je raceCamera_006e086b
        //006e0864 8b5130
        mov edx, dword ptr [ecx + 030h]
        //006e0867 8b0482
        mov eax, dword ptr [edx + eax*4]
        //006e086a c3
        ret
    raceCamera_006e086b:
        //006e086b 33c0
        xor eax, eax
        //006e086d c3
        ret
    }
}

__declspec(naked) NativeReplaySceneStage* __fastcall raceCameraGroupStage(NativeReplaySceneGroup*,void*,std::int32_t) {
    __asm {
        //006dfd98 57
        push edi
        //006dfd99 8b7904
        mov edi, dword ptr [ecx + 4]
        //006dfd9c 85ff
        test edi, edi
        //006dfd9e 7e11
        jle raceCamera_006dfdb1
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
    raceCamera_006dfdb1:
        //006dfdb1 33c0
        xor eax, eax
        //006dfdb3 5f
        pop edi
        //006dfdb4 c20400
        ret 4
    }
}

__declspec(naked) std::uint8_t __fastcall raceCameraSelectStage(NativeReplaySceneGroup*,void*,NativeReplaySceneStage*) {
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
        jle raceCamera_006dfe7c
        //006dfe67 8b4608
        mov eax, dword ptr [esi + 8]
    raceCamera_006dfe6a:
        //006dfe6a 8d5c2d00
        lea ebx, [ebp + ebp]
        //006dfe6e 8b3ca8
        mov edi, dword ptr [eax + ebp*4]
        //006dfe71 3b7c2414
        cmp edi, dword ptr [esp + 014h]
        //006dfe75 740e
        je raceCamera_006dfe85
        //006dfe77 45
        inc ebp
        //006dfe78 3bea
        cmp ebp, edx
        //006dfe7a 7cee
        jl raceCamera_006dfe6a
    raceCamera_006dfe7c:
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
    raceCamera_006dfe85:
        //006dfe85 8b4e10
        mov ecx, dword ptr [esi + 010h]
        //006dfe88 85c9
        test ecx, ecx
        //006dfe8a 7c0f
        jl raceCamera_006dfe9b
        //006dfe8c 3bca
        cmp ecx, edx
        //006dfe8e 7d07
        jge raceCamera_006dfe97
        //006dfe90 bf01000000
        mov edi, 1
        //006dfe95 eb06
        jmp raceCamera_006dfe9d
    raceCamera_006dfe97:
        //006dfe97 33ff
        xor edi, edi
        //006dfe99 eb02
        jmp raceCamera_006dfe9d
    raceCamera_006dfe9b:
        //006dfe9b 33ff
        xor edi, edi
    raceCamera_006dfe9d:
        //006dfe9d 85ff
        test edi, edi
        //006dfe9f 7504
        jne raceCamera_006dfea5
        //006dfea1 33ff
        xor edi, edi
        //006dfea3 eb03
        jmp raceCamera_006dfea8
    raceCamera_006dfea5:
        //006dfea5 8b3c88
        mov edi, dword ptr [eax + ecx*4]
    raceCamera_006dfea8:
        //006dfea8 85ff
        test edi, edi
        //006dfeaa 7425
        je raceCamera_006dfed1
        //006dfeac 85c9
        test ecx, ecx
        //006dfeae 7c0f
        jl raceCamera_006dfebf
        //006dfeb0 3bca
        cmp ecx, edx
        //006dfeb2 7d07
        jge raceCamera_006dfebb
        //006dfeb4 ba01000000
        mov edx, 1
        //006dfeb9 eb06
        jmp raceCamera_006dfec1
    raceCamera_006dfebb:
        //006dfebb 33d2
        xor edx, edx
        //006dfebd eb02
        jmp raceCamera_006dfec1
    raceCamera_006dfebf:
        //006dfebf 33d2
        xor edx, edx
    raceCamera_006dfec1:
        //006dfec1 85d2
        test edx, edx
        //006dfec3 7504
        jne raceCamera_006dfec9
        //006dfec5 33c9
        xor ecx, ecx
        //006dfec7 eb03
        jmp raceCamera_006dfecc
    raceCamera_006dfec9:
        //006dfec9 8b0c88
        mov ecx, dword ptr [eax + ecx*4]
    raceCamera_006dfecc:
        //006dfecc 8b01
        mov eax, dword ptr [ecx]
        //006dfece ff5014
        call dword ptr [eax + 014h]
    raceCamera_006dfed1:
        //006dfed1 896e10
        mov dword ptr [esi + 010h], ebp
        //006dfed4 83fdff
        cmp ebp, -1
        //006dfed7 7433
        je raceCamera_006dff0c
        //006dfed9 85ed
        test ebp, ebp
        //006dfedb 7c10
        jl raceCamera_006dfeed
        //006dfedd 3b6e04
        cmp ebp, dword ptr [esi + 4]
        //006dfee0 7d07
        jge raceCamera_006dfee9
        //006dfee2 b801000000
        mov eax, 1
        //006dfee7 eb06
        jmp raceCamera_006dfeef
    raceCamera_006dfee9:
        //006dfee9 33c0
        xor eax, eax
        //006dfeeb eb02
        jmp raceCamera_006dfeef
    raceCamera_006dfeed:
        //006dfeed 33c0
        xor eax, eax
    raceCamera_006dfeef:
        //006dfeef 85c0
        test eax, eax
        //006dfef1 7504
        jne raceCamera_006dfef7
        //006dfef3 33c0
        xor eax, eax
        //006dfef5 eb06
        jmp raceCamera_006dfefd
    raceCamera_006dfef7:
        //006dfef7 8b4608
        mov eax, dword ptr [esi + 8]
        //006dfefa 8b0458
        mov eax, dword ptr [eax + ebx*2]
    raceCamera_006dfefd:
        //006dfefd 85c0
        test eax, eax
        //006dfeff 740b
        je raceCamera_006dff0c
        //006dff01 8b4608
        mov eax, dword ptr [esi + 8]
        //006dff04 8b0c58
        mov ecx, dword ptr [eax + ebx*2]
        //006dff07 8b11
        mov edx, dword ptr [ecx]
        //006dff09 ff5210
        call dword ptr [edx + 010h]
    raceCamera_006dff0c:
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

__declspec(naked) void __fastcall raceCameraValidateStage(NativeCameraGateBacking*,void*,std::uint32_t) {
    __asm {
        //006e074c 8b542404
        mov edx, dword ptr [esp + 4]
        //006e0750 8b413c
        mov eax, dword ptr [ecx + 03ch]
        //006e0753 85c0
        test eax, eax
        //006e0755 7405
        je raceCamera_006e075c
        //006e0757 855004
        test dword ptr [eax + 4], edx
        //006e075a 7506
        jne raceCamera_006e0762
    raceCamera_006e075c:
        //006e075c 52
        push edx
        //006e075d e806000000
        call raceCameraSelectFirst
    raceCamera_006e0762:
        //006e0762 c20400
        ret 4
    }
}

__declspec(naked) void __fastcall raceCameraSelectFirst(NativeCameraGateBacking*,void*,std::uint32_t) {
    __asm {
        //006e0768 8b5138
        mov edx, dword ptr [ecx + 038h]
        //006e076b 83faff
        cmp edx, -1
        //006e076e 740f
        je raceCamera_006e077f
        //006e0770 8b4130
        mov eax, dword ptr [ecx + 030h]
        //006e0773 8b0c90
        mov ecx, dword ptr [eax + edx*4]
        //006e0776 ff742404
        push dword ptr [esp + 4]
        //006e077a e805000000
        call raceCameraGroupFirst
    raceCamera_006e077f:
        //006e077f c20400
        ret 4
    }
}

__declspec(naked) void __fastcall raceCameraGroupFirst(NativeReplaySceneGroup*,void*,std::uint32_t) {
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
        je raceCamera_006e07b3
        //006e0796 7e14
        jle raceCamera_006e07ac
        //006e0798 8b5608
        mov edx, dword ptr [esi + 8]
    raceCamera_006e079b:
        //006e079b 8b3caa
        mov edi, dword ptr [edx + ebp*4]
        //006e079e 854f04
        test dword ptr [edi + 4], ecx
        //006e07a1 7515
        jne raceCamera_006e07b8
        //006e07a3 45
        inc ebp
        //006e07a4 85ed
        test ebp, ebp
        //006e07a6 7c04
        jl raceCamera_006e07ac
        //006e07a8 3be8
        cmp ebp, eax
        //006e07aa 7cef
        jl raceCamera_006e079b
    raceCamera_006e07ac:
        //006e07ac bdffffffff
        mov ebp, 0ffffffffh
        //006e07b1 eb05
        jmp raceCamera_006e07b8
    raceCamera_006e07b3:
        //006e07b3 bdffffffff
        mov ebp, 0ffffffffh
    raceCamera_006e07b8:
        //006e07b8 83fdff
        cmp ebp, -1
        //006e07bb 0f8495000000
        je raceCamera_006e0856
        //006e07c1 8b5610
        mov edx, dword ptr [esi + 010h]
        //006e07c4 3bd5
        cmp edx, ebp
        //006e07c6 0f848a000000
        je raceCamera_006e0856
        //006e07cc 85d2
        test edx, edx
        //006e07ce 7c0f
        jl raceCamera_006e07df
        //006e07d0 3bd0
        cmp edx, eax
        //006e07d2 7d07
        jge raceCamera_006e07db
        //006e07d4 b901000000
        mov ecx, 1
        //006e07d9 eb06
        jmp raceCamera_006e07e1
    raceCamera_006e07db:
        //006e07db 33c9
        xor ecx, ecx
        //006e07dd eb02
        jmp raceCamera_006e07e1
    raceCamera_006e07df:
        //006e07df 33c9
        xor ecx, ecx
    raceCamera_006e07e1:
        //006e07e1 85c9
        test ecx, ecx
        //006e07e3 7504
        jne raceCamera_006e07e9
        //006e07e5 33c9
        xor ecx, ecx
        //006e07e7 eb06
        jmp raceCamera_006e07ef
    raceCamera_006e07e9:
        //006e07e9 8b4e08
        mov ecx, dword ptr [esi + 8]
        //006e07ec 8b0c91
        mov ecx, dword ptr [ecx + edx*4]
    raceCamera_006e07ef:
        //006e07ef 85c9
        test ecx, ecx
        //006e07f1 7428
        je raceCamera_006e081b
        //006e07f3 85d2
        test edx, edx
        //006e07f5 7c0f
        jl raceCamera_006e0806
        //006e07f7 3bd0
        cmp edx, eax
        //006e07f9 7d07
        jge raceCamera_006e0802
        //006e07fb b801000000
        mov eax, 1
        //006e0800 eb06
        jmp raceCamera_006e0808
    raceCamera_006e0802:
        //006e0802 33c0
        xor eax, eax
        //006e0804 eb02
        jmp raceCamera_006e0808
    raceCamera_006e0806:
        //006e0806 33c0
        xor eax, eax
    raceCamera_006e0808:
        //006e0808 85c0
        test eax, eax
        //006e080a 7504
        jne raceCamera_006e0810
        //006e080c 33c9
        xor ecx, ecx
        //006e080e eb06
        jmp raceCamera_006e0816
    raceCamera_006e0810:
        //006e0810 8b4608
        mov eax, dword ptr [esi + 8]
        //006e0813 8b0c90
        mov ecx, dword ptr [eax + edx*4]
    raceCamera_006e0816:
        //006e0816 8b01
        mov eax, dword ptr [ecx]
        //006e0818 ff5014
        call dword ptr [eax + 014h]
    raceCamera_006e081b:
        //006e081b 896e10
        mov dword ptr [esi + 010h], ebp
        //006e081e 83fdff
        cmp ebp, -1
        //006e0821 7433
        je raceCamera_006e0856
        //006e0823 85ed
        test ebp, ebp
        //006e0825 7c10
        jl raceCamera_006e0837
        //006e0827 3b6e04
        cmp ebp, dword ptr [esi + 4]
        //006e082a 7d07
        jge raceCamera_006e0833
        //006e082c b801000000
        mov eax, 1
        //006e0831 eb06
        jmp raceCamera_006e0839
    raceCamera_006e0833:
        //006e0833 33c0
        xor eax, eax
        //006e0835 eb02
        jmp raceCamera_006e0839
    raceCamera_006e0837:
        //006e0837 33c0
        xor eax, eax
    raceCamera_006e0839:
        //006e0839 85c0
        test eax, eax
        //006e083b 7504
        jne raceCamera_006e0841
        //006e083d 33c0
        xor eax, eax
        //006e083f eb06
        jmp raceCamera_006e0847
    raceCamera_006e0841:
        //006e0841 8b4608
        mov eax, dword ptr [esi + 8]
        //006e0844 8b04a8
        mov eax, dword ptr [eax + ebp*4]
    raceCamera_006e0847:
        //006e0847 85c0
        test eax, eax
        //006e0849 740b
        je raceCamera_006e0856
        //006e084b 8b4608
        mov eax, dword ptr [esi + 8]
        //006e084e 8b0ca8
        mov ecx, dword ptr [eax + ebp*4]
        //006e0851 8b11
        mov edx, dword ptr [ecx]
        //006e0853 ff5210
        call dword ptr [edx + 010h]
    raceCamera_006e0856:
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

