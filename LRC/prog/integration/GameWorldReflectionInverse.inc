// Original0043595B..00435D72, invocation-local stack scratch.
// ECX=view4x4, EDX=output affine, exact original x87 evaluation/stores.
__declspec(naked) void __fastcall inverseWorldReflectionView(
    const dx9::MatrixTransform*, NativeScoreTransform*) {
    __asm {
        push ebp
        push esi
        push edi
        mov ebp, edx
        sub esp, 01ach
        mov esi, ecx
        lea edi, [esp+078h]
        mov ecx, 16
        rep movsd
        //0043595B mov eax, dword ptr [esp + 0x78]
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 078h
        //0043595F mov dword ptr [esp + 0xb8], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0b8h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435966 mov eax, dword ptr [esp + 0x7c]
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 07ch
        //0043596A mov dword ptr [esp + 0xbc], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0bch
        _emit 000h
        _emit 000h
        _emit 000h
        //00435971 mov eax, dword ptr [esp + 0x80]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 080h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435978 mov dword ptr [esp + 0xc0], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0c0h
        _emit 000h
        _emit 000h
        _emit 000h
        //0043597F mov eax, dword ptr [esp + 0x88]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 088h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435986 mov dword ptr [esp + 0xc4], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0c4h
        _emit 000h
        _emit 000h
        _emit 000h
        //0043598D mov eax, dword ptr [esp + 0x8c]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 08ch
        _emit 000h
        _emit 000h
        _emit 000h
        //00435994 mov dword ptr [esp + 0xc8], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0c8h
        _emit 000h
        _emit 000h
        _emit 000h
        //0043599B mov eax, dword ptr [esp + 0x90]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 090h
        _emit 000h
        _emit 000h
        _emit 000h
        //004359A2 mov dword ptr [esp + 0xcc], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0cch
        _emit 000h
        _emit 000h
        _emit 000h
        //004359A9 mov eax, dword ptr [esp + 0x98]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 098h
        _emit 000h
        _emit 000h
        _emit 000h
        //004359B0 mov dword ptr [esp + 0xd0], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0d0h
        _emit 000h
        _emit 000h
        _emit 000h
        //004359B7 mov eax, dword ptr [esp + 0x9c]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 09ch
        _emit 000h
        _emit 000h
        _emit 000h
        //004359BE mov dword ptr [esp + 0xd4], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0d4h
        _emit 000h
        _emit 000h
        _emit 000h
        //004359C5 mov eax, dword ptr [esp + 0xa0]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 0a0h
        _emit 000h
        _emit 000h
        _emit 000h
        //004359CC mov dword ptr [esp + 0xd8], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0d8h
        _emit 000h
        _emit 000h
        _emit 000h
        //004359D3 mov eax, dword ptr [esp + 0xa8]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 0a8h
        _emit 000h
        _emit 000h
        _emit 000h
        //004359DA mov dword ptr [esp + 0xdc], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0dch
        _emit 000h
        _emit 000h
        _emit 000h
        //004359E1 mov eax, dword ptr [esp + 0xac]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 0ach
        _emit 000h
        _emit 000h
        _emit 000h
        //004359E8 mov dword ptr [esp + 0xe0], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0e0h
        _emit 000h
        _emit 000h
        _emit 000h
        //004359EF mov eax, dword ptr [esp + 0xb0]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 0b0h
        _emit 000h
        _emit 000h
        _emit 000h
        //004359F6 mov dword ptr [esp + 0xe4], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0e4h
        _emit 000h
        _emit 000h
        _emit 000h
        //004359FD mov eax, dword ptr [esp + 0xb8]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 0b8h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435A0A lea edx, [esp + 0x124]
        _emit 08dh
        _emit 094h
        _emit 024h
        _emit 024h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435A11 mov dword ptr [esp + 0x17c], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 07ch
        _emit 001h
        _emit 000h
        _emit 000h
        //00435A18 mov eax, dword ptr [esp + 0xbc]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 0bch
        _emit 000h
        _emit 000h
        _emit 000h
        //00435A1F fld dword ptr [esp + 0xbc]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0bch
        _emit 000h
        _emit 000h
        _emit 000h
        //00435A26 fld st(0)
        _emit 0d9h
        _emit 0c0h
        //00435A28 mov dword ptr [esp + 0x180], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 080h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435A2F mov eax, dword ptr [esp + 0xc0]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 0c0h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435A36 mov dword ptr [esp + 0x184], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 084h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435A3D mov eax, dword ptr [esp + 0xc4]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 0c4h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435A44 fld dword ptr [esp + 0xc4]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0c4h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435A4B fld st(0)
        _emit 0d9h
        _emit 0c0h
        //00435A4D mov dword ptr [esp + 0x188], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 088h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435A54 mov eax, dword ptr [esp + 0xc8]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 0c8h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435A5B fld dword ptr [esp + 0xc8]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0c8h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435A62 mov dword ptr [esp + 0x18c], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 08ch
        _emit 001h
        _emit 000h
        _emit 000h
        //00435A69 mov eax, dword ptr [esp + 0xcc]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 0cch
        _emit 000h
        _emit 000h
        _emit 000h
        //00435A70 mov dword ptr [esp + 0x190], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 090h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435A77 mov eax, dword ptr [esp + 0xd0]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 0d0h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435A7E mov dword ptr [esp + 0x194], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 094h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435A85 mov eax, dword ptr [esp + 0xd4]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 0d4h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435A8C mov dword ptr [esp + 0x198], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 098h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435A93 mov eax, dword ptr [esp + 0xd8]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 0d8h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435A9A mov dword ptr [esp + 0x19c], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 09ch
        _emit 001h
        _emit 000h
        _emit 000h
        //00435AA1 mov eax, dword ptr [esp + 0xdc]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 0dch
        _emit 000h
        _emit 000h
        _emit 000h
        //00435AA8 mov dword ptr [esp + 0x1a0], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0a0h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435AAF mov eax, dword ptr [esp + 0xe0]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 0e0h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435AB6 mov dword ptr [esp + 0x1a4], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0a4h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435ABD mov eax, dword ptr [esp + 0xe4]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 0e4h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435AC4 mov dword ptr [esp + 0x1a8], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0a8h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435ACB fld dword ptr [esp + 0xb8]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0b8h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435AD2 fmul st(1)
        _emit 0d8h
        _emit 0c9h
        //00435AD4 fst dword ptr [esp + 0x1c]
        _emit 0d9h
        _emit 054h
        _emit 024h
        _emit 01ch
        //00435AD8 fxch st(4)
        _emit 0d9h
        _emit 0cch
        //00435ADA fmul dword ptr [esp + 0xcc]
        _emit 0d8h
        _emit 08ch
        _emit 024h
        _emit 0cch
        _emit 000h
        _emit 000h
        _emit 000h
        //00435AE1 fst dword ptr [esp + 0x20]
        _emit 0d9h
        _emit 054h
        _emit 024h
        _emit 020h
        //00435AE5 fxch st(2)
        _emit 0d9h
        _emit 0cah
        //00435AE7 fmul dword ptr [esp + 0xd4]
        _emit 0d8h
        _emit 08ch
        _emit 024h
        _emit 0d4h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435AEE fst dword ptr [esp + 0x24]
        _emit 0d9h
        _emit 054h
        _emit 024h
        _emit 024h
        //00435AF2 fld dword ptr [esp + 0xd8]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0d8h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435AF9 fmulp st(5)
        _emit 0deh
        _emit 0cdh
        //00435AFB fld dword ptr [esp + 0xd0]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0d0h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435B02 fld st(0)
        _emit 0d9h
        _emit 0c0h
        //00435B04 fmulp st(4)
        _emit 0deh
        _emit 0cch
        //00435B06 fxch st(3)
        _emit 0d9h
        _emit 0cbh
        //00435B08 faddp st(5)
        _emit 0deh
        _emit 0c5h
        //00435B0A fld dword ptr [esp + 0xc0]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0c0h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435B11 fld st(0)
        _emit 0d9h
        _emit 0c0h
        //00435B13 fmulp st(2)
        _emit 0deh
        _emit 0cah
        //00435B15 fxch st(1)
        _emit 0d9h
        _emit 0c9h
        //00435B17 faddp st(5)
        _emit 0deh
        _emit 0c5h
        //00435B19 fmul st(1)
        _emit 0d8h
        _emit 0c9h
        //00435B1B fmulp st(2)
        _emit 0deh
        _emit 0cah
        //00435B1D fxch st(1)
        _emit 0d9h
        _emit 0c9h
        //00435B1F fsubp st(3)
        _emit 0deh
        _emit 0ebh
        //00435B21 fld st(3)
        _emit 0d9h
        _emit 0c3h
        //00435B23 fmulp st(2)
        _emit 0deh
        _emit 0cah
        //00435B25 fld st(0)
        _emit 0d9h
        _emit 0c0h
        //00435B27 fld dword ptr [esp + 0xd8]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0d8h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435B2E fmul st(3), st(0)
        _emit 0dch
        _emit 0cbh
        //00435B30 fxch st(3)
        _emit 0d9h
        _emit 0cbh
        //00435B32 fsubp st(4)
        _emit 0deh
        _emit 0ech
        //00435B34 fld dword ptr [esp + 0xcc]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0cch
        _emit 000h
        _emit 000h
        _emit 000h
        //00435B3B fld st(0)
        _emit 0d9h
        _emit 0c0h
        //00435B3D fxch st(2)
        _emit 0d9h
        _emit 0cah
        //00435B3F fmul st(4)
        _emit 0d8h
        _emit 0cch
        //00435B41 fld dword ptr [esp + 0xd4]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0d4h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435B48 fmul st(3), st(0)
        _emit 0dch
        _emit 0cbh
        //00435B4A fxch st(7)
        _emit 0d9h
        _emit 0cfh
        //00435B4C fchs 
        _emit 0d9h
        _emit 0e0h
        //00435B4E fxch st(3)
        _emit 0d9h
        _emit 0cbh
        //00435B50 fmul dword ptr [esp + 0xb8]
        _emit 0d8h
        _emit 08ch
        _emit 024h
        _emit 0b8h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435B57 fsubp st(6)
        _emit 0deh
        _emit 0eeh
        //00435B59 fld st(6)
        _emit 0d9h
        _emit 0c6h
        //00435B5B fmul st(2)
        _emit 0d8h
        _emit 0cah
        //00435B5D fsubp st(1)
        _emit 0deh
        _emit 0e9h
        //00435B5F fdiv st(5)
        _emit 0d8h
        _emit 0f5h
        //00435B61 fst dword ptr [esp + 0x28]
        _emit 0d9h
        _emit 054h
        _emit 024h
        _emit 028h
        //00435B65 fxch st(2)
        _emit 0d9h
        _emit 0cah
        //00435B67 fmul st(4)
        _emit 0d8h
        _emit 0cch
        //00435B69 fxch st(2)
        _emit 0d9h
        _emit 0cah
        //00435B6B fstp dword ptr [esp + 0x144]
        _emit 0d9h
        _emit 09ch
        _emit 024h
        _emit 044h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435B72 mov eax, dword ptr [esp + 0x144]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 044h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435B79 fld dword ptr [esp + 0xc0]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0c0h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435B80 fmul st(6), st(0)
        _emit 0dch
        _emit 0ceh
        //00435B82 fxch st(6)
        _emit 0d9h
        _emit 0ceh
        //00435B84 faddp st(2)
        _emit 0deh
        _emit 0c2h
        //00435B86 fxch st(1)
        _emit 0d9h
        _emit 0c9h
        //00435B88 fdiv st(4)
        _emit 0d8h
        _emit 0f4h
        //00435B8A fxch st(2)
        _emit 0d9h
        _emit 0cah
        //00435B8C fmul st(5)
        _emit 0d8h
        _emit 0cdh
        //00435B8E fxch st(2)
        _emit 0d9h
        _emit 0cah
        //00435B90 fst dword ptr [esp + 0x2c]
        _emit 0d9h
        _emit 054h
        _emit 024h
        _emit 02ch
        //00435B94 fstp dword ptr [esp + 0x148]
        _emit 0d9h
        _emit 09ch
        _emit 024h
        _emit 048h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435B9B fld dword ptr [esp + 0x20]
        _emit 0d9h
        _emit 044h
        _emit 024h
        _emit 020h
        //00435B9F fsubrp st(2)
        _emit 0deh
        _emit 0e2h
        //00435BA1 fxch st(1)
        _emit 0d9h
        _emit 0c9h
        //00435BA3 fdiv st(3)
        _emit 0d8h
        _emit 0f3h
        //00435BA5 fst dword ptr [esp + 0x20]
        _emit 0d9h
        _emit 054h
        _emit 024h
        _emit 020h
        //00435BA9 fstp dword ptr [esp + 0x14c]
        _emit 0d9h
        _emit 09ch
        _emit 024h
        _emit 04ch
        _emit 001h
        _emit 000h
        _emit 000h
        //00435BB0 fld dword ptr [esp + 0xc4]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0c4h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435BB7 fld st(0)
        _emit 0d9h
        _emit 0c0h
        //00435BB9 fchs 
        _emit 0d9h
        _emit 0e0h
        //00435BBB fmul st(3)
        _emit 0d8h
        _emit 0cbh
        //00435BBD fld dword ptr [esp + 0xd0]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0d0h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435BC4 fld st(0)
        _emit 0d9h
        _emit 0c0h
        //00435BC6 fmul st(4)
        _emit 0d8h
        _emit 0cch
        //00435BC8 faddp st(2)
        _emit 0deh
        _emit 0c2h
        //00435BCA fxch st(1)
        _emit 0d9h
        _emit 0c9h
        //00435BCC fdiv st(5)
        _emit 0d8h
        _emit 0f5h
        //00435BCE fld st(1)
        _emit 0d9h
        _emit 0c1h
        //00435BD0 fmul st(7)
        _emit 0d8h
        _emit 0cfh
        //00435BD2 fxch st(1)
        _emit 0d9h
        _emit 0c9h
        //00435BD4 fst dword ptr [esp + 0x30]
        _emit 0d9h
        _emit 054h
        _emit 024h
        _emit 030h
        //00435BD8 fxch st(3)
        _emit 0d9h
        _emit 0cbh
        //00435BDA fmul st(7), st(0)
        _emit 0dch
        _emit 0cfh
        //00435BDC fxch st(3)
        _emit 0d9h
        _emit 0cbh
        //00435BDE fstp dword ptr [esp + 0x150]
        _emit 0d9h
        _emit 09ch
        _emit 024h
        _emit 050h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435BE5 fld dword ptr [esp + 0xb8]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0b8h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435BEC fmul st(5), st(0)
        _emit 0dch
        _emit 0cdh
        //00435BEE fxch st(1)
        _emit 0d9h
        _emit 0c9h
        //00435BF0 fsubp st(5)
        _emit 0deh
        _emit 0edh
        //00435BF2 fxch st(4)
        _emit 0d9h
        _emit 0cch
        //00435BF4 fdiv st(5)
        _emit 0d8h
        _emit 0f5h
        //00435BF6 fst dword ptr [esp + 0x154]
        _emit 0d9h
        _emit 094h
        _emit 024h
        _emit 054h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435BFD fxch st(4)
        _emit 0d9h
        _emit 0cch
        //00435BFF fchs 
        _emit 0d9h
        _emit 0e0h
        //00435C01 fmul st(3), st(0)
        _emit 0dch
        _emit 0cbh
        //00435C03 fxch st(6)
        _emit 0d9h
        _emit 0ceh
        //00435C05 faddp st(3)
        _emit 0deh
        _emit 0c3h
        //00435C07 fxch st(2)
        _emit 0d9h
        _emit 0cah
        //00435C09 fdiv st(4)
        _emit 0d8h
        _emit 0f4h
        //00435C0B fst dword ptr [esp + 0x158]
        _emit 0d9h
        _emit 094h
        _emit 024h
        _emit 058h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435C12 fld dword ptr [esp + 0xc8]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0c8h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435C19 fmul st(3)
        _emit 0d8h
        _emit 0cbh
        //00435C1B fld dword ptr [esp + 0x24]
        _emit 0d9h
        _emit 044h
        _emit 024h
        _emit 024h
        //00435C1F fsubrp st(1)
        _emit 0deh
        _emit 0e1h
        //00435C21 fdiv st(5)
        _emit 0d8h
        _emit 0f5h
        //00435C23 fst dword ptr [esp + 0x15c]
        _emit 0d9h
        _emit 094h
        _emit 024h
        _emit 05ch
        _emit 001h
        _emit 000h
        _emit 000h
        //00435C2A fxch st(6)
        _emit 0d9h
        _emit 0ceh
        //00435C2C fmul dword ptr [esp + 0xd4]
        _emit 0d8h
        _emit 08ch
        _emit 024h
        _emit 0d4h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435C33 fld dword ptr [esp + 0xbc]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0bch
        _emit 000h
        _emit 000h
        _emit 000h
        //00435C3A fmul st(4), st(0)
        _emit 0dch
        _emit 0cch
        //00435C3C fxch st(4)
        _emit 0d9h
        _emit 0cch
        //00435C3E faddp st(1)
        _emit 0deh
        _emit 0c1h
        //00435C40 fdiv st(5)
        _emit 0d8h
        _emit 0f5h
        //00435C42 fxch st(3)
        _emit 0d9h
        _emit 0cbh
        //00435C44 fmulp st(2)
        _emit 0deh
        _emit 0cah
        //00435C46 fxch st(2)
        _emit 0d9h
        _emit 0cah
        //00435C48 fst dword ptr [esp + 0x160]
        _emit 0d9h
        _emit 094h
        _emit 024h
        _emit 060h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435C4F fld dword ptr [esp + 0x1c]
        _emit 0d9h
        _emit 044h
        _emit 024h
        _emit 01ch
        //00435C53 fsubrp st(2)
        _emit 0deh
        _emit 0e2h
        //00435C55 fxch st(4)
        _emit 0d9h
        _emit 0cch
        //00435C57 fdivp st(1)
        _emit 0deh
        _emit 0f9h
        //00435C59 fst dword ptr [esp + 0x164]
        _emit 0d9h
        _emit 094h
        _emit 024h
        _emit 064h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435C60 fld dword ptr [esp + 0x28]
        _emit 0d9h
        _emit 044h
        _emit 024h
        _emit 028h
        //00435C64 fchs 
        _emit 0d9h
        _emit 0e0h
        //00435C66 fmul dword ptr [esp + 0xdc]
        _emit 0d8h
        _emit 08ch
        _emit 024h
        _emit 0dch
        _emit 000h
        _emit 000h
        _emit 000h
        //00435C6D fld dword ptr [esp + 0x30]
        _emit 0d9h
        _emit 044h
        _emit 024h
        _emit 030h
        //00435C71 fld dword ptr [esp + 0xe0]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0e0h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435C78 fmul st(1), st(0)
        _emit 0dch
        _emit 0c9h
        //00435C7A fxch st(1)
        _emit 0d9h
        _emit 0c9h
        //00435C7C fsubp st(2)
        _emit 0deh
        _emit 0eah
        //00435C7E fmul st(4), st(0)
        _emit 0dch
        _emit 0cch
        //00435C80 fld dword ptr [esp + 0xe4]
        _emit 0d9h
        _emit 084h
        _emit 024h
        _emit 0e4h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435C87 fmul st(7), st(0)
        _emit 0dch
        _emit 0cfh
        //00435C89 fxch st(7)
        _emit 0d9h
        _emit 0cfh
        //00435C8B fsubp st(2)
        _emit 0deh
        _emit 0eah
        //00435C8D fxch st(1)
        _emit 0d9h
        _emit 0c9h
        //00435C8F fstp dword ptr [esp + 0x168]
        _emit 0d9h
        _emit 09ch
        _emit 024h
        _emit 068h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435C96 fxch st(4)
        _emit 0d9h
        _emit 0cch
        //00435C98 fmul st(5)
        _emit 0d8h
        _emit 0cdh
        //00435C9A fxch st(2)
        _emit 0d9h
        _emit 0cah
        //00435C9C fmulp st(4)
        _emit 0deh
        _emit 0cch
        //00435C9E fld dword ptr [esp + 0x2c]
        _emit 0d9h
        _emit 044h
        _emit 024h
        _emit 02ch
        //00435CA2 fchs 
        _emit 0d9h
        _emit 0e0h
        //00435CA4 fxch st(1)
        _emit 0d9h
        _emit 0c9h
        //00435CA6 fmulp st(5)
        _emit 0deh
        _emit 0cdh
        //00435CA8 fmul dword ptr [esp + 0xdc]
        _emit 0d8h
        _emit 08ch
        _emit 024h
        _emit 0dch
        _emit 000h
        _emit 000h
        _emit 000h
        //00435CAF fsubrp st(2)
        _emit 0deh
        _emit 0e2h
        //00435CB1 fsubp st(1)
        _emit 0deh
        _emit 0e9h
        //00435CB3 fstp dword ptr [esp + 0x16c]
        _emit 0d9h
        _emit 09ch
        _emit 024h
        _emit 06ch
        _emit 001h
        _emit 000h
        _emit 000h
        //00435CBA fld dword ptr [esp + 0x20]
        _emit 0d9h
        _emit 044h
        _emit 024h
        _emit 020h
        //00435CBE fchs 
        _emit 0d9h
        _emit 0e0h
        //00435CC0 fmul dword ptr [esp + 0xdc]
        _emit 0d8h
        _emit 08ch
        _emit 024h
        _emit 0dch
        _emit 000h
        _emit 000h
        _emit 000h
        //00435CC7 fsubrp st(1)
        _emit 0deh
        _emit 0e1h
        //00435CC9 fsubrp st(1)
        _emit 0deh
        _emit 0e1h
        //00435CCB fstp dword ptr [esp + 0x170]
        _emit 0d9h
        _emit 09ch
        _emit 024h
        _emit 070h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435CD2 mov dword ptr [esp + 0xe8], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0e8h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435CD9 mov eax, dword ptr [esp + 0x148]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 048h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435CE0 mov dword ptr [esp + 0xec], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0ech
        _emit 000h
        _emit 000h
        _emit 000h
        //00435CE7 mov eax, dword ptr [esp + 0x14c]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 04ch
        _emit 001h
        _emit 000h
        _emit 000h
        //00435CEE mov dword ptr [esp + 0xf0], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0f0h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435CF5 mov eax, dword ptr [esp + 0x150]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 050h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435CFC mov dword ptr [esp + 0xf4], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0f4h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435D03 mov eax, dword ptr [esp + 0x154]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 054h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435D0A mov dword ptr [esp + 0xf8], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0f8h
        _emit 000h
        _emit 000h
        _emit 000h
        //00435D11 mov eax, dword ptr [esp + 0x158]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 058h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435D18 mov dword ptr [esp + 0xfc], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 0fch
        _emit 000h
        _emit 000h
        _emit 000h
        //00435D1F mov eax, dword ptr [esp + 0x15c]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 05ch
        _emit 001h
        _emit 000h
        _emit 000h
        //00435D26 mov dword ptr [esp + 0x100], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 000h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435D2D mov eax, dword ptr [esp + 0x160]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 060h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435D34 mov dword ptr [esp + 0x104], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 004h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435D3B mov eax, dword ptr [esp + 0x164]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 064h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435D42 mov dword ptr [esp + 0x108], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 008h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435D49 mov eax, dword ptr [esp + 0x168]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 068h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435D50 mov dword ptr [esp + 0x10c], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 00ch
        _emit 001h
        _emit 000h
        _emit 000h
        //00435D57 mov eax, dword ptr [esp + 0x16c]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 06ch
        _emit 001h
        _emit 000h
        _emit 000h
        //00435D5E mov dword ptr [esp + 0x110], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 010h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435D65 mov eax, dword ptr [esp + 0x170]
        _emit 08bh
        _emit 084h
        _emit 024h
        _emit 070h
        _emit 001h
        _emit 000h
        _emit 000h
        //00435D6C mov dword ptr [esp + 0x114], eax
        _emit 089h
        _emit 084h
        _emit 024h
        _emit 014h
        _emit 001h
        _emit 000h
        _emit 000h
        lea esi, [esp+0e8h]
        mov edi, ebp
        mov ecx, 12
        rep movsd
        add esp, 01ach
        pop edi
        pop esi
        pop ebp
        ret
    }
}
