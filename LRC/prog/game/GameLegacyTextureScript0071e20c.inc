//Native 0071e20c from output/garage_legacy_bparser_virtual_methods; complete source body and original ownership.
script_0071e20c:
    PUSH EDI
script_0071e20d:
    PUSH ESI
script_0071e20e:
    PUSH EBP
script_0071e20f:
    PUSH EBX
script_0071e210:
    SUB ESP,0x14
script_0071e213:
    MOV EBP,ECX
script_0071e215:
    LEA EDX,[EBP + 0x58]
script_0071e218:
    LEA ECX,[EBP + 0x60]
script_0071e21b:
    LEA EAX,[EBP + 0x5c]
script_0071e21e:
    PUSH 0x8
script_0071e220:
    PUSH 0x0
script_0071e222:
    PUSH 0x14
script_0071e224:
    PUSH 0x1
script_0071e226:
    PUSH dword ptr [ESP + 0x38]
script_0071e22a:
    PUSH dword ptr [EBP + 0x64]
script_0071e22d:
    PUSH EAX
script_0071e22e:
    CALL scriptInsertArray
script_0071e233:
    MOV EBX,EAX
script_0071e235:
    TEST EBX,EBX
script_0071e237:
    JL script_0071e3bb
script_0071e23d:
    LEA ESI,[EBX + EBX*0x4]
script_0071e240:
    MOV EDX,dword ptr [EBP + 0x60]
script_0071e243:
    MOV EDI,dword ptr [ESP + 0x2c]
script_0071e247:
    MOV dword ptr [ESP + 0xc],ESI
script_0071e24b:
    MOV EAX,0x1
script_0071e250:
    MOV dword ptr [EDX + ESI*0x4],EDI
script_0071e253:
    MOV EDI,dword ptr [EBP + 0x60]
script_0071e256:
    MOV EDX,0xffffffff
script_0071e25b:
    MOV dword ptr [EDI + ESI*0x4 + 0x4],EDX
script_0071e25f:
    MOV EDI,dword ptr [EBP + 0x60]
script_0071e262:
    MOV dword ptr [EDI + ESI*0x4 + 0x8],EAX
script_0071e266:
    MOV EDI,dword ptr [EBP + 0x60]
script_0071e269:
    MOV dword ptr [EDI + ESI*0x4 + 0xc],EAX
script_0071e26d:
    MOV EDI,dword ptr [EBP + 0x60]
script_0071e270:
    MOV dword ptr [EDI + ESI*0x4 + 0x10],EDX
script_0071e274:
    MOV EDX,dword ptr [ESP + 0x30]
script_0071e278:
    TEST EDX,EDX
script_0071e27a:
    JZ script_0071e365
script_0071e280:
    MOV EDI,dword ptr [ESP + 0x30]
script_0071e284:
    XOR EAX,EAX
script_0071e286:
    MOV DH,byte ptr [EDI]
script_0071e288:
    MOV ECX,EDI
script_0071e28a:
    TEST DH,DH
script_0071e28c:
    JZ script_0071e296
script_0071e28e:
    INC ECX
script_0071e28f:
    INC EAX
script_0071e290:
    MOV DL,byte ptr [ECX]
script_0071e292:
    TEST DL,DL
script_0071e294:
    JNZ script_0071e28e
script_0071e296:
    MOV EDI,EAX
script_0071e298:
    LEA EDX,[EBP + 0x48]
script_0071e29b:
    LEA ESI,[EDI + 0x1]
script_0071e29e:
    MOV dword ptr [ESP],EDX
script_0071e2a1:
    TEST ESI,ESI
script_0071e2a3:
    MOV dword ptr [ESP + 0x8],ESI
script_0071e2a7:
    JLE script_0071e3b6
script_0071e2ad:
    MOV ESI,dword ptr [EBP + 0x4c]
script_0071e2b0:
    LEA ECX,[ESI + EDI*0x1 + 0x1]
script_0071e2b4:
    MOV EDX,dword ptr [EBP + 0x48]
script_0071e2b7:
    CMP ECX,EDX
script_0071e2b9:
    JG script_0071e2df
script_0071e2bb:
    MOV EAX,dword ptr [EBP + 0x50]
script_0071e2be:
    ADD EAX,ESI
script_0071e2c0:
    MOV EDX,dword ptr [ESP + 0x8]
script_0071e2c4:
    PUSH EDX
script_0071e2c5:
    MOV EDX,dword ptr [ESP + 0x34]
script_0071e2c9:
    PUSH EDX
script_0071e2ca:
    PUSH EAX
script_0071e2cb:
    CALL scriptCopyBytes
script_0071e2d0:
    ADD ESP,0xc
script_0071e2d3:
    MOV EDX,dword ptr [EBP + 0x4c]
script_0071e2d6:
    LEA EDI,[EDX + EDI*0x1 + 0x1]
script_0071e2da:
    MOV dword ptr [EBP + 0x4c],EDI
script_0071e2dd:
    JMP script_0071e356
script_0071e2df:
    JLE script_0071e2fd
script_0071e2e1:
    ADD ECX,0xfff
script_0071e2e7:
    MOV EAX,0x80000001
script_0071e2ec:
    IMUL ECX
script_0071e2ee:
    ADD EDX,ECX
script_0071e2f0:
    SAR EDX,0xb
script_0071e2f3:
    SAR ECX,0x1f
script_0071e2f6:
    SUB EDX,ECX
script_0071e2f8:
    MOV ECX,EDX
script_0071e2fa:
    SHL ECX,0xc
script_0071e2fd:
    MOV EAX,dword ptr [EBP + 0x54]
script_0071e300:
    MOV EDX,dword ptr [EAX]
script_0071e302:
    MOV dword ptr [ESP + 0x4],EAX
script_0071e306:
    PUSH ECX
script_0071e307:
    PUSH dword ptr [EBP + 0x50]
script_0071e30a:
    MOV ECX,EAX
script_0071e30c:
    CALL dword ptr [EDX + 0x20]
script_0071e30f:
    MOV dword ptr [ESP + 0x10],EAX
script_0071e313:
    MOV ECX,dword ptr [ESP + 0x4]
script_0071e317:
    MOV ESI,dword ptr [ECX]
script_0071e319:
    MOV EDX,EAX
script_0071e31b:
    PUSH EDX
script_0071e31c:
    CALL dword ptr [ESI + 0x8]
script_0071e31f:
    MOV EDX,dword ptr [ESP + 0x10]
script_0071e323:
    TEST EDX,EDX
script_0071e325:
    JZ script_0071e38b
script_0071e327:
    SHR EAX,0x0
script_0071e32a:
    MOV ESI,dword ptr [EBP + 0x4c]
script_0071e32d:
    MOV EDX,dword ptr [ESP + 0x8]
script_0071e331:
    MOV dword ptr [EBP + 0x48],EAX
script_0071e334:
    MOV EAX,dword ptr [ESP + 0x10]
script_0071e338:
    MOV dword ptr [EBP + 0x50],EAX
script_0071e33b:
    ADD EAX,ESI
script_0071e33d:
    PUSH EDX
script_0071e33e:
    MOV EDX,dword ptr [ESP + 0x34]
script_0071e342:
    PUSH EDX
script_0071e343:
    PUSH EAX
script_0071e344:
    CALL scriptCopyBytes
script_0071e349:
    ADD ESP,0xc
script_0071e34c:
    MOV EDX,dword ptr [EBP + 0x4c]
script_0071e34f:
    LEA EDI,[EDX + EDI*0x1 + 0x1]
script_0071e353:
    MOV dword ptr [EBP + 0x4c],EDI
script_0071e356:
    TEST ESI,ESI
script_0071e358:
    JL script_0071e371
script_0071e35a:
    MOV EDX,dword ptr [EBP + 0x60]
script_0071e35d:
    MOV ECX,dword ptr [ESP + 0xc]
script_0071e361:
    MOV dword ptr [EDX + ECX*0x4 + 0x10],ESI
script_0071e365:
    MOV EAX,EBX
script_0071e367:
    ADD ESP,0x14
script_0071e36a:
    POP EBX
script_0071e36b:
    POP EBP
script_0071e36c:
    POP ESI
script_0071e36d:
    POP EDI
script_0071e36e:
    RET 0xc
script_0071e371:
    MOV EAX,dword ptr [EBP]
script_0071e374:
    MOV ECX,EBP
script_0071e376:
    CALL dword ptr [EAX + 0x88]
script_0071e37c:
    MOV EAX,0xffffffff
script_0071e381:
    ADD ESP,0x14
script_0071e384:
    POP EBX
script_0071e385:
    POP EBP
script_0071e386:
    POP ESI
script_0071e387:
    POP EDI
script_0071e388:
    RET 0xc
script_0071e38b:
    LEA ECX,[EBP + 0x50]
script_0071e38e:
    LEA EDX,[EBP + 0x4c]
script_0071e391:
    PUSH 0x1000
script_0071e396:
    MOV ESI,dword ptr [ESP + 0x34]
script_0071e39a:
    PUSH ESI
script_0071e39b:
    PUSH 0x1
script_0071e39d:
    MOV EDI,dword ptr [ESP + 0x14]
script_0071e3a1:
    PUSH EDI
script_0071e3a2:
    PUSH dword ptr [EBP + 0x4c]
script_0071e3a5:
    PUSH dword ptr [EBP + 0x54]
script_0071e3a8:
    PUSH EDX
script_0071e3a9:
    MOV EDX,dword ptr [ESP + 0x1c]
script_0071e3ad:
    CALL scriptInsertArray
script_0071e3b2:
    MOV ESI,EAX
script_0071e3b4:
    JMP script_0071e356
script_0071e3b6:
    MOV ESI,dword ptr [EBP + 0x4c]
script_0071e3b9:
    JMP script_0071e356
script_0071e3bb:
    MOV EAX,dword ptr [EBP]
script_0071e3be:
    MOV ECX,EBP
script_0071e3c0:
    CALL dword ptr [EAX + 0x88]
script_0071e3c6:
    MOV EAX,0xffffffff
script_0071e3cb:
    ADD ESP,0x14
script_0071e3ce:
    POP EBX
script_0071e3cf:
    POP EBP
script_0071e3d0:
    POP ESI
script_0071e3d1:
    POP EDI
script_0071e3d2:
    RET 0xc
