// Exact finite FunctionTemplate math/node family required by vehicle PBlock type10.
// Pinned lada.exe SHA256809f75...f724. Parser/serialization/SEH ownership live in typed C++.
// Only symbolic relocation and explicit null spline-allocation containment alter these bodies.
static const std::uint32_t curveConstant00906b28[]={0x00000000};
static const std::uint32_t curveConstant00906b2c[]={0x3727c5ac};
static const std::uint32_t curveConstant00906b30[]={0x40000000};
static const std::uint32_t curveConstant00906b34[]={0x40400000};
static const std::uint32_t curveConstant00906b38[]={0x3f800000};
static const std::uint32_t curveConstant00906b3c[]={0xc0000000};
static const std::uint32_t curveConstant00906b40[]={0xbf800000};
static const std::uint32_t curveConstant00906b44[]={0x00000000};
static const std::uint32_t curveConstant00906b48[]={0x00000000};
static const std::uint32_t curveConstant00906b5c[]={0x3a83126f};
static const std::uint32_t curveConstant00906b64[]={0x3c23d70a};
static const std::uint32_t curveConstant00906b68[]={0x00000000};
static const std::uint32_t curveConstant00906b6c[]={0x3727c5ac};
static const std::uint32_t curveConstant00906b70[]={0x3f800000};
static const std::uint32_t curveConstant00906b80[]={0x3727c5ac};
static const std::uint32_t curveConstant00906b8c[]={0x3f000000};
static const std::uint32_t curveConstant00906b90[]={0x40400000};
void curveNative0077c28c();
void curveNative0077c2a0();
void curveNative0077c2b4();
void curveNative0077c2bc();
void curveNative0077c2c0();
void curveNative0077c2c4();
void curveNative0077c2c8();
void curveNative0077c2e4();
void curveNative0077c2fc();
void curveNative0077c364();
void curveNative0077c3a8();
void curveNative0077c680();
void curveNative0077c8d0();
void curveNative0077c9d4();
void curveNative0077c9fc();
void curveNative0077ca40();
void curveNative0077ca58();
void curveNative0077caa4();
void curveNative0077cb28();
void curveNative0077cb48();
void curveNative0077cc14();
void curveNative0077cc34();
void curveNative0077ce10();
void curveNative0077ce24();
void curveNative0077ce94();
void curveNative0077e508();
void curveNative0077e56c();
void curveNative0077e588();
void curveNative0077e71c();
void curveNative0077e74c();
void curveNative0077e844();
__declspec(naked) void curveNative0077c28c() { __asm {
    mov eax, dword ptr [esp + 4]
    mov edx, dword ptr [esp + 8]
    mov dword ptr [ecx + 0x1c], eax
    mov dword ptr [ecx + 0x20], edx
    ret 8
    nop
    nop
    nop
} }
__declspec(naked) void curveNative0077c2a0() { __asm {
    mov eax, dword ptr [esp + 4]
    mov edx, dword ptr [ecx + 0x1c]
    mov dword ptr [eax], edx
    mov edx, dword ptr [ecx + 0x20]
    mov dword ptr [eax + 4], edx
    ret 4
    nop
    nop
} }
__declspec(naked) void curveNative0077c2b4() { __asm {
    movzx eax, byte ptr [ecx + 0x4c]
    ret
    nop
    nop
    nop
} }
__declspec(naked) void curveNative0077c2bc() { __asm {
    mov eax, dword ptr [ecx + 0x24]
    ret
} }
__declspec(naked) void curveNative0077c2c0() { __asm {
    mov eax, dword ptr [ecx + 0x28]
    ret
} }
__declspec(naked) void curveNative0077c2c4() { __asm {
    mov eax, dword ptr [ecx + 0x30]
    ret
} }
__declspec(naked) void curveNative0077c2c8() { __asm {
    push edi
    mov edx, dword ptr [esp + 0xc]
    mov edi, dword ptr [ecx + 0x34]
    mov ecx, dword ptr [edi + edx*8]
    mov eax, dword ptr [esp + 8]
    mov dword ptr [eax], ecx
    mov edx, dword ptr [edi + edx*8 + 4]
    mov dword ptr [eax + 4], edx
    pop edi
    ret 8
} }
__declspec(naked) void curveNative0077c2e4() { __asm {
    mov edx, dword ptr [ecx + 0x50]
    and edx, 0xffff0000
    movzx eax, word ptr [esp + 4]
    or edx, eax
    mov dword ptr [ecx + 0x50], edx
    ret 4
    nop
    nop
} }
__declspec(naked) void curveNative0077c2fc() { __asm {
    mov eax, dword ptr [ecx + 0x50]
    ret
} }
__declspec(naked) void curveNative0077c364() { __asm {
    push ebp
    mov ebp, ecx
    mov ecx, ebp
    fld dword ptr [esp + 8]
    push edi
    fdiv dword ptr [ebp + 0x14]
    fsub dword ptr [ebp + 0x1c]
    fstp dword ptr [esp]
    call curveNative0077c3a8
    fld dword ptr [ebp + 0xc]
    fcom st(1)
    fnstsw ax
    sahf
    fxch st(1)
    ja curve_0077c38a
    fst st(1)
curve_0077c38a:
    fstp st(0)
    fld dword ptr [ebp + 0x10]
    fcom st(1)
    fnstsw ax
    sahf
    fxch st(1)
    jb curve_0077c39a
    fst st(1)
curve_0077c39a:
    fstp st(0)
    fadd dword ptr [ebp + 0x20]
    fmul dword ptr [ebp + 0x18]
    pop ebp
    ret 4
    nop
    nop
} }
__declspec(naked) void curveNative0077c3a8() { __asm {
    push edi
    push ebp
    sub esp, 0x48
    mov edi, ecx
    fld dword ptr [esp + 0x54]
    mov eax, dword ptr [edi]
    mov ecx, edi
    fstp dword ptr [esp + 0x44]
    call dword ptr [eax + 0x34]
    test eax, eax
    jle curve_0077c3d5
    cmp eax, 2
    jge curve_0077c3e3
    mov eax, dword ptr [edi + 0x34]
    fld dword ptr [eax + 4]
    add esp, 0x48
    pop ebp
    pop edi
    ret 4
curve_0077c3d5:
    fld dword ptr [curveConstant00906b28]
    add esp, 0x48
    pop ebp
    pop edi
    ret 4
curve_0077c3e3:
    mov ecx, edi
    call curveNative0077e74c
    fld dword ptr [curveConstant00906b28]
    mov edx, dword ptr [edi + 0x24]
    test edx, edx
    fstp dword ptr [esp + 0x38]
    jne curve_0077c431
    fld dword ptr [edi + 4]
    fld dword ptr [esp + 0x44]
    fcomp st(1)
    fnstsw ax
    sahf
    jae curve_0077c412
    fstp dword ptr [esp + 0x44]
    jmp curve_0077c552
curve_0077c412:
    fstp st(0)
    fld dword ptr [edi + 8]
    fld dword ptr [esp + 0x44]
    fcom st(1)
    fnstsw ax
    sahf
    fxch st(1)
    jbe curve_0077c426
    fst st(1)
curve_0077c426:
    fstp st(0)
    fstp dword ptr [esp + 0x44]
    jmp curve_0077c552
curve_0077c431:
    cmp edx, 2
    jl curve_0077c552
    cmp edx, 3
    jg curve_0077c552
    fld dword ptr [curveConstant00906b28]
    fld dword ptr [edi + 8]
    fld dword ptr [edi + 4]
    fld st(1)
    fsub st(0), st(1)
    fcom dword ptr [curveConstant00906b2c]
    fnstsw ax
    sahf
    jae curve_0077c46d
    fstp st(3)
    fstp st(1)
    fstp st(1)
    fstp dword ptr [esp + 0x44]
    jmp curve_0077c552
curve_0077c46d:
    fld dword ptr [esp + 0x44]
    fcomp st(2)
    fnstsw ax
    sahf
    jae curve_0077c4c2
    fstp st(3)
    fld st(1)
    fld dword ptr [esp + 0x44]
    fsub st(1), st(0)
    fxch st(1)
    fdiv st(0), st(4)
    fnstcw word ptr [esp + 0x20]
    movzx eax, word ptr [esp + 0x20]
    and eax, 0xfffff3ff
    or eax, 0x400
    mov dword ptr [esp + 0x28], eax
    fldcw word ptr [esp + 0x28]
    frndint
    fldcw word ptr [esp + 0x20]
    fmul st(4), st(0)
    fxch st(4)
    faddp st(1), st(0)
    fstp dword ptr [esp + 0x44]
    fld dword ptr [edi + 0x54]
    fmul st(0), st(3)
    fld dword ptr [esp + 0x38]
    fadd st(0), st(1)
    fstp dword ptr [esp + 0x38]
    jmp curve_0077c51b
curve_0077c4c2:
    fld dword ptr [esp + 0x44]
    fcomp st(3)
    fnstsw ax
    sahf
    jbe curve_0077c51b
    fstp st(3)
    fld dword ptr [esp + 0x44]
    fld st(0)
    fsub st(0), st(2)
    fdiv st(0), st(4)
    fxch st(4)
    fchs
    fxch st(4)
    fnstcw word ptr [esp + 0x20]
    movzx eax, word ptr [esp + 0x20]
    and eax, 0xfffff3ff
    or eax, 0x400
    mov dword ptr [esp + 0x28], eax
    fldcw word ptr [esp + 0x28]
    frndint
    fldcw word ptr [esp + 0x20]
    fmul st(4), st(0)
    fxch st(4)
    faddp st(1), st(0)
    fstp dword ptr [esp + 0x44]
    fld dword ptr [edi + 0x54]
    fchs
    fmul st(0), st(3)
    fld dword ptr [esp + 0x38]
    fadd st(0), st(1)
    fstp dword ptr [esp + 0x38]
curve_0077c51b:
    fstp st(0)
    fld dword ptr [esp + 0x44]
    fcomp st(1)
    fnstsw ax
    sahf
    jae curve_0077c52e
    fst dword ptr [esp + 0x44]
    jmp curve_0077c543
curve_0077c52e:
    fld dword ptr [esp + 0x44]
    fcom st(2)
    fnstsw ax
    sahf
    fxch st(2)
    jbe curve_0077c53d
    fst st(2)
curve_0077c53d:
    fxch st(2)
    fstp dword ptr [esp + 0x44]
curve_0077c543:
    cmp edx, 3
    je curve_0077c63d
    fstp st(2)
    fstp st(1)
    fstp st(0)
curve_0077c552:
    mov ebp, 0xffffffff
    mov eax, dword ptr [edi + 0x30]
    lea edx, [eax - 1]
    test edx, edx
    jl curve_0077c5a7
    mov dword ptr [esp + 0x3c], ebx
    mov ebx, eax
    mov dword ptr [esp + 0x40], esi
curve_0077c56b:
    lea esi, [ebp + ebx]
    mov edx, esi
    shr edx, 0x1f
    add esi, edx
    sar esi, 1
    lea edx, [esp + 0x18]
    push esi
    mov ecx, edi
    push edx
    call curveNative0077c680
    fld dword ptr [esp + 0x44]
    fcomp dword ptr [esp + 0x18]
    fnstsw ax
    sahf
    ja curve_0077c596
    mov ebx, esi
    jmp curve_0077c598
curve_0077c596:
    mov ebp, esi
curve_0077c598:
    lea edx, [ebx - 1]
    cmp ebp, edx
    jl curve_0077c56b
    mov ebx, dword ptr [esp + 0x3c]
    mov esi, dword ptr [esp + 0x40]
curve_0077c5a7:
    inc ebp
    mov eax, dword ptr [edi]
    mov ecx, edi
    call dword ptr [eax + 0x20]
    movzx eax, al
    test eax, eax
    je curve_0077c5f4
    lea edx, [esp]
    lea eax, [ebp - 1]
    mov ecx, edi
    push eax
    push edx
    call curveNative0077c680
    fld dword ptr [esp + 0x44]
    add ebp, ebp
    mov eax, dword ptr [edi + 0x44]
    fsub dword ptr [esp]
    fld dword ptr [eax + ebp*8]
    fmul st(0), st(1)
    fadd dword ptr [eax + ebp*8 + 4]
    fmul st(0), st(1)
    fadd dword ptr [eax + ebp*8 + 8]
    fmulp st(1), st(0)
    fld dword ptr [esp + 0x38]
    faddp st(1), st(0)
    fadd dword ptr [eax + ebp*8 + 0xc]
    add esp, 0x48
    pop ebp
    pop edi
    ret 4
curve_0077c5f4:
    lea edx, [esp + 0x10]
    lea eax, [ebp - 1]
    mov ecx, edi
    push eax
    push edx
    call curveNative0077c680
    lea eax, [esp + 8]
    mov ecx, edi
    push ebp
    push eax
    call curveNative0077c680
    fld dword ptr [esp + 0x14]
    fld dword ptr [esp + 0x10]
    fld dword ptr [esp + 0x44]
    fsub st(0), st(1)
    fld dword ptr [esp + 0xc]
    fsub st(0), st(3)
    fmulp st(1), st(0)
    fld dword ptr [esp + 8]
    fsubrp st(2), st(0)
    fdivrp st(1), st(0)
    faddp st(1), st(0)
    fadd dword ptr [esp + 0x38]
    add esp, 0x48
    pop ebp
    pop edi
    ret 4
curve_0077c63d:
    fxch st(2)
    fnstcw word ptr [esp + 0x20]
    movzx eax, word ptr [esp + 0x20]
    or eax, 0xc00
    mov dword ptr [esp + 0x28], eax
    fldcw word ptr [esp + 0x28]
    fistp dword ptr [esp + 0x30]
    fldcw word ptr [esp + 0x20]
    test byte ptr [esp + 0x30], 1
    jne curve_0077c66d
    fstp st(1)
    fstp st(0)
    jmp curve_0077c552
curve_0077c66d:
    faddp st(1), st(0)
    fld dword ptr [esp + 0x44]
    fsubp st(1), st(0)
    fstp dword ptr [esp + 0x44]
    jmp curve_0077c552
} }
__declspec(naked) void curveNative0077c680() { __asm {
    push edi
    push ebp
    mov ebp, ecx
    mov ecx, dword ptr [esp + 0xc]
    mov edx, dword ptr [esp + 0x10]
    mov eax, dword ptr [ebp + 0x30]
    test eax, eax
    je curve_0077c737
    cmp eax, 1
    je curve_0077c897
    mov edi, dword ptr [ebp + 0x24]
    cmp edi, 2
    je curve_0077c7f8
    cmp edi, 1
    je curve_0077c745
    cmp edx, -1
    je curve_0077c8ac
    cmp edx, -2
    jle curve_0077c71c
    lea edi, [eax + 1]
curve_0077c6c6:
    cmp edx, edi
    jge curve_0077c700
    cmp edx, eax
    jl curve_0077c6ea
    mov edx, dword ptr [ebp + 0x34]
    mov eax, dword ptr [edx + eax*8 - 4]
    fld dword ptr [curveConstant00906b38]
    fadd dword ptr [ebp + 8]
    fstp dword ptr [ecx]
    mov dword ptr [ecx + 4], eax
    mov eax, ecx
    pop ebp
    pop edi
    ret 8
curve_0077c6ea:
    mov edi, dword ptr [ebp + 0x34]
    mov ebp, dword ptr [edi + edx*8]
    mov eax, ecx
    mov dword ptr [ecx], ebp
    mov edx, dword ptr [edi + edx*8 + 4]
    mov dword ptr [ecx + 4], edx
    pop ebp
    pop edi
    ret 8
curve_0077c700:
    mov edx, dword ptr [ebp + 0x34]
    fld dword ptr [curveConstant00906b30]
    fadd dword ptr [ebp + 8]
    mov ebp, dword ptr [edx + eax*8 - 4]
    mov eax, ecx
    fstp dword ptr [ecx]
    mov dword ptr [ecx + 4], ebp
    pop ebp
    pop edi
    ret 8
curve_0077c71c:
    mov edx, dword ptr [ebp + 0x34]
    mov eax, ecx
    fld dword ptr [curveConstant00906b3c]
    fadd dword ptr [ebp + 4]
    mov ebp, dword ptr [edx + 4]
    fstp dword ptr [ecx]
    mov dword ptr [ecx + 4], ebp
    pop ebp
    pop edi
    ret 8
curve_0077c737:
    xor edx, edx
    mov eax, ecx
    mov dword ptr [ecx], edx
    mov dword ptr [ecx + 4], edx
    pop ebp
    pop edi
    ret 8
curve_0077c745:
    cmp edx, -1
    je curve_0077c86f
    cmp edx, -2
    jle curve_0077c7c6
    lea edi, [eax + 1]
    cmp edx, edi
    jge curve_0077c78f
    cmp edx, eax
    jl curve_0077c6c6
    mov edx, dword ptr [ebp + 0x34]
    fld dword ptr [curveConstant00906b30]
    fld dword ptr [edx + eax*8 - 8]
    fmul st(0), st(1)
    fld dword ptr [edx + eax*8 - 4]
    fmulp st(2), st(0)
    fsub dword ptr [edx + eax*8 - 0x10]
    fxch st(1)
    fsub dword ptr [edx + eax*8 - 0xc]
    fxch st(1)
    fstp dword ptr [ecx]
    mov eax, ecx
    fstp dword ptr [ecx + 4]
    pop ebp
    pop edi
    ret 8
curve_0077c78f:
    mov edx, dword ptr [ebp + 0x34]
    fld dword ptr [curveConstant00906b34]
    fld dword ptr [edx + eax*8 - 8]
    fmul st(0), st(1)
    fld dword ptr [edx + eax*8 - 4]
    fmulp st(2), st(0)
    fld dword ptr [curveConstant00906b30]
    fld dword ptr [edx + eax*8 - 0x10]
    fmul st(0), st(1)
    fsubp st(2), st(0)
    fld dword ptr [edx + eax*8 - 0xc]
    fmulp st(1), st(0)
    fsubp st(2), st(0)
    fstp dword ptr [ecx]
    mov eax, ecx
    fstp dword ptr [ecx + 4]
    pop ebp
    pop edi
    ret 8
curve_0077c7c6:
    mov edx, dword ptr [ebp + 0x34]
    mov eax, ecx
    fld dword ptr [curveConstant00906b34]
    fld dword ptr [edx]
    fmul st(0), st(1)
    fld dword ptr [edx + 4]
    fmulp st(2), st(0)
    fld dword ptr [curveConstant00906b30]
    fld dword ptr [edx + 8]
    fmul st(0), st(1)
    fsubp st(2), st(0)
    fld dword ptr [edx + 0xc]
    fmulp st(1), st(0)
    fsubp st(2), st(0)
    fstp dword ptr [ecx]
    fstp dword ptr [ecx + 4]
    pop ebp
    pop edi
    ret 8
curve_0077c7f8:
    fld dword ptr [ebp + 8]
    mov eax, dword ptr [ebp + 0x58]
    cmp edx, eax
    fsub dword ptr [ebp + 4]
    fld dword ptr [curveConstant00906b44]
    fld dword ptr [curveConstant00906b44]
    jl curve_0077c832
    jl curve_0077c8c7
    fld dword ptr [ebp + 0x54]
    jmp curve_0077c81e
curve_0077c81c:
    fadd st(2), st(0)
curve_0077c81e:
    sub edx, eax
    fxch st(1)
    fadd st(0), st(3)
    fxch st(1)
    cmp edx, eax
    jge curve_0077c81c
    fadd st(2), st(0)
    fstp st(0)
    fstp st(2)
    jmp curve_0077c838
curve_0077c832:
    test edx, edx
    jl curve_0077c858
    fstp st(2)
curve_0077c838:
    add edx, dword ptr [ebp + 0x5c]
    mov ebp, dword ptr [ebp + 0x34]
    mov eax, ecx
    fxch st(1)
    fadd dword ptr [ebp + edx*8]
    fxch st(1)
    fsubr dword ptr [ebp + edx*8 + 4]
    fxch st(1)
    fstp dword ptr [ecx]
    fstp dword ptr [ecx + 4]
    pop ebp
    pop edi
    ret 8
curve_0077c858:
    fld dword ptr [ebp + 0x54]
curve_0077c85b:
    add edx, eax
    fxch st(1)
    fsub st(0), st(3)
    fxch st(1)
    fsub st(2), st(0)
    test edx, edx
    jl curve_0077c85b
    fstp st(0)
    fstp st(2)
    jmp curve_0077c838
curve_0077c86f:
    mov edx, dword ptr [ebp + 0x34]
    mov eax, ecx
    fld dword ptr [curveConstant00906b30]
    fld dword ptr [edx]
    fmul st(0), st(1)
    fld dword ptr [edx + 4]
    fmulp st(2), st(0)
    fsub dword ptr [edx + 8]
    fxch st(1)
    fsub dword ptr [edx + 0xc]
    fxch st(1)
    fstp dword ptr [ecx]
    fstp dword ptr [ecx + 4]
    pop ebp
    pop edi
    ret 8
curve_0077c897:
    mov ebp, dword ptr [ebp + 0x34]
    mov edx, dword ptr [ebp]
    mov eax, ecx
    mov dword ptr [ecx], edx
    mov edi, dword ptr [ebp + 4]
    mov dword ptr [ecx + 4], edi
    pop ebp
    pop edi
    ret 8
curve_0077c8ac:
    mov edx, dword ptr [ebp + 0x34]
    mov eax, ecx
    fld dword ptr [curveConstant00906b40]
    fadd dword ptr [ebp + 4]
    mov ebp, dword ptr [edx + 4]
    fstp dword ptr [ecx]
    mov dword ptr [ecx + 4], ebp
    pop ebp
    pop edi
    ret 8
curve_0077c8c7:
    fstp st(2)
    jmp curve_0077c838
} }
__declspec(naked) void curveNative0077c8d0() { __asm {
    push ebp
    sub esp, 0xc
    mov ebp, dword ptr [ecx + 0x50]
    fld dword ptr [esp + 0x14]
    mov eax, ebp
    and eax, 3
    fld dword ptr [esp + 0x20]
    cmp eax, 3
    je curve_0077c9ba
    fld dword ptr [esp + 0x18]
    fcomp st(2)
    fnstsw ax
    sahf
    fld dword ptr [esp + 0x18]
    fxch st(2)
    jae curve_0077c900
    fst st(2)
curve_0077c900:
    fld dword ptr [esp + 0x1c]
    fcomp st(2)
    fnstsw ax
    sahf
    fld dword ptr [esp + 0x1c]
    fxch st(2)
    ja curve_0077c913
    fst st(2)
curve_0077c913:
    fstp st(0)
    test ebp, 1
    jne curve_0077c92b
    mov eax, dword ptr [esp + 0x14]
    mov dword ptr [ecx + 4], eax
    fxch st(2)
    fst dword ptr [ecx + 8]
    fxch st(2)
curve_0077c92b:
    test ebp, 2
    jne curve_0077c941
    mov eax, dword ptr [esp + 0x1c]
    mov dword ptr [ecx + 0xc], eax
    fxch st(1)
    fst dword ptr [ecx + 0x10]
    fxch st(1)
curve_0077c941:
    fstp st(1)
    mov edx, ebp
    and edx, 0xffffff3f
    mov eax, dword ptr [ecx + 0x24]
    cmp eax, 1
    je curve_0077c9c5
    mov dword ptr [ecx + 0x50], edx
    xor eax, eax
    mov edx, dword ptr [ecx + 0x30]
    test edx, edx
    jle curve_0077c9cb
    mov dword ptr [esp], esi
    mov esi, eax
    mov dword ptr [esp + 4], edi
    mov edi, ecx
    fxch st(1)
    fstp dword ptr [esp + 8]
    fstp st(0)
curve_0077c972:
    mov eax, dword ptr [edi + 0x34]
    fld dword ptr [eax + esi*8]
    fcom dword ptr [esp + 0x14]
    fnstsw ax
    sahf
    jb curve_0077c98e
    fcom dword ptr [esp + 8]
    fnstsw ax
    sahf
    ja curve_0077c98e
    fstp st(0)
    jmp curve_0077c99c
curve_0077c98e:
    fstp st(0)
    mov edx, dword ptr [edi]
    mov ecx, edi
    push esi
    call dword ptr [edx + 0x4c]
    dec esi
    mov edx, dword ptr [edi + 0x30]
curve_0077c99c:
    inc esi
    cmp esi, edx
    jl curve_0077c972
    mov ecx, edi
    mov esi, dword ptr [esp]
    mov edi, dword ptr [esp + 4]
curve_0077c9aa:
    or ebp, 0x30000
    mov dword ptr [ecx + 0x50], ebp
    add esp, 0xc
    pop ebp
    ret 0x10
curve_0077c9ba:
    fstp st(0)
    fstp st(0)
    add esp, 0xc
    pop ebp
    ret 0x10
curve_0077c9c5:
    fstp st(1)
    fstp st(0)
    jmp curve_0077c9aa
curve_0077c9cb:
    fstp st(1)
    fstp st(0)
    jmp curve_0077c9aa
    nop
    nop
    nop
} }
__declspec(naked) void curveNative0077c9d4() { __asm {
    mov edx, dword ptr [esp + 4]
    mov eax, dword ptr [ecx + 4]
    mov dword ptr [edx], eax
    mov eax, dword ptr [ecx + 8]
    mov edx, dword ptr [esp + 8]
    mov dword ptr [edx], eax
    mov eax, dword ptr [ecx + 0xc]
    mov edx, dword ptr [esp + 0xc]
    mov dword ptr [edx], eax
    mov eax, dword ptr [ecx + 0x10]
    mov edx, dword ptr [esp + 0x10]
    mov dword ptr [edx], eax
    ret 0x10
    nop
} }
__declspec(naked) void curveNative0077c9fc() { __asm {
    test byte ptr [ecx + 0x50], 8
    je curve_0077ca05
    ret 8
curve_0077ca05:
    fld dword ptr [curveConstant00906b48]
    fld dword ptr [esp + 4]
    fcomp st(1)
    fnstsw ax
    sahf
    fld dword ptr [esp + 4]
    fxch st(1)
    ja curve_0077ca1e
    fst st(1)
curve_0077ca1e:
    fld dword ptr [esp + 8]
    fcomp st(1)
    fnstsw ax
    sahf
    fld dword ptr [esp + 8]
    fxch st(1)
    ja curve_0077ca31
    fst st(1)
curve_0077ca31:
    fstp st(0)
    fxch st(1)
    fstp dword ptr [ecx + 0x14]
    fstp dword ptr [ecx + 0x18]
    ret 8
    nop
    nop
} }
__declspec(naked) void curveNative0077ca40() { __asm {
    mov edx, dword ptr [esp + 4]
    mov eax, dword ptr [ecx + 0x14]
    mov dword ptr [edx], eax
    mov eax, dword ptr [ecx + 0x18]
    mov edx, dword ptr [esp + 8]
    mov dword ptr [edx], eax
    ret 8
    nop
    nop
    nop
} }
__declspec(naked) void curveNative0077ca58() { __asm {
    push ebp
    mov eax, dword ptr [ecx + 0x50]
    test eax, 0x80
    jne curve_0077ca9d
    movzx ebp, byte ptr [ecx + 0x4c]
    test ebp, ebp
    jne curve_0077ca84
    movzx edx, byte ptr [esp + 8]
    test edx, edx
    je curve_0077ca84
    mov byte ptr [ecx + 0x4c], 1
    or eax, 0x10000
    mov dword ptr [ecx + 0x50], eax
    pop ebp
    ret 4
curve_0077ca84:
    test ebp, ebp
    je curve_0077ca9d
    movzx edx, byte ptr [esp + 8]
    test edx, edx
    jne curve_0077ca9d
    mov byte ptr [ecx + 0x4c], 0
    or eax, 0x10000
    mov dword ptr [ecx + 0x50], eax
curve_0077ca9d:
    pop ebp
    ret 4
    nop
    nop
    nop
} }
__declspec(naked) void curveNative0077caa4() { __asm {
    push ebp
    sub esp, 8
    mov eax, dword ptr [esp + 0x10]
    cmp eax, dword ptr [ecx + 0x24]
    je curve_0077cb1f
    mov ebp, dword ptr [ecx + 0x50]
    test ebp, 0x20
    jne curve_0077cb1f
    mov dword ptr [ecx + 0x24], eax
    cmp eax, 1
    je curve_0077cb1f
    mov eax, ebp
    and eax, 0xffffffbf
    mov edx, dword ptr [ecx + 0x30]
    mov dword ptr [ecx + 0x50], eax
    xor eax, eax
    test edx, edx
    jle curve_0077cb16
    mov dword ptr [esp], esi
    mov esi, eax
    mov dword ptr [esp + 4], edi
    mov edi, ecx
curve_0077cae0:
    mov eax, dword ptr [edi + 0x34]
    fld dword ptr [eax + esi*8]
    fcom dword ptr [edi + 4]
    fnstsw ax
    sahf
    jb curve_0077cafa
    fcom dword ptr [edi + 8]
    fnstsw ax
    sahf
    ja curve_0077cafa
    fstp st(0)
    jmp curve_0077cb08
curve_0077cafa:
    fstp st(0)
    mov edx, dword ptr [edi]
    mov ecx, edi
    push esi
    call dword ptr [edx + 0x4c]
    dec esi
    mov edx, dword ptr [edi + 0x30]
curve_0077cb08:
    inc esi
    cmp esi, edx
    jl curve_0077cae0
    mov ecx, edi
    mov esi, dword ptr [esp]
    mov edi, dword ptr [esp + 4]
curve_0077cb16:
    or ebp, 0x30000
    mov dword ptr [ecx + 0x50], ebp
curve_0077cb1f:
    add esp, 8
    pop ebp
    ret 4
    nop
    nop
} }
__declspec(naked) void curveNative0077cb28() { __asm {
    mov eax, dword ptr [esp + 4]
    cmp eax, dword ptr [ecx + 0x28]
    je curve_0077cb45
    mov edx, dword ptr [ecx + 0x50]
    test dl, 0x20
    jne curve_0077cb45
    mov dword ptr [ecx + 0x28], eax
    or edx, 0x30000
    mov dword ptr [ecx + 0x50], edx
curve_0077cb45:
    ret 4
} }
__declspec(naked) void curveNative0077cb48() { __asm {
    push edi
    push ebp
    mov edi, ecx
    mov ebp, dword ptr [esp + 0xc]
    mov edx, dword ptr [edi + 0x50]
    test dl, 0x40
    jne curve_0077cbe8
    test ebp, ebp
    jl curve_0077cbe8
    mov eax, dword ptr [edi + 0x30]
    add eax, eax
    add eax, eax
    add eax, eax
    cmp ebp, eax
    jge curve_0077cbe8
    mov eax, dword ptr [edi + 0x24]
    cmp eax, 1
    je curve_0077cb93
    fld dword ptr [esp + 0x10]
    fcom dword ptr [edi + 4]
    fnstsw ax
    sahf
    jb curve_0077cc0b
    fcom dword ptr [edi + 8]
    fnstsw ax
    sahf
    ja curve_0077cc0b
    fstp st(0)
curve_0077cb93:
    or edx, 0x30000
    test ebp, ebp
    mov dword ptr [edi + 0x50], edx
    jle curve_0077cbc2
    mov edx, dword ptr [edi + 0x34]
    fld dword ptr [esp + 0x10]
    fcomp dword ptr [edx + ebp*8 - 8]
    fnstsw ax
    sahf
    ja curve_0077cbc2
    mov edx, dword ptr [edi]
    mov ecx, edi
    push ebp
    call dword ptr [edx + 0x4c]
    mov eax, 0xffffffff
    pop ebp
    pop edi
    ret 0xc
curve_0077cbc2:
    mov edx, dword ptr [edi]
    mov ecx, edi
    call dword ptr [edx + 0x34]
    dec eax
    cmp ebp, eax
    jge curve_0077cbf2
    mov ecx, dword ptr [edi + 0x34]
    fld dword ptr [esp + 0x10]
    fcom dword ptr [ecx + ebp*8 + 8]
    fnstsw ax
    sahf
    jb curve_0077cbf9
    fstp st(0)
    mov edx, dword ptr [edi]
    mov ecx, edi
    push ebp
    call dword ptr [edx + 0x4c]
curve_0077cbe8:
    mov eax, 0xffffffff
    pop ebp
    pop edi
    ret 0xc
curve_0077cbf2:
    mov ecx, dword ptr [edi + 0x34]
    fld dword ptr [esp + 0x10]
curve_0077cbf9:
    fstp dword ptr [ecx + ebp*8]
    mov edx, dword ptr [esp + 0x14]
    mov eax, ebp
    mov dword ptr [ecx + ebp*8 + 4], edx
    pop ebp
    pop edi
    ret 0xc
curve_0077cc0b:
    fstp st(0)
    mov eax, ebp
    pop ebp
    pop edi
    ret 0xc
} }
__declspec(naked) void curveNative0077cc14() { __asm {
    xor edx, edx
    mov eax, dword ptr [ecx + 0x30]
    test eax, eax
    jle curve_0077cc22
curve_0077cc1d:
    inc edx
    cmp edx, eax
    jl curve_0077cc1d
curve_0077cc22:
    mov eax, dword ptr [ecx]
    push dword ptr [esp + 8]
    push dword ptr [esp + 8]
    push edx
    call dword ptr [eax + 0x40]
    ret 8
    nop
} }
__declspec(naked) void curveNative0077cc34() { __asm {
    push edi
    push esi
    push ebp
    push ebx
    push esi
    mov esi, ecx
    mov ebx, dword ptr [esp + 0x18]
    test byte ptr [esi + 0x50], 0x40
    jne curve_0077cd9c
    mov eax, dword ptr [esi + 0x24]
    cmp eax, 1
    je curve_0077cc76
    fld dword ptr [esp + 0x1c]
    fcom dword ptr [esi + 4]
    fnstsw ax
    sahf
    jb curve_0077cc65
    fcom dword ptr [esi + 8]
    fnstsw ax
    sahf
    jbe curve_0077cc74
curve_0077cc65:
    fstp st(0)
    mov eax, 0xffffffff
    pop ecx
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 0xc
curve_0077cc74:
    fstp st(0)
curve_0077cc76:
    mov eax, dword ptr [esi]
    mov ecx, esi
    call dword ptr [eax + 0x34]
    cmp ebx, eax
    jge curve_0077ccb1
    test ebx, ebx
    jle curve_0077cdbe
    lea ebp, [esi + 0x2c]
    lea ecx, [esi + 0x34]
    lea edx, [esi + 0x30]
    mov edi, 8
    lea eax, [esp + 0x1c]
    push edi
    push eax
    push edi
    push 1
    push ebx
    push dword ptr [ebp + 0xc]
    push edx
    mov edx, ebp
    call curveInsertArray
    jmp curve_0077cd4f
curve_0077ccb1:
    lea ebp, [esi + 0x2c]
    mov edi, dword ptr [ebp + 4]
    lea ebx, [edi + 1]
    mov eax, dword ptr [ebp]
    cmp ebx, eax
    jg curve_0077cce0
    add edi, edi
    add edi, edi
    add edi, edi
    add edi, dword ptr [ebp + 8]
    mov eax, dword ptr [esp + 0x1c]
    mov ebx, dword ptr [esp + 0x20]
    mov dword ptr [edi], eax
    mov dword ptr [edi + 4], ebx
    mov ebx, dword ptr [ebp + 4]
    inc ebx
    mov dword ptr [ebp + 4], ebx
    jmp curve_0077cd4e
curve_0077cce0:
    jle curve_0077ccfe
    add edi, 8
    mov eax, 0x80000001
    imul edi
    mov ebx, edx
    add ebx, edi
    sar ebx, 2
    sar edi, 0x1f
    sub ebx, edi
    add ebx, ebx
    add ebx, ebx
    add ebx, ebx
curve_0077ccfe:
    mov ecx, dword ptr [ebp + 0xc]
    add ebx, ebx
    add ebx, ebx
    mov dword ptr [esp], ecx
    add ebx, ebx
    mov eax, dword ptr [ecx]
    push ebx
    push dword ptr [ebp + 8]
    call dword ptr [eax + 0x20]
    mov edi, eax
    mov ecx, dword ptr [esp]
    mov ebx, dword ptr [ecx]
    push edi
    call dword ptr [ebx + 8]
    test edi, edi
    je curve_0077cde6
    shr eax, 3
    mov ebx, dword ptr [ebp + 4]
    mov dword ptr [ebp], eax
    mov dword ptr [ebp + 8], edi
    add ebx, ebx
    add ebx, ebx
    add ebx, ebx
    add ebx, edi
    mov eax, dword ptr [esp + 0x1c]
    mov edi, dword ptr [esp + 0x20]
    mov dword ptr [ebx], eax
    mov dword ptr [ebx + 4], edi
    mov ebx, dword ptr [ebp + 4]
    inc ebx
    mov dword ptr [ebp + 4], ebx
curve_0077cd4e:
    dec ebx
curve_0077cd4f:
    test ebx, ebx
    jle curve_0077cd78
    mov edi, dword ptr [ebp + 8]
    fld dword ptr [esp + 0x1c]
    fcomp dword ptr [edi + ebx*8 - 8]
    fnstsw ax
    sahf
    ja curve_0077cd78
    mov eax, dword ptr [esi]
    mov ecx, esi
    push ebx
    call dword ptr [eax + 0x4c]
    mov eax, 0xffffffff
    pop ecx
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 0xc
curve_0077cd78:
    mov eax, dword ptr [esi]
    mov ecx, esi
    call dword ptr [eax + 0x34]
    dec eax
    cmp ebx, eax
    jge curve_0077cda9
    mov ebp, dword ptr [ebp + 8]
    fld dword ptr [esp + 0x1c]
    fcomp dword ptr [ebp + ebx*8 + 8]
    fnstsw ax
    sahf
    jb curve_0077cda9
    mov ebp, dword ptr [esi]
    mov ecx, esi
    push ebx
    call dword ptr [ebp + 0x4c]
curve_0077cd9c:
    mov eax, 0xffffffff
    pop ecx
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 0xc
curve_0077cda9:
    mov eax, dword ptr [esi + 0x50]
    or eax, 0x30000
    mov dword ptr [esi + 0x50], eax
    mov eax, ebx
    pop ecx
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 0xc
curve_0077cdbe:
    lea ebp, [esi + 0x2c]
    lea ecx, [esi + 0x34]
    lea edi, [esi + 0x30]
    mov ebx, 8
    lea eax, [esp + 0x1c]
    push ebx
    mov edx, ebp
    push eax
    push ebx
    push 1
    push 0
    push dword ptr [ebp + 0xc]
    push edi
    call curveInsertArray
    xor ebx, ebx
    jmp curve_0077cd78
curve_0077cde6:
    lea ecx, [esi + 0x34]
    lea edi, [esi + 0x30]
    mov ebx, 8
    lea eax, [esp + 0x1c]
    mov edx, ebp
    push ebx
    push eax
    push ebx
    push 1
    push dword ptr [ebp + 4]
    push dword ptr [ebp + 0xc]
    push edi
    call curveInsertArray
    mov ebx, dword ptr [ebp + 4]
    jmp curve_0077cd4e
} }
__declspec(naked) void curveNative0077ce10() { __asm {
    mov eax, dword ptr [ecx]
    push dword ptr [esp + 8]
    push dword ptr [esp + 8]
    push dword ptr [ecx + 0x30]
    call dword ptr [eax + 0x40]
    ret 8
    nop
} }
__declspec(naked) void curveNative0077ce24() { __asm {
    push edi
    push ebp
    push ebx
    mov ebx, ecx
    mov ebp, dword ptr [esp + 0x10]
    test ebp, ebp
    jl curve_0077ce8d
    cmp ebp, dword ptr [ebx + 0x30]
    jge curve_0077ce8d
    mov eax, dword ptr [ebx + 0x50]
    test al, 0x40
    je curve_0077ce43
    pop ebx
    pop ebp
    pop edi
    ret 4
curve_0077ce43:
    or eax, 0x30000
    mov ecx, dword ptr [ebx + 0x30]
    mov dword ptr [ebx + 0x50], eax
    mov eax, ecx
    sub eax, ebp
    dec eax
    test eax, eax
    jle curve_0077ce89
    lea edi, [ebp + ebp]
    add edi, edi
    add edi, edi
    mov eax, dword ptr [ebx + 0x34]
    lea edx, [edi + eax]
    lea eax, [edi + eax + 8]
    neg ebp
    add ebp, ebp
    add ebp, ebp
    add ebp, ebp
    add ecx, ecx
    add ecx, ecx
    add ecx, ecx
    lea ebp, [ebp + ecx - 8]
    push ebp
    push eax
    push edx
    call curveCopyBytes
    add esp, 0xc
    mov ecx, dword ptr [ebx + 0x30]
curve_0077ce89:
    dec ecx
    mov dword ptr [ebx + 0x30], ecx
curve_0077ce8d:
    pop ebx
    pop ebp
    pop edi
    ret 4
    nop
} }
__declspec(naked) void curveNative0077ce94() { __asm {
    push ebx
    mov ebx, ecx
    mov eax, dword ptr [ebx + 0x50]
    test al, 0x40
    je curve_0077cea0
    pop ebx
    ret
curve_0077cea0:
    or eax, 0x10000
    mov edx, dword ptr [ebx + 0x34]
    test edx, edx
    mov dword ptr [ebx + 0x50], eax
    je curve_0077ceb8
    mov ecx, dword ptr [ebx + 0x38]
    mov eax, dword ptr [ecx]
    push edx
    call dword ptr [eax + 0x24]
curve_0077ceb8:
    xor eax, eax
    mov dword ptr [ebx + 0x34], eax
    mov dword ptr [ebx + 0x30], eax
    mov dword ptr [ebx + 0x2c], eax
    pop ebx
    ret
    nop
    nop
    nop
} }
__declspec(naked) void curveNative0077e508() { __asm {
    fld dword ptr [esp + 4]
    mov eax, dword ptr [esp + 4]
    mov edx, dword ptr [esp + 8]
    mov dword ptr [ecx + 0x60], eax
    mov eax, dword ptr [edx]
    fld dword ptr [edx]
    fabs
    mov dword ptr [ecx + 0x64], eax
    fld dword ptr [edx + 4]
    mov edx, dword ptr [edx + 4]
    fld dword ptr [curveConstant00906b5c]
    fxch st(2)
    fcomp st(2)
    fnstsw ax
    sahf
    jae curve_0077e53c
    mov dword ptr [ecx + 0x64], 0
curve_0077e53c:
    fabs
    fcompp
    fnstsw ax
    sahf
    jae curve_0077e54e
    mov dword ptr [ecx + 0x68], 0
    jmp curve_0077e551
curve_0077e54e:
    mov dword ptr [ecx + 0x68], edx
curve_0077e551:
    fld dword ptr [curveConstant00906b64]
    fcom st(1)
    fnstsw ax
    sahf
    fxch st(1)
    ja curve_0077e562
    fst st(1)
curve_0077e562:
    fstp st(0)
    fstp dword ptr [ecx + 0x60]
    ret 8
    nop
    nop
} }
__declspec(naked) void curveNative0077e56c() { __asm {
    mov eax, dword ptr [esp + 4]
    mov edx, dword ptr [ecx + 0x60]
    mov dword ptr [eax], edx
    mov edx, dword ptr [ecx + 0x64]
    mov eax, dword ptr [esp + 8]
    mov dword ptr [eax], edx
    mov edx, dword ptr [ecx + 0x68]
    mov dword ptr [eax + 4], edx
    ret 8
    nop
} }
__declspec(naked) void curveNative0077e588() { __asm {
    push ebp
    sub esp, 0x10
    mov ebp, dword ptr [ecx + 0x30]
    fld dword ptr [esp + 0x18]
    fld dword ptr [curveConstant00906b68]
    fcom st(1)
    fnstsw ax
    sahf
    fxch st(1)
    ja curve_0077e5a4
    fst st(1)
curve_0077e5a4:
    fstp st(0)
    cmp ebp, 1
    jg curve_0077e5bc
    fld dword ptr [ecx + 4]
    fld dword ptr [ecx + 8]
    fld dword ptr [ecx + 0xc]
    fld dword ptr [ecx + 0x10]
    jmp curve_0077e6a1
curve_0077e5bc:
    mov eax, dword ptr [ecx + 0x34]
    fld dword ptr [eax]
    fld st(0)
    fld dword ptr [eax + 4]
    fld st(0)
    jle curve_0077e610
    lea edx, [eax + 8]
    lea ebp, [eax + ebp*8]
curve_0077e5d0:
    fld dword ptr [edx]
    fcom st(4)
    fnstsw ax
    sahf
    jae curve_0077e5df
    fstp st(4)
    fld st(3)
    fxch st(4)
curve_0077e5df:
    fcom st(3)
    fnstsw ax
    sahf
    jbe curve_0077e5ec
    fstp st(3)
    fld st(2)
    fxch st(3)
curve_0077e5ec:
    fstp st(0)
    fld dword ptr [edx + 4]
    fcom st(2)
    fnstsw ax
    sahf
    jae curve_0077e5fe
    fstp st(2)
    fld st(1)
    fxch st(2)
curve_0077e5fe:
    fcom st(1)
    fnstsw ax
    sahf
    jbe curve_0077e607
    fst st(1)
curve_0077e607:
    fstp st(0)
    add edx, 8
    cmp edx, ebp
    jb curve_0077e5d0
curve_0077e610:
    fld st(2)
    fsub st(0), st(4)
    fstp dword ptr [esp]
    fld st(0)
    fsub st(0), st(2)
    fld dword ptr [ecx + 4]
    fcom st(5)
    fnstsw ax
    sahf
    jae curve_0077e637
    fld st(5)
    fsub st(0), st(1)
    fcomp dword ptr [esp]
    fnstsw ax
    sahf
    jae curve_0077e637
    fstp st(5)
    fld st(4)
    fxch st(5)
curve_0077e637:
    fstp st(0)
    fld dword ptr [ecx + 8]
    fcom st(4)
    fnstsw ax
    sahf
    fstp dword ptr [esp + 4]
    jbe curve_0077e661
    fld st(3)
    fsub dword ptr [esp + 4]
    fld dword ptr [esp]
    fchs
    fcompp
    fnstsw ax
    sahf
    jae curve_0077e661
    fstp st(3)
    fld dword ptr [esp + 4]
    fxch st(3)
curve_0077e661:
    fld dword ptr [ecx + 0xc]
    fcom st(3)
    fnstsw ax
    sahf
    jae curve_0077e67c
    fld st(3)
    fsub st(0), st(1)
    fcomp st(2)
    fnstsw ax
    sahf
    jae curve_0077e67c
    fstp st(3)
    fld st(2)
    fxch st(3)
curve_0077e67c:
    fstp st(0)
    fld dword ptr [ecx + 0x10]
    fcom st(2)
    fnstsw ax
    sahf
    jbe curve_0077e70f
    fld st(2)
    fsub st(0), st(1)
    fxch st(2)
    fchs
    fcomp st(2)
    fxch st(1)
    fstp st(0)
    fnstsw ax
    sahf
    jae curve_0077e715
    fstp st(1)
curve_0077e6a1:
    fxch st(2)
    fsub st(0), st(3)
    fxch st(1)
    fsub st(2), st(0)
    fxch st(1)
    fcom st(2)
    fnstsw ax
    sahf
    fld st(4)
    fxch st(3)
    ja curve_0077e6b8
    fst st(1)
curve_0077e6b8:
    fstp st(0)
    fadd st(2), st(0)
    fld dword ptr [curveConstant00906b6c]
    fxch st(3)
    fcomp st(3)
    fnstsw ax
    sahf
    jae curve_0077e6d1
    fxch st(2)
    fadd st(4), st(0)
    fxch st(2)
curve_0077e6d1:
    fstp st(2)
    fxch st(3)
    faddp st(1), st(0)
    fxch st(1)
    fchs
    fxch st(2)
    fchs
    fxch st(1)
    fdivr dword ptr [curveConstant00906b70]
    fmul st(2), st(0)
    fmul st(1), st(0)
    fxch st(2)
    fstp dword ptr [esp + 8]
    mov edx, dword ptr [ecx]
    fstp dword ptr [esp + 0xc]
    add esp, -8
    lea eax, [esp + 0x10]
    fstp dword ptr [esp]
    mov dword ptr [esp + 4], eax
    call dword ptr [edx + 0x68]
    add esp, 0x10
    pop ebp
    ret 4
curve_0077e70f:
    fstp st(1)
    fstp st(0)
    jmp curve_0077e6a1
curve_0077e715:
    fstp st(0)
    jmp curve_0077e6a1
    nop
    nop
    nop
} }
__declspec(naked) void curveNative0077e71c() { __asm {
    push ebx
    mov ebx, ecx
    mov edx, dword ptr [ebx + 0x44]
    test edx, edx
    je curve_0077e72f
    mov ecx, dword ptr [ebx + 0x48]
    mov eax, dword ptr [ecx]
    push edx
    call dword ptr [eax + 0x24]
curve_0077e72f:
    xor eax, eax
    mov edx, dword ptr [ebx + 0x50]
    and edx, 0xfffeffff
    mov dword ptr [ebx + 0x44], eax
    mov dword ptr [ebx + 0x40], eax
    mov dword ptr [ebx + 0x3c], eax
    mov byte ptr [ebx + 0x4c], al
    mov dword ptr [ebx + 0x50], edx
    pop ebx
    ret
    nop
} }
__declspec(naked) void curveNative0077e74c() { __asm {
    push edi
    push esi
    push ebx
    mov edx, dword ptr [ecx + 0x50]
    test edx, 0x20000
    je curve_0077e76d
    and edx, 0xfffdffff
    mov eax, dword ptr [ecx + 0x24]
    cmp eax, 3
    je curve_0077e78a
    cmp eax, 2
    je curve_0077e78a
curve_0077e76d:
    test edx, 0x10000
    je curve_0077e786
    movzx eax, byte ptr [ecx + 0x4c]
    test eax, eax
    jne curve_0077e838
    call curveNative0077e71c
curve_0077e786:
    pop ebx
    pop esi
    pop edi
    ret
curve_0077e78a:
    fld dword ptr [ecx + 8]
    fld st(0)
    fld dword ptr [ecx + 4]
    fsub st(1), st(0)
    fxch st(1)
    fcomp dword ptr [curveConstant00906b80]
    fnstsw ax
    sahf
    jae curve_0077e7b2
    fstp st(1)
    fstp st(0)
    xor eax, eax
    mov dword ptr [ecx + 0x54], eax
    mov dword ptr [ecx + 0x58], eax
    mov dword ptr [ecx + 0x5c], eax
    jmp curve_0077e76d
curve_0077e7b2:
    mov esi, dword ptr [ecx + 0x30]
    xor edi, edi
    dec esi
    test esi, esi
    jle curve_0077e831
    mov ebx, dword ptr [ecx + 0x34]
    fcom dword ptr [ebx]
    fnstsw ax
    sahf
    jbe curve_0077e82d
curve_0077e7c6:
    inc edi
    cmp edi, esi
    jge curve_0077e829
    fcom dword ptr [ebx + edi*8]
    fnstsw ax
    sahf
    ja curve_0077e7c6
    fstp st(0)
curve_0077e7d5:
    test esi, esi
    jle curve_0077e825
    fcom dword ptr [ebx + esi*8]
    fnstsw ax
    sahf
    jae curve_0077e821
curve_0077e7e1:
    dec esi
    test esi, esi
    jle curve_0077e81d
    fcom dword ptr [ebx + esi*8]
    fnstsw ax
    sahf
    jb curve_0077e7e1
    fstp st(0)
curve_0077e7f0:
    fld dword ptr [ebx + esi*8 + 4]
    sub esi, edi
    inc esi
    fsub dword ptr [ebx + edi*8 + 4]
    cmp dword ptr [ecx + 0x28], 0
    mov dword ptr [ecx + 0x58], esi
    mov dword ptr [ecx + 0x5c], edi
    jne curve_0077e815
    fstp st(0)
    mov dword ptr [ecx + 0x54], 0
    jmp curve_0077e76d
curve_0077e815:
    fstp dword ptr [ecx + 0x54]
    jmp curve_0077e76d
curve_0077e81d:
    fstp st(0)
    jmp curve_0077e7f0
curve_0077e821:
    fstp st(0)
    jmp curve_0077e7f0
curve_0077e825:
    fstp st(0)
    jmp curve_0077e7f0
curve_0077e829:
    fstp st(0)
    jmp curve_0077e7d5
curve_0077e82d:
    fstp st(0)
    jmp curve_0077e7d5
curve_0077e831:
    fstp st(0)
    mov ebx, dword ptr [ecx + 0x34]
    jmp curve_0077e7d5
curve_0077e838:
    call curveNative0077e844
    pop ebx
    pop esi
    pop edi
    ret
} }
__declspec(naked) void curveNative0077e844() { __asm {
    push edi
    push esi
    push ebp
    push ebx
    sub esp, 0x50
    mov ebx, ecx
    mov eax, dword ptr [ebx]
    mov ecx, ebx
    call dword ptr [eax + 0x34]
    mov edi, eax
    lea ebp, [edi + 1]
    test ebp, ebp
    jle curve_0077ea6a
curve_0077e861:
    mov edx, dword ptr [ebx + 0x44]
    test edx, edx
    je curve_0077e871
    mov ecx, dword ptr [ebx + 0x48]
    mov esi, dword ptr [ecx]
    push edx
    call dword ptr [esi + 0x24]
curve_0077e871:
    xor edx, edx
    lea esi, [edi + edi + 2]
    add esi, esi
    mov dword ptr [ebx + 0x44], edx
    test esi, esi
    mov dword ptr [ebx + 0x40], edx
    mov dword ptr [ebx + 0x3c], edx
    jg curve_0077e88b
    mov dword ptr [ebx + 0x40], esi
    jmp curve_0077e8c1
curve_0077e88b:
    mov ecx, dword ptr [ebx + 0x48]
    lea edi, [edi + edi + 2]
    add edi, edi
    mov dword ptr [esp + 4], ecx
    add edi, edi
    add edi, edi
    mov eax, dword ptr [ecx]
    push edi
    push dword ptr [ebx + 0x44]
    call curveSplineReallocate
    mov edi, eax
    mov ecx, dword ptr [esp + 4]
    mov edx, dword ptr [ecx]
    push edi
    call dword ptr [edx + 8]
    test edi, edi
    je curve_0077e8c1
    mov dword ptr [ebx + 0x40], esi
    shr eax, 2
    mov dword ptr [ebx + 0x3c], eax
    mov dword ptr [ebx + 0x44], edi
curve_0077e8c1:
    xor edx, edx
    test ebp, ebp
    jle curve_0077ea53
    lea eax, [edx + edx]
    add eax, eax
    mov ecx, ebp
curve_0077e8d2:
    mov esi, dword ptr [ebx + 0x44]
    xor edi, edi
    lea ebp, [edx - 2]
    mov dword ptr [esp], eax
    mov dword ptr [esp + 4], edx
    mov dword ptr [esp + 8], ecx
curve_0077e8e5:
    lea eax, [esp + 0x48]
    mov ecx, ebx
    push ebp
    push eax
    call curveNative0077c680
    mov eax, dword ptr [esp + 0x48]
    inc ebp
    mov dword ptr [esp + edi*8 + 0x1c], eax
    mov edx, dword ptr [esp + 0x4c]
    mov dword ptr [esp + edi*8 + 0x20], edx
    inc edi
    cmp edi, 4
    jl curve_0077e8e5
    mov eax, dword ptr [esp]
    mov edx, dword ptr [esp + 4]
    mov ecx, dword ptr [esp + 8]
    fld dword ptr [esp + 0x28]
    mov ebp, dword ptr [esp + 0x28]
    xor edi, edi
    fld dword ptr [esp + 0x24]
    fld dword ptr [esp + 0x1c]
    fsub st(0), st(1)
    fst dword ptr [esp + 0x1c]
    fld dword ptr [esp + 0x20]
    fsub st(0), st(3)
    fst dword ptr [esp + 0x20]
    fld dword ptr [esp + 0x2c]
    fsub st(0), st(3)
    fst dword ptr [esp + 0x2c]
    fld dword ptr [esp + 0x30]
    fsub st(0), st(5)
    fst dword ptr [esp + 0x30]
    fld dword ptr [esp + 0x34]
    fsubrp st(5), st(0)
    fxch st(4)
    fst dword ptr [esp + 0x34]
    fld dword ptr [esp + 0x38]
    fsubrp st(6), st(0)
    fsub st(0), st(1)
    fxch st(5)
    fst dword ptr [esp + 0x38]
    fsub st(0), st(4)
    fdivrp st(5), st(0)
    mov dword ptr [esp + 0x28], edi
    mov dword ptr [esp + 0x24], edi
    fld dword ptr [esp + 0x28]
    fsubr st(2), st(0)
    fsubp st(4), st(0)
    fld dword ptr [esp + 0x24]
    fsubr st(3), st(0)
    fxch st(3)
    fdivp st(2), st(0)
    fxch st(1)
    fstp dword ptr [esp + 0x3c]
    fsubrp st(1), st(0)
    fdivp st(1), st(0)
    fstp dword ptr [esp + 0x40]
    xor edi, edi
    fstp dword ptr [esp + 0x44]
    fld dword ptr [curveConstant00906b8c]
    mov dword ptr [esp], eax
    mov dword ptr [esp + 4], edx
    mov dword ptr [esp + 8], ecx
    mov dword ptr [esp + 0xc], ebx
    fstp st(0)
curve_0077e9ad:
    mov ebx, dword ptr [esp + edi*4 + 0x40]
    push dword ptr [esp + edi*4 + 0x3c]
    call curveAtan
    fstp dword ptr [esp + 0x14]
    push ebx
    call curveAtan
    add esp, 8
    push edi
    fld dword ptr [curveConstant00906b8c]
    fmul st(1), st(0)
    fld dword ptr [esp + 0x14]
    fmulp st(1), st(0)
    faddp st(1), st(0)
    fstp dword ptr [esp]
    call curveTan
    pop ecx
    fstp dword ptr [esp + edi*4 + 0x14]
    inc edi
    cmp edi, 2
    jl curve_0077e9ad
    mov eax, dword ptr [esp]
    mov edx, dword ptr [esp + 4]
    mov ecx, dword ptr [esp + 8]
    mov ebx, dword ptr [esp + 0xc]
    mov edi, dword ptr [esp + 0x14]
    inc edx
    fld dword ptr [esp + 0x14]
    fld st(0)
    fxch st(1)
    fadd st(0), st(0)
    fld dword ptr [esp + 0x18]
    fadd st(2), st(0)
    faddp st(1), st(0)
    fld dword ptr [esp + 0x2c]
    fxch st(1)
    fchs
    fld dword ptr [esp + 0x30]
    fdiv st(0), st(2)
    fld st(0)
    fadd st(0), st(0)
    fsubp st(4), st(0)
    fxch st(2)
    fdiv st(3), st(0)
    fdiv st(3), st(0)
    fxch st(3)
    fstp dword ptr [esi + eax*4]
    fld dword ptr [curveConstant00906b90]
    fmulp st(2), st(0)
    faddp st(1), st(0)
    fdivrp st(1), st(0)
    fstp dword ptr [esi + eax*4 + 4]
    mov dword ptr [esi + eax*4 + 8], edi
    mov dword ptr [esi + eax*4 + 0xc], ebp
    add eax, 4
    cmp edx, ecx
    jl curve_0077e8d2
curve_0077ea53:
    mov byte ptr [ebx + 0x4c], 1
    mov eax, dword ptr [ebx + 0x50]
    and eax, 0xfffeffff
    mov dword ptr [ebx + 0x50], eax
    add esp, 0x50
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret
curve_0077ea6a:
    push 0xa1
    push 0
    push 0
    call curveAssertion
    add esp, 0xc
    jmp curve_0077e861
} }
