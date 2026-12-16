// Complete 006e4e88, source: recovery/native/output/garage_visual_registry_tail/function_006e4e88.asm.txt.
// Relocated by recovery/native/garage_rasterizer_source.py; no calls into the EXE.
    native_006e4e88:
        PUSH EBX
    native_006e4e89:
        MOV EBX,ECX
    native_006e4e8b:
        MOV EDX,dword ptr [ESP + 0x8]
    native_006e4e8f:
        XOR EAX,EAX
    native_006e4e91:
        TEST EDX,EDX
    native_006e4e93:
        MOV dword ptr [EBX + 0x8],EAX
    native_006e4e96:
        MOV dword ptr [EBX + 0x4],EAX
    native_006e4e99:
        MOV dword ptr [EBX],EAX
    native_006e4e9b:
        MOV dword ptr [EBX + 0xc],EDX
    native_006e4e9e:
        JZ native_006e4ea6
    native_006e4ea0:
        MOV EAX,EBX
    native_006e4ea2:
        POP EBX
    native_006e4ea3:
        RET 0x4
    native_006e4ea6:
        CALL lrcGarageDefaultAllocator
    native_006e4eab:
        MOV dword ptr [EBX + 0xc],EAX
    native_006e4eae:
        JMP native_006e4ea0
