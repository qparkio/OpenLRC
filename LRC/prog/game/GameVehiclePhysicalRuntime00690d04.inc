//Complete original00690d04; recovery\native\output\garage_physical_runtime_remaining_owners\function_00690d04.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00690d04:
    PUSH ESI
physicalRuntime_00690d05:
    PUSH EBX
physicalRuntime_00690d06:
    MOV EBX,ECX
physicalRuntime_00690d08:
    MOV ECX,EBX
physicalRuntime_00690d0a:
    CALL Native006918a0
physicalRuntime_00690d0f:
    MOVZX EAX,AL
physicalRuntime_00690d12:
    TEST EAX,EAX
physicalRuntime_00690d14:
    JZ physicalRuntime_00690d1b
physicalRuntime_00690d16:
    POP EBX
physicalRuntime_00690d17:
    POP ESI
physicalRuntime_00690d18:
    RET 0x4
physicalRuntime_00690d1b:
    LEA EAX,[EBX + 0x4]
physicalRuntime_00690d1e:
    PUSH EAX
physicalRuntime_00690d1f:
    PUSH 0x1
physicalRuntime_00690d21:
    PUSH dword ptr [EBX + 0x14]
physicalRuntime_00690d24:
    PUSH -0x1
physicalRuntime_00690d26:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00930b5c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_00690d2c:
    CALL physicalRuntimeDependency0059c86c
physicalRuntime_00690d31:
    MOV ESI,EAX
physicalRuntime_00690d33:
    TEST ESI,ESI
physicalRuntime_00690d35:
    JNZ physicalRuntime_00690df6
physicalRuntime_00690d3b:
    PUSH EBX
physicalRuntime_00690d3c:
    PUSH dword ptr [EBX + 0x4]
physicalRuntime_00690d3f:
    CALL physicalRuntimeDependency008006f0
physicalRuntime_00690d44:
    MOV ESI,EAX
physicalRuntime_00690d46:
    TEST ESI,ESI
physicalRuntime_00690d48:
    JNZ physicalRuntime_00690dcd
physicalRuntime_00690d4e:
    XOR EAX,EAX
physicalRuntime_00690d50:
    PUSH EAX
physicalRuntime_00690d51:
    PUSH offset Native006926dc
physicalRuntime_00690d56:
    PUSH EAX
physicalRuntime_00690d57:
    PUSH dword ptr [EBX + 0x4]
physicalRuntime_00690d5a:
    CALL physicalRuntimeDependency0059c8c6
physicalRuntime_00690d5f:
    MOV ESI,EAX
physicalRuntime_00690d61:
    TEST ESI,ESI
physicalRuntime_00690d63:
    JNZ physicalRuntime_00690da7
physicalRuntime_00690d65:
    MOVZX EAX,byte ptr [ESP + 0xc]
physicalRuntime_00690d6a:
    PUSH EAX
physicalRuntime_00690d6b:
    PUSH dword ptr [EBX + 0x4]
physicalRuntime_00690d6e:
    CALL physicalRuntimeDependency0059c890
physicalRuntime_00690d73:
    MOV EBX,EAX
physicalRuntime_00690d75:
    TEST EBX,EBX
physicalRuntime_00690d77:
    JNZ physicalRuntime_00690d7e
physicalRuntime_00690d79:
    POP EBX
physicalRuntime_00690d7a:
    POP ESI
physicalRuntime_00690d7b:
    RET 0x4
physicalRuntime_00690d7e:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_00690d83:
    MOV EDX,0x26
physicalRuntime_00690d88:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00690d8d:
    MOV ECX,EBX
physicalRuntime_00690d8f:
    CALL physicalRuntimeDependency00692730
physicalRuntime_00690d94:
    PUSH EAX
physicalRuntime_00690d95:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_00690d9a:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00690d9f:
    ADD ESP,0x8
physicalRuntime_00690da2:
    POP EBX
physicalRuntime_00690da3:
    POP ESI
physicalRuntime_00690da4:
    RET 0x4
physicalRuntime_00690da7:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_00690dac:
    MOV EDX,0x26
physicalRuntime_00690db1:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00690db6:
    MOV ECX,ESI
physicalRuntime_00690db8:
    CALL physicalRuntimeDependency00692730
physicalRuntime_00690dbd:
    PUSH EAX
physicalRuntime_00690dbe:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_00690dc3:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00690dc8:
    ADD ESP,0x8
physicalRuntime_00690dcb:
    JMP physicalRuntime_00690d65
physicalRuntime_00690dcd:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_00690dd2:
    MOV EDX,0x26
physicalRuntime_00690dd7:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00690ddc:
    MOV ECX,ESI
physicalRuntime_00690dde:
    CALL physicalRuntimeDependency00692730
physicalRuntime_00690de3:
    PUSH EAX
physicalRuntime_00690de4:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_00690de9:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00690dee:
    ADD ESP,0x8
physicalRuntime_00690df1:
    JMP physicalRuntime_00690d4e
physicalRuntime_00690df6:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_00690dfb:
    MOV EDX,0x26
physicalRuntime_00690e00:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00690e05:
    MOV ECX,ESI
physicalRuntime_00690e07:
    CALL physicalRuntimeDependency00692730
physicalRuntime_00690e0c:
    PUSH EAX
physicalRuntime_00690e0d:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_00690e12:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00690e17:
    ADD ESP,0x8
physicalRuntime_00690e1a:
    JMP physicalRuntime_00690d3b
