//Complete original007daeb0; recovery\native\output\garage_ground_leaves_and_damage_parameters\function_007daeb0.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_007daeb0:
    PUSH EDI
physicalRuntime_007daeb1:
    PUSH ESI
physicalRuntime_007daeb2:
    PUSH EBX
physicalRuntime_007daeb3:
    SUB ESP,0xc
physicalRuntime_007daeb6:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_007daeba:
    MOV EBX,dword ptr [ESP + 0x20]
physicalRuntime_007daebe:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_007daec1:
    FLD dword ptr [EDX + 0x14]
physicalRuntime_007daec4:
    FCOM ST(1)
physicalRuntime_007daec6:
    FNSTSW AX
physicalRuntime_007daec8:
    SAHF
physicalRuntime_007daec9:
    JC physicalRuntime_007daee1
physicalRuntime_007daecb:
    FLD dword ptr [EDX + 0xc]
physicalRuntime_007daece:
    FCOMP dword ptr [EDX + 0x18]
physicalRuntime_007daed1:
    FNSTSW AX
physicalRuntime_007daed3:
    SAHF
physicalRuntime_007daed4:
    JA physicalRuntime_007daee1
physicalRuntime_007daed6:
    FLD dword ptr [EDX + 0x10]
physicalRuntime_007daed9:
    FCOMP dword ptr [EDX + 0x1c]
physicalRuntime_007daedc:
    FNSTSW AX
physicalRuntime_007daede:
    SAHF
physicalRuntime_007daedf:
    JBE physicalRuntime_007daee8
physicalRuntime_007daee1:
    MOV EAX,0x1
physicalRuntime_007daee6:
    JMP physicalRuntime_007daeea
physicalRuntime_007daee8:
    XOR EAX,EAX
physicalRuntime_007daeea:
    TEST EAX,EAX
physicalRuntime_007daeec:
    JNZ physicalRuntime_007daf5f
physicalRuntime_007daeee:
    FXCH ST(1)
physicalRuntime_007daef0:
    FCOMP dword ptr [EBX + 0x8c]
physicalRuntime_007daef6:
    FNSTSW AX
physicalRuntime_007daef8:
    SAHF
physicalRuntime_007daef9:
    JA physicalRuntime_007daf59
physicalRuntime_007daefb:
    FCOMP dword ptr [EBX + 0x80]
physicalRuntime_007daf01:
    FNSTSW AX
physicalRuntime_007daf03:
    SAHF
physicalRuntime_007daf04:
    JC physicalRuntime_007daf55
physicalRuntime_007daf06:
    FLD dword ptr [EDX + 0xc]
physicalRuntime_007daf09:
    FCOMP dword ptr [EBX + 0x90]
physicalRuntime_007daf0f:
    FNSTSW AX
physicalRuntime_007daf11:
    SAHF
physicalRuntime_007daf12:
    JA physicalRuntime_007daf51
physicalRuntime_007daf14:
    FLD dword ptr [EDX + 0x18]
physicalRuntime_007daf17:
    FCOMP dword ptr [EBX + 0x84]
physicalRuntime_007daf1d:
    FNSTSW AX
physicalRuntime_007daf1f:
    SAHF
physicalRuntime_007daf20:
    JC physicalRuntime_007daf4d
physicalRuntime_007daf22:
    FLD dword ptr [EDX + 0x10]
physicalRuntime_007daf25:
    FCOMP dword ptr [EBX + 0x94]
physicalRuntime_007daf2b:
    FNSTSW AX
physicalRuntime_007daf2d:
    SAHF
physicalRuntime_007daf2e:
    JA physicalRuntime_007daf49
physicalRuntime_007daf30:
    FLD dword ptr [EDX + 0x1c]
physicalRuntime_007daf33:
    FCOMP dword ptr [EBX + 0x88]
physicalRuntime_007daf39:
    FNSTSW AX
physicalRuntime_007daf3b:
    SAHF
physicalRuntime_007daf3c:
    JNC physicalRuntime_007daf42
physicalRuntime_007daf3e:
    XOR EAX,EAX
physicalRuntime_007daf40:
    JMP physicalRuntime_007daf65
physicalRuntime_007daf42:
    MOV EAX,0x1
physicalRuntime_007daf47:
    JMP physicalRuntime_007daf65
physicalRuntime_007daf49:
    XOR EAX,EAX
physicalRuntime_007daf4b:
    JMP physicalRuntime_007daf65
physicalRuntime_007daf4d:
    XOR EAX,EAX
physicalRuntime_007daf4f:
    JMP physicalRuntime_007daf65
physicalRuntime_007daf51:
    XOR EAX,EAX
physicalRuntime_007daf53:
    JMP physicalRuntime_007daf65
physicalRuntime_007daf55:
    XOR EAX,EAX
physicalRuntime_007daf57:
    JMP physicalRuntime_007daf65
physicalRuntime_007daf59:
    FSTP ST(0)
physicalRuntime_007daf5b:
    XOR EAX,EAX
physicalRuntime_007daf5d:
    JMP physicalRuntime_007daf65
physicalRuntime_007daf5f:
    FSTP ST(1)
physicalRuntime_007daf61:
    FSTP ST(0)
physicalRuntime_007daf63:
    XOR EAX,EAX
physicalRuntime_007daf65:
    TEST EAX,EAX
physicalRuntime_007daf67:
    JNZ physicalRuntime_007daf77
physicalRuntime_007daf69:
    MOV EAX,0xffffffff
physicalRuntime_007daf6e:
    ADD ESP,0xc
physicalRuntime_007daf71:
    POP EBX
physicalRuntime_007daf72:
    POP ESI
physicalRuntime_007daf73:
    POP EDI
physicalRuntime_007daf74:
    RET 0x18
physicalRuntime_007daf77:
    MOV EAX,0xffffffff
physicalRuntime_007daf7c:
    MOV ESI,dword ptr [EDX + 0x24]
physicalRuntime_007daf7f:
    DEC ESI
physicalRuntime_007daf80:
    TEST ESI,ESI
physicalRuntime_007daf82:
    JL physicalRuntime_007dafe7
physicalRuntime_007daf84:
    LEA EDI,[ESI + ESI*0x1]
physicalRuntime_007daf87:
    ADD EDI,EDI
physicalRuntime_007daf89:
    ADD EDI,EDI
physicalRuntime_007daf8b:
    ADD EDI,EDI
physicalRuntime_007daf8d:
    ADD EDI,EDI
physicalRuntime_007daf8f:
    ADD EDI,EDI
physicalRuntime_007daf91:
    ADD EDI,EDI
physicalRuntime_007daf93:
    MOV dword ptr [ESP + 0x4],EAX
physicalRuntime_007daf97:
    MOV dword ptr [ESP + 0x8],ECX
physicalRuntime_007daf9b:
    MOV dword ptr [ESP],EBP
physicalRuntime_007daf9e:
    MOV EBP,EDX
physicalRuntime_007dafa0:
    MOV EAX,EDI
physicalRuntime_007dafa2:
    ADD EAX,dword ptr [EBP + 0x28]
physicalRuntime_007dafa5:
    PUSH dword ptr [ESP + 0x30]
physicalRuntime_007dafa9:
    PUSH dword ptr [ESP + 0x30]
physicalRuntime_007dafad:
    PUSH dword ptr [ESP + 0x30]
physicalRuntime_007dafb1:
    PUSH dword ptr [ESP + 0x30]
physicalRuntime_007dafb5:
    PUSH EBX
physicalRuntime_007dafb6:
    PUSH EAX
physicalRuntime_007dafb7:
    MOV ECX,dword ptr [ESP + 0x20]
physicalRuntime_007dafbb:
    CALL Native007de720
physicalRuntime_007dafc0:
    MOVZX EAX,AL
physicalRuntime_007dafc3:
    TEST EAX,EAX
physicalRuntime_007dafc5:
    JZ physicalRuntime_007dafd8
physicalRuntime_007dafc7:
    MOV EAX,dword ptr [EBP + 0x28]
physicalRuntime_007dafca:
    MOV ECX,dword ptr [EDI + EAX*0x1]
physicalRuntime_007dafcd:
    MOV EAX,dword ptr [ECX]
physicalRuntime_007dafcf:
    AND EAX,0xffffff
physicalRuntime_007dafd4:
    MOV dword ptr [ESP + 0x4],EAX
physicalRuntime_007dafd8:
    ADD EDI,-0x80
physicalRuntime_007dafdb:
    DEC ESI
physicalRuntime_007dafdc:
    TEST ESI,ESI
physicalRuntime_007dafde:
    JGE physicalRuntime_007dafa0
physicalRuntime_007dafe0:
    MOV EAX,dword ptr [ESP + 0x4]
physicalRuntime_007dafe4:
    MOV EBP,dword ptr [ESP]
physicalRuntime_007dafe7:
    ADD ESP,0xc
physicalRuntime_007dafea:
    POP EBX
physicalRuntime_007dafeb:
    POP ESI
physicalRuntime_007dafec:
    POP EDI
physicalRuntime_007dafed:
    RET 0x18
