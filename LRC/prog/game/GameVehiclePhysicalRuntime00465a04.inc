//Complete original00465a04; recovery\native\output\garage_scene_segment_and_flare_dependencies\function_00465a04.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00465a04:
    PUSH EBP
physicalRuntime_00465a05:
    MOV EBP,ESP
physicalRuntime_00465a07:
    PUSH -0x1
physicalRuntime_00465a09:
    PUSH offset lrcPhysicalRuntimeHandler00465a04
physicalRuntime_00465a0e:
    MOV EAX,FS:[0x0]
physicalRuntime_00465a14:
    PUSH EAX
physicalRuntime_00465a15:
    MOV dword ptr FS:[0x0],ESP
physicalRuntime_00465a1c:
    SUB ESP,0x70
physicalRuntime_00465a1f:
    MOV dword ptr [EBP + -0x10],ESP
physicalRuntime_00465a22:
    MOV dword ptr [EBP + -0x24],EDI
physicalRuntime_00465a25:
    MOV dword ptr [EBP + -0x20],ESI
physicalRuntime_00465a28:
    MOV dword ptr [EBP + -0x1c],EBX
physicalRuntime_00465a2b:
    MOV EBX,dword ptr [EBP + 0xc]
physicalRuntime_00465a2e:
    MOV dword ptr [EBP + -0x14],ECX
physicalRuntime_00465a31:
    MOV EAX,dword ptr [EBP + 0x10]
physicalRuntime_00465a34:
    XOR EDX,EDX
physicalRuntime_00465a36:
    MOV dword ptr [ECX + 0x8],EDX
physicalRuntime_00465a39:
    CMP EAX,0x4
physicalRuntime_00465a3c:
    MOV dword ptr [ECX + 0xc],EDX
physicalRuntime_00465a3f:
    MOV dword ptr [ECX + 0x10],EDX
physicalRuntime_00465a42:
    MOV dword ptr [ECX + 0x14],EDX
physicalRuntime_00465a45:
    MOV dword ptr [ECX + 0x18],EDX
physicalRuntime_00465a48:
    MOV dword ptr [ECX + 0x1c],EDX
physicalRuntime_00465a4b:
    MOV dword ptr [ECX + 0x6c],EAX
physicalRuntime_00465a4e:
    JNZ physicalRuntime_00465a55
physicalRuntime_00465a50:
    MOV EAX,ECX
physicalRuntime_00465a52:
    MOV dword ptr [EAX + 0x38],EDX
physicalRuntime_00465a55:
    MOV EAX,ECX
physicalRuntime_00465a57:
    LEA ECX,[EBP + -0x6c]
physicalRuntime_00465a5a:
    MOV dword ptr [EAX + 0x4],EBX
physicalRuntime_00465a5d:
    CALL physicalRuntimeDependency00797934
physicalRuntime_00465a62:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_00465a69:
    PUSH offset physicalRuntimeText009c1ac8
physicalRuntime_00465a6e:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_00465a71:
    LEA ECX,[EBP + -0x6c]
physicalRuntime_00465a74:
    PUSH dword ptr [EAX + 0x8c]
physicalRuntime_00465a7a:
    CALL physicalRuntimeDependency00799114
physicalRuntime_00465a7f:
    MOV dword ptr [EBP + -0x3c],0x0
physicalRuntime_00465a86:
    LEA EDX,[EBP + -0x44]
physicalRuntime_00465a89:
    LEA EAX,[EBP + -0x3c]
physicalRuntime_00465a8c:
    MOV dword ptr [EBP + -0x38],0x42b40000
physicalRuntime_00465a93:
    LEA ECX,[EBP + -0x6c]
physicalRuntime_00465a96:
    PUSH EAX
physicalRuntime_00465a97:
    PUSH offset physicalRuntimeText009c7070
physicalRuntime_00465a9c:
    PUSH EDX
physicalRuntime_00465a9d:
    CALL physicalRuntimeDependency0079997c
physicalRuntime_00465aa2:
    FLD dword ptr [physicalRuntimeConstant008fa764]
physicalRuntime_00465aa8:
    FLD dword ptr [EBP + -0x44]
physicalRuntime_00465aab:
    FMUL st(0), ST(1)
physicalRuntime_00465aad:
    FLD dword ptr [EBP + -0x40]
physicalRuntime_00465ab0:
    FMULP ST(2), ST(0)
physicalRuntime_00465ab2:
    FCOM ST(1)
physicalRuntime_00465ab4:
    FNSTSW AX
physicalRuntime_00465ab6:
    SAHF
physicalRuntime_00465ab7:
    FXCH ST(1)
physicalRuntime_00465ab9:
    FSTP dword ptr [EBP + -0x18]
physicalRuntime_00465abc:
    JNC physicalRuntime_00465ac6
physicalRuntime_00465abe:
    FLD dword ptr [EBP + -0x18]
physicalRuntime_00465ac1:
    FXCH ST(1)
physicalRuntime_00465ac3:
    FSTP dword ptr [EBP + -0x18]
physicalRuntime_00465ac6:
    FCOM dword ptr [physicalRuntimeConstant008fa75c]
physicalRuntime_00465acc:
    FNSTSW AX
physicalRuntime_00465ace:
    SAHF
physicalRuntime_00465acf:
    JA physicalRuntime_00465adf
physicalRuntime_00465ad1:
    FSTP ST(0)
physicalRuntime_00465ad3:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465ad6:
    MOV dword ptr [EAX + 0x40],0x3f800000
physicalRuntime_00465add:
    JMP physicalRuntime_00465b08
physicalRuntime_00465adf:
    FCOM dword ptr [physicalRuntimeConstant008fa768]
physicalRuntime_00465ae5:
    FNSTSW AX
physicalRuntime_00465ae7:
    SAHF
physicalRuntime_00465ae8:
    JC physicalRuntime_00465af8
physicalRuntime_00465aea:
    FSTP ST(0)
physicalRuntime_00465aec:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465aef:
    MOV dword ptr [EAX + 0x40],0xbf800000
physicalRuntime_00465af6:
    JMP physicalRuntime_00465b08
physicalRuntime_00465af8:
    PUSH EDI
physicalRuntime_00465af9:
    FSTP dword ptr [ESP]
physicalRuntime_00465afc:
    CALL physicalRuntimeDependency007abc50
physicalRuntime_00465b01:
    POP ECX
physicalRuntime_00465b02:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465b05:
    FSTP dword ptr [EAX + 0x40]
physicalRuntime_00465b08:
    FLD dword ptr [EBP + -0x18]
physicalRuntime_00465b0b:
    FCOMP dword ptr [physicalRuntimeConstant008fa75c]
physicalRuntime_00465b11:
    FNSTSW AX
physicalRuntime_00465b13:
    SAHF
physicalRuntime_00465b14:
    JA physicalRuntime_00465b22
physicalRuntime_00465b16:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465b19:
    MOV dword ptr [EAX + 0x44],0x3f800000
physicalRuntime_00465b20:
    JMP physicalRuntime_00465b4f
physicalRuntime_00465b22:
    FLD dword ptr [EBP + -0x18]
physicalRuntime_00465b25:
    FCOMP dword ptr [physicalRuntimeConstant008fa768]
physicalRuntime_00465b2b:
    FNSTSW AX
physicalRuntime_00465b2d:
    SAHF
physicalRuntime_00465b2e:
    JC physicalRuntime_00465b3c
physicalRuntime_00465b30:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465b33:
    MOV dword ptr [EAX + 0x44],0xbf800000
physicalRuntime_00465b3a:
    JMP physicalRuntime_00465b4f
physicalRuntime_00465b3c:
    PUSH EDI
physicalRuntime_00465b3d:
    FLD dword ptr [EBP + -0x18]
physicalRuntime_00465b40:
    FSTP dword ptr [ESP]
physicalRuntime_00465b43:
    CALL physicalRuntimeDependency007abc50
physicalRuntime_00465b48:
    POP ECX
physicalRuntime_00465b49:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465b4c:
    FSTP dword ptr [EAX + 0x44]
physicalRuntime_00465b4f:
    PUSH 0x3dcccccd
physicalRuntime_00465b54:
    LEA ECX,[EBP + -0x6c]
physicalRuntime_00465b57:
    PUSH offset physicalRuntimeText009c3d88
physicalRuntime_00465b5c:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_00465b61:
    FLD dword ptr [physicalRuntimeConstant008fa778]
physicalRuntime_00465b67:
    FMULP ST(1), ST(0)
physicalRuntime_00465b69:
    FCOM dword ptr [physicalRuntimeConstant008fa75c]
physicalRuntime_00465b6f:
    FNSTSW AX
physicalRuntime_00465b71:
    SAHF
physicalRuntime_00465b72:
    JA physicalRuntime_00465b88
physicalRuntime_00465b74:
    FSTP ST(0)
physicalRuntime_00465b76:
    FLD dword ptr [physicalRuntimeConstant008fa77c]
physicalRuntime_00465b7c:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465b7f:
    MOV dword ptr [EAX + 0x48],0x3c23d70a
physicalRuntime_00465b86:
    JMP physicalRuntime_00465b8e
physicalRuntime_00465b88:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465b8b:
    FST dword ptr [EAX + 0x48]
physicalRuntime_00465b8e:
    ADD ESP,-0x8
physicalRuntime_00465b91:
    LEA ECX,[EBP + -0x6c]
physicalRuntime_00465b94:
    MOV dword ptr [ESP],offset physicalRuntimeText009c7078
physicalRuntime_00465b9b:
    FMUL dword ptr [physicalRuntimeConstant008fa780]
physicalRuntime_00465ba1:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_00465ba5:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_00465baa:
    FLD dword ptr [physicalRuntimeConstant008fa778]
physicalRuntime_00465bb0:
    FMULP ST(1), ST(0)
physicalRuntime_00465bb2:
    FCOM dword ptr [physicalRuntimeConstant008fa75c]
physicalRuntime_00465bb8:
    FNSTSW AX
physicalRuntime_00465bba:
    SAHF
physicalRuntime_00465bbb:
    JA physicalRuntime_00465bcb
physicalRuntime_00465bbd:
    FSTP ST(0)
physicalRuntime_00465bbf:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465bc2:
    MOV dword ptr [EAX + 0x4c],0x3ba3d70a
physicalRuntime_00465bc9:
    JMP physicalRuntime_00465bd1
physicalRuntime_00465bcb:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465bce:
    FSTP dword ptr [EAX + 0x4c]
physicalRuntime_00465bd1:
    PUSH 0x3f800000
physicalRuntime_00465bd6:
    LEA ECX,[EBP + -0x6c]
physicalRuntime_00465bd9:
    PUSH offset physicalRuntimeText009c7080
physicalRuntime_00465bde:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_00465be3:
    FCOM dword ptr [physicalRuntimeConstant008fa75c]
physicalRuntime_00465be9:
    FNSTSW AX
physicalRuntime_00465beb:
    SAHF
physicalRuntime_00465bec:
    JZ physicalRuntime_00465ee9
physicalRuntime_00465bf2:
    FDIVR dword ptr [physicalRuntimeConstant008fa770]
physicalRuntime_00465bf8:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465bfb:
    FSTP dword ptr [EAX + 0x3c]
physicalRuntime_00465bfe:
    MOV EAX,0xff
physicalRuntime_00465c03:
    LEA EDX,[EBP + -0x2c]
physicalRuntime_00465c06:
    LEA ECX,[EBP + -0x6c]
physicalRuntime_00465c09:
    MOV byte ptr [EBP + -0x28],AL
physicalRuntime_00465c0c:
    MOV byte ptr [EBP + -0x27],AL
physicalRuntime_00465c0f:
    MOV byte ptr [EBP + -0x26],AL
physicalRuntime_00465c12:
    MOV byte ptr [EBP + -0x25],AL
physicalRuntime_00465c15:
    PUSH dword ptr [EBP + -0x28]
physicalRuntime_00465c18:
    PUSH offset physicalRuntimeText009c1434
physicalRuntime_00465c1d:
    PUSH EDX
physicalRuntime_00465c1e:
    CALL physicalRuntimeDependency00799834
physicalRuntime_00465c23:
    MOV EAX,dword ptr [EBP + -0x2c]
physicalRuntime_00465c26:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00465c29:
    LEA ECX,[EBP + -0x6c]
physicalRuntime_00465c2c:
    MOV dword ptr [EDX + 0x60],EAX
physicalRuntime_00465c2f:
    PUSH 0x42480000
physicalRuntime_00465c34:
    PUSH offset physicalRuntimeText009c708c
physicalRuntime_00465c39:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_00465c3e:
    FCOM dword ptr [physicalRuntimeConstant008fa75c]
physicalRuntime_00465c44:
    FNSTSW AX
physicalRuntime_00465c46:
    SAHF
physicalRuntime_00465c47:
    JA physicalRuntime_00465c57
physicalRuntime_00465c49:
    FSTP ST(0)
physicalRuntime_00465c4b:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465c4e:
    MOV dword ptr [EAX + 0x5c],0x3f800000
physicalRuntime_00465c55:
    JMP physicalRuntime_00465c5d
physicalRuntime_00465c57:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465c5a:
    FSTP dword ptr [EAX + 0x5c]
physicalRuntime_00465c5d:
    PUSH 0x42c80000
physicalRuntime_00465c62:
    LEA ECX,[EBP + -0x6c]
physicalRuntime_00465c65:
    PUSH offset physicalRuntimeText009c7098
physicalRuntime_00465c6a:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_00465c6f:
    FLD ST(0)
physicalRuntime_00465c71:
    FXCH ST(1)
physicalRuntime_00465c73:
    FCOM dword ptr [physicalRuntimeConstant008fa75c]
physicalRuntime_00465c79:
    FNSTSW AX
physicalRuntime_00465c7b:
    SAHF
physicalRuntime_00465c7c:
    JA physicalRuntime_00465c90
physicalRuntime_00465c7e:
    FSTP ST(0)
physicalRuntime_00465c80:
    FSTP ST(0)
physicalRuntime_00465c82:
    FLD dword ptr [physicalRuntimeConstant008fa770]
physicalRuntime_00465c88:
    FLD dword ptr [physicalRuntimeConstant008fa770]
physicalRuntime_00465c8e:
    FXCH ST(1)
physicalRuntime_00465c90:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00465c93:
    FLD dword ptr [EDX + 0x5c]
physicalRuntime_00465c96:
    FCOM ST(1)
physicalRuntime_00465c98:
    FNSTSW AX
physicalRuntime_00465c9a:
    SAHF
physicalRuntime_00465c9b:
    JC physicalRuntime_00465cb0
physicalRuntime_00465c9d:
    FSTP ST(1)
physicalRuntime_00465c9f:
    FSTP ST(1)
physicalRuntime_00465ca1:
    FLD dword ptr [physicalRuntimeConstant008fa770]
physicalRuntime_00465ca7:
    FADDP ST(1), ST(0)
physicalRuntime_00465ca9:
    MOV EAX,EDX
physicalRuntime_00465cab:
    FST dword ptr [EAX + 0x54]
physicalRuntime_00465cae:
    JMP physicalRuntime_00465cb9
physicalRuntime_00465cb0:
    FSTP ST(0)
physicalRuntime_00465cb2:
    MOV EAX,EDX
physicalRuntime_00465cb4:
    FXCH ST(1)
physicalRuntime_00465cb6:
    FSTP dword ptr [EAX + 0x54]
physicalRuntime_00465cb9:
    FMUL st(0), ST(0)
physicalRuntime_00465cbb:
    LEA ECX,[EBP + -0x6c]
physicalRuntime_00465cbe:
    FSTP dword ptr [EAX + 0x58]
physicalRuntime_00465cc1:
    PUSH dword ptr [EAX + 0x48]
physicalRuntime_00465cc4:
    PUSH offset physicalRuntimeText009c70a0
physicalRuntime_00465cc9:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_00465cce:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465cd1:
    MOV EDX,dword ptr [EBP + 0x8]
physicalRuntime_00465cd4:
    FSTP dword ptr [EAX + 0x50]
physicalRuntime_00465cd7:
    MOV ECX,dword ptr [EDX + 0x80]
physicalRuntime_00465cdd:
    TEST ECX,ECX
physicalRuntime_00465cdf:
    JZ physicalRuntime_00465d1e
physicalRuntime_00465ce1:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00465ce3:
    PUSH 0x0
physicalRuntime_00465ce5:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_00465ce8:
    MOV EBX,EAX
physicalRuntime_00465cea:
    TEST EBX,EBX
physicalRuntime_00465cec:
    JZ physicalRuntime_00465d1e
physicalRuntime_00465cee:
    MOV EDX,dword ptr [EBX]
physicalRuntime_00465cf0:
    MOV ECX,EBX
physicalRuntime_00465cf2:
    PUSH 0x0
physicalRuntime_00465cf4:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_00465cf7:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00465cfa:
    MOV ECX,EBX
physicalRuntime_00465cfc:
    MOV word ptr [EDX + 0x68],AX
physicalRuntime_00465d00:
    MOV ESI,dword ptr [EBX]
physicalRuntime_00465d02:
    PUSH 0x1
physicalRuntime_00465d04:
    CALL dword ptr [ESI + 0x8]
physicalRuntime_00465d07:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00465d0a:
    MOV ECX,EBX
physicalRuntime_00465d0c:
    MOV word ptr [EDX + 0x6a],AX
physicalRuntime_00465d10:
    MOV ESI,dword ptr [EBX]
physicalRuntime_00465d12:
    CALL dword ptr [ESI + 0x18]
physicalRuntime_00465d15:
    CMP EAX,0x3
physicalRuntime_00465d18:
    JZ physicalRuntime_00465e16
physicalRuntime_00465d1e:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465d21:
    MOVZX ECX,word ptr [EAX + 0x68]
physicalRuntime_00465d25:
    PUSH 0x1
physicalRuntime_00465d27:
    XOR EDX,EDX
physicalRuntime_00465d29:
    CALL physicalRuntimeDependency00697e58
physicalRuntime_00465d2e:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00465d31:
    TEST EAX,EAX
physicalRuntime_00465d33:
    MOV dword ptr [EDX + 0x64],EAX
physicalRuntime_00465d36:
    JZ physicalRuntime_00465d90
physicalRuntime_00465d38:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_00465d3e:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00465d40:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_00465d43:
    TEST dword ptr [EAX],0x400
physicalRuntime_00465d49:
    JZ physicalRuntime_00465d76
physicalRuntime_00465d4b:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465d4e:
    MOV ECX,dword ptr [EAX + 0x64]
physicalRuntime_00465d51:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00465d53:
    PUSH 0x4
physicalRuntime_00465d55:
    CALL dword ptr [EDX + 0x18]
physicalRuntime_00465d58:
    MOV ESI,dword ptr [EBP + -0x14]
physicalRuntime_00465d5b:
    MOV ECX,dword ptr [ESI + 0x64]
physicalRuntime_00465d5e:
    XOR EAX,EAX
physicalRuntime_00465d60:
    MOV byte ptr [EBP + -0x30],AL
physicalRuntime_00465d63:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00465d65:
    MOV byte ptr [EBP + -0x2f],AL
physicalRuntime_00465d68:
    MOV byte ptr [EBP + -0x2e],AL
physicalRuntime_00465d6b:
    MOV byte ptr [EBP + -0x2d],AL
physicalRuntime_00465d6e:
    PUSH dword ptr [EBP + -0x30]
physicalRuntime_00465d71:
    CALL dword ptr [EDX + 0x24]
physicalRuntime_00465d74:
    JMP physicalRuntime_00465d90
physicalRuntime_00465d76:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465d79:
    MOV ECX,dword ptr [EAX + 0x64]
physicalRuntime_00465d7c:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00465d7e:
    PUSH 0x3
physicalRuntime_00465d80:
    CALL dword ptr [EDX + 0x18]
physicalRuntime_00465d83:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465d86:
    MOV ECX,dword ptr [EAX + 0x64]
physicalRuntime_00465d89:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00465d8b:
    PUSH 0x1
physicalRuntime_00465d8d:
    CALL dword ptr [EDX + 0x2c]
physicalRuntime_00465d90:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465d93:
    MOVZX ECX,word ptr [EAX + 0x6a]
physicalRuntime_00465d97:
    PUSH 0x1
physicalRuntime_00465d99:
    XOR EDX,EDX
physicalRuntime_00465d9b:
    CALL physicalRuntimeDependency00697e58
physicalRuntime_00465da0:
    MOV EBX,EAX
physicalRuntime_00465da2:
    TEST EBX,EBX
physicalRuntime_00465da4:
    JZ physicalRuntime_00465dee
physicalRuntime_00465da6:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_00465dac:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00465dae:
    CALL dword ptr [EDX + 0x20]
physicalRuntime_00465db1:
    TEST dword ptr [EAX],0x400
physicalRuntime_00465db7:
    JZ physicalRuntime_00465ddc
physicalRuntime_00465db9:
    MOV EDX,dword ptr [EBX]
physicalRuntime_00465dbb:
    MOV ECX,EBX
physicalRuntime_00465dbd:
    PUSH 0x4
physicalRuntime_00465dbf:
    CALL dword ptr [EDX + 0x18]
physicalRuntime_00465dc2:
    XOR EDX,EDX
physicalRuntime_00465dc4:
    MOV ESI,dword ptr [EBX]
physicalRuntime_00465dc6:
    MOV ECX,EBX
physicalRuntime_00465dc8:
    MOV byte ptr [EBP + -0x34],DL
physicalRuntime_00465dcb:
    MOV byte ptr [EBP + -0x33],DL
physicalRuntime_00465dce:
    MOV byte ptr [EBP + -0x32],DL
physicalRuntime_00465dd1:
    MOV byte ptr [EBP + -0x31],DL
physicalRuntime_00465dd4:
    PUSH dword ptr [EBP + -0x34]
physicalRuntime_00465dd7:
    CALL dword ptr [ESI + 0x24]
physicalRuntime_00465dda:
    JMP physicalRuntime_00465dee
physicalRuntime_00465ddc:
    MOV EDX,dword ptr [EBX]
physicalRuntime_00465dde:
    MOV ECX,EBX
physicalRuntime_00465de0:
    PUSH 0x3
physicalRuntime_00465de2:
    CALL dword ptr [EDX + 0x18]
physicalRuntime_00465de5:
    MOV EDX,dword ptr [EBX]
physicalRuntime_00465de7:
    MOV ECX,EBX
physicalRuntime_00465de9:
    PUSH 0x1
physicalRuntime_00465deb:
    CALL dword ptr [EDX + 0x2c]
physicalRuntime_00465dee:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_00465df5:
    LEA ECX,[EBP + -0x6c]
physicalRuntime_00465df8:
    CALL physicalRuntimeDependency00797dc0
physicalRuntime_00465dfd:
    MOV EDI,dword ptr [EBP + -0x24]
physicalRuntime_00465e00:
    MOV ESI,dword ptr [EBP + -0x20]
physicalRuntime_00465e03:
    MOV EBX,dword ptr [EBP + -0x1c]
physicalRuntime_00465e06:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_00465e09:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_00465e10:
    MOV ESP,EBP
physicalRuntime_00465e12:
    POP EBP
physicalRuntime_00465e13:
    RET 0xc
physicalRuntime_00465e16:
    FLD dword ptr [EBX + 0x50]
physicalRuntime_00465e19:
    FLD dword ptr [physicalRuntimeConstant008fa770]
physicalRuntime_00465e1f:
    FADD ST(1), ST(0)
physicalRuntime_00465e21:
    FXCH ST(1)
physicalRuntime_00465e23:
    FSTP dword ptr [EBP + -0x70]
physicalRuntime_00465e26:
    MOV EDX,dword ptr [EBP + -0x70]
physicalRuntime_00465e29:
    CMP EDX,0x40000000
physicalRuntime_00465e2f:
    JC physicalRuntime_00465e38
physicalRuntime_00465e31:
    MOV EDX,0xff
physicalRuntime_00465e36:
    JMP physicalRuntime_00465e4a
physicalRuntime_00465e38:
    CMP EDX,0x3f800000
physicalRuntime_00465e3e:
    JA physicalRuntime_00465e44
physicalRuntime_00465e40:
    XOR EDX,EDX
physicalRuntime_00465e42:
    JMP physicalRuntime_00465e4a
physicalRuntime_00465e44:
    SHR EDX,0xf
physicalRuntime_00465e47:
    MOVZX EDX,DL
physicalRuntime_00465e4a:
    FLD dword ptr [EBX + 0x44]
physicalRuntime_00465e4d:
    FADD st(0), ST(1)
physicalRuntime_00465e4f:
    FSTP dword ptr [EBP + -0x74]
physicalRuntime_00465e52:
    MOV EAX,dword ptr [EBP + -0x74]
physicalRuntime_00465e55:
    CMP EAX,0x40000000
physicalRuntime_00465e5a:
    JC physicalRuntime_00465e63
physicalRuntime_00465e5c:
    MOV EAX,0xff
physicalRuntime_00465e61:
    JMP physicalRuntime_00465e74
physicalRuntime_00465e63:
    CMP EAX,0x3f800000
physicalRuntime_00465e68:
    JA physicalRuntime_00465e6e
physicalRuntime_00465e6a:
    XOR EAX,EAX
physicalRuntime_00465e6c:
    JMP physicalRuntime_00465e74
physicalRuntime_00465e6e:
    SHR EAX,0xf
physicalRuntime_00465e71:
    MOVZX EAX,AL
physicalRuntime_00465e74:
    FLD dword ptr [EBX + 0x48]
physicalRuntime_00465e77:
    FADD st(0), ST(1)
physicalRuntime_00465e79:
    FSTP dword ptr [EBP + -0x78]
physicalRuntime_00465e7c:
    MOV ESI,dword ptr [EBP + -0x78]
physicalRuntime_00465e7f:
    CMP ESI,0x40000000
physicalRuntime_00465e85:
    JC physicalRuntime_00465e8e
physicalRuntime_00465e87:
    MOV ESI,0xff
physicalRuntime_00465e8c:
    JMP physicalRuntime_00465ea3
physicalRuntime_00465e8e:
    CMP ESI,0x3f800000
physicalRuntime_00465e94:
    JA physicalRuntime_00465e9a
physicalRuntime_00465e96:
    XOR ESI,ESI
physicalRuntime_00465e98:
    JMP physicalRuntime_00465ea3
physicalRuntime_00465e9a:
    SHR ESI,0xf
physicalRuntime_00465e9d:
    AND ESI,0xff
physicalRuntime_00465ea3:
    FLD dword ptr [EBX + 0x4c]
physicalRuntime_00465ea6:
    FADDP ST(1), ST(0)
physicalRuntime_00465ea8:
    FSTP dword ptr [EBP + -0x7c]
physicalRuntime_00465eab:
    MOV ECX,dword ptr [EBP + -0x7c]
physicalRuntime_00465eae:
    CMP ECX,0x40000000
physicalRuntime_00465eb4:
    JC physicalRuntime_00465ebd
physicalRuntime_00465eb6:
    MOV ECX,0xff
physicalRuntime_00465ebb:
    JMP physicalRuntime_00465ecf
physicalRuntime_00465ebd:
    CMP ECX,0x3f800000
physicalRuntime_00465ec3:
    JA physicalRuntime_00465ec9
physicalRuntime_00465ec5:
    XOR ECX,ECX
physicalRuntime_00465ec7:
    JMP physicalRuntime_00465ecf
physicalRuntime_00465ec9:
    SHR ECX,0xf
physicalRuntime_00465ecc:
    MOVZX ECX,CL
physicalRuntime_00465ecf:
    SHL EDX,0x18
physicalRuntime_00465ed2:
    SHL EAX,0x10
physicalRuntime_00465ed5:
    OR EDX,EAX
physicalRuntime_00465ed7:
    SHL ESI,0x8
physicalRuntime_00465eda:
    OR EDX,ESI
physicalRuntime_00465edc:
    OR EDX,ECX
physicalRuntime_00465ede:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465ee1:
    MOV dword ptr [EAX + 0x60],EDX
physicalRuntime_00465ee4:
    JMP physicalRuntime_00465d1e
physicalRuntime_00465ee9:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00465eec:
    FSTP dword ptr [EAX + 0x3c]
physicalRuntime_00465eef:
    JMP physicalRuntime_00465bfe
