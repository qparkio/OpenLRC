//Complete native 006931b4 from output/garage_legacy_texture_native_dependencies; source only.
texture_006931b4:
    PUSH EDI
texture_006931b5:
    PUSH ESI
texture_006931b6:
    PUSH EBP
texture_006931b7:
    PUSH EBX
texture_006931b8:
    SUB ESP,0x8
texture_006931bb:
    MOV EBX,EDX
texture_006931bd:
    MOV EDI,ECX
texture_006931bf:
    TEST EDI,EDI
texture_006931c1:
    JNZ texture_006931c8
texture_006931c3:
    MOV EDI,offset textureText009bc520
texture_006931c8:
    XOR EAX,EAX
texture_006931ca:
    MOV DH,byte ptr [EDI]
texture_006931cc:
    MOV ECX,EDI
texture_006931ce:
    TEST DH,DH
texture_006931d0:
    JZ texture_006931da
texture_006931d2:
    INC ECX
texture_006931d3:
    INC EAX
texture_006931d4:
    MOV DL,byte ptr [ECX]
texture_006931d6:
    TEST DL,DL
texture_006931d8:
    JNZ texture_006931d2
texture_006931da:
    MOV EBP,EAX
texture_006931dc:
    DEC EBP
texture_006931dd:
    TEST EBP,EBP
texture_006931df:
    JL texture_006931fa
texture_006931e1:
    MOVZX ESI,byte ptr [EBP + EDI*0x1]
texture_006931e6:
    CMP ESI,0x2f
texture_006931e9:
    JZ texture_006931fa
texture_006931eb:
    CMP ESI,0x5c
texture_006931ee:
    JZ texture_006931fa
texture_006931f0:
    CMP ESI,0x3a
texture_006931f3:
    JZ texture_006931fa
texture_006931f5:
    DEC EBP
texture_006931f6:
    TEST EBP,EBP
texture_006931f8:
    JGE texture_006931e1
texture_006931fa:
    XOR ESI,ESI
texture_006931fc:
    TEST EBP,EBP
texture_006931fe:
    MOV ECX,dword ptr [EBX + 0xc]
texture_00693201:
    JGE texture_00693205
texture_00693203:
    MOV EBP,ESI
texture_00693205:
    MOV ESI,dword ptr [ECX]
texture_00693207:
    MOV dword ptr [ESP],ECX
texture_0069320a:
    PUSH EBP
texture_0069320b:
    CALL dword ptr [ESI + 0x10]
texture_0069320e:
    MOV ESI,EAX
texture_00693210:
    MOV ECX,dword ptr [ESP]
texture_00693213:
    MOV EAX,dword ptr [ECX]
texture_00693215:
    PUSH ESI
texture_00693216:
    CALL dword ptr [EAX + 0x8]
texture_00693219:
    MOV dword ptr [ESP],EAX
texture_0069321c:
    TEST ESI,ESI
texture_0069321e:
    JZ texture_00693249
texture_00693220:
    MOV EDX,dword ptr [EBX + 0x8]
texture_00693223:
    TEST EDX,EDX
texture_00693225:
    JZ texture_00693230
texture_00693227:
    MOV ECX,dword ptr [EBX + 0xc]
texture_0069322a:
    MOV EAX,dword ptr [ECX]
texture_0069322c:
    PUSH EDX
texture_0069322d:
    CALL dword ptr [EAX + 0x24]
texture_00693230:
    MOV dword ptr [EBX + 0x8],ESI
texture_00693233:
    MOV EAX,dword ptr [ESP]
texture_00693236:
    SHR EAX,0x0
texture_00693239:
    MOV dword ptr [EBX + 0x4],EBP
texture_0069323c:
    MOV dword ptr [EBX],EAX
texture_0069323e:
    PUSH EBP
texture_0069323f:
    PUSH EDI
texture_00693240:
    PUSH ESI
texture_00693241:
    CALL textureCopyBytes
texture_00693246:
    ADD ESP,0xc
texture_00693249:
    MOV byte ptr [ESP + 0x4],0x0
texture_0069324e:
    MOV ESI,dword ptr [EBX + 0x4]
texture_00693251:
    LEA EDX,[ESI + 0x1]
texture_00693254:
    MOV EAX,dword ptr [EBX]
texture_00693256:
    CMP EDX,EAX
texture_00693258:
    JG texture_0069326f
texture_0069325a:
    MOV EAX,dword ptr [EBX + 0x8]
texture_0069325d:
    ADD ESI,EAX
texture_0069325f:
    MOVZX EAX,byte ptr [ESP + 0x4]
texture_00693264:
    MOV byte ptr [ESI],AL
texture_00693266:
    MOV EDX,dword ptr [EBX + 0x4]
texture_00693269:
    INC EDX
texture_0069326a:
    MOV dword ptr [EBX + 0x4],EDX
texture_0069326d:
    JMP texture_006932c8
texture_0069326f:
    JLE texture_0069328b
texture_00693271:
    ADD ESI,0x8
texture_00693274:
    MOV EAX,0x80000001
texture_00693279:
    IMUL ESI
texture_0069327b:
    ADD EDX,ESI
texture_0069327d:
    SAR EDX,0x2
texture_00693280:
    SAR ESI,0x1f
texture_00693283:
    SUB EDX,ESI
texture_00693285:
    ADD EDX,EDX
texture_00693287:
    ADD EDX,EDX
texture_00693289:
    ADD EDX,EDX
texture_0069328b:
    MOV ECX,dword ptr [EBX + 0xc]
texture_0069328e:
    MOV ESI,dword ptr [ECX]
texture_00693290:
    MOV dword ptr [ESP],ECX
texture_00693293:
    PUSH EDX
texture_00693294:
    PUSH dword ptr [EBX + 0x8]
texture_00693297:
    CALL dword ptr [ESI + 0x20]
texture_0069329a:
    MOV ESI,EAX
texture_0069329c:
    MOV ECX,dword ptr [ESP]
texture_0069329f:
    MOV EAX,dword ptr [ECX]
texture_006932a1:
    PUSH ESI
texture_006932a2:
    CALL dword ptr [EAX + 0x8]
texture_006932a5:
    TEST ESI,ESI
texture_006932a7:
    JZ texture_006933b0
texture_006932ad:
    SHR EAX,0x0
texture_006932b0:
    MOV EDX,dword ptr [EBX + 0x4]
texture_006932b3:
    MOV dword ptr [EBX],EAX
texture_006932b5:
    MOV dword ptr [EBX + 0x8],ESI
texture_006932b8:
    ADD EDX,ESI
texture_006932ba:
    MOVZX EAX,byte ptr [ESP + 0x4]
texture_006932bf:
    MOV byte ptr [EDX],AL
texture_006932c1:
    MOV EDX,dword ptr [EBX + 0x4]
texture_006932c4:
    INC EDX
texture_006932c5:
    MOV dword ptr [EBX + 0x4],EDX
texture_006932c8:
    LEA EBX,[EDI + EBP*0x1]
texture_006932cb:
    MOVZX EDX,byte ptr [EBX]
texture_006932ce:
    CMP EDX,0x2f
texture_006932d1:
    JZ texture_006932dd
texture_006932d3:
    CMP EDX,0x5c
texture_006932d6:
    JZ texture_006932dd
texture_006932d8:
    CMP EDX,0x3a
texture_006932db:
    JNZ texture_006932e1
texture_006932dd:
    LEA EBX,[EDI + EBP*0x1 + 0x1]
texture_006932e1:
    TEST EBX,EBX
texture_006932e3:
    JZ texture_00693354
texture_006932e5:
    MOV EDI,EBX
texture_006932e7:
    XOR EAX,EAX
texture_006932e9:
    MOV DH,byte ptr [EDI]
texture_006932eb:
    MOV ECX,EDI
texture_006932ed:
    TEST DH,DH
texture_006932ef:
    JZ texture_006932f9
texture_006932f1:
    INC ECX
texture_006932f2:
    INC EAX
texture_006932f3:
    MOV DL,byte ptr [ECX]
texture_006932f5:
    TEST DL,DL
texture_006932f7:
    JNZ texture_006932f1
texture_006932f9:
    MOV EDI,EAX
texture_006932fb:
    INC EDI
texture_006932fc:
    MOV EDX,dword ptr [ESP + 0x1c]
texture_00693300:
    CMP EDI,dword ptr [EDX]
texture_00693302:
    JG texture_00693310
texture_00693304:
    MOV EDX,dword ptr [ESP + 0x1c]
texture_00693308:
    MOV EBP,dword ptr [EDX + 0x8]
texture_0069330b:
    MOV dword ptr [EDX + 0x4],EDI
texture_0069330e:
    JMP texture_0069333f
texture_00693310:
    MOV EDX,dword ptr [ESP + 0x1c]
texture_00693314:
    MOV ESI,dword ptr [EDX + 0xc]
texture_00693317:
    MOV EBP,dword ptr [ESI]
texture_00693319:
    PUSH EDI
texture_0069331a:
    MOV ECX,ESI
texture_0069331c:
    PUSH dword ptr [EDX + 0x8]
texture_0069331f:
    CALL dword ptr [EBP + 0x20]
texture_00693322:
    MOV EBP,EAX
texture_00693324:
    MOV EDX,dword ptr [ESI]
texture_00693326:
    MOV ECX,ESI
texture_00693328:
    PUSH EBP
texture_00693329:
    CALL dword ptr [EDX + 0x8]
texture_0069332c:
    TEST EBP,EBP
texture_0069332e:
    JZ texture_0069334a
texture_00693330:
    MOV EDX,dword ptr [ESP + 0x1c]
texture_00693334:
    SHR EAX,0x0
texture_00693337:
    MOV dword ptr [EDX + 0x4],EDI
texture_0069333a:
    MOV dword ptr [EDX],EAX
texture_0069333c:
    MOV dword ptr [EDX + 0x8],EBP
texture_0069333f:
    PUSH EDI
texture_00693340:
    PUSH EBX
texture_00693341:
    PUSH EBP
texture_00693342:
    CALL textureCopyBytes
texture_00693347:
    ADD ESP,0xc
texture_0069334a:
    ADD ESP,0x8
texture_0069334d:
    POP EBX
texture_0069334e:
    POP EBP
texture_0069334f:
    POP ESI
texture_00693350:
    POP EDI
texture_00693351:
    RET 0x4
texture_00693354:
    MOV EAX,dword ptr [ESP + 0x1c]
texture_00693358:
    CMP dword ptr [EAX],0x0
texture_0069335b:
    JLE texture_0069336d
texture_0069335d:
    MOV EAX,dword ptr [ESP + 0x1c]
texture_00693361:
    MOV EBX,dword ptr [EAX + 0x8]
texture_00693364:
    MOV dword ptr [EAX + 0x4],0x1
texture_0069336b:
    JMP texture_006933a3
texture_0069336d:
    MOV EAX,dword ptr [ESP + 0x1c]
texture_00693371:
    MOV EBP,dword ptr [EAX + 0xc]
texture_00693374:
    MOV EDX,dword ptr [EBP]
texture_00693377:
    PUSH 0x1
texture_00693379:
    MOV ECX,EBP
texture_0069337b:
    PUSH dword ptr [EAX + 0x8]
texture_0069337e:
    CALL dword ptr [EDX + 0x20]
texture_00693381:
    MOV EBX,EAX
texture_00693383:
    MOV EDX,dword ptr [EBP]
texture_00693386:
    MOV ECX,EBP
texture_00693388:
    PUSH EBX
texture_00693389:
    CALL dword ptr [EDX + 0x8]
texture_0069338c:
    TEST EBX,EBX
texture_0069338e:
    JZ texture_0069334a
texture_00693390:
    MOV EDX,dword ptr [ESP + 0x1c]
texture_00693394:
    SHR EAX,0x0
texture_00693397:
    MOV dword ptr [EDX + 0x4],0x1
texture_0069339e:
    MOV dword ptr [EDX],EAX
texture_006933a0:
    MOV dword ptr [EDX + 0x8],EBX
texture_006933a3:
    MOV byte ptr [EBX],0x0
texture_006933a6:
    ADD ESP,0x8
texture_006933a9:
    POP EBX
texture_006933aa:
    POP EBP
texture_006933ab:
    POP ESI
texture_006933ac:
    POP EDI
texture_006933ad:
    RET 0x4
texture_006933b0:
    LEA ECX,[EBX + 0x8]
texture_006933b3:
    LEA EDX,[EBX + 0x4]
texture_006933b6:
    MOV EAX,0x1
texture_006933bb:
    LEA ESI,[ESP + 0x4]
texture_006933bf:
    PUSH 0x8
texture_006933c1:
    PUSH ESI
texture_006933c2:
    PUSH EAX
texture_006933c3:
    PUSH EAX
texture_006933c4:
    PUSH dword ptr [EBX + 0x4]
texture_006933c7:
    PUSH dword ptr [EBX + 0xc]
texture_006933ca:
    PUSH EDX
texture_006933cb:
    MOV EDX,EBX
texture_006933cd:
    CALL textureInsertArray
texture_006933d2:
    JMP texture_006932c8
