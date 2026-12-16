//Native 0071e110 from output/garage_legacy_bparser_virtual_methods; complete source body and original ownership.
script_0071e110:
    PUSH EDI
script_0071e111:
    PUSH EBP
script_0071e112:
    PUSH EBX
script_0071e113:
    MOV EBX,ECX
script_0071e115:
    MOV EDX,dword ptr [EBX + 0x94]
script_0071e11b:
    CMP EDX,0x2
script_0071e11e:
    JL script_0071e173
script_0071e120:
    LEA ECX,[EDX + -0x2]
script_0071e123:
    MOV EAX,EDX
script_0071e125:
    SUB EAX,ECX
script_0071e127:
    ADD EAX,-0x2
script_0071e12a:
    TEST EAX,EAX
script_0071e12c:
    JLE script_0071e164
script_0071e12e:
    LEA EBP,[EDX + EDX*0x1 + -0x4]
script_0071e132:
    ADD EBP,EBP
script_0071e134:
    MOV EDI,dword ptr [EBX + 0x98]
script_0071e13a:
    LEA EAX,[EBP + EDI*0x1]
script_0071e13e:
    LEA EBP,[EBP + EDI*0x1 + 0x8]
script_0071e142:
    NEG ECX
script_0071e144:
    ADD ECX,ECX
script_0071e146:
    ADD ECX,ECX
script_0071e148:
    ADD EDX,EDX
script_0071e14a:
    ADD EDX,EDX
script_0071e14c:
    LEA EDX,[ECX + EDX*0x1 + -0x8]
script_0071e150:
    PUSH EDX
script_0071e151:
    PUSH EBP
script_0071e152:
    PUSH EAX
script_0071e153:
    CALL scriptCopyBytes
script_0071e158:
    ADD ESP,0xc
script_0071e15b:
    MOV ECX,dword ptr [EBX + 0x94]
script_0071e161:
    ADD ECX,-0x2
script_0071e164:
    MOV dword ptr [EBX + 0x94],ECX
script_0071e16a:
    MOV EAX,0x1
script_0071e16f:
    POP EBX
script_0071e170:
    POP EBP
script_0071e171:
    POP EDI
script_0071e172:
    RET
script_0071e173:
    XOR EAX,EAX
script_0071e175:
    POP EBX
script_0071e176:
    POP EBP
script_0071e177:
    POP EDI
script_0071e178:
    RET
