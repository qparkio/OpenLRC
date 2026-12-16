// Original00663CA0, all104 original instructions; ECX object, RET0C.
__declspec(naked) void __fastcall SubmitNativeCityReflectionObject(
    NativeCitySceneObjectData*,void*,const dx::MatrixTransform*,
    const float*,const foundation::PerspectiveFrustum*) {
    __asm {
        reflection_00663ca0:
        //00663CA0 push edi
        push edi
        reflection_00663ca1:
        //00663CA1 push ebp
        push ebp
        reflection_00663ca2:
        //00663CA2 sub esp, 8
        sub esp, 8
        reflection_00663ca5:
        //00663CA5 mov ebp, ecx
        mov ebp, ecx
        reflection_00663ca7:
        //00663CA7 push dword ptr [esp + 0x1c]
        push dword ptr [esp + 01ch]
        reflection_00663cab:
        //00663CAB push dword ptr [esp + 0x1c]
        push dword ptr [esp + 01ch]
        reflection_00663caf:
        //00663CAF push dword ptr [esp + 0x1c]
        push dword ptr [esp + 01ch]
        reflection_00663cb3:
        //00663CB3 mov ecx, ebp
        mov ecx, ebp
        reflection_00663cb5:
        //00663CB5 call 0x662b5c
        call CheckNativeCitySceneObjectVisibility
        reflection_00663cba:
        //00663CBA movzx eax, al
        movzx eax, al
        reflection_00663cbd:
        //00663CBD test eax, eax
        test eax, eax
        reflection_00663cbf:
        //00663CBF je 0x663dc6
        je reflection_00663dc6
        reflection_00663cc5:
        //00663CC5 mov eax, dword ptr [ebp + 0x48]
        mov eax, dword ptr [ebp + 048h]
        reflection_00663cc8:
        //00663CC8 test al, 0x20
        test al, 020h
        reflection_00663cca:
        //00663CCA je 0x663d7d
        je reflection_00663d7d
        reflection_00663cd0:
        //00663CD0 mov ecx, dword ptr [0x934e4c]
        mov ecx, dword ptr [passRenderGate]
        mov ecx, dword ptr [ecx]
        reflection_00663cd6:
        //00663CD6 test ecx, ecx
        test ecx, ecx
        reflection_00663cd8:
        //00663CD8 je 0x663d7d
        je reflection_00663d7d
        reflection_00663cde:
        //00663CDE movzx eax, byte ptr [ecx + 0xc0]
        movzx eax, byte ptr [ecx + 0c0h]
        reflection_00663ce5:
        //00663CE5 test eax, eax
        test eax, eax
        reflection_00663ce7:
        //00663CE7 je 0x663cf1
        je reflection_00663cf1
        reflection_00663ce9:
        //00663CE9 add esp, 8
        add esp, 8
        reflection_00663cec:
        //00663CEC pop ebp
        pop ebp
        reflection_00663ced:
        //00663CED pop edi
        pop edi
        reflection_00663cee:
        //00663CEE ret 0xc
        ret 0ch
        reflection_00663cf1:
        //00663CF1 xor edi, edi
        xor edi, edi
        reflection_00663cf3:
        //00663CF3 mov eax, dword ptr [ebp]
        mov eax, dword ptr [ebp]
        reflection_00663cf6:
        //00663CF6 cmp dword ptr [eax + 4], 0
        cmp dword ptr [eax + 4], 0
        reflection_00663cfa:
        //00663CFA je 0x663d31
        je reflection_00663d31
        reflection_00663cfc:
        //00663CFC mov eax, dword ptr [eax + 8]
        mov eax, dword ptr [eax + 8]
        reflection_00663cff:
        //00663CFF mov edx, dword ptr [eax + 8]
        mov edx, dword ptr [eax + 8]
        reflection_00663d02:
        //00663D02 mov ecx, dword ptr [edx + 0xc]
        mov ecx, dword ptr [edx + 0ch]
        reflection_00663d05:
        //00663D05 mov eax, dword ptr [ecx]
        mov eax, dword ptr [ecx]
        reflection_00663d07:
        //00663D07 lea edi, [esp]
        lea edi, [esp]
        reflection_00663d0a:
        //00663D0A push 2
        push 2
        reflection_00663d0c:
        //00663D0C push edi
        push edi
        reflection_00663d0d:
        //00663D0D push 0xc
        push 0ch
        reflection_00663d0f:
        //00663D0F push 0
        push 0
        reflection_00663d11:
        //00663D11 call dword ptr [eax + 0x14]
        call dword ptr [eax + 014h]
        reflection_00663d14:
        //00663D14 mov edi, dword ptr [esp]
        mov edi, dword ptr [esp]
        reflection_00663d17:
        //00663D17 mov edi, dword ptr [edi + 4]
        mov edi, dword ptr [edi + 4]
        reflection_00663d1a:
        //00663D1A mov eax, dword ptr [ebp]
        mov eax, dword ptr [ebp]
        reflection_00663d1d:
        //00663D1D mov edx, dword ptr [eax + 8]
        mov edx, dword ptr [eax + 8]
        reflection_00663d20:
        //00663D20 mov eax, dword ptr [edx + 8]
        mov eax, dword ptr [edx + 8]
        reflection_00663d23:
        //00663D23 mov ecx, dword ptr [eax + 0xc]
        mov ecx, dword ptr [eax + 0ch]
        reflection_00663d26:
        //00663D26 mov eax, dword ptr [ecx]
        mov eax, dword ptr [ecx]
        reflection_00663d28:
        //00663D28 call dword ptr [eax + 0x18]
        call dword ptr [eax + 018h]
        reflection_00663d2b:
        //00663D2B mov ecx, dword ptr [0x934e4c]
        mov ecx, dword ptr [passRenderGate]
        mov ecx, dword ptr [ecx]
        reflection_00663d31:
        //00663D31 push edi
        push edi
        reflection_00663d32:
        //00663D32 push ebp
        push ebp
        reflection_00663d33:
        //00663D33 call 0x659520
        call BeginGameWater
        reflection_00663d38:
        //00663D38 xor eax, eax
        xor eax, eax
        reflection_00663d3a:
        //00663D3A mov edx, dword ptr [ebp]
        mov edx, dword ptr [ebp]
        reflection_00663d3d:
        //00663D3D cmp dword ptr [edx + 4], 0
        cmp dword ptr [edx + 4], 0
        reflection_00663d41:
        //00663D41 jbe 0x663dce
        jbe reflection_00663dce
        reflection_00663d47:
        //00663D47 lea edi, [eax + eax]
        lea edi, [eax + eax]
        reflection_00663d4a:
        //00663D4A add edi, edi
        add edi, edi
        reflection_00663d4c:
        //00663D4C add edi, edi
        add edi, edi
        reflection_00663d4e:
        //00663D4E add edi, edi
        add edi, edi
        reflection_00663d50:
        //00663D50 add edi, edi
        add edi, edi
        reflection_00663d52:
        //00663D52 mov dword ptr [esp + 4], ebx
        mov dword ptr [esp + 4], ebx
        reflection_00663d56:
        //00663D56 mov ebx, eax
        mov ebx, eax
        reflection_00663d58:
        //00663D58 mov edx, dword ptr [edx + 8]
        mov edx, dword ptr [edx + 8]
        reflection_00663d5b:
        //00663D5B mov ecx, dword ptr [0x934e4c]
        mov ecx, dword ptr [passRenderGate]
        mov ecx, dword ptr [ecx]
        reflection_00663d61:
        //00663D61 push dword ptr [edi + edx + 4]
        push dword ptr [edi + edx + 4]
        reflection_00663d65:
        //00663D65 call 0x658a14
        call BindGameWaterMaterial
        reflection_00663d6a:
        //00663D6A add edi, 0x20
        add edi, 020h
        reflection_00663d6d:
        //00663D6D inc ebx
        inc ebx
        reflection_00663d6e:
        //00663D6E mov edx, dword ptr [ebp]
        mov edx, dword ptr [ebp]
        reflection_00663d71:
        //00663D71 cmp ebx, dword ptr [edx + 4]
        cmp ebx, dword ptr [edx + 4]
        reflection_00663d74:
        //00663D74 jb 0x663d58
        jb reflection_00663d58
        reflection_00663d76:
        //00663D76 mov ebx, dword ptr [esp + 4]
        mov ebx, dword ptr [esp + 4]
        reflection_00663d7a:
        //00663D7A mov eax, dword ptr [ebp + 0x48]
        mov eax, dword ptr [ebp + 048h]
        reflection_00663d7d:
        //00663D7D test al, 0x10
        test al, 010h
        reflection_00663d7f:
        //00663D7F je 0x663d8b
        je reflection_00663d8b
        reflection_00663d81:
        //00663D81 mov ecx, dword ptr [ebp + 0x44]
        mov ecx, dword ptr [ebp + 044h]
        reflection_00663d84:
        //00663D84 mov eax, dword ptr [ecx]
        mov eax, dword ptr [ecx]
        reflection_00663d86:
        //00663D86 push 0
        push 0
        reflection_00663d88:
        //00663D88 call dword ptr [eax + 4]
        call dword ptr [eax + 4]
        reflection_00663d8b:
        //00663D8B mov ecx, ebp
        mov ecx, ebp
        reflection_00663d8d:
        //00663D8D call 0x6630fc
        call ResetNativeCitySceneLightConstants
        reflection_00663d92:
        //00663D92 call 0x64f160
        call passSubmitted
        reflection_00663d97:
        //00663D97 mov ecx, dword ptr [ebp]
        mov ecx, dword ptr [ebp]
        reflection_00663d9a:
        //00663D9A call 0x64ce00
        call SubmitFirstGameShaderMesh
        reflection_00663d9f:
        //00663D9F mov eax, dword ptr [ebp + 0x48]
        mov eax, dword ptr [ebp + 048h]
        reflection_00663da2:
        //00663DA2 test al, 0x20
        test al, 020h
        reflection_00663da4:
        //00663DA4 je 0x663db8
        je reflection_00663db8
        reflection_00663da6:
        //00663DA6 mov ecx, dword ptr [0x934e4c]
        mov ecx, dword ptr [passRenderGate]
        mov ecx, dword ptr [ecx]
        reflection_00663dac:
        //00663DAC test ecx, ecx
        test ecx, ecx
        reflection_00663dae:
        //00663DAE je 0x663db8
        je reflection_00663db8
        reflection_00663db0:
        //00663DB0 call 0x6594d8
        call PrepareGameWater
        reflection_00663db5:
        //00663DB5 mov eax, dword ptr [ebp + 0x48]
        mov eax, dword ptr [ebp + 048h]
        reflection_00663db8:
        //00663DB8 test al, 0x10
        test al, 010h
        reflection_00663dba:
        //00663DBA je 0x663dc6
        je reflection_00663dc6
        reflection_00663dbc:
        //00663DBC mov ecx, dword ptr [ebp + 0x44]
        mov ecx, dword ptr [ebp + 044h]
        reflection_00663dbf:
        //00663DBF mov eax, dword ptr [ecx]
        mov eax, dword ptr [ecx]
        reflection_00663dc1:
        //00663DC1 push 0
        push 0
        reflection_00663dc3:
        //00663DC3 call dword ptr [eax + 8]
        call dword ptr [eax + 8]
        reflection_00663dc6:
        //00663DC6 add esp, 8
        add esp, 8
        reflection_00663dc9:
        //00663DC9 pop ebp
        pop ebp
        reflection_00663dca:
        //00663DCA pop edi
        pop edi
        reflection_00663dcb:
        //00663DCB ret 0xc
        ret 0ch
        reflection_00663dce:
        //00663DCE mov eax, dword ptr [ebp + 0x48]
        mov eax, dword ptr [ebp + 048h]
        reflection_00663dd1:
        //00663DD1 jmp 0x663d7d
        jmp reflection_00663d7d
    }
}
