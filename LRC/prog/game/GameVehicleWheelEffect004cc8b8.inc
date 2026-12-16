// Native 004cc8b8; complete source transcription from output/garage_wheel_effect_pool_startup.
native_004cc8b8:
    PUSH ESI
native_004cc8b9:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a4c]
    CMP dword ptr [EDX],0x0
    POP EDX
native_004cc8c0:
    JZ native_004cc90a
native_004cc8c2:
    XOR EAX,EAX
native_004cc8c4:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a5c]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004cc8ca:
    TEST EDX,EDX
native_004cc8cc:
    JLE native_004cc90a
native_004cc8ce:
    MOV dword ptr [ESP],EBX
native_004cc8d1:
    MOV EBX,EAX
native_004cc8d3:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a60]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004cc8d9:
    MOV ECX,dword ptr [ECX + EBX*0x4]
native_004cc8dc:
    CMP dword ptr [ECX + 0x4],0x0
native_004cc8e0:
    JZ native_004cc902
native_004cc8e2:
    FLD dword ptr [ECX + 0x34]
native_004cc8e5:
    FADD dword ptr [ESP + 0x8]
native_004cc8e9:
    FST dword ptr [ECX + 0x34]
native_004cc8ec:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal0092a7cc]
    FCOMP dword ptr [EDX]
    POP EDX
native_004cc8f2:
    FNSTSW AX
native_004cc8f4:
    SAHF
native_004cc8f5:
    JC native_004cc902
native_004cc8f7:
    MOV EDX,dword ptr [ECX]
native_004cc8f9:
    CALL dword ptr [EDX + 0x4]
native_004cc8fc:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a5c]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004cc902:
    INC EBX
native_004cc903:
    CMP EBX,EDX
native_004cc905:
    JL native_004cc8d3
native_004cc907:
    MOV EBX,dword ptr [ESP]
native_004cc90a:
    POP ECX
native_004cc90b:
    RET 0x4
