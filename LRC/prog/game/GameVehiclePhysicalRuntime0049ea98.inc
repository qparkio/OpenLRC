//Complete original0049ea98; recovery\native\output\garage_physical_lifecycle_tables\function_0049ea98.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0049ea98:
    PUSH EDI
physicalRuntime_0049ea99:
    PUSH ESI
physicalRuntime_0049ea9a:
    PUSH EBP
physicalRuntime_0049ea9b:
    PUSH EBX
physicalRuntime_0049ea9c:
    SUB ESP,0x94
physicalRuntime_0049eaa2:
    MOV EDI,ECX
physicalRuntime_0049eaa4:
    MOV EBP,dword ptr [ESP + 0xac]
physicalRuntime_0049eaab:
    MOV EAX,dword ptr [ESP + 0xb0]
physicalRuntime_0049eab2:
    MOV EDX,dword ptr [ESP + 0xb4]
physicalRuntime_0049eab9:
    MOV EBX,dword ptr [ESP + 0xe4]
physicalRuntime_0049eac0:
    FLDZ
physicalRuntime_0049eac2:
    FLDZ
physicalRuntime_0049eac4:
    FLD dword ptr [EBX]
physicalRuntime_0049eac6:
    FLDZ
physicalRuntime_0049eac8:
    FXCH ST(1)
physicalRuntime_0049eaca:
    FST dword ptr [ESP + 0x54]
physicalRuntime_0049eace:
    FLD dword ptr [EBX + 0x4]
physicalRuntime_0049ead1:
    FST dword ptr [ESP + 0x50]
physicalRuntime_0049ead5:
    FLD dword ptr [EBX + 0x8]
physicalRuntime_0049ead8:
    FST dword ptr [ESP + 0x4c]
physicalRuntime_0049eadc:
    LEA EBX,[EBP + EBP*0x1]
physicalRuntime_0049eae0:
    ADD EBX,EBX
physicalRuntime_0049eae2:
    SUB EBX,EBP
physicalRuntime_0049eae4:
    LEA EBX,[EBP + EBX*0x4]
physicalRuntime_0049eae8:
    LEA ESI,[EBP + EBX*0x4]
physicalRuntime_0049eaec:
    MOV EBP,dword ptr [EDI + 0x1f4]
physicalRuntime_0049eaf2:
    LEA EBX,[EDX + EDX*0x1]
physicalRuntime_0049eaf5:
    ADD EBX,EBX
physicalRuntime_0049eaf7:
    SUB EBX,EDX
physicalRuntime_0049eaf9:
    LEA EBX,[EDX + EBX*0x4]
physicalRuntime_0049eafc:
    LEA EDX,[EDX + EBX*0x4]
physicalRuntime_0049eaff:
    MOV dword ptr [ESP + 0x80],EDX
physicalRuntime_0049eb06:
    MOV EBX,dword ptr [EAX + 0x1f4]
physicalRuntime_0049eb0c:
    MOV EAX,dword ptr [EBP + ESI*0x8 + 0xe4]
physicalRuntime_0049eb13:
    FXCH ST(5)
physicalRuntime_0049eb15:
    FSTP dword ptr [ESP + 0x74]
physicalRuntime_0049eb19:
    TEST EAX,EAX
physicalRuntime_0049eb1b:
    FXCH ST(3)
physicalRuntime_0049eb1d:
    FSTP dword ptr [ESP + 0x78]
physicalRuntime_0049eb21:
    FXCH ST(1)
physicalRuntime_0049eb23:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_0049eb27:
    JL physicalRuntime_0049ec38
physicalRuntime_0049eb2d:
    LEA EDX,[EAX + EAX*0x4]
physicalRuntime_0049eb30:
    ADD EDX,EDX
physicalRuntime_0049eb32:
    ADD EDX,EDX
physicalRuntime_0049eb34:
    LEA ECX,[EDX + EDX*0x1]
physicalRuntime_0049eb37:
    ADD ECX,ECX
physicalRuntime_0049eb39:
    ADD ECX,ECX
physicalRuntime_0049eb3b:
    ADD ECX,ECX
physicalRuntime_0049eb3d:
    SUB ECX,EDX
physicalRuntime_0049eb3f:
    MOV EDX,dword ptr [EDI + 0x4bc]
physicalRuntime_0049eb45:
    FLD dword ptr [EBP + ESI*0x8 + 0x58]
physicalRuntime_0049eb49:
    FST dword ptr [ESP + 0x74]
physicalRuntime_0049eb4d:
    FLD dword ptr [EBP + ESI*0x8 + 0x5c]
physicalRuntime_0049eb51:
    FXCH ST(1)
physicalRuntime_0049eb53:
    FMUL st(0), ST(0)
physicalRuntime_0049eb55:
    FLD dword ptr [EBP + ESI*0x8 + 0x60]
physicalRuntime_0049eb59:
    FLD ST(2)
physicalRuntime_0049eb5b:
    FMUL st(0), ST(0)
physicalRuntime_0049eb5d:
    FXCH ST(1)
physicalRuntime_0049eb5f:
    FST dword ptr [ESP + 0x78]
physicalRuntime_0049eb63:
    FXCH ST(1)
physicalRuntime_0049eb65:
    FADDP ST(2), ST(0)
physicalRuntime_0049eb67:
    FMUL st(0), ST(0)
physicalRuntime_0049eb69:
    FADDP ST(1), ST(0)
physicalRuntime_0049eb6b:
    FSQRT
physicalRuntime_0049eb6d:
    FCOM dword ptr [physicalRuntimeConstant008faf54]
physicalRuntime_0049eb73:
    FNSTSW AX
physicalRuntime_0049eb75:
    SAHF
physicalRuntime_0049eb76:
    JZ physicalRuntime_0049f4f4
physicalRuntime_0049eb7c:
    FLD dword ptr [ESP + 0x74]
physicalRuntime_0049eb80:
    FDIV st(0), ST(1)
physicalRuntime_0049eb82:
    FXCH ST(1)
physicalRuntime_0049eb84:
    FDIV ST(2), ST(0)
physicalRuntime_0049eb86:
    FXCH ST(1)
physicalRuntime_0049eb88:
    FSTP dword ptr [ESP + 0x74]
physicalRuntime_0049eb8c:
    FLD dword ptr [ESP + 0x78]
physicalRuntime_0049eb90:
    FDIVRP ST(1), ST(0)
physicalRuntime_0049eb92:
    FSTP dword ptr [ESP + 0x78]
physicalRuntime_0049eb96:
    FXCH ST(2)
physicalRuntime_0049eb98:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_0049eb9c:
    MOV EAX,dword ptr [ESP + 0xbc]
physicalRuntime_0049eba3:
    FLD ST(1)
physicalRuntime_0049eba5:
    FXCH ST(3)
physicalRuntime_0049eba7:
    FSTP dword ptr [ESP + 0x88]
physicalRuntime_0049ebae:
    FLD dword ptr [EAX]
physicalRuntime_0049ebb0:
    FSUB dword ptr [EBP + ESI*0x8 + 0x64]
physicalRuntime_0049ebb4:
    FMUL ST(2), ST(0)
physicalRuntime_0049ebb6:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_0049ebb9:
    FSUB dword ptr [EBP + ESI*0x8 + 0x68]
physicalRuntime_0049ebbd:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_0049ebc0:
    FSUB dword ptr [EBP + ESI*0x8 + 0x6c]
physicalRuntime_0049ebc4:
    FLD dword ptr [ESP + 0x78]
physicalRuntime_0049ebc8:
    FLD ST(0)
physicalRuntime_0049ebca:
    FMUL st(0), ST(3)
physicalRuntime_0049ebcc:
    FXCH ST(2)
physicalRuntime_0049ebce:
    FMUL ST(7), ST(0)
physicalRuntime_0049ebd0:
    FXCH ST(2)
physicalRuntime_0049ebd2:
    FSUBP ST(7), ST(0)
physicalRuntime_0049ebd4:
    FMULP ST(3), ST(0)
physicalRuntime_0049ebd6:
    FXCH ST(5)
physicalRuntime_0049ebd8:
    FST dword ptr [ESP + 0x6c]
physicalRuntime_0049ebdc:
    FLD dword ptr [ESP + 0x74]
physicalRuntime_0049ebe0:
    FMUL ST(6), ST(0)
physicalRuntime_0049ebe2:
    FXCH ST(6)
physicalRuntime_0049ebe4:
    FSUBP ST(3), ST(0)
physicalRuntime_0049ebe6:
    FXCH ST(2)
physicalRuntime_0049ebe8:
    FST dword ptr [ESP + 0x78]
physicalRuntime_0049ebec:
    FXCH ST(1)
physicalRuntime_0049ebee:
    FMULP ST(5), ST(0)
physicalRuntime_0049ebf0:
    FXCH ST(3)
physicalRuntime_0049ebf2:
    FSUBP ST(4), ST(0)
physicalRuntime_0049ebf4:
    FXCH ST(3)
physicalRuntime_0049ebf6:
    FST dword ptr [ESP + 0x74]
physicalRuntime_0049ebfa:
    FLD dword ptr [ECX + EDX*0x1 + 0xd4]
physicalRuntime_0049ec01:
    MOV EDX,dword ptr [ESP + 0xe4]
physicalRuntime_0049ec08:
    FMUL dword ptr [ESP + 0xb8]
physicalRuntime_0049ec0f:
    FMUL ST(4), ST(0)
physicalRuntime_0049ec11:
    FMUL ST(3), ST(0)
physicalRuntime_0049ec13:
    FMULP ST(1), ST(0)
physicalRuntime_0049ec15:
    FXCH ST(3)
physicalRuntime_0049ec17:
    FSUBP ST(1), ST(0)
physicalRuntime_0049ec19:
    FST dword ptr [EDX]
physicalRuntime_0049ec1b:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0049ec1f:
    FSUBRP ST(2), ST(0)
physicalRuntime_0049ec21:
    FXCH ST(1)
physicalRuntime_0049ec23:
    FST dword ptr [EDX + 0x4]
physicalRuntime_0049ec26:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_0049ec2d:
    FSUBRP ST(3), ST(0)
physicalRuntime_0049ec2f:
    FXCH ST(2)
physicalRuntime_0049ec31:
    FST dword ptr [EDX + 0x8]
physicalRuntime_0049ec34:
    FXCH ST(2)
physicalRuntime_0049ec36:
    FXCH ST(1)
physicalRuntime_0049ec38:
    FLDZ
physicalRuntime_0049ec3a:
    FLDZ
physicalRuntime_0049ec3c:
    FLDZ
physicalRuntime_0049ec3e:
    FXCH ST(2)
physicalRuntime_0049ec40:
    FSTP dword ptr [ESP + 0x7c]
physicalRuntime_0049ec44:
    MOV EAX,dword ptr [ESP + 0x80]
physicalRuntime_0049ec4b:
    MOV EAX,dword ptr [EBX + EAX*0x8 + 0xe4]
physicalRuntime_0049ec52:
    FSTP dword ptr [ESP + 0x84]
physicalRuntime_0049ec59:
    TEST EAX,EAX
physicalRuntime_0049ec5b:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_0049ec5f:
    JL physicalRuntime_0049ed97
physicalRuntime_0049ec65:
    LEA EAX,[EAX + EAX*0x4]
physicalRuntime_0049ec68:
    ADD EAX,EAX
physicalRuntime_0049ec6a:
    ADD EAX,EAX
physicalRuntime_0049ec6c:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0049ec6f:
    ADD EDX,EDX
physicalRuntime_0049ec71:
    ADD EDX,EDX
physicalRuntime_0049ec73:
    ADD EDX,EDX
physicalRuntime_0049ec75:
    SUB EDX,EAX
physicalRuntime_0049ec77:
    MOV EAX,dword ptr [EDI + 0x4bc]
physicalRuntime_0049ec7d:
    MOV dword ptr [ESP + 0x70],EAX
physicalRuntime_0049ec81:
    MOV EAX,dword ptr [ESP + 0x80]
physicalRuntime_0049ec88:
    FLD dword ptr [EBX + EAX*0x8 + 0x58]
physicalRuntime_0049ec8c:
    FST dword ptr [ESP + 0x7c]
physicalRuntime_0049ec90:
    FLD dword ptr [EBX + EAX*0x8 + 0x5c]
physicalRuntime_0049ec94:
    FXCH ST(1)
physicalRuntime_0049ec96:
    FMUL st(0), ST(0)
physicalRuntime_0049ec98:
    FLD dword ptr [EBX + EAX*0x8 + 0x60]
physicalRuntime_0049ec9c:
    FLD ST(2)
physicalRuntime_0049ec9e:
    FMUL st(0), ST(0)
physicalRuntime_0049eca0:
    FXCH ST(1)
physicalRuntime_0049eca2:
    FST dword ptr [ESP + 0x84]
physicalRuntime_0049eca9:
    FXCH ST(1)
physicalRuntime_0049ecab:
    FADDP ST(2), ST(0)
physicalRuntime_0049ecad:
    FMUL st(0), ST(0)
physicalRuntime_0049ecaf:
    FADDP ST(1), ST(0)
physicalRuntime_0049ecb1:
    FSQRT
physicalRuntime_0049ecb3:
    FCOM dword ptr [physicalRuntimeConstant008faf54]
physicalRuntime_0049ecb9:
    FNSTSW AX
physicalRuntime_0049ecbb:
    SAHF
physicalRuntime_0049ecbc:
    JZ physicalRuntime_0049f517
physicalRuntime_0049ecc2:
    FLD dword ptr [ESP + 0x7c]
physicalRuntime_0049ecc6:
    FDIV st(0), ST(1)
physicalRuntime_0049ecc8:
    FXCH ST(1)
physicalRuntime_0049ecca:
    FDIV ST(2), ST(0)
physicalRuntime_0049eccc:
    FXCH ST(1)
physicalRuntime_0049ecce:
    FSTP dword ptr [ESP + 0x7c]
physicalRuntime_0049ecd2:
    FLD dword ptr [ESP + 0x84]
physicalRuntime_0049ecd9:
    FDIVRP ST(1), ST(0)
physicalRuntime_0049ecdb:
    FSTP dword ptr [ESP + 0x84]
physicalRuntime_0049ece2:
    FXCH ST(2)
physicalRuntime_0049ece4:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_0049ece8:
    MOV EAX,dword ptr [ESP + 0xc0]
physicalRuntime_0049ecef:
    MOV ECX,dword ptr [ESP + 0x80]
physicalRuntime_0049ecf6:
    FXCH ST(2)
physicalRuntime_0049ecf8:
    FSTP dword ptr [ESP + 0x88]
physicalRuntime_0049ecff:
    FLD ST(0)
physicalRuntime_0049ed01:
    FLD dword ptr [EAX]
physicalRuntime_0049ed03:
    FSUB dword ptr [EBX + ECX*0x8 + 0x64]
physicalRuntime_0049ed07:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_0049ed0a:
    FXCH ST(1)
physicalRuntime_0049ed0c:
    FMUL ST(3), ST(0)
physicalRuntime_0049ed0e:
    FXCH ST(1)
physicalRuntime_0049ed10:
    FSUB dword ptr [EBX + ECX*0x8 + 0x68]
physicalRuntime_0049ed14:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_0049ed17:
    FSUB dword ptr [EBX + ECX*0x8 + 0x6c]
physicalRuntime_0049ed1b:
    FMUL ST(3), ST(0)
physicalRuntime_0049ed1d:
    MOV EAX,dword ptr [ESP + 0x70]
physicalRuntime_0049ed21:
    FLD dword ptr [ESP + 0x84]
physicalRuntime_0049ed28:
    FLD ST(0)
physicalRuntime_0049ed2a:
    FMUL st(0), ST(3)
physicalRuntime_0049ed2c:
    FSUBP ST(5), ST(0)
physicalRuntime_0049ed2e:
    FMULP ST(3), ST(0)
physicalRuntime_0049ed30:
    FXCH ST(3)
physicalRuntime_0049ed32:
    FST dword ptr [ESP + 0x60]
physicalRuntime_0049ed36:
    FLD dword ptr [ESP + 0x7c]
physicalRuntime_0049ed3a:
    FMUL ST(4), ST(0)
physicalRuntime_0049ed3c:
    FXCH ST(4)
physicalRuntime_0049ed3e:
    FSUBP ST(3), ST(0)
physicalRuntime_0049ed40:
    FXCH ST(2)
physicalRuntime_0049ed42:
    FST dword ptr [ESP + 0x84]
physicalRuntime_0049ed49:
    FXCH ST(1)
physicalRuntime_0049ed4b:
    FMULP ST(3), ST(0)
physicalRuntime_0049ed4d:
    FXCH ST(3)
physicalRuntime_0049ed4f:
    FSUBP ST(2), ST(0)
physicalRuntime_0049ed51:
    FXCH ST(1)
physicalRuntime_0049ed53:
    FST dword ptr [ESP + 0x7c]
physicalRuntime_0049ed57:
    FLD dword ptr [EDX + EAX*0x1 + 0xd4]
physicalRuntime_0049ed5e:
    MOV EDX,dword ptr [ESP + 0xe4]
physicalRuntime_0049ed65:
    FMUL dword ptr [ESP + 0xb8]
physicalRuntime_0049ed6c:
    FMUL ST(2), ST(0)
physicalRuntime_0049ed6e:
    FMUL ST(3), ST(0)
physicalRuntime_0049ed70:
    FMULP ST(1), ST(0)
physicalRuntime_0049ed72:
    FXCH ST(1)
physicalRuntime_0049ed74:
    FADDP ST(3), ST(0)
physicalRuntime_0049ed76:
    FXCH ST(2)
physicalRuntime_0049ed78:
    FST dword ptr [EDX]
physicalRuntime_0049ed7a:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0049ed7e:
    FADDP ST(2), ST(0)
physicalRuntime_0049ed80:
    FXCH ST(1)
physicalRuntime_0049ed82:
    FST dword ptr [EDX + 0x4]
physicalRuntime_0049ed85:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_0049ed8c:
    FADDP ST(3), ST(0)
physicalRuntime_0049ed8e:
    FXCH ST(2)
physicalRuntime_0049ed90:
    FST dword ptr [EDX + 0x8]
physicalRuntime_0049ed93:
    FXCH ST(2)
physicalRuntime_0049ed95:
    FXCH ST(1)
physicalRuntime_0049ed97:
    MOV EDX,dword ptr [ESP + 0xc4]
physicalRuntime_0049ed9e:
    FLD ST(0)
physicalRuntime_0049eda0:
    FLD ST(2)
physicalRuntime_0049eda2:
    FLD dword ptr [EDX]
physicalRuntime_0049eda4:
    FMUL ST(2), ST(0)
physicalRuntime_0049eda6:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_0049eda9:
    FMUL ST(2), ST(0)
physicalRuntime_0049edab:
    FXCH ST(2)
physicalRuntime_0049edad:
    FADDP ST(3), ST(0)
physicalRuntime_0049edaf:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_0049edb2:
    FLD ST(6)
physicalRuntime_0049edb4:
    FMUL st(0), ST(1)
physicalRuntime_0049edb6:
    FADDP ST(4), ST(0)
physicalRuntime_0049edb8:
    FXCH ST(3)
physicalRuntime_0049edba:
    FST dword ptr [ESP + 0x58]
physicalRuntime_0049edbe:
    FCOMP dword ptr [physicalRuntimeConstant008faf54]
physicalRuntime_0049edc4:
    FNSTSW AX
physicalRuntime_0049edc6:
    SAHF
physicalRuntime_0049edc7:
    JNC physicalRuntime_0049f4c3
physicalRuntime_0049edcd:
    FXCH ST(2)
physicalRuntime_0049edcf:
    FST dword ptr [ESP + 0x8c]
physicalRuntime_0049edd6:
    FLD ST(2)
physicalRuntime_0049edd8:
    FXCH ST(2)
physicalRuntime_0049edda:
    FST dword ptr [ESP + 0x90]
physicalRuntime_0049ede1:
    MOV ECX,dword ptr [ESP + 0xb0]
physicalRuntime_0049ede8:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_0049edec:
    FMUL ST(3), ST(0)
physicalRuntime_0049edee:
    FMUL ST(1), ST(0)
physicalRuntime_0049edf0:
    FXCH ST(3)
physicalRuntime_0049edf2:
    FST dword ptr [ESP + 0x68]
physicalRuntime_0049edf6:
    FXCH ST(3)
physicalRuntime_0049edf8:
    FMULP ST(2), ST(0)
physicalRuntime_0049edfa:
    FXCH ST(2)
physicalRuntime_0049edfc:
    FSUBP ST(4), ST(0)
physicalRuntime_0049edfe:
    FXCH ST(1)
physicalRuntime_0049ee00:
    FST dword ptr [ESP + 0x64]
physicalRuntime_0049ee04:
    FSUBP ST(4), ST(0)
physicalRuntime_0049ee06:
    FSUB ST(4), ST(0)
physicalRuntime_0049ee08:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_0049ee0c:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0049ee0e:
    FXCH ST(1)
physicalRuntime_0049ee10:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_0049ee14:
    FXCH ST(1)
physicalRuntime_0049ee16:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_0049ee1a:
    FXCH ST(1)
physicalRuntime_0049ee1c:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_0049ee20:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_0049ee24:
    FLD ST(0)
physicalRuntime_0049ee26:
    FMUL st(0), ST(2)
physicalRuntime_0049ee28:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_0049ee2c:
    FLD ST(0)
physicalRuntime_0049ee2e:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_0049ee35:
    FMUL ST(1), ST(0)
physicalRuntime_0049ee37:
    FXCH ST(1)
physicalRuntime_0049ee39:
    FADDP ST(3), ST(0)
physicalRuntime_0049ee3b:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_0049ee3f:
    FLD ST(0)
physicalRuntime_0049ee41:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_0049ee48:
    FMUL ST(1), ST(0)
physicalRuntime_0049ee4a:
    FXCH ST(1)
physicalRuntime_0049ee4c:
    FADDP ST(5), ST(0)
physicalRuntime_0049ee4e:
    FXCH ST(4)
physicalRuntime_0049ee50:
    FMUL ST(6), ST(0)
physicalRuntime_0049ee52:
    FMUL ST(2), ST(0)
physicalRuntime_0049ee54:
    FMULP ST(4), ST(0)
physicalRuntime_0049ee56:
    FXCH ST(5)
physicalRuntime_0049ee58:
    FSUBP ST(4), ST(0)
physicalRuntime_0049ee5a:
    FSUBP ST(1), ST(0)
physicalRuntime_0049ee5c:
    FXCH ST(1)
physicalRuntime_0049ee5e:
    FSUBP ST(3), ST(0)
physicalRuntime_0049ee60:
    FXCH ST(1)
physicalRuntime_0049ee62:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_0049ee66:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_0049ee6a:
    FSTP dword ptr [ESP + 0x4c]
physicalRuntime_0049ee6e:
    CALL dword ptr [EAX + 0x90]
physicalRuntime_0049ee74:
    MOVZX EAX,AL
physicalRuntime_0049ee77:
    TEST EAX,EAX
physicalRuntime_0049ee79:
    JZ physicalRuntime_0049ef0f
physicalRuntime_0049ee7f:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_0049ee83:
    FMUL st(0), ST(0)
physicalRuntime_0049ee85:
    MOV EAX,dword ptr [ESP + 0xbc]
physicalRuntime_0049ee8c:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_0049ee90:
    FMUL st(0), ST(0)
physicalRuntime_0049ee92:
    FADDP ST(1), ST(0)
physicalRuntime_0049ee94:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_0049ee98:
    FMUL st(0), ST(0)
physicalRuntime_0049ee9a:
    FADDP ST(1), ST(0)
physicalRuntime_0049ee9c:
    FSQRT
physicalRuntime_0049ee9e:
    MOV EDX,dword ptr [ESP + 0xc0]
physicalRuntime_0049eea5:
    FLD dword ptr [EAX]
physicalRuntime_0049eea7:
    FADD dword ptr [EDX]
physicalRuntime_0049eea9:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_0049eeac:
    FADD dword ptr [EDX + 0x4]
physicalRuntime_0049eeaf:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_0049eeb2:
    FADD dword ptr [EDX + 0x8]
physicalRuntime_0049eeb5:
    FXCH ST(2)
physicalRuntime_0049eeb7:
    FDIV dword ptr [physicalRuntimeConstant008faf58]
physicalRuntime_0049eebd:
    FXCH ST(1)
physicalRuntime_0049eebf:
    FDIV dword ptr [physicalRuntimeConstant008faf58]
physicalRuntime_0049eec5:
    FXCH ST(2)
physicalRuntime_0049eec7:
    FDIV dword ptr [physicalRuntimeConstant008faf58]
physicalRuntime_0049eecd:
    FXCH ST(1)
physicalRuntime_0049eecf:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_0049eed3:
    FXCH ST(1)
physicalRuntime_0049eed5:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_0049eed9:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_0049eedd:
    ADD ESP,-0x10
physicalRuntime_0049eee0:
    MOV EAX,dword ptr [ESP + 0xf4]
physicalRuntime_0049eee7:
    MOV ECX,dword ptr [ESP + 0xc0]
physicalRuntime_0049eeee:
    FLD dword ptr [ESP + 0x68]
physicalRuntime_0049eef2:
    FSTP dword ptr [ESP]
physicalRuntime_0049eef5:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0049eef9:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_0049eefd:
    LEA EAX,[ESP + 0x1c]
physicalRuntime_0049ef01:
    MOV dword ptr [ESP + 0xc],EAX
physicalRuntime_0049ef05:
    CALL Native00483aec
physicalRuntime_0049ef0a:
    JMP physicalRuntime_0049f0d2
physicalRuntime_0049ef0f:
    MOV ECX,dword ptr [ESP + 0xe8]
physicalRuntime_0049ef16:
    CALL physicalRuntimeDependency006b7c8c
physicalRuntime_0049ef1b:
    MOV EAX,dword ptr [EAX + 0x4]
physicalRuntime_0049ef1e:
    TEST EAX,EAX
physicalRuntime_0049ef20:
    MOV dword ptr [ESP + 0x70],EAX
physicalRuntime_0049ef24:
    JL physicalRuntime_0049ef33
physicalRuntime_0049ef26:
    CALL physicalRuntimeDependency006b7c10
physicalRuntime_0049ef2b:
    MOV EDX,dword ptr [ESP + 0x70]
physicalRuntime_0049ef2f:
    CMP EDX,EAX
physicalRuntime_0049ef31:
    JLE physicalRuntime_0049ef5c
physicalRuntime_0049ef33:
    MOV ECX,offset physicalRuntimeText009c9ae4
physicalRuntime_0049ef38:
    MOV EDX,0x5cb
physicalRuntime_0049ef3d:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0049ef42:
    MOV EAX,dword ptr [ESP + 0xe8]
physicalRuntime_0049ef49:
    PUSH EAX
physicalRuntime_0049ef4a:
    MOV EDX,dword ptr [ESP + 0x74]
physicalRuntime_0049ef4e:
    PUSH EDX
physicalRuntime_0049ef4f:
    PUSH offset physicalRuntimeText009ca580
physicalRuntime_0049ef54:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0049ef59:
    ADD ESP,0xc
physicalRuntime_0049ef5c:
    FLD dword ptr [EDI + 0x94]
physicalRuntime_0049ef62:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_0049ef66:
    FCHS
physicalRuntime_0049ef68:
    FCOMP ST(1)
physicalRuntime_0049ef6a:
    FNSTSW AX
physicalRuntime_0049ef6c:
    SAHF
physicalRuntime_0049ef6d:
    JA physicalRuntime_0049ef76
physicalRuntime_0049ef6f:
    FSTP ST(0)
physicalRuntime_0049ef71:
    JMP physicalRuntime_0049f02f
physicalRuntime_0049ef76:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_0049ef7a:
    FADD st(0), ST(1)
physicalRuntime_0049ef7c:
    FCHS
physicalRuntime_0049ef7e:
    FLD dword ptr [EDI + 0x98]
physicalRuntime_0049ef84:
    FSUBRP ST(2), ST(0)
physicalRuntime_0049ef86:
    FDIVRP ST(1), ST(0)
physicalRuntime_0049ef88:
    FST dword ptr [ESP + 0x48]
physicalRuntime_0049ef8c:
    MOV EDX,dword ptr [EDI + 0x3dc]
physicalRuntime_0049ef92:
    MOV ECX,dword ptr [ESP + 0x70]
physicalRuntime_0049ef96:
    FCOMP dword ptr [EDX + ECX*0x4]
physicalRuntime_0049ef99:
    FNSTSW AX
physicalRuntime_0049ef9b:
    SAHF
physicalRuntime_0049ef9c:
    JBE physicalRuntime_0049f02f
physicalRuntime_0049efa2:
    MOV EAX,dword ptr [ESP + 0xbc]
physicalRuntime_0049efa9:
    MOV EDX,dword ptr [ESP + 0xc0]
physicalRuntime_0049efb0:
    LEA ECX,[EDI + 0x3ac]
physicalRuntime_0049efb6:
    FLD dword ptr [EAX]
physicalRuntime_0049efb8:
    FADD dword ptr [EDX]
physicalRuntime_0049efba:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_0049efbd:
    FADD dword ptr [EDX + 0x4]
physicalRuntime_0049efc0:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_0049efc3:
    FADD dword ptr [EDX + 0x8]
physicalRuntime_0049efc6:
    FXCH ST(2)
physicalRuntime_0049efc8:
    FDIV dword ptr [physicalRuntimeConstant008faf58]
physicalRuntime_0049efce:
    FXCH ST(1)
physicalRuntime_0049efd0:
    FDIV dword ptr [physicalRuntimeConstant008faf58]
physicalRuntime_0049efd6:
    FXCH ST(2)
physicalRuntime_0049efd8:
    FDIV dword ptr [physicalRuntimeConstant008faf58]
physicalRuntime_0049efde:
    FXCH ST(1)
physicalRuntime_0049efe0:
    FSTP dword ptr [ESP]
physicalRuntime_0049efe3:
    FXCH ST(1)
physicalRuntime_0049efe5:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0049efe9:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_0049efed:
    ADD ESP,-0x14
physicalRuntime_0049eff0:
    MOV EAX,dword ptr [ESP + 0x84]
physicalRuntime_0049eff7:
    MOV dword ptr [ESP],EAX
physicalRuntime_0049effa:
    LEA EAX,[ESP + 0x14]
physicalRuntime_0049effe:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_0049f002:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0049f006:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_0049f00a:
    LEA EAX,[EDI + 0x168]
physicalRuntime_0049f010:
    MOV dword ptr [ESP + 0xc],EAX
physicalRuntime_0049f014:
    MOV byte ptr [ESP + 0x10],0x0
physicalRuntime_0049f019:
    CALL Native00691640
physicalRuntime_0049f01e:
    MOV EAX,dword ptr [EDI + 0x3dc]
physicalRuntime_0049f024:
    MOV EDX,dword ptr [ESP + 0x70]
physicalRuntime_0049f028:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0049f02c:
    FSTP dword ptr [EAX + EDX*0x4]
physicalRuntime_0049f02f:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_0049f033:
    FMUL st(0), ST(0)
physicalRuntime_0049f035:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_0049f039:
    FMUL st(0), ST(0)
physicalRuntime_0049f03b:
    FADDP ST(1), ST(0)
physicalRuntime_0049f03d:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_0049f041:
    FMUL st(0), ST(0)
physicalRuntime_0049f043:
    FADDP ST(1), ST(0)
physicalRuntime_0049f045:
    FSQRT
physicalRuntime_0049f047:
    FLD dword ptr [EDI + 0x9c]
physicalRuntime_0049f04d:
    FCOM ST(1)
physicalRuntime_0049f04f:
    FNSTSW AX
physicalRuntime_0049f051:
    SAHF
physicalRuntime_0049f052:
    JC physicalRuntime_0049f05a
physicalRuntime_0049f054:
    FSTP ST(0)
physicalRuntime_0049f056:
    FSTP ST(0)
physicalRuntime_0049f058:
    JMP physicalRuntime_0049f0d2
physicalRuntime_0049f05a:
    MOV EDX,dword ptr [ESP + 0x70]
physicalRuntime_0049f05e:
    ADD EDX,EDX
physicalRuntime_0049f060:
    ADD EDX,EDX
physicalRuntime_0049f062:
    MOV ECX,dword ptr [EDI + 0x3cc]
physicalRuntime_0049f068:
    FSUB ST(1), ST(0)
physicalRuntime_0049f06a:
    FLD dword ptr [EDI + 0xa0]
physicalRuntime_0049f070:
    FSUBRP ST(1), ST(0)
physicalRuntime_0049f072:
    FDIVP ST(1), ST(0)
physicalRuntime_0049f074:
    FLD dword ptr [ECX + EDX*0x8 + 0x1c]
physicalRuntime_0049f078:
    FCOM ST(1)
physicalRuntime_0049f07a:
    FNSTSW AX
physicalRuntime_0049f07c:
    SAHF
physicalRuntime_0049f07d:
    JC physicalRuntime_0049f081
physicalRuntime_0049f07f:
    FST ST(1)
physicalRuntime_0049f081:
    FSTP ST(0)
physicalRuntime_0049f083:
    MOV EAX,dword ptr [ESP + 0xbc]
physicalRuntime_0049f08a:
    FSTP dword ptr [ECX + EDX*0x8 + 0x1c]
physicalRuntime_0049f08e:
    MOV ECX,dword ptr [ESP + 0xc0]
physicalRuntime_0049f095:
    FLD dword ptr [EAX]
physicalRuntime_0049f097:
    FADD dword ptr [ECX]
physicalRuntime_0049f099:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_0049f09c:
    FADD dword ptr [ECX + 0x4]
physicalRuntime_0049f09f:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_0049f0a2:
    MOV EAX,dword ptr [EDI + 0x3cc]
physicalRuntime_0049f0a8:
    FADD dword ptr [ECX + 0x8]
physicalRuntime_0049f0ab:
    FXCH ST(2)
physicalRuntime_0049f0ad:
    FDIV dword ptr [physicalRuntimeConstant008faf58]
physicalRuntime_0049f0b3:
    FXCH ST(1)
physicalRuntime_0049f0b5:
    FDIV dword ptr [physicalRuntimeConstant008faf58]
physicalRuntime_0049f0bb:
    FXCH ST(2)
physicalRuntime_0049f0bd:
    FDIV dword ptr [physicalRuntimeConstant008faf58]
physicalRuntime_0049f0c3:
    FXCH ST(1)
physicalRuntime_0049f0c5:
    FSTP dword ptr [EAX + EDX*0x8]
physicalRuntime_0049f0c8:
    FXCH ST(1)
physicalRuntime_0049f0ca:
    FSTP dword ptr [EAX + EDX*0x8 + 0x4]
physicalRuntime_0049f0ce:
    FSTP dword ptr [EAX + EDX*0x8 + 0x8]
physicalRuntime_0049f0d2:
    CMP dword ptr [EBP + ESI*0x8 + 0xe4],0x0
physicalRuntime_0049f0da:
    JL physicalRuntime_0049f556
physicalRuntime_0049f0e0:
    MOV EDX,dword ptr [EDI + 0x4c4]
physicalRuntime_0049f0e6:
    MOV EAX,dword ptr [ESP + 0xb0]
physicalRuntime_0049f0ed:
    MOV ECX,dword ptr [EAX + 0x228]
physicalRuntime_0049f0f3:
    CALL physicalRuntimeDependency006b7cd8
physicalRuntime_0049f0f8:
    MOV dword ptr [ESP + 0x70],EAX
physicalRuntime_0049f0fc:
    MOV EDX,EAX
physicalRuntime_0049f0fe:
    MOV EAX,dword ptr [ESP + 0xe0]
physicalRuntime_0049f105:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_0049f108:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_0049f10c:
    FLD dword ptr [physicalRuntimeConstant008faf5c]
physicalRuntime_0049f112:
    FADD dword ptr [EDX + 0x4]
physicalRuntime_0049f115:
    FLD dword ptr [ESP + 0x68]
physicalRuntime_0049f119:
    FMUL st(0), ST(1)
physicalRuntime_0049f11b:
    FLD dword ptr [ESP + 0x64]
physicalRuntime_0049f11f:
    FMUL st(0), ST(2)
physicalRuntime_0049f121:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_0049f125:
    FMULP ST(3), ST(0)
physicalRuntime_0049f127:
    FXCH ST(1)
physicalRuntime_0049f129:
    FST dword ptr [ESP + 0x30]
physicalRuntime_0049f12d:
    FXCH ST(1)
physicalRuntime_0049f12f:
    FST dword ptr [ESP + 0x34]
physicalRuntime_0049f133:
    FXCH ST(2)
physicalRuntime_0049f135:
    FST dword ptr [ESP + 0x38]
physicalRuntime_0049f139:
    FLD dword ptr [EAX]
physicalRuntime_0049f13b:
    FMULP ST(2), ST(0)
physicalRuntime_0049f13d:
    FLD dword ptr [EAX + 0xc]
physicalRuntime_0049f140:
    FMULP ST(3), ST(0)
physicalRuntime_0049f142:
    FXCH ST(2)
physicalRuntime_0049f144:
    FADDP ST(1), ST(0)
physicalRuntime_0049f146:
    FLD dword ptr [EAX + 0x18]
physicalRuntime_0049f149:
    FMULP ST(2), ST(0)
physicalRuntime_0049f14b:
    FADDP ST(1), ST(0)
physicalRuntime_0049f14d:
    FST dword ptr [ESP + 0x24]
physicalRuntime_0049f151:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_0049f154:
    FMUL dword ptr [ESP + 0x30]
physicalRuntime_0049f158:
    FLD dword ptr [EAX + 0x10]
physicalRuntime_0049f15b:
    FMUL dword ptr [ESP + 0x34]
physicalRuntime_0049f15f:
    FADDP ST(1), ST(0)
physicalRuntime_0049f161:
    FLD dword ptr [EAX + 0x1c]
physicalRuntime_0049f164:
    FMUL dword ptr [ESP + 0x38]
physicalRuntime_0049f168:
    FADDP ST(1), ST(0)
physicalRuntime_0049f16a:
    FST dword ptr [ESP + 0x28]
physicalRuntime_0049f16e:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_0049f171:
    FMUL dword ptr [ESP + 0x30]
physicalRuntime_0049f175:
    FLD dword ptr [EAX + 0x14]
physicalRuntime_0049f178:
    FMUL dword ptr [ESP + 0x34]
physicalRuntime_0049f17c:
    FADDP ST(1), ST(0)
physicalRuntime_0049f17e:
    FLD dword ptr [EAX + 0x20]
physicalRuntime_0049f181:
    FMUL dword ptr [ESP + 0x38]
physicalRuntime_0049f185:
    FADDP ST(1), ST(0)
physicalRuntime_0049f187:
    MOV EAX,dword ptr [ESP + 0xc4]
physicalRuntime_0049f18e:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_0049f192:
    FLD dword ptr [physicalRuntimeConstant008faf60]
physicalRuntime_0049f198:
    FMUL ST(3), ST(0)
physicalRuntime_0049f19a:
    FMUL ST(2), ST(0)
physicalRuntime_0049f19c:
    FMULP ST(1), ST(0)
physicalRuntime_0049f19e:
    FST dword ptr [ESP + 0x5c]
physicalRuntime_0049f1a2:
    FLD dword ptr [EAX]
physicalRuntime_0049f1a4:
    FMUL st(0), ST(3)
physicalRuntime_0049f1a6:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_0049f1a9:
    FMUL st(0), ST(3)
physicalRuntime_0049f1ab:
    FADDP ST(1), ST(0)
physicalRuntime_0049f1ad:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_0049f1b0:
    FMULP ST(2), ST(0)
physicalRuntime_0049f1b2:
    FADDP ST(1), ST(0)
physicalRuntime_0049f1b4:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_0049f1b8:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_0049f1bc:
    FST dword ptr [ESP + 0x68]
physicalRuntime_0049f1c0:
    FMUL st(0), ST(0)
physicalRuntime_0049f1c2:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_0049f1c6:
    FLD ST(0)
physicalRuntime_0049f1c8:
    FMUL st(0), ST(0)
physicalRuntime_0049f1ca:
    FADDP ST(2), ST(0)
physicalRuntime_0049f1cc:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_0049f1d0:
    FLD ST(0)
physicalRuntime_0049f1d2:
    FMUL st(0), ST(0)
physicalRuntime_0049f1d4:
    FADDP ST(3), ST(0)
physicalRuntime_0049f1d6:
    FXCH ST(2)
physicalRuntime_0049f1d8:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a774]
    FCOM dword ptr [EDX]
    POP EDX
physicalRuntime_0049f1de:
    FNSTSW AX
physicalRuntime_0049f1e0:
    SAHF
physicalRuntime_0049f1e1:
    JA physicalRuntime_0049f269
physicalRuntime_0049f1e7:
    FSTP ST(2)
physicalRuntime_0049f1e9:
    FSTP ST(0)
physicalRuntime_0049f1eb:
    FSTP ST(0)
physicalRuntime_0049f1ed:
    MOV EAX,dword ptr [ESP + 0xe0]
physicalRuntime_0049f1f4:
    MOV EDX,dword ptr [ESP + 0xa8]
physicalRuntime_0049f1fb:
    FLD dword ptr [EAX]
physicalRuntime_0049f1fd:
    FMUL dword ptr [ESP + 0x3c]
physicalRuntime_0049f201:
    FLD dword ptr [EAX + 0xc]
physicalRuntime_0049f204:
    FMUL dword ptr [ESP + 0x40]
physicalRuntime_0049f208:
    FADDP ST(1), ST(0)
physicalRuntime_0049f20a:
    FLD dword ptr [EAX + 0x18]
physicalRuntime_0049f20d:
    FMUL dword ptr [ESP + 0x44]
physicalRuntime_0049f211:
    FADDP ST(1), ST(0)
physicalRuntime_0049f213:
    FST dword ptr [ESP + 0x18]
physicalRuntime_0049f217:
    FADDP ST(2), ST(0)
physicalRuntime_0049f219:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_0049f21c:
    FMUL dword ptr [ESP + 0x3c]
physicalRuntime_0049f220:
    FLD dword ptr [EAX + 0x10]
physicalRuntime_0049f223:
    FMUL dword ptr [ESP + 0x40]
physicalRuntime_0049f227:
    FADDP ST(1), ST(0)
physicalRuntime_0049f229:
    FLD dword ptr [EAX + 0x1c]
physicalRuntime_0049f22c:
    FMUL dword ptr [ESP + 0x44]
physicalRuntime_0049f230:
    FADDP ST(1), ST(0)
physicalRuntime_0049f232:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_0049f236:
    FADDP ST(1), ST(0)
physicalRuntime_0049f238:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_0049f23b:
    FMUL dword ptr [ESP + 0x3c]
physicalRuntime_0049f23f:
    FLD dword ptr [EAX + 0x14]
physicalRuntime_0049f242:
    FMUL dword ptr [ESP + 0x40]
physicalRuntime_0049f246:
    FADDP ST(1), ST(0)
physicalRuntime_0049f248:
    FLD dword ptr [EAX + 0x20]
physicalRuntime_0049f24b:
    FMUL dword ptr [ESP + 0x44]
physicalRuntime_0049f24f:
    FADDP ST(1), ST(0)
physicalRuntime_0049f251:
    FST dword ptr [ESP + 0x20]
physicalRuntime_0049f255:
    FADD dword ptr [ESP + 0x5c]
physicalRuntime_0049f259:
    FXCH ST(2)
physicalRuntime_0049f25b:
    FST dword ptr [EDX]
physicalRuntime_0049f25d:
    FXCH ST(1)
physicalRuntime_0049f25f:
    FST dword ptr [EDX + 0x4]
physicalRuntime_0049f262:
    FXCH ST(2)
physicalRuntime_0049f264:
    FST dword ptr [EDX + 0x8]
physicalRuntime_0049f267:
    JMP physicalRuntime_0049f2b5
physicalRuntime_0049f269:
    FSQRT
physicalRuntime_0049f26b:
    FLD dword ptr [physicalRuntimeConstant008faf54]
physicalRuntime_0049f271:
    FCOM ST(1)
physicalRuntime_0049f273:
    FNSTSW AX
physicalRuntime_0049f275:
    SAHF
physicalRuntime_0049f276:
    JZ physicalRuntime_0049f53d
physicalRuntime_0049f27c:
    FSTP ST(0)
physicalRuntime_0049f27e:
    FLD dword ptr [ESP + 0x68]
physicalRuntime_0049f282:
    FDIV st(0), ST(1)
physicalRuntime_0049f284:
    FXCH ST(1)
physicalRuntime_0049f286:
    FDIV ST(2), ST(0)
physicalRuntime_0049f288:
    FDIVP ST(3), ST(0)
physicalRuntime_0049f28a:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0049f28e:
    MOV EAX,dword ptr [ESP + 0xa8]
physicalRuntime_0049f295:
    FMUL dword ptr [ESP + 0x64]
physicalRuntime_0049f299:
    FMUL ST(1), ST(0)
physicalRuntime_0049f29b:
    FMUL ST(2), ST(0)
physicalRuntime_0049f29d:
    FMULP ST(3), ST(0)
physicalRuntime_0049f29f:
    FSUBP ST(4), ST(0)
physicalRuntime_0049f2a1:
    FSUBP ST(2), ST(0)
physicalRuntime_0049f2a3:
    FSUBR dword ptr [ESP + 0x5c]
physicalRuntime_0049f2a7:
    FXCH ST(2)
physicalRuntime_0049f2a9:
    FST dword ptr [EAX]
physicalRuntime_0049f2ab:
    FXCH ST(1)
physicalRuntime_0049f2ad:
    FST dword ptr [EAX + 0x4]
physicalRuntime_0049f2b0:
    FXCH ST(2)
physicalRuntime_0049f2b2:
    FST dword ptr [EAX + 0x8]
physicalRuntime_0049f2b5:
    MOV EAX,dword ptr [EBP + ESI*0x8 + 0xe4]
physicalRuntime_0049f2bc:
    TEST EAX,EAX
physicalRuntime_0049f2be:
    JL physicalRuntime_0049f30b
physicalRuntime_0049f2c0:
    LEA EAX,[EAX + EAX*0x4]
physicalRuntime_0049f2c3:
    ADD EAX,EAX
physicalRuntime_0049f2c5:
    ADD EAX,EAX
physicalRuntime_0049f2c7:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0049f2ca:
    ADD EDX,EDX
physicalRuntime_0049f2cc:
    ADD EDX,EDX
physicalRuntime_0049f2ce:
    ADD EDX,EDX
physicalRuntime_0049f2d0:
    SUB EDX,EAX
physicalRuntime_0049f2d2:
    MOV EAX,dword ptr [EDI + 0x4bc]
physicalRuntime_0049f2d8:
    FLD dword ptr [ESP + 0x6c]
physicalRuntime_0049f2dc:
    FMULP ST(2), ST(0)
physicalRuntime_0049f2de:
    FLD dword ptr [ESP + 0x78]
physicalRuntime_0049f2e2:
    FMULP ST(3), ST(0)
physicalRuntime_0049f2e4:
    FXCH ST(1)
physicalRuntime_0049f2e6:
    FADD st(0), ST(2)
physicalRuntime_0049f2e8:
    FLD dword ptr [ESP + 0x74]
physicalRuntime_0049f2ec:
    FMUL st(0), ST(2)
physicalRuntime_0049f2ee:
    FADD ST(1), ST(0)
physicalRuntime_0049f2f0:
    FXCH ST(1)
physicalRuntime_0049f2f2:
    FDIV dword ptr [ESP + 0xb8]
physicalRuntime_0049f2f9:
    FADD dword ptr [EDX + EAX*0x1 + 0xd0]
physicalRuntime_0049f300:
    FSTP dword ptr [EDX + EAX*0x1 + 0xd0]
physicalRuntime_0049f307:
    FXCH ST(2)
physicalRuntime_0049f309:
    FXCH ST(1)
physicalRuntime_0049f30b:
    FSTP ST(1)
physicalRuntime_0049f30d:
    FSTP ST(1)
physicalRuntime_0049f30f:
    FSTP ST(0)
physicalRuntime_0049f311:
    MOV EAX,dword ptr [ESP + 0x80]
physicalRuntime_0049f318:
    MOV EAX,dword ptr [EBX + EAX*0x8 + 0xe4]
physicalRuntime_0049f31f:
    TEST EAX,EAX
physicalRuntime_0049f321:
    JL physicalRuntime_0049f376
physicalRuntime_0049f323:
    LEA EAX,[EAX + EAX*0x4]
physicalRuntime_0049f326:
    ADD EAX,EAX
physicalRuntime_0049f328:
    ADD EAX,EAX
physicalRuntime_0049f32a:
    LEA EBX,[EAX + EAX*0x1]
physicalRuntime_0049f32d:
    ADD EBX,EBX
physicalRuntime_0049f32f:
    ADD EBX,EBX
physicalRuntime_0049f331:
    ADD EBX,EBX
physicalRuntime_0049f333:
    SUB EBX,EAX
physicalRuntime_0049f335:
    MOV EAX,dword ptr [EDI + 0x4bc]
physicalRuntime_0049f33b:
    MOV EDX,dword ptr [ESP + 0xa8]
physicalRuntime_0049f342:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_0049f346:
    FMUL dword ptr [EDX]
physicalRuntime_0049f348:
    FLD dword ptr [ESP + 0x84]
physicalRuntime_0049f34f:
    FMUL dword ptr [EDX + 0x4]
physicalRuntime_0049f352:
    FADDP ST(1), ST(0)
physicalRuntime_0049f354:
    FLD dword ptr [ESP + 0x7c]
physicalRuntime_0049f358:
    FMUL dword ptr [EDX + 0x8]
physicalRuntime_0049f35b:
    FADDP ST(1), ST(0)
physicalRuntime_0049f35d:
    FLD dword ptr [ESP + 0xb8]
physicalRuntime_0049f364:
    FCHS
physicalRuntime_0049f366:
    FDIVP ST(1), ST(0)
physicalRuntime_0049f368:
    FADD dword ptr [EBX + EAX*0x1 + 0xd0]
physicalRuntime_0049f36f:
    FSTP dword ptr [EBX + EAX*0x1 + 0xd0]
physicalRuntime_0049f376:
    MOV EAX,dword ptr [EDI]
physicalRuntime_0049f378:
    MOV ECX,EDI
physicalRuntime_0049f37a:
    CALL dword ptr [EAX + 0x74]
physicalRuntime_0049f37d:
    TEST EAX,EAX
physicalRuntime_0049f37f:
    JZ physicalRuntime_0049f4e0
physicalRuntime_0049f385:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313c8]
    MOVZX EAX,byte ptr [EDX]
    POP EDX
physicalRuntime_0049f38c:
    TEST AL,0x1
physicalRuntime_0049f38e:
    JNZ physicalRuntime_0049f3f0
physicalRuntime_0049f390:
    OR EAX,0xffffff01
physicalRuntime_0049f395:
    MOV EDX,0xffffffff
physicalRuntime_0049f39a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313c8]
    MOV [EDX],AL
    POP EDX
physicalRuntime_0049f39f:
    XOR EAX,EAX
physicalRuntime_0049f3a1:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931380]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f3a6:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931384]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f3ab:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931388]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f3b0:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931398]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f3b5:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093139c]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f3ba:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313a0]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f3bf:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313a4]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f3c4:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313a8]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f3c9:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313ac]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f3ce:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313b0]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f3d3:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009313b4]
    MOV dword ptr [EAX],EDX
    POP EAX
physicalRuntime_0049f3d9:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009313b8]
    MOV dword ptr [EAX],EDX
    POP EAX
physicalRuntime_0049f3df:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009313bc]
    MOV dword ptr [EAX],EDX
    POP EAX
physicalRuntime_0049f3e5:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313c0]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f3ea:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009313c4]
    MOV dword ptr [EAX],EDX
    POP EAX
physicalRuntime_0049f3f0:
    MOV EBX,dword ptr [ESP + 0xbc]
physicalRuntime_0049f3f7:
    MOV EAX,dword ptr [EBX]
physicalRuntime_0049f3f9:
    MOV ECX,EDI
physicalRuntime_0049f3fb:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931380]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f400:
    MOV EDX,dword ptr [EBX + 0x4]
physicalRuntime_0049f403:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931384]
    MOV dword ptr [EAX],EDX
    POP EAX
physicalRuntime_0049f409:
    MOV EAX,dword ptr [EBX + 0x8]
physicalRuntime_0049f40c:
    MOV EDX,dword ptr [ESP + 0xc4]
physicalRuntime_0049f413:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931388]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f418:
    MOV EAX,dword ptr [EDX]
physicalRuntime_0049f41a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093138c]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f41f:
    MOV EAX,dword ptr [EDX + 0x4]
physicalRuntime_0049f422:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931390]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f427:
    MOV EAX,dword ptr [EDX + 0x8]
physicalRuntime_0049f42a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931394]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f42f:
    MOV EAX,dword ptr [ESP + 0x3c]
physicalRuntime_0049f433:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931398]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f438:
    MOV EAX,dword ptr [ESP + 0x40]
physicalRuntime_0049f43c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093139c]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f441:
    MOV EAX,dword ptr [ESP + 0x44]
physicalRuntime_0049f445:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313a0]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f44a:
    MOV EAX,dword ptr [ESP + 0xec]
physicalRuntime_0049f451:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313b4]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f456:
    MOV EAX,dword ptr [ESP + 0xe8]
physicalRuntime_0049f45d:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313b8]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f462:
    MOV EAX,dword ptr [ESP + 0x70]
physicalRuntime_0049f466:
    MOV EAX,dword ptr [EAX]
physicalRuntime_0049f468:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313bc]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f46d:
    MOV EAX,dword ptr [ESP + 0xb8]
physicalRuntime_0049f474:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313c0]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049f479:
    MOV EBP,dword ptr [EBP + ESI*0x8 + 0xe4]
physicalRuntime_0049f480:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313c4]
    MOV dword ptr [EDX],EBP
    POP EDX
physicalRuntime_0049f486:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_0049f48a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313a8]
    FSTP dword ptr [EDX]
    POP EDX
physicalRuntime_0049f490:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_0049f494:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313ac]
    FSTP dword ptr [EDX]
    POP EDX
physicalRuntime_0049f49a:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_0049f49e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313b0]
    FSTP dword ptr [EDX]
    POP EDX
physicalRuntime_0049f4a4:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_0049f4a8:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009313a4]
    FSTP dword ptr [EDX]
    POP EDX
physicalRuntime_0049f4ae:
    MOV ESI,dword ptr [EDI]
physicalRuntime_0049f4b0:
    CALL dword ptr [ESI + 0x74]
physicalRuntime_0049f4b3:
    PUSH -0x1
physicalRuntime_0049f4b5:
    MOV ECX,EAX
physicalRuntime_0049f4b7:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931380]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_0049f4bc:
    CALL Native00463310
physicalRuntime_0049f4c1:
    JMP physicalRuntime_0049f4e0
physicalRuntime_0049f4c3:
    FSTP ST(5)
physicalRuntime_0049f4c5:
    FSTP ST(3)
physicalRuntime_0049f4c7:
    FSTP ST(1)
physicalRuntime_0049f4c9:
    FSTP ST(1)
physicalRuntime_0049f4cb:
    FSTP ST(0)
physicalRuntime_0049f4cd:
    FSTP ST(0)
physicalRuntime_0049f4cf:
    XOR EAX,EAX
physicalRuntime_0049f4d1:
    MOV EDX,dword ptr [ESP + 0xa8]
physicalRuntime_0049f4d8:
    MOV dword ptr [EDX],EAX
physicalRuntime_0049f4da:
    MOV dword ptr [EDX + 0x4],EAX
physicalRuntime_0049f4dd:
    MOV dword ptr [EDX + 0x8],EAX
physicalRuntime_0049f4e0:
    MOV EAX,dword ptr [ESP + 0xa8]
physicalRuntime_0049f4e7:
    ADD ESP,0x94
physicalRuntime_0049f4ed:
    POP EBX
physicalRuntime_0049f4ee:
    POP EBP
physicalRuntime_0049f4ef:
    POP ESI
physicalRuntime_0049f4f0:
    POP EDI
physicalRuntime_0049f4f1:
    RET 0x48
physicalRuntime_0049f4f4:
    FSTP ST(0)
physicalRuntime_0049f4f6:
    FSTP ST(0)
physicalRuntime_0049f4f8:
    FLD dword ptr [physicalRuntimeConstant008faf54]
physicalRuntime_0049f4fe:
    FSTP dword ptr [ESP + 0x74]
physicalRuntime_0049f502:
    FLD dword ptr [physicalRuntimeConstant008faf54]
physicalRuntime_0049f508:
    FLD dword ptr [physicalRuntimeConstant008faf54]
physicalRuntime_0049f50e:
    FSTP dword ptr [ESP + 0x78]
physicalRuntime_0049f512:
    JMP physicalRuntime_0049eb96
physicalRuntime_0049f517:
    FSTP ST(0)
physicalRuntime_0049f519:
    FSTP ST(0)
physicalRuntime_0049f51b:
    FLD dword ptr [physicalRuntimeConstant008faf54]
physicalRuntime_0049f521:
    FSTP dword ptr [ESP + 0x7c]
physicalRuntime_0049f525:
    FLD dword ptr [physicalRuntimeConstant008faf54]
physicalRuntime_0049f52b:
    FLD dword ptr [physicalRuntimeConstant008faf54]
physicalRuntime_0049f531:
    FSTP dword ptr [ESP + 0x84]
physicalRuntime_0049f538:
    JMP physicalRuntime_0049ece2
physicalRuntime_0049f53d:
    FSTP ST(3)
physicalRuntime_0049f53f:
    FSTP ST(1)
physicalRuntime_0049f541:
    FSTP ST(0)
physicalRuntime_0049f543:
    FLD dword ptr [physicalRuntimeConstant008faf54]
physicalRuntime_0049f549:
    FLD dword ptr [physicalRuntimeConstant008faf54]
physicalRuntime_0049f54f:
    FXCH ST(2)
physicalRuntime_0049f551:
    JMP physicalRuntime_0049f28a
physicalRuntime_0049f556:
    MOV EDX,dword ptr [EDI + 0x228]
physicalRuntime_0049f55c:
    JMP physicalRuntime_0049f0e6
