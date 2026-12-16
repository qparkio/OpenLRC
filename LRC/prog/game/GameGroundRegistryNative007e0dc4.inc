// Exact original 007e0dc4. Source: original_ground_endpoint_blocks.asm.
// Relocated native CALL/global references; no original EXE code is executed.
ground_007e0dc4:
    PUSH edi
ground_007e0dc5:
    PUSH ebp
ground_007e0dc6:
    PUSH ebx
ground_007e0dc7:
    PUSH esi
ground_007e0dc8:
    MOV edx, dword ptr [esp + 0x14]
ground_007e0dcc:
    SAR edx, 1
ground_007e0dce:
    XOR eax, eax
ground_007e0dd0:
    MOV edi, dword ptr [esp + 0x18]
ground_007e0dd4:
    MOV ebp, dword ptr [ecx + eax*4]
ground_007e0dd7:
    INC eax
ground_007e0dd8:
    TEST ebp, ebp
ground_007e0dda:
    JE ground_007e0de2
ground_007e0ddc:
    ADD ebp, edi
ground_007e0dde:
    MOV dword ptr [ecx + eax*4 - 4], ebp
ground_007e0de2:
    CMP eax, 8
ground_007e0de5:
    JL ground_007e0dd4
ground_007e0de7:
    CMP edx, 1
ground_007e0dea:
    JE ground_007e0e19
ground_007e0dec:
    XOR eax, eax
ground_007e0dee:
    MOV ebx, eax
ground_007e0df0:
    MOV ebp, edx
ground_007e0df2:
    MOV dword ptr [esp], esi
ground_007e0df5:
    MOV esi, ecx
ground_007e0df7:
    MOV edi, dword ptr [esp + 0x18]
ground_007e0dfb:
    MOV ecx, dword ptr [esi + ebx*4]
ground_007e0dfe:
    INC ebx
ground_007e0dff:
    TEST ecx, ecx
ground_007e0e01:
    JE ground_007e0e0a
ground_007e0e03:
    PUSH edi
ground_007e0e04:
    PUSH ebp
ground_007e0e05:
    CALL groundRelocateOctree
ground_007e0e0a:
    CMP ebx, 8
ground_007e0e0d:
    JL ground_007e0dfb
ground_007e0e0f:
    MOV esi, dword ptr [esp]
ground_007e0e12:
    POP ecx
ground_007e0e13:
    POP ebx
ground_007e0e14:
    POP ebp
ground_007e0e15:
    POP edi
ground_007e0e16:
    RET 8
ground_007e0e19:
    XOR eax, eax
ground_007e0e1b:
    MOV ebx, eax
ground_007e0e1d:
    MOV ebp, ecx
ground_007e0e1f:
    MOV edi, dword ptr [esp + 0x18]
ground_007e0e23:
    MOV ecx, dword ptr [ebp + ebx*4]
ground_007e0e27:
    INC ebx
ground_007e0e28:
    TEST ecx, ecx
ground_007e0e2a:
    JE ground_007e0e32
ground_007e0e2c:
    PUSH edi
ground_007e0e2d:
    CALL groundRelocateHierarchy
ground_007e0e32:
    CMP ebx, 8
ground_007e0e35:
    JL ground_007e0e23
ground_007e0e37:
    JMP ground_007e0e12
