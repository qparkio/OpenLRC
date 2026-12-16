//Complete original004a4950; recovery\native\output\garage_physical_runtime_helper_owners\function_004a4950.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a4950:
    PUSH EDI
physicalRuntime_004a4951:
    PUSH EBP
physicalRuntime_004a4952:
    PUSH EBX
physicalRuntime_004a4953:
    SUB ESP,0x80
physicalRuntime_004a4959:
    MOV EBX,ECX
physicalRuntime_004a495b:
    MOV EBP,dword ptr [ESP + 0x90]
physicalRuntime_004a4962:
    FLD dword ptr [EBP]
physicalRuntime_004a4965:
    FCOM dword ptr [physicalRuntimeConstant008fb024]
physicalRuntime_004a496b:
    FNSTSW AX
physicalRuntime_004a496d:
    SAHF
physicalRuntime_004a496e:
    JZ physicalRuntime_004a4bd0
physicalRuntime_004a4974:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_004a4977:
    FXCH ST(1)
physicalRuntime_004a4979:
    FPATAN
physicalRuntime_004a497b:
    LEA EDI,[ESP + 0x7c]
physicalRuntime_004a497f:
    XOR ECX,ECX
physicalRuntime_004a4981:
    FSUBR qword ptr [physicalRuntimeConstant008fad10]
physicalRuntime_004a4987:
    LEA EBP,[ESP + 0x78]
physicalRuntime_004a498b:
    LEA EAX,[ESP + 0x74]
physicalRuntime_004a498f:
    FSINCOS
physicalRuntime_004a4991:
    FLD dword ptr [physicalRuntimeConstant008fb024]
physicalRuntime_004a4997:
    FLD ST(0)
physicalRuntime_004a4999:
    FMUL st(0), ST(3)
physicalRuntime_004a499b:
    FLD dword ptr [physicalRuntimeConstant008fb02c]
physicalRuntime_004a49a1:
    FMUL ST(4), ST(0)
physicalRuntime_004a49a3:
    FLD ST(0)
physicalRuntime_004a49a5:
    FSUB st(0), ST(4)
physicalRuntime_004a49a7:
    FMUL ST(3), ST(0)
physicalRuntime_004a49a9:
    FLD ST(3)
physicalRuntime_004a49ab:
    FADD st(0), ST(5)
physicalRuntime_004a49ad:
    FLD ST(6)
physicalRuntime_004a49af:
    FADD st(0), ST(5)
physicalRuntime_004a49b1:
    FXCH ST(1)
physicalRuntime_004a49b3:
    FST dword ptr [ESP]
physicalRuntime_004a49b6:
    FXCH ST(2)
physicalRuntime_004a49b8:
    FMUL st(0), ST(3)
physicalRuntime_004a49ba:
    FADDP ST(6), ST(0)
physicalRuntime_004a49bc:
    FXCH ST(1)
physicalRuntime_004a49be:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_004a49c2:
    FLD ST(3)
physicalRuntime_004a49c4:
    FSUB st(0), ST(3)
physicalRuntime_004a49c6:
    FST dword ptr [ESP + 0x5c]
physicalRuntime_004a49ca:
    FXCH ST(3)
physicalRuntime_004a49cc:
    FADD st(0), ST(4)
physicalRuntime_004a49ce:
    FXCH ST(6)
physicalRuntime_004a49d0:
    FSUBP ST(4), ST(0)
physicalRuntime_004a49d2:
    FST dword ptr [ESP + 0x68]
physicalRuntime_004a49d6:
    FXCH ST(5)
physicalRuntime_004a49d8:
    FST dword ptr [ESP + 0x4]
physicalRuntime_004a49dc:
    FST dword ptr [ESP + 0x54]
physicalRuntime_004a49e0:
    FXCH ST(4)
physicalRuntime_004a49e2:
    FST dword ptr [ESP + 0x8]
physicalRuntime_004a49e6:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_004a49ea:
    FXCH ST(1)
physicalRuntime_004a49ec:
    FST dword ptr [ESP + 0x6c]
physicalRuntime_004a49f0:
    FXCH ST(2)
physicalRuntime_004a49f2:
    FST dword ptr [ESP + 0xc]
physicalRuntime_004a49f6:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_004a49fa:
    FXCH ST(2)
physicalRuntime_004a49fc:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_004a4a00:
    FLD dword ptr [ESP]
physicalRuntime_004a4a03:
    FST dword ptr [ESP + 0x70]
physicalRuntime_004a4a07:
    MOV dword ptr [EDI],ECX
physicalRuntime_004a4a09:
    MOV dword ptr [EBP],ECX
physicalRuntime_004a4a0c:
    MOV dword ptr [EAX],ECX
physicalRuntime_004a4a0e:
    FLD dword ptr [physicalRuntimeConstant008fb024]
physicalRuntime_004a4a14:
    FLD ST(0)
physicalRuntime_004a4a16:
    FMUL st(0), ST(3)
physicalRuntime_004a4a18:
    FST dword ptr [ESP + 0x10]
physicalRuntime_004a4a1c:
    FLD ST(1)
physicalRuntime_004a4a1e:
    FMUL st(0), ST(6)
physicalRuntime_004a4a20:
    FLD ST(0)
physicalRuntime_004a4a22:
    FADDP ST(2), ST(0)
physicalRuntime_004a4a24:
    FXCH ST(5)
physicalRuntime_004a4a26:
    FMUL ST(6), ST(0)
physicalRuntime_004a4a28:
    FLD dword ptr [physicalRuntimeConstant008fb028]
physicalRuntime_004a4a2e:
    FMUL st(0), ST(4)
physicalRuntime_004a4a30:
    FADDP ST(2), ST(0)
physicalRuntime_004a4a32:
    FXCH ST(1)
physicalRuntime_004a4a34:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_004a4a38:
    FLD ST(1)
physicalRuntime_004a4a3a:
    FMULP ST(3), ST(0)
physicalRuntime_004a4a3c:
    FLD ST(0)
physicalRuntime_004a4a3e:
    FMUL st(0), ST(4)
physicalRuntime_004a4a40:
    FADD st(0), ST(5)
physicalRuntime_004a4a42:
    FADD st(0), ST(3)
physicalRuntime_004a4a44:
    FXCH ST(2)
physicalRuntime_004a4a46:
    FADD ST(5), ST(0)
physicalRuntime_004a4a48:
    MOV ECX,dword ptr [ESP + 0x14]
physicalRuntime_004a4a4c:
    FXCH ST(2)
physicalRuntime_004a4a4e:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_004a4a52:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004a4a56:
    FADD ST(6), ST(0)
physicalRuntime_004a4a58:
    FXCH ST(3)
physicalRuntime_004a4a5a:
    FADD ST(6), ST(0)
physicalRuntime_004a4a5c:
    FXCH ST(3)
physicalRuntime_004a4a5e:
    FADDP ST(5), ST(0)
physicalRuntime_004a4a60:
    FXCH ST(5)
physicalRuntime_004a4a62:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_004a4a66:
    FXCH ST(1)
physicalRuntime_004a4a68:
    FADDP ST(3), ST(0)
physicalRuntime_004a4a6a:
    FLD ST(0)
physicalRuntime_004a4a6c:
    FXCH ST(3)
physicalRuntime_004a4a6e:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_004a4a72:
    FLD ST(0)
physicalRuntime_004a4a74:
    FMUL st(0), ST(2)
physicalRuntime_004a4a76:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_004a4a7a:
    FMUL ST(4), ST(0)
physicalRuntime_004a4a7c:
    FLD ST(1)
physicalRuntime_004a4a7e:
    FXCH ST(5)
physicalRuntime_004a4a80:
    FST dword ptr [ESP + 0x10]
physicalRuntime_004a4a84:
    FADDP ST(5), ST(0)
physicalRuntime_004a4a86:
    FMUL st(0), ST(5)
physicalRuntime_004a4a88:
    FLD dword ptr [physicalRuntimeConstant008fb028]
physicalRuntime_004a4a8e:
    FXCH ST(1)
physicalRuntime_004a4a90:
    FADD st(0), ST(2)
physicalRuntime_004a4a92:
    FXCH ST(4)
physicalRuntime_004a4a94:
    FMUL st(0), ST(6)
physicalRuntime_004a4a96:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_004a4a9a:
    FMUL ST(2), ST(0)
physicalRuntime_004a4a9c:
    FXCH ST(2)
physicalRuntime_004a4a9e:
    FADDP ST(6), ST(0)
physicalRuntime_004a4aa0:
    FXCH ST(5)
physicalRuntime_004a4aa2:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_004a4aa6:
    FLD ST(2)
physicalRuntime_004a4aa8:
    FMUL st(0), ST(1)
physicalRuntime_004a4aaa:
    FADD ST(4), ST(0)
physicalRuntime_004a4aac:
    FXCH ST(2)
physicalRuntime_004a4aae:
    FADD st(0), ST(3)
physicalRuntime_004a4ab0:
    FXCH ST(4)
physicalRuntime_004a4ab2:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_004a4ab6:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004a4aba:
    FADD ST(5), ST(0)
physicalRuntime_004a4abc:
    FXCH ST(2)
physicalRuntime_004a4abe:
    FADD ST(5), ST(0)
physicalRuntime_004a4ac0:
    FXCH ST(2)
physicalRuntime_004a4ac2:
    FADDP ST(4), ST(0)
physicalRuntime_004a4ac4:
    FXCH ST(4)
physicalRuntime_004a4ac6:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_004a4aca:
    FADDP ST(2), ST(0)
physicalRuntime_004a4acc:
    FLD ST(0)
physicalRuntime_004a4ace:
    FXCH ST(2)
physicalRuntime_004a4ad0:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_004a4ad4:
    FXCH ST(1)
physicalRuntime_004a4ad6:
    FMUL st(0), ST(2)
physicalRuntime_004a4ad8:
    FLD ST(1)
physicalRuntime_004a4ada:
    FXCH ST(1)
physicalRuntime_004a4adc:
    FST dword ptr [ESP + 0x10]
physicalRuntime_004a4ae0:
    FXCH ST(3)
physicalRuntime_004a4ae2:
    FMUL st(0), ST(4)
physicalRuntime_004a4ae4:
    FLD dword ptr [ESP]
physicalRuntime_004a4ae7:
    FMUL ST(2), ST(0)
physicalRuntime_004a4ae9:
    FLD ST(2)
physicalRuntime_004a4aeb:
    FADDP ST(5), ST(0)
physicalRuntime_004a4aed:
    FXCH ST(1)
physicalRuntime_004a4aef:
    FADD st(0), ST(2)
physicalRuntime_004a4af1:
    FXCH ST(5)
physicalRuntime_004a4af3:
    FMULP ST(1), ST(0)
physicalRuntime_004a4af5:
    FLD dword ptr [physicalRuntimeConstant008fb028]
physicalRuntime_004a4afb:
    FXCH ST(2)
physicalRuntime_004a4afd:
    FADD st(0), ST(3)
physicalRuntime_004a4aff:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_004a4b03:
    FMUL ST(3), ST(0)
physicalRuntime_004a4b05:
    FXCH ST(3)
physicalRuntime_004a4b07:
    FADDP ST(5), ST(0)
physicalRuntime_004a4b09:
    FXCH ST(4)
physicalRuntime_004a4b0b:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_004a4b0f:
    FXCH ST(2)
physicalRuntime_004a4b11:
    FMULP ST(1), ST(0)
physicalRuntime_004a4b13:
    FADD ST(3), ST(0)
physicalRuntime_004a4b15:
    FXCH ST(3)
physicalRuntime_004a4b17:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_004a4b1b:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004a4b1f:
    FADD ST(1), ST(0)
physicalRuntime_004a4b21:
    FXCH ST(1)
physicalRuntime_004a4b23:
    FADD st(0), ST(3)
physicalRuntime_004a4b25:
    FXCH ST(1)
physicalRuntime_004a4b27:
    FADDP ST(2), ST(0)
physicalRuntime_004a4b29:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_004a4b2d:
    FADDP ST(1), ST(0)
physicalRuntime_004a4b2f:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_004a4b33:
    MOV dword ptr [ESP + 0x50],ECX
physicalRuntime_004a4b37:
    MOV ECX,dword ptr [ESP + 0x18]
physicalRuntime_004a4b3b:
    MOV dword ptr [ESP + 0x54],ECX
physicalRuntime_004a4b3f:
    MOV ECX,dword ptr [ESP + 0x1c]
physicalRuntime_004a4b43:
    MOV dword ptr [ESP + 0x58],ECX
physicalRuntime_004a4b47:
    MOV ECX,dword ptr [ESP + 0x20]
physicalRuntime_004a4b4b:
    MOV dword ptr [ESP + 0x5c],ECX
physicalRuntime_004a4b4f:
    MOV ECX,dword ptr [ESP + 0x24]
physicalRuntime_004a4b53:
    MOV dword ptr [ESP + 0x60],ECX
physicalRuntime_004a4b57:
    MOV ECX,dword ptr [ESP + 0x28]
physicalRuntime_004a4b5b:
    MOV dword ptr [ESP + 0x64],ECX
physicalRuntime_004a4b5f:
    MOV ECX,dword ptr [ESP + 0x2c]
physicalRuntime_004a4b63:
    MOV dword ptr [ESP + 0x68],ECX
physicalRuntime_004a4b67:
    MOV ECX,dword ptr [ESP + 0x30]
physicalRuntime_004a4b6b:
    MOV dword ptr [ESP + 0x6c],ECX
physicalRuntime_004a4b6f:
    MOV ECX,dword ptr [ESP + 0x34]
physicalRuntime_004a4b73:
    MOV dword ptr [ESP + 0x70],ECX
physicalRuntime_004a4b77:
    MOV ECX,dword ptr [ESP + 0x38]
physicalRuntime_004a4b7b:
    MOV dword ptr [ESP + 0x74],ECX
physicalRuntime_004a4b7f:
    MOV ECX,dword ptr [ESP + 0x3c]
physicalRuntime_004a4b83:
    MOV dword ptr [ESP + 0x78],ECX
physicalRuntime_004a4b87:
    MOV ECX,dword ptr [ESP + 0x40]
physicalRuntime_004a4b8b:
    MOV dword ptr [ESP + 0x7c],ECX
physicalRuntime_004a4b8f:
    MOV ECX,dword ptr [EDX]
physicalRuntime_004a4b91:
    MOV dword ptr [EAX],ECX
physicalRuntime_004a4b93:
    MOV EAX,dword ptr [EDX + 0x4]
physicalRuntime_004a4b96:
    MOV ECX,EBX
physicalRuntime_004a4b98:
    MOV dword ptr [EBP],EAX
physicalRuntime_004a4b9b:
    MOV EDX,dword ptr [EDX + 0x8]
physicalRuntime_004a4b9e:
    MOV dword ptr [EDI],EDX
physicalRuntime_004a4ba0:
    MOV EBP,dword ptr [EBX]
physicalRuntime_004a4ba2:
    CALL dword ptr [EBP + 0x7c]
physicalRuntime_004a4ba5:
    XOR EAX,EAX
physicalRuntime_004a4ba7:
    LEA EBP,[ESP + 0x50]
physicalRuntime_004a4bab:
    LEA EDX,[ESP + 0x44]
physicalRuntime_004a4baf:
    MOV dword ptr [ESP + 0x44],EAX
physicalRuntime_004a4bb3:
    MOV ECX,EBX
physicalRuntime_004a4bb5:
    MOV dword ptr [ESP + 0x48],EAX
physicalRuntime_004a4bb9:
    MOV dword ptr [ESP + 0x4c],EAX
physicalRuntime_004a4bbd:
    PUSH EDX
physicalRuntime_004a4bbe:
    PUSH EBP
physicalRuntime_004a4bbf:
    CALL physicalRuntimeDependency004864e8
physicalRuntime_004a4bc4:
    ADD ESP,0x80
physicalRuntime_004a4bca:
    POP EBX
physicalRuntime_004a4bcb:
    POP EBP
physicalRuntime_004a4bcc:
    POP EDI
physicalRuntime_004a4bcd:
    RET 0x4
physicalRuntime_004a4bd0:
    FSTP ST(0)
physicalRuntime_004a4bd2:
    MOV dword ptr [ESP + 0x50],0xbf800000
physicalRuntime_004a4bda:
    XOR EAX,EAX
physicalRuntime_004a4bdc:
    MOV EBP,0x3f800000
physicalRuntime_004a4be1:
    MOV dword ptr [ESP + 0x54],EAX
physicalRuntime_004a4be5:
    LEA EDI,[ESP + 0x7c]
physicalRuntime_004a4be9:
    MOV dword ptr [ESP + 0x58],EAX
physicalRuntime_004a4bed:
    MOV dword ptr [ESP + 0x5c],EAX
physicalRuntime_004a4bf1:
    MOV dword ptr [ESP + 0x60],EBP
physicalRuntime_004a4bf5:
    MOV dword ptr [ESP + 0x64],EAX
physicalRuntime_004a4bf9:
    MOV dword ptr [ESP + 0x68],EAX
physicalRuntime_004a4bfd:
    MOV dword ptr [ESP + 0x6c],EAX
physicalRuntime_004a4c01:
    MOV dword ptr [ESP + 0x70],EBP
physicalRuntime_004a4c05:
    LEA EAX,[ESP + 0x74]
physicalRuntime_004a4c09:
    LEA EBP,[ESP + 0x78]
physicalRuntime_004a4c0d:
    JMP physicalRuntime_004a4b8f
