//Complete original0050bd48; recovery\native\output\replay_all_existing\function_0050bd48.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0050bd48:
    PUSH EDI
physicalRuntime_0050bd49:
    PUSH ESI
physicalRuntime_0050bd4a:
    PUSH EBP
physicalRuntime_0050bd4b:
    PUSH EBX
physicalRuntime_0050bd4c:
    SUB ESP,0xfc
physicalRuntime_0050bd52:
    MOV EBX,EDX
physicalRuntime_0050bd54:
    MOV EBP,ECX
physicalRuntime_0050bd56:
    MOV EAX,dword ptr [EBP]
physicalRuntime_0050bd59:
    MOV ECX,EBP
physicalRuntime_0050bd5b:
    PUSH 0x10000001
physicalRuntime_0050bd60:
    CALL dword ptr [EAX + 0x78]
physicalRuntime_0050bd63:
    PUSH EBX
physicalRuntime_0050bd64:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00932134]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0050bd6a:
    PUSH EBP
physicalRuntime_0050bd6b:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009320e8]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_0050bd71:
    CALL physicalRuntimeDependency00509860
physicalRuntime_0050bd76:
    FLD dword ptr [EAX]
physicalRuntime_0050bd78:
    LEA ESI,[EBX + EBX*0x1]
physicalRuntime_0050bd7b:
    ADD ESI,ESI
physicalRuntime_0050bd7d:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_0050bd81:
    SUB ESI,EBX
physicalRuntime_0050bd83:
    LEA EDI,[EBX + ESI*0x4]
physicalRuntime_0050bd86:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_0050bd89:
    LEA EDI,[EBX + EDI*0x4]
physicalRuntime_0050bd8c:
    MOV ESI,dword ptr [EBP + 0x1f4]
physicalRuntime_0050bd92:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_0050bd96:
    MOV ESI,dword ptr [ESI + EDI*0x8 + 0xe4]
physicalRuntime_0050bd9d:
    LEA EDI,[ESI + ESI*0x4]
physicalRuntime_0050bda0:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_0050bda3:
    ADD EDI,EDI
physicalRuntime_0050bda5:
    ADD EDI,EDI
physicalRuntime_0050bda7:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_0050bdab:
    LEA ESI,[EDI + EDI*0x1]
physicalRuntime_0050bdae:
    ADD ESI,ESI
physicalRuntime_0050bdb0:
    FLD dword ptr [EAX + 0xc]
physicalRuntime_0050bdb3:
    ADD ESI,ESI
physicalRuntime_0050bdb5:
    ADD ESI,ESI
physicalRuntime_0050bdb7:
    FSTP qword ptr [ESP + 0x28]
physicalRuntime_0050bdbb:
    SUB ESI,EDI
physicalRuntime_0050bdbd:
    MOV EDI,dword ptr [EBP + 0x4bc]
physicalRuntime_0050bdc3:
    FLD dword ptr [EAX + 0x10]
physicalRuntime_0050bdc6:
    MOV ECX,EBP
physicalRuntime_0050bdc8:
    FSTP qword ptr [ESP + 0x30]
physicalRuntime_0050bdcc:
    FLD dword ptr [EAX + 0x14]
physicalRuntime_0050bdcf:
    FSTP qword ptr [ESP + 0x40]
physicalRuntime_0050bdd3:
    FLD dword ptr [EAX + 0x18]
physicalRuntime_0050bdd6:
    FSTP qword ptr [ESP + 0x38]
physicalRuntime_0050bdda:
    FLD dword ptr [EAX + 0x1c]
physicalRuntime_0050bddd:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_0050bde1:
    CALL physicalRuntimeDependency0050d7cc
physicalRuntime_0050bde6:
    MOV dword ptr [ESP + 0x20],EAX
physicalRuntime_0050bdea:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00932134]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0050bdf0:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0050bdf2:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009320e8]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_0050bdf7:
    DEC EDX
physicalRuntime_0050bdf8:
    CMP EAX,EDX
physicalRuntime_0050bdfa:
    JGE physicalRuntime_0050c2af
physicalRuntime_0050be00:
    MOV EDX,dword ptr [ESP + 0x20]
physicalRuntime_0050be04:
    CMP EDX,-0x1
physicalRuntime_0050be07:
    JZ physicalRuntime_0050c2af
physicalRuntime_0050be0d:
    INC EAX
physicalRuntime_0050be0e:
    PUSH EBX
physicalRuntime_0050be0f:
    PUSH EBP
physicalRuntime_0050be10:
    PUSH EAX
physicalRuntime_0050be11:
    CALL physicalRuntimeDependency00509860
physicalRuntime_0050be16:
    MOV ECX,EAX
physicalRuntime_0050be18:
    FLD dword ptr [ECX + 0x1c]
physicalRuntime_0050be1b:
    MOV EDX,dword ptr [ESP + 0x20]
physicalRuntime_0050be1f:
    CMP EDX,0x1
physicalRuntime_0050be22:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_0050be26:
    JNZ physicalRuntime_0050be65
physicalRuntime_0050be28:
    FLD dword ptr [ECX]
physicalRuntime_0050be2a:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_0050be2e:
    FLD dword ptr [ECX + 0x4]
physicalRuntime_0050be31:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_0050be35:
    FLD dword ptr [ECX + 0x8]
physicalRuntime_0050be38:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_0050be3c:
    FLD dword ptr [ECX + 0xc]
physicalRuntime_0050be3f:
    FSTP qword ptr [ESP + 0x28]
physicalRuntime_0050be43:
    FLD dword ptr [ECX + 0x10]
physicalRuntime_0050be46:
    FSTP qword ptr [ESP + 0x30]
physicalRuntime_0050be4a:
    FLD dword ptr [ECX + 0x14]
physicalRuntime_0050be4d:
    FSTP qword ptr [ESP + 0x40]
physicalRuntime_0050be51:
    FLD dword ptr [ECX + 0x18]
physicalRuntime_0050be54:
    FSTP qword ptr [ESP + 0x38]
physicalRuntime_0050be58:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_0050be5c:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_0050be60:
    JMP physicalRuntime_0050c2af
physicalRuntime_0050be65:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009320f4]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_0050be6b:
    FST dword ptr [ESP + 0x4]
physicalRuntime_0050be6f:
    FLD dword ptr [physicalRuntimeConstant008fc200]
physicalRuntime_0050be75:
    FSUB st(0), ST(1)
physicalRuntime_0050be77:
    FST dword ptr [ESP]
physicalRuntime_0050be7a:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_0050be7e:
    FMUL st(0), ST(1)
physicalRuntime_0050be80:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_0050be84:
    FMUL st(0), ST(2)
physicalRuntime_0050be86:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0050be8a:
    FMULP ST(3), ST(0)
physicalRuntime_0050be8c:
    FLD dword ptr [ECX]
physicalRuntime_0050be8e:
    FMUL st(0), ST(4)
physicalRuntime_0050be90:
    FADDP ST(2), ST(0)
physicalRuntime_0050be92:
    FLD dword ptr [ECX + 0x4]
physicalRuntime_0050be95:
    FMUL st(0), ST(4)
physicalRuntime_0050be97:
    FADDP ST(1), ST(0)
physicalRuntime_0050be99:
    FLD dword ptr [ECX + 0x8]
physicalRuntime_0050be9c:
    FMULP ST(4), ST(0)
physicalRuntime_0050be9e:
    FXCH ST(3)
physicalRuntime_0050bea0:
    FADDP ST(2), ST(0)
physicalRuntime_0050bea2:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_0050bea6:
    FXCH ST(1)
physicalRuntime_0050bea8:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_0050beac:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_0050beb0:
    FLD dword ptr [ECX + 0xc]
physicalRuntime_0050beb3:
    FST dword ptr [ESP + 0x10]
physicalRuntime_0050beb7:
    FLD dword ptr [ECX + 0x10]
physicalRuntime_0050beba:
    FST dword ptr [ESP + 0xc]
physicalRuntime_0050bebe:
    FLD dword ptr [ECX + 0x14]
physicalRuntime_0050bec1:
    FLD dword ptr [ECX + 0x18]
physicalRuntime_0050bec4:
    FLD qword ptr [ESP + 0x28]
physicalRuntime_0050bec8:
    FMULP ST(4), ST(0)
physicalRuntime_0050beca:
    FLD qword ptr [ESP + 0x30]
physicalRuntime_0050bece:
    FMULP ST(3), ST(0)
physicalRuntime_0050bed0:
    FXCH ST(2)
physicalRuntime_0050bed2:
    FADDP ST(3), ST(0)
physicalRuntime_0050bed4:
    FLD qword ptr [ESP + 0x40]
physicalRuntime_0050bed8:
    FMUL st(0), ST(1)
physicalRuntime_0050beda:
    FADDP ST(3), ST(0)
physicalRuntime_0050bedc:
    FLD qword ptr [ESP + 0x38]
physicalRuntime_0050bee0:
    FMUL st(0), ST(2)
physicalRuntime_0050bee2:
    FADDP ST(3), ST(0)
physicalRuntime_0050bee4:
    FXCH ST(2)
physicalRuntime_0050bee6:
    FCOM dword ptr [physicalRuntimeConstant008fc204]
physicalRuntime_0050beec:
    FNSTSW AX
physicalRuntime_0050beee:
    SAHF
physicalRuntime_0050beef:
    JC physicalRuntime_0050c096
physicalRuntime_0050bef5:
    FSTP ST(2)
physicalRuntime_0050bef7:
    FSTP ST(0)
physicalRuntime_0050bef9:
    FLD dword ptr [physicalRuntimeConstant008fc20c]
physicalRuntime_0050beff:
    FLD dword ptr [physicalRuntimeConstant008fc210]
physicalRuntime_0050bf05:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_0050bf09:
    FCOMP dword ptr [physicalRuntimeConstant008fc208]
physicalRuntime_0050bf0f:
    FNSTSW AX
physicalRuntime_0050bf11:
    SAHF
physicalRuntime_0050bf12:
    JA physicalRuntime_0050bf44
physicalRuntime_0050bf14:
    FXCH ST(1)
physicalRuntime_0050bf16:
    FMULP ST(2), ST(0)
physicalRuntime_0050bf18:
    FLD dword ptr [physicalRuntimeConstant008fc200]
physicalRuntime_0050bf1e:
    FADD ST(2), ST(0)
physicalRuntime_0050bf20:
    FXCH ST(2)
physicalRuntime_0050bf22:
    FMUL st(0), ST(0)
physicalRuntime_0050bf24:
    FMULP ST(1), ST(0)
physicalRuntime_0050bf26:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_0050bf2a:
    FLD ST(0)
physicalRuntime_0050bf2c:
    FMUL st(0), ST(2)
physicalRuntime_0050bf2e:
    FLD dword ptr [physicalRuntimeConstant008fc214]
physicalRuntime_0050bf34:
    FADD st(0), ST(2)
physicalRuntime_0050bf36:
    FADD st(0), ST(2)
physicalRuntime_0050bf38:
    FMULP ST(1), ST(0)
physicalRuntime_0050bf3a:
    FADDP ST(3), ST(0)
physicalRuntime_0050bf3c:
    FXCH ST(1)
physicalRuntime_0050bf3e:
    FADDP ST(2), ST(0)
physicalRuntime_0050bf40:
    FMULP ST(1), ST(0)
physicalRuntime_0050bf42:
    JMP physicalRuntime_0050bf71
physicalRuntime_0050bf44:
    FXCH ST(1)
physicalRuntime_0050bf46:
    FMULP ST(2), ST(0)
physicalRuntime_0050bf48:
    FLD dword ptr [physicalRuntimeConstant008fc200]
physicalRuntime_0050bf4e:
    FADD ST(2), ST(0)
physicalRuntime_0050bf50:
    FXCH ST(2)
physicalRuntime_0050bf52:
    FMUL st(0), ST(0)
physicalRuntime_0050bf54:
    FMULP ST(1), ST(0)
physicalRuntime_0050bf56:
    FLD dword ptr [ESP]
physicalRuntime_0050bf59:
    FLD ST(0)
physicalRuntime_0050bf5b:
    FMUL st(0), ST(2)
physicalRuntime_0050bf5d:
    FLD dword ptr [physicalRuntimeConstant008fc214]
physicalRuntime_0050bf63:
    FADD st(0), ST(2)
physicalRuntime_0050bf65:
    FADD st(0), ST(2)
physicalRuntime_0050bf67:
    FMULP ST(1), ST(0)
physicalRuntime_0050bf69:
    FADD st(0), ST(3)
physicalRuntime_0050bf6b:
    FADDP ST(2), ST(0)
physicalRuntime_0050bf6d:
    FMULP ST(1), ST(0)
physicalRuntime_0050bf6f:
    FSUBP ST(1), ST(0)
physicalRuntime_0050bf71:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0050bf75:
    FLD qword ptr [ESP + 0x28]
physicalRuntime_0050bf79:
    FSUB ST(1), ST(0)
physicalRuntime_0050bf7b:
    FXCH ST(1)
physicalRuntime_0050bf7d:
    FMUL st(0), ST(2)
physicalRuntime_0050bf7f:
    FADDP ST(1), ST(0)
physicalRuntime_0050bf81:
    FST qword ptr [ESP + 0x28]
physicalRuntime_0050bf85:
    FST dword ptr [ESP + 0xb0]
physicalRuntime_0050bf8c:
    FLD dword ptr [ECX + 0x10]
physicalRuntime_0050bf8f:
    FXCH ST(1)
physicalRuntime_0050bf91:
    FMUL st(0), ST(0)
physicalRuntime_0050bf93:
    FLD qword ptr [ESP + 0x30]
physicalRuntime_0050bf97:
    FSUB ST(2), ST(0)
physicalRuntime_0050bf99:
    FXCH ST(2)
physicalRuntime_0050bf9b:
    FMUL st(0), ST(3)
physicalRuntime_0050bf9d:
    FADDP ST(2), ST(0)
physicalRuntime_0050bf9f:
    FXCH ST(1)
physicalRuntime_0050bfa1:
    FST qword ptr [ESP + 0x30]
physicalRuntime_0050bfa5:
    FST dword ptr [ESP + 0xb4]
physicalRuntime_0050bfac:
    FMUL st(0), ST(0)
physicalRuntime_0050bfae:
    FLD dword ptr [ECX + 0x14]
physicalRuntime_0050bfb1:
    FXCH ST(1)
physicalRuntime_0050bfb3:
    FADDP ST(2), ST(0)
physicalRuntime_0050bfb5:
    FLD qword ptr [ESP + 0x40]
physicalRuntime_0050bfb9:
    FSUB ST(1), ST(0)
physicalRuntime_0050bfbb:
    FXCH ST(1)
physicalRuntime_0050bfbd:
    FMUL st(0), ST(3)
physicalRuntime_0050bfbf:
    FADDP ST(1), ST(0)
physicalRuntime_0050bfc1:
    FST qword ptr [ESP + 0x40]
physicalRuntime_0050bfc5:
    FST dword ptr [ESP + 0xb8]
physicalRuntime_0050bfcc:
    FMUL st(0), ST(0)
physicalRuntime_0050bfce:
    FLD dword ptr [ECX + 0x18]
physicalRuntime_0050bfd1:
    FXCH ST(1)
physicalRuntime_0050bfd3:
    FADDP ST(2), ST(0)
physicalRuntime_0050bfd5:
    FLD qword ptr [ESP + 0x38]
physicalRuntime_0050bfd9:
    FSUB ST(1), ST(0)
physicalRuntime_0050bfdb:
    FXCH ST(1)
physicalRuntime_0050bfdd:
    FMULP ST(3), ST(0)
physicalRuntime_0050bfdf:
    FADDP ST(2), ST(0)
physicalRuntime_0050bfe1:
    FXCH ST(1)
physicalRuntime_0050bfe3:
    FST qword ptr [ESP + 0x38]
physicalRuntime_0050bfe7:
    FMUL st(0), ST(0)
physicalRuntime_0050bfe9:
    FADDP ST(1), ST(0)
physicalRuntime_0050bfeb:
    FLD dword ptr [physicalRuntimeConstant008fc218]
physicalRuntime_0050bff1:
    FLD dword ptr [physicalRuntimeConstant008fc21c]
physicalRuntime_0050bff7:
    FADD st(0), ST(2)
physicalRuntime_0050bff9:
    FLD dword ptr [physicalRuntimeConstant008fc220]
physicalRuntime_0050bfff:
    FMUL ST(1), ST(0)
physicalRuntime_0050c001:
    FXCH ST(1)
physicalRuntime_0050c003:
    FADD st(0), ST(2)
physicalRuntime_0050c005:
    FXCH ST(3)
physicalRuntime_0050c007:
    FCOM qword ptr [physicalRuntimeConstant008fc128]
physicalRuntime_0050c00d:
    FNSTSW AX
physicalRuntime_0050c00f:
    SAHF
physicalRuntime_0050c010:
    JA physicalRuntime_0050c047
physicalRuntime_0050c012:
    FLD ST(3)
physicalRuntime_0050c014:
    FMUL st(0), ST(0)
physicalRuntime_0050c016:
    FMUL st(0), ST(1)
physicalRuntime_0050c018:
    FLD dword ptr [physicalRuntimeConstant008fc21c]
physicalRuntime_0050c01e:
    FADDP ST(1), ST(0)
physicalRuntime_0050c020:
    FMUL st(0), ST(2)
physicalRuntime_0050c022:
    FADD st(0), ST(3)
physicalRuntime_0050c024:
    FMULP ST(4), ST(0)
physicalRuntime_0050c026:
    FCOM qword ptr [physicalRuntimeConstant008fc130]
physicalRuntime_0050c02c:
    FNSTSW AX
physicalRuntime_0050c02e:
    SAHF
physicalRuntime_0050c02f:
    JA physicalRuntime_0050c047
physicalRuntime_0050c031:
    FLD ST(3)
physicalRuntime_0050c033:
    FMUL st(0), ST(0)
physicalRuntime_0050c035:
    FMULP ST(1), ST(0)
physicalRuntime_0050c037:
    FLD dword ptr [physicalRuntimeConstant008fc21c]
physicalRuntime_0050c03d:
    FADD ST(1), ST(0)
physicalRuntime_0050c03f:
    FXCH ST(1)
physicalRuntime_0050c041:
    FMUL st(0), ST(2)
physicalRuntime_0050c043:
    FADD st(0), ST(3)
physicalRuntime_0050c045:
    FMULP ST(4), ST(0)
physicalRuntime_0050c047:
    FSTP ST(2)
physicalRuntime_0050c049:
    FSTP ST(0)
physicalRuntime_0050c04b:
    FSTP ST(0)
physicalRuntime_0050c04d:
    FLD qword ptr [ESP + 0x28]
physicalRuntime_0050c051:
    FMUL st(0), ST(1)
physicalRuntime_0050c053:
    FST qword ptr [ESP + 0x28]
physicalRuntime_0050c057:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_0050c05e:
    FLD qword ptr [ESP + 0x30]
physicalRuntime_0050c062:
    FMUL st(0), ST(1)
physicalRuntime_0050c064:
    FST qword ptr [ESP + 0x30]
physicalRuntime_0050c068:
    FSTP dword ptr [ESP + 0xb4]
physicalRuntime_0050c06f:
    FLD qword ptr [ESP + 0x40]
physicalRuntime_0050c073:
    FMUL st(0), ST(1)
physicalRuntime_0050c075:
    FST qword ptr [ESP + 0x40]
physicalRuntime_0050c079:
    FSTP dword ptr [ESP + 0xb8]
physicalRuntime_0050c080:
    FLD qword ptr [ESP + 0x38]
physicalRuntime_0050c084:
    FMULP ST(1), ST(0)
physicalRuntime_0050c086:
    FST qword ptr [ESP + 0x38]
physicalRuntime_0050c08a:
    FSTP dword ptr [ESP + 0xbc]
physicalRuntime_0050c091:
    JMP physicalRuntime_0050c232
physicalRuntime_0050c096:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0050c09a:
    FCHS
physicalRuntime_0050c09c:
    FXCH ST(3)
physicalRuntime_0050c09e:
    FCHS
physicalRuntime_0050c0a0:
    FXCH ST(3)
physicalRuntime_0050c0a2:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_0050c0a6:
    FXCH ST(1)
physicalRuntime_0050c0a8:
    FCHS
physicalRuntime_0050c0aa:
    FXCH ST(1)
physicalRuntime_0050c0ac:
    FCHS
physicalRuntime_0050c0ae:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_0050c0b2:
    FCHS
physicalRuntime_0050c0b4:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_0050c0b8:
    FLD dword ptr [physicalRuntimeConstant008fc20c]
physicalRuntime_0050c0be:
    FLD dword ptr [physicalRuntimeConstant008fc210]
physicalRuntime_0050c0c4:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_0050c0c8:
    FCOMP dword ptr [physicalRuntimeConstant008fc208]
physicalRuntime_0050c0ce:
    FNSTSW AX
physicalRuntime_0050c0d0:
    SAHF
physicalRuntime_0050c0d1:
    JA physicalRuntime_0050c103
physicalRuntime_0050c0d3:
    FXCH ST(1)
physicalRuntime_0050c0d5:
    FMULP ST(2), ST(0)
physicalRuntime_0050c0d7:
    FLD dword ptr [physicalRuntimeConstant008fc200]
physicalRuntime_0050c0dd:
    FADD ST(2), ST(0)
physicalRuntime_0050c0df:
    FXCH ST(2)
physicalRuntime_0050c0e1:
    FMUL st(0), ST(0)
physicalRuntime_0050c0e3:
    FMULP ST(1), ST(0)
physicalRuntime_0050c0e5:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_0050c0e9:
    FLD ST(0)
physicalRuntime_0050c0eb:
    FMUL st(0), ST(2)
physicalRuntime_0050c0ed:
    FLD dword ptr [physicalRuntimeConstant008fc214]
physicalRuntime_0050c0f3:
    FADD st(0), ST(2)
physicalRuntime_0050c0f5:
    FADD st(0), ST(2)
physicalRuntime_0050c0f7:
    FMULP ST(1), ST(0)
physicalRuntime_0050c0f9:
    FADDP ST(3), ST(0)
physicalRuntime_0050c0fb:
    FXCH ST(1)
physicalRuntime_0050c0fd:
    FADDP ST(2), ST(0)
physicalRuntime_0050c0ff:
    FMULP ST(1), ST(0)
physicalRuntime_0050c101:
    JMP physicalRuntime_0050c130
physicalRuntime_0050c103:
    FXCH ST(1)
physicalRuntime_0050c105:
    FMULP ST(2), ST(0)
physicalRuntime_0050c107:
    FLD dword ptr [physicalRuntimeConstant008fc200]
physicalRuntime_0050c10d:
    FADD ST(2), ST(0)
physicalRuntime_0050c10f:
    FXCH ST(2)
physicalRuntime_0050c111:
    FMUL st(0), ST(0)
physicalRuntime_0050c113:
    FMULP ST(1), ST(0)
physicalRuntime_0050c115:
    FLD dword ptr [ESP]
physicalRuntime_0050c118:
    FLD ST(0)
physicalRuntime_0050c11a:
    FMUL st(0), ST(2)
physicalRuntime_0050c11c:
    FLD dword ptr [physicalRuntimeConstant008fc214]
physicalRuntime_0050c122:
    FADD st(0), ST(2)
physicalRuntime_0050c124:
    FADD st(0), ST(2)
physicalRuntime_0050c126:
    FMULP ST(1), ST(0)
physicalRuntime_0050c128:
    FADD st(0), ST(3)
physicalRuntime_0050c12a:
    FADDP ST(2), ST(0)
physicalRuntime_0050c12c:
    FMULP ST(1), ST(0)
physicalRuntime_0050c12e:
    FSUBP ST(1), ST(0)
physicalRuntime_0050c130:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0050c134:
    FLD qword ptr [ESP + 0x28]
physicalRuntime_0050c138:
    FSUB ST(1), ST(0)
physicalRuntime_0050c13a:
    FXCH ST(1)
physicalRuntime_0050c13c:
    FMUL st(0), ST(2)
physicalRuntime_0050c13e:
    FADDP ST(1), ST(0)
physicalRuntime_0050c140:
    FST qword ptr [ESP + 0x28]
physicalRuntime_0050c144:
    FMUL st(0), ST(0)
physicalRuntime_0050c146:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_0050c14a:
    FLD qword ptr [ESP + 0x30]
physicalRuntime_0050c14e:
    FSUB ST(1), ST(0)
physicalRuntime_0050c150:
    FXCH ST(1)
physicalRuntime_0050c152:
    FMUL st(0), ST(3)
physicalRuntime_0050c154:
    FADDP ST(1), ST(0)
physicalRuntime_0050c156:
    FST qword ptr [ESP + 0x30]
physicalRuntime_0050c15a:
    FMUL st(0), ST(0)
physicalRuntime_0050c15c:
    FLD qword ptr [ESP + 0x40]
physicalRuntime_0050c160:
    FSUB ST(5), ST(0)
physicalRuntime_0050c162:
    FXCH ST(3)
physicalRuntime_0050c164:
    FMUL ST(5), ST(0)
physicalRuntime_0050c166:
    FXCH ST(5)
physicalRuntime_0050c168:
    FADDP ST(3), ST(0)
physicalRuntime_0050c16a:
    FADDP ST(1), ST(0)
physicalRuntime_0050c16c:
    FXCH ST(1)
physicalRuntime_0050c16e:
    FST qword ptr [ESP + 0x40]
physicalRuntime_0050c172:
    FMUL st(0), ST(0)
physicalRuntime_0050c174:
    FLD qword ptr [ESP + 0x38]
physicalRuntime_0050c178:
    FSUB ST(3), ST(0)
physicalRuntime_0050c17a:
    FXCH ST(3)
physicalRuntime_0050c17c:
    FMULP ST(4), ST(0)
physicalRuntime_0050c17e:
    FXCH ST(3)
physicalRuntime_0050c180:
    FADDP ST(2), ST(0)
physicalRuntime_0050c182:
    FADDP ST(2), ST(0)
physicalRuntime_0050c184:
    FST qword ptr [ESP + 0x38]
physicalRuntime_0050c188:
    FMUL st(0), ST(0)
physicalRuntime_0050c18a:
    FADDP ST(1), ST(0)
physicalRuntime_0050c18c:
    FLD dword ptr [physicalRuntimeConstant008fc218]
physicalRuntime_0050c192:
    FLD dword ptr [physicalRuntimeConstant008fc21c]
physicalRuntime_0050c198:
    FADD st(0), ST(2)
physicalRuntime_0050c19a:
    FLD dword ptr [physicalRuntimeConstant008fc220]
physicalRuntime_0050c1a0:
    FMUL ST(1), ST(0)
physicalRuntime_0050c1a2:
    FXCH ST(1)
physicalRuntime_0050c1a4:
    FADD st(0), ST(2)
physicalRuntime_0050c1a6:
    FXCH ST(3)
physicalRuntime_0050c1a8:
    FCOM qword ptr [physicalRuntimeConstant008fc128]
physicalRuntime_0050c1ae:
    FNSTSW AX
physicalRuntime_0050c1b0:
    SAHF
physicalRuntime_0050c1b1:
    JA physicalRuntime_0050c1e8
physicalRuntime_0050c1b3:
    FLD ST(3)
physicalRuntime_0050c1b5:
    FMUL st(0), ST(0)
physicalRuntime_0050c1b7:
    FMUL st(0), ST(1)
physicalRuntime_0050c1b9:
    FLD dword ptr [physicalRuntimeConstant008fc21c]
physicalRuntime_0050c1bf:
    FADDP ST(1), ST(0)
physicalRuntime_0050c1c1:
    FMUL st(0), ST(2)
physicalRuntime_0050c1c3:
    FADD st(0), ST(3)
physicalRuntime_0050c1c5:
    FMULP ST(4), ST(0)
physicalRuntime_0050c1c7:
    FCOM qword ptr [physicalRuntimeConstant008fc130]
physicalRuntime_0050c1cd:
    FNSTSW AX
physicalRuntime_0050c1cf:
    SAHF
physicalRuntime_0050c1d0:
    JA physicalRuntime_0050c1e8
physicalRuntime_0050c1d2:
    FLD ST(3)
physicalRuntime_0050c1d4:
    FMUL st(0), ST(0)
physicalRuntime_0050c1d6:
    FMULP ST(1), ST(0)
physicalRuntime_0050c1d8:
    FLD dword ptr [physicalRuntimeConstant008fc21c]
physicalRuntime_0050c1de:
    FADD ST(1), ST(0)
physicalRuntime_0050c1e0:
    FXCH ST(1)
physicalRuntime_0050c1e2:
    FMUL st(0), ST(2)
physicalRuntime_0050c1e4:
    FADD st(0), ST(3)
physicalRuntime_0050c1e6:
    FMULP ST(4), ST(0)
physicalRuntime_0050c1e8:
    FSTP ST(2)
physicalRuntime_0050c1ea:
    FSTP ST(0)
physicalRuntime_0050c1ec:
    FSTP ST(0)
physicalRuntime_0050c1ee:
    FLD qword ptr [ESP + 0x28]
physicalRuntime_0050c1f2:
    FMUL st(0), ST(1)
physicalRuntime_0050c1f4:
    FST qword ptr [ESP + 0x28]
physicalRuntime_0050c1f8:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_0050c1ff:
    FLD qword ptr [ESP + 0x30]
physicalRuntime_0050c203:
    FMUL st(0), ST(1)
physicalRuntime_0050c205:
    FST qword ptr [ESP + 0x30]
physicalRuntime_0050c209:
    FSTP dword ptr [ESP + 0xb4]
physicalRuntime_0050c210:
    FLD qword ptr [ESP + 0x40]
physicalRuntime_0050c214:
    FMUL st(0), ST(1)
physicalRuntime_0050c216:
    FST qword ptr [ESP + 0x40]
physicalRuntime_0050c21a:
    FSTP dword ptr [ESP + 0xb8]
physicalRuntime_0050c221:
    FLD qword ptr [ESP + 0x38]
physicalRuntime_0050c225:
    FMULP ST(1), ST(0)
physicalRuntime_0050c227:
    FST qword ptr [ESP + 0x38]
physicalRuntime_0050c22b:
    FSTP dword ptr [ESP + 0xbc]
physicalRuntime_0050c232:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0050c236:
    FCOMP dword ptr [ESP + 0x8]
physicalRuntime_0050c23a:
    FNSTSW AX
physicalRuntime_0050c23c:
    SAHF
physicalRuntime_0050c23d:
    JBE physicalRuntime_0050c26a
physicalRuntime_0050c23f:
    FLD dword ptr [physicalRuntimeConstant008fc224]
physicalRuntime_0050c245:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0050c249:
    FSUBR st(0), ST(1)
physicalRuntime_0050c24b:
    FADD dword ptr [ESP + 0x8]
physicalRuntime_0050c24f:
    FCOMP dword ptr [physicalRuntimeConstant008fc228]
physicalRuntime_0050c255:
    FNSTSW AX
physicalRuntime_0050c257:
    SAHF
physicalRuntime_0050c258:
    JNC physicalRuntime_0050c8ed
physicalRuntime_0050c25e:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_0050c262:
    FADDP ST(1), ST(0)
physicalRuntime_0050c264:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_0050c268:
    JMP physicalRuntime_0050c29a
physicalRuntime_0050c26a:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0050c26e:
    FCOMP dword ptr [ESP + 0x8]
physicalRuntime_0050c272:
    FNSTSW AX
physicalRuntime_0050c274:
    SAHF
physicalRuntime_0050c275:
    JNC physicalRuntime_0050c29a
physicalRuntime_0050c277:
    FLD dword ptr [physicalRuntimeConstant008fc224]
physicalRuntime_0050c27d:
    FADD dword ptr [ESP + 0x48]
physicalRuntime_0050c281:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_0050c285:
    FSUBR st(0), ST(1)
physicalRuntime_0050c287:
    FCOMP dword ptr [physicalRuntimeConstant008fc228]
physicalRuntime_0050c28d:
    FNSTSW AX
physicalRuntime_0050c28f:
    SAHF
physicalRuntime_0050c290:
    JNC physicalRuntime_0050c8f4
physicalRuntime_0050c296:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_0050c29a:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0050c29e:
    FMUL dword ptr [ESP]
physicalRuntime_0050c2a1:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_0050c2a5:
    FMUL dword ptr [ESP + 0x4]
physicalRuntime_0050c2a9:
    FADDP ST(1), ST(0)
physicalRuntime_0050c2ab:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_0050c2af:
    FLD qword ptr [ESP + 0x38]
physicalRuntime_0050c2b3:
    FLD ST(0)
physicalRuntime_0050c2b5:
    FMUL st(0), ST(0)
physicalRuntime_0050c2b7:
    FLD qword ptr [ESP + 0x28]
physicalRuntime_0050c2bb:
    FLD ST(0)
physicalRuntime_0050c2bd:
    FMUL st(0), ST(0)
physicalRuntime_0050c2bf:
    FADD dword ptr [physicalRuntimeConstant008fc22c]
physicalRuntime_0050c2c5:
    FADD st(0), ST(2)
physicalRuntime_0050c2c7:
    MOV EAX,dword ptr [ESP + 0x110]
physicalRuntime_0050c2ce:
    FMUL dword ptr [physicalRuntimeConstant008fc230]
physicalRuntime_0050c2d4:
    FSTP dword ptr [ESP + 0x80]
physicalRuntime_0050c2db:
    FLD qword ptr [ESP + 0x40]
physicalRuntime_0050c2df:
    FLD ST(0)
physicalRuntime_0050c2e1:
    FMUL st(0), ST(4)
physicalRuntime_0050c2e3:
    FLD ST(2)
physicalRuntime_0050c2e5:
    MOV EDX,dword ptr [ESP + 0x80]
physicalRuntime_0050c2ec:
    FLD qword ptr [ESP + 0x30]
physicalRuntime_0050c2f0:
    FMUL ST(1), ST(0)
physicalRuntime_0050c2f2:
    FXCH ST(1)
physicalRuntime_0050c2f4:
    FSUB st(0), ST(2)
physicalRuntime_0050c2f6:
    FMUL dword ptr [physicalRuntimeConstant008fc230]
physicalRuntime_0050c2fc:
    FLD ST(1)
physicalRuntime_0050c2fe:
    FMUL st(0), ST(7)
physicalRuntime_0050c300:
    FXCH ST(1)
physicalRuntime_0050c302:
    FSTP dword ptr [ESP + 0x8c]
physicalRuntime_0050c309:
    FLD ST(4)
physicalRuntime_0050c30b:
    FMUL st(0), ST(4)
physicalRuntime_0050c30d:
    FADD st(0), ST(1)
physicalRuntime_0050c30f:
    FXCH ST(5)
physicalRuntime_0050c311:
    FMUL ST(7), ST(0)
physicalRuntime_0050c313:
    MOV EBP,dword ptr [ESP + 0x8c]
physicalRuntime_0050c31a:
    FXCH ST(5)
physicalRuntime_0050c31c:
    FMUL dword ptr [physicalRuntimeConstant008fc230]
physicalRuntime_0050c322:
    FST dword ptr [ESP + 0x10]
physicalRuntime_0050c326:
    FSTP dword ptr [ESP + 0x98]
physicalRuntime_0050c32d:
    FLD ST(1)
physicalRuntime_0050c32f:
    FMUL st(0), ST(5)
physicalRuntime_0050c331:
    FADDP ST(3), ST(0)
physicalRuntime_0050c333:
    FXCH ST(3)
physicalRuntime_0050c335:
    FMUL ST(4), ST(0)
physicalRuntime_0050c337:
    FXCH ST(3)
physicalRuntime_0050c339:
    FSUBP ST(4), ST(0)
physicalRuntime_0050c33b:
    FXCH ST(1)
physicalRuntime_0050c33d:
    FMUL dword ptr [physicalRuntimeConstant008fc230]
physicalRuntime_0050c343:
    FSTP dword ptr [ESP + 0x84]
physicalRuntime_0050c34a:
    FLD ST(0)
physicalRuntime_0050c34c:
    FMUL st(0), ST(0)
physicalRuntime_0050c34e:
    MOV ECX,dword ptr [ESP + 0x84]
physicalRuntime_0050c355:
    FADD dword ptr [physicalRuntimeConstant008fc22c]
physicalRuntime_0050c35b:
    FADD st(0), ST(4)
physicalRuntime_0050c35d:
    FMUL dword ptr [physicalRuntimeConstant008fc230]
physicalRuntime_0050c363:
    FSTP dword ptr [ESP + 0x90]
physicalRuntime_0050c36a:
    FLD ST(0)
physicalRuntime_0050c36c:
    FMUL st(0), ST(2)
physicalRuntime_0050c36e:
    FSUB st(0), ST(5)
physicalRuntime_0050c370:
    FMUL dword ptr [physicalRuntimeConstant008fc230]
physicalRuntime_0050c376:
    FXCH ST(1)
physicalRuntime_0050c378:
    FMUL st(0), ST(2)
physicalRuntime_0050c37a:
    FADDP ST(5), ST(0)
physicalRuntime_0050c37c:
    FST dword ptr [ESP + 0x9c]
physicalRuntime_0050c383:
    FXCH ST(1)
physicalRuntime_0050c385:
    FMUL st(0), ST(0)
physicalRuntime_0050c387:
    FXCH ST(1)
physicalRuntime_0050c389:
    FCHS
physicalRuntime_0050c38b:
    FXCH ST(2)
physicalRuntime_0050c38d:
    FMUL dword ptr [physicalRuntimeConstant008fc230]
physicalRuntime_0050c393:
    FSTP dword ptr [ESP + 0x88]
physicalRuntime_0050c39a:
    FXCH ST(3)
physicalRuntime_0050c39c:
    FMUL dword ptr [physicalRuntimeConstant008fc230]
physicalRuntime_0050c3a2:
    MOV EBX,dword ptr [ESP + 0x88]
physicalRuntime_0050c3a9:
    FSTP dword ptr [ESP + 0x94]
physicalRuntime_0050c3b0:
    FXCH ST(2)
physicalRuntime_0050c3b2:
    FADD dword ptr [physicalRuntimeConstant008fc22c]
physicalRuntime_0050c3b8:
    FADDP ST(1), ST(0)
physicalRuntime_0050c3ba:
    FMUL dword ptr [physicalRuntimeConstant008fc230]
physicalRuntime_0050c3c0:
    FST dword ptr [ESP + 0xa0]
physicalRuntime_0050c3c7:
    FCHS
physicalRuntime_0050c3c9:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_0050c3cd:
    FSTP dword ptr [ESP + 0xa4]
physicalRuntime_0050c3d4:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_0050c3d8:
    FSTP dword ptr [ESP + 0xa8]
physicalRuntime_0050c3df:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0050c3e3:
    FSTP dword ptr [ESP + 0xac]
physicalRuntime_0050c3ea:
    MOV dword ptr [EAX],EDX
physicalRuntime_0050c3ec:
    MOV EDX,dword ptr [ESP + 0x90]
physicalRuntime_0050c3f3:
    MOV dword ptr [EAX + 0x4],ECX
physicalRuntime_0050c3f6:
    MOV dword ptr [EAX + 0x8],EBX
physicalRuntime_0050c3f9:
    MOV dword ptr [EAX + 0xc],EBP
physicalRuntime_0050c3fc:
    MOV dword ptr [EAX + 0x10],EDX
physicalRuntime_0050c3ff:
    MOV EDX,dword ptr [ESP + 0x94]
physicalRuntime_0050c406:
    MOV dword ptr [EAX + 0x14],EDX
physicalRuntime_0050c409:
    MOV EDX,dword ptr [ESP + 0x98]
physicalRuntime_0050c410:
    MOV dword ptr [EAX + 0x18],EDX
physicalRuntime_0050c413:
    MOV EDX,dword ptr [ESP + 0x9c]
physicalRuntime_0050c41a:
    MOV dword ptr [EAX + 0x1c],EDX
physicalRuntime_0050c41d:
    MOV EDX,dword ptr [ESP + 0xa0]
physicalRuntime_0050c424:
    MOV dword ptr [EAX + 0x20],EDX
physicalRuntime_0050c427:
    MOV EDX,dword ptr [ESP + 0xa4]
physicalRuntime_0050c42e:
    MOV dword ptr [EAX + 0x24],EDX
physicalRuntime_0050c431:
    MOV EDX,dword ptr [ESP + 0xa8]
physicalRuntime_0050c438:
    MOV dword ptr [EAX + 0x28],EDX
physicalRuntime_0050c43b:
    MOV EDX,dword ptr [ESP + 0xac]
physicalRuntime_0050c442:
    MOV dword ptr [EAX + 0x2c],EDX
physicalRuntime_0050c445:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0050c449:
    FCHS
physicalRuntime_0050c44b:
    FSTP dword ptr [ESP + 0xf0]
physicalRuntime_0050c452:
    FXCH ST(1)
physicalRuntime_0050c454:
    FSTP dword ptr [ESP + 0xf4]
physicalRuntime_0050c45b:
    FSTP dword ptr [ESP + 0xf8]
physicalRuntime_0050c462:
    MOV EDX,dword ptr [ESP + 0xf0]
physicalRuntime_0050c469:
    MOV dword ptr [EAX + 0x18],EDX
physicalRuntime_0050c46c:
    MOV EDX,dword ptr [ESP + 0xf4]
physicalRuntime_0050c473:
    MOV dword ptr [EAX + 0x1c],EDX
physicalRuntime_0050c476:
    MOV EDX,dword ptr [ESP + 0xf8]
physicalRuntime_0050c47d:
    MOV dword ptr [EAX + 0x20],EDX
physicalRuntime_0050c480:
    XOR EAX,EAX
physicalRuntime_0050c482:
    MOV dword ptr [ESP + 0xc0],EAX
physicalRuntime_0050c489:
    MOV dword ptr [ESP + 0xc4],EAX
physicalRuntime_0050c490:
    MOV dword ptr [ESP + 0xc8],EAX
physicalRuntime_0050c497:
    MOV dword ptr [ESP + 0xcc],EAX
physicalRuntime_0050c49e:
    MOV dword ptr [ESP + 0xd0],EAX
physicalRuntime_0050c4a5:
    MOV dword ptr [ESP + 0xd4],EAX
physicalRuntime_0050c4ac:
    MOV dword ptr [ESP + 0xd8],EAX
physicalRuntime_0050c4b3:
    MOV dword ptr [ESP + 0xdc],EAX
physicalRuntime_0050c4ba:
    MOV dword ptr [ESP + 0xe0],EAX
physicalRuntime_0050c4c1:
    MOV dword ptr [ESP + 0xe4],EAX
physicalRuntime_0050c4c8:
    MOV dword ptr [ESP + 0xe8],EAX
physicalRuntime_0050c4cf:
    MOV dword ptr [ESP + 0xec],EAX
physicalRuntime_0050c4d6:
    MOV EDX,0x3f800000
physicalRuntime_0050c4db:
    MOV dword ptr [ESP + 0xe0],EDX
physicalRuntime_0050c4e2:
    FLD dword ptr [physicalRuntimeConstant008fc200]
physicalRuntime_0050c4e8:
    FLD dword ptr [physicalRuntimeConstant008fc200]
physicalRuntime_0050c4ee:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0050c4f2:
    FCOMP dword ptr [physicalRuntimeConstant008fc204]
physicalRuntime_0050c4f8:
    FNSTSW AX
physicalRuntime_0050c4fa:
    SAHF
physicalRuntime_0050c4fb:
    JZ physicalRuntime_0050c8c2
physicalRuntime_0050c501:
    FSTP ST(1)
physicalRuntime_0050c503:
    FSTP ST(0)
physicalRuntime_0050c505:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0050c509:
    FSINCOS
physicalRuntime_0050c50b:
    FXCH ST(1)
physicalRuntime_0050c50d:
    FST dword ptr [ESP + 0x48]
physicalRuntime_0050c511:
    FLD ST(1)
physicalRuntime_0050c513:
    FXCH ST(2)
physicalRuntime_0050c515:
    FST dword ptr [ESP + 0xd0]
physicalRuntime_0050c51c:
    FST dword ptr [ESP + 0xc0]
physicalRuntime_0050c523:
    FXCH ST(1)
physicalRuntime_0050c525:
    FST dword ptr [ESP + 0xcc]
physicalRuntime_0050c52c:
    FCHS
physicalRuntime_0050c52e:
    FST dword ptr [ESP + 0x18]
physicalRuntime_0050c532:
    FSTP dword ptr [ESP + 0xc4]
physicalRuntime_0050c539:
    FXCH ST(1)
physicalRuntime_0050c53b:
    FST dword ptr [ESP + 0x40]
physicalRuntime_0050c53f:
    MOV EAX,dword ptr [ESP + 0x110]
physicalRuntime_0050c546:
    FLD ST(0)
physicalRuntime_0050c548:
    FXCH ST(2)
physicalRuntime_0050c54a:
    FST dword ptr [ESP + 0x38]
physicalRuntime_0050c54e:
    FLD dword ptr [EAX + 0x18]
physicalRuntime_0050c551:
    FLD ST(0)
physicalRuntime_0050c553:
    FLD dword ptr [EAX]
physicalRuntime_0050c555:
    FMUL ST(5), ST(0)
physicalRuntime_0050c557:
    FLD dword ptr [EAX + 0xc]
physicalRuntime_0050c55a:
    FMUL ST(4), ST(0)
physicalRuntime_0050c55c:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_0050c560:
    FMUL st(0), ST(1)
physicalRuntime_0050c562:
    FADDP ST(7), ST(0)
physicalRuntime_0050c564:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_0050c56b:
    FMUL ST(3), ST(0)
physicalRuntime_0050c56d:
    FXCH ST(3)
physicalRuntime_0050c56f:
    FADDP ST(7), ST(0)
physicalRuntime_0050c571:
    FXCH ST(6)
physicalRuntime_0050c573:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_0050c577:
    FLD ST(5)
physicalRuntime_0050c579:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0050c57d:
    FMUL st(0), ST(2)
physicalRuntime_0050c57f:
    FADDP ST(5), ST(0)
physicalRuntime_0050c581:
    FLD ST(3)
physicalRuntime_0050c583:
    FMUL dword ptr [ESP + 0xd4]
physicalRuntime_0050c58a:
    FADDP ST(5), ST(0)
physicalRuntime_0050c58c:
    FXCH ST(4)
physicalRuntime_0050c58e:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_0050c592:
    FLD ST(0)
physicalRuntime_0050c594:
    FMUL dword ptr [ESP + 0xd8]
physicalRuntime_0050c59b:
    FLD dword ptr [ESP + 0xdc]
physicalRuntime_0050c5a2:
    FMUL ST(5), ST(0)
physicalRuntime_0050c5a4:
    FXCH ST(5)
physicalRuntime_0050c5a6:
    FADDP ST(1), ST(0)
physicalRuntime_0050c5a8:
    FLD dword ptr [physicalRuntimeConstant008fc200]
physicalRuntime_0050c5ae:
    FMUL st(0), ST(4)
physicalRuntime_0050c5b0:
    FADDP ST(1), ST(0)
physicalRuntime_0050c5b2:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_0050c5b6:
    FLD dword ptr [ESP + 0xe4]
physicalRuntime_0050c5bd:
    FMUL ST(1), ST(0)
physicalRuntime_0050c5bf:
    FXCH ST(1)
physicalRuntime_0050c5c1:
    FADD dword ptr [EAX + 0x24]
physicalRuntime_0050c5c4:
    FXCH ST(6)
physicalRuntime_0050c5c6:
    FMUL dword ptr [ESP + 0xe8]
physicalRuntime_0050c5cd:
    FADDP ST(6), ST(0)
physicalRuntime_0050c5cf:
    FXCH ST(2)
physicalRuntime_0050c5d1:
    FMUL dword ptr [ESP + 0xec]
physicalRuntime_0050c5d8:
    FADDP ST(5), ST(0)
physicalRuntime_0050c5da:
    FXCH ST(4)
physicalRuntime_0050c5dc:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_0050c5e0:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_0050c5e3:
    FMUL ST(3), ST(0)
physicalRuntime_0050c5e5:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_0050c5e9:
    FLD dword ptr [EAX + 0x10]
physicalRuntime_0050c5ec:
    FMUL ST(1), ST(0)
physicalRuntime_0050c5ee:
    FXCH ST(1)
physicalRuntime_0050c5f0:
    FADDP ST(5), ST(0)
physicalRuntime_0050c5f2:
    FLD dword ptr [EAX + 0x1c]
physicalRuntime_0050c5f5:
    FLD ST(0)
physicalRuntime_0050c5f7:
    FMULP ST(7), ST(0)
physicalRuntime_0050c5f9:
    FXCH ST(6)
physicalRuntime_0050c5fb:
    FADDP ST(5), ST(0)
physicalRuntime_0050c5fd:
    FLD ST(5)
physicalRuntime_0050c5ff:
    FXCH ST(5)
physicalRuntime_0050c601:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_0050c605:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0050c609:
    FMUL st(0), ST(2)
physicalRuntime_0050c60b:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_0050c60f:
    FMUL st(0), ST(2)
physicalRuntime_0050c611:
    FADDP ST(1), ST(0)
physicalRuntime_0050c613:
    FLD dword ptr [ESP + 0xd4]
physicalRuntime_0050c61a:
    FMUL ST(6), ST(0)
physicalRuntime_0050c61c:
    FXCH ST(6)
physicalRuntime_0050c61e:
    FADDP ST(1), ST(0)
physicalRuntime_0050c620:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_0050c624:
    FLD ST(1)
physicalRuntime_0050c626:
    FLD ST(1)
physicalRuntime_0050c628:
    FXCH ST(1)
physicalRuntime_0050c62a:
    FMUL dword ptr [ESP + 0xd8]
physicalRuntime_0050c631:
    FXCH ST(1)
physicalRuntime_0050c633:
    FMUL st(0), ST(5)
physicalRuntime_0050c635:
    FADDP ST(1), ST(0)
physicalRuntime_0050c637:
    FLD dword ptr [physicalRuntimeConstant008fc200]
physicalRuntime_0050c63d:
    FMUL st(0), ST(7)
physicalRuntime_0050c63f:
    FADDP ST(1), ST(0)
physicalRuntime_0050c641:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_0050c645:
    FXCH ST(1)
physicalRuntime_0050c647:
    FMUL st(0), ST(2)
physicalRuntime_0050c649:
    FADD dword ptr [EAX + 0x28]
physicalRuntime_0050c64c:
    FXCH ST(1)
physicalRuntime_0050c64e:
    FMUL dword ptr [ESP + 0xe8]
physicalRuntime_0050c655:
    FADDP ST(1), ST(0)
physicalRuntime_0050c657:
    FXCH ST(4)
physicalRuntime_0050c659:
    FMUL dword ptr [ESP + 0xec]
physicalRuntime_0050c660:
    FADDP ST(4), ST(0)
physicalRuntime_0050c662:
    FXCH ST(3)
physicalRuntime_0050c664:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0050c668:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_0050c66b:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_0050c66f:
    FMUL st(0), ST(1)
physicalRuntime_0050c671:
    FLD dword ptr [EAX + 0x14]
physicalRuntime_0050c674:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_0050c678:
    FMUL st(0), ST(1)
physicalRuntime_0050c67a:
    FADDP ST(2), ST(0)
physicalRuntime_0050c67c:
    FLD dword ptr [EAX + 0x20]
physicalRuntime_0050c67f:
    FMUL ST(5), ST(0)
physicalRuntime_0050c681:
    FXCH ST(1)
physicalRuntime_0050c683:
    FMUL ST(4), ST(0)
physicalRuntime_0050c685:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_0050c68c:
    FMUL st(0), ST(2)
physicalRuntime_0050c68e:
    FADDP ST(3), ST(0)
physicalRuntime_0050c690:
    FXCH ST(2)
physicalRuntime_0050c692:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_0050c696:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0050c69a:
    FMUL st(0), ST(3)
physicalRuntime_0050c69c:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_0050c6a0:
    FMUL st(0), ST(3)
physicalRuntime_0050c6a2:
    FADDP ST(1), ST(0)
physicalRuntime_0050c6a4:
    FADDP ST(5), ST(0)
physicalRuntime_0050c6a6:
    FXCH ST(4)
physicalRuntime_0050c6a8:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_0050c6ac:
    FLD dword ptr [ESP + 0xd8]
physicalRuntime_0050c6b3:
    FMUL st(0), ST(2)
physicalRuntime_0050c6b5:
    FADDP ST(3), ST(0)
physicalRuntime_0050c6b7:
    FXCH ST(4)
physicalRuntime_0050c6b9:
    FMULP ST(1), ST(0)
physicalRuntime_0050c6bb:
    FLD dword ptr [physicalRuntimeConstant008fc200]
physicalRuntime_0050c6c1:
    FMUL st(0), ST(3)
physicalRuntime_0050c6c3:
    FADDP ST(2), ST(0)
physicalRuntime_0050c6c5:
    FXCH ST(1)
physicalRuntime_0050c6c7:
    FSTP dword ptr [ESP]
physicalRuntime_0050c6ca:
    FADD dword ptr [EAX + 0x2c]
physicalRuntime_0050c6cd:
    FXCH ST(2)
physicalRuntime_0050c6cf:
    FMUL dword ptr [ESP + 0xe8]
physicalRuntime_0050c6d6:
    FADDP ST(2), ST(0)
physicalRuntime_0050c6d8:
    FMUL dword ptr [ESP + 0xec]
physicalRuntime_0050c6df:
    FADDP ST(1), ST(0)
physicalRuntime_0050c6e1:
    FSTP dword ptr [ESP + 0x4c]
physicalRuntime_0050c6e5:
    FLD dword ptr [ESI + EDI*0x1 + 0x14]
physicalRuntime_0050c6e9:
    FLD dword ptr [ESI + EDI*0x1 + 0x18]
physicalRuntime_0050c6ed:
    FLD ST(1)
physicalRuntime_0050c6ef:
    FLD ST(1)
physicalRuntime_0050c6f1:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_0050c6f5:
    FMUL ST(2), ST(0)
physicalRuntime_0050c6f7:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0050c6fb:
    FMUL ST(2), ST(0)
physicalRuntime_0050c6fd:
    FXCH ST(2)
physicalRuntime_0050c6ff:
    FADDP ST(3), ST(0)
physicalRuntime_0050c701:
    FLD dword ptr [ESI + EDI*0x1 + 0x1c]
physicalRuntime_0050c705:
    FLD ST(0)
physicalRuntime_0050c707:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0050c70b:
    FMUL ST(1), ST(0)
physicalRuntime_0050c70d:
    FXCH ST(1)
physicalRuntime_0050c70f:
    FADDP ST(5), ST(0)
physicalRuntime_0050c711:
    FXCH ST(4)
physicalRuntime_0050c713:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_0050c717:
    MOV EDX,dword ptr [ESP + 0x50]
physicalRuntime_0050c71b:
    FLD dword ptr [ESI + EDI*0x1 + 0x20]
physicalRuntime_0050c71f:
    FMUL st(0), ST(2)
physicalRuntime_0050c721:
    FLD dword ptr [ESI + EDI*0x1 + 0x24]
physicalRuntime_0050c725:
    FMUL st(0), ST(4)
physicalRuntime_0050c727:
    FADDP ST(1), ST(0)
physicalRuntime_0050c729:
    FLD dword ptr [ESI + EDI*0x1 + 0x28]
physicalRuntime_0050c72d:
    FMUL st(0), ST(5)
physicalRuntime_0050c72f:
    FADDP ST(1), ST(0)
physicalRuntime_0050c731:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_0050c735:
    MOV EBP,dword ptr [ESP + 0x5c]
physicalRuntime_0050c739:
    FLD dword ptr [ESI + EDI*0x1 + 0x2c]
physicalRuntime_0050c73d:
    FMUL st(0), ST(2)
physicalRuntime_0050c73f:
    FLD dword ptr [ESI + EDI*0x1 + 0x30]
physicalRuntime_0050c743:
    FMUL st(0), ST(4)
physicalRuntime_0050c745:
    FADDP ST(1), ST(0)
physicalRuntime_0050c747:
    FLD dword ptr [ESI + EDI*0x1 + 0x34]
physicalRuntime_0050c74b:
    FMUL st(0), ST(5)
physicalRuntime_0050c74d:
    FADDP ST(1), ST(0)
physicalRuntime_0050c74f:
    FSTP dword ptr [ESP + 0x68]
physicalRuntime_0050c753:
    FLD dword ptr [ESI + EDI*0x1 + 0x38]
physicalRuntime_0050c757:
    FMUL ST(2), ST(0)
physicalRuntime_0050c759:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_0050c75d:
    FADDP ST(3), ST(0)
physicalRuntime_0050c75f:
    FLD dword ptr [ESI + EDI*0x1 + 0x3c]
physicalRuntime_0050c763:
    FMUL ST(4), ST(0)
physicalRuntime_0050c765:
    FXCH ST(4)
physicalRuntime_0050c767:
    FADDP ST(3), ST(0)
physicalRuntime_0050c769:
    FLD dword ptr [ESI + EDI*0x1 + 0x40]
physicalRuntime_0050c76d:
    FMUL ST(5), ST(0)
physicalRuntime_0050c76f:
    FXCH ST(5)
physicalRuntime_0050c771:
    FADDP ST(3), ST(0)
physicalRuntime_0050c773:
    FXCH ST(2)
physicalRuntime_0050c775:
    FSTP dword ptr [ESP + 0x74]
physicalRuntime_0050c779:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0050c77d:
    FMUL ST(6), ST(0)
physicalRuntime_0050c77f:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_0050c783:
    FMUL ST(6), ST(0)
physicalRuntime_0050c785:
    FXCH ST(6)
physicalRuntime_0050c787:
    FADDP ST(7), ST(0)
physicalRuntime_0050c789:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_0050c78d:
    FMUL ST(2), ST(0)
physicalRuntime_0050c78f:
    FXCH ST(2)
physicalRuntime_0050c791:
    FADDP ST(7), ST(0)
physicalRuntime_0050c793:
    FXCH ST(6)
physicalRuntime_0050c795:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_0050c799:
    MOV ECX,dword ptr [ESP + 0x54]
physicalRuntime_0050c79d:
    FLD dword ptr [ESI + EDI*0x1 + 0x20]
physicalRuntime_0050c7a1:
    FMUL st(0), ST(6)
physicalRuntime_0050c7a3:
    FLD dword ptr [ESI + EDI*0x1 + 0x24]
physicalRuntime_0050c7a7:
    FMUL st(0), ST(6)
physicalRuntime_0050c7a9:
    FADDP ST(1), ST(0)
physicalRuntime_0050c7ab:
    FLD dword ptr [ESI + EDI*0x1 + 0x28]
physicalRuntime_0050c7af:
    FMUL st(0), ST(2)
physicalRuntime_0050c7b1:
    FADDP ST(1), ST(0)
physicalRuntime_0050c7b3:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_0050c7b7:
    FLD dword ptr [ESI + EDI*0x1 + 0x2c]
physicalRuntime_0050c7bb:
    FMUL st(0), ST(6)
physicalRuntime_0050c7bd:
    FXCH ST(2)
physicalRuntime_0050c7bf:
    FMUL ST(6), ST(0)
physicalRuntime_0050c7c1:
    FLD dword ptr [ESI + EDI*0x1 + 0x30]
physicalRuntime_0050c7c5:
    FMUL st(0), ST(6)
physicalRuntime_0050c7c7:
    FADDP ST(3), ST(0)
physicalRuntime_0050c7c9:
    FLD dword ptr [ESI + EDI*0x1 + 0x34]
physicalRuntime_0050c7cd:
    FMUL st(0), ST(2)
physicalRuntime_0050c7cf:
    FADDP ST(3), ST(0)
physicalRuntime_0050c7d1:
    FXCH ST(2)
physicalRuntime_0050c7d3:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_0050c7d7:
    FXCH ST(2)
physicalRuntime_0050c7d9:
    FMUL ST(4), ST(0)
physicalRuntime_0050c7db:
    FXCH ST(2)
physicalRuntime_0050c7dd:
    FMUL st(0), ST(3)
physicalRuntime_0050c7df:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_0050c7e3:
    FADDP ST(6), ST(0)
physicalRuntime_0050c7e5:
    FXCH ST(4)
physicalRuntime_0050c7e7:
    FADDP ST(5), ST(0)
physicalRuntime_0050c7e9:
    FXCH ST(3)
physicalRuntime_0050c7eb:
    FADDP ST(4), ST(0)
physicalRuntime_0050c7ed:
    FXCH ST(3)
physicalRuntime_0050c7ef:
    FSTP dword ptr [ESP + 0x78]
physicalRuntime_0050c7f3:
    FLD dword ptr [ESI + EDI*0x1 + 0x14]
physicalRuntime_0050c7f7:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_0050c7fb:
    FMUL ST(1), ST(0)
physicalRuntime_0050c7fd:
    FLD dword ptr [ESI + EDI*0x1 + 0x18]
physicalRuntime_0050c801:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0050c805:
    FMUL ST(1), ST(0)
physicalRuntime_0050c807:
    FXCH ST(1)
physicalRuntime_0050c809:
    FADDP ST(3), ST(0)
physicalRuntime_0050c80b:
    FLD dword ptr [ESI + EDI*0x1 + 0x1c]
physicalRuntime_0050c80f:
    FLD dword ptr [ESP]
physicalRuntime_0050c812:
    FMUL ST(1), ST(0)
physicalRuntime_0050c814:
    FXCH ST(1)
physicalRuntime_0050c816:
    FADDP ST(4), ST(0)
physicalRuntime_0050c818:
    FXCH ST(3)
physicalRuntime_0050c81a:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_0050c81e:
    MOV EBX,dword ptr [ESP + 0x58]
physicalRuntime_0050c822:
    FLD dword ptr [ESI + EDI*0x1 + 0x20]
physicalRuntime_0050c826:
    FMUL st(0), ST(2)
physicalRuntime_0050c828:
    FLD dword ptr [ESI + EDI*0x1 + 0x24]
physicalRuntime_0050c82c:
    FMUL st(0), ST(2)
physicalRuntime_0050c82e:
    FADDP ST(1), ST(0)
physicalRuntime_0050c830:
    FLD dword ptr [ESI + EDI*0x1 + 0x28]
physicalRuntime_0050c834:
    FMUL st(0), ST(4)
physicalRuntime_0050c836:
    FADDP ST(1), ST(0)
physicalRuntime_0050c838:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_0050c83c:
    FLD dword ptr [ESI + EDI*0x1 + 0x2c]
physicalRuntime_0050c840:
    FMUL st(0), ST(2)
physicalRuntime_0050c842:
    FXCH ST(5)
physicalRuntime_0050c844:
    FMULP ST(2), ST(0)
physicalRuntime_0050c846:
    FLD dword ptr [ESI + EDI*0x1 + 0x30]
physicalRuntime_0050c84a:
    FMUL st(0), ST(1)
physicalRuntime_0050c84c:
    FADDP ST(5), ST(0)
physicalRuntime_0050c84e:
    FLD dword ptr [ESI + EDI*0x1 + 0x34]
physicalRuntime_0050c852:
    FMUL st(0), ST(3)
physicalRuntime_0050c854:
    FADDP ST(5), ST(0)
physicalRuntime_0050c856:
    FXCH ST(4)
physicalRuntime_0050c858:
    FSTP dword ptr [ESP + 0x70]
physicalRuntime_0050c85c:
    FXCH ST(4)
physicalRuntime_0050c85e:
    FMULP ST(3), ST(0)
physicalRuntime_0050c860:
    FMULP ST(1), ST(0)
physicalRuntime_0050c862:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_0050c866:
    FADDP ST(3), ST(0)
physicalRuntime_0050c868:
    FXCH ST(1)
physicalRuntime_0050c86a:
    FADDP ST(2), ST(0)
physicalRuntime_0050c86c:
    FADDP ST(1), ST(0)
physicalRuntime_0050c86e:
    MOV ESI,dword ptr [ESP + 0x60]
physicalRuntime_0050c872:
    MOV EDI,dword ptr [ESP + 0x64]
physicalRuntime_0050c876:
    FSTP dword ptr [ESP + 0x7c]
physicalRuntime_0050c87a:
    MOV dword ptr [EAX],EDX
physicalRuntime_0050c87c:
    MOV dword ptr [EAX + 0x4],ECX
physicalRuntime_0050c87f:
    MOV EDX,dword ptr [ESP + 0x68]
physicalRuntime_0050c883:
    MOV dword ptr [EAX + 0x8],EBX
physicalRuntime_0050c886:
    MOV dword ptr [EAX + 0xc],EBP
physicalRuntime_0050c889:
    MOV dword ptr [EAX + 0x10],ESI
physicalRuntime_0050c88c:
    MOV dword ptr [EAX + 0x14],EDI
physicalRuntime_0050c88f:
    MOV dword ptr [EAX + 0x18],EDX
physicalRuntime_0050c892:
    MOV EDX,dword ptr [ESP + 0x6c]
physicalRuntime_0050c896:
    MOV dword ptr [EAX + 0x1c],EDX
physicalRuntime_0050c899:
    MOV EDX,dword ptr [ESP + 0x70]
physicalRuntime_0050c89d:
    MOV dword ptr [EAX + 0x20],EDX
physicalRuntime_0050c8a0:
    MOV EDX,dword ptr [ESP + 0x74]
physicalRuntime_0050c8a4:
    MOV dword ptr [EAX + 0x24],EDX
physicalRuntime_0050c8a7:
    MOV EDX,dword ptr [ESP + 0x78]
physicalRuntime_0050c8ab:
    MOV dword ptr [EAX + 0x28],EDX
physicalRuntime_0050c8ae:
    MOV EDX,dword ptr [ESP + 0x7c]
physicalRuntime_0050c8b2:
    MOV dword ptr [EAX + 0x2c],EDX
physicalRuntime_0050c8b5:
    ADD ESP,0xfc
physicalRuntime_0050c8bb:
    POP EBX
physicalRuntime_0050c8bc:
    POP EBP
physicalRuntime_0050c8bd:
    POP ESI
physicalRuntime_0050c8be:
    POP EDI
physicalRuntime_0050c8bf:
    RET 0x4
physicalRuntime_0050c8c2:
    MOV dword ptr [ESP + 0xc0],EDX
physicalRuntime_0050c8c9:
    MOV dword ptr [ESP + 0xd0],EDX
physicalRuntime_0050c8d0:
    FLD dword ptr [ESP + 0xcc]
physicalRuntime_0050c8d7:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_0050c8db:
    FLD dword ptr [ESP + 0xc4]
physicalRuntime_0050c8e2:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_0050c8e6:
    FXCH ST(1)
physicalRuntime_0050c8e8:
    JMP physicalRuntime_0050c539
physicalRuntime_0050c8ed:
    FSTP ST(0)
physicalRuntime_0050c8ef:
    JMP physicalRuntime_0050c26a
physicalRuntime_0050c8f4:
    FSTP ST(0)
physicalRuntime_0050c8f6:
    JMP physicalRuntime_0050c29a
