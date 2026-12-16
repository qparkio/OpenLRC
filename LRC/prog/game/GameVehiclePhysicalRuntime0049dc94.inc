//Complete original0049dc94; recovery\native\output\garage_physical_lifecycle_tables\function_0049dc94.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0049dc94:
    PUSH EBX
physicalRuntime_0049dc95:
    PUSH ESI
physicalRuntime_0049dc96:
    MOV EBX,ECX
physicalRuntime_0049dc98:
    TEST byte ptr [EBX + 0x250],0x1
physicalRuntime_0049dc9f:
    JZ physicalRuntime_0049dcc7
physicalRuntime_0049dca1:
    MOV ECX,dword ptr [EBX + 0x11c]
physicalRuntime_0049dca7:
    TEST ECX,ECX
physicalRuntime_0049dca9:
    JZ physicalRuntime_0049dcc7
physicalRuntime_0049dcab:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0049dcad:
    PUSH 0x434364eb
physicalRuntime_0049dcb2:
    CALL dword ptr [EAX + 0xc]
physicalRuntime_0049dcb5:
    MOVZX EAX,AL
physicalRuntime_0049dcb8:
    TEST EAX,EAX
physicalRuntime_0049dcba:
    JZ physicalRuntime_0049dcc3
physicalRuntime_0049dcbc:
    MOV EAX,0x1
physicalRuntime_0049dcc1:
    JMP physicalRuntime_0049dcc9
physicalRuntime_0049dcc3:
    XOR EAX,EAX
physicalRuntime_0049dcc5:
    JMP physicalRuntime_0049dcc9
physicalRuntime_0049dcc7:
    XOR EAX,EAX
physicalRuntime_0049dcc9:
    TEST EAX,EAX
physicalRuntime_0049dccb:
    JNZ physicalRuntime_0049dcde
physicalRuntime_0049dccd:
    MOV ECX,EBX
physicalRuntime_0049dccf:
    CALL Native0047876c
physicalRuntime_0049dcd4:
    MOV EAX,dword ptr [EBX]
physicalRuntime_0049dcd6:
    MOV ECX,EBX
physicalRuntime_0049dcd8:
    CALL dword ptr [EAX + 0xb8]
physicalRuntime_0049dcde:
    XOR EDX,EDX
physicalRuntime_0049dce0:
    CMP dword ptr [EBX + 0x4b8],0x0
physicalRuntime_0049dce7:
    JLE physicalRuntime_0049dd1e
physicalRuntime_0049dce9:
    LEA ECX,[EDX + EDX*0x4]
physicalRuntime_0049dcec:
    ADD ECX,ECX
physicalRuntime_0049dcee:
    ADD ECX,ECX
physicalRuntime_0049dcf0:
    LEA EAX,[ECX + ECX*0x1]
physicalRuntime_0049dcf3:
    ADD EAX,EAX
physicalRuntime_0049dcf5:
    ADD EAX,EAX
physicalRuntime_0049dcf7:
    ADD EAX,EAX
physicalRuntime_0049dcf9:
    SUB EAX,ECX
physicalRuntime_0049dcfb:
    XOR ECX,ECX
physicalRuntime_0049dcfd:
    MOV dword ptr [ESP],ESI
physicalRuntime_0049dd00:
    MOV ESI,dword ptr [EBX + 0x4bc]
physicalRuntime_0049dd06:
    INC EDX
physicalRuntime_0049dd07:
    MOV dword ptr [EAX + ESI*0x1 + 0xd0],ECX
physicalRuntime_0049dd0e:
    ADD EAX,0x12c
physicalRuntime_0049dd13:
    CMP EDX,dword ptr [EBX + 0x4b8]
physicalRuntime_0049dd19:
    JL physicalRuntime_0049dd00
physicalRuntime_0049dd1b:
    MOV ESI,dword ptr [ESP]
physicalRuntime_0049dd1e:
    MOV EDX,dword ptr [EBX + 0x1fc]
physicalRuntime_0049dd24:
    XOR EAX,EAX
physicalRuntime_0049dd26:
    MOV ECX,dword ptr [EBX + 0x1f0]
physicalRuntime_0049dd2c:
    DEC ECX
physicalRuntime_0049dd2d:
    TEST ECX,ECX
physicalRuntime_0049dd2f:
    JLE physicalRuntime_0049dd4b
physicalRuntime_0049dd31:
    MOV ECX,dword ptr [EBX + EAX*0x4 + 0x200]
physicalRuntime_0049dd38:
    MOV dword ptr [EBX + EAX*0x4 + 0x1fc],ECX
physicalRuntime_0049dd3f:
    INC EAX
physicalRuntime_0049dd40:
    MOV ECX,dword ptr [EBX + 0x1f0]
physicalRuntime_0049dd46:
    DEC ECX
physicalRuntime_0049dd47:
    CMP EAX,ECX
physicalRuntime_0049dd49:
    JL physicalRuntime_0049dd31
physicalRuntime_0049dd4b:
    MOV dword ptr [EBX + EAX*0x4 + 0x1fc],EDX
physicalRuntime_0049dd52:
    POP ECX
physicalRuntime_0049dd53:
    POP EBX
physicalRuntime_0049dd54:
    RET
