alignas(4) static const unsigned char drawingConstant_903f7c[] = {0x00, 0x00, 0x00, 0x00};
alignas(4) static const unsigned char drawingConstant_903f80[] = {0x92, 0x0a, 0x86, 0x3e};
__declspec(naked) void __cdecl nativeQueuedDebugLines() {
    __asm {
        //0067f9d0
        push esi
        //0067f9d1
        push ebx
        //0067f9d2
        sub esp, 010h
        //0067f9d5
        push eax
        mov eax, dword ptr [debugLineCountCell]
        cmp dword ptr [eax + 00h], 0
        pop eax
        //0067f9dc
        jne drawing_67f9e4
        //0067f9de
        add esp, 010h
        //0067f9e1
        pop ebx
        //0067f9e2
        pop esi
        //0067f9e3
        ret
        drawing_67f9e4:
        //0067f9e4
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f9ea
        mov eax, dword ptr [ecx]
        //0067f9ec
        push 2
        //0067f9ee
        call dword ptr [eax + 014ch]
        //0067f9f4
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f9fa
        mov eax, dword ptr [ecx]
        //0067f9fc
        push 2
        //0067f9fe
        push 0
        //0067fa00
        call dword ptr [eax + 064h]
        //0067fa03
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067fa09
        mov eax, dword ptr [ecx]
        //0067fa0b
        push 3
        //0067fa0d
        push 0
        //0067fa0f
        call dword ptr [eax + 068h]
        //0067fa12
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067fa18
        mov eax, dword ptr [ecx]
        //0067fa1a
        push 2
        //0067fa1c
        push 0
        //0067fa1e
        call dword ptr [eax + 084h]
        //0067fa24
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067fa2a
        mov eax, dword ptr [ecx]
        //0067fa2c
        push 3
        //0067fa2e
        push 0
        //0067fa30
        call dword ptr [eax + 088h]
        //0067fa36
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067fa3c
        mov edx, dword ptr [ecx]
        //0067fa3e
        mov eax, 1
        //0067fa43
        push eax
        //0067fa44
        push eax
        //0067fa45
        call dword ptr [edx + 064h]
        //0067fa48
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067fa4e
        mov eax, dword ptr [ecx]
        //0067fa50
        push 0
        //0067fa52
        call dword ptr [eax + 01c0h]
        //0067fa58
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067fa5e
        mov eax, dword ptr [ecx]
        //0067fa60
        push 6
        //0067fa62
        push 5
        //0067fa64
        call dword ptr [eax + 01ach]
        //0067fa6a
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067fa70
        mov eax, dword ptr [ecx]
        //0067fa72
        push 1
        //0067fa74
        call dword ptr [eax + 01d8h]
        //0067fa7a
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067fa80
        mov eax, dword ptr [ecx]
        //0067fa82
        push 0
        //0067fa84
        call dword ptr [eax + 01dch]
        //0067fa8a
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067fa90
        mov eax, dword ptr [ecx]
        //0067fa92
        push 5
        //0067fa94
        call dword ptr [eax + 01e0h]
        //0067fa9a
        xor esi, esi
        //0067fa9c
        xor ebx, ebx
        //0067fa9e
        push eax
        mov eax, dword ptr [debugLineCountCell]
        mov edx, dword ptr [eax + 00h]
        pop eax
        //0067faa4
        test edx, edx
        //0067faa6
        jbe drawing_67fb61
        //0067faac
        mov dword ptr [esp + 0ch], edi
        //0067fab0
        mov dword ptr [esp + 8], ebp
        drawing_67fab4:
        //0067fab4
        lea ecx, [ebx + ebx]
        //0067fab7
        add ecx, ecx
        //0067fab9
        lea ebp, [ecx + ecx]
        //0067fabc
        add ebp, ebp
        //0067fabe
        add ebp, ebp
        //0067fac0
        push edx
        mov edx, dword ptr [debugLineDataCell]
        mov eax, dword ptr [edx + 00h]
        pop edx
        //0067fac5
        mov eax, dword ptr [eax + ecx*8 + 01ch]
        //0067fac9
        push edx
        mov edx, dword ptr [debugLineFrameCell]
        sub eax, dword ptr [edx + 00h]
        pop edx
        //0067facf
        lea ecx, [eax + 0ah]
        //0067fad2
        test ecx, ecx
        //0067fad4
        jg drawing_67fadb
        //0067fad6
        inc ebx
        //0067fad7
        mov esi, ebx
        //0067fad9
        jmp drawing_67fb49
        drawing_67fadb:
        //0067fadb
        mov dword ptr [esp], 0200000ffh
        //0067fae2
        lea edi, [eax + eax + 014h]
        //0067fae6
        add edi, edi
        //0067fae8
        add edi, edi
        //0067faea
        add edi, edi
        //0067faec
        add edi, edi
        //0067faee
        imul edi, ecx
        //0067faf1
        mov eax, 066666667h
        //0067faf6
        imul edi
        //0067faf8
        mov ecx, edx
        //0067fafa
        sar ecx, 2
        //0067fafd
        sar edi, 01fh
        //0067fb00
        sub ecx, edi
        //0067fb02
        mov eax, 066666667h
        //0067fb07
        imul ecx
        //0067fb09
        sar edx, 2
        //0067fb0c
        sar ecx, 01fh
        //0067fb0f
        sub edx, ecx
        //0067fb11
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067fb17
        mov byte ptr [esp + 3], dl
        //0067fb1b
        mov eax, dword ptr [ecx]
        //0067fb1d
        push dword ptr [esp]
        //0067fb20
        call dword ptr [eax + 098h]
        //0067fb26
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067fb2c
        push edx
        mov edx, dword ptr [debugLineDataCell]
        mov eax, dword ptr [edx + 00h]
        pop edx
        //0067fb31
        add eax, ebp
        //0067fb33
        mov edx, dword ptr [ecx]
        //0067fb35
        push 0ch
        //0067fb37
        push eax
        //0067fb38
        push 1
        //0067fb3a
        push 3
        //0067fb3c
        call dword ptr [edx + 0158h]
        //0067fb42
        push eax
        mov eax, dword ptr [debugLineCountCell]
        mov edx, dword ptr [eax + 00h]
        pop eax
        //0067fb48
        inc ebx
        drawing_67fb49:
        //0067fb49
        cmp ebx, edx
        //0067fb4b
        jb drawing_67fab4
        //0067fb51
        mov edi, dword ptr [esp + 0ch]
        //0067fb55
        mov ebp, dword ptr [esp + 8]
        //0067fb59
        test esi, esi
        //0067fb5b
        ja drawing_67fc45
        drawing_67fb61:
        //0067fb61
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067fb67
        mov eax, dword ptr [ecx]
        //0067fb69
        push 4
        //0067fb6b
        call dword ptr [eax + 01e0h]
        //0067fb71
        xor esi, esi
        //0067fb73
        push eax
        mov eax, dword ptr [debugLineCountCell]
        cmp dword ptr [eax + 00h], 0
        pop eax
        //0067fb7a
        jbe drawing_67fc19
        //0067fb80
        lea ebx, [esi + esi]
        //0067fb83
        add ebx, ebx
        //0067fb85
        add ebx, ebx
        //0067fb87
        add ebx, ebx
        //0067fb89
        add ebx, ebx
        //0067fb8b
        mov dword ptr [esp + 0ch], edi
        drawing_67fb8f:
        //0067fb8f
        push edx
        mov edx, dword ptr [debugLineDataCell]
        mov eax, dword ptr [edx + 00h]
        pop edx
        //0067fb94
        mov edi, dword ptr [ebx + eax + 018h]
        //0067fb98
        mov eax, dword ptr [ebx + eax + 01ch]
        //0067fb9c
        mov dword ptr [esp + 4], edi
        //0067fba0
        shr edi, 018h
        //0067fba3
        push edx
        mov edx, dword ptr [debugLineFrameCell]
        sub eax, dword ptr [edx + 00h]
        pop edx
        //0067fba9
        add eax, 0ah
        //0067fbac
        imul edi, eax
        //0067fbaf
        imul edi, eax
        //0067fbb2
        mov eax, 066666667h
        //0067fbb7
        imul edi
        //0067fbb9
        mov ecx, edx
        //0067fbbb
        sar ecx, 2
        //0067fbbe
        sar edi, 01fh
        //0067fbc1
        sub ecx, edi
        //0067fbc3
        mov eax, 066666667h
        //0067fbc8
        imul ecx
        //0067fbca
        sar edx, 2
        //0067fbcd
        sar ecx, 01fh
        //0067fbd0
        sub edx, ecx
        //0067fbd2
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067fbd8
        mov byte ptr [esp + 7], dl
        //0067fbdc
        mov eax, dword ptr [ecx]
        //0067fbde
        push dword ptr [esp + 4]
        //0067fbe2
        call dword ptr [eax + 098h]
        //0067fbe8
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067fbee
        mov eax, ebx
        //0067fbf0
        mov edx, dword ptr [ecx]
        //0067fbf2
        push edx
        mov edx, dword ptr [debugLineDataCell]
        add eax, dword ptr [edx + 00h]
        pop edx
        //0067fbf8
        push 0ch
        //0067fbfa
        push eax
        //0067fbfb
        push 1
        //0067fbfd
        push 3
        //0067fbff
        call dword ptr [edx + 0158h]
        //0067fc05
        add ebx, 020h
        //0067fc08
        inc esi
        //0067fc09
        push eax
        mov eax, dword ptr [debugLineCountCell]
        cmp esi, dword ptr [eax + 00h]
        pop eax
        //0067fc0f
        jb drawing_67fb8f
        //0067fc15
        mov edi, dword ptr [esp + 0ch]
        drawing_67fc19:
        //0067fc19
        push eax
        mov eax, dword ptr [debugLineFrameCell]
        inc dword ptr [eax + 00h]
        pop eax
        //0067fc1f
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067fc25
        mov eax, dword ptr [ecx]
        //0067fc27
        push 0
        //0067fc29
        call dword ptr [eax + 01b0h]
        //0067fc2f
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067fc35
        mov eax, dword ptr [ecx]
        //0067fc37
        push 1
        //0067fc39
        call dword ptr [eax + 01dch]
        //0067fc3f
        add esp, 010h
        //0067fc42
        pop ebx
        //0067fc43
        pop esi
        //0067fc44
        ret
        drawing_67fc45:
        //0067fc45
        mov eax, edx
        //0067fc47
        sub eax, esi
        //0067fc49
        test eax, eax
        //0067fc4b
        jle drawing_67fc8c
        //0067fc4d
        push edx
        mov edx, dword ptr [debugLineDataCell]
        mov eax, dword ptr [edx + 00h]
        pop edx
        //0067fc52
        lea ecx, [esi + esi]
        //0067fc55
        add ecx, ecx
        //0067fc57
        add ecx, ecx
        //0067fc59
        add ecx, ecx
        //0067fc5b
        add ecx, ecx
        //0067fc5d
        lea ecx, [eax + ecx]
        //0067fc60
        add edx, edx
        //0067fc62
        add edx, edx
        //0067fc64
        add edx, edx
        //0067fc66
        add edx, edx
        //0067fc68
        add edx, edx
        //0067fc6a
        mov ebx, esi
        //0067fc6c
        neg ebx
        //0067fc6e
        add ebx, ebx
        //0067fc70
        add ebx, ebx
        //0067fc72
        add ebx, ebx
        //0067fc74
        add ebx, ebx
        //0067fc76
        add ebx, ebx
        //0067fc78
        add edx, ebx
        //0067fc7a
        push edx
        //0067fc7b
        push ecx
        //0067fc7c
        push eax
        //0067fc7d
        call debugMoveMemory
        //0067fc82
        add esp, 0ch
        //0067fc85
        push edx
        mov edx, dword ptr [debugLineCountCell]
        mov eax, dword ptr [edx + 00h]
        pop edx
        //0067fc8a
        sub eax, esi
        drawing_67fc8c:
        //0067fc8c
        push edx
        mov edx, dword ptr [debugLineCountCell]
        mov dword ptr [edx + 00h], eax
        pop edx
        //0067fc91
        jmp drawing_67fb61
    }
}
__declspec(naked) void __fastcall nativeDebugBox(const NativeScoreBoundingBox*, void*, std::uint32_t) {
    __asm {
        //0067f288
        push ebx
        //0067f289
        sub esp, 02ch
        //0067f28c
        fld dword ptr [ecx]
        //0067f28e
        fcomp dword ptr [ecx + 0ch]
        //0067f291
        fnstsw ax
        //0067f293
        sahf
        //0067f294
        ja drawing_67f2ac
        //0067f296
        fld dword ptr [ecx + 4]
        //0067f299
        fcomp dword ptr [ecx + 010h]
        //0067f29c
        fnstsw ax
        //0067f29e
        sahf
        //0067f29f
        ja drawing_67f2ac
        //0067f2a1
        fld dword ptr [ecx + 8]
        //0067f2a4
        fcomp dword ptr [ecx + 014h]
        //0067f2a7
        fnstsw ax
        //0067f2a9
        sahf
        //0067f2aa
        jbe drawing_67f2b3
        drawing_67f2ac:
        //0067f2ac
        mov eax, 1
        //0067f2b1
        jmp drawing_67f2b5
        drawing_67f2b3:
        //0067f2b3
        xor eax, eax
        drawing_67f2b5:
        //0067f2b5
        test eax, eax
        //0067f2b7
        jne drawing_67f3f4
        //0067f2bd
        push edx
        mov edx, dword ptr [debugBoxInitializedCell]
        movzx eax, byte ptr [edx + 00h]
        pop edx
        //0067f2c4
        test al, 1
        //0067f2c6
        jne drawing_67f2d2
        //0067f2c8
        or eax, 0ffffff01h
        //0067f2cd
        push edx
        mov edx, dword ptr [debugBoxInitializedCell]
        mov byte ptr [edx + 00h], al
        pop edx
        drawing_67f2d2:
        //0067f2d2
        push edx
        mov edx, dword ptr [debugSwapCell]
        movzx eax, byte ptr [edx + 00h]
        pop edx
        //0067f2d9
        test eax, eax
        //0067f2db
        je drawing_67f2ef
        //0067f2dd
        movzx edx, byte ptr [esp + 034h]
        //0067f2e2
        movzx eax, byte ptr [esp + 036h]
        //0067f2e7
        mov byte ptr [esp + 034h], al
        //0067f2eb
        mov byte ptr [esp + 036h], dl
        drawing_67f2ef:
        //0067f2ef
        xor eax, eax
        //0067f2f1
        mov edx, dword ptr [esp + 034h]
        //0067f2f5
        xor ebx, ebx
        //0067f2f7
        mov dword ptr [esp + 014h], edx
        //0067f2fb
        mov dword ptr [esp + 8], esi
        //0067f2ff
        mov dword ptr [esp + 4], edi
        //0067f303
        mov dword ptr [esp], ebp
        drawing_67f306:
        //0067f306
        lea edx, [ecx + 4]
        //0067f309
        lea ebp, [ecx + 01ch]
        //0067f30c
        mov dword ptr [esp + 0ch], ebp
        //0067f310
        mov dword ptr [esp + 010h], ebx
        //0067f314
        mov dword ptr [esp + 018h], ecx
        drawing_67f318:
        //0067f318
        mov dword ptr [esp + 01ch], eax
        //0067f31c
        mov esi, dword ptr [esp + 018h]
        //0067f320
        mov ecx, dword ptr [esi]
        //0067f322
        mov ebx, dword ptr [edx]
        //0067f324
        mov edi, dword ptr [esp + 010h]
        //0067f328
        mov ebp, dword ptr [edi + esi + 8]
        //0067f32c
        lea eax, [eax + eax]
        //0067f32f
        push edx
        mov edx, dword ptr [debugBoxBase]
        mov dword ptr [eax*8 + edx + 00h], ecx
        pop edx
        //0067f336
        push edx
        mov edx, dword ptr [debugBoxBase]
        mov dword ptr [eax*8 + edx + 04h], ebx
        pop edx
        //0067f33d
        push edx
        mov edx, dword ptr [debugBoxBase]
        mov dword ptr [eax*8 + edx + 08h], ebp
        pop edx
        //0067f344
        mov ebp, dword ptr [esp + 014h]
        //0067f348
        push edx
        mov edx, dword ptr [debugBoxBase]
        mov dword ptr [eax*8 + edx + 0ch], ebp
        pop edx
        //0067f34f
        mov ecx, dword ptr [esi + 0ch]
        //0067f352
        mov ebx, dword ptr [edx]
        //0067f354
        mov esi, dword ptr [edi + esi + 8]
        //0067f358
        mov dword ptr [esp + 020h], ecx
        //0067f35c
        add edx, 0ch
        //0067f35f
        mov dword ptr [esp + 024h], ebx
        //0067f363
        mov dword ptr [esp + 028h], esi
        //0067f367
        push edx
        mov edx, dword ptr [debugBoxBase]
        mov dword ptr [eax*8 + edx + 010h], ecx
        pop edx
        //0067f36e
        mov ecx, dword ptr [esp + 0ch]
        //0067f372
        push edx
        mov edx, dword ptr [debugBoxBase]
        mov dword ptr [eax*8 + edx + 014h], ebx
        pop edx
        //0067f379
        push edx
        mov edx, dword ptr [debugBoxBase]
        mov dword ptr [eax*8 + edx + 018h], esi
        pop edx
        //0067f380
        push edx
        mov edx, dword ptr [debugBoxBase]
        mov dword ptr [eax*8 + edx + 01ch], ebp
        pop edx
        //0067f387
        mov eax, dword ptr [esp + 01ch]
        //0067f38b
        add eax, 2
        //0067f38e
        cmp ecx, edx
        //0067f390
        ja drawing_67f318
        //0067f392
        mov ebx, edi
        //0067f394
        mov ecx, dword ptr [esp + 018h]
        //0067f398
        add ebx, 0ch
        //0067f39b
        cmp ebx, 018h
        //0067f39e
        jl drawing_67f306
        //0067f3a4
        mov esi, dword ptr [esp + 8]
        //0067f3a8
        mov edi, dword ptr [esp + 4]
        //0067f3ac
        mov ebp, dword ptr [esp]
        //0067f3af
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f3b5
        mov eax, dword ptr [ecx]
        //0067f3b7
        push eax
        mov eax, dword ptr [debugColoredDeclarationCell]
        mov eax, dword ptr [eax + 00h]
        xchg eax, dword ptr [esp]
        //0067f3bd
        call dword ptr [eax + 0148h]
        //0067f3c3
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f3c9
        mov eax, dword ptr [ecx]
        //0067f3cb
        push 1
        //0067f3cd
        push 0
        //0067f3cf
        call dword ptr [eax + 064h]
        //0067f3d2
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f3d8
        mov eax, dword ptr [ecx]
        //0067f3da
        push 010h
        //0067f3dc
        push eax
        mov eax, dword ptr [debugBoxBase]
        lea eax, [eax + 00h]
        xchg eax, dword ptr [esp]
        //0067f3e1
        push eax
        mov eax, dword ptr [debugBoxIndicesBase]
        lea eax, [eax + 00h]
        xchg eax, dword ptr [esp]
        //0067f3e6
        push 0ch
        //0067f3e8
        push 8
        //0067f3ea
        push 0
        //0067f3ec
        push 2
        //0067f3ee
        call dword ptr [eax + 015ch]
        drawing_67f3f4:
        //0067f3f4
        add esp, 02ch
        //0067f3f7
        pop ebx
        //0067f3f8
        ret 4
    }
}
__declspec(naked) void __fastcall nativeDebugPolyline(const NativeScoreVector*, std::int32_t, std::uint32_t) {
    __asm {
        //0067f820
        push esi
        //0067f821
        push ebp
        //0067f822
        mov esi, edx
        //0067f824
        mov ebp, ecx
        //0067f826
        test ebp, ebp
        //0067f828
        je drawing_67f8e3
        //0067f82e
        cmp esi, 2
        //0067f831
        jge drawing_67f838
        //0067f833
        pop ebp
        //0067f834
        pop esi
        //0067f835
        ret 4
        drawing_67f838:
        //0067f838
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f83e
        mov eax, dword ptr [ecx]
        //0067f840
        push 2
        //0067f842
        call dword ptr [eax + 014ch]
        //0067f848
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f84e
        mov eax, dword ptr [ecx]
        //0067f850
        push dword ptr [esp + 0ch]
        //0067f854
        call dword ptr [eax + 098h]
        //0067f85a
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f860
        mov eax, dword ptr [ecx]
        //0067f862
        push 2
        //0067f864
        push 0
        //0067f866
        call dword ptr [eax + 064h]
        //0067f869
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f86f
        mov eax, dword ptr [ecx]
        //0067f871
        push 3
        //0067f873
        push 0
        //0067f875
        call dword ptr [eax + 068h]
        //0067f878
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f87e
        mov eax, dword ptr [ecx]
        //0067f880
        push 2
        //0067f882
        push 0
        //0067f884
        call dword ptr [eax + 084h]
        //0067f88a
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f890
        mov eax, dword ptr [ecx]
        //0067f892
        push 3
        //0067f894
        push 0
        //0067f896
        call dword ptr [eax + 088h]
        //0067f89c
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f8a2
        mov eax, dword ptr [ecx]
        //0067f8a4
        mov edx, 1
        //0067f8a9
        push edx
        //0067f8aa
        push edx
        //0067f8ab
        call dword ptr [eax + 064h]
        //0067f8ae
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f8b4
        mov eax, dword ptr [ecx]
        //0067f8b6
        push 0
        //0067f8b8
        call dword ptr [eax + 01b0h]
        //0067f8be
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f8c4
        mov eax, dword ptr [ecx]
        //0067f8c6
        push 0
        //0067f8c8
        call dword ptr [eax + 01c0h]
        //0067f8ce
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f8d4
        mov eax, dword ptr [ecx]
        //0067f8d6
        dec esi
        //0067f8d7
        push 0ch
        //0067f8d9
        push ebp
        //0067f8da
        push esi
        //0067f8db
        push 3
        //0067f8dd
        call dword ptr [eax + 0158h]
        drawing_67f8e3:
        //0067f8e3
        pop ebp
        //0067f8e4
        pop esi
        //0067f8e5
        ret 4
    }
}
__declspec(naked) void __stdcall nativeDebugLine(float, float, float, float, float, float, std::uint32_t) {
    __asm {
        //0067f8e8
        sub esp, 018h
        //0067f8eb
        mov eax, dword ptr [esp + 01ch]
        //0067f8ef
        mov dword ptr [esp], eax
        //0067f8f2
        mov edx, dword ptr [esp + 020h]
        //0067f8f6
        mov ecx, dword ptr [esp + 024h]
        //0067f8fa
        mov dword ptr [esp + 4], edx
        //0067f8fe
        mov eax, dword ptr [esp + 028h]
        //0067f902
        mov dword ptr [esp + 8], ecx
        //0067f906
        mov dword ptr [esp + 0ch], eax
        //0067f90a
        mov eax, dword ptr [esp + 02ch]
        //0067f90e
        mov dword ptr [esp + 010h], eax
        //0067f912
        mov eax, dword ptr [esp + 030h]
        //0067f916
        mov dword ptr [esp + 014h], eax
        //0067f91a
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f920
        mov eax, dword ptr [ecx]
        //0067f922
        push 2
        //0067f924
        call dword ptr [eax + 014ch]
        //0067f92a
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f930
        mov eax, dword ptr [ecx]
        //0067f932
        push dword ptr [esp + 034h]
        //0067f936
        call dword ptr [eax + 098h]
        //0067f93c
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f942
        mov eax, dword ptr [ecx]
        //0067f944
        push 2
        //0067f946
        push 0
        //0067f948
        call dword ptr [eax + 064h]
        //0067f94b
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f951
        mov eax, dword ptr [ecx]
        //0067f953
        push 3
        //0067f955
        push 0
        //0067f957
        call dword ptr [eax + 068h]
        //0067f95a
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f960
        mov eax, dword ptr [ecx]
        //0067f962
        push 2
        //0067f964
        push 0
        //0067f966
        call dword ptr [eax + 084h]
        //0067f96c
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f972
        mov eax, dword ptr [ecx]
        //0067f974
        push 3
        //0067f976
        push 0
        //0067f978
        call dword ptr [eax + 088h]
        //0067f97e
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f984
        mov eax, dword ptr [ecx]
        //0067f986
        mov edx, 1
        //0067f98b
        push edx
        //0067f98c
        push edx
        //0067f98d
        call dword ptr [eax + 064h]
        //0067f990
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f996
        mov eax, dword ptr [ecx]
        //0067f998
        push 0
        //0067f99a
        call dword ptr [eax + 01b0h]
        //0067f9a0
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f9a6
        mov eax, dword ptr [ecx]
        //0067f9a8
        push 0
        //0067f9aa
        call dword ptr [eax + 01c0h]
        //0067f9b0
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f9b6
        mov eax, dword ptr [ecx]
        //0067f9b8
        lea edx, [esp]
        //0067f9bb
        push 0ch
        //0067f9bd
        push edx
        //0067f9be
        push 1
        //0067f9c0
        push 3
        //0067f9c2
        call dword ptr [eax + 0158h]
        //0067f9c8
        add esp, 018h
        //0067f9cb
        ret 01ch
    }
}
__declspec(naked) void __fastcall nativeDebugWireSphere(const NativeScoreVector*, void*, float, std::uint32_t) {
    __asm {
        //0067f3fc
        push ebx
        //0067f3fd
        sub esp, 070h
        //0067f400
        mov ebx, ecx
        //0067f402
        fld dword ptr [esp + 078h]
        //0067f406
        fst dword ptr [esp]
        //0067f409
        fcomp dword ptr [drawingConstant_903f7c]
        //0067f40f
        fnstsw ax
        //0067f411
        sahf
        //0067f412
        jb drawing_67f816
        //0067f418
        push edx
        mov edx, dword ptr [debugWireInitializedCell]
        movzx eax, byte ptr [edx + 00h]
        pop edx
        //0067f41f
        test al, 1
        //0067f421
        jne drawing_67f42d
        //0067f423
        or eax, 0ffffff01h
        //0067f428
        push edx
        mov edx, dword ptr [debugWireInitializedCell]
        mov byte ptr [edx + 00h], al
        pop edx
        drawing_67f42d:
        //0067f42d
        push edx
        mov edx, dword ptr [debugSwapCell]
        movzx eax, byte ptr [edx + 00h]
        pop edx
        //0067f434
        test eax, eax
        //0067f436
        je drawing_67f44a
        //0067f438
        movzx edx, byte ptr [esp + 07ch]
        //0067f43d
        movzx eax, byte ptr [esp + 07eh]
        //0067f442
        mov byte ptr [esp + 07ch], al
        //0067f446
        mov byte ptr [esp + 07eh], dl
        drawing_67f44a:
        //0067f44a
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f450
        mov eax, dword ptr [ecx]
        //0067f452
        push 2
        //0067f454
        call dword ptr [eax + 014ch]
        //0067f45a
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f460
        mov eax, dword ptr [ecx]
        //0067f462
        push dword ptr [esp + 07ch]
        //0067f466
        call dword ptr [eax + 098h]
        //0067f46c
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f472
        mov eax, dword ptr [ecx]
        //0067f474
        push 3
        //0067f476
        push 0
        //0067f478
        call dword ptr [eax + 064h]
        //0067f47b
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f481
        mov eax, dword ptr [ecx]
        //0067f483
        push 3
        //0067f485
        push 0
        //0067f487
        call dword ptr [eax + 06ch]
        //0067f48a
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f490
        mov eax, dword ptr [ecx]
        //0067f492
        push 3
        //0067f494
        push 0
        //0067f496
        call dword ptr [eax + 084h]
        //0067f49c
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f4a2
        mov eax, dword ptr [ecx]
        //0067f4a4
        push 3
        //0067f4a6
        push 0
        //0067f4a8
        call dword ptr [eax + 08ch]
        //0067f4ae
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f4b4
        mov eax, dword ptr [ecx]
        //0067f4b6
        mov edx, 1
        //0067f4bb
        push edx
        //0067f4bc
        push edx
        //0067f4bd
        call dword ptr [eax + 064h]
        //0067f4c0
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f4c6
        mov eax, dword ptr [ecx]
        //0067f4c8
        push 6
        //0067f4ca
        push 2
        //0067f4cc
        call dword ptr [eax + 01ach]
        //0067f4d2
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f4d8
        mov eax, dword ptr [ecx]
        //0067f4da
        push 0
        //0067f4dc
        call dword ptr [eax + 01c0h]
        //0067f4e2
        fld dword ptr [drawingConstant_903f7c]
        //0067f4e8
        xor eax, eax
        //0067f4ea
        fld dword ptr [drawingConstant_903f80]
        //0067f4f0
        fld dword ptr [esp]
        drawing_67f4f3:
        //0067f4f3
        fld st(2)
        //0067f4f5
        mov ecx, dword ptr [ebx + 4]
        //0067f4f8
        fxch st(2)
        //0067f4fa
        fadd st(3), st(0)
        //0067f4fc
        fxch st(2)
        //0067f4fe
        fsincos
        //0067f500
        fmul st(0), st(2)
        //0067f502
        fxch st(1)
        //0067f504
        fmul st(0), st(2)
        //0067f506
        fxch st(1)
        //0067f508
        fadd dword ptr [ebx]
        //0067f50a
        fxch st(1)
        //0067f50c
        fadd dword ptr [ebx + 8]
        //0067f50f
        fxch st(1)
        //0067f511
        fstp dword ptr [esp + 064h]
        //0067f515
        mov edx, dword ptr [esp + 064h]
        //0067f519
        mov dword ptr [esp + 068h], ecx
        //0067f51d
        fstp dword ptr [esp + 06ch]
        //0067f521
        push ecx
        mov ecx, dword ptr [debugWireBase]
        mov dword ptr [eax + ecx + 00h], edx
        pop ecx
        //0067f527
        mov edx, dword ptr [esp + 06ch]
        //0067f52b
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [eax + edx + 04h], ecx
        pop edx
        //0067f531
        push ecx
        mov ecx, dword ptr [debugWireBase]
        mov dword ptr [eax + ecx + 08h], edx
        pop ecx
        //0067f537
        add eax, 0ch
        //0067f53a
        cmp eax, 0120h
        //0067f53f
        jle drawing_67f4f3
        //0067f541
        fstp st(1)
        //0067f543
        fstp st(1)
        //0067f545
        fstp st(0)
        //0067f547
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f54d
        mov eax, dword ptr [ecx]
        //0067f54f
        push 0ch
        //0067f551
        push eax
        mov eax, dword ptr [debugWireBase]
        lea eax, [eax + 00h]
        xchg eax, dword ptr [esp]
        //0067f556
        push 018h
        //0067f558
        push 3
        //0067f55a
        call dword ptr [eax + 0158h]
        //0067f560
        fld dword ptr [drawingConstant_903f7c]
        //0067f566
        xor eax, eax
        //0067f568
        fld dword ptr [drawingConstant_903f80]
        //0067f56e
        fld dword ptr [esp]
        drawing_67f571:
        //0067f571
        fld st(2)
        //0067f573
        mov edx, dword ptr [ebx]
        //0067f575
        fxch st(2)
        //0067f577
        fadd st(3), st(0)
        //0067f579
        fxch st(2)
        //0067f57b
        fsincos
        //0067f57d
        fmul st(0), st(2)
        //0067f57f
        fxch st(1)
        //0067f581
        fmul st(0), st(2)
        //0067f583
        fxch st(1)
        //0067f585
        fadd dword ptr [ebx + 4]
        //0067f588
        fxch st(1)
        //0067f58a
        fadd dword ptr [ebx + 8]
        //0067f58d
        mov dword ptr [esp + 058h], edx
        //0067f591
        fxch st(1)
        //0067f593
        fstp dword ptr [esp + 05ch]
        //0067f597
        fstp dword ptr [esp + 060h]
        //0067f59b
        mov ecx, dword ptr [esp + 05ch]
        //0067f59f
        push ecx
        mov ecx, dword ptr [debugWireBase]
        mov dword ptr [eax + ecx + 00h], edx
        pop ecx
        //0067f5a5
        mov edx, dword ptr [esp + 060h]
        //0067f5a9
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [eax + edx + 04h], ecx
        pop edx
        //0067f5af
        push ecx
        mov ecx, dword ptr [debugWireBase]
        mov dword ptr [eax + ecx + 08h], edx
        pop ecx
        //0067f5b5
        add eax, 0ch
        //0067f5b8
        cmp eax, 0120h
        //0067f5bd
        jle drawing_67f571
        //0067f5bf
        fstp st(1)
        //0067f5c1
        fstp st(1)
        //0067f5c3
        fstp st(0)
        //0067f5c5
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f5cb
        mov eax, dword ptr [ecx]
        //0067f5cd
        push 0ch
        //0067f5cf
        push eax
        mov eax, dword ptr [debugWireBase]
        lea eax, [eax + 00h]
        xchg eax, dword ptr [esp]
        //0067f5d4
        push 018h
        //0067f5d6
        push 3
        //0067f5d8
        call dword ptr [eax + 0158h]
        //0067f5de
        fld dword ptr [drawingConstant_903f7c]
        //0067f5e4
        xor eax, eax
        //0067f5e6
        fld dword ptr [drawingConstant_903f80]
        //0067f5ec
        fld dword ptr [esp]
        drawing_67f5ef:
        //0067f5ef
        fld st(2)
        //0067f5f1
        mov edx, dword ptr [ebx + 8]
        //0067f5f4
        fxch st(2)
        //0067f5f6
        fadd st(3), st(0)
        //0067f5f8
        fxch st(2)
        //0067f5fa
        fsincos
        //0067f5fc
        fmul st(0), st(2)
        //0067f5fe
        fxch st(1)
        //0067f600
        fmul st(0), st(2)
        //0067f602
        fxch st(1)
        //0067f604
        fadd dword ptr [ebx]
        //0067f606
        fxch st(1)
        //0067f608
        fadd dword ptr [ebx + 4]
        //0067f60b
        fxch st(1)
        //0067f60d
        fstp dword ptr [esp + 04ch]
        //0067f611
        mov ecx, dword ptr [esp + 04ch]
        //0067f615
        fstp dword ptr [esp + 050h]
        //0067f619
        mov dword ptr [esp + 054h], edx
        //0067f61d
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [eax + edx + 00h], ecx
        pop edx
        //0067f623
        mov ecx, dword ptr [esp + 050h]
        //0067f627
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [eax + edx + 04h], ecx
        pop edx
        //0067f62d
        push ecx
        mov ecx, dword ptr [debugWireBase]
        mov dword ptr [eax + ecx + 08h], edx
        pop ecx
        //0067f633
        add eax, 0ch
        //0067f636
        cmp eax, 0120h
        //0067f63b
        jle drawing_67f5ef
        //0067f63d
        fstp st(1)
        //0067f63f
        fstp st(1)
        //0067f641
        fstp st(0)
        //0067f643
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f649
        mov eax, dword ptr [ecx]
        //0067f64b
        push 0ch
        //0067f64d
        push eax
        mov eax, dword ptr [debugWireBase]
        lea eax, [eax + 00h]
        xchg eax, dword ptr [esp]
        //0067f652
        push 018h
        //0067f654
        push 3
        //0067f656
        call dword ptr [eax + 0158h]
        //0067f65c
        fld dword ptr [ebx]
        //0067f65e
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f664
        fld dword ptr [esp]
        //0067f667
        fsub st(1), st(0)
        //0067f669
        fld dword ptr [drawingConstant_903f7c]
        //0067f66f
        fld dword ptr [ebx + 4]
        //0067f672
        fadd st(0), st(1)
        //0067f674
        fld dword ptr [ebx + 8]
        //0067f677
        fadd st(0), st(2)
        //0067f679
        fxch st(4)
        //0067f67b
        fstp dword ptr [esp + 040h]
        //0067f67f
        fstp dword ptr [esp + 044h]
        //0067f683
        mov eax, dword ptr [esp + 040h]
        //0067f687
        mov edx, dword ptr [esp + 044h]
        //0067f68b
        fxch st(2)
        //0067f68d
        fstp dword ptr [esp + 048h]
        //0067f691
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [edx + 00h], eax
        pop edx
        //0067f696
        push eax
        mov eax, dword ptr [debugWireBase]
        mov dword ptr [eax + 04h], edx
        pop eax
        //0067f69c
        mov eax, dword ptr [esp + 048h]
        //0067f6a0
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [edx + 08h], eax
        pop edx
        //0067f6a5
        fld dword ptr [ebx]
        //0067f6a7
        faddp st(1), st(0)
        //0067f6a9
        fld dword ptr [ebx + 4]
        //0067f6ac
        fadd st(0), st(2)
        //0067f6ae
        fld dword ptr [ebx + 8]
        //0067f6b1
        faddp st(3), st(0)
        //0067f6b3
        fxch st(1)
        //0067f6b5
        fstp dword ptr [esp + 034h]
        //0067f6b9
        fstp dword ptr [esp + 038h]
        //0067f6bd
        mov eax, dword ptr [esp + 034h]
        //0067f6c1
        fstp dword ptr [esp + 03ch]
        //0067f6c5
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [edx + 0ch], eax
        pop edx
        //0067f6ca
        mov eax, dword ptr [esp + 038h]
        //0067f6ce
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [edx + 010h], eax
        pop edx
        //0067f6d3
        mov eax, dword ptr [esp + 03ch]
        //0067f6d7
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [edx + 014h], eax
        pop edx
        //0067f6dc
        mov eax, dword ptr [ecx]
        //0067f6de
        push 0ch
        //0067f6e0
        push eax
        mov eax, dword ptr [debugWireBase]
        lea eax, [eax + 00h]
        xchg eax, dword ptr [esp]
        //0067f6e5
        push 1
        //0067f6e7
        push 3
        //0067f6e9
        call dword ptr [eax + 0158h]
        //0067f6ef
        fld dword ptr [drawingConstant_903f7c]
        //0067f6f5
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f6fb
        fld dword ptr [ebx]
        //0067f6fd
        fadd st(0), st(1)
        //0067f6ff
        fld dword ptr [ebx + 4]
        //0067f702
        fld dword ptr [esp]
        //0067f705
        fsub st(1), st(0)
        //0067f707
        fld dword ptr [ebx + 8]
        //0067f70a
        fadd st(0), st(4)
        //0067f70c
        fxch st(3)
        //0067f70e
        fstp dword ptr [esp + 028h]
        //0067f712
        fxch st(1)
        //0067f714
        fstp dword ptr [esp + 02ch]
        //0067f718
        mov eax, dword ptr [esp + 028h]
        //0067f71c
        mov edx, dword ptr [esp + 02ch]
        //0067f720
        fxch st(1)
        //0067f722
        fstp dword ptr [esp + 030h]
        //0067f726
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [edx + 00h], eax
        pop edx
        //0067f72b
        push eax
        mov eax, dword ptr [debugWireBase]
        mov dword ptr [eax + 04h], edx
        pop eax
        //0067f731
        mov eax, dword ptr [esp + 030h]
        //0067f735
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [edx + 08h], eax
        pop edx
        //0067f73a
        fld dword ptr [ebx]
        //0067f73c
        fadd st(0), st(2)
        //0067f73e
        fld dword ptr [ebx + 4]
        //0067f741
        faddp st(2), st(0)
        //0067f743
        fld dword ptr [ebx + 8]
        //0067f746
        faddp st(3), st(0)
        //0067f748
        fstp dword ptr [esp + 01ch]
        //0067f74c
        fstp dword ptr [esp + 020h]
        //0067f750
        mov eax, dword ptr [esp + 01ch]
        //0067f754
        fstp dword ptr [esp + 024h]
        //0067f758
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [edx + 0ch], eax
        pop edx
        //0067f75d
        mov eax, dword ptr [esp + 020h]
        //0067f761
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [edx + 010h], eax
        pop edx
        //0067f766
        mov eax, dword ptr [esp + 024h]
        //0067f76a
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [edx + 014h], eax
        pop edx
        //0067f76f
        mov eax, dword ptr [ecx]
        //0067f771
        push 0ch
        //0067f773
        push eax
        mov eax, dword ptr [debugWireBase]
        lea eax, [eax + 00h]
        xchg eax, dword ptr [esp]
        //0067f778
        push 1
        //0067f77a
        push 3
        //0067f77c
        call dword ptr [eax + 0158h]
        //0067f782
        fld dword ptr [drawingConstant_903f7c]
        //0067f788
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f78e
        fld dword ptr [ebx]
        //0067f790
        fadd st(0), st(1)
        //0067f792
        fld dword ptr [ebx + 4]
        //0067f795
        fadd st(0), st(2)
        //0067f797
        fld dword ptr [ebx + 8]
        //0067f79a
        fld dword ptr [esp]
        //0067f79d
        fsub st(1), st(0)
        //0067f79f
        fxch st(3)
        //0067f7a1
        fstp dword ptr [esp + 010h]
        //0067f7a5
        fxch st(1)
        //0067f7a7
        fstp dword ptr [esp + 014h]
        //0067f7ab
        mov eax, dword ptr [esp + 010h]
        //0067f7af
        mov edx, dword ptr [esp + 014h]
        //0067f7b3
        fstp dword ptr [esp + 018h]
        //0067f7b7
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [edx + 00h], eax
        pop edx
        //0067f7bc
        push eax
        mov eax, dword ptr [debugWireBase]
        mov dword ptr [eax + 04h], edx
        pop eax
        //0067f7c2
        mov eax, dword ptr [esp + 018h]
        //0067f7c6
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [edx + 08h], eax
        pop edx
        //0067f7cb
        fld dword ptr [ebx]
        //0067f7cd
        fadd st(0), st(2)
        //0067f7cf
        fld dword ptr [ebx + 4]
        //0067f7d2
        faddp st(3), st(0)
        //0067f7d4
        fld dword ptr [ebx + 8]
        //0067f7d7
        faddp st(2), st(0)
        //0067f7d9
        fstp dword ptr [esp + 4]
        //0067f7dd
        fxch st(1)
        //0067f7df
        fstp dword ptr [esp + 8]
        //0067f7e3
        mov ebx, dword ptr [esp + 4]
        //0067f7e7
        mov eax, dword ptr [esp + 8]
        //0067f7eb
        fstp dword ptr [esp + 0ch]
        //0067f7ef
        push eax
        mov eax, dword ptr [debugWireBase]
        mov dword ptr [eax + 0ch], ebx
        pop eax
        //0067f7f5
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [edx + 010h], eax
        pop edx
        //0067f7fa
        mov eax, dword ptr [esp + 0ch]
        //0067f7fe
        push edx
        mov edx, dword ptr [debugWireBase]
        mov dword ptr [edx + 014h], eax
        pop edx
        //0067f803
        mov eax, dword ptr [ecx]
        //0067f805
        push 0ch
        //0067f807
        push eax
        mov eax, dword ptr [debugWireBase]
        lea eax, [eax + 00h]
        xchg eax, dword ptr [esp]
        //0067f80c
        push 1
        //0067f80e
        push 3
        //0067f810
        call dword ptr [eax + 0158h]
        drawing_67f816:
        //0067f816
        add esp, 070h
        //0067f819
        pop ebx
        //0067f81a
        ret 8
    }
}
__declspec(naked) void __fastcall nativeDebugBillboard(std::int32_t, void*, float, float, float, float, std::uint32_t) {
    __asm {
        //0067eb70
        push edi
        //0067eb71
        push ebx
        //0067eb72
        sub esp, 0e0h
        //0067eb78
        mov ebx, ecx
        //0067eb7a
        mov edi, dword ptr [esp + 0f8h]
        //0067eb81
        push edx
        mov edx, dword ptr [debugBillboardInitializedCell]
        movzx eax, byte ptr [edx + 00h]
        pop edx
        //0067eb88
        test al, 1
        //0067eb8a
        fld dword ptr [esp + 0f8h]
        //0067eb91
        fstp dword ptr [esp + 0c0h]
        //0067eb98
        fld dword ptr [esp + 0f8h]
        //0067eb9f
        fstp dword ptr [esp + 0c4h]
        //0067eba6
        jne drawing_67ebb2
        //0067eba8
        or eax, 0ffffff01h
        //0067ebad
        push edx
        mov edx, dword ptr [debugBillboardInitializedCell]
        mov byte ptr [edx + 00h], al
        pop edx
        drawing_67ebb2:
        //0067ebb2
        xor edx, edx
        //0067ebb4
        mov eax, 03f800000h
        //0067ebb9
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067ebbf
        push eax
        mov eax, dword ptr [debugBillboardBase]
        mov dword ptr [eax + 05ch], edx
        pop eax
        //0067ebc5
        push eax
        mov eax, dword ptr [debugBillboardBase]
        mov dword ptr [eax + 02ch], edx
        pop eax
        //0067ebcb
        push eax
        mov eax, dword ptr [debugBillboardBase]
        mov dword ptr [eax + 028h], edx
        pop eax
        //0067ebd1
        push eax
        mov eax, dword ptr [debugBillboardBase]
        mov dword ptr [eax + 010h], edx
        pop eax
        //0067ebd7
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 044h], eax
        pop edx
        //0067ebdc
        lea edx, [esp + 060h]
        //0067ebe0
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 014h], eax
        pop edx
        //0067ebe5
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 058h], eax
        pop edx
        //0067ebea
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 040h], eax
        pop edx
        //0067ebef
        mov eax, dword ptr [ecx]
        //0067ebf1
        push edx
        //0067ebf2
        call dword ptr [eax + 0110h]
        //0067ebf8
        fld dword ptr [esp + 070h]
        //0067ebfc
        fld dword ptr [esp + 060h]
        //0067ec00
        fmul st(0), st(1)
        //0067ec02
        fst dword ptr [esp + 0c8h]
        //0067ec09
        fld dword ptr [esp + 064h]
        //0067ec0d
        fld st(0)
        //0067ec0f
        fmul dword ptr [esp + 074h]
        //0067ec13
        fst dword ptr [esp + 0cch]
        //0067ec1a
        fld dword ptr [esp + 06ch]
        //0067ec1e
        fld st(0)
        //0067ec20
        fmul dword ptr [esp + 07ch]
        //0067ec24
        fst dword ptr [esp + 0d0h]
        //0067ec2b
        fld dword ptr [esp + 080h]
        //0067ec32
        fmulp st(5), st(0)
        //0067ec34
        fld dword ptr [esp + 078h]
        //0067ec38
        fld st(0)
        //0067ec3a
        fmulp st(4), st(0)
        //0067ec3c
        fxch st(3)
        //0067ec3e
        faddp st(5), st(0)
        //0067ec40
        fld dword ptr [esp + 068h]
        //0067ec44
        fld st(0)
        //0067ec46
        fmulp st(2), st(0)
        //0067ec48
        fxch st(1)
        //0067ec4a
        faddp st(5), st(0)
        //0067ec4c
        fmul st(0), st(5)
        //0067ec4e
        fmulp st(2), st(0)
        //0067ec50
        fxch st(1)
        //0067ec52
        fsubp st(3), st(0)
        //0067ec54
        fld st(1)
        //0067ec56
        fmulp st(1), st(0)
        //0067ec58
        fld dword ptr [esp + 080h]
        //0067ec5f
        fmul st(1), st(0)
        //0067ec61
        fxch st(1)
        //0067ec63
        fsubp st(3), st(0)
        //0067ec65
        fld dword ptr [esp + 074h]
        //0067ec69
        fld st(0)
        //0067ec6b
        fld st(5)
        //0067ec6d
        fld dword ptr [esp + 07ch]
        //0067ec71
        fmul st(2), st(0)
        //0067ec73
        fxch st(1)
        //0067ec75
        fmul st(0), st(4)
        //0067ec77
        fxch st(2)
        //0067ec79
        fmul dword ptr [esp + 060h]
        //0067ec7d
        fsubp st(6), st(0)
        //0067ec7f
        fld st(0)
        //0067ec81
        fmul st(0), st(3)
        //0067ec83
        fsubp st(2), st(0)
        //0067ec85
        fxch st(1)
        //0067ec87
        fdiv st(0), st(5)
        //0067ec89
        fst dword ptr [esp + 0d4h]
        //0067ec90
        fxch st(4)
        //0067ec92
        fchs
        //0067ec94
        fxch st(4)
        //0067ec96
        fstp dword ptr [esp]
        //0067ec99
        fxch st(2)
        //0067ec9b
        fmul st(3), st(0)
        //0067ec9d
        fld dword ptr [esp + 068h]
        //0067eca1
        fmul st(3), st(0)
        //0067eca3
        fxch st(3)
        //0067eca5
        faddp st(4), st(0)
        //0067eca7
        fxch st(3)
        //0067eca9
        fdiv st(0), st(4)
        //0067ecab
        fxch st(2)
        //0067ecad
        fmul st(5), st(0)
        //0067ecaf
        fxch st(2)
        //0067ecb1
        fst dword ptr [esp + 0d8h]
        //0067ecb8
        mov eax, dword ptr [esp]
        //0067ecbb
        fstp dword ptr [esp + 4]
        //0067ecbf
        mov edx, dword ptr [esp + 4]
        //0067ecc3
        fld dword ptr [esp + 0cch]
        //0067ecca
        fsubrp st(5), st(0)
        //0067eccc
        fxch st(3)
        //0067ecce
        fdiv st(4), st(0)
        //0067ecd0
        fxch st(4)
        //0067ecd2
        fst dword ptr [esp + 0cch]
        //0067ecd9
        fstp dword ptr [esp + 8]
        //0067ecdd
        fld dword ptr [esp + 06ch]
        //0067ece1
        fld st(0)
        //0067ece3
        fchs
        //0067ece5
        fmul st(0), st(3)
        //0067ece7
        fld dword ptr [esp + 078h]
        //0067eceb
        fld st(0)
        //0067eced
        fmul st(0), st(6)
        //0067ecef
        faddp st(2), st(0)
        //0067ecf1
        fxch st(1)
        //0067ecf3
        fdiv st(0), st(6)
        //0067ecf5
        fst dword ptr [esp + 0dch]
        //0067ecfc
        fstp dword ptr [esp + 0ch]
        //0067ed00
        fld st(0)
        //0067ed02
        fmul st(0), st(3)
        //0067ed04
        fld dword ptr [esp + 060h]
        //0067ed08
        fmul st(5), st(0)
        //0067ed0a
        fxch st(1)
        //0067ed0c
        fsubp st(5), st(0)
        //0067ed0e
        fxch st(4)
        //0067ed10
        fdiv st(0), st(6)
        //0067ed12
        fxch st(4)
        //0067ed14
        fchs
        //0067ed16
        fmul st(5), st(0)
        //0067ed18
        fxch st(4)
        //0067ed1a
        fst dword ptr [esp + 010h]
        //0067ed1e
        fxch st(2)
        //0067ed20
        fmul st(3), st(0)
        //0067ed22
        fxch st(3)
        //0067ed24
        faddp st(5), st(0)
        //0067ed26
        fxch st(4)
        //0067ed28
        fdiv st(0), st(5)
        //0067ed2a
        fst dword ptr [esp + 014h]
        //0067ed2e
        fld dword ptr [esp + 070h]
        //0067ed32
        fmul st(0), st(5)
        //0067ed34
        fld dword ptr [esp + 0d0h]
        //0067ed3b
        fsubrp st(1), st(0)
        //0067ed3d
        fdiv st(0), st(6)
        //0067ed3f
        fst dword ptr [esp + 018h]
        //0067ed43
        fxch st(4)
        //0067ed45
        fmul dword ptr [esp + 07ch]
        //0067ed49
        fld dword ptr [esp + 064h]
        //0067ed4d
        fmul st(6), st(0)
        //0067ed4f
        fxch st(6)
        //0067ed51
        faddp st(1), st(0)
        //0067ed53
        fdiv st(0), st(6)
        //0067ed55
        fxch st(5)
        //0067ed57
        fmulp st(3), st(0)
        //0067ed59
        fxch st(4)
        //0067ed5b
        fst dword ptr [esp + 01ch]
        //0067ed5f
        fld dword ptr [esp + 0c8h]
        //0067ed66
        fsubrp st(3), st(0)
        //0067ed68
        fxch st(5)
        //0067ed6a
        fdivp st(2), st(0)
        //0067ed6c
        fxch st(1)
        //0067ed6e
        fst dword ptr [esp + 0c8h]
        //0067ed75
        fstp dword ptr [esp + 020h]
        //0067ed79
        fld dword ptr [esp + 088h]
        //0067ed80
        fld st(0)
        //0067ed82
        fxch st(1)
        //0067ed84
        fmul st(2), st(0)
        //0067ed86
        fld dword ptr [esp + 0d4h]
        //0067ed8d
        fchs
        //0067ed8f
        fxch st(1)
        //0067ed91
        fmulp st(5), st(0)
        //0067ed93
        fmul dword ptr [esp + 084h]
        //0067ed9a
        fxch st(1)
        //0067ed9c
        fmul dword ptr [esp + 0dch]
        //0067eda3
        fsubp st(1), st(0)
        //0067eda5
        fld dword ptr [esp + 08ch]
        //0067edac
        fld st(0)
        //0067edae
        fmul st(0), st(4)
        //0067edb0
        fsubp st(2), st(0)
        //0067edb2
        fxch st(1)
        //0067edb4
        fstp dword ptr [esp + 024h]
        //0067edb8
        fmul st(4), st(0)
        //0067edba
        fld dword ptr [esp + 0d8h]
        //0067edc1
        fchs
        //0067edc3
        fmul dword ptr [esp + 084h]
        //0067edca
        fsubrp st(2), st(0)
        //0067edcc
        fxch st(4)
        //0067edce
        fsubp st(1), st(0)
        //0067edd0
        fstp dword ptr [esp + 028h]
        //0067edd4
        fld dword ptr [esp + 0cch]
        //0067eddb
        fchs
        //0067eddd
        fmul dword ptr [esp + 084h]
        //0067ede4
        fsubrp st(2), st(0)
        //0067ede6
        fld dword ptr [esp + 0c8h]
        //0067eded
        fmulp st(3), st(0)
        //0067edef
        fxch st(2)
        //0067edf1
        fsubp st(1), st(0)
        //0067edf3
        fstp dword ptr [esp + 02ch]
        //0067edf7
        mov dword ptr [esp + 060h], eax
        //0067edfb
        mov dword ptr [esp + 064h], edx
        //0067edff
        mov eax, dword ptr [esp + 8]
        //0067ee03
        mov dword ptr [esp + 068h], eax
        //0067ee07
        mov eax, dword ptr [esp + 0ch]
        //0067ee0b
        mov dword ptr [esp + 06ch], eax
        //0067ee0f
        mov eax, dword ptr [esp + 010h]
        //0067ee13
        mov dword ptr [esp + 070h], eax
        //0067ee17
        mov eax, dword ptr [esp + 014h]
        //0067ee1b
        mov dword ptr [esp + 074h], eax
        //0067ee1f
        mov eax, dword ptr [esp + 018h]
        //0067ee23
        mov dword ptr [esp + 078h], eax
        //0067ee27
        mov eax, dword ptr [esp + 01ch]
        //0067ee2b
        mov dword ptr [esp + 07ch], eax
        //0067ee2f
        mov eax, dword ptr [esp + 020h]
        //0067ee33
        mov dword ptr [esp + 080h], eax
        //0067ee3a
        mov eax, dword ptr [esp + 024h]
        //0067ee3e
        mov dword ptr [esp + 084h], eax
        //0067ee45
        mov eax, dword ptr [esp + 028h]
        //0067ee49
        mov dword ptr [esp + 088h], eax
        //0067ee50
        mov eax, dword ptr [esp + 02ch]
        //0067ee54
        mov dword ptr [esp + 08ch], eax
        //0067ee5b
        xor eax, eax
        //0067ee5d
        mov dword ptr [esp + 09ch], edi
        //0067ee64
        mov dword ptr [esp + 0a0h], eax
        //0067ee6b
        mov dword ptr [esp + 0a4h], eax
        //0067ee72
        fld dword ptr [esp + 0d4h]
        //0067ee79
        fmul dword ptr [esp + 0c4h]
        //0067ee80
        fld dword ptr [esp + 0dch]
        //0067ee87
        fmul dword ptr [esp + 0a0h]
        //0067ee8e
        faddp st(1), st(0)
        //0067ee90
        fxch st(1)
        //0067ee92
        fmul dword ptr [esp + 0a4h]
        //0067ee99
        faddp st(1), st(0)
        //0067ee9b
        fstp dword ptr [esp + 0b4h]
        //0067eea2
        fld dword ptr [esp + 064h]
        //0067eea6
        fmul dword ptr [esp + 09ch]
        //0067eead
        fld dword ptr [esp + 070h]
        //0067eeb1
        fmul dword ptr [esp + 0a0h]
        //0067eeb8
        faddp st(1), st(0)
        //0067eeba
        fld dword ptr [esp + 07ch]
        //0067eebe
        fmul dword ptr [esp + 0a4h]
        //0067eec5
        faddp st(1), st(0)
        //0067eec7
        fstp dword ptr [esp + 0b8h]
        //0067eece
        fld dword ptr [esp + 068h]
        //0067eed2
        fmul dword ptr [esp + 09ch]
        //0067eed9
        fld dword ptr [esp + 074h]
        //0067eedd
        fmul dword ptr [esp + 0a0h]
        //0067eee4
        faddp st(1), st(0)
        //0067eee6
        fld dword ptr [esp + 080h]
        //0067eeed
        fmul dword ptr [esp + 0a4h]
        //0067eef4
        faddp st(1), st(0)
        //0067eef6
        fstp dword ptr [esp + 0bch]
        //0067eefd
        mov dword ptr [esp + 090h], eax
        //0067ef04
        mov dword ptr [esp + 094h], edi
        //0067ef0b
        mov dword ptr [esp + 098h], eax
        //0067ef12
        fld dword ptr [esp + 060h]
        //0067ef16
        fmul dword ptr [esp + 090h]
        //0067ef1d
        fld dword ptr [esp + 06ch]
        //0067ef21
        fmul dword ptr [esp + 0c0h]
        //0067ef28
        faddp st(1), st(0)
        //0067ef2a
        fld dword ptr [esp + 078h]
        //0067ef2e
        fmul dword ptr [esp + 098h]
        //0067ef35
        faddp st(1), st(0)
        //0067ef37
        fld st(0)
        //0067ef39
        fxch st(1)
        //0067ef3b
        fst dword ptr [esp + 0a8h]
        //0067ef42
        fld dword ptr [esp + 064h]
        //0067ef46
        fmul dword ptr [esp + 090h]
        //0067ef4d
        fld dword ptr [esp + 070h]
        //0067ef51
        fmul dword ptr [esp + 094h]
        //0067ef58
        faddp st(1), st(0)
        //0067ef5a
        fld dword ptr [esp + 07ch]
        //0067ef5e
        fmul dword ptr [esp + 098h]
        //0067ef65
        faddp st(1), st(0)
        //0067ef67
        fld st(0)
        //0067ef69
        fxch st(1)
        //0067ef6b
        fst dword ptr [esp + 0ach]
        //0067ef72
        fld dword ptr [esp + 068h]
        //0067ef76
        fmul dword ptr [esp + 090h]
        //0067ef7d
        fld dword ptr [esp + 074h]
        //0067ef81
        fmul dword ptr [esp + 094h]
        //0067ef88
        faddp st(1), st(0)
        //0067ef8a
        fld dword ptr [esp + 080h]
        //0067ef91
        fmul dword ptr [esp + 098h]
        //0067ef98
        faddp st(1), st(0)
        //0067ef9a
        fst dword ptr [esp + 0b0h]
        //0067efa1
        fst dword ptr [esp + 0dch]
        //0067efa8
        fld dword ptr [esp + 0b4h]
        //0067efaf
        fsubr dword ptr [esp + 0ech]
        //0067efb6
        fsub st(0), st(4)
        //0067efb8
        fld dword ptr [esp + 0b8h]
        //0067efbf
        fsubr dword ptr [esp + 0f0h]
        //0067efc6
        fld dword ptr [esp + 0bch]
        //0067efcd
        fxch st(1)
        //0067efcf
        fsub st(0), st(4)
        //0067efd1
        fxch st(1)
        //0067efd3
        fsubr dword ptr [esp + 0f4h]
        //0067efda
        fsub st(0), st(3)
        //0067efdc
        fxch st(2)
        //0067efde
        fstp dword ptr [esp + 054h]
        //0067efe2
        mov edi, dword ptr [esp + 054h]
        //0067efe6
        fstp dword ptr [esp + 058h]
        //0067efea
        mov eax, dword ptr [esp + 058h]
        //0067efee
        fstp dword ptr [esp + 05ch]
        //0067eff2
        push eax
        mov eax, dword ptr [debugBillboardBase]
        mov dword ptr [eax + 00h], edi
        pop eax
        //0067eff8
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 04h], eax
        pop edx
        //0067effd
        mov eax, dword ptr [esp + 05ch]
        //0067f001
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 08h], eax
        pop edx
        //0067f006
        fld dword ptr [esp + 0b4h]
        //0067f00d
        fsubr dword ptr [esp + 0ech]
        //0067f014
        faddp st(5), st(0)
        //0067f016
        fld dword ptr [esp + 0b8h]
        //0067f01d
        fsubr dword ptr [esp + 0f0h]
        //0067f024
        fld dword ptr [esp + 0bch]
        //0067f02b
        fxch st(1)
        //0067f02d
        faddp st(4), st(0)
        //0067f02f
        fsubr dword ptr [esp + 0f4h]
        //0067f036
        fld dword ptr [esp + 0dch]
        //0067f03d
        faddp st(1), st(0)
        //0067f03f
        fxch st(5)
        //0067f041
        fstp dword ptr [esp + 048h]
        //0067f045
        fxch st(2)
        //0067f047
        fstp dword ptr [esp + 04ch]
        //0067f04b
        mov eax, dword ptr [esp + 048h]
        //0067f04f
        fxch st(3)
        //0067f051
        fstp dword ptr [esp + 050h]
        //0067f055
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 018h], eax
        pop edx
        //0067f05a
        mov eax, dword ptr [esp + 04ch]
        //0067f05e
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 01ch], eax
        pop edx
        //0067f063
        mov eax, dword ptr [esp + 050h]
        //0067f067
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 020h], eax
        pop edx
        //0067f06c
        fld dword ptr [esp + 0b4h]
        //0067f073
        fadd dword ptr [esp + 0ech]
        //0067f07a
        fld dword ptr [esp + 0b8h]
        //0067f081
        fxch st(1)
        //0067f083
        fsub st(0), st(3)
        //0067f085
        fxch st(1)
        //0067f087
        fadd dword ptr [esp + 0f0h]
        //0067f08e
        fsub st(0), st(4)
        //0067f090
        fld dword ptr [esp + 0bch]
        //0067f097
        fadd dword ptr [esp + 0f4h]
        //0067f09e
        fsub st(0), st(3)
        //0067f0a0
        fxch st(2)
        //0067f0a2
        fstp dword ptr [esp + 03ch]
        //0067f0a6
        fstp dword ptr [esp + 040h]
        //0067f0aa
        mov eax, dword ptr [esp + 03ch]
        //0067f0ae
        fstp dword ptr [esp + 044h]
        //0067f0b2
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 030h], eax
        pop edx
        //0067f0b7
        mov eax, dword ptr [esp + 040h]
        //0067f0bb
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 034h], eax
        pop edx
        //0067f0c0
        mov eax, dword ptr [esp + 044h]
        //0067f0c4
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 038h], eax
        pop edx
        //0067f0c9
        fld dword ptr [esp + 0ech]
        //0067f0d0
        fadd dword ptr [esp + 0b4h]
        //0067f0d7
        fld dword ptr [esp + 0f0h]
        //0067f0de
        fxch st(1)
        //0067f0e0
        faddp st(3), st(0)
        //0067f0e2
        fadd dword ptr [esp + 0b8h]
        //0067f0e9
        faddp st(3), st(0)
        //0067f0eb
        fld dword ptr [esp + 0f4h]
        //0067f0f2
        fadd dword ptr [esp + 0bch]
        //0067f0f9
        faddp st(1), st(0)
        //0067f0fb
        fxch st(1)
        //0067f0fd
        fstp dword ptr [esp + 030h]
        //0067f101
        fxch st(1)
        //0067f103
        fstp dword ptr [esp + 034h]
        //0067f107
        mov eax, dword ptr [esp + 030h]
        //0067f10b
        fstp dword ptr [esp + 038h]
        //0067f10f
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 048h], eax
        pop edx
        //0067f114
        mov eax, dword ptr [esp + 034h]
        //0067f118
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 04ch], eax
        pop edx
        //0067f11d
        mov eax, dword ptr [esp + 038h]
        //0067f121
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 050h], eax
        pop edx
        //0067f126
        push edx
        mov edx, dword ptr [debugSwapCell]
        movzx eax, byte ptr [edx + 00h]
        pop edx
        //0067f12d
        test eax, eax
        //0067f12f
        je drawing_67f14f
        //0067f131
        movzx edx, byte ptr [esp + 0fch]
        //0067f139
        movzx eax, byte ptr [esp + 0feh]
        //0067f141
        mov byte ptr [esp + 0fch], al
        //0067f148
        mov byte ptr [esp + 0feh], dl
        drawing_67f14f:
        //0067f14f
        mov eax, dword ptr [esp + 0fch]
        //0067f156
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f15c
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 054h], eax
        pop edx
        //0067f161
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 03ch], eax
        pop edx
        //0067f166
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 024h], eax
        pop edx
        //0067f16b
        push edx
        mov edx, dword ptr [debugBillboardBase]
        mov dword ptr [edx + 0ch], eax
        pop edx
        //0067f170
        mov edx, dword ptr [ecx]
        //0067f172
        push eax
        mov eax, dword ptr [debugDeclarationCell]
        mov eax, dword ptr [eax + 00h]
        xchg eax, dword ptr [esp]
        //0067f178
        call dword ptr [edx + 0148h]
        //0067f17e
        test ebx, ebx
        //0067f180
        jl drawing_67f187
        //0067f182
        cmp ebx, 4
        //0067f185
        jl drawing_67f189
        drawing_67f187:
        //0067f187
        xor ebx, ebx
        drawing_67f189:
        //0067f189
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f18f
        mov eax, dword ptr [ecx]
        //0067f191
        push eax
        mov eax, dword ptr [debugTexturesBase]
        mov eax, dword ptr [ebx*4 + eax + 00h]
        xchg eax, dword ptr [esp]
        //0067f198
        push 0
        //0067f19a
        call dword ptr [eax + 058h]
        //0067f19d
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f1a3
        mov eax, dword ptr [ecx]
        //0067f1a5
        push 0
        //0067f1a7
        push 5
        //0067f1a9
        call dword ptr [eax + 01bch]
        //0067f1af
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f1b5
        mov eax, dword ptr [ecx]
        //0067f1b7
        push 6
        //0067f1b9
        push 2
        //0067f1bb
        call dword ptr [eax + 01ach]
        //0067f1c1
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f1c7
        mov eax, dword ptr [ecx]
        //0067f1c9
        push 4
        //0067f1cb
        push 0
        //0067f1cd
        call dword ptr [eax + 064h]
        //0067f1d0
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f1d6
        mov eax, dword ptr [ecx]
        //0067f1d8
        push 2
        //0067f1da
        push 0
        //0067f1dc
        call dword ptr [eax + 068h]
        //0067f1df
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f1e5
        mov edx, dword ptr [ecx]
        //0067f1e7
        xor eax, eax
        //0067f1e9
        push eax
        //0067f1ea
        push eax
        //0067f1eb
        call dword ptr [edx + 06ch]
        //0067f1ee
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f1f4
        mov eax, dword ptr [ecx]
        //0067f1f6
        push 4
        //0067f1f8
        push 0
        //0067f1fa
        call dword ptr [eax + 084h]
        //0067f200
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f206
        mov eax, dword ptr [ecx]
        //0067f208
        push 2
        //0067f20a
        push 0
        //0067f20c
        call dword ptr [eax + 088h]
        //0067f212
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f218
        mov edx, dword ptr [ecx]
        //0067f21a
        xor eax, eax
        //0067f21c
        push eax
        //0067f21d
        push eax
        //0067f21e
        call dword ptr [edx + 08ch]
        //0067f224
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f22a
        mov edx, dword ptr [ecx]
        //0067f22c
        mov eax, 1
        //0067f231
        push eax
        //0067f232
        push eax
        //0067f233
        call dword ptr [edx + 064h]
        //0067f236
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f23c
        mov edx, dword ptr [ecx]
        //0067f23e
        xor eax, eax
        //0067f240
        push eax
        //0067f241
        push eax
        //0067f242
        call dword ptr [edx + 05ch]
        //0067f245
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f24b
        mov edx, dword ptr [ecx]
        //0067f24d
        xor eax, eax
        //0067f24f
        push eax
        //0067f250
        push eax
        //0067f251
        call dword ptr [edx + 060h]
        //0067f254
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f25a
        mov eax, dword ptr [ecx]
        //0067f25c
        push 0
        //0067f25e
        call dword ptr [eax + 0208h]
        //0067f264
        push eax
        mov eax, dword ptr [debugDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        //0067f26a
        mov eax, dword ptr [ecx]
        //0067f26c
        push 018h
        //0067f26e
        push eax
        mov eax, dword ptr [debugBillboardBase]
        lea eax, [eax + 00h]
        xchg eax, dword ptr [esp]
        //0067f273
        push 2
        //0067f275
        push 5
        //0067f277
        call dword ptr [eax + 0158h]
        //0067f27d
        add esp, 0e0h
        //0067f283
        pop ebx
        //0067f284
        pop edi
        //0067f285
        ret 014h
    }
}
