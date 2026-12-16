//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcVertexDataAction008cf714() {
    __asm {
    lrcVertexDataLocal008cf714:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVertexDataLocal008cf71b:
        mov ECX, dword ptr [EBP - 0x20]
    lrcVertexDataLocal008cf71e:
        add ECX, 0xc
    lrcVertexDataLocal008cf721:
        JMP vertexReleaseTable
    }
}
__declspec(naked) void __cdecl lrcVertexDataAction008cf726() {
    __asm {
    lrcVertexDataLocal008cf726:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVertexDataLocal008cf72d:
        mov ECX, dword ptr [EBP - 0x20]
    lrcVertexDataLocal008cf730:
        add ECX, 0x1c
    lrcVertexDataLocal008cf733:
        JMP vertexReleaseTable
    }
}
__declspec(naked) void __cdecl lrcVertexDataAction008cf738() {
    __asm {
    lrcVertexDataLocal008cf738:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVertexDataLocal008cf73f:
        mov ECX, dword ptr [EBP - 0x20]
    lrcVertexDataLocal008cf742:
        add ECX, 0x2c
    lrcVertexDataLocal008cf745:
        JMP vertexReleaseTable
    }
}
__declspec(naked) void __cdecl lrcVertexDataAction008cf74a() {
    __asm {
    lrcVertexDataLocal008cf74a:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVertexDataLocal008cf751:
        mov ECX, dword ptr [EBP - 0x20]
    lrcVertexDataLocal008cf754:
        add ECX, 0x48
    lrcVertexDataLocal008cf757:
        JMP vertexReleaseTable
    }
}
__declspec(naked) void __cdecl lrcVertexDataAction008cf75c() {
    __asm {
    lrcVertexDataLocal008cf75c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVertexDataLocal008cf763:
        mov ECX, dword ptr [EBP - 0x20]
    lrcVertexDataLocal008cf766:
        JMP vertexDestroyReference
    }
}
__declspec(naked) void __cdecl lrcVertexDataAction008cf778() {
    __asm {
    lrcVertexDataLocal008cf778:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVertexDataLocal008cf77f:
        mov ECX, dword ptr [EBP - 0x20]
    lrcVertexDataLocal008cf782:
        JMP vertexDestroyReference
    }
}
__declspec(naked) void __cdecl lrcVertexDataAction008cf794() {
    __asm {
    lrcVertexDataLocal008cf794:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVertexDataLocal008cf79b:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcVertexDataLocal008cf79e:
        add ECX, 0x48
    lrcVertexDataLocal008cf7a1:
        JMP vertexReleaseTable
    }
}
__declspec(naked) void __cdecl lrcVertexDataAction008cf7a6() {
    __asm {
    lrcVertexDataLocal008cf7a6:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVertexDataLocal008cf7ad:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcVertexDataLocal008cf7b0:
        JMP vertexDestroyReference
    }
}
__declspec(naked) void __cdecl lrcVertexDataAction008cf7b5() {
    __asm {
    lrcVertexDataLocal008cf7b5:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVertexDataLocal008cf7bc:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcVertexDataLocal008cf7bf:
        add ECX, 0x2c
    lrcVertexDataLocal008cf7c2:
        JMP vertexReleaseTable
    }
}
__declspec(naked) void __cdecl lrcVertexDataAction008cf7c7() {
    __asm {
    lrcVertexDataLocal008cf7c7:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVertexDataLocal008cf7ce:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcVertexDataLocal008cf7d1:
        add ECX, 0xc
    lrcVertexDataLocal008cf7d4:
        JMP vertexReleaseTable
    }
}
__declspec(naked) void __cdecl lrcVertexDataAction008cf7d9() {
    __asm {
    lrcVertexDataLocal008cf7d9:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcVertexDataLocal008cf7e0:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcVertexDataLocal008cf7e3:
        add ECX, 0x1c
    lrcVertexDataLocal008cf7e6:
        JMP vertexReleaseTable
    }
}
