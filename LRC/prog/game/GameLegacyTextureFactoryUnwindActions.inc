//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dcfa8() {
    __asm {
    lrcLegacyTextureFactoryLocal008dcfa8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dcfaf:
        mov ECX, dword ptr [EBP - 0xa0]
    lrcLegacyTextureFactoryLocal008dcfb5:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dcfba() {
    __asm {
    lrcLegacyTextureFactoryLocal008dcfba:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dcfc1:
        cmp dword ptr [EBP - 0x9c], 0
    lrcLegacyTextureFactoryLocal008dcfc8:
        JNE lrcLegacyTextureFactoryLocal008dcfcb
    lrcLegacyTextureFactoryLocal008dcfca:
        ret 
    lrcLegacyTextureFactoryLocal008dcfcb:
        lea ECX, [EBP - 0x98]
    lrcLegacyTextureFactoryLocal008dcfd1:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dcfd6() {
    __asm {
    lrcLegacyTextureFactoryLocal008dcfd6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dcfdd:
        mov ECX, dword ptr [EBP - 0xc0]
    lrcLegacyTextureFactoryLocal008dcfe3:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dcfe8() {
    __asm {
    lrcLegacyTextureFactoryLocal008dcfe8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dcfef:
        mov ECX, dword ptr [EBP - 0xc8]
    lrcLegacyTextureFactoryLocal008dcff5:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dcffa() {
    __asm {
    lrcLegacyTextureFactoryLocal008dcffa:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd001:
        mov ECX, dword ptr [EBP - 0x1b8]
    lrcLegacyTextureFactoryLocal008dd007:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd00c() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd00c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd013:
        mov ECX, dword ptr [EBP - 0x1c0]
    lrcLegacyTextureFactoryLocal008dd019:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd01e() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd01e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd025:
        mov ECX, dword ptr [EBP - 0x108]
    lrcLegacyTextureFactoryLocal008dd02b:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd030() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd030:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd037:
        mov ECX, dword ptr [EBP - 0x110]
    lrcLegacyTextureFactoryLocal008dd03d:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd042() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd042:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd049:
        mov ECX, dword ptr [EBP - 0x118]
    lrcLegacyTextureFactoryLocal008dd04f:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd054() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd054:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd05b:
        mov ECX, dword ptr [EBP - 0xb0]
    lrcLegacyTextureFactoryLocal008dd061:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd066() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd066:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd06d:
        mov ECX, dword ptr [EBP - 0x1d0]
    lrcLegacyTextureFactoryLocal008dd073:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd078() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd078:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd07f:
        mov ECX, dword ptr [EBP - 0xb8]
    lrcLegacyTextureFactoryLocal008dd085:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd08a() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd08a:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd091:
        cmp dword ptr [EBP - 0x3c], 0
    lrcLegacyTextureFactoryLocal008dd095:
        JNE lrcLegacyTextureFactoryLocal008dd098
    lrcLegacyTextureFactoryLocal008dd097:
        ret 
    lrcLegacyTextureFactoryLocal008dd098:
        lea ECX, [EBP - 0x68]
    lrcLegacyTextureFactoryLocal008dd09b:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd0a0() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd0a0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd0a7:
        mov ECX, dword ptr [EBP - 0x1e0]
    lrcLegacyTextureFactoryLocal008dd0ad:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd0b2() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd0b2:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd0b9:
        cmp dword ptr [EBP - 0x1b4], 0
    lrcLegacyTextureFactoryLocal008dd0c0:
        JNE lrcLegacyTextureFactoryLocal008dd0c3
    lrcLegacyTextureFactoryLocal008dd0c2:
        ret 
    lrcLegacyTextureFactoryLocal008dd0c3:
        lea ECX, [EBP - 0x17c]
    lrcLegacyTextureFactoryLocal008dd0c9:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd0ce() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd0ce:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd0d5:
        mov ECX, dword ptr [EBP - 0x1d8]
    lrcLegacyTextureFactoryLocal008dd0db:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd0e0() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd0e0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd0e7:
        mov ECX, dword ptr [EBP - 0x120]
    lrcLegacyTextureFactoryLocal008dd0ed:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd0f2() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd0f2:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd0f9:
        mov ECX, dword ptr [EBP - 0x40]
    lrcLegacyTextureFactoryLocal008dd0fc:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd101() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd101:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd108:
        mov ECX, dword ptr [EBP - 0xf8]
    lrcLegacyTextureFactoryLocal008dd10e:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd113() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd113:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd11a:
        mov ECX, dword ptr [EBP - 0x58]
    lrcLegacyTextureFactoryLocal008dd11d:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd122() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd122:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd129:
        mov ECX, dword ptr [EBP - 0x1f0]
    lrcLegacyTextureFactoryLocal008dd12f:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd134() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd134:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd13b:
        mov ECX, dword ptr [EBP - 0x1e8]
    lrcLegacyTextureFactoryLocal008dd141:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd146() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd146:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd14d:
        mov ECX, dword ptr [EBP - 0x70]
    lrcLegacyTextureFactoryLocal008dd150:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd155() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd155:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd15c:
        mov ECX, dword ptr [EBP - 0x1f8]
    lrcLegacyTextureFactoryLocal008dd162:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd167() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd167:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd16e:
        mov ECX, dword ptr [EBP - 0x200]
    lrcLegacyTextureFactoryLocal008dd174:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd179() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd179:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd180:
        lea ECX, [EBP - 0x54]
    lrcLegacyTextureFactoryLocal008dd183:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd188() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd188:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd18f:
        mov ECX, dword ptr [EBP - 0xf0]
    lrcLegacyTextureFactoryLocal008dd195:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd19a() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd19a:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd1a1:
        cmp dword ptr [EBP - 0x88], 0
    lrcLegacyTextureFactoryLocal008dd1a8:
        JNE lrcLegacyTextureFactoryLocal008dd1ab
    lrcLegacyTextureFactoryLocal008dd1aa:
        ret 
    lrcLegacyTextureFactoryLocal008dd1ab:
        lea ECX, [EBP - 0xdc]
    lrcLegacyTextureFactoryLocal008dd1b1:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd1b6() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd1b6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd1bd:
        mov ECX, dword ptr [EBP - 0x128]
    lrcLegacyTextureFactoryLocal008dd1c3:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd1c8() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd1c8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd1cf:
        cmp dword ptr [EBP - 0xe0], 0
    lrcLegacyTextureFactoryLocal008dd1d6:
        JNE lrcLegacyTextureFactoryLocal008dd1d9
    lrcLegacyTextureFactoryLocal008dd1d8:
        ret 
    lrcLegacyTextureFactoryLocal008dd1d9:
        lea ECX, [EBP - 0x14c]
    lrcLegacyTextureFactoryLocal008dd1df:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd1e4() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd1e4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd1eb:
        mov ECX, dword ptr [EBP - 0x130]
    lrcLegacyTextureFactoryLocal008dd1f1:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd1f6() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd1f6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd1fd:
        cmp dword ptr [EBP - 0xe4], 0
    lrcLegacyTextureFactoryLocal008dd204:
        JNE lrcLegacyTextureFactoryLocal008dd207
    lrcLegacyTextureFactoryLocal008dd206:
        ret 
    lrcLegacyTextureFactoryLocal008dd207:
        lea ECX, [EBP - 0x15c]
    lrcLegacyTextureFactoryLocal008dd20d:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd212() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd212:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd219:
        mov ECX, dword ptr [EBP - 0x138]
    lrcLegacyTextureFactoryLocal008dd21f:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd224() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd224:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd22b:
        cmp dword ptr [EBP - 0xe8], 0
    lrcLegacyTextureFactoryLocal008dd232:
        JNE lrcLegacyTextureFactoryLocal008dd235
    lrcLegacyTextureFactoryLocal008dd234:
        ret 
    lrcLegacyTextureFactoryLocal008dd235:
        lea ECX, [EBP - 0x16c]
    lrcLegacyTextureFactoryLocal008dd23b:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd240() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd240:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd247:
        mov ECX, dword ptr [EBP - 0x100]
    lrcLegacyTextureFactoryLocal008dd24d:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd252() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd252:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd259:
        mov ECX, dword ptr [EBP - 0x1c8]
    lrcLegacyTextureFactoryLocal008dd25f:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd264() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd264:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd26b:
        mov ECX, dword ptr [EBP - 0xa8]
    lrcLegacyTextureFactoryLocal008dd271:
        JMP textureUnwindRawTable
    }
}
__declspec(naked) void __cdecl lrcLegacyTextureFactoryAction008dd276() {
    __asm {
    lrcLegacyTextureFactoryLocal008dd276:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcLegacyTextureFactoryLocal008dd27d:
        cmp dword ptr [EBP - 0x74], 0
    lrcLegacyTextureFactoryLocal008dd281:
        JNE lrcLegacyTextureFactoryLocal008dd284
    lrcLegacyTextureFactoryLocal008dd283:
        ret 
    lrcLegacyTextureFactoryLocal008dd284:
        lea ECX, [EBP - 0x84]
    lrcLegacyTextureFactoryLocal008dd28a:
        JMP textureUnwindRawTable
    }
}
