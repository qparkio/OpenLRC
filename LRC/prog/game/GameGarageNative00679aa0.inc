// Complete 00679aa0, source: recovery/native/output/garage_projection_inverse/function_00679aa0.asm.txt.
// Relocated by recovery/native/garage_rasterizer_source.py; no calls into the EXE.
    native_00679aa0:
        PUSH EDI
    native_00679aa1:
        PUSH ESI
    native_00679aa2:
        PUSH EBP
    native_00679aa3:
        PUSH EBX
    native_00679aa4:
        SUB ESP,0x40
    native_00679aa7:
        FLD dword ptr [ECX]
    native_00679aa9:
        MOV EAX,dword ptr [ECX + 0x10]
    native_00679aac:
        MOV EDX,dword ptr [ECX + 0x18]
    native_00679aaf:
        FSTP dword ptr [ESP + 0x38]
    native_00679ab3:
        MOV EBP,dword ptr [ECX + 0x1c]
    native_00679ab6:
        MOV EBX,dword ptr [ECX + 0x28]
    native_00679ab9:
        FLD dword ptr [ECX + 0x4]
    native_00679abc:
        MOV ESI,dword ptr [ECX + 0x30]
    native_00679abf:
        MOV EDI,dword ptr [ECX + 0x34]
    native_00679ac2:
        FSTP dword ptr [ESP + 0x14]
    native_00679ac6:
        FLD dword ptr [ECX + 0x8]
    native_00679ac9:
        FSTP dword ptr [ESP + 0x18]
    native_00679acd:
        FLD dword ptr [ECX + 0xc]
    native_00679ad0:
        FSTP dword ptr [ESP + 0xc]
    native_00679ad4:
        MOV dword ptr [ESP + 0x20],EAX
    native_00679ad8:
        MOV EAX,dword ptr [ECX + 0x14]
    native_00679adb:
        MOV dword ptr [ESP + 0x2c],EAX
    native_00679adf:
        MOV dword ptr [ESP + 0x34],EDX
    native_00679ae3:
        MOV EAX,dword ptr [ECX + 0x20]
    native_00679ae6:
        MOV dword ptr [ESP + 0x24],EAX
    native_00679aea:
        MOV EAX,dword ptr [ECX + 0x24]
    native_00679aed:
        MOV dword ptr [ESP + 0x3c],EAX
    native_00679af1:
        MOV EAX,dword ptr [ECX + 0x2c]
    native_00679af4:
        MOV dword ptr [ESP + 0x1c],EAX
    native_00679af8:
        MOV dword ptr [ESP + 0x28],ESI
    native_00679afc:
        MOV dword ptr [ESP + 0x30],EDI
    native_00679b00:
        MOV ESI,dword ptr [ECX + 0x38]
    native_00679b03:
        MOV ECX,dword ptr [ECX + 0x3c]
    native_00679b06:
        MOV dword ptr [ESP + 0x10],ECX
    native_00679b0a:
        PUSH ECX
    native_00679b0b:
        PUSH EAX
    native_00679b0c:
        PUSH EBP
    native_00679b0d:
        PUSH ESI
    native_00679b0e:
        PUSH EBX
    native_00679b0f:
        PUSH EDX
    native_00679b10:
        PUSH EDI
    native_00679b11:
        MOV EDI,dword ptr [ESP + 0x58]
    native_00679b15:
        PUSH EDI
    native_00679b16:
        MOV EAX,dword ptr [ESP + 0x4c]
    native_00679b1a:
        PUSH EAX
    native_00679b1b:
        CALL lrcGarageDeterminant3
    native_00679b20:
        FSTP dword ptr [ESP]
    native_00679b23:
        MOV EAX,dword ptr [ESP + 0x10]
    native_00679b27:
        PUSH EAX
    native_00679b28:
        MOV EDX,dword ptr [ESP + 0x20]
    native_00679b2c:
        PUSH EDX
    native_00679b2d:
        PUSH EBP
    native_00679b2e:
        PUSH ESI
    native_00679b2f:
        PUSH EBX
    native_00679b30:
        MOV ECX,dword ptr [ESP + 0x48]
    native_00679b34:
        PUSH ECX
    native_00679b35:
        MOV EAX,dword ptr [ESP + 0x40]
    native_00679b39:
        PUSH EAX
    native_00679b3a:
        MOV EAX,dword ptr [ESP + 0x40]
    native_00679b3e:
        PUSH EAX
    native_00679b3f:
        MOV EAX,dword ptr [ESP + 0x40]
    native_00679b43:
        PUSH EAX
    native_00679b44:
        CALL lrcGarageDeterminant3
    native_00679b49:
        FSTP dword ptr [ESP + 0x4]
    native_00679b4d:
        MOV EAX,dword ptr [ESP + 0x10]
    native_00679b51:
        PUSH EAX
    native_00679b52:
        MOV EDX,dword ptr [ESP + 0x20]
    native_00679b56:
        PUSH EDX
    native_00679b57:
        PUSH EBP
    native_00679b58:
        MOV ECX,dword ptr [ESP + 0x3c]
    native_00679b5c:
        PUSH ECX
    native_00679b5d:
        PUSH EDI
    native_00679b5e:
        MOV EBP,dword ptr [ESP + 0x40]
    native_00679b62:
        PUSH EBP
    native_00679b63:
        MOV EAX,dword ptr [ESP + 0x40]
    native_00679b67:
        PUSH EAX
    native_00679b68:
        MOV EAX,dword ptr [ESP + 0x40]
    native_00679b6c:
        PUSH EAX
    native_00679b6d:
        MOV EAX,dword ptr [ESP + 0x40]
    native_00679b71:
        PUSH EAX
    native_00679b72:
        CALL lrcGarageDeterminant3
    native_00679b77:
        FSTP dword ptr [ESP + 0x8]
    native_00679b7b:
        PUSH ESI
    native_00679b7c:
        PUSH EBX
    native_00679b7d:
        MOV EAX,dword ptr [ESP + 0x3c]
    native_00679b81:
        PUSH EAX
    native_00679b82:
        MOV EDX,dword ptr [ESP + 0x3c]
    native_00679b86:
        PUSH EDX
    native_00679b87:
        PUSH EDI
    native_00679b88:
        MOV ECX,EBP
    native_00679b8a:
        PUSH ECX
    native_00679b8b:
        MOV EBX,dword ptr [ESP + 0x40]
    native_00679b8f:
        PUSH EBX
    native_00679b90:
        MOV EBP,dword ptr [ESP + 0x40]
    native_00679b94:
        PUSH EBP
    native_00679b95:
        MOV ESI,dword ptr [ESP + 0x40]
    native_00679b99:
        PUSH ESI
    native_00679b9a:
        CALL lrcGarageDeterminant3
    native_00679b9f:
        FLD dword ptr [ESP + 0x38]
    native_00679ba3:
        FMUL dword ptr [ESP]
    native_00679ba6:
        FLD dword ptr [ESP + 0x14]
    native_00679baa:
        FMUL dword ptr [ESP + 0x4]
    native_00679bae:
        FSUBP ST(1), ST(0)
    native_00679bb0:
        FLD dword ptr [ESP + 0x18]
    native_00679bb4:
        FMUL dword ptr [ESP + 0x8]
    native_00679bb8:
        FADDP ST(1), ST(0)
    native_00679bba:
        FLD dword ptr [ESP + 0xc]
    native_00679bbe:
        FMULP ST(2), ST(0)
    native_00679bc0:
        FSUBRP ST(1), ST(0)
    native_00679bc2:
        ADD ESP,0x40
    native_00679bc5:
        POP EBX
    native_00679bc6:
        POP EBP
    native_00679bc7:
        POP ESI
    native_00679bc8:
        POP EDI
    native_00679bc9:
        RET
