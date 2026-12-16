//Native 00711c20 from output/garage_animation_script_and_ground_distance; complete source body and original ownership.
    PUSH EAX
    MOV EAX,offset script_0071312c
    MOV dword ptr [scriptCatchEntry00711c20],EAX
    POP EAX
script_00711c20:
    PUSH EBP
script_00711c21:
    MOV EBP,ESP
script_00711c23:
    PUSH -0x1
script_00711c25:
    PUSH offset lrcTextureScriptHandler00711c20
script_00711c2a:
    MOV EAX,FS:[0x0]
script_00711c30:
    PUSH EAX
script_00711c31:
    MOV dword ptr FS:[0x0],ESP
script_00711c38:
    SUB ESP,0xdc
script_00711c3e:
    MOV dword ptr [EBP + -0x10],ESP
script_00711c41:
    MOV dword ptr [EBP + -0x38],EDI
script_00711c44:
    MOV dword ptr [EBP + -0x34],ESI
script_00711c47:
    MOV dword ptr [EBP + -0x30],EBX
script_00711c4a:
    MOV dword ptr [EBP + -0x1c],ECX
script_00711c4d:
    MOVZX EDX,byte ptr [EBP + 0x10]
script_00711c51:
    MOV dword ptr [EBP + -0x4],0x0
script_00711c58:
    MOV EAX,ECX
script_00711c5a:
    MOV byte ptr [EAX + 0xa1],0x0
script_00711c61:
    MOV ECX,dword ptr [EBP + 0x8]
script_00711c64:
    MOV dword ptr [EAX + 0x11c],ECX
script_00711c6a:
    MOV EBX,dword ptr [EBP + 0xc]
script_00711c6d:
    MOV dword ptr [EAX + 0x120],EBX
script_00711c73:
    MOV byte ptr [EAX + 0x13c],DL
script_00711c79:
    PUSH ECX
    MOV ECX,dword ptr [scriptGlobal009b24c0]
    MOV EDX,dword ptr [ECX]
    POP ECX
script_00711c7f:
    MOV dword ptr [EBX + 0x4],EDX
script_00711c82:
    MOV EDI,dword ptr [EAX + 0x120]
script_00711c88:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b24c4]
    MOV ESI,dword ptr [EDX]
    POP EDX
script_00711c8e:
    MOV dword ptr [EDI + 0x8],ESI
script_00711c91:
    MOV EDX,dword ptr [scriptConstant0092d4c4]
script_00711c97:
    MOV dword ptr [EAX + 0x12c],EDX
script_00711c9d:
    MOV dword ptr [EBP + -0x28],EAX
script_00711ca0:
    MOV dword ptr [EBP + -0x20],EAX
script_00711ca3:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00711ca6:
    MOV EAX,dword ptr [ECX]
script_00711ca8:
    CALL dword ptr [EAX + 0x70]
script_00711cab:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00711cae:
    MOV EAX,dword ptr [EAX + 0x78]
script_00711cb1:
    TEST EAX,EAX
script_00711cb3:
    JZ script_0071310e
script_00711cb9:
    CMP EAX,0xa
script_00711cbc:
    JZ script_00712596
script_00711cc2:
    CMP EAX,0x26
script_00711cc5:
    JZ script_00712094
script_00711ccb:
    CMP EAX,0x3
script_00711cce:
    JZ script_00711ca3
script_00711cd0:
    MOV ECX,0x0
script_00711cd5:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00711cd8:
    MOV byte ptr [EAX + 0xa0],CL
script_00711cde:
    MOV byte ptr [EAX + 0xa2],CL
script_00711ce4:
    LEA EDX,[EBP - 0x8c]
script_00711cea:
    MOV dword ptr [EBP - 0xa8],EDX
script_00711cf0:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ESI,dword ptr [EDX]
    POP EDX
script_00711cf6:
    MOV dword ptr [EBP - 0xa4],ESI
script_00711cfc:
    MOV dword ptr [EBP - 0x84],ECX
script_00711d02:
    MOV dword ptr [EBP - 0x88],ECX
script_00711d08:
    MOV dword ptr [EBP - 0x8c],ECX
script_00711d0e:
    MOV dword ptr [EBP + -0x80],ESI
script_00711d11:
    MOV dword ptr [EBP + -0x4],0x1
script_00711d18:
    CMP dword ptr [EBP - 0xa4],0x0
script_00711d1f:
    JZ script_0071200f
script_00711d25:
    MOV dword ptr [EBP + -0x4],0x2
script_00711d2c:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00711d2f:
    MOV EDX,dword ptr [EAX + 0x78]
script_00711d32:
    CMP EDX,0x18
script_00711d35:
    JZ script_00711f08
script_00711d3b:
    MOV EDI,dword ptr [EAX + 0x70]
script_00711d3e:
    TEST EDI,EDI
script_00711d40:
    JZ script_00711efe
script_00711d46:
    CMP dword ptr [EAX + 0x6c],0x0
script_00711d4a:
    JLE script_00711efe
script_00711d50:
    TEST EDI,EDI
script_00711d52:
    JZ script_00711e9c
script_00711d58:
    XOR EAX,EAX
script_00711d5a:
    MOV DH,byte ptr [EDI]
script_00711d5c:
    MOV ECX,EDI
script_00711d5e:
    TEST DH,DH
script_00711d60:
    JZ script_00711d6a
script_00711d62:
    INC ECX
script_00711d63:
    INC EAX
script_00711d64:
    MOV DL,byte ptr [ECX]
script_00711d66:
    TEST DL,DL
script_00711d68:
    JNZ script_00711d62
script_00711d6a:
    MOV ESI,EAX
script_00711d6c:
    INC ESI
script_00711d6d:
    CMP ESI,dword ptr [EBP - 0x8c]
script_00711d73:
    JG script_00711d83
script_00711d75:
    MOV dword ptr [EBP - 0x88],ESI
script_00711d7b:
    MOV EBX,dword ptr [EBP - 0x84]
script_00711d81:
    JMP script_00711db9
script_00711d83:
    MOV ECX,dword ptr [EBP + -0x80]
script_00711d86:
    MOV EDX,dword ptr [ECX]
script_00711d88:
    MOV dword ptr [EBP + -0x24],ECX
script_00711d8b:
    PUSH ESI
script_00711d8c:
    PUSH dword ptr [EBP - 0x84]
script_00711d92:
    CALL dword ptr [EDX + 0x20]
script_00711d95:
    MOV EBX,EAX
script_00711d97:
    MOV ECX,dword ptr [EBP + -0x24]
script_00711d9a:
    MOV EDX,dword ptr [ECX]
script_00711d9c:
    PUSH EBX
script_00711d9d:
    CALL dword ptr [EDX + 0x8]
script_00711da0:
    TEST EBX,EBX
script_00711da2:
    JZ script_00711dc4
script_00711da4:
    MOV dword ptr [EBP - 0x88],ESI
script_00711daa:
    SHR EAX,0x0
script_00711dad:
    MOV dword ptr [EBP - 0x8c],EAX
script_00711db3:
    MOV dword ptr [EBP - 0x84],EBX
script_00711db9:
    PUSH ESI
script_00711dba:
    PUSH EDI
script_00711dbb:
    PUSH EBX
script_00711dbc:
    CALL scriptCopyBytes
script_00711dc1:
    ADD ESP,0xc
script_00711dc4:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00711dc7:
    MOV EAX,dword ptr [ECX]
script_00711dc9:
    CALL dword ptr [EAX + 0x70]
script_00711dcc:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00711dcf:
    MOV EAX,dword ptr [EAX + 0x78]
script_00711dd2:
    TEST EAX,EAX
script_00711dd4:
    JZ script_00711e24
script_00711dd6:
    CMP EAX,0x3
script_00711dd9:
    JZ script_00711e24
script_00711ddb:
    CMP EAX,0x4
script_00711dde:
    JZ script_00711e15
script_00711de0:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00711de3:
    MOV EDX,dword ptr [EAX + 0x70]
script_00711de6:
    TEST EDX,EDX
script_00711de8:
    JZ script_00711e10
script_00711dea:
    MOV EAX,dword ptr [EAX + 0x6c]
script_00711ded:
    TEST EAX,EAX
script_00711def:
    JLE script_00711e09
script_00711df1:
    TEST EAX,EAX
script_00711df3:
    JLE script_00711e05
script_00711df5:
    DEC EAX
script_00711df6:
    PUSH EAX
script_00711df7:
    LEA ECX,[EBP - 0x8c]
script_00711dfd:
    PUSH EDX
script_00711dfe:
    CALL AppendLegacyTextureBytes
script_00711e03:
    JMP script_00711dc4
script_00711e05:
    XOR EAX,EAX
script_00711e07:
    JMP script_00711df6
script_00711e09:
    MOV EDX,offset scriptText009bc520
script_00711e0e:
    JMP script_00711df1
script_00711e10:
    MOV EAX,dword ptr [EAX + 0x6c]
script_00711e13:
    JMP script_00711e09
script_00711e15:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00711e18:
    MOV EDX,dword ptr [EAX + 0x70]
script_00711e1b:
    MOVZX ECX,byte ptr [EDX + 0x1]
script_00711e1f:
    CMP ECX,0x2f
script_00711e22:
    JNZ script_00711de6
script_00711e24:
    MOV EAX,0x1
script_00711e29:
    MOV EDX,dword ptr [EBP + -0x1c]
script_00711e2c:
    MOV byte ptr [EDX + 0xa0],AL
script_00711e32:
    MOV byte ptr [EDX + 0xa2],AL
script_00711e38:
    LEA ECX,[EBP - 0x8c]
script_00711e3e:
    CALL scriptNative007a0528
script_00711e43:
    MOV EAX,dword ptr [EBP - 0x84]
script_00711e49:
    TEST EAX,EAX
script_00711e4b:
    JZ script_00711e95
script_00711e4d:
    CMP dword ptr [EBP - 0x88],0x0
script_00711e54:
    JLE script_00711e95
script_00711e56:
    PUSH EAX
script_00711e57:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00711e5a:
    CALL scriptNative00713150
script_00711e5f:
    LEA EAX,[EBP - 0x8c]
script_00711e65:
    MOV dword ptr [EBP - 0xa0],EAX
script_00711e6b:
    MOV dword ptr [EBP + -0x4],0x3
script_00711e72:
    MOV dword ptr [EBP + -0x4],0x0
script_00711e79:
    MOV EAX,dword ptr [EBP - 0x84]
script_00711e7f:
    TEST EAX,EAX
script_00711e81:
    JZ script_00711ca3
script_00711e87:
    MOV ECX,dword ptr [EBP + -0x80]
script_00711e8a:
    MOV EDX,dword ptr [ECX]
script_00711e8c:
    PUSH EAX
script_00711e8d:
    CALL dword ptr [EDX + 0x24]
script_00711e90:
    JMP script_00711ca3
script_00711e95:
    MOV EAX,offset scriptText009bc520
script_00711e9a:
    JMP script_00711e56
script_00711e9c:
    CMP dword ptr [EBP - 0x8c],0x0
script_00711ea3:
    JLE script_00711eb7
script_00711ea5:
    MOV dword ptr [EBP - 0x88],0x1
script_00711eaf:
    MOV EBX,dword ptr [EBP - 0x84]
script_00711eb5:
    JMP script_00711ef6
script_00711eb7:
    MOV ECX,dword ptr [EBP + -0x80]
script_00711eba:
    MOV EAX,dword ptr [ECX]
script_00711ebc:
    MOV dword ptr [EBP + -0x2c],ECX
script_00711ebf:
    PUSH 0x1
script_00711ec1:
    PUSH dword ptr [EBP - 0x84]
script_00711ec7:
    CALL dword ptr [EAX + 0x20]
script_00711eca:
    MOV EBX,EAX
script_00711ecc:
    MOV ECX,dword ptr [EBP + -0x2c]
script_00711ecf:
    MOV EDX,dword ptr [ECX]
script_00711ed1:
    PUSH EBX
script_00711ed2:
    CALL dword ptr [EDX + 0x8]
script_00711ed5:
    TEST EBX,EBX
script_00711ed7:
    JZ script_00711dc4
script_00711edd:
    MOV dword ptr [EBP - 0x88],0x1
script_00711ee7:
    SHR EAX,0x0
script_00711eea:
    MOV dword ptr [EBP - 0x8c],EAX
script_00711ef0:
    MOV dword ptr [EBP - 0x84],EBX
script_00711ef6:
    MOV byte ptr [EBX],0x0
script_00711ef9:
    JMP script_00711dc4
script_00711efe:
    MOV EDI,offset scriptText009bc520
script_00711f03:
    JMP script_00711d50
script_00711f08:
    MOV EDI,dword ptr [EAX + 0x104]
script_00711f0e:
    TEST EDI,EDI
script_00711f10:
    JZ script_00712005
script_00711f16:
    CMP dword ptr [EAX + 0x100],0x0
script_00711f1d:
    JLE script_00712005
script_00711f23:
    TEST EDI,EDI
script_00711f25:
    JZ script_00711fa3
script_00711f27:
    XOR EAX,EAX
script_00711f29:
    MOV DH,byte ptr [EDI]
script_00711f2b:
    MOV ECX,EDI
script_00711f2d:
    TEST DH,DH
script_00711f2f:
    JZ script_00711f39
script_00711f31:
    INC ECX
script_00711f32:
    INC EAX
script_00711f33:
    MOV DL,byte ptr [ECX]
script_00711f35:
    TEST DL,DL
script_00711f37:
    JNZ script_00711f31
script_00711f39:
    INC EAX
script_00711f3a:
    CMP EAX,dword ptr [EBP - 0x8c]
script_00711f40:
    MOV dword ptr [EBP + -0x24],EAX
script_00711f43:
    JG script_00711f53
script_00711f45:
    MOV EBX,dword ptr [EBP - 0x84]
script_00711f4b:
    MOV dword ptr [EBP - 0x88],EAX
script_00711f51:
    JMP script_00711f90
script_00711f53:
    MOV ECX,dword ptr [EBP + -0x80]
script_00711f56:
    MOV EDX,dword ptr [ECX]
script_00711f58:
    MOV dword ptr [EBP + -0x2c],ECX
script_00711f5b:
    PUSH EAX
script_00711f5c:
    PUSH dword ptr [EBP - 0x84]
script_00711f62:
    CALL dword ptr [EDX + 0x20]
script_00711f65:
    MOV EBX,EAX
script_00711f67:
    MOV ECX,dword ptr [EBP + -0x2c]
script_00711f6a:
    MOV EDX,dword ptr [ECX]
script_00711f6c:
    PUSH EBX
script_00711f6d:
    CALL dword ptr [EDX + 0x8]
script_00711f70:
    TEST EBX,EBX
script_00711f72:
    JZ script_00711dc4
script_00711f78:
    MOV EDX,dword ptr [EBP + -0x24]
script_00711f7b:
    SHR EAX,0x0
script_00711f7e:
    MOV dword ptr [EBP - 0x88],EDX
script_00711f84:
    MOV dword ptr [EBP - 0x8c],EAX
script_00711f8a:
    MOV dword ptr [EBP - 0x84],EBX
script_00711f90:
    MOV EDX,dword ptr [EBP + -0x24]
script_00711f93:
    PUSH EDX
script_00711f94:
    PUSH EDI
script_00711f95:
    PUSH EBX
script_00711f96:
    CALL scriptCopyBytes
script_00711f9b:
    ADD ESP,0xc
script_00711f9e:
    JMP script_00711dc4
script_00711fa3:
    CMP dword ptr [EBP - 0x8c],0x0
script_00711faa:
    JLE script_00711fbe
script_00711fac:
    MOV dword ptr [EBP - 0x88],0x1
script_00711fb6:
    MOV EBX,dword ptr [EBP - 0x84]
script_00711fbc:
    JMP script_00711ffd
script_00711fbe:
    MOV ECX,dword ptr [EBP + -0x80]
script_00711fc1:
    MOV EAX,dword ptr [ECX]
script_00711fc3:
    MOV dword ptr [EBP + -0x2c],ECX
script_00711fc6:
    PUSH 0x1
script_00711fc8:
    PUSH dword ptr [EBP - 0x84]
script_00711fce:
    CALL dword ptr [EAX + 0x20]
script_00711fd1:
    MOV EBX,EAX
script_00711fd3:
    MOV ECX,dword ptr [EBP + -0x2c]
script_00711fd6:
    MOV EDX,dword ptr [ECX]
script_00711fd8:
    PUSH EBX
script_00711fd9:
    CALL dword ptr [EDX + 0x8]
script_00711fdc:
    TEST EBX,EBX
script_00711fde:
    JZ script_00711dc4
script_00711fe4:
    MOV dword ptr [EBP - 0x88],0x1
script_00711fee:
    SHR EAX,0x0
script_00711ff1:
    MOV dword ptr [EBP - 0x8c],EAX
script_00711ff7:
    MOV dword ptr [EBP - 0x84],EBX
script_00711ffd:
    MOV byte ptr [EBX],0x0
script_00712000:
    JMP script_00711dc4
script_00712005:
    MOV EDI,offset scriptText009bc520
script_0071200a:
    JMP script_00711f23
script_0071200f:
    CALL scriptStringAllocator
script_00712014:
    MOV ESI,EAX
script_00712016:
    CMP ESI,dword ptr [EBP + -0x80]
script_00712019:
    JZ script_00711d25
script_0071201f:
    CMP dword ptr [EBP - 0x84],0x0
script_00712026:
    JZ script_0071208c
script_00712028:
    MOV EDX,dword ptr [ESI]
script_0071202a:
    MOV ECX,ESI
script_0071202c:
    PUSH dword ptr [EBP - 0x88]
script_00712032:
    CALL dword ptr [EDX + 0x10]
script_00712035:
    MOV EBX,EAX
script_00712037:
    MOV EDX,dword ptr [ESI]
script_00712039:
    MOV ECX,ESI
script_0071203b:
    PUSH EBX
script_0071203c:
    CALL dword ptr [EDX + 0x8]
script_0071203f:
    MOV dword ptr [EBP + -0x2c],EAX
script_00712042:
    TEST EBX,EBX
script_00712044:
    JZ script_00711d25
script_0071204a:
    PUSH dword ptr [EBP - 0x88]
script_00712050:
    PUSH dword ptr [EBP - 0x84]
script_00712056:
    PUSH EBX
script_00712057:
    CALL scriptCopyBytes
script_0071205c:
    ADD ESP,0xc
script_0071205f:
    MOV EDX,dword ptr [EBP - 0x84]
script_00712065:
    TEST EDX,EDX
script_00712067:
    JZ script_00712072
script_00712069:
    MOV ECX,dword ptr [EBP + -0x80]
script_0071206c:
    MOV EDI,dword ptr [ECX]
script_0071206e:
    PUSH EDX
script_0071206f:
    CALL dword ptr [EDI + 0x24]
script_00712072:
    MOV dword ptr [EBP + -0x80],ESI
script_00712075:
    MOV EAX,dword ptr [EBP + -0x2c]
script_00712078:
    SHR EAX,0x0
script_0071207b:
    MOV dword ptr [EBP - 0x84],EBX
script_00712081:
    MOV dword ptr [EBP - 0x8c],EAX
script_00712087:
    JMP script_00711d25
script_0071208c:
    MOV dword ptr [EBP + -0x80],ESI
script_0071208f:
    JMP script_00711d25
script_00712094:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712097:
    MOV byte ptr [ECX + 0xa1],0x1
script_0071209e:
    MOV EAX,dword ptr [ECX]
script_007120a0:
    CALL dword ptr [EAX + 0x70]
script_007120a3:
    CMP EAX,0x8
script_007120a6:
    JZ script_007120b8
script_007120a8:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007120ab:
    MOV EAX,dword ptr [ECX]
script_007120ad:
    PUSH offset scriptText00a04fcc
script_007120b2:
    CALL dword ptr [EAX + 0x94]
script_007120b8:
    MOV EDX,dword ptr [EBP + -0x1c]
script_007120bb:
    MOV ESI,dword ptr [EDX + 0x74]
script_007120be:
    XOR EAX,EAX
script_007120c0:
    MOV dword ptr [EBP + -0x70],ESI
script_007120c3:
    MOV dword ptr [EBP + -0x78],EAX
script_007120c6:
    MOV dword ptr [EBP + -0x7c],EAX
script_007120c9:
    MOV EAX,dword ptr [EDX + 0x6c]
script_007120cc:
    TEST EAX,EAX
script_007120ce:
    JNZ script_007120dd
script_007120d0:
    XOR EBX,EBX
script_007120d2:
    XOR EAX,EAX
script_007120d4:
    MOV dword ptr [EBP + -0x74],0x0
script_007120db:
    JMP script_007120fa
script_007120dd:
    MOV EDX,dword ptr [ESI]
script_007120df:
    MOV ECX,ESI
script_007120e1:
    PUSH EAX
script_007120e2:
    CALL dword ptr [EDX + 0x10]
script_007120e5:
    MOV EBX,EAX
script_007120e7:
    MOV EDX,dword ptr [ESI]
script_007120e9:
    MOV ECX,ESI
script_007120eb:
    PUSH EBX
script_007120ec:
    CALL dword ptr [EDX + 0x8]
script_007120ef:
    MOV dword ptr [EBP + -0x74],EBX
script_007120f2:
    TEST EBX,EBX
script_007120f4:
    JZ script_00712113
script_007120fa:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007120fd:
    MOV EDX,dword ptr [ECX + 0x6c]
script_00712100:
    MOV dword ptr [EBP + -0x78],EDX
script_00712103:
    MOV dword ptr [EBP + -0x7c],EAX
script_00712106:
    PUSH EDX
script_00712107:
    PUSH dword ptr [ECX + 0x70]
script_0071210a:
    PUSH EBX
script_0071210b:
    CALL scriptCopyBytes
script_00712110:
    ADD ESP,0xc
script_00712113:
    MOV dword ptr [EBP + -0x4],0x4
script_0071211a:
    MOV ECX,dword ptr [EBP + -0x1c]
script_0071211d:
    MOV EAX,dword ptr [ECX]
script_0071211f:
    CALL dword ptr [EAX + 0x70]
script_00712122:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712125:
    MOV EAX,dword ptr [EAX + 0x78]
script_00712128:
    CMP EAX,0x30
script_0071212b:
    JZ script_0071255c
script_00712131:
    TEST EAX,EAX
script_00712133:
    JZ script_0071255c
script_00712139:
    CMP EAX,0x7
script_0071213c:
    JZ script_0071214e
script_0071213e:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712141:
    MOV EAX,dword ptr [ECX]
script_00712143:
    PUSH offset scriptText00a05060
script_00712148:
    CALL dword ptr [EAX + 0x94]
script_0071214e:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712151:
    MOV EAX,dword ptr [ECX + 0x7c]
script_00712154:
    MOV dword ptr [EBP + -0x14],EAX
script_00712157:
    MOV dword ptr [EBP + -0x24],EAX
script_0071215a:
    MOV EDX,0x1
script_0071215f:
    MOV dword ptr [EBP + -0x18],EDX
script_00712162:
    MOV EBX,dword ptr [ECX]
script_00712164:
    CALL dword ptr [EBX + 0x70]
script_00712167:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071216a:
    MOV EAX,dword ptr [EAX + 0x78]
script_0071216d:
    CMP EAX,0xb
script_00712170:
    JZ script_0071251e
script_00712176:
    CMP EAX,0xc
script_00712179:
    JZ script_00712379
script_0071217f:
    CMP EAX,0x2e
script_00712182:
    JZ script_007122d0
script_00712188:
    MOV ECX,dword ptr [EBP + -0x1c]
script_0071218b:
    MOV EAX,dword ptr [ECX]
script_0071218d:
    CALL dword ptr [EAX + 0x74]
script_00712190:
    MOV EAX,dword ptr [EBP + -0x18]
script_00712193:
    TEST EAX,EAX
script_00712195:
    JLE script_007122bd
script_0071219b:
    MOV EDX,dword ptr [EBP + -0x24]
script_0071219e:
    MOV EAX,dword ptr [EBP + -0x14]
script_007121a1:
    CMP EAX,EDX
script_007121a3:
    JG script_0071211a
script_007121a9:
    MOV EDX,dword ptr [EBP + -0x74]
script_007121ac:
    TEST EDX,EDX
script_007121ae:
    JZ script_007122b3
script_007121b4:
    CMP dword ptr [EBP + -0x78],0x0
script_007121b8:
    JLE script_007122b3
script_007121be:
    LEA EAX,[EBP + -0x6c]
script_007121c1:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ESI,dword ptr [EDX]
    POP EDX
script_007121c7:
    XOR ECX,ECX
script_007121c9:
    MOV dword ptr [EBP + -0x58],EAX
script_007121cc:
    MOV dword ptr [EBP + -0x54],0x100
script_007121d3:
    MOV dword ptr [EBP + -0x50],EDX
script_007121d6:
    MOV EDX,dword ptr [EBP + -0x14]
script_007121d9:
    MOV dword ptr [EBP + -0x4c],EDX
script_007121dc:
    MOV dword ptr [EBP + -0x64],ECX
script_007121df:
    MOV dword ptr [EBP + -0x68],ECX
script_007121e2:
    MOV dword ptr [EBP + -0x6c],ECX
script_007121e5:
    MOV dword ptr [EBP + -0x60],ESI
script_007121e8:
    MOV dword ptr [EBP + -0x44],0x1
script_007121ef:
    MOV dword ptr [EBP + -0x4],0x8
script_007121f6:
    MOV ESI,dword ptr [EBP + -0x58]
script_007121f9:
    CMP dword ptr [ESI],0x0
script_007121fc:
    JLE script_00712207
script_007121fe:
    MOV dword ptr [ESI + 0x4],0x1
script_00712205:
    JMP script_00712239
script_00712207:
    MOV ECX,dword ptr [ESI + 0xc]
script_0071220a:
    MOV EAX,dword ptr [ECX]
script_0071220c:
    MOV dword ptr [EBP + -0x2c],ECX
script_0071220f:
    PUSH 0x1
script_00712211:
    PUSH dword ptr [ESI + 0x8]
script_00712214:
    CALL dword ptr [EAX + 0x20]
script_00712217:
    MOV EBX,EAX
script_00712219:
    MOV ECX,dword ptr [EBP + -0x2c]
script_0071221c:
    MOV EDX,dword ptr [ECX]
script_0071221e:
    PUSH EBX
script_0071221f:
    CALL dword ptr [EDX + 0x8]
script_00712222:
    TEST EBX,EBX
script_00712224:
    JZ script_007122aa
script_0071222a:
    MOV dword ptr [ESI + 0x4],0x1
script_00712231:
    SHR EAX,0x0
script_00712234:
    MOV dword ptr [ESI],EAX
script_00712236:
    MOV dword ptr [ESI + 0x8],EBX
script_00712239:
    MOV EAX,dword ptr [EBP + -0x58]
script_0071223c:
    MOV EDX,dword ptr [EAX + 0x8]
script_0071223f:
    LEA EBX,[EBP + -0x4c]
script_00712242:
    MOV byte ptr [EDX],0x0
script_00712245:
    MOV ECX,dword ptr [EBP + -0x58]
script_00712248:
    PUSH EBX
script_00712249:
    PUSH dword ptr [EBP + -0x50]
script_0071224c:
    PUSH dword ptr [EBP + -0x54]
script_0071224f:
    CALL scriptNative00795b54
script_00712254:
    MOV dword ptr [EBP + -0x4],0x9
script_0071225b:
    MOV EAX,dword ptr [EBP + -0x64]
script_0071225e:
    TEST EAX,EAX
script_00712260:
    JZ script_007122a3
script_00712262:
    CMP dword ptr [EBP + -0x68],0x0
script_00712266:
    JLE script_007122a3
script_00712268:
    PUSH EAX
script_00712269:
    MOV ECX,dword ptr [EBP + -0x1c]
script_0071226c:
    CALL scriptNative00713150
script_00712271:
    LEA EAX,[EBP + -0x6c]
script_00712274:
    MOV dword ptr [EBP + -0x48],EAX
script_00712277:
    MOV dword ptr [EBP + -0x4],0xa
script_0071227e:
    MOV dword ptr [EBP + -0x4],0x4
script_00712285:
    MOV EAX,dword ptr [EBP + -0x64]
script_00712288:
    TEST EAX,EAX
script_0071228a:
    JZ script_00712295
script_0071228c:
    MOV ECX,dword ptr [EBP + -0x60]
script_0071228f:
    MOV EDX,dword ptr [ECX]
script_00712291:
    PUSH EAX
script_00712292:
    CALL dword ptr [EDX + 0x24]
script_00712295:
    MOV EAX,dword ptr [EBP + -0x14]
script_00712298:
    ADD EAX,dword ptr [EBP + -0x18]
script_0071229b:
    MOV dword ptr [EBP + -0x14],EAX
script_0071229e:
    JMP script_00712190
script_007122a3:
    MOV EAX,offset scriptText009bc520
script_007122a8:
    JMP script_00712268
script_007122aa:
    MOV dword ptr [EBP + -0x44],0x0
script_007122b1:
    JMP script_00712254
script_007122b3:
    MOV EDX,offset scriptText009bc520
script_007122b8:
    JMP script_007121be
script_007122bd:
    MOV EDX,dword ptr [EBP + -0x24]
script_007122c0:
    MOV EAX,dword ptr [EBP + -0x14]
script_007122c3:
    CMP EAX,EDX
script_007122c5:
    JL script_0071211a
script_007122cb:
    JMP script_007121a9
script_007122d0:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007122d3:
    MOV EAX,dword ptr [ECX]
script_007122d5:
    CALL dword ptr [EAX + 0x70]
script_007122d8:
    CMP EAX,0x7
script_007122db:
    JZ script_007122ed
script_007122dd:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007122e0:
    MOV EAX,dword ptr [ECX]
script_007122e2:
    PUSH offset scriptText009f9ff8
script_007122e7:
    CALL dword ptr [EAX + 0x94]
script_007122ed:
    MOV EAX,dword ptr [EBP + -0x1c]
script_007122f0:
    MOV EDX,dword ptr [EAX + 0x7c]
script_007122f3:
    SUB EDX,dword ptr [EBP + -0x14]
script_007122f6:
    MOV dword ptr [EBP + -0x18],EDX
script_007122f9:
    JNZ script_0071230a
script_007122fb:
    MOV ECX,EAX
script_007122fd:
    MOV EAX,dword ptr [ECX]
script_007122ff:
    PUSH offset scriptText00a05080
script_00712304:
    CALL dword ptr [EAX + 0x94]
script_0071230a:
    MOV ECX,dword ptr [EBP + -0x1c]
script_0071230d:
    MOV EAX,dword ptr [ECX]
script_0071230f:
    CALL dword ptr [EAX + 0x70]
script_00712312:
    CMP EAX,0xb
script_00712315:
    JZ script_00712327
script_00712317:
    MOV ECX,dword ptr [EBP + -0x1c]
script_0071231a:
    MOV EAX,dword ptr [ECX]
script_0071231c:
    PUSH offset scriptText00a0509c
script_00712321:
    CALL dword ptr [EAX + 0x94]
script_00712327:
    MOV ECX,dword ptr [EBP + -0x1c]
script_0071232a:
    MOV EAX,dword ptr [ECX]
script_0071232c:
    CALL dword ptr [EAX + 0x70]
script_0071232f:
    CMP EAX,0x7
script_00712332:
    JZ script_00712344
script_00712334:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712337:
    MOV EAX,dword ptr [ECX]
script_00712339:
    PUSH offset scriptText009f9ff8
script_0071233e:
    CALL dword ptr [EAX + 0x94]
script_00712344:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712347:
    MOV EBX,dword ptr [EAX + 0x7c]
script_0071234a:
    MOV dword ptr [EBP + -0x24],EBX
script_0071234d:
    MOV EDX,dword ptr [EBP + -0x14]
script_00712350:
    NEG EDX
script_00712352:
    MOV ECX,dword ptr [EBP + -0x18]
script_00712355:
    IMUL EDX,ECX
script_00712358:
    IMUL ECX,EBX
script_0071235b:
    ADD EDX,ECX
script_0071235d:
    TEST EDX,EDX
script_0071235f:
    JGE script_00712190
script_00712365:
    MOV ECX,EAX
script_00712367:
    MOV EAX,dword ptr [ECX]
script_00712369:
    PUSH offset scriptText00a050a8
script_0071236e:
    CALL dword ptr [EAX + 0x94]
script_00712374:
    JMP script_00712190
script_00712379:
    MOV ECX,dword ptr [EBP + -0x1c]
script_0071237c:
    MOV EAX,dword ptr [ECX]
script_0071237e:
    CALL dword ptr [EAX + 0x70]
script_00712381:
    CMP EAX,0x7
script_00712384:
    JZ script_00712396
script_00712386:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712389:
    MOV EAX,dword ptr [ECX]
script_0071238b:
    PUSH offset scriptText009f9ff8
script_00712390:
    CALL dword ptr [EAX + 0x94]
script_00712396:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712399:
    MOV EDX,dword ptr [EAX + 0x7c]
script_0071239c:
    MOV dword ptr [EBP + -0x24],EDX
script_0071239f:
    MOV EDX,dword ptr [EBP + -0x74]
script_007123a2:
    TEST EDX,EDX
script_007123a4:
    JZ script_00712514
script_007123aa:
    CMP dword ptr [EBP + -0x78],0x0
script_007123ae:
    JLE script_00712514
script_007123b4:
    LEA EAX,[EBP - 0x9c]
script_007123ba:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ESI,dword ptr [EDX]
    POP EDX
script_007123c0:
    XOR ECX,ECX
script_007123c2:
    MOV dword ptr [EBP - 0xe0],EAX
script_007123c8:
    MOV dword ptr [EBP - 0xdc],0x100
script_007123d2:
    MOV dword ptr [EBP - 0xd8],EDX
script_007123d8:
    MOV EDX,dword ptr [EBP + -0x14]
script_007123db:
    MOV dword ptr [EBP - 0xd4],EDX
script_007123e1:
    MOV dword ptr [EBP - 0x94],ECX
script_007123e7:
    MOV dword ptr [EBP - 0x98],ECX
script_007123ed:
    MOV dword ptr [EBP - 0x9c],ECX
script_007123f3:
    MOV dword ptr [EBP - 0x90],ESI
script_007123f9:
    MOV dword ptr [EBP - 0xb0],0x1
script_00712403:
    MOV dword ptr [EBP + -0x4],0x5
script_0071240a:
    MOV ESI,dword ptr [EBP - 0xe0]
script_00712410:
    CMP dword ptr [ESI],0x0
script_00712413:
    JLE script_0071241e
script_00712415:
    MOV dword ptr [ESI + 0x4],0x1
script_0071241c:
    JMP script_00712450
script_0071241e:
    MOV ECX,dword ptr [ESI + 0xc]
script_00712421:
    MOV EAX,dword ptr [ECX]
script_00712423:
    MOV dword ptr [EBP + -0x2c],ECX
script_00712426:
    PUSH 0x1
script_00712428:
    PUSH dword ptr [ESI + 0x8]
script_0071242b:
    CALL dword ptr [EAX + 0x20]
script_0071242e:
    MOV EBX,EAX
script_00712430:
    MOV ECX,dword ptr [EBP + -0x2c]
script_00712433:
    MOV EDX,dword ptr [ECX]
script_00712435:
    PUSH EBX
script_00712436:
    CALL dword ptr [EDX + 0x8]
script_00712439:
    TEST EBX,EBX
script_0071243b:
    JZ script_00712505
script_00712441:
    MOV dword ptr [ESI + 0x4],0x1
script_00712448:
    SHR EAX,0x0
script_0071244b:
    MOV dword ptr [ESI],EAX
script_0071244d:
    MOV dword ptr [ESI + 0x8],EBX
script_00712450:
    MOV EAX,dword ptr [EBP - 0xe0]
script_00712456:
    MOV EDX,dword ptr [EAX + 0x8]
script_00712459:
    LEA EBX,[EBP - 0xd4]
script_0071245f:
    MOV byte ptr [EDX],0x0
script_00712462:
    MOV ECX,dword ptr [EBP - 0xe0]
script_00712468:
    PUSH EBX
script_00712469:
    PUSH dword ptr [EBP - 0xd8]
script_0071246f:
    PUSH dword ptr [EBP - 0xdc]
script_00712475:
    CALL scriptNative00795b54
script_0071247a:
    MOV dword ptr [EBP - 0xb4],0x1
script_00712484:
    MOV dword ptr [EBP + -0x4],0x6
script_0071248b:
    MOV EAX,dword ptr [EBP + -0x24]
script_0071248e:
    TEST EAX,EAX
script_00712490:
    JLE script_007124bb
script_00712492:
    MOV EAX,dword ptr [EBP - 0x94]
script_00712498:
    TEST EAX,EAX
script_0071249a:
    JZ script_007124fe
script_0071249c:
    CMP dword ptr [EBP - 0x98],0x0
script_007124a3:
    JLE script_007124fe
script_007124a5:
    PUSH EAX
script_007124a6:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007124a9:
    CALL scriptNative00713150
script_007124ae:
    MOV EAX,dword ptr [EBP + -0x24]
script_007124b1:
    ADD EAX,-0x1
script_007124b4:
    MOV dword ptr [EBP + -0x24],EAX
script_007124b7:
    TEST EAX,EAX
script_007124b9:
    JG script_00712492
script_007124bb:
    MOV dword ptr [EBP - 0xb4],0x0
script_007124c5:
    LEA EAX,[EBP - 0x9c]
script_007124cb:
    MOV dword ptr [EBP - 0xb8],EAX
script_007124d1:
    MOV dword ptr [EBP + -0x4],0x7
script_007124d8:
    MOV dword ptr [EBP + -0x4],0x6
script_007124df:
    MOV EAX,dword ptr [EBP - 0x94]
script_007124e5:
    TEST EAX,EAX
script_007124e7:
    JZ script_0071211a
script_007124ed:
    MOV ECX,dword ptr [EBP - 0x90]
script_007124f3:
    MOV EDX,dword ptr [ECX]
script_007124f5:
    PUSH EAX
script_007124f6:
    CALL dword ptr [EDX + 0x24]
script_007124f9:
    JMP script_0071211a
script_007124fe:
    MOV EAX,offset scriptText009bc520
script_00712503:
    JMP script_007124a5
script_00712505:
    MOV dword ptr [EBP - 0xb0],0x0
script_0071250f:
    JMP script_0071247a
script_00712514:
    MOV EDX,offset scriptText009bc520
script_00712519:
    JMP script_007123b4
script_0071251e:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712521:
    MOV EAX,dword ptr [ECX]
script_00712523:
    CALL dword ptr [EAX + 0x70]
script_00712526:
    CMP EAX,0x7
script_00712529:
    JZ script_0071253b
script_0071252b:
    MOV ECX,dword ptr [EBP + -0x1c]
script_0071252e:
    MOV EAX,dword ptr [ECX]
script_00712530:
    PUSH offset scriptText009f9ff8
script_00712535:
    CALL dword ptr [EAX + 0x94]
script_0071253b:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071253e:
    MOV EDX,dword ptr [EAX + 0x7c]
script_00712541:
    MOV dword ptr [EBP + -0x24],EDX
script_00712544:
    MOV ECX,dword ptr [EBP + -0x14]
script_00712547:
    CMP EDX,ECX
script_00712549:
    JGE script_00712190
script_0071254f:
    MOV EAX,0xffffffff
script_00712554:
    MOV dword ptr [EBP + -0x18],EAX
script_00712557:
    JMP script_00712190
script_0071255c:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071255f:
    MOV byte ptr [EAX + 0xa1],0x0
script_00712566:
    LEA EDX,[EBP + -0x7c]
script_00712569:
    MOV dword ptr [EBP - 0xe8],EDX
script_0071256f:
    MOV dword ptr [EBP + -0x4],0xb
script_00712576:
    MOV dword ptr [EBP + -0x4],0x0
script_0071257d:
    MOV EAX,dword ptr [EBP + -0x74]
script_00712580:
    TEST EAX,EAX
script_00712582:
    JZ script_00711ca3
script_00712588:
    MOV ECX,dword ptr [EBP + -0x70]
script_0071258b:
    MOV EDX,dword ptr [ECX]
script_0071258d:
    PUSH EAX
script_0071258e:
    CALL dword ptr [EDX + 0x24]
script_00712591:
    JMP script_00711ca3
script_00712596:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712599:
    MOV EAX,dword ptr [ECX]
script_0071259b:
    CALL dword ptr [EAX + 0x70]
script_0071259e:
    MOV EAX,dword ptr [EBP + -0x1c]
script_007125a1:
    MOV EAX,dword ptr [EAX + 0x78]
script_007125a4:
    CMP EAX,0x33
script_007125a7:
    JZ script_007130d2
script_007125ad:
    CMP EAX,0x3b
script_007125b0:
    JZ script_00712fc9
script_007125b6:
    CMP EAX,0x3c
script_007125b9:
    JZ script_00712f88
script_007125bf:
    CMP EAX,0x3a
script_007125c2:
    JZ script_00712b0e
script_007125c8:
    CMP EAX,0x34
script_007125cb:
    JNZ script_00712622
script_007125cd:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007125d0:
    MOV EAX,dword ptr [ECX]
script_007125d2:
    CALL dword ptr [EAX + 0x70]
script_007125d5:
    MOV EAX,dword ptr [EBP + -0x1c]
script_007125d8:
    MOV EBX,dword ptr [EAX + 0x78]
script_007125db:
    CMP EBX,0x3
script_007125de:
    JZ script_0071292e
script_007125e4:
    TEST EBX,EBX
script_007125e6:
    JZ script_0071292e
script_007125ec:
    CMP EBX,0x35
script_007125ef:
    JZ script_00712698
script_007125f5:
    CMP EBX,0x36
script_007125f8:
    JZ script_00712698
script_007125fe:
    CMP EBX,0x37
script_00712601:
    JZ script_0071267f
script_00712603:
    CMP EBX,0x38
script_00712606:
    JZ script_00712666
script_00712608:
    CMP EBX,0x39
script_0071260b:
    JZ script_0071293a
script_00712611:
    MOV ECX,EAX
script_00712613:
    MOV EAX,dword ptr [ECX]
script_00712615:
    PUSH offset scriptText00a05018
script_0071261a:
    CALL dword ptr [EAX + 0x94]
script_00712620:
    JMP script_007125cd
script_00712622:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712625:
    MOV EAX,dword ptr [ECX]
script_00712627:
    PUSH offset scriptText00a05034
script_0071262c:
    CALL dword ptr [EAX + 0x94]
script_00712632:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712635:
    MOV EAX,dword ptr [ECX]
script_00712637:
    CALL dword ptr [EAX + 0x70]
script_0071263a:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071263d:
    MOV EAX,dword ptr [EAX + 0x78]
script_00712640:
    CMP EAX,0x3
script_00712643:
    JZ script_00711ca3
script_00712649:
    TEST EAX,EAX
script_0071264b:
    JZ script_00711ca3
script_00712651:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712654:
    MOV EAX,dword ptr [ECX]
script_00712656:
    PUSH offset scriptText00a05048
script_0071265b:
    CALL dword ptr [EAX + 0x94]
script_00712661:
    JMP script_00711ca3
script_00712666:
    MOV EAX,0x3
script_0071266b:
    MOV EDX,dword ptr [EBP + -0x1c]
script_0071266e:
    MOV dword ptr [EDX + 0x134],EAX
script_00712674:
    MOV dword ptr [EDX + 0x130],EAX
script_0071267a:
    JMP script_007125cd
script_0071267f:
    MOV EAX,0x1
script_00712684:
    MOV EDX,dword ptr [EBP + -0x1c]
script_00712687:
    MOV dword ptr [EDX + 0x134],EAX
script_0071268d:
    MOV dword ptr [EDX + 0x130],EAX
script_00712693:
    JMP script_007125cd
script_00712698:
    MOV ECX,EAX
script_0071269a:
    MOV EAX,dword ptr [ECX]
script_0071269c:
    CALL dword ptr [EAX + 0x70]
script_0071269f:
    CMP EAX,0x31
script_007126a2:
    JZ script_007126b4
script_007126a4:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007126a7:
    MOV EAX,dword ptr [ECX]
script_007126a9:
    PUSH offset scriptText00a04ff4
script_007126ae:
    CALL dword ptr [EAX + 0x94]
script_007126b4:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007126b7:
    MOV EAX,dword ptr [ECX]
script_007126b9:
    CALL dword ptr [EAX + 0x70]
script_007126bc:
    MOV EAX,dword ptr [EBP + -0x1c]
script_007126bf:
    MOV EAX,dword ptr [EAX + 0x78]
script_007126c2:
    CMP EAX,0x37
script_007126c5:
    JZ script_00712905
script_007126cb:
    CMP EAX,0x38
script_007126ce:
    JZ script_007128dc
script_007126d4:
    CMP EAX,0x39
script_007126d7:
    JNZ script_007128b5
script_007126dd:
    CMP EBX,0x35
script_007126e0:
    JZ script_007128ca
script_007126e6:
    MOV EAX,dword ptr [EBP + -0x1c]
script_007126e9:
    MOV dword ptr [EAX + 0x134],0x4
script_007126f3:
    MOV ECX,EAX
script_007126f5:
    MOV EAX,dword ptr [ECX]
script_007126f7:
    CALL dword ptr [EAX + 0x70]
script_007126fa:
    CMP EAX,0x7
script_007126fd:
    JZ script_0071270f
script_007126ff:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712702:
    MOV EAX,dword ptr [ECX]
script_00712704:
    PUSH offset scriptText009f9ff8
script_00712709:
    CALL dword ptr [EAX + 0x94]
script_0071270f:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712712:
    MOV EAX,dword ptr [EAX + 0x7c]
script_00712715:
    TEST EAX,EAX
script_00712717:
    JL script_00712720
script_00712719:
    CMP EAX,0xff
script_0071271e:
    JLE script_00712736
script_00712720:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712723:
    MOV EAX,dword ptr [ECX]
script_00712725:
    PUSH offset scriptText00a04d14
script_0071272a:
    CALL dword ptr [EAX + 0x94]
script_00712730:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712733:
    MOV EAX,dword ptr [EAX + 0x7c]
script_00712736:
    MOV EDX,dword ptr [EBP + -0x28]
script_00712739:
    AND EDX,0xffff
script_0071273f:
    SHL EAX,0x10
script_00712742:
    AND EAX,0xff0000
script_00712747:
    OR EDX,EAX
script_00712749:
    MOV ECX,dword ptr [EBP + -0x1c]
script_0071274c:
    MOV dword ptr [EBP + -0x28],EDX
script_0071274f:
    MOV EAX,dword ptr [ECX]
script_00712751:
    CALL dword ptr [EAX + 0x70]
script_00712754:
    CMP EAX,0x2e
script_00712757:
    JZ script_00712769
script_00712759:
    MOV ECX,dword ptr [EBP + -0x1c]
script_0071275c:
    MOV EAX,dword ptr [ECX]
script_0071275e:
    PUSH offset scriptText00a04d34
script_00712763:
    CALL dword ptr [EAX + 0x94]
script_00712769:
    MOV ECX,dword ptr [EBP + -0x1c]
script_0071276c:
    MOV EAX,dword ptr [ECX]
script_0071276e:
    CALL dword ptr [EAX + 0x70]
script_00712771:
    CMP EAX,0x7
script_00712774:
    JZ script_00712786
script_00712776:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712779:
    MOV EAX,dword ptr [ECX]
script_0071277b:
    PUSH offset scriptText009f9ff8
script_00712780:
    CALL dword ptr [EAX + 0x94]
script_00712786:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712789:
    MOV EAX,dword ptr [EAX + 0x7c]
script_0071278c:
    TEST EAX,EAX
script_0071278e:
    JL script_00712797
script_00712790:
    CMP EAX,0xff
script_00712795:
    JLE script_007127ad
script_00712797:
    MOV ECX,dword ptr [EBP + -0x1c]
script_0071279a:
    MOV EAX,dword ptr [ECX]
script_0071279c:
    PUSH offset scriptText00a04d14
script_007127a1:
    CALL dword ptr [EAX + 0x94]
script_007127a7:
    MOV EAX,dword ptr [EBP + -0x1c]
script_007127aa:
    MOV EAX,dword ptr [EAX + 0x7c]
script_007127ad:
    MOV EDX,dword ptr [EBP + -0x28]
script_007127b0:
    AND EDX,0xff00ff
script_007127b6:
    SHL EAX,0x8
script_007127b9:
    AND EAX,0xff00
script_007127be:
    OR EDX,EAX
script_007127c0:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007127c3:
    MOV dword ptr [EBP + -0x28],EDX
script_007127c6:
    MOV EAX,dword ptr [ECX]
script_007127c8:
    CALL dword ptr [EAX + 0x70]
script_007127cb:
    CMP EAX,0x2e
script_007127ce:
    JZ script_007127e0
script_007127d0:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007127d3:
    MOV EAX,dword ptr [ECX]
script_007127d5:
    PUSH offset scriptText00a04d34
script_007127da:
    CALL dword ptr [EAX + 0x94]
script_007127e0:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007127e3:
    MOV EAX,dword ptr [ECX]
script_007127e5:
    CALL dword ptr [EAX + 0x70]
script_007127e8:
    CMP EAX,0x7
script_007127eb:
    JZ script_007127fd
script_007127ed:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007127f0:
    MOV EAX,dword ptr [ECX]
script_007127f2:
    PUSH offset scriptText009f9ff8
script_007127f7:
    CALL dword ptr [EAX + 0x94]
script_007127fd:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712800:
    MOV EAX,dword ptr [EAX + 0x7c]
script_00712803:
    TEST EAX,EAX
script_00712805:
    JL script_0071280e
script_00712807:
    CMP EAX,0xff
script_0071280c:
    JLE script_00712824
script_0071280e:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712811:
    MOV EAX,dword ptr [ECX]
script_00712813:
    PUSH offset scriptText00a04d14
script_00712818:
    CALL dword ptr [EAX + 0x94]
script_0071281e:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712821:
    MOV EAX,dword ptr [EAX + 0x7c]
script_00712824:
    MOV EDX,dword ptr [EBP + -0x28]
script_00712827:
    AND EDX,0xffff00
script_0071282d:
    MOVZX EAX,AL
script_00712830:
    OR EDX,EAX
script_00712832:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712835:
    MOV EBX,dword ptr [ECX]
script_00712837:
    MOV dword ptr [EBP + -0x28],EDX
script_0071283a:
    CALL dword ptr [EBX + 0x70]
script_0071283d:
    CMP EAX,0x2e
script_00712840:
    JZ script_00712852
script_00712842:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712845:
    MOV EAX,dword ptr [ECX]
script_00712847:
    PUSH offset scriptText00a04d34
script_0071284c:
    CALL dword ptr [EAX + 0x94]
script_00712852:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712855:
    MOV EAX,dword ptr [ECX]
script_00712857:
    CALL dword ptr [EAX + 0x70]
script_0071285a:
    CMP EAX,0x7
script_0071285d:
    JZ script_0071286f
script_0071285f:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712862:
    MOV EAX,dword ptr [ECX]
script_00712864:
    PUSH offset scriptText009f9ff8
script_00712869:
    CALL dword ptr [EAX + 0x94]
script_0071286f:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712872:
    MOV EAX,dword ptr [EAX + 0x7c]
script_00712875:
    TEST EAX,EAX
script_00712877:
    JL script_00712880
script_00712879:
    CMP EAX,0xff
script_0071287e:
    JLE script_00712896
script_00712880:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712883:
    MOV EAX,dword ptr [ECX]
script_00712885:
    PUSH offset scriptText00a04d14
script_0071288a:
    CALL dword ptr [EAX + 0x94]
script_00712890:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712893:
    MOV EAX,dword ptr [EAX + 0x7c]
script_00712896:
    MOV EDX,dword ptr [EBP + -0x28]
script_00712899:
    AND EDX,0xffffff
script_0071289f:
    SHL EAX,0x18
script_007128a2:
    OR EDX,EAX
script_007128a4:
    MOV EAX,dword ptr [EBP + -0x1c]
script_007128a7:
    MOV dword ptr [EBP + -0x28],EDX
script_007128aa:
    MOV dword ptr [EAX + 0x138],EDX
script_007128b0:
    JMP script_007125cd
script_007128b5:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007128b8:
    MOV EAX,dword ptr [ECX]
script_007128ba:
    PUSH offset scriptText00a05000
script_007128bf:
    CALL dword ptr [EAX + 0x94]
script_007128c5:
    JMP script_007125cd
script_007128ca:
    MOV EAX,dword ptr [EBP + -0x1c]
script_007128cd:
    MOV dword ptr [EAX + 0x130],0x4
script_007128d7:
    JMP script_007126f3
script_007128dc:
    CMP EBX,0x35
script_007128df:
    JZ script_007128f3
script_007128e1:
    MOV EAX,dword ptr [EBP + -0x1c]
script_007128e4:
    MOV dword ptr [EAX + 0x134],0x3
script_007128ee:
    JMP script_007125cd
script_007128f3:
    MOV EAX,dword ptr [EBP + -0x1c]
script_007128f6:
    MOV dword ptr [EAX + 0x130],0x3
script_00712900:
    JMP script_007125cd
script_00712905:
    CMP EBX,0x35
script_00712908:
    JZ script_0071291c
script_0071290a:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071290d:
    MOV dword ptr [EAX + 0x134],0x1
script_00712917:
    JMP script_007125cd
script_0071291c:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071291f:
    MOV dword ptr [EAX + 0x130],0x1
script_00712929:
    JMP script_007125cd
script_0071292e:
    MOV ECX,EAX
script_00712930:
    MOV EAX,dword ptr [ECX]
script_00712932:
    CALL dword ptr [EAX + 0x74]
script_00712935:
    JMP script_00712632
script_0071293a:
    MOV EAX,0x4
script_0071293f:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712942:
    MOV dword ptr [ECX + 0x134],EAX
script_00712948:
    MOV dword ptr [ECX + 0x130],EAX
script_0071294e:
    MOV EDX,dword ptr [ECX]
script_00712950:
    CALL dword ptr [EDX + 0x70]
script_00712953:
    CMP EAX,0x7
script_00712956:
    JZ script_00712968
script_00712958:
    MOV ECX,dword ptr [EBP + -0x1c]
script_0071295b:
    MOV EAX,dword ptr [ECX]
script_0071295d:
    PUSH offset scriptText009f9ff8
script_00712962:
    CALL dword ptr [EAX + 0x94]
script_00712968:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071296b:
    MOV EAX,dword ptr [EAX + 0x7c]
script_0071296e:
    TEST EAX,EAX
script_00712970:
    JL script_00712979
script_00712972:
    CMP EAX,0xff
script_00712977:
    JLE script_0071298f
script_00712979:
    MOV ECX,dword ptr [EBP + -0x1c]
script_0071297c:
    MOV EAX,dword ptr [ECX]
script_0071297e:
    PUSH offset scriptText00a04d14
script_00712983:
    CALL dword ptr [EAX + 0x94]
script_00712989:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071298c:
    MOV EAX,dword ptr [EAX + 0x7c]
script_0071298f:
    MOV EDX,dword ptr [EBP + -0x20]
script_00712992:
    AND EDX,0xffff
script_00712998:
    SHL EAX,0x10
script_0071299b:
    AND EAX,0xff0000
script_007129a0:
    OR EDX,EAX
script_007129a2:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007129a5:
    MOV dword ptr [EBP + -0x20],EDX
script_007129a8:
    MOV EAX,dword ptr [ECX]
script_007129aa:
    CALL dword ptr [EAX + 0x70]
script_007129ad:
    CMP EAX,0x2e
script_007129b0:
    JZ script_007129c2
script_007129b2:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007129b5:
    MOV EAX,dword ptr [ECX]
script_007129b7:
    PUSH offset scriptText00a04d34
script_007129bc:
    CALL dword ptr [EAX + 0x94]
script_007129c2:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007129c5:
    MOV EAX,dword ptr [ECX]
script_007129c7:
    CALL dword ptr [EAX + 0x70]
script_007129ca:
    CMP EAX,0x7
script_007129cd:
    JZ script_007129df
script_007129cf:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007129d2:
    MOV EAX,dword ptr [ECX]
script_007129d4:
    PUSH offset scriptText009f9ff8
script_007129d9:
    CALL dword ptr [EAX + 0x94]
script_007129df:
    MOV EAX,dword ptr [EBP + -0x1c]
script_007129e2:
    MOV EAX,dword ptr [EAX + 0x7c]
script_007129e5:
    TEST EAX,EAX
script_007129e7:
    JL script_007129f0
script_007129e9:
    CMP EAX,0xff
script_007129ee:
    JLE script_00712a06
script_007129f0:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007129f3:
    MOV EAX,dword ptr [ECX]
script_007129f5:
    PUSH offset scriptText00a04d14
script_007129fa:
    CALL dword ptr [EAX + 0x94]
script_00712a00:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712a03:
    MOV EAX,dword ptr [EAX + 0x7c]
script_00712a06:
    MOV EDX,dword ptr [EBP + -0x20]
script_00712a09:
    AND EDX,0xff00ff
script_00712a0f:
    SHL EAX,0x8
script_00712a12:
    AND EAX,0xff00
script_00712a17:
    OR EDX,EAX
script_00712a19:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712a1c:
    MOV dword ptr [EBP + -0x20],EDX
script_00712a1f:
    MOV EAX,dword ptr [ECX]
script_00712a21:
    CALL dword ptr [EAX + 0x70]
script_00712a24:
    CMP EAX,0x2e
script_00712a27:
    JZ script_00712a39
script_00712a29:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712a2c:
    MOV EAX,dword ptr [ECX]
script_00712a2e:
    PUSH offset scriptText00a04d34
script_00712a33:
    CALL dword ptr [EAX + 0x94]
script_00712a39:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712a3c:
    MOV EAX,dword ptr [ECX]
script_00712a3e:
    CALL dword ptr [EAX + 0x70]
script_00712a41:
    CMP EAX,0x7
script_00712a44:
    JZ script_00712a56
script_00712a46:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712a49:
    MOV EAX,dword ptr [ECX]
script_00712a4b:
    PUSH offset scriptText009f9ff8
script_00712a50:
    CALL dword ptr [EAX + 0x94]
script_00712a56:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712a59:
    MOV EAX,dword ptr [EAX + 0x7c]
script_00712a5c:
    TEST EAX,EAX
script_00712a5e:
    JL script_00712a67
script_00712a60:
    CMP EAX,0xff
script_00712a65:
    JLE script_00712a7d
script_00712a67:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712a6a:
    MOV EAX,dword ptr [ECX]
script_00712a6c:
    PUSH offset scriptText00a04d14
script_00712a71:
    CALL dword ptr [EAX + 0x94]
script_00712a77:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712a7a:
    MOV EAX,dword ptr [EAX + 0x7c]
script_00712a7d:
    MOV EDX,dword ptr [EBP + -0x20]
script_00712a80:
    AND EDX,0xffff00
script_00712a86:
    MOVZX EAX,AL
script_00712a89:
    OR EDX,EAX
script_00712a8b:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712a8e:
    MOV EBX,dword ptr [ECX]
script_00712a90:
    MOV dword ptr [EBP + -0x20],EDX
script_00712a93:
    CALL dword ptr [EBX + 0x70]
script_00712a96:
    CMP EAX,0x2e
script_00712a99:
    JZ script_00712aab
script_00712a9b:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712a9e:
    MOV EAX,dword ptr [ECX]
script_00712aa0:
    PUSH offset scriptText00a04d34
script_00712aa5:
    CALL dword ptr [EAX + 0x94]
script_00712aab:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712aae:
    MOV EAX,dword ptr [ECX]
script_00712ab0:
    CALL dword ptr [EAX + 0x70]
script_00712ab3:
    CMP EAX,0x7
script_00712ab6:
    JZ script_00712ac8
script_00712ab8:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712abb:
    MOV EAX,dword ptr [ECX]
script_00712abd:
    PUSH offset scriptText009f9ff8
script_00712ac2:
    CALL dword ptr [EAX + 0x94]
script_00712ac8:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712acb:
    MOV EAX,dword ptr [EAX + 0x7c]
script_00712ace:
    TEST EAX,EAX
script_00712ad0:
    JL script_00712ad9
script_00712ad2:
    CMP EAX,0xff
script_00712ad7:
    JLE script_00712aef
script_00712ad9:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712adc:
    MOV EAX,dword ptr [ECX]
script_00712ade:
    PUSH offset scriptText00a04d14
script_00712ae3:
    CALL dword ptr [EAX + 0x94]
script_00712ae9:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712aec:
    MOV EAX,dword ptr [EAX + 0x7c]
script_00712aef:
    MOV EDX,dword ptr [EBP + -0x20]
script_00712af2:
    AND EDX,0xffffff
script_00712af8:
    SHL EAX,0x18
script_00712afb:
    OR EDX,EAX
script_00712afd:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712b00:
    MOV dword ptr [EBP + -0x20],EDX
script_00712b03:
    MOV dword ptr [EAX + 0x138],EDX
script_00712b09:
    JMP script_007125cd
script_00712b0e:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712b11:
    MOV EAX,dword ptr [ECX]
script_00712b13:
    CALL dword ptr [EAX + 0x70]
script_00712b16:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712b19:
    MOV EAX,dword ptr [EAX + 0x78]
script_00712b1c:
    CMP EAX,0x23
script_00712b1f:
    JZ script_00712b41
script_00712b21:
    CMP EAX,0x16
script_00712b24:
    JZ script_00712b41
script_00712b26:
    CMP EAX,0x7
script_00712b29:
    JZ script_00712b41
script_00712b2b:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712b2e:
    MOV EAX,dword ptr [ECX]
script_00712b30:
    PUSH offset scriptText00a04fac
script_00712b35:
    CALL dword ptr [EAX + 0x94]
script_00712b3b:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712b3e:
    MOV EAX,dword ptr [EAX + 0x78]
script_00712b41:
    CMP EAX,0x16
script_00712b44:
    JZ script_00712f2e
script_00712b4a:
    CMP EAX,0x7
script_00712b4d:
    JZ script_00712f11
script_00712b53:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712b56:
    MOV EAX,dword ptr [ECX]
script_00712b58:
    CALL dword ptr [EAX + 0x70]
script_00712b5b:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712b5e:
    MOV EAX,dword ptr [EAX + 0x78]
script_00712b61:
    CMP EAX,0x3
script_00712b64:
    JZ script_00712b53
script_00712b66:
    CMP EAX,0x24
script_00712b69:
    JZ script_00712632
script_00712b6f:
    CMP EAX,0x8
script_00712b72:
    JZ script_00712b89
script_00712b74:
    CMP EAX,0x5
script_00712b77:
    JZ script_00712b89
script_00712b79:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712b7c:
    MOV EAX,dword ptr [ECX]
script_00712b7e:
    PUSH offset scriptText00a04fcc
script_00712b83:
    CALL dword ptr [EAX + 0x94]
script_00712b89:
    XOR EAX,EAX
script_00712b8b:
    MOV dword ptr [EBP + -0x24],EAX
script_00712b8e:
    MOV EDX,dword ptr [EBP + -0x1c]
script_00712b91:
    MOV EDX,dword ptr [EDX + 0x70]
script_00712b94:
    TEST EDX,EDX
script_00712b96:
    JZ script_00712f07
script_00712b9c:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712b9f:
    CMP dword ptr [EAX + 0x6c],0x0
script_00712ba3:
    JLE script_00712f07
script_00712ba9:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009a11f0]
    MOV EAX,[EDX]
    POP EDX
script_00712bae:
    TEST EAX,EAX
script_00712bb0:
    JZ script_00712efd
script_00712bb6:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009a11ec]
    CMP dword ptr [EDX],0x0
    POP EDX
script_00712bbd:
    JLE script_00712efd
script_00712bc3:
    PUSH EAX
script_00712bc4:
    PUSH EDX
script_00712bc5:
    CALL scriptCompareInsensitive
script_00712bca:
    ADD ESP,0x8
script_00712bcd:
    TEST EAX,EAX
script_00712bcf:
    JNZ script_00712bd9
script_00712bd1:
    MOV EAX,0x1
script_00712bd6:
    MOV dword ptr [EBP + -0x24],EAX
script_00712bd9:
    MOV EDX,dword ptr [EBP + -0x1c]
script_00712bdc:
    MOV ESI,dword ptr [EDX + 0x74]
script_00712bdf:
    XOR EAX,EAX
script_00712be1:
    MOV dword ptr [EBP - 0xc4],ESI
script_00712be7:
    MOV dword ptr [EBP - 0xcc],EAX
script_00712bed:
    MOV dword ptr [EBP - 0xd0],EAX
script_00712bf3:
    MOV EAX,dword ptr [EDX + 0x6c]
script_00712bf6:
    TEST EAX,EAX
script_00712bf8:
    JNZ script_00712c0a
script_00712bfa:
    XOR EBX,EBX
script_00712bfc:
    XOR EAX,EAX
script_00712bfe:
    MOV dword ptr [EBP - 0xc8],0x0
script_00712c08:
    JMP script_00712c2a
script_00712c0a:
    MOV EDX,dword ptr [ESI]
script_00712c0c:
    MOV ECX,ESI
script_00712c0e:
    PUSH EAX
script_00712c0f:
    CALL dword ptr [EDX + 0x10]
script_00712c12:
    MOV EBX,EAX
script_00712c14:
    MOV EDX,dword ptr [ESI]
script_00712c16:
    MOV ECX,ESI
script_00712c18:
    PUSH EBX
script_00712c19:
    CALL dword ptr [EDX + 0x8]
script_00712c1c:
    MOV dword ptr [EBP - 0xc8],EBX
script_00712c22:
    TEST EBX,EBX
script_00712c24:
    JZ script_00712c4c
script_00712c2a:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712c2d:
    MOV EDX,dword ptr [ECX + 0x6c]
script_00712c30:
    SHR EAX,0x0
script_00712c33:
    MOV dword ptr [EBP - 0xcc],EDX
script_00712c39:
    MOV dword ptr [EBP - 0xd0],EAX
script_00712c3f:
    PUSH EDX
script_00712c40:
    PUSH dword ptr [ECX + 0x70]
script_00712c43:
    PUSH EBX
script_00712c44:
    CALL scriptCopyBytes
script_00712c49:
    ADD ESP,0xc
script_00712c4c:
    MOV dword ptr [EBP + -0x4],0xc
script_00712c53:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712c56:
    MOV EAX,dword ptr [ECX]
script_00712c58:
    CALL dword ptr [EAX + 0x70]
script_00712c5b:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712c5e:
    MOV EAX,dword ptr [EAX + 0x78]
script_00712c61:
    CMP EAX,0x3
script_00712c64:
    JZ script_00712c53
script_00712c66:
    CMP EAX,0x8
script_00712c69:
    JZ script_00712c70
script_00712c6b:
    CMP EAX,0x5
script_00712c6e:
    JNZ script_00712cba
script_00712c70:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712c73:
    MOV EDX,dword ptr [EAX + 0x70]
script_00712c76:
    TEST EDX,EDX
script_00712c78:
    JZ script_00712d2c
script_00712c7e:
    CMP dword ptr [EAX + 0x6c],0x0
script_00712c82:
    JLE script_00712d2c
script_00712c88:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009a11f0]
    MOV EAX,[EDX]
    POP EDX
script_00712c8d:
    TEST EAX,EAX
script_00712c8f:
    JZ script_00712d22
script_00712c95:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009a11ec]
    CMP dword ptr [EDX],0x0
    POP EDX
script_00712c9c:
    JLE script_00712d22
script_00712ca2:
    PUSH EAX
script_00712ca3:
    PUSH EDX
script_00712ca4:
    CALL scriptCompareInsensitive
script_00712ca9:
    ADD ESP,0x8
script_00712cac:
    TEST EAX,EAX
script_00712cae:
    JNZ script_00712c53
script_00712cb0:
    MOV EAX,0x1
script_00712cb5:
    MOV dword ptr [EBP + -0x24],EAX
script_00712cb8:
    JMP script_00712c53
script_00712cba:
    CMP EAX,0x24
script_00712cbd:
    JZ script_00712ce9
script_00712cbf:
    CMP EAX,0x16
script_00712cc2:
    JZ script_00712cc9
script_00712cc4:
    CMP EAX,0x7
script_00712cc7:
    JNZ script_00712cd9
script_00712cc9:
    CMP EAX,0x16
script_00712ccc:
    JZ script_00712e8e
script_00712cd2:
    CMP EAX,0x7
script_00712cd5:
    JZ script_00712d36
script_00712cd7:
    JMP script_00712ce9
script_00712cd9:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712cdc:
    MOV EAX,dword ptr [ECX]
script_00712cde:
    PUSH offset scriptText00a04fdc
script_00712ce3:
    CALL dword ptr [EAX + 0x94]
script_00712ce9:
    LEA EAX,[EBP - 0xd0]
script_00712cef:
    MOV dword ptr [EBP - 0xc0],EAX
script_00712cf5:
    MOV dword ptr [EBP + -0x4],0xd
script_00712cfc:
    MOV dword ptr [EBP + -0x4],0x0
script_00712d03:
    MOV EAX,dword ptr [EBP - 0xc8]
script_00712d09:
    TEST EAX,EAX
script_00712d0b:
    JZ script_00712b53
script_00712d11:
    MOV ECX,dword ptr [EBP - 0xc4]
script_00712d17:
    MOV EDX,dword ptr [ECX]
script_00712d19:
    PUSH EAX
script_00712d1a:
    CALL dword ptr [EDX + 0x24]
script_00712d1d:
    JMP script_00712b53
script_00712d22:
    MOV EAX,offset scriptText009bc520
script_00712d27:
    JMP script_00712ca2
script_00712d2c:
    MOV EDX,offset scriptText009bc520
script_00712d31:
    JMP script_00712c88
script_00712d36:
    MOV EAX,dword ptr [EBP - 0xc8]
script_00712d3c:
    TEST EAX,EAX
script_00712d3e:
    JZ script_00712e84
script_00712d44:
    CMP dword ptr [EBP - 0xcc],0x0
script_00712d4b:
    JLE script_00712e84
script_00712d51:
    PUSH offset scriptText009bf198
script_00712d56:
    PUSH EAX
script_00712d57:
    CALL scriptCompareInsensitive
script_00712d5c:
    ADD ESP,0x8
script_00712d5f:
    TEST EAX,EAX
script_00712d61:
    JNZ script_00712d90
script_00712d63:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712d66:
    MOV EDX,dword ptr [EAX + 0x70]
script_00712d69:
    TEST EDX,EDX
script_00712d6b:
    JZ script_00712e58
script_00712d71:
    CMP dword ptr [EAX + 0x6c],0x0
script_00712d75:
    JLE script_00712e58
script_00712d7b:
    PUSH EDX
script_00712d7c:
    CALL scriptLength
script_00712d81:
    POP ECX
script_00712d82:
    MOV ECX,dword ptr [EBP + 0xc]
script_00712d85:
    MOV EDX,dword ptr [ECX]
script_00712d87:
    PUSH EAX
script_00712d88:
    CALL dword ptr [EDX + 0x10]
script_00712d8b:
    JMP script_00712e30
script_00712d90:
    MOV EAX,dword ptr [EBP - 0xc8]
script_00712d96:
    TEST EAX,EAX
script_00712d98:
    JZ script_00712e7a
script_00712d9e:
    CMP dword ptr [EBP - 0xcc],0x0
script_00712da5:
    JLE script_00712e7a
script_00712dab:
    PUSH offset scriptText009fead0
script_00712db0:
    PUSH EAX
script_00712db1:
    CALL scriptCompareInsensitive
script_00712db6:
    ADD ESP,0x8
script_00712db9:
    TEST EAX,EAX
script_00712dbb:
    JNZ script_00712de7
script_00712dbd:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712dc0:
    MOV EDX,dword ptr [EAX + 0x70]
script_00712dc3:
    TEST EDX,EDX
script_00712dc5:
    JZ script_00712e62
script_00712dcb:
    CMP dword ptr [EAX + 0x6c],0x0
script_00712dcf:
    JLE script_00712e62
script_00712dd5:
    PUSH EDX
script_00712dd6:
    CALL scriptLength
script_00712ddb:
    POP ECX
script_00712ddc:
    MOV ECX,dword ptr [EBP + 0xc]
script_00712ddf:
    MOV EDX,dword ptr [ECX]
script_00712de1:
    PUSH EAX
script_00712de2:
    CALL dword ptr [EDX + 0xc]
script_00712de5:
    JMP script_00712e30
script_00712de7:
    MOV EAX,dword ptr [EBP - 0xc8]
script_00712ded:
    TEST EAX,EAX
script_00712def:
    JZ script_00712e73
script_00712df5:
    CMP dword ptr [EBP - 0xcc],0x0
script_00712dfc:
    JLE script_00712e73
script_00712dfe:
    PUSH offset scriptText009fead8
script_00712e03:
    PUSH EAX
script_00712e04:
    CALL scriptCompareInsensitive
script_00712e09:
    ADD ESP,0x8
script_00712e0c:
    TEST EAX,EAX
script_00712e0e:
    JNZ script_00712e30
script_00712e10:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712e13:
    MOV EDX,dword ptr [EAX + 0x70]
script_00712e16:
    TEST EDX,EDX
script_00712e18:
    JZ script_00712e6c
script_00712e1a:
    CMP dword ptr [EAX + 0x6c],0x0
script_00712e1e:
    JLE script_00712e6c
script_00712e20:
    PUSH EDX
script_00712e21:
    CALL scriptLength
script_00712e26:
    POP ECX
script_00712e27:
    MOV ECX,dword ptr [EBP + 0xc]
script_00712e2a:
    MOV EDX,dword ptr [ECX]
script_00712e2c:
    PUSH EAX
script_00712e2d:
    CALL dword ptr [EDX + 0x8]
script_00712e30:
    MOV EAX,dword ptr [EBP + -0x24]
script_00712e33:
    TEST EAX,EAX
script_00712e35:
    JZ script_00712ce9
script_00712e3b:
    MOV EDX,dword ptr [EBP + -0x1c]
script_00712e3e:
    MOV ECX,dword ptr [EDX + 0x7c]
script_00712e41:
    MOV EAX,dword ptr [EDX + 0x120]
script_00712e47:
    MOV dword ptr [EAX + 0x8],ECX
script_00712e4a:
    MOV EBX,dword ptr [EDX + 0x120]
script_00712e50:
    MOV dword ptr [EBX + 0x4],ECX
script_00712e53:
    JMP script_00712ce9
script_00712e58:
    MOV EDX,offset scriptText009bc520
script_00712e5d:
    JMP script_00712d7b
script_00712e62:
    MOV EDX,offset scriptText009bc520
script_00712e67:
    JMP script_00712dd5
script_00712e6c:
    MOV EDX,offset scriptText009bc520
script_00712e71:
    JMP script_00712e20
script_00712e73:
    MOV EAX,offset scriptText009bc520
script_00712e78:
    JMP script_00712dfe
script_00712e7a:
    MOV EAX,offset scriptText009bc520
script_00712e7f:
    JMP script_00712dab
script_00712e84:
    MOV EAX,offset scriptText009bc520
script_00712e89:
    JMP script_00712d51
script_00712e8e:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712e91:
    MOV EAX,dword ptr [ECX]
script_00712e93:
    CALL dword ptr [EAX + 0x70]
script_00712e96:
    CMP EAX,0x7
script_00712e99:
    JZ script_00712eab
script_00712e9b:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712e9e:
    MOV EAX,dword ptr [ECX]
script_00712ea0:
    PUSH offset scriptText009f9ff8
script_00712ea5:
    CALL dword ptr [EAX + 0x94]
script_00712eab:
    MOV EAX,dword ptr [EBP + -0x24]
script_00712eae:
    TEST EAX,EAX
script_00712eb0:
    JZ script_00712ec1
script_00712eb2:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712eb5:
    MOV ECX,dword ptr [EAX + 0x120]
script_00712ebb:
    MOV EDX,dword ptr [EAX + 0x7c]
script_00712ebe:
    MOV dword ptr [ECX + 0x4],EDX
script_00712ec1:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712ec4:
    MOV EAX,dword ptr [ECX]
script_00712ec6:
    CALL dword ptr [EAX + 0x70]
script_00712ec9:
    CMP EAX,0x7
script_00712ecc:
    JZ script_00712ede
script_00712ece:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712ed1:
    MOV EAX,dword ptr [ECX]
script_00712ed3:
    PUSH offset scriptText009f9ff8
script_00712ed8:
    CALL dword ptr [EAX + 0x94]
script_00712ede:
    MOV EAX,dword ptr [EBP + -0x24]
script_00712ee1:
    TEST EAX,EAX
script_00712ee3:
    JZ script_00712ce9
script_00712ee9:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712eec:
    MOV ECX,dword ptr [EAX + 0x120]
script_00712ef2:
    MOV EDX,dword ptr [EAX + 0x7c]
script_00712ef5:
    MOV dword ptr [ECX + 0x8],EDX
script_00712ef8:
    JMP script_00712ce9
script_00712efd:
    MOV EAX,offset scriptText009bc520
script_00712f02:
    JMP script_00712bc3
script_00712f07:
    MOV EDX,offset scriptText009bc520
script_00712f0c:
    JMP script_00712ba9
script_00712f11:
    MOV EDX,dword ptr [EBP + -0x1c]
script_00712f14:
    MOV ECX,dword ptr [EDX + 0x7c]
script_00712f17:
    MOV EAX,dword ptr [EDX + 0x120]
script_00712f1d:
    MOV dword ptr [EAX + 0x8],ECX
script_00712f20:
    MOV EBX,dword ptr [EDX + 0x120]
script_00712f26:
    MOV dword ptr [EBX + 0x4],ECX
script_00712f29:
    JMP script_00712632
script_00712f2e:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712f31:
    MOV EAX,dword ptr [ECX]
script_00712f33:
    CALL dword ptr [EAX + 0x70]
script_00712f36:
    CMP EAX,0x7
script_00712f39:
    JZ script_00712f4b
script_00712f3b:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712f3e:
    MOV EAX,dword ptr [ECX]
script_00712f40:
    PUSH offset scriptText009f9ff8
script_00712f45:
    CALL dword ptr [EAX + 0x94]
script_00712f4b:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712f4e:
    MOV EDX,dword ptr [ECX + 0x120]
script_00712f54:
    MOV EAX,dword ptr [ECX + 0x7c]
script_00712f57:
    MOV dword ptr [EDX + 0x4],EAX
script_00712f5a:
    MOV EBX,dword ptr [ECX]
script_00712f5c:
    CALL dword ptr [EBX + 0x70]
script_00712f5f:
    CMP EAX,0x7
script_00712f62:
    JZ script_00712f74
script_00712f64:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712f67:
    MOV EAX,dword ptr [ECX]
script_00712f69:
    PUSH offset scriptText009f9ff8
script_00712f6e:
    CALL dword ptr [EAX + 0x94]
script_00712f74:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712f77:
    MOV ECX,dword ptr [EAX + 0x120]
script_00712f7d:
    MOV EDX,dword ptr [EAX + 0x7c]
script_00712f80:
    MOV dword ptr [ECX + 0x8],EDX
script_00712f83:
    JMP script_00712632
script_00712f88:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712f8b:
    MOV EAX,dword ptr [ECX]
script_00712f8d:
    CALL dword ptr [EAX + 0x70]
script_00712f90:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712f93:
    MOV EAX,dword ptr [EAX + 0x78]
script_00712f96:
    CMP EAX,0x7
script_00712f99:
    JZ script_00712fb8
script_00712f9b:
    CMP EAX,0x6
script_00712f9e:
    JNZ script_00712632
script_00712fa4:
    MOV EDX,dword ptr [EBP + -0x1c]
script_00712fa7:
    MOV EAX,dword ptr [EDX + 0x80]
script_00712fad:
    MOV dword ptr [EDX + 0x12c],EAX
script_00712fb3:
    JMP script_00712632
script_00712fb8:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712fbb:
    FILD dword ptr [EAX + 0x7c]
script_00712fbe:
    FSTP dword ptr [EAX + 0x12c]
script_00712fc4:
    JMP script_00712632
script_00712fc9:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00712fcc:
    MOV EAX,dword ptr [ECX]
script_00712fce:
    CALL dword ptr [EAX + 0x70]
script_00712fd1:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00712fd4:
    MOV byte ptr [EAX + 0x128],0x1
script_00712fdb:
    XOR EBX,EBX
script_00712fdd:
    MOV EAX,dword ptr [EAX + 0x78]
script_00712fe0:
    CMP EAX,0xb
script_00712fe3:
    JZ script_007130ba
script_00712fe9:
    CMP EAX,0x7
script_00712fec:
    JZ script_0071309a
script_00712ff2:
    CMP EAX,0x6
script_00712ff5:
    JZ script_00713080
script_00712ffb:
    CMP EAX,0x8
script_00712ffe:
    JZ script_0071301f
script_00713000:
    MOV ECX,dword ptr [EBP + -0x1c]
script_00713003:
    MOV EAX,dword ptr [ECX]
script_00713005:
    PUSH offset scriptText00a04f74
script_0071300a:
    CALL dword ptr [EAX + 0x94]
script_00713010:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00713013:
    MOV byte ptr [EAX + 0x128],0x0
script_0071301a:
    JMP script_00712632
script_0071301f:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00713022:
    MOV EDX,dword ptr [EAX + 0x70]
script_00713025:
    TEST EDX,EDX
script_00713027:
    JZ script_00713079
script_00713029:
    CMP dword ptr [EAX + 0x6c],0x0
script_0071302d:
    JLE script_00713079
script_0071302f:
    PUSH offset scriptText009cb688
script_00713034:
    PUSH EDX
script_00713035:
    CALL scriptCompareInsensitive
script_0071303a:
    ADD ESP,0x8
script_0071303d:
    TEST EAX,EAX
script_0071303f:
    JZ script_00713063
script_00713041:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00713044:
    MOV EDX,dword ptr [EAX + 0x70]
script_00713047:
    TEST EDX,EDX
script_00713049:
    JZ script_00713072
script_0071304b:
    CMP dword ptr [EAX + 0x6c],0x0
script_0071304f:
    JLE script_00713072
script_00713051:
    PUSH offset scriptText00a04fa4
script_00713056:
    PUSH EDX
script_00713057:
    CALL scriptCompareInsensitive
script_0071305c:
    ADD ESP,0x8
script_0071305f:
    TEST EAX,EAX
script_00713061:
    JNZ script_00713000
script_00713063:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00713066:
    MOV byte ptr [EAX + 0x128],0x0
script_0071306d:
    JMP script_00712632
script_00713072:
    MOV EDX,offset scriptText009bc520
script_00713077:
    JMP script_00713051
script_00713079:
    MOV EDX,offset scriptText009bc520
script_0071307e:
    JMP script_0071302f
script_00713080:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00713083:
    TEST EBX,EBX
script_00713085:
    FLD dword ptr [EAX + 0x80]
script_0071308b:
    JZ script_0071308f
script_0071308d:
    FCHS
script_0071308f:
    FSTP dword ptr [EAX + 0x124]
script_00713095:
    JMP script_00712632
script_0071309a:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071309d:
    MOV EAX,dword ptr [EAX + 0x7c]
script_007130a0:
    TEST EBX,EBX
script_007130a2:
    JZ script_007130a6
script_007130a4:
    NEG EAX
script_007130a6:
    MOV dword ptr [EBP + -0x40],EAX
script_007130a9:
    FILD dword ptr [EBP + -0x40]
script_007130ac:
    MOV EAX,dword ptr [EBP + -0x1c]
script_007130af:
    FSTP dword ptr [EAX + 0x124]
script_007130b5:
    JMP script_00712632
script_007130ba:
    MOV EBX,0x1
script_007130bf:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007130c2:
    MOV EAX,dword ptr [ECX]
script_007130c4:
    CALL dword ptr [EAX + 0x70]
script_007130c7:
    MOV EAX,dword ptr [EBP + -0x1c]
script_007130ca:
    MOV EAX,dword ptr [EAX + 0x78]
script_007130cd:
    JMP script_00712fe9
script_007130d2:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007130d5:
    MOV EAX,dword ptr [ECX]
script_007130d7:
    CALL dword ptr [EAX + 0x70]
script_007130da:
    MOV EAX,dword ptr [EBP + -0x1c]
script_007130dd:
    MOV EAX,dword ptr [EAX + 0x78]
script_007130e0:
    CMP EAX,0x7
script_007130e3:
    JZ script_007130fa
script_007130e5:
    CMP EAX,0x6
script_007130e8:
    JZ script_007130fa
script_007130ea:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007130ed:
    MOV EAX,dword ptr [ECX]
script_007130ef:
    PUSH offset scriptText00a04f64
script_007130f4:
    CALL dword ptr [EAX + 0x94]
script_007130fa:
    MOV EAX,dword ptr [EBP + -0x1c]
script_007130fd:
    MOV EDX,dword ptr [EAX + 0x80]
script_00713103:
    MOV ECX,dword ptr [EBP + 0x8]
script_00713106:
    MOV dword ptr [ECX + 0x20],EDX
script_00713109:
    JMP script_00712632
script_0071310e:
    MOV EAX,0x1
script_00713113:
    MOV EDI,dword ptr [EBP + -0x38]
script_00713116:
    MOV ESI,dword ptr [EBP + -0x34]
script_00713119:
    MOV EBX,dword ptr [EBP + -0x30]
script_0071311c:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071311f:
    MOV dword ptr FS:[0x0],ECX
script_00713126:
    MOV ESP,EBP
script_00713128:
    POP EBP
script_00713129:
    RET 0xc
script_0071312c:
    MOV EAX,offset script_00713132
script_00713131:
    RET
script_00713132:
    XOR EAX, EAX
script_00713134:
    MOV EDI, dword ptr [EBP - 0x38]
script_00713137:
    MOV ESI, dword ptr [EBP - 0x34]
script_0071313a:
    MOV EBX, dword ptr [EBP - 0x30]
script_0071313d:
    MOV ECX, dword ptr [EBP - 0xc]
script_00713140:
    MOV dword ptr FS:[0], ECX
script_00713147:
    MOV ESP, EBP
script_00713149:
    POP EBP
script_0071314a:
    RET 0xc
script_0071314d:
    NOP
script_0071314e:
    NOP
script_0071314f:
    NOP
