// Complete 006e4b54, source: recovery/native/output/garage_visual_registry_tail/function_006e4b54.asm.txt.
// Relocated by recovery/native/garage_rasterizer_source.py; no calls into the EXE.
    native_006e4b54:
        PUSH EDI
    native_006e4b55:
        PUSH ESI
    native_006e4b56:
        PUSH EBP
    native_006e4b57:
        PUSH EBX
    native_006e4b58:
        SUB ESP,0x10
    native_006e4b5b:
        MOV dword ptr [ESP + 0xc],EDX
    native_006e4b5f:
        MOV EDI,ECX
    native_006e4b61:
        MOV ESI,dword ptr [ESP + 0x24]
    native_006e4b65:
        MOV EBP,dword ptr [ESP + 0x28]
    native_006e4b69:
        CMP ESI,0x10000
    native_006e4b6f:
        JZ native_006e4ba8
    native_006e4b71:
        CMP ESI,0x20000
    native_006e4b77:
        JZ native_006e4ba8
    native_006e4b79:
        CMP ESI,0x30000
    native_006e4b7f:
        JZ native_006e4ba8
    native_006e4b81:
        CMP ESI,0x60000
    native_006e4b87:
        JZ native_006e4b91
    native_006e4b89:
        CMP ESI,0x70000
    native_006e4b8f:
        JNZ native_006e4b9c
    native_006e4b91:
        MOV EAX,0x2
    native_006e4b96:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e4b9a:
        JMP native_006e4bb1
    native_006e4b9c:
        XOR EAX,EAX
    native_006e4b9e:
        ADD ESP,0x10
    native_006e4ba1:
        POP EBX
    native_006e4ba2:
        POP EBP
    native_006e4ba3:
        POP ESI
    native_006e4ba4:
        POP EDI
    native_006e4ba5:
        RET 0xc
    native_006e4ba8:
        MOV EAX,0x4
    native_006e4bad:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e4bb1:
        XOR ECX,ECX
    native_006e4bb3:
        XOR EDX,EDX
    native_006e4bb5:
        XOR EAX,EAX
    native_006e4bb7:
        CMP ECX,dword ptr [ESP + 0x2c]
    native_006e4bbb:
        JGE native_006e4c81
    native_006e4bc1:
        CMP ESI,0x10000
    native_006e4bc7:
        JZ native_006e4bfc
    native_006e4bc9:
        CMP ESI,0x20000
    native_006e4bcf:
        JZ native_006e4bfc
    native_006e4bd1:
        CMP ESI,0x30000
    native_006e4bd7:
        JZ native_006e4bfc
    native_006e4bd9:
        CMP ESI,0x60000
    native_006e4bdf:
        JZ native_006e4be9
    native_006e4be1:
        CMP ESI,0x70000
    native_006e4be7:
        JNZ native_006e4c06
    native_006e4be9:
        MOV EBX,dword ptr [ESP + 0xc]
    native_006e4bed:
        MOVSX EBX,word ptr [EDX + EBX*0x1]
    native_006e4bf1:
        MOV dword ptr [ESP],EBX
    native_006e4bf4:
        FILD dword ptr [ESP]
    native_006e4bf7:
        FSTP dword ptr [EDI + ECX*0x4]
    native_006e4bfa:
        JMP native_006e4c06
    native_006e4bfc:
        MOV EBX,dword ptr [ESP + 0xc]
    native_006e4c00:
        MOV EBX,dword ptr [EAX + EBX*0x1]
    native_006e4c03:
        MOV dword ptr [EDI + ECX*0x4],EBX
    native_006e4c06:
        TEST EBP,EBP
    native_006e4c08:
        JZ native_006e4c57
    native_006e4c0a:
        CMP EBP,0x3
    native_006e4c0d:
        JZ native_006e4c73
    native_006e4c0f:
        CMP EBP,0x4
    native_006e4c12:
        JZ native_006e4c65
    native_006e4c14:
        CMP EBP,0x5
    native_006e4c17:
        JZ native_006e4c4b
    native_006e4c19:
        CMP EBP,0x6
    native_006e4c1c:
        JNZ native_006e4c2c
    native_006e4c1e:
        FLD dword ptr [EDI + ECX*0x4]
    native_006e4c21:
        FMUL dword ptr [lrcGarageFloat00904930]
    native_006e4c27:
        FSTP dword ptr [EDI + ECX*0x4]
    native_006e4c2a:
        JMP native_006e4c57
    native_006e4c2c:
        CMP EBP,0x7
    native_006e4c2f:
        JNZ native_006e4c3f
    native_006e4c31:
        FLD dword ptr [EDI + ECX*0x4]
    native_006e4c34:
        FMUL dword ptr [lrcGarageFloat0090492c]
    native_006e4c3a:
        FSTP dword ptr [EDI + ECX*0x4]
    native_006e4c3d:
        JMP native_006e4c57
    native_006e4c3f:
        XOR EAX,EAX
    native_006e4c41:
        ADD ESP,0x10
    native_006e4c44:
        POP EBX
    native_006e4c45:
        POP EBP
    native_006e4c46:
        POP ESI
    native_006e4c47:
        POP EDI
    native_006e4c48:
        RET 0xc
    native_006e4c4b:
        FLD dword ptr [EDI + ECX*0x4]
    native_006e4c4e:
        FMUL dword ptr [lrcGarageFloat00904934]
    native_006e4c54:
        FSTP dword ptr [EDI + ECX*0x4]
    native_006e4c57:
        MOV EBX,dword ptr [ESP + 0x8]
    native_006e4c5b:
        ADD EDX,EBX
    native_006e4c5d:
        ADD EAX,EBX
    native_006e4c5f:
        INC ECX
    native_006e4c60:
        JMP native_006e4bb7
    native_006e4c65:
        FLD dword ptr [EDI + ECX*0x4]
    native_006e4c68:
        FMUL dword ptr [lrcGarageFloat00904938]
    native_006e4c6e:
        FSTP dword ptr [EDI + ECX*0x4]
    native_006e4c71:
        JMP native_006e4c57
    native_006e4c73:
        FLD dword ptr [EDI + ECX*0x4]
    native_006e4c76:
        FMUL dword ptr [lrcGarageFloat0090493c]
    native_006e4c7c:
        FSTP dword ptr [EDI + ECX*0x4]
    native_006e4c7f:
        JMP native_006e4c57
    native_006e4c81:
        MOV EAX,0x1
    native_006e4c86:
        ADD ESP,0x10
    native_006e4c89:
        POP EBX
    native_006e4c8a:
        POP EBP
    native_006e4c8b:
        POP ESI
    native_006e4c8c:
        POP EDI
    native_006e4c8d:
        RET 0xc
