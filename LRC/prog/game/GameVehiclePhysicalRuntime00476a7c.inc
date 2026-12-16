//Complete original00476a7c; recovery\native\output\garage_physical_owner_lifecycle\function_00476a7c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00476a7c:
    PUSH ESI
physicalRuntime_00476a7d:
    PUSH EBP
physicalRuntime_00476a7e:
    PUSH EBX
physicalRuntime_00476a7f:
    SUB ESP,0x60
physicalRuntime_00476a82:
    MOV EBP,ECX
physicalRuntime_00476a84:
    MOV EBX,dword ptr [ESP + 0x70]
physicalRuntime_00476a88:
    CALL physicalRuntimeDependency0050c980
physicalRuntime_00476a8d:
    MOVZX EAX,AL
physicalRuntime_00476a90:
    TEST EAX,EAX
physicalRuntime_00476a92:
    JZ physicalRuntime_00476bc4
physicalRuntime_00476a98:
    PUSH EBX
physicalRuntime_00476a99:
    MOV ECX,EBP
physicalRuntime_00476a9b:
    MOV EDX,dword ptr [EBP + 0x22c]
physicalRuntime_00476aa1:
    CALL physicalRuntimeDependency00509208
physicalRuntime_00476aa6:
    FLD dword ptr [EBX]
physicalRuntime_00476aa8:
    FMUL dword ptr [EBP + 0x198]
physicalRuntime_00476aae:
    FADD dword ptr [EBX + 0x24]
physicalRuntime_00476ab1:
    FLD dword ptr [EBX + 0xc]
physicalRuntime_00476ab4:
    FMUL dword ptr [EBP + 0x19c]
physicalRuntime_00476aba:
    FADDP ST(1), ST(0)
physicalRuntime_00476abc:
    FLD dword ptr [EBX + 0x18]
physicalRuntime_00476abf:
    FMUL dword ptr [EBP + 0x1a0]
physicalRuntime_00476ac5:
    FADDP ST(1), ST(0)
physicalRuntime_00476ac7:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_00476acb:
    FLD dword ptr [EBX + 0x4]
physicalRuntime_00476ace:
    FMUL dword ptr [EBP + 0x198]
physicalRuntime_00476ad4:
    FADD dword ptr [EBX + 0x28]
physicalRuntime_00476ad7:
    FLD dword ptr [EBX + 0x10]
physicalRuntime_00476ada:
    FMUL dword ptr [EBP + 0x19c]
physicalRuntime_00476ae0:
    FADDP ST(1), ST(0)
physicalRuntime_00476ae2:
    FLD dword ptr [EBX + 0x1c]
physicalRuntime_00476ae5:
    FMUL dword ptr [EBP + 0x1a0]
physicalRuntime_00476aeb:
    FADDP ST(1), ST(0)
physicalRuntime_00476aed:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_00476af1:
    FLD dword ptr [EBX + 0x8]
physicalRuntime_00476af4:
    FMUL dword ptr [EBP + 0x198]
physicalRuntime_00476afa:
    FADD dword ptr [EBX + 0x2c]
physicalRuntime_00476afd:
    FLD dword ptr [EBX + 0x14]
physicalRuntime_00476b00:
    FMUL dword ptr [EBP + 0x19c]
physicalRuntime_00476b06:
    FADDP ST(1), ST(0)
physicalRuntime_00476b08:
    FLD dword ptr [EBX + 0x20]
physicalRuntime_00476b0b:
    FMUL dword ptr [EBP + 0x1a0]
physicalRuntime_00476b11:
    FADDP ST(1), ST(0)
physicalRuntime_00476b13:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00476b17:
    MOV EAX,dword ptr [ESP + 0x3c]
physicalRuntime_00476b1b:
    MOV dword ptr [EBP + 0x180],EAX
physicalRuntime_00476b21:
    MOV EDX,dword ptr [ESP + 0x40]
physicalRuntime_00476b25:
    MOV dword ptr [EBP + 0x184],EDX
physicalRuntime_00476b2b:
    MOV ESI,dword ptr [ESP + 0x44]
physicalRuntime_00476b2f:
    MOV dword ptr [EBP + 0x188],ESI
physicalRuntime_00476b35:
    FLD dword ptr [EBX]
physicalRuntime_00476b37:
    FMUL dword ptr [EBP + 0x1a4]
physicalRuntime_00476b3d:
    FLD dword ptr [EBX + 0xc]
physicalRuntime_00476b40:
    FMUL dword ptr [EBP + 0x1a8]
physicalRuntime_00476b46:
    FADDP ST(1), ST(0)
physicalRuntime_00476b48:
    FLD dword ptr [EBX + 0x18]
physicalRuntime_00476b4b:
    FMUL dword ptr [EBP + 0x1ac]
physicalRuntime_00476b51:
    FADDP ST(1), ST(0)
physicalRuntime_00476b53:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_00476b57:
    FLD dword ptr [EBX + 0x4]
physicalRuntime_00476b5a:
    FMUL dword ptr [EBP + 0x1a4]
physicalRuntime_00476b60:
    FLD dword ptr [EBX + 0x10]
physicalRuntime_00476b63:
    FMUL dword ptr [EBP + 0x1a8]
physicalRuntime_00476b69:
    FADDP ST(1), ST(0)
physicalRuntime_00476b6b:
    FLD dword ptr [EBX + 0x1c]
physicalRuntime_00476b6e:
    FMUL dword ptr [EBP + 0x1ac]
physicalRuntime_00476b74:
    FADDP ST(1), ST(0)
physicalRuntime_00476b76:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_00476b7a:
    FLD dword ptr [EBX + 0x8]
physicalRuntime_00476b7d:
    FMUL dword ptr [EBP + 0x1a4]
physicalRuntime_00476b83:
    FLD dword ptr [EBX + 0x14]
physicalRuntime_00476b86:
    FMUL dword ptr [EBP + 0x1a8]
physicalRuntime_00476b8c:
    FADDP ST(1), ST(0)
physicalRuntime_00476b8e:
    FLD dword ptr [EBX + 0x20]
physicalRuntime_00476b91:
    FMUL dword ptr [EBP + 0x1ac]
physicalRuntime_00476b97:
    FADDP ST(1), ST(0)
physicalRuntime_00476b99:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_00476b9d:
    MOV EBX,dword ptr [ESP + 0x30]
physicalRuntime_00476ba1:
    MOV dword ptr [EBP + 0x18c],EBX
physicalRuntime_00476ba7:
    MOV EAX,dword ptr [ESP + 0x34]
physicalRuntime_00476bab:
    MOV dword ptr [EBP + 0x190],EAX
physicalRuntime_00476bb1:
    MOV EAX,dword ptr [ESP + 0x38]
physicalRuntime_00476bb5:
    MOV dword ptr [EBP + 0x194],EAX
physicalRuntime_00476bbb:
    ADD ESP,0x60
physicalRuntime_00476bbe:
    POP EBX
physicalRuntime_00476bbf:
    POP EBP
physicalRuntime_00476bc0:
    POP ESI
physicalRuntime_00476bc1:
    RET 0x4
physicalRuntime_00476bc4:
    MOV ECX,EBP
physicalRuntime_00476bc6:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_00476bcb:
    MOV ESI,EAX
physicalRuntime_00476bcd:
    MOV ECX,ESI
physicalRuntime_00476bcf:
    PUSH dword ptr [EBP + 0x1c4]
physicalRuntime_00476bd5:
    PUSH EBX
physicalRuntime_00476bd6:
    CALL physicalRuntimeDependency00470df0
physicalRuntime_00476bdb:
    FLD dword ptr [EBX]
physicalRuntime_00476bdd:
    FLD ST(0)
physicalRuntime_00476bdf:
    FLD dword ptr [ESI + 0xa8]
physicalRuntime_00476be5:
    FMUL ST(1), ST(0)
physicalRuntime_00476be7:
    FLD dword ptr [EBX + 0xc]
physicalRuntime_00476bea:
    FLD ST(0)
physicalRuntime_00476bec:
    FLD dword ptr [ESI + 0xac]
physicalRuntime_00476bf2:
    FMUL ST(1), ST(0)
physicalRuntime_00476bf4:
    FXCH ST(1)
physicalRuntime_00476bf6:
    FADDP ST(4), ST(0)
physicalRuntime_00476bf8:
    FLD dword ptr [EBX + 0x18]
physicalRuntime_00476bfb:
    FLD ST(0)
physicalRuntime_00476bfd:
    FLD ST(1)
physicalRuntime_00476bff:
    FXCH ST(1)
physicalRuntime_00476c01:
    FMUL dword ptr [ESI + 0xb0]
physicalRuntime_00476c07:
    FADDP ST(6), ST(0)
physicalRuntime_00476c09:
    FLD ST(3)
physicalRuntime_00476c0b:
    FXCH ST(6)
physicalRuntime_00476c0d:
    FSTP dword ptr [ESP]
physicalRuntime_00476c10:
    FLD ST(6)
physicalRuntime_00476c12:
    FMUL dword ptr [ESI + 0xb4]
physicalRuntime_00476c18:
    FXCH ST(6)
physicalRuntime_00476c1a:
    FMUL dword ptr [ESI + 0xb8]
physicalRuntime_00476c20:
    FADDP ST(6), ST(0)
physicalRuntime_00476c22:
    FLD ST(1)
physicalRuntime_00476c24:
    FMUL dword ptr [ESI + 0xbc]
physicalRuntime_00476c2a:
    FADDP ST(6), ST(0)
physicalRuntime_00476c2c:
    FLD ST(6)
physicalRuntime_00476c2e:
    FXCH ST(6)
physicalRuntime_00476c30:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_00476c34:
    FLD ST(3)
physicalRuntime_00476c36:
    FXCH ST(6)
physicalRuntime_00476c38:
    FMUL dword ptr [ESI + 0xc0]
physicalRuntime_00476c3e:
    FXCH ST(6)
physicalRuntime_00476c40:
    FMUL dword ptr [ESI + 0xc4]
physicalRuntime_00476c46:
    FADDP ST(6), ST(0)
physicalRuntime_00476c48:
    FLD dword ptr [ESI + 0xc8]
physicalRuntime_00476c4e:
    FMUL ST(1), ST(0)
physicalRuntime_00476c50:
    FXCH ST(1)
physicalRuntime_00476c52:
    FADDP ST(6), ST(0)
physicalRuntime_00476c54:
    FXCH ST(5)
physicalRuntime_00476c56:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_00476c5a:
    FLD dword ptr [ESI + 0xcc]
physicalRuntime_00476c60:
    FMUL ST(6), ST(0)
physicalRuntime_00476c62:
    FXCH ST(6)
physicalRuntime_00476c64:
    FADD dword ptr [EBX + 0x24]
physicalRuntime_00476c67:
    FXCH ST(3)
physicalRuntime_00476c69:
    FMUL dword ptr [ESI + 0xd0]
physicalRuntime_00476c6f:
    FADDP ST(3), ST(0)
physicalRuntime_00476c71:
    FMUL dword ptr [ESI + 0xd4]
physicalRuntime_00476c77:
    FADDP ST(2), ST(0)
physicalRuntime_00476c79:
    FXCH ST(1)
physicalRuntime_00476c7b:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_00476c7f:
    FLD dword ptr [EBX + 0x4]
physicalRuntime_00476c82:
    FLD ST(0)
physicalRuntime_00476c84:
    FMULP ST(3), ST(0)
physicalRuntime_00476c86:
    FLD dword ptr [EBX + 0x10]
physicalRuntime_00476c89:
    FLD ST(0)
physicalRuntime_00476c8b:
    FMULP ST(3), ST(0)
physicalRuntime_00476c8d:
    FXCH ST(2)
physicalRuntime_00476c8f:
    FADDP ST(3), ST(0)
physicalRuntime_00476c91:
    FLD ST(1)
physicalRuntime_00476c93:
    FLD dword ptr [EBX + 0x1c]
physicalRuntime_00476c96:
    FLD ST(0)
physicalRuntime_00476c98:
    FMUL dword ptr [ESI + 0xb0]
physicalRuntime_00476c9e:
    FADDP ST(5), ST(0)
physicalRuntime_00476ca0:
    FLD ST(3)
physicalRuntime_00476ca2:
    FXCH ST(5)
physicalRuntime_00476ca4:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_00476ca8:
    FLD ST(2)
physicalRuntime_00476caa:
    FMUL dword ptr [ESI + 0xb4]
physicalRuntime_00476cb0:
    FXCH ST(5)
physicalRuntime_00476cb2:
    FMUL dword ptr [ESI + 0xb8]
physicalRuntime_00476cb8:
    FADDP ST(5), ST(0)
physicalRuntime_00476cba:
    FLD ST(0)
physicalRuntime_00476cbc:
    FMUL dword ptr [ESI + 0xbc]
physicalRuntime_00476cc2:
    FADDP ST(5), ST(0)
physicalRuntime_00476cc4:
    FLD ST(2)
physicalRuntime_00476cc6:
    FXCH ST(5)
physicalRuntime_00476cc8:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_00476ccc:
    FXCH ST(2)
physicalRuntime_00476cce:
    FMUL st(0), ST(6)
physicalRuntime_00476cd0:
    FXCH ST(4)
physicalRuntime_00476cd2:
    FMUL dword ptr [ESI + 0xc0]
physicalRuntime_00476cd8:
    FLD dword ptr [ESI + 0xc4]
physicalRuntime_00476cde:
    FMUL ST(2), ST(0)
physicalRuntime_00476ce0:
    FXCH ST(2)
physicalRuntime_00476ce2:
    FADDP ST(1), ST(0)
physicalRuntime_00476ce4:
    FLD ST(2)
physicalRuntime_00476ce6:
    FMUL st(0), ST(6)
physicalRuntime_00476ce8:
    FADDP ST(1), ST(0)
physicalRuntime_00476cea:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_00476cee:
    FXCH ST(3)
physicalRuntime_00476cf0:
    FADD dword ptr [EBX + 0x28]
physicalRuntime_00476cf3:
    FXCH ST(2)
physicalRuntime_00476cf5:
    FMUL dword ptr [ESI + 0xd0]
physicalRuntime_00476cfb:
    FADDP ST(2), ST(0)
physicalRuntime_00476cfd:
    FMUL dword ptr [ESI + 0xd4]
physicalRuntime_00476d03:
    FADDP ST(1), ST(0)
physicalRuntime_00476d05:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_00476d09:
    FLD dword ptr [EBX + 0x8]
physicalRuntime_00476d0c:
    FLD dword ptr [EBX + 0x14]
physicalRuntime_00476d0f:
    FMUL ST(2), ST(0)
physicalRuntime_00476d11:
    FLD dword ptr [ESI + 0xa8]
physicalRuntime_00476d17:
    FMUL st(0), ST(2)
physicalRuntime_00476d19:
    FLD dword ptr [ESI + 0xac]
physicalRuntime_00476d1f:
    FMUL st(0), ST(2)
physicalRuntime_00476d21:
    FADDP ST(1), ST(0)
physicalRuntime_00476d23:
    FLD dword ptr [EBX + 0x20]
physicalRuntime_00476d26:
    FMUL ST(5), ST(0)
physicalRuntime_00476d28:
    FLD dword ptr [ESI + 0xb0]
physicalRuntime_00476d2e:
    FMUL st(0), ST(1)
physicalRuntime_00476d30:
    FADDP ST(2), ST(0)
physicalRuntime_00476d32:
    FXCH ST(1)
physicalRuntime_00476d34:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_00476d38:
    FLD dword ptr [ESI + 0xb4]
physicalRuntime_00476d3e:
    FMUL st(0), ST(3)
physicalRuntime_00476d40:
    FLD dword ptr [ESI + 0xb8]
physicalRuntime_00476d46:
    FMUL st(0), ST(3)
physicalRuntime_00476d48:
    FADDP ST(1), ST(0)
physicalRuntime_00476d4a:
    FLD dword ptr [ESI + 0xbc]
physicalRuntime_00476d50:
    FMUL st(0), ST(2)
physicalRuntime_00476d52:
    FADDP ST(1), ST(0)
physicalRuntime_00476d54:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_00476d58:
    FLD dword ptr [ESI + 0xc0]
physicalRuntime_00476d5e:
    FMUL st(0), ST(3)
physicalRuntime_00476d60:
    FADDP ST(4), ST(0)
physicalRuntime_00476d62:
    FXCH ST(4)
physicalRuntime_00476d64:
    FADDP ST(3), ST(0)
physicalRuntime_00476d66:
    FXCH ST(2)
physicalRuntime_00476d68:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_00476d6c:
    FMULP ST(3), ST(0)
physicalRuntime_00476d6e:
    FXCH ST(2)
physicalRuntime_00476d70:
    FADD dword ptr [EBX + 0x2c]
physicalRuntime_00476d73:
    FXCH ST(2)
physicalRuntime_00476d75:
    FMUL dword ptr [ESI + 0xd0]
physicalRuntime_00476d7b:
    FADDP ST(2), ST(0)
physicalRuntime_00476d7d:
    FMUL dword ptr [ESI + 0xd4]
physicalRuntime_00476d83:
    FADDP ST(1), ST(0)
physicalRuntime_00476d85:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_00476d89:
    MOV EAX,dword ptr [ESP]
physicalRuntime_00476d8c:
    MOV EDX,dword ptr [ESP + 0x4]
physicalRuntime_00476d90:
    MOV ESI,dword ptr [ESP + 0x8]
physicalRuntime_00476d94:
    MOV dword ptr [EBX],EAX
physicalRuntime_00476d96:
    MOV EAX,dword ptr [ESP + 0xc]
physicalRuntime_00476d9a:
    MOV dword ptr [EBX + 0x4],EDX
physicalRuntime_00476d9d:
    MOV dword ptr [EBX + 0x8],ESI
physicalRuntime_00476da0:
    MOV dword ptr [EBX + 0xc],EAX
physicalRuntime_00476da3:
    MOV EAX,dword ptr [ESP + 0x10]
physicalRuntime_00476da7:
    MOV dword ptr [EBX + 0x10],EAX
physicalRuntime_00476daa:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_00476dae:
    MOV dword ptr [EBX + 0x14],EAX
physicalRuntime_00476db1:
    MOV EAX,dword ptr [ESP + 0x18]
physicalRuntime_00476db5:
    MOV dword ptr [EBX + 0x18],EAX
physicalRuntime_00476db8:
    MOV EAX,dword ptr [ESP + 0x1c]
physicalRuntime_00476dbc:
    MOV dword ptr [EBX + 0x1c],EAX
physicalRuntime_00476dbf:
    MOV EAX,dword ptr [ESP + 0x20]
physicalRuntime_00476dc3:
    MOV dword ptr [EBX + 0x20],EAX
physicalRuntime_00476dc6:
    MOV EAX,dword ptr [ESP + 0x24]
physicalRuntime_00476dca:
    MOV dword ptr [EBX + 0x24],EAX
physicalRuntime_00476dcd:
    MOV EAX,dword ptr [ESP + 0x28]
physicalRuntime_00476dd1:
    MOV dword ptr [EBX + 0x28],EAX
physicalRuntime_00476dd4:
    MOV EAX,dword ptr [ESP + 0x2c]
physicalRuntime_00476dd8:
    MOV dword ptr [EBX + 0x2c],EAX
physicalRuntime_00476ddb:
    FLD dword ptr [EBX]
physicalRuntime_00476ddd:
    FMUL dword ptr [EBP + 0x198]
physicalRuntime_00476de3:
    FADD dword ptr [EBX + 0x24]
physicalRuntime_00476de6:
    FLD dword ptr [EBX + 0xc]
physicalRuntime_00476de9:
    FMUL dword ptr [EBP + 0x19c]
physicalRuntime_00476def:
    FADDP ST(1), ST(0)
physicalRuntime_00476df1:
    FLD dword ptr [EBX + 0x18]
physicalRuntime_00476df4:
    FMUL dword ptr [EBP + 0x1a0]
physicalRuntime_00476dfa:
    FADDP ST(1), ST(0)
physicalRuntime_00476dfc:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_00476e00:
    FLD dword ptr [EBX + 0x4]
physicalRuntime_00476e03:
    FMUL dword ptr [EBP + 0x198]
physicalRuntime_00476e09:
    FADD dword ptr [EBX + 0x28]
physicalRuntime_00476e0c:
    FLD dword ptr [EBX + 0x10]
physicalRuntime_00476e0f:
    FMUL dword ptr [EBP + 0x19c]
physicalRuntime_00476e15:
    FADDP ST(1), ST(0)
physicalRuntime_00476e17:
    FLD dword ptr [EBX + 0x1c]
physicalRuntime_00476e1a:
    FMUL dword ptr [EBP + 0x1a0]
physicalRuntime_00476e20:
    FADDP ST(1), ST(0)
physicalRuntime_00476e22:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_00476e26:
    FLD dword ptr [EBX + 0x8]
physicalRuntime_00476e29:
    FMUL dword ptr [EBP + 0x198]
physicalRuntime_00476e2f:
    FADD dword ptr [EBX + 0x2c]
physicalRuntime_00476e32:
    FLD dword ptr [EBX + 0x14]
physicalRuntime_00476e35:
    FMUL dword ptr [EBP + 0x19c]
physicalRuntime_00476e3b:
    FADDP ST(1), ST(0)
physicalRuntime_00476e3d:
    FLD dword ptr [EBX + 0x20]
physicalRuntime_00476e40:
    FMUL dword ptr [EBP + 0x1a0]
physicalRuntime_00476e46:
    FADDP ST(1), ST(0)
physicalRuntime_00476e48:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_00476e4c:
    MOV EAX,dword ptr [ESP + 0x54]
physicalRuntime_00476e50:
    MOV dword ptr [EBP + 0x180],EAX
physicalRuntime_00476e56:
    MOV EDX,dword ptr [ESP + 0x58]
physicalRuntime_00476e5a:
    MOV dword ptr [EBP + 0x184],EDX
physicalRuntime_00476e60:
    MOV ESI,dword ptr [ESP + 0x5c]
physicalRuntime_00476e64:
    MOV dword ptr [EBP + 0x188],ESI
physicalRuntime_00476e6a:
    FLD dword ptr [EBX]
physicalRuntime_00476e6c:
    FMUL dword ptr [EBP + 0x1a4]
physicalRuntime_00476e72:
    FLD dword ptr [EBX + 0xc]
physicalRuntime_00476e75:
    FMUL dword ptr [EBP + 0x1a8]
physicalRuntime_00476e7b:
    FADDP ST(1), ST(0)
physicalRuntime_00476e7d:
    FLD dword ptr [EBX + 0x18]
physicalRuntime_00476e80:
    FMUL dword ptr [EBP + 0x1ac]
physicalRuntime_00476e86:
    FADDP ST(1), ST(0)
physicalRuntime_00476e88:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_00476e8c:
    FLD dword ptr [EBX + 0x4]
physicalRuntime_00476e8f:
    FMUL dword ptr [EBP + 0x1a4]
physicalRuntime_00476e95:
    FLD dword ptr [EBX + 0x10]
physicalRuntime_00476e98:
    FMUL dword ptr [EBP + 0x1a8]
physicalRuntime_00476e9e:
    FADDP ST(1), ST(0)
physicalRuntime_00476ea0:
    FLD dword ptr [EBX + 0x1c]
physicalRuntime_00476ea3:
    FMUL dword ptr [EBP + 0x1ac]
physicalRuntime_00476ea9:
    FADDP ST(1), ST(0)
physicalRuntime_00476eab:
    FSTP dword ptr [ESP + 0x4c]
physicalRuntime_00476eaf:
    FLD dword ptr [EBX + 0x8]
physicalRuntime_00476eb2:
    FMUL dword ptr [EBP + 0x1a4]
physicalRuntime_00476eb8:
    FLD dword ptr [EBX + 0x14]
physicalRuntime_00476ebb:
    FMUL dword ptr [EBP + 0x1a8]
physicalRuntime_00476ec1:
    FADDP ST(1), ST(0)
physicalRuntime_00476ec3:
    FLD dword ptr [EBX + 0x20]
physicalRuntime_00476ec6:
    FMUL dword ptr [EBP + 0x1ac]
physicalRuntime_00476ecc:
    FADDP ST(1), ST(0)
physicalRuntime_00476ece:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_00476ed2:
    MOV EBX,dword ptr [ESP + 0x48]
physicalRuntime_00476ed6:
    MOV dword ptr [EBP + 0x18c],EBX
physicalRuntime_00476edc:
    MOV EAX,dword ptr [ESP + 0x4c]
physicalRuntime_00476ee0:
    MOV dword ptr [EBP + 0x190],EAX
physicalRuntime_00476ee6:
    MOV EAX,dword ptr [ESP + 0x50]
physicalRuntime_00476eea:
    MOV dword ptr [EBP + 0x194],EAX
physicalRuntime_00476ef0:
    ADD ESP,0x60
physicalRuntime_00476ef3:
    POP EBX
physicalRuntime_00476ef4:
    POP EBP
physicalRuntime_00476ef5:
    POP ESI
physicalRuntime_00476ef6:
    RET 0x4
