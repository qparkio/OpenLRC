// Complete native006d4250 from output/garage_physical_world_fp_mapping.
// Local compiled source; no original executable addresses or callbacks.
    native_006d4250:
        PUSH EDI
    native_006d4251:
        PUSH ESI
    native_006d4252:
        PUSH EBX
    native_006d4253:
        PUSH ESI
    native_006d4254:
        MOV EAX,ECX
    native_006d4256:
        XOR EBX,EBX
    native_006d4258:
        XOR EDI,EDI
    native_006d425a:
        MOV EDX,dword ptr [EAX + 0x4]
    native_006d425d:
        TEST EDX,EDX
    native_006d425f:
        JLE native_006d4285
    native_006d4261:
        LEA ECX,[EDI + EDI*0x1]
    native_006d4264:
        ADD ECX,ECX
    native_006d4266:
        LEA ESI,[ECX + ECX*0x1]
    native_006d4269:
        ADD ESI,ECX
    native_006d426b:
        MOV dword ptr [ESP],EBP
    native_006d426e:
        MOV EBP,EAX
    native_006d4270:
        MOV ECX,dword ptr [EBP + 0x8]
    native_006d4273:
        MOV ECX,dword ptr [ESI + ECX*0x1]
    native_006d4276:
        TEST ECX,ECX
    native_006d4278:
        JNZ native_006d428e
    native_006d427a:
        ADD ESI,0xc
    native_006d427d:
        INC EDI
    native_006d427e:
        CMP EDI,EDX
    native_006d4280:
        JL native_006d4270
    native_006d4282:
        MOV EBP,dword ptr [ESP]
    native_006d4285:
        MOV EAX,EBX
    native_006d4287:
        POP ECX
    native_006d4288:
        POP EBX
    native_006d4289:
        POP ESI
    native_006d428a:
        POP EDI
    native_006d428b:
        RET 0x14
    native_006d428e:
        PUSH dword ptr [ESP + 0x24]
    native_006d4292:
        PUSH dword ptr [ESP + 0x24]
    native_006d4296:
        PUSH dword ptr [ESP + 0x24]
    native_006d429a:
        PUSH dword ptr [ESP + 0x24]
    native_006d429e:
        PUSH dword ptr [ESP + 0x24]
    native_006d42a2:
        CALL groundMeshElement
    native_006d42a7:
        MOV EDX,dword ptr [EBP + 0x4]
    native_006d42aa:
        CMP EAX,-0x1
    native_006d42ad:
        JZ native_006d427a
    native_006d42af:
        MOV EBX,0x1
    native_006d42b4:
        JMP native_006d427a
