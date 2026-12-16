//Complete original00470264; recovery\native\output\garage_physical_runtime_tails\function_00470264.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00470264:
    PUSH EDI
physicalRuntime_00470265:
    PUSH ESI
physicalRuntime_00470266:
    PUSH EBX
physicalRuntime_00470267:
    SUB ESP,0x34
physicalRuntime_0047026a:
    MOVZX EAX,byte ptr [ECX + 0x1a0]
physicalRuntime_00470271:
    TEST EAX,EAX
physicalRuntime_00470273:
    JNZ physicalRuntime_0047044d
physicalRuntime_00470279:
    FLD dword ptr [physicalRuntimeConstant008fa960]
physicalRuntime_0047027f:
    MOV EAX,dword ptr [ECX + 0x198]
physicalRuntime_00470285:
    MOV EAX,dword ptr [EAX]
physicalRuntime_00470287:
    XOR EDI,EDI
physicalRuntime_00470289:
    MOV EDX,dword ptr [ECX + 0x8c]
physicalRuntime_0047028f:
    TEST EDX,EDX
physicalRuntime_00470291:
    JLE physicalRuntime_0047042d
physicalRuntime_00470297:
    LEA EBX,[EDI + EDI*0x1]
physicalRuntime_0047029a:
    ADD EBX,EBX
physicalRuntime_0047029c:
    LEA ESI,[EBX + EBX*0x1]
physicalRuntime_0047029f:
    ADD ESI,EBX
physicalRuntime_004702a1:
    LEA EBX,[EDI + EDI*0x4]
physicalRuntime_004702a4:
    ADD EBX,EBX
physicalRuntime_004702a6:
    ADD EBX,EBX
physicalRuntime_004702a8:
    SUB EBX,EDI
physicalRuntime_004702aa:
    ADD EBX,EBX
physicalRuntime_004702ac:
    ADD EBX,EBX
physicalRuntime_004702ae:
    ADD EBX,EBX
physicalRuntime_004702b0:
    MOV dword ptr [ESP + 0x2c],EAX
physicalRuntime_004702b4:
    MOV dword ptr [ESP + 0x30],ECX
physicalRuntime_004702b8:
    MOV dword ptr [ESP + 0x24],EBP
physicalRuntime_004702bc:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_004702c0:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_004702c4:
    MOV EAX,dword ptr [EAX + 0xa0]
physicalRuntime_004702ca:
    MOVZX ECX,byte ptr [ESI + EAX*0x1 + 0x4]
physicalRuntime_004702cf:
    MOV EBP,dword ptr [ESP + 0x2c]
physicalRuntime_004702d3:
    TEST EBP,ECX
physicalRuntime_004702d5:
    JZ physicalRuntime_00470413
physicalRuntime_004702db:
    MOV ECX,dword ptr [ESI + EAX*0x1]
physicalRuntime_004702de:
    CALL physicalRuntimeDependency006b7c8c
physicalRuntime_004702e3:
    MOVZX EAX,byte ptr [EAX + 0x2a]
physicalRuntime_004702e7:
    TEST EAX,EAX
physicalRuntime_004702e9:
    JNZ physicalRuntime_004702fa
physicalRuntime_004702eb:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_004702ef:
    MOV EDX,dword ptr [EAX + 0x8c]
physicalRuntime_004702f5:
    JMP physicalRuntime_00470413
physicalRuntime_004702fa:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_004702fe:
    MOV EDX,dword ptr [EAX + 0xa0]
physicalRuntime_00470304:
    MOV ECX,dword ptr [ESI + EDX*0x1]
physicalRuntime_00470307:
    CALL physicalRuntimeDependency006b7c8c
physicalRuntime_0047030c:
    MOVZX EAX,byte ptr [EAX + 0x32]
physicalRuntime_00470310:
    TEST EAX,EAX
physicalRuntime_00470312:
    JZ physicalRuntime_00470323
physicalRuntime_00470314:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_00470318:
    MOV EDX,dword ptr [EAX + 0x8c]
physicalRuntime_0047031e:
    JMP physicalRuntime_00470413
physicalRuntime_00470323:
    MOV ECX,EBX
physicalRuntime_00470325:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_00470329:
    ADD ECX,dword ptr [EAX + 0x90]
physicalRuntime_0047032f:
    LEA EAX,[ESP + 0x18]
physicalRuntime_00470333:
    PUSH dword ptr [ESP + 0x54]
physicalRuntime_00470337:
    MOV EBP,dword ptr [ESP + 0x54]
physicalRuntime_0047033b:
    PUSH dword ptr [EBP + 0x234]
physicalRuntime_00470341:
    PUSH EAX
physicalRuntime_00470342:
    LEA EAX,[ESP + 0x18]
physicalRuntime_00470346:
    PUSH EAX
physicalRuntime_00470347:
    LEA EDX,[ESP + 0x10]
physicalRuntime_0047034b:
    CALL Native00467b4c
physicalRuntime_00470350:
    FCOM dword ptr [physicalRuntimeConstant008fa964]
physicalRuntime_00470356:
    FNSTSW AX
physicalRuntime_00470358:
    SAHF
physicalRuntime_00470359:
    JNC physicalRuntime_00470407
physicalRuntime_0047035f:
    FCOM dword ptr [ESP + 0x28]
physicalRuntime_00470363:
    FNSTSW AX
physicalRuntime_00470365:
    SAHF
physicalRuntime_00470366:
    JC physicalRuntime_00470379
physicalRuntime_00470368:
    FSTP ST(0)
physicalRuntime_0047036a:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_0047036e:
    MOV EDX,dword ptr [EAX + 0x8c]
physicalRuntime_00470374:
    JMP physicalRuntime_00470413
physicalRuntime_00470379:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_0047037d:
    MOV EDX,dword ptr [ESP]
physicalRuntime_00470380:
    MOV ECX,dword ptr [ESP + 0x44]
physicalRuntime_00470384:
    MOV dword ptr [ECX],EDX
physicalRuntime_00470386:
    MOV EBP,dword ptr [ESP + 0x4]
physicalRuntime_0047038a:
    MOV EAX,dword ptr [ESP + 0x44]
physicalRuntime_0047038e:
    MOV dword ptr [EAX + 0x4],EBP
physicalRuntime_00470391:
    MOV EAX,dword ptr [ESP + 0x8]
physicalRuntime_00470395:
    MOV EDX,dword ptr [ESP + 0x44]
physicalRuntime_00470399:
    MOV dword ptr [EDX + 0x8],EAX
physicalRuntime_0047039c:
    MOV EAX,dword ptr [ESP + 0xc]
physicalRuntime_004703a0:
    MOV EDX,dword ptr [ESP + 0x48]
physicalRuntime_004703a4:
    MOV dword ptr [EDX],EAX
physicalRuntime_004703a6:
    MOV EAX,dword ptr [ESP + 0x10]
physicalRuntime_004703aa:
    MOV EDX,dword ptr [ESP + 0x48]
physicalRuntime_004703ae:
    MOV dword ptr [EDX + 0x4],EAX
physicalRuntime_004703b1:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_004703b5:
    MOV EDX,dword ptr [ESP + 0x48]
physicalRuntime_004703b9:
    MOV dword ptr [EDX + 0x8],EAX
physicalRuntime_004703bc:
    MOV EAX,dword ptr [ESP + 0x18]
physicalRuntime_004703c0:
    MOV EDX,dword ptr [ESP + 0x4c]
physicalRuntime_004703c4:
    MOV dword ptr [EDX],EAX
physicalRuntime_004703c6:
    MOV EAX,dword ptr [ESP + 0x1c]
physicalRuntime_004703ca:
    MOV EDX,dword ptr [ESP + 0x4c]
physicalRuntime_004703ce:
    MOV dword ptr [EDX + 0x4],EAX
physicalRuntime_004703d1:
    MOV EAX,dword ptr [ESP + 0x20]
physicalRuntime_004703d5:
    MOV EDX,dword ptr [ESP + 0x4c]
physicalRuntime_004703d9:
    MOV dword ptr [EDX + 0x8],EAX
physicalRuntime_004703dc:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_004703e0:
    MOV EDX,dword ptr [EAX + 0xa0]
physicalRuntime_004703e6:
    MOV EDX,dword ptr [ESI + EDX*0x1]
physicalRuntime_004703e9:
    MOV ECX,dword ptr [ESP + 0x58]
physicalRuntime_004703ed:
    MOV dword ptr [ECX],EDX
physicalRuntime_004703ef:
    MOV EDX,dword ptr [EAX + 0xa0]
physicalRuntime_004703f5:
    MOV EDX,dword ptr [ESI + EDX*0x1 + 0x8]
physicalRuntime_004703f9:
    MOV ECX,dword ptr [ESP + 0x5c]
physicalRuntime_004703fd:
    MOV dword ptr [ECX],EDX
physicalRuntime_004703ff:
    MOV EDX,dword ptr [EAX + 0x8c]
physicalRuntime_00470405:
    JMP physicalRuntime_00470413
physicalRuntime_00470407:
    FSTP ST(0)
physicalRuntime_00470409:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_0047040d:
    MOV EDX,dword ptr [EAX + 0x8c]
physicalRuntime_00470413:
    ADD ESI,0xc
physicalRuntime_00470416:
    ADD EBX,0x98
physicalRuntime_0047041c:
    INC EDI
physicalRuntime_0047041d:
    CMP EDI,EDX
physicalRuntime_0047041f:
    JL physicalRuntime_004702c0
physicalRuntime_00470425:
    MOV EBP,dword ptr [ESP + 0x24]
physicalRuntime_00470429:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0047042d:
    XOR EDX,EDX
physicalRuntime_0047042f:
    FCOMP dword ptr [physicalRuntimeConstant008fa964]
physicalRuntime_00470435:
    FNSTSW AX
physicalRuntime_00470437:
    SAHF
physicalRuntime_00470438:
    MOV EAX,0x1
physicalRuntime_0047043d:
    JC physicalRuntime_00470441
physicalRuntime_0047043f:
    MOV EAX,EDX
physicalRuntime_00470441:
    MOVZX EAX,AL
physicalRuntime_00470444:
    ADD ESP,0x34
physicalRuntime_00470447:
    POP EBX
physicalRuntime_00470448:
    POP ESI
physicalRuntime_00470449:
    POP EDI
physicalRuntime_0047044a:
    RET 0x1c
physicalRuntime_0047044d:
    XOR EAX,EAX
physicalRuntime_0047044f:
    ADD ESP,0x34
physicalRuntime_00470452:
    POP EBX
physicalRuntime_00470453:
    POP ESI
physicalRuntime_00470454:
    POP EDI
physicalRuntime_00470455:
    RET 0x1c
