//Complete original006e091c; recovery\native\output\garage_physical_runtime_ini_and_small_helpers\function_006e091c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_006e091c:
    SUB ESP,0xc
physicalRuntime_006e091f:
    MOV EAX,ECX
physicalRuntime_006e0921:
    XOR EDX,EDX
physicalRuntime_006e0923:
    MOV ECX,dword ptr [EAX + 0x2c]
physicalRuntime_006e0926:
    TEST ECX,ECX
physicalRuntime_006e0928:
    JLE physicalRuntime_006e09c4
physicalRuntime_006e092e:
    MOV dword ptr [ESP + 0x8],EBX
physicalRuntime_006e0932:
    MOV dword ptr [ESP + 0x4],ESI
physicalRuntime_006e0936:
    MOV dword ptr [ESP],EDI
physicalRuntime_006e0939:
    MOV EDI,EAX
physicalRuntime_006e093b:
    MOV EAX,ECX
physicalRuntime_006e093d:
    MOV ESI,EDX
physicalRuntime_006e093f:
    MOV EDX,dword ptr [EDI + 0x30]
physicalRuntime_006e0942:
    LEA EBX,[ESI + ESI*0x1]
physicalRuntime_006e0945:
    ADD EBX,EBX
physicalRuntime_006e0947:
    MOV ECX,dword ptr [EDX + ESI*0x4]
physicalRuntime_006e094a:
    CMP dword ptr [ECX + 0x4],0x0
physicalRuntime_006e094e:
    JNZ physicalRuntime_006e09b2
physicalRuntime_006e0950:
    TEST ECX,ECX
physicalRuntime_006e0952:
    JZ physicalRuntime_006e095e
physicalRuntime_006e0954:
    PUSH 0x1
physicalRuntime_006e0956:
    CALL Native006dfbe8
physicalRuntime_006e095b:
    MOV EAX,dword ptr [EDI + 0x2c]
physicalRuntime_006e095e:
    MOV EDX,EAX
physicalRuntime_006e0960:
    SUB EDX,ESI
physicalRuntime_006e0962:
    DEC EDX
physicalRuntime_006e0963:
    TEST EDX,EDX
physicalRuntime_006e0965:
    JLE physicalRuntime_006e098f
physicalRuntime_006e0967:
    MOV ECX,dword ptr [EDI + 0x30]
physicalRuntime_006e096a:
    LEA EDX,[EBX + ECX*0x1]
physicalRuntime_006e096d:
    LEA EBX,[EBX + ECX*0x1 + 0x4]
physicalRuntime_006e0971:
    MOV ECX,ESI
physicalRuntime_006e0973:
    NEG ECX
physicalRuntime_006e0975:
    ADD ECX,ECX
physicalRuntime_006e0977:
    ADD ECX,ECX
physicalRuntime_006e0979:
    ADD EAX,EAX
physicalRuntime_006e097b:
    ADD EAX,EAX
physicalRuntime_006e097d:
    LEA ECX,[ECX + EAX*0x1 + -0x4]
physicalRuntime_006e0981:
    PUSH ECX
physicalRuntime_006e0982:
    PUSH EBX
physicalRuntime_006e0983:
    PUSH EDX
physicalRuntime_006e0984:
    CALL physicalRuntimeDependency007bde60
physicalRuntime_006e0989:
    ADD ESP,0xc
physicalRuntime_006e098c:
    MOV EAX,dword ptr [EDI + 0x2c]
physicalRuntime_006e098f:
    DEC EAX
physicalRuntime_006e0990:
    MOV ECX,dword ptr [EDI + 0x38]
physicalRuntime_006e0993:
    CMP ECX,ESI
physicalRuntime_006e0995:
    MOV dword ptr [EDI + 0x2c],EAX
physicalRuntime_006e0998:
    JNZ physicalRuntime_006e09a6
physicalRuntime_006e099a:
    MOV ECX,0xffffffff
physicalRuntime_006e099f:
    MOV dword ptr [EDI + 0x38],0xffffffff
physicalRuntime_006e09a6:
    CMP ECX,ESI
physicalRuntime_006e09a8:
    JLE physicalRuntime_006e09ae
physicalRuntime_006e09aa:
    DEC ECX
physicalRuntime_006e09ab:
    MOV dword ptr [EDI + 0x38],ECX
physicalRuntime_006e09ae:
    DEC ESI
physicalRuntime_006e09af:
    MOV EAX,dword ptr [EDI + 0x2c]
physicalRuntime_006e09b2:
    INC ESI
physicalRuntime_006e09b3:
    CMP ESI,EAX
physicalRuntime_006e09b5:
    JL physicalRuntime_006e093f
physicalRuntime_006e09b7:
    MOV EAX,EDI
physicalRuntime_006e09b9:
    MOV EBX,dword ptr [ESP + 0x8]
physicalRuntime_006e09bd:
    MOV ESI,dword ptr [ESP + 0x4]
physicalRuntime_006e09c1:
    MOV EDI,dword ptr [ESP]
physicalRuntime_006e09c4:
    MOV EDX,dword ptr [EAX + 0x38]
physicalRuntime_006e09c7:
    CMP EDX,-0x1
physicalRuntime_006e09ca:
    JZ physicalRuntime_006e09d2
physicalRuntime_006e09cc:
    ADD ESP,0xc
physicalRuntime_006e09cf:
    RET 0x4
physicalRuntime_006e09d2:
    PUSH dword ptr [ESP + 0x10]
physicalRuntime_006e09d6:
    MOV ECX,EAX
physicalRuntime_006e09d8:
    CALL Native006e09e0
physicalRuntime_006e09dd:
    JMP physicalRuntime_006e09cc
