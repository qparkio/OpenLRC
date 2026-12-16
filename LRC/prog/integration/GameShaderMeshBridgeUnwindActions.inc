//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcShaderMeshAction008cf7f8() {
    __asm {
    lrcShaderMeshLocal008cf7f8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf7ff:
        mov ECX, dword ptr [EBP - 0x28]
    lrcShaderMeshLocal008cf802:
        add ECX, 8
    lrcShaderMeshLocal008cf805:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf80a() {
    __asm {
    lrcShaderMeshLocal008cf80a:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf811:
        mov ECX, dword ptr [EBP - 0x28]
    lrcShaderMeshLocal008cf814:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf824() {
    __asm {
    lrcShaderMeshLocal008cf824:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf82b:
        mov ECX, dword ptr [EBP - 0x28]
    lrcShaderMeshLocal008cf82e:
        add ECX, 0x10
    lrcShaderMeshLocal008cf831:
        JMP meshNative00647da0
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf836() {
    __asm {
    lrcShaderMeshLocal008cf836:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf83d:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMeshLocal008cf840:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf845() {
    __asm {
    lrcShaderMeshLocal008cf845:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf84c:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMeshLocal008cf84f:
        add ECX, 8
    lrcShaderMeshLocal008cf852:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf857() {
    __asm {
    lrcShaderMeshLocal008cf857:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf85e:
        mov ECX, dword ptr [EBP - 0x28]
    lrcShaderMeshLocal008cf861:
        JMP meshNative00647da0
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf866() {
    __asm {
    lrcShaderMeshLocal008cf866:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf86d:
        mov ECX, dword ptr [EBP - 0x34]
    lrcShaderMeshLocal008cf870:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf875() {
    __asm {
    lrcShaderMeshLocal008cf875:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf87c:
        mov ECX, dword ptr [EBP - 0x34]
    lrcShaderMeshLocal008cf87f:
        add ECX, 8
    lrcShaderMeshLocal008cf882:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf894() {
    __asm {
    lrcShaderMeshLocal008cf894:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf89b:
        mov ECX, dword ptr [EBP - 0xa0]
    lrcShaderMeshLocal008cf8a1:
        add ECX, 0x14
    lrcShaderMeshLocal008cf8a4:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf8a9() {
    __asm {
    lrcShaderMeshLocal008cf8a9:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf8b0:
        cmp dword ptr [EBP - 0xd0], 0
    lrcShaderMeshLocal008cf8b7:
        JNE lrcShaderMeshLocal008cf8ba
    lrcShaderMeshLocal008cf8b9:
        ret 
    lrcShaderMeshLocal008cf8ba:
        lea ECX, [EBP - 0xcc]
    lrcShaderMeshLocal008cf8c0:
        JMP meshNative0064a754
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf8c5() {
    __asm {
    lrcShaderMeshLocal008cf8c5:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf8cc:
        mov ECX, dword ptr [EBP - 0xe8]
    lrcShaderMeshLocal008cf8d2:
        add ECX, 4
    lrcShaderMeshLocal008cf8d5:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf8da() {
    __asm {
    lrcShaderMeshLocal008cf8da:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf8e1:
        mov ECX, dword ptr [EBP - 0xf8]
    lrcShaderMeshLocal008cf8e7:
        add ECX, 0x48
    lrcShaderMeshLocal008cf8ea:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf8ef() {
    __asm {
    lrcShaderMeshLocal008cf8ef:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf8f6:
        lea ECX, [EBP - 0x54]
    lrcShaderMeshLocal008cf8f9:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf8fe() {
    __asm {
    lrcShaderMeshLocal008cf8fe:
        ret 
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf8ff() {
    __asm {
    lrcShaderMeshLocal008cf8ff:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf906:
        mov ECX, dword ptr [EBP - 0x70]
    lrcShaderMeshLocal008cf909:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf90e() {
    __asm {
    lrcShaderMeshLocal008cf90e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf915:
        lea ECX, [EBP - 0x58]
    lrcShaderMeshLocal008cf918:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf91d() {
    __asm {
    lrcShaderMeshLocal008cf91d:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf924:
        mov ECX, dword ptr [EBP - 0xf8]
    lrcShaderMeshLocal008cf92a:
        add ECX, 0x1c
    lrcShaderMeshLocal008cf92d:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf932() {
    __asm {
    lrcShaderMeshLocal008cf932:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf939:
        mov ECX, dword ptr [EBP - 0xf8]
    lrcShaderMeshLocal008cf93f:
        JMP meshDestroyReference
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf944() {
    __asm {
    lrcShaderMeshLocal008cf944:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf94b:
        mov ECX, dword ptr [EBP - 0xf8]
    lrcShaderMeshLocal008cf951:
        add ECX, 0xc
    lrcShaderMeshLocal008cf954:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf959() {
    __asm {
    lrcShaderMeshLocal008cf959:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf960:
        lea ECX, [EBP - 0x11c]
    lrcShaderMeshLocal008cf966:
        JMP meshNative0064a7d4
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf96b() {
    __asm {
    lrcShaderMeshLocal008cf96b:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf972:
        mov ECX, dword ptr [EBP - 0x120]
    lrcShaderMeshLocal008cf978:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf97d() {
    __asm {
    lrcShaderMeshLocal008cf97d:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf984:
        mov ECX, dword ptr [EBP - 0x120]
    lrcShaderMeshLocal008cf98a:
        add ECX, 0x10
    lrcShaderMeshLocal008cf98d:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf992() {
    __asm {
    lrcShaderMeshLocal008cf992:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf999:
        mov ECX, dword ptr [EBP - 0x128]
    lrcShaderMeshLocal008cf99f:
        add ECX, 0x14
    lrcShaderMeshLocal008cf9a2:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf9a7() {
    __asm {
    lrcShaderMeshLocal008cf9a7:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf9ae:
        lea ECX, [EBP - 0x94]
    lrcShaderMeshLocal008cf9b4:
        JMP meshNative0064a754
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf9b9() {
    __asm {
    lrcShaderMeshLocal008cf9b9:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf9c0:
        lea ECX, [EBP - 0xe0]
    lrcShaderMeshLocal008cf9c6:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf9cb() {
    __asm {
    lrcShaderMeshLocal008cf9cb:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf9d2:
        lea ECX, [EBP - 0x68]
    lrcShaderMeshLocal008cf9d5:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf9da() {
    __asm {
    lrcShaderMeshLocal008cf9da:
        ret 
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf9db() {
    __asm {
    lrcShaderMeshLocal008cf9db:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf9e2:
        mov ECX, dword ptr [EBP - 0x98]
    lrcShaderMeshLocal008cf9e8:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cf9ed() {
    __asm {
    lrcShaderMeshLocal008cf9ed:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cf9f4:
        mov ECX, dword ptr [EBP - 0x128]
    lrcShaderMeshLocal008cf9fa:
        add ECX, 4
    lrcShaderMeshLocal008cf9fd:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfa02() {
    __asm {
    lrcShaderMeshLocal008cfa02:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfa09:
        mov ECX, dword ptr [EBP - 0xa8]
    lrcShaderMeshLocal008cfa0f:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfa14() {
    __asm {
    lrcShaderMeshLocal008cfa14:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfa1b:
        mov ECX, dword ptr [EBP - 0xf8]
    lrcShaderMeshLocal008cfa21:
        add ECX, 0x2c
    lrcShaderMeshLocal008cfa24:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfa29() {
    __asm {
    lrcShaderMeshLocal008cfa29:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfa30:
        mov ECX, dword ptr [EBP - 0xe8]
    lrcShaderMeshLocal008cfa36:
        add ECX, 0x14
    lrcShaderMeshLocal008cfa39:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfa3e() {
    __asm {
    lrcShaderMeshLocal008cfa3e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfa45:
        mov ECX, dword ptr [EBP - 0xa0]
    lrcShaderMeshLocal008cfa4b:
        add ECX, 4
    lrcShaderMeshLocal008cfa4e:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfa60() {
    __asm {
    lrcShaderMeshLocal008cfa60:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfa67:
        lea ECX, [EBP - 0x9c]
    lrcShaderMeshLocal008cfa6d:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfa72() {
    __asm {
    lrcShaderMeshLocal008cfa72:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfa79:
        lea ECX, [EBP - 0xf4]
    lrcShaderMeshLocal008cfa7f:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfa90() {
    __asm {
    lrcShaderMeshLocal008cfa90:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfa97:
        mov ECX, dword ptr [EBP - 0x20]
    lrcShaderMeshLocal008cfa9a:
        add ECX, 0x14
    lrcShaderMeshLocal008cfa9d:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfaa2() {
    __asm {
    lrcShaderMeshLocal008cfaa2:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfaa9:
        mov ECX, dword ptr [EBP - 0x20]
    lrcShaderMeshLocal008cfaac:
        add ECX, 4
    lrcShaderMeshLocal008cfaaf:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfac0() {
    __asm {
    lrcShaderMeshLocal008cfac0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfac7:
        mov ECX, dword ptr [EBP - 0x20]
    lrcShaderMeshLocal008cfaca:
        add ECX, 0x10
    lrcShaderMeshLocal008cfacd:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfad2() {
    __asm {
    lrcShaderMeshLocal008cfad2:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfad9:
        mov ECX, dword ptr [EBP - 0x20]
    lrcShaderMeshLocal008cfadc:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfcec() {
    __asm {
    lrcShaderMeshLocal008cfcec:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfcf3:
        mov ECX, dword ptr [EBP - 0x28]
    lrcShaderMeshLocal008cfcf6:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfcfb() {
    __asm {
    lrcShaderMeshLocal008cfcfb:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfd02:
        mov ECX, dword ptr [EBP - 0x28]
    lrcShaderMeshLocal008cfd05:
        add ECX, 4
    lrcShaderMeshLocal008cfd08:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfd0d() {
    __asm {
    lrcShaderMeshLocal008cfd0d:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfd14:
        mov ECX, dword ptr [EBP - 0x28]
    lrcShaderMeshLocal008cfd17:
        add ECX, 8
    lrcShaderMeshLocal008cfd1a:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfd2c() {
    __asm {
    lrcShaderMeshLocal008cfd2c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfd33:
        mov ECX, dword ptr [EBP - 0x34]
    lrcShaderMeshLocal008cfd36:
        add ECX, 4
    lrcShaderMeshLocal008cfd39:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfd3e() {
    __asm {
    lrcShaderMeshLocal008cfd3e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfd45:
        mov ECX, dword ptr [EBP - 0x28]
    lrcShaderMeshLocal008cfd48:
        add ECX, 0x10
    lrcShaderMeshLocal008cfd4b:
        JMP meshNative0064c1dc
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfd50() {
    __asm {
    lrcShaderMeshLocal008cfd50:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfd57:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMeshLocal008cfd5a:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfd5f() {
    __asm {
    lrcShaderMeshLocal008cfd5f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfd66:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMeshLocal008cfd69:
        add ECX, 4
    lrcShaderMeshLocal008cfd6c:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfd71() {
    __asm {
    lrcShaderMeshLocal008cfd71:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfd78:
        mov ECX, dword ptr [EBP - 0x2c]
    lrcShaderMeshLocal008cfd7b:
        add ECX, 8
    lrcShaderMeshLocal008cfd7e:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfd83() {
    __asm {
    lrcShaderMeshLocal008cfd83:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfd8a:
        mov ECX, dword ptr [EBP - 0x28]
    lrcShaderMeshLocal008cfd8d:
        JMP meshNative0064c1dc
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfd92() {
    __asm {
    lrcShaderMeshLocal008cfd92:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfd99:
        mov ECX, dword ptr [EBP - 0x34]
    lrcShaderMeshLocal008cfd9c:
        add ECX, 8
    lrcShaderMeshLocal008cfd9f:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfda4() {
    __asm {
    lrcShaderMeshLocal008cfda4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfdab:
        mov ECX, dword ptr [EBP - 0x34]
    lrcShaderMeshLocal008cfdae:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfdc0() {
    __asm {
    lrcShaderMeshLocal008cfdc0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfdc7:
        mov ECX, dword ptr [EBP - 0x5c]
    lrcShaderMeshLocal008cfdca:
        add ECX, 8
    lrcShaderMeshLocal008cfdcd:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfdd2() {
    __asm {
    lrcShaderMeshLocal008cfdd2:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfdd9:
        lea ECX, [EBP - 0x40]
    lrcShaderMeshLocal008cfddc:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfde1() {
    __asm {
    lrcShaderMeshLocal008cfde1:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfde8:
        lea ECX, [EBP - 0x3c]
    lrcShaderMeshLocal008cfdeb:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfdf0() {
    __asm {
    lrcShaderMeshLocal008cfdf0:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfdf7:
        mov ECX, dword ptr [EBP - 0x6c]
    lrcShaderMeshLocal008cfdfa:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfdff() {
    __asm {
    lrcShaderMeshLocal008cfdff:
        ret 
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfe00() {
    __asm {
    lrcShaderMeshLocal008cfe00:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfe07:
        mov ECX, dword ptr [EBP - 0x54]
    lrcShaderMeshLocal008cfe0a:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfe0f() {
    __asm {
    lrcShaderMeshLocal008cfe0f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfe16:
        mov ECX, dword ptr [EBP - 0x54]
    lrcShaderMeshLocal008cfe19:
        add ECX, 4
    lrcShaderMeshLocal008cfe1c:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfe21() {
    __asm {
    lrcShaderMeshLocal008cfe21:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfe28:
        cmp dword ptr [EBP - 0x84], 0
    lrcShaderMeshLocal008cfe2f:
        JE lrcShaderMeshLocal008cfe3d
    lrcShaderMeshLocal008cfe31:
        mov EAX, dword ptr [EBP - 0x88]
    lrcShaderMeshLocal008cfe37:
        cmp EAX, 1
    lrcShaderMeshLocal008cfe3a:
        JE lrcShaderMeshLocal008cfe3e
    lrcShaderMeshLocal008cfe3c:
        ret 
    lrcShaderMeshLocal008cfe3d:
        ret 
    lrcShaderMeshLocal008cfe3e:
        push dword ptr [EBP - 0x94]
    lrcShaderMeshLocal008cfe44:
        CALL meshDeleteMemoryCdecl
    lrcShaderMeshLocal008cfe49:
        pop ECX
    lrcShaderMeshLocal008cfe4a:
        JMP lrcShaderMeshLocal008cfe3c
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfe4c() {
    __asm {
    lrcShaderMeshLocal008cfe4c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfe53:
        mov ECX, dword ptr [EBP - 0x6c]
    lrcShaderMeshLocal008cfe56:
        add ECX, 4
    lrcShaderMeshLocal008cfe59:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfe5e() {
    __asm {
    lrcShaderMeshLocal008cfe5e:
        ret 
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfe5f() {
    __asm {
    lrcShaderMeshLocal008cfe5f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfe66:
        mov ECX, dword ptr [EBP - 0x44]
    lrcShaderMeshLocal008cfe69:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfe6e() {
    __asm {
    lrcShaderMeshLocal008cfe6e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfe75:
        mov ECX, dword ptr [EBP - 0x44]
    lrcShaderMeshLocal008cfe78:
        add ECX, 4
    lrcShaderMeshLocal008cfe7b:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfe80() {
    __asm {
    lrcShaderMeshLocal008cfe80:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfe87:
        mov ECX, dword ptr [EBP - 0x44]
    lrcShaderMeshLocal008cfe8a:
        add ECX, 8
    lrcShaderMeshLocal008cfe8d:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfe92() {
    __asm {
    lrcShaderMeshLocal008cfe92:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfe99:
        mov ECX, dword ptr [EBP - 0x8c]
    lrcShaderMeshLocal008cfe9f:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfea4() {
    __asm {
    lrcShaderMeshLocal008cfea4:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfeab:
        mov ECX, dword ptr [EBP - 0x8c]
    lrcShaderMeshLocal008cfeb1:
        add ECX, 4
    lrcShaderMeshLocal008cfeb4:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfeb9() {
    __asm {
    lrcShaderMeshLocal008cfeb9:
        ret 
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfeba() {
    __asm {
    lrcShaderMeshLocal008cfeba:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfec1:
        mov ECX, dword ptr [EBP - 0x74]
    lrcShaderMeshLocal008cfec4:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfec9() {
    __asm {
    lrcShaderMeshLocal008cfec9:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfed0:
        mov ECX, dword ptr [EBP - 0x74]
    lrcShaderMeshLocal008cfed3:
        add ECX, 4
    lrcShaderMeshLocal008cfed6:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfedb() {
    __asm {
    lrcShaderMeshLocal008cfedb:
        ret 
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfedc() {
    __asm {
    lrcShaderMeshLocal008cfedc:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfee3:
        lea ECX, [EBP - 0x4c]
    lrcShaderMeshLocal008cfee6:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfeeb() {
    __asm {
    lrcShaderMeshLocal008cfeeb:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cfef2:
        lea ECX, [EBP - 0x50]
    lrcShaderMeshLocal008cfef5:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cfefa() {
    __asm {
    lrcShaderMeshLocal008cfefa:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cff01:
        mov ECX, dword ptr [EBP - 0x64]
    lrcShaderMeshLocal008cff04:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cff09() {
    __asm {
    lrcShaderMeshLocal008cff09:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cff10:
        mov ECX, dword ptr [EBP - 0x64]
    lrcShaderMeshLocal008cff13:
        add ECX, 4
    lrcShaderMeshLocal008cff16:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cff1b() {
    __asm {
    lrcShaderMeshLocal008cff1b:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cff22:
        mov ECX, dword ptr [EBP - 0x64]
    lrcShaderMeshLocal008cff25:
        add ECX, 8
    lrcShaderMeshLocal008cff28:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cff2d() {
    __asm {
    lrcShaderMeshLocal008cff2d:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cff34:
        mov ECX, dword ptr [EBP - 0x7c]
    lrcShaderMeshLocal008cff37:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cff3c() {
    __asm {
    lrcShaderMeshLocal008cff3c:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cff43:
        mov ECX, dword ptr [EBP - 0x7c]
    lrcShaderMeshLocal008cff46:
        add ECX, 4
    lrcShaderMeshLocal008cff49:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cff4e() {
    __asm {
    lrcShaderMeshLocal008cff4e:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cff55:
        mov ECX, dword ptr [EBP - 0x7c]
    lrcShaderMeshLocal008cff58:
        add ECX, 8
    lrcShaderMeshLocal008cff5b:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cff60() {
    __asm {
    lrcShaderMeshLocal008cff60:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cff67:
        mov ECX, dword ptr [EBP - 0x5c]
    lrcShaderMeshLocal008cff6a:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008cff6f() {
    __asm {
    lrcShaderMeshLocal008cff6f:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008cff76:
        mov ECX, dword ptr [EBP - 0x5c]
    lrcShaderMeshLocal008cff79:
        add ECX, 4
    lrcShaderMeshLocal008cff7c:
        JMP meshReleaseReferenceSlot
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008d4ed8() {
    __asm {
    lrcShaderMeshLocal008d4ed8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008d4edf:
        cmp dword ptr [EBP - 0x4c], 0
    lrcShaderMeshLocal008d4ee3:
        JNE lrcShaderMeshLocal008d4ee6
    lrcShaderMeshLocal008d4ee5:
        ret 
    lrcShaderMeshLocal008d4ee6:
        lea ECX, [EBP - 0x48]
    lrcShaderMeshLocal008d4ee9:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008d4ef8() {
    __asm {
    lrcShaderMeshLocal008d4ef8:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008d4eff:
        cmp dword ptr [EBP - 0x4c], 0
    lrcShaderMeshLocal008d4f03:
        JNE lrcShaderMeshLocal008d4f06
    lrcShaderMeshLocal008d4f05:
        ret 
    lrcShaderMeshLocal008d4f06:
        lea ECX, [EBP - 0x48]
    lrcShaderMeshLocal008d4f09:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008d4f50() {
    __asm {
    lrcShaderMeshLocal008d4f50:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008d4f57:
        mov ECX, dword ptr [EBP - 0x34]
    lrcShaderMeshLocal008d4f5a:
        add ECX, 0x10
    lrcShaderMeshLocal008d4f5d:
        JMP meshReleaseCaptured
    }
}
__declspec(naked) void __cdecl lrcShaderMeshAction008d4f62() {
    __asm {
    lrcShaderMeshLocal008d4f62:
        mov dword ptr [EBP - 4], 0xffffffff
    lrcShaderMeshLocal008d4f69:
        mov ECX, dword ptr [EBP - 0x34]
    lrcShaderMeshLocal008d4f6c:
        JMP meshReleaseCaptured
    }
}
