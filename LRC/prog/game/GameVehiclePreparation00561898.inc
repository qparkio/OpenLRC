// Native 00561898, source-only transcription from output/garage_ground_clone_and_segment_helpers.
native_00561898:
    MOV EDX,dword ptr [ESP + 0x4]
native_0056189c:
    MOV EAX,dword ptr [ESP + 0x8]
native_005618a0:
    CMP EDX,EAX
native_005618a2:
    JGE native_005618ab
native_005618a4:
    MOV dword ptr [ECX],EDX
native_005618a6:
    MOV dword ptr [ECX + 0x4],EAX
native_005618a9:
    JMP native_005618b0
native_005618ab:
    MOV dword ptr [ECX],EAX
native_005618ad:
    MOV dword ptr [ECX + 0x4],EDX
native_005618b0:
    MOV EAX,ECX
native_005618b2:
    RET 0x8
