//Native 0048ef6c: complete source from output/garage_physical_unwind_members.
physicalLife_0048ef6c:
    SUB ESP,0x10
physicalLife_0048ef6f:
    MOV EDX,ECX
physicalLife_0048ef71:
    XOR ECX,ECX
physicalLife_0048ef73:
    CMP dword ptr [EDX + 0x4],0x0
physicalLife_0048ef77:
    JLE physicalLife_0048efcb
physicalLife_0048ef79:
    LEA EAX,[ECX + ECX*0x1]
physicalLife_0048ef7c:
    ADD EAX,EAX
physicalLife_0048ef7e:
    ADD EAX,EAX
physicalLife_0048ef80:
    ADD EAX,EAX
physicalLife_0048ef82:
    ADD EAX,EAX
physicalLife_0048ef84:
    MOV dword ptr [ESP + 0xc],EBX
physicalLife_0048ef88:
    MOV EBX,EAX
physicalLife_0048ef8a:
    MOV dword ptr [ESP + 0x8],ESI
physicalLife_0048ef8e:
    MOV ESI,EDX
physicalLife_0048ef90:
    MOV dword ptr [ESP + 0x4],EDI
physicalLife_0048ef94:
    MOV dword ptr [ESP],EBP
physicalLife_0048ef97:
    MOV EBP,ECX
physicalLife_0048ef99:
    MOV EDI,dword ptr [ESI + 0x8]
physicalLife_0048ef9c:
    MOV ECX,dword ptr [EBX + EDI*0x1 + 0xc]
physicalLife_0048efa0:
    TEST ECX,ECX
physicalLife_0048efa2:
    JZ physicalLife_0048efa9
physicalLife_0048efa4:
    CALL physicalLifetimeReleaseMemory
physicalLife_0048efa9:
    MOV dword ptr [EBX + EDI*0x1 + 0xc],0x0
physicalLife_0048efb1:
    ADD EBX,0x20
physicalLife_0048efb4:
    INC EBP
physicalLife_0048efb5:
    CMP EBP,dword ptr [ESI + 0x4]
physicalLife_0048efb8:
    JL physicalLife_0048ef99
physicalLife_0048efba:
    MOV EDX,ESI
physicalLife_0048efbc:
    MOV EBX,dword ptr [ESP + 0xc]
physicalLife_0048efc0:
    MOV ESI,dword ptr [ESP + 0x8]
physicalLife_0048efc4:
    MOV EDI,dword ptr [ESP + 0x4]
physicalLife_0048efc8:
    MOV EBP,dword ptr [ESP]
physicalLife_0048efcb:
    MOV EAX,dword ptr [EDX + 0x8]
physicalLife_0048efce:
    TEST EAX,EAX
physicalLife_0048efd0:
    JZ physicalLife_0048efdb
physicalLife_0048efd2:
    MOV ECX,dword ptr [EDX + 0xc]
physicalLife_0048efd5:
    MOV EDX,dword ptr [ECX]
physicalLife_0048efd7:
    PUSH EAX
physicalLife_0048efd8:
    CALL dword ptr [EDX + 0x24]
physicalLife_0048efdb:
    ADD ESP,0x10
physicalLife_0048efde:
    RET
