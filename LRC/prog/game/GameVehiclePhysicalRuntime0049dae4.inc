//Complete original0049dae4; recovery\native\output\garage_physical_lifecycle_tables\function_0049dae4.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0049dae4:
    PUSH ESI
physicalRuntime_0049dae5:
    PUSH EBX
physicalRuntime_0049dae6:
    SUB ESP,0x8
physicalRuntime_0049dae9:
    MOV EBX,ECX
physicalRuntime_0049daeb:
    MOV ECX,dword ptr [EBX + 0x790]
physicalRuntime_0049daf1:
    CALL Native00461c88
physicalRuntime_0049daf6:
    MOV ECX,dword ptr [EBX + 0x790]
physicalRuntime_0049dafc:
    CALL Native00453994
physicalRuntime_0049db01:
    MOVZX EAX,byte ptr [EBX + 0x800]
physicalRuntime_0049db08:
    TEST EAX,EAX
physicalRuntime_0049db0a:
    JZ physicalRuntime_0049db54
physicalRuntime_0049db0c:
    CMP dword ptr [EBX + 0xa18],0x0
physicalRuntime_0049db13:
    JZ physicalRuntime_0049db54
physicalRuntime_0049db15:
    FLD dword ptr [EBX + 0x804]
physicalRuntime_0049db1b:
    FCOMP dword ptr [physicalRuntimeConstant008faf2c]
physicalRuntime_0049db21:
    FNSTSW AX
physicalRuntime_0049db23:
    SAHF
physicalRuntime_0049db24:
    JA physicalRuntime_0049db54
physicalRuntime_0049db26:
    MOV EAX,dword ptr [EBX]
physicalRuntime_0049db28:
    MOV ECX,EBX
physicalRuntime_0049db2a:
    CALL dword ptr [EAX + 0x80]
physicalRuntime_0049db30:
    MOVZX EAX,AL
physicalRuntime_0049db33:
    TEST EAX,EAX
physicalRuntime_0049db35:
    JZ physicalRuntime_0049db60
physicalRuntime_0049db37:
    MOV ECX,dword ptr [EBX + 0xa18]
physicalRuntime_0049db3d:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0049db3f:
    CALL dword ptr [EAX + 0x38]
physicalRuntime_0049db42:
    MOV ECX,dword ptr [EBX + 0xa18]
physicalRuntime_0049db48:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0049db4a:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_0049db4e:
    PUSH EAX
physicalRuntime_0049db4f:
    CALL dword ptr [EDX + 0x3c]
physicalRuntime_0049db52:
    JMP physicalRuntime_0049db60
physicalRuntime_0049db54:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_0049db58:
    MOV ECX,EBX
physicalRuntime_0049db5a:
    PUSH EAX
physicalRuntime_0049db5b:
    CALL Native0048511c
physicalRuntime_0049db60:
    MOV EAX,dword ptr [EBX]
physicalRuntime_0049db62:
    MOV ECX,EBX
physicalRuntime_0049db64:
    CALL dword ptr [EAX + 0x80]
physicalRuntime_0049db6a:
    MOVZX EAX,AL
physicalRuntime_0049db6d:
    TEST EAX,EAX
physicalRuntime_0049db6f:
    JZ physicalRuntime_0049dc09
physicalRuntime_0049db75:
    MOVZX EAX,byte ptr [EBX + 0x664]
physicalRuntime_0049db7c:
    TEST EAX,EAX
physicalRuntime_0049db7e:
    JNZ physicalRuntime_0049dc09
physicalRuntime_0049db84:
    XOR EDX,EDX
physicalRuntime_0049db86:
    MOV EAX,dword ptr [EBX + 0x4b8]
physicalRuntime_0049db8c:
    TEST EAX,EAX
physicalRuntime_0049db8e:
    JLE physicalRuntime_0049dbea
physicalRuntime_0049db90:
    LEA ECX,[EDX + EDX*0x4]
physicalRuntime_0049db93:
    ADD ECX,ECX
physicalRuntime_0049db95:
    ADD ECX,ECX
physicalRuntime_0049db97:
    LEA ESI,[ECX + ECX*0x1]
physicalRuntime_0049db9a:
    ADD ESI,ESI
physicalRuntime_0049db9c:
    ADD ESI,ESI
physicalRuntime_0049db9e:
    ADD ESI,ESI
physicalRuntime_0049dba0:
    SUB ESI,ECX
physicalRuntime_0049dba2:
    MOV dword ptr [ESP + 0x4],EDI
physicalRuntime_0049dba6:
    MOV dword ptr [ESP],EBP
physicalRuntime_0049dba9:
    MOV EBP,EDX
physicalRuntime_0049dbab:
    MOV EDI,dword ptr [EBX + 0x4bc]
physicalRuntime_0049dbb1:
    MOV ECX,dword ptr [ESI + EDI*0x1 + 0x128]
physicalRuntime_0049dbb8:
    TEST ECX,ECX
physicalRuntime_0049dbba:
    JZ physicalRuntime_0049dbd8
physicalRuntime_0049dbbc:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0049dbbe:
    CALL dword ptr [EAX + 0x38]
physicalRuntime_0049dbc1:
    MOV ECX,dword ptr [ESI + EDI*0x1 + 0x128]
physicalRuntime_0049dbc8:
    MOV EDI,dword ptr [ECX]
physicalRuntime_0049dbca:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_0049dbce:
    PUSH EAX
physicalRuntime_0049dbcf:
    CALL dword ptr [EDI + 0x3c]
physicalRuntime_0049dbd2:
    MOV EAX,dword ptr [EBX + 0x4b8]
physicalRuntime_0049dbd8:
    ADD ESI,0x12c
physicalRuntime_0049dbde:
    INC EBP
physicalRuntime_0049dbdf:
    CMP EBP,EAX
physicalRuntime_0049dbe1:
    JL physicalRuntime_0049dbab
physicalRuntime_0049dbe3:
    MOV EDI,dword ptr [ESP + 0x4]
physicalRuntime_0049dbe7:
    MOV EBP,dword ptr [ESP]
physicalRuntime_0049dbea:
    MOV ECX,dword ptr [EBX + 0x660]
physicalRuntime_0049dbf0:
    TEST ECX,ECX
physicalRuntime_0049dbf2:
    JZ physicalRuntime_0049dc09
physicalRuntime_0049dbf4:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0049dbf6:
    CALL dword ptr [EAX + 0x38]
physicalRuntime_0049dbf9:
    MOV ECX,dword ptr [EBX + 0x660]
physicalRuntime_0049dbff:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0049dc01:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_0049dc05:
    PUSH EAX
physicalRuntime_0049dc06:
    CALL dword ptr [EDX + 0x3c]
physicalRuntime_0049dc09:
    ADD ESP,0x8
physicalRuntime_0049dc0c:
    POP EBX
physicalRuntime_0049dc0d:
    POP ESI
physicalRuntime_0049dc0e:
    RET 0x4
