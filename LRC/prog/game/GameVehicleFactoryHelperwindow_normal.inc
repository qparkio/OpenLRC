// Native 005655b0, source transcription from output/garage_vehicle_constructor_dependencies.
native_0056573e:
    MOV EDX,dword ptr [EBP + -0x24]
native_00565741:
    LEA EDX,[EDX + EDX*0x4]
native_00565744:
    MOV ECX,dword ptr [EBX + 0x54]
native_00565747:
    MOV ESI,dword ptr [EBX + 0x58]
native_0056574a:
    MOV EDI,dword ptr [EBX + 0x5c]
native_0056574d:
    MOV EAX,dword ptr [EBP + -0x28]
native_00565750:
    MOV dword ptr [EAX + EDX*0x8 + 0x14],ECX
native_00565754:
    MOV dword ptr [EAX + EDX*0x8 + 0x18],ESI
native_00565758:
    MOV dword ptr [EAX + EDX*0x8 + 0x1c],EDI
native_0056575c:
    FLD dword ptr [EBX + 0x48]
native_0056575f:
    FLD dword ptr [EBX + 0x4c]
native_00565762:
    FLD ST(1)
native_00565764:
    FMUL st(0), ST(0)
native_00565766:
    FLD dword ptr [EBX + 0x50]
native_00565769:
    FLD ST(2)
native_0056576b:
    FMUL st(0), ST(0)
native_0056576d:
    FADDP ST(2), ST(0)
native_0056576f:
    FLD ST(0)
native_00565771:
    FMUL st(0), ST(0)
native_00565773:
    FADDP ST(2), ST(0)
native_00565775:
    FXCH ST(1)
native_00565777:
    FSQRT
native_00565779:
    FLD dword ptr [helperConstant008fca38]
native_0056577f:
    FCOM ST(1)
native_00565781:
    FNSTSW AX
native_00565783:
    SAHF
native_00565784:
    JZ native_005657d8
native_00565786:
    FSTP ST(0)
native_00565788:
    FDIV ST(3), ST(0)
native_0056578a:
    FDIV ST(2), ST(0)
native_0056578c:
    FDIVP ST(1), ST(0)
native_0056578e:
    MOV EAX,dword ptr [EBP + -0x28]
native_00565791:
    FXCH ST(2)
native_00565793:
    FSTP dword ptr [EAX + EDX*0x8 + 0x20]
native_00565797:
    FSTP dword ptr [EAX + EDX*0x8 + 0x24]
native_0056579b:
    FSTP dword ptr [EAX + EDX*0x8 + 0x28]
    JMP helper_window_done
native_005657d8:
    FSTP ST(4)
native_005657da:
    FSTP ST(0)
native_005657dc:
    FSTP ST(1)
native_005657de:
    FSTP ST(0)
native_005657e0:
    FLD dword ptr [helperConstant008fca38]
native_005657e6:
    FLD dword ptr [helperConstant008fca38]
native_005657ec:
    JMP native_0056578e
helper_window_done:
