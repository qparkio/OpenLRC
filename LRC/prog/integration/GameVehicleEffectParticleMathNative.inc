// Complete original particle simulation/preparation/render/changed CFGs.
// Constructors/FH3/IO and paired teardown are typed in the owning TU.
// Every mutable address resolves to its original shared owner, not a shadow cell.
alignas(16) static const unsigned char FxParticleConstant008fcc4c[]={0x00,0x00,0x00,0x00};
alignas(16) static const unsigned char FxParticleConstant008fcc50[]={0x00,0x00,0x80,0x3f};
alignas(16) static const unsigned char FxParticleConstant008fcc54[]={0x00,0x00,0x00,0x3f};
alignas(16) static const unsigned char FxParticleConstant008fcc5c[]={0x00,0x00,0x00,0x00};
alignas(16) static const unsigned char FxParticleConstant008fcc60[]={0x00,0x00,0x00,0x3f};
alignas(16) static const unsigned char FxParticleConstant008fcc64[]={0x00,0x00,0xc8,0x42};
alignas(16) static const unsigned char FxParticleConstant008fcc68[]={0x00,0x00,0x00,0x00};
alignas(16) static const unsigned char FxParticleConstant008fcc6c[]={0x00,0x00,0x00,0x38};
alignas(16) static const unsigned char FxParticleConstant008fcc70[]={0xdb,0x0f,0xc9,0x40};
alignas(16) static const unsigned char FxParticleConstant008fcc8c[]={0x00,0x00,0x00,0x00};
alignas(16) static const unsigned char FxParticleConstant008fcc90[]={0x00,0x00,0x80,0x3f};
alignas(16) static const unsigned char FxParticleConstant008fcc98[]={0x00,0x00,0x00,0x00};
alignas(16) static const unsigned char FxParticleConstant008fcc9c[]={0x00,0x00,0x00,0x3f};
alignas(16) static const unsigned char FxParticleConstant008fcca0[]={0x00,0x00,0x00,0x00};
alignas(16) static const unsigned char FxParticleConstant008fcca4[]={0x00,0x00,0x00,0x38};
alignas(16) static const unsigned char FxParticleConstant008fcca8[]={0xdb,0x0f,0xc9,0x40};
alignas(16) static const unsigned char FxParticleConstant008fccc4[]={0x00,0x00,0x00,0x00};
alignas(16) static const unsigned char FxParticleConstant008fccc8[]={0x00,0x00,0x80,0x3f};
alignas(16) static const unsigned char FxParticleConstant008fccd0[]={0x00,0x00,0x00,0x00};
alignas(16) static const unsigned char FxParticleConstant008fccd4[]={0x00,0x00,0x00,0x3f};
alignas(16) static const unsigned char FxParticleConstant008fccd8[]={0x00,0x00,0x00,0x00};
alignas(16) static const unsigned char FxParticleConstant008fccdc[]={0x00,0x00,0x00,0x38};
alignas(16) static const unsigned char FxParticleConstant008fcce0[]={0xdb,0x0f,0xc9,0x40};
alignas(16) static const unsigned char FxParticleConstant008fcd04[]={0x00,0x00,0x00,0x00};
alignas(16) static const unsigned char FxParticleConstant008fcd08[]={0x00,0x00,0x80,0x3f};
alignas(16) static const unsigned char FxParticleConstant008fcd0c[]={0x00,0x00,0x00,0x3f};
alignas(16) static const unsigned char FxParticleConstant008fcd14[]={0x00,0x00,0x00,0x00};
alignas(16) static const unsigned char FxParticleConstant008fcd18[]={0x00,0x00,0x00,0x3f};
alignas(16) static const unsigned char FxParticleConstant008fcd1c[]={0x00,0x00,0xc8,0x42};
alignas(16) static const unsigned char FxParticleConstant008fcd20[]={0x00,0x00,0x00,0x00};
alignas(16) static const unsigned char FxParticleConstant008fcd24[]={0x00,0x00,0x00,0x38};
alignas(16) static const unsigned char FxParticleConstant008fcd28[]={0xdb,0x0f,0xc9,0x40};
alignas(16) static const unsigned char FxParticleConstant008fcd3c[]={0x00,0x00,0x00,0x00};
alignas(16) static const unsigned char FxParticleConstant008fcd40[]={0x00,0x00,0x00,0x3f};
alignas(16) static const unsigned char FxParticleConstant008fcd44[]={0x00,0x00,0x80,0x3f};
alignas(16) static const unsigned char FxParticleConstant008fcd4c[]={0x00,0x00,0x00,0x00};
void FxParticleNative00577434();
void FxParticleNative00577658();
void FxParticleNative0057768c();
void FxParticleNative005778a0();
void FxParticleNative0057a0f8();
void FxParticleNative0057a2e8();
void FxParticleNative0057a310();
void FxParticleNative0057a50c();
void FxParticleNative0057c498();
void FxParticleNative0057c688();
void FxParticleNative0057c884();
void FxParticleNative0057f23c();
void FxParticleNative0057f464();
void FxParticleNative0057f48c();
void FxParticleNative0057f68c();
void FxParticleNative00581c3c();
void FxParticleNative00581ecc();
void FxParticleNative00581ef4();
void FxParticleNative00581f20();
__declspec(naked) void FxParticleNative00577434(){__asm {
    push esi
    push ebx
    sub esp, 0x2c
    mov ebx, ecx
    mov ecx, dword ptr [ebx + 0x90]
    test ecx, ecx
    je fxParticle_0057744e
    cmp dword ptr [ebx + 0x9c], 0
    jne fxParticle_00577456
fxParticle_0057744e:
    add esp, 0x2c
    pop ebx
    pop esi
    ret 4
fxParticle_00577456:
    fld dword ptr [esp + 0x38]
    fcomp dword ptr [FxParticleConstant008fcc4c]
    fnstsw ax
    sahf 
    je fxParticle_0057744e
    mov eax, dword ptr [ecx]
    push dword ptr [esp + 0x38]
    call dword ptr [eax + 0x3c]
    xor eax, eax
    mov edx, dword ptr [ebx + 0x98]
    test edx, edx
    jle fxParticle_00577633
    lea ecx, [eax + eax]
    add ecx, ecx
    sub ecx, eax
    add ecx, ecx
    add ecx, ecx
    lea esi, [ecx + ecx]
    add esi, esi
    add esi, esi
    sub esi, ecx
    mov dword ptr [esp + 0x24], edi
    mov dword ptr [esp + 0x20], ebp
    mov ebp, eax
fxParticle_0057749c:
    mov edi, dword ptr [ebx + 0x94]
    fld dword ptr [edi + esi + 0x14]
    fst dword ptr [esp + 0x28]
    fcomp dword ptr [esp + 0x38]
    fnstsw ax
    sahf 
    jae fxParticle_005774ee
    fld dword ptr [esp + 0x28]
    fcomp dword ptr [FxParticleConstant008fcc4c]
    fnstsw ax
    sahf 
    jb fxParticle_0057761f
    mov dword ptr [edi + esi + 0x14], 0xbf800000
    mov edx, dword ptr [ebx + 0x9c]
    dec edx
    test edx, edx
    jle fxParticle_0057763b
    mov dword ptr [ebx + 0x9c], edx
    mov edx, dword ptr [ebx + 0x98]
    jmp fxParticle_0057761f
fxParticle_005774ee:
    fld dword ptr [edi + esi + 0x3c]
    mov edx, dword ptr [edi + esi + 0x44]
    fld dword ptr [esp + 0x38]
    fld st(0)
    fmul st(0), st(2)
    fadd dword ptr [edi + esi + 0x38]
    fld st(1)
    fchs 
    fxch st(1)
    fstp dword ptr [edi + esi + 0x38]
    fld dword ptr [FxParticleConstant008fcc50]
    fld dword ptr [edx + 0x18]
    fmul st(0), st(2)
    fadd st(0), st(1)
    fmulp st(4), st(0)
    fxch st(3)
    fstp dword ptr [edi + esi + 0x3c]
    fld dword ptr [esp + 0x28]
    fsub st(0), st(2)
    fst dword ptr [edi + esi + 0x14]
    fld dword ptr [edx + 0x14]
    fmul st(0), st(2)
    fadd st(0), st(4)
    mov edx, dword ptr [edi + esi + 0x44]
    fld dword ptr [edi + esi + 0x2c]
    fmul st(0), st(1)
    fst dword ptr [edi + esi + 0x2c]
    fmul st(0), st(4)
    fld dword ptr [edi + esi + 0x30]
    fmul st(0), st(2)
    fst dword ptr [edi + esi + 0x30]
    fld dword ptr [edi + esi + 0x34]
    fmulp st(3), st(0)
    fxch st(2)
    fst dword ptr [edi + esi + 0x34]
    fld dword ptr [edx + 0x10]
    fmulp st(5), st(0)
    fxch st(4)
    faddp st(2), st(0)
    fxch st(1)
    fst dword ptr [edi + esi + 0x30]
    fmul st(0), st(4)
    fxch st(4)
    fmulp st(3), st(0)
    fadd dword ptr [edi + esi + 0x48]
    mov edx, dword ptr [edi + esi + 0x44]
    fstp dword ptr [edi + esi + 0x48]
    fxch st(2)
    fadd dword ptr [edi + esi + 0x4c]
    fstp dword ptr [edi + esi + 0x4c]
    fadd dword ptr [edi + esi + 0x50]
    fstp dword ptr [edi + esi + 0x50]
    mov ecx, dword ptr [edx + 0x3c]
    fdiv dword ptr [edx + 0xc]
    fsubp st(1), st(0)
    mov edx, dword ptr [ecx]
    fst dword ptr [esp + 0x28]
    push edi
    fstp dword ptr [esp]
    call dword ptr [edx]
    fstp dword ptr [edi + esi + 0xc]
    mov edx, dword ptr [edi + esi + 0x44]
    mov ecx, dword ptr [edx + 0x38]
    mov edx, dword ptr [ecx]
    push edi
    fld dword ptr [esp + 0x2c]
    fstp dword ptr [esp]
    call dword ptr [edx]
    movzx edx, byte ptr [edi + esi + 0x40]
    mov dword ptr [esp], edx
    fild dword ptr [esp]
    fmulp st(1), st(0)
    fnstcw word ptr [esp + 8]
    movzx eax, word ptr [esp + 8]
    or eax, 0xc00
    mov dword ptr [esp + 0x10], eax
    fldcw word ptr [esp + 0x10]
    fistp dword ptr [esp + 0x18]
    fldcw word ptr [esp + 8]
    mov ecx, dword ptr [esp + 0x18]
    mov edx, dword ptr [edi + esi + 0x10]
    and edx, 0xffffff
    shl ecx, 0x18
    or edx, ecx
    mov dword ptr [edi + esi + 0x10], edx
    mov edx, dword ptr [edi + esi + 0x48]
    mov dword ptr [edi + esi], edx
    mov edx, dword ptr [edi + esi + 0x50]
    mov dword ptr [edi + esi + 8], edx
    fld dword ptr [edi + esi + 0xc]
    fmul dword ptr [FxParticleConstant008fcc54]
    fadd dword ptr [edi + esi + 0x4c]
    fstp dword ptr [edi + esi + 4]
    mov edx, dword ptr [ebx + 0x98]
fxParticle_0057761f:
    add esi, 0x54
    inc ebp
    cmp ebp, edx
    jl fxParticle_0057749c
    mov edi, dword ptr [esp + 0x24]
    mov ebp, dword ptr [esp + 0x20]
fxParticle_00577633:
    add esp, 0x2c
    pop ebx
    pop esi
    ret 4
fxParticle_0057763b:
    mov edi, dword ptr [esp + 0x24]
    mov ebp, dword ptr [esp + 0x20]
    mov dword ptr [ebx + 0x9c], 0
    add esp, 0x2c
    pop ebx
    pop esi
    ret 4
}}
__declspec(naked) void FxParticleNative00577658(){__asm {
    cmp dword ptr [ecx + 0x9c], 0
    je fxParticle_0057768b
    mov edx, dword ptr [ecx + 0xa8]
    test edx, edx
    je fxParticle_0057768b
    cmp dword ptr [ecx + 0x90], 0
    je fxParticle_0057768b
    mov eax, dword ptr [edx]
    push 0x3d
    push 0x54
    push dword ptr [ecx + 0x98]
    push dword ptr [ecx + 0x94]
    mov ecx, edx
    call dword ptr [eax + 0x28]
fxParticle_0057768b:
    ret 
}}
__declspec(naked) void FxParticleNative0057768c(){__asm {
    push edi
    push esi
    push ebx
    sub esp, 0x4c
    mov ebx, ecx
    cmp dword ptr [ebx + 0x9c], 0
    je fxParticle_00577865
    cmp dword ptr [ebx + 0xa8], 0
    je fxParticle_00577865
    cmp dword ptr [ebx + 0x90], 0
    je fxParticle_00577865
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x932ad4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    lea eax, [esp + 0x1c]
    push eax
    call dword ptr [edx + 0x14]
    fld dword ptr [esp + 0x34]
    fstp dword ptr [esp]
    fld dword ptr [esp + 0x3c]
    fchs 
    fstp dword ptr [esp + 4]
    push dword ptr [esp + 0x38]
    call NativeGameAcosFloat
    pop ecx
    fchs 
    fld dword ptr [FxParticleConstant008fcc5c]
    fld dword ptr [esp]
    _emit 0xd8
    _emit 0xc8 //exact native FMUL ST(0),ST(0); MSVC mnemonic selects DC C8
    fadd st(0), st(1)
    fld dword ptr [esp + 4]
    _emit 0xd8
    _emit 0xc8 //exact native FMUL ST(0),ST(0); MSVC mnemonic selects DC C8
    faddp st(1), st(0)
    fsqrt 
    fcom st(1)
    fnstsw ax
    sahf 
    je fxParticle_00577874
    fld dword ptr [esp + 4]
    fdiv st(0), st(1)
    fstp dword ptr [esp + 4]
    fld st(1)
    fdiv st(0), st(1)
    fld dword ptr [esp]
    fdivrp st(2), st(0)
    fxch st(1)
    fstp dword ptr [esp]
fxParticle_00577722:
    fld dword ptr [FxParticleConstant008fcc60]
    fmul st(3), st(0)
    xor edi, edi
    fxch st(3)
    fsincos 
    fxch st(1)
    fmul st(2), st(0)
    xor esi, esi
    fld dword ptr [esp + 4]
    fmul st(0), st(1)
    mov ecx, dword ptr [ebx + 0x98]
    fstp dword ptr [esp + 4]
    test ecx, ecx
    fld dword ptr [esp]
    fmulp st(1), st(0)
    fstp dword ptr [esp]
    jle fxParticle_00577894
    lea eax, [edi + edi]
    add eax, eax
    sub eax, edi
    add eax, eax
    add eax, eax
    lea edx, [eax + eax]
    add edx, edx
    add edx, edx
    sub edx, eax
    mov dword ptr [esp + 8], ebp
    fxch st(1)
    fstp dword ptr [esp + 0xc]
    fstp dword ptr [esp + 0x10]
    fstp st(1)
fxParticle_0057777a:
    mov ebp, dword ptr [ebx + 0x94]
    fcom dword ptr [edx + ebp + 0x14]
    fnstsw ax
    sahf 
    ja fxParticle_00577837
    inc esi
    fld dword ptr [edx + ebp + 0x38]
    fmul dword ptr [FxParticleConstant008fcc60]
    fsincos 
    fld dword ptr [esp + 0x10]
    fmul st(0), st(3)
    fld dword ptr [esp + 0xc]
    fld st(0)
    fmul st(0), st(5)
    faddp st(2), st(0)
    fxch st(1)
    fst dword ptr [esp + 0x14]
    fxch st(1)
    fmul st(0), st(2)
    fld dword ptr [esp + 4]
    fld st(0)
    fmul st(0), st(4)
    faddp st(3), st(0)
    fld dword ptr [esp]
    fld st(0)
    fchs 
    fmul st(0), st(6)
    faddp st(4), st(0)
    fld st(0)
    fmul st(0), st(7)
    fxch st(4)
    fstp dword ptr [esp + 0x18]
    fld st(1)
    fmulp st(7), st(0)
    fxch st(3)
    faddp st(6), st(0)
    fxch st(1)
    fadd st(0), st(5)
    fld dword ptr [esp + 0x10]
    fld st(0)
    fmul st(0), st(6)
    faddp st(2), st(0)
    fxch st(3)
    fmul st(0), st(4)
    fld dword ptr [esp + 0x14]
    faddp st(1), st(0)
    fxch st(2)
    fmul st(0), st(5)
    faddp st(2), st(0)
    fxch st(2)
    fmulp st(3), st(0)
    fxch st(2)
    faddp st(4), st(0)
    fld dword ptr [esp + 0xc]
    fchs 
    fmulp st(3), st(0)
    fxch st(2)
    faddp st(3), st(0)
    fld dword ptr [esp + 0x18]
    fstp dword ptr [edx + ebp + 0x18]
    fxch st(1)
    fstp dword ptr [edx + ebp + 0x1c]
    fstp dword ptr [edx + ebp + 0x20]
    fstp dword ptr [edx + ebp + 0x24]
    cmp esi, dword ptr [ebx + 0x9c]
    fld dword ptr [FxParticleConstant008fcc5c]
    jge fxParticle_0057786c
    mov ecx, dword ptr [ebx + 0x98]
fxParticle_00577837:
    add edx, 0x54
    inc edi
    cmp edi, ecx
    jl fxParticle_0057777a
    fstp st(0)
    mov ebp, dword ptr [esp + 8]
fxParticle_00577849:
    mov ecx, dword ptr [ebx + 0xa8]
    mov edx, dword ptr [ecx]
    mov eax, 1
    push eax
    push eax
    push 0
    push dword ptr [ebx + 0x90]
    push 0x3d
    call dword ptr [edx + 0x2c]
fxParticle_00577865:
    add esp, 0x4c
    pop ebx
    pop esi
    pop edi
    ret 
fxParticle_0057786c:
    fstp st(0)
    mov ebp, dword ptr [esp + 8]
    jmp fxParticle_00577849
fxParticle_00577874:
    fstp st(0)
    fld dword ptr [FxParticleConstant008fcc5c]
    fstp dword ptr [esp + 4]
    fld dword ptr [FxParticleConstant008fcc5c]
    fld dword ptr [FxParticleConstant008fcc5c]
    fstp dword ptr [esp]
    jmp fxParticle_00577722
fxParticle_00577894:
    fstp st(2)
    fstp st(0)
    fstp st(0)
    fstp st(0)
    jmp fxParticle_00577849
}}
__declspec(naked) void FxParticleNative005778a0(){__asm {
    push edi
    push esi
    push ebp
    push ebx
    sub esp, 0x6c
    mov ebp, ecx
    mov ebx, dword ptr [esp + 0x80]
    cmp ebx, dword ptr [ebp + 0xa0]
    je fxParticle_00577c7e
    cmp ebx, dword ptr [ebp + 0xa4]
    je fxParticle_005778ce
fxParticle_005778c4:
    add esp, 0x6c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_005778ce:
    mov edx, dword ptr [ebx]
    lea eax, [esp + 0x1c]
    mov ecx, ebx
    push eax
    push 2
    call dword ptr [edx + 0x18]
    mov esi, dword ptr [esp + 0x1c]
    mov edi, dword ptr [ebp + 0x98]
    cmp esi, edi
    je fxParticle_00577ad0
    test esi, esi
    jle fxParticle_00577928
    lea eax, [esi + esi]
    add eax, eax
    sub eax, esi
    add eax, eax
    add eax, eax
    lea edx, [eax + eax]
    add edx, edx
    add edx, edx
    sub edx, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b6a30
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edi, dword ptr [ecx]
    push edx
    call dword ptr [edi + 0x10]
    mov dword ptr [esp + 0x54], eax
    test eax, eax
    jne fxParticle_00577920
    xor eax, eax
    mov dword ptr [esp + 0x54], eax
fxParticle_00577920:
    mov edi, dword ptr [ebp + 0x98]
    jmp fxParticle_0057792e
fxParticle_00577928:
    xor eax, eax
    mov dword ptr [esp + 0x54], eax
fxParticle_0057792e:
    mov edx, esi
    cmp edi, esi
    jge fxParticle_00577936
    mov edx, edi
fxParticle_00577936:
    xor eax, eax
    test edx, edx
    jle fxParticle_00577a1c
    lea edi, [eax + eax]
    add edi, edi
    sub edi, eax
    add edi, edi
    add edi, edi
    lea ecx, [edi + edi]
    add ecx, ecx
    add ecx, ecx
    sub ecx, edi
    mov dword ptr [esp + 0x50], ecx
    lea edi, [eax + eax]
    add edi, edi
    sub edi, eax
    add edi, edi
    add edi, edi
    lea ecx, [edi + edi]
    add ecx, ecx
    add ecx, ecx
    sub ecx, edi
    add ecx, dword ptr [esp + 0x54]
    mov dword ptr [esp + 0x48], ecx
    mov ebx, ecx
    mov dword ptr [esp + 0x64], esi
    mov esi, dword ptr [esp + 0x50]
fxParticle_0057797e:
    mov ecx, esi
    add ecx, dword ptr [ebp + 0x94]
    mov edi, dword ptr [ecx]
    mov dword ptr [ebx], edi
    mov edi, dword ptr [ecx + 4]
    mov dword ptr [ebx + 4], edi
    mov edi, dword ptr [ecx + 8]
    mov dword ptr [ebx + 8], edi
    mov edi, dword ptr [ecx + 0xc]
    mov dword ptr [ebx + 0xc], edi
    mov edi, dword ptr [ecx + 0x10]
    mov dword ptr [ebx + 0x10], edi
    mov edi, dword ptr [ecx + 0x14]
    mov dword ptr [ebx + 0x14], edi
    mov edi, dword ptr [ecx + 0x18]
    mov dword ptr [ebx + 0x18], edi
    mov edi, dword ptr [ecx + 0x1c]
    mov dword ptr [ebx + 0x1c], edi
    mov edi, dword ptr [ecx + 0x20]
    mov dword ptr [ebx + 0x20], edi
    mov edi, dword ptr [ecx + 0x24]
    mov dword ptr [ebx + 0x24], edi
    mov edi, dword ptr [ecx + 0x28]
    mov dword ptr [ebx + 0x28], edi
    mov edi, dword ptr [ecx + 0x2c]
    mov dword ptr [ebx + 0x2c], edi
    mov edi, dword ptr [ecx + 0x30]
    mov dword ptr [ebx + 0x30], edi
    mov edi, dword ptr [ecx + 0x34]
    mov dword ptr [ebx + 0x34], edi
    mov edi, dword ptr [ecx + 0x38]
    mov dword ptr [ebx + 0x38], edi
    mov edi, dword ptr [ecx + 0x3c]
    mov dword ptr [ebx + 0x3c], edi
    mov edi, dword ptr [ecx + 0x40]
    mov dword ptr [ebx + 0x40], edi
    mov edi, dword ptr [ecx + 0x44]
    mov dword ptr [ebx + 0x44], edi
    mov edi, dword ptr [ecx + 0x48]
    mov dword ptr [ebx + 0x48], edi
    mov edi, dword ptr [ecx + 0x4c]
    mov ecx, dword ptr [ecx + 0x50]
    mov dword ptr [ebx + 0x4c], edi
    mov dword ptr [ebx + 0x50], ecx
    add esi, 0x54
    add ebx, 0x54
    inc eax
    cmp eax, edx
    jl fxParticle_0057797e
    mov esi, dword ptr [esp + 0x64]
    mov ebx, dword ptr [esp + 0x80]
fxParticle_00577a1c:
    cmp edx, esi
    jge fxParticle_00577aaf
    mov eax, esi
    sub eax, edx
    cmp eax, 6
    jl fxParticle_00577a86
    lea eax, [esi - 6]
    lea edi, [edx + edx]
    add edi, edi
    mov dword ptr [esp + 0x50], eax
    sub edi, edx
    add edi, edi
    add edi, edi
    lea eax, [edi + edi]
    add eax, eax
    add eax, eax
    sub eax, edi
    mov ecx, dword ptr [esp + 0x50]
    mov dword ptr [esp + 0x3c], ebp
    mov ebp, 0xbf800000
    mov edi, dword ptr [esp + 0x54]
fxParticle_00577a59:
    mov dword ptr [eax + edi + 0x14], ebp
    add edx, 5
    mov dword ptr [eax + edi + 0x68], ebp
    mov dword ptr [eax + edi + 0xbc], ebp
    mov dword ptr [eax + edi + 0x110], ebp
    mov dword ptr [eax + edi + 0x164], ebp
    add eax, 0x1a4
    cmp edx, ecx
    jle fxParticle_00577a59
    mov ebp, dword ptr [esp + 0x3c]
fxParticle_00577a86:
    lea edi, [edx + edx]
    add edi, edi
    sub edi, edx
    add edi, edi
    add edi, edi
    lea eax, [edi + edi]
    add eax, eax
    add eax, eax
    sub eax, edi
    mov edi, 0xbf800000
    mov ecx, dword ptr [esp + 0x54]
fxParticle_00577aa3:
    mov dword ptr [eax + ecx + 0x14], edi
    add eax, 0x54
    inc edx
    cmp edx, esi
    jl fxParticle_00577aa3
fxParticle_00577aaf:
    mov ecx, dword ptr [ebp + 0x94]
    test ecx, ecx
    je fxParticle_00577ac0
    je fxParticle_00577ac0
    call FxParticleReleaseAny
fxParticle_00577ac0:
    mov eax, dword ptr [esp + 0x54]
    mov dword ptr [ebp + 0x94], eax
    mov dword ptr [ebp + 0x98], esi
fxParticle_00577ad0:
    mov eax, dword ptr [ebx]
    mov ecx, ebx
    push 5
    call dword ptr [eax + 0x2c]
    mov dword ptr [ebp + 0xa8], eax
    mov eax, dword ptr [ebx]
    mov ecx, ebx
    push 3
    call dword ptr [eax + 0x2c]
    mov dword ptr [ebp + 0x90], eax
    mov edx, dword ptr [ebx]
    lea eax, [ebp + 0xbc]
    push eax
    mov ecx, ebx
    push 0xe
    call dword ptr [edx + 0x18]
    mov eax, dword ptr [ebp + 0xbc]
    cmp eax, dword ptr [ebp + 0x3c]
    je fxParticle_00577bb1
    mov dword ptr [ebp + 0x3c], eax
    mov ecx, dword ptr [ebp + 0x18]
    test ecx, ecx
    je fxParticle_00577b1f
    call FxParticleReleaseAny
    mov eax, dword ptr [ebp + 0x3c]
fxParticle_00577b1f:
    mov dword ptr [ebp + 0x18], 0
    test eax, eax
    je fxParticle_00577bb1
    add eax, eax
    add eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b6a38
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push eax
    call dword ptr [edx + 0x10]
    mov ebx, eax
    mov dword ptr [ebp + 0x18], ebx
    xor ecx, ecx
    cmp dword ptr [ebp + 0x3c], 0
    jle fxParticle_00577bb1
    fld dword ptr [FxParticleConstant008fcc64]
    jmp fxParticle_00577b56
fxParticle_00577b53:
    mov ebx, dword ptr [ebp + 0x18]
fxParticle_00577b56:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    imul esi, dword ptr [eax], 0x41c64e6d
    pop eax
    add esi, 0x3039
    mov eax, 0x51eb851f
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], esi
    pop eax
    shr esi, 0x10
    and esi, 0x7fff
    imul esi
    sar edx, 5
    mov edi, esi
    sar edi, 0x1f
    sub edx, edi
    lea edi, [edx + edx]
    add edi, edi
    sub edi, edx
    lea edx, [edx + edi*8]
    add edx, edx
    add edx, edx
    sub esi, edx
    mov dword ptr [esp + 0x2c], esi
    fild dword ptr [esp + 0x2c]
    fdiv st(0), st(1)
    fmul dword ptr [ebp + 0x30]
    fstp dword ptr [ebx + ecx*4]
    inc ecx
    cmp ecx, dword ptr [ebp + 0x3c]
    jl fxParticle_00577b53
    jmp fxParticle_00577c6b
fxParticle_00577bb1:
    mov eax, dword ptr [ebp + 0x7c]
    cmp eax, 1
    je fxParticle_005778c4
    mov eax, 1
    mov ecx, dword ptr [ebp + 0x58]
    test ecx, ecx
    mov dword ptr [ebp + 0x7c], 1
    je fxParticle_00577bd8
    call FxParticleReleaseAny
    mov eax, dword ptr [ebp + 0x7c]
fxParticle_00577bd8:
    mov dword ptr [ebp + 0x58], 0
    test eax, eax
    je fxParticle_005778c4
    add eax, eax
    add eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b6a38
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push eax
    call dword ptr [edx + 0x10]
    mov ebx, eax
    mov dword ptr [ebp + 0x58], ebx
    xor ecx, ecx
    cmp dword ptr [ebp + 0x7c], 0
    jle fxParticle_005778c4
    fld dword ptr [FxParticleConstant008fcc64]
    jmp fxParticle_00577c13
fxParticle_00577c10:
    mov ebx, dword ptr [ebp + 0x58]
fxParticle_00577c13:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    imul esi, dword ptr [eax], 0x41c64e6d
    pop eax
    add esi, 0x3039
    mov eax, 0x51eb851f
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], esi
    pop eax
    shr esi, 0x10
    and esi, 0x7fff
    imul esi
    sar edx, 5
    mov edi, esi
    sar edi, 0x1f
    sub edx, edi
    lea edi, [edx + edx]
    add edi, edi
    sub edi, edx
    lea edx, [edx + edi*8]
    add edx, edx
    add edx, edx
    sub esi, edx
    mov dword ptr [esp + 0x34], esi
    fild dword ptr [esp + 0x34]
    fdiv st(0), st(1)
    fmul dword ptr [ebp + 0x70]
    fstp dword ptr [ebx + ecx*4]
    inc ecx
    cmp ecx, dword ptr [ebp + 0x7c]
    jl fxParticle_00577c10
    jmp fxParticle_00577c72
fxParticle_00577c6b:
    fstp st(0)
    jmp fxParticle_00577bb1
fxParticle_00577c72:
    fstp st(0)
    add esp, 0x6c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_00577c7e:
    cmp dword ptr [ebp + 0xbc], 0
    jne fxParticle_00577c91
    add esp, 0x6c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_00577c91:
    mov dword ptr [esp + 0x28], 0xffffffff
    mov edx, dword ptr [ebx]
    lea eax, [esp + 0x28]
    push eax
    mov ecx, ebx
    push 0x64696863
    call dword ptr [edx + 0x18]
    mov eax, dword ptr [esp + 0x28]
    cmp eax, dword ptr [ebp + 0xbc]
    jl fxParticle_00577cc0
    add esp, 0x6c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_00577cc0:
    mov edx, dword ptr [ebx]
    lea eax, [esp + 0x20]
    mov ecx, ebx
    push eax
    push 0x74736464
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebx]
    lea eax, [esp + 0x24]
    mov ecx, ebx
    push eax
    push 0x20776f70
    call dword ptr [edx + 0x1c]
    fld dword ptr [esp + 0x24]
    fld dword ptr [FxParticleConstant008fcc68]
    fcom st(1)
    fnstsw ax
    sahf 
    je fxParticle_0057870d
    fcomp dword ptr [esp + 0x20]
    fnstsw ax
    sahf 
    je fxParticle_0057871b
    fld dword ptr [ebp + 0x30]
    fdiv st(0), st(1)
    mov edx, dword ptr [ebx]
    fstp dword ptr [esp + 0x68]
    lea eax, [esp + 0xc]
    mov ecx, ebx
    fld dword ptr [ebp + 0x70]
    fdivrp st(1), st(0)
    fstp dword ptr [esp + 0x4c]
    push eax
    push 0x20736f70
    call dword ptr [edx + 0x24]
    mov edx, dword ptr [ebx]
    lea eax, [esp]
    mov ecx, ebx
    push eax
    push 0x206d726e
    call dword ptr [edx + 0x24]
    mov edx, dword ptr [ebx]
    lea eax, [esp + 0x18]
    mov ecx, ebx
    push eax
    push 0x206c6f63
    call dword ptr [edx + 0x34]
    lea edi, [ebp + 0x10]
    mov edx, dword ptr [esp + 0x28]
    mov ebx, dword ptr [ebp + 0x3c]
    fld dword ptr [esp + 0x20]
    cmp edx, ebx
    jge fxParticle_00577d71
    test edx, edx
    jl fxParticle_005786e7
    mov eax, dword ptr [ebp + 0x18]
    fld dword ptr [eax + edx*4]
    faddp st(1), st(0)
    fstp dword ptr [eax + edx*4]
    fld dword ptr [esp + 0x20]
fxParticle_00577d71:
    lea ebx, [ebp + 0x50]
    cmp dword ptr [ebp + 0x7c], 0
    jle fxParticle_00577d81
    mov eax, dword ptr [ebp + 0x58]
    fadd dword ptr [eax]
    fst dword ptr [eax]
fxParticle_00577d81:
    fstp st(0)
    mov edx, dword ptr [esp + 0x28]
    test edx, edx
    jl fxParticle_0057821f
    cmp edx, dword ptr [ebp + 0x3c]
    jl fxParticle_00577d9c
    fld dword ptr [FxParticleConstant008fcc68]
    jmp fxParticle_00577da2
fxParticle_00577d9c:
    mov eax, dword ptr [ebp + 0x18]
    fld dword ptr [eax + edx*4]
fxParticle_00577da2:
    fcomp dword ptr [esp + 0x68]
    fnstsw ax
    sahf 
    jb fxParticle_00577fd3
    mov esi, dword ptr [esp + 0xc]
    mov eax, dword ptr [esp + 0x10]
    mov edx, dword ptr [esp + 0x14]
    mov dword ptr [esp + 0x48], esi
    mov ecx, dword ptr [ebp + 0x4c]
    mov dword ptr [esp + 0x50], eax
    mov eax, dword ptr [esp + 0x18]
    mov dword ptr [esp + 0x54], edx
    fld dword ptr [esp]
    fstp dword ptr [esp + 0x58]
    fld dword ptr [esp + 4]
    fstp dword ptr [esp + 0x5c]
    fld dword ptr [esp + 8]
    fstp dword ptr [esp + 0x60]
    mov dword ptr [esp + 0x64], eax
    mov eax, dword ptr [ecx]
    push 0
    call dword ptr [eax]
    xor eax, eax
    mov esi, dword ptr [ebp + 0x98]
    test esi, esi
    jle fxParticle_00578727
    mov ecx, dword ptr [ebp + 0x94]
    fld dword ptr [FxParticleConstant008fcc68]
    mov dword ptr [esp + 0x3c], ebp
    mov ebp, eax
fxParticle_00577e11:
    lea eax, [ebp + ebp]
    add eax, eax
    sub eax, ebp
    add eax, eax
    add eax, eax
    lea edx, [eax + eax]
    add edx, edx
    add edx, edx
    sub edx, eax
    fcom dword ptr [edx + ecx + 0x14]
    fnstsw ax
    sahf 
    ja fxParticle_00577e41
    inc ebp
    cmp ebp, esi
    jl fxParticle_00577e11
    fstp st(0)
    fstp st(0)
    mov ebp, dword ptr [esp + 0x3c]
    jmp fxParticle_00577fc0
fxParticle_00577e41:
    fstp st(0)
    mov ebp, dword ptr [esp + 0x3c]
    mov dword ptr [edx + ecx + 0x44], edi
    mov eax, dword ptr [ebp + 0x40]
    mov dword ptr [edx + ecx + 0x28], eax
    mov eax, dword ptr [ebp + 0x1c]
    mov dword ptr [edx + ecx + 0x14], eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    imul eax, dword ptr [ecx], 0x41c64e6d
    pop ecx
    add eax, 0x3039
    imul eax, eax, 0x41c64e6d
    add eax, 0x3039
    imul edi, eax, 0x41c64e6d
    add edi, 0x3039
    mov eax, dword ptr [esp + 0x48]
    imul esi, edi, 0x41c64e6d
    add esi, 0x3039
    mov dword ptr [edx + ecx + 0x48], eax
    mov eax, dword ptr [esp + 0x50]
    mov dword ptr [edx + ecx + 0x4c], eax
    mov eax, dword ptr [esp + 0x54]
    mov dword ptr [edx + ecx + 0x50], eax
    mov eax, esi
    shr eax, 0x10
    fstp dword ptr [edx + ecx + 0xc]
    and eax, 0x7fff
    lea eax, [eax + eax - 0x8000]
    fld dword ptr [ebp + 0x34]
    imul esi, esi, 0x41c64e6d
    add esi, 0x3039
    mov dword ptr [esp + 0x34], eax
    mov eax, esi
    shr eax, 0x10
    fild dword ptr [esp + 0x34]
    and eax, 0x7fff
    lea eax, [eax + eax - 0x8000]
    fmul dword ptr [FxParticleConstant008fcc6c]
    imul esi, esi, 0x41c64e6d
    add esi, 0x3039
    mov dword ptr [esp + 0x34], eax
    mov eax, esi
    shr eax, 0x10
    fild dword ptr [esp + 0x34]
    and eax, 0x7fff
    lea eax, [eax + eax - 0x8000]
    fmul dword ptr [FxParticleConstant008fcc6c]
    imul esi, esi, 0x41c64e6d
    add esi, 0x3039
    mov dword ptr [esp + 0x34], eax
    mov eax, dword ptr [esp + 0x64]
    fild dword ptr [esp + 0x34]
    fmul dword ptr [FxParticleConstant008fcc6c]
    fxch st(2)
    fmul dword ptr [ebp + 0x2c]
    fld dword ptr [esp + 0x58]
    fmul st(0), st(4)
    faddp st(1), st(0)
    fxch st(1)
    fmul dword ptr [ebp + 0x2c]
    fld dword ptr [esp + 0x5c]
    fmul st(0), st(4)
    faddp st(1), st(0)
    fxch st(2)
    fmul dword ptr [ebp + 0x2c]
    fld dword ptr [esp + 0x60]
    fmulp st(4), st(0)
    faddp st(3), st(0)
    fstp dword ptr [edx + ecx + 0x2c]
    fstp dword ptr [edx + ecx + 0x30]
    fstp dword ptr [edx + ecx + 0x34]
    mov dword ptr [edx + ecx + 0x10], eax
    shr eax, 0x18
    mov byte ptr [edx + ecx + 0x40], al
    mov eax, esi
    shr eax, 0x10
    and eax, 0x7fff
    mov dword ptr [esp + 0x34], eax
    imul eax, esi, 0x41c64e6d
    add eax, 0x3039
    fild dword ptr [esp + 0x34]
    fmul dword ptr [FxParticleConstant008fcc6c]
    fmul dword ptr [FxParticleConstant008fcc70]
    fstp dword ptr [edx + ecx + 0x38]
    fld dword ptr [ebp + 0x38]
    mov edi, dword ptr [ebp + 0x38]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    shr eax, 0x10
    test al, 1
    je fxParticle_00577fb4
    fchs 
    fstp dword ptr [edx + ecx + 0x3c]
    jmp fxParticle_00577fba
fxParticle_00577fb4:
    fstp st(0)
    mov dword ptr [edx + ecx + 0x3c], edi
fxParticle_00577fba:
    inc dword ptr [ebp + 0x9c]
fxParticle_00577fc0:
    mov edx, dword ptr [esp + 0x28]
    cmp edx, dword ptr [ebp + 0x3c]
    jge fxParticle_00577fd3
    mov eax, dword ptr [ebp + 0x18]
    mov dword ptr [eax + edx*4], 0
fxParticle_00577fd3:
    cmp dword ptr [ebp + 0x7c], 0
    jg fxParticle_00577fe1
    fld dword ptr [FxParticleConstant008fcc68]
    jmp fxParticle_00577fe6
fxParticle_00577fe1:
    mov eax, dword ptr [ebp + 0x58]
    fld dword ptr [eax]
fxParticle_00577fe6:
    fcomp dword ptr [esp + 0x4c]
    fnstsw ax
    sahf 
    jb fxParticle_005778c4
    mov esi, dword ptr [esp + 0xc]
    mov edi, dword ptr [esp + 0x14]
    mov eax, dword ptr [esp + 0x18]
    mov dword ptr [esp + 0x50], esi
    mov esi, dword ptr [esp + 0x10]
    mov ecx, dword ptr [ebp + 0x8c]
    mov dword ptr [esp + 0x54], edi
    mov edx, dword ptr [ecx]
    fld dword ptr [esp]
    fstp dword ptr [esp + 0x5c]
    fld dword ptr [esp + 4]
    fstp dword ptr [esp + 0x58]
    fld dword ptr [esp + 8]
    fstp dword ptr [esp + 0x60]
    mov dword ptr [esp + 0x64], eax
    push 0
    call dword ptr [edx]
    xor eax, eax
    mov edx, dword ptr [ebp + 0x98]
    test edx, edx
    jle fxParticle_0057872e
    mov edi, dword ptr [ebp + 0x94]
    fld dword ptr [FxParticleConstant008fcc68]
    mov dword ptr [esp + 0x3c], ebp
    mov ebp, eax
fxParticle_00578054:
    lea eax, [ebp + ebp]
    add eax, eax
    sub eax, ebp
    add eax, eax
    add eax, eax
    lea ecx, [eax + eax]
    add ecx, ecx
    add ecx, ecx
    sub ecx, eax
    fcom dword ptr [ecx + edi + 0x14]
    fnstsw ax
    sahf 
    ja fxParticle_00578084
    inc ebp
    cmp ebp, edx
    jl fxParticle_00578054
    fstp st(0)
    fstp st(0)
    mov ebp, dword ptr [esp + 0x3c]
    jmp fxParticle_00578202
fxParticle_00578084:
    fstp st(0)
    mov ebp, dword ptr [esp + 0x3c]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    imul eax, dword ptr [ecx], 0x41c64e6d
    pop ecx
    add eax, 0x3039
    mov dword ptr [ecx + edi + 0x44], ebx
    mov edx, dword ptr [ebp + 0x80]
    imul eax, eax, 0x41c64e6d
    mov dword ptr [ecx + edi + 0x28], edx
    mov ebx, dword ptr [ebp + 0x5c]
    add eax, 0x3039
    mov dword ptr [ecx + edi + 0x14], ebx
    imul edx, eax, 0x41c64e6d
    add edx, 0x3039
    mov eax, dword ptr [esp + 0x50]
    imul edx, edx, 0x41c64e6d
    add edx, 0x3039
    mov dword ptr [ecx + edi + 0x48], eax
    mov eax, edx
    shr eax, 0x10
    mov dword ptr [ecx + edi + 0x4c], esi
    mov esi, dword ptr [esp + 0x54]
    and eax, 0x7fff
    mov dword ptr [ecx + edi + 0x50], esi
    lea eax, [eax + eax - 0x8000]
    imul edx, edx, 0x41c64e6d
    fstp dword ptr [ecx + edi + 0xc]
    add edx, 0x3039
    fld dword ptr [ebp + 0x74]
    mov dword ptr [esp + 0x34], eax
    fild dword ptr [esp + 0x34]
    mov eax, edx
    shr eax, 0x10
    fmul dword ptr [FxParticleConstant008fcc6c]
    and eax, 0x7fff
    lea eax, [eax + eax - 0x8000]
    mov dword ptr [esp + 0x34], eax
    imul edx, edx, 0x41c64e6d
    add edx, 0x3039
    fild dword ptr [esp + 0x34]
    mov eax, edx
    shr eax, 0x10
    fmul dword ptr [FxParticleConstant008fcc6c]
    and eax, 0x7fff
    lea eax, [eax + eax - 0x8000]
    mov dword ptr [esp + 0x34], eax
    mov eax, dword ptr [esp + 0x64]
    imul edx, edx, 0x41c64e6d
    fild dword ptr [esp + 0x34]
    add edx, 0x3039
    fmul dword ptr [FxParticleConstant008fcc6c]
    fxch st(2)
    fmul dword ptr [ebp + 0x6c]
    fld dword ptr [esp + 0x5c]
    fmul st(0), st(4)
    faddp st(1), st(0)
    fxch st(1)
    fmul dword ptr [ebp + 0x6c]
    fld dword ptr [esp + 0x58]
    fmul st(0), st(4)
    faddp st(1), st(0)
    fxch st(2)
    fmul dword ptr [ebp + 0x6c]
    fld dword ptr [esp + 0x60]
    fmulp st(4), st(0)
    faddp st(3), st(0)
    fstp dword ptr [ecx + edi + 0x2c]
    fstp dword ptr [ecx + edi + 0x30]
    fstp dword ptr [ecx + edi + 0x34]
    mov dword ptr [ecx + edi + 0x10], eax
    shr eax, 0x18
    mov byte ptr [ecx + edi + 0x40], al
    mov eax, edx
    shr eax, 0x10
    and eax, 0x7fff
    mov dword ptr [esp + 0x34], eax
    imul eax, edx, 0x41c64e6d
    add eax, 0x3039
    fild dword ptr [esp + 0x34]
    fmul dword ptr [FxParticleConstant008fcc6c]
    fmul dword ptr [FxParticleConstant008fcc70]
    fstp dword ptr [ecx + edi + 0x38]
    fld dword ptr [ebp + 0x78]
    mov ebx, dword ptr [ebp + 0x78]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    shr eax, 0x10
    test al, 1
    je fxParticle_005781f6
    fchs 
    fstp dword ptr [ecx + edi + 0x3c]
    jmp fxParticle_005781fc
fxParticle_005781f6:
    fstp st(0)
    mov dword ptr [ecx + edi + 0x3c], ebx
fxParticle_005781fc:
    inc dword ptr [ebp + 0x9c]
fxParticle_00578202:
    cmp dword ptr [ebp + 0x7c], 0
    jle fxParticle_005778c4
    mov eax, dword ptr [ebp + 0x58]
    mov dword ptr [eax], 0
    add esp, 0x6c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_0057821f:
    xor esi, esi
    mov edx, dword ptr [ebp + 0xbc]
    test edx, edx
    jle fxParticle_0057849a
    mov dword ptr [esp + 0x44], ebx
    mov dword ptr [esp + 0x40], edi
fxParticle_00578237:
    cmp esi, dword ptr [ebp + 0x3c]
    jl fxParticle_00578244
    fld dword ptr [FxParticleConstant008fcc68]
    jmp fxParticle_0057824a
fxParticle_00578244:
    mov eax, dword ptr [ebp + 0x18]
    fld dword ptr [eax + esi*4]
fxParticle_0057824a:
    fcomp dword ptr [esp + 0x68]
    fnstsw ax
    sahf 
    jb fxParticle_0057848d
    mov ebx, dword ptr [esp + 0xc]
    mov edi, dword ptr [esp + 0x10]
    mov eax, dword ptr [esp + 0x14]
    mov dword ptr [esp + 0x64], edi
    mov edx, dword ptr [esp + 0x18]
    mov ecx, dword ptr [ebp + 0x4c]
    mov dword ptr [esp + 0x54], eax
    mov eax, dword ptr [ecx]
    fld dword ptr [esp]
    fstp dword ptr [esp + 0x60]
    fld dword ptr [esp + 4]
    fstp dword ptr [esp + 0x5c]
    fld dword ptr [esp + 8]
    fstp dword ptr [esp + 0x58]
    mov dword ptr [esp + 0x50], edx
    push 0
    call dword ptr [eax]
    xor eax, eax
    mov edi, dword ptr [ebp + 0x98]
    test edi, edi
    jle fxParticle_00578735
    mov ecx, dword ptr [ebp + 0x94]
    fld dword ptr [FxParticleConstant008fcc68]
    mov dword ptr [esp + 0x48], esi
    mov dword ptr [esp + 0x3c], ebp
    mov ebp, eax
fxParticle_005782b9:
    lea esi, [ebp + ebp]
    add esi, esi
    sub esi, ebp
    add esi, esi
    add esi, esi
    lea edx, [esi + esi]
    add edx, edx
    add edx, edx
    sub edx, esi
    fcom dword ptr [edx + ecx + 0x14]
    fnstsw ax
    sahf 
    ja fxParticle_005782ed
    inc ebp
    cmp ebp, edi
    jl fxParticle_005782b9
    fstp st(0)
    fstp st(0)
    mov esi, dword ptr [esp + 0x48]
    mov ebp, dword ptr [esp + 0x3c]
    jmp fxParticle_00578470
fxParticle_005782ed:
    fstp st(0)
    mov esi, dword ptr [esp + 0x48]
    mov ebp, dword ptr [esp + 0x3c]
    mov eax, dword ptr [esp + 0x40]
    mov dword ptr [edx + ecx + 0x44], eax
    mov eax, dword ptr [ebp + 0x40]
    mov dword ptr [edx + ecx + 0x28], eax
    mov eax, dword ptr [ebp + 0x1c]
    mov dword ptr [edx + ecx + 0x14], eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    imul eax, dword ptr [ecx], 0x41c64e6d
    pop ecx
    add eax, 0x3039
    imul eax, eax, 0x41c64e6d
    add eax, 0x3039
    imul edi, eax, 0x41c64e6d
    add edi, 0x3039
    mov eax, dword ptr [esp + 0x64]
    mov dword ptr [edx + ecx + 0x48], ebx
    imul ebx, edi, 0x41c64e6d
    add ebx, 0x3039
    mov dword ptr [edx + ecx + 0x4c], eax
    mov eax, dword ptr [esp + 0x54]
    mov dword ptr [edx + ecx + 0x50], eax
    mov eax, ebx
    shr eax, 0x10
    fstp dword ptr [edx + ecx + 0xc]
    and eax, 0x7fff
    lea eax, [eax + eax - 0x8000]
    fld dword ptr [ebp + 0x34]
    imul ebx, ebx, 0x41c64e6d
    add ebx, 0x3039
    mov dword ptr [esp + 0x34], eax
    mov eax, ebx
    shr eax, 0x10
    fild dword ptr [esp + 0x34]
    and eax, 0x7fff
    lea eax, [eax + eax - 0x8000]
    fmul dword ptr [FxParticleConstant008fcc6c]
    imul ebx, ebx, 0x41c64e6d
    add ebx, 0x3039
    mov dword ptr [esp + 0x34], eax
    mov eax, ebx
    shr eax, 0x10
    fild dword ptr [esp + 0x34]
    and eax, 0x7fff
    lea eax, [eax + eax - 0x8000]
    fmul dword ptr [FxParticleConstant008fcc6c]
    imul ebx, ebx, 0x41c64e6d
    add ebx, 0x3039
    mov dword ptr [esp + 0x34], eax
    mov eax, dword ptr [esp + 0x50]
    fild dword ptr [esp + 0x34]
    fmul dword ptr [FxParticleConstant008fcc6c]
    fxch st(2)
    fmul dword ptr [ebp + 0x2c]
    fld dword ptr [esp + 0x60]
    fmul st(0), st(4)
    faddp st(1), st(0)
    fxch st(1)
    fmul dword ptr [ebp + 0x2c]
    fld dword ptr [esp + 0x5c]
    fmul st(0), st(4)
    faddp st(1), st(0)
    fxch st(2)
    fmul dword ptr [ebp + 0x2c]
    fld dword ptr [esp + 0x58]
    fmulp st(4), st(0)
    faddp st(3), st(0)
    fstp dword ptr [edx + ecx + 0x2c]
    fstp dword ptr [edx + ecx + 0x30]
    fstp dword ptr [edx + ecx + 0x34]
    mov dword ptr [edx + ecx + 0x10], eax
    shr eax, 0x18
    mov byte ptr [edx + ecx + 0x40], al
    mov eax, ebx
    shr eax, 0x10
    and eax, 0x7fff
    mov dword ptr [esp + 0x34], eax
    imul eax, ebx, 0x41c64e6d
    add eax, 0x3039
    fild dword ptr [esp + 0x34]
    fmul dword ptr [FxParticleConstant008fcc6c]
    fmul dword ptr [FxParticleConstant008fcc70]
    fstp dword ptr [edx + ecx + 0x38]
    fld dword ptr [ebp + 0x38]
    mov edi, dword ptr [ebp + 0x38]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    shr eax, 0x10
    test al, 1
    je fxParticle_00578464
    fchs 
    fstp dword ptr [edx + ecx + 0x3c]
    jmp fxParticle_0057846a
fxParticle_00578464:
    fstp st(0)
    mov dword ptr [edx + ecx + 0x3c], edi
fxParticle_0057846a:
    inc dword ptr [ebp + 0x9c]
fxParticle_00578470:
    cmp esi, dword ptr [ebp + 0x3c]
    jl fxParticle_0057847d
    mov edx, dword ptr [ebp + 0xbc]
    jmp fxParticle_0057848d
fxParticle_0057847d:
    mov eax, dword ptr [ebp + 0x18]
    mov dword ptr [eax + esi*4], 0
    mov edx, dword ptr [ebp + 0xbc]
fxParticle_0057848d:
    inc esi
    cmp esi, edx
    jl fxParticle_00578237
    mov ebx, dword ptr [esp + 0x44]
fxParticle_0057849a:
    cmp dword ptr [ebp + 0x7c], 0
    jg fxParticle_005784a8
    fld dword ptr [FxParticleConstant008fcc68]
    jmp fxParticle_005784ad
fxParticle_005784a8:
    mov eax, dword ptr [ebp + 0x58]
    fld dword ptr [eax]
fxParticle_005784ad:
    fcomp dword ptr [esp + 0x4c]
    fnstsw ax
    sahf 
    jb fxParticle_005778c4
    mov esi, dword ptr [esp + 0xc]
    mov edi, dword ptr [esp + 0x10]
    mov eax, dword ptr [esp + 0x18]
    mov dword ptr [esp + 0x50], esi
    mov esi, dword ptr [esp + 0x14]
    mov ecx, dword ptr [ebp + 0x8c]
    mov dword ptr [esp + 0x54], edi
    mov edx, dword ptr [ecx]
    fld dword ptr [esp]
    fstp dword ptr [esp + 0x58]
    fld dword ptr [esp + 4]
    fstp dword ptr [esp + 0x5c]
    fld dword ptr [esp + 8]
    fstp dword ptr [esp + 0x60]
    mov dword ptr [esp + 0x64], eax
    push 0
    call dword ptr [edx]
    xor eax, eax
    mov edx, dword ptr [ebp + 0x98]
    test edx, edx
    jle fxParticle_0057873c
    mov edi, dword ptr [ebp + 0x94]
    fld dword ptr [FxParticleConstant008fcc68]
    mov dword ptr [esp + 0x3c], ebp
    mov ebp, eax
fxParticle_0057851b:
    lea eax, [ebp + ebp]
    add eax, eax
    sub eax, ebp
    add eax, eax
    add eax, eax
    lea ecx, [eax + eax]
    add ecx, ecx
    add ecx, ecx
    sub ecx, eax
    fcom dword ptr [edi + ecx + 0x14]
    fnstsw ax
    sahf 
    ja fxParticle_0057854b
    inc ebp
    cmp ebp, edx
    jl fxParticle_0057851b
    fstp st(0)
    fstp st(0)
    mov ebp, dword ptr [esp + 0x3c]
    jmp fxParticle_005786ca
fxParticle_0057854b:
    fstp st(0)
    mov ebp, dword ptr [esp + 0x3c]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    imul eax, dword ptr [ecx], 0x41c64e6d
    pop ecx
    add eax, 0x3039
    mov dword ptr [edi + ecx + 0x44], ebx
    mov edx, dword ptr [ebp + 0x80]
    imul eax, eax, 0x41c64e6d
    mov dword ptr [edi + ecx + 0x28], edx
    mov ebx, dword ptr [ebp + 0x5c]
    add eax, 0x3039
    mov dword ptr [edi + ecx + 0x14], ebx
    imul edx, eax, 0x41c64e6d
    add edx, 0x3039
    mov eax, dword ptr [esp + 0x50]
    imul edx, edx, 0x41c64e6d
    add edx, 0x3039
    mov dword ptr [edi + ecx + 0x48], eax
    mov eax, dword ptr [esp + 0x54]
    mov dword ptr [edi + ecx + 0x4c], eax
    mov dword ptr [edi + ecx + 0x50], esi
    fstp dword ptr [edi + ecx + 0xc]
    mov esi, edx
    shr esi, 0x10
    fld dword ptr [ebp + 0x74]
    and esi, 0x7fff
    lea eax, [esi + esi - 0x8000]
    mov dword ptr [esp + 0x34], eax
    imul edx, edx, 0x41c64e6d
    add edx, 0x3039
    fild dword ptr [esp + 0x34]
    mov eax, edx
    shr eax, 0x10
    fmul dword ptr [FxParticleConstant008fcc6c]
    and eax, 0x7fff
    lea eax, [eax + eax - 0x8000]
    mov dword ptr [esp + 0x34], eax
    imul edx, edx, 0x41c64e6d
    add edx, 0x3039
    fild dword ptr [esp + 0x34]
    mov eax, edx
    shr eax, 0x10
    fmul dword ptr [FxParticleConstant008fcc6c]
    and eax, 0x7fff
    lea eax, [eax + eax - 0x8000]
    mov dword ptr [esp + 0x34], eax
    mov eax, dword ptr [esp + 0x64]
    imul edx, edx, 0x41c64e6d
    fild dword ptr [esp + 0x34]
    add edx, 0x3039
    fmul dword ptr [FxParticleConstant008fcc6c]
    fxch st(2)
    fmul dword ptr [ebp + 0x6c]
    fld dword ptr [esp + 0x58]
    fmul st(0), st(4)
    faddp st(1), st(0)
    fxch st(1)
    fmul dword ptr [ebp + 0x6c]
    fld dword ptr [esp + 0x5c]
    fmul st(0), st(4)
    faddp st(1), st(0)
    fxch st(2)
    fmul dword ptr [ebp + 0x6c]
    fld dword ptr [esp + 0x60]
    fmulp st(4), st(0)
    faddp st(3), st(0)
    fstp dword ptr [edi + ecx + 0x2c]
    fstp dword ptr [edi + ecx + 0x30]
    fstp dword ptr [edi + ecx + 0x34]
    mov dword ptr [edi + ecx + 0x10], eax
    shr eax, 0x18
    mov byte ptr [edi + ecx + 0x40], al
    mov eax, edx
    shr eax, 0x10
    and eax, 0x7fff
    mov dword ptr [esp + 0x34], eax
    imul eax, edx, 0x41c64e6d
    add eax, 0x3039
    fild dword ptr [esp + 0x34]
    fmul dword ptr [FxParticleConstant008fcc6c]
    fmul dword ptr [FxParticleConstant008fcc70]
    fstp dword ptr [edi + ecx + 0x38]
    fld dword ptr [ebp + 0x78]
    mov ebx, dword ptr [ebp + 0x78]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    shr eax, 0x10
    test al, 1
    je fxParticle_005786be
    fchs 
    fstp dword ptr [edi + ecx + 0x3c]
    jmp fxParticle_005786c4
fxParticle_005786be:
    fstp st(0)
    mov dword ptr [edi + ecx + 0x3c], ebx
fxParticle_005786c4:
    inc dword ptr [ebp + 0x9c]
fxParticle_005786ca:
    cmp dword ptr [ebp + 0x7c], 0
    jle fxParticle_005778c4
    mov eax, dword ptr [ebp + 0x58]
    mov dword ptr [eax], 0
    add esp, 0x6c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_005786e7:
    xor eax, eax
    test ebx, ebx
    jle fxParticle_00577d71
fxParticle_005786f1:
    mov edx, dword ptr [ebp + 0x18]
    fld dword ptr [edx + eax*4]
    fadd st(0), st(1)
    fstp dword ptr [edx + eax*4]
    inc eax
    cmp eax, dword ptr [ebp + 0x3c]
    jl fxParticle_005786f1
    fstp st(0)
    fld dword ptr [esp + 0x20]
    jmp fxParticle_00577d71
fxParticle_0057870d:
    fstp st(0)
    fstp st(0)
    add esp, 0x6c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_0057871b:
    fstp st(0)
    add esp, 0x6c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_00578727:
    fstp st(0)
    jmp fxParticle_00577fc0
fxParticle_0057872e:
    fstp st(0)
    jmp fxParticle_00578202
fxParticle_00578735:
    fstp st(0)
    jmp fxParticle_00578470
fxParticle_0057873c:
    fstp st(0)
    jmp fxParticle_005786ca
}}
__declspec(naked) void FxParticleNative0057a0f8(){__asm {
    push ebx
    sub esp, 0x3c
    mov ebx, ecx
    mov ecx, dword ptr [ebx + 0x44]
    test ecx, ecx
    je fxParticle_0057a10b
    cmp dword ptr [ebx + 0x38], 0
    jne fxParticle_0057a112
fxParticle_0057a10b:
    add esp, 0x3c
    pop ebx
    ret 4
fxParticle_0057a112:
    fld dword ptr [esp + 0x44]
    fcomp dword ptr [FxParticleConstant008fcc8c]
    fnstsw ax
    sahf 
    je fxParticle_0057a10b
    mov eax, dword ptr [ecx]
    push dword ptr [esp + 0x44]
    call dword ptr [eax + 0x3c]
    fld dword ptr [ebx + 0x18]
    xor edx, edx
    mov ecx, dword ptr [ebx + 0x34]
    fld dword ptr [esp + 0x44]
    fmul st(1), st(0)
    test ecx, ecx
    fld dword ptr [ebx + 0x1c]
    fmul st(0), st(1)
    fld dword ptr [ebx + 0x14]
    fmulp st(2), st(0)
    jle fxParticle_0057a2df
    lea eax, [edx + edx]
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    mov dword ptr [esp + 0x28], esi
    mov esi, edx
    mov dword ptr [esp + 0x24], edi
    mov dword ptr [esp + 0x20], ebp
    fxch st(1)
    fstp dword ptr [esp + 0x34]
    mov ebp, eax
    fstp dword ptr [esp + 0x2c]
    fstp dword ptr [esp + 0x30]
fxParticle_0057a175:
    mov edi, dword ptr [ebx + 0x30]
    fld dword ptr [edi + ebp + 0x14]
    fst dword ptr [esp + 0x38]
    fcomp dword ptr [esp + 0x44]
    fnstsw ax
    sahf 
    jae fxParticle_0057a1bb
    fld dword ptr [esp + 0x38]
    fcomp dword ptr [FxParticleConstant008fcc8c]
    fnstsw ax
    sahf 
    jb fxParticle_0057a2a6
    mov dword ptr [edi + ebp + 0x14], 0xbf800000
    mov ecx, dword ptr [ebx + 0x38]
    dec ecx
    test ecx, ecx
    jle fxParticle_0057a2c5
    mov dword ptr [ebx + 0x38], ecx
    mov ecx, dword ptr [ebx + 0x34]
    jmp fxParticle_0057a2a6
fxParticle_0057a1bb:
    fld dword ptr [edi + ebp + 0x38]
    fld dword ptr [esp + 0x44]
    fld st(0)
    fmul st(0), st(2)
    fadd dword ptr [edi + ebp + 0x34]
    fstp dword ptr [edi + ebp + 0x34]
    fld dword ptr [FxParticleConstant008fcc90]
    fld dword ptr [esp + 0x2c]
    fsubr st(0), st(1)
    fmulp st(3), st(0)
    fxch st(2)
    fstp dword ptr [edi + ebp + 0x38]
    fld dword ptr [esp + 0x38]
    fsub st(0), st(1)
    fst dword ptr [edi + ebp + 0x14]
    fld dword ptr [esp + 0x30]
    fsubr st(0), st(3)
    fxch st(1)
    fchs 
    fld dword ptr [edi + ebp + 0x28]
    fmul st(0), st(2)
    fst dword ptr [edi + ebp + 0x28]
    fmul st(0), st(3)
    fld dword ptr [edi + ebp + 0x2c]
    fmul st(0), st(3)
    fld dword ptr [edi + ebp + 0x30]
    fmulp st(4), st(0)
    fxch st(3)
    fst dword ptr [edi + ebp + 0x30]
    fmul st(0), st(4)
    fxch st(3)
    fsub dword ptr [esp + 0x34]
    fst dword ptr [edi + ebp + 0x2c]
    fmulp st(4), st(0)
    fadd dword ptr [edi + ebp]
    fstp dword ptr [edi + ebp]
    fxch st(2)
    fadd dword ptr [edi + ebp + 4]
    fstp dword ptr [edi + ebp + 4]
    fadd dword ptr [edi + ebp + 8]
    fstp dword ptr [edi + ebp + 8]
    mov ecx, dword ptr [ebx + 0x40]
    mov eax, dword ptr [ecx]
    fdiv dword ptr [ebx + 0x10]
    faddp st(1), st(0)
    fst dword ptr [esp + 0x38]
    push edi
    fstp dword ptr [esp]
    call dword ptr [eax]
    fstp dword ptr [edi + ebp + 0xc]
    mov ecx, dword ptr [ebx + 0x3c]
    mov eax, dword ptr [ecx]
    push edi
    fld dword ptr [esp + 0x3c]
    fstp dword ptr [esp]
    call dword ptr [eax]
    movzx ecx, byte ptr [edi + ebp + 0x3c]
    mov dword ptr [esp], ecx
    fild dword ptr [esp]
    fmulp st(1), st(0)
    fnstcw word ptr [esp + 8]
    movzx eax, word ptr [esp + 8]
    or eax, 0xc00
    mov dword ptr [esp + 0x10], eax
    fldcw word ptr [esp + 0x10]
    fistp dword ptr [esp + 0x18]
    fldcw word ptr [esp + 8]
    mov ecx, dword ptr [esp + 0x18]
    mov eax, dword ptr [edi + ebp + 0x10]
    and eax, 0xffffff
    shl ecx, 0x18
    or eax, ecx
    mov dword ptr [edi + ebp + 0x10], eax
    mov ecx, dword ptr [ebx + 0x34]
fxParticle_0057a2a6:
    add ebp, 0x40
    inc esi
    cmp esi, ecx
    jl fxParticle_0057a175
    mov esi, dword ptr [esp + 0x28]
    mov edi, dword ptr [esp + 0x24]
    mov ebp, dword ptr [esp + 0x20]
fxParticle_0057a2be:
    add esp, 0x3c
    pop ebx
    ret 4
fxParticle_0057a2c5:
    mov esi, dword ptr [esp + 0x28]
    mov edi, dword ptr [esp + 0x24]
    mov ebp, dword ptr [esp + 0x20]
    mov dword ptr [ebx + 0x38], 0
    add esp, 0x3c
    pop ebx
    ret 4
fxParticle_0057a2df:
    fstp st(0)
    fstp st(1)
    fstp st(0)
    jmp fxParticle_0057a2be
}}
__declspec(naked) void FxParticleNative0057a2e8(){__asm {
    cmp dword ptr [ecx + 0x38], 0
    je fxParticle_0057a30c
    mov edx, dword ptr [ecx + 0x50]
    test edx, edx
    je fxParticle_0057a30c
    cmp dword ptr [ecx + 0x44], 0
    je fxParticle_0057a30c
    mov eax, dword ptr [edx]
    push 0x1d
    push 0x40
    push dword ptr [ecx + 0x34]
    push dword ptr [ecx + 0x30]
    mov ecx, edx
    call dword ptr [eax + 0x28]
fxParticle_0057a30c:
    ret 
}}
__declspec(naked) void FxParticleNative0057a310(){__asm {
    push esi
    push ebx
    sub esp, 0x50
    mov ebx, ecx
    cmp dword ptr [ebx + 0x38], 0
    je fxParticle_0057a4d0
    cmp dword ptr [ebx + 0x50], 0
    je fxParticle_0057a4d0
    cmp dword ptr [ebx + 0x44], 0
    je fxParticle_0057a4d0
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x932b0c
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    lea eax, [esp + 0x20]
    push eax
    call dword ptr [edx + 0x14]
    fld dword ptr [esp + 0x38]
    fstp dword ptr [esp]
    fld dword ptr [esp + 0x40]
    fchs 
    fstp dword ptr [esp + 4]
    push dword ptr [esp + 0x3c]
    call NativeGameAcosFloat
    pop ecx
    fchs 
    fld dword ptr [FxParticleConstant008fcc98]
    fld dword ptr [esp]
    _emit 0xd8
    _emit 0xc8 //exact native FMUL ST(0),ST(0); MSVC mnemonic selects DC C8
    fadd st(0), st(1)
    fld dword ptr [esp + 4]
    _emit 0xd8
    _emit 0xc8 //exact native FMUL ST(0),ST(0); MSVC mnemonic selects DC C8
    faddp st(1), st(0)
    fsqrt 
    fcom st(1)
    fnstsw ax
    sahf 
    je fxParticle_0057a4e2
    fld dword ptr [esp + 4]
    fdiv st(0), st(1)
    fstp dword ptr [esp + 4]
    fld st(1)
    fdiv st(0), st(1)
    fld dword ptr [esp]
    fdivrp st(2), st(0)
    fxch st(1)
    fstp dword ptr [esp]
fxParticle_0057a39c:
    fld dword ptr [FxParticleConstant008fcc9c]
    fmul st(3), st(0)
    xor eax, eax
    fxch st(3)
    fsincos 
    fxch st(1)
    fmul st(2), st(0)
    xor ecx, ecx
    fld dword ptr [esp + 4]
    fmul st(0), st(1)
    mov esi, dword ptr [ebx + 0x34]
    fstp dword ptr [esp + 4]
    test esi, esi
    fld dword ptr [esp]
    fmulp st(1), st(0)
    fstp dword ptr [esp]
    jle fxParticle_0057a502
    lea edx, [eax + eax]
    add edx, edx
    add edx, edx
    add edx, edx
    add edx, edx
    add edx, edx
    mov dword ptr [esp + 0xc], edi
    mov dword ptr [esp + 8], ebp
    fxch st(1)
    fstp dword ptr [esp + 0x10]
    mov ebp, eax
    fstp dword ptr [esp + 0x14]
    fstp st(1)
fxParticle_0057a3f0:
    mov edi, dword ptr [ebx + 0x30]
    fcom dword ptr [edx + edi + 0x14]
    fnstsw ax
    sahf 
    ja fxParticle_0057a4a4
    inc ecx
    fld dword ptr [edx + edi + 0x34]
    fmul dword ptr [FxParticleConstant008fcc9c]
    fsincos 
    fld dword ptr [esp + 0x14]
    fmul st(0), st(3)
    fld dword ptr [esp + 0x10]
    fld st(0)
    fmul st(0), st(5)
    faddp st(2), st(0)
    fxch st(1)
    fst dword ptr [esp + 0x18]
    fxch st(1)
    fmul st(0), st(2)
    fld dword ptr [esp + 4]
    fld st(0)
    fmul st(0), st(4)
    faddp st(3), st(0)
    fld dword ptr [esp]
    fld st(0)
    fchs 
    fmul st(0), st(6)
    faddp st(4), st(0)
    fld st(0)
    fmul st(0), st(7)
    fxch st(4)
    fstp dword ptr [esp + 0x1c]
    fld st(1)
    fmulp st(7), st(0)
    fxch st(3)
    faddp st(6), st(0)
    fxch st(1)
    fadd st(0), st(5)
    fld dword ptr [esp + 0x14]
    fld st(0)
    fmul st(0), st(6)
    faddp st(2), st(0)
    fxch st(3)
    fmul st(0), st(4)
    fld dword ptr [esp + 0x18]
    faddp st(1), st(0)
    fxch st(2)
    fmul st(0), st(5)
    faddp st(2), st(0)
    fxch st(2)
    fmulp st(3), st(0)
    fxch st(2)
    faddp st(4), st(0)
    fld dword ptr [esp + 0x10]
    fchs 
    fmulp st(3), st(0)
    fxch st(2)
    faddp st(3), st(0)
    fld dword ptr [esp + 0x1c]
    fstp dword ptr [edx + edi + 0x18]
    fxch st(1)
    fstp dword ptr [edx + edi + 0x1c]
    fstp dword ptr [edx + edi + 0x20]
    fstp dword ptr [edx + edi + 0x24]
    cmp ecx, dword ptr [ebx + 0x38]
    fld dword ptr [FxParticleConstant008fcc98]
    jge fxParticle_0057a4d6
    mov esi, dword ptr [ebx + 0x34]
fxParticle_0057a4a4:
    add edx, 0x40
    inc ebp
    cmp ebp, esi
    jl fxParticle_0057a3f0
    fstp st(0)
    mov edi, dword ptr [esp + 0xc]
    mov ebp, dword ptr [esp + 8]
fxParticle_0057a4ba:
    mov ecx, dword ptr [ebx + 0x50]
    mov edx, dword ptr [ecx]
    mov eax, 1
    push eax
    push eax
    push 0
    push dword ptr [ebx + 0x44]
    push 0x1d
    call dword ptr [edx + 0x2c]
fxParticle_0057a4d0:
    add esp, 0x50
    pop ebx
    pop esi
    ret 
fxParticle_0057a4d6:
    fstp st(0)
    mov edi, dword ptr [esp + 0xc]
    mov ebp, dword ptr [esp + 8]
    jmp fxParticle_0057a4ba
fxParticle_0057a4e2:
    fstp st(0)
    fld dword ptr [FxParticleConstant008fcc98]
    fstp dword ptr [esp + 4]
    fld dword ptr [FxParticleConstant008fcc98]
    fld dword ptr [FxParticleConstant008fcc98]
    fstp dword ptr [esp]
    jmp fxParticle_0057a39c
fxParticle_0057a502:
    fstp st(2)
    fstp st(0)
    fstp st(0)
    fstp st(0)
    jmp fxParticle_0057a4ba
}}
__declspec(naked) void FxParticleNative0057a50c(){__asm {
    push edi
    push esi
    push ebp
    push ebx
    sub esp, 0x5c
    mov ebx, ecx
    mov ebp, dword ptr [esp + 0x70]
    cmp ebp, dword ptr [ebx + 0x48]
    je fxParticle_0057a759
    cmp ebp, dword ptr [ebx + 0x4c]
    je fxParticle_0057a531
fxParticle_0057a527:
    add esp, 0x5c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_0057a531:
    mov eax, dword ptr [ebp]
    mov ecx, ebp
    push 7
    call dword ptr [eax + 0x38]
    mov dword ptr [ebx + 0x3c], eax
    mov eax, dword ptr [ebp]
    mov ecx, ebp
    push 1
    call dword ptr [eax + 0x38]
    mov dword ptr [ebx + 0x40], eax
    mov edx, dword ptr [ebp]
    lea eax, [ebx + 0x10]
    push eax
    mov ecx, ebp
    push 0
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [ebx + 0x28]
    mov ecx, ebp
    push eax
    push 8
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [ebx + 0x20]
    mov ecx, ebp
    push eax
    push 6
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [ebx + 0x14]
    mov ecx, ebp
    push eax
    push 4
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [ebx + 0x18]
    mov ecx, ebp
    push eax
    push 9
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [ebx + 0x2c]
    mov ecx, ebp
    push eax
    push 0xa
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [ebx + 0x1c]
    mov ecx, ebp
    push eax
    push 0xb
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x1c]
    mov ecx, ebp
    push eax
    push 2
    call dword ptr [edx + 0x18]
    mov esi, dword ptr [esp + 0x1c]
    mov eax, dword ptr [ebx + 0x34]
    cmp esi, eax
    je fxParticle_0057a735
    test esi, esi
    jle fxParticle_0057a5f5
    lea eax, [esi + esi]
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b6a30
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push eax
    call dword ptr [edx + 0x10]
    mov edi, eax
    test edi, edi
    jne fxParticle_0057a5f0
    xor edi, edi
fxParticle_0057a5f0:
    mov eax, dword ptr [ebx + 0x34]
    jmp fxParticle_0057a5f7
fxParticle_0057a5f5:
    xor edi, edi
fxParticle_0057a5f7:
    mov edx, esi
    cmp eax, esi
    jge fxParticle_0057a5ff
    mov edx, eax
fxParticle_0057a5ff:
    xor ecx, ecx
    test edx, edx
    jle fxParticle_0057a6b0
    lea eax, [ecx + ecx]
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    mov dword ptr [esp + 0x38], esi
fxParticle_0057a61a:
    mov ebp, dword ptr [ebx + 0x30]
    mov esi, dword ptr [ebp + eax]
    inc ecx
    mov dword ptr [eax + edi], esi
    mov esi, dword ptr [ebp + eax + 4]
    mov dword ptr [eax + edi + 4], esi
    mov esi, dword ptr [ebp + eax + 8]
    mov dword ptr [eax + edi + 8], esi
    mov esi, dword ptr [ebp + eax + 0xc]
    mov dword ptr [eax + edi + 0xc], esi
    mov esi, dword ptr [ebp + eax + 0x10]
    mov dword ptr [eax + edi + 0x10], esi
    mov esi, dword ptr [ebp + eax + 0x14]
    mov dword ptr [eax + edi + 0x14], esi
    mov esi, dword ptr [ebp + eax + 0x18]
    mov dword ptr [eax + edi + 0x18], esi
    mov esi, dword ptr [ebp + eax + 0x1c]
    mov dword ptr [eax + edi + 0x1c], esi
    mov esi, dword ptr [ebp + eax + 0x20]
    mov dword ptr [eax + edi + 0x20], esi
    mov esi, dword ptr [ebp + eax + 0x24]
    mov dword ptr [eax + edi + 0x24], esi
    mov esi, dword ptr [ebp + eax + 0x28]
    mov dword ptr [eax + edi + 0x28], esi
    mov esi, dword ptr [ebp + eax + 0x2c]
    mov dword ptr [eax + edi + 0x2c], esi
    mov esi, dword ptr [ebp + eax + 0x30]
    mov dword ptr [eax + edi + 0x30], esi
    mov esi, dword ptr [ebp + eax + 0x34]
    mov dword ptr [eax + edi + 0x34], esi
    mov esi, dword ptr [ebp + eax + 0x38]
    mov dword ptr [eax + edi + 0x38], esi
    mov ebp, dword ptr [ebp + eax + 0x3c]
    mov dword ptr [eax + edi + 0x3c], ebp
    add eax, 0x40
    cmp ecx, edx
    jl fxParticle_0057a61a
    mov esi, dword ptr [esp + 0x38]
    mov ebp, dword ptr [esp + 0x70]
fxParticle_0057a6b0:
    cmp edx, esi
    jge fxParticle_0057a721
    mov eax, esi
    sub eax, edx
    cmp eax, 6
    jl fxParticle_0057a703
    lea ecx, [esi - 6]
    lea eax, [edx + edx]
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    mov dword ptr [esp + 0x3c], ebx
    mov ebx, 0xbf800000
fxParticle_0057a6d6:
    mov dword ptr [eax + edi + 0x14], ebx
    add edx, 5
    mov dword ptr [eax + edi + 0x54], ebx
    mov dword ptr [eax + edi + 0x94], ebx
    mov dword ptr [eax + edi + 0xd4], ebx
    mov dword ptr [eax + edi + 0x114], ebx
    add eax, 0x140
    cmp edx, ecx
    jle fxParticle_0057a6d6
    mov ebx, dword ptr [esp + 0x3c]
fxParticle_0057a703:
    lea eax, [edx + edx]
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    mov ecx, 0xbf800000
fxParticle_0057a715:
    mov dword ptr [eax + edi + 0x14], ecx
    add eax, 0x40
    inc edx
    cmp edx, esi
    jl fxParticle_0057a715
fxParticle_0057a721:
    mov ecx, dword ptr [ebx + 0x30]
    test ecx, ecx
    je fxParticle_0057a72f
    je fxParticle_0057a72f
    call FxParticleReleaseAny
fxParticle_0057a72f:
    mov dword ptr [ebx + 0x30], edi
    mov dword ptr [ebx + 0x34], esi
fxParticle_0057a735:
    mov eax, dword ptr [ebp]
    mov ecx, ebp
    push 5
    call dword ptr [eax + 0x2c]
    mov dword ptr [ebx + 0x50], eax
    mov eax, dword ptr [ebp]
    mov ecx, ebp
    push 3
    call dword ptr [eax + 0x2c]
    mov dword ptr [ebx + 0x44], eax
    add esp, 0x5c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_0057a759:
    mov dword ptr [esp + 0x20], 0
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x20]
    push eax
    mov ecx, ebp
    push 0x6e777073
    call dword ptr [edx + 0x18]
    cmp dword ptr [esp + 0x20], 0
    jle fxParticle_0057a527
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0xc]
    mov ecx, ebp
    push eax
    push 0x20736f70
    call dword ptr [edx + 0x24]
    mov edx, dword ptr [ebp]
    lea eax, [esp]
    mov ecx, ebp
    push eax
    push 0x206d726e
    call dword ptr [edx + 0x24]
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x18]
    mov ecx, ebp
    push eax
    push 0x206c6f63
    call dword ptr [edx + 0x34]
    mov eax, dword ptr [esp + 0xc]
    mov edx, dword ptr [esp + 0x10]
    mov ebp, dword ptr [esp + 0x14]
    mov dword ptr [esp + 0x40], eax
    mov esi, dword ptr [esp + 0x18]
    mov dword ptr [esp + 0x48], edx
    mov dword ptr [esp + 0x4c], ebp
    fld dword ptr [esp]
    mov ebp, dword ptr [esp + 0x20]
    test ebp, ebp
    fstp dword ptr [esp + 0x58]
    fld dword ptr [esp + 4]
    fstp dword ptr [esp + 0x50]
    fld dword ptr [esp + 8]
    fstp dword ptr [esp + 0x54]
    mov dword ptr [esp + 0x44], esi
    je fxParticle_0057a527
    mov ecx, dword ptr [ebx + 0x40]
    mov eax, dword ptr [ecx]
    push 0
    call dword ptr [eax]
    xor eax, eax
    mov edi, dword ptr [ebx + 0x34]
    test edi, edi
    jle fxParticle_0057aa01
    fld dword ptr [FxParticleConstant008fcca0]
    lea edx, [eax + eax]
    add edx, edx
    add edx, edx
    add edx, edx
    add edx, edx
    add edx, edx
    mov dword ptr [esp + 0x38], eax
    fstp st(0)
    fld dword ptr [esp + 0x54]
    fld dword ptr [esp + 0x50]
fxParticle_0057a82d:
    mov ecx, dword ptr [ebx + 0x30]
    fld dword ptr [FxParticleConstant008fcca0]
    fcomp dword ptr [ecx + edx + 0x14]
    fnstsw ax
    sahf 
    jbe fxParticle_0057a9cd
    mov eax, dword ptr [ebx + 0x10]
    mov dword ptr [ecx + edx + 0x14], eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    imul eax, dword ptr [ecx], 0x41c64e6d
    pop ecx
    add eax, 0x3039
    imul eax, eax, 0x41c64e6d
    add eax, 0x3039
    imul eax, eax, 0x41c64e6d
    add eax, 0x3039
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    mov eax, dword ptr [esp + 0x40]
    mov dword ptr [ecx + edx], eax
    mov eax, dword ptr [esp + 0x48]
    mov dword ptr [ecx + edx + 4], eax
    mov eax, dword ptr [esp + 0x4c]
    mov dword ptr [ecx + edx + 8], eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    imul eax, dword ptr [ecx], 0x41c64e6d
    pop ecx
    add eax, 0x3039
    fxch st(2)
    fst dword ptr [ecx + edx + 0xc]
    mov edi, eax
    shr edi, 0x10
    fld dword ptr [ebx + 0x28]
    and edi, 0x7fff
    lea edi, [edi + edi - 0x8000]
    mov dword ptr [esp + 0x24], edi
    imul eax, eax, 0x41c64e6d
    add eax, 0x3039
    fild dword ptr [esp + 0x24]
    mov edi, eax
    shr edi, 0x10
    fmul dword ptr [FxParticleConstant008fcca4]
    and edi, 0x7fff
    lea edi, [edi + edi - 0x8000]
    mov dword ptr [esp + 0x2c], edi
    imul edi, eax, 0x41c64e6d
    add edi, 0x3039
    fild dword ptr [esp + 0x2c]
    mov eax, edi
    shr eax, 0x10
    fmul dword ptr [FxParticleConstant008fcca4]
    and eax, 0x7fff
    lea eax, [eax + eax - 0x8000]
    mov dword ptr [esp + 0x2c], eax
    mov eax, esi
    shr eax, 0x18
    fild dword ptr [esp + 0x2c]
    imul edi, edi, 0x41c64e6d
    add edi, 0x3039
    fmul dword ptr [FxParticleConstant008fcca4]
    fld dword ptr [esp + 0x58]
    fmul st(0), st(4)
    fxch st(3)
    fmul dword ptr [ebx + 0x20]
    faddp st(3), st(0)
    fld st(6)
    fmul st(0), st(4)
    fxch st(2)
    fmul dword ptr [ebx + 0x20]
    faddp st(2), st(0)
    fxch st(3)
    fmul st(0), st(5)
    fxch st(3)
    fmul dword ptr [ebx + 0x20]
    faddp st(3), st(0)
    fxch st(1)
    fstp dword ptr [ecx + edx + 0x28]
    fstp dword ptr [ecx + edx + 0x2c]
    fstp dword ptr [ecx + edx + 0x30]
    mov dword ptr [ecx + edx + 0x10], esi
    mov byte ptr [ecx + edx + 0x3c], al
    mov eax, edi
    shr eax, 0x10
    and eax, 0x7fff
    mov dword ptr [esp + 0x2c], eax
    fild dword ptr [esp + 0x2c]
    fmul dword ptr [FxParticleConstant008fcca4]
    fmul dword ptr [FxParticleConstant008fcca8]
    fstp dword ptr [ecx + edx + 0x34]
    fld dword ptr [ebx + 0x2c]
    mov eax, dword ptr [ebx + 0x2c]
    mov dword ptr [esp + 0x34], eax
    imul eax, edi, 0x41c64e6d
    add eax, 0x3039
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    shr eax, 0x10
    test al, 1
    je fxParticle_0057a9ae
    fchs 
    fstp dword ptr [ecx + edx + 0x38]
    jmp fxParticle_0057a9b8
fxParticle_0057a9ae:
    fstp st(0)
    mov eax, dword ptr [esp + 0x34]
    mov dword ptr [ecx + edx + 0x38], eax
fxParticle_0057a9b8:
    dec ebp
    mov eax, dword ptr [ebx + 0x38]
    inc eax
    mov dword ptr [ebx + 0x38], eax
    test ebp, ebp
    fxch st(2)
    jle fxParticle_0057a9e1
    mov edi, dword ptr [ebx + 0x34]
    cmp eax, edi
    jge fxParticle_0057a9f1
fxParticle_0057a9cd:
    add edx, 0x40
    mov eax, dword ptr [esp + 0x38]
    inc eax
    mov dword ptr [esp + 0x38], eax
    cmp eax, edi
    jl fxParticle_0057a82d
fxParticle_0057a9e1:
    fstp st(1)
    fstp st(0)
    fstp st(0)
    add esp, 0x5c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_0057a9f1:
    fstp st(2)
    fstp st(1)
    fstp st(0)
    add esp, 0x5c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_0057aa01:
    fstp st(0)
    add esp, 0x5c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
}}
__declspec(naked) void FxParticleNative0057c498(){__asm {
    push ebx
    sub esp, 0x3c
    mov ebx, ecx
    mov ecx, dword ptr [ebx + 0x44]
    test ecx, ecx
    je fxParticle_0057c4ab
    cmp dword ptr [ebx + 0x38], 0
    jne fxParticle_0057c4b2
fxParticle_0057c4ab:
    add esp, 0x3c
    pop ebx
    ret 4
fxParticle_0057c4b2:
    fld dword ptr [esp + 0x44]
    fcomp dword ptr [FxParticleConstant008fccc4]
    fnstsw ax
    sahf 
    je fxParticle_0057c4ab
    mov eax, dword ptr [ecx]
    push dword ptr [esp + 0x44]
    call dword ptr [eax + 0x3c]
    fld dword ptr [ebx + 0x18]
    xor edx, edx
    mov ecx, dword ptr [ebx + 0x34]
    fld dword ptr [esp + 0x44]
    fmul st(1), st(0)
    test ecx, ecx
    fld dword ptr [ebx + 0x1c]
    fmul st(0), st(1)
    fld dword ptr [ebx + 0x14]
    fmulp st(2), st(0)
    jle fxParticle_0057c67f
    lea eax, [edx + edx]
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    mov dword ptr [esp + 0x28], esi
    mov esi, edx
    mov dword ptr [esp + 0x24], edi
    mov dword ptr [esp + 0x20], ebp
    fxch st(1)
    fstp dword ptr [esp + 0x34]
    mov ebp, eax
    fstp dword ptr [esp + 0x2c]
    fstp dword ptr [esp + 0x30]
fxParticle_0057c515:
    mov edi, dword ptr [ebx + 0x30]
    fld dword ptr [edi + ebp + 0x14]
    fst dword ptr [esp + 0x38]
    fcomp dword ptr [esp + 0x44]
    fnstsw ax
    sahf 
    jae fxParticle_0057c55b
    fld dword ptr [esp + 0x38]
    fcomp dword ptr [FxParticleConstant008fccc4]
    fnstsw ax
    sahf 
    jb fxParticle_0057c646
    mov dword ptr [edi + ebp + 0x14], 0xbf800000
    mov ecx, dword ptr [ebx + 0x38]
    dec ecx
    test ecx, ecx
    jle fxParticle_0057c665
    mov dword ptr [ebx + 0x38], ecx
    mov ecx, dword ptr [ebx + 0x34]
    jmp fxParticle_0057c646
fxParticle_0057c55b:
    fld dword ptr [edi + ebp + 0x38]
    fld dword ptr [esp + 0x44]
    fld st(0)
    fmul st(0), st(2)
    fadd dword ptr [edi + ebp + 0x34]
    fstp dword ptr [edi + ebp + 0x34]
    fld dword ptr [FxParticleConstant008fccc8]
    fld dword ptr [esp + 0x2c]
    fsubr st(0), st(1)
    fmulp st(3), st(0)
    fxch st(2)
    fstp dword ptr [edi + ebp + 0x38]
    fld dword ptr [esp + 0x38]
    fsub st(0), st(1)
    fst dword ptr [edi + ebp + 0x14]
    fld dword ptr [esp + 0x30]
    fsubr st(0), st(3)
    fxch st(1)
    fchs 
    fld dword ptr [edi + ebp + 0x28]
    fmul st(0), st(2)
    fst dword ptr [edi + ebp + 0x28]
    fmul st(0), st(3)
    fld dword ptr [edi + ebp + 0x2c]
    fmul st(0), st(3)
    fld dword ptr [edi + ebp + 0x30]
    fmulp st(4), st(0)
    fxch st(3)
    fst dword ptr [edi + ebp + 0x30]
    fmul st(0), st(4)
    fxch st(3)
    fsub dword ptr [esp + 0x34]
    fst dword ptr [edi + ebp + 0x2c]
    fmulp st(4), st(0)
    fadd dword ptr [edi + ebp]
    fstp dword ptr [edi + ebp]
    fxch st(2)
    fadd dword ptr [edi + ebp + 4]
    fstp dword ptr [edi + ebp + 4]
    fadd dword ptr [edi + ebp + 8]
    fstp dword ptr [edi + ebp + 8]
    mov ecx, dword ptr [ebx + 0x40]
    mov eax, dword ptr [ecx]
    fdiv dword ptr [ebx + 0x10]
    faddp st(1), st(0)
    fst dword ptr [esp + 0x38]
    push edi
    fstp dword ptr [esp]
    call dword ptr [eax]
    fstp dword ptr [edi + ebp + 0xc]
    mov ecx, dword ptr [ebx + 0x3c]
    mov eax, dword ptr [ecx]
    push edi
    fld dword ptr [esp + 0x3c]
    fstp dword ptr [esp]
    call dword ptr [eax]
    movzx ecx, byte ptr [edi + ebp + 0x3c]
    mov dword ptr [esp], ecx
    fild dword ptr [esp]
    fmulp st(1), st(0)
    fnstcw word ptr [esp + 8]
    movzx eax, word ptr [esp + 8]
    or eax, 0xc00
    mov dword ptr [esp + 0x10], eax
    fldcw word ptr [esp + 0x10]
    fistp dword ptr [esp + 0x18]
    fldcw word ptr [esp + 8]
    mov ecx, dword ptr [esp + 0x18]
    mov eax, dword ptr [edi + ebp + 0x10]
    and eax, 0xffffff
    shl ecx, 0x18
    or eax, ecx
    mov dword ptr [edi + ebp + 0x10], eax
    mov ecx, dword ptr [ebx + 0x34]
fxParticle_0057c646:
    add ebp, 0x40
    inc esi
    cmp esi, ecx
    jl fxParticle_0057c515
    mov esi, dword ptr [esp + 0x28]
    mov edi, dword ptr [esp + 0x24]
    mov ebp, dword ptr [esp + 0x20]
fxParticle_0057c65e:
    add esp, 0x3c
    pop ebx
    ret 4
fxParticle_0057c665:
    mov esi, dword ptr [esp + 0x28]
    mov edi, dword ptr [esp + 0x24]
    mov ebp, dword ptr [esp + 0x20]
    mov dword ptr [ebx + 0x38], 0
    add esp, 0x3c
    pop ebx
    ret 4
fxParticle_0057c67f:
    fstp st(0)
    fstp st(1)
    fstp st(0)
    jmp fxParticle_0057c65e
}}
__declspec(naked) void FxParticleNative0057c688(){__asm {
    push esi
    push ebx
    sub esp, 0x50
    mov ebx, ecx
    cmp dword ptr [ebx + 0x38], 0
    je fxParticle_0057c848
    cmp dword ptr [ebx + 0x50], 0
    je fxParticle_0057c848
    cmp dword ptr [ebx + 0x44], 0
    je fxParticle_0057c848
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x932b44
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    lea eax, [esp + 0x20]
    push eax
    call dword ptr [edx + 0x14]
    fld dword ptr [esp + 0x38]
    fstp dword ptr [esp]
    fld dword ptr [esp + 0x40]
    fchs 
    fstp dword ptr [esp + 4]
    push dword ptr [esp + 0x3c]
    call NativeGameAcosFloat
    pop ecx
    fchs 
    fld dword ptr [FxParticleConstant008fccd0]
    fld dword ptr [esp]
    _emit 0xd8
    _emit 0xc8 //exact native FMUL ST(0),ST(0); MSVC mnemonic selects DC C8
    fadd st(0), st(1)
    fld dword ptr [esp + 4]
    _emit 0xd8
    _emit 0xc8 //exact native FMUL ST(0),ST(0); MSVC mnemonic selects DC C8
    faddp st(1), st(0)
    fsqrt 
    fcom st(1)
    fnstsw ax
    sahf 
    je fxParticle_0057c85a
    fld dword ptr [esp + 4]
    fdiv st(0), st(1)
    fstp dword ptr [esp + 4]
    fld st(1)
    fdiv st(0), st(1)
    fld dword ptr [esp]
    fdivrp st(2), st(0)
    fxch st(1)
    fstp dword ptr [esp]
fxParticle_0057c714:
    fld dword ptr [FxParticleConstant008fccd4]
    fmul st(3), st(0)
    xor eax, eax
    fxch st(3)
    fsincos 
    fxch st(1)
    fmul st(2), st(0)
    xor ecx, ecx
    fld dword ptr [esp + 4]
    fmul st(0), st(1)
    mov esi, dword ptr [ebx + 0x34]
    fstp dword ptr [esp + 4]
    test esi, esi
    fld dword ptr [esp]
    fmulp st(1), st(0)
    fstp dword ptr [esp]
    jle fxParticle_0057c87a
    lea edx, [eax + eax]
    add edx, edx
    add edx, edx
    add edx, edx
    add edx, edx
    add edx, edx
    mov dword ptr [esp + 0xc], edi
    mov dword ptr [esp + 8], ebp
    fxch st(1)
    fstp dword ptr [esp + 0x10]
    mov ebp, eax
    fstp dword ptr [esp + 0x14]
    fstp st(1)
fxParticle_0057c768:
    mov edi, dword ptr [ebx + 0x30]
    fcom dword ptr [edx + edi + 0x14]
    fnstsw ax
    sahf 
    ja fxParticle_0057c81c
    inc ecx
    fld dword ptr [edx + edi + 0x34]
    fmul dword ptr [FxParticleConstant008fccd4]
    fsincos 
    fld dword ptr [esp + 0x14]
    fmul st(0), st(3)
    fld dword ptr [esp + 0x10]
    fld st(0)
    fmul st(0), st(5)
    faddp st(2), st(0)
    fxch st(1)
    fst dword ptr [esp + 0x18]
    fxch st(1)
    fmul st(0), st(2)
    fld dword ptr [esp + 4]
    fld st(0)
    fmul st(0), st(4)
    faddp st(3), st(0)
    fld dword ptr [esp]
    fld st(0)
    fchs 
    fmul st(0), st(6)
    faddp st(4), st(0)
    fld st(0)
    fmul st(0), st(7)
    fxch st(4)
    fstp dword ptr [esp + 0x1c]
    fld st(1)
    fmulp st(7), st(0)
    fxch st(3)
    faddp st(6), st(0)
    fxch st(1)
    fadd st(0), st(5)
    fld dword ptr [esp + 0x14]
    fld st(0)
    fmul st(0), st(6)
    faddp st(2), st(0)
    fxch st(3)
    fmul st(0), st(4)
    fld dword ptr [esp + 0x18]
    faddp st(1), st(0)
    fxch st(2)
    fmul st(0), st(5)
    faddp st(2), st(0)
    fxch st(2)
    fmulp st(3), st(0)
    fxch st(2)
    faddp st(4), st(0)
    fld dword ptr [esp + 0x10]
    fchs 
    fmulp st(3), st(0)
    fxch st(2)
    faddp st(3), st(0)
    fld dword ptr [esp + 0x1c]
    fstp dword ptr [edx + edi + 0x18]
    fxch st(1)
    fstp dword ptr [edx + edi + 0x1c]
    fstp dword ptr [edx + edi + 0x20]
    fstp dword ptr [edx + edi + 0x24]
    cmp ecx, dword ptr [ebx + 0x38]
    fld dword ptr [FxParticleConstant008fccd0]
    jge fxParticle_0057c84e
    mov esi, dword ptr [ebx + 0x34]
fxParticle_0057c81c:
    add edx, 0x40
    inc ebp
    cmp ebp, esi
    jl fxParticle_0057c768
    fstp st(0)
    mov edi, dword ptr [esp + 0xc]
    mov ebp, dword ptr [esp + 8]
fxParticle_0057c832:
    mov ecx, dword ptr [ebx + 0x50]
    mov edx, dword ptr [ecx]
    mov eax, 1
    push eax
    push eax
    push 0
    push dword ptr [ebx + 0x44]
    push 0x1d
    call dword ptr [edx + 0x2c]
fxParticle_0057c848:
    add esp, 0x50
    pop ebx
    pop esi
    ret 
fxParticle_0057c84e:
    fstp st(0)
    mov edi, dword ptr [esp + 0xc]
    mov ebp, dword ptr [esp + 8]
    jmp fxParticle_0057c832
fxParticle_0057c85a:
    fstp st(0)
    fld dword ptr [FxParticleConstant008fccd0]
    fstp dword ptr [esp + 4]
    fld dword ptr [FxParticleConstant008fccd0]
    fld dword ptr [FxParticleConstant008fccd0]
    fstp dword ptr [esp]
    jmp fxParticle_0057c714
fxParticle_0057c87a:
    fstp st(2)
    fstp st(0)
    fstp st(0)
    fstp st(0)
    jmp fxParticle_0057c832
}}
__declspec(naked) void FxParticleNative0057c884(){__asm {
    push edi
    push esi
    push ebp
    push ebx
    sub esp, 0x5c
    mov ebx, ecx
    mov ebp, dword ptr [esp + 0x70]
    cmp ebp, dword ptr [ebx + 0x48]
    je fxParticle_0057cad1
    cmp ebp, dword ptr [ebx + 0x4c]
    je fxParticle_0057c8a9
fxParticle_0057c89f:
    add esp, 0x5c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_0057c8a9:
    mov eax, dword ptr [ebp]
    mov ecx, ebp
    push 7
    call dword ptr [eax + 0x38]
    mov dword ptr [ebx + 0x3c], eax
    mov eax, dword ptr [ebp]
    mov ecx, ebp
    push 1
    call dword ptr [eax + 0x38]
    mov dword ptr [ebx + 0x40], eax
    mov edx, dword ptr [ebp]
    lea eax, [ebx + 0x10]
    push eax
    mov ecx, ebp
    push 0
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [ebx + 0x28]
    mov ecx, ebp
    push eax
    push 8
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [ebx + 0x20]
    mov ecx, ebp
    push eax
    push 6
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [ebx + 0x14]
    mov ecx, ebp
    push eax
    push 4
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [ebx + 0x18]
    mov ecx, ebp
    push eax
    push 9
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [ebx + 0x2c]
    mov ecx, ebp
    push eax
    push 0xa
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [ebx + 0x1c]
    mov ecx, ebp
    push eax
    push 0xb
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x1c]
    mov ecx, ebp
    push eax
    push 2
    call dword ptr [edx + 0x18]
    mov esi, dword ptr [esp + 0x1c]
    mov eax, dword ptr [ebx + 0x34]
    cmp esi, eax
    je fxParticle_0057caad
    test esi, esi
    jle fxParticle_0057c96d
    lea eax, [esi + esi]
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b6a30
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push eax
    call dword ptr [edx + 0x10]
    mov edi, eax
    test edi, edi
    jne fxParticle_0057c968
    xor edi, edi
fxParticle_0057c968:
    mov eax, dword ptr [ebx + 0x34]
    jmp fxParticle_0057c96f
fxParticle_0057c96d:
    xor edi, edi
fxParticle_0057c96f:
    mov edx, esi
    cmp eax, esi
    jge fxParticle_0057c977
    mov edx, eax
fxParticle_0057c977:
    xor ecx, ecx
    test edx, edx
    jle fxParticle_0057ca28
    lea eax, [ecx + ecx]
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    mov dword ptr [esp + 0x38], esi
fxParticle_0057c992:
    mov ebp, dword ptr [ebx + 0x30]
    mov esi, dword ptr [ebp + eax]
    inc ecx
    mov dword ptr [eax + edi], esi
    mov esi, dword ptr [ebp + eax + 4]
    mov dword ptr [eax + edi + 4], esi
    mov esi, dword ptr [ebp + eax + 8]
    mov dword ptr [eax + edi + 8], esi
    mov esi, dword ptr [ebp + eax + 0xc]
    mov dword ptr [eax + edi + 0xc], esi
    mov esi, dword ptr [ebp + eax + 0x10]
    mov dword ptr [eax + edi + 0x10], esi
    mov esi, dword ptr [ebp + eax + 0x14]
    mov dword ptr [eax + edi + 0x14], esi
    mov esi, dword ptr [ebp + eax + 0x18]
    mov dword ptr [eax + edi + 0x18], esi
    mov esi, dword ptr [ebp + eax + 0x1c]
    mov dword ptr [eax + edi + 0x1c], esi
    mov esi, dword ptr [ebp + eax + 0x20]
    mov dword ptr [eax + edi + 0x20], esi
    mov esi, dword ptr [ebp + eax + 0x24]
    mov dword ptr [eax + edi + 0x24], esi
    mov esi, dword ptr [ebp + eax + 0x28]
    mov dword ptr [eax + edi + 0x28], esi
    mov esi, dword ptr [ebp + eax + 0x2c]
    mov dword ptr [eax + edi + 0x2c], esi
    mov esi, dword ptr [ebp + eax + 0x30]
    mov dword ptr [eax + edi + 0x30], esi
    mov esi, dword ptr [ebp + eax + 0x34]
    mov dword ptr [eax + edi + 0x34], esi
    mov esi, dword ptr [ebp + eax + 0x38]
    mov dword ptr [eax + edi + 0x38], esi
    mov ebp, dword ptr [ebp + eax + 0x3c]
    mov dword ptr [eax + edi + 0x3c], ebp
    add eax, 0x40
    cmp ecx, edx
    jl fxParticle_0057c992
    mov esi, dword ptr [esp + 0x38]
    mov ebp, dword ptr [esp + 0x70]
fxParticle_0057ca28:
    cmp edx, esi
    jge fxParticle_0057ca99
    mov eax, esi
    sub eax, edx
    cmp eax, 6
    jl fxParticle_0057ca7b
    lea ecx, [esi - 6]
    lea eax, [edx + edx]
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    mov dword ptr [esp + 0x3c], ebx
    mov ebx, 0xbf800000
fxParticle_0057ca4e:
    mov dword ptr [eax + edi + 0x14], ebx
    add edx, 5
    mov dword ptr [eax + edi + 0x54], ebx
    mov dword ptr [eax + edi + 0x94], ebx
    mov dword ptr [eax + edi + 0xd4], ebx
    mov dword ptr [eax + edi + 0x114], ebx
    add eax, 0x140
    cmp edx, ecx
    jle fxParticle_0057ca4e
    mov ebx, dword ptr [esp + 0x3c]
fxParticle_0057ca7b:
    lea eax, [edx + edx]
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    mov ecx, 0xbf800000
fxParticle_0057ca8d:
    mov dword ptr [eax + edi + 0x14], ecx
    add eax, 0x40
    inc edx
    cmp edx, esi
    jl fxParticle_0057ca8d
fxParticle_0057ca99:
    mov ecx, dword ptr [ebx + 0x30]
    test ecx, ecx
    je fxParticle_0057caa7
    je fxParticle_0057caa7
    call FxParticleReleaseAny
fxParticle_0057caa7:
    mov dword ptr [ebx + 0x30], edi
    mov dword ptr [ebx + 0x34], esi
fxParticle_0057caad:
    mov eax, dword ptr [ebp]
    mov ecx, ebp
    push 5
    call dword ptr [eax + 0x2c]
    mov dword ptr [ebx + 0x50], eax
    mov eax, dword ptr [ebp]
    mov ecx, ebp
    push 3
    call dword ptr [eax + 0x2c]
    mov dword ptr [ebx + 0x44], eax
    add esp, 0x5c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_0057cad1:
    mov dword ptr [esp + 0x20], 0
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x20]
    push eax
    mov ecx, ebp
    push 0x6e777073
    call dword ptr [edx + 0x18]
    cmp dword ptr [esp + 0x20], 0
    jle fxParticle_0057c89f
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0xc]
    mov ecx, ebp
    push eax
    push 0x20736f70
    call dword ptr [edx + 0x24]
    mov edx, dword ptr [ebp]
    lea eax, [esp]
    mov ecx, ebp
    push eax
    push 0x20726964
    call dword ptr [edx + 0x24]
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x18]
    mov ecx, ebp
    push eax
    push 0x206c6f63
    call dword ptr [edx + 0x34]
    mov eax, dword ptr [esp + 0xc]
    mov edx, dword ptr [esp + 0x10]
    mov ebp, dword ptr [esp + 0x14]
    mov dword ptr [esp + 0x40], eax
    mov esi, dword ptr [esp + 0x18]
    mov dword ptr [esp + 0x48], edx
    mov dword ptr [esp + 0x4c], ebp
    fld dword ptr [esp]
    mov ebp, dword ptr [esp + 0x20]
    test ebp, ebp
    fstp dword ptr [esp + 0x58]
    fld dword ptr [esp + 4]
    fstp dword ptr [esp + 0x50]
    fld dword ptr [esp + 8]
    fstp dword ptr [esp + 0x54]
    mov dword ptr [esp + 0x44], esi
    je fxParticle_0057c89f
    mov ecx, dword ptr [ebx + 0x40]
    mov eax, dword ptr [ecx]
    push 0
    call dword ptr [eax]
    xor eax, eax
    mov edi, dword ptr [ebx + 0x34]
    test edi, edi
    jle fxParticle_0057cd79
    fld dword ptr [FxParticleConstant008fccd8]
    lea edx, [eax + eax]
    add edx, edx
    add edx, edx
    add edx, edx
    add edx, edx
    add edx, edx
    mov dword ptr [esp + 0x38], eax
    fstp st(0)
    fld dword ptr [esp + 0x54]
    fld dword ptr [esp + 0x50]
fxParticle_0057cba5:
    mov ecx, dword ptr [ebx + 0x30]
    fld dword ptr [FxParticleConstant008fccd8]
    fcomp dword ptr [ecx + edx + 0x14]
    fnstsw ax
    sahf 
    jbe fxParticle_0057cd45
    mov eax, dword ptr [ebx + 0x10]
    mov dword ptr [ecx + edx + 0x14], eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    imul eax, dword ptr [ecx], 0x41c64e6d
    pop ecx
    add eax, 0x3039
    imul eax, eax, 0x41c64e6d
    add eax, 0x3039
    imul eax, eax, 0x41c64e6d
    add eax, 0x3039
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    mov eax, dword ptr [esp + 0x40]
    mov dword ptr [ecx + edx], eax
    mov eax, dword ptr [esp + 0x48]
    mov dword ptr [ecx + edx + 4], eax
    mov eax, dword ptr [esp + 0x4c]
    mov dword ptr [ecx + edx + 8], eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    imul eax, dword ptr [ecx], 0x41c64e6d
    pop ecx
    add eax, 0x3039
    fxch st(2)
    fst dword ptr [ecx + edx + 0xc]
    mov edi, eax
    shr edi, 0x10
    fld dword ptr [ebx + 0x28]
    and edi, 0x7fff
    lea edi, [edi + edi - 0x8000]
    mov dword ptr [esp + 0x24], edi
    imul eax, eax, 0x41c64e6d
    add eax, 0x3039
    fild dword ptr [esp + 0x24]
    mov edi, eax
    shr edi, 0x10
    fmul dword ptr [FxParticleConstant008fccdc]
    and edi, 0x7fff
    lea edi, [edi + edi - 0x8000]
    mov dword ptr [esp + 0x2c], edi
    imul edi, eax, 0x41c64e6d
    add edi, 0x3039
    fild dword ptr [esp + 0x2c]
    mov eax, edi
    shr eax, 0x10
    fmul dword ptr [FxParticleConstant008fccdc]
    and eax, 0x7fff
    lea eax, [eax + eax - 0x8000]
    mov dword ptr [esp + 0x2c], eax
    mov eax, esi
    shr eax, 0x18
    fild dword ptr [esp + 0x2c]
    imul edi, edi, 0x41c64e6d
    add edi, 0x3039
    fmul dword ptr [FxParticleConstant008fccdc]
    fld dword ptr [esp + 0x58]
    fmul st(0), st(4)
    fxch st(3)
    fmul dword ptr [ebx + 0x20]
    faddp st(3), st(0)
    fld st(6)
    fmul st(0), st(4)
    fxch st(2)
    fmul dword ptr [ebx + 0x20]
    faddp st(2), st(0)
    fxch st(3)
    fmul st(0), st(5)
    fxch st(3)
    fmul dword ptr [ebx + 0x20]
    faddp st(3), st(0)
    fxch st(1)
    fstp dword ptr [ecx + edx + 0x28]
    fstp dword ptr [ecx + edx + 0x2c]
    fstp dword ptr [ecx + edx + 0x30]
    mov dword ptr [ecx + edx + 0x10], esi
    mov byte ptr [ecx + edx + 0x3c], al
    mov eax, edi
    shr eax, 0x10
    and eax, 0x7fff
    mov dword ptr [esp + 0x2c], eax
    fild dword ptr [esp + 0x2c]
    fmul dword ptr [FxParticleConstant008fccdc]
    fmul dword ptr [FxParticleConstant008fcce0]
    fstp dword ptr [ecx + edx + 0x34]
    fld dword ptr [ebx + 0x2c]
    mov eax, dword ptr [ebx + 0x2c]
    mov dword ptr [esp + 0x34], eax
    imul eax, edi, 0x41c64e6d
    add eax, 0x3039
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    shr eax, 0x10
    test al, 1
    je fxParticle_0057cd26
    fchs 
    fstp dword ptr [ecx + edx + 0x38]
    jmp fxParticle_0057cd30
fxParticle_0057cd26:
    fstp st(0)
    mov eax, dword ptr [esp + 0x34]
    mov dword ptr [ecx + edx + 0x38], eax
fxParticle_0057cd30:
    dec ebp
    mov eax, dword ptr [ebx + 0x38]
    inc eax
    mov dword ptr [ebx + 0x38], eax
    test ebp, ebp
    fxch st(2)
    jle fxParticle_0057cd59
    mov edi, dword ptr [ebx + 0x34]
    cmp eax, edi
    jge fxParticle_0057cd69
fxParticle_0057cd45:
    add edx, 0x40
    mov eax, dword ptr [esp + 0x38]
    inc eax
    mov dword ptr [esp + 0x38], eax
    cmp eax, edi
    jl fxParticle_0057cba5
fxParticle_0057cd59:
    fstp st(1)
    fstp st(0)
    fstp st(0)
    add esp, 0x5c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_0057cd69:
    fstp st(2)
    fstp st(1)
    fstp st(0)
    add esp, 0x5c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_0057cd79:
    fstp st(0)
    add esp, 0x5c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
}}
__declspec(naked) void FxParticleNative0057f23c(){__asm {
    push ebx
    sub esp, 0x30
    mov ebx, ecx
    mov ecx, dword ptr [ebx + 0x54]
    test ecx, ecx
    je fxParticle_0057f24f
    cmp dword ptr [ebx + 0x60], 0
    jne fxParticle_0057f256
fxParticle_0057f24f:
    add esp, 0x30
    pop ebx
    ret 4
fxParticle_0057f256:
    fld dword ptr [esp + 0x38]
    fcomp dword ptr [FxParticleConstant008fcd04]
    fnstsw ax
    sahf 
    je fxParticle_0057f24f
    mov eax, dword ptr [ecx]
    push dword ptr [esp + 0x38]
    call dword ptr [eax + 0x3c]
    xor edx, edx
    mov ecx, dword ptr [ebx + 0x5c]
    test ecx, ecx
    jle fxParticle_0057f441
    lea eax, [edx + edx]
    add eax, eax
    sub eax, edx
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    mov dword ptr [esp + 0x28], esi
    mov esi, edx
    mov dword ptr [esp + 0x24], edi
    mov dword ptr [esp + 0x20], ebp
    mov ebp, eax
fxParticle_0057f29c:
    mov edi, dword ptr [ebx + 0x58]
    fld dword ptr [edi + ebp + 0x14]
    fst dword ptr [esp + 0x2c]
    fcomp dword ptr [esp + 0x38]
    fnstsw ax
    sahf 
    jae fxParticle_0057f2e2
    fld dword ptr [esp + 0x2c]
    fcomp dword ptr [FxParticleConstant008fcd04]
    fnstsw ax
    sahf 
    jb fxParticle_0057f429
    mov dword ptr [edi + ebp + 0x14], 0xbf800000
    mov ecx, dword ptr [ebx + 0x60]
    dec ecx
    test ecx, ecx
    jle fxParticle_0057f448
    mov dword ptr [ebx + 0x60], ecx
    mov ecx, dword ptr [ebx + 0x5c]
    jmp fxParticle_0057f429
fxParticle_0057f2e2:
    mov ecx, dword ptr [edi + ebp + 0x50]
    fld dword ptr [ecx + 0x10]
    fld dword ptr [esp + 0x38]
    fmul st(1), st(0)
    fld st(0)
    fld dword ptr [FxParticleConstant008fcd08]
    fxch st(1)
    fchs 
    fld st(2)
    fld dword ptr [ecx + 0x14]
    fmul st(0), st(2)
    fadd st(0), st(3)
    fld dword ptr [edi + ebp + 0x48]
    fmul st(2), st(0)
    fxch st(2)
    fadd dword ptr [edi + ebp + 0x44]
    fstp dword ptr [edi + ebp + 0x44]
    fld dword ptr [ecx + 0x18]
    fmulp st(3), st(0)
    fxch st(2)
    fadd st(0), st(3)
    fmulp st(1), st(0)
    mov ecx, dword ptr [edi + ebp + 0x50]
    fstp dword ptr [edi + ebp + 0x48]
    fld dword ptr [esp + 0x2c]
    fsub st(0), st(3)
    fst dword ptr [edi + ebp + 0x14]
    fld dword ptr [edi + ebp + 0x38]
    fmul st(0), st(2)
    fstp dword ptr [edi + ebp + 0x38]
    fld dword ptr [edi + ebp + 0x3c]
    fmul st(0), st(2)
    fsub st(0), st(5)
    fld dword ptr [edi + ebp + 0x40]
    fmul st(0), st(3)
    fstp dword ptr [edi + ebp + 0x40]
    fstp dword ptr [edi + ebp + 0x3c]
    fld dword ptr [edi + ebp + 0x2c]
    fmul st(0), st(2)
    fst dword ptr [edi + ebp + 0x2c]
    fmul st(0), st(4)
    fld dword ptr [edi + ebp + 0x30]
    fmul st(0), st(3)
    fsubrp st(6), st(0)
    fld dword ptr [edi + ebp + 0x34]
    fmulp st(3), st(0)
    fxch st(2)
    fst dword ptr [edi + ebp + 0x34]
    fmul st(0), st(4)
    fxch st(5)
    fst dword ptr [edi + ebp + 0x30]
    fmulp st(4), st(0)
    fxch st(1)
    fadd dword ptr [edi + ebp + 0x54]
    fstp dword ptr [edi + ebp + 0x54]
    fxch st(2)
    fadd dword ptr [edi + ebp + 0x58]
    fstp dword ptr [edi + ebp + 0x58]
    fxch st(2)
    fadd dword ptr [edi + ebp + 0x5c]
    fstp dword ptr [edi + ebp + 0x5c]
    fdiv dword ptr [ecx + 0xc]
    fsubp st(1), st(0)
    mov ecx, dword ptr [ecx + 0x40]
    fst dword ptr [esp + 0x2c]
    mov eax, dword ptr [ecx]
    push edi
    fstp dword ptr [esp]
    call dword ptr [eax]
    fstp dword ptr [edi + ebp + 0xc]
    mov ecx, dword ptr [edi + ebp + 0x50]
    mov ecx, dword ptr [ecx + 0x3c]
    mov eax, dword ptr [ecx]
    push edi
    fld dword ptr [esp + 0x30]
    fstp dword ptr [esp]
    call dword ptr [eax]
    movzx ecx, byte ptr [edi + ebp + 0x4c]
    mov dword ptr [esp], ecx
    fild dword ptr [esp]
    fmulp st(1), st(0)
    fnstcw word ptr [esp + 8]
    movzx eax, word ptr [esp + 8]
    or eax, 0xc00
    mov dword ptr [esp + 0x10], eax
    fldcw word ptr [esp + 0x10]
    fistp dword ptr [esp + 0x18]
    fldcw word ptr [esp + 8]
    mov ecx, dword ptr [esp + 0x18]
    mov eax, dword ptr [edi + ebp + 0x10]
    and eax, 0xffffff
    shl ecx, 0x18
    or eax, ecx
    mov dword ptr [edi + ebp + 0x10], eax
    mov ecx, dword ptr [edi + ebp + 0x54]
    mov dword ptr [edi + ebp], ecx
    mov ecx, dword ptr [edi + ebp + 0x5c]
    mov dword ptr [edi + ebp + 8], ecx
    fld dword ptr [edi + ebp + 0xc]
    fmul dword ptr [FxParticleConstant008fcd0c]
    fadd dword ptr [edi + ebp + 0x58]
    fstp dword ptr [edi + ebp + 4]
    mov ecx, dword ptr [ebx + 0x5c]
fxParticle_0057f429:
    add ebp, 0x60
    inc esi
    cmp esi, ecx
    jl fxParticle_0057f29c
    mov esi, dword ptr [esp + 0x28]
    mov edi, dword ptr [esp + 0x24]
    mov ebp, dword ptr [esp + 0x20]
fxParticle_0057f441:
    add esp, 0x30
    pop ebx
    ret 4
fxParticle_0057f448:
    mov esi, dword ptr [esp + 0x28]
    mov edi, dword ptr [esp + 0x24]
    mov ebp, dword ptr [esp + 0x20]
    mov dword ptr [ebx + 0x60], 0
    add esp, 0x30
    pop ebx
    ret 4
}}
__declspec(naked) void FxParticleNative0057f464(){__asm {
    cmp dword ptr [ecx + 0x60], 0
    je fxParticle_0057f488
    mov edx, dword ptr [ecx + 0x6c]
    test edx, edx
    je fxParticle_0057f488
    cmp dword ptr [ecx + 0x54], 0
    je fxParticle_0057f488
    mov eax, dword ptr [edx]
    push 0x3d
    push 0x60
    push dword ptr [ecx + 0x5c]
    push dword ptr [ecx + 0x58]
    mov ecx, edx
    call dword ptr [eax + 0x28]
fxParticle_0057f488:
    ret 
}}
__declspec(naked) void FxParticleNative0057f48c(){__asm {
    push esi
    push ebx
    sub esp, 0x50
    mov ebx, ecx
    cmp dword ptr [ebx + 0x60], 0
    je fxParticle_0057f650
    cmp dword ptr [ebx + 0x6c], 0
    je fxParticle_0057f650
    cmp dword ptr [ebx + 0x54], 0
    je fxParticle_0057f650
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x932b7c
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    lea eax, [esp + 0x20]
    push eax
    call dword ptr [edx + 0x14]
    fld dword ptr [esp + 0x38]
    fstp dword ptr [esp]
    fld dword ptr [esp + 0x40]
    fchs 
    fstp dword ptr [esp + 4]
    push dword ptr [esp + 0x3c]
    call NativeGameAcosFloat
    pop ecx
    fchs 
    fld dword ptr [FxParticleConstant008fcd14]
    fld dword ptr [esp]
    _emit 0xd8
    _emit 0xc8 //exact native FMUL ST(0),ST(0); MSVC mnemonic selects DC C8
    fadd st(0), st(1)
    fld dword ptr [esp + 4]
    _emit 0xd8
    _emit 0xc8 //exact native FMUL ST(0),ST(0); MSVC mnemonic selects DC C8
    faddp st(1), st(0)
    fsqrt 
    fcom st(1)
    fnstsw ax
    sahf 
    je fxParticle_0057f662
    fld dword ptr [esp + 4]
    fdiv st(0), st(1)
    fstp dword ptr [esp + 4]
    fld st(1)
    fdiv st(0), st(1)
    fld dword ptr [esp]
    fdivrp st(2), st(0)
    fxch st(1)
    fstp dword ptr [esp]
fxParticle_0057f518:
    fld dword ptr [FxParticleConstant008fcd18]
    fmul st(3), st(0)
    xor eax, eax
    fxch st(3)
    fsincos 
    fxch st(1)
    fmul st(2), st(0)
    xor ecx, ecx
    fld dword ptr [esp + 4]
    fmul st(0), st(1)
    mov esi, dword ptr [ebx + 0x5c]
    fstp dword ptr [esp + 4]
    test esi, esi
    fld dword ptr [esp]
    fmulp st(1), st(0)
    fstp dword ptr [esp]
    jle fxParticle_0057f682
    lea edx, [eax + eax]
    add edx, edx
    sub edx, eax
    add edx, edx
    add edx, edx
    add edx, edx
    add edx, edx
    add edx, edx
    mov dword ptr [esp + 0xc], edi
    mov dword ptr [esp + 8], ebp
    fxch st(1)
    fstp dword ptr [esp + 0x10]
    mov ebp, eax
    fstp dword ptr [esp + 0x14]
    fstp st(1)
fxParticle_0057f570:
    mov edi, dword ptr [ebx + 0x58]
    fcom dword ptr [edx + edi + 0x14]
    fnstsw ax
    sahf 
    ja fxParticle_0057f624
    inc ecx
    fld dword ptr [edx + edi + 0x44]
    fmul dword ptr [FxParticleConstant008fcd18]
    fsincos 
    fld dword ptr [esp + 0x14]
    fmul st(0), st(3)
    fld dword ptr [esp + 0x10]
    fld st(0)
    fmul st(0), st(5)
    faddp st(2), st(0)
    fxch st(1)
    fst dword ptr [esp + 0x18]
    fxch st(1)
    fmul st(0), st(2)
    fld dword ptr [esp + 4]
    fld st(0)
    fmul st(0), st(4)
    faddp st(3), st(0)
    fld dword ptr [esp]
    fld st(0)
    fchs 
    fmul st(0), st(6)
    faddp st(4), st(0)
    fld st(0)
    fmul st(0), st(7)
    fxch st(4)
    fstp dword ptr [esp + 0x1c]
    fld st(1)
    fmulp st(7), st(0)
    fxch st(3)
    faddp st(6), st(0)
    fxch st(1)
    fadd st(0), st(5)
    fld dword ptr [esp + 0x14]
    fld st(0)
    fmul st(0), st(6)
    faddp st(2), st(0)
    fxch st(3)
    fmul st(0), st(4)
    fld dword ptr [esp + 0x18]
    faddp st(1), st(0)
    fxch st(2)
    fmul st(0), st(5)
    faddp st(2), st(0)
    fxch st(2)
    fmulp st(3), st(0)
    fxch st(2)
    faddp st(4), st(0)
    fld dword ptr [esp + 0x10]
    fchs 
    fmulp st(3), st(0)
    fxch st(2)
    faddp st(3), st(0)
    fld dword ptr [esp + 0x1c]
    fstp dword ptr [edx + edi + 0x18]
    fxch st(1)
    fstp dword ptr [edx + edi + 0x1c]
    fstp dword ptr [edx + edi + 0x20]
    fstp dword ptr [edx + edi + 0x24]
    cmp ecx, dword ptr [ebx + 0x60]
    fld dword ptr [FxParticleConstant008fcd14]
    jge fxParticle_0057f656
    mov esi, dword ptr [ebx + 0x5c]
fxParticle_0057f624:
    add edx, 0x60
    inc ebp
    cmp ebp, esi
    jl fxParticle_0057f570
    fstp st(0)
    mov edi, dword ptr [esp + 0xc]
    mov ebp, dword ptr [esp + 8]
fxParticle_0057f63a:
    mov ecx, dword ptr [ebx + 0x6c]
    mov edx, dword ptr [ecx]
    mov eax, 1
    push eax
    push eax
    push 0
    push dword ptr [ebx + 0x54]
    push 0x3d
    call dword ptr [edx + 0x2c]
fxParticle_0057f650:
    add esp, 0x50
    pop ebx
    pop esi
    ret 
fxParticle_0057f656:
    fstp st(0)
    mov edi, dword ptr [esp + 0xc]
    mov ebp, dword ptr [esp + 8]
    jmp fxParticle_0057f63a
fxParticle_0057f662:
    fstp st(0)
    fld dword ptr [FxParticleConstant008fcd14]
    fstp dword ptr [esp + 4]
    fld dword ptr [FxParticleConstant008fcd14]
    fld dword ptr [FxParticleConstant008fcd14]
    fstp dword ptr [esp]
    jmp fxParticle_0057f518
fxParticle_0057f682:
    fstp st(2)
    fstp st(0)
    fstp st(0)
    fstp st(0)
    jmp fxParticle_0057f63a
}}
__declspec(naked) void FxParticleNative0057f68c(){__asm {
    push edi
    push esi
    push ebp
    push ebx
    sub esp, 0xa8
    mov ebx, ecx
    mov ebp, dword ptr [esp + 0xbc]
    cmp ebp, dword ptr [ebx + 0x64]
    je fxParticle_0057f97e
    cmp ebp, dword ptr [ebx + 0x68]
    je fxParticle_0057f6ba
fxParticle_0057f6ad:
    add esp, 0xa8
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_0057f6ba:
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x9c]
    mov ecx, ebp
    push eax
    push 2
    call dword ptr [edx + 0x18]
    mov esi, dword ptr [esp + 0x9c]
    mov eax, dword ptr [ebx + 0x5c]
    cmp esi, eax
    je fxParticle_0057f893
    test esi, esi
    jle fxParticle_0057f70c
    lea eax, [esi + esi]
    add eax, eax
    sub eax, esi
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b6a30
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push eax
    call dword ptr [edx + 0x10]
    mov edi, eax
    test edi, edi
    jne fxParticle_0057f707
    xor edi, edi
fxParticle_0057f707:
    mov eax, dword ptr [ebx + 0x5c]
    jmp fxParticle_0057f70e
fxParticle_0057f70c:
    xor edi, edi
fxParticle_0057f70e:
    mov edx, esi
    cmp eax, esi
    jge fxParticle_0057f716
    mov edx, eax
fxParticle_0057f716:
    xor ecx, ecx
    test edx, edx
    jle fxParticle_0057f806
    lea eax, [ecx + ecx]
    add eax, eax
    sub eax, ecx
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    mov dword ptr [esp + 0x54], eax
    lea eax, [ecx + ecx]
    add eax, eax
    sub eax, ecx
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, edi
    mov dword ptr [esp + 0x60], edi
    mov dword ptr [esp + 0x5c], esi
    mov esi, dword ptr [esp + 0x54]
fxParticle_0057f754:
    mov ebp, esi
    add ebp, dword ptr [ebx + 0x58]
    mov edi, dword ptr [ebp]
    mov dword ptr [eax], edi
    mov edi, dword ptr [ebp + 4]
    mov dword ptr [eax + 4], edi
    mov edi, dword ptr [ebp + 8]
    mov dword ptr [eax + 8], edi
    mov edi, dword ptr [ebp + 0xc]
    mov dword ptr [eax + 0xc], edi
    mov edi, dword ptr [ebp + 0x10]
    mov dword ptr [eax + 0x10], edi
    mov edi, dword ptr [ebp + 0x14]
    mov dword ptr [eax + 0x14], edi
    mov edi, dword ptr [ebp + 0x18]
    mov dword ptr [eax + 0x18], edi
    mov edi, dword ptr [ebp + 0x1c]
    mov dword ptr [eax + 0x1c], edi
    mov edi, dword ptr [ebp + 0x20]
    mov dword ptr [eax + 0x20], edi
    mov edi, dword ptr [ebp + 0x24]
    mov dword ptr [eax + 0x24], edi
    mov edi, dword ptr [ebp + 0x28]
    mov dword ptr [eax + 0x28], edi
    mov edi, dword ptr [ebp + 0x2c]
    mov dword ptr [eax + 0x2c], edi
    mov edi, dword ptr [ebp + 0x30]
    mov dword ptr [eax + 0x30], edi
    mov edi, dword ptr [ebp + 0x34]
    mov dword ptr [eax + 0x34], edi
    mov edi, dword ptr [ebp + 0x38]
    mov dword ptr [eax + 0x38], edi
    mov edi, dword ptr [ebp + 0x3c]
    mov dword ptr [eax + 0x3c], edi
    mov edi, dword ptr [ebp + 0x40]
    mov dword ptr [eax + 0x40], edi
    mov edi, dword ptr [ebp + 0x44]
    mov dword ptr [eax + 0x44], edi
    mov edi, dword ptr [ebp + 0x48]
    mov dword ptr [eax + 0x48], edi
    mov edi, dword ptr [ebp + 0x4c]
    mov dword ptr [eax + 0x4c], edi
    mov edi, dword ptr [ebp + 0x50]
    mov dword ptr [eax + 0x50], edi
    mov edi, dword ptr [ebp + 0x54]
    mov dword ptr [eax + 0x54], edi
    mov edi, dword ptr [ebp + 0x58]
    mov ebp, dword ptr [ebp + 0x5c]
    mov dword ptr [eax + 0x58], edi
    mov dword ptr [eax + 0x5c], ebp
    add esi, 0x60
    add eax, 0x60
    inc ecx
    cmp ecx, edx
    jl fxParticle_0057f754
    mov edi, dword ptr [esp + 0x60]
    mov esi, dword ptr [esp + 0x5c]
    mov ebp, dword ptr [esp + 0xbc]
fxParticle_0057f806:
    cmp edx, esi
    jge fxParticle_0057f87f
    mov eax, esi
    sub eax, edx
    cmp eax, 6
    jl fxParticle_0057f85d
    lea ecx, [esi - 6]
    lea eax, [edx + edx]
    add eax, eax
    sub eax, edx
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    mov dword ptr [esp + 0x28], ebx
    mov ebx, 0xbf800000
fxParticle_0057f830:
    mov dword ptr [eax + edi + 0x14], ebx
    add edx, 5
    mov dword ptr [eax + edi + 0x74], ebx
    mov dword ptr [eax + edi + 0xd4], ebx
    mov dword ptr [eax + edi + 0x134], ebx
    mov dword ptr [eax + edi + 0x194], ebx
    add eax, 0x1e0
    cmp edx, ecx
    jle fxParticle_0057f830
    mov ebx, dword ptr [esp + 0x28]
fxParticle_0057f85d:
    lea eax, [edx + edx]
    add eax, eax
    sub eax, edx
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    mov ecx, 0xbf800000
fxParticle_0057f873:
    mov dword ptr [eax + edi + 0x14], ecx
    add eax, 0x60
    inc edx
    cmp edx, esi
    jl fxParticle_0057f873
fxParticle_0057f87f:
    mov ecx, dword ptr [ebx + 0x58]
    test ecx, ecx
    je fxParticle_0057f88d
    je fxParticle_0057f88d
    call FxParticleReleaseAny
fxParticle_0057f88d:
    mov dword ptr [ebx + 0x58], edi
    mov dword ptr [ebx + 0x5c], esi
fxParticle_0057f893:
    mov eax, dword ptr [ebp]
    mov ecx, ebp
    push 5
    call dword ptr [eax + 0x2c]
    mov dword ptr [ebx + 0x6c], eax
    mov eax, dword ptr [ebp]
    mov ecx, ebp
    push 3
    call dword ptr [eax + 0x2c]
    mov dword ptr [ebx + 0x54], eax
    mov edx, dword ptr [ebp]
    lea eax, [ebx + 0x80]
    push eax
    mov ecx, ebp
    push 0xe
    call dword ptr [edx + 0x18]
    mov eax, dword ptr [ebx + 0x80]
    cmp eax, dword ptr [ebx + 0x40]
    je fxParticle_0057f6ad
    mov dword ptr [ebx + 0x40], eax
    mov ecx, dword ptr [ebx + 0x18]
    test ecx, ecx
    je fxParticle_0057f8df
    call FxParticleReleaseAny
    mov eax, dword ptr [ebx + 0x40]
fxParticle_0057f8df:
    mov dword ptr [ebx + 0x18], 0
    test eax, eax
    je fxParticle_0057f6ad
    add eax, eax
    add eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b6a38
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push eax
    call dword ptr [edx + 0x10]
    mov ebp, eax
    mov dword ptr [ebx + 0x18], ebp
    xor ecx, ecx
    cmp dword ptr [ebx + 0x40], 0
    jle fxParticle_0057f6ad
    fld dword ptr [FxParticleConstant008fcd1c]
    jmp fxParticle_0057f91a
fxParticle_0057f917:
    mov ebp, dword ptr [ebx + 0x18]
fxParticle_0057f91a:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    imul esi, dword ptr [eax], 0x41c64e6d
    pop eax
    add esi, 0x3039
    mov eax, 0x51eb851f
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], esi
    pop eax
    shr esi, 0x10
    and esi, 0x7fff
    imul esi
    sar edx, 5
    mov edi, esi
    sar edi, 0x1f
    sub edx, edi
    lea edi, [edx + edx]
    add edi, edi
    sub edi, edx
    lea edx, [edx + edi*8]
    add edx, edx
    add edx, edx
    sub esi, edx
    mov dword ptr [esp], esi
    fild dword ptr [esp]
    fdiv st(0), st(1)
    fmul dword ptr [ebx + 0x34]
    fstp dword ptr [ebp + ecx*4]
    inc ecx
    cmp ecx, dword ptr [ebx + 0x40]
    jl fxParticle_0057f917
    fstp st(0)
    add esp, 0xa8
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_0057f97e:
    cmp dword ptr [ebx + 0x80], 0
    jne fxParticle_0057f994
    add esp, 0xa8
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_0057f994:
    mov dword ptr [esp + 0xa4], 0xffffffff
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0xa4]
    push eax
    mov ecx, ebp
    push 0x64696863
    call dword ptr [edx + 0x18]
    mov eax, dword ptr [esp + 0xa4]
    cmp eax, dword ptr [ebx + 0x80]
    jl fxParticle_0057f9d0
    add esp, 0xa8
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_0057f9d0:
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x98]
    mov ecx, ebp
    push eax
    push 0x74736464
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0xa0]
    mov ecx, ebp
    push eax
    push 0x20776f70
    call dword ptr [edx + 0x1c]
    fld dword ptr [esp + 0xa0]
    fld dword ptr [FxParticleConstant008fcd20]
    fcom st(1)
    fnstsw ax
    sahf 
    je fxParticle_00580268
    fcomp dword ptr [esp + 0x98]
    fnstsw ax
    sahf 
    je fxParticle_00580279
    fld dword ptr [ebx + 0x34]
    fdivrp st(1), st(0)
    mov edx, dword ptr [ebp]
    fstp dword ptr [esp + 0x68]
    lea eax, [esp + 0x7c]
    mov ecx, ebp
    push eax
    push 0x20736f70
    call dword ptr [edx + 0x24]
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x70]
    mov ecx, ebp
    push eax
    push 0x206d726e
    call dword ptr [edx + 0x24]
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x94]
    mov ecx, ebp
    push eax
    push 0x206c6f63
    call dword ptr [edx + 0x34]
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x88]
    mov ecx, ebp
    push eax
    push 0x206c6576
    call dword ptr [edx + 0x24]
    lea esi, [ebx + 0x10]
    mov ebp, dword ptr [esp + 0xa4]
    mov edx, dword ptr [ebx + 0x40]
    fld dword ptr [esp + 0x98]
    cmp ebp, edx
    jge fxParticle_00580288
    test ebp, ebp
    jl fxParticle_0058023b
    mov eax, dword ptr [ebx + 0x18]
    fld dword ptr [eax + ebp*4]
    faddp st(1), st(0)
    fstp dword ptr [eax + ebp*4]
    mov ebp, dword ptr [esp + 0xa4]
fxParticle_0057faaf:
    test ebp, ebp
    jl fxParticle_0057fe60
    cmp ebp, dword ptr [ebx + 0x40]
    jl fxParticle_0057fac4
    fld dword ptr [FxParticleConstant008fcd20]
    jmp fxParticle_0057faca
fxParticle_0057fac4:
    mov eax, dword ptr [ebx + 0x18]
    fld dword ptr [eax + ebp*4]
fxParticle_0057faca:
    fcomp dword ptr [esp + 0x68]
    fnstsw ax
    sahf 
    jb fxParticle_0057f6ad
    mov ebp, dword ptr [esp + 0x7c]
    mov eax, dword ptr [esp + 0x80]
    mov edx, dword ptr [esp + 0x84]
    mov dword ptr [esp + 0x48], ebp
    mov edi, dword ptr [esp + 0x94]
    mov ebp, dword ptr [esp + 0x90]
    mov dword ptr [esp + 0x50], eax
    mov eax, dword ptr [esp + 0x88]
    mov ecx, dword ptr [ebx + 0x50]
    mov dword ptr [esp + 0x60], edx
    fld dword ptr [esp + 0x70]
    fstp dword ptr [esp + 0x64]
    fld dword ptr [esp + 0x74]
    fstp dword ptr [esp + 0x38]
    fld dword ptr [esp + 0x78]
    fstp dword ptr [esp + 0x58]
    mov dword ptr [esp + 0x5c], edi
    mov dword ptr [esp + 0x54], eax
    mov eax, dword ptr [esp + 0x8c]
    mov dword ptr [esp + 0x4c], eax
    mov eax, dword ptr [ecx]
    fld dword ptr [esp + 0xa0]
    fstp dword ptr [esp + 0x34]
    push 0
    call dword ptr [eax]
    fld dword ptr [esp + 0x34]
    fnstcw word ptr [esp + 8]
    movzx eax, word ptr [esp + 8]
    or eax, 0xc00
    mov dword ptr [esp + 0x10], eax
    fldcw word ptr [esp + 0x10]
    fistp dword ptr [esp + 0x18]
    fldcw word ptr [esp + 8]
    mov edi, dword ptr [esp + 0x18]
    test edi, edi
    jg fxParticle_0057fb78
    mov edi, 1
fxParticle_0057fb78:
    mov eax, 0xa
    cmp edi, 0xa
    mov ecx, 0
    jle fxParticle_0057fb89
    mov edi, eax
fxParticle_0057fb89:
    mov eax, dword ptr [ebx + 0x5c]
    test eax, eax
    jle fxParticle_0058028f
    fld dword ptr [FxParticleConstant008fcd20]
    lea edx, [ecx + ecx]
    add edx, edx
    fld dword ptr [FxParticleConstant008fcd24]
    sub edx, ecx
    add edx, edx
    fld dword ptr [FxParticleConstant008fcd28]
    add edx, edx
    add edx, edx
    add edx, edx
    add edx, edx
    mov dword ptr [esp + 0x44], ebp
    mov dword ptr [esp + 0x2c], esi
    fstp st(0)
    mov esi, eax
    fstp st(0)
    fxch st(1)
    fstp dword ptr [esp + 0x68]
fxParticle_0057fbcb:
    mov ebp, dword ptr [ebx + 0x58]
    fcom dword ptr [edx + ebp + 0x14]
    fnstsw ax
    sahf 
    jbe fxParticle_0057fe2b
    fstp st(0)
    mov eax, dword ptr [esp + 0x2c]
    mov dword ptr [edx + ebp + 0x50], eax
    mov eax, dword ptr [ebx + 0x44]
    mov dword ptr [edx + ebp + 0x28], eax
    mov eax, dword ptr [ebx + 0x1c]
    mov dword ptr [edx + ebp + 0x14], eax
    mov eax, dword ptr [esp + 0x48]
    mov dword ptr [edx + ebp + 0x54], eax
    mov eax, dword ptr [esp + 0x50]
    mov dword ptr [edx + ebp + 0x58], eax
    mov eax, dword ptr [esp + 0x60]
    mov dword ptr [edx + ebp + 0x5c], eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    imul eax, dword ptr [ecx], 0x41c64e6d
    pop ecx
    add eax, 0x3039
    fld dword ptr [esp + 0x68]
    mov esi, eax
    shr esi, 0x10
    fstp dword ptr [edx + ebp + 0xc]
    and esi, 0x7fff
    lea esi, [esi + esi - 0x8000]
    fld dword ptr [ebx + 0x38]
    imul eax, eax, 0x41c64e6d
    add eax, 0x3039
    mov dword ptr [esp + 0x20], esi
    mov esi, eax
    shr esi, 0x10
    fild dword ptr [esp + 0x20]
    and esi, 0x7fff
    lea esi, [esi + esi - 0x8000]
    fld dword ptr [FxParticleConstant008fcd24]
    fmul st(1), st(0)
    imul eax, eax, 0x41c64e6d
    mov dword ptr [esp + 0x20], esi
    add eax, 0x3039
    mov esi, eax
    fild dword ptr [esp + 0x20]
    fmul st(0), st(1)
    shr esi, 0x10
    and esi, 0x7fff
    lea esi, [esi + esi - 0x8000]
    imul eax, eax, 0x41c64e6d
    mov dword ptr [esp + 0x20], esi
    add eax, 0x3039
    mov esi, eax
    fild dword ptr [esp + 0x20]
    fmul st(0), st(2)
    shr esi, 0x10
    fxch st(3)
    fmul dword ptr [ebx + 0x2c]
    and esi, 0x7fff
    lea esi, [esi + esi - 0x8000]
    fld dword ptr [esp + 0x64]
    fld st(0)
    fmul st(0), st(6)
    faddp st(2), st(0)
    imul eax, eax, 0x41c64e6d
    add eax, 0x3039
    fxch st(2)
    fmul dword ptr [ebx + 0x2c]
    fld dword ptr [esp + 0x38]
    fld st(0)
    fmul st(0), st(7)
    faddp st(2), st(0)
    fxch st(1)
    fst dword ptr [esp + 0x34]
    fxch st(5)
    fmul dword ptr [ebx + 0x2c]
    fld dword ptr [esp + 0x58]
    fmul st(7), st(0)
    fxch st(7)
    faddp st(1), st(0)
    fst dword ptr [esp + 0x30]
    fxch st(2)
    fst dword ptr [edx + ebp + 0x38]
    fxch st(5)
    fstp dword ptr [edx + ebp + 0x3c]
    fxch st(1)
    fstp dword ptr [edx + ebp + 0x40]
    mov dword ptr [esp + 0x20], esi
    mov esi, eax
    shr esi, 0x10
    fild dword ptr [esp + 0x20]
    fmul st(0), st(3)
    and esi, 0x7fff
    lea esi, [esi + esi - 0x8000]
    imul eax, eax, 0x41c64e6d
    add eax, 0x3039
    mov dword ptr [esp + 0x20], esi
    fmulp st(2), st(0)
    fild dword ptr [esp + 0x20]
    fmul st(0), st(3)
    fmulp st(1), st(0)
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    shr eax, 0x10
    and eax, 0x7fff
    lea eax, [eax + eax - 0x8000]
    mov dword ptr [esp + 0x20], eax
    fild dword ptr [esp + 0x20]
    fmul st(0), st(3)
    fmulp st(5), st(0)
    fxch st(1)
    fmul dword ptr [ebx + 0x30]
    faddp st(3), st(0)
    mov eax, dword ptr [esp + 0x54]
    fmul dword ptr [ebx + 0x30]
    fxch st(3)
    fmul dword ptr [ebx + 0x30]
    fxch st(2)
    fstp dword ptr [edx + ebp + 0x38]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    imul esi, dword ptr [eax], 0x41c64e6d
    pop eax
    add esi, 0x3039
    fxch st(2)
    fadd dword ptr [esp + 0x34]
    fstp dword ptr [edx + ebp + 0x3c]
    fadd dword ptr [esp + 0x30]
    fstp dword ptr [edx + ebp + 0x40]
    mov dword ptr [edx + ebp + 0x2c], eax
    mov eax, dword ptr [esp + 0x4c]
    mov dword ptr [edx + ebp + 0x30], eax
    mov eax, dword ptr [esp + 0x44]
    mov dword ptr [edx + ebp + 0x34], eax
    mov eax, dword ptr [esp + 0x5c]
    mov dword ptr [edx + ebp + 0x10], eax
    shr eax, 0x18
    mov byte ptr [edx + ebp + 0x4c], al
    mov eax, esi
    shr eax, 0x10
    and eax, 0x7fff
    imul esi, esi, 0x41c64e6d
    add esi, 0x3039
    mov dword ptr [esp + 0x20], eax
    fild dword ptr [esp + 0x20]
    fmulp st(1), st(0)
    fmul dword ptr [FxParticleConstant008fcd28]
    fstp dword ptr [edx + ebp + 0x44]
    mov eax, dword ptr [ebx + 0x3c]
    fld dword ptr [ebx + 0x3c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], esi
    pop eax
    shr esi, 0x10
    test esi, 1
    fld dword ptr [FxParticleConstant008fcd20]
    je fxParticle_0057fe0a
    fxch st(1)
    fchs 
    fstp dword ptr [edx + ebp + 0x48]
    jmp fxParticle_0057fe10
fxParticle_0057fe0a:
    fstp st(1)
    mov dword ptr [edx + ebp + 0x48], eax
fxParticle_0057fe10:
    dec edi
    mov ebp, dword ptr [ebx + 0x60]
    inc ebp
    mov dword ptr [ebx + 0x60], ebp
    test edi, edi
    jle fxParticle_0058022c
    mov esi, dword ptr [ebx + 0x5c]
    cmp ebp, esi
    jge fxParticle_0058022c
fxParticle_0057fe2b:
    add edx, 0x60
    inc ecx
    cmp ecx, esi
    jl fxParticle_0057fbcb
    fstp st(0)
fxParticle_0057fe39:
    mov edx, dword ptr [esp + 0xa4]
    cmp edx, dword ptr [ebx + 0x40]
    jge fxParticle_0057f6ad
    mov eax, dword ptr [ebx + 0x18]
    mov dword ptr [eax + edx*4], 0
    add esp, 0xa8
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_0057fe60:
    xor ebp, ebp
    mov edx, dword ptr [ebx + 0x80]
    test edx, edx
    jle fxParticle_0057f6ad
    mov dword ptr [esp + 0x2c], esi
fxParticle_0057fe74:
    cmp ebp, dword ptr [ebx + 0x40]
    jl fxParticle_0057fe81
    fld dword ptr [FxParticleConstant008fcd20]
    jmp fxParticle_0057fe87
fxParticle_0057fe81:
    mov eax, dword ptr [ebx + 0x18]
    fld dword ptr [eax + ebp*4]
fxParticle_0057fe87:
    fcomp dword ptr [esp + 0x68]
    fnstsw ax
    sahf 
    jb fxParticle_0058021e
    mov esi, dword ptr [esp + 0x7c]
    mov eax, dword ptr [esp + 0x80]
    mov edx, dword ptr [esp + 0x84]
    mov dword ptr [esp + 0x50], esi
    mov esi, dword ptr [esp + 0x94]
    mov edi, dword ptr [esp + 0x88]
    mov dword ptr [esp + 0x40], eax
    mov eax, dword ptr [esp + 0x8c]
    mov ecx, dword ptr [ebx + 0x50]
    mov dword ptr [esp + 0x3c], edx
    fld dword ptr [esp + 0x70]
    fstp dword ptr [esp + 0x38]
    fld dword ptr [esp + 0x74]
    fstp dword ptr [esp + 0x30]
    fld dword ptr [esp + 0x78]
    fstp dword ptr [esp + 0x34]
    mov dword ptr [esp + 0x44], edi
    mov dword ptr [esp + 0x48], eax
    mov eax, dword ptr [esp + 0x90]
    mov dword ptr [esp + 0x4c], eax
    mov eax, dword ptr [ecx]
    fld dword ptr [esp + 0xa0]
    fstp dword ptr [esp + 0x58]
    push 0
    call dword ptr [eax]
    fld dword ptr [esp + 0x58]
    fnstcw word ptr [esp + 8]
    movzx eax, word ptr [esp + 8]
    or eax, 0xc00
    mov dword ptr [esp + 0x10], eax
    fldcw word ptr [esp + 0x10]
    fistp dword ptr [esp + 0x18]
    fldcw word ptr [esp + 8]
    mov ecx, dword ptr [esp + 0x18]
    test ecx, ecx
    jg fxParticle_0057ff35
    mov ecx, 1
fxParticle_0057ff35:
    mov eax, 0xa
    cmp ecx, 0xa
    mov edx, 0
    jle fxParticle_0057ff46
    mov ecx, eax
fxParticle_0057ff46:
    mov edi, dword ptr [ebx + 0x5c]
    test edi, edi
    jle fxParticle_00580296
    fld dword ptr [FxParticleConstant008fcd20]
    mov eax, esi
    shr eax, 0x18
    fld dword ptr [FxParticleConstant008fcd24]
    mov dword ptr [esp + 0x54], eax
    fld dword ptr [FxParticleConstant008fcd28]
    lea eax, [edx + edx]
    add eax, eax
    sub eax, edx
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    mov dword ptr [esp + 0x60], esi
    mov esi, edi
    mov edi, eax
    mov dword ptr [esp + 0x5c], ebp
    fstp st(0)
    fstp st(0)
    fxch st(1)
    fstp dword ptr [esp + 0x64]
fxParticle_0057ff93:
    mov ebp, dword ptr [ebx + 0x58]
    fcom dword ptr [ebp + edi + 0x14]
    fnstsw ax
    sahf 
    jbe fxParticle_005801ef
    fstp st(0)
    mov esi, dword ptr [esp + 0x2c]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    imul eax, dword ptr [ecx], 0x41c64e6d
    pop ecx
    mov dword ptr [ebp + edi + 0x50], esi
    mov esi, dword ptr [ebx + 0x44]
    add eax, 0x3039
    mov dword ptr [ebp + edi + 0x28], esi
    mov esi, dword ptr [ebx + 0x1c]
    mov dword ptr [ebp + edi + 0x14], esi
    mov esi, dword ptr [esp + 0x50]
    mov dword ptr [ebp + edi + 0x54], esi
    mov esi, dword ptr [esp + 0x40]
    mov dword ptr [ebp + edi + 0x58], esi
    mov esi, dword ptr [esp + 0x3c]
    mov dword ptr [ebp + edi + 0x5c], esi
    mov esi, eax
    shr esi, 0x10
    fld dword ptr [esp + 0x64]
    and esi, 0x7fff
    lea esi, [esi + esi - 0x8000]
    fstp dword ptr [ebp + edi + 0xc]
    imul eax, eax, 0x41c64e6d
    add eax, 0x3039
    fld dword ptr [ebx + 0x38]
    mov dword ptr [esp + 0x20], esi
    fild dword ptr [esp + 0x20]
    mov esi, eax
    shr esi, 0x10
    fld dword ptr [FxParticleConstant008fcd24]
    fmul st(1), st(0)
    and esi, 0x7fff
    lea esi, [esi + esi - 0x8000]
    imul eax, eax, 0x41c64e6d
    add eax, 0x3039
    mov dword ptr [esp + 0x20], esi
    mov esi, eax
    shr esi, 0x10
    fild dword ptr [esp + 0x20]
    fmul st(0), st(1)
    and esi, 0x7fff
    lea esi, [esi + esi - 0x8000]
    imul eax, eax, 0x41c64e6d
    add eax, 0x3039
    mov dword ptr [esp + 0x20], esi
    mov esi, eax
    shr esi, 0x10
    fild dword ptr [esp + 0x20]
    fmul st(0), st(2)
    and esi, 0x7fff
    fxch st(3)
    fmul dword ptr [ebx + 0x2c]
    lea esi, [esi + esi - 0x8000]
    imul eax, eax, 0x41c64e6d
    fld dword ptr [esp + 0x38]
    fld st(0)
    fmul st(0), st(6)
    faddp st(2), st(0)
    add eax, 0x3039
    fxch st(2)
    fmul dword ptr [ebx + 0x2c]
    fld dword ptr [esp + 0x30]
    fld st(0)
    fmul st(0), st(7)
    faddp st(2), st(0)
    fxch st(1)
    fst dword ptr [esp + 0x58]
    fxch st(5)
    fmul dword ptr [ebx + 0x2c]
    fld dword ptr [esp + 0x34]
    fmul st(7), st(0)
    fxch st(7)
    faddp st(1), st(0)
    fst dword ptr [esp + 0x6c]
    fxch st(2)
    fst dword ptr [ebp + edi + 0x38]
    fxch st(5)
    fstp dword ptr [ebp + edi + 0x3c]
    fxch st(1)
    fstp dword ptr [ebp + edi + 0x40]
    mov dword ptr [esp + 0x20], esi
    mov esi, eax
    shr esi, 0x10
    fild dword ptr [esp + 0x20]
    fmul st(0), st(3)
    and esi, 0x7fff
    lea esi, [esi + esi - 0x8000]
    fmulp st(2), st(0)
    mov dword ptr [esp + 0x20], esi
    imul esi, eax, 0x41c64e6d
    add esi, 0x3039
    fild dword ptr [esp + 0x20]
    fmul st(0), st(3)
    fmulp st(1), st(0)
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], esi
    pop eax
    shr esi, 0x10
    and esi, 0x7fff
    lea esi, [esi + esi - 0x8000]
    mov eax, dword ptr [esp + 0x54]
    mov dword ptr [esp + 0x20], esi
    mov esi, dword ptr [esp + 0x44]
    fild dword ptr [esp + 0x20]
    fmul st(0), st(3)
    fmulp st(5), st(0)
    fxch st(1)
    fmul dword ptr [ebx + 0x30]
    faddp st(3), st(0)
    fmul dword ptr [ebx + 0x30]
    fxch st(3)
    fmul dword ptr [ebx + 0x30]
    fxch st(2)
    fstp dword ptr [ebp + edi + 0x38]
    fxch st(2)
    fadd dword ptr [esp + 0x58]
    fstp dword ptr [ebp + edi + 0x3c]
    fadd dword ptr [esp + 0x6c]
    fstp dword ptr [ebp + edi + 0x40]
    mov dword ptr [ebp + edi + 0x2c], esi
    mov esi, dword ptr [esp + 0x48]
    mov dword ptr [ebp + edi + 0x30], esi
    mov esi, dword ptr [esp + 0x4c]
    mov dword ptr [ebp + edi + 0x34], esi
    mov esi, dword ptr [esp + 0x60]
    mov dword ptr [ebp + edi + 0x10], esi
    mov byte ptr [ebp + edi + 0x4c], al
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    imul esi, dword ptr [eax], 0x41c64e6d
    pop eax
    add esi, 0x3039
    mov eax, esi
    shr eax, 0x10
    and eax, 0x7fff
    mov dword ptr [esp + 0x20], eax
    imul esi, esi, 0x41c64e6d
    add esi, 0x3039
    fild dword ptr [esp + 0x20]
    fmulp st(1), st(0)
    fmul dword ptr [FxParticleConstant008fcd28]
    fstp dword ptr [ebp + edi + 0x44]
    fld dword ptr [ebx + 0x3c]
    mov eax, dword ptr [ebx + 0x3c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d8f4
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], esi
    pop eax
    shr esi, 0x10
    test esi, 1
    fld dword ptr [FxParticleConstant008fcd20]
    je fxParticle_005801d6
    fxch st(1)
    fchs 
    fstp dword ptr [ebp + edi + 0x48]
    jmp fxParticle_005801dc
fxParticle_005801d6:
    fstp st(1)
    mov dword ptr [ebp + edi + 0x48], eax
fxParticle_005801dc:
    dec ecx
    mov ebp, dword ptr [ebx + 0x60]
    inc ebp
    mov dword ptr [ebx + 0x60], ebp
    test ecx, ecx
    jle fxParticle_00580260
    mov esi, dword ptr [ebx + 0x5c]
    cmp ebp, esi
    jge fxParticle_00580233
fxParticle_005801ef:
    add edi, 0x60
    inc edx
    cmp edx, esi
    jl fxParticle_0057ff93
    fstp st(0)
    mov ebp, dword ptr [esp + 0x5c]
fxParticle_00580201:
    cmp ebp, dword ptr [ebx + 0x40]
    jl fxParticle_0058020e
    mov edx, dword ptr [ebx + 0x80]
    jmp fxParticle_0058021e
fxParticle_0058020e:
    mov eax, dword ptr [ebx + 0x18]
    mov dword ptr [eax + ebp*4], 0
    mov edx, dword ptr [ebx + 0x80]
fxParticle_0058021e:
    inc ebp
    cmp ebp, edx
    jl fxParticle_0057fe74
    jmp fxParticle_0057f6ad
fxParticle_0058022c:
    fstp st(0)
    jmp fxParticle_0057fe39
fxParticle_00580233:
    fstp st(0)
    mov ebp, dword ptr [esp + 0x5c]
    jmp fxParticle_00580201
fxParticle_0058023b:
    xor eax, eax
    test edx, edx
    jle fxParticle_0058029d
fxParticle_00580241:
    mov edx, dword ptr [ebx + 0x18]
    fld dword ptr [edx + eax*4]
    fadd st(0), st(1)
    fstp dword ptr [edx + eax*4]
    inc eax
    cmp eax, dword ptr [ebx + 0x40]
    jl fxParticle_00580241
    fstp st(0)
    mov ebp, dword ptr [esp + 0xa4]
    jmp fxParticle_0057faaf
fxParticle_00580260:
    fstp st(0)
    mov ebp, dword ptr [esp + 0x5c]
    jmp fxParticle_00580201
fxParticle_00580268:
    fstp st(0)
    fstp st(0)
    add esp, 0xa8
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_00580279:
    fstp st(0)
    add esp, 0xa8
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_00580288:
    fstp st(0)
    jmp fxParticle_0057faaf
fxParticle_0058028f:
    fstp st(0)
    jmp fxParticle_0057fe39
fxParticle_00580296:
    fstp st(0)
    jmp fxParticle_00580201
fxParticle_0058029d:
    fstp st(0)
    jmp fxParticle_0057faaf
}}
__declspec(naked) void FxParticleNative00581c3c(){__asm {
    push ebx
    sub esp, 0x10
    mov ebx, ecx
    mov ecx, dword ptr [ebx + 0x1c]
    test ecx, ecx
    je fxParticle_00581c4f
    cmp dword ptr [ebx + 0x18], 0
    jne fxParticle_00581c56
fxParticle_00581c4f:
    add esp, 0x10
    pop ebx
    ret 4
fxParticle_00581c56:
    fld dword ptr [esp + 0x18]
    fcomp dword ptr [FxParticleConstant008fcd3c]
    fnstsw ax
    sahf 
    je fxParticle_00581c4f
    mov eax, dword ptr [ecx]
    push dword ptr [esp + 0x18]
    call dword ptr [eax + 0x3c]
    xor eax, eax
    mov edx, dword ptr [ebx + 0x14]
    test edx, edx
    jle fxParticle_00581e82
    fld dword ptr [FxParticleConstant008fcd3c]
    lea ecx, [eax + eax*4]
    add ecx, ecx
    add ecx, ecx
    add ecx, ecx
    add ecx, ecx
    mov dword ptr [esp + 4], esi
    mov esi, eax
    mov dword ptr [esp], edi
    fstp st(0)
    fld dword ptr [esp + 0x18]
fxParticle_00581c9b:
    mov edi, dword ptr [ebx + 0x10]
    fld dword ptr [edi + ecx + 0x14]
    fcom st(1)
    fnstsw ax
    sahf 
    jae fxParticle_00581cd7
    fcomp dword ptr [FxParticleConstant008fcd3c]
    fnstsw ax
    sahf 
    jb fxParticle_00581e6d
    mov dword ptr [edi + ecx + 0x14], 0xbf800000
    mov edx, dword ptr [ebx + 0x18]
    dec edx
    test edx, edx
    jle fxParticle_00581eb4
    mov dword ptr [ebx + 0x18], edx
    mov edx, dword ptr [ebx + 0x14]
    jmp fxParticle_00581e6d
fxParticle_00581cd7:
    fxch st(1)
    fsub st(1), st(0)
    fxch st(1)
    fstp dword ptr [edi + ecx + 0x14]
    fld dword ptr [edi + ecx + 0x2c]
    fmul st(0), st(1)
    fld dword ptr [edi + ecx + 0x30]
    fmul st(0), st(2)
    fld dword ptr [edi + ecx + 0x34]
    fmulp st(3), st(0)
    fxch st(1)
    fadd dword ptr [edi + ecx]
    fstp dword ptr [edi + ecx]
    fadd dword ptr [edi + ecx + 4]
    fstp dword ptr [edi + ecx + 4]
    fadd dword ptr [edi + ecx + 8]
    fstp dword ptr [edi + ecx + 8]
    fld dword ptr [edi + ecx + 0x24]
    fld dword ptr [edi + ecx + 0x38]
    fld st(1)
    fmul st(0), st(1)
    fld dword ptr [edi + ecx + 0x20]
    fld st(0)
    fld dword ptr [edi + ecx + 0x3c]
    fmul st(1), st(0)
    fxch st(1)
    fsubp st(3), st(0)
    fld dword ptr [edi + ecx + 0x1c]
    fld st(0)
    fxch st(3)
    fmul st(0), st(5)
    fld dword ptr [edi + ecx + 0x40]
    fmul st(4), st(0)
    fxch st(4)
    faddp st(5), st(0)
    fxch st(4)
    fstp dword ptr [esp + 8]
    fld st(5)
    fmul st(0), st(2)
    faddp st(4), st(0)
    fxch st(2)
    fmul st(5), st(0)
    fld dword ptr [edi + ecx + 0x18]
    fld st(0)
    fmul st(0), st(2)
    fsubp st(5), st(0)
    fld st(0)
    fmul st(0), st(3)
    fxch st(5)
    fstp dword ptr [esp + 0xc]
    fld st(3)
    fchs 
    fmul st(0), st(6)
    faddp st(5), st(0)
    fxch st(6)
    faddp st(4), st(0)
    fld st(5)
    fchs 
    fmulp st(5), st(0)
    fxch st(1)
    fmul st(0), st(2)
    fsubp st(4), st(0)
    fld dword ptr [edi + ecx + 0x20]
    fmul st(1), st(0)
    fxch st(1)
    fsubp st(4), st(0)
    fld dword ptr [esp + 8]
    fmul dword ptr [FxParticleConstant008fcd40]
    fld dword ptr [esp + 0xc]
    fmul dword ptr [FxParticleConstant008fcd40]
    fxch st(4)
    fmul dword ptr [FxParticleConstant008fcd40]
    fxch st(5)
    fmul dword ptr [FxParticleConstant008fcd40]
    fld dword ptr [esp + 0x18]
    fmul st(2), st(0)
    fmul st(5), st(0)
    fmul st(6), st(0)
    fmul st(1), st(0)
    fxch st(7)
    faddp st(2), st(0)
    fxch st(3)
    faddp st(4), st(0)
    fxch st(1)
    faddp st(4), st(0)
    fld st(0)
    fxch st(2)
    fadd dword ptr [edi + ecx + 0x24]
    fxch st(2)
    _emit 0xd8
    _emit 0xc8 //exact native FMUL ST(0),ST(0); MSVC mnemonic selects DC C8
    fld st(3)
    _emit 0xd8
    _emit 0xc8 //exact native FMUL ST(0),ST(0); MSVC mnemonic selects DC C8
    faddp st(1), st(0)
    fld st(4)
    _emit 0xd8
    _emit 0xc8 //exact native FMUL ST(0),ST(0); MSVC mnemonic selects DC C8
    faddp st(1), st(0)
    fld st(2)
    _emit 0xd8
    _emit 0xc8 //exact native FMUL ST(0),ST(0); MSVC mnemonic selects DC C8
    faddp st(1), st(0)
    fsqrt 
    fcom dword ptr [FxParticleConstant008fcd3c]
    fnstsw ax
    sahf 
    je fxParticle_00581e89
    fdiv st(1), st(0)
    fdiv st(3), st(0)
    fdiv st(4), st(0)
    fdivp st(2), st(0)
fxParticle_00581df4:
    fstp dword ptr [edi + ecx + 0x18]
    fld st(3)
    fchs 
    fxch st(2)
    fstp dword ptr [edi + ecx + 0x1c]
    fxch st(2)
    fstp dword ptr [edi + ecx + 0x20]
    fxch st(1)
    fstp dword ptr [edi + ecx + 0x24]
    fld dword ptr [FxParticleConstant008fcd44]
    fld dword ptr [edi + ecx + 0x48]
    fmul st(0), st(2)
    fadd st(0), st(1)
    fld dword ptr [edi + ecx + 0x2c]
    fmul st(0), st(1)
    fstp dword ptr [edi + ecx + 0x2c]
    fld dword ptr [edi + ecx + 0x30]
    fmul st(0), st(1)
    fld dword ptr [edi + ecx + 0x34]
    fmulp st(2), st(0)
    fxch st(1)
    fstp dword ptr [edi + ecx + 0x34]
    fld dword ptr [edi + ecx + 0x44]
    fmul st(0), st(3)
    faddp st(1), st(0)
    fstp dword ptr [edi + ecx + 0x30]
    fld dword ptr [edi + ecx + 0x4c]
    fmulp st(2), st(0)
    faddp st(1), st(0)
    fld dword ptr [edi + ecx + 0x38]
    fmul st(0), st(1)
    fstp dword ptr [edi + ecx + 0x38]
    fld dword ptr [edi + ecx + 0x3c]
    fmul st(0), st(1)
    fstp dword ptr [edi + ecx + 0x3c]
    fld dword ptr [edi + ecx + 0x40]
    fmulp st(1), st(0)
    fstp dword ptr [edi + ecx + 0x40]
    mov edx, dword ptr [ebx + 0x14]
fxParticle_00581e6d:
    add ecx, 0x50
    inc esi
    cmp esi, edx
    jl fxParticle_00581c9b
    fstp st(0)
    mov esi, dword ptr [esp + 4]
    mov edi, dword ptr [esp]
fxParticle_00581e82:
    add esp, 0x10
    pop ebx
    ret 4
fxParticle_00581e89:
    fstp st(0)
    fstp st(1)
    fstp st(0)
    fstp st(1)
    fstp st(0)
    fld dword ptr [FxParticleConstant008fcd3c]
    fld dword ptr [FxParticleConstant008fcd3c]
    fld dword ptr [FxParticleConstant008fcd3c]
    fld dword ptr [FxParticleConstant008fcd3c]
    fxch st(1)
    fxch st(3)
    jmp fxParticle_00581df4
fxParticle_00581eb4:
    fstp st(0)
    mov esi, dword ptr [esp + 4]
    mov edi, dword ptr [esp]
    mov dword ptr [ebx + 0x18], 0
    add esp, 0x10
    pop ebx
    ret 4
}}
__declspec(naked) void FxParticleNative00581ecc(){__asm {
    cmp dword ptr [ecx + 0x18], 0
    je fxParticle_00581ef0
    mov edx, dword ptr [ecx + 0x28]
    test edx, edx
    je fxParticle_00581ef0
    cmp dword ptr [ecx + 0x1c], 0
    je fxParticle_00581ef0
    mov eax, dword ptr [edx]
    push 0x3d
    push 0x50
    push dword ptr [ecx + 0x14]
    push dword ptr [ecx + 0x10]
    mov ecx, edx
    call dword ptr [eax + 0x28]
fxParticle_00581ef0:
    ret 
}}
__declspec(naked) void FxParticleNative00581ef4(){__asm {
    push ebp
    mov eax, ecx
    cmp dword ptr [eax + 0x18], 0
    je fxParticle_00581f1c
    mov ecx, dword ptr [eax + 0x28]
    test ecx, ecx
    je fxParticle_00581f1c
    mov ebp, dword ptr [eax + 0x1c]
    test ebp, ebp
    je fxParticle_00581f1c
    mov eax, dword ptr [ecx]
    mov edx, 1
    push edx
    push edx
    push 0
    push ebp
    push 0x3d
    call dword ptr [eax + 0x2c]
fxParticle_00581f1c:
    pop ebp
    ret 
}}
__declspec(naked) void FxParticleNative00581f20(){__asm {
    push edi
    push esi
    push ebp
    push ebx
    sub esp, 0x7c
    mov ebx, ecx
    mov ebp, dword ptr [esp + 0x90]
    cmp ebp, dword ptr [ebx + 0x20]
    je fxParticle_00582109
    cmp ebp, dword ptr [ebx + 0x24]
    je fxParticle_00581f48
fxParticle_00581f3e:
    add esp, 0x7c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_00581f48:
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x50]
    mov ecx, ebp
    push eax
    push 0
    call dword ptr [edx + 0x18]
    mov esi, dword ptr [esp + 0x50]
    mov eax, dword ptr [ebx + 0x14]
    cmp esi, eax
    je fxParticle_005820e5
    test esi, esi
    jle fxParticle_00581f8e
    lea eax, [esi + esi*4]
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b6a30
    call FxParticleCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push eax
    call dword ptr [edx + 0x10]
    mov edi, eax
    test edi, edi
    jne fxParticle_00581f89
    xor edi, edi
fxParticle_00581f89:
    mov eax, dword ptr [ebx + 0x14]
    jmp fxParticle_00581f90
fxParticle_00581f8e:
    xor edi, edi
fxParticle_00581f90:
    mov edx, esi
    cmp eax, esi
    jge fxParticle_00581f98
    mov edx, eax
fxParticle_00581f98:
    xor ecx, ecx
    test edx, edx
    jle fxParticle_00582064
    lea eax, [ecx + ecx*4]
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    mov dword ptr [esp + 0x78], eax
    lea eax, [ecx + ecx*4]
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, edi
    mov dword ptr [esp + 0x5c], edi
    mov dword ptr [esp + 0x60], esi
    mov esi, dword ptr [esp + 0x78]
fxParticle_00581fca:
    mov ebp, esi
    add ebp, dword ptr [ebx + 0x10]
    mov edi, dword ptr [ebp]
    mov dword ptr [eax], edi
    mov edi, dword ptr [ebp + 4]
    mov dword ptr [eax + 4], edi
    mov edi, dword ptr [ebp + 8]
    mov dword ptr [eax + 8], edi
    mov edi, dword ptr [ebp + 0xc]
    mov dword ptr [eax + 0xc], edi
    mov edi, dword ptr [ebp + 0x10]
    mov dword ptr [eax + 0x10], edi
    mov edi, dword ptr [ebp + 0x14]
    mov dword ptr [eax + 0x14], edi
    mov edi, dword ptr [ebp + 0x18]
    mov dword ptr [eax + 0x18], edi
    mov edi, dword ptr [ebp + 0x1c]
    mov dword ptr [eax + 0x1c], edi
    mov edi, dword ptr [ebp + 0x20]
    mov dword ptr [eax + 0x20], edi
    mov edi, dword ptr [ebp + 0x24]
    mov dword ptr [eax + 0x24], edi
    mov edi, dword ptr [ebp + 0x28]
    mov dword ptr [eax + 0x28], edi
    mov edi, dword ptr [ebp + 0x2c]
    mov dword ptr [eax + 0x2c], edi
    mov edi, dword ptr [ebp + 0x30]
    mov dword ptr [eax + 0x30], edi
    mov edi, dword ptr [ebp + 0x34]
    mov dword ptr [eax + 0x34], edi
    mov edi, dword ptr [ebp + 0x38]
    mov dword ptr [eax + 0x38], edi
    mov edi, dword ptr [ebp + 0x3c]
    mov dword ptr [eax + 0x3c], edi
    mov edi, dword ptr [ebp + 0x40]
    mov dword ptr [eax + 0x40], edi
    mov edi, dword ptr [ebp + 0x44]
    mov dword ptr [eax + 0x44], edi
    mov edi, dword ptr [ebp + 0x48]
    mov ebp, dword ptr [ebp + 0x4c]
    mov dword ptr [eax + 0x48], edi
    mov dword ptr [eax + 0x4c], ebp
    add esi, 0x50
    add eax, 0x50
    inc ecx
    cmp ecx, edx
    jl fxParticle_00581fca
    mov edi, dword ptr [esp + 0x5c]
    mov esi, dword ptr [esp + 0x60]
    mov ebp, dword ptr [esp + 0x90]
fxParticle_00582064:
    cmp edx, esi
    jge fxParticle_005820d1
    mov eax, esi
    sub eax, edx
    cmp eax, 6
    jl fxParticle_005820b5
    lea ecx, [esi - 6]
    lea eax, [edx + edx*4]
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    mov dword ptr [esp + 0x58], ebx
    mov ebx, 0xbf800000
fxParticle_00582088:
    mov dword ptr [eax + edi + 0x14], ebx
    add edx, 5
    mov dword ptr [eax + edi + 0x64], ebx
    mov dword ptr [eax + edi + 0xb4], ebx
    mov dword ptr [eax + edi + 0x104], ebx
    mov dword ptr [eax + edi + 0x154], ebx
    add eax, 0x190
    cmp edx, ecx
    jle fxParticle_00582088
    mov ebx, dword ptr [esp + 0x58]
fxParticle_005820b5:
    lea eax, [edx + edx*4]
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    mov ecx, 0xbf800000
fxParticle_005820c5:
    mov dword ptr [eax + edi + 0x14], ecx
    add eax, 0x50
    inc edx
    cmp edx, esi
    jl fxParticle_005820c5
fxParticle_005820d1:
    mov ecx, dword ptr [ebx + 0x10]
    test ecx, ecx
    je fxParticle_005820df
    je fxParticle_005820df
    call FxParticleReleaseAny
fxParticle_005820df:
    mov dword ptr [ebx + 0x10], edi
    mov dword ptr [ebx + 0x14], esi
fxParticle_005820e5:
    mov eax, dword ptr [ebp]
    mov ecx, ebp
    push 2
    call dword ptr [eax + 0x2c]
    mov dword ptr [ebx + 0x28], eax
    mov eax, dword ptr [ebp]
    mov ecx, ebp
    push 1
    call dword ptr [eax + 0x2c]
    mov dword ptr [ebx + 0x1c], eax
    add esp, 0x7c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_00582109:
    mov dword ptr [esp + 0x54], 0
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x54]
    push eax
    mov ecx, ebp
    push 0x6e777073
    call dword ptr [edx + 0x18]
    cmp dword ptr [esp + 0x54], 0
    jle fxParticle_00581f3e
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x28]
    mov ecx, ebp
    push eax
    push 0x20736f70
    call dword ptr [edx + 0x24]
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x18]
    mov ecx, ebp
    push eax
    push 0x20746f72
    call dword ptr [edx + 0x28]
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0xc]
    mov ecx, ebp
    push eax
    push 0x206c6576
    call dword ptr [edx + 0x24]
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x4c]
    mov ecx, ebp
    push eax
    push 0x206c6f63
    call dword ptr [edx + 0x34]
    mov edx, dword ptr [ebp]
    lea eax, [esp]
    mov ecx, ebp
    push eax
    push 0x6c657677
    call dword ptr [edx + 0x24]
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x48]
    mov ecx, ebp
    push eax
    push 0x657a6973
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x44]
    mov ecx, ebp
    push eax
    push 0x6566696c
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x40]
    mov ecx, ebp
    push eax
    push 0x76617267
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x3c]
    mov ecx, ebp
    push eax
    push 0x63736976
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x38]
    mov ecx, ebp
    push eax
    push 0x73697677
    call dword ptr [edx + 0x1c]
    mov edx, dword ptr [ebp]
    lea eax, [esp + 0x34]
    mov ecx, ebp
    push eax
    push 0x206d7266
    call dword ptr [edx + 0x18]
    mov ebp, dword ptr [esp + 0x4c]
    mov eax, dword ptr [esp + 0x44]
    mov edx, dword ptr [esp + 0x40]
    mov dword ptr [esp + 0x78], ebp
    mov ebp, dword ptr [esp + 0x48]
    mov esi, dword ptr [esp + 0x3c]
    mov dword ptr [esp + 0x74], eax
    mov edi, dword ptr [esp + 0x38]
    mov eax, dword ptr [esp + 0x34]
    mov dword ptr [esp + 0x6c], edx
    xor ecx, ecx
    mov edx, dword ptr [ebx + 0x14]
    mov dword ptr [esp + 0x5c], esi
    test edx, edx
    mov dword ptr [esp + 0x60], edi
    mov dword ptr [esp + 0x70], eax
    jle fxParticle_00581f3e
    mov eax, dword ptr [ebx + 0x10]
    mov dword ptr [esp + 0x64], eax
    fld dword ptr [FxParticleConstant008fcd4c]
    mov edi, eax
fxParticle_00582243:
    lea esi, [ecx + ecx*4]
    add esi, esi
    fcom dword ptr [edi + esi*8 + 0x14]
    fnstsw ax
    sahf 
    ja fxParticle_00582262
    inc ecx
    cmp ecx, edx
    jl fxParticle_00582243
    fstp st(0)
    add esp, 0x7c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
fxParticle_00582262:
    fstp st(0)
    mov dword ptr [esp + 0x68], esi
    mov esi, dword ptr [esp + 0x28]
    mov eax, dword ptr [esp + 0x64]
    mov edx, dword ptr [esp + 0x68]
    mov dword ptr [eax + edx*8], esi
    mov edi, dword ptr [esp + 0x2c]
    mov dword ptr [eax + edx*8 + 4], edi
    mov esi, dword ptr [esp + 0x30]
    mov dword ptr [eax + edx*8 + 8], esi
    mov dword ptr [eax + edx*8 + 0xc], ebp
    mov ebp, dword ptr [esp + 0x78]
    mov dword ptr [eax + edx*8 + 0x10], ebp
    mov ebp, dword ptr [esp + 0x74]
    mov dword ptr [eax + edx*8 + 0x14], ebp
    mov ebp, dword ptr [esp + 0x18]
    mov dword ptr [eax + edx*8 + 0x18], ebp
    mov ebp, dword ptr [esp + 0x1c]
    mov dword ptr [eax + edx*8 + 0x1c], ebp
    mov ebp, dword ptr [esp + 0x20]
    mov dword ptr [eax + edx*8 + 0x20], ebp
    mov ebp, dword ptr [esp + 0x24]
    mov dword ptr [eax + edx*8 + 0x24], ebp
    mov ebp, dword ptr [esp + 0x70]
    mov dword ptr [eax + edx*8 + 0x28], ebp
    mov ebp, dword ptr [esp + 0xc]
    mov dword ptr [eax + edx*8 + 0x2c], ebp
    mov ebp, dword ptr [esp + 0x10]
    mov dword ptr [eax + edx*8 + 0x30], ebp
    mov ebp, dword ptr [esp + 0x14]
    mov dword ptr [eax + edx*8 + 0x34], ebp
    mov ebp, dword ptr [esp]
    mov dword ptr [eax + edx*8 + 0x38], ebp
    mov ebp, dword ptr [esp + 4]
    mov dword ptr [eax + edx*8 + 0x3c], ebp
    mov ebp, dword ptr [esp + 8]
    mov dword ptr [eax + edx*8 + 0x40], ebp
    mov ebp, dword ptr [esp + 0x6c]
    mov dword ptr [eax + edx*8 + 0x44], ebp
    mov ebp, dword ptr [esp + 0x5c]
    mov dword ptr [eax + edx*8 + 0x48], ebp
    mov ebp, dword ptr [esp + 0x60]
    mov dword ptr [eax + edx*8 + 0x4c], ebp
    inc dword ptr [ebx + 0x18]
    add esp, 0x7c
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 4
}}
