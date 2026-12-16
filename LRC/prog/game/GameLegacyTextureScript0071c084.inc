//Native 0071c084 from output/garage_bparser_input_and_hud_speed; complete source body and original ownership.
script_0071c084:
    PUSH EDI
script_0071c085:
    PUSH ESI
script_0071c086:
    PUSH EBP
script_0071c087:
    MOV EBP,ECX
script_0071c089:
    MOV ESI,dword ptr [EBP + 0x28]
script_0071c08c:
    TEST ESI,ESI
script_0071c08e:
    JL script_0071c1c9
script_0071c094:
    CMP ESI,dword ptr [EBP + 0xc]
script_0071c097:
    JGE script_0071c1c9
script_0071c09d:
    MOVZX EAX,byte ptr [EBP + 0x30]
script_0071c0a1:
    TEST EAX,EAX
script_0071c0a3:
    JZ script_0071c195
script_0071c0a9:
    MOV byte ptr [EBP + 0x30],0x0
script_0071c0ad:
    XOR EDX,EDX
script_0071c0af:
    MOV EAX,dword ptr [EBP + 0x1c]
script_0071c0b2:
    TEST EAX,EAX
script_0071c0b4:
    JLE script_0071c0cf
script_0071c0b6:
    MOV EDI,dword ptr [EBP + 0x20]
script_0071c0b9:
    LEA ECX,[EDX + EDX*0x1]
script_0071c0bc:
    ADD ECX,ECX
script_0071c0be:
    ADD ECX,ECX
script_0071c0c0:
    ADD ECX,ECX
script_0071c0c2:
    CMP ESI,dword ptr [ECX + EDI*0x1]
script_0071c0c5:
    JZ script_0071c0cf
script_0071c0c7:
    ADD ECX,0x10
script_0071c0ca:
    INC EDX
script_0071c0cb:
    CMP EDX,EAX
script_0071c0cd:
    JL script_0071c0c2
script_0071c0cf:
    MOVZX EDI,byte ptr [EBP + 0x31]
script_0071c0d3:
    TEST EDI,EDI
script_0071c0d5:
    JNZ script_0071c0ef
script_0071c0d7:
    CMP EDX,EAX
script_0071c0d9:
    JL script_0071c0ef
script_0071c0db:
    ADD ESI,ESI
script_0071c0dd:
    ADD ESI,ESI
script_0071c0df:
    LEA ECX,[ESI + ESI*0x1]
script_0071c0e2:
    ADD ECX,ESI
script_0071c0e4:
    ADD ECX,dword ptr [EBP + 0x10]
script_0071c0e7:
    CALL scriptNative0071c1e4
script_0071c0ec:
    MOV EAX,dword ptr [EBP + 0x1c]
script_0071c0ef:
    TEST EAX,EAX
script_0071c0f1:
    JLE script_0071c1cf
script_0071c0f7:
    ADD EAX,EAX
script_0071c0f9:
    ADD EAX,EAX
script_0071c0fb:
    ADD EAX,EAX
script_0071c0fd:
    ADD EAX,EAX
script_0071c0ff:
    MOV EDX,dword ptr [EBP + 0x20]
script_0071c102:
    LEA ESI,[EDX + EAX*0x1 + -0x10]
script_0071c106:
    TEST ESI,ESI
script_0071c108:
    JZ script_0071c1d6
script_0071c10e:
    MOV EDX,dword ptr [ESI]
script_0071c110:
    MOV ECX,dword ptr [EBP + 0x4]
script_0071c113:
    TEST ECX,ECX
script_0071c115:
    MOV dword ptr [EBP + 0x28],EDX
script_0071c118:
    MOV EAX,dword ptr [ESI + 0xc]
script_0071c11b:
    MOV dword ptr [EBP + 0x2c],EAX
script_0071c11e:
    JZ script_0071c147
script_0071c120:
    MOV EAX,dword ptr [ECX]
script_0071c122:
    PUSH EDX
script_0071c123:
    CALL dword ptr [EAX + 0x38]
script_0071c126:
    MOV ECX,dword ptr [EBP + 0x4]
script_0071c129:
    MOV EAX,dword ptr [ECX]
script_0071c12b:
    PUSH dword ptr [ESI + 0x4]
script_0071c12e:
    CALL dword ptr [EAX + 0x2c]
script_0071c131:
    MOV ECX,dword ptr [EBP + 0x4]
script_0071c134:
    MOV EAX,dword ptr [ECX]
script_0071c136:
    PUSH dword ptr [ESI + 0x8]
script_0071c139:
    CALL dword ptr [EAX + 0x30]
script_0071c13c:
    MOV ECX,dword ptr [EBP + 0x4]
script_0071c13f:
    MOV EAX,dword ptr [ECX]
script_0071c141:
    PUSH dword ptr [EBP + 0x2c]
script_0071c144:
    CALL dword ptr [EAX + 0x34]
script_0071c147:
    MOV EDX,dword ptr [EBP + 0x1c]
script_0071c14a:
    LEA ECX,[EDX + -0x1]
script_0071c14d:
    MOV EAX,EDX
script_0071c14f:
    SUB EAX,ECX
script_0071c151:
    DEC EAX
script_0071c152:
    TEST EAX,EAX
script_0071c154:
    JLE script_0071c18f
script_0071c156:
    MOV EDI,dword ptr [EBP + 0x20]
script_0071c159:
    LEA ESI,[EDX + EDX*0x1 + -0x2]
script_0071c15d:
    ADD ESI,ESI
script_0071c15f:
    ADD ESI,ESI
script_0071c161:
    ADD ESI,ESI
script_0071c163:
    LEA EAX,[ESI + EDI*0x1]
script_0071c166:
    LEA ESI,[ESI + EDI*0x1 + 0x10]
script_0071c16a:
    NEG ECX
script_0071c16c:
    ADD ECX,ECX
script_0071c16e:
    ADD ECX,ECX
script_0071c170:
    ADD ECX,ECX
script_0071c172:
    ADD ECX,ECX
script_0071c174:
    ADD EDX,EDX
script_0071c176:
    ADD EDX,EDX
script_0071c178:
    ADD EDX,EDX
script_0071c17a:
    ADD EDX,EDX
script_0071c17c:
    LEA EDX,[ECX + EDX*0x1 + -0x10]
script_0071c180:
    PUSH EDX
script_0071c181:
    PUSH ESI
script_0071c182:
    PUSH EAX
script_0071c183:
    CALL scriptCopyBytes
script_0071c188:
    ADD ESP,0xc
script_0071c18b:
    MOV ECX,dword ptr [EBP + 0x1c]
script_0071c18e:
    DEC ECX
script_0071c18f:
    MOV dword ptr [EBP + 0x1c],ECX
script_0071c192:
    MOV ESI,dword ptr [EBP + 0x28]
script_0071c195:
    ADD ESI,ESI
script_0071c197:
    ADD ESI,ESI
script_0071c199:
    LEA EDX,[ESI + ESI*0x1]
script_0071c19c:
    ADD EDX,ESI
script_0071c19e:
    MOV ESI,dword ptr [EBP + 0x10]
script_0071c1a1:
    MOV EAX,dword ptr [EBP + 0x2c]
script_0071c1a4:
    CMP EAX,dword ptr [EDX + ESI*0x1 + 0x8]
script_0071c1a8:
    JC script_0071c1b4
script_0071c1aa:
    MOV byte ptr [EBP + 0x30],0x1
script_0071c1ae:
    XOR EAX,EAX
script_0071c1b0:
    POP EBP
script_0071c1b1:
    POP ESI
script_0071c1b2:
    POP EDI
script_0071c1b3:
    RET
script_0071c1b4:
    LEA ESI,[EAX + 0x1]
script_0071c1b7:
    MOV ECX,dword ptr [EBP + 0x10]
script_0071c1ba:
    MOV dword ptr [EBP + 0x2c],ESI
script_0071c1bd:
    MOV EDX,dword ptr [EDX + ECX*0x1 + 0x4]
script_0071c1c1:
    MOVZX EAX,byte ptr [EDX + EAX*0x1]
script_0071c1c5:
    POP EBP
script_0071c1c6:
    POP ESI
script_0071c1c7:
    POP EDI
script_0071c1c8:
    RET
script_0071c1c9:
    XOR EAX,EAX
script_0071c1cb:
    POP EBP
script_0071c1cc:
    POP ESI
script_0071c1cd:
    POP EDI
script_0071c1ce:
    RET
script_0071c1cf:
    XOR ESI,ESI
script_0071c1d1:
    JMP script_0071c106
script_0071c1d6:
    MOV dword ptr [EBP + 0x28],0xffffffff
script_0071c1dd:
    XOR EAX,EAX
script_0071c1df:
    POP EBP
script_0071c1e0:
    POP ESI
script_0071c1e1:
    POP EDI
script_0071c1e2:
    RET
