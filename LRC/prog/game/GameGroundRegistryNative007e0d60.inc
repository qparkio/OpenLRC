// Exact original 007e0d60. Source: original_ground_endpoint_blocks.asm.
// Relocated native CALL/global references; no original EXE code is executed.
ground_007e0d60:
    MOV eax, dword ptr [groundRelocationBase]
ground_007e0d65:
    ADD dword ptr [ecx + 0x14], eax
ground_007e0d68:
    ADD dword ptr [ecx + 0x18], eax
ground_007e0d6b:
    RET 4
