//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcVehicleEngineSoundAction008a92ec() {
    __asm {
    lrcVehicleEngineSoundLocal008a92ec:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVehicleEngineSoundLocal008a92f3:
        mov ECX, dword ptr [EBP - 0x24]
    lrcVehicleEngineSoundLocal008a92f6:
        JMP engineSoundUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcVehicleEngineSoundAction008a92fb() {
    __asm {
    lrcVehicleEngineSoundLocal008a92fb:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVehicleEngineSoundLocal008a9302:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcVehicleEngineSoundLocal008a9305:
        add ECX, 4
    lrcVehicleEngineSoundLocal008a9308:
        JMP engineSoundUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcVehicleEngineSoundAction008a930d() {
    __asm {
    lrcVehicleEngineSoundLocal008a930d:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVehicleEngineSoundLocal008a9314:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcVehicleEngineSoundLocal008a9317:
        add ECX, 0x18
    lrcVehicleEngineSoundLocal008a931a:
        JMP engineSoundUnwindOwnedPointer
    }
}
__declspec(naked) void __cdecl lrcVehicleEngineSoundAction008a932c() {
    __asm {
    lrcVehicleEngineSoundLocal008a932c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVehicleEngineSoundLocal008a9333:
        mov ECX, dword ptr [EBP - 0x54]
    lrcVehicleEngineSoundLocal008a9336:
        add ECX, 0x18
    lrcVehicleEngineSoundLocal008a9339:
        JMP engineSoundUnwindOwnedPointer
    }
}
__declspec(naked) void __cdecl lrcVehicleEngineSoundAction008a933e() {
    __asm {
    lrcVehicleEngineSoundLocal008a933e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVehicleEngineSoundLocal008a9345:
        cmp dword ptr [EBP - 0x34], 0
    lrcVehicleEngineSoundLocal008a9349:
        JE lrcVehicleEngineSoundLocal008a9354
    lrcVehicleEngineSoundLocal008a934b:
        mov EAX, dword ptr [EBP - 0x30]
    lrcVehicleEngineSoundLocal008a934e:
        cmp EAX, 1
    lrcVehicleEngineSoundLocal008a9351:
        JE lrcVehicleEngineSoundLocal008a9355
    lrcVehicleEngineSoundLocal008a9353:
        ret 
    lrcVehicleEngineSoundLocal008a9354:
        ret 
    lrcVehicleEngineSoundLocal008a9355:
        push dword ptr [EBP - 0x44]
    lrcVehicleEngineSoundLocal008a9358:
        CALL engineSoundUnwindDelete
    lrcVehicleEngineSoundLocal008a935d:
        pop ECX
    lrcVehicleEngineSoundLocal008a935e:
        JMP lrcVehicleEngineSoundLocal008a9353
    }
}
__declspec(naked) void __cdecl lrcVehicleEngineSoundAction008a9360() {
    __asm {
    lrcVehicleEngineSoundLocal008a9360:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVehicleEngineSoundLocal008a9367:
        mov ECX, dword ptr [EBP - 0x54]
    lrcVehicleEngineSoundLocal008a936a:
        add ECX, 4
    lrcVehicleEngineSoundLocal008a936d:
        JMP engineSoundUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcVehicleEngineSoundAction008a9372() {
    __asm {
    lrcVehicleEngineSoundLocal008a9372:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVehicleEngineSoundLocal008a9379:
        mov ECX, dword ptr [EBP - 0x3c]
    lrcVehicleEngineSoundLocal008a937c:
        JMP engineSoundUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcVehicleEngineSoundAction008a938c() {
    __asm {
    lrcVehicleEngineSoundLocal008a938c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVehicleEngineSoundLocal008a9393:
        mov ECX, dword ptr [EBP - 0x54]
    lrcVehicleEngineSoundLocal008a9396:
        add ECX, 0x18
    lrcVehicleEngineSoundLocal008a9399:
        JMP engineSoundUnwindOwnedPointer
    }
}
__declspec(naked) void __cdecl lrcVehicleEngineSoundAction008a939e() {
    __asm {
    lrcVehicleEngineSoundLocal008a939e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVehicleEngineSoundLocal008a93a5:
        cmp dword ptr [EBP - 0x34], 0
    lrcVehicleEngineSoundLocal008a93a9:
        JE lrcVehicleEngineSoundLocal008a93b4
    lrcVehicleEngineSoundLocal008a93ab:
        mov EAX, dword ptr [EBP - 0x30]
    lrcVehicleEngineSoundLocal008a93ae:
        cmp EAX, 1
    lrcVehicleEngineSoundLocal008a93b1:
        JE lrcVehicleEngineSoundLocal008a93b5
    lrcVehicleEngineSoundLocal008a93b3:
        ret 
    lrcVehicleEngineSoundLocal008a93b4:
        ret 
    lrcVehicleEngineSoundLocal008a93b5:
        push dword ptr [EBP - 0x44]
    lrcVehicleEngineSoundLocal008a93b8:
        CALL engineSoundUnwindDelete
    lrcVehicleEngineSoundLocal008a93bd:
        pop ECX
    lrcVehicleEngineSoundLocal008a93be:
        JMP lrcVehicleEngineSoundLocal008a93b3
    }
}
__declspec(naked) void __cdecl lrcVehicleEngineSoundAction008a93c0() {
    __asm {
    lrcVehicleEngineSoundLocal008a93c0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVehicleEngineSoundLocal008a93c7:
        mov ECX, dword ptr [EBP - 0x54]
    lrcVehicleEngineSoundLocal008a93ca:
        add ECX, 4
    lrcVehicleEngineSoundLocal008a93cd:
        JMP engineSoundUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcVehicleEngineSoundAction008a93d2() {
    __asm {
    lrcVehicleEngineSoundLocal008a93d2:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVehicleEngineSoundLocal008a93d9:
        mov ECX, dword ptr [EBP - 0x3c]
    lrcVehicleEngineSoundLocal008a93dc:
        JMP engineSoundUnwindRawTable
    }
}
