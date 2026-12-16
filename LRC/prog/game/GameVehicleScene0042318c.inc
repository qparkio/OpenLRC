// Complete source0042318c from output/garage_scene_lighting_and_flare_release; garage_scene_source.py.
// Compiled calls/required mutable owners replace all absolute EXE dependencies.
    scene_0042318c:
        PUSH EDI
    scene_0042318d:
        PUSH ESI
    scene_0042318e:
        PUSH EBX
    scene_0042318f:
        MOV EBX,ECX
    scene_00423191:
        MOV EDX,dword ptr [ESP + 0x10]
    scene_00423195:
        MOV ECX,dword ptr [ESP + 0x14]
    scene_00423199:
        MOV EAX,dword ptr [ESP + 0x18]
    scene_0042319d:
        SAR EAX,0x1
    scene_0042319f:
        CMP EAX,0x1
    scene_004231a2:
        JZ scene_004231cd
    scene_004231a4:
        TEST EAX,EDX
    scene_004231a6:
        JZ scene_004231af
    scene_004231a8:
        MOV ESI,0x1
    scene_004231ad:
        JMP scene_004231b1
    scene_004231af:
        XOR ESI,ESI
    scene_004231b1:
        TEST ECX,EAX
    scene_004231b3:
        JZ scene_004231bc
    scene_004231b5:
        MOV EDI,0x1
    scene_004231ba:
        JMP scene_004231be
    scene_004231bc:
        XOR EDI,EDI
    scene_004231be:
        ADD ESI,ESI
    scene_004231c0:
        ADD ESI,ESI
    scene_004231c2:
        ADD EBX,ESI
    scene_004231c4:
        MOV EBX,dword ptr [EBX + EDI*0x8]
    scene_004231c7:
        TEST EBX,EBX
    scene_004231c9:
        JZ scene_004231e2
    scene_004231cb:
        JMP scene_0042319d
    scene_004231cd:
        AND EDX,0x1
    scene_004231d0:
        ADD EDX,EDX
    scene_004231d2:
        ADD EDX,EDX
    scene_004231d4:
        ADD EBX,EDX
    scene_004231d6:
        AND ECX,0x1
    scene_004231d9:
        MOV EAX,dword ptr [EBX + ECX*0x8]
    scene_004231dc:
        POP EBX
    scene_004231dd:
        POP ESI
    scene_004231de:
        POP EDI
    scene_004231df:
        RET 0xc
    scene_004231e2:
        XOR EAX,EAX
    scene_004231e4:
        POP EBX
    scene_004231e5:
        POP ESI
    scene_004231e6:
        POP EDI
    scene_004231e7:
        RET 0xc
