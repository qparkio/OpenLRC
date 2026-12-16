//Required leaves not present in the read-only recovered HardwareInput package.
//Original virtual targets:0074E6D4,006A8F60,0054527C,00761AA0.
__declspec(naked) void hardwareEnableDriver() {
    __asm {
        MOV EAX,DWORD PTR[ESP+4]
        CMP EAX,3
        JE enabled
        CMP EAX,1
        JE enabled
        XOR EAX,EAX
        RET 4
    enabled:
        MOV EAX,1
        RET 4
    }
}
__declspec(naked) void hardwareDriverState() {
    __asm {
        ADD ECX,4
        MOV EAX,ECX
        RET
    }
}
__declspec(naked) void hardwareDeleteStateDriver() {
    __asm {
        SUB ECX,4
        JMP hardwareNative00544624
    }
}
__declspec(naked) void hardwareQueryStateDriver() {
    __asm {
        SUB ECX,4
        MOV EAX,ECX
        RET
    }
}

//These are compiled recovered bodies/data/action funclets. No function pointer
//or exception-handler address points into the installed executable.
#pragma warning(push)
#pragma warning(disable:4102) //original instruction-address labels retained for evidence
#include "GameProcessHardwareInputNativeData.inc"
#include "GameHardwareInputKernels.inc"
#include "GameHardwareInputUnwindActions.inc"
#include "GameHardwareInputUnwindInfo.inc"
#pragma warning(pop)
