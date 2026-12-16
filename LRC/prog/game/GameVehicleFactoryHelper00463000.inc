// Native 00463000, source transcription from output/garage_vehicle_scene_dependencies.
native_00463000:
    PUSH EDI
native_00463001:
    PUSH ESI
native_00463002:
    PUSH EBP
native_00463003:
    PUSH EBX
native_00463004:
    PUSH ESI
native_00463005:
    MOV EDI,ECX
native_00463007:
    MOV EDX,dword ptr [ESP + 0x18]
native_0046300b:
    LEA EAX,[EDI + 0x48]
native_0046300e:
    LEA ESI,[EDX + 0x30]
native_00463011:
    MOV dword ptr [ESP],EAX
native_00463014:
    MOV ECX,dword ptr [EDI + 0x4c]
native_00463017:
    LEA EBP,[ECX + 0x1]
native_0046301a:
    MOV EAX,dword ptr [EDI + 0x48]
native_0046301d:
    CMP EBP,EAX
native_0046301f:
    JG native_00463089
native_00463021:
    TEST ESI,ESI
native_00463023:
    JZ native_00463081
native_00463025:
    LEA EAX,[ECX + ECX*0x1]
native_00463028:
    ADD EAX,EAX
native_0046302a:
    SUB EAX,ECX
native_0046302c:
    ADD EAX,EAX
native_0046302e:
    ADD EAX,EAX
native_00463030:
    ADD EAX,EAX
native_00463032:
    ADD EAX,EAX
native_00463034:
    ADD EAX,dword ptr [EDI + 0x50]
native_00463037:
    MOV EDX,dword ptr [ESI]
native_00463039:
    MOV EBX,dword ptr [ESI + 0x4]
native_0046303c:
    MOV EBP,dword ptr [ESI + 0x8]
native_0046303f:
    MOV dword ptr [EAX],EDX
native_00463041:
    MOV EDX,dword ptr [ESI + 0xc]
native_00463044:
    MOV dword ptr [EAX + 0x4],EBX
native_00463047:
    MOV dword ptr [EAX + 0x8],EBP
native_0046304a:
    MOV dword ptr [EAX + 0xc],EDX
native_0046304d:
    MOV EDX,dword ptr [ESI + 0x10]
native_00463050:
    MOV dword ptr [EAX + 0x10],EDX
native_00463053:
    MOV EDX,dword ptr [ESI + 0x14]
native_00463056:
    MOV dword ptr [EAX + 0x14],EDX
native_00463059:
    MOV EDX,dword ptr [ESI + 0x18]
native_0046305c:
    MOV dword ptr [EAX + 0x18],EDX
native_0046305f:
    MOV EDX,dword ptr [ESI + 0x1c]
native_00463062:
    MOV dword ptr [EAX + 0x1c],EDX
native_00463065:
    MOV EDX,dword ptr [ESI + 0x20]
native_00463068:
    MOV dword ptr [EAX + 0x20],EDX
native_0046306b:
    MOV EDX,dword ptr [ESI + 0x24]
native_0046306e:
    MOV dword ptr [EAX + 0x24],EDX
native_00463071:
    MOV EDX,dword ptr [ESI + 0x28]
native_00463074:
    MOV ESI,dword ptr [ESI + 0x2c]
native_00463077:
    MOV dword ptr [EAX + 0x28],EDX
native_0046307a:
    MOV dword ptr [EAX + 0x2c],ESI
native_0046307d:
    MOV EBP,dword ptr [EDI + 0x4c]
native_00463080:
    INC EBP
native_00463081:
    MOV dword ptr [EDI + 0x4c],EBP
native_00463084:
    JMP native_0046314f
native_00463089:
    JLE native_004630a6
native_0046308b:
    ADD EBP,0x7
native_0046308e:
    MOV EAX,0x80000001
native_00463093:
    IMUL EBP
native_00463095:
    ADD EDX,EBP
native_00463097:
    SAR EDX,0x2
native_0046309a:
    SAR EBP,0x1f
native_0046309d:
    SUB EDX,EBP
native_0046309f:
    ADD EDX,EDX
native_004630a1:
    ADD EDX,EDX
native_004630a3:
    LEA EBP,[EDX + EDX*0x1]
native_004630a6:
    MOV EBX,dword ptr [EDI + 0x54]
native_004630a9:
    LEA EAX,[EBP + EBP*0x1]
native_004630ad:
    ADD EAX,EAX
native_004630af:
    SUB EAX,EBP
native_004630b1:
    ADD EAX,EAX
native_004630b3:
    ADD EAX,EAX
native_004630b5:
    ADD EAX,EAX
native_004630b7:
    ADD EAX,EAX
native_004630b9:
    MOV EDX,dword ptr [EBX]
native_004630bb:
    PUSH EAX
native_004630bc:
    MOV ECX,EBX
native_004630be:
    PUSH dword ptr [EDI + 0x50]
native_004630c1:
    CALL dword ptr [EDX + 0x20]
native_004630c4:
    MOV EBP,EAX
native_004630c6:
    MOV EDX,dword ptr [EBX]
native_004630c8:
    MOV ECX,EBX
native_004630ca:
    PUSH EBP
native_004630cb:
    CALL dword ptr [EDX + 0x8]
native_004630ce:
    MOV EDX,EAX
native_004630d0:
    TEST EBP,EBP
native_004630d2:
    JZ native_00463159
native_004630d8:
    MOV EAX,0xaaaaaaab
native_004630dd:
    MOV EBX,dword ptr [EDI + 0x4c]
native_004630e0:
    MOV ECX,EBX
native_004630e2:
    MUL EDX
native_004630e4:
    SHR EDX,0x5
native_004630e7:
    MOV dword ptr [EDI + 0x48],EDX
native_004630ea:
    TEST ESI,ESI
native_004630ec:
    MOV dword ptr [EDI + 0x50],EBP
native_004630ef:
    JZ native_0046314b
native_004630f1:
    LEA EDX,[EBX + EBX*0x1]
native_004630f4:
    ADD EDX,EDX
native_004630f6:
    SUB EDX,EBX
native_004630f8:
    ADD EDX,EDX
native_004630fa:
    ADD EDX,EDX
native_004630fc:
    ADD EDX,EDX
native_004630fe:
    ADD EDX,EDX
native_00463100:
    ADD EDX,EBP
native_00463102:
    MOV EAX,dword ptr [ESI]
native_00463104:
    MOV dword ptr [EDX],EAX
native_00463106:
    MOV EBX,dword ptr [ESI + 0x4]
native_00463109:
    MOV EBP,dword ptr [ESI + 0x8]
native_0046310c:
    MOV dword ptr [EDX + 0x4],EBX
native_0046310f:
    MOV EAX,dword ptr [ESI + 0xc]
native_00463112:
    MOV dword ptr [EDX + 0x8],EBP
native_00463115:
    MOV dword ptr [EDX + 0xc],EAX
native_00463118:
    MOV EAX,dword ptr [ESI + 0x10]
native_0046311b:
    MOV dword ptr [EDX + 0x10],EAX
native_0046311e:
    MOV EAX,dword ptr [ESI + 0x14]
native_00463121:
    MOV dword ptr [EDX + 0x14],EAX
native_00463124:
    MOV EAX,dword ptr [ESI + 0x18]
native_00463127:
    MOV dword ptr [EDX + 0x18],EAX
native_0046312a:
    MOV EAX,dword ptr [ESI + 0x1c]
native_0046312d:
    MOV dword ptr [EDX + 0x1c],EAX
native_00463130:
    MOV EAX,dword ptr [ESI + 0x20]
native_00463133:
    MOV dword ptr [EDX + 0x20],EAX
native_00463136:
    MOV EAX,dword ptr [ESI + 0x24]
native_00463139:
    MOV dword ptr [EDX + 0x24],EAX
native_0046313c:
    MOV EAX,dword ptr [ESI + 0x28]
native_0046313f:
    MOV ESI,dword ptr [ESI + 0x2c]
native_00463142:
    MOV dword ptr [EDX + 0x28],EAX
native_00463145:
    MOV dword ptr [EDX + 0x2c],ESI
native_00463148:
    MOV EBX,dword ptr [EDI + 0x4c]
native_0046314b:
    INC EBX
native_0046314c:
    MOV dword ptr [EDI + 0x4c],EBX
native_0046314f:
    MOV EAX,ECX
native_00463151:
    POP ECX
native_00463152:
    POP EBX
native_00463153:
    POP EBP
native_00463154:
    POP ESI
native_00463155:
    POP EDI
native_00463156:
    RET 0x4
native_00463159:
    LEA ECX,[EDI + 0x50]
native_0046315c:
    LEA EAX,[EDI + 0x4c]
native_0046315f:
    PUSH 0x8
native_00463161:
    PUSH ESI
native_00463162:
    PUSH 0x30
native_00463164:
    PUSH 0x1
native_00463166:
    PUSH dword ptr [EDI + 0x4c]
native_00463169:
    PUSH dword ptr [EDI + 0x54]
native_0046316c:
    PUSH EAX
native_0046316d:
    MOV EDX,dword ptr [ESP + 0x1c]
native_00463171:
    CALL helperInsertArray
native_00463176:
    MOV ECX,EAX
native_00463178:
    JMP native_0046314f
