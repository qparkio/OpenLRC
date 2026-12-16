//Complete original004a5cf0; recovery\native\output\garage_physical_runtime_helper_owners\function_004a5cf0.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a5cf0:
    PUSH EDI
physicalRuntime_004a5cf1:
    PUSH ESI
physicalRuntime_004a5cf2:
    PUSH EBP
physicalRuntime_004a5cf3:
    PUSH EBX
physicalRuntime_004a5cf4:
    SUB ESP,0xc0
physicalRuntime_004a5cfa:
    MOV dword ptr [ESP + 0xa0],ECX
physicalRuntime_004a5d01:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004a5d03:
    LEA EAX,[ESP]
physicalRuntime_004a5d06:
    PUSH EAX
physicalRuntime_004a5d07:
    CALL dword ptr [EDX]
physicalRuntime_004a5d09:
    MOV EAX,dword ptr [ESP + 0xa0]
physicalRuntime_004a5d10:
    MOV EDX,dword ptr [EAX + 0x180]
physicalRuntime_004a5d16:
    MOV EBP,dword ptr [ESP + 0x18]
physicalRuntime_004a5d1a:
    MOV dword ptr [ESP + 0x68],EDX
physicalRuntime_004a5d1e:
    MOV ECX,dword ptr [EAX + 0x184]
physicalRuntime_004a5d24:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_004a5d28:
    MOV dword ptr [ESP + 0x6c],ECX
physicalRuntime_004a5d2c:
    MOV EBX,dword ptr [EAX + 0x188]
physicalRuntime_004a5d32:
    MOV dword ptr [ESP + 0x70],EBX
physicalRuntime_004a5d36:
    MOV EBX,dword ptr [EAX + 0x9bc]
physicalRuntime_004a5d3c:
    TEST EBX,EBX
physicalRuntime_004a5d3e:
    MOV dword ptr [ESP + 0x50],EBP
physicalRuntime_004a5d42:
    MOV dword ptr [ESP + 0x54],EDX
physicalRuntime_004a5d46:
    MOV EDX,dword ptr [ESP + 0x20]
physicalRuntime_004a5d4a:
    MOV dword ptr [ESP + 0x58],EDX
physicalRuntime_004a5d4e:
    JL physicalRuntime_004a6294
physicalRuntime_004a5d54:
    FLD dword ptr [physicalRuntimeConstant008fb070]
physicalRuntime_004a5d5a:
    FADD dword ptr [EAX + 0x9c0]
physicalRuntime_004a5d60:
    FSTP dword ptr [ESP + 0x9c]
physicalRuntime_004a5d67:
    CALL physicalRuntimeDependency004566a0
physicalRuntime_004a5d6c:
    MOV EBP,EAX
physicalRuntime_004a5d6e:
    XOR EAX,EAX
physicalRuntime_004a5d70:
    MOV ECX,dword ptr [EBP + 0x4]
physicalRuntime_004a5d73:
    TEST ECX,ECX
physicalRuntime_004a5d75:
    JLE physicalRuntime_004a5dcb
physicalRuntime_004a5d77:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_004a5d7a:
    ADD EDX,EDX
physicalRuntime_004a5d7c:
    ADD EDX,EDX
physicalRuntime_004a5d7e:
    ADD EDX,EDX
physicalRuntime_004a5d80:
    MOV ESI,EAX
physicalRuntime_004a5d82:
    ADD EDX,dword ptr [EBP + 0x8]
physicalRuntime_004a5d85:
    FLD dword ptr [ESP + 0x9c]
physicalRuntime_004a5d8c:
    CMP EBX,dword ptr [EDX]
physicalRuntime_004a5d8e:
    JNZ physicalRuntime_004a5dbc
physicalRuntime_004a5d90:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_004a5d93:
    FCOM ST(1)
physicalRuntime_004a5d95:
    FNSTSW AX
physicalRuntime_004a5d97:
    SAHF
physicalRuntime_004a5d98:
    JNC physicalRuntime_004a62de
physicalRuntime_004a5d9e:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_004a5da1:
    FCOM ST(2)
physicalRuntime_004a5da3:
    FNSTSW AX
physicalRuntime_004a5da5:
    SAHF
physicalRuntime_004a5da6:
    JBE physicalRuntime_004a62e5
physicalRuntime_004a5dac:
    FSTP ST(2)
physicalRuntime_004a5dae:
    MOVZX EDI,byte ptr [EDX + 0xc]
physicalRuntime_004a5db2:
    TEST EDI,EDI
physicalRuntime_004a5db4:
    JZ physicalRuntime_004a5dba
physicalRuntime_004a5db6:
    FSTP ST(0)
physicalRuntime_004a5db8:
    JMP physicalRuntime_004a5dbc
physicalRuntime_004a5dba:
    FSTP ST(1)
physicalRuntime_004a5dbc:
    ADD EDX,0x10
physicalRuntime_004a5dbf:
    INC ESI
physicalRuntime_004a5dc0:
    CMP ESI,ECX
physicalRuntime_004a5dc2:
    JL physicalRuntime_004a5d8c
physicalRuntime_004a5dc4:
    FSTP dword ptr [ESP + 0x9c]
physicalRuntime_004a5dcb:
    PUSH EBX
physicalRuntime_004a5dcc:
    MOV ECX,EBP
physicalRuntime_004a5dce:
    CALL physicalRuntimeDependency00456c1c
physicalRuntime_004a5dd3:
    FSTP ST(0)
physicalRuntime_004a5dd5:
    MOV ECX,offset physicalRuntimeText009ca970
physicalRuntime_004a5dda:
    CALL physicalRuntimeDependency006b7c18
physicalRuntime_004a5ddf:
    MOV EDX,EAX
physicalRuntime_004a5de1:
    MOV EAX,0x1f4
physicalRuntime_004a5de6:
    FLDZ
physicalRuntime_004a5de8:
    MOV ESI,EAX
physicalRuntime_004a5dea:
    MOV dword ptr [ESP + 0xa4],EDX
physicalRuntime_004a5df1:
    FSTP dword ptr [ESP + 0xa8]
physicalRuntime_004a5df8:
    ADD ESP,-0x10
physicalRuntime_004a5dfb:
    LEA EDX,[ESP + 0x78]
physicalRuntime_004a5dff:
    LEA EDI,[ESP + 0x60]
physicalRuntime_004a5e03:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_004a5e0a:
    MOV ECX,EBP
physicalRuntime_004a5e0c:
    FSTP dword ptr [ESP]
physicalRuntime_004a5e0f:
    MOV dword ptr [ESP + 0x4],EDX
physicalRuntime_004a5e13:
    MOV dword ptr [ESP + 0x8],EDI
physicalRuntime_004a5e17:
    MOV dword ptr [ESP + 0xc],EBX
physicalRuntime_004a5e1b:
    CALL physicalRuntimeDependency004568f4
physicalRuntime_004a5e20:
    MOVZX EAX,AL
physicalRuntime_004a5e23:
    TEST EAX,EAX
physicalRuntime_004a5e25:
    JZ physicalRuntime_004a62d3
physicalRuntime_004a5e2b:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_004a5e2f:
    FLD ST(0)
physicalRuntime_004a5e31:
    FMUL st(0), ST(0)
physicalRuntime_004a5e33:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_004a5e37:
    FLD ST(0)
physicalRuntime_004a5e39:
    FMUL st(0), ST(0)
physicalRuntime_004a5e3b:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_004a5e3f:
    FXCH ST(1)
physicalRuntime_004a5e41:
    FADDP ST(3), ST(0)
physicalRuntime_004a5e43:
    FLD ST(0)
physicalRuntime_004a5e45:
    FMUL st(0), ST(0)
physicalRuntime_004a5e47:
    FADDP ST(3), ST(0)
physicalRuntime_004a5e49:
    FXCH ST(2)
physicalRuntime_004a5e4b:
    FSQRT
physicalRuntime_004a5e4d:
    FLD dword ptr [physicalRuntimeConstant008fb074]
physicalRuntime_004a5e53:
    FCOM ST(1)
physicalRuntime_004a5e55:
    FNSTSW AX
physicalRuntime_004a5e57:
    SAHF
physicalRuntime_004a5e58:
    JZ physicalRuntime_004a625f
physicalRuntime_004a5e5e:
    FXCH ST(1)
physicalRuntime_004a5e60:
    FDIV ST(4), ST(0)
physicalRuntime_004a5e62:
    FDIV ST(2), ST(0)
physicalRuntime_004a5e64:
    FDIVP ST(3), ST(0)
physicalRuntime_004a5e66:
    FXCH ST(3)
physicalRuntime_004a5e68:
    FST dword ptr [ESP + 0x50]
physicalRuntime_004a5e6c:
    FXCH ST(1)
physicalRuntime_004a5e6e:
    FST dword ptr [ESP + 0x54]
physicalRuntime_004a5e72:
    FXCH ST(2)
physicalRuntime_004a5e74:
    FST dword ptr [ESP + 0x58]
physicalRuntime_004a5e78:
    MOV EDI,0x1
physicalRuntime_004a5e7d:
    MOV EAX,0xffffffff
physicalRuntime_004a5e82:
    MOV dword ptr [ESP + 0xbc],EBX
physicalRuntime_004a5e89:
    MOV EBX,EAX
physicalRuntime_004a5e8b:
    MOV dword ptr [ESP + 0xb8],EBP
physicalRuntime_004a5e92:
    MOV EBP,dword ptr [ESP + 0xa4]
physicalRuntime_004a5e99:
    FXCH ST(1)
physicalRuntime_004a5e9b:
    FXCH ST(3)
physicalRuntime_004a5e9d:
    JMP physicalRuntime_004a5eb1
physicalRuntime_004a5e9f:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_004a5ea3:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_004a5ea7:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_004a5eab:
    FLD dword ptr [physicalRuntimeConstant008fb074]
physicalRuntime_004a5eb1:
    MOV dword ptr [ESP + 0x4c],0x42c80000
physicalRuntime_004a5eb9:
    LEA ECX,[ESP + 0x4c]
physicalRuntime_004a5ebd:
    LEA EDX,[ESP + 0x48]
physicalRuntime_004a5ec1:
    FLD dword ptr [physicalRuntimeConstant008fb07c]
physicalRuntime_004a5ec7:
    FMUL ST(4), ST(0)
physicalRuntime_004a5ec9:
    FMUL ST(3), ST(0)
physicalRuntime_004a5ecb:
    FMULP ST(2), ST(0)
physicalRuntime_004a5ecd:
    MOV dword ptr [ESP + 0x74],EBX
physicalRuntime_004a5ed1:
    FILD dword ptr [ESP + 0x74]
physicalRuntime_004a5ed5:
    FMUL ST(4), ST(0)
physicalRuntime_004a5ed7:
    FMUL ST(3), ST(0)
physicalRuntime_004a5ed9:
    FMULP ST(2), ST(0)
physicalRuntime_004a5edb:
    FXCH ST(3)
physicalRuntime_004a5edd:
    FADD dword ptr [ESP + 0x68]
physicalRuntime_004a5ee1:
    FXCH ST(2)
physicalRuntime_004a5ee3:
    FADD dword ptr [ESP + 0x6c]
physicalRuntime_004a5ee7:
    FXCH ST(2)
physicalRuntime_004a5ee9:
    FADD st(0), ST(3)
physicalRuntime_004a5eeb:
    FXCH ST(1)
physicalRuntime_004a5eed:
    FADD dword ptr [ESP + 0x70]
physicalRuntime_004a5ef1:
    FADD st(0), ST(3)
physicalRuntime_004a5ef3:
    FXCH ST(2)
physicalRuntime_004a5ef5:
    FADD dword ptr [physicalRuntimeConstant008fb080]
physicalRuntime_004a5efb:
    FXCH ST(1)
physicalRuntime_004a5efd:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_004a5f01:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_004a5f05:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_004a5f09:
    FST dword ptr [ESP + 0x30]
physicalRuntime_004a5f0d:
    MOV dword ptr [ESP + 0x34],0xbf800000
physicalRuntime_004a5f15:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_004a5f19:
    PUSH EDX
physicalRuntime_004a5f1a:
    PUSH ECX
physicalRuntime_004a5f1b:
    LEA ECX,[ESP + 0x44]
physicalRuntime_004a5f1f:
    LEA EDX,[ESP + 0x38]
physicalRuntime_004a5f23:
    CALL physicalRuntimeDependency00467c48
physicalRuntime_004a5f28:
    TEST EBX,EBX
physicalRuntime_004a5f2a:
    JNZ physicalRuntime_004a5f37
physicalRuntime_004a5f2c:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_004a5f30:
    FSTP dword ptr [ESP + 0xa8]
physicalRuntime_004a5f37:
    MOVZX EAX,AL
physicalRuntime_004a5f3a:
    TEST EAX,EAX
physicalRuntime_004a5f3c:
    JZ physicalRuntime_004a6248
physicalRuntime_004a5f42:
    CMP EBP,dword ptr [ESP + 0x48]
physicalRuntime_004a5f46:
    JZ physicalRuntime_004a622c
physicalRuntime_004a5f4c:
    INC EBX
physicalRuntime_004a5f4d:
    CMP EBX,0x1
physicalRuntime_004a5f50:
    JLE physicalRuntime_004a5e9f
physicalRuntime_004a5f56:
    MOV dword ptr [ESP + 0xa4],EBP
physicalRuntime_004a5f5d:
    MOV EBX,dword ptr [ESP + 0xbc]
physicalRuntime_004a5f64:
    MOV EBP,dword ptr [ESP + 0xb8]
physicalRuntime_004a5f6b:
    TEST EDI,EDI
physicalRuntime_004a5f6d:
    JZ physicalRuntime_004a5f82
physicalRuntime_004a5f6f:
    MOV ECX,dword ptr [ESP + 0xa0]
physicalRuntime_004a5f76:
    LEA EDX,[ESP + 0x68]
physicalRuntime_004a5f7a:
    CALL Native004a4fa8
physicalRuntime_004a5f7f:
    MOVZX EDI,AL
physicalRuntime_004a5f82:
    TEST EDI,EDI
physicalRuntime_004a5f84:
    JNZ physicalRuntime_004a6203
physicalRuntime_004a5f8a:
    FLD dword ptr [physicalRuntimeConstant008fb070]
physicalRuntime_004a5f90:
    LEA EDX,[ESP + 0x68]
physicalRuntime_004a5f94:
    MOV ECX,EBP
physicalRuntime_004a5f96:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_004a5f9a:
    FMUL st(0), ST(1)
physicalRuntime_004a5f9c:
    FST dword ptr [ESP + 0xac]
physicalRuntime_004a5fa3:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_004a5fa7:
    FMUL st(0), ST(2)
physicalRuntime_004a5fa9:
    FST dword ptr [ESP + 0xb0]
physicalRuntime_004a5fb0:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_004a5fb4:
    FMULP ST(3), ST(0)
physicalRuntime_004a5fb6:
    FXCH ST(2)
physicalRuntime_004a5fb8:
    FST dword ptr [ESP + 0xb4]
physicalRuntime_004a5fbf:
    FLD dword ptr [ESP + 0x68]
physicalRuntime_004a5fc3:
    FADDP ST(2), ST(0)
physicalRuntime_004a5fc5:
    FXCH ST(1)
physicalRuntime_004a5fc7:
    FSTP dword ptr [ESP + 0x68]
physicalRuntime_004a5fcb:
    FLD dword ptr [ESP + 0x6c]
physicalRuntime_004a5fcf:
    FADDP ST(2), ST(0)
physicalRuntime_004a5fd1:
    FXCH ST(1)
physicalRuntime_004a5fd3:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_004a5fd7:
    FLD dword ptr [ESP + 0x70]
physicalRuntime_004a5fdb:
    FADDP ST(1), ST(0)
physicalRuntime_004a5fdd:
    FSTP dword ptr [ESP + 0x70]
physicalRuntime_004a5fe1:
    PUSH EDX
physicalRuntime_004a5fe2:
    CALL physicalRuntimeDependency00456d88
physicalRuntime_004a5fe7:
    MOV EDI,EAX
physicalRuntime_004a5fe9:
    LEA EDX,[ESP + 0x68]
physicalRuntime_004a5fed:
    MOV ECX,EBP
physicalRuntime_004a5fef:
    PUSH EDI
physicalRuntime_004a5ff0:
    PUSH EDX
physicalRuntime_004a5ff1:
    CALL physicalRuntimeDependency004566d4
physicalRuntime_004a5ff6:
    FNSTCW word ptr [ESP + 0x7c]
physicalRuntime_004a5ffa:
    MOVZX EAX,word ptr [ESP + 0x7c]
physicalRuntime_004a5fff:
    OR EAX,0xc00
physicalRuntime_004a6004:
    MOV dword ptr [ESP + 0x84],EAX
physicalRuntime_004a600b:
    FLDCW word ptr [ESP + 0x84]
physicalRuntime_004a6012:
    FISTP dword ptr [ESP + 0x8c]
physicalRuntime_004a6019:
    FLDCW word ptr [ESP + 0x7c]
physicalRuntime_004a601d:
    MOV EDX,dword ptr [ESP + 0x8c]
physicalRuntime_004a6024:
    CMP EDI,EBX
physicalRuntime_004a6026:
    JNZ physicalRuntime_004a61dd
physicalRuntime_004a602c:
    MOV dword ptr [ESP + 0x94],EDX
physicalRuntime_004a6033:
    FILD dword ptr [ESP + 0x94]
physicalRuntime_004a603a:
    FSUB dword ptr [ESP + 0x9c]
physicalRuntime_004a6041:
    FABS
physicalRuntime_004a6043:
    FCOMP dword ptr [physicalRuntimeConstant008fb07c]
physicalRuntime_004a6049:
    FNSTSW AX
physicalRuntime_004a604b:
    SAHF
physicalRuntime_004a604c:
    JNC physicalRuntime_004a61b7
physicalRuntime_004a6052:
    FLD dword ptr [physicalRuntimeConstant008fb070]
physicalRuntime_004a6058:
    LEA EDX,[ESP + 0x68]
physicalRuntime_004a605c:
    MOV ECX,EBP
physicalRuntime_004a605e:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_004a6062:
    FMUL st(0), ST(1)
physicalRuntime_004a6064:
    FST dword ptr [ESP + 0xb4]
physicalRuntime_004a606b:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_004a606f:
    FMUL st(0), ST(2)
physicalRuntime_004a6071:
    FST dword ptr [ESP + 0xb0]
physicalRuntime_004a6078:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_004a607c:
    FMULP ST(3), ST(0)
physicalRuntime_004a607e:
    FXCH ST(2)
physicalRuntime_004a6080:
    FST dword ptr [ESP + 0xac]
physicalRuntime_004a6087:
    FLD dword ptr [ESP + 0x68]
physicalRuntime_004a608b:
    FADDP ST(2), ST(0)
physicalRuntime_004a608d:
    FXCH ST(1)
physicalRuntime_004a608f:
    FSTP dword ptr [ESP + 0x68]
physicalRuntime_004a6093:
    FLD dword ptr [ESP + 0x6c]
physicalRuntime_004a6097:
    FADDP ST(2), ST(0)
physicalRuntime_004a6099:
    FXCH ST(1)
physicalRuntime_004a609b:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_004a609f:
    FLD dword ptr [ESP + 0x70]
physicalRuntime_004a60a3:
    FADDP ST(1), ST(0)
physicalRuntime_004a60a5:
    FSTP dword ptr [ESP + 0x70]
physicalRuntime_004a60a9:
    PUSH EDX
physicalRuntime_004a60aa:
    CALL physicalRuntimeDependency00456d88
physicalRuntime_004a60af:
    MOV EDI,EAX
physicalRuntime_004a60b1:
    LEA EDX,[ESP + 0x68]
physicalRuntime_004a60b5:
    MOV ECX,EBP
physicalRuntime_004a60b7:
    PUSH EDI
physicalRuntime_004a60b8:
    PUSH EDX
physicalRuntime_004a60b9:
    CALL physicalRuntimeDependency004566d4
physicalRuntime_004a60be:
    FNSTCW word ptr [ESP + 0x7c]
physicalRuntime_004a60c2:
    MOVZX EAX,word ptr [ESP + 0x7c]
physicalRuntime_004a60c7:
    OR EAX,0xc00
physicalRuntime_004a60cc:
    MOV dword ptr [ESP + 0x84],EAX
physicalRuntime_004a60d3:
    FLDCW word ptr [ESP + 0x84]
physicalRuntime_004a60da:
    FISTP dword ptr [ESP + 0x8c]
physicalRuntime_004a60e1:
    FLDCW word ptr [ESP + 0x7c]
physicalRuntime_004a60e5:
    MOV EDX,dword ptr [ESP + 0x8c]
physicalRuntime_004a60ec:
    CMP EDI,EBX
physicalRuntime_004a60ee:
    JNZ physicalRuntime_004a6192
physicalRuntime_004a60f4:
    MOV dword ptr [ESP + 0x94],EDX
physicalRuntime_004a60fb:
    FILD dword ptr [ESP + 0x94]
physicalRuntime_004a6102:
    FSUB dword ptr [ESP + 0x9c]
physicalRuntime_004a6109:
    FABS
physicalRuntime_004a610b:
    FCOMP dword ptr [physicalRuntimeConstant008fb07c]
physicalRuntime_004a6111:
    FNSTSW AX
physicalRuntime_004a6113:
    SAHF
physicalRuntime_004a6114:
    JC physicalRuntime_004a6052
physicalRuntime_004a611a:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_004a6121:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_004a6128:
    FLD dword ptr [ESP + 0xb4]
physicalRuntime_004a612f:
    FXCH ST(2)
physicalRuntime_004a6131:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_004a6135:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_004a6139:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_004a613d:
    MOV dword ptr [ESP + 0x94],EDX
physicalRuntime_004a6144:
    MOV EBX,EDI
physicalRuntime_004a6146:
    DEC ESI
physicalRuntime_004a6147:
    FILD dword ptr [ESP + 0x94]
physicalRuntime_004a614e:
    FSTP dword ptr [ESP + 0x9c]
physicalRuntime_004a6155:
    JNZ physicalRuntime_004a5df8
physicalRuntime_004a615b:
    LEA EAX,[ESP + 0x50]
physicalRuntime_004a615f:
    PUSH EAX
physicalRuntime_004a6160:
    MOV ECX,dword ptr [ESP + 0xa4]
physicalRuntime_004a6167:
    LEA EDX,[ESP + 0x6c]
physicalRuntime_004a616b:
    CALL Native004a4950
physicalRuntime_004a6170:
    MOV EAX,dword ptr [ESP + 0xa0]
physicalRuntime_004a6177:
    MOV ECX,dword ptr [EAX + 0x78c]
physicalRuntime_004a617d:
    MOV EBX,dword ptr [ECX]
physicalRuntime_004a617f:
    LEA EDX,[ESP + 0x68]
physicalRuntime_004a6183:
    PUSH EDX
physicalRuntime_004a6184:
    CALL dword ptr [EBX + 0x38]
physicalRuntime_004a6187:
    ADD ESP,0xc0
physicalRuntime_004a618d:
    POP EBX
physicalRuntime_004a618e:
    POP EBP
physicalRuntime_004a618f:
    POP ESI
physicalRuntime_004a6190:
    POP EDI
physicalRuntime_004a6191:
    RET
physicalRuntime_004a6192:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_004a6199:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_004a61a0:
    FLD dword ptr [ESP + 0xb4]
physicalRuntime_004a61a7:
    FXCH ST(2)
physicalRuntime_004a61a9:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_004a61ad:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_004a61b1:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_004a61b5:
    JMP physicalRuntime_004a613d
physicalRuntime_004a61b7:
    FLD dword ptr [ESP + 0xb4]
physicalRuntime_004a61be:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_004a61c2:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_004a61c9:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_004a61cd:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_004a61d4:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_004a61d8:
    JMP physicalRuntime_004a613d
physicalRuntime_004a61dd:
    FLD dword ptr [ESP + 0xb4]
physicalRuntime_004a61e4:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_004a61e8:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_004a61ef:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_004a61f3:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_004a61fa:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_004a61fe:
    JMP physicalRuntime_004a613d
physicalRuntime_004a6203:
    FLD dword ptr [ESP + 0xa8]
physicalRuntime_004a620a:
    MOV EAX,dword ptr [ESP + 0xa0]
physicalRuntime_004a6211:
    FLD dword ptr [physicalRuntimeConstant008fb080]
physicalRuntime_004a6217:
    FADD dword ptr [ESP + 0x6c]
physicalRuntime_004a621b:
    FADD dword ptr [EAX + 0x55c]
physicalRuntime_004a6221:
    FSUBRP ST(1), ST(0)
physicalRuntime_004a6223:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_004a6227:
    JMP physicalRuntime_004a615b
physicalRuntime_004a622c:
    MOV dword ptr [ESP + 0xa4],EBP
physicalRuntime_004a6233:
    MOV EBX,dword ptr [ESP + 0xbc]
physicalRuntime_004a623a:
    MOV EBP,dword ptr [ESP + 0xb8]
physicalRuntime_004a6241:
    XOR EDI,EDI
physicalRuntime_004a6243:
    JMP physicalRuntime_004a5f6b
physicalRuntime_004a6248:
    MOV dword ptr [ESP + 0xa4],EBP
physicalRuntime_004a624f:
    MOV EBX,dword ptr [ESP + 0xbc]
physicalRuntime_004a6256:
    MOV EBP,dword ptr [ESP + 0xb8]
physicalRuntime_004a625d:
    JMP physicalRuntime_004a6241
physicalRuntime_004a625f:
    FSTP ST(3)
physicalRuntime_004a6261:
    FSTP ST(1)
physicalRuntime_004a6263:
    FSTP ST(2)
physicalRuntime_004a6265:
    FSTP ST(1)
physicalRuntime_004a6267:
    FLD dword ptr [physicalRuntimeConstant008fb074]
physicalRuntime_004a626d:
    XOR EDX,EDX
physicalRuntime_004a626f:
    XOR EDI,EDI
physicalRuntime_004a6271:
    MOV dword ptr [ESP + 0x58],EDX
physicalRuntime_004a6275:
    XOR EDX,EDX
physicalRuntime_004a6277:
    FLD dword ptr [physicalRuntimeConstant008fb074]
physicalRuntime_004a627d:
    MOV dword ptr [ESP + 0x54],EDI
physicalRuntime_004a6281:
    FLD dword ptr [physicalRuntimeConstant008fb074]
physicalRuntime_004a6287:
    MOV dword ptr [ESP + 0x50],EDX
physicalRuntime_004a628b:
    FXCH ST(1)
physicalRuntime_004a628d:
    FXCH ST(2)
physicalRuntime_004a628f:
    JMP physicalRuntime_004a5e78
physicalRuntime_004a6294:
    MOV ECX,dword ptr [EAX + 0x78c]
physicalRuntime_004a629a:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004a629c:
    CALL dword ptr [EDX + 0x30]
physicalRuntime_004a629f:
    MOV EBX,EAX
physicalRuntime_004a62a1:
    MOV EDX,dword ptr [ESP + 0xa0]
physicalRuntime_004a62a8:
    MOV ECX,dword ptr [EDX + 0x78c]
physicalRuntime_004a62ae:
    MOV EBP,dword ptr [ECX]
physicalRuntime_004a62b0:
    CALL dword ptr [EBP + 0x34]
physicalRuntime_004a62b3:
    FSTP dword ptr [ESP + 0x9c]
physicalRuntime_004a62ba:
    FLD dword ptr [ESP + 0x9c]
physicalRuntime_004a62c1:
    FADD dword ptr [physicalRuntimeConstant008fb070]
physicalRuntime_004a62c7:
    FSTP dword ptr [ESP + 0x9c]
physicalRuntime_004a62ce:
    JMP physicalRuntime_004a5d67
physicalRuntime_004a62d3:
    ADD ESP,0xc0
physicalRuntime_004a62d9:
    POP EBX
physicalRuntime_004a62da:
    POP EBP
physicalRuntime_004a62db:
    POP ESI
physicalRuntime_004a62dc:
    POP EDI
physicalRuntime_004a62dd:
    RET
physicalRuntime_004a62de:
    FSTP ST(0)
physicalRuntime_004a62e0:
    JMP physicalRuntime_004a5dbc
physicalRuntime_004a62e5:
    FSTP ST(1)
physicalRuntime_004a62e7:
    FSTP ST(0)
physicalRuntime_004a62e9:
    JMP physicalRuntime_004a5dbc
