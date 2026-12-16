__declspec(naked) void __fastcall AdvanceLocalCarPlayer(NativeLocalGameCarPlayer*,void*,float) { //0046879c
    __asm {
    AdvanceLocalCarPlayer_0046879c:
        PUSH ebp
    AdvanceLocalCarPlayer_0046879d:
        SUB esp, 0x3c
    AdvanceLocalCarPlayer_004687a0:
        MOV ebp, ecx
    AdvanceLocalCarPlayer_004687a2:
        MOVZX eax, byte ptr [ebp + 0xd0]
    AdvanceLocalCarPlayer_004687a9:
        TEST eax, eax
    AdvanceLocalCarPlayer_004687ab:
        JNE AdvanceLocalCarPlayer_004687bb
    AdvanceLocalCarPlayer_004687ad:
        MOV eax, dword ptr [ebp]
    AdvanceLocalCarPlayer_004687b0:
        MOV ecx, ebp
    AdvanceLocalCarPlayer_004687b2:
        CALL dword ptr [eax + 0x18]
    AdvanceLocalCarPlayer_004687b5:
        MOV byte ptr [ebp + 0xd0], al
    AdvanceLocalCarPlayer_004687bb:
        MOVZX eax, byte ptr [ebp + 0x11]
    AdvanceLocalCarPlayer_004687bf:
        TEST eax, eax
    AdvanceLocalCarPlayer_004687c1:
        JNE AdvanceLocalCarPlayer_00468851
    AdvanceLocalCarPlayer_004687c7:
        MOVZX eax, byte ptr [ebp + 0x10]
    AdvanceLocalCarPlayer_004687cb:
        TEST eax, eax
    AdvanceLocalCarPlayer_004687cd:
        JE AdvanceLocalCarPlayer_004687d6
    AdvanceLocalCarPlayer_004687cf:
        ADD esp, 0x3c
    AdvanceLocalCarPlayer_004687d2:
        POP ebp
    AdvanceLocalCarPlayer_004687d3:
        RET 4
    AdvanceLocalCarPlayer_004687d6:
        MOV eax, dword ptr [esp + 0x44]
    AdvanceLocalCarPlayer_004687da:
        MOV ecx, ebp
    AdvanceLocalCarPlayer_004687dc:
        PUSH eax
    AdvanceLocalCarPlayer_004687dd:
        CALL advanceLocalBaseThunk
    AdvanceLocalCarPlayer_004687e2:
        FLD dword ptr [ebp + 0xd8]
    AdvanceLocalCarPlayer_004687e8:
        MOV ecx, dword ptr [ebp + 8]
    AdvanceLocalCarPlayer_004687eb:
        TEST ecx, ecx
    AdvanceLocalCarPlayer_004687ed:
        FSUB dword ptr [esp + 0x44]
    AdvanceLocalCarPlayer_004687f1:
        FST dword ptr [ebp + 0xd8]
    AdvanceLocalCarPlayer_004687f7:
        JE AdvanceLocalCarPlayer_00468835
    AdvanceLocalCarPlayer_004687f9:
        FCOM dword ptr [localTimerZero]
    AdvanceLocalCarPlayer_004687ff:
        FNSTSW ax
    AdvanceLocalCarPlayer_00468801:
        SAHF 
    AdvanceLocalCarPlayer_00468802:
        JA AdvanceLocalCarPlayer_00468835
    AdvanceLocalCarPlayer_00468804:
        FSTP st(0)
    AdvanceLocalCarPlayer_00468806:
        MOV eax, dword ptr [ecx]
    AdvanceLocalCarPlayer_00468808:
        LEA edx, [esp]
    AdvanceLocalCarPlayer_0046880b:
        PUSH edx
    AdvanceLocalCarPlayer_0046880c:
        CALL dword ptr [eax]
    AdvanceLocalCarPlayer_0046880e:
        MOV eax, dword ptr [esp + 0x24]
    AdvanceLocalCarPlayer_00468812:
        MOV edx, dword ptr [esp + 0x28]
    AdvanceLocalCarPlayer_00468816:
        MOV ecx, ebp
    AdvanceLocalCarPlayer_00468818:
        MOV dword ptr [esp + 0x30], eax
    AdvanceLocalCarPlayer_0046881c:
        MOV eax, dword ptr [esp + 0x2c]
    AdvanceLocalCarPlayer_00468820:
        MOV dword ptr [esp + 0x34], edx
    AdvanceLocalCarPlayer_00468824:
        MOV edx, dword ptr [ebp]
    AdvanceLocalCarPlayer_00468827:
        MOV dword ptr [esp + 0x38], eax
    AdvanceLocalCarPlayer_0046882b:
        LEA eax, [esp + 0x30]
    AdvanceLocalCarPlayer_0046882f:
        PUSH eax
    AdvanceLocalCarPlayer_00468830:
        CALL dword ptr [edx + 0x38]
    AdvanceLocalCarPlayer_00468833:
        JMP AdvanceLocalCarPlayer_0046883e
    AdvanceLocalCarPlayer_00468835:
        FSTP st(0)
    AdvanceLocalCarPlayer_00468837:
        MOV ecx, ebp
    AdvanceLocalCarPlayer_00468839:
        CALL UpdateLocalCarPlayerRoadParameter
    AdvanceLocalCarPlayer_0046883e:
        MOV eax, dword ptr [esp + 0x44]
    AdvanceLocalCarPlayer_00468842:
        MOV ecx, ebp
    AdvanceLocalCarPlayer_00468844:
        PUSH eax
    AdvanceLocalCarPlayer_00468845:
        CALL AdvanceLocalCarPlayerRoadDistance
    AdvanceLocalCarPlayer_0046884a:
        ADD esp, 0x3c
    AdvanceLocalCarPlayer_0046884d:
        POP ebp
    AdvanceLocalCarPlayer_0046884e:
        RET 4
    AdvanceLocalCarPlayer_00468851:
        MOV byte ptr [ebp + 0x10], 1
    AdvanceLocalCarPlayer_00468855:
        MOV ecx, dword ptr [ebp + 8]
    AdvanceLocalCarPlayer_00468858:
        PUSH 0x3f800000
    AdvanceLocalCarPlayer_0046885d:
        CALL SetPhysicalVehicleResetRates
    AdvanceLocalCarPlayer_00468862:
        PUSH 0
    AdvanceLocalCarPlayer_00468864:
        MOV ecx, dword ptr [ebp + 8]
    AdvanceLocalCarPlayer_00468867:
        CALL SetPhysicalVehicleResetValue
    AdvanceLocalCarPlayer_0046886c:
        ADD esp, 0x3c
    AdvanceLocalCarPlayer_0046886f:
        POP ebp
    AdvanceLocalCarPlayer_00468870:
        RET 4
    }
}
__declspec(naked) void __fastcall UpdateLocalCarPlayerRoadParameter(NativeLocalGameCarPlayer*) { //00469a98
    __asm {
    UpdateLocalCarPlayerRoadParameter_00469a98:
        PUSH edi
    UpdateLocalCarPlayerRoadParameter_00469a99:
        SUB esp, 0x3c
    UpdateLocalCarPlayerRoadParameter_00469a9c:
        MOV edi, ecx
    UpdateLocalCarPlayerRoadParameter_00469a9e:
        CALL localRoadRegistry
    UpdateLocalCarPlayerRoadParameter_00469aa3:
        MOV ecx, eax
    UpdateLocalCarPlayerRoadParameter_00469aa5:
        CALL localRoadCount
    UpdateLocalCarPlayerRoadParameter_00469aaa:
        TEST eax, eax
    UpdateLocalCarPlayerRoadParameter_00469aac:
        JE UpdateLocalCarPlayerRoadParameter_00469b08
    UpdateLocalCarPlayerRoadParameter_00469aae:
        CMP dword ptr [edi + 0x84], 0
    UpdateLocalCarPlayerRoadParameter_00469ab5:
        JNE UpdateLocalCarPlayerRoadParameter_00469ac8
    UpdateLocalCarPlayerRoadParameter_00469ab7:
        MOV eax, dword ptr [edi + 0x90]
    UpdateLocalCarPlayerRoadParameter_00469abd:
        MOV dword ptr [edi + 0x88], eax
    UpdateLocalCarPlayerRoadParameter_00469ac3:
        ADD esp, 0x3c
    UpdateLocalCarPlayerRoadParameter_00469ac6:
        POP edi
    UpdateLocalCarPlayerRoadParameter_00469ac7:
        RET 
    UpdateLocalCarPlayerRoadParameter_00469ac8:
        MOV ecx, dword ptr [edi + 8]
    UpdateLocalCarPlayerRoadParameter_00469acb:
        MOV eax, dword ptr [ecx]
    UpdateLocalCarPlayerRoadParameter_00469acd:
        LEA edx, [esp]
    UpdateLocalCarPlayerRoadParameter_00469ad0:
        PUSH edx
    UpdateLocalCarPlayerRoadParameter_00469ad1:
        CALL dword ptr [eax]
    UpdateLocalCarPlayerRoadParameter_00469ad3:
        CALL localRoadRegistry
    UpdateLocalCarPlayerRoadParameter_00469ad8:
        MOV edx, dword ptr [esp + 0x24]
    UpdateLocalCarPlayerRoadParameter_00469adc:
        MOV ecx, eax
    UpdateLocalCarPlayerRoadParameter_00469ade:
        MOV dword ptr [esp + 0x30], edx
    UpdateLocalCarPlayerRoadParameter_00469ae2:
        MOV edx, dword ptr [esp + 0x28]
    UpdateLocalCarPlayerRoadParameter_00469ae6:
        MOV dword ptr [esp + 0x34], edx
    UpdateLocalCarPlayerRoadParameter_00469aea:
        MOV edx, dword ptr [esp + 0x2c]
    UpdateLocalCarPlayerRoadParameter_00469aee:
        MOV dword ptr [esp + 0x38], edx
    UpdateLocalCarPlayerRoadParameter_00469af2:
        LEA edx, [esp + 0x30]
    UpdateLocalCarPlayerRoadParameter_00469af6:
        PUSH dword ptr [edi + 0x84]
    UpdateLocalCarPlayerRoadParameter_00469afc:
        PUSH edx
    UpdateLocalCarPlayerRoadParameter_00469afd:
        CALL localPositionParameter
    UpdateLocalCarPlayerRoadParameter_00469b02:
        FSTP dword ptr [edi + 0x88]
    UpdateLocalCarPlayerRoadParameter_00469b08:
        ADD esp, 0x3c
    UpdateLocalCarPlayerRoadParameter_00469b0b:
        POP edi
    UpdateLocalCarPlayerRoadParameter_00469b0c:
        RET 
    }
}
__declspec(naked) void __fastcall AdvanceLocalCarPlayerRoadDistance(NativeLocalGameCarPlayer*,void*,float) { //00469b10
    __asm {
    AdvanceLocalCarPlayerRoadDistance_00469b10:
        PUSH ebp
    AdvanceLocalCarPlayerRoadDistance_00469b11:
        SUB esp, 0x20
    AdvanceLocalCarPlayerRoadDistance_00469b14:
        MOV ebp, ecx
    AdvanceLocalCarPlayerRoadDistance_00469b16:
        CALL localGameMode
        MOV ECX,EAX
    AdvanceLocalCarPlayerRoadDistance_00469b1c:
        MOV eax, dword ptr [ecx]
    AdvanceLocalCarPlayerRoadDistance_00469b1e:
        CALL dword ptr [eax + 8]
    AdvanceLocalCarPlayerRoadDistance_00469b21:
        CMP eax, 1
    AdvanceLocalCarPlayerRoadDistance_00469b24:
        JE AdvanceLocalCarPlayerRoadDistance_00469b5e
    AdvanceLocalCarPlayerRoadDistance_00469b26:
        CMP dword ptr [ebp + 0x24], 0
    AdvanceLocalCarPlayerRoadDistance_00469b2a:
        JE AdvanceLocalCarPlayerRoadDistance_00469c94
    AdvanceLocalCarPlayerRoadDistance_00469b30:
        MOV eax, dword ptr [ebp + 8]
    AdvanceLocalCarPlayerRoadDistance_00469b33:
        TEST eax, eax
    AdvanceLocalCarPlayerRoadDistance_00469b35:
        JE AdvanceLocalCarPlayerRoadDistance_00469c94
    AdvanceLocalCarPlayerRoadDistance_00469b3b:
        MOVZX eax, byte ptr [eax + 0x90]
    AdvanceLocalCarPlayerRoadDistance_00469b42:
        TEST eax, eax
    AdvanceLocalCarPlayerRoadDistance_00469b44:
        JE AdvanceLocalCarPlayerRoadDistance_00469c94
    AdvanceLocalCarPlayerRoadDistance_00469b4a:
        CALL CurrentGameCarPlayerPaths
    AdvanceLocalCarPlayerRoadDistance_00469b4f:
        TEST eax, eax
    AdvanceLocalCarPlayerRoadDistance_00469b51:
        JE AdvanceLocalCarPlayerRoadDistance_00469b65
    AdvanceLocalCarPlayerRoadDistance_00469b53:
        CALL CurrentGameCarPlayerPaths
    AdvanceLocalCarPlayerRoadDistance_00469b58:
        CMP dword ptr [eax + 0x14], 0
    AdvanceLocalCarPlayerRoadDistance_00469b5c:
        JE AdvanceLocalCarPlayerRoadDistance_00469b65
    AdvanceLocalCarPlayerRoadDistance_00469b5e:
        ADD esp, 0x20
    AdvanceLocalCarPlayerRoadDistance_00469b61:
        POP ebp
    AdvanceLocalCarPlayerRoadDistance_00469b62:
        RET 4
    AdvanceLocalCarPlayerRoadDistance_00469b65:
        FLD dword ptr [ebp + 0xe0]
    AdvanceLocalCarPlayerRoadDistance_00469b6b:
        FLD dword ptr [esp + 0x28]
    AdvanceLocalCarPlayerRoadDistance_00469b6f:
        FADDP st(1), st(0)
    AdvanceLocalCarPlayerRoadDistance_00469b71:
        FST dword ptr [ebp + 0xe0]
    AdvanceLocalCarPlayerRoadDistance_00469b77:
        FCOMP dword ptr [ebp + 0xe4]
    AdvanceLocalCarPlayerRoadDistance_00469b7d:
        FNSTSW ax
    AdvanceLocalCarPlayerRoadDistance_00469b7f:
        SAHF 
    AdvanceLocalCarPlayerRoadDistance_00469b80:
        JBE AdvanceLocalCarPlayerRoadDistance_00469c94
    AdvanceLocalCarPlayerRoadDistance_00469b86:
        MOV ecx, dword ptr [ebp + 8]
    AdvanceLocalCarPlayerRoadDistance_00469b89:
        MOV eax, dword ptr [ecx + 0x84]
    AdvanceLocalCarPlayerRoadDistance_00469b8f:
        MOV dword ptr [esp + 0x10], eax
    AdvanceLocalCarPlayerRoadDistance_00469b93:
        MOV edx, dword ptr [ecx + 0x88]
    AdvanceLocalCarPlayerRoadDistance_00469b99:
        MOV dword ptr [esp + 0x14], edx
    AdvanceLocalCarPlayerRoadDistance_00469b9d:
        MOV eax, dword ptr [ecx + 0x8c]
    AdvanceLocalCarPlayerRoadDistance_00469ba3:
        LEA ecx, [esp + 0x10]
    AdvanceLocalCarPlayerRoadDistance_00469ba7:
        MOV dword ptr [esp + 0x18], eax
    AdvanceLocalCarPlayerRoadDistance_00469bab:
        LEA edx, [esp + 4]
    AdvanceLocalCarPlayerRoadDistance_00469baf:
        LEA eax, [esp + 0x1c]
    AdvanceLocalCarPlayerRoadDistance_00469bb3:
        PUSH eax
    AdvanceLocalCarPlayerRoadDistance_00469bb4:
        PUSH edx
    AdvanceLocalCarPlayerRoadDistance_00469bb5:
        PUSH ecx
    AdvanceLocalCarPlayerRoadDistance_00469bb6:
        MOV ecx, dword ptr [ebp + 0x24]
    AdvanceLocalCarPlayerRoadDistance_00469bb9:
        CALL FindGameCarPathParameter
    AdvanceLocalCarPlayerRoadDistance_00469bbe:
        MOV edx, dword ptr [ebp + 8]
    AdvanceLocalCarPlayerRoadDistance_00469bc1:
        FLD dword ptr [esp + 4]
    AdvanceLocalCarPlayerRoadDistance_00469bc5:
        FSUB dword ptr [edx + 0x84]
    AdvanceLocalCarPlayerRoadDistance_00469bcb:
        FMUL st(0), st(0)
    AdvanceLocalCarPlayerRoadDistance_00469bcd:
        FLD dword ptr [esp + 8]
    AdvanceLocalCarPlayerRoadDistance_00469bd1:
        FSUB dword ptr [edx + 0x88]
    AdvanceLocalCarPlayerRoadDistance_00469bd7:
        FLD dword ptr [esp + 0xc]
    AdvanceLocalCarPlayerRoadDistance_00469bdb:
        FXCH st(1)
    AdvanceLocalCarPlayerRoadDistance_00469bdd:
        FMUL st(0), st(0)
    AdvanceLocalCarPlayerRoadDistance_00469bdf:
        FADDP st(2), st(0)
    AdvanceLocalCarPlayerRoadDistance_00469be1:
        FSUB dword ptr [edx + 0x8c]
    AdvanceLocalCarPlayerRoadDistance_00469be7:
        FMUL st(0), st(0)
    AdvanceLocalCarPlayerRoadDistance_00469be9:
        FADDP st(1), st(0)
    AdvanceLocalCarPlayerRoadDistance_00469beb:
        FST dword ptr [esp]
    AdvanceLocalCarPlayerRoadDistance_00469bee:
        FLD dword ptr [ebp + 0xe8]
    AdvanceLocalCarPlayerRoadDistance_00469bf4:
        FMUL st(0), st(0)
    AdvanceLocalCarPlayerRoadDistance_00469bf6:
        FCOMPP 
    AdvanceLocalCarPlayerRoadDistance_00469bf8:
        FNSTSW ax
    AdvanceLocalCarPlayerRoadDistance_00469bfa:
        SAHF 
    AdvanceLocalCarPlayerRoadDistance_00469bfb:
        JAE AdvanceLocalCarPlayerRoadDistance_00469c4e
    AdvanceLocalCarPlayerRoadDistance_00469bfd:
        FLD dword ptr [esp]
    AdvanceLocalCarPlayerRoadDistance_00469c00:
        FCOMP dword ptr [ebp + 0xec]
    AdvanceLocalCarPlayerRoadDistance_00469c06:
        FNSTSW ax
    AdvanceLocalCarPlayerRoadDistance_00469c08:
        SAHF 
    AdvanceLocalCarPlayerRoadDistance_00469c09:
        JBE AdvanceLocalCarPlayerRoadDistance_00469c4e
    AdvanceLocalCarPlayerRoadDistance_00469c0b:
        FLD dword ptr [ebp + 0xdc]
    AdvanceLocalCarPlayerRoadDistance_00469c11:
        FADD dword ptr [ebp + 0xe0]
    AdvanceLocalCarPlayerRoadDistance_00469c17:
        FCOM dword ptr [localOutsideRoadLimit]
    AdvanceLocalCarPlayerRoadDistance_00469c1d:
        FNSTSW ax
    AdvanceLocalCarPlayerRoadDistance_00469c1f:
        SAHF 
    AdvanceLocalCarPlayerRoadDistance_00469c20:
        JBE AdvanceLocalCarPlayerRoadDistance_00469c37
    AdvanceLocalCarPlayerRoadDistance_00469c22:
        FSTP st(0)
    AdvanceLocalCarPlayerRoadDistance_00469c24:
        MOV byte ptr [edx + 0x390], 1
    AdvanceLocalCarPlayerRoadDistance_00469c2b:
        MOV dword ptr [ebp + 0xdc], 0
    AdvanceLocalCarPlayerRoadDistance_00469c35:
        JMP AdvanceLocalCarPlayerRoadDistance_00469c3d
    AdvanceLocalCarPlayerRoadDistance_00469c37:
        FSTP dword ptr [ebp + 0xdc]
    AdvanceLocalCarPlayerRoadDistance_00469c3d:
        CMP dword ptr [ebp + 0xf0], 0
    AdvanceLocalCarPlayerRoadDistance_00469c44:
        JL AdvanceLocalCarPlayerRoadDistance_00469c9b
    AdvanceLocalCarPlayerRoadDistance_00469c46:
        FLD dword ptr [localSampleZero]
    AdvanceLocalCarPlayerRoadDistance_00469c4c:
        JMP AdvanceLocalCarPlayerRoadDistance_00469c85
    AdvanceLocalCarPlayerRoadDistance_00469c4e:
        FLD dword ptr [ebp + 0xdc]
    AdvanceLocalCarPlayerRoadDistance_00469c54:
        FLD dword ptr [esp + 0x28]
    AdvanceLocalCarPlayerRoadDistance_00469c58:
        FSUBP st(1), st(0)
    AdvanceLocalCarPlayerRoadDistance_00469c5a:
        FLD dword ptr [localSampleZero]
    AdvanceLocalCarPlayerRoadDistance_00469c60:
        FCOM st(1)
    AdvanceLocalCarPlayerRoadDistance_00469c62:
        FNSTSW ax
    AdvanceLocalCarPlayerRoadDistance_00469c64:
        SAHF 
    AdvanceLocalCarPlayerRoadDistance_00469c65:
        JBE AdvanceLocalCarPlayerRoadDistance_00469c7d
    AdvanceLocalCarPlayerRoadDistance_00469c67:
        FSTP st(1)
    AdvanceLocalCarPlayerRoadDistance_00469c69:
        XOR eax, eax
    AdvanceLocalCarPlayerRoadDistance_00469c6b:
        MOV dword ptr [ebp + 0xdc], eax
    AdvanceLocalCarPlayerRoadDistance_00469c71:
        MOV dword ptr [ebp + 0xf0], 0xffffffff
    AdvanceLocalCarPlayerRoadDistance_00469c7b:
        JMP AdvanceLocalCarPlayerRoadDistance_00469c85
    AdvanceLocalCarPlayerRoadDistance_00469c7d:
        FXCH st(1)
    AdvanceLocalCarPlayerRoadDistance_00469c7f:
        FSTP dword ptr [ebp + 0xdc]
    AdvanceLocalCarPlayerRoadDistance_00469c85:
        FSTP dword ptr [ebp + 0xe0]
    AdvanceLocalCarPlayerRoadDistance_00469c8b:
        FLD dword ptr [esp]
    AdvanceLocalCarPlayerRoadDistance_00469c8e:
        FSTP dword ptr [ebp + 0xec]
    AdvanceLocalCarPlayerRoadDistance_00469c94:
        ADD esp, 0x20
    AdvanceLocalCarPlayerRoadDistance_00469c97:
        POP ebp
    AdvanceLocalCarPlayerRoadDistance_00469c98:
        RET 4
    AdvanceLocalCarPlayerRoadDistance_00469c9b:
        MOV ecx, 1
    AdvanceLocalCarPlayerRoadDistance_00469ca0:
        MOV edx, offset localOutsideRoadText
    AdvanceLocalCarPlayerRoadDistance_00469ca5:
        CALL ShowGameMenuMessage
    AdvanceLocalCarPlayerRoadDistance_00469caa:
        MOV dword ptr [ebp + 0xf0], 0x29a
    AdvanceLocalCarPlayerRoadDistance_00469cb4:
        FLD dword ptr [localSampleZero]
    AdvanceLocalCarPlayerRoadDistance_00469cba:
        JMP AdvanceLocalCarPlayerRoadDistance_00469c85
    }
}
__declspec(naked) void __fastcall SelectLocalCarPlayerRoad(NativeLocalGameCarPlayer*,void*,const NativeScoreVector*) { //00469cbc
    __asm {
    SelectLocalCarPlayerRoad_00469cbc:
        PUSH esi
    SelectLocalCarPlayerRoad_00469cbd:
        MOV esi, ecx
    SelectLocalCarPlayerRoad_00469cbf:
        CALL localRoadRegistry
    SelectLocalCarPlayerRoad_00469cc4:
        MOV ecx, eax
    SelectLocalCarPlayerRoad_00469cc6:
        CALL localRoadCount
    SelectLocalCarPlayerRoad_00469ccb:
        TEST eax, eax
    SelectLocalCarPlayerRoad_00469ccd:
        JNE SelectLocalCarPlayerRoad_00469cd3
    SelectLocalCarPlayerRoad_00469ccf:
        POP esi
    SelectLocalCarPlayerRoad_00469cd0:
        RET 4
    SelectLocalCarPlayerRoad_00469cd3:
        PUSH dword ptr [esp + 8]
    SelectLocalCarPlayerRoad_00469cd7:
        MOV ecx, esi
    SelectLocalCarPlayerRoad_00469cd9:
        CALL selectLocalBaseRoad
    SelectLocalCarPlayerRoad_00469cde:
        MOV eax, dword ptr [esi + 0xd4]
    SelectLocalCarPlayerRoad_00469ce4:
        MOV ecx, esi
    SelectLocalCarPlayerRoad_00469ce6:
        MOV dword ptr [esi + 0xd8], eax
    SelectLocalCarPlayerRoad_00469cec:
        CALL UpdateLocalCarPlayerRoadParameter
    SelectLocalCarPlayerRoad_00469cf1:
        POP esi
    SelectLocalCarPlayerRoad_00469cf2:
        RET 4
    }
}
