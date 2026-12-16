// Complete source00420b9c from output/garage_scene_segment_and_flare_dependencies; garage_scene_source.py.
// Compiled calls/required mutable owners replace all absolute EXE dependencies.
    scene_00420b9c:
        PUSH EBP
    scene_00420b9d:
        SUB ESP,0x80
    scene_00420ba3:
        MOV EDX,dword ptr [ESP + 0x88]
    scene_00420baa:
        MOV EAX,dword ptr [ESP + 0x8c]
    scene_00420bb1:
        FLD dword ptr [ESP + 0x90]
    scene_00420bb8:
        FLD dword ptr [ESP + 0x94]
    scene_00420bbf:
        FLD ST(0)
    scene_00420bc1:
        FSUB st(0), ST(2)
    scene_00420bc3:
        FDIVP ST(1), ST(0)
    scene_00420bc5:
        FLD ST(0)
    scene_00420bc7:
        FCHS
    scene_00420bc9:
        FMULP ST(2), ST(0)
    scene_00420bcb:
        MOV dword ptr [ESP],EDX
    scene_00420bce:
        FLD dword ptr [sceneConstant008f97ec]
    scene_00420bd4:
        XOR EDX,EDX
    scene_00420bd6:
        MOV dword ptr [ESP + 0x4],EDX
    scene_00420bda:
        MOV dword ptr [ESP + 0x8],EDX
    scene_00420bde:
        MOV dword ptr [ESP + 0xc],EDX
    scene_00420be2:
        MOV dword ptr [ESP + 0x10],EDX
    scene_00420be6:
        MOV dword ptr [ESP + 0x14],EAX
    scene_00420bea:
        XOR EAX,EAX
    scene_00420bec:
        MOV dword ptr [ESP + 0x18],EDX
    scene_00420bf0:
        MOV dword ptr [ESP + 0x1c],EDX
    scene_00420bf4:
        MOV dword ptr [ESP + 0x20],EDX
    scene_00420bf8:
        MOV dword ptr [ESP + 0x24],EDX
    scene_00420bfc:
        FXCH ST(1)
    scene_00420bfe:
        FSTP dword ptr [ESP + 0x28]
    scene_00420c02:
        MOV dword ptr [ESP + 0x2c],0x3f800000
    scene_00420c0a:
        MOV dword ptr [ESP + 0x30],EDX
    scene_00420c0e:
        MOV dword ptr [ESP + 0x34],EDX
    scene_00420c12:
        FXCH ST(1)
    scene_00420c14:
        FSTP dword ptr [ESP + 0x38]
    scene_00420c18:
        MOV dword ptr [ESP + 0x3c],EDX
    scene_00420c1c:
        XOR EBP,EBP
    scene_00420c1e:
        MOV EDX,EAX
    scene_00420c20:
        FLD dword ptr [EAX + ECX*0x1]
    scene_00420c23:
        FLD dword ptr [EAX + ECX*0x1 + 0x4]
    scene_00420c27:
        FLD dword ptr [EAX + ECX*0x1 + 0x8]
    scene_00420c2b:
        FLD dword ptr [EAX + ECX*0x1 + 0xc]
    scene_00420c2f:
        JMP scene_00420c35
    scene_00420c31:
        FSTP dword ptr [ESP + EDX*0x1 + 0x3c]
    scene_00420c35:
        FLD dword ptr [ESP + EBP*0x4]
    scene_00420c38:
        FMUL st(0), ST(4)
    scene_00420c3a:
        FADD st(0), ST(5)
    scene_00420c3c:
        FLD dword ptr [ESP + EBP*0x4 + 0x10]
    scene_00420c40:
        FMUL st(0), ST(4)
    scene_00420c42:
        FADDP ST(1), ST(0)
    scene_00420c44:
        FLD dword ptr [ESP + EBP*0x4 + 0x20]
    scene_00420c48:
        FMUL st(0), ST(3)
    scene_00420c4a:
        FADDP ST(1), ST(0)
    scene_00420c4c:
        FLD dword ptr [ESP + EBP*0x4 + 0x30]
    scene_00420c50:
        FMUL st(0), ST(2)
    scene_00420c52:
        FADDP ST(1), ST(0)
    scene_00420c54:
        ADD EDX,0x4
    scene_00420c57:
        INC EBP
    scene_00420c58:
        CMP EBP,0x4
    scene_00420c5b:
        JL scene_00420c31
    scene_00420c5d:
        FSTP dword ptr [ESP + EDX*0x1 + 0x3c]
    scene_00420c61:
        FSTP ST(0)
    scene_00420c63:
        FSTP ST(0)
    scene_00420c65:
        FSTP ST(0)
    scene_00420c67:
        FSTP ST(0)
    scene_00420c69:
        ADD EAX,0x10
    scene_00420c6c:
        CMP EAX,0x40
    scene_00420c6f:
        JL scene_00420c1c
    scene_00420c71:
        FSTP ST(0)
    scene_00420c73:
        MOV EAX,dword ptr [ESP + 0x40]
    scene_00420c77:
        MOV EDX,dword ptr [ESP + 0x44]
    scene_00420c7b:
        MOV dword ptr [ECX],EAX
    scene_00420c7d:
        MOV EAX,dword ptr [ESP + 0x48]
    scene_00420c81:
        MOV dword ptr [ECX + 0x4],EDX
    scene_00420c84:
        MOV dword ptr [ECX + 0x8],EAX
    scene_00420c87:
        MOV EAX,dword ptr [ESP + 0x4c]
    scene_00420c8b:
        MOV dword ptr [ECX + 0xc],EAX
    scene_00420c8e:
        MOV EAX,dword ptr [ESP + 0x50]
    scene_00420c92:
        MOV dword ptr [ECX + 0x10],EAX
    scene_00420c95:
        MOV EAX,dword ptr [ESP + 0x54]
    scene_00420c99:
        MOV dword ptr [ECX + 0x14],EAX
    scene_00420c9c:
        MOV EAX,dword ptr [ESP + 0x58]
    scene_00420ca0:
        MOV dword ptr [ECX + 0x18],EAX
    scene_00420ca3:
        MOV EAX,dword ptr [ESP + 0x5c]
    scene_00420ca7:
        MOV dword ptr [ECX + 0x1c],EAX
    scene_00420caa:
        MOV EAX,dword ptr [ESP + 0x60]
    scene_00420cae:
        MOV dword ptr [ECX + 0x20],EAX
    scene_00420cb1:
        MOV EAX,dword ptr [ESP + 0x64]
    scene_00420cb5:
        MOV dword ptr [ECX + 0x24],EAX
    scene_00420cb8:
        MOV EAX,dword ptr [ESP + 0x68]
    scene_00420cbc:
        MOV dword ptr [ECX + 0x28],EAX
    scene_00420cbf:
        MOV EAX,dword ptr [ESP + 0x6c]
    scene_00420cc3:
        MOV dword ptr [ECX + 0x2c],EAX
    scene_00420cc6:
        MOV EAX,dword ptr [ESP + 0x70]
    scene_00420cca:
        MOV dword ptr [ECX + 0x30],EAX
    scene_00420ccd:
        MOV EAX,dword ptr [ESP + 0x74]
    scene_00420cd1:
        MOV dword ptr [ECX + 0x34],EAX
    scene_00420cd4:
        MOV EAX,dword ptr [ESP + 0x78]
    scene_00420cd8:
        MOV dword ptr [ECX + 0x38],EAX
    scene_00420cdb:
        MOV EAX,dword ptr [ESP + 0x7c]
    scene_00420cdf:
        MOV dword ptr [ECX + 0x3c],EAX
    scene_00420ce2:
        ADD ESP,0x80
    scene_00420ce8:
        POP EBP
    scene_00420ce9:
        RET 0x10
