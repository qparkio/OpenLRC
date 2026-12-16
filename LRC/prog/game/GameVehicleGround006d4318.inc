// Complete native006d4318 from output/garage_animation_script_and_ground_distance.
// Local compiled source; no original executable addresses or callbacks.
    native_006d4318:
        PUSH EDI
    native_006d4319:
        PUSH ESI
    native_006d431a:
        PUSH EBX
    native_006d431b:
        MOV EDX,ECX
    native_006d431d:
        XOR ESI,ESI
    native_006d431f:
        MOV EAX,dword ptr [EDX + 0x4]
    native_006d4322:
        TEST EAX,EAX
    native_006d4324:
        JLE native_006d4344
    native_006d4326:
        LEA ECX,[ESI + ESI*0x1]
    native_006d4329:
        ADD ECX,ECX
    native_006d432b:
        LEA EBX,[ECX + ECX*0x1]
    native_006d432e:
        ADD EBX,ECX
    native_006d4330:
        MOV EDI,EDX
    native_006d4332:
        MOV EDX,dword ptr [EDI + 0x8]
    native_006d4335:
        MOV ECX,dword ptr [EBX + EDX*0x1]
    native_006d4338:
        TEST ECX,ECX
    native_006d433a:
        JNZ native_006d434c
    native_006d433c:
        ADD EBX,0xc
    native_006d433f:
        INC ESI
    native_006d4340:
        CMP ESI,EAX
    native_006d4342:
        JL native_006d4332
    native_006d4344:
        XOR EAX,EAX
    native_006d4346:
        POP EBX
    native_006d4347:
        POP ESI
    native_006d4348:
        POP EDI
    native_006d4349:
        RET 0xc
    native_006d434c:
        PUSH dword ptr [ESP + 0x18]
    native_006d4350:
        PUSH dword ptr [ESP + 0x18]
    native_006d4354:
        PUSH dword ptr [ESP + 0x18]
    native_006d4358:
        CALL groundMeshAnyTrace
    native_006d435d:
        MOVZX EAX,AL
    native_006d4360:
        TEST EAX,EAX
    native_006d4362:
        JZ native_006d436f
    native_006d4364:
        MOV EAX,0x1
    native_006d4369:
        POP EBX
    native_006d436a:
        POP ESI
    native_006d436b:
        POP EDI
    native_006d436c:
        RET 0xc
    native_006d436f:
        MOV EAX,dword ptr [EDI + 0x4]
    native_006d4372:
        JMP native_006d433c
