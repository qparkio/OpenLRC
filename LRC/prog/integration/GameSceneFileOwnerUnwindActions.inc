//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d90f0() {
    __asm {
    lrcSceneFileOwnerLocal008d90f0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d90f7:
        mov ECX, dword ptr [EBP - 0x24]
    lrcSceneFileOwnerLocal008d90fa:
        JMP sceneReleaseCapturedTable
    }
}
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d91d4() {
    __asm {
    lrcSceneFileOwnerLocal008d91d4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d91db:
        mov ECX, dword ptr [EBP - 0x3c]
    lrcSceneFileOwnerLocal008d91de:
        add ECX, 4
    lrcSceneFileOwnerLocal008d91e1:
        JMP sceneReleaseCapturedTable
    }
}
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d91e6() {
    __asm {
    lrcSceneFileOwnerLocal008d91e6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d91ed:
        mov ECX, dword ptr [EBP - 0x3c]
    lrcSceneFileOwnerLocal008d91f0:
        add ECX, 0x14
    lrcSceneFileOwnerLocal008d91f3:
        JMP sceneReleaseCapturedTable
    }
}
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d91f8() {
    __asm {
    lrcSceneFileOwnerLocal008d91f8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d91ff:
        mov ECX, dword ptr [EBP - 0xa4]
    lrcSceneFileOwnerLocal008d9205:
        add ECX, 4
    lrcSceneFileOwnerLocal008d9208:
        JMP sceneReleaseCapturedTable
    }
}
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d920d() {
    __asm {
    lrcSceneFileOwnerLocal008d920d:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d9214:
        mov ECX, dword ptr [EBP - 0x44]
    lrcSceneFileOwnerLocal008d9217:
        add ECX, 4
    lrcSceneFileOwnerLocal008d921a:
        JMP sceneReleaseCapturedTable
    }
}
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d921f() {
    __asm {
    lrcSceneFileOwnerLocal008d921f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d9226:
        mov ECX, dword ptr [EBP - 0x44]
    lrcSceneFileOwnerLocal008d9229:
        add ECX, 0x14
    lrcSceneFileOwnerLocal008d922c:
        JMP sceneReleaseCapturedTable
    }
}
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d9231() {
    __asm {
    lrcSceneFileOwnerLocal008d9231:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d9238:
        mov ECX, dword ptr [EBP - 0x44]
    lrcSceneFileOwnerLocal008d923b:
        add ECX, 0x24
    lrcSceneFileOwnerLocal008d923e:
        JMP sceneReleaseCapturedTable
    }
}
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d9243() {
    __asm {
    lrcSceneFileOwnerLocal008d9243:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d924a:
        cmp dword ptr [EBP - 0x40], 0
    lrcSceneFileOwnerLocal008d924e:
        JNE lrcSceneFileOwnerLocal008d9251
    lrcSceneFileOwnerLocal008d9250:
        ret 
    lrcSceneFileOwnerLocal008d9251:
        lea ECX, [EBP - 0xa0]
    lrcSceneFileOwnerLocal008d9257:
        JMP sceneNative006d6d18
    }
}
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d925c() {
    __asm {
    lrcSceneFileOwnerLocal008d925c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d9263:
        mov ECX, dword ptr [EBP - 0xa4]
    lrcSceneFileOwnerLocal008d9269:
        add ECX, 0x14
    lrcSceneFileOwnerLocal008d926c:
        JMP sceneReleaseCapturedTable
    }
}
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d9271() {
    __asm {
    lrcSceneFileOwnerLocal008d9271:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d9278:
        mov ECX, dword ptr [EBP - 0xa4]
    lrcSceneFileOwnerLocal008d927e:
        add ECX, 0x24
    lrcSceneFileOwnerLocal008d9281:
        JMP sceneReleaseCapturedTable
    }
}
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d9286() {
    __asm {
    lrcSceneFileOwnerLocal008d9286:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d928d:
        mov ECX, dword ptr [EBP - 0x3c]
    lrcSceneFileOwnerLocal008d9290:
        add ECX, 0x24
    lrcSceneFileOwnerLocal008d9293:
        JMP sceneReleaseCapturedTable
    }
}
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d92a4() {
    __asm {
    lrcSceneFileOwnerLocal008d92a4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d92ab:
        mov ECX, dword ptr [EBP - 0x20]
    lrcSceneFileOwnerLocal008d92ae:
        add ECX, 0x14
    lrcSceneFileOwnerLocal008d92b1:
        JMP sceneReleaseCapturedTable
    }
}
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d92b6() {
    __asm {
    lrcSceneFileOwnerLocal008d92b6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d92bd:
        mov ECX, dword ptr [EBP - 0x20]
    lrcSceneFileOwnerLocal008d92c0:
        add ECX, 0x24
    lrcSceneFileOwnerLocal008d92c3:
        JMP sceneReleaseCapturedTable
    }
}
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d92c8() {
    __asm {
    lrcSceneFileOwnerLocal008d92c8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d92cf:
        mov ECX, dword ptr [EBP - 0x20]
    lrcSceneFileOwnerLocal008d92d2:
        add ECX, 4
    lrcSceneFileOwnerLocal008d92d5:
        JMP sceneReleaseCapturedTable
    }
}
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d92e4() {
    __asm {
    lrcSceneFileOwnerLocal008d92e4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d92eb:
        mov ECX, dword ptr [EBP - 0x20]
    lrcSceneFileOwnerLocal008d92ee:
        JMP sceneReleaseCapturedTable
    }
}
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d9300() {
    __asm {
    lrcSceneFileOwnerLocal008d9300:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d9307:
        mov ECX, dword ptr [EBP - 0x20]
    lrcSceneFileOwnerLocal008d930a:
        add ECX, 8
    lrcSceneFileOwnerLocal008d930d:
        JMP sceneReleaseCapturedTable
    }
}
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d9312() {
    __asm {
    lrcSceneFileOwnerLocal008d9312:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d9319:
        mov ECX, dword ptr [EBP - 0x20]
    lrcSceneFileOwnerLocal008d931c:
        add ECX, 0x18
    lrcSceneFileOwnerLocal008d931f:
        JMP sceneReleaseCapturedTable
    }
}
__declspec(naked) void __cdecl lrcSceneFileOwnerAction008d9450() {
    __asm {
    lrcSceneFileOwnerLocal008d9450:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcSceneFileOwnerLocal008d9457:
        cmp dword ptr [EBP - 0x34], 0
    lrcSceneFileOwnerLocal008d945b:
        JE lrcSceneFileOwnerLocal008d9466
    lrcSceneFileOwnerLocal008d945d:
        mov EAX, dword ptr [EBP - 0x30]
    lrcSceneFileOwnerLocal008d9460:
        cmp EAX, 1
    lrcSceneFileOwnerLocal008d9463:
        JE lrcSceneFileOwnerLocal008d9467
    lrcSceneFileOwnerLocal008d9465:
        ret 
    lrcSceneFileOwnerLocal008d9466:
        ret 
    lrcSceneFileOwnerLocal008d9467:
        mov ECX, dword ptr [EBP - 0x38]
    lrcSceneFileOwnerLocal008d946a:
        JMP sceneReleaseMemory
    }
}
