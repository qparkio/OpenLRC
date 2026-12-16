//Native 0071e17c from output/garage_legacy_bparser_virtual_methods; complete source body and original ownership.
script_0071e17c:
    PUSH EDI
script_0071e17d:
    PUSH EBP
script_0071e17e:
    PUSH EBX
script_0071e17f:
    MOV EBX,ECX
script_0071e181:
    MOV EAX,dword ptr [EBX + 0x94]
script_0071e187:
    LEA EBP,[EAX + -0x2]
script_0071e18a:
    TEST EBP,EBP
script_0071e18c:
    JL script_0071e203
script_0071e18e:
    LEA ECX,[EAX + EAX*0x1 + -0x4]
script_0071e192:
    ADD ECX,ECX
script_0071e194:
    MOV EDX,dword ptr [EBX + 0x98]
script_0071e19a:
    MOV EDI,dword ptr [EDX + EAX*0x4 + -0x8]
script_0071e19e:
    MOV EDX,dword ptr [EBX + 0x98]
script_0071e1a4:
    MOV dword ptr [EBX + 0x84],EDI
script_0071e1aa:
    MOV EAX,dword ptr [EDX + EAX*0x4 + -0x4]
script_0071e1ae:
    MOV EDX,dword ptr [EBX + 0x94]
script_0071e1b4:
    MOV dword ptr [EBX + 0x88],EAX
script_0071e1ba:
    MOV EAX,EDX
script_0071e1bc:
    SUB EAX,EBP
script_0071e1be:
    ADD EAX,-0x2
script_0071e1c1:
    TEST EAX,EAX
script_0071e1c3:
    JLE script_0071e1f1
script_0071e1c5:
    MOV EDI,dword ptr [EBX + 0x98]
script_0071e1cb:
    LEA EAX,[ECX + EDI*0x1]
script_0071e1ce:
    LEA EDI,[ECX + EDI*0x1 + 0x8]
script_0071e1d2:
    NEG EBP
script_0071e1d4:
    ADD EBP,EBP
script_0071e1d6:
    ADD EBP,EBP
script_0071e1d8:
    ADD EDX,EDX
script_0071e1da:
    ADD EDX,EDX
script_0071e1dc:
    LEA EDX,[EBP + EDX*0x1 + -0x8]
script_0071e1e0:
    PUSH EDX
script_0071e1e1:
    PUSH EDI
script_0071e1e2:
    PUSH EAX
script_0071e1e3:
    CALL scriptCopyBytes
script_0071e1e8:
    ADD ESP,0xc
script_0071e1eb:
    MOV EDX,dword ptr [EBX + 0x94]
script_0071e1f1:
    ADD EDX,-0x2
script_0071e1f4:
    MOV EAX,0x1
script_0071e1f9:
    MOV dword ptr [EBX + 0x94],EDX
script_0071e1ff:
    POP EBX
script_0071e200:
    POP EBP
script_0071e201:
    POP EDI
script_0071e202:
    RET
script_0071e203:
    XOR EAX,EAX
script_0071e205:
    POP EBX
script_0071e206:
    POP EBP
script_0071e207:
    POP EDI
script_0071e208:
    RET
