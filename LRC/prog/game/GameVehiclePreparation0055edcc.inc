// Native 0055edcc, source-only transcription from output/garage_ground_clone_and_segment_helpers.
native_0055edcc:
    PUSH EDI
native_0055edcd:
    PUSH ESI
native_0055edce:
    PUSH EBP
native_0055edcf:
    MOV EDX,dword ptr [ESP + 0x10]
native_0055edd3:
    FLD dword ptr [ESP + 0x14]
native_0055edd7:
    MOV EDI,dword ptr [ESP + 0x18]
native_0055eddb:
    LEA EDX,[EDX + EDX*0x1]
native_0055edde:
    ADD EDX,EDX
native_0055ede0:
    ADD EDX,EDX
native_0055ede2:
    MOV ESI,dword ptr [ECX + 0x1c4]
native_0055ede8:
    MOV EAX,dword ptr [EDI]
native_0055edea:
    MOV dword ptr [ESI + EDX*0x8 + 0x2c],EAX
native_0055edee:
    MOV EBP,dword ptr [EDI + 0x4]
native_0055edf1:
    MOV dword ptr [ESI + EDX*0x8 + 0x30],EBP
native_0055edf5:
    MOV EBP,dword ptr [EDI + 0x8]
native_0055edf8:
    MOV dword ptr [ESI + EDX*0x8 + 0x34],EBP
native_0055edfc:
    MOV EBP,dword ptr [ECX + 0x1c4]
native_0055ee02:
    MOV dword ptr [EBP + EDX*0x8 + 0x20],EAX
native_0055ee06:
    MOV EAX,dword ptr [ESI + EDX*0x8 + 0x30]
native_0055ee0a:
    MOV dword ptr [EBP + EDX*0x8 + 0x24],EAX
native_0055ee0e:
    MOV EAX,dword ptr [ESI + EDX*0x8 + 0x34]
native_0055ee12:
    MOV dword ptr [EBP + EDX*0x8 + 0x28],EAX
native_0055ee16:
    MOV EBP,dword ptr [ECX + 0x1c4]
native_0055ee1c:
    MOV EAX,dword ptr [ESP + 0x14]
native_0055ee20:
    MOV dword ptr [EBP + EDX*0x8 + 0x38],EAX
native_0055ee24:
    FLD dword ptr [preparationConstant008fc9a8]
native_0055ee2a:
    FCOM ST(1)
native_0055ee2c:
    FNSTSW AX
native_0055ee2e:
    SAHF
native_0055ee2f:
    JZ native_0055ee4b
native_0055ee31:
    FSTP ST(0)
native_0055ee33:
    FLD dword ptr [preparationConstant008fc9ac]
native_0055ee39:
    FDIVRP ST(1), ST(0)
native_0055ee3b:
    MOV EAX,dword ptr [ECX + 0x1c4]
native_0055ee41:
    FSTP dword ptr [EAX + EDX*0x8 + 0x3c]
native_0055ee45:
    POP EBP
native_0055ee46:
    POP ESI
native_0055ee47:
    POP EDI
native_0055ee48:
    RET 0xc
native_0055ee4b:
    FSTP ST(1)
native_0055ee4d:
    JMP native_0055ee3b
