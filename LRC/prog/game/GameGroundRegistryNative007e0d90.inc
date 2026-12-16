// Exact original 007e0d90. Source: original_ground_endpoint_blocks.asm.
// Relocated native CALL/global references; no original EXE code is executed.
ground_007e0d90:
    PUSH edi
ground_007e0d91:
    PUSH esi
ground_007e0d92:
    MOV edi, ecx
ground_007e0d94:
    MOV esi, dword ptr [esp + 0xc]
ground_007e0d98:
    MOV ecx, dword ptr [edi + 0x10]
ground_007e0d9b:
    TEST ecx, ecx
ground_007e0d9d:
    JNE ground_007e0dac
ground_007e0d9f:
    PUSH esi
ground_007e0da0:
    MOV ecx, edi
ground_007e0da2:
    CALL groundRelocateLeafRanges
ground_007e0da7:
    POP esi
ground_007e0da8:
    POP edi
ground_007e0da9:
    RET 4
ground_007e0dac:
    ADD ecx, esi
ground_007e0dae:
    MOV dword ptr [edi + 0x10], ecx
ground_007e0db1:
    PUSH esi
ground_007e0db2:
    CALL groundRelocateHierarchy
ground_007e0db7:
    PUSH esi
ground_007e0db8:
    MOV ecx, edi
ground_007e0dba:
    CALL groundRelocateRightHierarchy
ground_007e0dbf:
    POP esi
ground_007e0dc0:
    POP edi
ground_007e0dc1:
    RET 4
