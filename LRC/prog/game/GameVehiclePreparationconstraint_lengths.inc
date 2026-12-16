// Native constraint_lengths, source-only transcription from output/garage_vehicle_creation_tail.
native_005600bd:
    XOR EBX,EBX
native_005600bf:
    MOV EAX,dword ptr [EBP + -0x1c]
native_005600c2:
    CMP dword ptr [EAX + 0x1e0],0x0
native_005600c9:
    JLE preparation_kernel_done
native_005600cb:
    MOV EDI,dword ptr [EBP + -0x1c]
native_005600ce:
    MOV ECX,dword ptr [EDI + 0x1e4]
native_005600d4:
    LEA ESI,[EBX + EBX*0x1]
native_005600d7:
    ADD ESI,ESI
native_005600d9:
    LEA EDX,[ESI + ESI*0x1]
native_005600dc:
    ADD EDX,ESI
native_005600de:
    MOV EAX,dword ptr [EDX + ECX*0x1 + 0x4]
native_005600e2:
    MOV ESI,dword ptr [EDI + 0x1c4]
native_005600e8:
    ADD EAX,EAX
native_005600ea:
    ADD EAX,EAX
native_005600ec:
    ADD EAX,EAX
native_005600ee:
    MOV EDI,dword ptr [EDX + ECX*0x1]
native_005600f1:
    ADD EDI,EDI
native_005600f3:
    ADD EDI,EDI
native_005600f5:
    ADD EDI,EDI
native_005600f7:
    FLD dword ptr [ESI + EAX*0x8 + 0x20]
native_005600fb:
    INC EBX
native_005600fc:
    FSUB dword ptr [ESI + EDI*0x8 + 0x20]
native_00560100:
    FMUL st(0), ST(0)
native_00560102:
    FLD dword ptr [ESI + EAX*0x8 + 0x24]
native_00560106:
    FSUB dword ptr [ESI + EDI*0x8 + 0x24]
native_0056010a:
    FLD dword ptr [ESI + EAX*0x8 + 0x28]
native_0056010e:
    FXCH ST(1)
native_00560110:
    FMUL st(0), ST(0)
native_00560112:
    FADDP ST(2), ST(0)
native_00560114:
    FSUB dword ptr [ESI + EDI*0x8 + 0x28]
native_00560118:
    FMUL st(0), ST(0)
native_0056011a:
    FADDP ST(1), ST(0)
native_0056011c:
    FSQRT
native_0056011e:
    MOV EAX,dword ptr [EBP + -0x1c]
native_00560121:
    FSTP dword ptr [EDX + ECX*0x1 + 0x8]
native_00560125:
    CMP EBX,dword ptr [EAX + 0x1e0]
native_0056012b:
    JL native_005600cb
