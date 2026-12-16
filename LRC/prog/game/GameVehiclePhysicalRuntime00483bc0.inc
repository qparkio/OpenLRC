//Complete original00483bc0; recovery\native\output\garage_physical_lifecycle_tables\function_00483bc0.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00483bc0:
    PUSH EDI
physicalRuntime_00483bc1:
    PUSH ESI
physicalRuntime_00483bc2:
    PUSH EBP
physicalRuntime_00483bc3:
    PUSH EBX
physicalRuntime_00483bc4:
    SUB ESP,0x18
physicalRuntime_00483bc7:
    MOV EBX,ECX
physicalRuntime_00483bc9:
    XOR EDX,EDX
physicalRuntime_00483bcb:
    CMP dword ptr [EBX + 0x1d0],0x0
physicalRuntime_00483bd2:
    JLE physicalRuntime_00483c4b
physicalRuntime_00483bd4:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_00483bd7:
    ADD EAX,EAX
physicalRuntime_00483bd9:
    ADD EAX,EAX
physicalRuntime_00483bdb:
    ADD EAX,EAX
physicalRuntime_00483bdd:
    MOV dword ptr [ESP + 0x10],EDX
physicalRuntime_00483be1:
    MOV ECX,dword ptr [EBX + 0x1d4]
physicalRuntime_00483be7:
    MOV EBP,dword ptr [EAX + ECX*0x1]
physicalRuntime_00483bea:
    ADD EBP,EBP
physicalRuntime_00483bec:
    ADD EBP,EBP
physicalRuntime_00483bee:
    ADD EBP,EBP
physicalRuntime_00483bf0:
    MOV EDI,dword ptr [EBX + 0x1c4]
physicalRuntime_00483bf6:
    MOV ESI,dword ptr [EAX + ECX*0x1 + 0x4]
physicalRuntime_00483bfa:
    MOV dword ptr [EDI + EBP*0x8 + 0x2c],ESI
physicalRuntime_00483bfe:
    MOV EDX,dword ptr [EAX + ECX*0x1 + 0x8]
physicalRuntime_00483c02:
    MOV dword ptr [EDI + EBP*0x8 + 0x30],EDX
physicalRuntime_00483c06:
    MOV EDX,dword ptr [EAX + ECX*0x1 + 0xc]
physicalRuntime_00483c0a:
    MOV dword ptr [EDI + EBP*0x8 + 0x34],EDX
physicalRuntime_00483c0e:
    MOV EDX,dword ptr [EBX + 0x1d4]
physicalRuntime_00483c14:
    MOV ECX,dword ptr [EAX + EDX*0x1]
physicalRuntime_00483c17:
    ADD ECX,ECX
physicalRuntime_00483c19:
    ADD ECX,ECX
physicalRuntime_00483c1b:
    ADD ECX,ECX
physicalRuntime_00483c1d:
    MOV EDX,dword ptr [EBX + 0x1c4]
physicalRuntime_00483c23:
    MOV dword ptr [EDX + ECX*0x8 + 0x20],ESI
physicalRuntime_00483c27:
    MOV ESI,dword ptr [EDI + EBP*0x8 + 0x30]
physicalRuntime_00483c2b:
    ADD EAX,0x10
physicalRuntime_00483c2e:
    MOV dword ptr [EDX + ECX*0x8 + 0x24],ESI
physicalRuntime_00483c32:
    MOV EBP,dword ptr [EDI + EBP*0x8 + 0x34]
physicalRuntime_00483c36:
    MOV dword ptr [EDX + ECX*0x8 + 0x28],EBP
physicalRuntime_00483c3a:
    MOV EDX,dword ptr [ESP + 0x10]
physicalRuntime_00483c3e:
    INC EDX
physicalRuntime_00483c3f:
    MOV dword ptr [ESP + 0x10],EDX
physicalRuntime_00483c43:
    CMP EDX,dword ptr [EBX + 0x1d0]
physicalRuntime_00483c49:
    JL physicalRuntime_00483be1
physicalRuntime_00483c4b:
    XOR ECX,ECX
physicalRuntime_00483c4d:
    CMP dword ptr [EBX + 0x1e0],0x0
physicalRuntime_00483c54:
    JLE physicalRuntime_00483d52
physicalRuntime_00483c5a:
    FLD dword ptr [physicalRuntimeConstant008fab0c]
physicalRuntime_00483c60:
    LEA EAX,[ECX + ECX*0x1]
physicalRuntime_00483c63:
    ADD EAX,EAX
physicalRuntime_00483c65:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_00483c68:
    ADD EDX,EAX
physicalRuntime_00483c6a:
    MOV dword ptr [ESP + 0x14],EBX
physicalRuntime_00483c6e:
    FSTP ST(0)
physicalRuntime_00483c70:
    MOV EBP,dword ptr [ESP + 0x14]
physicalRuntime_00483c74:
    MOV ESI,dword ptr [EBP + 0x1e4]
physicalRuntime_00483c7a:
    MOV EBX,dword ptr [EDX + ESI*0x1]
physicalRuntime_00483c7d:
    MOV EBP,dword ptr [EBP + 0x1c4]
physicalRuntime_00483c83:
    ADD EBX,EBX
physicalRuntime_00483c85:
    ADD EBX,EBX
physicalRuntime_00483c87:
    ADD EBX,EBX
physicalRuntime_00483c89:
    MOV EDI,dword ptr [EDX + ESI*0x1 + 0x4]
physicalRuntime_00483c8d:
    ADD EDI,EDI
physicalRuntime_00483c8f:
    ADD EDI,EDI
physicalRuntime_00483c91:
    ADD EDI,EDI
physicalRuntime_00483c93:
    FLD dword ptr [EBP + EBX*0x8 + 0x20]
physicalRuntime_00483c97:
    FLD dword ptr [EBP + EDI*0x8 + 0x20]
physicalRuntime_00483c9b:
    FSUB st(0), ST(1)
physicalRuntime_00483c9d:
    FLD ST(0)
physicalRuntime_00483c9f:
    FMUL st(0), ST(0)
physicalRuntime_00483ca1:
    FLD dword ptr [EBP + EDI*0x8 + 0x24]
physicalRuntime_00483ca5:
    FSUB dword ptr [EBP + EBX*0x8 + 0x24]
physicalRuntime_00483ca9:
    FLD dword ptr [EBP + EDI*0x8 + 0x28]
physicalRuntime_00483cad:
    FLD ST(1)
physicalRuntime_00483caf:
    FMUL st(0), ST(0)
physicalRuntime_00483cb1:
    FXCH ST(1)
physicalRuntime_00483cb3:
    FSUB dword ptr [EBP + EBX*0x8 + 0x28]
physicalRuntime_00483cb7:
    FXCH ST(1)
physicalRuntime_00483cb9:
    FADDP ST(3), ST(0)
physicalRuntime_00483cbb:
    FLD ST(0)
physicalRuntime_00483cbd:
    FMUL st(0), ST(0)
physicalRuntime_00483cbf:
    FADDP ST(3), ST(0)
physicalRuntime_00483cc1:
    FXCH ST(2)
physicalRuntime_00483cc3:
    FSQRT
physicalRuntime_00483cc5:
    FCOM dword ptr [physicalRuntimeConstant008fab0c]
physicalRuntime_00483ccb:
    FNSTSW AX
physicalRuntime_00483ccd:
    SAHF
physicalRuntime_00483cce:
    JZ physicalRuntime_00483d5a
physicalRuntime_00483cd4:
    FLD dword ptr [EBP + EBX*0x8 + 0x3c]
physicalRuntime_00483cd8:
    INC ECX
physicalRuntime_00483cd9:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_00483cdd:
    FLD dword ptr [EDX + ESI*0x1 + 0x8]
physicalRuntime_00483ce1:
    FSUBR st(0), ST(2)
physicalRuntime_00483ce3:
    ADD EDX,0xc
physicalRuntime_00483ce6:
    FLD dword ptr [EBP + EDI*0x8 + 0x3c]
physicalRuntime_00483cea:
    FADD st(0), ST(2)
physicalRuntime_00483cec:
    FMULP ST(3), ST(0)
physicalRuntime_00483cee:
    FDIVRP ST(2), ST(0)
physicalRuntime_00483cf0:
    FMUL st(0), ST(1)
physicalRuntime_00483cf2:
    FLD ST(4)
physicalRuntime_00483cf4:
    FMUL st(0), ST(1)
physicalRuntime_00483cf6:
    FLD ST(3)
physicalRuntime_00483cf8:
    FMUL st(0), ST(2)
physicalRuntime_00483cfa:
    FXCH ST(2)
physicalRuntime_00483cfc:
    FMUL st(0), ST(5)
physicalRuntime_00483cfe:
    FXCH ST(7)
physicalRuntime_00483d00:
    FADDP ST(1), ST(0)
physicalRuntime_00483d02:
    FSTP dword ptr [EBP + EBX*0x8 + 0x20]
physicalRuntime_00483d06:
    FADD dword ptr [EBP + EBX*0x8 + 0x24]
physicalRuntime_00483d0a:
    FSTP dword ptr [EBP + EBX*0x8 + 0x24]
physicalRuntime_00483d0e:
    FXCH ST(4)
physicalRuntime_00483d10:
    FADD dword ptr [EBP + EBX*0x8 + 0x28]
physicalRuntime_00483d14:
    FSTP dword ptr [EBP + EBX*0x8 + 0x28]
physicalRuntime_00483d18:
    FLD dword ptr [EBP + EDI*0x8 + 0x3c]
physicalRuntime_00483d1c:
    FMULP ST(4), ST(0)
physicalRuntime_00483d1e:
    FXCH ST(2)
physicalRuntime_00483d20:
    FMUL st(0), ST(3)
physicalRuntime_00483d22:
    FXCH ST(2)
physicalRuntime_00483d24:
    FMUL st(0), ST(3)
physicalRuntime_00483d26:
    FXCH ST(3)
physicalRuntime_00483d28:
    FMULP ST(1), ST(0)
physicalRuntime_00483d2a:
    FXCH ST(1)
physicalRuntime_00483d2c:
    FSUBR dword ptr [EBP + EDI*0x8 + 0x20]
physicalRuntime_00483d30:
    FSTP dword ptr [EBP + EDI*0x8 + 0x20]
physicalRuntime_00483d34:
    FXCH ST(1)
physicalRuntime_00483d36:
    FSUBR dword ptr [EBP + EDI*0x8 + 0x24]
physicalRuntime_00483d3a:
    FSTP dword ptr [EBP + EDI*0x8 + 0x24]
physicalRuntime_00483d3e:
    FSUBR dword ptr [EBP + EDI*0x8 + 0x28]
physicalRuntime_00483d42:
    FSTP dword ptr [EBP + EDI*0x8 + 0x28]
physicalRuntime_00483d46:
    CMP ECX,dword ptr [EAX + 0x1e0]
physicalRuntime_00483d4c:
    JL physicalRuntime_00483c70
physicalRuntime_00483d52:
    ADD ESP,0x18
physicalRuntime_00483d55:
    POP EBX
physicalRuntime_00483d56:
    POP EBP
physicalRuntime_00483d57:
    POP ESI
physicalRuntime_00483d58:
    POP EDI
physicalRuntime_00483d59:
    RET
physicalRuntime_00483d5a:
    FSTP ST(0)
physicalRuntime_00483d5c:
    FSTP ST(1)
physicalRuntime_00483d5e:
    FSTP ST(0)
physicalRuntime_00483d60:
    FSTP ST(0)
physicalRuntime_00483d62:
    FSTP ST(0)
physicalRuntime_00483d64:
    MOV dword ptr [ESP + 0x10],EDI
physicalRuntime_00483d68:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a758]
    IMUL EDI,dword ptr [EDX],0x41c64e6d
    POP EDX
physicalRuntime_00483d72:
    ADD EDI,0x3039
physicalRuntime_00483d78:
    MOV EAX,EDI
physicalRuntime_00483d7a:
    SHR EAX,0x10
physicalRuntime_00483d7d:
    AND EAX,0x7fff
physicalRuntime_00483d82:
    FLD dword ptr [physicalRuntimeConstant008fab10]
physicalRuntime_00483d88:
    LEA EAX,[EAX + EAX*0x1 - 0x8000]
physicalRuntime_00483d8f:
    MOV dword ptr [ESP],EAX
physicalRuntime_00483d92:
    IMUL EAX,EDI,0x41c64e6d
physicalRuntime_00483d98:
    ADD EAX,0x3039
physicalRuntime_00483d9d:
    FILD dword ptr [ESP]
physicalRuntime_00483da0:
    FMUL st(0), ST(1)
physicalRuntime_00483da2:
    MOV EDI,EAX
physicalRuntime_00483da4:
    SHR EDI,0x10
physicalRuntime_00483da7:
    AND EDI,0x7fff
physicalRuntime_00483dad:
    LEA EDI,[EDI + EDI*0x1 - 0x8000]
physicalRuntime_00483db4:
    MOV dword ptr [ESP + 0x8],EDI
physicalRuntime_00483db8:
    IMUL EAX,EAX,0x41c64e6d
physicalRuntime_00483dbe:
    ADD EAX,0x3039
physicalRuntime_00483dc3:
    FILD dword ptr [ESP + 0x8]
physicalRuntime_00483dc7:
    FMUL st(0), ST(2)
physicalRuntime_00483dc9:
    FLD ST(0)
physicalRuntime_00483dcb:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a758]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_00483dd0:
    SHR EAX,0x10
physicalRuntime_00483dd3:
    AND EAX,0x7fff
physicalRuntime_00483dd8:
    LEA EAX,[EAX + EAX*0x1 - 0x8000]
physicalRuntime_00483ddf:
    FMUL st(0), ST(0)
physicalRuntime_00483de1:
    MOV EDI,dword ptr [ESP + 0x10]
physicalRuntime_00483de5:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_00483de9:
    FILD dword ptr [ESP + 0x8]
physicalRuntime_00483ded:
    FMULP ST(4), ST(0)
physicalRuntime_00483def:
    FLD ST(2)
physicalRuntime_00483df1:
    FMUL st(0), ST(0)
physicalRuntime_00483df3:
    FADDP ST(1), ST(0)
physicalRuntime_00483df5:
    FLD ST(3)
physicalRuntime_00483df7:
    FMUL st(0), ST(0)
physicalRuntime_00483df9:
    FADDP ST(1), ST(0)
physicalRuntime_00483dfb:
    FSQRT
physicalRuntime_00483dfd:
    FLD dword ptr [EBP + EBX*0x8 + 0x20]
physicalRuntime_00483e01:
    FXCH ST(4)
physicalRuntime_00483e03:
    FXCH ST(2)
physicalRuntime_00483e05:
    FXCH ST(1)
physicalRuntime_00483e07:
    JMP physicalRuntime_00483cd4
