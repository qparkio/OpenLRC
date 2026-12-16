// Complete 006e18cc, source: recovery/native/output/garage_visual_native_owners/function_006e18cc.asm.txt.
// Relocated by recovery/native/garage_rasterizer_source.py; no calls into the EXE.
    native_006e18cc:
        PUSH EDI
    native_006e18cd:
        PUSH ESI
    native_006e18ce:
        PUSH EBP
    native_006e18cf:
        PUSH EBX
    native_006e18d0:
        SUB ESP,0x3bc
    native_006e18d6:
        MOV dword ptr [ESP + 0x4c],EDX
    native_006e18da:
        MOV dword ptr [ESP + 0xc4],ECX
    native_006e18e1:
        MOV EDX,dword ptr [ESP + 0x3d4]
    native_006e18e8:
        MOV EDI,dword ptr [ESP + 0x3dc]
    native_006e18ef:
        MOV EAX,dword ptr [ESP + 0x40c]
    native_006e18f6:
        MOV dword ptr [ESP + 0x20],EAX
    native_006e18fa:
        MOV EAX,dword ptr [ESP + 0x410]
    native_006e1901:
        TEST EDX,EDX
    native_006e1903:
        MOV dword ptr [ESP + 0xb0],EAX
    native_006e190a:
        JZ native_006e4685
    native_006e1910:
        MOV EAX,dword ptr [ESP + 0x3d8]
    native_006e1917:
        TEST EAX,EAX
    native_006e1919:
        JNZ native_006e192a
    native_006e191b:
        MOV EAX,dword ptr [ESP + 0x418]
    native_006e1922:
        TEST EAX,EAX
    native_006e1924:
        JZ native_006e4685
    native_006e192a:
        MOV ECX,dword ptr [ESP + 0x3d4]
    native_006e1931:
        MOV EDX,dword ptr [ECX]
    native_006e1933:
        LEA EAX,[ESP + 0x2f0]
    native_006e193a:
        PUSH 0x0
    native_006e193c:
        PUSH EAX
    native_006e193d:
        CALL dword ptr [EDX + 0x6c]
    native_006e1940:
        MOV EDX,dword ptr [ESP + 0x2f4]
    native_006e1947:
        TEST EDX,0xff000000
    native_006e194d:
        JNZ native_006e4685
    native_006e1953:
        MOV EAX,EDX
    native_006e1955:
        AND EAX,0xc0
    native_006e195a:
        CMP EAX,0xc0
    native_006e195f:
        JNZ native_006e4685
    native_006e1965:
        TEST DL,0xf
    native_006e1968:
        JNZ native_006e4685
    native_006e196e:
        MOV EAX,dword ptr [ESP + 0x3d8]
    native_006e1975:
        TEST EAX,EAX
    native_006e1977:
        JZ native_006e19c0
    native_006e1979:
        MOV ECX,dword ptr [ESP + 0x3d8]
    native_006e1980:
        MOV EDX,dword ptr [ECX]
    native_006e1982:
        LEA EAX,[ESP + 0x39c]
    native_006e1989:
        PUSH 0x0
    native_006e198b:
        PUSH EAX
    native_006e198c:
        CALL dword ptr [EDX + 0x6c]
    native_006e198f:
        MOV EDX,dword ptr [ESP + 0x3a0]
    native_006e1996:
        TEST EDX,0xff000000
    native_006e199c:
        JNZ native_006e19b1
    native_006e199e:
        MOV EAX,EDX
    native_006e19a0:
        AND EAX,0xc0
    native_006e19a5:
        CMP EAX,0xc0
    native_006e19aa:
        JNZ native_006e19b1
    native_006e19ac:
        TEST DL,0xf
    native_006e19af:
        JZ native_006e1a1e
    native_006e19b1:
        XOR EAX,EAX
    native_006e19b3:
        ADD ESP,0x3bc
    native_006e19b9:
        POP EBX
    native_006e19ba:
        POP EBP
    native_006e19bb:
        POP ESI
    native_006e19bc:
        POP EDI
    native_006e19bd:
        RET 0x50
    native_006e19c0:
        MOV EAX,dword ptr [ESP + 0x418]
    native_006e19c7:
        TEST EAX,EAX
    native_006e19c9:
        JZ native_006e1a1e
    native_006e19cb:
        MOV dword ptr [ESP + 0x3a0],0xc0
    native_006e19d6:
        MOV EAX,dword ptr [ESP + 0x418]
    native_006e19dd:
        MOVZX EDX,word ptr [EAX]
    native_006e19e0:
        MOV word ptr [ESP + 0x39c],DX
    native_006e19e8:
        MOV ECX,dword ptr [ESP + 0x418]
    native_006e19ef:
        MOVZX EBX,word ptr [ECX + 0x2]
    native_006e19f3:
        MOV word ptr [ESP + 0x39e],BX
    native_006e19fb:
        MOV EBP,dword ptr [ESP + 0x418]
    native_006e1a02:
        LEA ESI,[EBP + 0x4]
    native_006e1a05:
        MOV dword ptr [ESP + 0x20],ESI
    native_006e1a09:
        MOV EAX,dword ptr [ESP + 0x418]
    native_006e1a10:
        MOVSX EAX,word ptr [EAX]
    native_006e1a13:
        ADD EAX,EAX
    native_006e1a15:
        ADD EAX,EAX
    native_006e1a17:
        MOV dword ptr [ESP + 0xb0],EAX
    native_006e1a1e:
        MOV EDX,dword ptr [EDI]
    native_006e1a20:
        XOR EBP,EBP
    native_006e1a22:
        MOV EBX,0xffffffff
    native_006e1a27:
        MOV dword ptr [ESP + 0xd8],EBX
    native_006e1a2e:
        XOR EAX,EAX
    native_006e1a30:
        MOV ECX,0x10000
    native_006e1a35:
        MOV dword ptr [ESP + 0xd4],EAX
    native_006e1a3c:
        XOR ESI,ESI
    native_006e1a3e:
        XOR EBX,EBX
    native_006e1a40:
        MOV dword ptr [ESP + 0xcc],ECX
    native_006e1a47:
        MOV EAX,0x20000
    native_006e1a4c:
        MOV EDX,dword ptr [EDX + 0xc]
    native_006e1a4f:
        MOV dword ptr [ESP + 0xc8],ESI
    native_006e1a56:
        MOV ECX,dword ptr [EDX + 0x50]
    native_006e1a59:
        MOV dword ptr [ESP + 0xd0],EAX
    native_006e1a60:
        XOR EAX,EAX
    native_006e1a62:
        MOV dword ptr [ESP + 0xa0],ECX
    native_006e1a69:
        MOV dword ptr [ESP + 0xa8],EDX
    native_006e1a70:
        MOV EDX,dword ptr [ESP + 0xa0]
    native_006e1a77:
        CMP EAX,EDX
    native_006e1a79:
        JNC native_006e1bc6
    native_006e1a7f:
        LEA ESI,[EAX + EAX*0x1]
    native_006e1a82:
        ADD ESI,ESI
    native_006e1a84:
        SUB ESI,EAX
    native_006e1a86:
        MOV EDX,dword ptr [ESP + 0xa8]
    native_006e1a8d:
        MOV ECX,dword ptr [EDX + 0x54]
    native_006e1a90:
        MOV EDI,dword ptr [ECX + ESI*0x8]
    native_006e1a93:
        TEST EDI,EDI
    native_006e1a95:
        JNZ native_006e1ae4
    native_006e1a97:
        MOV EDX,dword ptr [ECX + ESI*0x8 + 0x8]
    native_006e1a9b:
        CMP EDX,0x20000
    native_006e1aa1:
        JZ native_006e1aaf
    native_006e1aa3:
        CMP EDX,0x70000
    native_006e1aa9:
        JNZ native_006e4b24
    native_006e1aaf:
        MOV EBX,dword ptr [ECX + ESI*0x8 + 0x14]
    native_006e1ab3:
        TEST EBX,EBX
    native_006e1ab5:
        JZ native_006e1ad4
    native_006e1ab7:
        CMP EBX,0x3
    native_006e1aba:
        JZ native_006e1ad4
    native_006e1abc:
        CMP EBX,0x4
    native_006e1abf:
        JZ native_006e1ad4
    native_006e1ac1:
        CMP EBX,0x5
    native_006e1ac4:
        JZ native_006e1ad4
    native_006e1ac6:
        CMP EBX,0x6
    native_006e1ac9:
        JZ native_006e1ad4
    native_006e1acb:
        CMP EBX,0x7
    native_006e1ace:
        JNZ native_006e4b15
    native_006e1ad4:
        MOV dword ptr [ESP + 0xc8],EBP
    native_006e1adb:
        MOV dword ptr [ESP + 0xd0],EDX
    native_006e1ae2:
        JMP native_006e1ae8
    native_006e1ae4:
        MOV EDX,dword ptr [ECX + ESI*0x8 + 0x8]
    native_006e1ae8:
        CMP EDI,dword ptr [ESP + 0x3e0]
    native_006e1aef:
        JNZ native_006e1b4c
    native_006e1af1:
        MOV EDI,dword ptr [ECX + ESI*0x8 + 0x4]
    native_006e1af5:
        CMP EDI,dword ptr [ESP + 0x3e4]
    native_006e1afc:
        JNZ native_006e1b4c
    native_006e1afe:
        CMP EDX,0x10000
    native_006e1b04:
        JZ native_006e1b12
    native_006e1b06:
        CMP EDX,0x60000
    native_006e1b0c:
        JNZ native_006e4b06
    native_006e1b12:
        MOV ECX,dword ptr [ECX + ESI*0x8 + 0x14]
    native_006e1b16:
        TEST ECX,ECX
    native_006e1b18:
        MOV dword ptr [ESP + 0xd4],ECX
    native_006e1b1f:
        JZ native_006e1b3e
    native_006e1b21:
        CMP ECX,0x3
    native_006e1b24:
        JZ native_006e1b3e
    native_006e1b26:
        CMP ECX,0x4
    native_006e1b29:
        JZ native_006e1b3e
    native_006e1b2b:
        CMP ECX,0x5
    native_006e1b2e:
        JZ native_006e1b3e
    native_006e1b30:
        CMP ECX,0x6
    native_006e1b33:
        JZ native_006e1b3e
    native_006e1b35:
        CMP ECX,0x7
    native_006e1b38:
        JNZ native_006e4b33
    native_006e1b3e:
        MOV dword ptr [ESP + 0xd8],EBP
    native_006e1b45:
        MOV dword ptr [ESP + 0xcc],EDX
    native_006e1b4c:
        TEST EDX,EDX
    native_006e1b4e:
        JZ native_006e465c
    native_006e1b54:
        CMP EDX,0x10000
    native_006e1b5a:
        JZ native_006e4652
    native_006e1b60:
        CMP EDX,0x20000
    native_006e1b66:
        JZ native_006e4648
    native_006e1b6c:
        CMP EDX,0x30000
    native_006e1b72:
        JZ native_006e463e
    native_006e1b78:
        CMP EDX,0x60000
    native_006e1b7e:
        JZ native_006e4634
    native_006e1b84:
        CMP EDX,0x70000
    native_006e1b8a:
        JZ native_006e1bb9
    native_006e1b8c:
        CMP EDX,0x40000
    native_006e1b92:
        JNZ native_006e1b9b
    native_006e1b94:
        MOV EDX,0x4
    native_006e1b99:
        JMP native_006e1bbe
    native_006e1b9b:
        CMP EDX,0x50000
    native_006e1ba1:
        JNZ native_006e1baa
    native_006e1ba3:
        MOV EDX,0x4
    native_006e1ba8:
        JMP native_006e1bbe
    native_006e1baa:
        XOR EAX,EAX
    native_006e1bac:
        ADD ESP,0x3bc
    native_006e1bb2:
        POP EBX
    native_006e1bb3:
        POP EBP
    native_006e1bb4:
        POP ESI
    native_006e1bb5:
        POP EDI
    native_006e1bb6:
        RET 0x50
    native_006e1bb9:
        MOV EDX,0x8
    native_006e1bbe:
        ADD EBP,EDX
    native_006e1bc0:
        INC EAX
    native_006e1bc1:
        JMP native_006e1a70
    native_006e1bc6:
        MOV EDI,dword ptr [ESP + 0x3dc]
    native_006e1bcd:
        MOV EAX,dword ptr [ESP + 0xd8]
    native_006e1bd4:
        CMP EAX,-0x1
    native_006e1bd7:
        JNZ native_006e1be8
    native_006e1bd9:
        XOR EAX,EAX
    native_006e1bdb:
        ADD ESP,0x3bc
    native_006e1be1:
        POP EBX
    native_006e1be2:
        POP EBP
    native_006e1be3:
        POP ESI
    native_006e1be4:
        POP EDI
    native_006e1be5:
        RET 0x50
    native_006e1be8:
        MOV ECX,dword ptr [ESP + 0x3d4]
    native_006e1bef:
        MOV EAX,dword ptr [ECX]
    native_006e1bf1:
        LEA ESI,[ESP + 0x2fc]
    native_006e1bf8:
        XOR EDX,EDX
    native_006e1bfa:
        PUSH 0x10
    native_006e1bfc:
        PUSH EDX
    native_006e1bfd:
        PUSH EDX
    native_006e1bfe:
        PUSH ESI
    native_006e1bff:
        LEA EDX,[ESP + 0x308]
    native_006e1c06:
        PUSH EDX
    native_006e1c07:
        CALL dword ptr [EAX + 0x60]
    native_006e1c0a:
        MOVZX EAX,AL
    native_006e1c0d:
        TEST EAX,EAX
    native_006e1c0f:
        JZ native_006e4685
    native_006e1c15:
        MOV EAX,dword ptr [ESP + 0x20]
    native_006e1c19:
        TEST EAX,EAX
    native_006e1c1b:
        JZ native_006e4abb
    native_006e1c21:
        MOV EDX,dword ptr [ESP + 0xb0]
    native_006e1c28:
        MOV dword ptr [ESP + 0x278],EAX
    native_006e1c2f:
        MOV dword ptr [ESP + 0x27c],EDX
    native_006e1c36:
        XOR EAX,EAX
    native_006e1c38:
        MOV EDX,dword ptr [EDI + 0x8]
    native_006e1c3b:
        MOV dword ptr [ESP + 0x2a8],EAX
    native_006e1c42:
        MOV dword ptr [ESP + 0x23c],EAX
    native_006e1c49:
        MOV ECX,dword ptr [EDX + 0x10]
    native_006e1c4c:
        MOV ESI,dword ptr [ECX]
    native_006e1c4e:
        CALL dword ptr [ESI + 0x24]
    native_006e1c51:
        TEST AH,0x2
    native_006e1c54:
        JZ native_006e1c92
    native_006e1c56:
        MOV dword ptr [ESP + 0x34],EBP
    native_006e1c5a:
        MOV EDX,dword ptr [EDI + 0x8]
    native_006e1c5d:
        MOV ECX,dword ptr [EDX + 0x10]
    native_006e1c60:
        MOV dword ptr [ESP + 0x38],EBX
    native_006e1c64:
        MOV EAX,dword ptr [ECX]
    native_006e1c66:
        MOV EDX,dword ptr [EDI + 0x18]
    native_006e1c69:
        ADD EDX,EDX
    native_006e1c6b:
        ADD EDX,EDX
    native_006e1c6d:
        MOV EBX,dword ptr [EDI + 0x1c]
    native_006e1c70:
        ADD EBX,EBX
    native_006e1c72:
        ADD EBX,EBX
    native_006e1c74:
        LEA ESI,[EBX + EBX*0x1]
    native_006e1c77:
        ADD ESI,EBX
    native_006e1c79:
        LEA EBP,[ESP + 0x23c]
    native_006e1c80:
        PUSH 0x2
    native_006e1c82:
        PUSH EBP
    native_006e1c83:
        PUSH ESI
    native_006e1c84:
        PUSH EDX
    native_006e1c85:
        MOV EBX,dword ptr [ESP + 0x48]
    native_006e1c89:
        MOV EBP,dword ptr [ESP + 0x44]
    native_006e1c8d:
        CALL dword ptr [EAX + 0x18]
    native_006e1c90:
        JMP native_006e1cc8
    native_006e1c92:
        MOV dword ptr [ESP + 0x34],EBP
    native_006e1c96:
        MOV EDX,dword ptr [EDI + 0x8]
    native_006e1c99:
        MOV ECX,dword ptr [EDX + 0x10]
    native_006e1c9c:
        MOV dword ptr [ESP + 0x38],EBX
    native_006e1ca0:
        MOV EAX,dword ptr [ECX]
    native_006e1ca2:
        MOV EDX,dword ptr [EDI + 0x18]
    native_006e1ca5:
        ADD EDX,EDX
    native_006e1ca7:
        MOV EBX,dword ptr [EDI + 0x1c]
    native_006e1caa:
        LEA ESI,[EBX + EBX*0x1]
    native_006e1cad:
        ADD ESI,EBX
    native_006e1caf:
        ADD ESI,ESI
    native_006e1cb1:
        LEA EBP,[ESP + 0x2a8]
    native_006e1cb8:
        PUSH 0x2
    native_006e1cba:
        PUSH EBP
    native_006e1cbb:
        PUSH ESI
    native_006e1cbc:
        PUSH EDX
    native_006e1cbd:
        MOV EBX,dword ptr [ESP + 0x48]
    native_006e1cc1:
        MOV EBP,dword ptr [ESP + 0x44]
    native_006e1cc5:
        CALL dword ptr [EAX + 0x14]
    native_006e1cc8:
        CMP dword ptr [ESP + 0x2a8],0x0
    native_006e1cd0:
        JNZ native_006e1ce0
    native_006e1cd2:
        CMP dword ptr [ESP + 0x23c],0x0
    native_006e1cda:
        JZ native_006e4666
    native_006e1ce0:
        MOV dword ptr [ESP + 0x34],EBP
    native_006e1ce4:
        MOV EDX,dword ptr [EDI + 0x8]
    native_006e1ce7:
        MOV ECX,dword ptr [EDX + 0xc]
    native_006e1cea:
        MOV dword ptr [ESP + 0x38],EBX
    native_006e1cee:
        MOV EAX,dword ptr [ECX]
    native_006e1cf0:
        MOV ESI,dword ptr [EDI + 0x10]
    native_006e1cf3:
        IMUL ESI,EBP
    native_006e1cf6:
        MOV EBX,dword ptr [EDI + 0x14]
    native_006e1cf9:
        IMUL EBX,EBP
    native_006e1cfc:
        LEA EBP,[ESP + 0x2a4]
    native_006e1d03:
        PUSH 0x2
    native_006e1d05:
        PUSH EBP
    native_006e1d06:
        PUSH EBX
    native_006e1d07:
        PUSH ESI
    native_006e1d08:
        MOV EBX,dword ptr [ESP + 0x48]
    native_006e1d0c:
        MOV EBP,dword ptr [ESP + 0x44]
    native_006e1d10:
        CALL dword ptr [EAX + 0x14]
    native_006e1d13:
        MOV dword ptr [ESP + 0x34],EBP
    native_006e1d17:
        MOV EBP,dword ptr [ESP + 0x4c]
    native_006e1d1b:
        MOV ECX,0xbf800000
    native_006e1d20:
        MOV dword ptr [ESP + 0x38],EBX
    native_006e1d24:
        XOR EBX,EBX
    native_006e1d26:
        MOV EDX,0x40000000
    native_006e1d2b:
        FLD dword ptr [EBP + 0x10]
    native_006e1d2e:
        FLD dword ptr [EBP]
    native_006e1d31:
        FMUL st(0), ST(1)
    native_006e1d33:
        FST dword ptr [ESP + 0xc0]
    native_006e1d3a:
        FLD dword ptr [EBP + 0x4]
    native_006e1d3d:
        FLD ST(0)
    native_006e1d3f:
        FMUL dword ptr [EBP + 0x14]
    native_006e1d42:
        FST dword ptr [ESP + 0xbc]
    native_006e1d49:
        FLD dword ptr [EBP + 0xc]
    native_006e1d4c:
        FLD ST(0)
    native_006e1d4e:
        FMUL dword ptr [EBP + 0x1c]
    native_006e1d51:
        FST dword ptr [ESP + 0xb8]
    native_006e1d58:
        FLD dword ptr [EBP + 0x20]
    native_006e1d5b:
        FMULP ST(5), ST(0)
    native_006e1d5d:
        FLD dword ptr [EBP + 0x18]
    native_006e1d60:
        FLD ST(0)
    native_006e1d62:
        FMULP ST(4), ST(0)
    native_006e1d64:
        FXCH ST(3)
    native_006e1d66:
        FADDP ST(5), ST(0)
    native_006e1d68:
        FLD dword ptr [EBP + 0x8]
    native_006e1d6b:
        FLD ST(0)
    native_006e1d6d:
        FMULP ST(2), ST(0)
    native_006e1d6f:
        FXCH ST(1)
    native_006e1d71:
        FADDP ST(5), ST(0)
    native_006e1d73:
        FMUL st(0), ST(5)
    native_006e1d75:
        FMULP ST(2), ST(0)
    native_006e1d77:
        FXCH ST(1)
    native_006e1d79:
        FSUBP ST(3), ST(0)
    native_006e1d7b:
        FLD ST(1)
    native_006e1d7d:
        FMULP ST(1), ST(0)
    native_006e1d7f:
        FLD dword ptr [EBP + 0x20]
    native_006e1d82:
        FMUL ST(1), ST(0)
    native_006e1d84:
        FXCH ST(1)
    native_006e1d86:
        FSUBP ST(3), ST(0)
    native_006e1d88:
        FLD dword ptr [EBP + 0x14]
    native_006e1d8b:
        FLD ST(0)
    native_006e1d8d:
        FLD ST(5)
    native_006e1d8f:
        FLD dword ptr [EBP + 0x1c]
    native_006e1d92:
        FMUL ST(2), ST(0)
    native_006e1d94:
        FXCH ST(1)
    native_006e1d96:
        FMUL st(0), ST(4)
    native_006e1d98:
        FXCH ST(2)
    native_006e1d9a:
        FMUL dword ptr [EBP]
    native_006e1d9d:
        FSUBP ST(6), ST(0)
    native_006e1d9f:
        FLD ST(0)
    native_006e1da1:
        FMUL st(0), ST(3)
    native_006e1da3:
        FSUBP ST(2), ST(0)
    native_006e1da5:
        FXCH ST(1)
    native_006e1da7:
        FDIV st(0), ST(5)
    native_006e1da9:
        FSTP dword ptr [ESP + 0xb4]
    native_006e1db0:
        FXCH ST(3)
    native_006e1db2:
        FCHS
    native_006e1db4:
        FMUL st(0), ST(2)
    native_006e1db6:
        FLD dword ptr [EBP + 0x8]
    native_006e1db9:
        FMUL ST(4), ST(0)
    native_006e1dbb:
        FXCH ST(4)
    native_006e1dbd:
        FADDP ST(1), ST(0)
    native_006e1dbf:
        FDIV st(0), ST(4)
    native_006e1dc1:
        FXCH ST(3)
    native_006e1dc3:
        FMUL ST(5), ST(0)
    native_006e1dc5:
        FXCH ST(3)
    native_006e1dc7:
        FSTP dword ptr [ESP + 0xac]
    native_006e1dce:
        FLD dword ptr [ESP + 0xbc]
    native_006e1dd5:
        FSUBRP ST(5), ST(0)
    native_006e1dd7:
        FXCH ST(3)
    native_006e1dd9:
        FDIV ST(4), ST(0)
    native_006e1ddb:
        FXCH ST(4)
    native_006e1ddd:
        FSTP dword ptr [ESP + 0xbc]
    native_006e1de4:
        FLD dword ptr [EBP + 0xc]
    native_006e1de7:
        FLD ST(0)
    native_006e1de9:
        FCHS
    native_006e1deb:
        FMUL st(0), ST(2)
    native_006e1ded:
        FLD dword ptr [EBP + 0x18]
    native_006e1df0:
        FLD ST(0)
    native_006e1df2:
        FMUL st(0), ST(6)
    native_006e1df4:
        FADDP ST(2), ST(0)
    native_006e1df6:
        FXCH ST(1)
    native_006e1df8:
        FDIV st(0), ST(6)
    native_006e1dfa:
        FLD ST(1)
    native_006e1dfc:
        FXCH ST(1)
    native_006e1dfe:
        FSTP dword ptr [ESP + 0xa4]
    native_006e1e05:
        FMUL st(0), ST(4)
    native_006e1e07:
        FXCH ST(2)
    native_006e1e09:
        FMUL ST(4), ST(0)
    native_006e1e0b:
        FLD dword ptr [EBP]
    native_006e1e0e:
        FMUL ST(4), ST(0)
    native_006e1e10:
        FXCH ST(3)
    native_006e1e12:
        FSUBP ST(4), ST(0)
    native_006e1e14:
        FXCH ST(3)
    native_006e1e16:
        FDIV st(0), ST(6)
    native_006e1e18:
        FXCH ST(2)
    native_006e1e1a:
        FCHS
    native_006e1e1c:
        FMUL ST(5), ST(0)
    native_006e1e1e:
        FXCH ST(2)
    native_006e1e20:
        FST dword ptr [ESP + 0x88]
    native_006e1e27:
        FXCH ST(4)
    native_006e1e29:
        FADDP ST(5), ST(0)
    native_006e1e2b:
        FXCH ST(4)
    native_006e1e2d:
        FDIV st(0), ST(5)
    native_006e1e2f:
        FSTP dword ptr [ESP + 0x70]
    native_006e1e33:
        FLD dword ptr [EBP + 0x10]
    native_006e1e36:
        FMUL st(0), ST(4)
    native_006e1e38:
        FLD dword ptr [ESP + 0xb8]
    native_006e1e3f:
        FSUBRP ST(1), ST(0)
    native_006e1e41:
        FDIV st(0), ST(5)
    native_006e1e43:
        FST dword ptr [ESP + 0xb8]
    native_006e1e4a:
        FXCH ST(1)
    native_006e1e4c:
        FMUL dword ptr [EBP + 0x1c]
    native_006e1e4f:
        FLD dword ptr [EBP + 0x4]
    native_006e1e52:
        FMUL ST(5), ST(0)
    native_006e1e54:
        FXCH ST(5)
    native_006e1e56:
        FADDP ST(1), ST(0)
    native_006e1e58:
        FDIV st(0), ST(5)
    native_006e1e5a:
        FXCH ST(4)
    native_006e1e5c:
        FMULP ST(2), ST(0)
    native_006e1e5e:
        FXCH ST(3)
    native_006e1e60:
        FST dword ptr [ESP + 0x6c]
    native_006e1e64:
        FLD dword ptr [ESP + 0xc0]
    native_006e1e6b:
        FSUBRP ST(2), ST(0)
    native_006e1e6d:
        FXCH ST(4)
    native_006e1e6f:
        FDIVP ST(1), ST(0)
    native_006e1e71:
        FST dword ptr [ESP + 0xc0]
    native_006e1e78:
        FLD dword ptr [EBP + 0x2c]
    native_006e1e7b:
        FCHS
    native_006e1e7d:
        FLD ST(0)
    native_006e1e7f:
        FMULP ST(4), ST(0)
    native_006e1e81:
        FLD dword ptr [EBP + 0x28]
    native_006e1e84:
        FCHS
    native_006e1e86:
        FLD ST(0)
    native_006e1e88:
        FMUL dword ptr [ESP + 0xa4]
    native_006e1e8f:
        FADDP ST(5), ST(0)
    native_006e1e91:
        FLD dword ptr [ESP + 0xb4]
    native_006e1e98:
        FLD ST(0)
    native_006e1e9a:
        FCHS
    native_006e1e9c:
        FMUL dword ptr [EBP + 0x24]
    native_006e1e9f:
        FADDP ST(6), ST(0)
    native_006e1ea1:
        FLD ST(2)
    native_006e1ea3:
        FXCH ST(6)
    native_006e1ea5:
        FST dword ptr [ESP + 0x68]
    native_006e1ea9:
        FXCH ST(7)
    native_006e1eab:
        FMULP ST(6), ST(0)
    native_006e1ead:
        FLD ST(1)
    native_006e1eaf:
        FMULP ST(5), ST(0)
    native_006e1eb1:
        FXCH ST(4)
    native_006e1eb3:
        FADDP ST(5), ST(0)
    native_006e1eb5:
        FXCH ST(2)
    native_006e1eb7:
        FMULP ST(1), ST(0)
    native_006e1eb9:
        FLD dword ptr [ESP + 0xac]
    native_006e1ec0:
        FLD ST(0)
    native_006e1ec2:
        FCHS
    native_006e1ec4:
        FMUL dword ptr [EBP + 0x24]
    native_006e1ec7:
        FADDP ST(5), ST(0)
    native_006e1ec9:
        FXCH ST(4)
    native_006e1ecb:
        FST dword ptr [ESP + 0x64]
    native_006e1ecf:
        FLD dword ptr [ESP + 0x70]
    native_006e1ed3:
        FMUL ST(3), ST(0)
    native_006e1ed5:
        FXCH ST(3)
    native_006e1ed7:
        FADDP ST(2), ST(0)
    native_006e1ed9:
        FLD dword ptr [ESP + 0xbc]
    native_006e1ee0:
        FLD ST(0)
    native_006e1ee2:
        FCHS
    native_006e1ee4:
        FMUL dword ptr [EBP + 0x24]
    native_006e1ee7:
        FADDP ST(3), ST(0)
    native_006e1ee9:
        FXCH ST(2)
    native_006e1eeb:
        FST dword ptr [ESP + 0x60]
    native_006e1eef:
        MOV dword ptr [ESP + 0x1f0],EBX
    native_006e1ef6:
        MOV dword ptr [ESP + 0x1f4],EBX
    native_006e1efd:
        MOV dword ptr [ESP + 0x1f8],ECX
    native_006e1f04:
        FLD dword ptr [ESP + 0x1f0]
    native_006e1f0b:
        FMULP ST(5), ST(0)
    native_006e1f0d:
        FXCH ST(6)
    native_006e1f0f:
        FADDP ST(4), ST(0)
    native_006e1f11:
        FLD dword ptr [ESP + 0x1f4]
    native_006e1f18:
        FMUL dword ptr [ESP + 0xa4]
    native_006e1f1f:
        FADDP ST(4), ST(0)
    native_006e1f21:
        FLD dword ptr [ESP + 0x1f8]
    native_006e1f28:
        FLD dword ptr [ESP + 0xb8]
    native_006e1f2f:
        FMUL ST(1), ST(0)
    native_006e1f31:
        FXCH ST(1)
    native_006e1f33:
        FADDP ST(5), ST(0)
    native_006e1f35:
        FXCH ST(4)
    native_006e1f37:
        FSTP dword ptr [ESP + 0x190]
    native_006e1f3e:
        FLD dword ptr [ESP + 0x1f0]
    native_006e1f45:
        FMUL st(0), ST(5)
    native_006e1f47:
        FADDP ST(1), ST(0)
    native_006e1f49:
        FLD dword ptr [ESP + 0x1f4]
    native_006e1f50:
        FMUL dword ptr [ESP + 0x88]
    native_006e1f57:
        FADDP ST(1), ST(0)
    native_006e1f59:
        FLD dword ptr [ESP + 0x1f8]
    native_006e1f60:
        FLD dword ptr [ESP + 0x6c]
    native_006e1f64:
        FMUL ST(1), ST(0)
    native_006e1f66:
        FXCH ST(1)
    native_006e1f68:
        FADDP ST(2), ST(0)
    native_006e1f6a:
        FXCH ST(1)
    native_006e1f6c:
        FSTP dword ptr [ESP + 0x194]
    native_006e1f73:
        FLD dword ptr [ESP + 0x1f0]
    native_006e1f7a:
        FMUL st(0), ST(2)
    native_006e1f7c:
        FADD st(0), ST(6)
    native_006e1f7e:
        FLD dword ptr [ESP + 0x1f4]
    native_006e1f85:
        FMULP ST(4), ST(0)
    native_006e1f87:
        FADDP ST(3), ST(0)
    native_006e1f89:
        FLD dword ptr [ESP + 0x1f8]
    native_006e1f90:
        FMUL dword ptr [ESP + 0xc0]
    native_006e1f97:
        FADDP ST(3), ST(0)
    native_006e1f99:
        FXCH ST(2)
    native_006e1f9b:
        FSTP dword ptr [ESP + 0x198]
    native_006e1fa2:
        MOV ESI,dword ptr [ESP + 0x190]
    native_006e1fa9:
        MOV EAX,dword ptr [ESP + 0x194]
    native_006e1fb0:
        MOV dword ptr [ESP + 0x10c],ESI
    native_006e1fb7:
        MOV dword ptr [ESP + 0x110],EAX
    native_006e1fbe:
        MOV EAX,dword ptr [ESP + 0x198]
    native_006e1fc5:
        MOV dword ptr [ESP + 0x114],EAX
    native_006e1fcc:
        MOV dword ptr [ESP + 0x1e4],EBX
    native_006e1fd3:
        MOV dword ptr [ESP + 0x1e8],EBX
    native_006e1fda:
        MOV dword ptr [ESP + 0x1ec],EDX
    native_006e1fe1:
        FLD dword ptr [ESP + 0x1e4]
    native_006e1fe8:
        FMUL dword ptr [ESP + 0xb4]
    native_006e1fef:
        FADD dword ptr [ESP + 0x68]
    native_006e1ff3:
        FLD dword ptr [ESP + 0x1e8]
    native_006e1ffa:
        FLD dword ptr [ESP + 0xa4]
    native_006e2001:
        FMUL ST(1), ST(0)
    native_006e2003:
        FXCH ST(1)
    native_006e2005:
        FADDP ST(2), ST(0)
    native_006e2007:
        FLD dword ptr [ESP + 0x1ec]
    native_006e200e:
        FMUL st(0), ST(5)
    native_006e2010:
        FADDP ST(2), ST(0)
    native_006e2012:
        FXCH ST(1)
    native_006e2014:
        FSTP dword ptr [ESP + 0x184]
    native_006e201b:
        FLD dword ptr [ESP + 0x1e4]
    native_006e2022:
        FMULP ST(5), ST(0)
    native_006e2024:
        FXCH ST(4)
    native_006e2026:
        FADD dword ptr [ESP + 0x64]
    native_006e202a:
        FLD dword ptr [ESP + 0x1e8]
    native_006e2031:
        FLD dword ptr [ESP + 0x88]
    native_006e2038:
        FMUL ST(1), ST(0)
    native_006e203a:
        FXCH ST(1)
    native_006e203c:
        FADDP ST(2), ST(0)
    native_006e203e:
        FLD dword ptr [ESP + 0x1ec]
    native_006e2045:
        FMUL st(0), ST(4)
    native_006e2047:
        FADDP ST(2), ST(0)
    native_006e2049:
        FXCH ST(1)
    native_006e204b:
        FSTP dword ptr [ESP + 0x188]
    native_006e2052:
        FLD dword ptr [ESP + 0x1e4]
    native_006e2059:
        FMUL st(0), ST(2)
    native_006e205b:
        FADDP ST(6), ST(0)
    native_006e205d:
        FLD dword ptr [ESP + 0x1e8]
    native_006e2064:
        FMUL dword ptr [ESP + 0x70]
    native_006e2068:
        FADDP ST(6), ST(0)
    native_006e206a:
        FLD dword ptr [ESP + 0x1ec]
    native_006e2071:
        FLD dword ptr [ESP + 0xc0]
    native_006e2078:
        FMUL ST(1), ST(0)
    native_006e207a:
        FXCH ST(1)
    native_006e207c:
        FADDP ST(7), ST(0)
    native_006e207e:
        FXCH ST(6)
    native_006e2080:
        FSTP dword ptr [ESP + 0x18c]
    native_006e2087:
        MOV EAX,dword ptr [ESP + 0x184]
    native_006e208e:
        MOV dword ptr [ESP + 0xdc],EAX
    native_006e2095:
        MOV EAX,dword ptr [ESP + 0x188]
    native_006e209c:
        MOV dword ptr [ESP + 0xe0],EAX
    native_006e20a3:
        MOV EAX,dword ptr [ESP + 0x18c]
    native_006e20aa:
        MOV dword ptr [ESP + 0xe4],EAX
    native_006e20b1:
        MOV EAX,0x3f800000
    native_006e20b6:
        MOV dword ptr [ESP + 0x1d8],EAX
    native_006e20bd:
        MOV dword ptr [ESP + 0x1dc],EBX
    native_006e20c4:
        MOV dword ptr [ESP + 0x1e0],ECX
    native_006e20cb:
        FLD dword ptr [ESP + 0x1d8]
    native_006e20d2:
        FMUL dword ptr [ESP + 0xb4]
    native_006e20d9:
        FADD dword ptr [ESP + 0x68]
    native_006e20dd:
        FLD dword ptr [ESP + 0x1dc]
    native_006e20e4:
        FMUL st(0), ST(6)
    native_006e20e6:
        FADDP ST(1), ST(0)
    native_006e20e8:
        FLD dword ptr [ESP + 0x1e0]
    native_006e20ef:
        FMUL st(0), ST(5)
    native_006e20f1:
        FADDP ST(1), ST(0)
    native_006e20f3:
        FSTP dword ptr [ESP + 0x178]
    native_006e20fa:
        FLD dword ptr [ESP + 0x1d8]
    native_006e2101:
        FMUL dword ptr [ESP + 0xac]
    native_006e2108:
        FADD dword ptr [ESP + 0x64]
    native_006e210c:
        FLD dword ptr [ESP + 0x1dc]
    native_006e2113:
        FMUL st(0), ST(2)
    native_006e2115:
        FADDP ST(1), ST(0)
    native_006e2117:
        FLD dword ptr [ESP + 0x1e0]
    native_006e211e:
        FMUL st(0), ST(4)
    native_006e2120:
        FADDP ST(1), ST(0)
    native_006e2122:
        FSTP dword ptr [ESP + 0x17c]
    native_006e2129:
        FLD dword ptr [ESP + 0x1d8]
    native_006e2130:
        FMULP ST(2), ST(0)
    native_006e2132:
        FXCH ST(1)
    native_006e2134:
        FADD dword ptr [ESP + 0x60]
    native_006e2138:
        FLD dword ptr [ESP + 0x1dc]
    native_006e213f:
        FLD dword ptr [ESP + 0x70]
    native_006e2143:
        FMUL ST(1), ST(0)
    native_006e2145:
        FXCH ST(1)
    native_006e2147:
        FADDP ST(2), ST(0)
    native_006e2149:
        FLD dword ptr [ESP + 0x1e0]
    native_006e2150:
        FMUL st(0), ST(7)
    native_006e2152:
        FADDP ST(2), ST(0)
    native_006e2154:
        FXCH ST(1)
    native_006e2156:
        FSTP dword ptr [ESP + 0x180]
    native_006e215d:
        MOV EBP,dword ptr [ESP + 0x178]
    native_006e2164:
        MOV dword ptr [ESP + 0x118],EBP
    native_006e216b:
        MOV EBP,dword ptr [ESP + 0x17c]
    native_006e2172:
        MOV dword ptr [ESP + 0x11c],EBP
    native_006e2179:
        MOV EBP,dword ptr [ESP + 0x180]
    native_006e2180:
        MOV dword ptr [ESP + 0x120],EBP
    native_006e2187:
        MOV dword ptr [ESP + 0x1cc],EAX
    native_006e218e:
        MOV dword ptr [ESP + 0x1d0],EBX
    native_006e2195:
        MOV dword ptr [ESP + 0x1d4],EDX
    native_006e219c:
        FLD dword ptr [ESP + 0x1cc]
    native_006e21a3:
        FMUL dword ptr [ESP + 0xb4]
    native_006e21aa:
        FADD dword ptr [ESP + 0x68]
    native_006e21ae:
        FLD dword ptr [ESP + 0x1d0]
    native_006e21b5:
        FMUL st(0), ST(6)
    native_006e21b7:
        FADDP ST(1), ST(0)
    native_006e21b9:
        FLD dword ptr [ESP + 0x1d4]
    native_006e21c0:
        FMUL st(0), ST(5)
    native_006e21c2:
        FADDP ST(1), ST(0)
    native_006e21c4:
        FSTP dword ptr [ESP + 0x16c]
    native_006e21cb:
        FLD dword ptr [ESP + 0x1cc]
    native_006e21d2:
        FMUL dword ptr [ESP + 0xac]
    native_006e21d9:
        FADD dword ptr [ESP + 0x64]
    native_006e21dd:
        FLD dword ptr [ESP + 0x1d0]
    native_006e21e4:
        FMUL st(0), ST(3)
    native_006e21e6:
        FADDP ST(1), ST(0)
    native_006e21e8:
        FLD dword ptr [ESP + 0x1d4]
    native_006e21ef:
        FMUL st(0), ST(4)
    native_006e21f1:
        FADDP ST(1), ST(0)
    native_006e21f3:
        FSTP dword ptr [ESP + 0x170]
    native_006e21fa:
        FLD dword ptr [ESP + 0x1cc]
    native_006e2201:
        FMUL dword ptr [ESP + 0xbc]
    native_006e2208:
        FADD dword ptr [ESP + 0x60]
    native_006e220c:
        FLD dword ptr [ESP + 0x1d0]
    native_006e2213:
        FMUL st(0), ST(2)
    native_006e2215:
        FADDP ST(1), ST(0)
    native_006e2217:
        FLD dword ptr [ESP + 0x1d4]
    native_006e221e:
        FMUL st(0), ST(7)
    native_006e2220:
        FADDP ST(1), ST(0)
    native_006e2222:
        FSTP dword ptr [ESP + 0x174]
    native_006e2229:
        MOV EBP,dword ptr [ESP + 0x16c]
    native_006e2230:
        MOV dword ptr [ESP + 0xe8],EBP
    native_006e2237:
        MOV EBP,dword ptr [ESP + 0x170]
    native_006e223e:
        MOV dword ptr [ESP + 0xec],EBP
    native_006e2245:
        MOV EBP,dword ptr [ESP + 0x174]
    native_006e224c:
        MOV dword ptr [ESP + 0xf0],EBP
    native_006e2253:
        MOV dword ptr [ESP + 0x1c0],EAX
    native_006e225a:
        MOV dword ptr [ESP + 0x1c4],EAX
    native_006e2261:
        MOV dword ptr [ESP + 0x1c8],ECX
    native_006e2268:
        FLD dword ptr [ESP + 0x1c0]
    native_006e226f:
        FMUL dword ptr [ESP + 0xb4]
    native_006e2276:
        FADD dword ptr [ESP + 0x68]
    native_006e227a:
        FLD dword ptr [ESP + 0x1c4]
    native_006e2281:
        FMUL st(0), ST(6)
    native_006e2283:
        FADDP ST(1), ST(0)
    native_006e2285:
        FLD dword ptr [ESP + 0x1c8]
    native_006e228c:
        FMUL st(0), ST(5)
    native_006e228e:
        FADDP ST(1), ST(0)
    native_006e2290:
        FSTP dword ptr [ESP + 0x160]
    native_006e2297:
        FLD dword ptr [ESP + 0x1c0]
    native_006e229e:
        FMUL dword ptr [ESP + 0xac]
    native_006e22a5:
        FADD dword ptr [ESP + 0x64]
    native_006e22a9:
        FLD dword ptr [ESP + 0x1c4]
    native_006e22b0:
        FMUL st(0), ST(3)
    native_006e22b2:
        FADDP ST(1), ST(0)
    native_006e22b4:
        FLD dword ptr [ESP + 0x1c8]
    native_006e22bb:
        FMUL st(0), ST(4)
    native_006e22bd:
        FADDP ST(1), ST(0)
    native_006e22bf:
        FSTP dword ptr [ESP + 0x164]
    native_006e22c6:
        FLD dword ptr [ESP + 0x1c0]
    native_006e22cd:
        FMUL dword ptr [ESP + 0xbc]
    native_006e22d4:
        FADD dword ptr [ESP + 0x60]
    native_006e22d8:
        FLD dword ptr [ESP + 0x1c4]
    native_006e22df:
        FMUL st(0), ST(2)
    native_006e22e1:
        FADDP ST(1), ST(0)
    native_006e22e3:
        FLD dword ptr [ESP + 0x1c8]
    native_006e22ea:
        FMUL st(0), ST(7)
    native_006e22ec:
        FADDP ST(1), ST(0)
    native_006e22ee:
        FSTP dword ptr [ESP + 0x168]
    native_006e22f5:
        MOV EBP,dword ptr [ESP + 0x160]
    native_006e22fc:
        MOV dword ptr [ESP + 0x124],EBP
    native_006e2303:
        MOV EBP,dword ptr [ESP + 0x164]
    native_006e230a:
        MOV dword ptr [ESP + 0x128],EBP
    native_006e2311:
        MOV EBP,dword ptr [ESP + 0x168]
    native_006e2318:
        MOV dword ptr [ESP + 0x12c],EBP
    native_006e231f:
        MOV dword ptr [ESP + 0x1b4],EAX
    native_006e2326:
        MOV dword ptr [ESP + 0x1b8],EAX
    native_006e232d:
        MOV dword ptr [ESP + 0x1bc],EDX
    native_006e2334:
        FLD dword ptr [ESP + 0x1b4]
    native_006e233b:
        FMUL dword ptr [ESP + 0xb4]
    native_006e2342:
        FADD dword ptr [ESP + 0x68]
    native_006e2346:
        FLD dword ptr [ESP + 0x1b8]
    native_006e234d:
        FMUL st(0), ST(6)
    native_006e234f:
        FADDP ST(1), ST(0)
    native_006e2351:
        FLD dword ptr [ESP + 0x1bc]
    native_006e2358:
        FMUL st(0), ST(5)
    native_006e235a:
        FADDP ST(1), ST(0)
    native_006e235c:
        FSTP dword ptr [ESP + 0x154]
    native_006e2363:
        FLD dword ptr [ESP + 0x1b4]
    native_006e236a:
        FMUL dword ptr [ESP + 0xac]
    native_006e2371:
        FADD dword ptr [ESP + 0x64]
    native_006e2375:
        FLD dword ptr [ESP + 0x1b8]
    native_006e237c:
        FMUL st(0), ST(3)
    native_006e237e:
        FADDP ST(1), ST(0)
    native_006e2380:
        FLD dword ptr [ESP + 0x1bc]
    native_006e2387:
        FMUL st(0), ST(4)
    native_006e2389:
        FADDP ST(1), ST(0)
    native_006e238b:
        FSTP dword ptr [ESP + 0x158]
    native_006e2392:
        FLD dword ptr [ESP + 0x1b4]
    native_006e2399:
        FMUL dword ptr [ESP + 0xbc]
    native_006e23a0:
        FADD dword ptr [ESP + 0x60]
    native_006e23a4:
        FLD dword ptr [ESP + 0x1b8]
    native_006e23ab:
        FMUL st(0), ST(2)
    native_006e23ad:
        FADDP ST(1), ST(0)
    native_006e23af:
        FLD dword ptr [ESP + 0x1bc]
    native_006e23b6:
        FMUL st(0), ST(7)
    native_006e23b8:
        FADDP ST(1), ST(0)
    native_006e23ba:
        FSTP dword ptr [ESP + 0x15c]
    native_006e23c1:
        MOV EBP,dword ptr [ESP + 0x154]
    native_006e23c8:
        MOV dword ptr [ESP + 0xf4],EBP
    native_006e23cf:
        MOV EBP,dword ptr [ESP + 0x158]
    native_006e23d6:
        MOV dword ptr [ESP + 0xf8],EBP
    native_006e23dd:
        MOV EBP,dword ptr [ESP + 0x15c]
    native_006e23e4:
        MOV dword ptr [ESP + 0xfc],EBP
    native_006e23eb:
        MOV EBP,dword ptr [ESP + 0x34]
    native_006e23ef:
        MOV dword ptr [ESP + 0x1a8],EBX
    native_006e23f6:
        MOV dword ptr [ESP + 0x1ac],EAX
    native_006e23fd:
        MOV dword ptr [ESP + 0x1b0],ECX
    native_006e2404:
        FLD dword ptr [ESP + 0x1a8]
    native_006e240b:
        FMUL dword ptr [ESP + 0xb4]
    native_006e2412:
        FADD dword ptr [ESP + 0x68]
    native_006e2416:
        FLD dword ptr [ESP + 0x1ac]
    native_006e241d:
        FMUL st(0), ST(6)
    native_006e241f:
        FADDP ST(1), ST(0)
    native_006e2421:
        FLD dword ptr [ESP + 0x1b0]
    native_006e2428:
        FMUL st(0), ST(5)
    native_006e242a:
        FADDP ST(1), ST(0)
    native_006e242c:
        FSTP dword ptr [ESP + 0x148]
    native_006e2433:
        FLD dword ptr [ESP + 0x1a8]
    native_006e243a:
        FMUL dword ptr [ESP + 0xac]
    native_006e2441:
        FADD dword ptr [ESP + 0x64]
    native_006e2445:
        FLD dword ptr [ESP + 0x1ac]
    native_006e244c:
        FMUL st(0), ST(3)
    native_006e244e:
        FADDP ST(1), ST(0)
    native_006e2450:
        FLD dword ptr [ESP + 0x1b0]
    native_006e2457:
        FMUL st(0), ST(4)
    native_006e2459:
        FADDP ST(1), ST(0)
    native_006e245b:
        FSTP dword ptr [ESP + 0x14c]
    native_006e2462:
        FLD dword ptr [ESP + 0x1a8]
    native_006e2469:
        FMUL dword ptr [ESP + 0xbc]
    native_006e2470:
        FADD dword ptr [ESP + 0x60]
    native_006e2474:
        FLD dword ptr [ESP + 0x1ac]
    native_006e247b:
        FMUL st(0), ST(2)
    native_006e247d:
        FADDP ST(1), ST(0)
    native_006e247f:
        FLD dword ptr [ESP + 0x1b0]
    native_006e2486:
        FMUL st(0), ST(7)
    native_006e2488:
        FADDP ST(1), ST(0)
    native_006e248a:
        FSTP dword ptr [ESP + 0x150]
    native_006e2491:
        MOV ECX,dword ptr [ESP + 0x148]
    native_006e2498:
        MOV dword ptr [ESP + 0x130],ECX
    native_006e249f:
        MOV ECX,dword ptr [ESP + 0x14c]
    native_006e24a6:
        MOV dword ptr [ESP + 0x134],ECX
    native_006e24ad:
        MOV ECX,dword ptr [ESP + 0x150]
    native_006e24b4:
        MOV dword ptr [ESP + 0x138],ECX
    native_006e24bb:
        MOV dword ptr [ESP + 0x19c],EBX
    native_006e24c2:
        MOV dword ptr [ESP + 0x1a0],EAX
    native_006e24c9:
        MOV EBX,dword ptr [ESP + 0x38]
    native_006e24cd:
        MOV dword ptr [ESP + 0x1a4],EDX
    native_006e24d4:
        FLD dword ptr [ESP + 0x19c]
    native_006e24db:
        FMUL dword ptr [ESP + 0xb4]
    native_006e24e2:
        FLD dword ptr [ESP + 0x68]
    native_006e24e6:
        FADDP ST(1), ST(0)
    native_006e24e8:
        FLD dword ptr [ESP + 0x1a0]
    native_006e24ef:
        FMULP ST(6), ST(0)
    native_006e24f1:
        FADDP ST(5), ST(0)
    native_006e24f3:
        FLD dword ptr [ESP + 0x1a4]
    native_006e24fa:
        FMULP ST(4), ST(0)
    native_006e24fc:
        FXCH ST(3)
    native_006e24fe:
        FADDP ST(4), ST(0)
    native_006e2500:
        FXCH ST(3)
    native_006e2502:
        FSTP dword ptr [ESP + 0x13c]
    native_006e2509:
        FLD dword ptr [ESP + 0x19c]
    native_006e2510:
        FMUL dword ptr [ESP + 0xac]
    native_006e2517:
        FLD dword ptr [ESP + 0x64]
    native_006e251b:
        FADDP ST(1), ST(0)
    native_006e251d:
        FLD dword ptr [ESP + 0x1a0]
    native_006e2524:
        FMULP ST(4), ST(0)
    native_006e2526:
        FADDP ST(3), ST(0)
    native_006e2528:
        FLD dword ptr [ESP + 0x1a4]
    native_006e252f:
        FMULP ST(1), ST(0)
    native_006e2531:
        FADDP ST(2), ST(0)
    native_006e2533:
        FXCH ST(1)
    native_006e2535:
        FSTP dword ptr [ESP + 0x140]
    native_006e253c:
        FLD dword ptr [ESP + 0x19c]
    native_006e2543:
        FMUL dword ptr [ESP + 0xbc]
    native_006e254a:
        FLD dword ptr [ESP + 0x60]
    native_006e254e:
        FADDP ST(1), ST(0)
    native_006e2550:
        FLD dword ptr [ESP + 0x1a0]
    native_006e2557:
        FMULP ST(2), ST(0)
    native_006e2559:
        FADDP ST(1), ST(0)
    native_006e255b:
        FLD dword ptr [ESP + 0x1a4]
    native_006e2562:
        FMULP ST(2), ST(0)
    native_006e2564:
        FADDP ST(1), ST(0)
    native_006e2566:
        FSTP dword ptr [ESP + 0x144]
    native_006e256d:
        MOV EAX,dword ptr [ESP + 0x13c]
    native_006e2574:
        MOV dword ptr [ESP + 0x100],EAX
    native_006e257b:
        MOV EAX,dword ptr [ESP + 0x140]
    native_006e2582:
        MOV dword ptr [ESP + 0x104],EAX
    native_006e2589:
        MOV ESI,dword ptr [ESP + 0x144]
    native_006e2590:
        MOV EAX,lrcGarageDecalInitialized
        MOVZX EAX,byte ptr [EAX]
    native_006e2597:
        TEST AL,0x1
    native_006e2599:
        MOV dword ptr [ESP + 0x108],ESI
    native_006e25a0:
        MOV dword ptr [ESP + 0xb0],EAX
    native_006e25a7:
        JNZ native_006e25ce
    native_006e25a9:
        OR EAX,0xffffff01
    native_006e25ae:
        MOV ECX,lrcGarageDecalMask
    native_006e25b3:
        PUSH EDX
        MOV EDX,lrcGarageDecalInitialized
        MOV byte ptr [EDX],AL
        POP EDX
    native_006e25b8:
        PUSH defaultAllocator
    native_006e25be:
        CALL lrcGarageConstructBitMask
    native_006e25c3:
        PUSH OFFSET lrcGarageReleaseDecalMask
    native_006e25c8:
        CALL lrcGarageAtExit
    native_006e25cd:
        POP ECX
    native_006e25ce:
        MOVZX EAX,byte ptr [ESP + 0x404]
    native_006e25d6:
        TEST EAX,EAX
    native_006e25d8:
        JNZ native_006e260a
    native_006e25da:
        MOVSX EDX,word ptr [ESP + 0x39c]
    native_006e25e2:
        MOVSX EAX,word ptr [ESP + 0x39e]
    native_006e25ea:
        IMUL EDX,EAX
    native_006e25ed:
        PUSH EAX
        MOV EAX,lrcGarageDecalMask
        CMP EDX,dword ptr [EAX + 4]
        POP EAX
    native_006e25f3:
        JLE native_006e260a
    native_006e25f5:
        PUSH EDX
    native_006e25f6:
        MOV ECX,lrcGarageDecalMask
    native_006e25fb:
        CALL lrcGarageResizeBitMask
    native_006e2600:
        MOV ECX,lrcGarageDecalMask
    native_006e2605:
        CALL lrcGarageClearBitMask
    native_006e260a:
        MOV EAX,0x7fffffff
    native_006e260f:
        MOV EDX,0x80000000
    native_006e2614:
        XOR ECX,ECX
    native_006e2616:
        MOV dword ptr [ESP + 0x268],EAX
    native_006e261d:
        FLDZ
    native_006e261f:
        MOV dword ptr [ESP + 0x270],EDX
    native_006e2626:
        MOV dword ptr [ESP + 0x26c],EAX
    native_006e262d:
        MOV dword ptr [ESP + 0x274],EDX
    native_006e2634:
        MOV dword ptr [ESP + 0x24],ECX
    native_006e2638:
        LEA ECX,[ESP + 0x384]
    native_006e263f:
        MOV ESI,dword ptr [ESP + 0x24]
    native_006e2643:
        MOV dword ptr [ESP + 0x28],EAX
    native_006e2647:
        MOV dword ptr [ESP + 0x2c],EDX
    native_006e264b:
        MOV dword ptr [ESP + 0x38],EBX
    native_006e264f:
        MOVZX EBX,byte ptr [ESP + 0x404]
    native_006e2657:
        MOV dword ptr [ESP + 0x34],EBP
    native_006e265b:
        MOVZX EBP,byte ptr [ESP + 0x400]
    native_006e2663:
        FSTP dword ptr [ESP + 0x30]
    native_006e2667:
        CMP ESI,dword ptr [EDI + 0x1c]
    native_006e266a:
        JNC native_006e48c5
    native_006e2670:
        LEA EAX,[ESI + ESI*0x1]
    native_006e2673:
        ADD EAX,ESI
    native_006e2675:
        MOV EDX,0x7f7fffff
    native_006e267a:
        MOV dword ptr [ESP + 0x24c],EDX
    native_006e2681:
        MOV ECX,0xff7fffff
    native_006e2686:
        MOV dword ptr [ESP + 0x250],EDX
    native_006e268d:
        MOV dword ptr [ESP + 0x254],EDX
    native_006e2694:
        MOV dword ptr [ESP + 0x280],0x7f7fffff
    native_006e269f:
        MOV dword ptr [ESP + 0x284],0x7f7fffff
    native_006e26aa:
        MOV dword ptr [ESP + 0x288],0x7f7fffff
    native_006e26b5:
        MOV dword ptr [ESP + 0x240],ECX
    native_006e26bc:
        MOV dword ptr [ESP + 0x244],ECX
    native_006e26c3:
        MOV dword ptr [ESP + 0x248],ECX
    native_006e26ca:
        MOV dword ptr [ESP + 0x28c],0xff7fffff
    native_006e26d5:
        MOV dword ptr [ESP + 0x290],0xff7fffff
    native_006e26e0:
        MOV dword ptr [ESP + 0x294],0xff7fffff
    native_006e26eb:
        MOV ECX,dword ptr [ESP + 0x2a8]
    native_006e26f2:
        TEST ECX,ECX
    native_006e26f4:
        JZ native_006e47a4
    native_006e26fa:
        XOR EDX,EDX
    native_006e26fc:
        ADD EAX,EAX
    native_006e26fe:
        MOV EBX,EAX
    native_006e2700:
        MOV dword ptr [ESP + 0x24],ESI
    native_006e2704:
        MOV EBP,EDX
    native_006e2706:
        MOV ESI,dword ptr [ESP + 0x34]
    native_006e270a:
        JMP native_006e2713
    native_006e270c:
        MOV ECX,dword ptr [ESP + 0x2a8]
    native_006e2713:
        MOV EDX,dword ptr [EDI + 0x10]
    native_006e2716:
        NEG EDX
    native_006e2718:
        IMUL EDX,ESI
    native_006e271b:
        ADD EDX,dword ptr [ESP + 0x2a4]
    native_006e2722:
        ADD ECX,EBX
    native_006e2724:
        MOVZX ECX,word ptr [ECX + EBP*0x2]
    native_006e2728:
        IMUL ECX,ESI
    native_006e272b:
        ADD EDX,ECX
    native_006e272d:
        PUSH 0x3
    native_006e272f:
        MOV ECX,dword ptr [ESP + 0x3c]
    native_006e2733:
        PUSH ECX
    native_006e2734:
        MOV ECX,dword ptr [ESP + 0xd8]
    native_006e273b:
        PUSH ECX
    native_006e273c:
        LEA ECX,[ESP + 0x2a4]
    native_006e2743:
        CALL lrcGarageDecodeVertex
    native_006e2748:
        FLD dword ptr [ESP + 0x298]
    native_006e274f:
        INC EBP
    native_006e2750:
        FLD dword ptr [ESP + 0x280]
    native_006e2757:
        FCOM ST(1)
    native_006e2759:
        FNSTSW AX
    native_006e275b:
        SAHF
    native_006e275c:
        FXCH ST(1)
    native_006e275e:
        JBE native_006e2762
    native_006e2760:
        FST ST(1)
    native_006e2762:
        FXCH ST(1)
    native_006e2764:
        FSTP dword ptr [ESP + 0x280]
    native_006e276b:
        FLD dword ptr [ESP + 0x28c]
    native_006e2772:
        FCOM ST(1)
    native_006e2774:
        FNSTSW AX
    native_006e2776:
        SAHF
    native_006e2777:
        JC native_006e277b
    native_006e2779:
        FST ST(1)
    native_006e277b:
        FSTP ST(0)
    native_006e277d:
        FSTP dword ptr [ESP + 0x28c]
    native_006e2784:
        FLD dword ptr [ESP + 0x29c]
    native_006e278b:
        FLD dword ptr [ESP + 0x284]
    native_006e2792:
        FCOM ST(1)
    native_006e2794:
        FNSTSW AX
    native_006e2796:
        SAHF
    native_006e2797:
        FXCH ST(1)
    native_006e2799:
        JBE native_006e279d
    native_006e279b:
        FST ST(1)
    native_006e279d:
        FXCH ST(1)
    native_006e279f:
        FSTP dword ptr [ESP + 0x284]
    native_006e27a6:
        FLD dword ptr [ESP + 0x290]
    native_006e27ad:
        FCOM ST(1)
    native_006e27af:
        FNSTSW AX
    native_006e27b1:
        SAHF
    native_006e27b2:
        JC native_006e27b6
    native_006e27b4:
        FST ST(1)
    native_006e27b6:
        FSTP ST(0)
    native_006e27b8:
        FSTP dword ptr [ESP + 0x290]
    native_006e27bf:
        FLD dword ptr [ESP + 0x2a0]
    native_006e27c6:
        FLD dword ptr [ESP + 0x288]
    native_006e27cd:
        FCOM ST(1)
    native_006e27cf:
        FNSTSW AX
    native_006e27d1:
        SAHF
    native_006e27d2:
        FXCH ST(1)
    native_006e27d4:
        JBE native_006e27d8
    native_006e27d6:
        FST ST(1)
    native_006e27d8:
        FXCH ST(1)
    native_006e27da:
        FSTP dword ptr [ESP + 0x288]
    native_006e27e1:
        FLD dword ptr [ESP + 0x294]
    native_006e27e8:
        FCOM ST(1)
    native_006e27ea:
        FNSTSW AX
    native_006e27ec:
        SAHF
    native_006e27ed:
        JC native_006e27f1
    native_006e27ef:
        FST ST(1)
    native_006e27f1:
        FSTP ST(0)
    native_006e27f3:
        CMP EBP,0x3
    native_006e27f6:
        FSTP dword ptr [ESP + 0x294]
    native_006e27fd:
        JC native_006e270c
    native_006e2803:
        MOV ESI,dword ptr [ESP + 0x24]
    native_006e2807:
        MOVZX EBX,byte ptr [ESP + 0x404]
    native_006e280f:
        MOVZX EBP,byte ptr [ESP + 0x400]
    native_006e2817:
        MOV EAX,dword ptr [ESP + 0xc4]
    native_006e281e:
        PUSH EAX
    native_006e281f:
        LEA ECX,[ESP + 0x284]
    native_006e2826:
        CALL lrcGarageBoxIntersects
    native_006e282b:
        MOVZX EAX,AL
    native_006e282e:
        TEST EAX,EAX
    native_006e2830:
        JZ native_006e2c80
    native_006e2836:
        XOR EAX,EAX
    native_006e2838:
        LEA EDX,[ESI + ESI*0x1]
    native_006e283b:
        ADD EDX,ESI
    native_006e283d:
        ADD EDX,EDX
    native_006e283f:
        XOR ECX,ECX
    native_006e2841:
        MOV EBP,EAX
    native_006e2843:
        MOV dword ptr [ESP + 0x48],ECX
    native_006e2847:
        XOR ECX,ECX
    native_006e2849:
        MOV EBX,ECX
    native_006e284b:
        MOV dword ptr [ESP + 0x3c],EDX
    native_006e284f:
        MOV EDI,dword ptr [ESP + 0x48]
    native_006e2853:
        MOV dword ptr [ESP + 0x24],ESI
    native_006e2857:
        MOV EDX,dword ptr [ESP + 0x2a8]
    native_006e285e:
        TEST EDX,EDX
    native_006e2860:
        JZ native_006e4787
    native_006e2866:
        ADD EDX,dword ptr [ESP + 0x3c]
    native_006e286a:
        MOVZX ESI,word ptr [EDX + EBP*0x2]
    native_006e286e:
        MOV EDX,dword ptr [ESP + 0x3dc]
    native_006e2875:
        SUB ESI,dword ptr [EDX + 0x10]
    native_006e2878:
        IMUL ESI,dword ptr [ESP + 0x34]
    native_006e287d:
        LEA EDX,[ESP + 0x378]
    native_006e2884:
        LEA ECX,[EDX + EDI*0x1]
    native_006e2887:
        MOV EDX,dword ptr [ESP + 0xc8]
    native_006e288e:
        ADD EDX,dword ptr [ESP + 0x2a4]
    native_006e2895:
        ADD EDX,ESI
    native_006e2897:
        PUSH 0x3
    native_006e2899:
        MOV EAX,dword ptr [ESP + 0x3c]
    native_006e289d:
        PUSH EAX
    native_006e289e:
        MOV EAX,dword ptr [ESP + 0xd8]
    native_006e28a5:
        PUSH EAX
    native_006e28a6:
        CALL lrcGarageDecodeVertex
    native_006e28ab:
        LEA EDX,[ESP + 0x330]
    native_006e28b2:
        LEA ECX,[EDX + EBX*0x1]
    native_006e28b5:
        MOV EDX,dword ptr [ESP + 0xd8]
    native_006e28bc:
        ADD EDX,dword ptr [ESP + 0x2a4]
    native_006e28c3:
        ADD EDX,ESI
    native_006e28c5:
        PUSH 0x2
    native_006e28c7:
        MOV ESI,dword ptr [ESP + 0xd8]
    native_006e28ce:
        PUSH ESI
    native_006e28cf:
        MOV ESI,dword ptr [ESP + 0xd4]
    native_006e28d6:
        PUSH ESI
    native_006e28d7:
        CALL lrcGarageDecodeVertex
    native_006e28dc:
        ADD EDI,0xc
    native_006e28df:
        ADD EBX,0x8
    native_006e28e2:
        INC EBP
    native_006e28e3:
        CMP EBP,0x3
    native_006e28e6:
        JC native_006e2857
    native_006e28ec:
        MOV ESI,dword ptr [ESP + 0x24]
    native_006e28f0:
        MOVZX EBX,byte ptr [ESP + 0x404]
    native_006e28f8:
        MOVZX EBP,byte ptr [ESP + 0x400]
    native_006e2900:
        MOV EDI,dword ptr [ESP + 0x3dc]
    native_006e2907:
        MOV EAX,dword ptr [ESP + 0x414]
    native_006e290e:
        CMP EAX,0x1
    native_006e2911:
        JZ native_006e2a4b
    native_006e2917:
        FLD dword ptr [ESP + 0x384]
    native_006e291e:
        MOV EDX,dword ptr [ESP + 0x4c]
    native_006e2922:
        FSUB dword ptr [ESP + 0x378]
    native_006e2929:
        FLD dword ptr [ESP + 0x388]
    native_006e2930:
        FSUB dword ptr [ESP + 0x37c]
    native_006e2937:
        FLD ST(0)
    native_006e2939:
        FLD dword ptr [ESP + 0x38c]
    native_006e2940:
        FSUB dword ptr [ESP + 0x380]
    native_006e2947:
        FLD dword ptr [ESP + 0x390]
    native_006e294e:
        FLD ST(1)
    native_006e2950:
        FXCH ST(1)
    native_006e2952:
        FSUB dword ptr [ESP + 0x378]
    native_006e2959:
        FMUL ST(2), ST(0)
    native_006e295b:
        FMULP ST(4), ST(0)
    native_006e295d:
        FLD dword ptr [ESP + 0x394]
    native_006e2964:
        FSUB dword ptr [ESP + 0x37c]
    native_006e296b:
        FLD dword ptr [ESP + 0x398]
    native_006e2972:
        FXCH ST(1)
    native_006e2974:
        FMUL ST(2), ST(0)
    native_006e2976:
        FXCH ST(1)
    native_006e2978:
        FSUB dword ptr [ESP + 0x380]
    native_006e297f:
        FMUL ST(4), ST(0)
    native_006e2981:
        FXCH ST(2)
    native_006e2983:
        FSUBP ST(4), ST(0)
    native_006e2985:
        FXCH ST(1)
    native_006e2987:
        FMUL st(0), ST(5)
    native_006e2989:
        FSUBP ST(2), ST(0)
    native_006e298b:
        FMULP ST(4), ST(0)
    native_006e298d:
        FXCH ST(2)
    native_006e298f:
        FSUBP ST(3), ST(0)
    native_006e2991:
        FST dword ptr [ESP + 0x21c]
    native_006e2998:
        FXCH ST(1)
    native_006e299a:
        FST dword ptr [ESP + 0x220]
    native_006e29a1:
        FXCH ST(2)
    native_006e29a3:
        FST dword ptr [ESP + 0x224]
    native_006e29aa:
        FLD dword ptr [EDX]
    native_006e29ac:
        FMULP ST(2), ST(0)
    native_006e29ae:
        FLD dword ptr [EDX + 0xc]
    native_006e29b1:
        FMULP ST(3), ST(0)
    native_006e29b3:
        FXCH ST(2)
    native_006e29b5:
        FADDP ST(1), ST(0)
    native_006e29b7:
        FLD dword ptr [EDX + 0x18]
    native_006e29ba:
        FMULP ST(2), ST(0)
    native_006e29bc:
        FADDP ST(1), ST(0)
    native_006e29be:
        FSTP dword ptr [ESP + 0x210]
    native_006e29c5:
        FLD dword ptr [EDX + 0x4]
    native_006e29c8:
        FMUL dword ptr [ESP + 0x21c]
    native_006e29cf:
        FLD dword ptr [EDX + 0x10]
    native_006e29d2:
        FMUL dword ptr [ESP + 0x220]
    native_006e29d9:
        FADDP ST(1), ST(0)
    native_006e29db:
        FLD dword ptr [EDX + 0x1c]
    native_006e29de:
        FMUL dword ptr [ESP + 0x224]
    native_006e29e5:
        FADDP ST(1), ST(0)
    native_006e29e7:
        FSTP dword ptr [ESP + 0x214]
    native_006e29ee:
        FLD dword ptr [EDX + 0x8]
    native_006e29f1:
        FMUL dword ptr [ESP + 0x21c]
    native_006e29f8:
        FLD dword ptr [EDX + 0x14]
    native_006e29fb:
        FMUL dword ptr [ESP + 0x220]
    native_006e2a02:
        FADDP ST(1), ST(0)
    native_006e2a04:
        FLD dword ptr [EDX + 0x20]
    native_006e2a07:
        FMUL dword ptr [ESP + 0x224]
    native_006e2a0e:
        FADDP ST(1), ST(0)
    native_006e2a10:
        FST dword ptr [ESP + 0x218]
    native_006e2a17:
        FLD dword ptr [lrcGarageFloat00904904]
    native_006e2a1d:
        FCOM ST(1)
    native_006e2a1f:
        FNSTSW AX
    native_006e2a21:
        SAHF
    native_006e2a22:
        JNC native_006e2a34
    native_006e2a24:
        MOV EAX,dword ptr [ESP + 0x414]
    native_006e2a2b:
        CMP EAX,0x2
    native_006e2a2e:
        JZ native_006e4b42
    native_006e2a34:
        FCOMPP
    native_006e2a36:
        FNSTSW AX
    native_006e2a38:
        SAHF
    native_006e2a39:
        JBE native_006e2a4b
    native_006e2a3b:
        MOV EAX,dword ptr [ESP + 0x414]
    native_006e2a42:
        CMP EAX,0x3
    native_006e2a45:
        JZ native_006e2c80
    native_006e2a4b:
        MOV EAX,0x7f7fffff
    native_006e2a50:
        MOV EDX,0xff7fffff
    native_006e2a55:
        TEST EBP,EBP
    native_006e2a57:
        MOV dword ptr [ESP + 0x208],EAX
    native_006e2a5e:
        MOV dword ptr [ESP + 0x20c],EAX
    native_006e2a65:
        MOV dword ptr [ESP + 0x258],0x7f7fffff
    native_006e2a70:
        MOV dword ptr [ESP + 0x25c],0x7f7fffff
    native_006e2a7b:
        MOV dword ptr [ESP + 0x200],EDX
    native_006e2a82:
        MOV dword ptr [ESP + 0x204],EDX
    native_006e2a89:
        MOV dword ptr [ESP + 0x260],0xff7fffff
    native_006e2a94:
        MOV dword ptr [ESP + 0x264],0xff7fffff
    native_006e2a9f:
        JNZ native_006e2c86
    native_006e2aa5:
        XOR EAX,EAX
    native_006e2aa7:
        MOV EBX,EAX
    native_006e2aa9:
        LEA EBP,[ESP + 0x390]
    native_006e2ab0:
        MOV dword ptr [ESP + 0x24],ESI
    native_006e2ab4:
        LEA ESI,[ESP + 0x384]
    native_006e2abb:
        LEA EDI,[ESP + 0x10c]
    native_006e2ac2:
        LEA EAX,[EDI + EBX*0x1]
    native_006e2ac5:
        LEA ECX,[ESP + 0xdc]
    native_006e2acc:
        LEA EDX,[ECX + EBX*0x1]
    native_006e2acf:
        LEA EDI,[ESP + 0x234]
    native_006e2ad6:
        LEA ECX,[ESP + 0x238]
    native_006e2add:
        PUSH ECX
    native_006e2ade:
        PUSH EDI
    native_006e2adf:
        PUSH EDX
    native_006e2ae0:
        MOV EDX,ESI
    native_006e2ae2:
        PUSH EAX
    native_006e2ae3:
        PUSH EBP
    native_006e2ae4:
        LEA ECX,[ESP + 0x38c]
    native_006e2aeb:
        CALL lrcGarageRayTriangle
    native_006e2af0:
        FCOMP dword ptr [lrcGarageFloat0090490c]
    native_006e2af6:
        FNSTSW AX
    native_006e2af8:
        SAHF
    native_006e2af9:
        JNC native_006e2bbf
    native_006e2aff:
        FLD dword ptr [ESP + 0x330]
    native_006e2b06:
        FLD dword ptr [ESP + 0x234]
    native_006e2b0d:
        FLD dword ptr [ESP + 0x238]
    native_006e2b14:
        FLD dword ptr [ESP + 0x338]
    native_006e2b1b:
        FSUB st(0), ST(3)
    native_006e2b1d:
        FMUL st(0), ST(2)
    native_006e2b1f:
        FADD st(0), ST(3)
    native_006e2b21:
        FLD dword ptr [ESP + 0x340]
    native_006e2b28:
        FSUBRP ST(4), ST(0)
    native_006e2b2a:
        FXCH ST(1)
    native_006e2b2c:
        FMUL ST(3), ST(0)
    native_006e2b2e:
        FXCH ST(3)
    native_006e2b30:
        FADDP ST(1), ST(0)
    native_006e2b32:
        FLD dword ptr [ESP + 0x334]
    native_006e2b39:
        FLD dword ptr [ESP + 0x33c]
    native_006e2b40:
        FSUB st(0), ST(1)
    native_006e2b42:
        FMULP ST(3), ST(0)
    native_006e2b44:
        FADD ST(2), ST(0)
    native_006e2b46:
        FLD dword ptr [ESP + 0x344]
    native_006e2b4d:
        FSUBRP ST(1), ST(0)
    native_006e2b4f:
        FMULP ST(3), ST(0)
    native_006e2b51:
        FXCH ST(2)
    native_006e2b53:
        FADDP ST(1), ST(0)
    native_006e2b55:
        FLD dword ptr [ESP + 0x258]
    native_006e2b5c:
        FCOM ST(2)
    native_006e2b5e:
        FNSTSW AX
    native_006e2b60:
        SAHF
    native_006e2b61:
        FXCH ST(2)
    native_006e2b63:
        JBE native_006e2b67
    native_006e2b65:
        FST ST(2)
    native_006e2b67:
        FXCH ST(2)
    native_006e2b69:
        FSTP dword ptr [ESP + 0x258]
    native_006e2b70:
        FLD dword ptr [ESP + 0x260]
    native_006e2b77:
        FCOM ST(2)
    native_006e2b79:
        FNSTSW AX
    native_006e2b7b:
        SAHF
    native_006e2b7c:
        JC native_006e2b80
    native_006e2b7e:
        FST ST(2)
    native_006e2b80:
        FSTP ST(0)
    native_006e2b82:
        FXCH ST(1)
    native_006e2b84:
        FSTP dword ptr [ESP + 0x260]
    native_006e2b8b:
        FLD dword ptr [ESP + 0x25c]
    native_006e2b92:
        FCOM ST(1)
    native_006e2b94:
        FNSTSW AX
    native_006e2b96:
        SAHF
    native_006e2b97:
        FXCH ST(1)
    native_006e2b99:
        JBE native_006e2b9d
    native_006e2b9b:
        FST ST(1)
    native_006e2b9d:
        FXCH ST(1)
    native_006e2b9f:
        FSTP dword ptr [ESP + 0x25c]
    native_006e2ba6:
        FLD dword ptr [ESP + 0x264]
    native_006e2bad:
        FCOM ST(1)
    native_006e2baf:
        FNSTSW AX
    native_006e2bb1:
        SAHF
    native_006e2bb2:
        JC native_006e2bb6
    native_006e2bb4:
        FST ST(1)
    native_006e2bb6:
        FSTP ST(0)
    native_006e2bb8:
        FSTP dword ptr [ESP + 0x264]
    native_006e2bbf:
        ADD EBX,0xc
    native_006e2bc2:
        CMP EBX,0x30
    native_006e2bc5:
        JC native_006e2abb
    native_006e2bcb:
        MOV ESI,dword ptr [ESP + 0x24]
    native_006e2bcf:
        MOVZX EBX,byte ptr [ESP + 0x404]
    native_006e2bd7:
        MOVZX EBP,byte ptr [ESP + 0x400]
    native_006e2bdf:
        MOV EDI,dword ptr [ESP + 0x3dc]
    native_006e2be6:
        FLD dword ptr [ESP + 0x258]
    native_006e2bed:
        FCOMP dword ptr [ESP + 0x260]
    native_006e2bf4:
        FNSTSW AX
    native_006e2bf6:
        SAHF
    native_006e2bf7:
        JA native_006e2c0c
    native_006e2bf9:
        FLD dword ptr [ESP + 0x25c]
    native_006e2c00:
        FCOMP dword ptr [ESP + 0x264]
    native_006e2c07:
        FNSTSW AX
    native_006e2c09:
        SAHF
    native_006e2c0a:
        JBE native_006e2c13
    native_006e2c0c:
        MOV EAX,0x1
    native_006e2c11:
        JMP native_006e2c15
    native_006e2c13:
        XOR EAX,EAX
    native_006e2c15:
        TEST EAX,EAX
    native_006e2c17:
        JNZ native_006e2c80
    native_006e2c19:
        FLD dword ptr [ESP + 0x260]
    native_006e2c20:
        XOR ECX,ECX
    native_006e2c22:
        FSUB dword ptr [ESP + 0x258]
    native_006e2c29:
        FMUL st(0), ST(0)
    native_006e2c2b:
        FLD dword ptr [ESP + 0x264]
    native_006e2c32:
        FSUB dword ptr [ESP + 0x25c]
    native_006e2c39:
        FMUL st(0), ST(0)
    native_006e2c3b:
        FADDP ST(1), ST(0)
    native_006e2c3d:
        FSQRT
    native_006e2c3f:
        FADD dword ptr [lrcGarageFloat00904904]
    native_006e2c45:
        FSTP dword ptr [ESP + 0x1fc]
    native_006e2c4c:
        MOV EDX,dword ptr [ESP + 0x1fc]
    native_006e2c53:
        AND EDX,0x7fffffff
    native_006e2c59:
        MOV dword ptr [ESP + 0x1fc],EDX
    native_006e2c60:
        FLD dword ptr [ESP + 0x1fc]
    native_006e2c67:
        FCOMP dword ptr [lrcGarageFloat0090491c]
    native_006e2c6d:
        FNSTSW AX
    native_006e2c6f:
        SAHF
    native_006e2c70:
        MOV EAX,0x1
    native_006e2c75:
        JC native_006e2c79
    native_006e2c77:
        MOV EAX,ECX
    native_006e2c79:
        MOVZX EAX,AL
    native_006e2c7c:
        TEST EAX,EAX
    native_006e2c7e:
        JZ native_006e2c86
    native_006e2c80:
        INC ESI
    native_006e2c81:
        JMP native_006e2667
    native_006e2c86:
        FLD dword ptr [ESP + 0x334]
    native_006e2c8d:
        FCOM dword ptr [ESP + 0x33c]
    native_006e2c94:
        FNSTSW AX
    native_006e2c96:
        SAHF
    native_006e2c97:
        JBE native_006e2d3a
    native_006e2c9d:
        FSTP ST(0)
    native_006e2c9f:
        MOV dword ptr [ESP + 0x24],ESI
    native_006e2ca3:
        MOV EAX,dword ptr [ESP + 0x378]
    native_006e2caa:
        MOV EDX,dword ptr [ESP + 0x37c]
    native_006e2cb1:
        MOV ECX,dword ptr [ESP + 0x380]
    native_006e2cb8:
        MOV ESI,dword ptr [ESP + 0x384]
    native_006e2cbf:
        MOV dword ptr [ESP + 0x378],ESI
    native_006e2cc6:
        MOV ESI,dword ptr [ESP + 0x388]
    native_006e2ccd:
        MOV dword ptr [ESP + 0x37c],ESI
    native_006e2cd4:
        MOV ESI,dword ptr [ESP + 0x38c]
    native_006e2cdb:
        MOV dword ptr [ESP + 0x380],ESI
    native_006e2ce2:
        MOV ESI,dword ptr [ESP + 0x24]
    native_006e2ce6:
        MOV dword ptr [ESP + 0x384],EAX
    native_006e2ced:
        MOV EAX,dword ptr [ESP + 0x338]
    native_006e2cf4:
        MOV dword ptr [ESP + 0x388],EDX
    native_006e2cfb:
        MOV dword ptr [ESP + 0x38c],ECX
    native_006e2d02:
        MOV EDX,dword ptr [ESP + 0x330]
    native_006e2d09:
        MOV ECX,dword ptr [ESP + 0x334]
    native_006e2d10:
        MOV dword ptr [ESP + 0x330],EAX
    native_006e2d17:
        MOV EAX,dword ptr [ESP + 0x33c]
    native_006e2d1e:
        FLD dword ptr [ESP + 0x33c]
    native_006e2d25:
        MOV dword ptr [ESP + 0x334],EAX
    native_006e2d2c:
        MOV dword ptr [ESP + 0x338],EDX
    native_006e2d33:
        MOV dword ptr [ESP + 0x33c],ECX
    native_006e2d3a:
        FLD dword ptr [ESP + 0x344]
    native_006e2d41:
        FXCH ST(1)
    native_006e2d43:
        FCOMP ST(1)
    native_006e2d45:
        FNSTSW AX
    native_006e2d47:
        SAHF
    native_006e2d48:
        JBE native_006e2deb
    native_006e2d4e:
        FSTP ST(0)
    native_006e2d50:
        MOV dword ptr [ESP + 0x24],ESI
    native_006e2d54:
        MOV EAX,dword ptr [ESP + 0x378]
    native_006e2d5b:
        MOV EDX,dword ptr [ESP + 0x37c]
    native_006e2d62:
        MOV ECX,dword ptr [ESP + 0x380]
    native_006e2d69:
        MOV ESI,dword ptr [ESP + 0x390]
    native_006e2d70:
        MOV dword ptr [ESP + 0x378],ESI
    native_006e2d77:
        MOV ESI,dword ptr [ESP + 0x394]
    native_006e2d7e:
        MOV dword ptr [ESP + 0x37c],ESI
    native_006e2d85:
        MOV ESI,dword ptr [ESP + 0x398]
    native_006e2d8c:
        MOV dword ptr [ESP + 0x380],ESI
    native_006e2d93:
        MOV ESI,dword ptr [ESP + 0x24]
    native_006e2d97:
        MOV dword ptr [ESP + 0x390],EAX
    native_006e2d9e:
        MOV EAX,dword ptr [ESP + 0x340]
    native_006e2da5:
        MOV dword ptr [ESP + 0x394],EDX
    native_006e2dac:
        MOV dword ptr [ESP + 0x398],ECX
    native_006e2db3:
        MOV EDX,dword ptr [ESP + 0x330]
    native_006e2dba:
        MOV ECX,dword ptr [ESP + 0x334]
    native_006e2dc1:
        FLD dword ptr [ESP + 0x334]
    native_006e2dc8:
        MOV dword ptr [ESP + 0x330],EAX
    native_006e2dcf:
        MOV EAX,dword ptr [ESP + 0x344]
    native_006e2dd6:
        MOV dword ptr [ESP + 0x334],EAX
    native_006e2ddd:
        MOV dword ptr [ESP + 0x340],EDX
    native_006e2de4:
        MOV dword ptr [ESP + 0x344],ECX
    native_006e2deb:
        FCOM dword ptr [ESP + 0x33c]
    native_006e2df2:
        FNSTSW AX
    native_006e2df4:
        SAHF
    native_006e2df5:
        JNC native_006e2e98
    native_006e2dfb:
        FSTP ST(0)
    native_006e2dfd:
        MOV dword ptr [ESP + 0x24],ESI
    native_006e2e01:
        MOV EAX,dword ptr [ESP + 0x384]
    native_006e2e08:
        MOV EDX,dword ptr [ESP + 0x388]
    native_006e2e0f:
        MOV ECX,dword ptr [ESP + 0x38c]
    native_006e2e16:
        MOV ESI,dword ptr [ESP + 0x390]
    native_006e2e1d:
        MOV dword ptr [ESP + 0x384],ESI
    native_006e2e24:
        MOV ESI,dword ptr [ESP + 0x394]
    native_006e2e2b:
        MOV dword ptr [ESP + 0x388],ESI
    native_006e2e32:
        MOV ESI,dword ptr [ESP + 0x398]
    native_006e2e39:
        MOV dword ptr [ESP + 0x38c],ESI
    native_006e2e40:
        MOV ESI,dword ptr [ESP + 0x24]
    native_006e2e44:
        MOV dword ptr [ESP + 0x390],EAX
    native_006e2e4b:
        MOV EAX,dword ptr [ESP + 0x340]
    native_006e2e52:
        MOV dword ptr [ESP + 0x394],EDX
    native_006e2e59:
        MOV EDX,dword ptr [ESP + 0x338]
    native_006e2e60:
        MOV dword ptr [ESP + 0x398],ECX
    native_006e2e67:
        MOV ECX,dword ptr [ESP + 0x33c]
    native_006e2e6e:
        FLD dword ptr [ESP + 0x33c]
    native_006e2e75:
        MOV dword ptr [ESP + 0x338],EAX
    native_006e2e7c:
        MOV EAX,dword ptr [ESP + 0x344]
    native_006e2e83:
        MOV dword ptr [ESP + 0x33c],EAX
    native_006e2e8a:
        MOV dword ptr [ESP + 0x340],EDX
    native_006e2e91:
        MOV dword ptr [ESP + 0x344],ECX
    native_006e2e98:
        MOV ECX,dword ptr [ESP + 0x3d0]
    native_006e2e9f:
        MOVSX EDX,word ptr [ESP + 0x2f0]
    native_006e2ea7:
        FLD dword ptr [ECX]
    native_006e2ea9:
        MOV dword ptr [ESP + 0x10],EDX
    native_006e2ead:
        FILD dword ptr [ESP + 0x10]
    native_006e2eb1:
        FMUL ST(1), ST(0)
    native_006e2eb3:
        FXCH ST(1)
    native_006e2eb5:
        FNSTCW word ptr [ESP]
    native_006e2eb8:
        MOVZX EAX,word ptr [ESP]
    native_006e2ebc:
        OR EAX,0xc00
    native_006e2ec1:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e2ec5:
        FLDCW word ptr [ESP + 0x8]
    native_006e2ec9:
        FISTP dword ptr [ESP + 0x18]
    native_006e2ecd:
        FLDCW word ptr [ESP]
    native_006e2ed0:
        MOV EAX,dword ptr [ESP + 0x18]
    native_006e2ed4:
        MOV dword ptr [ESP + 0x48],EAX
    native_006e2ed8:
        FLD dword ptr [ECX + 0x8]
    native_006e2edb:
        FMULP ST(1), ST(0)
    native_006e2edd:
        FNSTCW word ptr [ESP]
    native_006e2ee0:
        MOVZX EAX,word ptr [ESP]
    native_006e2ee4:
        OR EAX,0xc00
    native_006e2ee9:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e2eed:
        FLDCW word ptr [ESP + 0x8]
    native_006e2ef1:
        FISTP dword ptr [ESP + 0x18]
    native_006e2ef5:
        FLDCW word ptr [ESP]
    native_006e2ef8:
        MOV EDX,dword ptr [ESP + 0x18]
    native_006e2efc:
        MOVSX EAX,word ptr [ESP + 0x2f2]
    native_006e2f04:
        FLD dword ptr [ECX + 0x4]
    native_006e2f07:
        MOV dword ptr [ESP + 0x10],EAX
    native_006e2f0b:
        FILD dword ptr [ESP + 0x10]
    native_006e2f0f:
        FMUL ST(1), ST(0)
    native_006e2f11:
        FXCH ST(1)
    native_006e2f13:
        FNSTCW word ptr [ESP]
    native_006e2f16:
        MOVZX EAX,word ptr [ESP]
    native_006e2f1a:
        OR EAX,0xc00
    native_006e2f1f:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e2f23:
        FLDCW word ptr [ESP + 0x8]
    native_006e2f27:
        FISTP dword ptr [ESP + 0x18]
    native_006e2f2b:
        FLDCW word ptr [ESP]
    native_006e2f2e:
        MOV EAX,dword ptr [ESP + 0x18]
    native_006e2f32:
        MOV dword ptr [ESP + 0x44],EAX
    native_006e2f36:
        FLD dword ptr [ECX + 0xc]
    native_006e2f39:
        FMULP ST(1), ST(0)
    native_006e2f3b:
        FNSTCW word ptr [ESP]
    native_006e2f3e:
        MOVZX EAX,word ptr [ESP]
    native_006e2f42:
        OR EAX,0xc00
    native_006e2f47:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e2f4b:
        FLDCW word ptr [ESP + 0x8]
    native_006e2f4f:
        FISTP dword ptr [ESP + 0x18]
    native_006e2f53:
        FLDCW word ptr [ESP]
    native_006e2f56:
        MOV ECX,dword ptr [ESP + 0x18]
    native_006e2f5a:
        MOVSX EAX,word ptr [ESP + 0x39e]
    native_006e2f62:
        MOV dword ptr [ESP + 0x40],EAX
    native_006e2f66:
        TEST EBP,EBP
    native_006e2f68:
        FLD dword ptr [ESP + 0x334]
    native_006e2f6f:
        JZ native_006e2fc8
    native_006e2f71:
        MOV dword ptr [ESP + 0x10],EAX
    native_006e2f75:
        FILD dword ptr [ESP + 0x10]
    native_006e2f79:
        FMUL ST(1), ST(0)
    native_006e2f7b:
        FXCH ST(1)
    native_006e2f7d:
        FNSTCW word ptr [ESP]
    native_006e2f80:
        MOVZX EAX,word ptr [ESP]
    native_006e2f84:
        OR EAX,0xc00
    native_006e2f89:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e2f8d:
        FLDCW word ptr [ESP + 0x8]
    native_006e2f91:
        FISTP dword ptr [ESP + 0x18]
    native_006e2f95:
        FLDCW word ptr [ESP]
    native_006e2f98:
        MOV EAX,dword ptr [ESP + 0x18]
    native_006e2f9c:
        FMULP ST(1), ST(0)
    native_006e2f9e:
        MOV dword ptr [ESP + 0x40],EAX
    native_006e2fa2:
        FNSTCW word ptr [ESP]
    native_006e2fa5:
        MOVZX EAX,word ptr [ESP]
    native_006e2fa9:
        OR EAX,0xc00
    native_006e2fae:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e2fb2:
        FLDCW word ptr [ESP + 0x8]
    native_006e2fb6:
        FISTP dword ptr [ESP + 0x18]
    native_006e2fba:
        FLDCW word ptr [ESP]
    native_006e2fbd:
        MOV EAX,dword ptr [ESP + 0x18]
    native_006e2fc1:
        INC EAX
    native_006e2fc2:
        MOV dword ptr [ESP + 0x3c],EAX
    native_006e2fc6:
        JMP native_006e3045
    native_006e2fc8:
        FLD dword ptr [ESP + 0x25c]
    native_006e2fcf:
        FCOM ST(1)
    native_006e2fd1:
        FNSTSW AX
    native_006e2fd3:
        SAHF
    native_006e2fd4:
        JC native_006e2fd8
    native_006e2fd6:
        FST ST(1)
    native_006e2fd8:
        FSTP ST(0)
    native_006e2fda:
        MOV EAX,dword ptr [ESP + 0x40]
    native_006e2fde:
        MOV dword ptr [ESP + 0x10],EAX
    native_006e2fe2:
        FILD dword ptr [ESP + 0x10]
    native_006e2fe6:
        FMUL ST(1), ST(0)
    native_006e2fe8:
        FXCH ST(1)
    native_006e2fea:
        FNSTCW word ptr [ESP]
    native_006e2fed:
        MOVZX EAX,word ptr [ESP]
    native_006e2ff1:
        OR EAX,0xc00
    native_006e2ff6:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e2ffa:
        FLDCW word ptr [ESP + 0x8]
    native_006e2ffe:
        FISTP dword ptr [ESP + 0x18]
    native_006e3002:
        FLDCW word ptr [ESP]
    native_006e3005:
        MOV EAX,dword ptr [ESP + 0x18]
    native_006e3009:
        MOV dword ptr [ESP + 0x40],EAX
    native_006e300d:
        FLD dword ptr [ESP + 0x264]
    native_006e3014:
        FCOM ST(2)
    native_006e3016:
        FNSTSW AX
    native_006e3018:
        SAHF
    native_006e3019:
        JA native_006e301d
    native_006e301b:
        FST ST(2)
    native_006e301d:
        FSTP ST(0)
    native_006e301f:
        FMULP ST(1), ST(0)
    native_006e3021:
        FNSTCW word ptr [ESP]
    native_006e3024:
        MOVZX EAX,word ptr [ESP]
    native_006e3028:
        OR EAX,0xc00
    native_006e302d:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e3031:
        FLDCW word ptr [ESP + 0x8]
    native_006e3035:
        FISTP dword ptr [ESP + 0x18]
    native_006e3039:
        FLDCW word ptr [ESP]
    native_006e303c:
        MOV EAX,dword ptr [ESP + 0x18]
    native_006e3040:
        INC EAX
    native_006e3041:
        MOV dword ptr [ESP + 0x3c],EAX
    native_006e3045:
        TEST EBX,EBX
    native_006e3047:
        JNZ native_006e3051
    native_006e3049:
        DEC dword ptr [ESP + 0x40]
    native_006e304d:
        INC dword ptr [ESP + 0x3c]
    native_006e3051:
        MOV EAX,dword ptr [ESP + 0x40]
    native_006e3055:
        CMP EAX,dword ptr [ESP + 0x26c]
    native_006e305c:
        JGE native_006e3065
    native_006e305e:
        MOV dword ptr [ESP + 0x26c],EAX
    native_006e3065:
        MOV EAX,dword ptr [ESP + 0x3c]
    native_006e3069:
        LEA EAX,[EAX + 0x1]
    native_006e306c:
        CMP EAX,dword ptr [ESP + 0x274]
    native_006e3073:
        JLE native_006e307c
    native_006e3075:
        MOV dword ptr [ESP + 0x274],EAX
    native_006e307c:
        DEC EDX
    native_006e307d:
        DEC ECX
    native_006e307e:
        MOV dword ptr [ESP + 0x84],ECX
    native_006e3085:
        MOV dword ptr [ESP + 0xb0],EDX
    native_006e308c:
        MOV dword ptr [ESP + 0x24],ESI
    native_006e3090:
        JMP native_006e30a6
    native_006e3092:
        MOVZX EBX,byte ptr [ESP + 0x404]
    native_006e309a:
        MOVZX EBP,byte ptr [ESP + 0x400]
    native_006e30a2:
        INC dword ptr [ESP + 0x40]
    native_006e30a6:
        MOV EDX,dword ptr [ESP + 0x3c]
    native_006e30aa:
        MOV EAX,dword ptr [ESP + 0x40]
    native_006e30ae:
        CMP EAX,EDX
    native_006e30b0:
        JGE native_006e4777
    native_006e30b6:
        TEST EAX,EAX
    native_006e30b8:
        MOV dword ptr [ESP + 0x50],EAX
    native_006e30bc:
        JGE native_006e476a
    native_006e30c2:
        MOVSX EAX,word ptr [ESP + 0x39e]
    native_006e30ca:
        MOV EDX,dword ptr [ESP + 0x50]
    native_006e30ce:
        ADD EDX,EAX
    native_006e30d0:
        TEST EDX,EDX
    native_006e30d2:
        JL native_006e30ce
    native_006e30d4:
        MOV dword ptr [ESP + 0x50],EDX
    native_006e30d8:
        MOV EDX,dword ptr [ESP + 0x50]
    native_006e30dc:
        CMP EDX,EAX
    native_006e30de:
        JL native_006e30ea
    native_006e30e0:
        SUB EDX,EAX
    native_006e30e2:
        CMP EDX,EAX
    native_006e30e4:
        JGE native_006e30e0
    native_006e30e6:
        MOV dword ptr [ESP + 0x50],EDX
    native_006e30ea:
        MOV dword ptr [ESP + 0x10],EAX
    native_006e30ee:
        FILD dword ptr [ESP + 0x10]
    native_006e30f2:
        FLD dword ptr [ESP + 0x33c]
    native_006e30f9:
        FMUL st(0), ST(1)
    native_006e30fb:
        FNSTCW word ptr [ESP]
    native_006e30fe:
        MOVZX EAX,word ptr [ESP]
    native_006e3102:
        OR EAX,0xc00
    native_006e3107:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e310b:
        FLDCW word ptr [ESP + 0x8]
    native_006e310f:
        FISTP dword ptr [ESP + 0x18]
    native_006e3113:
        FLDCW word ptr [ESP]
    native_006e3116:
        MOV EDX,dword ptr [ESP + 0x18]
    native_006e311a:
        MOV EAX,dword ptr [ESP + 0x40]
    native_006e311e:
        CMP EAX,EDX
    native_006e3120:
        JGE native_006e33c4
    native_006e3126:
        FLD dword ptr [ESP + 0x334]
    native_006e312d:
        FMUL st(0), ST(1)
    native_006e312f:
        FNSTCW word ptr [ESP]
    native_006e3132:
        MOVZX EAX,word ptr [ESP]
    native_006e3136:
        OR EAX,0xc00
    native_006e313b:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e313f:
        FLDCW word ptr [ESP + 0x8]
    native_006e3143:
        FISTP dword ptr [ESP + 0x18]
    native_006e3147:
        FLDCW word ptr [ESP]
    native_006e314a:
        MOV ECX,dword ptr [ESP + 0x18]
    native_006e314e:
        CMP EDX,ECX
    native_006e3150:
        JNZ native_006e31bd
    native_006e3152:
        FSTP ST(0)
    native_006e3154:
        MOVSX EDX,word ptr [ESP + 0x39c]
    native_006e315c:
        MOV dword ptr [ESP + 0x10],EDX
    native_006e3160:
        FILD dword ptr [ESP + 0x10]
    native_006e3164:
        FLD dword ptr [ESP + 0x330]
    native_006e316b:
        FMUL st(0), ST(1)
    native_006e316d:
        FNSTCW word ptr [ESP]
    native_006e3170:
        MOVZX EAX,word ptr [ESP]
    native_006e3174:
        OR EAX,0xc00
    native_006e3179:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e317d:
        FLDCW word ptr [ESP + 0x8]
    native_006e3181:
        FISTP dword ptr [ESP + 0x18]
    native_006e3185:
        FLDCW word ptr [ESP]
    native_006e3188:
        MOV EDX,dword ptr [ESP + 0x18]
    native_006e318c:
        FLD dword ptr [ESP + 0x338]
    native_006e3193:
        FMUL st(0), ST(1)
    native_006e3195:
        FNSTCW word ptr [ESP]
    native_006e3198:
        MOVZX EAX,word ptr [ESP]
    native_006e319c:
        OR EAX,0xc00
    native_006e31a1:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e31a5:
        FLDCW word ptr [ESP + 0x8]
    native_006e31a9:
        FISTP dword ptr [ESP + 0x18]
    native_006e31ad:
        FLDCW word ptr [ESP]
    native_006e31b0:
        MOV EAX,dword ptr [ESP + 0x18]
    native_006e31b4:
        MOV dword ptr [ESP + 0x58],EAX
    native_006e31b8:
        JMP native_006e366c
    native_006e31bd:
        FLD dword ptr [ESP + 0x344]
    native_006e31c4:
        FMULP ST(1), ST(0)
    native_006e31c6:
        FNSTCW word ptr [ESP]
    native_006e31c9:
        MOVZX EAX,word ptr [ESP]
    native_006e31cd:
        OR EAX,0xc00
    native_006e31d2:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e31d6:
        FLDCW word ptr [ESP + 0x8]
    native_006e31da:
        FISTP dword ptr [ESP + 0x18]
    native_006e31de:
        FLDCW word ptr [ESP]
    native_006e31e1:
        MOV ESI,dword ptr [ESP + 0x18]
    native_006e31e5:
        CMP ESI,ECX
    native_006e31e7:
        JNZ native_006e329e
    native_006e31ed:
        MOVSX EAX,word ptr [ESP + 0x39c]
    native_006e31f5:
        MOV dword ptr [ESP + 0x10],EAX
    native_006e31f9:
        FILD dword ptr [ESP + 0x10]
    native_006e31fd:
        FLD dword ptr [ESP + 0x330]
    native_006e3204:
        FMUL st(0), ST(1)
    native_006e3206:
        FNSTCW word ptr [ESP]
    native_006e3209:
        MOVZX EAX,word ptr [ESP]
    native_006e320d:
        OR EAX,0xc00
    native_006e3212:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e3216:
        FLDCW word ptr [ESP + 0x8]
    native_006e321a:
        FISTP dword ptr [ESP + 0x18]
    native_006e321e:
        FLDCW word ptr [ESP]
    native_006e3221:
        MOV EDX,dword ptr [ESP + 0x18]
    native_006e3225:
        FLD dword ptr [ESP + 0x338]
    native_006e322c:
        FMUL st(0), ST(1)
    native_006e322e:
        FNSTCW word ptr [ESP]
    native_006e3231:
        MOVZX EAX,word ptr [ESP]
    native_006e3235:
        OR EAX,0xc00
    native_006e323a:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e323e:
        FLDCW word ptr [ESP + 0x8]
    native_006e3242:
        FISTP dword ptr [ESP + 0x18]
    native_006e3246:
        FLDCW word ptr [ESP]
    native_006e3249:
        MOV ECX,dword ptr [ESP + 0x18]
    native_006e324d:
        MOV dword ptr [ESP + 0x58],ECX
    native_006e3251:
        FLD dword ptr [ESP + 0x340]
    native_006e3258:
        FMUL st(0), ST(1)
    native_006e325a:
        FNSTCW word ptr [ESP]
    native_006e325d:
        MOVZX EAX,word ptr [ESP]
    native_006e3261:
        OR EAX,0xc00
    native_006e3266:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e326a:
        FLDCW word ptr [ESP + 0x8]
    native_006e326e:
        FISTP dword ptr [ESP + 0x18]
    native_006e3272:
        FLDCW word ptr [ESP]
    native_006e3275:
        MOV ESI,dword ptr [ESP + 0x18]
    native_006e3279:
        CMP EDX,ECX
    native_006e327b:
        JLE native_006e3283
    native_006e327d:
        MOV dword ptr [ESP + 0x58],EDX
    native_006e3281:
        MOV EDX,ECX
    native_006e3283:
        CMP ESI,EDX
    native_006e3285:
        JGE native_006e3289
    native_006e3287:
        MOV EDX,ESI
    native_006e3289:
        MOV EAX,dword ptr [ESP + 0x58]
    native_006e328d:
        CMP ESI,EAX
    native_006e328f:
        JLE native_006e366c
    native_006e3295:
        MOV dword ptr [ESP + 0x58],ESI
    native_006e3299:
        JMP native_006e366c
    native_006e329e:
        MOVSX EAX,word ptr [ESP + 0x39c]
    native_006e32a6:
        SUB EDX,ECX
    native_006e32a8:
        SUB ESI,ECX
    native_006e32aa:
        MOV dword ptr [ESP + 0x10],EAX
    native_006e32ae:
        MOV EAX,dword ptr [ESP + 0x40]
    native_006e32b2:
        FILD dword ptr [ESP + 0x10]
    native_006e32b6:
        SUB EAX,ECX
    native_006e32b8:
        MOV dword ptr [ESP + 0x10],EAX
    native_006e32bc:
        FILD dword ptr [ESP + 0x10]
    native_006e32c0:
        FLD dword ptr [ESP + 0x338]
    native_006e32c7:
        FMUL st(0), ST(2)
    native_006e32c9:
        FNSTCW word ptr [ESP]
    native_006e32cc:
        MOVZX EAX,word ptr [ESP]
    native_006e32d0:
        OR EAX,0xc00
    native_006e32d5:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e32d9:
        FLDCW word ptr [ESP + 0x8]
    native_006e32dd:
        FISTP dword ptr [ESP + 0x18]
    native_006e32e1:
        FLDCW word ptr [ESP]
    native_006e32e4:
        MOV EDI,dword ptr [ESP + 0x18]
    native_006e32e8:
        FLD dword ptr [ESP + 0x330]
    native_006e32ef:
        FMUL st(0), ST(2)
    native_006e32f1:
        FNSTCW word ptr [ESP]
    native_006e32f4:
        MOVZX EAX,word ptr [ESP]
    native_006e32f8:
        OR EAX,0xc00
    native_006e32fd:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e3301:
        FLDCW word ptr [ESP + 0x8]
    native_006e3305:
        FISTP dword ptr [ESP + 0x18]
    native_006e3309:
        FLDCW word ptr [ESP]
    native_006e330c:
        MOV EAX,dword ptr [ESP + 0x18]
    native_006e3310:
        MOV dword ptr [ESP + 0xa8],EAX
    native_006e3317:
        FILD dword ptr [ESP + 0x18]
    native_006e331b:
        MOV dword ptr [ESP + 0x10],EDX
    native_006e331f:
        FILD dword ptr [ESP + 0x10]
    native_006e3323:
        FDIVR st(0), ST(2)
    native_006e3325:
        SUB EDI,dword ptr [ESP + 0xa8]
    native_006e332c:
        MOV dword ptr [ESP + 0x10],EDI
    native_006e3330:
        FILD dword ptr [ESP + 0x10]
    native_006e3334:
        FMULP ST(1), ST(0)
    native_006e3336:
        FADD st(0), ST(1)
    native_006e3338:
        FNSTCW word ptr [ESP]
    native_006e333b:
        MOVZX EAX,word ptr [ESP]
    native_006e333f:
        OR EAX,0xc00
    native_006e3344:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e3348:
        FLDCW word ptr [ESP + 0x8]
    native_006e334c:
        FISTP dword ptr [ESP + 0x18]
    native_006e3350:
        FLDCW word ptr [ESP]
    native_006e3353:
        MOV EDX,dword ptr [ESP + 0x18]
    native_006e3357:
        MOV dword ptr [ESP + 0x10],ESI
    native_006e335b:
        FILD dword ptr [ESP + 0x10]
    native_006e335f:
        FDIVP ST(2), ST(0)
    native_006e3361:
        FLD dword ptr [ESP + 0x340]
    native_006e3368:
        FMUL st(0), ST(3)
    native_006e336a:
        FNSTCW word ptr [ESP]
    native_006e336d:
        MOVZX EAX,word ptr [ESP]
    native_006e3371:
        OR EAX,0xc00
    native_006e3376:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e337a:
        FLDCW word ptr [ESP + 0x8]
    native_006e337e:
        FISTP dword ptr [ESP + 0x18]
    native_006e3382:
        FLDCW word ptr [ESP]
    native_006e3385:
        MOV ECX,dword ptr [ESP + 0x18]
    native_006e3389:
        SUB ECX,dword ptr [ESP + 0xa8]
    native_006e3390:
        MOV dword ptr [ESP + 0x10],ECX
    native_006e3394:
        FILD dword ptr [ESP + 0x10]
    native_006e3398:
        FMULP ST(2), ST(0)
    native_006e339a:
        FADDP ST(1), ST(0)
    native_006e339c:
        FNSTCW word ptr [ESP]
    native_006e339f:
        MOVZX EAX,word ptr [ESP]
    native_006e33a3:
        OR EAX,0xc00
    native_006e33a8:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e33ac:
        FLDCW word ptr [ESP + 0x8]
    native_006e33b0:
        FISTP dword ptr [ESP + 0x18]
    native_006e33b4:
        FLDCW word ptr [ESP]
    native_006e33b7:
        MOV ESI,dword ptr [ESP + 0x18]
    native_006e33bb:
        MOV dword ptr [ESP + 0x58],ESI
    native_006e33bf:
        JMP native_006e366c
    native_006e33c4:
        FLD dword ptr [ESP + 0x344]
    native_006e33cb:
        FMUL st(0), ST(1)
    native_006e33cd:
        FNSTCW word ptr [ESP]
    native_006e33d0:
        MOVZX EAX,word ptr [ESP]
    native_006e33d4:
        OR EAX,0xc00
    native_006e33d9:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e33dd:
        FLDCW word ptr [ESP + 0x8]
    native_006e33e1:
        FISTP dword ptr [ESP + 0x18]
    native_006e33e5:
        FLDCW word ptr [ESP]
    native_006e33e8:
        MOV ESI,dword ptr [ESP + 0x18]
    native_006e33ec:
        CMP ESI,EDX
    native_006e33ee:
        JNZ native_006e345b
    native_006e33f0:
        FSTP ST(0)
    native_006e33f2:
        MOVSX EDX,word ptr [ESP + 0x39c]
    native_006e33fa:
        MOV dword ptr [ESP + 0x10],EDX
    native_006e33fe:
        FILD dword ptr [ESP + 0x10]
    native_006e3402:
        FLD dword ptr [ESP + 0x338]
    native_006e3409:
        FMUL st(0), ST(1)
    native_006e340b:
        FNSTCW word ptr [ESP]
    native_006e340e:
        MOVZX EAX,word ptr [ESP]
    native_006e3412:
        OR EAX,0xc00
    native_006e3417:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e341b:
        FLDCW word ptr [ESP + 0x8]
    native_006e341f:
        FISTP dword ptr [ESP + 0x18]
    native_006e3423:
        FLDCW word ptr [ESP]
    native_006e3426:
        MOV EDX,dword ptr [ESP + 0x18]
    native_006e342a:
        FLD dword ptr [ESP + 0x340]
    native_006e3431:
        FMUL st(0), ST(1)
    native_006e3433:
        FNSTCW word ptr [ESP]
    native_006e3436:
        MOVZX EAX,word ptr [ESP]
    native_006e343a:
        OR EAX,0xc00
    native_006e343f:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e3443:
        FLDCW word ptr [ESP + 0x8]
    native_006e3447:
        FISTP dword ptr [ESP + 0x18]
    native_006e344b:
        FLDCW word ptr [ESP]
    native_006e344e:
        MOV EAX,dword ptr [ESP + 0x18]
    native_006e3452:
        MOV dword ptr [ESP + 0x58],EAX
    native_006e3456:
        JMP native_006e366c
    native_006e345b:
        FLD dword ptr [ESP + 0x334]
    native_006e3462:
        FMULP ST(1), ST(0)
    native_006e3464:
        FNSTCW word ptr [ESP]
    native_006e3467:
        MOVZX EAX,word ptr [ESP]
    native_006e346b:
        OR EAX,0xc00
    native_006e3470:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e3474:
        FLDCW word ptr [ESP + 0x8]
    native_006e3478:
        FISTP dword ptr [ESP + 0x18]
    native_006e347c:
        FLDCW word ptr [ESP]
    native_006e347f:
        MOV ECX,dword ptr [ESP + 0x18]
    native_006e3483:
        CMP ESI,ECX
    native_006e3485:
        JNZ native_006e353c
    native_006e348b:
        MOVSX EAX,word ptr [ESP + 0x39c]
    native_006e3493:
        MOV dword ptr [ESP + 0x10],EAX
    native_006e3497:
        FILD dword ptr [ESP + 0x10]
    native_006e349b:
        FLD dword ptr [ESP + 0x330]
    native_006e34a2:
        FMUL st(0), ST(1)
    native_006e34a4:
        FNSTCW word ptr [ESP]
    native_006e34a7:
        MOVZX EAX,word ptr [ESP]
    native_006e34ab:
        OR EAX,0xc00
    native_006e34b0:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e34b4:
        FLDCW word ptr [ESP + 0x8]
    native_006e34b8:
        FISTP dword ptr [ESP + 0x18]
    native_006e34bc:
        FLDCW word ptr [ESP]
    native_006e34bf:
        MOV EDX,dword ptr [ESP + 0x18]
    native_006e34c3:
        FLD dword ptr [ESP + 0x338]
    native_006e34ca:
        FMUL st(0), ST(1)
    native_006e34cc:
        FNSTCW word ptr [ESP]
    native_006e34cf:
        MOVZX EAX,word ptr [ESP]
    native_006e34d3:
        OR EAX,0xc00
    native_006e34d8:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e34dc:
        FLDCW word ptr [ESP + 0x8]
    native_006e34e0:
        FISTP dword ptr [ESP + 0x18]
    native_006e34e4:
        FLDCW word ptr [ESP]
    native_006e34e7:
        MOV ECX,dword ptr [ESP + 0x18]
    native_006e34eb:
        MOV dword ptr [ESP + 0x58],ECX
    native_006e34ef:
        FLD dword ptr [ESP + 0x340]
    native_006e34f6:
        FMUL st(0), ST(1)
    native_006e34f8:
        FNSTCW word ptr [ESP]
    native_006e34fb:
        MOVZX EAX,word ptr [ESP]
    native_006e34ff:
        OR EAX,0xc00
    native_006e3504:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e3508:
        FLDCW word ptr [ESP + 0x8]
    native_006e350c:
        FISTP dword ptr [ESP + 0x18]
    native_006e3510:
        FLDCW word ptr [ESP]
    native_006e3513:
        MOV ESI,dword ptr [ESP + 0x18]
    native_006e3517:
        CMP EDX,ECX
    native_006e3519:
        JLE native_006e3521
    native_006e351b:
        MOV dword ptr [ESP + 0x58],EDX
    native_006e351f:
        MOV EDX,ECX
    native_006e3521:
        CMP ESI,EDX
    native_006e3523:
        JGE native_006e3527
    native_006e3525:
        MOV EDX,ESI
    native_006e3527:
        MOV EAX,dword ptr [ESP + 0x58]
    native_006e352b:
        CMP ESI,EAX
    native_006e352d:
        JLE native_006e366c
    native_006e3533:
        MOV dword ptr [ESP + 0x58],ESI
    native_006e3537:
        JMP native_006e366c
    native_006e353c:
        MOVSX EAX,word ptr [ESP + 0x39c]
    native_006e3544:
        MOV dword ptr [ESP + 0x10],EAX
    native_006e3548:
        FILD dword ptr [ESP + 0x10]
    native_006e354c:
        FLD dword ptr [ESP + 0x338]
    native_006e3553:
        FMUL st(0), ST(1)
    native_006e3555:
        FNSTCW word ptr [ESP]
    native_006e3558:
        MOVZX EAX,word ptr [ESP]
    native_006e355c:
        OR EAX,0xc00
    native_006e3561:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e3565:
        FLDCW word ptr [ESP + 0x8]
    native_006e3569:
        FISTP dword ptr [ESP + 0x18]
    native_006e356d:
        FLDCW word ptr [ESP]
    native_006e3570:
        MOV EDI,dword ptr [ESP + 0x18]
    native_006e3574:
        FLD dword ptr [ESP + 0x340]
    native_006e357b:
        FMUL st(0), ST(1)
    native_006e357d:
        FNSTCW word ptr [ESP]
    native_006e3580:
        MOVZX EAX,word ptr [ESP]
    native_006e3584:
        OR EAX,0xc00
    native_006e3589:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e358d:
        FLDCW word ptr [ESP + 0x8]
    native_006e3591:
        FISTP dword ptr [ESP + 0x18]
    native_006e3595:
        FLDCW word ptr [ESP]
    native_006e3598:
        MOV EAX,dword ptr [ESP + 0x40]
    native_006e359c:
        MOV dword ptr [ESP + 0x10],EDI
    native_006e35a0:
        SUB EAX,EDX
    native_006e35a2:
        NEG EDX
    native_006e35a4:
        FILD dword ptr [ESP + 0x10]
    native_006e35a8:
        ADD EDX,ESI
    native_006e35aa:
        NEG EDI
    native_006e35ac:
        MOV dword ptr [ESP + 0x10],EAX
    native_006e35b0:
        MOV EBX,dword ptr [ESP + 0x18]
    native_006e35b4:
        ADD EDI,EBX
    native_006e35b6:
        FILD dword ptr [ESP + 0x10]
    native_006e35ba:
        SUB ESI,ECX
    native_006e35bc:
        MOV dword ptr [ESP + 0x10],EDX
    native_006e35c0:
        FILD dword ptr [ESP + 0x10]
    native_006e35c4:
        FDIVP ST(1), ST(0)
    native_006e35c6:
        MOV dword ptr [ESP + 0x10],EDI
    native_006e35ca:
        FILD dword ptr [ESP + 0x10]
    native_006e35ce:
        FMULP ST(1), ST(0)
    native_006e35d0:
        FADDP ST(1), ST(0)
    native_006e35d2:
        FNSTCW word ptr [ESP]
    native_006e35d5:
        MOVZX EAX,word ptr [ESP]
    native_006e35d9:
        OR EAX,0xc00
    native_006e35de:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e35e2:
        FLDCW word ptr [ESP + 0x8]
    native_006e35e6:
        FISTP dword ptr [ESP + 0x18]
    native_006e35ea:
        FLDCW word ptr [ESP]
    native_006e35ed:
        MOV EDX,dword ptr [ESP + 0x18]
    native_006e35f1:
        FLD dword ptr [ESP + 0x330]
    native_006e35f8:
        FMUL st(0), ST(1)
    native_006e35fa:
        FNSTCW word ptr [ESP]
    native_006e35fd:
        MOVZX EAX,word ptr [ESP]
    native_006e3601:
        OR EAX,0xc00
    native_006e3606:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e360a:
        FLDCW word ptr [ESP + 0x8]
    native_006e360e:
        FISTP dword ptr [ESP + 0x18]
    native_006e3612:
        FLDCW word ptr [ESP]
    native_006e3615:
        MOV EAX,dword ptr [ESP + 0x40]
    native_006e3619:
        FILD dword ptr [ESP + 0x18]
    native_006e361d:
        SUB EAX,ECX
    native_006e361f:
        MOV dword ptr [ESP + 0x10],EAX
    native_006e3623:
        FILD dword ptr [ESP + 0x10]
    native_006e3627:
        MOV dword ptr [ESP + 0x10],ESI
    native_006e362b:
        FILD dword ptr [ESP + 0x10]
    native_006e362f:
        FDIVP ST(1), ST(0)
    native_006e3631:
        SUB EBX,dword ptr [ESP + 0x18]
    native_006e3635:
        MOV dword ptr [ESP + 0x10],EBX
    native_006e3639:
        MOVZX EBX,byte ptr [ESP + 0x404]
    native_006e3641:
        FILD dword ptr [ESP + 0x10]
    native_006e3645:
        FMULP ST(1), ST(0)
    native_006e3647:
        FADDP ST(1), ST(0)
    native_006e3649:
        FNSTCW word ptr [ESP]
    native_006e364c:
        MOVZX EAX,word ptr [ESP]
    native_006e3650:
        OR EAX,0xc00
    native_006e3655:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e3659:
        FLDCW word ptr [ESP + 0x8]
    native_006e365d:
        FISTP dword ptr [ESP + 0x18]
    native_006e3661:
        FLDCW word ptr [ESP]
    native_006e3664:
        MOV ECX,dword ptr [ESP + 0x18]
    native_006e3668:
        MOV dword ptr [ESP + 0x58],ECX
    native_006e366c:
        MOV EAX,dword ptr [ESP + 0x58]
    native_006e3670:
        CMP EDX,EAX
    native_006e3672:
        JLE native_006e367e
    native_006e3674:
        MOV EAX,EDX
    native_006e3676:
        MOV EDX,dword ptr [ESP + 0x58]
    native_006e367a:
        MOV dword ptr [ESP + 0x58],EAX
    native_006e367e:
        INC dword ptr [ESP + 0x58]
    native_006e3682:
        TEST EBX,EBX
    native_006e3684:
        JNZ native_006e368b
    native_006e3686:
        DEC EDX
    native_006e3687:
        INC dword ptr [ESP + 0x58]
    native_006e368b:
        TEST EBP,EBP
    native_006e368d:
        JNZ native_006e4b4b
    native_006e3693:
        FLD ST(0)
    native_006e3695:
        FMUL dword ptr [ESP + 0x258]
    native_006e369c:
        FNSTCW word ptr [ESP]
    native_006e369f:
        MOVZX EAX,word ptr [ESP]
    native_006e36a3:
        OR EAX,0xc00
    native_006e36a8:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e36ac:
        FLDCW word ptr [ESP + 0x8]
    native_006e36b0:
        FISTP dword ptr [ESP + 0x18]
    native_006e36b4:
        FLDCW word ptr [ESP]
    native_006e36b7:
        MOV EAX,dword ptr [ESP + 0x18]
    native_006e36bb:
        CMP EDX,EAX
    native_006e36bd:
        JG native_006e36c1
    native_006e36bf:
        MOV EDX,EAX
    native_006e36c1:
        FMUL dword ptr [ESP + 0x260]
    native_006e36c8:
        FNSTCW word ptr [ESP]
    native_006e36cb:
        MOVZX EAX,word ptr [ESP]
    native_006e36cf:
        OR EAX,0xc00
    native_006e36d4:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e36d8:
        FLDCW word ptr [ESP + 0x8]
    native_006e36dc:
        FISTP dword ptr [ESP + 0x18]
    native_006e36e0:
        FLDCW word ptr [ESP]
    native_006e36e3:
        MOV ECX,dword ptr [ESP + 0x18]
    native_006e36e7:
        MOV EAX,dword ptr [ESP + 0x58]
    native_006e36eb:
        CMP EAX,ECX
    native_006e36ed:
        JL native_006e36f3
    native_006e36ef:
        MOV dword ptr [ESP + 0x58],ECX
    native_006e36f3:
        CMP EDX,dword ptr [ESP + 0x268]
    native_006e36fa:
        JGE native_006e3703
    native_006e36fc:
        MOV dword ptr [ESP + 0x268],EDX
    native_006e3703:
        MOV EAX,dword ptr [ESP + 0x58]
    native_006e3707:
        LEA EAX,[EAX + 0x1]
    native_006e370a:
        CMP EAX,dword ptr [ESP + 0x270]
    native_006e3711:
        JLE native_006e371a
    native_006e3713:
        MOV dword ptr [ESP + 0x270],EAX
    native_006e371a:
        MOV EAX,dword ptr [ESP + 0x58]
    native_006e371e:
        CMP EDX,EAX
    native_006e3720:
        JGE native_006e3092
    native_006e3726:
        MOV EBX,EDX
    native_006e3728:
        TEST EDX,EDX
    native_006e372a:
        JGE native_006e475d
    native_006e3730:
        MOVSX ECX,word ptr [ESP + 0x39c]
    native_006e3738:
        ADD EBX,ECX
    native_006e373a:
        TEST EBX,EBX
    native_006e373c:
        JL native_006e3738
    native_006e373e:
        CMP EBX,ECX
    native_006e3740:
        JL native_006e3748
    native_006e3742:
        SUB EBX,ECX
    native_006e3744:
        CMP EBX,ECX
    native_006e3746:
        JGE native_006e3742
    native_006e3748:
        MOVZX EAX,byte ptr [ESP + 0x404]
    native_006e3750:
        TEST EAX,EAX
    native_006e3752:
        JNZ native_006e379d
    native_006e3754:
        IMUL ECX,dword ptr [ESP + 0x50]
    native_006e3759:
        ADD ECX,EBX
    native_006e375b:
        MOV EBP,lrcGarageDecalMask
        MOV EBP,dword ptr [EBP + 8]
    native_006e3761:
        MOV ESI,ECX
    native_006e3763:
        SAR ESI,0x5
    native_006e3766:
        MOV EDI,dword ptr [EBP + ESI*0x4]
    native_006e376a:
        MOV EAX,0x1
    native_006e376f:
        SHL EAX,CL
    native_006e3771:
        TEST EAX,EDI
    native_006e3773:
        JNZ native_006e3e48
    native_006e3779:
        MOV ECX,dword ptr [ESP + 0x41c]
    native_006e3780:
        TEST ECX,ECX
    native_006e3782:
        JZ native_006e3797
    native_006e3784:
        MOV ECX,dword ptr [ESP + 0x41c]
    native_006e378b:
        MOV ECX,dword ptr [ECX + 0x8]
    native_006e378e:
        TEST dword ptr [ECX + ESI*0x4],EAX
    native_006e3791:
        JZ native_006e3e48
    native_006e3797:
        OR EDI,EAX
    native_006e3799:
        MOV dword ptr [EBP + ESI*0x4],EDI
    native_006e379d:
        XOR EAX,EAX
    native_006e379f:
        XOR ECX,ECX
    native_006e37a1:
        XOR EBP,EBP
    native_006e37a3:
        XOR ESI,ESI
    native_006e37a5:
        MOVZX EDI,byte ptr [ESP + 0x3fc]
    native_006e37ad:
        TEST EDI,EDI
    native_006e37af:
        JZ native_006e3e4e
    native_006e37b5:
        MOV dword ptr [ESP + 0x10],EDX
    native_006e37b9:
        MOVSX ECX,word ptr [ESP + 0x39c]
    native_006e37c1:
        MOV EBP,dword ptr [ESP + 0x40]
    native_006e37c5:
        FILD dword ptr [ESP + 0x10]
    native_006e37c9:
        MOVSX ESI,word ptr [ESP + 0x39e]
    native_006e37d1:
        MOV dword ptr [ESP + 0x10],ECX
    native_006e37d5:
        XOR ECX,ECX
    native_006e37d7:
        FILD dword ptr [ESP + 0x10]
    native_006e37db:
        FDIVP ST(1), ST(0)
    native_006e37dd:
        FSTP dword ptr [ESP + 0xa4]
    native_006e37e4:
        MOV dword ptr [ESP + 0x10],EBP
    native_006e37e8:
        FILD dword ptr [ESP + 0x10]
    native_006e37ec:
        MOV dword ptr [ESP + 0x10],ESI
    native_006e37f0:
        FILD dword ptr [ESP + 0x10]
    native_006e37f4:
        FDIVP ST(1), ST(0)
    native_006e37f6:
        FSTP dword ptr [ESP + 0xb4]
    native_006e37fd:
        FLD dword ptr [ESP + 0x334]
    native_006e3804:
        FLD dword ptr [ESP + 0x33c]
    native_006e380b:
        FSUB st(0), ST(1)
    native_006e380d:
        FLD ST(0)
    native_006e380f:
        FLD dword ptr [ESP + 0x344]
    native_006e3816:
        FSUB st(0), ST(3)
    native_006e3818:
        FLD dword ptr [ESP + 0x338]
    native_006e381f:
        FLD dword ptr [ESP + 0x340]
    native_006e3826:
        FLD dword ptr [ESP + 0x330]
    native_006e382d:
        FSUB ST(1), ST(0)
    native_006e382f:
        FSUB ST(2), ST(0)
    native_006e3831:
        FLD ST(2)
    native_006e3833:
        FMUL st(0), ST(4)
    native_006e3835:
        FXCH ST(2)
    native_006e3837:
        FMUL ST(5), ST(0)
    native_006e3839:
        FXCH ST(5)
    native_006e383b:
        FSUBP ST(2), ST(0)
    native_006e383d:
        FXCH ST(1)
    native_006e383f:
        FST dword ptr [ESP + 0xac]
    native_006e3846:
        FLD dword ptr [lrcGarageFloat00904904]
    native_006e384c:
        FADDP ST(1), ST(0)
    native_006e384e:
        FSTP dword ptr [ESP + 0x2e0]
    native_006e3855:
        MOV EDI,dword ptr [ESP + 0x2e0]
    native_006e385c:
        AND EDI,0x7fffffff
    native_006e3862:
        MOV dword ptr [ESP + 0x2e0],EDI
    native_006e3869:
        FLD dword ptr [lrcGarageFloat00904920]
    native_006e386f:
        FCOMP dword ptr [ESP + 0x2e0]
    native_006e3876:
        FNSTSW AX
    native_006e3878:
        SAHF
    native_006e3879:
        MOV EAX,0x1
    native_006e387e:
        JA native_006e3882
    native_006e3880:
        MOV EAX,ECX
    native_006e3882:
        MOVZX EAX,AL
    native_006e3885:
        TEST EAX,EAX
    native_006e3887:
        JZ native_006e3891
    native_006e3889:
        FLD dword ptr [lrcGarageFloat00904904]
    native_006e388f:
        JMP native_006e38b6
    native_006e3891:
        FLD ST(0)
    native_006e3893:
        FLD ST(3)
    native_006e3895:
        FCHS
    native_006e3897:
        FXCH ST(1)
    native_006e3899:
        FSUB dword ptr [ESP + 0xa4]
    native_006e38a0:
        FMULP ST(1), ST(0)
    native_006e38a2:
        FLD ST(6)
    native_006e38a4:
        FSUB dword ptr [ESP + 0xb4]
    native_006e38ab:
        FMUL st(0), ST(5)
    native_006e38ad:
        FADDP ST(1), ST(0)
    native_006e38af:
        FDIV dword ptr [ESP + 0xac]
    native_006e38b6:
        FXCH ST(4)
    native_006e38b8:
        FMUL st(0), ST(5)
    native_006e38ba:
        FXCH ST(2)
    native_006e38bc:
        FMUL ST(3), ST(0)
    native_006e38be:
        FXCH ST(3)
    native_006e38c0:
        FSUBP ST(2), ST(0)
    native_006e38c2:
        FLD dword ptr [lrcGarageFloat00904904]
    native_006e38c8:
        FADD st(0), ST(2)
    native_006e38ca:
        XOR EBP,EBP
    native_006e38cc:
        FSTP dword ptr [ESP + 0x2dc]
    native_006e38d3:
        MOV ECX,dword ptr [ESP + 0x2dc]
    native_006e38da:
        AND ECX,0x7fffffff
    native_006e38e0:
        MOV dword ptr [ESP + 0x2dc],ECX
    native_006e38e7:
        MOV ESI,0x1
    native_006e38ec:
        FLD dword ptr [lrcGarageFloat00904920]
    native_006e38f2:
        FCOMP dword ptr [ESP + 0x2dc]
    native_006e38f9:
        FNSTSW AX
    native_006e38fb:
        SAHF
    native_006e38fc:
        JA native_006e3900
    native_006e38fe:
        MOV ESI,EBP
    native_006e3900:
        AND ESI,0xff
    native_006e3906:
        TEST ESI,ESI
    native_006e3908:
        JZ native_006e391c
    native_006e390a:
        FSTP ST(0)
    native_006e390c:
        FSTP ST(0)
    native_006e390e:
        FSTP ST(0)
    native_006e3910:
        FSTP ST(1)
    native_006e3912:
        FSTP ST(1)
    native_006e3914:
        FLD dword ptr [lrcGarageFloat00904904]
    native_006e391a:
        JMP native_006e393a
    native_006e391c:
        FSUB dword ptr [ESP + 0xa4]
    native_006e3923:
        FXCH ST(4)
    native_006e3925:
        FCHS
    native_006e3927:
        FMULP ST(4), ST(0)
    native_006e3929:
        FXCH ST(4)
    native_006e392b:
        FSUB dword ptr [ESP + 0xb4]
    native_006e3932:
        FMULP ST(1), ST(0)
    native_006e3934:
        FADDP ST(2), ST(0)
    native_006e3936:
        FXCH ST(2)
    native_006e3938:
        FDIVP ST(1), ST(0)
    native_006e393a:
        FLD dword ptr [ESP + 0x384]
    native_006e3941:
        XOR ESI,ESI
    native_006e3943:
        XOR EBP,EBP
    native_006e3945:
        FSUB dword ptr [ESP + 0x378]
    native_006e394c:
        FMUL st(0), ST(2)
    native_006e394e:
        MOV ECX,dword ptr [ESP + 0x4c]
    native_006e3952:
        FLD dword ptr [ESP + 0x388]
    native_006e3959:
        MOV EAX,ECX
    native_006e395b:
        FSUB dword ptr [ESP + 0x37c]
    native_006e3962:
        FMUL st(0), ST(3)
    native_006e3964:
        FLD dword ptr [ESP + 0x38c]
    native_006e396b:
        FSUB dword ptr [ESP + 0x380]
    native_006e3972:
        FMULP ST(4), ST(0)
    native_006e3974:
        FXCH ST(1)
    native_006e3976:
        FADD dword ptr [ESP + 0x378]
    native_006e397d:
        FXCH ST(1)
    native_006e397f:
        FADD dword ptr [ESP + 0x37c]
    native_006e3986:
        FXCH ST(3)
    native_006e3988:
        FADD dword ptr [ESP + 0x380]
    native_006e398f:
        FLD dword ptr [ESP + 0x390]
    native_006e3996:
        FSUB dword ptr [ESP + 0x378]
    native_006e399d:
        FLD dword ptr [ESP + 0x394]
    native_006e39a4:
        FXCH ST(1)
    native_006e39a6:
        FMUL st(0), ST(4)
    native_006e39a8:
        FADDP ST(3), ST(0)
    native_006e39aa:
        FSUB dword ptr [ESP + 0x37c]
    native_006e39b1:
        FMUL st(0), ST(3)
    native_006e39b3:
        FADDP ST(4), ST(0)
    native_006e39b5:
        FLD dword ptr [ESP + 0x398]
    native_006e39bc:
        FSUB dword ptr [ESP + 0x380]
    native_006e39c3:
        FMULP ST(3), ST(0)
    native_006e39c5:
        FADDP ST(2), ST(0)
    native_006e39c7:
        FSTP dword ptr [ESP + 0x2c4]
    native_006e39ce:
        FXCH ST(1)
    native_006e39d0:
        FSTP dword ptr [ESP + 0x2c8]
    native_006e39d7:
        FSTP dword ptr [ESP + 0x2cc]
    native_006e39de:
        MOV dword ptr [ESP + 0x54],EDX
    native_006e39e2:
        FLD dword ptr [EAX + ESI*0x4 + 0x24]
    native_006e39e6:
        MOV EDX,dword ptr [EAX + ESI*0x4 + 0x24]
    native_006e39ea:
        XOR EDI,EDI
    native_006e39ec:
        MOV dword ptr [ESP + ESI*0x4 + 0x2d0],EDX
    native_006e39f3:
        XOR EDX,EDX
    native_006e39f5:
        FLD dword ptr [ESP + EDI*0x4 + 0x2c4]
    native_006e39fc:
        INC EDI
    native_006e39fd:
        FMUL dword ptr [EDX + ECX*0x1]
    native_006e3a00:
        FADDP ST(1), ST(0)
    native_006e3a02:
        ADD EDX,0xc
    native_006e3a05:
        FST dword ptr [ESP + EBP*0x1 + 0x2d0]
    native_006e3a0c:
        CMP EDI,0x3
    native_006e3a0f:
        JL native_006e39f5
    native_006e3a11:
        FSTP ST(0)
    native_006e3a13:
        ADD EBP,0x4
    native_006e3a16:
        ADD ECX,0x4
    native_006e3a19:
        INC ESI
    native_006e3a1a:
        CMP ESI,0x3
    native_006e3a1d:
        JL native_006e39e2
    native_006e3a1f:
        MOV EDX,dword ptr [ESP + 0x54]
    native_006e3a23:
        FLD dword ptr [ESP + 0x2d8]
    native_006e3a2a:
        FCOM dword ptr [lrcGarageFloat00904904]
    native_006e3a30:
        FNSTSW AX
    native_006e3a32:
        SAHF
    native_006e3a33:
        JNC native_006e3a3c
    native_006e3a35:
        FSTP ST(0)
    native_006e3a37:
        JMP native_006e3e48
    native_006e3a3c:
        FCOMP dword ptr [lrcGarageFloat00904910]
    native_006e3a42:
        FNSTSW AX
    native_006e3a44:
        SAHF
    native_006e3a45:
        JA native_006e3e48
    native_006e3a4b:
        MOV ECX,dword ptr [ESP + 0x3d0]
    native_006e3a52:
        MOVSX EBP,word ptr [ESP + 0x2f0]
    native_006e3a5a:
        MOVSX EAX,word ptr [ESP + 0x2f2]
    native_006e3a62:
        FLD dword ptr [ECX]
    native_006e3a64:
        MOV ESI,dword ptr [ESP + 0x48]
    native_006e3a68:
        FLD dword ptr [ECX + 0x8]
    native_006e3a6b:
        FSUB st(0), ST(1)
    native_006e3a6d:
        FMUL dword ptr [ESP + 0x2d0]
    native_006e3a74:
        FADDP ST(1), ST(0)
    native_006e3a76:
        FLD dword ptr [ECX + 0x4]
    native_006e3a79:
        FLD dword ptr [ECX + 0xc]
    native_006e3a7c:
        FSUB st(0), ST(1)
    native_006e3a7e:
        FMUL dword ptr [ESP + 0x2d4]
    native_006e3a85:
        FADDP ST(1), ST(0)
    native_006e3a87:
        MOV dword ptr [ESP + 0x10],EBP
    native_006e3a8b:
        FILD dword ptr [ESP + 0x10]
    native_006e3a8f:
        FMULP ST(2), ST(0)
    native_006e3a91:
        FXCH ST(1)
    native_006e3a93:
        FST dword ptr [ESP + 0x2d0]
    native_006e3a9a:
        MOV dword ptr [ESP + 0x10],EAX
    native_006e3a9e:
        FILD dword ptr [ESP + 0x10]
    native_006e3aa2:
        FMULP ST(2), ST(0)
    native_006e3aa4:
        FXCH ST(1)
    native_006e3aa6:
        FST dword ptr [ESP + 0x2d4]
    native_006e3aad:
        FXCH ST(1)
    native_006e3aaf:
        FNSTCW word ptr [ESP]
    native_006e3ab2:
        MOVZX EAX,word ptr [ESP]
    native_006e3ab6:
        AND EAX,0xfffff3ff
    native_006e3abb:
        OR EAX,0x400
    native_006e3ac0:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e3ac4:
        FLDCW word ptr [ESP + 0x8]
    native_006e3ac8:
        FISTP dword ptr [ESP + 0x18]
    native_006e3acc:
        FLDCW word ptr [ESP]
    native_006e3acf:
        MOV EBP,dword ptr [ESP + 0x18]
    native_006e3ad3:
        FNSTCW word ptr [ESP]
    native_006e3ad6:
        MOVZX EAX,word ptr [ESP]
    native_006e3ada:
        AND EAX,0xfffff3ff
    native_006e3adf:
        OR EAX,0x400
    native_006e3ae4:
        MOV dword ptr [ESP + 0x8],EAX
    native_006e3ae8:
        FLDCW word ptr [ESP + 0x8]
    native_006e3aec:
        FISTP dword ptr [ESP + 0x18]
    native_006e3af0:
        FLDCW word ptr [ESP]
    native_006e3af3:
        MOV ECX,dword ptr [ESP + 0x18]
    native_006e3af7:
        CMP EBP,ESI
    native_006e3af9:
        JL native_006e3e48
    native_006e3aff:
        MOV EAX,dword ptr [ESP + 0xb0]
    native_006e3b06:
        CMP EBP,EAX
    native_006e3b08:
        JG native_006e3e48
    native_006e3b0e:
        MOV EAX,dword ptr [ESP + 0x44]
    native_006e3b12:
        CMP ECX,EAX
    native_006e3b14:
        JL native_006e3e48
    native_006e3b1a:
        MOV EAX,dword ptr [ESP + 0x84]
    native_006e3b21:
        CMP ECX,EAX
    native_006e3b23:
        JG native_006e3e48
    native_006e3b29:
        ADD EBP,EBP
    native_006e3b2b:
        ADD EBP,EBP
    native_006e3b2d:
        MOV EAX,dword ptr [ESP + 0x2fc]
    native_006e3b34:
        ADD EBP,dword ptr [ESP + 0x2f8]
    native_006e3b3b:
        IMUL EAX,ECX
    native_006e3b3e:
        MOVZX ECX,byte ptr [EAX + EBP*0x1 + 0x2]
    native_006e3b43:
        MOV dword ptr [ESP + 0xa8],ECX
    native_006e3b4a:
        MOVZX ESI,byte ptr [EAX + EBP*0x1 + 0x1]
    native_006e3b4f:
        MOVZX EDI,byte ptr [EAX + EBP*0x1]
    native_006e3b53:
        MOV dword ptr [ESP + 0xa0],ESI
    native_006e3b5a:
        MOV dword ptr [ESP + 0x9c],EDI
    native_006e3b61:
        MOVZX EDI,byte ptr [EAX + EBP*0x1 + 0x3]
    native_006e3b66:
        FLD dword ptr [lrcGarageFloat00904928]
    native_006e3b6c:
        MOV EAX,dword ptr [ESP + 0xa8]
    native_006e3b73:
        MOV ECX,dword ptr [ESP + 0xa0]
    native_006e3b7a:
        MOV dword ptr [ESP + 0x10],EAX
    native_006e3b7e:
        MOV EBP,dword ptr [ESP + 0x9c]
    native_006e3b85:
        MOVZX ESI,byte ptr [ESP + 0x3ec]
    native_006e3b8d:
        FILD dword ptr [ESP + 0x10]
    native_006e3b91:
        FDIV st(0), ST(1)
    native_006e3b93:
        TEST ESI,ESI
    native_006e3b95:
        MOV dword ptr [ESP + 0x10],ECX
    native_006e3b99:
        FILD dword ptr [ESP + 0x10]
    native_006e3b9d:
        FDIV st(0), ST(2)
    native_006e3b9f:
        MOV dword ptr [ESP + 0x10],EBP
    native_006e3ba3:
        FILD dword ptr [ESP + 0x10]
    native_006e3ba7:
        FDIV st(0), ST(3)
    native_006e3ba9:
        MOV dword ptr [ESP + 0x10],EDI
    native_006e3bad:
        FILD dword ptr [ESP + 0x10]
    native_006e3bb1:
        FDIVRP ST(4), ST(0)
    native_006e3bb3:
        FXCH ST(3)
    native_006e3bb5:
        FSTP dword ptr [ESP + 0xc0]
    native_006e3bbc:
        JZ native_006e3bd7
    native_006e3bbe:
        FSTP ST(1)
    native_006e3bc0:
        FSTP ST(0)
    native_006e3bc2:
        FSTP ST(0)
    native_006e3bc4:
        MOV EAX,dword ptr [ESP + 0x3f4]
    native_006e3bcb:
        FLD dword ptr [EAX]
    native_006e3bcd:
        FLD dword ptr [EAX + 0x4]
    native_006e3bd0:
        FLD dword ptr [EAX + 0x8]
    native_006e3bd3:
        FXCH ST(2)
    native_006e3bd5:
        FXCH ST(1)
    native_006e3bd7:
        MOVZX EAX,byte ptr [ESP + 0x3f0]
    native_006e3bdf:
        TEST EAX,EAX
    native_006e3be1:
        JZ native_006e3bfa
    native_006e3be3:
        MOV EAX,dword ptr [ESP + 0x3f4]
    native_006e3bea:
        FXCH ST(1)
    native_006e3bec:
        FMUL dword ptr [EAX]
    native_006e3bee:
        FXCH ST(1)
    native_006e3bf0:
        FMUL dword ptr [EAX + 0x4]
    native_006e3bf3:
        FXCH ST(2)
    native_006e3bf5:
        FMUL dword ptr [EAX + 0x8]
    native_006e3bf8:
        FXCH ST(2)
    native_006e3bfa:
        MOV EAX,dword ptr [ESP + 0x50]
    native_006e3bfe:
        LEA ECX,[EBX + EBX*0x1]
    native_006e3c01:
        IMUL EAX,dword ptr [ESP + 0x27c]
    native_006e3c09:
        ADD EAX,dword ptr [ESP + 0x278]
    native_006e3c10:
        MOV dword ptr [ESP + 0xa0],EAX
    native_006e3c17:
        MOV EDI,dword ptr [EAX + EBX*0x4]
    native_006e3c1a:
        MOV EBX,EDI
    native_006e3c1c:
        MOV dword ptr [ESP + 0xa8],ECX
    native_006e3c23:
        SHR EBX,0x10
    native_006e3c26:
        MOVZX EBX,BL
    native_006e3c29:
        MOV dword ptr [ESP + 0x10],EBX
    native_006e3c2d:
        MOV EBP,EDI
    native_006e3c2f:
        SHR EBP,0x8
    native_006e3c32:
        FILD dword ptr [ESP + 0x10]
    native_006e3c36:
        AND EBP,0xff
    native_006e3c3c:
        MOV ESI,EDI
    native_006e3c3e:
        AND ESI,0xff
    native_006e3c44:
        FLD dword ptr [lrcGarageFloat00904928]
    native_006e3c4a:
        FDIV ST(1), ST(0)
    native_006e3c4c:
        SHR EDI,0x18
    native_006e3c4f:
        MOV dword ptr [ESP + 0x10],EBP
    native_006e3c53:
        MOVZX EAX,byte ptr [ESP + 0x3e8]
    native_006e3c5b:
        TEST EAX,EAX
    native_006e3c5d:
        FILD dword ptr [ESP + 0x10]
    native_006e3c61:
        FDIV st(0), ST(1)
    native_006e3c63:
        MOV dword ptr [ESP + 0x10],ESI
    native_006e3c67:
        FILD dword ptr [ESP + 0x10]
    native_006e3c6b:
        FDIV st(0), ST(2)
    native_006e3c6d:
        MOV dword ptr [ESP + 0x10],EDI
    native_006e3c71:
        FILD dword ptr [ESP + 0x10]
    native_006e3c75:
        FDIVRP ST(3), ST(0)
    native_006e3c77:
        FXCH ST(2)
    native_006e3c79:
        FSTP dword ptr [ESP + 0xac]
    native_006e3c80:
        FLD dword ptr [ESP + 0xc0]
    native_006e3c87:
        JZ native_006e3cb0
    native_006e3c89:
        FXCH ST(3)
    native_006e3c8b:
        FMUL ST(5), ST(0)
    native_006e3c8d:
        FXCH ST(1)
    native_006e3c8f:
        FMUL ST(4), ST(0)
    native_006e3c91:
        FXCH ST(2)
    native_006e3c93:
        FMUL ST(6), ST(0)
    native_006e3c95:
        FLD dword ptr [ESP + 0xc0]
    native_006e3c9c:
        FMUL dword ptr [ESP + 0xac]
    native_006e3ca3:
        FSTP dword ptr [ESP + 0xc0]
    native_006e3caa:
        FXCH ST(2)
    native_006e3cac:
        FXCH ST(1)
    native_006e3cae:
        FXCH ST(3)
    native_006e3cb0:
        MOVZX EAX,byte ptr [ESP + 0x3f8]
    native_006e3cb8:
        TEST EAX,EAX
    native_006e3cba:
        JZ native_006e3cd2
    native_006e3cbc:
        FLD dword ptr [ESP + 0xc0]
    native_006e3cc3:
        FSUBR dword ptr [lrcGarageFloat00904910]
    native_006e3cc9:
        FSTP dword ptr [ESP + 0xc0]
    native_006e3cd0:
        JMP native_006e3ce0
    native_006e3cd2:
        FLD dword ptr [ESP + 0xac]
    native_006e3cd9:
        FSTP dword ptr [ESP + 0xc0]
    native_006e3ce0:
        FLD dword ptr [ESP + 0xc0]
    native_006e3ce7:
        FXCH ST(1)
    native_006e3ce9:
        FMUL ST(6), ST(0)
    native_006e3ceb:
        FMUL ST(5), ST(0)
    native_006e3ced:
        FXCH ST(1)
    native_006e3cef:
        FSTP dword ptr [ESP + 0xc0]
    native_006e3cf6:
        FMUL ST(6), ST(0)
    native_006e3cf8:
        FLD dword ptr [lrcGarageFloat00904910]
    native_006e3cfe:
        FSUB st(0), ST(1)
    native_006e3d00:
        FMUL ST(4), ST(0)
    native_006e3d02:
        FMUL ST(2), ST(0)
    native_006e3d04:
        FMUL ST(3), ST(0)
    native_006e3d06:
        FXCH ST(6)
    native_006e3d08:
        FADDP ST(4), ST(0)
    native_006e3d0a:
        FXCH ST(5)
    native_006e3d0c:
        FMUL dword ptr [ESP + 0xac]
    native_006e3d13:
        FXCH ST(4)
    native_006e3d15:
        FADDP ST(1), ST(0)
    native_006e3d17:
        FXCH ST(5)
    native_006e3d19:
        FADDP ST(1), ST(0)
    native_006e3d1b:
        FXCH ST(2)
    native_006e3d1d:
        FSTP dword ptr [ESP + 0xbc]
    native_006e3d24:
        FLD dword ptr [ESP + 0xc0]
    native_006e3d2b:
        FMULP ST(3), ST(0)
    native_006e3d2d:
        FLD dword ptr [ESP + 0xbc]
    native_006e3d34:
        FADDP ST(3), ST(0)
    native_006e3d36:
        FXCH ST(2)
    native_006e3d38:
        FADD dword ptr [lrcGarageFloat00904910]
    native_006e3d3e:
        FSTP dword ptr [ESP + 0x2b8]
    native_006e3d45:
        MOV EAX,dword ptr [ESP + 0x2b8]
    native_006e3d4c:
        CMP EAX,0x40000000
    native_006e3d51:
        JC native_006e3d61
    native_006e3d53:
        MOV EAX,0xff
    native_006e3d58:
        MOV dword ptr [ESP + 0x9c],EAX
    native_006e3d5f:
        JMP native_006e3d80
    native_006e3d61:
        CMP EAX,0x3f800000
    native_006e3d66:
        JA native_006e3d73
    native_006e3d68:
        XOR EAX,EAX
    native_006e3d6a:
        MOV dword ptr [ESP + 0x9c],EAX
    native_006e3d71:
        JMP native_006e3d80
    native_006e3d73:
        SHR EAX,0xf
    native_006e3d76:
        MOVZX EAX,AL
    native_006e3d79:
        MOV dword ptr [ESP + 0x9c],EAX
    native_006e3d80:
        FXCH ST(1)
    native_006e3d82:
        FADD dword ptr [lrcGarageFloat00904910]
    native_006e3d88:
        FSTP dword ptr [ESP + 0x2b4]
    native_006e3d8f:
        MOV EAX,dword ptr [ESP + 0x2b4]
    native_006e3d96:
        CMP EAX,0x40000000
    native_006e3d9b:
        JC native_006e3da4
    native_006e3d9d:
        MOV EAX,0xff
    native_006e3da2:
        JMP native_006e3db5
    native_006e3da4:
        CMP EAX,0x3f800000
    native_006e3da9:
        JA native_006e3daf
    native_006e3dab:
        XOR EAX,EAX
    native_006e3dad:
        JMP native_006e3db5
    native_006e3daf:
        SHR EAX,0xf
    native_006e3db2:
        MOVZX EAX,AL
    native_006e3db5:
        FXCH ST(1)
    native_006e3db7:
        FADD dword ptr [lrcGarageFloat00904910]
    native_006e3dbd:
        FSTP dword ptr [ESP + 0x2b0]
    native_006e3dc4:
        MOV ECX,dword ptr [ESP + 0x2b0]
    native_006e3dcb:
        CMP ECX,0x40000000
    native_006e3dd1:
        JC native_006e3dda
    native_006e3dd3:
        MOV ECX,0xff
    native_006e3dd8:
        JMP native_006e3dec
    native_006e3dda:
        CMP ECX,0x3f800000
    native_006e3de0:
        JA native_006e3de6
    native_006e3de2:
        XOR ECX,ECX
    native_006e3de4:
        JMP native_006e3dec
    native_006e3de6:
        SHR ECX,0xf
    native_006e3de9:
        MOVZX ECX,CL
    native_006e3dec:
        FADD dword ptr [lrcGarageFloat00904910]
    native_006e3df2:
        FSTP dword ptr [ESP + 0x2ac]
    native_006e3df9:
        MOV EBX,dword ptr [ESP + 0x2ac]
    native_006e3e00:
        CMP EBX,0x40000000
    native_006e3e06:
        JC native_006e3e0f
    native_006e3e08:
        MOV EBX,0xff
    native_006e3e0d:
        JMP native_006e3e21
    native_006e3e0f:
        CMP EBX,0x3f800000
    native_006e3e15:
        JA native_006e3e1b
    native_006e3e17:
        XOR EBX,EBX
    native_006e3e19:
        JMP native_006e3e21
    native_006e3e1b:
        SHR EBX,0xf
    native_006e3e1e:
        MOVZX EBX,BL
    native_006e3e21:
        MOV EBP,dword ptr [ESP + 0x9c]
    native_006e3e28:
        SHL EBP,0x18
    native_006e3e2b:
        SHL EAX,0x10
    native_006e3e2e:
        OR EBP,EAX
    native_006e3e30:
        SHL ECX,0x8
    native_006e3e33:
        OR EBP,ECX
    native_006e3e35:
        OR EBP,EBX
    native_006e3e37:
        MOV ECX,dword ptr [ESP + 0xa8]
    native_006e3e3e:
        MOV EAX,dword ptr [ESP + 0xa0]
    native_006e3e45:
        MOV dword ptr [EAX + ECX*0x2],EBP
    native_006e3e48:
        INC EDX
    native_006e3e49:
        JMP native_006e371a
    native_006e3e4e:
        MOV dword ptr [ESP + 0x74],EAX
    native_006e3e52:
        FLD dword ptr [ESP + 0x33c]
    native_006e3e59:
        FSUB dword ptr [ESP + 0x334]
    native_006e3e60:
        FST dword ptr [ESP + 0xc0]
    native_006e3e67:
        FLD dword ptr [ESP + 0x344]
    native_006e3e6e:
        FSUB dword ptr [ESP + 0x334]
    native_006e3e75:
        FLD dword ptr [ESP + 0x338]
    native_006e3e7c:
        FLD dword ptr [ESP + 0x340]
    native_006e3e83:
        FSUB dword ptr [ESP + 0x330]
    native_006e3e8a:
        FXCH ST(1)
    native_006e3e8c:
        FSUB dword ptr [ESP + 0x330]
    native_006e3e93:
        FLD ST(0)
    native_006e3e95:
        FMUL st(0), ST(3)
    native_006e3e97:
        FXCH ST(2)
    native_006e3e99:
        FMUL ST(4), ST(0)
    native_006e3e9b:
        FXCH ST(4)
    native_006e3e9d:
        FSUBP ST(2), ST(0)
    native_006e3e9f:
        FXCH ST(1)
    native_006e3ea1:
        FST dword ptr [ESP + 0xbc]
    native_006e3ea8:
        FLD dword ptr [lrcGarageFloat00904904]
    native_006e3eae:
        FST dword ptr [ESP + 0xb8]
    native_006e3eb5:
        FADDP ST(1), ST(0)
    native_006e3eb7:
        FSTP dword ptr [ESP + 0x2e8]
    native_006e3ebe:
        MOV EDI,dword ptr [ESP + 0x2e8]
    native_006e3ec5:
        AND EDI,0x7fffffff
    native_006e3ecb:
        MOV dword ptr [ESP + 0x2e8],EDI
    native_006e3ed2:
        MOV EDI,0x1
    native_006e3ed7:
        FLD dword ptr [lrcGarageFloat00904920]
    native_006e3edd:
        FCOM dword ptr [ESP + 0x2e8]
    native_006e3ee4:
        FNSTSW AX
    native_006e3ee6:
        SAHF
    native_006e3ee7:
        MOV EAX,0x0
    native_006e3eec:
        JA native_006e3ef0
    native_006e3eee:
        MOV EDI,EAX
    native_006e3ef0:
        AND EDI,0xff
    native_006e3ef6:
        TEST EDI,EDI
    native_006e3ef8:
        MOV EAX,dword ptr [ESP + 0x74]
    native_006e3efc:
        JZ native_006e3f1a
    native_006e3efe:
        FLD dword ptr [lrcGarageFloat00904904]
    native_006e3f04:
        FSTP dword ptr [ESP + 0xbc]
    native_006e3f0b:
        FLD dword ptr [lrcGarageFloat00904904]
    native_006e3f11:
        FSTP dword ptr [ESP + 0xb4]
    native_006e3f18:
        JMP native_006e3f37
    native_006e3f1a:
        FLD ST(3)
    native_006e3f1c:
        FLD dword ptr [ESP + 0xbc]
    native_006e3f23:
        FDIV ST(1), ST(0)
    native_006e3f25:
        FDIVR st(0), ST(4)
    native_006e3f27:
        FXCH ST(1)
    native_006e3f29:
        FSTP dword ptr [ESP + 0xb4]
    native_006e3f30:
        FSTP dword ptr [ESP + 0xbc]
    native_006e3f37:
        MOV dword ptr [ESP + 0x74],EAX
    native_006e3f3b:
        FXCH ST(1)
    native_006e3f3d:
        FMUL ST(2), ST(0)
    native_006e3f3f:
        FXCH ST(3)
    native_006e3f41:
        FMUL dword ptr [ESP + 0xc0]
    native_006e3f48:
        FSUBRP ST(2), ST(0)
    native_006e3f4a:
        FLD dword ptr [ESP + 0xb8]
    native_006e3f51:
        FADD st(0), ST(2)
    native_006e3f53:
        FSTP dword ptr [ESP + 0x2e4]
    native_006e3f5a:
        MOV EDI,dword ptr [ESP + 0x2e4]
    native_006e3f61:
        AND EDI,0x7fffffff
    native_006e3f67:
        MOV dword ptr [ESP + 0x2e4],EDI
    native_006e3f6e:
        MOV EDI,0x1
    native_006e3f73:
        FCOMP dword ptr [ESP + 0x2e4]
    native_006e3f7a:
        FNSTSW AX
    native_006e3f7c:
        SAHF
    native_006e3f7d:
        MOV EAX,0x0
    native_006e3f82:
        JA native_006e3f86
    native_006e3f84:
        MOV EDI,EAX
    native_006e3f86:
        AND EDI,0xff
    native_006e3f8c:
        TEST EDI,EDI
    native_006e3f8e:
        MOV EAX,dword ptr [ESP + 0x74]
    native_006e3f92:
        JZ native_006e3fa7
    native_006e3f94:
        FSTP ST(0)
    native_006e3f96:
        FSTP ST(0)
    native_006e3f98:
        FLD dword ptr [lrcGarageFloat00904904]
    native_006e3f9e:
        FSTP dword ptr [ESP + 0xc0]
    native_006e3fa5:
        JMP native_006e3fc2
    native_006e3fa7:
        FDIV ST(1), ST(0)
    native_006e3fa9:
        FXCH ST(1)
    native_006e3fab:
        FSTP dword ptr [ESP + 0xb8]
    native_006e3fb2:
        FLD dword ptr [ESP + 0xc0]
    native_006e3fb9:
        FDIVRP ST(1), ST(0)
    native_006e3fbb:
        FSTP dword ptr [ESP + 0xc0]
    native_006e3fc2:
        FNSTCW word ptr [ESP + 0x2ec]
    native_006e3fc9:
        OR word ptr [ESP + 0x2ec],0x400
    native_006e3fd3:
        AND word ptr [ESP + 0x2ec],0xf7ff
    native_006e3fdd:
        FLDCW word ptr [ESP + 0x2ec]
    native_006e3fe4:
        FLD dword ptr [lrcGarageFloat00904924]
    native_006e3fea:
        MOV EDI,dword ptr [ESP + 0x40]
    native_006e3fee:
        FLD dword ptr [lrcGarageFloat00904924]
    native_006e3ff4:
        FLD dword ptr [lrcGarageFloat00904910]
    native_006e3ffa:
        MOV dword ptr [ESP + 0x10],EDX
    native_006e3ffe:
        FILD dword ptr [ESP + 0x10]
    native_006e4002:
        MOV dword ptr [ESP + 0x10],EDI
    native_006e4006:
        FILD dword ptr [ESP + 0x10]
    native_006e400a:
        FLD dword ptr [ESP + 0xbc]
    native_006e4011:
        FCHS
    native_006e4013:
        FSTP dword ptr [ESP + 0xbc]
    native_006e401a:
        FLD dword ptr [ESP + 0xc0]
    native_006e4021:
        FCHS
    native_006e4023:
        FSTP dword ptr [ESP + 0xc0]
    native_006e402a:
        MOV dword ptr [ESP + 0x74],EAX
    native_006e402e:
        MOV dword ptr [ESP + 0x78],ECX
    native_006e4032:
        MOV dword ptr [ESP + 0x7c],EBP
    native_006e4036:
        MOV ECX,dword ptr [ESP + 0x48]
    native_006e403a:
        MOV dword ptr [ESP + 0x80],ESI
    native_006e4041:
        MOV dword ptr [ESP + 0x5c],EBX
    native_006e4045:
        MOV dword ptr [ESP + 0x54],EDX
    native_006e4049:
        MOV EDX,dword ptr [ESP + 0xb0]
    native_006e4050:
        MOV EBX,dword ptr [ESP + 0x4c]
    native_006e4054:
        FSTP dword ptr [ESP + 0x68]
    native_006e4058:
        FXCH ST(1)
    native_006e405a:
        FXCH ST(3)
    native_006e405c:
        JMP native_006e4064
    native_006e405e:
        FLD dword ptr [lrcGarageFloat00904924]
    native_006e4064:
        FLD ST(1)
    native_006e4066:
        FADD st(0), ST(3)
    native_006e4068:
        FSTP dword ptr [ESP + 0x70]
    native_006e406c:
        FXCH ST(2)
    native_006e406e:
        FSTP dword ptr [ESP + 0x6c]
    native_006e4072:
        FSTP dword ptr [ESP + 0x64]
    native_006e4076:
        FSTP dword ptr [ESP + 0x60]
    native_006e407a:
        MOVSX EBP,word ptr [ESP + 0x39c]
    native_006e4082:
        MOVSX ESI,word ptr [ESP + 0x39e]
    native_006e408a:
        MOV dword ptr [ESP + 0x10],EBP
    native_006e408e:
        FILD dword ptr [ESP + 0x10]
    native_006e4092:
        FDIVR dword ptr [ESP + 0x70]
    native_006e4096:
        FLD dword ptr [ESP + 0x68]
    native_006e409a:
        FADD dword ptr [ESP + 0x60]
    native_006e409e:
        MOV dword ptr [ESP + 0x10],ESI
    native_006e40a2:
        FILD dword ptr [ESP + 0x10]
    native_006e40a6:
        FDIVP ST(1), ST(0)
    native_006e40a8:
        FSUBR dword ptr [ESP + 0x334]
    native_006e40af:
        FXCH ST(1)
    native_006e40b1:
        FSUBR dword ptr [ESP + 0x330]
    native_006e40b8:
        FLD dword ptr [ESP + 0xbc]
    native_006e40bf:
        FMUL st(0), ST(1)
    native_006e40c1:
        FLD dword ptr [ESP + 0xb4]
    native_006e40c8:
        FMUL st(0), ST(3)
    native_006e40ca:
        FADDP ST(1), ST(0)
    native_006e40cc:
        FXCH ST(1)
    native_006e40ce:
        FMUL dword ptr [ESP + 0xc0]
    native_006e40d5:
        FXCH ST(2)
    native_006e40d7:
        FMUL dword ptr [ESP + 0xb8]
    native_006e40de:
        FADDP ST(2), ST(0)
    native_006e40e0:
        FLD dword ptr [ESP + 0x384]
    native_006e40e7:
        FSUB dword ptr [ESP + 0x378]
    native_006e40ee:
        FMUL st(0), ST(1)
    native_006e40f0:
        FLD dword ptr [ESP + 0x388]
    native_006e40f7:
        FSUB dword ptr [ESP + 0x37c]
    native_006e40fe:
        FLD dword ptr [ESP + 0x38c]
    native_006e4105:
        FXCH ST(1)
    native_006e4107:
        FMUL st(0), ST(3)
    native_006e4109:
        FXCH ST(1)
    native_006e410b:
        FSUB dword ptr [ESP + 0x380]
    native_006e4112:
        FMULP ST(3), ST(0)
    native_006e4114:
        FXCH ST(1)
    native_006e4116:
        FADD dword ptr [ESP + 0x378]
    native_006e411d:
        FXCH ST(1)
    native_006e411f:
        FADD dword ptr [ESP + 0x37c]
    native_006e4126:
        FXCH ST(2)
    native_006e4128:
        FADD dword ptr [ESP + 0x380]
    native_006e412f:
        FLD dword ptr [ESP + 0x390]
    native_006e4136:
        FSUB dword ptr [ESP + 0x378]
    native_006e413d:
        FMUL st(0), ST(4)
    native_006e413f:
        FADDP ST(2), ST(0)
    native_006e4141:
        FLD dword ptr [ESP + 0x394]
    native_006e4148:
        FSUB dword ptr [ESP + 0x37c]
    native_006e414f:
        FLD dword ptr [ESP + 0x398]
    native_006e4156:
        FXCH ST(1)
    native_006e4158:
        FMUL st(0), ST(5)
    native_006e415a:
        FADDP ST(4), ST(0)
    native_006e415c:
        FSUB dword ptr [ESP + 0x380]
    native_006e4163:
        FMULP ST(4), ST(0)
    native_006e4165:
        FADDP ST(3), ST(0)
    native_006e4167:
        FST dword ptr [ESP + 0x3b0]
    native_006e416e:
        FXCH ST(1)
    native_006e4170:
        FST dword ptr [ESP + 0x3b4]
    native_006e4177:
        FXCH ST(2)
    native_006e4179:
        FST dword ptr [ESP + 0x3b8]
    native_006e4180:
        FLD dword ptr [EBX]
    native_006e4182:
        FMULP ST(2), ST(0)
    native_006e4184:
        FXCH ST(1)
    native_006e4186:
        FADD dword ptr [EBX + 0x24]
    native_006e4189:
        FLD dword ptr [EBX + 0xc]
    native_006e418c:
        FMULP ST(3), ST(0)
    native_006e418e:
        FADDP ST(2), ST(0)
    native_006e4190:
        FLD dword ptr [EBX + 0x18]
    native_006e4193:
        FMULP ST(1), ST(0)
    native_006e4195:
        FADDP ST(1), ST(0)
    native_006e4197:
        FSTP dword ptr [ESP + 0x3a4]
    native_006e419e:
        FLD dword ptr [EBX + 0x4]
    native_006e41a1:
        FMUL dword ptr [ESP + 0x3b0]
    native_006e41a8:
        FADD dword ptr [EBX + 0x28]
    native_006e41ab:
        FLD dword ptr [EBX + 0x10]
    native_006e41ae:
        FMUL dword ptr [ESP + 0x3b4]
    native_006e41b5:
        FADDP ST(1), ST(0)
    native_006e41b7:
        FLD dword ptr [EBX + 0x1c]
    native_006e41ba:
        FMUL dword ptr [ESP + 0x3b8]
    native_006e41c1:
        FADDP ST(1), ST(0)
    native_006e41c3:
        FSTP dword ptr [ESP + 0x3a8]
    native_006e41ca:
        FLD dword ptr [EBX + 0x8]
    native_006e41cd:
        FMUL dword ptr [ESP + 0x3b0]
    native_006e41d4:
        FADD dword ptr [EBX + 0x2c]
    native_006e41d7:
        FLD dword ptr [EBX + 0x14]
    native_006e41da:
        FMUL dword ptr [ESP + 0x3b4]
    native_006e41e1:
        FADDP ST(1), ST(0)
    native_006e41e3:
        FLD dword ptr [EBX + 0x20]
    native_006e41e6:
        FMUL dword ptr [ESP + 0x3b8]
    native_006e41ed:
        FADDP ST(1), ST(0)
    native_006e41ef:
        FST dword ptr [ESP + 0x3ac]
    native_006e41f6:
        FLD dword ptr [lrcGarageFloat00904904]
    native_006e41fc:
        FCOM ST(1)
    native_006e41fe:
        FNSTSW AX
    native_006e4200:
        SAHF
    native_006e4201:
        JBE native_006e420c
    native_006e4203:
        FSTP ST(1)
    native_006e4205:
        FSTP ST(0)
    native_006e4207:
        JMP native_006e4608
    native_006e420c:
        FXCH ST(1)
    native_006e420e:
        FCOM ST(2)
    native_006e4210:
        FNSTSW AX
    native_006e4212:
        SAHF
    native_006e4213:
        JBE native_006e421e
    native_006e4215:
        FSTP ST(0)
    native_006e4217:
        FSTP ST(0)
    native_006e4219:
        JMP native_006e4608
    native_006e421e:
        FSTP ST(2)
    native_006e4220:
        MOV EAX,dword ptr [ESP + 0x3d0]
    native_006e4227:
        MOVSX EBP,word ptr [ESP + 0x2f0]
    native_006e422f:
        MOVSX ESI,word ptr [ESP + 0x2f2]
    native_006e4237:
        FLD dword ptr [EAX + 0x8]
    native_006e423a:
        FXCH ST(1)
    native_006e423c:
        FADDP ST(2), ST(0)
    native_006e423e:
        MOVZX EDI,byte ptr [ESP + 0x408]
    native_006e4246:
        FSUB dword ptr [EAX]
    native_006e4248:
        TEST EDI,EDI
    native_006e424a:
        FMUL dword ptr [ESP + 0x3a4]
    native_006e4251:
        FADD dword ptr [EAX]
    native_006e4253:
        FLD dword ptr [EAX + 0xc]
    native_006e4256:
        FSUB dword ptr [EAX + 0x4]
    native_006e4259:
        FMUL dword ptr [ESP + 0x3a8]
    native_006e4260:
        FADD dword ptr [EAX + 0x4]
    native_006e4263:
        MOV dword ptr [ESP + 0x10],EBP
    native_006e4267:
        FILD dword ptr [ESP + 0x10]
    native_006e426b:
        FMULP ST(2), ST(0)
    native_006e426d:
        MOV dword ptr [ESP + 0x10],ESI
    native_006e4271:
        FILD dword ptr [ESP + 0x10]
    native_006e4275:
        FMULP ST(1), ST(0)
    native_006e4277:
        FXCH ST(1)
    native_006e4279:
        FADD dword ptr [lrcGarageFloat00904924]
    native_006e427f:
        FST dword ptr [ESP + 0x3a4]
    native_006e4286:
        FXCH ST(1)
    native_006e4288:
        FADD dword ptr [lrcGarageFloat00904924]
    native_006e428e:
        FSTP dword ptr [ESP + 0x3a8]
    native_006e4295:
        FXCH ST(1)
    native_006e4297:
        FSTP dword ptr [ESP + 0x3ac]
    native_006e429e:
        JZ native_006e4369
    native_006e42a4:
        FSTP dword ptr [ESP + 0x31c]
    native_006e42ab:
        FLD dword ptr [ESP + 0x31c]
    native_006e42b2:
        FISTP dword ptr [ESP + 0x304]
    native_006e42b9:
        MOV ESI,dword ptr [ESP + 0x304]
    native_006e42c0:
        MOV EAX,dword ptr [ESP + 0x3a8]
    native_006e42c7:
        MOV dword ptr [ESP + 0x314],EAX
    native_006e42ce:
        FLD dword ptr [ESP + 0x314]
    native_006e42d5:
        FISTP dword ptr [ESP + 0x300]
    native_006e42dc:
        MOV EBP,dword ptr [ESP + 0x300]
    native_006e42e3:
        CMP ESI,ECX
    native_006e42e5:
        JL native_006e435e
    native_006e42e7:
        CMP ESI,EDX
    native_006e42e9:
        JG native_006e4353
    native_006e42eb:
        MOV EAX,dword ptr [ESP + 0x44]
    native_006e42ef:
        CMP EBP,EAX
    native_006e42f1:
        JL native_006e4348
    native_006e42f3:
        FLD dword ptr [lrcGarageFloat00904910]
    native_006e42f9:
        MOV EAX,dword ptr [ESP + 0x84]
    native_006e4300:
        CMP EBP,EAX
    native_006e4302:
        JG native_006e4608
    native_006e4308:
        ADD ESI,ESI
    native_006e430a:
        ADD ESI,ESI
    native_006e430c:
        MOV EAX,dword ptr [ESP + 0x2fc]
    native_006e4313:
        ADD ESI,dword ptr [ESP + 0x2f8]
    native_006e431a:
        IMUL EAX,EBP
    native_006e431d:
        MOVZX EBP,byte ptr [EAX + ESI*0x1 + 0x2]
    native_006e4322:
        ADD dword ptr [ESP + 0x74],EBP
    native_006e4326:
        MOVZX EDI,byte ptr [EAX + ESI*0x1 + 0x1]
    native_006e432b:
        MOVZX EBP,byte ptr [EAX + ESI*0x1]
    native_006e432f:
        ADD dword ptr [ESP + 0x78],EDI
    native_006e4333:
        MOVZX ESI,byte ptr [EAX + ESI*0x1 + 0x3]
    native_006e4338:
        ADD dword ptr [ESP + 0x7c],EBP
    native_006e433c:
        ADD dword ptr [ESP + 0x80],ESI
    native_006e4343:
        JMP native_006e4608
    native_006e4348:
        FLD dword ptr [lrcGarageFloat00904910]
    native_006e434e:
        JMP native_006e4608
    native_006e4353:
        FLD dword ptr [lrcGarageFloat00904910]
    native_006e4359:
        JMP native_006e4608
    native_006e435e:
        FLD dword ptr [lrcGarageFloat00904910]
    native_006e4364:
        JMP native_006e4608
    native_006e4369:
        FSTP dword ptr [ESP + 0x32c]
    native_006e4370:
        FLD dword ptr [ESP + 0x32c]
    native_006e4377:
        FISTP dword ptr [ESP + 0x30c]
    native_006e437e:
        MOV EBP,dword ptr [ESP + 0x30c]
    native_006e4385:
        MOV EAX,dword ptr [ESP + 0x3a8]
    native_006e438c:
        FILD dword ptr [ESP + 0x30c]
    native_006e4393:
        FSUBR dword ptr [ESP + 0x3a4]
    native_006e439a:
        FSTP dword ptr [ESP + 0xac]
    native_006e43a1:
        MOV dword ptr [ESP + 0x324],EAX
    native_006e43a8:
        FLD dword ptr [ESP + 0x324]
    native_006e43af:
        FISTP dword ptr [ESP + 0x308]
    native_006e43b6:
        MOV EAX,dword ptr [ESP + 0x308]
    native_006e43bd:
        XOR ESI,ESI
    native_006e43bf:
        LEA EDI,[EAX + 0x1]
    native_006e43c2:
        FILD dword ptr [ESP + 0x308]
    native_006e43c9:
        MOV EBX,dword ptr [ESP + 0x28]
    native_006e43cd:
        FSUBR dword ptr [ESP + 0x3a8]
    native_006e43d4:
        MOV dword ptr [ESP + 0xa8],ESI
    native_006e43db:
        LEA ESI,[EBP + 0x1]
    native_006e43de:
        FLD dword ptr [ESP + 0xac]
    native_006e43e5:
        FMUL st(0), ST(1)
    native_006e43e7:
        MOV dword ptr [ESP + 0x98],EDI
    native_006e43ee:
        MOV dword ptr [ESP + 0x9c],ESI
    native_006e43f5:
        MOV dword ptr [ESP + 0xa0],EAX
    native_006e43fc:
        MOV dword ptr [ESP + 0x94],EBP
    native_006e4403:
        MOV EBP,dword ptr [ESP + 0xa8]
    native_006e440a:
        MOV EAX,dword ptr [ESP + 0x2c]
    native_006e440e:
        FSTP dword ptr [ESP + 0x88]
    native_006e4415:
        FSTP dword ptr [ESP + 0xa4]
    native_006e441c:
        TEST EBP,EBP
    native_006e441e:
        JZ native_006e472c
    native_006e4424:
        CMP EBP,0x1
    native_006e4427:
        JZ native_006e4476
    native_006e4429:
        CMP EBP,0x2
    native_006e442c:
        JNZ native_006e4456
    native_006e442e:
        MOV EBX,dword ptr [ESP + 0x94]
    native_006e4435:
        MOV EAX,dword ptr [ESP + 0x98]
    native_006e443c:
        FLD dword ptr [lrcGarageFloat00904910]
    native_006e4442:
        FSUB dword ptr [ESP + 0xac]
    native_006e4449:
        FMUL dword ptr [ESP + 0xa4]
    native_006e4450:
        FSTP dword ptr [ESP + 0x30]
    native_006e4454:
        JMP native_006e449c
    native_006e4456:
        CMP EBP,0x3
    native_006e4459:
        JNZ native_006e449c
    native_006e445b:
        MOV EBX,dword ptr [ESP + 0x9c]
    native_006e4462:
        MOV EAX,dword ptr [ESP + 0x98]
    native_006e4469:
        FLD dword ptr [ESP + 0x88]
    native_006e4470:
        FSTP dword ptr [ESP + 0x30]
    native_006e4474:
        JMP native_006e449c
    native_006e4476:
        MOV EBX,dword ptr [ESP + 0x9c]
    native_006e447d:
        MOV EAX,dword ptr [ESP + 0xa0]
    native_006e4484:
        FLD dword ptr [lrcGarageFloat00904910]
    native_006e448a:
        FSUB dword ptr [ESP + 0xa4]
    native_006e4491:
        FMUL dword ptr [ESP + 0xac]
    native_006e4498:
        FSTP dword ptr [ESP + 0x30]
    native_006e449c:
        CMP EBX,ECX
    native_006e449e:
        JL native_006e45ec
    native_006e44a4:
        CMP EBX,EDX
    native_006e44a6:
        JG native_006e45ec
    native_006e44ac:
        MOV ESI,dword ptr [ESP + 0x44]
    native_006e44b0:
        CMP EAX,ESI
    native_006e44b2:
        JL native_006e45ec
    native_006e44b8:
        MOV ESI,dword ptr [ESP + 0x84]
    native_006e44bf:
        CMP EAX,ESI
    native_006e44c1:
        JG native_006e45ec
    native_006e44c7:
        MOV EDI,EAX
    native_006e44c9:
        LEA ESI,[EBX + EBX*0x1]
    native_006e44cc:
        IMUL EDI,dword ptr [ESP + 0x2fc]
    native_006e44d4:
        ADD EDI,dword ptr [ESP + 0x2f8]
    native_006e44db:
        MOV dword ptr [ESP + 0x90],EDI
    native_006e44e2:
        MOV dword ptr [ESP + 0x8c],ESI
    native_006e44e9:
        MOVZX ESI,byte ptr [EDI + EBX*0x4 + 0x2]
    native_006e44ee:
        MOV dword ptr [ESP + 0x10],ESI
    native_006e44f2:
        FILD dword ptr [ESP + 0x10]
    native_006e44f6:
        FMUL dword ptr [ESP + 0x30]
    native_006e44fa:
        FSTP dword ptr [ESP + 0x374]
    native_006e4501:
        FLD dword ptr [ESP + 0x374]
    native_006e4508:
        FISTP dword ptr [ESP + 0x354]
    native_006e450f:
        MOV ESI,dword ptr [ESP + 0x74]
    native_006e4513:
        MOV EDI,dword ptr [ESP + 0x90]
    native_006e451a:
        ADD ESI,dword ptr [ESP + 0x354]
    native_006e4521:
        MOV dword ptr [ESP + 0x74],ESI
    native_006e4525:
        MOV ESI,dword ptr [ESP + 0x8c]
    native_006e452c:
        MOVZX ESI,byte ptr [EDI + ESI*0x2 + 0x1]
    native_006e4531:
        MOV dword ptr [ESP + 0x10],ESI
    native_006e4535:
        FILD dword ptr [ESP + 0x10]
    native_006e4539:
        FMUL dword ptr [ESP + 0x30]
    native_006e453d:
        FSTP dword ptr [ESP + 0x36c]
    native_006e4544:
        FLD dword ptr [ESP + 0x36c]
    native_006e454b:
        FISTP dword ptr [ESP + 0x350]
    native_006e4552:
        MOV ESI,dword ptr [ESP + 0x78]
    native_006e4556:
        MOV EDI,dword ptr [ESP + 0x90]
    native_006e455d:
        ADD ESI,dword ptr [ESP + 0x350]
    native_006e4564:
        MOV dword ptr [ESP + 0x78],ESI
    native_006e4568:
        MOV ESI,dword ptr [ESP + 0x8c]
    native_006e456f:
        MOVZX ESI,byte ptr [EDI + ESI*0x2]
    native_006e4573:
        MOV dword ptr [ESP + 0x10],ESI
    native_006e4577:
        FILD dword ptr [ESP + 0x10]
    native_006e457b:
        FMUL dword ptr [ESP + 0x30]
    native_006e457f:
        FSTP dword ptr [ESP + 0x364]
    native_006e4586:
        FLD dword ptr [ESP + 0x364]
    native_006e458d:
        FISTP dword ptr [ESP + 0x34c]
    native_006e4594:
        MOV ESI,dword ptr [ESP + 0x7c]
    native_006e4598:
        MOV EDI,dword ptr [ESP + 0x90]
    native_006e459f:
        ADD ESI,dword ptr [ESP + 0x34c]
    native_006e45a6:
        MOV dword ptr [ESP + 0x7c],ESI
    native_006e45aa:
        MOV ESI,dword ptr [ESP + 0x8c]
    native_006e45b1:
        MOVZX ESI,byte ptr [EDI + ESI*0x2 + 0x3]
    native_006e45b6:
        MOV dword ptr [ESP + 0x10],ESI
    native_006e45ba:
        FILD dword ptr [ESP + 0x10]
    native_006e45be:
        FMUL dword ptr [ESP + 0x30]
    native_006e45c2:
        FSTP dword ptr [ESP + 0x35c]
    native_006e45c9:
        FLD dword ptr [ESP + 0x35c]
    native_006e45d0:
        FISTP dword ptr [ESP + 0x348]
    native_006e45d7:
        MOV ESI,dword ptr [ESP + 0x80]
    native_006e45de:
        ADD ESI,dword ptr [ESP + 0x348]
    native_006e45e5:
        MOV dword ptr [ESP + 0x80],ESI
    native_006e45ec:
        INC EBP
    native_006e45ed:
        CMP EBP,0x4
    native_006e45f0:
        JC native_006e441c
    native_006e45f6:
        MOV dword ptr [ESP + 0x28],EBX
    native_006e45fa:
        MOV EBX,dword ptr [ESP + 0x4c]
    native_006e45fe:
        MOV dword ptr [ESP + 0x2c],EAX
    native_006e4602:
        FLD dword ptr [lrcGarageFloat00904910]
    native_006e4608:
        FLD dword ptr [ESP + 0x60]
    native_006e460c:
        FADD st(0), ST(1)
    native_006e460e:
        FCOM ST(1)
    native_006e4610:
        FNSTSW AX
    native_006e4612:
        FSTP dword ptr [ESP + 0x60]
    native_006e4616:
        SAHF
    native_006e4617:
        JC native_006e407a
    native_006e461d:
        FLD dword ptr [ESP + 0x6c]
    native_006e4621:
        FADD st(0), ST(1)
    native_006e4623:
        FCOM ST(1)
    native_006e4625:
        FNSTSW AX
    native_006e4627:
        FLD dword ptr [ESP + 0x64]
    native_006e462b:
        SAHF
    native_006e462c:
        JC native_006e405e
    native_006e4632:
        JMP native_006e46a2
    native_006e4634:
        MOV EDX,0x4
    native_006e4639:
        JMP native_006e1bbe
    native_006e463e:
        MOV EDX,0x10
    native_006e4643:
        JMP native_006e1bbe
    native_006e4648:
        MOV EDX,0xc
    native_006e464d:
        JMP native_006e1bbe
    native_006e4652:
        MOV EDX,0x8
    native_006e4657:
        JMP native_006e1bbe
    native_006e465c:
        MOV EDX,0x4
    native_006e4661:
        JMP native_006e1bbe
    native_006e4666:
        MOV ECX,dword ptr [ESP + 0x3d4]
    native_006e466d:
        MOV EAX,dword ptr [ECX]
    native_006e466f:
        CALL dword ptr [EAX + 0x64]
    native_006e4672:
        MOV EAX,dword ptr [ESP + 0x3d8]
    native_006e4679:
        TEST EAX,EAX
    native_006e467b:
        JZ native_006e4685
    native_006e467d:
        MOV EAX,dword ptr [ESP + 0x20]
    native_006e4681:
        TEST EAX,EAX
    native_006e4683:
        JZ native_006e4694
    native_006e4685:
        XOR EAX,EAX
    native_006e4687:
        ADD ESP,0x3bc
    native_006e468d:
        POP EBX
    native_006e468e:
        POP EBP
    native_006e468f:
        POP ESI
    native_006e4690:
        POP EDI
    native_006e4691:
        RET 0x50
    native_006e4694:
        MOV ECX,dword ptr [ESP + 0x3d8]
    native_006e469b:
        MOV EAX,dword ptr [ECX]
    native_006e469d:
        CALL dword ptr [EAX + 0x64]
    native_006e46a0:
        JMP native_006e4685
    native_006e46a2:
        FSTP ST(1)
    native_006e46a4:
        FSTP ST(0)
    native_006e46a6:
        FSTP ST(0)
    native_006e46a8:
        MOV dword ptr [ESP + 0xb0],EDX
    native_006e46af:
        MOV EAX,dword ptr [ESP + 0x74]
    native_006e46b3:
        MOV ECX,dword ptr [ESP + 0x78]
    native_006e46b7:
        MOV EBP,dword ptr [ESP + 0x7c]
    native_006e46bb:
        MOV ESI,dword ptr [ESP + 0x80]
    native_006e46c2:
        MOV EBX,dword ptr [ESP + 0x5c]
    native_006e46c6:
        MOV EDX,dword ptr [ESP + 0x54]
    native_006e46ca:
        MOV EDI,EAX
    native_006e46cc:
        SAR EDI,0x1
    native_006e46ce:
        SHR EDI,0x1e
    native_006e46d1:
        ADD EDI,EAX
    native_006e46d3:
        SAR EDI,0x2
    native_006e46d6:
        MOV dword ptr [ESP + 0xa8],EDI
    native_006e46dd:
        MOV EAX,ECX
    native_006e46df:
        SAR EAX,0x1
    native_006e46e1:
        SHR EAX,0x1e
    native_006e46e4:
        ADD EAX,ECX
    native_006e46e6:
        SAR EAX,0x2
    native_006e46e9:
        MOV dword ptr [ESP + 0xa0],EAX
    native_006e46f0:
        MOV ECX,EBP
    native_006e46f2:
        SAR ECX,0x1
    native_006e46f4:
        SHR ECX,0x1e
    native_006e46f7:
        ADD ECX,EBP
    native_006e46f9:
        SAR ECX,0x2
    native_006e46fc:
        MOV dword ptr [ESP + 0x9c],ECX
    native_006e4703:
        MOV EDI,ESI
    native_006e4705:
        SAR EDI,0x1
    native_006e4707:
        SHR EDI,0x1e
    native_006e470a:
        ADD EDI,ESI
    native_006e470c:
        SAR EDI,0x2
    native_006e470f:
        FNSTCW word ptr [ESP + 0x2c0]
    native_006e4716:
        AND word ptr [ESP + 0x2c0],0xf3ff
    native_006e4720:
        FLDCW word ptr [ESP + 0x2c0]
    native_006e4727:
        JMP native_006e3b66
    native_006e472c:
        MOV EBX,dword ptr [ESP + 0x94]
    native_006e4733:
        MOV EAX,dword ptr [ESP + 0xa0]
    native_006e473a:
        FLD dword ptr [lrcGarageFloat00904910]
    native_006e4740:
        FLD dword ptr [ESP + 0xac]
    native_006e4747:
        FSUBR st(0), ST(1)
    native_006e4749:
        FXCH ST(1)
    native_006e474b:
        FSUB dword ptr [ESP + 0xa4]
    native_006e4752:
        FMULP ST(1), ST(0)
    native_006e4754:
        FSTP dword ptr [ESP + 0x30]
    native_006e4758:
        JMP native_006e449c
    native_006e475d:
        MOVSX ECX,word ptr [ESP + 0x39c]
    native_006e4765:
        JMP native_006e373e
    native_006e476a:
        MOVSX EAX,word ptr [ESP + 0x39e]
    native_006e4772:
        JMP native_006e30d8
    native_006e4777:
        MOV ESI,dword ptr [ESP + 0x24]
    native_006e477b:
        MOV EDI,dword ptr [ESP + 0x3dc]
    native_006e4782:
        JMP native_006e2c80
    native_006e4787:
        MOV EDX,dword ptr [ESP + 0x24]
    native_006e478b:
        LEA ESI,[EDX + EDX*0x1]
    native_006e478e:
        ADD ESI,ESI
    native_006e4790:
        LEA EDX,[ESI + ESI*0x1]
    native_006e4793:
        ADD EDX,ESI
    native_006e4795:
        ADD EDX,dword ptr [ESP + 0x23c]
    native_006e479c:
        MOV ESI,dword ptr [EDX + EBP*0x4]
    native_006e479f:
        JMP native_006e286e
    native_006e47a4:
        XOR EDX,EDX
    native_006e47a6:
        ADD EAX,EAX
    native_006e47a8:
        ADD EAX,EAX
    native_006e47aa:
        MOV dword ptr [ESP + 0x24],ESI
    native_006e47ae:
        MOV EBX,EAX
    native_006e47b0:
        MOV EBP,EDX
    native_006e47b2:
        MOV ESI,dword ptr [ESP + 0xd0]
    native_006e47b9:
        MOV EDX,dword ptr [EDI + 0x10]
    native_006e47bc:
        NEG EDX
    native_006e47be:
        MOV ECX,dword ptr [ESP + 0x34]
    native_006e47c2:
        IMUL EDX,ECX
    native_006e47c5:
        MOV EAX,dword ptr [ESP + 0x23c]
    native_006e47cc:
        ADD EAX,EBX
    native_006e47ce:
        ADD EDX,dword ptr [ESP + 0x2a4]
    native_006e47d5:
        MOV EAX,dword ptr [EAX + EBP*0x4]
    native_006e47d8:
        IMUL EAX,ECX
    native_006e47db:
        ADD EDX,EAX
    native_006e47dd:
        PUSH 0x3
    native_006e47df:
        MOV ECX,dword ptr [ESP + 0x3c]
    native_006e47e3:
        PUSH ECX
    native_006e47e4:
        PUSH ESI
    native_006e47e5:
        LEA ECX,[ESP + 0x234]
    native_006e47ec:
        CALL lrcGarageDecodeVertex
    native_006e47f1:
        FLD dword ptr [ESP + 0x228]
    native_006e47f8:
        INC EBP
    native_006e47f9:
        FLD dword ptr [ESP + 0x280]
    native_006e4800:
        FCOM ST(1)
    native_006e4802:
        FNSTSW AX
    native_006e4804:
        SAHF
    native_006e4805:
        FXCH ST(1)
    native_006e4807:
        JBE native_006e480b
    native_006e4809:
        FST ST(1)
    native_006e480b:
        FXCH ST(1)
    native_006e480d:
        FSTP dword ptr [ESP + 0x280]
    native_006e4814:
        FLD dword ptr [ESP + 0x28c]
    native_006e481b:
        FCOM ST(1)
    native_006e481d:
        FNSTSW AX
    native_006e481f:
        SAHF
    native_006e4820:
        JC native_006e4824
    native_006e4822:
        FST ST(1)
    native_006e4824:
        FSTP ST(0)
    native_006e4826:
        FSTP dword ptr [ESP + 0x28c]
    native_006e482d:
        FLD dword ptr [ESP + 0x22c]
    native_006e4834:
        FLD dword ptr [ESP + 0x284]
    native_006e483b:
        FCOM ST(1)
    native_006e483d:
        FNSTSW AX
    native_006e483f:
        SAHF
    native_006e4840:
        FXCH ST(1)
    native_006e4842:
        JBE native_006e4846
    native_006e4844:
        FST ST(1)
    native_006e4846:
        FXCH ST(1)
    native_006e4848:
        FSTP dword ptr [ESP + 0x284]
    native_006e484f:
        FLD dword ptr [ESP + 0x290]
    native_006e4856:
        FCOM ST(1)
    native_006e4858:
        FNSTSW AX
    native_006e485a:
        SAHF
    native_006e485b:
        JC native_006e485f
    native_006e485d:
        FST ST(1)
    native_006e485f:
        FSTP ST(0)
    native_006e4861:
        FSTP dword ptr [ESP + 0x290]
    native_006e4868:
        FLD dword ptr [ESP + 0x230]
    native_006e486f:
        FLD dword ptr [ESP + 0x288]
    native_006e4876:
        FCOM ST(1)
    native_006e4878:
        FNSTSW AX
    native_006e487a:
        SAHF
    native_006e487b:
        FXCH ST(1)
    native_006e487d:
        JBE native_006e4881
    native_006e487f:
        FST ST(1)
    native_006e4881:
        FXCH ST(1)
    native_006e4883:
        FSTP dword ptr [ESP + 0x288]
    native_006e488a:
        FLD dword ptr [ESP + 0x294]
    native_006e4891:
        FCOM ST(1)
    native_006e4893:
        FNSTSW AX
    native_006e4895:
        SAHF
    native_006e4896:
        JC native_006e489a
    native_006e4898:
        FST ST(1)
    native_006e489a:
        FSTP ST(0)
    native_006e489c:
        CMP EBP,0x3
    native_006e489f:
        FSTP dword ptr [ESP + 0x294]
    native_006e48a6:
        JC native_006e47b9
    native_006e48ac:
        MOV ESI,dword ptr [ESP + 0x24]
    native_006e48b0:
        MOVZX EBX,byte ptr [ESP + 0x404]
    native_006e48b8:
        MOVZX EBP,byte ptr [ESP + 0x400]
    native_006e48c0:
        JMP native_006e2817
    native_006e48c5:
        MOV EBP,dword ptr [ESP + 0x268]
    native_006e48cc:
        MOV ECX,dword ptr [ESP + 0x270]
    native_006e48d3:
        CMP ECX,EBP
    native_006e48d5:
        JLE native_006e4a4e
    native_006e48db:
        MOV EDX,dword ptr [ESP + 0x26c]
    native_006e48e2:
        MOV EAX,dword ptr [ESP + 0x274]
    native_006e48e9:
        CMP EAX,EDX
    native_006e48eb:
        JLE native_006e4a4e
    native_006e48f1:
        MOVSX EBX,word ptr [ESP + 0x39c]
    native_006e48f9:
        DEC EBX
    native_006e48fa:
        CMP EBX,ECX
    native_006e48fc:
        JL native_006e4900
    native_006e48fe:
        MOV EBX,ECX
    native_006e4900:
        XOR ECX,ECX
    native_006e4902:
        TEST EBP,EBP
    native_006e4904:
        MOV dword ptr [ESP + 0x270],EBX
    native_006e490b:
        JGE native_006e490f
    native_006e490d:
        MOV EBP,ECX
    native_006e490f:
        MOV dword ptr [ESP + 0x268],EBP
    native_006e4916:
        MOVSX EBP,word ptr [ESP + 0x39e]
    native_006e491e:
        DEC EBP
    native_006e491f:
        CMP EBP,EAX
    native_006e4921:
        JL native_006e4925
    native_006e4923:
        MOV EBP,EAX
    native_006e4925:
        MOV dword ptr [ESP + 0x274],EBP
    native_006e492c:
        TEST EDX,EDX
    native_006e492e:
        MOV EAX,dword ptr [ESP + 0x3d8]
    native_006e4935:
        JGE native_006e4939
    native_006e4937:
        MOV EDX,ECX
    native_006e4939:
        TEST EAX,EAX
    native_006e493b:
        MOV dword ptr [ESP + 0x26c],EDX
    native_006e4942:
        JZ native_006e4958
    native_006e4944:
        MOV ECX,dword ptr [ESP + 0x3d8]
    native_006e494b:
        MOV EDX,dword ptr [ECX]
    native_006e494d:
        LEA EAX,[ESP + 0x268]
    native_006e4954:
        PUSH EAX
    native_006e4955:
        CALL dword ptr [EDX + 0x68]
    native_006e4958:
        MOVZX EAX,byte ptr [ESP + 0x404]
    native_006e4960:
        TEST EAX,EAX
    native_006e4962:
        JNZ native_006e4a4e
    native_006e4968:
        MOV EBX,dword ptr [ESP + 0x26c]
    native_006e496f:
        CMP EBX,dword ptr [ESP + 0x274]
    native_006e4976:
        JNC native_006e4a4e
    native_006e497c:
        MOVSX ECX,word ptr [ESP + 0x39c]
    native_006e4984:
        IMUL ECX,EBX
    native_006e4987:
        MOV EDX,dword ptr [ESP + 0x268]
    native_006e498e:
        ADD EDX,ECX
    native_006e4990:
        MOV EAX,dword ptr [ESP + 0x270]
    native_006e4997:
        ADD EAX,ECX
    native_006e4999:
        CMP EDX,EAX
    native_006e499b:
        JLE native_006e49a3
    native_006e499d:
        MOV ECX,EDX
    native_006e499f:
        MOV EDX,EAX
    native_006e49a1:
        MOV EAX,ECX
    native_006e49a3:
        INC EAX
    native_006e49a4:
        CMP EDX,EAX
    native_006e49a6:
        JZ native_006e49da
    native_006e49a8:
        MOV ECX,EDX
    native_006e49aa:
        AND ECX,0x1f
    native_006e49ad:
        JZ native_006e49da
    native_006e49af:
        MOV EDI,EDX
    native_006e49b1:
        SAR EDI,0x5
    native_006e49b4:
        XOR ESI,ESI
    native_006e49b6:
        MOV EBP,0x1
    native_006e49bb:
        SHL EBP,CL
    native_006e49bd:
        TEST ECX,ECX
    native_006e49bf:
        JZ native_006e49cf
    native_006e49c1:
        CMP EDX,EAX
    native_006e49c3:
        JGE native_006e49cf
    native_006e49c5:
        OR ESI,EBP
    native_006e49c7:
        ADD EBP,EBP
    native_006e49c9:
        INC EDX
    native_006e49ca:
        TEST DL,0x1f
    native_006e49cd:
        JNZ native_006e49c1
    native_006e49cf:
        MOV ECX,lrcGarageDecalMask
        MOV ECX,dword ptr [ECX + 8]
    native_006e49d5:
        NOT ESI
    native_006e49d7:
        AND dword ptr [ECX + EDI*0x4],ESI
    native_006e49da:
        MOV ESI,EAX
    native_006e49dc:
        AND ESI,0x1f
    native_006e49df:
        JZ native_006e4a16
    native_006e49e1:
        MOV EBP,EAX
    native_006e49e3:
        SAR EBP,0x5
    native_006e49e6:
        LEA ECX,[EAX + -0x1]
    native_006e49e9:
        MOV dword ptr [ESP + 0x24],EBP
    native_006e49ed:
        XOR EBP,EBP
    native_006e49ef:
        MOV EDI,0x1
    native_006e49f4:
        SHL EDI,CL
    native_006e49f6:
        TEST ESI,ESI
    native_006e49f8:
        JZ native_006e4a07
    native_006e49fa:
        CMP EAX,EDX
    native_006e49fc:
        JLE native_006e4a07
    native_006e49fe:
        OR EBP,EDI
    native_006e4a00:
        SAR EDI,0x1
    native_006e4a02:
        DEC EAX
    native_006e4a03:
        TEST AL,0x1f
    native_006e4a05:
        JNZ native_006e49fa
    native_006e4a07:
        MOV ECX,lrcGarageDecalMask
        MOV ECX,dword ptr [ECX + 8]
    native_006e4a0d:
        NOT EBP
    native_006e4a0f:
        MOV ESI,dword ptr [ESP + 0x24]
    native_006e4a13:
        AND dword ptr [ECX + ESI*0x4],EBP
    native_006e4a16:
        CMP EAX,EDX
    native_006e4a18:
        JZ native_006e4a39
    native_006e4a1a:
        SUB EAX,EDX
    native_006e4a1c:
        INC EAX
    native_006e4a1d:
        SAR EAX,0x3
    native_006e4a20:
        SAR EDX,0x5
    native_006e4a23:
        ADD EDX,EDX
    native_006e4a25:
        ADD EDX,EDX
    native_006e4a27:
        PUSH EAX
        MOV EAX,lrcGarageDecalMask
        ADD EDX,dword ptr [EAX + 8]
        POP EAX
    native_006e4a2d:
        PUSH EAX
    native_006e4a2e:
        PUSH 0x0
    native_006e4a30:
        PUSH EDX
    native_006e4a31:
        CALL lrcGarageMemset
    native_006e4a36:
        ADD ESP,0xc
    native_006e4a39:
        INC EBX
    native_006e4a3a:
        CMP EBX,dword ptr [ESP + 0x274]
    native_006e4a41:
        JC native_006e497c
    native_006e4a47:
        MOV EDI,dword ptr [ESP + 0x3dc]
    native_006e4a4e:
        MOV EAX,dword ptr [EDI + 0x8]
    native_006e4a51:
        MOV ECX,dword ptr [EAX + 0x10]
    native_006e4a54:
        MOV EDX,dword ptr [ECX]
    native_006e4a56:
        CALL dword ptr [EDX + 0x1c]
    native_006e4a59:
        MOV EAX,dword ptr [EDI + 0x8]
    native_006e4a5c:
        MOV ECX,dword ptr [EAX + 0xc]
    native_006e4a5f:
        MOV EDX,dword ptr [ECX]
    native_006e4a61:
        CALL dword ptr [EDX + 0x18]
    native_006e4a64:
        MOV ECX,dword ptr [ESP + 0x3d4]
    native_006e4a6b:
        MOV EAX,dword ptr [ECX]
    native_006e4a6d:
        CALL dword ptr [EAX + 0x64]
    native_006e4a70:
        MOV EAX,dword ptr [ESP + 0x3d8]
    native_006e4a77:
        TEST EAX,EAX
    native_006e4a79:
        JZ native_006e4a83
    native_006e4a7b:
        MOV EAX,dword ptr [ESP + 0x20]
    native_006e4a7f:
        TEST EAX,EAX
    native_006e4a81:
        JZ native_006e4aad
    native_006e4a83:
        FNSTCW word ptr [ESP + 0x2bc]
    native_006e4a8a:
        AND word ptr [ESP + 0x2bc],0xf3ff
    native_006e4a94:
        FLDCW word ptr [ESP + 0x2bc]
    native_006e4a9b:
        MOV EAX,0x1
    native_006e4aa0:
        ADD ESP,0x3bc
    native_006e4aa6:
        POP EBX
    native_006e4aa7:
        POP EBP
    native_006e4aa8:
        POP ESI
    native_006e4aa9:
        POP EDI
    native_006e4aaa:
        RET 0x50
    native_006e4aad:
        MOV ECX,dword ptr [ESP + 0x3d8]
    native_006e4ab4:
        MOV EAX,dword ptr [ECX]
    native_006e4ab6:
        CALL dword ptr [EAX + 0x64]
    native_006e4ab9:
        JMP native_006e4a83
    native_006e4abb:
        MOV ECX,dword ptr [ESP + 0x3d8]
    native_006e4ac2:
        MOV EAX,dword ptr [ECX]
    native_006e4ac4:
        XOR EDX,EDX
    native_006e4ac6:
        PUSH 0x8000
    native_006e4acb:
        PUSH EDX
    native_006e4acc:
        PUSH EDX
    native_006e4acd:
        LEA ESI,[ESP + 0x288]
    native_006e4ad4:
        PUSH ESI
    native_006e4ad5:
        LEA EDX,[ESP + 0x288]
    native_006e4adc:
        PUSH EDX
    native_006e4add:
        CALL dword ptr [EAX + 0x60]
    native_006e4ae0:
        MOVZX EAX,AL
    native_006e4ae3:
        TEST EAX,EAX
    native_006e4ae5:
        JNZ native_006e1c36
    native_006e4aeb:
        MOV ECX,dword ptr [ESP + 0x3d4]
    native_006e4af2:
        MOV EAX,dword ptr [ECX]
    native_006e4af4:
        CALL dword ptr [EAX + 0x64]
    native_006e4af7:
        XOR EAX,EAX
    native_006e4af9:
        ADD ESP,0x3bc
    native_006e4aff:
        POP EBX
    native_006e4b00:
        POP EBP
    native_006e4b01:
        POP ESI
    native_006e4b02:
        POP EDI
    native_006e4b03:
        RET 0x50
    native_006e4b06:
        XOR EAX,EAX
    native_006e4b08:
        ADD ESP,0x3bc
    native_006e4b0e:
        POP EBX
    native_006e4b0f:
        POP EBP
    native_006e4b10:
        POP ESI
    native_006e4b11:
        POP EDI
    native_006e4b12:
        RET 0x50
    native_006e4b15:
        XOR EAX,EAX
    native_006e4b17:
        ADD ESP,0x3bc
    native_006e4b1d:
        POP EBX
    native_006e4b1e:
        POP EBP
    native_006e4b1f:
        POP ESI
    native_006e4b20:
        POP EDI
    native_006e4b21:
        RET 0x50
    native_006e4b24:
        XOR EAX,EAX
    native_006e4b26:
        ADD ESP,0x3bc
    native_006e4b2c:
        POP EBX
    native_006e4b2d:
        POP EBP
    native_006e4b2e:
        POP ESI
    native_006e4b2f:
        POP EDI
    native_006e4b30:
        RET 0x50
    native_006e4b33:
        XOR EAX,EAX
    native_006e4b35:
        ADD ESP,0x3bc
    native_006e4b3b:
        POP EBX
    native_006e4b3c:
        POP EBP
    native_006e4b3d:
        POP ESI
    native_006e4b3e:
        POP EDI
    native_006e4b3f:
        RET 0x50
    native_006e4b42:
        FSTP ST(0)
    native_006e4b44:
        FSTP ST(0)
    native_006e4b46:
        JMP native_006e2c80
    native_006e4b4b:
        FSTP ST(0)
    native_006e4b4d:
        JMP native_006e36f3
