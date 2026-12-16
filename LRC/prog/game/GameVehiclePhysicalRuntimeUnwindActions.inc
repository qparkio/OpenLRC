//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a61ec() {
    __asm {
    lrcPhysicalRuntimeLocal008a61ec:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a61f3:
        lea ECX, [EBP - 0x120]
    lrcPhysicalRuntimeLocal008a61f9:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a96c8() {
    __asm {
    lrcPhysicalRuntimeLocal008a96c8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a96cf:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPhysicalRuntimeLocal008a96d2:
        add ECX, 0x98
    lrcPhysicalRuntimeLocal008a96d8:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a96dd() {
    __asm {
    lrcPhysicalRuntimeLocal008a96dd:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a96e4:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPhysicalRuntimeLocal008a96e7:
        add ECX, 0x10
    lrcPhysicalRuntimeLocal008a96ea:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a96ef() {
    __asm {
    lrcPhysicalRuntimeLocal008a96ef:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a96f6:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPhysicalRuntimeLocal008a96f9:
        add ECX, 0x38
    lrcPhysicalRuntimeLocal008a96fc:
        JMP Native005505b4
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a9701() {
    __asm {
    lrcPhysicalRuntimeLocal008a9701:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a9708:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPhysicalRuntimeLocal008a970b:
        add ECX, 0x48
    lrcPhysicalRuntimeLocal008a970e:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a97c8() {
    __asm {
    lrcPhysicalRuntimeLocal008a97c8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a97cf:
        cmp dword ptr [EBP - 0x2c], 0
    lrcPhysicalRuntimeLocal008a97d3:
        JE lrcPhysicalRuntimeLocal008a97de
    lrcPhysicalRuntimeLocal008a97d5:
        mov EAX, dword ptr [EBP - 0x28]
    lrcPhysicalRuntimeLocal008a97d8:
        cmp EAX, 1
    lrcPhysicalRuntimeLocal008a97db:
        JE lrcPhysicalRuntimeLocal008a97df
    lrcPhysicalRuntimeLocal008a97dd:
        ret 
    lrcPhysicalRuntimeLocal008a97de:
        ret 
    lrcPhysicalRuntimeLocal008a97df:
        push dword ptr [EBP - 0x30]
    lrcPhysicalRuntimeLocal008a97e2:
        CALL physicalRuntimeDependency00401000
    lrcPhysicalRuntimeLocal008a97e7:
        pop ECX
    lrcPhysicalRuntimeLocal008a97e8:
        JMP lrcPhysicalRuntimeLocal008a97dd
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a97f4() {
    __asm {
    lrcPhysicalRuntimeLocal008a97f4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a97fb:
        lea ECX, [EBP - 0xc0]
    lrcPhysicalRuntimeLocal008a9801:
        JMP physicalRuntimeDependency007a19bc
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a9848() {
    __asm {
    lrcPhysicalRuntimeLocal008a9848:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a984f:
        lea ECX, [EBP - 0x6c]
    lrcPhysicalRuntimeLocal008a9852:
        JMP physicalRuntimeDependency00797dc0
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a9864() {
    __asm {
    lrcPhysicalRuntimeLocal008a9864:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a986b:
        lea ECX, [EBP - 0x10c]
    lrcPhysicalRuntimeLocal008a9871:
        JMP physicalRuntimeDependency00680464
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a9a48() {
    __asm {
    lrcPhysicalRuntimeLocal008a9a48:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a9a4f:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPhysicalRuntimeLocal008a9a52:
        JMP Native0046a4ec
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a9a57() {
    __asm {
    lrcPhysicalRuntimeLocal008a9a57:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a9a5e:
        mov ECX, dword ptr [EBP - 0x24]
    lrcPhysicalRuntimeLocal008a9a61:
        add ECX, 8
    lrcPhysicalRuntimeLocal008a9a64:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a9a74() {
    __asm {
    lrcPhysicalRuntimeLocal008a9a74:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a9a7b:
        mov ECX, dword ptr [EBP - 0x20]
    lrcPhysicalRuntimeLocal008a9a7e:
        JMP Native0046a4ec
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a9a90() {
    __asm {
    lrcPhysicalRuntimeLocal008a9a90:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a9a97:
        mov ECX, dword ptr [EBP - 0x20]
    lrcPhysicalRuntimeLocal008a9a9a:
        add ECX, 8
    lrcPhysicalRuntimeLocal008a9a9d:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a9aa2() {
    __asm {
    lrcPhysicalRuntimeLocal008a9aa2:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a9aa9:
        mov ECX, dword ptr [EBP - 0x20]
    lrcPhysicalRuntimeLocal008a9aac:
        JMP Native0046a4ec
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a9f48() {
    __asm {
    lrcPhysicalRuntimeLocal008a9f48:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a9f4f:
        mov ECX, dword ptr [EBP - 0x74]
    lrcPhysicalRuntimeLocal008a9f52:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a9f57() {
    __asm {
    lrcPhysicalRuntimeLocal008a9f57:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a9f5e:
        mov ECX, dword ptr [EBP - 0x6c]
    lrcPhysicalRuntimeLocal008a9f61:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a9f66() {
    __asm {
    lrcPhysicalRuntimeLocal008a9f66:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a9f6d:
        lea ECX, [EBP - 0x68]
    lrcPhysicalRuntimeLocal008a9f70:
        JMP physicalRuntimeDependency00402470
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a9f80() {
    __asm {
    lrcPhysicalRuntimeLocal008a9f80:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a9f87:
        cmp dword ptr [EBP - 0x2c], 0
    lrcPhysicalRuntimeLocal008a9f8b:
        JE lrcPhysicalRuntimeLocal008a9f96
    lrcPhysicalRuntimeLocal008a9f8d:
        mov EAX, dword ptr [EBP - 0x28]
    lrcPhysicalRuntimeLocal008a9f90:
        cmp EAX, 1
    lrcPhysicalRuntimeLocal008a9f93:
        JE lrcPhysicalRuntimeLocal008a9f97
    lrcPhysicalRuntimeLocal008a9f95:
        ret 
    lrcPhysicalRuntimeLocal008a9f96:
        ret 
    lrcPhysicalRuntimeLocal008a9f97:
        mov ECX, dword ptr [EBP - 0x30]
    lrcPhysicalRuntimeLocal008a9f9a:
        JMP physicalRuntimeDependency00703408
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a9fac() {
    __asm {
    lrcPhysicalRuntimeLocal008a9fac:
        ret 
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a9fb8() {
    __asm {
    lrcPhysicalRuntimeLocal008a9fb8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a9fbf:
        lea ECX, [EBP - 0x208]
    lrcPhysicalRuntimeLocal008a9fc5:
        JMP physicalRuntimeDependency00797dc0
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008a9fd4() {
    __asm {
    lrcPhysicalRuntimeLocal008a9fd4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008a9fdb:
        lea ECX, [EBP - 0x64]
    lrcPhysicalRuntimeLocal008a9fde:
        JMP physicalRuntimeDependency00797dc0
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008aa0c4() {
    __asm {
    lrcPhysicalRuntimeLocal008aa0c4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008aa0cb:
        lea ECX, [EBP - 0xc4]
    lrcPhysicalRuntimeLocal008aa0d1:
        JMP physicalRuntimeDependency00402470
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008aa0d6() {
    __asm {
    lrcPhysicalRuntimeLocal008aa0d6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008aa0dd:
        mov ECX, dword ptr [EBP - 0x4c]
    lrcPhysicalRuntimeLocal008aa0e0:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008aa0e5() {
    __asm {
    lrcPhysicalRuntimeLocal008aa0e5:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008aa0ec:
        cmp dword ptr [EBP - 0x38], 0
    lrcPhysicalRuntimeLocal008aa0f0:
        JNE lrcPhysicalRuntimeLocal008aa0f3
    lrcPhysicalRuntimeLocal008aa0f2:
        ret 
    lrcPhysicalRuntimeLocal008aa0f3:
        mov ECX, dword ptr [EBP - 0x94]
    lrcPhysicalRuntimeLocal008aa0f9:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008aa0fe() {
    __asm {
    lrcPhysicalRuntimeLocal008aa0fe:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008aa105:
        lea ECX, [EBP - 0xd4]
    lrcPhysicalRuntimeLocal008aa10b:
        JMP physicalRuntimeDependency00402470
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008aa110() {
    __asm {
    lrcPhysicalRuntimeLocal008aa110:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008aa117:
        mov ECX, dword ptr [EBP - 0x54]
    lrcPhysicalRuntimeLocal008aa11a:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008aa11f() {
    __asm {
    lrcPhysicalRuntimeLocal008aa11f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008aa126:
        mov ECX, dword ptr [EBP - 0x44]
    lrcPhysicalRuntimeLocal008aa129:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008aa12e() {
    __asm {
    lrcPhysicalRuntimeLocal008aa12e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008aa135:
        cmp dword ptr [EBP - 0x2c], 0
    lrcPhysicalRuntimeLocal008aa139:
        JNE lrcPhysicalRuntimeLocal008aa13c
    lrcPhysicalRuntimeLocal008aa13b:
        ret 
    lrcPhysicalRuntimeLocal008aa13c:
        mov ECX, dword ptr [EBP - 0x64]
    lrcPhysicalRuntimeLocal008aa13f:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008aa144() {
    __asm {
    lrcPhysicalRuntimeLocal008aa144:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008aa14b:
        lea ECX, [EBP - 0xa4]
    lrcPhysicalRuntimeLocal008aa151:
        JMP physicalRuntimeDependency00402470
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008aa156() {
    __asm {
    lrcPhysicalRuntimeLocal008aa156:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008aa15d:
        mov ECX, dword ptr [EBP - 0x3c]
    lrcPhysicalRuntimeLocal008aa160:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008aa165() {
    __asm {
    lrcPhysicalRuntimeLocal008aa165:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008aa16c:
        cmp dword ptr [EBP - 0x30], 0
    lrcPhysicalRuntimeLocal008aa170:
        JNE lrcPhysicalRuntimeLocal008aa173
    lrcPhysicalRuntimeLocal008aa172:
        ret 
    lrcPhysicalRuntimeLocal008aa173:
        mov ECX, dword ptr [EBP - 0x74]
    lrcPhysicalRuntimeLocal008aa176:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008aa17b() {
    __asm {
    lrcPhysicalRuntimeLocal008aa17b:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008aa182:
        cmp dword ptr [EBP - 0x34], 0
    lrcPhysicalRuntimeLocal008aa186:
        JNE lrcPhysicalRuntimeLocal008aa189
    lrcPhysicalRuntimeLocal008aa188:
        ret 
    lrcPhysicalRuntimeLocal008aa189:
        mov ECX, dword ptr [EBP - 0x84]
    lrcPhysicalRuntimeLocal008aa18f:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008aa194() {
    __asm {
    lrcPhysicalRuntimeLocal008aa194:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008aa19b:
        lea ECX, [EBP - 0xb4]
    lrcPhysicalRuntimeLocal008aa1a1:
        JMP physicalRuntimeDependency00402470
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008abd44() {
    __asm {
    lrcPhysicalRuntimeLocal008abd44:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008abd4b:
        lea ECX, [EBP - 0xb4]
    lrcPhysicalRuntimeLocal008abd51:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008abd56() {
    __asm {
    lrcPhysicalRuntimeLocal008abd56:
        ret 
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008abd57() {
    __asm {
    lrcPhysicalRuntimeLocal008abd57:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008abd5e:
        lea ECX, [EBP - 0x1b0]
    lrcPhysicalRuntimeLocal008abd64:
        JMP physicalRuntimeDependency0044301c
    }
}
__declspec(naked) void __cdecl lrcPhysicalRuntimeAction008d9c78() {
    __asm {
    lrcPhysicalRuntimeLocal008d9c78:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcPhysicalRuntimeLocal008d9c7f:
        mov ECX, dword ptr [EBP - 0x20]
    lrcPhysicalRuntimeLocal008d9c82:
        JMP physicalRuntimeDependency0044301c
    }
}
