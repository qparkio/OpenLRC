//Complete original006d3d30; recovery\native\output\garage_ground_gather_and_parameter_classes\function_006d3d30.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_006d3d30:
    PUSH EDI
physicalRuntime_006d3d31:
    PUSH ESI
physicalRuntime_006d3d32:
    PUSH EBP
physicalRuntime_006d3d33:
    PUSH EBX
physicalRuntime_006d3d34:
    SUB ESP,0x44
physicalRuntime_006d3d37:
    MOV ESI,ECX
physicalRuntime_006d3d39:
    MOV EDX,dword ptr [ESP + 0x58]
physicalRuntime_006d3d3d:
    MOV EAX,dword ptr [ESI + 0x20]
physicalRuntime_006d3d40:
    CMP EAX,dword ptr [EDX + 0x20]
physicalRuntime_006d3d43:
    JNZ physicalRuntime_006d3ddf
physicalRuntime_006d3d49:
    LEA EDI,[EDX + 0x24]
physicalRuntime_006d3d4c:
    MOV ECX,dword ptr [EDI + 0x4]
physicalRuntime_006d3d4f:
    XOR EBP,EBP
physicalRuntime_006d3d51:
    XOR EBX,EBX
physicalRuntime_006d3d53:
    TEST ECX,ECX
physicalRuntime_006d3d55:
    JLE physicalRuntime_006d3dd3
physicalRuntime_006d3d57:
    MOV ESI,dword ptr [ESP + 0x74]
physicalRuntime_006d3d5b:
    MOV EAX,dword ptr [EDI + 0x8]
physicalRuntime_006d3d5e:
    MOV ECX,dword ptr [EAX + EBX*0x8]
physicalRuntime_006d3d61:
    MOV ECX,dword ptr [ECX]
physicalRuntime_006d3d63:
    PUSH dword ptr [ESP + 0x6c]
physicalRuntime_006d3d67:
    PUSH dword ptr [ESP + 0x6c]
physicalRuntime_006d3d6b:
    PUSH dword ptr [ESP + 0x6c]
physicalRuntime_006d3d6f:
    PUSH dword ptr [ESP + 0x6c]
physicalRuntime_006d3d73:
    PUSH dword ptr [ESP + 0x6c]
physicalRuntime_006d3d77:
    PUSH dword ptr [EAX + EBX*0x8 + 0x4]
physicalRuntime_006d3d7b:
    CALL Native007daeb0
physicalRuntime_006d3d80:
    CMP EAX,-0x1
physicalRuntime_006d3d83:
    JZ physicalRuntime_006d3dcd
physicalRuntime_006d3d85:
    MOV EBP,dword ptr [EDI + 0x8]
physicalRuntime_006d3d88:
    MOV ECX,dword ptr [EBP + EBX*0x8]
physicalRuntime_006d3d8c:
    MOV ECX,dword ptr [ECX + 0x4]
physicalRuntime_006d3d8f:
    MOV ECX,dword ptr [ECX + EAX*0x4]
physicalRuntime_006d3d92:
    MOV EBP,dword ptr [ESP + 0x70]
physicalRuntime_006d3d96:
    ADD EAX,EAX
physicalRuntime_006d3d98:
    MOV dword ptr [EBP],ECX
physicalRuntime_006d3d9b:
    MOV ECX,dword ptr [EDI + 0x8]
physicalRuntime_006d3d9e:
    MOV ECX,dword ptr [ECX + EBX*0x8]
physicalRuntime_006d3da1:
    MOV EBP,dword ptr [ECX]
physicalRuntime_006d3da3:
    ADD EAX,EAX
physicalRuntime_006d3da5:
    LEA ECX,[EAX + EAX*0x1]
physicalRuntime_006d3da8:
    ADD ECX,ECX
physicalRuntime_006d3daa:
    ADD ECX,ECX
physicalRuntime_006d3dac:
    SUB ECX,EAX
physicalRuntime_006d3dae:
    MOV EBP,dword ptr [EBP + 0x8c]
physicalRuntime_006d3db4:
    MOV EAX,dword ptr [EBP + ECX*0x1]
physicalRuntime_006d3db8:
    MOV dword ptr [ESI],EAX
physicalRuntime_006d3dba:
    MOV EAX,dword ptr [EBP + ECX*0x1 + 0x4]
physicalRuntime_006d3dbe:
    MOV dword ptr [ESI + 0x4],EAX
physicalRuntime_006d3dc1:
    MOV EAX,dword ptr [EBP + ECX*0x1 + 0x8]
physicalRuntime_006d3dc5:
    MOV EBP,0x1
physicalRuntime_006d3dca:
    MOV dword ptr [ESI + 0x8],EAX
physicalRuntime_006d3dcd:
    INC EBX
physicalRuntime_006d3dce:
    CMP EBX,dword ptr [EDI + 0x4]
physicalRuntime_006d3dd1:
    JL physicalRuntime_006d3d5b
physicalRuntime_006d3dd3:
    MOV EAX,EBP
physicalRuntime_006d3dd5:
    ADD ESP,0x44
physicalRuntime_006d3dd8:
    POP EBX
physicalRuntime_006d3dd9:
    POP EBP
physicalRuntime_006d3dda:
    POP ESI
physicalRuntime_006d3ddb:
    POP EDI
physicalRuntime_006d3ddc:
    RET 0x20
physicalRuntime_006d3ddf:
    MOV EAX,dword ptr [EDX + 0x8]
physicalRuntime_006d3de2:
    MOV dword ptr [ESP],EAX
physicalRuntime_006d3de5:
    MOV EBX,dword ptr [EDX + 0xc]
physicalRuntime_006d3de8:
    MOV dword ptr [ESP + 0x4],EBX
physicalRuntime_006d3dec:
    MOV EDI,dword ptr [EDX + 0x10]
physicalRuntime_006d3def:
    XOR EBX,EBX
physicalRuntime_006d3df1:
    MOV dword ptr [ESP + 0x8],EDI
physicalRuntime_006d3df5:
    MOV EAX,dword ptr [EDX + 0x14]
physicalRuntime_006d3df8:
    LEA EDI,[EDX + 0x24]
physicalRuntime_006d3dfb:
    MOV dword ptr [ESP + 0xc],EAX
physicalRuntime_006d3dff:
    MOV EAX,dword ptr [EDX + 0x18]
physicalRuntime_006d3e02:
    MOV dword ptr [ESP + 0x10],EAX
physicalRuntime_006d3e06:
    MOV EAX,dword ptr [EDX + 0x1c]
physicalRuntime_006d3e09:
    MOV dword ptr [ESP + 0x14],EAX
physicalRuntime_006d3e0d:
    MOV EAX,dword ptr [EDI + 0x4]
physicalRuntime_006d3e10:
    TEST EAX,EAX
physicalRuntime_006d3e12:
    JLE physicalRuntime_006d3e31
physicalRuntime_006d3e14:
    MOV EBP,EDX
physicalRuntime_006d3e16:
    MOV ECX,dword ptr [EDI + 0x8]
physicalRuntime_006d3e19:
    MOV ECX,dword ptr [ECX + EBX*0x8 + 0x4]
physicalRuntime_006d3e1d:
    TEST ECX,ECX
physicalRuntime_006d3e1f:
    JZ physicalRuntime_006d3e2a
physicalRuntime_006d3e21:
    MOV EAX,dword ptr [ECX]
physicalRuntime_006d3e23:
    PUSH 0x1
physicalRuntime_006d3e25:
    CALL dword ptr [EAX]
physicalRuntime_006d3e27:
    MOV EAX,dword ptr [EDI + 0x4]
physicalRuntime_006d3e2a:
    INC EBX
physicalRuntime_006d3e2b:
    CMP EBX,EAX
physicalRuntime_006d3e2d:
    JL physicalRuntime_006d3e16
physicalRuntime_006d3e2f:
    MOV EDX,EBP
physicalRuntime_006d3e31:
    MOV dword ptr [EDI + 0x4],0x0
physicalRuntime_006d3e38:
    MOV EAX,0x7f7fffff
physicalRuntime_006d3e3d:
    MOV EBX,0xff7fffff
physicalRuntime_006d3e42:
    MOV dword ptr [ESP + 0x2c],EAX
physicalRuntime_006d3e46:
    XOR EBP,EBP
physicalRuntime_006d3e48:
    MOV dword ptr [ESP + 0x30],EAX
physicalRuntime_006d3e4c:
    MOV dword ptr [ESP + 0x34],EAX
physicalRuntime_006d3e50:
    MOV dword ptr [EDX + 0x8],0x7f7fffff
physicalRuntime_006d3e57:
    MOV dword ptr [EDX + 0xc],0x7f7fffff
physicalRuntime_006d3e5e:
    MOV dword ptr [EDX + 0x10],0x7f7fffff
physicalRuntime_006d3e65:
    MOV dword ptr [ESP + 0x20],EBX
physicalRuntime_006d3e69:
    MOV dword ptr [ESP + 0x24],EBX
physicalRuntime_006d3e6d:
    MOV dword ptr [ESP + 0x28],EBX
physicalRuntime_006d3e71:
    MOV dword ptr [EDX + 0x14],0xff7fffff
physicalRuntime_006d3e78:
    MOV dword ptr [EDX + 0x18],0xff7fffff
physicalRuntime_006d3e7f:
    MOV dword ptr [EDX + 0x1c],0xff7fffff
physicalRuntime_006d3e86:
    MOV EAX,dword ptr [ESI + 0x4]
physicalRuntime_006d3e89:
    TEST EAX,EAX
physicalRuntime_006d3e8b:
    JLE physicalRuntime_006d3eb3
physicalRuntime_006d3e8d:
    LEA ECX,[EBP + EBP*0x1]
physicalRuntime_006d3e91:
    ADD ECX,ECX
physicalRuntime_006d3e93:
    LEA EBX,[ECX + ECX*0x1]
physicalRuntime_006d3e96:
    ADD EBX,ECX
physicalRuntime_006d3e98:
    MOV EDX,dword ptr [ESI + 0x8]
physicalRuntime_006d3e9b:
    LEA ECX,[EBX + EDX*0x1]
physicalRuntime_006d3e9e:
    CMP dword ptr [ECX],0x0
physicalRuntime_006d3ea1:
    JNZ physicalRuntime_006d3f9f
physicalRuntime_006d3ea7:
    ADD EBX,0xc
physicalRuntime_006d3eaa:
    INC EBP
physicalRuntime_006d3eab:
    CMP EBP,EAX
physicalRuntime_006d3ead:
    JL physicalRuntime_006d3e98
physicalRuntime_006d3eaf:
    MOV EDX,dword ptr [ESP + 0x58]
physicalRuntime_006d3eb3:
    MOV EAX,dword ptr [ESI + 0x20]
physicalRuntime_006d3eb6:
    XOR EBX,EBX
physicalRuntime_006d3eb8:
    MOV dword ptr [EDX + 0x20],EAX
physicalRuntime_006d3ebb:
    MOV ECX,dword ptr [EDI + 0x4]
physicalRuntime_006d3ebe:
    TEST ECX,ECX
physicalRuntime_006d3ec0:
    JLE physicalRuntime_006d3ee3
physicalRuntime_006d3ec2:
    MOV EBP,EDX
physicalRuntime_006d3ec4:
    MOV ESI,dword ptr [EDI + 0x8]
physicalRuntime_006d3ec7:
    MOV ECX,dword ptr [ESI + EBX*0x8]
physicalRuntime_006d3eca:
    LEA EAX,[ESP]
physicalRuntime_006d3ecd:
    PUSH EAX
physicalRuntime_006d3ece:
    MOV ECX,dword ptr [ECX]
physicalRuntime_006d3ed0:
    PUSH dword ptr [ESI + EBX*0x8 + 0x4]
physicalRuntime_006d3ed4:
    CALL Native007daff0
physicalRuntime_006d3ed9:
    INC EBX
physicalRuntime_006d3eda:
    MOV ECX,dword ptr [EDI + 0x4]
physicalRuntime_006d3edd:
    CMP EBX,ECX
physicalRuntime_006d3edf:
    JL physicalRuntime_006d3ec4
physicalRuntime_006d3ee1:
    MOV EDX,EBP
physicalRuntime_006d3ee3:
    FLD dword ptr [ESP]
physicalRuntime_006d3ee6:
    FCOM dword ptr [ESP + 0xc]
physicalRuntime_006d3eea:
    FNSTSW AX
physicalRuntime_006d3eec:
    SAHF
physicalRuntime_006d3eed:
    JA physicalRuntime_006d3f09
physicalRuntime_006d3eef:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_006d3ef3:
    FCOMP dword ptr [ESP + 0x10]
physicalRuntime_006d3ef7:
    FNSTSW AX
physicalRuntime_006d3ef9:
    SAHF
physicalRuntime_006d3efa:
    JA physicalRuntime_006d3f09
physicalRuntime_006d3efc:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_006d3f00:
    FCOMP dword ptr [ESP + 0x14]
physicalRuntime_006d3f04:
    FNSTSW AX
physicalRuntime_006d3f06:
    SAHF
physicalRuntime_006d3f07:
    JBE physicalRuntime_006d3f10
physicalRuntime_006d3f09:
    MOV EAX,0x1
physicalRuntime_006d3f0e:
    JMP physicalRuntime_006d3f12
physicalRuntime_006d3f10:
    XOR EAX,EAX
physicalRuntime_006d3f12:
    TEST EAX,EAX
physicalRuntime_006d3f14:
    JZ physicalRuntime_006d3f1d
physicalRuntime_006d3f16:
    FSTP ST(0)
physicalRuntime_006d3f18:
    JMP physicalRuntime_006d3d4f
physicalRuntime_006d3f1d:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_006d3f20:
    FCOM ST(1)
physicalRuntime_006d3f22:
    FNSTSW AX
physicalRuntime_006d3f24:
    SAHF
physicalRuntime_006d3f25:
    JA physicalRuntime_006d3f29
physicalRuntime_006d3f27:
    FST ST(1)
physicalRuntime_006d3f29:
    FSTP ST(0)
physicalRuntime_006d3f2b:
    FSTP dword ptr [EDX + 0x8]
physicalRuntime_006d3f2e:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_006d3f32:
    FLD dword ptr [EDX + 0x14]
physicalRuntime_006d3f35:
    FCOM ST(1)
physicalRuntime_006d3f37:
    FNSTSW AX
physicalRuntime_006d3f39:
    SAHF
physicalRuntime_006d3f3a:
    JC physicalRuntime_006d3f3e
physicalRuntime_006d3f3c:
    FST ST(1)
physicalRuntime_006d3f3e:
    FSTP ST(0)
physicalRuntime_006d3f40:
    FSTP dword ptr [EDX + 0x14]
physicalRuntime_006d3f43:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_006d3f47:
    FLD dword ptr [EDX + 0xc]
physicalRuntime_006d3f4a:
    FCOM ST(1)
physicalRuntime_006d3f4c:
    FNSTSW AX
physicalRuntime_006d3f4e:
    SAHF
physicalRuntime_006d3f4f:
    JA physicalRuntime_006d3f53
physicalRuntime_006d3f51:
    FST ST(1)
physicalRuntime_006d3f53:
    FSTP ST(0)
physicalRuntime_006d3f55:
    FSTP dword ptr [EDX + 0xc]
physicalRuntime_006d3f58:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_006d3f5c:
    FLD dword ptr [EDX + 0x18]
physicalRuntime_006d3f5f:
    FCOM ST(1)
physicalRuntime_006d3f61:
    FNSTSW AX
physicalRuntime_006d3f63:
    SAHF
physicalRuntime_006d3f64:
    JC physicalRuntime_006d3f68
physicalRuntime_006d3f66:
    FST ST(1)
physicalRuntime_006d3f68:
    FSTP ST(0)
physicalRuntime_006d3f6a:
    FSTP dword ptr [EDX + 0x18]
physicalRuntime_006d3f6d:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_006d3f71:
    FLD dword ptr [EDX + 0x10]
physicalRuntime_006d3f74:
    FCOM ST(1)
physicalRuntime_006d3f76:
    FNSTSW AX
physicalRuntime_006d3f78:
    SAHF
physicalRuntime_006d3f79:
    JA physicalRuntime_006d3f7d
physicalRuntime_006d3f7b:
    FST ST(1)
physicalRuntime_006d3f7d:
    FSTP ST(0)
physicalRuntime_006d3f7f:
    FSTP dword ptr [EDX + 0x10]
physicalRuntime_006d3f82:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_006d3f86:
    FLD dword ptr [EDX + 0x1c]
physicalRuntime_006d3f89:
    FCOM ST(1)
physicalRuntime_006d3f8b:
    FNSTSW AX
physicalRuntime_006d3f8d:
    SAHF
physicalRuntime_006d3f8e:
    JC physicalRuntime_006d3f92
physicalRuntime_006d3f90:
    FST ST(1)
physicalRuntime_006d3f92:
    FSTP ST(0)
physicalRuntime_006d3f94:
    FSTP dword ptr [EDX + 0x1c]
physicalRuntime_006d3f97:
    MOV ECX,dword ptr [EDI + 0x4]
physicalRuntime_006d3f9a:
    JMP physicalRuntime_006d3d4f
physicalRuntime_006d3f9f:
    MOV dword ptr [ESP + 0x18],ECX
physicalRuntime_006d3fa3:
    MOV ECX,dword ptr [EBX + EDX*0x1]
physicalRuntime_006d3fa6:
    CALL physicalRuntimeDependency007db6d0
physicalRuntime_006d3fab:
    MOV dword ptr [ESP + 0x1c],EAX
physicalRuntime_006d3faf:
    MOV ECX,dword ptr [EDI + 0x4]
physicalRuntime_006d3fb2:
    LEA EDX,[ECX + 0x1]
physicalRuntime_006d3fb5:
    MOV EAX,dword ptr [EDI]
physicalRuntime_006d3fb7:
    CMP EDX,EAX
physicalRuntime_006d3fb9:
    JG physicalRuntime_006d3fe0
physicalRuntime_006d3fbb:
    ADD ECX,ECX
physicalRuntime_006d3fbd:
    ADD ECX,ECX
physicalRuntime_006d3fbf:
    ADD ECX,ECX
physicalRuntime_006d3fc1:
    ADD ECX,dword ptr [EDI + 0x8]
physicalRuntime_006d3fc4:
    MOV EAX,dword ptr [ESP + 0x18]
physicalRuntime_006d3fc8:
    MOV dword ptr [ECX],EAX
physicalRuntime_006d3fca:
    MOV EAX,dword ptr [ESP + 0x1c]
physicalRuntime_006d3fce:
    MOV dword ptr [ECX + 0x4],EAX
physicalRuntime_006d3fd1:
    MOV EDX,dword ptr [EDI + 0x4]
physicalRuntime_006d3fd4:
    INC EDX
physicalRuntime_006d3fd5:
    MOV dword ptr [EDI + 0x4],EDX
physicalRuntime_006d3fd8:
    MOV EAX,dword ptr [ESI + 0x4]
physicalRuntime_006d3fdb:
    JMP physicalRuntime_006d3ea7
physicalRuntime_006d3fe0:
    JLE physicalRuntime_006d3ffc
physicalRuntime_006d3fe2:
    ADD ECX,0x8
physicalRuntime_006d3fe5:
    MOV EAX,0x80000001
physicalRuntime_006d3fea:
    IMUL ECX
physicalRuntime_006d3fec:
    ADD EDX,ECX
physicalRuntime_006d3fee:
    SAR EDX,0x2
physicalRuntime_006d3ff1:
    SAR ECX,0x1f
physicalRuntime_006d3ff4:
    SUB EDX,ECX
physicalRuntime_006d3ff6:
    ADD EDX,EDX
physicalRuntime_006d3ff8:
    ADD EDX,EDX
physicalRuntime_006d3ffa:
    ADD EDX,EDX
physicalRuntime_006d3ffc:
    MOV ECX,dword ptr [EDI + 0xc]
physicalRuntime_006d3fff:
    ADD EDX,EDX
physicalRuntime_006d4001:
    ADD EDX,EDX
physicalRuntime_006d4003:
    MOV dword ptr [ESP + 0x38],ECX
physicalRuntime_006d4007:
    ADD EDX,EDX
physicalRuntime_006d4009:
    MOV EAX,dword ptr [ECX]
physicalRuntime_006d400b:
    PUSH EDX
physicalRuntime_006d400c:
    PUSH dword ptr [EDI + 0x8]
physicalRuntime_006d400f:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_006d4012:
    MOV dword ptr [ESP + 0x3c],EAX
physicalRuntime_006d4016:
    MOV ECX,dword ptr [ESP + 0x38]
physicalRuntime_006d401a:
    MOV EAX,dword ptr [ECX]
physicalRuntime_006d401c:
    MOV EDX,dword ptr [ESP + 0x3c]
physicalRuntime_006d4020:
    PUSH EDX
physicalRuntime_006d4021:
    CALL dword ptr [EAX + 0x8]
physicalRuntime_006d4024:
    MOV ECX,dword ptr [ESP + 0x3c]
physicalRuntime_006d4028:
    TEST ECX,ECX
physicalRuntime_006d402a:
    JZ physicalRuntime_006d405f
physicalRuntime_006d402c:
    SHR EAX,0x3
physicalRuntime_006d402f:
    MOV EDX,dword ptr [EDI + 0x4]
physicalRuntime_006d4032:
    MOV dword ptr [EDI],EAX
physicalRuntime_006d4034:
    MOV EAX,ECX
physicalRuntime_006d4036:
    MOV dword ptr [EDI + 0x8],EAX
physicalRuntime_006d4039:
    ADD EDX,EDX
physicalRuntime_006d403b:
    ADD EDX,EDX
physicalRuntime_006d403d:
    ADD EDX,EDX
physicalRuntime_006d403f:
    ADD EDX,dword ptr [ESP + 0x3c]
physicalRuntime_006d4043:
    MOV EAX,dword ptr [ESP + 0x18]
physicalRuntime_006d4047:
    MOV ECX,dword ptr [ESP + 0x1c]
physicalRuntime_006d404b:
    MOV dword ptr [EDX],EAX
physicalRuntime_006d404d:
    MOV dword ptr [EDX + 0x4],ECX
physicalRuntime_006d4050:
    MOV EDX,dword ptr [EDI + 0x4]
physicalRuntime_006d4053:
    INC EDX
physicalRuntime_006d4054:
    MOV dword ptr [EDI + 0x4],EDX
physicalRuntime_006d4057:
    MOV EAX,dword ptr [ESI + 0x4]
physicalRuntime_006d405a:
    JMP physicalRuntime_006d3ea7
physicalRuntime_006d405f:
    MOV dword ptr [ESP + 0x40],EBX
physicalRuntime_006d4063:
    MOV EAX,dword ptr [ESP + 0x58]
physicalRuntime_006d4067:
    LEA ECX,[EAX + 0x2c]
physicalRuntime_006d406a:
    LEA EDX,[EAX + 0x28]
physicalRuntime_006d406d:
    MOV EAX,0x8
physicalRuntime_006d4072:
    PUSH EAX
physicalRuntime_006d4073:
    LEA EBX,[ESP + 0x1c]
physicalRuntime_006d4077:
    PUSH EBX
physicalRuntime_006d4078:
    PUSH EAX
physicalRuntime_006d4079:
    PUSH 0x1
physicalRuntime_006d407b:
    PUSH dword ptr [EDI + 0x4]
physicalRuntime_006d407e:
    PUSH dword ptr [EDI + 0xc]
physicalRuntime_006d4081:
    PUSH EDX
physicalRuntime_006d4082:
    MOV EDX,EDI
physicalRuntime_006d4084:
    MOV EBX,dword ptr [ESP + 0x5c]
physicalRuntime_006d4088:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_006d408d:
    MOV EAX,dword ptr [ESI + 0x4]
physicalRuntime_006d4090:
    JMP physicalRuntime_006d3ea7
