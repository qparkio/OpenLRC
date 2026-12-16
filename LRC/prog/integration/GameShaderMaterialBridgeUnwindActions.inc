//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d01cc() {
    __asm {
    lrcShaderMaterialBridgeLocal008d01cc:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d01d3:
        mov ECX, dword ptr [EBP - 0x24]
    lrcShaderMaterialBridgeLocal008d01d6:
        JMP materialDestroyReference
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d01e8() {
    __asm {
    lrcShaderMaterialBridgeLocal008d01e8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d01ef:
        mov ECX, dword ptr [EBP - 0x34]
    lrcShaderMaterialBridgeLocal008d01f2:
        add ECX, 0xa8
    lrcShaderMaterialBridgeLocal008d01f8:
        JMP materialNative00650480
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d01fd() {
    __asm {
    lrcShaderMaterialBridgeLocal008d01fd:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d0204:
        mov ECX, dword ptr [EBP - 0x34]
    lrcShaderMaterialBridgeLocal008d0207:
        add ECX, 0xc0
    lrcShaderMaterialBridgeLocal008d020d:
        JMP materialNative0065054c
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d0212() {
    __asm {
    lrcShaderMaterialBridgeLocal008d0212:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d0219:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d021c:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d0221() {
    __asm {
    lrcShaderMaterialBridgeLocal008d0221:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d0228:
        lea ECX, [EBP - 0x28]
    lrcShaderMaterialBridgeLocal008d022b:
        JMP materialNative005a3534
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d0230() {
    __asm {
    lrcShaderMaterialBridgeLocal008d0230:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d0237:
        mov ECX, dword ptr [EBP - 0x34]
    lrcShaderMaterialBridgeLocal008d023a:
        JMP materialNative006503c0
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d023f() {
    __asm {
    lrcShaderMaterialBridgeLocal008d023f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d0246:
        mov ECX, dword ptr [EBP - 0x44]
    lrcShaderMaterialBridgeLocal008d0249:
        JMP materialDestroyReference
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d024e() {
    __asm {
    lrcShaderMaterialBridgeLocal008d024e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d0255:
        mov ECX, dword ptr [EBP - 0x3c]
    lrcShaderMaterialBridgeLocal008d0258:
        add ECX, 0x94
    lrcShaderMaterialBridgeLocal008d025e:
        JMP materialReleaseStaticStorage
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d0263() {
    __asm {
    lrcShaderMaterialBridgeLocal008d0263:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d026a:
        mov ECX, dword ptr [EBP - 0x34]
    lrcShaderMaterialBridgeLocal008d026d:
        add ECX, 0xc
    lrcShaderMaterialBridgeLocal008d0270:
        JMP materialDestroyDescription
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d0280() {
    __asm {
    lrcShaderMaterialBridgeLocal008d0280:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d0287:
        mov ECX, dword ptr [EBP - 0x20]
    lrcShaderMaterialBridgeLocal008d028a:
        JMP materialDestroyReference
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d02bc() {
    __asm {
    lrcShaderMaterialBridgeLocal008d02bc:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d02c3:
        lea ECX, [EBP - 0x28]
    lrcShaderMaterialBridgeLocal008d02c6:
        JMP materialNative005a3534
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d02cb() {
    __asm {
    lrcShaderMaterialBridgeLocal008d02cb:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d02d2:
        mov ECX, dword ptr [EBP - 0x24]
    lrcShaderMaterialBridgeLocal008d02d5:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d0300() {
    __asm {
    lrcShaderMaterialBridgeLocal008d0300:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d0307:
        cmp dword ptr [EBP - 0x24], 0
    lrcShaderMaterialBridgeLocal008d030b:
        JE lrcShaderMaterialBridgeLocal008d0316
    lrcShaderMaterialBridgeLocal008d030d:
        mov EAX, dword ptr [EBP - 0x20]
    lrcShaderMaterialBridgeLocal008d0310:
        cmp EAX, 1
    lrcShaderMaterialBridgeLocal008d0313:
        JE lrcShaderMaterialBridgeLocal008d0317
    lrcShaderMaterialBridgeLocal008d0315:
        ret 
    lrcShaderMaterialBridgeLocal008d0316:
        ret 
    lrcShaderMaterialBridgeLocal008d0317:
        lea ECX, [EBP - 0x38]
    lrcShaderMaterialBridgeLocal008d031a:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d031f() {
    __asm {
    lrcShaderMaterialBridgeLocal008d031f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d0326:
        mov ECX, dword ptr [EBP - 0x28]
    lrcShaderMaterialBridgeLocal008d0329:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d032e() {
    __asm {
    lrcShaderMaterialBridgeLocal008d032e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d0335:
        mov ECX, dword ptr [EBP - 0x40]
    lrcShaderMaterialBridgeLocal008d0338:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d043c() {
    __asm {
    lrcShaderMaterialBridgeLocal008d043c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d0443:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d0446:
        add ECX, 0xc
    lrcShaderMaterialBridgeLocal008d0449:
        JMP materialDestroyDescription
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d044e() {
    __asm {
    lrcShaderMaterialBridgeLocal008d044e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d0455:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d0458:
        JMP materialNative006503c0
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d045d() {
    __asm {
    lrcShaderMaterialBridgeLocal008d045d:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d0464:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d0467:
        add ECX, 0xc0
    lrcShaderMaterialBridgeLocal008d046d:
        JMP materialNative0065054c
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d0472() {
    __asm {
    lrcShaderMaterialBridgeLocal008d0472:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d0479:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d047c:
        add ECX, 0xa8
    lrcShaderMaterialBridgeLocal008d0482:
        JMP materialNative00650480
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d0487() {
    __asm {
    lrcShaderMaterialBridgeLocal008d0487:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d048e:
        lea ECX, [EBP - 0x30]
    lrcShaderMaterialBridgeLocal008d0491:
        JMP materialNative005a3534
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d055c() {
    __asm {
    lrcShaderMaterialBridgeLocal008d055c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d0563:
        cmp dword ptr [EBP - 0x2c], 0
    lrcShaderMaterialBridgeLocal008d0567:
        JE lrcShaderMaterialBridgeLocal008d0572
    lrcShaderMaterialBridgeLocal008d0569:
        mov EAX, dword ptr [EBP - 0x28]
    lrcShaderMaterialBridgeLocal008d056c:
        cmp EAX, 1
    lrcShaderMaterialBridgeLocal008d056f:
        JE lrcShaderMaterialBridgeLocal008d0573
    lrcShaderMaterialBridgeLocal008d0571:
        ret 
    lrcShaderMaterialBridgeLocal008d0572:
        ret 
    lrcShaderMaterialBridgeLocal008d0573:
        mov ECX, dword ptr [EBP - 0x30]
    lrcShaderMaterialBridgeLocal008d0576:
        JMP materialFreeAny
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d0588() {
    __asm {
    lrcShaderMaterialBridgeLocal008d0588:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d058f:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d0592:
        add ECX, 0xc
    lrcShaderMaterialBridgeLocal008d0595:
        JMP materialDestroyDescription
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d059a() {
    __asm {
    lrcShaderMaterialBridgeLocal008d059a:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d05a1:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d05a4:
        JMP materialNative006503c0
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d05a9() {
    __asm {
    lrcShaderMaterialBridgeLocal008d05a9:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d05b0:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d05b3:
        add ECX, 0xc0
    lrcShaderMaterialBridgeLocal008d05b9:
        JMP materialNative0065054c
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d05be() {
    __asm {
    lrcShaderMaterialBridgeLocal008d05be:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d05c5:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d05c8:
        add ECX, 0xa8
    lrcShaderMaterialBridgeLocal008d05ce:
        JMP materialNative00650480
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d05d3() {
    __asm {
    lrcShaderMaterialBridgeLocal008d05d3:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d05da:
        lea ECX, [EBP - 0x30]
    lrcShaderMaterialBridgeLocal008d05dd:
        JMP materialNative005a3534
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d05ec() {
    __asm {
    lrcShaderMaterialBridgeLocal008d05ec:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d05f3:
        lea ECX, [EBP - 0x30]
    lrcShaderMaterialBridgeLocal008d05f6:
        JMP materialNative005a3534
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d05fb() {
    __asm {
    lrcShaderMaterialBridgeLocal008d05fb:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d0602:
        cmp dword ptr [EBP - 0x38], 0
    lrcShaderMaterialBridgeLocal008d0606:
        JE lrcShaderMaterialBridgeLocal008d0611
    lrcShaderMaterialBridgeLocal008d0608:
        mov EAX, dword ptr [EBP - 0x34]
    lrcShaderMaterialBridgeLocal008d060b:
        cmp EAX, 1
    lrcShaderMaterialBridgeLocal008d060e:
        JE lrcShaderMaterialBridgeLocal008d0612
    lrcShaderMaterialBridgeLocal008d0610:
        ret 
    lrcShaderMaterialBridgeLocal008d0611:
        ret 
    lrcShaderMaterialBridgeLocal008d0612:
        mov ECX, dword ptr [EBP - 0x3c]
    lrcShaderMaterialBridgeLocal008d0615:
        JMP materialFreeAny
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1a60() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1a60:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1a67:
        mov ECX, dword ptr [EBP - 0x24]
    lrcShaderMaterialBridgeLocal008d1a6a:
        JMP materialDestroyReference
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1a7c() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1a7c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1a83:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d1a86:
        add ECX, 0x34
    lrcShaderMaterialBridgeLocal008d1a89:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1a8e() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1a8e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1a95:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d1a98:
        add ECX, 0x50
    lrcShaderMaterialBridgeLocal008d1a9b:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1aa0() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1aa0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1aa7:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d1aaa:
        add ECX, 0x60
    lrcShaderMaterialBridgeLocal008d1aad:
        JMP materialNative0065054c
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1ab2() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1ab2:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1ab9:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d1abc:
        add ECX, 0x64
    lrcShaderMaterialBridgeLocal008d1abf:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1ac4() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1ac4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1acb:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d1ace:
        add ECX, 0x74
    lrcShaderMaterialBridgeLocal008d1ad1:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1ad6() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1ad6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1add:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d1ae0:
        add ECX, 0x84
    lrcShaderMaterialBridgeLocal008d1ae6:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1aeb() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1aeb:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1af2:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d1af5:
        JMP materialNative006660a4
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1afa() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1afa:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1b01:
        mov ECX, dword ptr [EBP - 0x38]
    lrcShaderMaterialBridgeLocal008d1b04:
        JMP materialDestroyReference
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1b09() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1b09:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1b10:
        mov ECX, dword ptr [EBP - 0x30]
    lrcShaderMaterialBridgeLocal008d1b13:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1b18() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1b18:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1b1f:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d1b22:
        add ECX, 0x10
    lrcShaderMaterialBridgeLocal008d1b25:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1b2a() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1b2a:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1b31:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMaterialBridgeLocal008d1b34:
        add ECX, 0x20
    lrcShaderMaterialBridgeLocal008d1b37:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1b48() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1b48:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1b4f:
        mov ECX, dword ptr [EBP - 0x20]
    lrcShaderMaterialBridgeLocal008d1b52:
        JMP materialDestroyReference
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1b64() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1b64:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1b6b:
        mov ECX, dword ptr [EBP - 0x24]
    lrcShaderMaterialBridgeLocal008d1b6e:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1b80() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1b80:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1b87:
        mov ECX, dword ptr [EBP - 0x40]
    lrcShaderMaterialBridgeLocal008d1b8a:
        add ECX, 0x50
    lrcShaderMaterialBridgeLocal008d1b8d:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1b92() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1b92:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1b99:
        mov ECX, dword ptr [EBP - 0x40]
    lrcShaderMaterialBridgeLocal008d1b9c:
        add ECX, 0x60
    lrcShaderMaterialBridgeLocal008d1b9f:
        JMP materialNative0065054c
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1ba4() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1ba4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1bab:
        mov ECX, dword ptr [EBP - 0x40]
    lrcShaderMaterialBridgeLocal008d1bae:
        add ECX, 0x64
    lrcShaderMaterialBridgeLocal008d1bb1:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1bb6() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1bb6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1bbd:
        mov ECX, dword ptr [EBP - 0x50]
    lrcShaderMaterialBridgeLocal008d1bc0:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1bc5() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1bc5:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1bcc:
        mov ECX, dword ptr [EBP - 0x40]
    lrcShaderMaterialBridgeLocal008d1bcf:
        add ECX, 0x74
    lrcShaderMaterialBridgeLocal008d1bd2:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1bd7() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1bd7:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1bde:
        mov ECX, dword ptr [EBP - 0x40]
    lrcShaderMaterialBridgeLocal008d1be1:
        add ECX, 0x84
    lrcShaderMaterialBridgeLocal008d1be7:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1bec() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1bec:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1bf3:
        mov ECX, dword ptr [EBP - 0x40]
    lrcShaderMaterialBridgeLocal008d1bf6:
        JMP materialNative006660a4
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1bfb() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1bfb:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1c02:
        mov ECX, dword ptr [EBP - 0x40]
    lrcShaderMaterialBridgeLocal008d1c05:
        add ECX, 0x10
    lrcShaderMaterialBridgeLocal008d1c08:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1c0d() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1c0d:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1c14:
        mov ECX, dword ptr [EBP - 0x40]
    lrcShaderMaterialBridgeLocal008d1c17:
        add ECX, 0x20
    lrcShaderMaterialBridgeLocal008d1c1a:
        JMP materialReleaseString
    }
}
__declspec(naked) void __cdecl lrcShaderMaterialBridgeAction008d1c1f() {
    __asm {
    lrcShaderMaterialBridgeLocal008d1c1f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMaterialBridgeLocal008d1c26:
        mov ECX, dword ptr [EBP - 0x40]
    lrcShaderMaterialBridgeLocal008d1c29:
        add ECX, 0x34
    lrcShaderMaterialBridgeLocal008d1c2c:
        JMP materialReleaseString
    }
}
