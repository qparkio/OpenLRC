//004c65fb..004c67b1: exact PE x87 operands and original temporary stores.
__declspec(naked) void __fastcall invertCubeFace(const NativeScoreTransform*, NativeScoreTransform*) {
    __asm {
        push esi
        push edi
        push ebx
        sub esp, 088h
        mov esi, ecx
        mov ebx, edx
        lea edi, [esp + 030h]
        mov ecx, 12
        rep movsd
        fld dword ptr [esp + 054h]
        fstp dword ptr [esp + 06ch]
        fld dword ptr [esp + 058h]
        fstp dword ptr [esp + 068h]
        fld dword ptr [esp + 05ch]
        fstp dword ptr [esp + 064h]
        //004c65fb
        fld dword ptr [esp + 040h]
        //004c65ff
        fld dword ptr [esp + 030h]
        //004c6603
        fmul st(0), st(1)
        //004c6605
        fst dword ptr [esp + 070h]
        //004c6609
        fld dword ptr [esp + 034h]
        //004c660d
        fld st(0)
        //004c660f
        fmul dword ptr [esp + 044h]
        //004c6613
        fst dword ptr [esp + 074h]
        //004c6617
        fld dword ptr [esp + 03ch]
        //004c661b
        fld st(0)
        //004c661d
        fmul dword ptr [esp + 04ch]
        //004c6621
        fst dword ptr [esp + 078h]
        //004c6625
        fld dword ptr [esp + 050h]
        //004c6629
        fmulp st(5), st(0)
        //004c662b
        fld dword ptr [esp + 048h]
        //004c662f
        fld st(0)
        //004c6631
        fmulp st(4), st(0)
        //004c6633
        fxch st(3)
        //004c6635
        faddp st(5), st(0)
        //004c6637
        fld dword ptr [esp + 038h]
        //004c663b
        fld st(0)
        //004c663d
        fmulp st(2), st(0)
        //004c663f
        fxch st(1)
        //004c6641
        faddp st(5), st(0)
        //004c6643
        fmul st(0), st(5)
        //004c6645
        fmulp st(2), st(0)
        //004c6647
        fxch st(1)
        //004c6649
        fsubp st(3), st(0)
        //004c664b
        fld st(1)
        //004c664d
        fmulp st(1), st(0)
        //004c664f
        fld dword ptr [esp + 050h]
        //004c6653
        fmul st(1), st(0)
        //004c6655
        fxch st(1)
        //004c6657
        fsubp st(3), st(0)
        //004c6659
        fld dword ptr [esp + 044h]
        //004c665d
        fld st(0)
        //004c665f
        fld st(5)
        //004c6661
        fld dword ptr [esp + 04ch]
        //004c6665
        fmul st(2), st(0)
        //004c6667
        fxch st(1)
        //004c6669
        fmul st(0), st(4)
        //004c666b
        fxch st(2)
        //004c666d
        fmul dword ptr [esp + 030h]
        //004c6671
        fsubp st(6), st(0)
        //004c6673
        fld st(0)
        //004c6675
        fmul st(0), st(3)
        //004c6677
        fsubp st(2), st(0)
        //004c6679
        fxch st(1)
        //004c667b
        fdiv st(0), st(5)
        //004c667d
        fst dword ptr [esp + 07ch]
        //004c6681
        fxch st(4)
        //004c6683
        fchs
        //004c6685
        fxch st(4)
        //004c6687
        fstp dword ptr [esp]
        //004c668a
        fxch st(2)
        //004c668c
        fmul st(3), st(0)
        //004c668e
        fld dword ptr [esp + 038h]
        //004c6692
        fmul st(3), st(0)
        //004c6694
        fxch st(3)
        //004c6696
        faddp st(4), st(0)
        //004c6698
        fxch st(3)
        //004c669a
        fdiv st(0), st(4)
        //004c669c
        fxch st(2)
        //004c669e
        fmul st(5), st(0)
        //004c66a0
        fxch st(2)
        //004c66a2
        fst dword ptr [esp + 080h]
        //004c66a9
        mov eax, dword ptr [esp]
        //004c66ac
        fstp dword ptr [esp + 4]
        //004c66b0
        fld dword ptr [esp + 074h]
        //004c66b4
        fsubrp st(5), st(0)
        //004c66b6
        fxch st(3)
        //004c66b8
        fdiv st(4), st(0)
        //004c66ba
        fxch st(4)
        //004c66bc
        fst dword ptr [esp + 074h]
        //004c66c0
        fstp dword ptr [esp + 8]
        //004c66c4
        fld dword ptr [esp + 03ch]
        //004c66c8
        fld st(0)
        //004c66ca
        fchs
        //004c66cc
        fmul st(0), st(3)
        //004c66ce
        fld dword ptr [esp + 048h]
        //004c66d2
        fld st(0)
        //004c66d4
        fmul st(0), st(6)
        //004c66d6
        faddp st(2), st(0)
        //004c66d8
        fxch st(1)
        //004c66da
        fdiv st(0), st(6)
        //004c66dc
        fst dword ptr [esp + 084h]
        //004c66e3
        fstp dword ptr [esp + 0ch]
        //004c66e7
        fld st(0)
        //004c66e9
        fmul st(0), st(3)
        //004c66eb
        fld dword ptr [esp + 030h]
        //004c66ef
        fmul st(5), st(0)
        //004c66f1
        fxch st(1)
        //004c66f3
        fsubp st(5), st(0)
        //004c66f5
        fxch st(4)
        //004c66f7
        fdiv st(0), st(6)
        //004c66f9
        fxch st(4)
        //004c66fb
        fchs
        //004c66fd
        fmul st(5), st(0)
        //004c66ff
        fxch st(4)
        //004c6701
        fst dword ptr [esp + 010h]
        //004c6705
        fxch st(2)
        //004c6707
        fmul st(3), st(0)
        //004c6709
        fxch st(3)
        //004c670b
        faddp st(5), st(0)
        //004c670d
        fxch st(4)
        //004c670f
        fdiv st(0), st(5)
        //004c6711
        fst dword ptr [esp + 014h]
        //004c6715
        fld dword ptr [esp + 040h]
        //004c6719
        fmul st(0), st(5)
        //004c671b
        fld dword ptr [esp + 078h]
        //004c671f
        fsubrp st(1), st(0)
        //004c6721
        fdiv st(0), st(6)
        //004c6723
        fst dword ptr [esp + 018h]
        //004c6727
        fxch st(4)
        //004c6729
        fmul dword ptr [esp + 04ch]
        //004c672d
        fld dword ptr [esp + 034h]
        //004c6731
        fmul st(6), st(0)
        //004c6733
        fxch st(6)
        //004c6735
        faddp st(1), st(0)
        //004c6737
        fdiv st(0), st(6)
        //004c6739
        fxch st(5)
        //004c673b
        fmulp st(3), st(0)
        //004c673d
        fxch st(4)
        //004c673f
        fst dword ptr [esp + 01ch]
        //004c6743
        fld dword ptr [esp + 070h]
        //004c6747
        fsubrp st(3), st(0)
        //004c6749
        fxch st(5)
        //004c674b
        fdivp st(2), st(0)
        //004c674d
        fxch st(1)
        //004c674f
        fst dword ptr [esp + 070h]
        //004c6753
        fstp dword ptr [esp + 020h]
        //004c6757
        fld dword ptr [esp + 07ch]
        //004c675b
        fchs
        //004c675d
        fld dword ptr [esp + 06ch]
        //004c6761
        fmul st(1), st(0)
        //004c6763
        fld dword ptr [esp + 068h]
        //004c6767
        fmul st(3), st(0)
        //004c6769
        fmul st(5), st(0)
        //004c676b
        fld dword ptr [esp + 084h]
        //004c6772
        fmulp st(1), st(0)
        //004c6774
        fsubp st(2), st(0)
        //004c6776
        fld dword ptr [esp + 064h]
        //004c677a
        fmul st(4), st(0)
        //004c677c
        fxch st(4)
        //004c677e
        fsubp st(2), st(0)
        //004c6780
        fxch st(1)
        //004c6782
        fstp dword ptr [esp + 024h]
        //004c6786
        fxch st(2)
        //004c6788
        fmul st(4), st(0)
        //004c678a
        fld dword ptr [esp + 080h]
        //004c6791
        fchs
        //004c6793
        fmul st(0), st(3)
        //004c6795
        fsubrp st(2), st(0)
        //004c6797
        fxch st(4)
        //004c6799
        fsubp st(1), st(0)
        //004c679b
        fstp dword ptr [esp + 028h]
        //004c679f
        fld dword ptr [esp + 074h]
        //004c67a3
        fchs
        //004c67a5
        fmulp st(1), st(0)
        //004c67a7
        fsubrp st(1), st(0)
        //004c67a9
        fld dword ptr [esp + 070h]
        //004c67ad
        fmulp st(2), st(0)
        //004c67af
        fsubrp st(1), st(0)
        //004c67b1
        fstp dword ptr [esp + 02ch]
        lea esi, [esp]
        mov edi, ebx
        mov ecx, 12
        rep movsd
        add esp, 088h
        pop ebx
        pop edi
        pop esi
        ret
    }
}
