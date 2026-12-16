//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcHardwareInputAction008b8378() {
    __asm {
    lrcHardwareInputLocal008b8378:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008b837f:
        mov ECX, dword ptr [EBP - 02ch]
    lrcHardwareInputLocal008b8382:
        add ECX, 0ch
    lrcHardwareInputLocal008b8385:
        JMP hardwareDestroyString
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008b838a() {
    __asm {
    lrcHardwareInputLocal008b838a:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008b8391:
        mov ECX, dword ptr [EBP - 024h]
    lrcHardwareInputLocal008b8394:
        JMP hardwareDestroyTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008b8399() {
    __asm {
    lrcHardwareInputLocal008b8399:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008b83a0:
        mov ECX, dword ptr [EBP - 02ch]
    lrcHardwareInputLocal008b83a3:
        JMP hardwareNative005446c8
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008b83a8() {
    __asm {
    lrcHardwareInputLocal008b83a8:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008b83af:
        mov ECX, dword ptr [EBP - 02ch]
    lrcHardwareInputLocal008b83b2:
        add ECX, 4
    lrcHardwareInputLocal008b83b5:
        JMP hardwareNative0054461c
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008b83ec() {
    __asm {
    lrcHardwareInputLocal008b83ec:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008b83f3:
        mov ECX, dword ptr [EBP - 02ch]
    lrcHardwareInputLocal008b83f6:
        mov EDX, dword ptr [EBP - 028h]
    lrcHardwareInputLocal008b83f9:
        JMP hardwareFreeAny
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bebe8() {
    __asm {
    lrcHardwareInputLocal008bebe8:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bebef:
        mov ECX, dword ptr [EBP - 020h]
    lrcHardwareInputLocal008bebf2:
        add ECX, 4
    lrcHardwareInputLocal008bebf5:
        JMP hardwareDestroyTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bebfa() {
    __asm {
    lrcHardwareInputLocal008bebfa:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bec01:
        mov ECX, dword ptr [EBP - 020h]
    lrcHardwareInputLocal008bec04:
        add ECX, 014h
    lrcHardwareInputLocal008bec07:
        JMP hardwareDestroyTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bec18() {
    __asm {
    lrcHardwareInputLocal008bec18:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bec1f:
        mov ECX, dword ptr [EBP - 020h]
    lrcHardwareInputLocal008bec22:
        add ECX, 014h
    lrcHardwareInputLocal008bec25:
        JMP hardwareDestroyTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bec2a() {
    __asm {
    lrcHardwareInputLocal008bec2a:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bec31:
        mov ECX, dword ptr [EBP - 020h]
    lrcHardwareInputLocal008bec34:
        add ECX, 4
    lrcHardwareInputLocal008bec37:
        JMP hardwareDestroyTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bec70() {
    __asm {
    lrcHardwareInputLocal008bec70:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bec77:
        mov ECX, dword ptr [EBP - 02ch]
    lrcHardwareInputLocal008bec7a:
        add ECX, 080h
    lrcHardwareInputLocal008bec80:
        JMP hardwareNative00592f64
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bec85() {
    __asm {
    lrcHardwareInputLocal008bec85:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bec8c:
        mov ECX, dword ptr [EBP - 02ch]
    lrcHardwareInputLocal008bec8f:
        add ECX, 090h
    lrcHardwareInputLocal008bec95:
        JMP hardwareDestroyStringTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bec9a() {
    __asm {
    lrcHardwareInputLocal008bec9a:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008beca1:
        mov ECX, dword ptr [EBP - 034h]
    lrcHardwareInputLocal008beca4:
        JMP hardwareDestroyTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008beca9() {
    __asm {
    lrcHardwareInputLocal008beca9:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008becb0:
        mov ECX, dword ptr [EBP - 02ch]
    lrcHardwareInputLocal008becb3:
        add ECX, 054h
    lrcHardwareInputLocal008becb6:
        JMP hardwareDestroyTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008becbb() {
    __asm {
    lrcHardwareInputLocal008becbb:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008becc2:
        mov ECX, dword ptr [EBP - 02ch]
    lrcHardwareInputLocal008becc5:
        add ECX, 070h
    lrcHardwareInputLocal008becc8:
        JMP hardwareDestroyStringTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008becd8() {
    __asm {
    lrcHardwareInputLocal008becd8:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008becdf:
        mov ECX, dword ptr [EBP - 028h]
    lrcHardwareInputLocal008bece2:
        JMP hardwareDestroyTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bece7() {
    __asm {
    lrcHardwareInputLocal008bece7:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008becee:
        mov ECX, dword ptr [EBP - 030h]
    lrcHardwareInputLocal008becf1:
        add ECX, 014h
    lrcHardwareInputLocal008becf4:
        JMP hardwareDestroyString
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bed04() {
    __asm {
    lrcHardwareInputLocal008bed04:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bed0b:
        mov ECX, dword ptr [EBP - 04ch]
    lrcHardwareInputLocal008bed0e:
        JMP hardwareDestroyTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bed13() {
    __asm {
    lrcHardwareInputLocal008bed13:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bed1a:
        mov ECX, dword ptr [EBP - 02ch]
    lrcHardwareInputLocal008bed1d:
        JMP hardwareDestroyTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bed22() {
    __asm {
    lrcHardwareInputLocal008bed22:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bed29:
        mov ECX, dword ptr [EBP - 028h]
    lrcHardwareInputLocal008bed2c:
        add ECX, 070h
    lrcHardwareInputLocal008bed2f:
        JMP hardwareDestroyStringTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bed34() {
    __asm {
    lrcHardwareInputLocal008bed34:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bed3b:
        mov ECX, dword ptr [EBP - 028h]
    lrcHardwareInputLocal008bed3e:
        add ECX, 080h
    lrcHardwareInputLocal008bed44:
        JMP hardwareNative00592f64
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bed49() {
    __asm {
    lrcHardwareInputLocal008bed49:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bed50:
        mov ECX, dword ptr [EBP - 028h]
    lrcHardwareInputLocal008bed53:
        add ECX, 090h
    lrcHardwareInputLocal008bed59:
        JMP hardwareDestroyStringTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bed5e() {
    __asm {
    lrcHardwareInputLocal008bed5e:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bed65:
        mov ECX, dword ptr [EBP - 028h]
    lrcHardwareInputLocal008bed68:
        add ECX, 0a0h
    lrcHardwareInputLocal008bed6e:
        JMP hardwareDestroyString
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bed73() {
    __asm {
    lrcHardwareInputLocal008bed73:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bed7a:
        mov ECX, dword ptr [EBP - 028h]
    lrcHardwareInputLocal008bed7d:
        add ECX, 054h
    lrcHardwareInputLocal008bed80:
        JMP hardwareDestroyTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bed85() {
    __asm {
    lrcHardwareInputLocal008bed85:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bed8c:
        mov ECX, dword ptr [EBP - 03ch]
    lrcHardwareInputLocal008bed8f:
        add ECX, 014h
    lrcHardwareInputLocal008bed92:
        JMP hardwareDestroyString
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bed97() {
    __asm {
    lrcHardwareInputLocal008bed97:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bed9e:
        mov ECX, dword ptr [EBP - 044h]
    lrcHardwareInputLocal008beda1:
        JMP hardwareDestroyTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008beda6() {
    __asm {
    lrcHardwareInputLocal008beda6:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bedad:
        mov ECX, dword ptr [EBP - 034h]
    lrcHardwareInputLocal008bedb0:
        JMP hardwareDestroyTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bedc0() {
    __asm {
    lrcHardwareInputLocal008bedc0:
        ret
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bedc1() {
    __asm {
    lrcHardwareInputLocal008bedc1:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bedc8:
        mov ECX, dword ptr [EBP - 040h]
    lrcHardwareInputLocal008bedcb:
        JMP hardwareDestroyTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008beddc() {
    __asm {
    lrcHardwareInputLocal008beddc:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bede3:
        mov ECX, dword ptr [EBP - 038h]
    lrcHardwareInputLocal008bede6:
        JMP hardwareDestroyTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bedeb() {
    __asm {
    lrcHardwareInputLocal008bedeb:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bedf2:
        lea ECX, [EBP - 050h]
    lrcHardwareInputLocal008bedf5:
        JMP hardwareDestroyString
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bedfa() {
    __asm {
    lrcHardwareInputLocal008bedfa:
        ret
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bedfb() {
    __asm {
    lrcHardwareInputLocal008bedfb:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bee02:
        mov ECX, dword ptr [EBP - 058h]
    lrcHardwareInputLocal008bee05:
        JMP hardwareDestroyTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bee14() {
    __asm {
    lrcHardwareInputLocal008bee14:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bee1b:
        lea ECX, [EBP - 050h]
    lrcHardwareInputLocal008bee1e:
        JMP hardwareDestroyString
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bee23() {
    __asm {
    lrcHardwareInputLocal008bee23:
        ret
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bee24() {
    __asm {
    lrcHardwareInputLocal008bee24:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bee2b:
        mov ECX, dword ptr [EBP - 058h]
    lrcHardwareInputLocal008bee2e:
        JMP hardwareDestroyTab
    }
}
__declspec(naked) void __cdecl lrcHardwareInputAction008bee33() {
    __asm {
    lrcHardwareInputLocal008bee33:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcHardwareInputLocal008bee3a:
        mov ECX, dword ptr [EBP - 038h]
    lrcHardwareInputLocal008bee3d:
        JMP hardwareDestroyTab
    }
}
