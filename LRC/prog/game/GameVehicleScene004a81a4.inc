// Complete source004a81a4 from output/garage_vehicle_scene_dependencies; garage_scene_source.py.
// Compiled calls/required mutable owners replace all absolute EXE dependencies.
    scene_004a81a4:
        MOV ECX,dword ptr [ECX + 0x9d8]
    scene_004a81aa:
        TEST ECX,ECX
    scene_004a81ac:
        JZ scene_004a81b7
    scene_004a81ae:
        MOV EAX,dword ptr [ECX]
    scene_004a81b0:
        PUSH dword ptr [ESP + 0x4]
    scene_004a81b4:
        CALL dword ptr [EAX + 0x3c]
    scene_004a81b7:
        RET 0x4
