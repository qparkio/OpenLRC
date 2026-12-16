// Complete 006e5188, source: recovery/native/output/garage_visual_registry_tail/function_006e5188.asm.txt.
// Relocated by recovery/native/garage_rasterizer_source.py; no calls into the EXE.
    native_006e5188:
        MOV EAX,dword ptr [ECX + 0x4]
    native_006e518b:
        ADD EAX,0x1f
    native_006e518e:
        SAR EAX,0x5
    native_006e5191:
        ADD EAX,EAX
    native_006e5193:
        ADD EAX,EAX
    native_006e5195:
        PUSH EAX
    native_006e5196:
        PUSH 0x0
    native_006e5198:
        PUSH dword ptr [ECX + 0x8]
    native_006e519b:
        CALL lrcGarageMemset
    native_006e51a0:
        ADD ESP,0xc
    native_006e51a3:
        RET
