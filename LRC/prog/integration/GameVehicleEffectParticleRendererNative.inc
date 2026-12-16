// Whole pinned SimpleParticleRenderer draw/sort/alternate/pass/flush CFGs.
// All mutable operands borrow native cells; no duplicated shader/texture owner.
alignas(16) static const unsigned char FxParticleRenderConst00905ec8[]={0x00,0x00,0x00,0x00,0x00,0x00,0xf0,0x3f};
alignas(16) static const unsigned char FxParticleRenderConst00905ed4[]={0x00,0x00,0x80,0x3f};
alignas(16) static const unsigned char FxParticleRenderConst00905ed8[]={0x00,0x00,0x00,0x00};
alignas(16) static const unsigned char FxParticleRenderConst00905edc[]={0x00,0x00,0x00,0x3f};
alignas(16) static const unsigned char FxParticleRenderConst00905ee0[]={0x00,0x00,0x80,0xbf};
alignas(16) static const unsigned char FxParticleRenderConst00905ee4[]={0x00,0x00,0x00,0x40};
alignas(16) static const unsigned char FxParticleRenderConst00905ee8[]={0x00,0x00,0x00,0xc0};
void FxParticleRenderNative0073a500();
void FxParticleRenderNative0073ca0c();
void FxParticleRenderNative0073cb5c();
void FxParticleRenderNative0073dc4c();
void FxParticleRenderNative0073dc9c();
void FxParticleRenderNative0073dd30();
__declspec(naked) void FxParticleRenderNative0073a500(){__asm {
    push edi
    push esi
    push ebp
    push ebx
    sub esp, 0x160
    mov esi, ecx
    mov ebx, dword ptr [esp + 0x174]
    mov ebp, dword ptr [esp + 0x178]
    movzx edi, byte ptr [esp + 0x17c]
    cmp dword ptr [esi + 0x20], 0
    je fxParticleRender_0073a52e
    cmp dword ptr [esi + 0x24], 0
    jne fxParticleRender_0073a53b
fxParticleRender_0073a52e:
    add esp, 0x160
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 0x14
fxParticleRender_0073a53b:
    mov edx, dword ptr [esi + 0x2c]
    and ebx, edx
    test ebp, ebp
    je fxParticleRender_0073a582
    mov edi, dword ptr [ebp]
    lea edx, [esp + 0x180]
    lea eax, [esp + 0x184]
    push eax
    mov ecx, ebp
    push edx
    call dword ptr [edi + 0x30]
    movzx eax, al
    test eax, eax
    jne fxParticleRender_0073a576
    mov eax, 1
    mov dword ptr [esp + 0x184], eax
    mov dword ptr [esp + 0x180], eax
fxParticleRender_0073a576:
    mov eax, dword ptr [ebp]
    mov ecx, ebp
    call dword ptr [eax + 0x34]
    mov edi, eax
    jmp fxParticleRender_0073a59b
fxParticleRender_0073a582:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    cmp ecx, ebp
    je fxParticleRender_0073a59b
    mov edx, dword ptr [ecx]
    call dword ptr [edx + 0x2c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
fxParticleRender_0073a59b:
    and edi, 0xff
    test edi, edi
    mov dword ptr [esp + 0x84], edi
    je fxParticleRender_0073a701
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26ac
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
    mov edi, dword ptr [esi + 0x24]
    test edi, edi
    jle fxParticleRender_0073c9e2
    mov ecx, edi
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26b8
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    cmp ecx, eax
    jg fxParticleRender_0073a5db
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26bc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], ecx
    pop eax
    jmp fxParticleRender_0073a664
fxParticleRender_0073a5db:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26bc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
    jle fxParticleRender_0073a606
    add ecx, 0x1f
    mov eax, 0x80000001
    imul ecx
    add edx, ecx
    sar edx, 4
    sar ecx, 0x1f
    sub edx, ecx
    add edx, edx
    add edx, edx
    add edx, edx
    add edx, edx
    lea ecx, [edx + edx]
fxParticleRender_0073a606:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26c4
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    add ecx, ecx
    mov eax, dword ptr [edx]
    mov dword ptr [esp + 0xac], edx
    push ecx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26c0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    mov ecx, edx
    call dword ptr [eax + 0x20]
    mov dword ptr [esp + 0xa8], eax
    mov ecx, dword ptr [esp + 0xac]
    mov eax, dword ptr [ecx]
    mov edx, dword ptr [esp + 0xa8]
    push edx
    call dword ptr [eax + 8]
    mov edx, dword ptr [esp + 0xa8]
    test edx, edx
    je fxParticleRender_0073c9b3
    shr eax, 1
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26b8
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    mov eax, edx
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26c0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26bc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    add dword ptr [eax], edi
    pop eax
    mov edi, dword ptr [esi + 0x24]
fxParticleRender_0073a664:
    test edi, edi
    jle fxParticleRender_0073a701
    mov ecx, edi
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26a8
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26ac
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    add ecx, dword ptr [eax]
    pop eax
    cmp ecx, eax
    jg fxParticleRender_0073a685
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26ac
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], ecx
    pop eax
    jmp fxParticleRender_0073a701
fxParticleRender_0073a685:
    jle fxParticleRender_0073a6a6
    add ecx, 0x1f
    mov eax, 0x80000001
    imul ecx
    add edx, ecx
    sar edx, 4
    sar ecx, 0x1f
    sub edx, ecx
    add edx, edx
    add edx, edx
    add edx, edx
    add edx, edx
    lea ecx, [edx + edx]
fxParticleRender_0073a6a6:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26b4
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    add ecx, ecx
    mov eax, dword ptr [edx]
    mov dword ptr [esp + 0xac], edx
    push ecx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26b0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    mov ecx, edx
    call dword ptr [eax + 0x20]
    mov dword ptr [esp + 0xa8], eax
    mov ecx, dword ptr [esp + 0xac]
    mov eax, dword ptr [ecx]
    mov edx, dword ptr [esp + 0xa8]
    push edx
    call dword ptr [eax + 8]
    mov edx, dword ptr [esp + 0xa8]
    test edx, edx
    je fxParticleRender_0073c987
    shr eax, 1
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26a8
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    mov eax, edx
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26b0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26ac
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    add dword ptr [eax], edi
    pop eax
fxParticleRender_0073a701:
    mov eax, 1
    mov edx, dword ptr [esp + 0x180]
    cmp edx, 1
    jge fxParticleRender_0073a714
    mov edx, eax
fxParticleRender_0073a714:
    mov edi, dword ptr [esp + 0x184]
    cmp edi, 1
    mov dword ptr [esp + 0x180], edx
    jge fxParticleRender_0073a729
    mov edi, eax
fxParticleRender_0073a729:
    mov dword ptr [esp + 0x184], edi
    cmp edx, 1
    je fxParticleRender_0073c960
fxParticleRender_0073a739:
    mov dword ptr [esp + 0x108], edx
    mov eax, dword ptr [esp + 0x184]
    test edx, edx
    jg fxParticleRender_0073a75b
    mov edx, 1
    mov dword ptr [esp + 0x108], 1
fxParticleRender_0073a75b:
    test eax, eax
    jle fxParticleRender_0073a768
    mov dword ptr [esp + 0x10c], eax
    jmp fxParticleRender_0073a773
fxParticleRender_0073a768:
    mov dword ptr [esp + 0x10c], 1
fxParticleRender_0073a773:
    fld qword ptr [FxParticleRenderConst00905ec8]
    mov dword ptr [esp], edx
    fild dword ptr [esp]
    fdivr st(0), st(1)
    fstp dword ptr [esp + 0xe8]
    fild dword ptr [esp + 0x10c]
    fdivp st(1), st(0)
    fstp dword ptr [esp + 0xec]
fxParticleRender_0073a798:
    mov eax, ebx
    and eax, 0x110
    mov dword ptr [esp + 0x80], eax
    je fxParticleRender_0073a7bc
    mov eax, 0x102
    mov edx, 0x14
    mov dword ptr [esp + 0x5c], eax
    mov dword ptr [esp + 0x7c], edx
    jmp fxParticleRender_0073a7ce
fxParticleRender_0073a7bc:
    mov eax, 0x104
    mov edx, 0x18
    mov dword ptr [esp + 0x5c], eax
    mov dword ptr [esp + 0x7c], edx
fxParticleRender_0073a7ce:
    test bl, 4
    je fxParticleRender_0073a7dd
    or dword ptr [esp + 0x5c], 0x40
    add dword ptr [esp + 0x7c], 4
fxParticleRender_0073a7dd:
    mov edi, dword ptr [esi + 0x24]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26e8
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp edi, dword ptr [eax]
    pop eax
    jg fxParticleRender_0073a7fc
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26ec
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edi
    pop eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26f0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    mov dword ptr [esp + 0x9c], eax
    jmp fxParticleRender_0073a859
fxParticleRender_0073a7fc:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26f4
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    lea edx, [edi + edi]
    add edx, edx
    mov dword ptr [esp + 0xac], ecx
    mov eax, dword ptr [ecx]
    push edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26f0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    call dword ptr [eax + 0x20]
    mov dword ptr [esp + 0x9c], eax
    mov ecx, dword ptr [esp + 0xac]
    mov eax, dword ptr [ecx]
    mov edx, dword ptr [esp + 0x9c]
    push edx
    call dword ptr [eax + 8]
    mov edx, dword ptr [esp + 0x9c]
    test edx, edx
    je fxParticleRender_0073c94f
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26ec
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edi
    pop eax
    shr eax, 2
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26e8
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    mov eax, edx
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26f0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
fxParticleRender_0073a859:
    xor eax, eax
    mov edx, dword ptr [esi + 0x20]
    test bl, 0x10
    mov dword ptr [esp + 0x88], eax
    mov dword ptr [esp + 0x78], edx
    mov edx, 0xc
    je fxParticleRender_0073a887
    and ebx, 0xfffffeff
    mov eax, ebx
    and eax, 0x110
    mov dword ptr [esp + 0x80], eax
fxParticleRender_0073a887:
    mov dword ptr [esp + 0x74], eax
    mov eax, dword ptr [esi + 0x2c]
    test al, 1
    je fxParticleRender_0073a8a2
    mov edx, dword ptr [esp + 0x78]
    lea edi, [edx + 0xc]
    mov edx, 0x10
    mov dword ptr [esp + 0x74], edi
fxParticleRender_0073a8a2:
    test al, 2
    mov dword ptr [esp + 0x70], edi
    je fxParticleRender_0073a8b8
    mov edi, dword ptr [esp + 0x78]
    lea edi, [edx + edi]
    add edx, 4
    mov dword ptr [esp + 0x70], edi
fxParticleRender_0073a8b8:
    test al, 4
    mov dword ptr [esp + 0x6c], edi
    je fxParticleRender_0073a8ce
    mov edi, dword ptr [esp + 0x78]
    lea edi, [edx + edi]
    add edx, 4
    mov dword ptr [esp + 0x6c], edi
fxParticleRender_0073a8ce:
    test al, 8
    mov dword ptr [esp + 0xa0], edi
    je fxParticleRender_0073a8ea
    mov edi, dword ptr [esp + 0x78]
    lea edi, [edx + edi]
    add edx, 4
    mov dword ptr [esp + 0xa0], edi
fxParticleRender_0073a8ea:
    test al, 0x10
    je fxParticleRender_0073a8fe
    mov edi, dword ptr [esp + 0x78]
    lea edi, [edx + edi]
    add edx, 0x10
    mov dword ptr [esp + 0x64], edi
    jmp fxParticleRender_0073a915
fxParticleRender_0073a8fe:
    test ah, 1
    mov dword ptr [esp + 0x64], edi
    je fxParticleRender_0073a915
    mov edi, dword ptr [esp + 0x78]
    lea edi, [edx + edi]
    add edx, 0x18
    mov dword ptr [esp + 0x64], edi
fxParticleRender_0073a915:
    test eax, 0xa0
    mov dword ptr [esp + 0x68], edi
    je fxParticleRender_0073a92e
    mov edi, dword ptr [esp + 0x78]
    lea edi, [edx + edi]
    add edx, 4
    mov dword ptr [esp + 0x68], edi
fxParticleRender_0073a92e:
    test ah, 2
    je fxParticleRender_0073a941
    mov edi, dword ptr [esp + 0x78]
    lea edi, [edx + edi]
    add edx, 8
    mov dword ptr [esp + 0x68], edi
fxParticleRender_0073a941:
    test al, 0x40
    mov dword ptr [esp + 0xa4], edi
    je fxParticleRender_0073a95a
    mov eax, dword ptr [esp + 0x78]
    lea edx, [edx + eax]
    mov dword ptr [esp + 0xa4], edx
fxParticleRender_0073a95a:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    lea eax, [esp + 0x11c]
    push eax
    call dword ptr [edx + 0x110]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    lea edx, [esp + 0x14c]
    push edx
    lea edi, [esp + 0x154]
    push edi
    lea edx, [esp + 0x120]
    push edx
    lea edx, [esp + 0x120]
    push edx
    call dword ptr [eax + 0x11c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26dc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
    fldz 
    fldz 
    fxch st(1)
    fstp dword ptr [esp + 0x54]
    fldz 
    fldz 
    fxch st(2)
    fstp dword ptr [esp + 0x50]
    fldz 
    fldz 
    fxch st(2)
    fstp dword ptr [esp + 0x44]
    fldz 
    fldz 
    fxch st(4)
    fstp dword ptr [esp + 0x38]
    mov eax, dword ptr [esp + 0x80]
    test eax, eax
    fxch st(1)
    fstp dword ptr [esp + 0x48]
    fxch st(1)
    fstp dword ptr [esp + 0x4c]
    fstp dword ptr [esp + 0x3c]
    fstp dword ptr [esp + 0x40]
    je fxParticleRender_0073a9f7
    mov edi, dword ptr [esi + 0x24]
    jmp fxParticleRender_0073ab8d
fxParticleRender_0073a9f7:
    mov edx, 1
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    lea edi, [esp + 0xe4]
    mov dword ptr [esp + 0x100], edx
    mov dword ptr [esp + 0xfc], edx
    mov eax, dword ptr [ecx]
    push edi
    lea edx, [esp + 0xe4]
    push edx
    lea edx, [esp + 0x104]
    push edx
    lea edx, [esp + 0x10c]
    push edx
    lea edx, [esp + 0x108]
    push edx
    lea edx, [esp + 0x108]
    push edx
    call dword ptr [eax + 0x124]
    mov eax, dword ptr [esp + 0xf4]
    mov edx, dword ptr [esp + 0xf8]
    mov edi, dword ptr [esp + 0xfc]
    fild dword ptr [esp + 0xf4]
    add edx, edi
    neg edi
    fst dword ptr [esp + 0x40]
    fild dword ptr [esp + 0xf8]
    fst dword ptr [esp + 0x3c]
    add eax, dword ptr [esp + 0x100]
    mov dword ptr [esp + 8], eax
    fild dword ptr [esp + 8]
    fstp dword ptr [esp + 0x4c]
    mov dword ptr [esp + 8], edx
    fild dword ptr [esp + 8]
    fstp dword ptr [esp + 0x48]
    fild dword ptr [esp + 0x100]
    fmul dword ptr [FxParticleRenderConst00905edc]
    fld dword ptr [esp + 0x114]
    fmul st(0), st(1)
    fxch st(3)
    faddp st(1), st(0)
    fxch st(2)
    fstp dword ptr [esp + 0x114]
    mov dword ptr [esp + 8], edi
    fild dword ptr [esp + 8]
    mov edi, dword ptr [esi + 0x24]
    test edi, edi
    fmul dword ptr [FxParticleRenderConst00905edc]
    fmul dword ptr [esp + 0x118]
    fstp dword ptr [esp + 0x118]
    fxch st(1)
    fstp dword ptr [esp + 0x38]
    fild dword ptr [esp + 0xfc]
    fmul dword ptr [FxParticleRenderConst00905edc]
    faddp st(1), st(0)
    fstp dword ptr [esp + 0x44]
    fld dword ptr [esp + 0x150]
    fld dword ptr [esp + 0x14c]
    fld st(0)
    fsub st(0), st(2)
    fdivp st(1), st(0)
    fst dword ptr [esp + 0x50]
    fmulp st(1), st(0)
    fstp dword ptr [esp + 0x54]
    jle fxParticleRender_0073ab83
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26cc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    lea edx, [edi + eax]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26c8
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp edx, dword ptr [eax]
    pop eax
    jle fxParticleRender_0073ab83
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26d4
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    add eax, eax
    add eax, eax
    mov dword ptr [esp + 0xac], ecx
    add eax, eax
    add eax, eax
    add edi, edi
    add edi, edi
    add edi, edi
    add edi, edi
    add eax, edi
    mov edx, dword ptr [ecx]
    push eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26d0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    call dword ptr [edx + 0x20]
    mov dword ptr [esp + 0xa8], eax
    mov ecx, dword ptr [esp + 0xac]
    mov edx, dword ptr [ecx]
    push eax
    call dword ptr [edx + 8]
    mov edx, dword ptr [esp + 0xa8]
    test edx, edx
    je fxParticleRender_0073c947
    shr eax, 4
    mov edi, dword ptr [esi + 0x24]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26c8
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    mov eax, edx
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26d0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
fxParticleRender_0073ab83:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26cc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
fxParticleRender_0073ab8d:
    push edi
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26f8
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, eax
    pop eax
    call FxParticleRenderResizeBits
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26fc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    add eax, 0x1f
    sar eax, 5
    add eax, eax
    add eax, eax
    push eax
    push 0
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2700
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    call FxParticleRenderMemset
    add esp, 0xc
    mov eax, dword ptr [esp + 0x74]
    mov edx, dword ptr [esp + 0x70]
    mov edi, dword ptr [esp + 0x78]
    mov dword ptr [esp + 0x98], eax
    mov eax, dword ptr [esi + 0x24]
    test eax, eax
    mov dword ptr [esp + 0xa8], edx
    mov dword ptr [esp + 0xac], edi
    mov edi, 0
    jle fxParticleRender_0073bf31
    mov edx, ebx
    and edx, 8
    mov dword ptr [esp + 0x58], eax
    mov dword ptr [esp + 0x8c], edx
    mov dword ptr [esp + 0x30], ebx
    mov ebx, dword ptr [esp + 0xac]
    mov dword ptr [esp + 0x28], ebp
    mov ebp, dword ptr [esp + 0xa4]
    mov dword ptr [esp + 0x2c], esi
    mov esi, dword ptr [esp + 0xa0]
fxParticleRender_0073ac1a:
    mov eax, dword ptr [esp + 0x8c]
    test eax, eax
    je fxParticleRender_0073ac46
    fld dword ptr [esi]
    mov edx, dword ptr [esp + 0x2c]
    fcom dword ptr [edx + 0xc]
    fnstsw ax
    sahf 
    jae fxParticleRender_0073ac3a
    fstp st(0)
    jmp fxParticleRender_0073b0ea
fxParticleRender_0073ac3a:
    fcomp dword ptr [edx + 0x10]
    fnstsw ax
    sahf 
    jae fxParticleRender_0073b0ea
fxParticleRender_0073ac46:
    mov eax, dword ptr [esp + 0x30]
    test al, 0x40
    je fxParticleRender_0073ac5b
    test dword ptr [ebp], 0x10000
    jne fxParticleRender_0073b0ea
fxParticleRender_0073ac5b:
    mov eax, dword ptr [ebx]
    fld dword ptr [ebx]
    mov dword ptr [esp + 0x154], eax
    mov edx, dword ptr [ebx + 4]
    fld dword ptr [ebx + 4]
    mov dword ptr [esp + 0x158], edx
    mov eax, dword ptr [ebx + 8]
    fld dword ptr [ebx + 8]
    mov dword ptr [esp + 0x15c], eax
    mov eax, dword ptr [esp + 0x80]
    test eax, eax
    fld dword ptr [esp + 0x124]
    fmul st(0), st(3)
    fadd dword ptr [esp + 0x148]
    fld dword ptr [esp + 0x130]
    fmul st(0), st(3)
    faddp st(1), st(0)
    fld dword ptr [esp + 0x13c]
    fmul st(0), st(2)
    faddp st(1), st(0)
    fstp dword ptr [esp + 0x60]
    je fxParticleRender_0073ad2d
    fstp st(0)
    fstp st(0)
    fstp st(0)
    mov eax, dword ptr [esp + 0x30]
    test al, 1
    je fxParticleRender_0073acce
    mov eax, dword ptr [esp + 0x98]
    fld dword ptr [eax]
    jmp fxParticleRender_0073acd5
fxParticleRender_0073acce:
    mov eax, dword ptr [esp + 0x2c]
    fld dword ptr [eax + 8]
fxParticleRender_0073acd5:
    mov eax, dword ptr [esp + 0x30]
    test al, 2
    je fxParticleRender_0073acf7
    mov edx, dword ptr [esp + 0xa8]
    fld dword ptr [edx]
    fcom dword ptr [FxParticleRenderConst00905ed4]
    fnstsw ax
    sahf 
    jbe fxParticleRender_0073c9f1
    fmulp st(1), st(0)
fxParticleRender_0073acf7:
    fld st(0)
    fsubr dword ptr [esp + 0x150]
    fld dword ptr [esp + 0x60]
    fcompp 
    fnstsw ax
    sahf 
    jae fxParticleRender_0073ad12
    fstp st(0)
    jmp fxParticleRender_0073b0ea
fxParticleRender_0073ad12:
    fadd dword ptr [esp + 0x14c]
    fld dword ptr [esp + 0x60]
    fcompp 
    fnstsw ax
    sahf 
    ja fxParticleRender_0073b0ea
    jmp fxParticleRender_0073afb7
fxParticleRender_0073ad2d:
    fld dword ptr [esp + 0x60]
    fcomp dword ptr [esp + 0x150]
    fnstsw ax
    sahf 
    jae fxParticleRender_0073ad48
    fstp st(0)
    fstp st(0)
    fstp st(0)
    jmp fxParticleRender_0073b0ea
fxParticleRender_0073ad48:
    fld dword ptr [esp + 0x60]
    fcomp dword ptr [esp + 0x14c]
    fnstsw ax
    sahf 
    jbe fxParticleRender_0073ad63
    fstp st(0)
    fstp st(0)
    fstp st(0)
    jmp fxParticleRender_0073b0ea
fxParticleRender_0073ad63:
    mov eax, dword ptr [esp + 0x30]
    test al, 1
    je fxParticleRender_0073ad76
    mov eax, dword ptr [esp + 0x98]
    fld dword ptr [eax]
    jmp fxParticleRender_0073ad7d
fxParticleRender_0073ad76:
    mov eax, dword ptr [esp + 0x2c]
    fld dword ptr [eax + 8]
fxParticleRender_0073ad7d:
    fld st(0)
    mov eax, dword ptr [esp + 0x30]
    test al, 2
    je fxParticleRender_0073ad94
    fstp st(0)
    fld st(0)
    mov eax, dword ptr [esp + 0xa8]
    fmul dword ptr [eax]
fxParticleRender_0073ad94:
    fld dword ptr [esp + 0x11c]
    fmul st(0), st(5)
    fadd dword ptr [esp + 0x140]
    fld dword ptr [esp + 0x128]
    fmul st(0), st(5)
    faddp st(1), st(0)
    fld dword ptr [esp + 0x134]
    fmul st(0), st(4)
    faddp st(1), st(0)
    fld dword ptr [esp + 0x120]
    fmulp st(6), st(0)
    fxch st(5)
    fadd dword ptr [esp + 0x144]
    fld dword ptr [esp + 0x12c]
    fmulp st(5), st(0)
    faddp st(4), st(0)
    fld dword ptr [esp + 0x138]
    fmulp st(3), st(0)
    fxch st(2)
    faddp st(3), st(0)
    fld dword ptr [esp + 0x114]
    fld dword ptr [esp + 0x60]
    fdiv st(1), st(0)
    fxch st(1)
    fmul st(5), st(0)
    fmulp st(2), st(0)
    fxch st(4)
    fadd dword ptr [esp + 0x38]
    fld st(0)
    fadd st(0), st(2)
    fld dword ptr [esp + 0x118]
    fdivrp st(6), st(0)
    fxch st(4)
    fmul st(0), st(5)
    fadd dword ptr [esp + 0x44]
    fxch st(5)
    fmulp st(3), st(0)
    fld dword ptr [esp + 0x40]
    fcomp st(4)
    fxch st(3)
    fstp st(0)
    fnstsw ax
    sahf 
    jbe fxParticleRender_0073ae32
    fstp st(3)
    fstp st(1)
    fstp st(0)
    fstp st(0)
    jmp fxParticleRender_0073b0ea
fxParticleRender_0073ae32:
    fld st(2)
    fsub st(0), st(1)
    fld dword ptr [esp + 0x4c]
    fcompp 
    fnstsw ax
    sahf 
    jae fxParticleRender_0073ae4e
    fstp st(3)
    fstp st(1)
    fstp st(0)
    fstp st(0)
    jmp fxParticleRender_0073b0ea
fxParticleRender_0073ae4e:
    fld st(3)
    fsub st(0), st(2)
    fld dword ptr [esp + 0x3c]
    fcompp 
    fnstsw ax
    sahf 
    jbe fxParticleRender_0073ae6a
    fstp st(3)
    fstp st(1)
    fstp st(0)
    fstp st(0)
    jmp fxParticleRender_0073b0ea
fxParticleRender_0073ae6a:
    fld st(3)
    fadd st(0), st(2)
    fld dword ptr [esp + 0x48]
    fcompp 
    fnstsw ax
    sahf 
    jae fxParticleRender_0073ae86
    fstp st(3)
    fstp st(1)
    fstp st(0)
    fstp st(0)
    jmp fxParticleRender_0073b0ea
fxParticleRender_0073ae86:
    fxch st(2)
    fstp dword ptr [esp + 0xd0]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26cc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    lea edx, [eax + 1]
    fxch st(2)
    fstp dword ptr [esp + 0xd4]
    fstp dword ptr [esp + 0xd8]
    fstp dword ptr [esp + 0xdc]
    mov dword ptr [esp + 0x58], eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26c8
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    cmp edx, eax
    jg fxParticleRender_0073af06
    mov eax, dword ptr [esp + 0x58]
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26d0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    add eax, dword ptr [ecx]
    pop ecx
    mov edx, dword ptr [esp + 0xd0]
    mov dword ptr [eax], edx
    mov edx, dword ptr [esp + 0xd4]
    mov dword ptr [eax + 4], edx
    mov edx, dword ptr [esp + 0xd8]
    mov dword ptr [eax + 8], edx
    mov edx, dword ptr [esp + 0xdc]
    mov dword ptr [eax + 0xc], edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26cc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    inc edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26cc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
    jmp fxParticleRender_0073afb7
fxParticleRender_0073af06:
    jle fxParticleRender_0073af26
    mov ecx, dword ptr [esp + 0x58]
    add ecx, 8
    mov eax, 0x80000001
    imul ecx
    add edx, ecx
    sar edx, 2
    sar ecx, 0x1f
    sub edx, ecx
    add edx, edx
    add edx, edx
    add edx, edx
fxParticleRender_0073af26:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26d4
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    add edx, edx
    add edx, edx
    mov dword ptr [esp + 0x34], ecx
    add edx, edx
    add edx, edx
    mov eax, dword ptr [ecx]
    push edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26d0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    call dword ptr [eax + 0x20]
    mov dword ptr [esp + 0x58], eax
    mov ecx, dword ptr [esp + 0x34]
    mov eax, dword ptr [ecx]
    mov edx, dword ptr [esp + 0x58]
    push edx
    call dword ptr [eax + 8]
    mov edx, dword ptr [esp + 0x58]
    test edx, edx
    je fxParticleRender_0073c914
    shr eax, 4
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26cc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26c8
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    mov eax, dword ptr [esp + 0x58]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26d0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    add edx, edx
    add edx, edx
    add edx, edx
    add edx, edx
    add eax, edx
    mov edx, dword ptr [esp + 0xd0]
    mov dword ptr [eax], edx
    mov edx, dword ptr [esp + 0xd4]
    mov dword ptr [eax + 4], edx
    mov edx, dword ptr [esp + 0xd8]
    mov dword ptr [eax + 8], edx
    mov edx, dword ptr [esp + 0xdc]
    mov dword ptr [eax + 0xc], edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26cc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    inc edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26cc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
fxParticleRender_0073afb7:
    mov edx, edi
    sar edx, 5
    mov ecx, edi
    mov eax, 1
    shl eax, cl
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2700
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    or dword ptr [ecx + edx*4], eax
    mov eax, dword ptr [esp + 0x9c]
    fld dword ptr [esp + 0x60]
    fstp dword ptr [eax]
    add eax, 4
    mov dword ptr [esp + 0x9c], eax
    mov eax, dword ptr [esp + 0x84]
    inc dword ptr [esp + 0x88]
    test eax, eax
    jne fxParticleRender_0073b007
    mov eax, dword ptr [esp + 0x2c]
    mov edx, dword ptr [eax + 0x24]
    mov dword ptr [esp + 0x58], edx
    jmp fxParticleRender_0073b0ea
fxParticleRender_0073b007:
    mov word ptr [esp + 0x104], di
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26dc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    lea edx, [eax + 1]
    mov dword ptr [esp + 0x58], eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26d8
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    cmp edx, eax
    jg fxParticleRender_0073b058
    mov edx, dword ptr [esp + 0x58]
    add edx, edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26e0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    add edx, dword ptr [eax]
    pop eax
    movzx eax, word ptr [esp + 0x104]
    mov word ptr [edx], ax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26dc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    inc edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26dc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
    mov eax, dword ptr [esp + 0x2c]
    mov edx, dword ptr [eax + 0x24]
    mov dword ptr [esp + 0x58], edx
    jmp fxParticleRender_0073b0ea
fxParticleRender_0073b058:
    jle fxParticleRender_0073b07c
    mov ecx, dword ptr [esp + 0x58]
    add ecx, 0x20
    mov eax, 0x80000001
    imul ecx
    add edx, ecx
    sar edx, 4
    sar ecx, 0x1f
    sub edx, ecx
    add edx, edx
    add edx, edx
    add edx, edx
    add edx, edx
    add edx, edx
fxParticleRender_0073b07c:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26e4
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    add edx, edx
    mov eax, dword ptr [ecx]
    mov dword ptr [esp + 0x58], ecx
    push edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26e0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    call dword ptr [eax + 0x20]
    mov dword ptr [esp + 0x34], eax
    mov ecx, dword ptr [esp + 0x58]
    mov eax, dword ptr [ecx]
    mov edx, dword ptr [esp + 0x34]
    push edx
    call dword ptr [eax + 8]
    mov edx, dword ptr [esp + 0x34]
    test edx, edx
    je fxParticleRender_0073c8d6
    shr eax, 1
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26d8
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    mov eax, edx
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26e0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26dc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    add eax, eax
    add edx, eax
    movzx eax, word ptr [esp + 0x104]
    mov word ptr [edx], ax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26dc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    inc eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26dc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    mov eax, dword ptr [esp + 0x2c]
    mov edx, dword ptr [eax + 0x24]
    mov dword ptr [esp + 0x58], edx
fxParticleRender_0073b0ea:
    inc edi
    mov eax, dword ptr [esp + 0x2c]
    mov edx, dword ptr [eax + 0x28]
    add dword ptr [esp + 0x98], edx
    add ebx, edx
    add esi, edx
    add dword ptr [esp + 0xa8], edx
    add ebp, edx
    mov eax, dword ptr [esp + 0x58]
    cmp edi, eax
    jl fxParticleRender_0073ac1a
    mov ebx, dword ptr [esp + 0x30]
    mov ebp, dword ptr [esp + 0x28]
    mov esi, dword ptr [esp + 0x2c]
    mov eax, dword ptr [esp + 0x88]
    test eax, eax
    je fxParticleRender_0073bf31
    mov eax, dword ptr [esp + 0x84]
    test eax, eax
    je fxParticleRender_0073b380
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26c0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    mov edx, dword ptr [esp + 0x88]
    test edx, edx
    mov dword ptr [esp + 0xa0], eax
    mov eax, 0
    jle fxParticleRender_0073b17d
    mov edx, dword ptr [esp + 0xa0]
    mov edi, dword ptr [esp + 0x88]
fxParticleRender_0073b166:
    mov word ptr [edx], ax
    add edx, 2
    inc eax
    cmp eax, edi
    jl fxParticleRender_0073b166
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26c0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    mov dword ptr [esp + 0xa0], eax
fxParticleRender_0073b17d:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26f0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    mov edx, dword ptr [esp + 0xa0]
    test edx, edx
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b276c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    je fxParticleRender_0073b348
    mov eax, dword ptr [esp + 0x88]
    cmp eax, 2
    jl fxParticleRender_0073b348
    mov dword ptr [esp + 0x30], ebx
    mov edx, dword ptr [esp + 0x78]
    mov ebx, 1
    mov dword ptr [esp + 0x78], edx
    mov ecx, dword ptr [esp + 0xa0]
    mov dword ptr [esp + 0x9c], ebx
    movzx edx, word ptr [ecx]
    mov ebx, eax
    mov dword ptr [esp + 0xa8], eax
    sar ebx, 1
    movzx edi, word ptr [ecx + ebx*2]
    mov word ptr [ecx], di
    cmp eax, 1
    mov word ptr [ecx + ebx*2], dx
    movzx edi, word ptr [ecx]
    mov edx, dword ptr [esp + 0x9c]
    mov ebx, dword ptr [esp + 0x30]
    jle fxParticleRender_0073b2a5
    mov dword ptr [esp + 0xac], edi
    mov dword ptr [esp + 0x30], ebx
    mov dword ptr [esp + 0x28], ebp
    mov ebp, eax
    mov dword ptr [esp + 0x2c], esi
    mov esi, ecx
fxParticleRender_0073b20c:
    lea ebx, [edx + edx]
    add ebx, esi
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b276c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    movzx edi, word ptr [ebx]
    mov eax, dword ptr [esp + 0xac]
    mov dword ptr [esp + 0xa4], edi
    fld dword ptr [ecx + edi*4]
    fld dword ptr [ecx + eax*4]
    fcom st(1)
    fnstsw ax
    sahf 
    jb fxParticleRender_0073b282
    fcom st(1)
    fnstsw ax
    sahf 
    jbe fxParticleRender_0073b282
    fstp st(1)
    dec ebp
    cmp edx, ebp
    jge fxParticleRender_0073b3ce
    movzx edi, word ptr [esi + ebp*2]
    fcom dword ptr [ecx + edi*4]
    fnstsw ax
    sahf 
    jae fxParticleRender_0073b257
    fstp st(0)
    jmp fxParticleRender_0073b272
fxParticleRender_0073b257:
    dec ebp
    cmp edx, ebp
    jge fxParticleRender_0073b26c
    movzx edi, word ptr [esi + ebp*2]
    fcom dword ptr [ecx + edi*4]
    fnstsw ax
    sahf 
    jae fxParticleRender_0073b257
    fstp st(0)
    jmp fxParticleRender_0073b272
fxParticleRender_0073b26c:
    fstp st(0)
    movzx edi, word ptr [esi + ebp*2]
fxParticleRender_0073b272:
    mov word ptr [ebx], di
    mov eax, dword ptr [esp + 0xa4]
    mov word ptr [esi + ebp*2], ax
    jmp fxParticleRender_0073b287
fxParticleRender_0073b282:
    fstp st(1)
    fstp st(0)
    inc edx
fxParticleRender_0073b287:
    cmp edx, ebp
    jl fxParticleRender_0073b20c
    mov dword ptr [esp + 0xa8], ebp
    mov ebx, dword ptr [esp + 0x30]
    mov ebp, dword ptr [esp + 0x28]
    mov dword ptr [esp + 0xa0], esi
    mov esi, dword ptr [esp + 0x2c]
fxParticleRender_0073b2a5:
    mov dword ptr [esp + 0x30], ebx
    lea ecx, [edx - 1]
    mov edi, dword ptr [esp + 0xa0]
    mov dword ptr [esp + 0xa4], ecx
    movzx ebx, word ptr [edi]
    movzx eax, word ptr [edi + edx*2 - 2]
    mov word ptr [edi], ax
    cmp ecx, 1
    mov word ptr [edi + edx*2 - 2], bx
    mov ebx, dword ptr [esp + 0x30]
    jle fxParticleRender_0073b329
    mov eax, dword ptr [esp + 0x88]
    sub eax, dword ptr [esp + 0xa8]
    cmp eax, 1
    mov dword ptr [esp + 0xac], eax
    jg fxParticleRender_0073b2fd
    mov ecx, edi
    mov edx, dword ptr [esp + 0xa4]
    call FxParticleRenderNative0073ca0c
    jmp fxParticleRender_0073b348
fxParticleRender_0073b2fd:
    mov ecx, edi
    mov edx, dword ptr [esp + 0xa4]
    call FxParticleRenderNative0073ca0c
    mov ecx, dword ptr [esp + 0xa8]
    add ecx, ecx
    mov edx, dword ptr [esp + 0xac]
    add ecx, dword ptr [esp + 0xa0]
    call FxParticleRenderNative0073ca0c
    jmp fxParticleRender_0073b348
fxParticleRender_0073b329:
    mov edx, dword ptr [esp + 0xa8]
    lea ecx, [edx + edx]
    neg edx
    add ecx, dword ptr [esp + 0xa0]
    add edx, dword ptr [esp + 0x88]
    call FxParticleRenderNative0073ca0c
fxParticleRender_0073b348:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26b0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    xor eax, eax
    mov edi, dword ptr [esp + 0x88]
    test edi, edi
    jle fxParticleRender_0073b380
    mov dword ptr [esp + 0x2c], esi
    mov edi, dword ptr [esp + 0xa0]
    mov ecx, dword ptr [esp + 0x88]
fxParticleRender_0073b36d:
    movzx esi, word ptr [edi]
    add edi, 2
    mov word ptr [edx + esi*2], ax
    inc eax
    cmp eax, ecx
    jl fxParticleRender_0073b36d
    mov esi, dword ptr [esp + 0x2c]
fxParticleRender_0073b380:
    mov dword ptr [esp + 0x110], 0
    lea edi, [esp + 0xf0]
    lea eax, [esp + 0x110]
    push eax
    mov ecx, ebp
    push edi
    mov eax, dword ptr [esp + 0x90]
    push eax
    mov eax, dword ptr [esp + 0x88]
    push eax
    mov edx, dword ptr [esp + 0x6c]
    call FxParticleRenderNative0073cb5c
    mov edi, dword ptr [esp + 0x110]
    test edi, edi
    jne fxParticleRender_0073b3d9
fxParticleRender_0073b3c1:
    add esp, 0x160
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 0x14
fxParticleRender_0073b3ce:
    fstp st(0)
    movzx edi, word ptr [esi + ebp*2]
    jmp fxParticleRender_0073b272
fxParticleRender_0073b3d9:
    test eax, eax
    jl fxParticleRender_0073b3c1
    xor ecx, ecx
    mov edx, dword ptr [esp + 0x88]
    cmp edi, edx
    mov edx, ecx
    mov edi, dword ptr [esp + 0x7c]
    lea edi, [edi + edi]
    sete dl
    add edi, edi
    mov dword ptr [esp + 0xac], edx
    mov edx, dword ptr [esp + 0xf0]
    sub edx, edi
    mov dword ptr [esp + 0xa8], edx
    mov edx, dword ptr [esp + 0x74]
    fld dword ptr [esp + 0xe8]
    fld dword ptr [esp + 0xec]
    mov dword ptr [esp + 0x9c], edx
    mov edx, dword ptr [esp + 0x70]
    mov dword ptr [esp + 0x98], edx
    mov edx, dword ptr [esp + 0x78]
    mov dword ptr [esp + 0x94], edx
    mov edx, dword ptr [esp + 0x64]
    mov dword ptr [esp + 0x90], edx
    mov edx, dword ptr [esp + 0x68]
    mov dword ptr [esp + 0xa4], edx
    mov edx, dword ptr [esp + 0x6c]
    mov dword ptr [esp + 0xa0], edx
    mov edx, dword ptr [esp + 0x80]
    test edx, edx
    je fxParticleRender_0073bc01
    xor edx, edx
    mov dword ptr [esp + 0x80], edx
    xor edx, edx
    mov dword ptr [esp + 0x8c], edx
    mov edx, dword ptr [esi + 0x24]
    test edx, edx
    jle fxParticleRender_0073c9f8
    mov dword ptr [esp + 0x34], edi
    mov dword ptr [esp + 0x58], eax
    mov dword ptr [esp + 0x30], ebx
    mov ebx, dword ptr [esp + 0xa8]
    mov dword ptr [esp + 0x28], ebp
    mov dword ptr [esp + 0x2c], esi
    fstp dword ptr [esp + 0x44]
    fstp dword ptr [esp + 0x40]
fxParticleRender_0073b4ac:
    mov ecx, dword ptr [esp + 0x8c]
    mov ebp, ecx
    sar ebp, 5
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2700
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    mov esi, 1
    shl esi, cl
    test dword ptr [eax + ebp*4], esi
    je fxParticleRender_0073bbac
    mov eax, dword ptr [esp + 0xac]
    test eax, eax
    jne fxParticleRender_0073b4ef
    mov eax, dword ptr [esp + 0x110]
    dec eax
    test eax, eax
    jl fxParticleRender_0073bf3e
    mov dword ptr [esp + 0x110], eax
fxParticleRender_0073b4ef:
    mov eax, dword ptr [esp + 0x84]
    test eax, eax
    je fxParticleRender_0073b5a2
    mov eax, dword ptr [esp + 0xac]
    test eax, eax
    jne fxParticleRender_0073b584
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26c0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    mov ecx, dword ptr [esp + 0x80]
    movzx esi, word ptr [edx + ecx*2]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26e0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ebp, dword ptr [eax]
    pop eax
    movzx eax, word ptr [ebp + esi*2]
    mov edi, dword ptr [esp + 0x2c]
    imul eax, dword ptr [edi + 0x28]
    mov edx, dword ptr [esp + 0x74]
    lea edx, [edx + eax]
    mov dword ptr [esp + 0x9c], edx
    mov edx, dword ptr [esp + 0x70]
    lea edx, [edx + eax]
    mov dword ptr [esp + 0x98], edx
    mov edx, dword ptr [esp + 0x78]
    lea edx, [edx + eax]
    mov dword ptr [esp + 0x94], edx
    mov edx, dword ptr [esp + 0x64]
    lea edx, [edx + eax]
    mov dword ptr [esp + 0x90], edx
    mov edx, dword ptr [esp + 0x6c]
    lea edx, [edx + eax]
    mov dword ptr [esp + 0xa0], edx
    add eax, dword ptr [esp + 0x68]
    mov dword ptr [esp + 0xa4], eax
    add ebx, dword ptr [esp + 0x34]
    jmp fxParticleRender_0073b5a6
fxParticleRender_0073b584:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26b0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    mov edx, dword ptr [esp + 0x80]
    movzx ebx, word ptr [eax + edx*2]
    imul ebx, dword ptr [esp + 0x34]
    add ebx, dword ptr [esp + 0xf0]
    jmp fxParticleRender_0073b5a6
fxParticleRender_0073b5a2:
    add ebx, dword ptr [esp + 0x34]
fxParticleRender_0073b5a6:
    mov eax, dword ptr [esp + 0x94]
    mov edx, dword ptr [esp + 0x30]
    test dl, 1
    fld dword ptr [eax]
    fstp dword ptr [esp + 0x48]
    fld dword ptr [eax + 4]
    fstp dword ptr [esp + 0x3c]
    fld dword ptr [eax + 8]
    fstp dword ptr [esp + 0x38]
    je fxParticleRender_0073b5d5
    mov eax, dword ptr [esp + 0x9c]
    fld dword ptr [eax]
    jmp fxParticleRender_0073b5dc
fxParticleRender_0073b5d5:
    mov eax, dword ptr [esp + 0x2c]
    fld dword ptr [eax + 8]
fxParticleRender_0073b5dc:
    mov eax, dword ptr [esp + 0x7c]
    lea ebp, [ebx + eax]
    lea ecx, [eax + ebp]
    lea edx, [eax + ecx]
    mov esi, dword ptr [esp + 0x30]
    test esi, 0x20
    mov dword ptr [esp + 0x5c], edx
    jne fxParticleRender_0073c8a4
    mov eax, esi
    test eax, 0x80
    jne fxParticleRender_0073c2ab
    test ah, 2
    je fxParticleRender_0073b61f
    mov eax, dword ptr [esp + 0xa4]
    fld dword ptr [eax]
    fld dword ptr [eax + 4]
    fxch st(1)
    jmp fxParticleRender_0073b62b
fxParticleRender_0073b61f:
    fld dword ptr [FxParticleRenderConst00905ed8]
    fld dword ptr [FxParticleRenderConst00905ed8]
fxParticleRender_0073b62b:
    mov eax, dword ptr [esp + 0x30]
    test al, 4
    je fxParticleRender_0073b6a7
    mov eax, dword ptr [esp + 0xa0]
    mov eax, dword ptr [eax]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b5610
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx edx, byte ptr [eax]
    pop eax
    test edx, edx
    je fxParticleRender_0073b669
    mov esi, eax
    and esi, 0xffffff00
    mov edx, eax
    shr edx, 0x10
    movzx edx, dl
    or esi, edx
    and esi, 0xff00ffff
    shl eax, 0x10
    and eax, 0xff0000
    or eax, esi
fxParticleRender_0073b669:
    mov dword ptr [ebx + 0xc], eax
    mov edx, dword ptr [esp + 0x5c]
    mov dword ptr [ebp + 0xc], eax
    mov dword ptr [ecx + 0xc], eax
    mov dword ptr [edx + 0xc], eax
    fst dword ptr [ebx + 0x10]
    fxch st(1)
    fst dword ptr [ebx + 0x14]
    fld dword ptr [esp + 0x44]
    fadd st(0), st(1)
    fxch st(2)
    fst dword ptr [ebp + 0x10]
    fxch st(2)
    fst dword ptr [ebp + 0x14]
    fxch st(2)
    fadd dword ptr [esp + 0x40]
    fst dword ptr [ecx + 0x10]
    fxch st(1)
    fstp dword ptr [ecx + 0x14]
    fstp dword ptr [edx + 0x10]
    fstp dword ptr [edx + 0x14]
    jmp fxParticleRender_0073b6d7
fxParticleRender_0073b6a7:
    fst dword ptr [ebx + 0xc]
    mov eax, dword ptr [esp + 0x5c]
    fxch st(1)
    fst dword ptr [ebx + 0x10]
    fld dword ptr [esp + 0x44]
    fadd st(0), st(1)
    fxch st(2)
    fst dword ptr [ebp + 0xc]
    fxch st(2)
    fst dword ptr [ebp + 0x10]
    fxch st(2)
    fadd dword ptr [esp + 0x40]
    fst dword ptr [ecx + 0xc]
    fxch st(1)
    fstp dword ptr [ecx + 0x10]
    fstp dword ptr [eax + 0xc]
    fstp dword ptr [eax + 0x10]
fxParticleRender_0073b6d7:
    mov eax, dword ptr [esp + 0x30]
    test al, 0x10
    je fxParticleRender_0073ba48
    fstp dword ptr [esp + 0xb0]
    mov eax, dword ptr [esp + 0x90]
    mov edx, dword ptr [esp + 0x30]
    fld dword ptr [eax]
    fld st(0)
    _emit 0xd8
    _emit 0xc8 //exact native FMUL ST(0),ST(0); MSVC mnemonic selects DC C8
    fld dword ptr [eax + 4]
    fld st(0)
    test dl, 2
    fld dword ptr [eax + 8]
    fld dword ptr [eax + 0xc]
    fld dword ptr [FxParticleRenderConst00905ee4]
    fld st(1)
    _emit 0xd8
    _emit 0xc8 //exact native FMUL ST(0),ST(0); MSVC mnemonic selects DC C8
    fmul st(0), st(1)
    fxch st(1)
    fmul st(6), st(0)
    fxch st(2)
    fmul st(4), st(0)
    fxch st(1)
    fst dword ptr [esp + 0xb4]
    fxch st(6)
    fadd dword ptr [FxParticleRenderConst00905ee0]
    faddp st(6), st(0)
    fld st(1)
    fmul st(0), st(4)
    fxch st(6)
    fstp dword ptr [esp + 0x54]
    fld st(6)
    fmul st(0), st(3)
    fmul st(0), st(2)
    faddp st(6), st(0)
    fld st(2)
    fxch st(6)
    fstp dword ptr [esp + 0x4c]
    fld st(4)
    fmul st(0), st(7)
    fmul st(0), st(2)
    fxch st(1)
    fmul st(6), st(0)
    fxch st(2)
    fmul st(6), st(0)
    fxch st(6)
    faddp st(1), st(0)
    fxch st(2)
    fmul st(4), st(0)
    fxch st(4)
    fmul st(0), st(5)
    fxch st(2)
    fstp dword ptr [esp + 0x50]
    fmul st(0), st(5)
    fxch st(3)
    fmul st(5), st(0)
    fld dword ptr [FxParticleRenderConst00905ee8]
    fmul st(4), st(0)
    fxch st(4)
    faddp st(2), st(0)
    fxch st(4)
    fmul st(5), st(0)
    fxch st(3)
    fmulp st(2), st(0)
    fxch st(1)
    faddp st(4), st(0)
    fxch st(2)
    _emit 0xd8
    _emit 0xc8 //exact native FMUL ST(0),ST(0); MSVC mnemonic selects DC C8
    fmulp st(1), st(0)
    fadd dword ptr [FxParticleRenderConst00905ee0]
    fadd dword ptr [esp + 0xb4]
    fstp dword ptr [esp + 0x60]
    fld dword ptr [esp + 0xb0]
    je fxParticleRender_0073b925
    fst dword ptr [esp + 0xb0]
    mov eax, dword ptr [esp + 0x98]
    mov edx, dword ptr [esp + 0x5c]
    fxch st(2)
    fst dword ptr [esp + 0xb8]
    fxch st(1)
    fst dword ptr [esp + 0xbc]
    fchs 
    fld dword ptr [eax]
    fmul st(1), st(0)
    fld dword ptr [esp + 0x4c]
    fld st(0)
    fchs 
    fmul st(0), st(2)
    fxch st(1)
    fmul st(0), st(2)
    fxch st(1)
    fst dword ptr [esp + 0xb4]
    fld dword ptr [esp + 0x54]
    fsubp st(1), st(0)
    fmul st(0), st(5)
    fxch st(3)
    fst dword ptr [esp + 0xc0]
    fld dword ptr [esp + 0x50]
    fsubp st(1), st(0)
    fmul st(0), st(5)
    fld dword ptr [esp + 0x60]
    fld st(0)
    fchs 
    fmul st(0), st(4)
    fsubr st(6), st(0)
    fxch st(6)
    fmul st(0), st(7)
    fxch st(6)
    fstp dword ptr [esp + 0xc4]
    fxch st(4)
    fadd dword ptr [esp + 0x48]
    fxch st(1)
    fadd dword ptr [esp + 0x3c]
    fld dword ptr [esp + 0x38]
    fadd st(6), st(0)
    fxch st(2)
    fstp dword ptr [ebx]
    fstp dword ptr [ebx + 4]
    fxch st(4)
    fstp dword ptr [ebx + 8]
    fst dword ptr [esp + 0x4c]
    fld dword ptr [esp + 0x54]
    fld st(0)
    fsubp st(2), st(0)
    fxch st(1)
    fmul st(0), st(5)
    fld dword ptr [esp + 0xbc]
    fmul st(0), st(3)
    fxch st(4)
    fmulp st(3), st(0)
    fxch st(3)
    fst dword ptr [esp + 0xbc]
    fld dword ptr [esp + 0x50]
    fsubp st(1), st(0)
    fmul st(0), st(5)
    fxch st(2)
    fst dword ptr [esp + 0xc8]
    fld dword ptr [esp + 0xb8]
    fld st(0)
    fsubp st(2), st(0)
    fxch st(1)
    fmul st(0), st(6)
    fxch st(4)
    fadd dword ptr [esp + 0x48]
    fxch st(4)
    fadd st(0), st(5)
    fld dword ptr [esp + 0x3c]
    fadd st(4), st(0)
    fxch st(5)
    fstp dword ptr [ebp]
    fxch st(3)
    fstp dword ptr [ebp + 4]
    fxch st(2)
    fstp dword ptr [ebp + 8]
    fld dword ptr [esp + 0xb4]
    fadd st(0), st(1)
    fmul st(0), st(5)
    fld dword ptr [esp + 0xc0]
    fadd dword ptr [esp + 0x50]
    fld dword ptr [esp + 0xc4]
    fadd st(0), st(4)
    fxch st(1)
    fmul st(0), st(7)
    fxch st(7)
    fmulp st(1), st(0)
    fxch st(4)
    fadd st(6), st(0)
    fxch st(4)
    fadd st(0), st(5)
    fld dword ptr [esp + 0x48]
    fadd st(2), st(0)
    fxch st(2)
    fstp dword ptr [ecx]
    fxch st(6)
    fstp dword ptr [ecx + 4]
    fxch st(5)
    fstp dword ptr [ecx + 8]
    fadd dword ptr [esp + 0x4c]
    fld dword ptr [esp + 0x50]
    fadd dword ptr [esp + 0xbc]
    fxch st(2)
    fadd dword ptr [esp + 0xc8]
    fld dword ptr [esp + 0xb0]
    fmul st(2), st(0)
    fmul st(3), st(0)
    fmulp st(1), st(0)
    fxch st(1)
    faddp st(5), st(0)
    fxch st(1)
    faddp st(2), st(0)
    faddp st(2), st(0)
    fxch st(2)
    fstp dword ptr [edx]
    fxch st(1)
    fstp dword ptr [edx + 4]
    fstp dword ptr [edx + 8]
    jmp fxParticleRender_0073bb87
fxParticleRender_0073b925:
    fxch st(1)
    fst dword ptr [esp + 0xbc]
    mov eax, dword ptr [esp + 0x5c]
    fxch st(1)
    fst dword ptr [esp + 0xb0]
    fxch st(2)
    fst dword ptr [esp + 0xb8]
    fld dword ptr [esp + 0x54]
    fld st(0)
    fld dword ptr [esp + 0x4c]
    fadd st(1), st(0)
    fxch st(1)
    fchs 
    fld dword ptr [esp + 0x50]
    fadd st(0), st(5)
    fchs 
    fld dword ptr [esp + 0x60]
    fadd st(5), st(0)
    fxch st(5)
    fchs 
    fxch st(2)
    fmul st(0), st(7)
    fxch st(1)
    fmul st(0), st(7)
    fxch st(7)
    fmulp st(2), st(0)
    fadd dword ptr [esp + 0x48]
    fxch st(6)
    fadd dword ptr [esp + 0x3c]
    fld dword ptr [esp + 0x38]
    fadd st(2), st(0)
    fxch st(7)
    fstp dword ptr [ebx]
    fstp dword ptr [ebx + 4]
    fstp dword ptr [ebx + 8]
    fld st(0)
    fsub st(0), st(2)
    fld dword ptr [esp + 0x50]
    fsub st(5), st(0)
    fxch st(4)
    fsub dword ptr [esp + 0xb8]
    fld dword ptr [esp + 0xb0]
    fmul st(2), st(0)
    fmul st(6), st(0)
    fmulp st(1), st(0)
    fxch st(1)
    fadd dword ptr [esp + 0x48]
    fxch st(1)
    fadd st(0), st(6)
    fld dword ptr [esp + 0x3c]
    fadd st(6), st(0)
    fxch st(2)
    fstp dword ptr [ebp]
    fld st(3)
    fsub st(0), st(3)
    fxch st(6)
    fstp dword ptr [ebp + 4]
    fxch st(2)
    faddp st(3), st(0)
    fxch st(1)
    fstp dword ptr [ebp + 8]
    fxch st(2)
    fsub dword ptr [esp + 0xbc]
    fld dword ptr [esp + 0xb8]
    fsub dword ptr [esp + 0x60]
    fld dword ptr [esp + 0xb0]
    fmul st(5), st(0)
    fmul st(2), st(0)
    fmulp st(1), st(0)
    fxch st(1)
    fadd st(0), st(3)
    fxch st(1)
    fadd st(0), st(5)
    fld dword ptr [esp + 0x48]
    fadd st(5), st(0)
    fxch st(5)
    fstp dword ptr [ecx]
    fxch st(1)
    fstp dword ptr [ecx + 4]
    fstp dword ptr [ecx + 8]
    fld dword ptr [esp + 0x50]
    fadd dword ptr [esp + 0xbc]
    fld dword ptr [esp + 0xb8]
    fadd dword ptr [esp + 0x60]
    fld dword ptr [esp + 0xb0]
    fmul st(3), st(0)
    fmul st(2), st(0)
    fmulp st(1), st(0)
    fxch st(2)
    faddp st(4), st(0)
    faddp st(2), st(0)
    faddp st(3), st(0)
    fxch st(1)
    fstp dword ptr [eax]
    fstp dword ptr [eax + 4]
    fstp dword ptr [eax + 8]
    jmp fxParticleRender_0073bb87
fxParticleRender_0073ba48:
    mov eax, dword ptr [esp + 0x90]
    mov edx, dword ptr [esp + 0x30]
    test dl, 2
    fld dword ptr [eax]
    fmul st(0), st(1)
    fld dword ptr [eax + 4]
    fmul st(0), st(2)
    fld dword ptr [eax + 8]
    fmul st(0), st(3)
    fld dword ptr [eax + 0xc]
    fstp dword ptr [esp + 0x4c]
    fld dword ptr [eax + 0x10]
    fstp dword ptr [esp + 0x50]
    fld dword ptr [eax + 0x14]
    fstp dword ptr [esp + 0x54]
    je fxParticleRender_0073baa6
    mov eax, dword ptr [esp + 0x98]
    fxch st(3)
    fmul dword ptr [eax]
    fld dword ptr [esp + 0x4c]
    fmul st(0), st(1)
    fstp dword ptr [esp + 0x4c]
    fld dword ptr [esp + 0x50]
    fmul st(0), st(1)
    fstp dword ptr [esp + 0x50]
    fld dword ptr [esp + 0x54]
    fmulp st(1), st(0)
    fstp dword ptr [esp + 0x54]
    jmp fxParticleRender_0073bac6
fxParticleRender_0073baa6:
    fld dword ptr [esp + 0x4c]
    fmul st(0), st(4)
    fstp dword ptr [esp + 0x4c]
    fld dword ptr [esp + 0x50]
    fmul st(0), st(4)
    fstp dword ptr [esp + 0x50]
    fld dword ptr [esp + 0x54]
    fmulp st(4), st(0)
    fxch st(3)
    fstp dword ptr [esp + 0x54]
fxParticleRender_0073bac6:
    fxch st(1)
    fst dword ptr [esp + 0xc8]
    mov eax, dword ptr [esp + 0x5c]
    fxch st(1)
    fst dword ptr [esp + 0xc4]
    fxch st(2)
    fst dword ptr [esp + 0xc0]
    fld dword ptr [esp + 0x48]
    fsubrp st(2), st(0)
    fld dword ptr [esp + 0x3c]
    fsubrp st(3), st(0)
    fld dword ptr [esp + 0x38]
    fsubrp st(1), st(0)
    fld dword ptr [esp + 0x4c]
    fld st(0)
    fsubr st(0), st(3)
    fld dword ptr [esp + 0x50]
    fld st(0)
    fsubr st(0), st(6)
    fld dword ptr [esp + 0x54]
    fsubr st(0), st(5)
    fxch st(4)
    fadd st(6), st(0)
    fxch st(3)
    fstp dword ptr [ebx]
    fxch st(1)
    fadd st(6), st(0)
    fxch st(1)
    fstp dword ptr [ebx + 4]
    fxch st(2)
    fstp dword ptr [ebx + 8]
    fld dword ptr [esp + 0x54]
    fadd st(3), st(0)
    fxch st(4)
    fstp dword ptr [ebp]
    fxch st(4)
    fstp dword ptr [ebp + 4]
    fxch st(1)
    fstp dword ptr [ebp + 8]
    fld st(2)
    fld st(1)
    fld dword ptr [esp + 0x48]
    fadd dword ptr [esp + 0xc8]
    fld dword ptr [esp + 0x3c]
    fxch st(1)
    fsubr st(3), st(0)
    faddp st(6), st(0)
    fadd dword ptr [esp + 0xc4]
    fsubr st(1), st(0)
    faddp st(3), st(0)
    fld dword ptr [esp + 0x38]
    fadd dword ptr [esp + 0xc0]
    fsubr st(4), st(0)
    fxch st(2)
    fstp dword ptr [ecx]
    fstp dword ptr [ecx + 4]
    fxch st(2)
    fstp dword ptr [ecx + 8]
    fld dword ptr [esp + 0x54]
    faddp st(2), st(0)
    fxch st(2)
    fstp dword ptr [eax]
    fxch st(1)
    fstp dword ptr [eax + 4]
    fstp dword ptr [eax + 8]
fxParticleRender_0073bb87:
    mov eax, dword ptr [esp + 0x80]
    inc eax
    mov edx, dword ptr [esp + 0x88]
    mov dword ptr [esp + 0x80], eax
    cmp eax, edx
    je fxParticleRender_0073c29e
    mov eax, dword ptr [esp + 0x2c]
    mov edx, dword ptr [eax + 0x24]
fxParticleRender_0073bbac:
    mov ebp, dword ptr [esp + 0x8c]
    inc ebp
    mov eax, dword ptr [esp + 0x2c]
    mov dword ptr [esp + 0x8c], ebp
    mov ecx, dword ptr [eax + 0x28]
    add dword ptr [esp + 0x9c], ecx
    add dword ptr [esp + 0x98], ecx
    add dword ptr [esp + 0x94], ecx
    add dword ptr [esp + 0x90], ecx
    add dword ptr [esp + 0xa0], ecx
    add dword ptr [esp + 0xa4], ecx
    cmp ebp, edx
    jl fxParticleRender_0073b4ac
    mov eax, dword ptr [esp + 0x58]
    mov ebp, dword ptr [esp + 0x28]
    jmp fxParticleRender_0073bf29
fxParticleRender_0073bc01:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26f0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26d0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    mov dword ptr [esp + 0x94], edx
    xor edx, edx
    mov dword ptr [esp + 0x98], edx
    xor edx, edx
    mov dword ptr [esp + 0x9c], edx
    mov edx, dword ptr [esi + 0x24]
    test edx, edx
    jle fxParticleRender_0073ca01
    mov dword ptr [esp + 0x5c], ecx
    mov dword ptr [esp + 0x34], edi
    mov dword ptr [esp + 0x58], eax
    mov dword ptr [esp + 0x30], ebx
    mov dword ptr [esp + 0x28], ebp
    mov ebx, dword ptr [esp + 0xa8]
    mov dword ptr [esp + 0x2c], esi
    fstp dword ptr [esp + 0x44]
    fstp dword ptr [esp + 0x40]
fxParticleRender_0073bc58:
    mov ecx, dword ptr [esp + 0x98]
    mov ebp, ecx
    sar ebp, 5
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2700
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    mov esi, 1
    shl esi, cl
    test dword ptr [eax + ebp*4], esi
    je fxParticleRender_0073bef5
    mov eax, dword ptr [esp + 0xac]
    test eax, eax
    jne fxParticleRender_0073bc9b
    mov eax, dword ptr [esp + 0x110]
    dec eax
    test eax, eax
    jl fxParticleRender_0073c2ff
    mov dword ptr [esp + 0x110], eax
fxParticleRender_0073bc9b:
    mov eax, dword ptr [esp + 0x84]
    test eax, eax
    je fxParticleRender_0073bd10
    mov eax, dword ptr [esp + 0xac]
    test eax, eax
    jne fxParticleRender_0073bcf2
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26c0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    mov edx, dword ptr [esp + 0x9c]
    movzx ebp, word ptr [eax + edx*2]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26e0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    movzx edx, word ptr [ecx + ebp*2]
    mov esi, dword ptr [esp + 0x2c]
    imul edx, dword ptr [esi + 0x28]
    mov edi, dword ptr [esp + 0x6c]
    lea eax, [edi + edx]
    mov dword ptr [esp + 0xa0], eax
    add edx, dword ptr [esp + 0x68]
    mov dword ptr [esp + 0xa4], edx
    add ebx, dword ptr [esp + 0x34]
    jmp fxParticleRender_0073bd14
fxParticleRender_0073bcf2:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26b0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    mov edx, dword ptr [esp + 0x9c]
    movzx ebx, word ptr [eax + edx*2]
    imul ebx, dword ptr [esp + 0x34]
    add ebx, dword ptr [esp + 0xf0]
    jmp fxParticleRender_0073bd14
fxParticleRender_0073bd10:
    add ebx, dword ptr [esp + 0x34]
fxParticleRender_0073bd14:
    mov eax, dword ptr [esp + 0x84]
    test eax, eax
    je fxParticleRender_0073bd5f
    mov eax, dword ptr [esp + 0xac]
    test eax, eax
    jne fxParticleRender_0073bd5f
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26c0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    mov edx, dword ptr [esp + 0x9c]
    movzx esi, word ptr [eax + edx*2]
    mov ecx, dword ptr [esp + 0x5c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26d0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ebp, dword ptr [eax]
    pop eax
    fld dword ptr [ecx + esi*4]
    add esi, esi
    fld dword ptr [ebp + esi*8]
    fld dword ptr [ebp + esi*8 + 4]
    fld dword ptr [ebp + esi*8 + 8]
    fstp dword ptr [esp + 0x60]
    fld dword ptr [ebp + esi*8 + 0xc]
    jmp fxParticleRender_0073bd8c
fxParticleRender_0073bd5f:
    mov eax, dword ptr [esp + 0x5c]
    mov edx, dword ptr [esp + 0x94]
    fld dword ptr [eax]
    add eax, 4
    mov dword ptr [esp + 0x5c], eax
    fld dword ptr [edx]
    fld dword ptr [edx + 4]
    fld dword ptr [edx + 8]
    fstp dword ptr [esp + 0x60]
    fld dword ptr [edx + 0xc]
    add edx, 0x10
    mov dword ptr [esp + 0x94], edx
fxParticleRender_0073bd8c:
    mov ecx, dword ptr [esp + 0x7c]
    lea esi, [ebx + ecx]
    lea ebp, [ecx + esi]
    lea ecx, [ecx + ebp]
    mov eax, dword ptr [esp + 0x30]
    test al, 0x20
    jne fxParticleRender_0073c872
    test eax, 0x80
    jne fxParticleRender_0073c81e
    test ah, 2
    je fxParticleRender_0073bdc5
    mov eax, dword ptr [esp + 0xa4]
    fld dword ptr [eax]
    fld dword ptr [eax + 4]
    fxch st(1)
    jmp fxParticleRender_0073bdd1
fxParticleRender_0073bdc5:
    fld dword ptr [FxParticleRenderConst00905ed8]
    fld dword ptr [FxParticleRenderConst00905ed8]
fxParticleRender_0073bdd1:
    fld st(4)
    mov eax, dword ptr [esp + 0x30]
    test al, 4
    fld dword ptr [esp + 0x60]
    fsub st(1), st(0)
    faddp st(6), st(0)
    fst dword ptr [esi]
    fstp dword ptr [ebx]
    fxch st(4)
    fst dword ptr [ecx]
    fstp dword ptr [ebp]
    fld st(2)
    fsub st(0), st(2)
    fxch st(2)
    faddp st(3), st(0)
    fxch st(1)
    fst dword ptr [ebp + 4]
    fstp dword ptr [ebx + 4]
    fxch st(1)
    fst dword ptr [ecx + 4]
    fstp dword ptr [esi + 4]
    fld dword ptr [esp + 0x54]
    fchs 
    fdiv st(0), st(3)
    fadd dword ptr [esp + 0x50]
    fst dword ptr [ecx + 8]
    fst dword ptr [ebp + 8]
    fst dword ptr [esi + 8]
    fstp dword ptr [ebx + 8]
    fxch st(2)
    fdivr dword ptr [FxParticleRenderConst00905ed4]
    fst dword ptr [ecx + 0xc]
    fst dword ptr [ebp + 0xc]
    fst dword ptr [esi + 0xc]
    fstp dword ptr [ebx + 0xc]
    je fxParticleRender_0073bea4
    mov edx, dword ptr [esp + 0xa0]
    mov edx, dword ptr [edx]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b5610
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx eax, byte ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073be6a
    mov eax, edx
    and eax, 0xffffff00
    mov edi, edx
    shr edi, 0x10
    and edi, 0xff
    or eax, edi
    and eax, 0xff00ffff
    shl edx, 0x10
    and edx, 0xff0000
    or edx, eax
fxParticleRender_0073be6a:
    mov dword ptr [ebx + 0x10], edx
    mov dword ptr [esi + 0x10], edx
    mov dword ptr [ebp + 0x10], edx
    mov dword ptr [ecx + 0x10], edx
    fst dword ptr [ebx + 0x14]
    fxch st(1)
    fst dword ptr [ebx + 0x18]
    fld dword ptr [esp + 0x44]
    fadd st(0), st(1)
    fxch st(2)
    fst dword ptr [esi + 0x14]
    fxch st(2)
    fst dword ptr [esi + 0x18]
    fxch st(2)
    fadd dword ptr [esp + 0x40]
    fst dword ptr [ebp + 0x14]
    fxch st(1)
    fstp dword ptr [ebp + 0x18]
    fstp dword ptr [ecx + 0x14]
    fstp dword ptr [ecx + 0x18]
    jmp fxParticleRender_0073bed0
fxParticleRender_0073bea4:
    fst dword ptr [ebx + 0x10]
    fxch st(1)
    fst dword ptr [ebx + 0x14]
    fld dword ptr [esp + 0x44]
    fadd st(0), st(1)
    fxch st(2)
    fst dword ptr [esi + 0x10]
    fxch st(2)
    fst dword ptr [esi + 0x14]
    fxch st(2)
    fadd dword ptr [esp + 0x40]
    fst dword ptr [ebp + 0x10]
    fxch st(1)
    fstp dword ptr [ebp + 0x14]
    fstp dword ptr [ecx + 0x10]
    fstp dword ptr [ecx + 0x14]
fxParticleRender_0073bed0:
    mov eax, dword ptr [esp + 0x9c]
    inc eax
    mov edx, dword ptr [esp + 0x88]
    mov dword ptr [esp + 0x9c], eax
    cmp eax, edx
    je fxParticleRender_0073c811
    mov eax, dword ptr [esp + 0x2c]
    mov edx, dword ptr [eax + 0x24]
fxParticleRender_0073bef5:
    mov ebp, dword ptr [esp + 0x98]
    inc ebp
    mov eax, dword ptr [esp + 0x2c]
    mov dword ptr [esp + 0x98], ebp
    mov ecx, dword ptr [eax + 0x28]
    add dword ptr [esp + 0xa0], ecx
    add dword ptr [esp + 0xa4], ecx
    cmp ebp, edx
    jl fxParticleRender_0073bc58
    mov eax, dword ptr [esp + 0x58]
    mov ebp, dword ptr [esp + 0x28]
fxParticleRender_0073bf29:
    test ebp, ebp
    je fxParticleRender_0073c65f
fxParticleRender_0073bf31:
    add esp, 0x160
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 0x14
fxParticleRender_0073bf3e:
    mov esi, dword ptr [esp + 0x58]
    lea edi, [esi + esi]
    add edi, edi
    sub edi, esi
    add edi, edi
    lea edx, [edi + edi]
    add edx, edx
    add edx, edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov esi, dword ptr [eax]
    pop eax
    mov dword ptr [esp + 0x5c], edx
    mov ebp, dword ptr [esp + 0x88]
    sub ebp, dword ptr [esp + 0x80]
    je fxParticleRender_0073c1e9
    mov dword ptr [esp + 0x110], eax
    movzx edx, byte ptr [esi + edi*8 + 0x28]
    test edx, edx
    je fxParticleRender_0073c128
    mov eax, dword ptr [esi + edi*8 + 0x24]
    cmp eax, dword ptr [esi + edi*8 + 0x10]
    jne fxParticleRender_0073c128
    test edx, edx
    je fxParticleRender_0073c128
    mov ecx, dword ptr [esi + edi*8 + 4]
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x18]
    mov eax, dword ptr [esi + edi*8 + 0x24]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [esi + edi*8]
    mov dword ptr [esi + edi*8 + 0x1c], eax
    cmp ecx, edx
    mov byte ptr [esi + edi*8 + 0x28], 0
    je fxParticleRender_0073bfdd
    test ecx, ecx
    je fxParticleRender_0073bfc9
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x2c]
    mov edx, dword ptr [esi + edi*8]
fxParticleRender_0073bfc9:
    test edx, edx
    je fxParticleRender_0073bfd7
    mov eax, dword ptr [edx]
    mov ecx, edx
    call dword ptr [eax + 0x28]
    mov edx, dword ptr [esi + edi*8]
fxParticleRender_0073bfd7:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
fxParticleRender_0073bfdd:
    mov eax, dword ptr [esi + edi*8 + 8]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2760
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp eax, dword ptr [ecx]
    pop ecx
    je fxParticleRender_0073c0c4
    test al, 4
    je fxParticleRender_0073c046
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 0
    call dword ptr [eax + 0x20c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x979a30
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073c01a
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 0
    call dword ptr [eax + 0x194]
fxParticleRender_0073c01a:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d528
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx eax, byte ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073c09b
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2718
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073c09b
    xor eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b271c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push eax
    call dword ptr [edx + 0x1a8]
    jmp fxParticleRender_0073c09b
fxParticleRender_0073c046:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 1
    call dword ptr [eax + 0x20c]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x979a30
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073c06e
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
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
    call dword ptr [edx + 0x194]
fxParticleRender_0073c06e:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d528
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx eax, byte ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073c09b
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2718
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073c09b
    mov eax, 1
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b271c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push eax
    call dword ptr [edx + 0x1a8]
fxParticleRender_0073c09b:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push dword ptr [esi + edi*8 + 8]
    call dword ptr [eax + 0x14c]
    mov eax, dword ptr [esi + edi*8 + 8]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2760
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    xor eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
    jmp fxParticleRender_0073c0c9
fxParticleRender_0073c0c4:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
fxParticleRender_0073c0c9:
    mov edx, dword ptr [esi + edi*8 + 4]
    cmp eax, edx
    je fxParticleRender_0073c0ef
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push dword ptr [esi + edi*8 + 0xc]
    push edx
    push 0
    call dword ptr [eax + 0x138]
    mov eax, dword ptr [esi + edi*8 + 4]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
fxParticleRender_0073c0ef:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov ebx, dword ptr [esi + edi*8 + 0x24]
    mov edx, dword ptr [ecx]
    lea eax, [ebx + ebx]
    add eax, eax
    add ebx, ebx
    push ebx
    xor ebx, ebx
    push ebx
    push eax
    push ebx
    push 4
    call dword ptr [edx + 0x154]
    mov ecx, dword ptr [esi + edi*8 + 4]
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x1c]
    xor eax, eax
    movzx edx, byte ptr [esi + edi*8 + 0x28]
    mov dword ptr [esi + edi*8 + 0x24], eax
    mov dword ptr [esi + edi*8 + 0x18], eax
fxParticleRender_0073c128:
    test edx, edx
    jne fxParticleRender_0073c16d
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2768
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    lea eax, [edx + 1]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2768
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    cmp dword ptr [esi + edi*8], 0
    mov dword ptr [esi + edi*8 + 0x14], edx
    je fxParticleRender_0073c230
    mov ecx, dword ptr [esi + edi*8 + 4]
    mov edx, dword ptr [esp + 0x5c]
    lea ebx, [esi + edx + 0x2c]
    mov eax, dword ptr [ecx]
    xor edx, edx
    push 0x14
    push ebx
    push edx
    push edx
    call dword ptr [eax + 0x14]
    test eax, eax
    je fxParticleRender_0073c203
fxParticleRender_0073c168:
    mov byte ptr [esi + edi*8 + 0x28], 1
fxParticleRender_0073c16d:
    mov eax, dword ptr [esi + edi*8 + 0x20]
    cmp ebp, eax
    mov ecx, dword ptr [esi + edi*8 + 0x10]
    jle fxParticleRender_0073c17b
    mov eax, ebp
fxParticleRender_0073c17b:
    mov dword ptr [esi + edi*8 + 0x20], eax
    mov eax, dword ptr [esi + edi*8 + 0x24]
    lea edx, [ebp + eax]
    cmp edx, ecx
    jle fxParticleRender_0073c1bc
    sub ecx, eax
    mov dword ptr [esp + 0x110], ecx
    mov ebx, dword ptr [esi + edi*8 + 0x24]
    mov eax, dword ptr [esi + edi*8 + 0x10]
    mov edx, dword ptr [esi + edi*8 + 0xc]
    mov dword ptr [esi + edi*8 + 0x18], ebx
    imul ebx, edx
    add ebx, ebx
    mov dword ptr [esi + edi*8 + 0x24], eax
    add ebx, ebx
    mov eax, dword ptr [esp + 0x110]
    add ebx, dword ptr [esi + edi*8 + 0x2c]
    jmp fxParticleRender_0073c1eb
fxParticleRender_0073c1bc:
    mov dword ptr [esp + 0x110], ebp
    mov ebx, dword ptr [esi + edi*8 + 0x24]
    add ebp, ebx
    mov dword ptr [esi + edi*8 + 0x18], ebx
    mov eax, dword ptr [esi + edi*8 + 0xc]
    imul ebx, eax
    mov dword ptr [esi + edi*8 + 0x24], ebp
    add ebx, ebx
    add ebx, ebx
    add ebx, dword ptr [esi + edi*8 + 0x2c]
    mov eax, dword ptr [esp + 0x110]
    jmp fxParticleRender_0073c1eb
fxParticleRender_0073c1e9:
    xor ebx, ebx
fxParticleRender_0073c1eb:
    mov dword ptr [esp + 0xf0], ebx
    dec eax
    sub ebx, dword ptr [esp + 0x34]
    mov dword ptr [esp + 0x110], eax
    jmp fxParticleRender_0073b4ef
fxParticleRender_0073c203:
    mov ecx, 0xa0712c
    mov edx, 0x70
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073c168
fxParticleRender_0073c230:
    mov dword ptr [esp + 0xcc], ebp
    mov eax, dword ptr [esi + edi*8 + 0x10]
    cmp ebp, eax
    jge fxParticleRender_0073c241
    mov eax, ebp
fxParticleRender_0073c241:
    mov ecx, dword ptr [esi + edi*8 + 4]
    mov ebx, dword ptr [esp + 0x5c]
    lea ebx, [esi + ebx + 0x2c]
    mov edx, dword ptr [ecx]
    mov ebp, dword ptr [ebx - 0x20]
    add ebp, ebp
    add ebp, ebp
    imul eax, ebp
    push 0x14
    push ebx
    push eax
    push 0
    mov ebp, dword ptr [esp + 0xdc]
    call dword ptr [edx + 0x14]
    test eax, eax
    jne fxParticleRender_0073c168
    mov ecx, 0xa0712c
    mov edx, 0x74
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073c168
fxParticleRender_0073c29e:
    mov eax, dword ptr [esp + 0x58]
    mov ebp, dword ptr [esp + 0x28]
    jmp fxParticleRender_0073bf29
fxParticleRender_0073c2ab:
    mov esi, dword ptr [esp + 0xa4]
    mov edi, dword ptr [esp + 0x108]
    fld dword ptr [esi]
    fnstcw word ptr [esp + 0x10]
    movzx eax, word ptr [esp + 0x10]
    or eax, 0xc00
    mov dword ptr [esp + 0x18], eax
    fldcw word ptr [esp + 0x18]
    fistp dword ptr [esp + 0x20]
    fldcw word ptr [esp + 0x10]
    mov eax, dword ptr [esp + 0x20]
    cdq 
    idiv edi
    mov dword ptr [esp + 8], edx
    fild dword ptr [esp + 8]
    fmul dword ptr [esp + 0x40]
    mov dword ptr [esp + 8], eax
    fild dword ptr [esp + 8]
    fmul dword ptr [esp + 0x44]
    fxch st(1)
    jmp fxParticleRender_0073b62b
fxParticleRender_0073c2ff:
    mov esi, dword ptr [esp + 0x58]
    lea edi, [esi + esi]
    add edi, edi
    sub edi, esi
    add edi, edi
    lea edx, [edi + edi]
    add edx, edx
    add edx, edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov esi, dword ptr [eax]
    pop eax
    mov dword ptr [esp + 0x64], edx
    mov ebp, dword ptr [esp + 0x88]
    sub ebp, dword ptr [esp + 0x9c]
    je fxParticleRender_0073c5aa
    mov dword ptr [esp + 0x110], eax
    movzx edx, byte ptr [esi + edi*8 + 0x28]
    test edx, edx
    je fxParticleRender_0073c4e9
    mov eax, dword ptr [esi + edi*8 + 0x24]
    cmp eax, dword ptr [esi + edi*8 + 0x10]
    jne fxParticleRender_0073c4e9
    test edx, edx
    je fxParticleRender_0073c4e9
    mov ecx, dword ptr [esi + edi*8 + 4]
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x18]
    mov eax, dword ptr [esi + edi*8 + 0x24]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [esi + edi*8]
    mov dword ptr [esi + edi*8 + 0x1c], eax
    cmp ecx, edx
    mov byte ptr [esi + edi*8 + 0x28], 0
    je fxParticleRender_0073c39e
    test ecx, ecx
    je fxParticleRender_0073c38a
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x2c]
    mov edx, dword ptr [esi + edi*8]
fxParticleRender_0073c38a:
    test edx, edx
    je fxParticleRender_0073c398
    mov eax, dword ptr [edx]
    mov ecx, edx
    call dword ptr [eax + 0x28]
    mov edx, dword ptr [esi + edi*8]
fxParticleRender_0073c398:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
fxParticleRender_0073c39e:
    mov eax, dword ptr [esi + edi*8 + 8]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2760
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp eax, dword ptr [ecx]
    pop ecx
    je fxParticleRender_0073c485
    test al, 4
    je fxParticleRender_0073c407
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 0
    call dword ptr [eax + 0x20c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x979a30
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073c3db
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 0
    call dword ptr [eax + 0x194]
fxParticleRender_0073c3db:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d528
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx eax, byte ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073c45c
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2718
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073c45c
    xor eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b271c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push eax
    call dword ptr [edx + 0x1a8]
    jmp fxParticleRender_0073c45c
fxParticleRender_0073c407:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 1
    call dword ptr [eax + 0x20c]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x979a30
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073c42f
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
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
    call dword ptr [edx + 0x194]
fxParticleRender_0073c42f:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d528
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx eax, byte ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073c45c
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2718
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073c45c
    mov eax, 1
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b271c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push eax
    call dword ptr [edx + 0x1a8]
fxParticleRender_0073c45c:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push dword ptr [esi + edi*8 + 8]
    call dword ptr [eax + 0x14c]
    mov eax, dword ptr [esi + edi*8 + 8]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2760
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    xor eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
    jmp fxParticleRender_0073c48a
fxParticleRender_0073c485:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
fxParticleRender_0073c48a:
    mov edx, dword ptr [esi + edi*8 + 4]
    cmp eax, edx
    je fxParticleRender_0073c4b0
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push dword ptr [esi + edi*8 + 0xc]
    push edx
    push 0
    call dword ptr [eax + 0x138]
    mov eax, dword ptr [esi + edi*8 + 4]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
fxParticleRender_0073c4b0:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov ebx, dword ptr [esi + edi*8 + 0x24]
    mov edx, dword ptr [ecx]
    lea eax, [ebx + ebx]
    add eax, eax
    add ebx, ebx
    push ebx
    xor ebx, ebx
    push ebx
    push eax
    push ebx
    push 4
    call dword ptr [edx + 0x154]
    mov ecx, dword ptr [esi + edi*8 + 4]
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x1c]
    xor eax, eax
    movzx edx, byte ptr [esi + edi*8 + 0x28]
    mov dword ptr [esi + edi*8 + 0x24], eax
    mov dword ptr [esi + edi*8 + 0x18], eax
fxParticleRender_0073c4e9:
    test edx, edx
    jne fxParticleRender_0073c52e
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2768
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    lea eax, [edx + 1]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2768
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    cmp dword ptr [esi + edi*8], 0
    mov dword ptr [esi + edi*8 + 0x14], edx
    je fxParticleRender_0073c5f1
    mov ecx, dword ptr [esi + edi*8 + 4]
    mov edx, dword ptr [esp + 0x64]
    lea ebx, [esi + edx + 0x2c]
    mov eax, dword ptr [ecx]
    xor edx, edx
    push 0x14
    push ebx
    push edx
    push edx
    call dword ptr [eax + 0x14]
    test eax, eax
    je fxParticleRender_0073c5c4
fxParticleRender_0073c529:
    mov byte ptr [esi + edi*8 + 0x28], 1
fxParticleRender_0073c52e:
    mov eax, dword ptr [esi + edi*8 + 0x20]
    cmp ebp, eax
    mov ecx, dword ptr [esi + edi*8 + 0x10]
    jle fxParticleRender_0073c53c
    mov eax, ebp
fxParticleRender_0073c53c:
    mov dword ptr [esi + edi*8 + 0x20], eax
    mov eax, dword ptr [esi + edi*8 + 0x24]
    lea edx, [ebp + eax]
    cmp edx, ecx
    jle fxParticleRender_0073c57d
    sub ecx, eax
    mov dword ptr [esp + 0x110], ecx
    mov ebx, dword ptr [esi + edi*8 + 0x24]
    mov eax, dword ptr [esi + edi*8 + 0x10]
    mov edx, dword ptr [esi + edi*8 + 0xc]
    mov dword ptr [esi + edi*8 + 0x18], ebx
    imul ebx, edx
    add ebx, ebx
    mov dword ptr [esi + edi*8 + 0x24], eax
    add ebx, ebx
    mov eax, dword ptr [esp + 0x110]
    add ebx, dword ptr [esi + edi*8 + 0x2c]
    jmp fxParticleRender_0073c5ac
fxParticleRender_0073c57d:
    mov dword ptr [esp + 0x110], ebp
    mov ebx, dword ptr [esi + edi*8 + 0x24]
    add ebp, ebx
    mov dword ptr [esi + edi*8 + 0x18], ebx
    mov eax, dword ptr [esi + edi*8 + 0xc]
    imul ebx, eax
    mov dword ptr [esi + edi*8 + 0x24], ebp
    add ebx, ebx
    add ebx, ebx
    add ebx, dword ptr [esi + edi*8 + 0x2c]
    mov eax, dword ptr [esp + 0x110]
    jmp fxParticleRender_0073c5ac
fxParticleRender_0073c5aa:
    xor ebx, ebx
fxParticleRender_0073c5ac:
    mov dword ptr [esp + 0xf0], ebx
    dec eax
    sub ebx, dword ptr [esp + 0x34]
    mov dword ptr [esp + 0x110], eax
    jmp fxParticleRender_0073bc9b
fxParticleRender_0073c5c4:
    mov ecx, 0xa0712c
    mov edx, 0x70
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073c529
fxParticleRender_0073c5f1:
    mov dword ptr [esp + 0xcc], ebp
    mov eax, dword ptr [esi + edi*8 + 0x10]
    cmp ebp, eax
    jge fxParticleRender_0073c602
    mov eax, ebp
fxParticleRender_0073c602:
    mov ecx, dword ptr [esi + edi*8 + 4]
    mov ebx, dword ptr [esp + 0x64]
    lea ebx, [esi + ebx + 0x2c]
    mov edx, dword ptr [ecx]
    mov ebp, dword ptr [ebx - 0x20]
    add ebp, ebp
    add ebp, ebp
    imul eax, ebp
    push 0x14
    push ebx
    push eax
    push 0
    mov ebp, dword ptr [esp + 0xdc]
    call dword ptr [edx + 0x14]
    test eax, eax
    jne fxParticleRender_0073c529
    mov ecx, 0xa0712c
    mov edx, 0x74
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073c529
fxParticleRender_0073c65f:
    lea ebp, [eax + eax]
    add ebp, ebp
    sub ebp, eax
    add ebp, ebp
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ebx, dword ptr [eax]
    pop eax
    movzx eax, byte ptr [ebx + ebp*8 + 0x28]
    test eax, eax
    je fxParticleRender_0073bf31
    mov ecx, dword ptr [ebx + ebp*8 + 4]
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x18]
    mov eax, dword ptr [ebx + ebp*8 + 0x24]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ebx + ebp*8]
    mov dword ptr [ebx + ebp*8 + 0x1c], eax
    cmp ecx, edx
    mov byte ptr [ebx + ebp*8 + 0x28], 0
    je fxParticleRender_0073c6be
    test ecx, ecx
    je fxParticleRender_0073c6aa
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x2c]
    mov edx, dword ptr [ebx + ebp*8]
fxParticleRender_0073c6aa:
    test edx, edx
    je fxParticleRender_0073c6b8
    mov eax, dword ptr [edx]
    mov ecx, edx
    call dword ptr [eax + 0x28]
    mov edx, dword ptr [ebx + ebp*8]
fxParticleRender_0073c6b8:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
fxParticleRender_0073c6be:
    mov eax, dword ptr [ebx + ebp*8 + 8]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2760
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp eax, dword ptr [ecx]
    pop ecx
    je fxParticleRender_0073c7a5
    test al, 4
    je fxParticleRender_0073c727
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 0
    call dword ptr [eax + 0x20c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x979a30
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073c6fb
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 0
    call dword ptr [eax + 0x194]
fxParticleRender_0073c6fb:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d528
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx eax, byte ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073c77c
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2718
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073c77c
    xor eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b271c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push eax
    call dword ptr [edx + 0x1a8]
    jmp fxParticleRender_0073c77c
fxParticleRender_0073c727:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 1
    call dword ptr [eax + 0x20c]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x979a30
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073c74f
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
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
    call dword ptr [edx + 0x194]
fxParticleRender_0073c74f:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d528
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx eax, byte ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073c77c
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2718
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073c77c
    mov eax, 1
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b271c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push eax
    call dword ptr [edx + 0x1a8]
fxParticleRender_0073c77c:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push dword ptr [ebx + ebp*8 + 8]
    call dword ptr [eax + 0x14c]
    mov eax, dword ptr [ebx + ebp*8 + 8]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2760
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    xor eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
    jmp fxParticleRender_0073c7aa
fxParticleRender_0073c7a5:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
fxParticleRender_0073c7aa:
    mov edx, dword ptr [ebx + ebp*8 + 4]
    cmp eax, edx
    je fxParticleRender_0073c7d0
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push dword ptr [ebx + ebp*8 + 0xc]
    push edx
    push 0
    call dword ptr [eax + 0x138]
    mov eax, dword ptr [ebx + ebp*8 + 4]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
fxParticleRender_0073c7d0:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ebx + ebp*8 + 0x24]
    mov eax, dword ptr [ecx]
    xor edi, edi
    lea esi, [edx + edx]
    add esi, esi
    add edx, edx
    push edx
    push edi
    push esi
    push edi
    push 4
    call dword ptr [eax + 0x154]
    mov ecx, dword ptr [ebx + ebp*8 + 4]
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x1c]
    xor eax, eax
    mov dword ptr [ebx + ebp*8 + 0x24], eax
    mov dword ptr [ebx + ebp*8 + 0x18], eax
    add esp, 0x160
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 0x14
fxParticleRender_0073c811:
    mov eax, dword ptr [esp + 0x58]
    mov ebp, dword ptr [esp + 0x28]
    jmp fxParticleRender_0073bf29
fxParticleRender_0073c81e:
    mov edi, dword ptr [esp + 0xa4]
    fld dword ptr [edi]
    fnstcw word ptr [esp + 0x10]
    movzx eax, word ptr [esp + 0x10]
    or eax, 0xc00
    mov dword ptr [esp + 0x18], eax
    fldcw word ptr [esp + 0x18]
    fistp dword ptr [esp + 0x20]
    fldcw word ptr [esp + 0x10]
    mov edi, dword ptr [esp + 0x108]
    mov eax, dword ptr [esp + 0x20]
    cdq 
    idiv edi
    mov dword ptr [esp + 8], edx
    fild dword ptr [esp + 8]
    fmul dword ptr [esp + 0x40]
    mov dword ptr [esp + 8], eax
    fild dword ptr [esp + 8]
    fmul dword ptr [esp + 0x44]
    fxch st(1)
    jmp fxParticleRender_0073bdd1
fxParticleRender_0073c872:
    mov edi, dword ptr [esp + 0x108]
    mov eax, dword ptr [esp + 0xa4]
    mov eax, dword ptr [eax]
    cdq 
    idiv edi
    mov dword ptr [esp + 8], edx
    fild dword ptr [esp + 8]
    fmul dword ptr [esp + 0x40]
    mov dword ptr [esp + 8], eax
    fild dword ptr [esp + 8]
    fmul dword ptr [esp + 0x44]
    fxch st(1)
    jmp fxParticleRender_0073bdd1
fxParticleRender_0073c8a4:
    mov edi, dword ptr [esp + 0x108]
    mov esi, dword ptr [esp + 0xa4]
    mov eax, dword ptr [esi]
    cdq 
    idiv edi
    mov dword ptr [esp + 8], edx
    fild dword ptr [esp + 8]
    fmul dword ptr [esp + 0x40]
    mov dword ptr [esp + 8], eax
    fild dword ptr [esp + 8]
    fmul dword ptr [esp + 0x44]
    fxch st(1)
    jmp fxParticleRender_0073b62b
fxParticleRender_0073c8d6:
    lea eax, [esp + 0x104]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26e0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, eax
    pop eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26d8
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, eax
    pop eax
    push 0x20
    push eax
    push 2
    push 1
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26dc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26e4
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26dc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push eax
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    call FxParticleRenderInsertArray
    mov eax, dword ptr [esp + 0x2c]
    mov edx, dword ptr [eax + 0x24]
    mov dword ptr [esp + 0x58], edx
    jmp fxParticleRender_0073b0ea
fxParticleRender_0073c914:
    lea eax, [esp + 0xd0]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26d0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, eax
    pop eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26c8
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, eax
    pop eax
    push 8
    push eax
    push 0x10
    push 1
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26cc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26d4
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26cc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push eax
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    call FxParticleRenderInsertArray
    jmp fxParticleRender_0073afb7
fxParticleRender_0073c947:
    mov edi, dword ptr [esi + 0x24]
    jmp fxParticleRender_0073ab83
fxParticleRender_0073c94f:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26f0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    mov dword ptr [esp + 0x9c], eax
    jmp fxParticleRender_0073a859
fxParticleRender_0073c960:
    cmp edi, 1
    jne fxParticleRender_0073a739
    mov eax, 0x3f800000
    and ebx, 0xffffff5f
    mov dword ptr [esp + 0xec], eax
    mov dword ptr [esp + 0xe8], eax
    jmp fxParticleRender_0073a798
fxParticleRender_0073c987:
    push 0x20
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26b0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, eax
    pop eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26a8
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, eax
    pop eax
    push 0
    push 2
    push edi
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26ac
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26b4
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26ac
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push eax
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    call FxParticleRenderInsertArray
    jmp fxParticleRender_0073a701
fxParticleRender_0073c9b3:
    push 0x20
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26c0
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, eax
    pop eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26b8
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, eax
    pop eax
    push 0
    push 2
    push edi
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26bc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26c4
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26bc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push eax
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    call FxParticleRenderInsertArray
    mov edi, dword ptr [esi + 0x24]
    jmp fxParticleRender_0073a664
fxParticleRender_0073c9e2:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b26bc
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
    jmp fxParticleRender_0073a664
fxParticleRender_0073c9f1:
    fstp st(0)
    jmp fxParticleRender_0073acf7
fxParticleRender_0073c9f8:
    fstp st(1)
    fstp st(0)
    jmp fxParticleRender_0073bf29
fxParticleRender_0073ca01:
    fstp st(1)
    fstp st(0)
    jmp fxParticleRender_0073bf29
}}
__declspec(naked) void FxParticleRenderNative0073ca0c(){__asm {
    push edi
    push esi
    push ebp
    push ebx
    sub esp, 0x14
    mov eax, edx
    mov esi, eax
    mov ebx, ecx
fxParticleRender_0073ca19:
    cmp esi, 1
    jle fxParticleRender_0073cb45
    mov eax, 1
    mov ebp, esi
    movzx edi, word ptr [ebx]
    mov ecx, esi
    sar ecx, 1
    movzx edx, word ptr [ebx + ecx*2]
    mov word ptr [ebx], dx
    cmp esi, 1
    mov word ptr [ebx + ecx*2], di
    movzx ecx, word ptr [ebx]
    jle fxParticleRender_0073cb07
    add ecx, ecx
    mov dword ptr [esp + 4], ecx
    mov dword ptr [esp + 8], eax
    mov dword ptr [esp], esi
fxParticleRender_0073ca54:
    mov esi, dword ptr [esp + 8]
    lea edi, [esi + esi]
    add edi, ebx
    movzx edx, word ptr [edi]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b276c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov esi, dword ptr [eax]
    pop eax
    mov eax, dword ptr [esp + 4]
    mov dword ptr [esp + 0xc], edx
    fld dword ptr [esi + edx*4]
    fld dword ptr [esi + eax*2]
    fcom st(1)
    fnstsw ax
    sahf 
    jb fxParticleRender_0073caed
    fcom st(1)
    fnstsw ax
    sahf 
    jbe fxParticleRender_0073caed
    fstp st(1)
    dec ebp
    mov eax, dword ptr [esp + 8]
    cmp eax, ebp
    jge fxParticleRender_0073cb4d
    lea ecx, [ebp + ebp]
    add ecx, ebx
    movzx edx, word ptr [ecx]
    fcom dword ptr [esi + edx*4]
    fnstsw ax
    sahf 
    jae fxParticleRender_0073caa6
    fstp st(0)
    jmp fxParticleRender_0073cae1
fxParticleRender_0073caa6:
    lea ecx, [ebp + ebp]
    mov dword ptr [esp + 0x10], edi
fxParticleRender_0073caae:
    add ecx, -2
    dec ebp
    mov eax, dword ptr [esp + 8]
    cmp eax, ebp
    jge fxParticleRender_0073cad2
    lea edi, [ebx + ecx]
    movzx edx, word ptr [edi]
    fcom dword ptr [esi + edx*4]
    fnstsw ax
    sahf 
    jae fxParticleRender_0073caae
    fstp st(0)
    mov ecx, edi
    mov edi, dword ptr [esp + 0x10]
    jmp fxParticleRender_0073cae1
fxParticleRender_0073cad2:
    fstp st(0)
    mov edi, dword ptr [esp + 0x10]
    lea ecx, [ebp + ebp]
    add ecx, ebx
    movzx edx, word ptr [ecx]
fxParticleRender_0073cae1:
    mov word ptr [edi], dx
    mov eax, dword ptr [esp + 0xc]
    mov word ptr [ecx], ax
    jmp fxParticleRender_0073caf5
fxParticleRender_0073caed:
    fstp st(1)
    fstp st(0)
    inc dword ptr [esp + 8]
fxParticleRender_0073caf5:
    mov eax, dword ptr [esp + 8]
    cmp eax, ebp
    jl fxParticleRender_0073ca54
    mov esi, dword ptr [esp]
    movzx ecx, word ptr [ebx]
fxParticleRender_0073cb07:
    lea edx, [eax - 1]
    movzx edi, word ptr [ebx + eax*2 - 2]
    cmp edx, 1
    mov word ptr [ebx], di
    mov word ptr [ebx + eax*2 - 2], cx
    jle fxParticleRender_0073cb3a
    sub esi, ebp
    cmp esi, 1
    jg fxParticleRender_0073cb2a
    mov esi, edx
    jmp fxParticleRender_0073ca19
fxParticleRender_0073cb2a:
    mov ecx, ebx
    call FxParticleRenderNative0073ca0c
    add ebp, ebp
    add ebx, ebp
    jmp fxParticleRender_0073ca19
fxParticleRender_0073cb3a:
    sub esi, ebp
    add ebp, ebp
    add ebx, ebp
    jmp fxParticleRender_0073ca19
fxParticleRender_0073cb45:
    add esp, 0x14
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 
fxParticleRender_0073cb4d:
    fstp st(0)
    lea ecx, [ebp + ebp]
    add ecx, ebx
    movzx edx, word ptr [ecx]
    jmp fxParticleRender_0073cae1
}}
__declspec(naked) void FxParticleRenderNative0073cb5c(){__asm {
    push edi
    push esi
    push ebp
    push ebx
    sub esp, 0x20
    mov ebx, edx
    mov esi, ecx
    xor eax, eax
    xor ebp, ebp
    mov dword ptr [esp + 0x14], eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b270c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    test edx, edx
    jle fxParticleRender_0073cbcc
    lea edi, [ebp + ebp]
    add edi, edi
    sub edi, ebp
    add edi, edi
    add edi, edi
    add edi, edi
    add edi, edi
fxParticleRender_0073cb89:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    cmp ebx, dword ptr [edi + ecx + 8]
    jne fxParticleRender_0073cbc4
    movzx eax, byte ptr [edi + ecx + 0x28]
    test eax, eax
    je fxParticleRender_0073cbcc
    mov ecx, dword ptr [edi + ecx]
    test ecx, ecx
    je fxParticleRender_0073d7e1
    test esi, esi
    je fxParticleRender_0073cbc4
    mov eax, dword ptr [ecx]
    push esi
    call dword ptr [eax + 0x38]
    movzx eax, al
    test eax, eax
    jne fxParticleRender_0073d3c6
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b270c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
fxParticleRender_0073cbc4:
    add edi, 0x30
    inc ebp
    cmp ebp, edx
    jl fxParticleRender_0073cb89
fxParticleRender_0073cbcc:
    cmp ebp, edx
    jl fxParticleRender_0073d143
    xor ebp, ebp
    test edx, edx
    jle fxParticleRender_0073cc0b
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    lea edi, [ebp + ebp]
    add edi, edi
    sub edi, ebp
    add edi, edi
    add edi, edi
    add edi, edi
    add edi, edi
    mov ecx, dword ptr [esp + 0x14]
fxParticleRender_0073cbf3:
    cmp ebx, dword ptr [edi + eax + 8]
    jne fxParticleRender_0073cc03
    test ecx, ecx
    je fxParticleRender_0073cc0b
    cmp dword ptr [edi + eax], 0
    je fxParticleRender_0073cc0b
fxParticleRender_0073cc03:
    add edi, 0x30
    inc ebp
    cmp ebp, edx
    jl fxParticleRender_0073cbf3
fxParticleRender_0073cc0b:
    cmp ebp, edx
    jl fxParticleRender_0073ce3b
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b270c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ebp, dword ptr [eax]
    pop eax
    lea edx, [ebp + 1]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2708
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edi, dword ptr [eax]
    pop eax
    cmp edx, edi
    jg fxParticleRender_0073cc2e
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b270c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
    jmp fxParticleRender_0073ccaa
fxParticleRender_0073cc2e:
    add edi, 8
    cmp edx, edi
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2714
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ebp, dword ptr [eax]
    pop eax
    jg fxParticleRender_0073cc3d
    mov edx, edi
fxParticleRender_0073cc3d:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edi, dword ptr [eax]
    pop eax
    lea eax, [edx + edx]
    mov dword ptr [esp + 0x10], edi
    add eax, eax
    sub eax, edx
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    mov edx, dword ptr [ebp]
    mov ecx, ebp
    push eax
    push edi
    call dword ptr [edx + 0x1c]
    mov dword ptr [esp + 0x14], eax
    mov edi, dword ptr [ebp]
    mov eax, dword ptr [esp + 0x10]
    mov ecx, ebp
    push eax
    call dword ptr [edi + 8]
    mov edx, eax
    mov edi, dword ptr [esp + 0x14]
    and edi, 0xff
    test edi, edi
    je fxParticleRender_0073d550
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b270c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ebp, dword ptr [eax]
    pop eax
    mov eax, 0xaaaaaaab
    mul edx
    shr edx, 5
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2708
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edi
    pop eax
    lea edi, [ebp + 1]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b270c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edi
    pop eax
fxParticleRender_0073ccaa:
    mov ecx, ebp
    lea eax, [ebp + 1]
    cmp ebp, eax
    jge fxParticleRender_0073cd03
    lea edi, [ecx + ecx]
    add edi, edi
    sub edi, ecx
    add edi, edi
    add edi, edi
    add edi, edi
    add edi, edi
    mov dword ptr [esp + 0xc], ebx
fxParticleRender_0073ccc6:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ebx, dword ptr [eax]
    pop eax
    mov edx, edi
    add edx, ebx
    je fxParticleRender_0073ccf7
    xor edx, edx
    mov dword ptr [ebx + edi + 4], edx
    mov dword ptr [ebx + edi + 0x10], edx
    mov dword ptr [ebx + edi], edx
    mov dword ptr [ebx + edi + 0x2c], edx
    mov byte ptr [ebx + edi + 0x28], dl
    mov dword ptr [ebx + edi + 0x18], edx
    mov dword ptr [ebx + edi + 0x24], edx
    mov dword ptr [ebx + edi + 0x20], edx
    mov dword ptr [ebx + edi + 0x1c], edx
fxParticleRender_0073ccf7:
    add edi, 0x30
    inc ecx
    cmp ecx, eax
    jl fxParticleRender_0073ccc6
    mov ebx, dword ptr [esp + 0xc]
fxParticleRender_0073cd03:
    mov edi, dword ptr [esp + 0x38]
    cmp edi, 0x600
    mov edx, 0x600
    jl fxParticleRender_0073cd16
    mov edx, edi
fxParticleRender_0073cd16:
    lea edi, [ebp + ebp]
    add edi, edi
    sub edi, ebp
    add edi, edi
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    mov dword ptr [esp + 0x10], eax
    mov eax, 0xc00
    cmp edx, 0xc00
    jle fxParticleRender_0073cd38
    mov edx, eax
fxParticleRender_0073cd38:
    mov eax, edx
    sar eax, 5
    shr eax, 0x1a
    add eax, edx
    sar eax, 6
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    lea eax, [eax + eax + 0x40]
    mov dword ptr [esp + 0x14], eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2724
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp eax, dword ptr [ecx]
    pop ecx
    jg fxParticleRender_0073d3d1
fxParticleRender_0073cd63:
    mov eax, dword ptr [esp + 0x14]
    mov edx, dword ptr [esp + 0x10]
    cmp eax, dword ptr [edx + edi*8 + 0x10]
    jg fxParticleRender_0073cd83
    mov eax, edx
    cmp ebx, dword ptr [eax + edi*8 + 8]
    jne fxParticleRender_0073cd83
    mov eax, dword ptr [esp + 0x34]
    cmp eax, dword ptr [edx + edi*8 + 0xc]
    je fxParticleRender_0073cde6
fxParticleRender_0073cd83:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073cd9b
    mov eax, edx
    mov ecx, dword ptr [eax + edi*8 + 4]
    test ecx, ecx
    je fxParticleRender_0073cd9b
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 4]
fxParticleRender_0073cd9b:
    mov edx, dword ptr [esp + 0x10]
    mov eax, dword ptr [esp + 0x34]
    mov dword ptr [edx + edi*8 + 4], 0
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov dword ptr [edx + edi*8 + 0xc], eax
    mov eax, dword ptr [esp + 0x14]
    mov dword ptr [edx + edi*8 + 8], ebx
    mov dword ptr [edx + edi*8 + 0x10], eax
    mov edx, dword ptr [ecx]
    add eax, eax
    add eax, eax
    imul eax, dword ptr [esp + 0x34]
    push 0x60
    push eax
    push ebx
    call dword ptr [edx + 0xcc]
    mov edx, dword ptr [esp + 0x10]
    test eax, eax
    mov dword ptr [edx + edi*8 + 4], eax
    je fxParticleRender_0073d72a
fxParticleRender_0073cde6:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    mov ebx, dword ptr [esp + 0x10]
    cmp edx, dword ptr [ebx + edi*8 + 4]
    jne fxParticleRender_0073ce00
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
fxParticleRender_0073ce00:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push 0
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    call dword ptr [edx + 0x13c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    lea edi, [ebp + ebp]
    add edi, edi
    sub edi, ebp
    add edi, edi
    add edi, edi
    add edi, edi
    add edi, edi
    jmp fxParticleRender_0073d159
fxParticleRender_0073ce3b:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    lea edi, [ebp + ebp]
    add edi, edi
    sub edi, ebp
    add edi, edi
    add edi, edi
    add edi, edi
    add edi, edi
    lea eax, [edx + edi]
    mov dword ptr [esp + 0x14], eax
    movzx eax, byte ptr [eax + 0x28]
    test eax, eax
    je fxParticleRender_0073d02e
    mov eax, dword ptr [esp + 0x14]
    mov ecx, dword ptr [eax + 4]
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x18]
    mov edx, dword ptr [esp + 0x14]
    mov eax, dword ptr [edx + 0x24]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov dword ptr [edx + 0x1c], eax
    mov byte ptr [edx + 0x28], 0
    mov edx, dword ptr [edx]
    cmp ecx, edx
    je fxParticleRender_0073ceb0
    test ecx, ecx
    je fxParticleRender_0073ce99
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x2c]
    mov eax, dword ptr [esp + 0x14]
    mov edx, dword ptr [eax]
fxParticleRender_0073ce99:
    test edx, edx
    je fxParticleRender_0073ceaa
    mov eax, dword ptr [edx]
    mov ecx, edx
    call dword ptr [eax + 0x28]
    mov eax, dword ptr [esp + 0x14]
    mov edx, dword ptr [eax]
fxParticleRender_0073ceaa:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
fxParticleRender_0073ceb0:
    mov eax, dword ptr [esp + 0x14]
    mov eax, dword ptr [eax + 8]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2760
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp eax, dword ptr [ecx]
    pop ecx
    je fxParticleRender_0073cfa0
    test al, 4
    je fxParticleRender_0073cf1c
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 0
    call dword ptr [eax + 0x20c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x979a30
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073cef0
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 0
    call dword ptr [eax + 0x194]
fxParticleRender_0073cef0:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d528
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx eax, byte ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073cf71
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2718
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073cf71
    xor eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b271c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push eax
    call dword ptr [edx + 0x1a8]
    jmp fxParticleRender_0073cf71
fxParticleRender_0073cf1c:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 1
    call dword ptr [eax + 0x20c]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x979a30
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073cf44
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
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
    call dword ptr [edx + 0x194]
fxParticleRender_0073cf44:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d528
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx eax, byte ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073cf71
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2718
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073cf71
    mov eax, 1
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b271c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push eax
    call dword ptr [edx + 0x1a8]
fxParticleRender_0073cf71:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    mov eax, dword ptr [esp + 0x14]
    push dword ptr [eax + 8]
    call dword ptr [edx + 0x14c]
    mov eax, dword ptr [esp + 0x14]
    mov eax, dword ptr [eax + 8]
    xor ecx, ecx
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2760
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
    jmp fxParticleRender_0073cfa6
fxParticleRender_0073cfa0:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
fxParticleRender_0073cfa6:
    mov eax, dword ptr [esp + 0x14]
    mov edx, dword ptr [eax + 4]
    cmp ecx, edx
    je fxParticleRender_0073cfdd
    mov dword ptr [esp + 0x1c], edi
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    mov edi, dword ptr [esp + 0x14]
    push dword ptr [edi + 0xc]
    push edx
    push 0
    mov edi, dword ptr [esp + 0x28]
    call dword ptr [eax + 0x138]
    mov eax, dword ptr [esp + 0x14]
    mov eax, dword ptr [eax + 4]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
fxParticleRender_0073cfdd:
    mov dword ptr [esp + 0x1c], edi
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edi, dword ptr [esp + 0x14]
    mov eax, dword ptr [edi + 0x24]
    mov edx, dword ptr [ecx]
    lea edi, [eax + eax]
    add edi, edi
    add eax, eax
    push eax
    xor eax, eax
    push eax
    push edi
    push eax
    push 4
    mov edi, dword ptr [esp + 0x30]
    call dword ptr [edx + 0x154]
    mov eax, dword ptr [esp + 0x14]
    mov ecx, dword ptr [eax + 4]
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x1c]
    xor eax, eax
    mov edx, dword ptr [esp + 0x14]
    mov dword ptr [edx + 0x24], eax
    mov dword ptr [edx + 0x18], eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    lea eax, [edi + edx]
    mov dword ptr [esp + 0x14], eax
fxParticleRender_0073d02e:
    mov eax, dword ptr [esp + 0x38]
    mov ecx, dword ptr [esp + 0x14]
    cmp eax, dword ptr [ecx + 0x10]
    jle fxParticleRender_0073d159
    mov eax, dword ptr [esp + 0x38]
    cmp eax, 0xc00
    mov edx, 0xc00
    jg fxParticleRender_0073d051
    mov edx, eax
fxParticleRender_0073d051:
    mov eax, edx
    sar eax, 5
    shr eax, 0x1a
    add eax, edx
    sar eax, 6
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    lea eax, [eax + eax + 0x40]
    mov dword ptr [esp + 0x10], eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2724
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp eax, dword ptr [ecx]
    pop ecx
    jg fxParticleRender_0073d5b4
fxParticleRender_0073d07c:
    mov edx, dword ptr [esp + 0x14]
    lea eax, [edx + 4]
    mov dword ptr [esp + 0x18], eax
    mov eax, dword ptr [esp + 0x10]
    cmp eax, dword ptr [edx + 0x10]
    jg fxParticleRender_0073d0a6
    mov eax, dword ptr [esp + 0x18]
    cmp ebx, dword ptr [eax + 4]
    jne fxParticleRender_0073d0a6
    mov eax, dword ptr [esp + 0x34]
    mov edx, dword ptr [esp + 0x18]
    cmp eax, dword ptr [edx + 8]
    je fxParticleRender_0073d102
fxParticleRender_0073d0a6:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073d0be
    mov eax, dword ptr [esp + 0x18]
    mov ecx, dword ptr [eax]
    test ecx, ecx
    je fxParticleRender_0073d0be
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 4]
fxParticleRender_0073d0be:
    mov edx, dword ptr [esp + 0x18]
    mov eax, dword ptr [esp + 0x34]
    mov dword ptr [edx], 0
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov dword ptr [edx + 8], eax
    mov eax, dword ptr [esp + 0x10]
    mov dword ptr [edx + 4], ebx
    mov dword ptr [edx + 0xc], eax
    mov edx, dword ptr [ecx]
    add eax, eax
    add eax, eax
    imul eax, dword ptr [esp + 0x34]
    push 0x60
    push eax
    push ebx
    call dword ptr [edx + 0xcc]
    mov edx, dword ptr [esp + 0x18]
    test eax, eax
    mov dword ptr [edx], eax
    je fxParticleRender_0073d587
fxParticleRender_0073d102:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    mov ebx, dword ptr [esp + 0x14]
    cmp edx, dword ptr [ebx + 4]
    jne fxParticleRender_0073d11b
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
fxParticleRender_0073d11b:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push 0
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    call dword ptr [edx + 0x13c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    jmp fxParticleRender_0073d159
fxParticleRender_0073d143:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    lea edi, [ebp + ebp]
    add edi, edi
    sub edi, ebp
    add edi, edi
    add edi, edi
    add edi, edi
    add edi, edi
fxParticleRender_0073d159:
    mov dword ptr [edi + edx], esi
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ebx, dword ptr [eax]
    pop eax
    add ebx, edi
    mov edx, dword ptr [esp + 0x38]
    test edx, edx
    je fxParticleRender_0073d3b2
    movzx ecx, byte ptr [ebx + 0x28]
    test ecx, ecx
    je fxParticleRender_0073d312
    mov edx, dword ptr [ebx + 0x24]
    cmp edx, dword ptr [ebx + 0x10]
    jne fxParticleRender_0073d312
    test ecx, ecx
    je fxParticleRender_0073d312
    mov ecx, dword ptr [ebx + 4]
    mov edx, dword ptr [ecx]
    call dword ptr [edx + 0x18]
    mov edx, dword ptr [ebx + 0x24]
    mov eax, dword ptr [ebx]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov dword ptr [ebx + 0x1c], edx
    cmp ecx, eax
    mov byte ptr [ebx + 0x28], 0
    je fxParticleRender_0073d1cb
    test ecx, ecx
    je fxParticleRender_0073d1b9
    mov edx, dword ptr [ecx]
    call dword ptr [edx + 0x2c]
    mov eax, dword ptr [ebx]
fxParticleRender_0073d1b9:
    test eax, eax
    je fxParticleRender_0073d1c6
    mov edx, dword ptr [eax]
    mov ecx, eax
    call dword ptr [edx + 0x28]
    mov eax, dword ptr [ebx]
fxParticleRender_0073d1c6:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
fxParticleRender_0073d1cb:
    mov edx, dword ptr [ebx + 8]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2760
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp edx, dword ptr [eax]
    pop eax
    je fxParticleRender_0073d2b4
    test dl, 4
    je fxParticleRender_0073d235
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push 0
    call dword ptr [edx + 0x20c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x979a30
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073d208
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push 0
    call dword ptr [edx + 0x194]
fxParticleRender_0073d208:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d528
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx edx, byte ptr [eax]
    pop eax
    test edx, edx
    je fxParticleRender_0073d28c
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2718
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073d28c
    xor edx, edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov esi, dword ptr [ecx]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b271c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
    push edx
    call dword ptr [esi + 0x1a8]
    jmp fxParticleRender_0073d28c
fxParticleRender_0073d235:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push 1
    call dword ptr [edx + 0x20c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x979a30
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    test edx, edx
    je fxParticleRender_0073d25e
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov esi, dword ptr [ecx]
    push edx
    call dword ptr [esi + 0x194]
fxParticleRender_0073d25e:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d528
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx edx, byte ptr [eax]
    pop eax
    test edx, edx
    je fxParticleRender_0073d28c
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2718
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073d28c
    mov edx, 1
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov esi, dword ptr [ecx]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b271c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
    push edx
    call dword ptr [esi + 0x1a8]
fxParticleRender_0073d28c:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push dword ptr [ebx + 8]
    call dword ptr [edx + 0x14c]
    mov edx, dword ptr [ebx + 8]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2760
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
    xor edx, edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
    jmp fxParticleRender_0073d2ba
fxParticleRender_0073d2b4:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
fxParticleRender_0073d2ba:
    mov esi, dword ptr [ebx + 4]
    cmp edx, esi
    je fxParticleRender_0073d2de
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push dword ptr [ebx + 0xc]
    push esi
    push 0
    call dword ptr [edx + 0x138]
    mov edx, dword ptr [ebx + 4]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
fxParticleRender_0073d2de:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov esi, dword ptr [ebx + 0x24]
    mov edx, dword ptr [ecx]
    xor eax, eax
    lea edi, [esi + esi]
    add edi, edi
    add esi, esi
    push esi
    push eax
    push edi
    push eax
    push 4
    call dword ptr [edx + 0x154]
    mov ecx, dword ptr [ebx + 4]
    mov edx, dword ptr [ecx]
    call dword ptr [edx + 0x1c]
    xor edx, edx
    movzx ecx, byte ptr [ebx + 0x28]
    mov dword ptr [ebx + 0x24], edx
    mov dword ptr [ebx + 0x18], edx
fxParticleRender_0073d312:
    test ecx, ecx
    jne fxParticleRender_0073d34f
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2768
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    lea edx, [ecx + 1]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2768
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
    cmp dword ptr [ebx], 0
    mov dword ptr [ebx + 0x14], ecx
    je fxParticleRender_0073d784
    mov ecx, dword ptr [ebx + 4]
    lea edx, [ebx + 0x2c]
    mov edi, dword ptr [ecx]
    xor esi, esi
    push 0x14
    push edx
    push esi
    push esi
    call dword ptr [edi + 0x14]
    test eax, eax
    je fxParticleRender_0073d757
fxParticleRender_0073d34b:
    mov byte ptr [ebx + 0x28], 1
fxParticleRender_0073d34f:
    mov edx, dword ptr [ebx + 0x20]
    mov ecx, dword ptr [esp + 0x38]
    cmp ecx, edx
    jle fxParticleRender_0073d35c
    mov edx, ecx
fxParticleRender_0073d35c:
    mov edi, dword ptr [ebx + 0x10]
    mov dword ptr [ebx + 0x20], edx
    mov edx, dword ptr [ebx + 0x24]
    lea esi, [ecx + edx]
    cmp esi, edi
    jle fxParticleRender_0073d38f
    sub edi, edx
    mov edx, dword ptr [esp + 0x40]
    mov dword ptr [edx], edi
    mov edx, dword ptr [ebx + 0x24]
    mov ecx, dword ptr [ebx + 0x10]
    mov dword ptr [ebx + 0x18], edx
    mov esi, dword ptr [ebx + 0xc]
    imul edx, esi
    mov dword ptr [ebx + 0x24], ecx
    add edx, edx
    add edx, edx
    add edx, dword ptr [ebx + 0x2c]
    jmp fxParticleRender_0073d3b4
fxParticleRender_0073d38f:
    mov edx, dword ptr [esp + 0x40]
    mov ecx, dword ptr [esp + 0x38]
    mov dword ptr [edx], ecx
    mov edx, dword ptr [ebx + 0x24]
    lea esi, [ecx + edx]
    mov dword ptr [ebx + 0x18], edx
    mov dword ptr [ebx + 0x24], esi
    imul edx, dword ptr [ebx + 0xc]
    add edx, edx
    add edx, edx
    add edx, dword ptr [ebx + 0x2c]
    jmp fxParticleRender_0073d3b4
fxParticleRender_0073d3b2:
    xor edx, edx
fxParticleRender_0073d3b4:
    mov ecx, dword ptr [esp + 0x3c]
    mov eax, ebp
    mov dword ptr [ecx], edx
    add esp, 0x20
    pop ebx
    pop ebp
    pop esi
    pop edi
    ret 0x10
fxParticleRender_0073d3c6:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b270c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    jmp fxParticleRender_0073cbcc
fxParticleRender_0073d3d1:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    test ecx, ecx
    je fxParticleRender_0073d3f1
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073d3f1
    mov edx, dword ptr [eax]
    mov ecx, eax
    call dword ptr [edx + 4]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
fxParticleRender_0073d3f1:
    mov dword ptr [esp + 0x1c], edi
    mov edi, dword ptr [esp + 0x14]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2724
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edi
    pop eax
    mov edx, dword ptr [ecx]
    lea edi, [edi + edi]
    add edi, edi
    lea eax, [edi + edi]
    add eax, edi
    push 0
    push eax
    mov edi, dword ptr [esp + 0x24]
    call dword ptr [edx + 0xd0]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    test eax, eax
    je fxParticleRender_0073d51e
fxParticleRender_0073d425:
    mov edx, dword ptr [eax]
    lea ecx, [esp + 4]
    push 4
    push ecx
    xor ecx, ecx
    push ecx
    push ecx
    mov ecx, eax
    call dword ptr [edx + 0x14]
    test eax, eax
    je fxParticleRender_0073d4f1
fxParticleRender_0073d43f:
    xor eax, eax
    xor edx, edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2724
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    jle fxParticleRender_0073d4b1
    mov ecx, dword ptr [esp + 4]
    mov dword ptr [esp + 8], esi
    mov dword ptr [esp + 0xc], ebx
fxParticleRender_0073d458:
    mov word ptr [ecx], ax
    lea esi, [eax + 1]
    movzx ebx, si
    mov ecx, dword ptr [esp + 4]
    inc edx
    mov word ptr [ecx + 2], bx
    lea ecx, [eax + 2]
    movzx ecx, cx
    mov esi, dword ptr [esp + 4]
    mov word ptr [esi + 4], cx
    mov esi, dword ptr [esp + 4]
    mov word ptr [esi + 6], cx
    mov ecx, dword ptr [esp + 4]
    mov word ptr [ecx + 8], bx
    lea ecx, [eax + 3]
    mov ebx, dword ptr [esp + 4]
    add eax, 4
    mov word ptr [ebx + 0xa], cx
    mov ecx, dword ptr [esp + 4]
    add ecx, 0xc
    mov dword ptr [esp + 4], ecx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2724
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp edx, dword ptr [eax]
    pop eax
    jl fxParticleRender_0073d458
    mov esi, dword ptr [esp + 8]
    mov ebx, dword ptr [esp + 0xc]
fxParticleRender_0073d4b1:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x1c]
    test eax, eax
    jne fxParticleRender_0073cd63
    mov ecx, 0xa0712c
    mov edx, 0x2d
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073cd63
fxParticleRender_0073d4f1:
    mov ecx, 0xa0712c
    mov edx, 0x24
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073d43f
fxParticleRender_0073d51e:
    mov ecx, 0xa0712c
    mov edx, 0x22
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    jmp fxParticleRender_0073d425
fxParticleRender_0073d550:
    push 8
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, eax
    pop eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2708
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, eax
    pop eax
    push 0
    push 0x30
    push 1
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b270c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2714
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b270c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push eax
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    call FxParticleRenderInsertArray
    mov ebp, eax
    test ebp, ebp
    jl fxParticleRender_0073cd03
    jmp fxParticleRender_0073ccaa
fxParticleRender_0073d587:
    mov ecx, 0xa0712c
    mov edx, 0x42
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    call dword ptr [edx + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073d102
fxParticleRender_0073d5b4:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    test ecx, ecx
    je fxParticleRender_0073d5d4
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073d5d4
    mov edx, dword ptr [eax]
    mov ecx, eax
    call dword ptr [edx + 4]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
fxParticleRender_0073d5d4:
    mov dword ptr [esp + 0x1c], edi
    mov edi, dword ptr [esp + 0x10]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2724
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edi
    pop eax
    mov edx, dword ptr [ecx]
    lea edi, [edi + edi]
    add edi, edi
    lea eax, [edi + edi]
    add eax, edi
    push 0
    push eax
    mov edi, dword ptr [esp + 0x24]
    call dword ptr [edx + 0xd0]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    test eax, eax
    je fxParticleRender_0073d6f8
fxParticleRender_0073d608:
    mov edx, dword ptr [eax]
    lea ecx, [esp]
    push 4
    push ecx
    xor ecx, ecx
    push ecx
    push ecx
    mov ecx, eax
    call dword ptr [edx + 0x14]
    test eax, eax
    je fxParticleRender_0073d6cb
fxParticleRender_0073d621:
    xor eax, eax
    xor edx, edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2724
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    jle fxParticleRender_0073d68b
    mov ecx, dword ptr [esp]
    mov dword ptr [esp + 8], esi
    mov dword ptr [esp + 0xc], ebx
fxParticleRender_0073d639:
    mov word ptr [ecx], ax
    lea esi, [eax + 1]
    movzx ebx, si
    mov ecx, dword ptr [esp]
    inc edx
    mov word ptr [ecx + 2], bx
    lea ecx, [eax + 2]
    movzx ecx, cx
    mov esi, dword ptr [esp]
    mov word ptr [esi + 4], cx
    mov esi, dword ptr [esp]
    mov word ptr [esi + 6], cx
    mov ecx, dword ptr [esp]
    mov word ptr [ecx + 8], bx
    lea ecx, [eax + 3]
    mov ebx, dword ptr [esp]
    add eax, 4
    mov word ptr [ebx + 0xa], cx
    mov ecx, dword ptr [esp]
    add ecx, 0xc
    mov dword ptr [esp], ecx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2724
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp edx, dword ptr [eax]
    pop eax
    jl fxParticleRender_0073d639
    mov esi, dword ptr [esp + 8]
    mov ebx, dword ptr [esp + 0xc]
fxParticleRender_0073d68b:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x1c]
    test eax, eax
    jne fxParticleRender_0073d07c
    mov ecx, 0xa0712c
    mov edx, 0x2d
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073d07c
fxParticleRender_0073d6cb:
    mov ecx, 0xa0712c
    mov edx, 0x24
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073d621
fxParticleRender_0073d6f8:
    mov ecx, 0xa0712c
    mov edx, 0x22
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    jmp fxParticleRender_0073d608
fxParticleRender_0073d72a:
    mov ecx, 0xa0712c
    mov edx, 0x42
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    call dword ptr [edx + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073cde6
fxParticleRender_0073d757:
    mov ecx, 0xa0712c
    mov edx, 0x70
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    call dword ptr [edx + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073d34b
fxParticleRender_0073d784:
    mov esi, dword ptr [ebx + 0x10]
    mov edi, dword ptr [esp + 0x38]
    cmp edi, esi
    jge fxParticleRender_0073d791
    mov esi, edi
fxParticleRender_0073d791:
    mov ecx, dword ptr [ebx + 4]
    lea eax, [ebx + 0x2c]
    mov edx, dword ptr [ecx]
    mov edi, dword ptr [ebx + 0xc]
    add edi, edi
    add edi, edi
    imul esi, edi
    push 0x14
    push eax
    push esi
    push 0
    call dword ptr [edx + 0x14]
    test eax, eax
    jne fxParticleRender_0073d34b
    mov ecx, 0xa0712c
    mov edx, 0x74
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    call dword ptr [edx + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073d34b
fxParticleRender_0073d7e1:
    mov eax, 1
    mov dword ptr [esp + 0x14], eax
    jmp fxParticleRender_0073cbc4
}}
__declspec(naked) void FxParticleRenderNative0073dc4c(){__asm {
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    test edx, edx
    je fxParticleRender_0073dc9a
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 0
    push edx
    call dword ptr [eax + 0x13c]
    xor eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9a1218
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx edx, byte ptr [eax]
    pop eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2760
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b271c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2718
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
    mov edx, dword ptr [ecx]
    push eax
    call dword ptr [edx + 0x208]
fxParticleRender_0073dc9a:
    ret 
}}
__declspec(naked) void FxParticleRenderNative0073dc9c(){__asm {
    call FxParticleRenderNative0073dd30
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    test ecx, ecx
    je fxParticleRender_0073dcb0
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x2c]
fxParticleRender_0073dcb0:
    xor eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2718
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b271c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp edx, dword ptr [eax]
    pop eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    je fxParticleRender_0073dce0
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9a1218
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx edx, byte ptr [eax]
    pop eax
    push edx
    call dword ptr [eax + 0x1a8]
fxParticleRender_0073dce0:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 1
    call dword ptr [eax + 0x208]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 1
    call dword ptr [eax + 0x20c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2760
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    test byte ptr [eax], 4
    pop eax
    je fxParticleRender_0073dd22
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x979a30
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    test edx, edx
    je fxParticleRender_0073dd22
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push edx
    call dword ptr [eax + 0x194]
fxParticleRender_0073dd22:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2760
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
    ret 
}}
__declspec(naked) void FxParticleRenderNative0073dd30(){__asm {
    push ebx
    sub esp, 0x30
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b270c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    test eax, eax
    jne fxParticleRender_0073dd42
    add esp, 0x30
    pop ebx
    ret 
fxParticleRender_0073dd42:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    jle fxParticleRender_0073e6b4
    lea ecx, [eax - 1]
    lea ebx, [eax + eax - 2]
    add ebx, ebx
    sub ebx, ecx
    add ebx, ebx
    add ebx, ebx
    add ebx, ebx
    add ebx, ebx
    add ebx, edx
fxParticleRender_0073dd63:
    mov ecx, dword ptr [ebx + 0x14]
    cmp ecx, dword ptr [edx + 0x14]
    jle fxParticleRender_0073e052
    xor ebx, ebx
    test eax, eax
    jle fxParticleRender_0073e345
    mov dword ptr [esp + 0x24], esi
    mov dword ptr [esp + 0x20], edi
    mov dword ptr [esp + 0x1c], ebp
    mov ebp, edx
    jmp fxParticleRender_0073dd8f
fxParticleRender_0073dd89:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ebp, dword ptr [eax]
    pop eax
fxParticleRender_0073dd8f:
    lea edi, [ebx + ebx]
    add edi, edi
    sub edi, ebx
    add edi, edi
    lea esi, [edi + edi]
    add esi, esi
    add esi, esi
    mov dword ptr [esp + 0x10], esi
    lea esi, [ebp + esi]
    movzx eax, byte ptr [esi + 0x28]
    test eax, eax
    je fxParticleRender_0073df32
    mov ecx, dword ptr [esi + 4]
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x18]
    mov eax, dword ptr [esi + 0x24]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [esi]
    mov dword ptr [esi + 0x1c], eax
    cmp ecx, edx
    mov byte ptr [esi + 0x28], 0
    je fxParticleRender_0073ddef
    test ecx, ecx
    je fxParticleRender_0073dddc
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x2c]
    mov edx, dword ptr [esi]
fxParticleRender_0073dddc:
    test edx, edx
    je fxParticleRender_0073dde9
    mov eax, dword ptr [edx]
    mov ecx, edx
    call dword ptr [eax + 0x28]
    mov edx, dword ptr [esi]
fxParticleRender_0073dde9:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
fxParticleRender_0073ddef:
    mov eax, dword ptr [esi + 8]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2760
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp eax, dword ptr [ecx]
    pop ecx
    je fxParticleRender_0073ded3
    test al, 4
    je fxParticleRender_0073de57
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 0
    call dword ptr [eax + 0x20c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x979a30
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073de2b
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 0
    call dword ptr [eax + 0x194]
fxParticleRender_0073de2b:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d528
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx eax, byte ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073deac
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2718
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073deac
    xor eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b271c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push eax
    call dword ptr [edx + 0x1a8]
    jmp fxParticleRender_0073deac
fxParticleRender_0073de57:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 1
    call dword ptr [eax + 0x20c]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x979a30
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073de7f
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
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
    call dword ptr [edx + 0x194]
fxParticleRender_0073de7f:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d528
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx eax, byte ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073deac
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2718
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073deac
    mov eax, 1
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b271c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    push eax
    call dword ptr [edx + 0x1a8]
fxParticleRender_0073deac:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push dword ptr [esi + 8]
    call dword ptr [eax + 0x14c]
    mov eax, dword ptr [esi + 8]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2760
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    xor eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
    jmp fxParticleRender_0073ded8
fxParticleRender_0073ded3:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
fxParticleRender_0073ded8:
    mov edx, dword ptr [esi + 4]
    cmp eax, edx
    je fxParticleRender_0073defb
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push dword ptr [esi + 0xc]
    push edx
    push 0
    call dword ptr [eax + 0x138]
    mov eax, dword ptr [esi + 4]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
fxParticleRender_0073defb:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov ebp, dword ptr [esi + 0x24]
    mov edx, dword ptr [ecx]
    lea eax, [ebp + ebp]
    add eax, eax
    add ebp, ebp
    push ebp
    xor ebp, ebp
    push ebp
    push eax
    push ebp
    push 4
    call dword ptr [edx + 0x154]
    mov ecx, dword ptr [esi + 4]
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x1c]
    xor eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ebp, dword ptr [eax]
    pop eax
    mov dword ptr [esi + 0x24], eax
    mov dword ptr [esi + 0x18], eax
fxParticleRender_0073df32:
    mov eax, dword ptr [ebp + edi*8 + 0x20]
    cmp eax, dword ptr [ebp + edi*8 + 0x10]
    jle fxParticleRender_0073e040
    mov esi, dword ptr [ebp + edi*8 + 8]
    mov ecx, dword ptr [ebp + edi*8 + 0xc]
    cmp eax, 0xc00
    mov dword ptr [esp + 0x18], ecx
    mov ecx, 0xc00
    jle fxParticleRender_0073df5a
    mov eax, ecx
fxParticleRender_0073df5a:
    mov ecx, eax
    sar ecx, 5
    shr ecx, 0x1a
    add ecx, eax
    sar ecx, 6
    add ecx, ecx
    add ecx, ecx
    add ecx, ecx
    add ecx, ecx
    add ecx, ecx
    lea eax, [ecx + ecx + 0x40]
    mov dword ptr [esp + 0x14], eax
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2724
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp eax, dword ptr [ecx]
    pop ecx
    jg fxParticleRender_0073e381
fxParticleRender_0073df85:
    mov ecx, dword ptr [esp + 0x10]
    add ecx, ebp
    mov eax, dword ptr [esp + 0x14]
    mov dword ptr [esp + 0x10], ecx
    cmp eax, dword ptr [ecx + 0x10]
    jg fxParticleRender_0073dfa8
    mov eax, ecx
    cmp esi, dword ptr [eax + 8]
    jne fxParticleRender_0073dfa8
    mov eax, dword ptr [esp + 0x18]
    cmp eax, dword ptr [ecx + 0xc]
    je fxParticleRender_0073e00b
fxParticleRender_0073dfa8:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073dfbf
    mov eax, ecx
    mov ecx, dword ptr [eax + 4]
    test ecx, ecx
    je fxParticleRender_0073dfbf
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 4]
fxParticleRender_0073dfbf:
    mov dword ptr [esp + 0x28], edi
    mov eax, dword ptr [esp + 0x10]
    mov edi, dword ptr [esp + 0x18]
    mov dword ptr [eax + 4], 0
    mov edx, dword ptr [esp + 0x14]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov dword ptr [eax + 0xc], edi
    mov dword ptr [eax + 8], esi
    mov dword ptr [eax + 0x10], edx
    mov eax, dword ptr [ecx]
    add edx, edx
    add edx, edx
    imul edx, edi
    push 0x60
    push edx
    push esi
    mov edi, dword ptr [esp + 0x34]
    call dword ptr [eax + 0xcc]
    mov ecx, dword ptr [esp + 0x10]
    test eax, eax
    mov dword ptr [ecx + 4], eax
    je fxParticleRender_0073e354
fxParticleRender_0073e00b:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    cmp eax, dword ptr [ebp + edi*8 + 4]
    jne fxParticleRender_0073e020
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
fxParticleRender_0073e020:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    push 0
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    call dword ptr [eax + 0x13c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
fxParticleRender_0073e040:
    inc ebx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b270c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp ebx, dword ptr [eax]
    pop eax
    jl fxParticleRender_0073dd89
    jmp fxParticleRender_0073e339
fxParticleRender_0073e052:
    dec eax
    test eax, eax
    jl fxParticleRender_0073e345
    mov dword ptr [esp + 0x24], esi
    mov ebx, eax
    mov dword ptr [esp + 0x20], edi
    mov dword ptr [esp + 0x1c], ebp
    mov ebp, edx
    jmp fxParticleRender_0073e073
fxParticleRender_0073e06d:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ebp, dword ptr [eax]
    pop eax
fxParticleRender_0073e073:
    lea edi, [ebx + ebx]
    add edi, edi
    sub edi, ebx
    add edi, edi
    lea esi, [edi + edi]
    add esi, esi
    add esi, esi
    mov dword ptr [esp + 0x14], esi
    lea esi, [ebp + esi]
    movzx ecx, byte ptr [esi + 0x28]
    test ecx, ecx
    je fxParticleRender_0073e21b
    mov ecx, dword ptr [esi + 4]
    mov edx, dword ptr [ecx]
    call dword ptr [edx + 0x18]
    mov edx, dword ptr [esi + 0x24]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [esi]
    mov dword ptr [esi + 0x1c], edx
    cmp ecx, eax
    mov byte ptr [esi + 0x28], 0
    je fxParticleRender_0073e0d2
    test ecx, ecx
    je fxParticleRender_0073e0c0
    mov edx, dword ptr [ecx]
    call dword ptr [edx + 0x2c]
    mov eax, dword ptr [esi]
fxParticleRender_0073e0c0:
    test eax, eax
    je fxParticleRender_0073e0cd
    mov edx, dword ptr [eax]
    mov ecx, eax
    call dword ptr [edx + 0x28]
    mov eax, dword ptr [esi]
fxParticleRender_0073e0cd:
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b275c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
fxParticleRender_0073e0d2:
    mov edx, dword ptr [esi + 8]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2760
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp edx, dword ptr [eax]
    pop eax
    je fxParticleRender_0073e1bb
    test dl, 4
    je fxParticleRender_0073e13c
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push 0
    call dword ptr [edx + 0x20c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x979a30
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073e10f
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push 0
    call dword ptr [edx + 0x194]
fxParticleRender_0073e10f:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d528
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx edx, byte ptr [eax]
    pop eax
    test edx, edx
    je fxParticleRender_0073e193
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2718
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073e193
    xor edx, edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov ebp, dword ptr [ecx]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b271c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
    push edx
    call dword ptr [ebp + 0x1a8]
    jmp fxParticleRender_0073e193
fxParticleRender_0073e13c:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push 1
    call dword ptr [edx + 0x20c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x979a30
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov edx, dword ptr [eax]
    pop eax
    test edx, edx
    je fxParticleRender_0073e165
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov ebp, dword ptr [ecx]
    push edx
    call dword ptr [ebp + 0x194]
fxParticleRender_0073e165:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x92d528
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    movzx edx, byte ptr [eax]
    pop eax
    test edx, edx
    je fxParticleRender_0073e193
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2718
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073e193
    mov edx, 1
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov ebp, dword ptr [ecx]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b271c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
    push edx
    call dword ptr [ebp + 0x1a8]
fxParticleRender_0073e193:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push dword ptr [esi + 8]
    call dword ptr [edx + 0x14c]
    mov edx, dword ptr [esi + 8]
    xor ecx, ecx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2760
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
    jmp fxParticleRender_0073e1c1
fxParticleRender_0073e1bb:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
fxParticleRender_0073e1c1:
    mov edx, dword ptr [esi + 4]
    cmp ecx, edx
    je fxParticleRender_0073e1e5
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov ebp, dword ptr [ecx]
    push dword ptr [esi + 0xc]
    push edx
    push 0
    call dword ptr [ebp + 0x138]
    mov edx, dword ptr [esi + 4]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], edx
    pop eax
fxParticleRender_0073e1e5:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [esi + 0x24]
    mov ebp, dword ptr [ecx]
    lea edx, [eax + eax]
    add edx, edx
    add eax, eax
    push eax
    xor eax, eax
    push eax
    push edx
    push eax
    push 4
    call dword ptr [ebp + 0x154]
    mov ecx, dword ptr [esi + 4]
    mov edx, dword ptr [ecx]
    call dword ptr [edx + 0x1c]
    xor edx, edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2710
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ebp, dword ptr [eax]
    pop eax
    mov dword ptr [esi + 0x24], edx
    mov dword ptr [esi + 0x18], edx
fxParticleRender_0073e21b:
    mov ecx, dword ptr [ebp + edi*8 + 0x20]
    cmp ecx, dword ptr [ebp + edi*8 + 0x10]
    jle fxParticleRender_0073e32b
    mov esi, dword ptr [ebp + edi*8 + 8]
    mov eax, dword ptr [ebp + edi*8 + 0xc]
    cmp ecx, 0xc00
    mov dword ptr [esp + 8], eax
    mov eax, 0xc00
    jle fxParticleRender_0073e244
    mov ecx, eax
fxParticleRender_0073e244:
    mov eax, ecx
    sar eax, 5
    shr eax, 0x1a
    add eax, ecx
    sar eax, 6
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    add eax, eax
    lea ecx, [eax + eax + 0x40]
    mov dword ptr [esp + 0x10], ecx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2724
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp ecx, dword ptr [eax]
    pop eax
    jg fxParticleRender_0073e508
fxParticleRender_0073e26f:
    mov eax, dword ptr [esp + 0x14]
    add eax, ebp
    mov ecx, dword ptr [esp + 0x10]
    mov dword ptr [esp + 0x14], eax
    cmp ecx, dword ptr [eax + 0x10]
    jg fxParticleRender_0073e292
    mov ecx, eax
    cmp esi, dword ptr [ecx + 8]
    jne fxParticleRender_0073e292
    mov ecx, dword ptr [esp + 8]
    cmp ecx, dword ptr [eax + 0xc]
    je fxParticleRender_0073e2f5
fxParticleRender_0073e292:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    je fxParticleRender_0073e2a9
    mov ecx, eax
    mov ecx, dword ptr [ecx + 4]
    test ecx, ecx
    je fxParticleRender_0073e2a9
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 4]
fxParticleRender_0073e2a9:
    mov dword ptr [esp + 0x28], edi
    mov ecx, dword ptr [esp + 0x14]
    mov edi, dword ptr [esp + 8]
    mov dword ptr [ecx + 4], 0
    mov edx, dword ptr [esp + 0x10]
    mov dword ptr [ecx + 0xc], edi
    mov dword ptr [ecx + 8], esi
    mov dword ptr [ecx + 0x10], edx
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    add edx, edx
    add edx, edx
    imul edx, edi
    push 0x60
    push edx
    push esi
    mov edi, dword ptr [esp + 0x34]
    call dword ptr [eax + 0xcc]
    mov ecx, dword ptr [esp + 0x14]
    test eax, eax
    mov dword ptr [ecx + 4], eax
    je fxParticleRender_0073e687
fxParticleRender_0073e2f5:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    cmp ecx, dword ptr [ebp + edi*8 + 4]
    jne fxParticleRender_0073e30b
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
fxParticleRender_0073e30b:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov edx, dword ptr [ecx]
    push 0
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    push dword ptr [eax]
    mov eax,dword ptr [esp]
    xchg eax,dword ptr [esp+4]
    lea esp,[esp+4]
    call dword ptr [edx + 0x13c]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2764
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
fxParticleRender_0073e32b:
    dec ebx
    test ebx, ebx
    jge fxParticleRender_0073e06d
    jmp fxParticleRender_0073e4f7
fxParticleRender_0073e339:
    mov esi, dword ptr [esp + 0x24]
    mov edi, dword ptr [esp + 0x20]
    mov ebp, dword ptr [esp + 0x1c]
fxParticleRender_0073e345:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2768
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], 0
    pop eax
    add esp, 0x30
    pop ebx
    ret 
fxParticleRender_0073e354:
    mov ecx, 0xa0712c
    mov edx, 0x42
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073e00b
fxParticleRender_0073e381:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    test ecx, ecx
    je fxParticleRender_0073e3a1
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073e3a1
    mov edx, dword ptr [eax]
    mov ecx, eax
    call dword ptr [edx + 4]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
fxParticleRender_0073e3a1:
    mov dword ptr [esp + 0x2c], esi
    mov esi, dword ptr [esp + 0x14]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2724
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], esi
    pop eax
    mov eax, dword ptr [ecx]
    lea esi, [esi + esi]
    add esi, esi
    lea edx, [esi + esi]
    add edx, esi
    push 0
    push edx
    mov esi, dword ptr [esp + 0x34]
    call dword ptr [eax + 0xd0]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    test eax, eax
    je fxParticleRender_0073e4c5
fxParticleRender_0073e3d5:
    mov edx, dword ptr [eax]
    lea ecx, [esp]
    push 4
    push ecx
    xor ecx, ecx
    push ecx
    push ecx
    mov ecx, eax
    call dword ptr [edx + 0x14]
    test eax, eax
    je fxParticleRender_0073e498
fxParticleRender_0073e3ee:
    xor edx, edx
    xor eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2724
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    jle fxParticleRender_0073e458
    mov ecx, dword ptr [esp]
    mov dword ptr [esp + 8], ebx
    mov dword ptr [esp + 0xc], ebp
fxParticleRender_0073e406:
    mov word ptr [ecx], dx
    lea ebp, [edx + 1]
    movzx ebx, bp
    mov ecx, dword ptr [esp]
    inc eax
    mov word ptr [ecx + 2], bx
    lea ecx, [edx + 2]
    movzx ecx, cx
    mov ebp, dword ptr [esp]
    mov word ptr [ebp + 4], cx
    mov ebp, dword ptr [esp]
    mov word ptr [ebp + 6], cx
    mov ecx, dword ptr [esp]
    mov word ptr [ecx + 8], bx
    lea ecx, [edx + 3]
    mov ebx, dword ptr [esp]
    add edx, 4
    mov word ptr [ebx + 0xa], cx
    mov ecx, dword ptr [esp]
    add ecx, 0xc
    mov dword ptr [esp], ecx
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2724
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp eax, dword ptr [ecx]
    pop ecx
    jl fxParticleRender_0073e406
    mov ebx, dword ptr [esp + 8]
    mov ebp, dword ptr [esp + 0xc]
fxParticleRender_0073e458:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x1c]
    test eax, eax
    jne fxParticleRender_0073df85
    mov ecx, 0xa0712c
    mov edx, 0x2d
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073df85
fxParticleRender_0073e498:
    mov ecx, 0xa0712c
    mov edx, 0x24
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073e3ee
fxParticleRender_0073e4c5:
    mov ecx, 0xa0712c
    mov edx, 0x22
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    jmp fxParticleRender_0073e3d5
fxParticleRender_0073e4f7:
    mov esi, dword ptr [esp + 0x24]
    mov edi, dword ptr [esp + 0x20]
    mov ebp, dword ptr [esp + 0x1c]
    jmp fxParticleRender_0073e345
fxParticleRender_0073e508:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    test ecx, ecx
    je fxParticleRender_0073e528
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    test eax, eax
    je fxParticleRender_0073e528
    mov edx, dword ptr [eax]
    mov ecx, eax
    call dword ptr [edx + 4]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
fxParticleRender_0073e528:
    mov dword ptr [esp + 0x2c], esi
    mov esi, dword ptr [esp + 0x10]
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2724
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [eax], esi
    pop eax
    mov eax, dword ptr [ecx]
    lea esi, [esi + esi]
    add esi, esi
    lea edx, [esi + esi]
    add edx, esi
    push 0
    push edx
    mov esi, dword ptr [esp + 0x34]
    call dword ptr [eax + 0xd0]
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov dword ptr [ecx], eax
    pop ecx
    test eax, eax
    je fxParticleRender_0073e655
fxParticleRender_0073e55c:
    mov edx, dword ptr [eax]
    lea ecx, [esp + 4]
    push 4
    push ecx
    xor ecx, ecx
    push ecx
    push ecx
    mov ecx, eax
    call dword ptr [edx + 0x14]
    test eax, eax
    je fxParticleRender_0073e628
fxParticleRender_0073e576:
    xor edx, edx
    xor eax, eax
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2724
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp dword ptr [eax], 0
    pop eax
    jle fxParticleRender_0073e5e8
    mov ecx, dword ptr [esp + 4]
    mov dword ptr [esp + 0x18], ebx
    mov dword ptr [esp + 0xc], ebp
fxParticleRender_0073e58f:
    mov word ptr [ecx], dx
    lea ebp, [edx + 1]
    movzx ebx, bp
    mov ecx, dword ptr [esp + 4]
    inc eax
    mov word ptr [ecx + 2], bx
    lea ecx, [edx + 2]
    movzx ecx, cx
    mov ebp, dword ptr [esp + 4]
    mov word ptr [ebp + 4], cx
    mov ebp, dword ptr [esp + 4]
    mov word ptr [ebp + 6], cx
    mov ecx, dword ptr [esp + 4]
    mov word ptr [ecx + 8], bx
    lea ecx, [edx + 3]
    mov ebx, dword ptr [esp + 4]
    add edx, 4
    mov word ptr [ebx + 0xa], cx
    mov ecx, dword ptr [esp + 4]
    add ecx, 0xc
    mov dword ptr [esp + 4], ecx
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2724
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    cmp eax, dword ptr [ecx]
    pop ecx
    jl fxParticleRender_0073e58f
    mov ebx, dword ptr [esp + 0x18]
    mov ebp, dword ptr [esp + 0xc]
fxParticleRender_0073e5e8:
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x1c]
    test eax, eax
    jne fxParticleRender_0073e26f
    mov ecx, 0xa0712c
    mov edx, 0x2d
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073e26f
fxParticleRender_0073e628:
    mov ecx, 0xa0712c
    mov edx, 0x24
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073e576
fxParticleRender_0073e655:
    mov ecx, 0xa0712c
    mov edx, 0x22
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov eax, dword ptr [ecx]
    call dword ptr [eax + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    push ecx
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b2720
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+4],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov eax, dword ptr [ecx]
    pop ecx
    jmp fxParticleRender_0073e55c
fxParticleRender_0073e687:
    mov ecx, 0xa0712c
    mov edx, 0x42
    call FxParticleRenderContext
    push eax
    pushfd
    push eax
    push ecx
    push edx
    push 0x9b560c
    call FxParticleRenderCellAddress
    add esp,4
    mov dword ptr [esp+8],eax
    pop edx
    pop ecx
    pop eax
    popfd
    mov ecx, dword ptr [eax]
    pop eax
    mov esi, dword ptr [ecx]
    call dword ptr [esi + 0x10]
    push eax
    push 0x9be0b8
    call FxParticleRenderFatal
    add esp, 8
    jmp fxParticleRender_0073e2f5
fxParticleRender_0073e6b4:
    xor ebx, ebx
    jmp fxParticleRender_0073dd63
}}
