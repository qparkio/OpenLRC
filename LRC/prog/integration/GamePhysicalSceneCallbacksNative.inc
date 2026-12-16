//Complete finite native leaves00490f4c/006f48c4/006f48e0.
//Original SHA256 809f75b584c6c06d16b0843903c9d98ce7e6c0bfa993eaff883ae0c053e9f724
//Only direct global/call bindings are relocated; no original EXE code is executed.
//00490f4c and both environment leaves have no native FH frame.
//For006f48e0 null-controller defaultXYZ stores, save/restore EBX around the borrowed data pointer.
void __stdcall physicalSceneSetAnglesNative(float,float);
void __stdcall physicalSceneSetPositionNative(float,float,float);

__declspec(naked) void __fastcall physicalSceneDeactivateNative(NativePhysicalSceneStorage*,void*) {
    __asm {
        //00490f4c
        push ebx
        //00490f4d
        sub esp, 0x80
        //00490f53
        mov ebx, ecx
        //00490f55
        mov ecx, dword ptr [ebx + 0x170]
        //00490f5b
        fld dword ptr [physicalSceneFloatZero]
        //00490f61
        test ecx, ecx
        //00490f63
        fstp dword ptr [esp + 0x10]
        //00490f67
        fld dword ptr [physicalSceneFloatZero]
        //00490f6d
        fstp dword ptr [esp + 8]
        //00490f71
        fld dword ptr [physicalSceneFloatOne]
        //00490f77
        fstp dword ptr [esp + 0xc]
        //00490f7b
        je scene_00490fbe
        //00490f7d
        mov eax, dword ptr [ecx]
        //00490f7f
        lea edx, [esp + 0x44]
        //00490f83
        push edx
        //00490f84
        lea edx, [esp + 0x18]
        //00490f88
        push edx
        //00490f89
        call dword ptr [eax + 0x1c]
        //00490f8c
        mov eax, dword ptr [esp + 0x68]
        //00490f90
        mov edx, dword ptr [esp + 0x6c]
        //00490f94
        mov ecx, dword ptr [esp + 0x70]
        //00490f98
        mov dword ptr [esp + 0x74], eax
        //00490f9c
        mov dword ptr [esp + 0x78], edx
        //00490fa0
        mov dword ptr [esp + 0x7c], ecx
        //00490fa4
        fld dword ptr [esp + 0x5c]
        //00490fa8
        fstp dword ptr [esp + 0x10]
        //00490fac
        fld dword ptr [esp + 0x60]
        //00490fb0
        fstp dword ptr [esp + 8]
        //00490fb4
        fld dword ptr [esp + 0x64]
        //00490fb8
        fstp dword ptr [esp + 0xc]
        //00490fbc
        jmp scene_00490fd0
    scene_00490fbe:
        //00490fbe
        xor eax, eax
        //00490fc0
        xor edx, edx
        //00490fc2
        mov dword ptr [esp + 0x7c], eax
        //00490fc6
        xor eax, eax
        //00490fc8
        mov dword ptr [esp + 0x78], edx
        //00490fcc
        mov dword ptr [esp + 0x74], eax
    scene_00490fd0:
        //00490fd0
        fld dword ptr [esp + 0xc]
        //00490fd4
        fld dword ptr [esp + 0x10]
        //00490fd8
        fpatan
        //00490fda
        fadd dword ptr [physicalSceneAngleOffset]
        //00490fe0
        fstp dword ptr [esp + 4]
        //00490fe4
        fld dword ptr [esp + 0x10]
        //00490fe8
        //fmul st(0),st(0); original D8 C8 register form
        _emit 0xd8
        _emit 0xc8
        //00490fea
        fld dword ptr [esp + 0xc]
        //00490fee
        //fmul st(0),st(0); original D8 C8 register form
        _emit 0xd8
        _emit 0xc8
        //00490ff0
        faddp st(1),st(0)
        //00490ff2
        fsqrt
        //00490ff4
        fld dword ptr [esp + 8]
        //00490ff8
        fxch st(1)
        //00490ffa
        fpatan
        //00490ffc
        fstp dword ptr [esp + 8]
        //00491000
        push dword ptr [esp + 0x7c]
        //00491004
        push dword ptr [esp + 0x7c]
        //00491008
        push dword ptr [esp + 0x7c]
        //0049100c
        call physicalSceneSetPositionNative
        //00491011
        add esp, -8
        //00491014
        fld dword ptr [esp + 0xc]
        //00491018
        fstp dword ptr [esp]
        //0049101b
        fld dword ptr [esp + 0x10]
        //0049101f
        fstp dword ptr [esp + 4]
        //00491023
        call physicalSceneSetAnglesNative
        //00491028
        mov ecx, dword ptr [ebx + 0xcc]
        //0049102e
        call physicalSceneDisableShortcuts
        //00491033
        mov ecx, dword ptr [ebx + 8]
        //00491036
        test ecx, ecx
        //00491038
        je scene_00491045
        //0049103a
        cmp dword ptr [ebx + 4], 0
        //0049103e
        je scene_00491045
        //00491040
        call physicalSceneDeletePosition
    scene_00491045:
        //00491045
        xor eax, eax
        //00491047
        mov ecx, dword ptr [ebx + 0x174]
        //0049104d
        test ecx, ecx
        //0049104f
        mov dword ptr [ebx + 4], eax
        //00491052
        mov dword ptr [ebx + 8], eax
        //00491055
        mov dword ptr [ebx + 0x170], eax
        //0049105b
        je scene_0049106c
        //0049105d
        mov eax, dword ptr [ecx]
        //0049105f
        call dword ptr [eax + 0xc]
        //00491062
        mov dword ptr [ebx + 0x174], 0
    scene_0049106c:
        //0049106c
        mov ecx, dword ptr [ebx + 0x88]
        //00491072
        test ecx, ecx
        //00491074
        je scene_0049107a
        //00491076
        mov eax, dword ptr [ecx]
        //00491078
        call dword ptr [eax]
    scene_0049107a:
        //0049107a
        mov ecx, dword ptr [ebx + 0x8c]
        //00491080
        test ecx, ecx
        //00491082
        je scene_00491088
        //00491084
        mov eax, dword ptr [ecx]
        //00491086
        call dword ptr [eax]
    scene_00491088:
        //00491088
        xor eax, eax
        //0049108a
        mov dword ptr [esp], esi
        //0049108d
        mov esi, eax
    scene_0049108f:
        //0049108f
        mov ecx, dword ptr [ebx + esi*4 + 0x90]
        //00491096
        inc esi
        //00491097
        test ecx, ecx
        //00491099
        je scene_0049109f
        //0049109b
        mov edx, dword ptr [ecx]
        //0049109d
        call dword ptr [edx]
    scene_0049109f:
        //0049109f
        cmp esi, 3
        //004910a2
        jl scene_0049108f
        //004910a4
        mov esi, dword ptr [esp]
        //004910a7
        lea edx, [ebx + 0x88]
        //004910ad
        xor eax, eax
        //004910af
        mov dword ptr [edx], eax
        //004910b1
        mov dword ptr [edx + 4], eax
        //004910b4
        mov dword ptr [edx + 8], eax
        //004910b7
        mov dword ptr [edx + 0xc], eax
        //004910ba
        mov dword ptr [edx + 0x10], eax
        //004910bd
        mov dword ptr [ebx + 0x3c], 0
        //004910c4
        mov edx, dword ptr [ebx + 0xb4]
        //004910ca
        test edx, edx
        //004910cc
        je scene_004910da
        //004910ce
        mov ecx, dword ptr [ebx + 0xb8]
        //004910d4
        mov eax, dword ptr [ecx]
        //004910d6
        push edx
        //004910d7
        call dword ptr [eax + 0x24]
    scene_004910da:
        //004910da
        xor eax, eax
        //004910dc
        mov dword ptr [ebx + 0xb4], eax
        //004910e2
        mov dword ptr [ebx + 0xb0], eax
        //004910e8
        mov dword ptr [ebx + 0xac], eax
        //004910ee
        add esp, 0x80
        //004910f4
        pop ebx
        //004910f5
        ret
    }
}

__declspec(naked) void __stdcall physicalSceneSetAnglesNative(float,float) {
    __asm {
        //006f48c4
        mov ecx,dword ptr [physicalSceneEnvironmentCell]
        mov ecx,dword ptr [ecx]
        //006f48ca
        test ecx, ecx
        //006f48cc
        je scene_006f48dc
        //006f48ce
        mov eax, dword ptr [esp + 4]
        //006f48d2
        mov edx, dword ptr [esp + 8]
        //006f48d6
        mov dword ptr [ecx + 0x6c], eax
        //006f48d9
        mov dword ptr [ecx + 0x70], edx
    scene_006f48dc:
        //006f48dc
        ret 8
    }
}

__declspec(naked) void __stdcall physicalSceneSetPositionNative(float,float,float) {
    __asm {
        //006f48e0
        sub esp, 0x58
        //006f48e3
        mov eax,dword ptr [physicalSceneEnvironmentCell]
        mov eax,dword ptr [eax]
        //006f48e8
        test eax, eax
        //006f48ea
        je scene_006f4b3c
        //006f48f0
        mov dword ptr [esp + 0x30], eax
        //006f48f4
        mov ecx, dword ptr [esp + 0x5c]
        //006f48f8
        mov edx, dword ptr [esp + 0x60]
        //006f48fc
        mov dword ptr [esp + 0x34], ecx
        //006f4900
        mov dword ptr [esp + 0x38], edx
        //006f4904
        mov edx, dword ptr [esp + 0x64]
        //006f4908
        mov dword ptr [esp + 0x3c], edx
        //006f490c
        mov dword ptr [eax + 0xb0], ecx
        //006f4912
        mov edx, dword ptr [esp + 0x38]
        //006f4916
        mov dword ptr [eax + 0xb4], edx
        //006f491c
        mov edx, dword ptr [esp + 0x3c]
        //006f4920
        mov dword ptr [eax + 0xb8], edx
        //006f4926
        mov edx, dword ptr [esp + 0x30]
        //006f492a
        mov eax, dword ptr [esp + 0x34]
        //006f492e
        mov dword ptr [edx + 0x58], eax
        //006f4931
        mov eax, dword ptr [esp + 0x38]
        //006f4935
        mov dword ptr [edx + 0x5c], eax
        //006f4938
        mov eax, dword ptr [esp + 0x3c]
        //006f493c
        mov dword ptr [edx + 0x60], eax
        //006f493f
        mov eax, dword ptr [esp + 0x30]
        //006f4943
        fld dword ptr [eax + 0x44]
        //006f4946
        fld dword ptr [eax + 0x34]
        //006f4949
        fmul st(0),st(1)
        //006f494b
        fst dword ptr [esp + 0x40]
        //006f494f
        fld dword ptr [eax + 0x38]
        //006f4952
        fld st(0)
        //006f4954
        fmul dword ptr [eax + 0x48]
        //006f4957
        fst dword ptr [esp + 0x44]
        //006f495b
        fld dword ptr [eax + 0x40]
        //006f495e
        fld st(0)
        //006f4960
        fmul dword ptr [eax + 0x50]
        //006f4963
        fst dword ptr [esp + 0x48]
        //006f4967
        fld dword ptr [eax + 0x54]
        //006f496a
        fmulp st(5),st(0)
        //006f496c
        fld dword ptr [eax + 0x4c]
        //006f496f
        fld st(0)
        //006f4971
        fmulp st(4),st(0)
        //006f4973
        fxch st(3)
        //006f4975
        faddp st(5),st(0)
        //006f4977
        fld dword ptr [eax + 0x3c]
        //006f497a
        fld st(0)
        //006f497c
        fmulp st(2),st(0)
        //006f497e
        fxch st(1)
        //006f4980
        faddp st(5),st(0)
        //006f4982
        fmul st(0),st(5)
        //006f4984
        fmulp st(2),st(0)
        //006f4986
        fxch st(1)
        //006f4988
        fsubp st(3),st(0)
        //006f498a
        fld st(1)
        //006f498c
        fmulp st(1),st(0)
        //006f498e
        fld dword ptr [eax + 0x54]
        //006f4991
        fmul st(1), st(0)
        //006f4993
        fxch st(1)
        //006f4995
        fsubp st(3),st(0)
        //006f4997
        fld dword ptr [eax + 0x48]
        //006f499a
        fld st(0)
        //006f499c
        fld st(5)
        //006f499e
        fld dword ptr [eax + 0x50]
        //006f49a1
        fmul st(2), st(0)
        //006f49a3
        fxch st(1)
        //006f49a5
        fmul st(0),st(4)
        //006f49a7
        fxch st(2)
        //006f49a9
        fmul dword ptr [eax + 0x34]
        //006f49ac
        fsubp st(6),st(0)
        //006f49ae
        fld st(0)
        //006f49b0
        fmul st(0),st(3)
        //006f49b2
        fsubp st(2),st(0)
        //006f49b4
        fxch st(1)
        //006f49b6
        fdiv st(0),st(5)
        //006f49b8
        fst dword ptr [esp + 0x4c]
        //006f49bc
        fxch st(4)
        //006f49be
        fchs
        //006f49c0
        fxch st(4)
        //006f49c2
        fstp dword ptr [esp]
        //006f49c5
        fxch st(2)
        //006f49c7
        fmul st(3), st(0)
        //006f49c9
        fld dword ptr [eax + 0x3c]
        //006f49cc
        fmul st(3), st(0)
        //006f49ce
        fxch st(3)
        //006f49d0
        faddp st(4),st(0)
        //006f49d2
        fxch st(3)
        //006f49d4
        fdiv st(0),st(4)
        //006f49d6
        fxch st(2)
        //006f49d8
        fmul st(5), st(0)
        //006f49da
        fxch st(2)
        //006f49dc
        fst dword ptr [esp + 0x50]
        //006f49e0
        mov edx, dword ptr [esp]
        //006f49e3
        fstp dword ptr [esp + 4]
        //006f49e7
        fld dword ptr [esp + 0x44]
        //006f49eb
        fsubrp st(5),st(0)
        //006f49ed
        fxch st(3)
        //006f49ef
        fdiv st(4), st(0)
        //006f49f1
        fxch st(4)
        //006f49f3
        fst dword ptr [esp + 0x44]
        //006f49f7
        fstp dword ptr [esp + 8]
        //006f49fb
        fld dword ptr [eax + 0x40]
        //006f49fe
        fld st(0)
        //006f4a00
        fchs
        //006f4a02
        fmul st(0),st(3)
        //006f4a04
        fld dword ptr [eax + 0x4c]
        //006f4a07
        fld st(0)
        //006f4a09
        fmul st(0),st(6)
        //006f4a0b
        faddp st(2),st(0)
        //006f4a0d
        fxch st(1)
        //006f4a0f
        fdiv st(0),st(6)
        //006f4a11
        fld st(1)
        //006f4a13
        fmul st(0),st(4)
        //006f4a15
        fxch st(1)
        //006f4a17
        fst dword ptr [esp + 0x54]
        //006f4a1b
        fxch st(3)
        //006f4a1d
        fmul st(4), st(0)
        //006f4a1f
        fxch st(3)
        //006f4a21
        fstp dword ptr [esp + 0xc]
        //006f4a25
        fld dword ptr [eax + 0x34]
        //006f4a28
        fmul st(5), st(0)
        //006f4a2a
        fxch st(1)
        //006f4a2c
        fsubp st(5),st(0)
        //006f4a2e
        fxch st(4)
        //006f4a30
        fdiv st(0),st(6)
        //006f4a32
        fst dword ptr [esp + 0x10]
        //006f4a36
        fxch st(4)
        //006f4a38
        fchs
        //006f4a3a
        fmul st(5), st(0)
        //006f4a3c
        fxch st(3)
        //006f4a3e
        faddp st(5),st(0)
        //006f4a40
        fxch st(4)
        //006f4a42
        fdiv st(0),st(5)
        //006f4a44
        fxch st(3)
        //006f4a46
        fchs
        //006f4a48
        fxch st(3)
        //006f4a4a
        fst dword ptr [esp + 0x14]
        //006f4a4e
        fchs
        //006f4a50
        fld dword ptr [eax + 0x44]
        //006f4a53
        fmul st(0),st(5)
        //006f4a55
        fld dword ptr [esp + 0x48]
        //006f4a59
        fsubrp st(1),st(0)
        //006f4a5b
        fdiv st(0),st(6)
        //006f4a5d
        fst dword ptr [esp + 0x18]
        //006f4a61
        fchs
        //006f4a63
        fxch st(3)
        //006f4a65
        fmul dword ptr [eax + 0x50]
        //006f4a68
        fld dword ptr [eax + 0x38]
        //006f4a6b
        fmul st(6), st(0)
        //006f4a6d
        fxch st(6)
        //006f4a6f
        faddp st(1),st(0)
        //006f4a71
        fdiv st(0),st(6)
        //006f4a73
        fst dword ptr [esp + 0x1c]
        //006f4a77
        fxch st(5)
        //006f4a79
        fmulp st(2),st(0)
        //006f4a7b
        fxch st(4)
        //006f4a7d
        fchs
        //006f4a7f
        fld dword ptr [esp + 0x40]
        //006f4a83
        fsubrp st(2),st(0)
        //006f4a85
        fxch st(5)
        //006f4a87
        fdivp st(1),st(0)
        //006f4a89
        fst dword ptr [esp + 0x20]
        //006f4a8d
        fchs
        //006f4a8f
        fld dword ptr [esp + 0x4c]
        //006f4a93
        fchs
        //006f4a95
        fmul dword ptr [eax + 0x58]
        //006f4a98
        fld dword ptr [esp + 0x54]
        //006f4a9c
        fchs
        //006f4a9e
        fmul dword ptr [eax + 0x5c]
        //006f4aa1
        faddp st(1),st(0)
        //006f4aa3
        fxch st(2)
        //006f4aa5
        fmul dword ptr [eax + 0x60]
        //006f4aa8
        faddp st(2),st(0)
        //006f4aaa
        fxch st(1)
        //006f4aac
        fstp dword ptr [esp + 0x24]
        //006f4ab0
        fld dword ptr [esp + 0x50]
        //006f4ab4
        fchs
        //006f4ab6
        fmul dword ptr [eax + 0x58]
        //006f4ab9
        fxch st(2)
        //006f4abb
        fmul dword ptr [eax + 0x5c]
        //006f4abe
        faddp st(2),st(0)
        //006f4ac0
        fxch st(3)
        //006f4ac2
        fmul dword ptr [eax + 0x60]
        //006f4ac5
        faddp st(1),st(0)
        //006f4ac7
        fstp dword ptr [esp + 0x28]
        //006f4acb
        fld dword ptr [esp + 0x44]
        //006f4acf
        fchs
        //006f4ad1
        fmul dword ptr [eax + 0x58]
        //006f4ad4
        fxch st(1)
        //006f4ad6
        fmul dword ptr [eax + 0x5c]
        //006f4ad9
        faddp st(1),st(0)
        //006f4adb
        fxch st(1)
        //006f4add
        fmul dword ptr [eax + 0x60]
        //006f4ae0
        faddp st(1),st(0)
        //006f4ae2
        fstp dword ptr [esp + 0x2c]
        //006f4ae6
        mov dword ptr [eax + 4], edx
        //006f4ae9
        mov edx, dword ptr [esp + 4]
        //006f4aed
        mov dword ptr [eax + 8], edx
        //006f4af0
        mov edx, dword ptr [esp + 8]
        //006f4af4
        mov dword ptr [eax + 0xc], edx
        //006f4af7
        mov edx, dword ptr [esp + 0xc]
        //006f4afb
        mov dword ptr [eax + 0x10], edx
        //006f4afe
        mov edx, dword ptr [esp + 0x10]
        //006f4b02
        mov dword ptr [eax + 0x14], edx
        //006f4b05
        mov edx, dword ptr [esp + 0x14]
        //006f4b09
        mov dword ptr [eax + 0x18], edx
        //006f4b0c
        mov edx, dword ptr [esp + 0x18]
        //006f4b10
        mov dword ptr [eax + 0x1c], edx
        //006f4b13
        mov edx, dword ptr [esp + 0x1c]
        //006f4b17
        mov dword ptr [eax + 0x20], edx
        //006f4b1a
        mov edx, dword ptr [esp + 0x20]
        //006f4b1e
        mov dword ptr [eax + 0x24], edx
        //006f4b21
        mov edx, dword ptr [esp + 0x24]
        //006f4b25
        mov dword ptr [eax + 0x28], edx
        //006f4b28
        mov edx, dword ptr [esp + 0x28]
        //006f4b2c
        mov dword ptr [eax + 0x2c], edx
        //006f4b2f
        mov edx, dword ptr [esp + 0x2c]
        //006f4b33
        mov dword ptr [eax + 0x30], edx
        //006f4b36
        add esp, 0x58
        //006f4b39
        ret 0xc
    scene_006f4b3c:
        //006f4b3c
        mov eax, dword ptr [esp + 0x5c]
        //006f4b40
        mov edx, dword ptr [esp + 0x60]
        //006f4b44
        mov ecx, dword ptr [esp + 0x64]
        //006f4b48
        push ebx
        mov ebx,dword ptr [physicalSceneDefaultPosition]
        mov dword ptr [ebx+0], eax
        //006f4b4d
        mov dword ptr [ebx+4], edx
        //006f4b53
        mov dword ptr [ebx+8], ecx
        pop ebx
        //006f4b59
        add esp, 0x58
        //006f4b5c
        ret 0xc
    }
}
