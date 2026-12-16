//Native 0071e020 from output/garage_legacy_bparser_virtual_methods; complete source body and original ownership.
script_0071e020:
    PUSH EDI
script_0071e021:
    PUSH ESI
script_0071e022:
    PUSH EBP
script_0071e023:
    PUSH EBX
script_0071e024:
    MOV ESI,ECX
script_0071e026:
    LEA EBP,[ESI + 0x90]
script_0071e02c:
    MOV EAX,dword ptr [ESI + 0x94]
script_0071e032:
    LEA EDI,[EAX + 0x2]
script_0071e035:
    MOV EBX,dword ptr [ESI + 0x90]
script_0071e03b:
    CMP EDI,EBX
script_0071e03d:
    JG script_0071e047
script_0071e03f:
    MOV dword ptr [ESI + 0x94],EDI
script_0071e045:
    JMP script_0071e0a8
script_0071e047:
    JLE script_0071e064
script_0071e049:
    ADD EDI,0x7
script_0071e04c:
    MOV EAX,0x80000001
script_0071e051:
    IMUL EDI
script_0071e053:
    ADD EDX,EDI
script_0071e055:
    SAR EDX,0x2
script_0071e058:
    SAR EDI,0x1f
script_0071e05b:
    SUB EDX,EDI
script_0071e05d:
    ADD EDX,EDX
script_0071e05f:
    ADD EDX,EDX
script_0071e061:
    LEA EDI,[EDX + EDX*0x1]
script_0071e064:
    MOV EBX,dword ptr [ESI + 0x9c]
script_0071e06a:
    ADD EDI,EDI
script_0071e06c:
    ADD EDI,EDI
script_0071e06e:
    MOV EAX,dword ptr [EBX]
script_0071e070:
    MOV ECX,EBX
script_0071e072:
    PUSH EDI
script_0071e073:
    PUSH dword ptr [ESI + 0x98]
script_0071e079:
    CALL dword ptr [EAX + 0x20]
script_0071e07c:
    MOV EDI,EAX
script_0071e07e:
    MOV EAX,dword ptr [EBX]
script_0071e080:
    MOV ECX,EBX
script_0071e082:
    PUSH EDI
script_0071e083:
    CALL dword ptr [EAX + 0x8]
script_0071e086:
    TEST EDI,EDI
script_0071e088:
    JZ script_0071e0e6
script_0071e08a:
    SHR EAX,0x2
script_0071e08d:
    MOV dword ptr [ESI + 0x90],EAX
script_0071e093:
    MOV dword ptr [ESI + 0x98],EDI
script_0071e099:
    MOV EAX,dword ptr [ESI + 0x94]
script_0071e09f:
    LEA EDX,[EAX + 0x2]
script_0071e0a2:
    MOV dword ptr [ESI + 0x94],EDX
script_0071e0a8:
    TEST EAX,EAX
script_0071e0aa:
    JL script_0071e0d5
script_0071e0ac:
    MOV EDX,dword ptr [ESI + 0x84]
script_0071e0b2:
    MOV EBX,dword ptr [ESI + 0x98]
script_0071e0b8:
    MOV dword ptr [EBX + EAX*0x4],EDX
script_0071e0bb:
    MOV EBP,dword ptr [ESI + 0x88]
script_0071e0c1:
    MOV ECX,dword ptr [ESI + 0x98]
script_0071e0c7:
    MOV dword ptr [ECX + EAX*0x4 + 0x4],EBP
script_0071e0cb:
    MOV EAX,0x1
script_0071e0d0:
    POP EBX
script_0071e0d1:
    POP EBP
script_0071e0d2:
    POP ESI
script_0071e0d3:
    POP EDI
script_0071e0d4:
    RET
script_0071e0d5:
    MOV EAX,dword ptr [ESI]
script_0071e0d7:
    MOV ECX,ESI
script_0071e0d9:
    CALL dword ptr [EAX + 0x88]
script_0071e0df:
    XOR EAX,EAX
script_0071e0e1:
    POP EBX
script_0071e0e2:
    POP EBP
script_0071e0e3:
    POP ESI
script_0071e0e4:
    POP EDI
script_0071e0e5:
    RET
script_0071e0e6:
    LEA ECX,[ESI + 0x98]
script_0071e0ec:
    LEA EAX,[ESI + 0x94]
script_0071e0f2:
    PUSH 0x8
script_0071e0f4:
    MOV EDX,EBP
script_0071e0f6:
    PUSH 0x0
script_0071e0f8:
    PUSH 0x4
script_0071e0fa:
    PUSH 0x2
script_0071e0fc:
    PUSH dword ptr [ESI + 0x94]
script_0071e102:
    PUSH dword ptr [ESI + 0x9c]
script_0071e108:
    PUSH EAX
script_0071e109:
    CALL scriptInsertArray
script_0071e10e:
    JMP script_0071e0a8
