const std::uint32_t videoConstant_00904d98[2] = {0x00000000u,0x412e8480u};
const std::uint32_t videoConstant_00904da0[2] = {0x00000000u,0x00000000u};
__declspec(naked) void __cdecl videoCalibrateKernel() { //00702b98
    __asm {
    videoCalibrateKernel_00702b98:
        PUSH edi
    videoCalibrateKernel_00702b99:
        PUSH esi
    videoCalibrateKernel_00702b9a:
        PUSH ebp
    videoCalibrateKernel_00702b9b:
        PUSH ebx
    videoCalibrateKernel_00702b9c:
        SUB esp, 0x44
    videoCalibrateKernel_00702b9f:
        PUSH ecx
        MOV ecx, dword ptr [videoClockInitialized]
        MOVZX eax, byte ptr [ecx]
        POP ecx
    videoCalibrateKernel_00702ba6:
        TEST eax, eax
    videoCalibrateKernel_00702ba8:
        JE videoCalibrateKernel_00702bb2
    videoCalibrateKernel_00702baa:
        ADD esp, 0x44
    videoCalibrateKernel_00702bad:
        POP ebx
    videoCalibrateKernel_00702bae:
        POP ebp
    videoCalibrateKernel_00702baf:
        POP esi
    videoCalibrateKernel_00702bb0:
        POP edi
    videoCalibrateKernel_00702bb1:
        RET
    videoCalibrateKernel_00702bb2:
        PUSH eax
        MOV eax, dword ptr [videoClockInitialized]
        MOV byte ptr [eax], 1
        POP eax
    videoCalibrateKernel_00702bb9:
        LEA eax, [esp + 0x10]
    videoCalibrateKernel_00702bbd:
        PUSH eax
    videoCalibrateKernel_00702bbe:
        CALL QueryPerformanceFrequency
    videoCalibrateKernel_00702bc4:
        RDTSC
    videoCalibrateKernel_00702bc6:
        MOV dword ptr [esp + 0x20], eax
    videoCalibrateKernel_00702bca:
        MOV dword ptr [esp + 0x24], edx
    videoCalibrateKernel_00702bce:
        MOV ebp, dword ptr [esp + 0x20]
    videoCalibrateKernel_00702bd2:
        MOV ebx, dword ptr [esp + 0x24]
    videoCalibrateKernel_00702bd6:
        LEA eax, [esp + 8]
    videoCalibrateKernel_00702bda:
        PUSH eax
    videoCalibrateKernel_00702bdb:
        CALL QueryPerformanceCounter
    videoCalibrateKernel_00702be1:
        CALL timeGetTime
    videoCalibrateKernel_00702be7:
        MOV esi, eax
    videoCalibrateKernel_00702be9:
        CALL timeGetTime
    videoCalibrateKernel_00702bef:
        SUB eax, esi
    videoCalibrateKernel_00702bf1:
        CMP eax, 0x12c
    videoCalibrateKernel_00702bf6:
        JAE videoCalibrateKernel_00702c1d
    videoCalibrateKernel_00702bf8:
        PUSH eax
        MOV eax, dword ptr [videoClockRandom]
        IMUL edx, dword ptr [eax], 0x41c64e6d
        POP eax
    videoCalibrateKernel_00702c02:
        ADD edx, 0x3039
    videoCalibrateKernel_00702c08:
        PUSH eax
        MOV eax, dword ptr [videoClockRandom]
        MOV dword ptr [eax], edx
        POP eax
    videoCalibrateKernel_00702c0e:
        CALL timeGetTime
    videoCalibrateKernel_00702c14:
        SUB eax, esi
    videoCalibrateKernel_00702c16:
        CMP eax, 0x12c
    videoCalibrateKernel_00702c1b:
        JB videoCalibrateKernel_00702bf8
    videoCalibrateKernel_00702c1d:
        RDTSC
    videoCalibrateKernel_00702c1f:
        MOV dword ptr [esp + 0x18], eax
    videoCalibrateKernel_00702c23:
        MOV dword ptr [esp + 0x1c], edx
    videoCalibrateKernel_00702c27:
        MOV edi, dword ptr [esp + 0x18]
    videoCalibrateKernel_00702c2b:
        MOV esi, dword ptr [esp + 0x1c]
    videoCalibrateKernel_00702c2f:
        SUB edi, ebp
    videoCalibrateKernel_00702c31:
        SBB esi, ebx
    videoCalibrateKernel_00702c33:
        ADD edi, 0
    videoCalibrateKernel_00702c36:
        LEA eax, [esp]
    videoCalibrateKernel_00702c39:
        ADC esi, 0
    videoCalibrateKernel_00702c3c:
        PUSH eax
    videoCalibrateKernel_00702c3d:
        CALL QueryPerformanceCounter
    videoCalibrateKernel_00702c43:
        MOV edx, dword ptr [esp]
    videoCalibrateKernel_00702c46:
        MOV ecx, dword ptr [esp + 4]
    videoCalibrateKernel_00702c4a:
        SUB edx, dword ptr [esp + 8]
    videoCalibrateKernel_00702c4e:
        SBB ecx, dword ptr [esp + 0xc]
    videoCalibrateKernel_00702c52:
        MOV dword ptr [esp + 0x28], edx
    videoCalibrateKernel_00702c56:
        MOV dword ptr [esp + 0x2c], ecx
    videoCalibrateKernel_00702c5a:
        FILD qword ptr [esp + 0x28]
    videoCalibrateKernel_00702c5e:
        FILD qword ptr [esp + 0x10]
    videoCalibrateKernel_00702c62:
        FDIVP st(1), st(0)
    videoCalibrateKernel_00702c64:
        FMUL qword ptr [videoConstant_00904d98]
    videoCalibrateKernel_00702c6a:
        FCOM qword ptr [videoConstant_00904da0]
    videoCalibrateKernel_00702c70:
        FNSTSW ax
    videoCalibrateKernel_00702c72:
        SAHF
    videoCalibrateKernel_00702c73:
        JBE videoCalibrateKernel_00702ca3
    videoCalibrateKernel_00702c75:
        MOV dword ptr [esp + 0x30], edi
    videoCalibrateKernel_00702c79:
        MOV dword ptr [esp + 0x34], esi
    videoCalibrateKernel_00702c7d:
        FILD qword ptr [esp + 0x30]
    videoCalibrateKernel_00702c81:
        FDIV st(0), st(1)
    videoCalibrateKernel_00702c83:
        FNSTCW word ptr [esp + 0x38]
    videoCalibrateKernel_00702c87:
        MOVZX eax, word ptr [esp + 0x38]
    videoCalibrateKernel_00702c8c:
        OR eax, 0xc00
    videoCalibrateKernel_00702c91:
        MOV dword ptr [esp + 0x40], eax
    videoCalibrateKernel_00702c95:
        FLDCW word ptr [esp + 0x40]
    videoCalibrateKernel_00702c99:
        PUSH eax
        MOV eax, dword ptr [videoClockTicks]
        FISTP dword ptr [eax]
        POP eax
    videoCalibrateKernel_00702c9f:
        FLDCW word ptr [esp + 0x38]
    videoCalibrateKernel_00702ca3:
        FSTP st(0)
    videoCalibrateKernel_00702ca5:
        MOV eax, 1
    videoCalibrateKernel_00702caa:
        PUSH eax
        MOV eax, dword ptr [videoClockTicks]
        MOV edx, dword ptr [eax]
        POP eax
    videoCalibrateKernel_00702cb0:
        CMP edx, 1
    videoCalibrateKernel_00702cb3:
        JGE videoCalibrateKernel_00702cb7
    videoCalibrateKernel_00702cb5:
        MOV edx, eax
    videoCalibrateKernel_00702cb7:
        PUSH eax
        MOV eax, dword ptr [videoClockTicks]
        MOV dword ptr [eax], edx
        POP eax
    videoCalibrateKernel_00702cbd:
        ADD esp, 0x44
    videoCalibrateKernel_00702cc0:
        POP ebx
    videoCalibrateKernel_00702cc1:
        POP ebp
    videoCalibrateKernel_00702cc2:
        POP esi
    videoCalibrateKernel_00702cc3:
        POP edi
    videoCalibrateKernel_00702cc4:
        RET
    }
}
