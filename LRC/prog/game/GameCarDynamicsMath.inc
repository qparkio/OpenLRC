__declspec(naked) std::uint8_t IsCarDynamicsActive() {
    __asm {
        //004cd54c
        push edx
        mov edx, dword ptr [dynamicsStorage]
        movzx eax, byte ptr [edx + 08ch]
        pop edx
        //004cd553
        ret
    }
}
__declspec(naked) std::uint8_t __fastcall MeasureCarDynamics(NativeScoreVehicle*, NativeGarageDynamicData*, std::uint8_t) {
    __asm {
        //004cd554
        push ebp
        //004cd555
        mov ebp, edx
        //004cd557
        movzx edx, byte ptr [esp + 8]
        //004cd55c
        call PrepareCarDynamics
        //004cd561
        call UpdateCarDynamics
        //004cd566
        movzx eax, al
        //004cd569
        test eax, eax
        //004cd56b
        jne dynamics_4cd606
        dynamics_4cd571:
        //004cd571
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov ecx, dword ptr [eax + 060h]
        pop eax
        //004cd577
        cmp ecx, 01770h
        //004cd57d
        jl dynamics_4cd5bc
        //004cd57f
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 068h]
        pop edx
        //004cd584
        cmp eax, 3
        //004cd587
        je dynamics_4cd616
        //004cd58d
        call MeasureDynamicsTurn
        //004cd592
        movzx eax, al
        //004cd595
        test eax, eax
        //004cd597
        je dynamics_4cd5fc
        //004cd599
        call FinishDynamicsStage
        //004cd59e
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 068h]
        pop edx
        //004cd5a3
        inc eax
        //004cd5a4
        cmp eax, 3
        //004cd5a7
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov dword ptr [edx + 068h], eax
        pop edx
        //004cd5ac
        jge dynamics_4cd5b5
        //004cd5ae
        call BeginNextDynamicsStage
        //004cd5b3
        jmp dynamics_4cd5fc
        dynamics_4cd5b5:
        //004cd5b5
        mov eax, 1
        //004cd5ba
        jmp dynamics_4cd5fe
        dynamics_4cd5bc:
        //004cd5bc
        call StepCarDynamics
        //004cd5c1
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 060h]
        pop edx
        //004cd5c6
        inc eax
        //004cd5c7
        cmp eax, 01770h
        //004cd5cc
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov dword ptr [edx + 060h], eax
        pop edx
        //004cd5d1
        jne dynamics_4cd5fc
        //004cd5d3
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fild dword ptr [eax + 0ch]
        pop eax
        //004cd5d9
        push edx
        mov edx, dword ptr [dynamicsStorage]
        movzx eax, byte ptr [edx + 04h]
        pop edx
        //004cd5e0
        test eax, eax
        //004cd5e2
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fdivr dword ptr [eax + 08h]
        pop eax
        //004cd5e8
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fstp dword ptr [eax + 030h]
        pop eax
        //004cd5ee
        jne dynamics_4cd5f7
        //004cd5f0
        mov eax, 1
        //004cd5f5
        jmp dynamics_4cd5fe
        dynamics_4cd5f7:
        //004cd5f7
        call BeginNextDynamicsStage
        dynamics_4cd5fc:
        //004cd5fc
        xor eax, eax
        dynamics_4cd5fe:
        //004cd5fe
        test eax, eax
        //004cd600
        je dynamics_4cd571
        dynamics_4cd606:
        //004cd606
        mov ecx, ebp
        //004cd608
        call FinishCarDynamics
        //004cd60d
        mov eax, 1
        //004cd612
        pop ebp
        //004cd613
        ret 4
        dynamics_4cd616:
        //004cd616
        mov eax, 1
        //004cd61b
        jmp dynamics_4cd5fe
    }
}
__declspec(naked) void BeginNextDynamicsStage() {
    __asm {
        //004cd620
        push esi
        //004cd621
        push ebx
        //004cd622
        mov edx, dword ptr [dynamicsStorage]
        lea edx, [edx + 014h]
        //004cd627
        xor eax, eax
        //004cd629
        mov dword ptr [edx], eax
        //004cd62b
        mov dword ptr [edx + 4], eax
        //004cd62e
        mov dword ptr [edx + 8], eax
        //004cd631
        mov dword ptr [edx + 0ch], eax
        //004cd634
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //004cd63a
        call PlaceVehicleForDynamics
        //004cd63f
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov ebx, dword ptr [eax + 00h]
        pop eax
        //004cd645
        xor edx, edx
        //004cd647
        cmp dword ptr [ebx + 04b8h], 0
        //004cd64e
        jle dynamics_4cd736
        //004cd654
        fld dword ptr [dynamicsConstant_8fb96c]
        //004cd65a
        lea ecx, [edx + edx*4]
        //004cd65d
        add ecx, ecx
        //004cd65f
        add ecx, ecx
        //004cd661
        lea eax, [ecx + ecx]
        //004cd664
        add eax, eax
        //004cd666
        add eax, eax
        //004cd668
        add eax, eax
        //004cd66a
        sub eax, ecx
        //004cd66c
        xor ecx, ecx
        dynamics_4cd66e:
        //004cd66e
        mov esi, dword ptr [ebx + 04bch]
        //004cd674
        inc edx
        //004cd675
        mov dword ptr [eax + esi + 0d0h], ecx
        //004cd67c
        mov dword ptr [eax + esi + 0d4h], ecx
        //004cd683
        mov dword ptr [eax + esi], ecx
        //004cd686
        add eax, 012ch
        //004cd68b
        cmp edx, dword ptr [ebx + 04b8h]
        //004cd691
        jl dynamics_4cd66e
        dynamics_4cd693:
        //004cd693
        mov dword ptr [ebx + 04f8h], 0
        //004cd69d
        mov eax, dword ptr [ebx + 04f0h]
        //004cd6a3
        mov edx, dword ptr [eax]
        //004cd6a5
        mov dword ptr [ebx + 0528h], edx
        //004cd6ab
        push edi
        //004cd6ac
        mov ecx, ebx
        //004cd6ae
        fst dword ptr [ebx + 0500h]
        //004cd6b4
        fstp dword ptr [esp]
        //004cd6b7
        call SetPhysicalVehicleResetValue
        //004cd6bc
        push 03f800000h
        //004cd6c1
        mov ecx, ebx
        //004cd6c3
        call SetPhysicalVehicleResetRates
        //004cd6c8
        mov eax, dword ptr [ebx]
        //004cd6ca
        mov ecx, ebx
        //004cd6cc
        call dword ptr [eax + 02ch]
        //004cd6cf
        xor edx, edx
        //004cd6d1
        cmp dword ptr [ebx + 04b8h], 0
        //004cd6d8
        jle dynamics_4cd713
        //004cd6da
        lea ecx, [edx + edx*4]
        //004cd6dd
        add ecx, ecx
        //004cd6df
        add ecx, ecx
        //004cd6e1
        lea eax, [ecx + ecx]
        //004cd6e4
        add eax, eax
        //004cd6e6
        add eax, eax
        //004cd6e8
        add eax, eax
        //004cd6ea
        sub eax, ecx
        //004cd6ec
        xor ecx, ecx
        dynamics_4cd6ee:
        //004cd6ee
        mov esi, dword ptr [ebx + 04bch]
        //004cd6f4
        inc edx
        //004cd6f5
        mov dword ptr [eax + esi + 0d0h], ecx
        //004cd6fc
        mov dword ptr [eax + esi + 0d4h], ecx
        //004cd703
        mov dword ptr [eax + esi], ecx
        //004cd706
        add eax, 012ch
        //004cd70b
        cmp edx, dword ptr [ebx + 04b8h]
        //004cd711
        jl dynamics_4cd6ee
        dynamics_4cd713:
        //004cd713
        mov dword ptr [ebx + 04f8h], 0
        //004cd71d
        mov eax, dword ptr [ebx + 04f0h]
        //004cd723
        mov edx, dword ptr [eax]
        //004cd725
        mov dword ptr [ebx + 0528h], edx
        //004cd72b
        xor eax, eax
        //004cd72d
        mov dword ptr [ebx + 0500h], eax
        //004cd733
        pop ebx
        //004cd734
        pop esi
        //004cd735
        ret
        dynamics_4cd736:
        //004cd736
        fld dword ptr [dynamicsConstant_8fb96c]
        //004cd73c
        jmp dynamics_4cd693
    }
}
__declspec(naked) void __fastcall PlaceVehicleForDynamics(NativeScoreVehicle*) {
    __asm {
        //004cd744
        push edi
        //004cd745
        push esi
        //004cd746
        push ebp
        //004cd747
        push ebx
        //004cd748
        sub esp, 08ch
        //004cd74e
        mov ebx, ecx
        //004cd750
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov edi, dword ptr [eax + 070h]
        pop eax
        //004cd756
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov esi, dword ptr [eax + 078h]
        pop eax
        //004cd75c
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 07ch]
        pop eax
        //004cd762
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fsub dword ptr [eax + 070h]
        pop eax
        //004cd768
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 084h]
        pop eax
        //004cd76e
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fsub dword ptr [eax + 078h]
        pop eax
        //004cd774
        fxch st(1)
        //004cd776
        fcom dword ptr [dynamicsConstant_8fb974]
        //004cd77c
        fnstsw ax
        //004cd77e
        sahf
        //004cd77f
        je dynamics_4cd9f0
        //004cd785
        fpatan
        //004cd787
        lea ebp, [esp + 07ch]
        //004cd78b
        xor ecx, ecx
        //004cd78d
        fsubr qword ptr [dynamicsConstant_8fb958]
        //004cd793
        lea edx, [esp + 078h]
        //004cd797
        lea eax, [esp + 074h]
        //004cd79b
        fsincos
        //004cd79d
        fld dword ptr [dynamicsConstant_8fb974]
        //004cd7a3
        fld st(0)
        //004cd7a5
        fmul st(0), st(3)
        //004cd7a7
        fld dword ptr [dynamicsConstant_8fb97c]
        //004cd7ad
        fmul st(4), st(0)
        //004cd7af
        fld st(0)
        //004cd7b1
        fsub st(0), st(4)
        //004cd7b3
        fmul st(3), st(0)
        //004cd7b5
        fld st(3)
        //004cd7b7
        fadd st(0), st(5)
        //004cd7b9
        fld st(6)
        //004cd7bb
        fadd st(0), st(5)
        //004cd7bd
        fxch st(1)
        //004cd7bf
        fst dword ptr [esp]
        //004cd7c2
        fxch st(2)
        //004cd7c4
        fmul st(0), st(3)
        //004cd7c6
        faddp st(6), st(0)
        //004cd7c8
        fxch st(1)
        //004cd7ca
        fstp dword ptr [esp + 050h]
        //004cd7ce
        fld st(3)
        //004cd7d0
        fsub st(0), st(3)
        //004cd7d2
        fst dword ptr [esp + 05ch]
        //004cd7d6
        fxch st(3)
        //004cd7d8
        fadd st(0), st(4)
        //004cd7da
        fxch st(6)
        //004cd7dc
        fsubp st(4), st(0)
        //004cd7de
        fst dword ptr [esp + 068h]
        //004cd7e2
        fxch st(5)
        //004cd7e4
        fst dword ptr [esp + 4]
        //004cd7e8
        fst dword ptr [esp + 054h]
        //004cd7ec
        fxch st(4)
        //004cd7ee
        fst dword ptr [esp + 8]
        //004cd7f2
        fstp dword ptr [esp + 060h]
        //004cd7f6
        fxch st(1)
        //004cd7f8
        fst dword ptr [esp + 06ch]
        //004cd7fc
        fxch st(2)
        //004cd7fe
        fst dword ptr [esp + 0ch]
        //004cd802
        fstp dword ptr [esp + 058h]
        //004cd806
        fxch st(2)
        //004cd808
        fstp dword ptr [esp + 064h]
        //004cd80c
        fld dword ptr [esp]
        //004cd80f
        fst dword ptr [esp + 070h]
        //004cd813
        mov dword ptr [ebp], ecx
        //004cd816
        mov dword ptr [edx], ecx
        //004cd818
        mov dword ptr [eax], ecx
        //004cd81a
        fld dword ptr [dynamicsConstant_8fb974]
        //004cd820
        fld st(0)
        //004cd822
        fmul st(0), st(3)
        //004cd824
        fst dword ptr [esp + 010h]
        //004cd828
        fld st(1)
        //004cd82a
        fmul st(0), st(6)
        //004cd82c
        fld st(0)
        //004cd82e
        faddp st(2), st(0)
        //004cd830
        fxch st(5)
        //004cd832
        fmul st(6), st(0)
        //004cd834
        fld dword ptr [dynamicsConstant_8fb978]
        //004cd83a
        fmul st(0), st(4)
        //004cd83c
        faddp st(2), st(0)
        //004cd83e
        fxch st(1)
        //004cd840
        fstp dword ptr [esp + 014h]
        //004cd844
        fld st(1)
        //004cd846
        fmulp st(3), st(0)
        //004cd848
        fld st(0)
        //004cd84a
        fmul st(0), st(4)
        //004cd84c
        fadd st(0), st(5)
        //004cd84e
        fadd st(0), st(3)
        //004cd850
        fxch st(2)
        //004cd852
        fadd st(5), st(0)
        //004cd854
        mov ecx, dword ptr [esp + 014h]
        //004cd858
        fxch st(2)
        //004cd85a
        fstp dword ptr [esp + 020h]
        //004cd85e
        fld dword ptr [esp + 010h]
        //004cd862
        fadd st(6), st(0)
        //004cd864
        fxch st(3)
        //004cd866
        fadd st(6), st(0)
        //004cd868
        fxch st(3)
        //004cd86a
        faddp st(5), st(0)
        //004cd86c
        fxch st(5)
        //004cd86e
        fstp dword ptr [esp + 02ch]
        //004cd872
        fxch st(1)
        //004cd874
        faddp st(3), st(0)
        //004cd876
        fld st(0)
        //004cd878
        fxch st(3)
        //004cd87a
        fstp dword ptr [esp + 038h]
        //004cd87e
        fld st(0)
        //004cd880
        fmul st(0), st(2)
        //004cd882
        fld dword ptr [esp + 8]
        //004cd886
        fmul st(4), st(0)
        //004cd888
        fld st(1)
        //004cd88a
        fxch st(5)
        //004cd88c
        fst dword ptr [esp + 010h]
        //004cd890
        faddp st(5), st(0)
        //004cd892
        fmul st(0), st(5)
        //004cd894
        fld dword ptr [dynamicsConstant_8fb978]
        //004cd89a
        fxch st(1)
        //004cd89c
        fadd st(0), st(2)
        //004cd89e
        fxch st(4)
        //004cd8a0
        fmul st(0), st(6)
        //004cd8a2
        fld dword ptr [esp + 4]
        //004cd8a6
        fmul st(2), st(0)
        //004cd8a8
        fxch st(2)
        //004cd8aa
        faddp st(6), st(0)
        //004cd8ac
        fxch st(5)
        //004cd8ae
        fstp dword ptr [esp + 018h]
        //004cd8b2
        fld st(2)
        //004cd8b4
        fmul st(0), st(1)
        //004cd8b6
        fadd st(4), st(0)
        //004cd8b8
        fxch st(2)
        //004cd8ba
        fadd st(0), st(3)
        //004cd8bc
        fxch st(4)
        //004cd8be
        fstp dword ptr [esp + 024h]
        //004cd8c2
        fld dword ptr [esp + 010h]
        //004cd8c6
        fadd st(5), st(0)
        //004cd8c8
        fxch st(2)
        //004cd8ca
        fadd st(5), st(0)
        //004cd8cc
        fxch st(2)
        //004cd8ce
        faddp st(4), st(0)
        //004cd8d0
        fxch st(4)
        //004cd8d2
        fstp dword ptr [esp + 030h]
        //004cd8d6
        faddp st(2), st(0)
        //004cd8d8
        fld st(0)
        //004cd8da
        fxch st(2)
        //004cd8dc
        fstp dword ptr [esp + 03ch]
        //004cd8e0
        fxch st(1)
        //004cd8e2
        fmul st(0), st(2)
        //004cd8e4
        fld st(1)
        //004cd8e6
        fxch st(1)
        //004cd8e8
        fst dword ptr [esp + 010h]
        //004cd8ec
        fxch st(3)
        //004cd8ee
        fmul st(0), st(4)
        //004cd8f0
        fld dword ptr [esp]
        //004cd8f3
        fmul st(2), st(0)
        //004cd8f5
        fld st(2)
        //004cd8f7
        faddp st(5), st(0)
        //004cd8f9
        fxch st(1)
        //004cd8fb
        fadd st(0), st(2)
        //004cd8fd
        fxch st(5)
        //004cd8ff
        fmulp st(1), st(0)
        //004cd901
        fld dword ptr [dynamicsConstant_8fb978]
        //004cd907
        fxch st(2)
        //004cd909
        fadd st(0), st(3)
        //004cd90b
        fld dword ptr [esp + 0ch]
        //004cd90f
        fmul st(3), st(0)
        //004cd911
        fxch st(3)
        //004cd913
        faddp st(5), st(0)
        //004cd915
        fxch st(4)
        //004cd917
        fstp dword ptr [esp + 01ch]
        //004cd91b
        fxch st(2)
        //004cd91d
        fmulp st(1), st(0)
        //004cd91f
        fadd st(3), st(0)
        //004cd921
        fxch st(3)
        //004cd923
        fstp dword ptr [esp + 028h]
        //004cd927
        fld dword ptr [esp + 010h]
        //004cd92b
        fadd st(1), st(0)
        //004cd92d
        fxch st(1)
        //004cd92f
        fadd st(0), st(3)
        //004cd931
        fxch st(1)
        //004cd933
        faddp st(2), st(0)
        //004cd935
        fstp dword ptr [esp + 034h]
        //004cd939
        faddp st(1), st(0)
        //004cd93b
        fstp dword ptr [esp + 040h]
        //004cd93f
        mov dword ptr [esp + 050h], ecx
        //004cd943
        mov ecx, dword ptr [esp + 018h]
        //004cd947
        mov dword ptr [esp + 054h], ecx
        //004cd94b
        mov ecx, dword ptr [esp + 01ch]
        //004cd94f
        mov dword ptr [esp + 058h], ecx
        //004cd953
        mov ecx, dword ptr [esp + 020h]
        //004cd957
        mov dword ptr [esp + 05ch], ecx
        //004cd95b
        mov ecx, dword ptr [esp + 024h]
        //004cd95f
        mov dword ptr [esp + 060h], ecx
        //004cd963
        mov ecx, dword ptr [esp + 028h]
        //004cd967
        mov dword ptr [esp + 064h], ecx
        //004cd96b
        mov ecx, dword ptr [esp + 02ch]
        //004cd96f
        mov dword ptr [esp + 068h], ecx
        //004cd973
        mov ecx, dword ptr [esp + 030h]
        //004cd977
        mov dword ptr [esp + 06ch], ecx
        //004cd97b
        mov ecx, dword ptr [esp + 034h]
        //004cd97f
        mov dword ptr [esp + 070h], ecx
        //004cd983
        mov ecx, dword ptr [esp + 038h]
        //004cd987
        mov dword ptr [esp + 074h], ecx
        //004cd98b
        mov ecx, dword ptr [esp + 03ch]
        //004cd98f
        mov dword ptr [esp + 078h], ecx
        //004cd993
        mov ecx, dword ptr [esp + 040h]
        //004cd997
        mov dword ptr [esp + 07ch], ecx
        dynamics_4cd99b:
        //004cd99b
        mov dword ptr [esp + 080h], edi
        //004cd9a2
        mov ecx, ebx
        //004cd9a4
        mov dword ptr [esp + 088h], esi
        //004cd9ab
        mov dword ptr [esp + 084h], 03f333333h
        //004cd9b6
        mov dword ptr [eax], edi
        //004cd9b8
        xor eax, eax
        //004cd9ba
        mov dword ptr [edx], 03f333333h
        //004cd9c0
        lea edx, [esp + 044h]
        //004cd9c4
        mov dword ptr [ebp], esi
        //004cd9c7
        lea ebp, [esp + 050h]
        //004cd9cb
        mov dword ptr [esp + 044h], eax
        //004cd9cf
        mov dword ptr [esp + 048h], eax
        //004cd9d3
        mov dword ptr [esp + 04ch], eax
        //004cd9d7
        push edx
        //004cd9d8
        push ebp
        //004cd9d9
        call SetPhysicalVehicleTransform
        //004cd9de
        mov eax, dword ptr [ebx]
        //004cd9e0
        mov ecx, ebx
        //004cd9e2
        call dword ptr [eax + 07ch]
        //004cd9e5
        add esp, 08ch
        //004cd9eb
        pop ebx
        //004cd9ec
        pop ebp
        //004cd9ed
        pop esi
        //004cd9ee
        pop edi
        //004cd9ef
        ret
        dynamics_4cd9f0:
        //004cd9f0
        fstp st(1)
        //004cd9f2
        fstp st(0)
        //004cd9f4
        mov dword ptr [esp + 050h], 0bf800000h
        //004cd9fc
        xor eax, eax
        //004cd9fe
        mov edx, 03f800000h
        //004cda03
        mov dword ptr [esp + 054h], eax
        //004cda07
        lea ebp, [esp + 07ch]
        //004cda0b
        mov dword ptr [esp + 058h], eax
        //004cda0f
        mov dword ptr [esp + 05ch], eax
        //004cda13
        mov dword ptr [esp + 060h], edx
        //004cda17
        mov dword ptr [esp + 064h], eax
        //004cda1b
        mov dword ptr [esp + 068h], eax
        //004cda1f
        mov dword ptr [esp + 06ch], eax
        //004cda23
        mov dword ptr [esp + 070h], edx
        //004cda27
        lea eax, [esp + 074h]
        //004cda2b
        lea edx, [esp + 078h]
        //004cda2f
        jmp dynamics_4cd99b
    }
}
__declspec(naked) std::uint8_t MeasureDynamicsTurn() {
    __asm {
        //004cda34
        push edi
        //004cda35
        sub esp, 034h
        //004cda38
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov edi, dword ptr [eax + 00h]
        pop eax
        //004cda3e
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 014h]
        pop eax
        //004cda44
        fcomp dword ptr [dynamicsConstant_8fb984]
        //004cda4a
        fnstsw ax
        //004cda4c
        sahf
        //004cda4d
        jb dynamics_4cdc4e
        //004cda53
        push edx
        mov edx, dword ptr [dynamicsStorage]
        movzx eax, byte ptr [edx + 020h]
        pop edx
        //004cda5a
        test eax, eax
        //004cda5c
        jne dynamics_4cdaa5
        //004cda5e
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov byte ptr [eax + 020h], 1
        pop eax
        //004cda65
        fld dword ptr [dynamicsConstant_8fb988]
        //004cda6b
        fsincos
        //004cda6d
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 040h]
        pop eax
        //004cda73
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 044h]
        pop eax
        //004cda79
        fld st(1)
        //004cda7b
        fmul st(0), st(3)
        //004cda7d
        fld st(1)
        //004cda7f
        fchs
        //004cda81
        fmul st(0), st(5)
        //004cda83
        faddp st(1), st(0)
        //004cda85
        fxch st(4)
        //004cda87
        fmulp st(2), st(0)
        //004cda89
        fmulp st(2), st(0)
        //004cda8b
        fxch st(2)
        //004cda8d
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fstp dword ptr [eax + 024h]
        pop eax
        //004cda93
        faddp st(1), st(0)
        //004cda95
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fstp dword ptr [eax + 028h]
        pop eax
        //004cda9b
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov dword ptr [eax + 01ch], 0
        pop eax
        dynamics_4cdaa5:
        //004cdaa5
        mov edx, dword ptr [edi]
        //004cdaa7
        lea eax, [esp + 4]
        //004cdaab
        mov ecx, edi
        //004cdaad
        push eax
        //004cdaae
        call dword ptr [edx]
        //004cdab0
        fld dword ptr [esp + 01ch]
        //004cdab4
        fld st(0)
        //004cdab6
        fmul st(0), st(0)
        //004cdab8
        fld dword ptr [esp + 024h]
        //004cdabc
        fld st(0)
        //004cdabe
        fmul st(0), st(0)
        //004cdac0
        faddp st(2), st(0)
        //004cdac2
        fxch st(1)
        //004cdac4
        fsqrt
        //004cdac6
        fcom dword ptr [dynamicsConstant_8fb98c]
        //004cdacc
        fnstsw ax
        //004cdace
        sahf
        //004cdacf
        je dynamics_4cddbd
        //004cdad5
        fdiv st(2), st(0)
        //004cdad7
        fdivp st(1), st(0)
        dynamics_4cdad9:
        //004cdad9
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 024h]
        pop eax
        //004cdadf
        fld st(2)
        //004cdae1
        fmul st(0), st(1)
        //004cdae3
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 028h]
        pop eax
        //004cdae9
        fld st(3)
        //004cdaeb
        fmul st(0), st(1)
        //004cdaed
        faddp st(2), st(0)
        //004cdaef
        fchs
        //004cdaf1
        fmulp st(4), st(0)
        //004cdaf3
        fxch st(1)
        //004cdaf5
        fmulp st(2), st(0)
        //004cdaf7
        fxch st(1)
        //004cdaf9
        faddp st(2), st(0)
        //004cdafb
        fpatan
        //004cdafd
        fst dword ptr [esp]
        //004cdb00
        fabs
        //004cdb02
        fcomp dword ptr [dynamicsConstant_8fb990]
        //004cdb08
        fnstsw ax
        //004cdb0a
        sahf
        //004cdb0b
        jae dynamics_4cdb17
        //004cdb0d
        mov eax, 1
        //004cdb12
        add esp, 034h
        //004cdb15
        pop edi
        //004cdb16
        ret
        dynamics_4cdb17:
        //004cdb17
        fld dword ptr [edi + 0168h]
        //004cdb1d
        fmul st(0), st(0)
        //004cdb1f
        fld dword ptr [edi + 016ch]
        //004cdb25
        fmul st(0), st(0)
        //004cdb27
        faddp st(1), st(0)
        //004cdb29
        fld dword ptr [edi + 0170h]
        //004cdb2f
        fmul st(0), st(0)
        //004cdb31
        faddp st(1), st(0)
        //004cdb33
        fsqrt
        //004cdb35
        fcomp dword ptr [dynamicsConstant_8fb984]
        //004cdb3b
        fnstsw ax
        //004cdb3d
        sahf
        //004cdb3e
        jae dynamics_4cdb4e
        //004cdb40
        push 03f800000h
        //004cdb45
        mov ecx, edi
        //004cdb47
        call SetPhysicalVehicleResetValue
        //004cdb4c
        jmp dynamics_4cdb58
        dynamics_4cdb4e:
        //004cdb4e
        xor eax, eax
        //004cdb50
        mov ecx, edi
        //004cdb52
        push eax
        //004cdb53
        call SetPhysicalVehicleResetValue
        dynamics_4cdb58:
        //004cdb58
        push edi
        //004cdb59
        mov ecx, edi
        //004cdb5b
        fld dword ptr [esp + 4]
        //004cdb5f
        fstp dword ptr [esp]
        //004cdb62
        call SetPhysicalVehicleTurn
        //004cdb67
        push 03c23d70ah
        //004cdb6c
        call StepPhysicalVehicle
        //004cdb71
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 018h]
        pop edx
        //004cdb76
        inc eax
        //004cdb77
        test al, 7
        //004cdb79
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov dword ptr [edx + 018h], eax
        pop edx
        //004cdb7e
        je dynamics_4cdc24
        //004cdb84
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 07ch]
        pop eax
        //004cdb8a
        xor edx, edx
        //004cdb8c
        cmp dword ptr [edi + 01c0h], 0
        //004cdb93
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 084h]
        pop eax
        //004cdb99
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 030h]
        pop eax
        //004cdb9f
        fxch st(2)
        //004cdba1
        fsub dword ptr [edi + 0180h]
        //004cdba7
        fxch st(2)
        //004cdba9
        fsub dword ptr [edi + 0184h]
        //004cdbaf
        fxch st(1)
        //004cdbb1
        fsub dword ptr [edi + 0188h]
        //004cdbb7
        jle dynamics_4cddd6
        //004cdbbd
        lea eax, [edx + edx]
        //004cdbc0
        add eax, eax
        //004cdbc2
        add eax, eax
        //004cdbc4
        add eax, eax
        //004cdbc6
        add eax, eax
        //004cdbc8
        add eax, eax
        dynamics_4cdbca:
        //004cdbca
        mov ecx, dword ptr [edi + 01c4h]
        //004cdbd0
        inc edx
        //004cdbd1
        fld dword ptr [eax + ecx + 020h]
        //004cdbd5
        fadd st(0), st(3)
        //004cdbd7
        fstp dword ptr [eax + ecx + 020h]
        //004cdbdb
        fld dword ptr [eax + ecx + 024h]
        //004cdbdf
        fadd st(0), st(2)
        //004cdbe1
        fstp dword ptr [eax + ecx + 024h]
        //004cdbe5
        fld dword ptr [eax + ecx + 028h]
        //004cdbe9
        fadd st(0), st(1)
        //004cdbeb
        fstp dword ptr [eax + ecx + 028h]
        //004cdbef
        mov ecx, dword ptr [edi + 01c4h]
        //004cdbf5
        fld dword ptr [eax + ecx + 02ch]
        //004cdbf9
        fadd st(0), st(3)
        //004cdbfb
        fstp dword ptr [eax + ecx + 02ch]
        //004cdbff
        fld dword ptr [eax + ecx + 030h]
        //004cdc03
        fadd st(0), st(2)
        //004cdc05
        fstp dword ptr [eax + ecx + 030h]
        //004cdc09
        fld dword ptr [eax + ecx + 034h]
        //004cdc0d
        fadd st(0), st(1)
        //004cdc0f
        fstp dword ptr [eax + ecx + 034h]
        //004cdc13
        add eax, 040h
        //004cdc16
        cmp edx, dword ptr [edi + 01c0h]
        //004cdc1c
        jl dynamics_4cdbca
        //004cdc1e
        fstp st(0)
        //004cdc20
        fstp st(0)
        //004cdc22
        fstp st(0)
        dynamics_4cdc24:
        //004cdc24
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 01ch]
        pop edx
        //004cdc29
        inc eax
        //004cdc2a
        cmp eax, 02ee0h
        //004cdc2f
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov dword ptr [edx + 01ch], eax
        pop edx
        //004cdc34
        jle dynamics_4cdda2
        //004cdc3a
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov dword ptr [eax + 018h], 0ea60h
        pop eax
        //004cdc44
        mov eax, 1
        //004cdc49
        add esp, 034h
        //004cdc4c
        pop edi
        //004cdc4d
        ret
        dynamics_4cdc4e:
        //004cdc4e
        push 03f800000h
        //004cdc53
        mov ecx, edi
        //004cdc55
        call SetPhysicalVehicleResetValue
        //004cdc5a
        push 0
        //004cdc5c
        mov ecx, edi
        //004cdc5e
        call SetPhysicalVehicleResetRates
        //004cdc63
        push 0
        //004cdc65
        mov ecx, edi
        //004cdc67
        call SetPhysicalVehicleTurn
        //004cdc6c
        push 03c23d70ah
        //004cdc71
        call StepPhysicalVehicle
        //004cdc76
        fld dword ptr [edi + 0168h]
        //004cdc7c
        fmul st(0), st(0)
        //004cdc7e
        fld dword ptr [edi + 016ch]
        //004cdc84
        fmul st(0), st(0)
        //004cdc86
        faddp st(1), st(0)
        //004cdc88
        fld dword ptr [edi + 0170h]
        //004cdc8e
        fmul st(0), st(0)
        //004cdc90
        faddp st(1), st(0)
        //004cdc92
        fsqrt
        //004cdc94
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fstp dword ptr [eax + 014h]
        pop eax
        //004cdc9a
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 070h]
        pop eax
        //004cdca0
        fld dword ptr [edi + 0180h]
        //004cdca6
        fld st(0)
        //004cdca8
        fsub st(0), st(2)
        //004cdcaa
        fld dword ptr [edi + 0184h]
        //004cdcb0
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 074h]
        pop eax
        //004cdcb6
        fsubr st(0), st(1)
        //004cdcb8
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 078h]
        pop eax
        //004cdcbe
        fld dword ptr [edi + 0188h]
        //004cdcc4
        fld st(0)
        //004cdcc6
        fsub st(0), st(2)
        //004cdcc8
        fxch st(5)
        //004cdcca
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fmul dword ptr [eax + 034h]
        pop eax
        //004cdcd0
        fxch st(3)
        //004cdcd2
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fmul dword ptr [eax + 038h]
        pop eax
        //004cdcd8
        faddp st(3), st(0)
        //004cdcda
        fxch st(4)
        //004cdcdc
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fmul dword ptr [eax + 03ch]
        pop eax
        //004cdce2
        faddp st(2), st(0)
        //004cdce4
        fld dword ptr [dynamicsConstant_8fb99c]
        //004cdcea
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fadd dword ptr [eax + 048h]
        pop eax
        //004cdcf0
        fcomp st(2)
        //004cdcf2
        fxch st(1)
        //004cdcf4
        fstp st(0)
        //004cdcf6
        fnstsw ax
        //004cdcf8
        sahf
        //004cdcf9
        jb dynamics_4cdd0a
        //004cdcfb
        fstp st(2)
        //004cdcfd
        fstp st(0)
        //004cdcff
        fstp st(1)
        //004cdd01
        fstp st(0)
        //004cdd03
        fstp st(0)
        //004cdd05
        jmp dynamics_4cdd90
        dynamics_4cdd0a:
        //004cdd0a
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 030h]
        pop eax
        //004cdd10
        fxch st(4)
        //004cdd12
        fsubp st(5), st(0)
        //004cdd14
        fxch st(1)
        //004cdd16
        fsubp st(3), st(0)
        //004cdd18
        fsubrp st(1), st(0)
        //004cdd1a
        xor edx, edx
        //004cdd1c
        cmp dword ptr [edi + 01c0h], 0
        //004cdd23
        jle dynamics_4cdde1
        //004cdd29
        lea eax, [edx + edx]
        //004cdd2c
        add eax, eax
        //004cdd2e
        add eax, eax
        //004cdd30
        add eax, eax
        //004cdd32
        add eax, eax
        //004cdd34
        add eax, eax
        dynamics_4cdd36:
        //004cdd36
        mov ecx, dword ptr [edi + 01c4h]
        //004cdd3c
        inc edx
        //004cdd3d
        fld dword ptr [eax + ecx + 020h]
        //004cdd41
        fadd st(0), st(3)
        //004cdd43
        fstp dword ptr [eax + ecx + 020h]
        //004cdd47
        fld dword ptr [eax + ecx + 024h]
        //004cdd4b
        fadd st(0), st(2)
        //004cdd4d
        fstp dword ptr [eax + ecx + 024h]
        //004cdd51
        fld dword ptr [eax + ecx + 028h]
        //004cdd55
        fadd st(0), st(1)
        //004cdd57
        fstp dword ptr [eax + ecx + 028h]
        //004cdd5b
        mov ecx, dword ptr [edi + 01c4h]
        //004cdd61
        fld dword ptr [eax + ecx + 02ch]
        //004cdd65
        fadd st(0), st(3)
        //004cdd67
        fstp dword ptr [eax + ecx + 02ch]
        //004cdd6b
        fld dword ptr [eax + ecx + 030h]
        //004cdd6f
        fadd st(0), st(2)
        //004cdd71
        fstp dword ptr [eax + ecx + 030h]
        //004cdd75
        fld dword ptr [eax + ecx + 034h]
        //004cdd79
        fadd st(0), st(1)
        //004cdd7b
        fstp dword ptr [eax + ecx + 034h]
        //004cdd7f
        add eax, 040h
        //004cdd82
        cmp edx, dword ptr [edi + 01c0h]
        //004cdd88
        jl dynamics_4cdd36
        //004cdd8a
        fstp st(1)
        //004cdd8c
        fstp st(0)
        //004cdd8e
        fstp st(0)
        dynamics_4cdd90:
        //004cdd90
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 01ch]
        pop edx
        //004cdd95
        inc eax
        //004cdd96
        cmp eax, 02ee0h
        //004cdd9b
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov dword ptr [edx + 01ch], eax
        pop edx
        //004cdda0
        jg dynamics_4cdda9
        dynamics_4cdda2:
        //004cdda2
        xor eax, eax
        //004cdda4
        add esp, 034h
        //004cdda7
        pop edi
        //004cdda8
        ret
        dynamics_4cdda9:
        //004cdda9
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov dword ptr [eax + 018h], 0ea60h
        pop eax
        //004cddb3
        mov eax, 1
        //004cddb8
        add esp, 034h
        //004cddbb
        pop edi
        //004cddbc
        ret
        dynamics_4cddbd:
        //004cddbd
        fstp st(2)
        //004cddbf
        fstp st(1)
        //004cddc1
        fstp st(0)
        //004cddc3
        fld dword ptr [dynamicsConstant_8fb98c]
        //004cddc9
        fld dword ptr [dynamicsConstant_8fb98c]
        //004cddcf
        fxch st(1)
        //004cddd1
        jmp dynamics_4cdad9
        dynamics_4cddd6:
        //004cddd6
        fstp st(0)
        //004cddd8
        fstp st(0)
        //004cddda
        fstp st(0)
        //004cdddc
        jmp dynamics_4cdc24
        dynamics_4cdde1:
        //004cdde1
        fstp st(1)
        //004cdde3
        fstp st(0)
        //004cdde5
        fstp st(0)
        //004cdde7
        jmp dynamics_4cdd90
    }
}
__declspec(naked) void FinishDynamicsStage() {
    __asm {
        //004cddec
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fild dword ptr [eax + 018h]
        pop eax
        //004cddf2
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fstp dword ptr [eax + 054h]
        pop eax
        //004cddf8
        ret
    }
}
__declspec(naked) void StepCarDynamics() {
    __asm {
        //004cddfc
        push edi
        //004cddfd
        push esi
        //004cddfe
        push ebp
        //004cddff
        push ebx
        //004cde00
        sub esp, 028h
        //004cde03
        mov esi, ecx
        //004cde05
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov ebx, dword ptr [eax + 00h]
        pop eax
        //004cde0b
        mov ecx, ebx
        //004cde0d
        push 03f800000h
        //004cde12
        call SetPhysicalVehicleResetValue
        //004cde17
        push 0
        //004cde19
        mov ecx, ebx
        //004cde1b
        call SetPhysicalVehicleResetRates
        //004cde20
        push 0
        //004cde22
        mov ecx, ebx
        //004cde24
        call SetPhysicalVehicleTurn
        //004cde29
        push 03c23d70ah
        //004cde2e
        call StepPhysicalVehicle
        //004cde33
        fld dword ptr [ebx + 0168h]
        //004cde39
        fmul st(0), st(0)
        //004cde3b
        push eax
        mov eax, dword ptr [dynamicsStorage]
        cmp dword ptr [eax + 094h], 0
        pop eax
        //004cde42
        fld dword ptr [ebx + 016ch]
        //004cde48
        fmul st(0), st(0)
        //004cde4a
        faddp st(1), st(0)
        //004cde4c
        fld dword ptr [ebx + 0170h]
        //004cde52
        fmul st(0), st(0)
        //004cde54
        faddp st(1), st(0)
        //004cde56
        fsqrt
        //004cde58
        fstp dword ptr [esp + 024h]
        //004cde5c
        je dynamics_4cdea2
        //004cde5e
        push dword ptr [ebx + 04ach]
        //004cde64
        mov ecx, ebx
        //004cde66
        call VehicleTransferValue
        //004cde6b
        fmul dword ptr [ebx + 0528h]
        //004cde71
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 09ch]
        pop edx
        //004cde76
        mov edx, dword ptr [eax + 8]
        //004cde79
        fld dword ptr [esp + 024h]
        //004cde7d
        push edi
        //004cde7e
        mov ecx, ebx
        //004cde80
        fstp dword ptr [edx + esi*4]
        //004cde83
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov ebp, dword ptr [eax + 094h]
        pop eax
        //004cde89
        mov edi, dword ptr [ebp + 8]
        //004cde8c
        fst dword ptr [edi + esi*4]
        //004cde8f
        fstp dword ptr [esp]
        //004cde92
        call PhysicalVehicleTorque
        //004cde97
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 098h]
        pop edx
        //004cde9c
        mov edx, dword ptr [eax + 8]
        //004cde9f
        fstp dword ptr [edx + esi*4]
        dynamics_4cdea2:
        //004cdea2
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov ebp, dword ptr [eax + 0a0h]
        pop eax
        //004cdea8
        test ebp, ebp
        //004cdeaa
        je dynamics_4cdf90
        //004cdeb0
        mov edi, dword ptr [ebx + 04f8h]
        //004cdeb6
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 010h]
        pop edx
        //004cdebb
        cmp edi, eax
        //004cdebd
        je dynamics_4cdf90
        //004cdec3
        mov dword ptr [esp], eax
        //004cdec6
        mov dword ptr [esp + 4], edi
        //004cdeca
        mov dword ptr [esp + 8], esi
        //004cdece
        mov edi, dword ptr [ebp + 4]
        //004cded1
        lea edx, [edi + 1]
        //004cded4
        mov eax, dword ptr [ebp]
        //004cded7
        cmp edx, eax
        //004cded9
        jg dynamics_4cdf06
        //004cdedb
        add edi, edi
        //004cdedd
        add edi, edi
        //004cdedf
        lea eax, [edi + edi]
        //004cdee2
        add eax, edi
        //004cdee4
        add eax, dword ptr [ebp + 8]
        //004cdee7
        mov edi, dword ptr [esp]
        //004cdeea
        mov dword ptr [eax], edi
        //004cdeec
        mov edi, dword ptr [esp + 4]
        //004cdef0
        mov dword ptr [eax + 4], edi
        //004cdef3
        mov edi, dword ptr [esp + 8]
        //004cdef7
        mov dword ptr [eax + 8], edi
        //004cdefa
        mov edx, dword ptr [ebp + 4]
        //004cdefd
        inc edx
        //004cdefe
        mov dword ptr [ebp + 4], edx
        //004cdf01
        jmp dynamics_4cdf85
        dynamics_4cdf06:
        //004cdf06
        jle dynamics_4cdf22
        //004cdf08
        add edi, 8
        //004cdf0b
        mov eax, 080000001h
        //004cdf10
        imul edi
        //004cdf12
        add edx, edi
        //004cdf14
        sar edx, 2
        //004cdf17
        sar edi, 01fh
        //004cdf1a
        sub edx, edi
        //004cdf1c
        add edx, edx
        //004cdf1e
        add edx, edx
        //004cdf20
        add edx, edx
        dynamics_4cdf22:
        //004cdf22
        mov ecx, dword ptr [ebp + 0ch]
        //004cdf25
        add edx, edx
        //004cdf27
        add edx, edx
        //004cdf29
        mov dword ptr [esp + 020h], ecx
        //004cdf2d
        lea eax, [edx + edx]
        //004cdf30
        add eax, edx
        //004cdf32
        mov edi, dword ptr [ecx]
        //004cdf34
        push eax
        //004cdf35
        push dword ptr [ebp + 8]
        //004cdf38
        call dword ptr [edi + 020h]
        //004cdf3b
        mov edi, eax
        //004cdf3d
        mov ecx, dword ptr [esp + 020h]
        //004cdf41
        mov eax, dword ptr [ecx]
        //004cdf43
        push edi
        //004cdf44
        call dword ptr [eax + 8]
        //004cdf47
        mov edx, eax
        //004cdf49
        test edi, edi
        //004cdf4b
        je dynamics_4ce113
        //004cdf51
        mov eax, 0aaaaaaabh
        //004cdf56
        mul edx
        //004cdf58
        shr edx, 3
        //004cdf5b
        mov dword ptr [ebp], edx
        //004cdf5e
        mov edx, dword ptr [ebp + 4]
        //004cdf61
        mov dword ptr [ebp + 8], edi
        //004cdf64
        add edx, edx
        //004cdf66
        add edx, edx
        //004cdf68
        lea eax, [edx + edx]
        //004cdf6b
        add eax, edx
        //004cdf6d
        add eax, edi
        //004cdf6f
        mov edi, dword ptr [esp]
        //004cdf72
        mov dword ptr [eax], edi
        //004cdf74
        mov edi, dword ptr [esp + 4]
        //004cdf78
        mov dword ptr [eax + 4], edi
        //004cdf7b
        mov edi, dword ptr [esp + 8]
        //004cdf7f
        mov dword ptr [eax + 8], edi
        //004cdf82
        inc dword ptr [ebp + 4]
        dynamics_4cdf85:
        //004cdf85
        mov eax, dword ptr [ebx + 04f8h]
        //004cdf8b
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov dword ptr [edx + 010h], eax
        pop edx
        dynamics_4cdf90:
        //004cdf90
        lea eax, [esp + 0ch]
        //004cdf94
        mov ecx, ebx
        //004cdf96
        mov edx, dword ptr [dynamicsStorage]
        lea edx, [edx + 040h]
        //004cdf9b
        push eax
        //004cdf9c
        call WriteDynamicsVehicleAngle
        //004cdfa1
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 04ch]
        pop eax
        //004cdfa7
        fld dword ptr [esp + 024h]
        //004cdfab
        fcom st(1)
        //004cdfad
        fnstsw ax
        //004cdfaf
        sahf
        //004cdfb0
        jbe dynamics_4cdfb4
        //004cdfb2
        fst st(1)
        dynamics_4cdfb4:
        //004cdfb4
        fxch st(1)
        //004cdfb6
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fstp dword ptr [eax + 04ch]
        pop eax
        //004cdfbc
        fcomp dword ptr [dynamicsConstant_8fb9ac]
        //004cdfc2
        fnstsw ax
        //004cdfc4
        sahf
        //004cdfc5
        jbe dynamics_4cdfed
        //004cdfc7
        push edx
        mov edx, dword ptr [dynamicsStorage]
        movzx eax, byte ptr [edx + 05ch]
        pop edx
        //004cdfce
        test eax, eax
        //004cdfd0
        jne dynamics_4cdfed
        //004cdfd2
        mov dword ptr [esp + 010h], esi
        //004cdfd6
        fild dword ptr [esp + 010h]
        //004cdfda
        fmul dword ptr [dynamicsConstant_8fb9a8]
        //004cdfe0
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fstp dword ptr [eax + 050h]
        pop eax
        //004cdfe6
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov byte ptr [eax + 05ch], 1
        pop eax
        dynamics_4cdfed:
        //004cdfed
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov edx, dword ptr [eax + 0ch]
        pop eax
        //004cdff3
        inc edx
        //004cdff4
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov dword ptr [eax + 0ch], edx
        pop eax
        //004cdffa
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 08h]
        pop eax
        //004ce000
        fadd dword ptr [ebx + 0184h]
        //004ce006
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fst dword ptr [eax + 08h]
        pop eax
        //004ce00c
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 070h]
        pop eax
        //004ce012
        fld dword ptr [ebx + 0180h]
        //004ce018
        fst dword ptr [esp + 024h]
        //004ce01c
        fsub st(0), st(1)
        //004ce01e
        fld dword ptr [ebx + 0184h]
        //004ce024
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 074h]
        pop eax
        //004ce02a
        fsubr st(0), st(1)
        //004ce02c
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 078h]
        pop eax
        //004ce032
        fld dword ptr [ebx + 0188h]
        //004ce038
        fld st(0)
        //004ce03a
        fsub st(0), st(2)
        //004ce03c
        fxch st(5)
        //004ce03e
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fmul dword ptr [eax + 034h]
        pop eax
        //004ce044
        fxch st(3)
        //004ce046
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fmul dword ptr [eax + 038h]
        pop eax
        //004ce04c
        faddp st(3), st(0)
        //004ce04e
        fxch st(4)
        //004ce050
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fmul dword ptr [eax + 03ch]
        pop eax
        //004ce056
        faddp st(2), st(0)
        //004ce058
        fld dword ptr [dynamicsConstant_8fb9b0]
        //004ce05e
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fadd dword ptr [eax + 048h]
        pop eax
        //004ce064
        fcomp st(2)
        //004ce066
        fxch st(1)
        //004ce068
        fstp st(0)
        //004ce06a
        fnstsw ax
        //004ce06c
        sahf
        //004ce06d
        jb dynamics_4ce081
        //004ce06f
        fstp st(0)
        //004ce071
        fstp st(1)
        //004ce073
        fstp st(0)
        //004ce075
        fstp st(1)
        //004ce077
        fstp st(0)
        //004ce079
        add esp, 028h
        //004ce07c
        pop ebx
        //004ce07d
        pop ebp
        //004ce07e
        pop esi
        //004ce07f
        pop edi
        //004ce080
        ret
        dynamics_4ce081:
        //004ce081
        mov dword ptr [esp + 018h], edx
        //004ce085
        fsubrp st(2), st(0)
        //004ce087
        xor edx, edx
        //004ce089
        fild dword ptr [esp + 018h]
        //004ce08d
        fdivp st(4), st(0)
        //004ce08f
        fsubp st(3), st(0)
        //004ce091
        fxch st(1)
        //004ce093
        fsub dword ptr [esp + 024h]
        //004ce097
        cmp dword ptr [ebx + 01c0h], 0
        //004ce09e
        jle dynamics_4ce136
        //004ce0a4
        lea eax, [edx + edx]
        //004ce0a7
        add eax, eax
        //004ce0a9
        add eax, eax
        //004ce0ab
        add eax, eax
        //004ce0ad
        add eax, eax
        //004ce0af
        add eax, eax
        dynamics_4ce0b1:
        //004ce0b1
        mov ebp, dword ptr [ebx + 01c4h]
        //004ce0b7
        inc edx
        //004ce0b8
        fld dword ptr [eax + ebp + 020h]
        //004ce0bc
        fadd st(0), st(1)
        //004ce0be
        fstp dword ptr [eax + ebp + 020h]
        //004ce0c2
        fld dword ptr [eax + ebp + 024h]
        //004ce0c6
        fadd st(0), st(3)
        //004ce0c8
        fstp dword ptr [eax + ebp + 024h]
        //004ce0cc
        fld dword ptr [eax + ebp + 028h]
        //004ce0d0
        fadd st(0), st(2)
        //004ce0d2
        fstp dword ptr [eax + ebp + 028h]
        //004ce0d6
        mov esi, dword ptr [ebx + 01c4h]
        //004ce0dc
        fld dword ptr [eax + esi + 02ch]
        //004ce0e0
        fadd st(0), st(1)
        //004ce0e2
        fstp dword ptr [eax + esi + 02ch]
        //004ce0e6
        fld dword ptr [eax + esi + 030h]
        //004ce0ea
        fadd st(0), st(3)
        //004ce0ec
        fstp dword ptr [eax + esi + 030h]
        //004ce0f0
        fld dword ptr [eax + esi + 034h]
        //004ce0f4
        fadd st(0), st(2)
        //004ce0f6
        fstp dword ptr [eax + esi + 034h]
        //004ce0fa
        add eax, 040h
        //004ce0fd
        cmp edx, dword ptr [ebx + 01c0h]
        //004ce103
        jl dynamics_4ce0b1
        //004ce105
        fstp st(1)
        //004ce107
        fstp st(1)
        //004ce109
        fstp st(0)
        //004ce10b
        add esp, 028h
        //004ce10e
        pop ebx
        //004ce10f
        pop ebp
        //004ce110
        pop esi
        //004ce111
        pop edi
        //004ce112
        ret
        dynamics_4ce113:
        //004ce113
        lea ecx, [ebp + 8]
        //004ce116
        lea edi, [ebp + 4]
        //004ce119
        lea eax, [esp]
        //004ce11c
        push 8
        //004ce11e
        mov edx, ebp
        //004ce120
        push eax
        //004ce121
        push 0ch
        //004ce123
        push 1
        //004ce125
        push dword ptr [ebp + 4]
        //004ce128
        push dword ptr [ebp + 0ch]
        //004ce12b
        push edi
        //004ce12c
        call insertDynamicsArray
        //004ce131
        jmp dynamics_4cdf85
        dynamics_4ce136:
        //004ce136
        fstp st(1)
        //004ce138
        fstp st(1)
        //004ce13a
        fstp st(0)
        //004ce13c
        add esp, 028h
        //004ce13f
        pop ebx
        //004ce140
        pop ebp
        //004ce141
        pop esi
        //004ce142
        pop edi
        //004ce143
        ret
    }
}
__declspec(naked) void __fastcall WriteDynamicsVehicleAngle(NativeScoreVehicle*, const float*, float*) {
    __asm {
        //004ce144
        push edi
        //004ce145
        push ebp
        //004ce146
        sub esp, 040h
        //004ce149
        mov ebp, edx
        //004ce14b
        mov edi, ecx
        //004ce14d
        mov edx, dword ptr [edi]
        //004ce14f
        lea eax, [esp + 010h]
        //004ce153
        push eax
        //004ce154
        mov ecx, edi
        //004ce156
        call dword ptr [edx]
        //004ce158
        fld dword ptr [esp + 028h]
        //004ce15c
        fld st(0)
        //004ce15e
        fmul st(0), st(0)
        //004ce160
        fld dword ptr [esp + 030h]
        //004ce164
        fld st(0)
        //004ce166
        fmul st(0), st(0)
        //004ce168
        faddp st(2), st(0)
        //004ce16a
        fxch st(1)
        //004ce16c
        fsqrt
        //004ce16e
        fcom dword ptr [dynamicsConstant_8fb9b4]
        //004ce174
        fnstsw ax
        //004ce176
        sahf
        //004ce177
        je dynamics_4ce269
        //004ce17d
        fdiv st(2), st(0)
        //004ce17f
        fdivp st(1), st(0)
        dynamics_4ce181:
        //004ce181
        fld dword ptr [ebp]
        //004ce184
        fld st(2)
        //004ce186
        fmul st(0), st(1)
        //004ce188
        fld dword ptr [ebp + 4]
        //004ce18b
        fld st(3)
        //004ce18d
        fmul st(0), st(1)
        //004ce18f
        faddp st(2), st(0)
        //004ce191
        fchs
        //004ce193
        fmulp st(4), st(0)
        //004ce195
        fxch st(1)
        //004ce197
        fmulp st(2), st(0)
        //004ce199
        fxch st(1)
        //004ce19b
        faddp st(2), st(0)
        //004ce19d
        fpatan
        //004ce19f
        xor edx, edx
        //004ce1a1
        cmp dword ptr [edi + 01c0h], 0
        //004ce1a8
        fld dword ptr [dynamicsConstant_8fb9b4]
        //004ce1ae
        fmul st(0), st(1)
        //004ce1b0
        fld dword ptr [esp + 034h]
        //004ce1b4
        fld dword ptr [esp + 038h]
        //004ce1b8
        fld dword ptr [esp + 03ch]
        //004ce1bc
        jle dynamics_4ce282
        //004ce1c2
        fld st(3)
        //004ce1c4
        fchs
        //004ce1c6
        fld st(5)
        //004ce1c8
        fchs
        //004ce1ca
        lea eax, [edx + edx]
        //004ce1cd
        add eax, eax
        //004ce1cf
        add eax, eax
        //004ce1d1
        add eax, eax
        //004ce1d3
        add eax, eax
        //004ce1d5
        add eax, eax
        //004ce1d7
        fstp dword ptr [esp]
        //004ce1da
        fxch st(1)
        //004ce1dc
        fstp dword ptr [esp + 4]
        //004ce1e0
        fxch st(1)
        //004ce1e2
        fstp dword ptr [esp + 0ch]
        //004ce1e6
        fxch st(3)
        //004ce1e8
        fstp dword ptr [esp + 8]
        dynamics_4ce1ec:
        //004ce1ec
        mov ebp, dword ptr [edi + 01c4h]
        //004ce1f2
        fld st(2)
        //004ce1f4
        inc edx
        //004ce1f5
        fld dword ptr [eax + ebp + 020h]
        //004ce1f9
        fsub st(0), st(2)
        //004ce1fb
        fld dword ptr [eax + ebp + 024h]
        //004ce1ff
        fsub dword ptr [esp + 0ch]
        //004ce203
        fld dword ptr [eax + ebp + 028h]
        //004ce207
        fxch st(1)
        //004ce209
        fmul st(3), st(0)
        //004ce20b
        fmul st(0), st(5)
        //004ce20d
        fxch st(1)
        //004ce20f
        fsub dword ptr [esp + 4]
        //004ce213
        fld dword ptr [esp + 8]
        //004ce217
        fmul st(0), st(1)
        //004ce219
        faddp st(4), st(0)
        //004ce21b
        fld st(5)
        //004ce21d
        fmul st(0), st(3)
        //004ce21f
        fxch st(1)
        //004ce221
        fmul st(0), st(7)
        //004ce223
        faddp st(1), st(0)
        //004ce225
        fxch st(2)
        //004ce227
        fmul dword ptr [esp]
        //004ce22a
        faddp st(1), st(0)
        //004ce22c
        fxch st(2)
        //004ce22e
        fsubr dword ptr [eax + ebp + 02ch]
        //004ce232
        fstp dword ptr [eax + ebp + 02ch]
        //004ce236
        fsubr dword ptr [eax + ebp + 030h]
        //004ce23a
        fstp dword ptr [eax + ebp + 030h]
        //004ce23e
        fsubr dword ptr [eax + ebp + 034h]
        //004ce242
        fstp dword ptr [eax + ebp + 034h]
        //004ce246
        add eax, 040h
        //004ce249
        cmp edx, dword ptr [edi + 01c0h]
        //004ce24f
        jl dynamics_4ce1ec
        //004ce251
        fstp st(2)
        //004ce253
        fstp st(1)
        //004ce255
        fstp st(0)
        //004ce257
        fld dword ptr [esp + 8]
        dynamics_4ce25b:
        //004ce25b
        mov eax, dword ptr [esp + 04ch]
        //004ce25f
        fstp dword ptr [eax]
        //004ce261
        add esp, 040h
        //004ce264
        pop ebp
        //004ce265
        pop edi
        //004ce266
        ret 4
        dynamics_4ce269:
        //004ce269
        fstp st(2)
        //004ce26b
        fstp st(1)
        //004ce26d
        fstp st(0)
        //004ce26f
        fld dword ptr [dynamicsConstant_8fb9b4]
        //004ce275
        fld dword ptr [dynamicsConstant_8fb9b4]
        //004ce27b
        fxch st(1)
        //004ce27d
        jmp dynamics_4ce181
        dynamics_4ce282:
        //004ce282
        fstp st(2)
        //004ce284
        fstp st(2)
        //004ce286
        fstp st(0)
        //004ce288
        fstp st(0)
        //004ce28a
        jmp dynamics_4ce25b
    }
}
__declspec(naked) std::uint8_t UpdateCarDynamics() {
    __asm {
        //004ce6fc
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov ecx, dword ptr [eax + 060h]
        pop eax
        //004ce702
        cmp ecx, 01770h
        //004ce708
        jl dynamics_4ce73c
        //004ce70a
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 068h]
        pop edx
        //004ce70f
        cmp eax, 3
        //004ce712
        je dynamics_4ce770
        //004ce714
        call MeasureDynamicsTurn
        //004ce719
        movzx eax, al
        //004ce71c
        test eax, eax
        //004ce71e
        je dynamics_4ce77b
        //004ce720
        call FinishDynamicsStage
        //004ce725
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 068h]
        pop edx
        //004ce72a
        inc eax
        //004ce72b
        cmp eax, 3
        //004ce72e
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov dword ptr [edx + 068h], eax
        pop edx
        //004ce733
        jge dynamics_4ce770
        //004ce735
        call BeginNextDynamicsStage
        //004ce73a
        jmp dynamics_4ce77b
        dynamics_4ce73c:
        //004ce73c
        call StepCarDynamics
        //004ce741
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 060h]
        pop edx
        //004ce746
        inc eax
        //004ce747
        cmp eax, 01770h
        //004ce74c
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov dword ptr [edx + 060h], eax
        pop edx
        //004ce751
        jne dynamics_4ce77b
        //004ce753
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fild dword ptr [eax + 0ch]
        pop eax
        //004ce759
        push edx
        mov edx, dword ptr [dynamicsStorage]
        movzx eax, byte ptr [edx + 04h]
        pop edx
        //004ce760
        test eax, eax
        //004ce762
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fdivr dword ptr [eax + 08h]
        pop eax
        //004ce768
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fstp dword ptr [eax + 030h]
        pop eax
        //004ce76e
        jne dynamics_4ce776
        dynamics_4ce770:
        //004ce770
        mov eax, 1
        //004ce775
        ret
        dynamics_4ce776:
        //004ce776
        call BeginNextDynamicsStage
        dynamics_4ce77b:
        //004ce77b
        xor eax, eax
        //004ce77d
        ret
    }
}
__declspec(naked) void __fastcall FinishCarDynamics(NativeGarageDynamicData*) {
    __asm {
        //004ce780
        push edi
        //004ce781
        push esi
        //004ce782
        push ebp
        //004ce783
        sub esp, 010h
        //004ce786
        mov edi, ecx
        //004ce788
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov ebp, dword ptr [eax + 00h]
        pop eax
        //004ce78e
        xor edx, edx
        //004ce790
        cmp dword ptr [ebp + 04b8h], 0
        //004ce797
        jle dynamics_4cea62
        //004ce79d
        fld dword ptr [dynamicsConstant_8fb9c8]
        //004ce7a3
        lea ecx, [edx + edx*4]
        //004ce7a6
        add ecx, ecx
        //004ce7a8
        add ecx, ecx
        //004ce7aa
        lea eax, [ecx + ecx]
        //004ce7ad
        add eax, eax
        //004ce7af
        add eax, eax
        //004ce7b1
        add eax, eax
        //004ce7b3
        sub eax, ecx
        //004ce7b5
        xor ecx, ecx
        dynamics_4ce7b7:
        //004ce7b7
        mov esi, dword ptr [ebp + 04bch]
        //004ce7bd
        inc edx
        //004ce7be
        mov dword ptr [eax + esi + 0d0h], ecx
        //004ce7c5
        mov dword ptr [eax + esi + 0d4h], ecx
        //004ce7cc
        mov dword ptr [eax + esi], ecx
        //004ce7cf
        add eax, 012ch
        //004ce7d4
        cmp edx, dword ptr [ebp + 04b8h]
        //004ce7da
        jl dynamics_4ce7b7
        dynamics_4ce7dc:
        //004ce7dc
        mov dword ptr [ebp + 04f8h], 0
        //004ce7e6
        mov eax, dword ptr [ebp + 04f0h]
        //004ce7ec
        mov edx, dword ptr [eax]
        //004ce7ee
        mov dword ptr [ebp + 0528h], edx
        //004ce7f4
        push edi
        //004ce7f5
        mov ecx, ebp
        //004ce7f7
        fst dword ptr [ebp + 0500h]
        //004ce7fd
        fstp dword ptr [esp]
        //004ce800
        call SetPhysicalVehicleResetValue
        //004ce805
        push 03f800000h
        //004ce80a
        mov ecx, ebp
        //004ce80c
        call SetPhysicalVehicleResetRates
        //004ce811
        mov eax, dword ptr [ebp]
        //004ce814
        mov ecx, ebp
        //004ce816
        call dword ptr [eax + 02ch]
        //004ce819
        xor edx, edx
        //004ce81b
        cmp dword ptr [ebp + 04b8h], 0
        //004ce822
        jle dynamics_4cea57
        //004ce828
        fld dword ptr [dynamicsConstant_8fb9c8]
        //004ce82e
        lea ecx, [edx + edx*4]
        //004ce831
        add ecx, ecx
        //004ce833
        add ecx, ecx
        //004ce835
        lea eax, [ecx + ecx]
        //004ce838
        add eax, eax
        //004ce83a
        add eax, eax
        //004ce83c
        add eax, eax
        //004ce83e
        sub eax, ecx
        //004ce840
        xor ecx, ecx
        dynamics_4ce842:
        //004ce842
        mov esi, dword ptr [ebp + 04bch]
        //004ce848
        inc edx
        //004ce849
        mov dword ptr [eax + esi + 0d0h], ecx
        //004ce850
        mov dword ptr [eax + esi + 0d4h], ecx
        //004ce857
        mov dword ptr [eax + esi], ecx
        //004ce85a
        add eax, 012ch
        //004ce85f
        cmp edx, dword ptr [ebp + 04b8h]
        //004ce865
        jl dynamics_4ce842
        dynamics_4ce867:
        //004ce867
        mov dword ptr [ebp + 04f8h], 0
        //004ce871
        mov eax, dword ptr [ebp + 04f0h]
        //004ce877
        mov edx, dword ptr [eax]
        //004ce879
        mov dword ptr [ebp + 0528h], edx
        //004ce87f
        push edi
        //004ce880
        fst dword ptr [ebp + 0500h]
        //004ce886
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov ebp, dword ptr [eax + 00h]
        pop eax
        //004ce88c
        mov ecx, ebp
        //004ce88e
        fstp dword ptr [esp]
        //004ce891
        call SetPhysicalVehicleResetValue
        //004ce896
        push 03f800000h
        //004ce89b
        mov ecx, ebp
        //004ce89d
        call SetPhysicalVehicleResetRates
        //004ce8a2
        xor eax, eax
        //004ce8a4
        xor edx, edx
        //004ce8a6
        cmp dword ptr [ebp + 04b8h], 0
        //004ce8ad
        mov dword ptr [ebp + 02a8h], eax
        //004ce8b3
        jle dynamics_4ce8e4
        //004ce8b5
        lea ecx, [edx + edx*4]
        //004ce8b8
        add ecx, ecx
        //004ce8ba
        add ecx, ecx
        //004ce8bc
        lea eax, [ecx + ecx]
        //004ce8bf
        add eax, eax
        //004ce8c1
        add eax, eax
        //004ce8c3
        add eax, eax
        //004ce8c5
        sub eax, ecx
        //004ce8c7
        xor ecx, ecx
        dynamics_4ce8c9:
        //004ce8c9
        mov esi, dword ptr [ebp + 04bch]
        //004ce8cf
        inc edx
        //004ce8d0
        mov dword ptr [eax + esi + 0cch], ecx
        //004ce8d7
        add eax, 012ch
        //004ce8dc
        cmp edx, dword ptr [ebp + 04b8h]
        //004ce8e2
        jl dynamics_4ce8c9
        dynamics_4ce8e4:
        //004ce8e4
        mov eax, dword ptr [ebp]
        //004ce8e7
        mov ecx, ebp
        //004ce8e9
        call dword ptr [eax + 0b8h]
        //004ce8ef
        mov eax, dword ptr [ebp]
        //004ce8f2
        mov ecx, ebp
        //004ce8f4
        call dword ptr [eax + 02ch]
        //004ce8f7
        xor eax, eax
        //004ce8f9
        lea edx, [esp]
        //004ce8fc
        mov ecx, ebp
        //004ce8fe
        mov dword ptr [esp], eax
        //004ce901
        mov dword ptr [esp + 4], eax
        //004ce905
        mov dword ptr [esp + 8], eax
        //004ce909
        push edx
        //004ce90a
        push eax
        mov eax, dword ptr [dynamicsStorage]
        lea eax, [eax + 0ach]
        xchg eax, dword ptr [esp]
        //004ce90f
        call SetPhysicalVehicleTransform
        //004ce914
        mov eax, dword ptr [ebp]
        //004ce917
        mov ecx, ebp
        //004ce919
        call dword ptr [eax + 020h]
        //004ce91c
        mov ecx, ebp
        //004ce91e
        call RecomputePhysicalVehicle
        //004ce923
        xor edx, edx
        //004ce925
        cmp dword ptr [ebp + 01c0h], 0
        //004ce92c
        jle dynamics_4ce9e4
        //004ce932
        lea eax, [edx + edx]
        //004ce935
        add eax, eax
        //004ce937
        add eax, eax
        //004ce939
        add eax, eax
        //004ce93b
        add eax, eax
        //004ce93d
        add eax, eax
        //004ce93f
        mov dword ptr [esp + 0ch], ebx
        dynamics_4ce943:
        //004ce943
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov ebx, dword ptr [eax + 090h]
        pop eax
        //004ce949
        mov ebx, dword ptr [ebx + 8]
        //004ce94c
        mov esi, dword ptr [ebp + 01c4h]
        //004ce952
        mov ecx, dword ptr [eax + ebx]
        //004ce955
        inc edx
        //004ce956
        mov dword ptr [eax + esi], ecx
        //004ce959
        mov ecx, dword ptr [eax + ebx + 4]
        //004ce95d
        mov dword ptr [eax + esi + 4], ecx
        //004ce961
        mov ecx, dword ptr [eax + ebx + 8]
        //004ce965
        mov dword ptr [eax + esi + 8], ecx
        //004ce969
        mov ecx, dword ptr [eax + ebx + 0ch]
        //004ce96d
        mov dword ptr [eax + esi + 0ch], ecx
        //004ce971
        mov ecx, dword ptr [eax + ebx + 010h]
        //004ce975
        mov dword ptr [eax + esi + 010h], ecx
        //004ce979
        mov ecx, dword ptr [eax + ebx + 014h]
        //004ce97d
        mov dword ptr [eax + esi + 014h], ecx
        //004ce981
        mov ecx, dword ptr [eax + ebx + 018h]
        //004ce985
        mov dword ptr [eax + esi + 018h], ecx
        //004ce989
        mov ecx, dword ptr [eax + ebx + 01ch]
        //004ce98d
        mov dword ptr [eax + esi + 01ch], ecx
        //004ce991
        mov ecx, dword ptr [eax + ebx + 020h]
        //004ce995
        mov dword ptr [eax + esi + 020h], ecx
        //004ce999
        mov ecx, dword ptr [eax + ebx + 024h]
        //004ce99d
        mov dword ptr [eax + esi + 024h], ecx
        //004ce9a1
        mov ecx, dword ptr [eax + ebx + 028h]
        //004ce9a5
        mov dword ptr [eax + esi + 028h], ecx
        //004ce9a9
        mov ecx, dword ptr [eax + ebx + 02ch]
        //004ce9ad
        mov dword ptr [eax + esi + 02ch], ecx
        //004ce9b1
        mov ecx, dword ptr [eax + ebx + 030h]
        //004ce9b5
        mov dword ptr [eax + esi + 030h], ecx
        //004ce9b9
        mov ecx, dword ptr [eax + ebx + 034h]
        //004ce9bd
        mov dword ptr [eax + esi + 034h], ecx
        //004ce9c1
        mov ecx, dword ptr [eax + ebx + 038h]
        //004ce9c5
        mov dword ptr [eax + esi + 038h], ecx
        //004ce9c9
        mov ebx, dword ptr [eax + ebx + 03ch]
        //004ce9cd
        mov dword ptr [eax + esi + 03ch], ebx
        //004ce9d1
        add eax, 040h
        //004ce9d4
        cmp edx, dword ptr [ebp + 01c0h]
        //004ce9da
        jl dynamics_4ce943
        //004ce9e0
        mov ebx, dword ptr [esp + 0ch]
        dynamics_4ce9e4:
        //004ce9e4
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov ecx, dword ptr [eax + 090h]
        pop eax
        //004ce9ea
        test ecx, ecx
        //004ce9ec
        je dynamics_4cea01
        //004ce9ee
        je dynamics_4ce9f7
        //004ce9f0
        push 1
        //004ce9f2
        call deleteDynamicsTable
        dynamics_4ce9f7:
        //004ce9f7
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov dword ptr [eax + 090h], 0
        pop eax
        dynamics_4cea01:
        //004cea01
        mov eax, dword ptr [ebp]
        //004cea04
        mov ecx, ebp
        //004cea06
        push eax
        mov eax, dword ptr [dynamicsStorage]
        lea eax, [eax + 0ach]
        xchg eax, dword ptr [esp]
        //004cea0b
        call dword ptr [eax]
        //004cea0d
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov edx, dword ptr [eax + 00h]
        pop eax
        //004cea13
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 0a8h]
        pop edx
        //004cea18
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov ebp, dword ptr [eax + 0a4h]
        pop eax
        //004cea1e
        mov dword ptr [edx + 012ch], eax
        //004cea24
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 04ch]
        pop edx
        //004cea29
        push eax
        mov eax, dword ptr [dynamicsModeCell]
        mov dword ptr [eax + 00h], ebp
        pop eax
        //004cea2f
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov byte ptr [eax + 08ch], 0
        pop eax
        //004cea36
        mov dword ptr [edi], eax
        //004cea38
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 050h]
        pop edx
        //004cea3d
        mov dword ptr [edi + 4], eax
        //004cea40
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 054h]
        pop edx
        //004cea45
        mov dword ptr [edi + 8], eax
        //004cea48
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 058h]
        pop edx
        //004cea4d
        mov dword ptr [edi + 0ch], eax
        //004cea50
        add esp, 010h
        //004cea53
        pop ebp
        //004cea54
        pop esi
        //004cea55
        pop edi
        //004cea56
        ret
        dynamics_4cea57:
        //004cea57
        fld dword ptr [dynamicsConstant_8fb9c8]
        //004cea5d
        jmp dynamics_4ce867
        dynamics_4cea62:
        //004cea62
        fld dword ptr [dynamicsConstant_8fb9c8]
        //004cea68
        jmp dynamics_4ce7dc
    }
}
__declspec(naked) ScoreNativeTable<float>** GetDynamicsGraphs() {
    __asm {
        //004ceb9c
        mov eax, dword ptr [dynamicsStorage]
        lea eax, [eax + 094h]
        //004ceba1
        ret
    }
}
__declspec(naked) ScoreNativeTable<NativeDynamicsGearChange>* GetDynamicsGearChanges() {
    __asm {
        //004ceba4
        push edx
        mov edx, dword ptr [dynamicsStorage]
        mov eax, dword ptr [edx + 0a0h]
        pop edx
        //004ceba9
        ret
    }
}
__declspec(naked) void ReleaseDynamicsGraphs() {
    __asm {
        //004cebac
        push ebx
        //004cebad
        xor eax, eax
        //004cebaf
        mov ebx, eax
        dynamics_4cebb1:
        //004cebb1
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov ecx, dword ptr [ebx + eax + 094h]
        pop eax
        //004cebb7
        test ecx, ecx
        //004cebb9
        je dynamics_4cebc2
        //004cebbb
        push 1
        //004cebbd
        call deleteDynamicsTable
        dynamics_4cebc2:
        //004cebc2
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov dword ptr [ebx + eax + 094h], 0
        pop eax
        //004cebcc
        add ebx, 4
        //004cebcf
        cmp ebx, 0ch
        //004cebd2
        jl dynamics_4cebb1
        //004cebd4
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov ecx, dword ptr [eax + 0a0h]
        pop eax
        //004cebda
        test ecx, ecx
        //004cebdc
        je dynamics_4cebf1
        //004cebde
        je dynamics_4cebe7
        //004cebe0
        push 1
        //004cebe2
        call deleteDynamicsTable
        dynamics_4cebe7:
        //004cebe7
        push eax
        mov eax, dword ptr [dynamicsStorage]
        mov dword ptr [eax + 0a0h], 0
        pop eax
        dynamics_4cebf1:
        //004cebf1
        pop ebx
        //004cebf2
        ret
    }
}
