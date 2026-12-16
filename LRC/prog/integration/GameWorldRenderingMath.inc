__declspec(naked) void nativeDrawBackground() {
    __asm {
        //0042e6dc
        sub esp, 0a8h
        //0042e6e2
        mov edx, 040h
        //0042e6e7
        mov byte ptr [esp + 0a4h], dl
        //0042e6ee
        push eax
        mov eax, dword ptr [worldRenderDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042e6f4
        mov eax, dword ptr [ecx]
        //0042e6f6
        mov byte ptr [esp + 0a5h], dl
        //0042e6fd
        mov byte ptr [esp + 0a6h], dl
        //0042e704
        xor edx, edx
        //0042e706
        mov byte ptr [esp + 0a7h], dl
        //0042e70d
        push edx
        //0042e70e
        push 03f800000h
        //0042e713
        push dword ptr [esp + 0ach]
        //0042e71a
        push 7
        //0042e71c
        call dword ptr [eax + 0128h]
        //0042e722
        push eax
        mov eax, dword ptr [worldRenderSkyCell]
        cmp dword ptr [eax + 00h], 0
        pop eax
        //0042e729
        je world_draw_42e93f
        //0042e72f
        push eax
        mov eax, dword ptr [worldRenderDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042e735
        mov eax, dword ptr [ecx]
        //0042e737
        push 0
        //0042e739
        call dword ptr [eax + 0194h]
        //0042e73f
        push eax
        mov eax, dword ptr [worldRenderDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042e745
        mov eax, dword ptr [ecx]
        //0042e747
        push 0
        //0042e749
        call dword ptr [eax + 0234h]
        //0042e74f
        push eax
        mov eax, dword ptr [worldRenderDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042e755
        mov eax, dword ptr [ecx]
        //0042e757
        lea edx, [esp + 038h]
        //0042e75b
        push edx
        //0042e75c
        push 2
        //0042e75e
        call dword ptr [eax + 0108h]
        //0042e764
        mov edx, dword ptr [esp + 038h]
        //0042e768
        mov eax, dword ptr [esp + 03ch]
        //0042e76c
        mov dword ptr [esp + 8], edx
        //0042e770
        lea edx, [esp + 8]
        //0042e774
        mov dword ptr [esp + 0ch], eax
        //0042e778
        mov eax, dword ptr [esp + 040h]
        //0042e77c
        mov dword ptr [esp + 010h], eax
        //0042e780
        mov eax, dword ptr [esp + 044h]
        //0042e784
        mov dword ptr [esp + 014h], eax
        //0042e788
        mov eax, dword ptr [esp + 048h]
        //0042e78c
        mov dword ptr [esp + 018h], eax
        //0042e790
        mov eax, dword ptr [esp + 04ch]
        //0042e794
        mov dword ptr [esp + 01ch], eax
        //0042e798
        mov eax, dword ptr [esp + 050h]
        //0042e79c
        mov dword ptr [esp + 020h], eax
        //0042e7a0
        mov eax, dword ptr [esp + 054h]
        //0042e7a4
        mov dword ptr [esp + 024h], eax
        //0042e7a8
        mov eax, dword ptr [esp + 058h]
        //0042e7ac
        mov dword ptr [esp + 028h], eax
        //0042e7b0
        mov eax, dword ptr [esp + 05ch]
        //0042e7b4
        mov dword ptr [esp + 02ch], eax
        //0042e7b8
        fld dword ptr [esp + 038h]
        //0042e7bc
        fchs
        //0042e7be
        fst dword ptr [esp + 068h]
        //0042e7c2
        fld dword ptr [esp + 03ch]
        //0042e7c6
        fchs
        //0042e7c8
        fst dword ptr [esp + 06ch]
        //0042e7cc
        fld dword ptr [esp + 040h]
        //0042e7d0
        fchs
        //0042e7d2
        fst dword ptr [esp + 070h]
        //0042e7d6
        fld dword ptr [esp + 044h]
        //0042e7da
        fchs
        //0042e7dc
        fst dword ptr [esp + 074h]
        //0042e7e0
        fld dword ptr [esp + 048h]
        //0042e7e4
        fchs
        //0042e7e6
        fst dword ptr [esp + 078h]
        //0042e7ea
        fld dword ptr [esp + 04ch]
        //0042e7ee
        fchs
        //0042e7f0
        fst dword ptr [esp]
        //0042e7f3
        fstp dword ptr [esp + 07ch]
        //0042e7f7
        fld dword ptr [esp + 050h]
        //0042e7fb
        fchs
        //0042e7fd
        fst dword ptr [esp + 080h]
        //0042e804
        fld dword ptr [esp + 054h]
        //0042e808
        fchs
        //0042e80a
        fst dword ptr [esp + 084h]
        //0042e811
        fld dword ptr [esp + 058h]
        //0042e815
        fchs
        //0042e817
        fst dword ptr [esp + 4]
        //0042e81b
        fstp dword ptr [esp + 088h]
        //0042e822
        fld dword ptr [esp + 05ch]
        //0042e826
        fchs
        //0042e828
        fstp dword ptr [esp + 08ch]
        //0042e82f
        fld dword ptr [esp + 060h]
        //0042e833
        fchs
        //0042e835
        fstp dword ptr [esp + 090h]
        //0042e83c
        fld dword ptr [esp + 064h]
        //0042e840
        fchs
        //0042e842
        fstp dword ptr [esp + 094h]
        //0042e849
        fxch st(6)
        //0042e84b
        push eax
        mov eax, dword ptr [worldRenderSkyPosition]
        fmul dword ptr [eax + 00h]
        pop eax
        //0042e851
        fxch st(3)
        //0042e853
        push eax
        mov eax, dword ptr [worldRenderSkyPosition]
        fmul dword ptr [eax + 04h]
        pop eax
        //0042e859
        faddp st(3), st(0)
        //0042e85b
        push eax
        mov eax, dword ptr [worldRenderSkyPosition]
        fmul dword ptr [eax + 08h]
        pop eax
        //0042e861
        faddp st(2), st(0)
        //0042e863
        fxch st(1)
        //0042e865
        fst dword ptr [esp + 098h]
        //0042e86c
        fxch st(3)
        //0042e86e
        push eax
        mov eax, dword ptr [worldRenderSkyPosition]
        fmul dword ptr [eax + 00h]
        pop eax
        //0042e874
        fxch st(1)
        //0042e876
        push eax
        mov eax, dword ptr [worldRenderSkyPosition]
        fmul dword ptr [eax + 04h]
        pop eax
        //0042e87c
        faddp st(1), st(0)
        //0042e87e
        fxch st(3)
        //0042e880
        push eax
        mov eax, dword ptr [worldRenderSkyPosition]
        fmul dword ptr [eax + 08h]
        pop eax
        //0042e886
        faddp st(3), st(0)
        //0042e888
        fxch st(2)
        //0042e88a
        fstp dword ptr [esp + 09ch]
        //0042e891
        mov eax, dword ptr [esp + 09ch]
        //0042e898
        fxch st(1)
        //0042e89a
        push eax
        mov eax, dword ptr [worldRenderSkyPosition]
        fmul dword ptr [eax + 00h]
        pop eax
        //0042e8a0
        fld dword ptr [esp]
        //0042e8a3
        push eax
        mov eax, dword ptr [worldRenderSkyPosition]
        fmul dword ptr [eax + 04h]
        pop eax
        //0042e8a9
        faddp st(1), st(0)
        //0042e8ab
        fld dword ptr [esp + 4]
        //0042e8af
        push eax
        mov eax, dword ptr [worldRenderSkyPosition]
        fmul dword ptr [eax + 08h]
        pop eax
        //0042e8b5
        faddp st(1), st(0)
        //0042e8b7
        fstp dword ptr [esp + 0a0h]
        //0042e8be
        fstp dword ptr [esp + 02ch]
        //0042e8c2
        push eax
        mov eax, dword ptr [worldRenderDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042e8c8
        mov dword ptr [esp + 030h], eax
        //0042e8cc
        mov eax, dword ptr [esp + 0a0h]
        //0042e8d3
        mov dword ptr [esp + 034h], eax
        //0042e8d7
        mov eax, dword ptr [ecx]
        //0042e8d9
        push edx
        //0042e8da
        push 2
        //0042e8dc
        call dword ptr [eax + 0100h]
        //0042e8e2
        call EngineBeginRenderCall0064d138
        //0042e8e7
        push eax
        mov eax, dword ptr [worldRenderSkyCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042e8ed
        call renderSky
        //0042e8f2
        push eax
        mov eax, dword ptr [worldRenderSkyCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042e8f8
        call renderSkyAdditionalPass
        //0042e8fd
        call EngineEndRenderCall0064d7ec
        //0042e902
        push eax
        mov eax, dword ptr [worldRenderDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042e908
        mov eax, dword ptr [ecx]
        //0042e90a
        lea edx, [esp + 038h]
        //0042e90e
        push edx
        //0042e90f
        push 2
        //0042e911
        call dword ptr [eax + 0100h]
        //0042e917
        push eax
        mov eax, dword ptr [worldRenderDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042e91d
        mov eax, dword ptr [ecx]
        //0042e91f
        push eax
        mov eax, dword ptr [worldRenderFogCell]
        mov eax, dword ptr [eax + 00h]
        xchg eax, dword ptr [esp]
        //0042e925
        call dword ptr [eax + 0194h]
        //0042e92b
        push eax
        mov eax, dword ptr [worldRenderDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0042e931
        mov eax, dword ptr [ecx]
        //0042e933
        push eax
        mov eax, dword ptr [worldRenderClipCell]
        mov eax, dword ptr [eax + 00h]
        xchg eax, dword ptr [esp]
        //0042e939
        call dword ptr [eax + 0234h]
        world_draw_42e93f:
        //0042e93f
        add esp, 0a8h
        //0042e945
        ret
    }
}
__declspec(naked) void nativeDrawRoadFlares() {
    __asm {
        //0046158c
        sub esp, 038h
        //0046158f
        call BeginPhysicalFactoryFlares
        //00461594
        push eax
        mov eax, dword ptr [worldRenderDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0046159a
        mov eax, dword ptr [ecx]
        //0046159c
        lea edx, [esp + 034h]
        //004615a0
        push edx
        //004615a1
        lea edx, [esp + 034h]
        //004615a5
        push edx
        //004615a6
        call dword ptr [eax + 0ech]
        //004615ac
        push eax
        mov eax, dword ptr [worldRenderDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //004615b2
        mov eax, dword ptr [ecx]
        //004615b4
        lea edx, [esp + 020h]
        //004615b8
        push edx
        //004615b9
        lea edx, [esp + 030h]
        //004615bd
        push edx
        //004615be
        lea edx, [esp + 030h]
        //004615c2
        push edx
        //004615c3
        lea edx, [esp + 030h]
        //004615c7
        push edx
        //004615c8
        call dword ptr [eax + 011ch]
        //004615ce
        xor edx, edx
        //004615d0
        push edx
        mov edx, dword ptr [worldRenderVehicles]
        mov eax, dword ptr [edx + 04h]
        pop edx
        //004615d5
        test eax, eax
        //004615d7
        jle world_draw_4616d6
        //004615dd
        mov dword ptr [esp + 0ch], ebx
        //004615e1
        mov dword ptr [esp + 8], esi
        //004615e5
        mov dword ptr [esp + 4], edi
        //004615e9
        mov edi, edx
        //004615eb
        mov dword ptr [esp], ebp
        world_draw_4615ee:
        //004615ee
        push eax
        mov eax, dword ptr [worldRenderVehicles]
        mov ecx, dword ptr [eax + 08h]
        pop eax
        //004615f4
        mov ebx, dword ptr [ecx + edi*4]
        //004615f7
        test ebx, ebx
        //004615f9
        je world_draw_4616be
        //004615ff
        mov eax, dword ptr [ebx]
        //00461601
        mov ecx, ebx
        //00461603
        call dword ptr [eax + 074h]
        //00461606
        test eax, eax
        //00461608
        je world_draw_4616b9
        //0046160e
        mov eax, dword ptr [ebx]
        //00461610
        mov ecx, ebx
        //00461612
        call dword ptr [eax + 080h]
        //00461618
        movzx eax, al
        //0046161b
        test eax, eax
        //0046161d
        jne world_draw_461629
        //0046161f
        push edx
        mov edx, dword ptr [worldRenderVehicles]
        mov eax, dword ptr [edx + 04h]
        pop edx
        //00461624
        jmp world_draw_4616be
        world_draw_461629:
        //00461629
        mov eax, dword ptr [ebx]
        //0046162b
        mov ecx, ebx
        //0046162d
        push 010000001h
        //00461632
        call dword ptr [eax + 078h]
        //00461635
        movzx eax, al
        //00461638
        test eax, eax
        //0046163a
        je world_draw_46164e
        //0046163c
        movzx eax, byte ptr [ebx + 0800h]
        //00461643
        test eax, eax
        //00461645
        je world_draw_46164e
        //00461647
        push edx
        mov edx, dword ptr [worldRenderVehicles]
        mov eax, dword ptr [edx + 04h]
        pop edx
        //0046164c
        jmp world_draw_4616be
        world_draw_46164e:
        //0046164e
        push edx
        mov edx, dword ptr [worldRenderVehicles]
        mov eax, dword ptr [edx + 08h]
        pop edx
        //00461653
        mov ecx, dword ptr [eax + edi*4]
        //00461656
        mov ebx, dword ptr [ecx]
        //00461658
        call dword ptr [ebx + 074h]
        //0046165b
        mov ecx, dword ptr [esp + 030h]
        //0046165f
        mov ebp, dword ptr [esp + 034h]
        //00461663
        mov ebx, dword ptr [esp + 024h]
        //00461667
        mov dword ptr [esp + 010h], ecx
        //0046166b
        mov edx, dword ptr [esp + 028h]
        //0046166f
        mov ecx, dword ptr [esp + 02ch]
        //00461673
        xor esi, esi
        //00461675
        cmp dword ptr [eax + 014h], 0
        //00461679
        jle world_draw_4616df
        //0046167b
        mov dword ptr [esp + 018h], ecx
        //0046167f
        mov dword ptr [esp + 01ch], edx
        //00461683
        mov dword ptr [esp + 014h], edi
        //00461687
        mov edi, eax
        world_draw_461689:
        //00461689
        mov edx, dword ptr [edi + 018h]
        //0046168c
        mov ecx, dword ptr [esp + 018h]
        //00461690
        push ecx
        //00461691
        mov ecx, dword ptr [esp + 020h]
        //00461695
        push ecx
        //00461696
        push ebx
        //00461697
        push ebp
        //00461698
        mov ecx, dword ptr [esp + 020h]
        //0046169c
        push ecx
        //0046169d
        mov ecx, dword ptr [edx + esi*4]
        //004616a0
        push dword ptr [edi + 4]
        //004616a3
        call DrawPhysicalFactoryFlareNative
        //004616a8
        inc esi
        //004616a9
        cmp esi, dword ptr [edi + 014h]
        //004616ac
        jl world_draw_461689
        //004616ae
        mov edi, dword ptr [esp + 014h]
        //004616b2
        push edx
        mov edx, dword ptr [worldRenderVehicles]
        mov eax, dword ptr [edx + 04h]
        pop edx
        //004616b7
        jmp world_draw_4616be
        world_draw_4616b9:
        //004616b9
        push edx
        mov edx, dword ptr [worldRenderVehicles]
        mov eax, dword ptr [edx + 04h]
        pop edx
        world_draw_4616be:
        //004616be
        inc edi
        //004616bf
        cmp edi, eax
        //004616c1
        jl world_draw_4615ee
        //004616c7
        mov ebx, dword ptr [esp + 0ch]
        //004616cb
        mov esi, dword ptr [esp + 8]
        //004616cf
        mov edi, dword ptr [esp + 4]
        //004616d3
        mov ebp, dword ptr [esp]
        world_draw_4616d6:
        //004616d6
        call EndPhysicalFactoryFlares
        //004616db
        add esp, 038h
        //004616de
        ret
        world_draw_4616df:
        //004616df
        push edx
        mov edx, dword ptr [worldRenderVehicles]
        mov eax, dword ptr [edx + 04h]
        pop edx
        //004616e4
        jmp world_draw_4616be
    }
}
