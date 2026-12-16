// Native 0046317c, source transcription from output/garage_effect_configuration_dependencies.
native_0046317c:
    PUSH EDI
native_0046317d:
    PUSH ESI
native_0046317e:
    PUSH EBP
native_0046317f:
    PUSH EBX
native_00463180:
    SUB ESP,0x8
native_00463183:
    MOV EBP,ECX
native_00463185:
    MOV EDI,dword ptr [ESP + 0x20]
native_00463189:
    LEA ESI,[EBP + 0x38]
native_0046318c:
    MOV EBX,dword ptr [EBP + 0x3c]
native_0046318f:
    LEA EAX,[EBX + 0x1]
native_00463192:
    MOV EDX,dword ptr [EBP + 0x38]
native_00463195:
    CMP EAX,EDX
native_00463197:
    JG native_0046319e
native_00463199:
    MOV dword ptr [EBP + 0x3c],EAX
native_0046319c:
    JMP native_00463200
native_0046319e:
    ADD EDX,0x8
native_004631a1:
    CMP EAX,EDX
native_004631a3:
    MOV EBX,dword ptr [EBP + 0x44]
native_004631a6:
    JG native_004631aa
native_004631a8:
    MOV EAX,EDX
native_004631aa:
    MOV EDX,dword ptr [EBP + 0x40]
native_004631ad:
    LEA ECX,[EAX + EAX*0x1]
native_004631b0:
    MOV dword ptr [ESP + 0x4],EDX
native_004631b4:
    ADD ECX,ECX
native_004631b6:
    SUB ECX,EAX
native_004631b8:
    LEA ECX,[EAX + ECX*0x4]
native_004631bb:
    ADD ECX,ECX
native_004631bd:
    ADD ECX,ECX
native_004631bf:
    MOV EAX,dword ptr [EBX]
native_004631c1:
    PUSH ECX
native_004631c2:
    PUSH EDX
native_004631c3:
    MOV ECX,EBX
native_004631c5:
    CALL dword ptr [EAX + 0x1c]
native_004631c8:
    MOV dword ptr [ESP],EAX
native_004631cb:
    MOV EDX,dword ptr [EBX]
native_004631cd:
    MOV EAX,dword ptr [ESP + 0x4]
native_004631d1:
    MOV ECX,EBX
native_004631d3:
    PUSH EAX
native_004631d4:
    CALL dword ptr [EDX + 0x8]
native_004631d7:
    MOV EDX,EAX
native_004631d9:
    MOV ECX,dword ptr [ESP]
native_004631dc:
    MOVZX ECX,CL
native_004631df:
    TEST ECX,ECX
native_004631e1:
    JZ native_004632e4
native_004631e7:
    MOV EBX,dword ptr [EBP + 0x3c]
native_004631ea:
    MOV EAX,0x4ec4ec4f
native_004631ef:
    LEA ESI,[EBX + 0x1]
native_004631f2:
    MUL EDX
native_004631f4:
    SHR EDX,0x4
native_004631f7:
    MOV dword ptr [EBP + 0x38],EDX
native_004631fa:
    MOV dword ptr [EBP + 0x40],ECX
native_004631fd:
    MOV dword ptr [EBP + 0x3c],ESI
native_00463200:
    MOV ESI,EBX
native_00463202:
    LEA ECX,[EBX + 0x1]
native_00463205:
    CMP EBX,ECX
native_00463207:
    JGE native_00463234
native_00463209:
    LEA EDX,[ESI + ESI*0x1]
native_0046320c:
    ADD EDX,EDX
native_0046320e:
    SUB EDX,ESI
native_00463210:
    LEA EDX,[ESI + EDX*0x4]
native_00463213:
    ADD EDX,EDX
native_00463215:
    ADD EDX,EDX
native_00463217:
    MOV EAX,dword ptr [EBP + 0x40]
native_0046321a:
    MOV EDI,EDX
native_0046321c:
    ADD EDI,EAX
native_0046321e:
    JZ native_00463228
native_00463220:
    MOV dword ptr [EAX + EDX*0x1 + 0x30],0x0
native_00463228:
    ADD EDX,0x34
native_0046322b:
    INC ESI
native_0046322c:
    CMP ESI,ECX
native_0046322e:
    JL native_00463217
native_00463230:
    MOV EDI,dword ptr [ESP + 0x20]
native_00463234:
    TEST EBX,EBX
native_00463236:
    JL native_004632af
native_00463238:
    LEA ESI,[EBX + EBX*0x1]
native_0046323b:
    ADD ESI,ESI
native_0046323d:
    SUB ESI,EBX
native_0046323f:
    LEA ECX,[EBX + ESI*0x4]
native_00463242:
    MOV ESI,dword ptr [EBP + 0x40]
native_00463245:
    MOV EDX,dword ptr [ESP + 0x1c]
native_00463249:
    MOV dword ptr [ESI + ECX*0x4 + 0x30],EDX
native_0046324d:
    MOV ESI,dword ptr [EBP + 0x40]
native_00463250:
    XOR EDX,EDX
native_00463252:
    FLD dword ptr [EDI + 0xc]
native_00463255:
    MOV EAX,EBX
native_00463257:
    FSUB dword ptr [EDI]
native_00463259:
    FSTP dword ptr [ESI + ECX*0x4]
native_0046325c:
    MOV dword ptr [ESI + ECX*0x4 + 0x4],EDX
native_00463260:
    MOV dword ptr [ESI + ECX*0x4 + 0x8],EDX
native_00463264:
    MOV ESI,dword ptr [EBP + 0x40]
native_00463267:
    FLD dword ptr [EDI + 0x10]
native_0046326a:
    FSUB dword ptr [EDI + 0x4]
native_0046326d:
    MOV dword ptr [ESI + ECX*0x4 + 0xc],EDX
native_00463271:
    FSTP dword ptr [ESI + ECX*0x4 + 0x10]
native_00463275:
    MOV dword ptr [ESI + ECX*0x4 + 0x14],EDX
native_00463279:
    MOV ESI,dword ptr [EBP + 0x40]
native_0046327c:
    FLD dword ptr [EDI + 0x14]
native_0046327f:
    FSUB dword ptr [EDI + 0x8]
native_00463282:
    MOV dword ptr [ESI + ECX*0x4 + 0x18],EDX
native_00463286:
    MOV dword ptr [ESI + ECX*0x4 + 0x1c],EDX
native_0046328a:
    FSTP dword ptr [ESI + ECX*0x4 + 0x20]
native_0046328e:
    MOV ESI,dword ptr [EBP + 0x40]
native_00463291:
    MOV EBP,dword ptr [EDI]
native_00463293:
    MOV dword ptr [ESI + ECX*0x4 + 0x24],EBP
native_00463297:
    MOV EDX,dword ptr [EDI + 0x4]
native_0046329a:
    MOV dword ptr [ESI + ECX*0x4 + 0x28],EDX
native_0046329e:
    MOV EDI,dword ptr [EDI + 0x8]
native_004632a1:
    MOV dword ptr [ESI + ECX*0x4 + 0x2c],EDI
native_004632a5:
    ADD ESP,0x8
native_004632a8:
    POP EBX
native_004632a9:
    POP EBP
native_004632aa:
    POP ESI
native_004632ab:
    POP EDI
native_004632ac:
    RET 0x8
native_004632af:
    MOV ECX,offset helperString009c6c34
native_004632b4:
    MOV EDX,0x3f7
native_004632b9:
    CALL helperDiagnosticContext
native_004632be:
    PUSH offset helperString009c6d40
native_004632c3:
    PUSH offset helperString009c6d48
native_004632c8:
    PUSH 0x3f7
native_004632cd:
    PUSH offset helperString009c6c34
native_004632d2:
    PUSH offset helperString009bdd44
native_004632d7:
    CALL helperDiagnosticFatal
native_004632dc:
    ADD ESP,0x14
native_004632df:
    JMP native_00463238
native_004632e4:
    LEA ECX,[EBP + 0x40]
native_004632e7:
    LEA EAX,[EBP + 0x3c]
native_004632ea:
    PUSH 0x8
native_004632ec:
    MOV EDX,ESI
native_004632ee:
    PUSH 0x0
native_004632f0:
    PUSH 0x34
native_004632f2:
    PUSH 0x1
native_004632f4:
    PUSH dword ptr [EBP + 0x3c]
native_004632f7:
    PUSH dword ptr [EBP + 0x44]
native_004632fa:
    PUSH EAX
native_004632fb:
    CALL helperInsertArray
native_00463300:
    MOV EBX,EAX
native_00463302:
    TEST EBX,EBX
native_00463304:
    JL native_00463234
native_0046330a:
    JMP native_00463200
