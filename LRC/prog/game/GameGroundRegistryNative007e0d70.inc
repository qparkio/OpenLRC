// Exact original 007e0d70. Source: original_ground_endpoint_blocks.asm.
// Relocated native CALL/global references; no original EXE code is executed.
ground_007e0d70:
    MOV edx, ecx
ground_007e0d72:
    MOV ecx, dword ptr [edx + 0x14]
ground_007e0d75:
    TEST ecx, ecx
ground_007e0d77:
    JE ground_007e0d8c
ground_007e0d79:
    MOV eax, dword ptr [esp + 4]
ground_007e0d7d:
    ADD ecx, eax
ground_007e0d7f:
    MOV dword ptr [edx + 0x14], ecx
ground_007e0d82:
    MOV edx, dword ptr [esp + 4]
ground_007e0d86:
    PUSH edx
ground_007e0d87:
    CALL groundRelocateHierarchy
ground_007e0d8c:
    RET 4
