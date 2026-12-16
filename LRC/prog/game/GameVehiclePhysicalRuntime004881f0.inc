//Complete original004881f0; recovery\native\output\garage_physical_lifecycle_tables\function_004881f0.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004881f0:
    PUSH EBP
physicalRuntime_004881f1:
    MOV EBP,ESP
physicalRuntime_004881f3:
    PUSH -0x1
physicalRuntime_004881f5:
    PUSH offset lrcPhysicalRuntimeHandler004881f0
physicalRuntime_004881fa:
    MOV EAX,FS:[0x0]
physicalRuntime_00488200:
    PUSH EAX
physicalRuntime_00488201:
    MOV dword ptr FS:[0x0],ESP
physicalRuntime_00488208:
    SUB ESP,0x20
physicalRuntime_0048820b:
    MOV dword ptr [EBP + -0x10],ESP
physicalRuntime_0048820e:
    MOV dword ptr [EBP + -0x2c],EDI
physicalRuntime_00488211:
    MOV dword ptr [EBP + -0x28],ESI
physicalRuntime_00488214:
    MOV dword ptr [EBP + -0x24],EBX
physicalRuntime_00488217:
    XOR EBX,EBX
physicalRuntime_00488219:
    MOV dword ptr [EBP + -0x14],ECX
physicalRuntime_0048821c:
    LEA ESI,[ECX + 0x1ec]
physicalRuntime_00488222:
    MOV EAX,dword ptr [ECX + 0x1f0]
physicalRuntime_00488228:
    MOV dword ptr [EBP + -0x18],EAX
physicalRuntime_0048822b:
    TEST EAX,EAX
physicalRuntime_0048822d:
    JLE physicalRuntime_0048826f
physicalRuntime_0048822f:
    LEA EAX,[EBX + EBX*0x1]
physicalRuntime_00488232:
    ADD EAX,EAX
physicalRuntime_00488234:
    SUB EAX,EBX
physicalRuntime_00488236:
    LEA EDX,[EBX + EAX*0x4]
physicalRuntime_00488239:
    LEA ECX,[EBX + EDX*0x4]
physicalRuntime_0048823c:
    ADD ECX,ECX
physicalRuntime_0048823e:
    ADD ECX,ECX
physicalRuntime_00488240:
    ADD ECX,ECX
physicalRuntime_00488242:
    MOV EDI,dword ptr [EBP + -0x14]
physicalRuntime_00488245:
    ADD ECX,dword ptr [EDI + 0x1f4]
physicalRuntime_0048824b:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_0048824e:
    PUSH EAX
physicalRuntime_0048824f:
    CALL Native0046f5f8
physicalRuntime_00488254:
    MOVZX EAX,AL
physicalRuntime_00488257:
    TEST EAX,EAX
physicalRuntime_00488259:
    JNZ physicalRuntime_0048849c
physicalRuntime_0048825f:
    INC EBX
physicalRuntime_00488260:
    MOV EAX,EDI
physicalRuntime_00488262:
    MOV EDX,dword ptr [EAX + 0x1f0]
physicalRuntime_00488268:
    MOV dword ptr [EBP + -0x18],EDX
physicalRuntime_0048826b:
    CMP EBX,EDX
physicalRuntime_0048826d:
    JL physicalRuntime_0048822f
physicalRuntime_0048826f:
    MOV EDX,dword ptr [EBP + -0x18]
physicalRuntime_00488272:
    LEA EDX,[EDX + 0x1]
physicalRuntime_00488275:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00488278:
    MOV EAX,dword ptr [EAX + 0x1ec]
physicalRuntime_0048827e:
    CMP EDX,EAX
physicalRuntime_00488280:
    JG physicalRuntime_00488290
physicalRuntime_00488282:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00488285:
    MOV dword ptr [EAX + 0x1f0],EDX
physicalRuntime_0048828b:
    JMP physicalRuntime_00488313
physicalRuntime_00488290:
    ADD EAX,0x8
physicalRuntime_00488293:
    CMP EDX,EAX
physicalRuntime_00488295:
    MOV EDI,dword ptr [EBP + -0x14]
physicalRuntime_00488298:
    JG physicalRuntime_0048829c
physicalRuntime_0048829a:
    MOV EDX,EAX
physicalRuntime_0048829c:
    MOV EBX,dword ptr [EDI + 0x1f8]
physicalRuntime_004882a2:
    MOV EAX,dword ptr [EDI + 0x1f4]
physicalRuntime_004882a8:
    MOV dword ptr [EBP + -0x20],EAX
physicalRuntime_004882ab:
    LEA EDI,[EDX + EDX*0x1]
physicalRuntime_004882ae:
    ADD EDI,EDI
physicalRuntime_004882b0:
    SUB EDI,EDX
physicalRuntime_004882b2:
    LEA EDI,[EDX + EDI*0x4]
physicalRuntime_004882b5:
    LEA EDX,[EDX + EDI*0x4]
physicalRuntime_004882b8:
    ADD EDX,EDX
physicalRuntime_004882ba:
    ADD EDX,EDX
physicalRuntime_004882bc:
    ADD EDX,EDX
physicalRuntime_004882be:
    MOV EDI,dword ptr [EBX]
physicalRuntime_004882c0:
    MOV ECX,EBX
physicalRuntime_004882c2:
    PUSH EDX
physicalRuntime_004882c3:
    PUSH EAX
physicalRuntime_004882c4:
    CALL dword ptr [EDI + 0x1c]
physicalRuntime_004882c7:
    MOV dword ptr [EBP + -0x1c],EAX
physicalRuntime_004882ca:
    MOV EDX,dword ptr [EBX]
physicalRuntime_004882cc:
    MOV EAX,dword ptr [EBP + -0x20]
physicalRuntime_004882cf:
    MOV ECX,EBX
physicalRuntime_004882d1:
    PUSH EAX
physicalRuntime_004882d2:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_004882d5:
    MOV EDX,EAX
physicalRuntime_004882d7:
    MOV ECX,dword ptr [EBP + -0x1c]
physicalRuntime_004882da:
    MOVZX ECX,CL
physicalRuntime_004882dd:
    TEST ECX,ECX
physicalRuntime_004882df:
    JZ physicalRuntime_0048845e
physicalRuntime_004882e5:
    MOV ESI,dword ptr [EBP + -0x14]
physicalRuntime_004882e8:
    MOV EBX,dword ptr [ESI + 0x1f0]
physicalRuntime_004882ee:
    SHR EDX,0x3
physicalRuntime_004882f1:
    MOV dword ptr [EBP + -0x18],EBX
physicalRuntime_004882f4:
    MOV EAX,0x26a439f7
physicalRuntime_004882f9:
    MUL EDX
physicalRuntime_004882fb:
    SHR EDX,0x3
physicalRuntime_004882fe:
    MOV dword ptr [ESI + 0x1ec],EDX
physicalRuntime_00488304:
    MOV dword ptr [ESI + 0x1f4],ECX
physicalRuntime_0048830a:
    LEA ECX,[EBX + 0x1]
physicalRuntime_0048830d:
    MOV dword ptr [ESI + 0x1f0],ECX
physicalRuntime_00488313:
    MOV EAX,dword ptr [EBP + -0x18]
physicalRuntime_00488316:
    LEA EDX,[EAX + 0x1]
physicalRuntime_00488319:
    CMP EAX,EDX
physicalRuntime_0048831b:
    MOV dword ptr [EBP + -0x20],EAX
physicalRuntime_0048831e:
    MOV dword ptr [EBP + -0x1c],EDX
physicalRuntime_00488321:
    JGE physicalRuntime_00488365
physicalRuntime_00488323:
    MOV EDX,dword ptr [EBP + -0x20]
physicalRuntime_00488326:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_00488329:
    ADD EAX,EAX
physicalRuntime_0048832b:
    SUB EAX,EDX
physicalRuntime_0048832d:
    LEA ECX,[EDX + EAX*0x4]
physicalRuntime_00488330:
    LEA ECX,[EDX + ECX*0x4]
physicalRuntime_00488333:
    ADD ECX,ECX
physicalRuntime_00488335:
    ADD ECX,ECX
physicalRuntime_00488337:
    ADD ECX,ECX
physicalRuntime_00488339:
    MOV EBX,dword ptr [EBP + -0x14]
physicalRuntime_0048833c:
    ADD ECX,dword ptr [EBX + 0x1f4]
physicalRuntime_00488342:
    JZ physicalRuntime_00488357
physicalRuntime_00488344:
    MOV dword ptr [EBP + -0x4],0x4
physicalRuntime_0048834b:
    CALL physicalRuntimeDependency0046eeec
physicalRuntime_00488350:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_00488357:
    MOV EAX,dword ptr [EBP + -0x20]
physicalRuntime_0048835a:
    INC EAX
physicalRuntime_0048835b:
    MOV EDX,dword ptr [EBP + -0x1c]
physicalRuntime_0048835e:
    MOV dword ptr [EBP + -0x20],EAX
physicalRuntime_00488361:
    CMP EAX,EDX
physicalRuntime_00488363:
    JL physicalRuntime_00488323
physicalRuntime_00488365:
    MOV EAX,dword ptr [EBP + -0x18]
physicalRuntime_00488368:
    TEST EAX,EAX
physicalRuntime_0048836a:
    JL physicalRuntime_00488429
physicalRuntime_00488370:
    MOV EAX,dword ptr [EBP + -0x18]
physicalRuntime_00488373:
    LEA EBX,[EAX + EAX*0x1]
physicalRuntime_00488376:
    ADD EBX,EBX
physicalRuntime_00488378:
    SUB EBX,EAX
physicalRuntime_0048837a:
    LEA EDX,[EAX + EBX*0x4]
physicalRuntime_0048837d:
    LEA EBX,[EAX + EDX*0x4]
physicalRuntime_00488380:
    LEA ECX,[EBX + EBX*0x1]
physicalRuntime_00488383:
    ADD ECX,ECX
physicalRuntime_00488385:
    ADD ECX,ECX
physicalRuntime_00488387:
    MOV EDI,dword ptr [EBP + -0x14]
physicalRuntime_0048838a:
    MOV ESI,dword ptr [EDI + 0x1f4]
physicalRuntime_00488390:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_00488393:
    MOV dword ptr [ESI + EBX*0x8 + 0x70],EDI
physicalRuntime_00488397:
    ADD ECX,dword ptr [EDI + 0x1f4]
physicalRuntime_0048839d:
    PUSH EAX
physicalRuntime_0048839e:
    CALL Native0046f10c
physicalRuntime_004883a3:
    MOV ECX,EDI
physicalRuntime_004883a5:
    LEA EAX,[ECX + 0x108]
physicalRuntime_004883ab:
    MOV EDX,dword ptr [ECX + 0x1f4]
physicalRuntime_004883b1:
    MOV dword ptr [EDX + EBX*0x8 + 0x198],EAX
physicalRuntime_004883b8:
    MOV ESI,dword ptr [ECX + 0x1f4]
physicalRuntime_004883be:
    MOV dword ptr [ESI + EBX*0x8 + 0x160],0x0
physicalRuntime_004883c9:
    MOV EBX,dword ptr [EBP + 0x8]
physicalRuntime_004883cc:
    MOV EAX,dword ptr [EBX + 0x88]
physicalRuntime_004883d2:
    TEST EAX,EAX
physicalRuntime_004883d4:
    JZ physicalRuntime_0048840d
physicalRuntime_004883d6:
    PUSH offset physicalRuntimeText009bc694
physicalRuntime_004883db:
    PUSH EAX
physicalRuntime_004883dc:
    CALL physicalRuntimeDependency007ce5cd
physicalRuntime_004883e1:
    ADD ESP,0x8
physicalRuntime_004883e4:
    TEST EAX,EAX
physicalRuntime_004883e6:
    JZ physicalRuntime_00488402
physicalRuntime_004883e8:
    PUSH offset physicalRuntimeText009c7f14
physicalRuntime_004883ed:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_004883f0:
    PUSH dword ptr [EAX + 0x88]
physicalRuntime_004883f6:
    CALL physicalRuntimeDependency007ce5cd
physicalRuntime_004883fb:
    ADD ESP,0x8
physicalRuntime_004883fe:
    TEST EAX,EAX
physicalRuntime_00488400:
    JNZ physicalRuntime_0048840d
physicalRuntime_00488402:
    MOV EAX,dword ptr [EBP + -0x18]
physicalRuntime_00488405:
    MOV EDX,EDI
physicalRuntime_00488407:
    MOV dword ptr [EDX + 0x22c],EAX
physicalRuntime_0048840d:
    MOV EAX,dword ptr [EBP + -0x18]
physicalRuntime_00488410:
    MOV EDI,dword ptr [EBP + -0x2c]
physicalRuntime_00488413:
    MOV ESI,dword ptr [EBP + -0x28]
physicalRuntime_00488416:
    MOV EBX,dword ptr [EBP + -0x24]
physicalRuntime_00488419:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_0048841c:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_00488423:
    MOV ESP,EBP
physicalRuntime_00488425:
    POP EBP
physicalRuntime_00488426:
    RET 0x4
physicalRuntime_00488429:
    MOV ECX,offset physicalRuntimeText009c7e20
physicalRuntime_0048842e:
    MOV EDX,0x232
physicalRuntime_00488433:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00488438:
    PUSH offset physicalRuntimeText009c7f0c
physicalRuntime_0048843d:
    PUSH offset physicalRuntimeText009c7ef4
physicalRuntime_00488442:
    PUSH 0x232
physicalRuntime_00488447:
    PUSH offset physicalRuntimeText009c7e20
physicalRuntime_0048844c:
    PUSH offset physicalRuntimeText009bdd44
physicalRuntime_00488451:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00488456:
    ADD ESP,0x14
physicalRuntime_00488459:
    JMP physicalRuntime_00488370
physicalRuntime_0048845e:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00488461:
    LEA ECX,[EAX + 0x1f4]
physicalRuntime_00488467:
    LEA EBX,[EAX + 0x1f0]
physicalRuntime_0048846d:
    PUSH 0x8
physicalRuntime_0048846f:
    MOV EDX,ESI
physicalRuntime_00488471:
    PUSH 0x0
physicalRuntime_00488473:
    PUSH 0x1a8
physicalRuntime_00488478:
    PUSH 0x1
physicalRuntime_0048847a:
    PUSH dword ptr [EAX + 0x1f0]
physicalRuntime_00488480:
    PUSH dword ptr [EAX + 0x1f8]
physicalRuntime_00488486:
    PUSH EBX
physicalRuntime_00488487:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_0048848c:
    MOV dword ptr [EBP + -0x18],EAX
physicalRuntime_0048848f:
    TEST EAX,EAX
physicalRuntime_00488491:
    JL physicalRuntime_00488365
physicalRuntime_00488497:
    JMP physicalRuntime_00488313
physicalRuntime_0048849c:
    MOV EAX,EBX
physicalRuntime_0048849e:
    MOV EDI,dword ptr [EBP + -0x2c]
physicalRuntime_004884a1:
    MOV ESI,dword ptr [EBP + -0x28]
physicalRuntime_004884a4:
    MOV EBX,dword ptr [EBP + -0x24]
physicalRuntime_004884a7:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_004884aa:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_004884b1:
    MOV ESP,EBP
physicalRuntime_004884b3:
    POP EBP
physicalRuntime_004884b4:
    RET 0x4
