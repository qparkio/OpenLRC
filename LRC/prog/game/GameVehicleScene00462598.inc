// Complete source00462598 from output/garage_vehicle_scene_dependencies; garage_scene_source.py.
// Compiled calls/required mutable owners replace all absolute EXE dependencies.
    scene_00462598:
        PUSH EDI
    scene_00462599:
        MOV EDI,ECX
    scene_0046259b:
        MOV ECX,dword ptr [EDI + 0x4]
    scene_0046259e:
        FLD dword ptr [ECX + 0x110]
    scene_004625a4:
        FCOMP dword ptr [sceneConstant008fa6b0]
    scene_004625aa:
        FNSTSW AX
    scene_004625ac:
        SAHF
    scene_004625ad:
        JBE scene_004625f9
    scene_004625af:
        MOVZX EAX,byte ptr [EDI + 0x8]
    scene_004625b3:
        TEST EAX,EAX
    scene_004625b5:
        JZ scene_004625f9
    scene_004625b7:
        MOVZX EAX,byte ptr [EDI + 0x9]
    scene_004625bb:
        TEST EAX,EAX
    scene_004625bd:
        JZ scene_004625f9
    scene_004625bf:
        CMP dword ptr [EDI + 0x20],0x0
    scene_004625c3:
        JZ scene_004625f9
    scene_004625c5:
        CALL sceneSelectedProjectorVehicle
    scene_004625ca:
        MOVZX EAX,AL
    scene_004625cd:
        TEST EAX,EAX
    scene_004625cf:
        JZ scene_004625f9
    scene_004625d1:
        CALL sceneProjectorEnabled
    scene_004625d6:
        MOVZX EAX,AL
    scene_004625d9:
        TEST EAX,EAX
    scene_004625db:
        JZ scene_004625f9
    scene_004625dd:
        MOV EAX,dword ptr [EDI + 0x20]
    scene_004625e0:
        ADD EAX,0x30
    scene_004625e3:
        MOV ECX,EAX
    scene_004625e5:
        PUSH dword ptr [EDI + 0x34]
    scene_004625e8:
        PUSH dword ptr [EDI + 0x30]
    scene_004625eb:
        PUSH dword ptr [EDI + 0x2c]
    scene_004625ee:
        PUSH dword ptr [EDI + 0x28]
    scene_004625f1:
        PUSH dword ptr [EDI + 0x24]
    scene_004625f4:
        CALL sceneSetProjector
    scene_004625f9:
        POP EDI
    scene_004625fa:
        RET
