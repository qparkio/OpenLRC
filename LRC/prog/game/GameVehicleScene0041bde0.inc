// Complete source0041bde0 from output/garage_vehicle_scene_dependencies; garage_scene_source.py.
// Compiled calls/required mutable owners replace all absolute EXE dependencies.
    scene_0041bde0:
        PUSH EBX
    scene_0041bde1:
        SUB ESP,0x8
    scene_0041bde4:
        XOR EDX,EDX
    scene_0041bde6:
        MOV EAX,dword ptr [ECX + 0x34]
    scene_0041bde9:
        TEST EAX,EAX
    scene_0041bdeb:
        JLE scene_0041be30
    scene_0041bded:
        LEA EBX,[EDX + EDX*0x1]
    scene_0041bdf0:
        ADD EBX,EBX
    scene_0041bdf2:
        ADD EBX,EBX
    scene_0041bdf4:
        SUB EBX,EDX
    scene_0041bdf6:
        LEA EBX,[EDX + EBX*0x4]
    scene_0041bdf9:
        ADD EBX,EBX
    scene_0041bdfb:
        ADD EBX,EBX
    scene_0041bdfd:
        MOV dword ptr [ESP + 0x4],ESI
    scene_0041be01:
        MOV dword ptr [ESP],EDI
    scene_0041be04:
        MOV ESI,EDX
    scene_0041be06:
        MOV EDI,ECX
    scene_0041be08:
        MOV ECX,EBX
    scene_0041be0a:
        ADD ECX,dword ptr [EDI + 0x38]
    scene_0041be0d:
        MOV EDX,dword ptr [ECX]
    scene_0041be0f:
        CMP EDX,dword ptr [ESP + 0x10]
    scene_0041be13:
        JNZ scene_0041be21
    scene_0041be15:
        PUSH dword ptr [ESP + 0x14]
    scene_0041be19:
        CALL sceneParameterRecord
    scene_0041be1e:
        MOV EAX,dword ptr [EDI + 0x34]
    scene_0041be21:
        ADD EBX,0x74
    scene_0041be24:
        INC ESI
    scene_0041be25:
        CMP ESI,EAX
    scene_0041be27:
        JL scene_0041be08
    scene_0041be29:
        MOV ESI,dword ptr [ESP + 0x4]
    scene_0041be2d:
        MOV EDI,dword ptr [ESP]
    scene_0041be30:
        ADD ESP,0x8
    scene_0041be33:
        POP EBX
    scene_0041be34:
        RET 0x8
