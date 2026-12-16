//Read-only literals and the seven original cube image names.
static const char captureText009f9b04[]={112,111,115,120,0};
static const char captureText009f9b0c[]={110,101,103,120,0};
static const char captureText009f9b14[]={112,111,115,121,0};
static const char captureText009f9b1c[]={110,101,103,121,0};
static const char captureText009f9b24[]={112,111,115,122,0};
static const char captureText009f9b2c[]={110,101,103,122,0};
static const char captureText009cb68c[]={97,108,108,0};
static const char captureText009f9ab0[]={115,104,111,116,37,48,52,100,46,116,103,97,0};
static const char captureText009f9aa0[]={115,104,111,116,37,48,52,100,46,106,112,103,0};
static const char captureText009f9adc[]={102,97,115,116,32,0};
static const char captureText009bc520[]={0};
static const char captureText009f9ac0[]={10,83,99,114,101,101,110,32,115,104,111,116,32,34,37,115,34,32,37,115,115,97,118,101,100,0};
static const char captureText009f9ae4[]={10,99,97,112,116,117,114,101,95,115,99,114,101,101,110,40,41,32,102,97,105,108,101,100,58,10,37,115,0};
static const char captureText009f9a58[]={46,46,47,46,46,92,112,114,111,103,47,101,110,103,105,110,101,47,99,111,114,101,92,99,111,114,101,46,99,112,112,0};
static const char captureText009be0b8[]={68,114,105,118,101,114,51,100,32,101,114,114,111,114,58,10,37,115,0};
static const char captureText009f9b34[]={99,117,98,37,48,52,100,95,37,115,46,116,103,97,0};
static const char captureText009f9b44[]={99,117,98,37,48,52,100,0};
static const char captureText009bd808[]={118,105,100,101,111,0};
static const char captureText0092d7e0[]={115,101,116,116,105,110,103,115,46,105,110,105,0};
static const char captureText009f9b4c[]={99,117,98,101,115,104,111,116,95,115,105,122,101,0};
static const char captureText009f9b5c[]={37,115,95,37,115,46,116,103,97,0};
static const char captureText009f9b68[]={10,99,117,98,101,115,104,111,116,32,37,115,33,0};
static const char* const captureFaceNames[]={captureText009f9b04,captureText009f9b0c,captureText009f9b14,captureText009f9b1c,captureText009f9b24,captureText009f9b2c,captureText009cb68c};
static const std::uint32_t captureConstant009041ac=0x3f800000u;
static const std::uint32_t captureConstant009041b0=0x00000000u;
static const std::uint32_t captureConstant009041b4=0xbf800000u;
__declspec(naked) void captureNative0068f204() {
    __asm {
capture_0068f204_0068f204:
    PUSH EBP
capture_0068f204_0068f205:
    MOV EBP,ESP
capture_0068f204_0068f207:
    PUSH -01h
capture_0068f204_0068f209:
    PUSH offset lrcFrameCaptureHandler0068f204
capture_0068f204_0068f20e:
    MOV EAX,FS:[00h]
capture_0068f204_0068f214:
    PUSH EAX
capture_0068f204_0068f215:
    MOV dword ptr FS:[00h],ESP
capture_0068f204_0068f21c:
    SUB ESP,0e0h
capture_0068f204_0068f222:
    MOV dword ptr [EBP + -010h],ESP
capture_0068f204_0068f225:
    MOV dword ptr [EBP + -028h],EDI
capture_0068f204_0068f228:
    MOV dword ptr [EBP + -024h],ESI
capture_0068f204_0068f22b:
    MOV dword ptr [EBP + -020h],EBX
capture_0068f204_0068f22e:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f204_0068f234:
    MOV EAX,dword ptr [ECX]
capture_0068f204_0068f236:
    CALL dword ptr [EAX + 0e4h]
capture_0068f204_0068f23c:
    XOR EDX,EDX
capture_0068f204_0068f23e:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f204_0068f244:
    LEA EDI,[EBP + 0ffffff6ch]
capture_0068f204_0068f24a:
    MOV dword ptr [EBP + -014h],EDX
capture_0068f204_0068f24d:
    LEA EDX,[EBP + 0ffffff68h]
capture_0068f204_0068f253:
    LEA ESI,[EBP + 0ffffff70h]
capture_0068f204_0068f259:
    MOV dword ptr [EBP + 0ffffff74h],0ffffffffh
capture_0068f204_0068f263:
    MOV EAX,dword ptr [ECX]
capture_0068f204_0068f265:
    LEA EBX,[EBP + 0ffffff74h]
capture_0068f204_0068f26b:
    PUSH EBX
capture_0068f204_0068f26c:
    PUSH ESI
capture_0068f204_0068f26d:
    PUSH EDI
capture_0068f204_0068f26e:
    PUSH EDX
capture_0068f204_0068f26f:
    CALL dword ptr [EAX + 0f0h]
capture_0068f204_0068f275:
    MOV dword ptr [EBP + -018h],EAX
capture_0068f204_0068f278:
    TEST EAX,EAX
capture_0068f204_0068f27a:
    JZ capture_0068f204_0068f29d
capture_0068f204_0068f27c:
    CMP dword ptr [EBP + 0ffffff74h],00h
capture_0068f204_0068f283:
    JNZ capture_0068f204_0068f28f
capture_0068f204_0068f285:
    MOV EAX,01h
capture_0068f204_0068f28a:
    MOV dword ptr [EBP + -014h],EAX
capture_0068f204_0068f28d:
    JMP capture_0068f204_0068f29d
capture_0068f204_0068f28f:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f204_0068f295:
    MOV EAX,dword ptr [ECX]
capture_0068f204_0068f297:
    CALL dword ptr [EAX + 0f4h]
capture_0068f204_0068f29d:
    MOV EAX,dword ptr [EBP + -014h]
capture_0068f204_0068f2a0:
    TEST EAX,EAX
capture_0068f204_0068f2a2:
    JNZ capture_0068f204_0068f2fa
capture_0068f204_0068f2a4:
    CALL CheckGameVideoDevice
capture_0068f204_0068f2a9:
    PUSH EAX
    MOV EAX,dword ptr [capturePresentedCell]
    CMP dword ptr [EAX + 0],00h
    POP EAX
capture_0068f204_0068f2b0:
    JNZ capture_0068f204_0068f2d4
capture_0068f204_0068f2b2:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f204_0068f2b8:
    MOV EAX,dword ptr [ECX]
capture_0068f204_0068f2ba:
    PUSH 01h
capture_0068f204_0068f2bc:
    CALL dword ptr [EAX + 0134h]
capture_0068f204_0068f2c2:
    TEST EAX,EAX
capture_0068f204_0068f2c4:
    JZ capture_0068f204_0068f923
capture_0068f204_0068f2ca:
    PUSH EAX
    MOV EAX,dword ptr [capturePresentedCell]
    MOV dword ptr [EAX + 0],01h
    POP EAX
capture_0068f204_0068f2d4:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f204_0068f2da:
    MOV ESI,dword ptr [ECX]
capture_0068f204_0068f2dc:
    LEA EBX,[EBP + 0ffffff68h]
capture_0068f204_0068f2e2:
    LEA EDX,[EBP + 0ffffff6ch]
capture_0068f204_0068f2e8:
    LEA EAX,[EBP + 0ffffff70h]
capture_0068f204_0068f2ee:
    PUSH EAX
capture_0068f204_0068f2ef:
    PUSH EDX
capture_0068f204_0068f2f0:
    PUSH EBX
capture_0068f204_0068f2f1:
    CALL dword ptr [ESI + 0f8h]
capture_0068f204_0068f2f7:
    MOV dword ptr [EBP + -018h],EAX
capture_0068f204_0068f2fa:
    MOV EAX,dword ptr [EBP + -018h]
capture_0068f204_0068f2fd:
    TEST EAX,EAX
capture_0068f204_0068f2ff:
    JZ capture_0068f204_0068f90b
capture_0068f204_0068f305:
    PUSH EAX
    MOV EAX,dword ptr [captureShotCounterCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f204_0068f30b:
    XOR EDX,EDX
capture_0068f204_0068f30d:
    LEA EAX,[EBP + -05ch]
capture_0068f204_0068f310:
    MOV dword ptr [EBP + -030h],EDX
capture_0068f204_0068f313:
    MOV dword ptr [EBP + -04ch],EAX
capture_0068f204_0068f316:
    MOV dword ptr [EBP + -048h],0100h
capture_0068f204_0068f31d:
    MOV dword ptr [EBP + -044h],offset captureText009f9ab0
capture_0068f204_0068f324:
    MOV dword ptr [EBP + -040h],ECX
capture_0068f204_0068f327:
    MOV ECX,dword ptr [stringAllocator]
capture_0068f204_0068f32d:
    MOV dword ptr [EBP + -054h],EDX
capture_0068f204_0068f330:
    MOV dword ptr [EBP + -058h],EDX
capture_0068f204_0068f333:
    MOV dword ptr [EBP + -05ch],EDX
capture_0068f204_0068f336:
    MOV dword ptr [EBP + -050h],ECX
capture_0068f204_0068f339:
    MOV dword ptr [EBP + -02ch],01h
capture_0068f204_0068f340:
    MOV dword ptr [EBP + -04h],00h
capture_0068f204_0068f347:
    MOV EDI,dword ptr [EBP + -04ch]
capture_0068f204_0068f34a:
    CMP dword ptr [EDI],00h
capture_0068f204_0068f34d:
    JLE capture_0068f204_0068f358
capture_0068f204_0068f34f:
    MOV dword ptr [EDI + 04h],01h
capture_0068f204_0068f356:
    JMP capture_0068f204_0068f388
capture_0068f204_0068f358:
    MOV ESI,dword ptr [EDI + 0ch]
capture_0068f204_0068f35b:
    MOV EAX,dword ptr [ESI]
capture_0068f204_0068f35d:
    MOV ECX,ESI
capture_0068f204_0068f35f:
    PUSH 01h
capture_0068f204_0068f361:
    PUSH dword ptr [EDI + 08h]
capture_0068f204_0068f364:
    CALL dword ptr [EAX + 020h]
capture_0068f204_0068f367:
    MOV EBX,EAX
capture_0068f204_0068f369:
    MOV EDX,dword ptr [ESI]
capture_0068f204_0068f36b:
    MOV ECX,ESI
capture_0068f204_0068f36d:
    PUSH EBX
capture_0068f204_0068f36e:
    CALL dword ptr [EDX + 08h]
capture_0068f204_0068f371:
    TEST EBX,EBX
capture_0068f204_0068f373:
    JZ capture_0068f204_0068f8ff
capture_0068f204_0068f379:
    MOV dword ptr [EDI + 04h],01h
capture_0068f204_0068f380:
    SHR EAX,00h
capture_0068f204_0068f383:
    MOV dword ptr [EDI],EAX
capture_0068f204_0068f385:
    MOV dword ptr [EDI + 08h],EBX
capture_0068f204_0068f388:
    MOV EAX,dword ptr [EBP + -04ch]
capture_0068f204_0068f38b:
    MOV EDX,dword ptr [EAX + 08h]
capture_0068f204_0068f38e:
    LEA EBX,[EBP + -040h]
capture_0068f204_0068f391:
    MOV byte ptr [EDX],00h
capture_0068f204_0068f394:
    MOV ECX,dword ptr [EBP + -04ch]
capture_0068f204_0068f397:
    PUSH EBX
capture_0068f204_0068f398:
    PUSH dword ptr [EBP + -044h]
capture_0068f204_0068f39b:
    PUSH dword ptr [EBP + -048h]
capture_0068f204_0068f39e:
    CALL captureFormat
capture_0068f204_0068f3a3:
    MOV dword ptr [EBP + -04h],01h
capture_0068f204_0068f3aa:
    MOV ECX,dword ptr [EBP + -054h]
capture_0068f204_0068f3ad:
    TEST ECX,ECX
capture_0068f204_0068f3af:
    JZ capture_0068f204_0068f8f5
capture_0068f204_0068f3b5:
    CMP dword ptr [EBP + -058h],00h
capture_0068f204_0068f3b9:
    JLE capture_0068f204_0068f8f5
capture_0068f204_0068f3bf:
    MOV EDX,010h
capture_0068f204_0068f3c4:
    CALL captureExists
capture_0068f204_0068f3c9:
    MOV dword ptr [EBP + -03ch],00h
capture_0068f204_0068f3d0:
    MOV dword ptr [EBP + -04h],02h
capture_0068f204_0068f3d7:
    TEST EAX,EAX
capture_0068f204_0068f3d9:
    JZ capture_0068f204_0068f3e8
capture_0068f204_0068f3db:
    MOV EAX,01h
capture_0068f204_0068f3e0:
    MOV dword ptr [EBP + -01ch],EAX
capture_0068f204_0068f3e3:
    JMP capture_0068f204_0068f4d3
capture_0068f204_0068f3e8:
    LEA EAX,[EBP + 0ffffff78h]
capture_0068f204_0068f3ee:
    PUSH EAX
    MOV EAX,dword ptr [captureShotCounterCell]
    MOV EDX,dword ptr [EAX + 0]
    POP EAX
capture_0068f204_0068f3f4:
    MOV ESI,dword ptr [stringAllocator]
capture_0068f204_0068f3fa:
    MOV dword ptr [EBP + -074h],EAX
capture_0068f204_0068f3fd:
    XOR ECX,ECX
capture_0068f204_0068f3ff:
    MOV dword ptr [EBP + -070h],0100h
capture_0068f204_0068f406:
    MOV dword ptr [EBP + -06ch],offset captureText009f9aa0
capture_0068f204_0068f40d:
    MOV dword ptr [EBP + -068h],EDX
capture_0068f204_0068f410:
    MOV dword ptr [EBP + -080h],ECX
capture_0068f204_0068f413:
    MOV dword ptr [EBP + 0ffffff7ch],ECX
capture_0068f204_0068f419:
    MOV dword ptr [EBP + 0ffffff78h],ECX
capture_0068f204_0068f41f:
    MOV dword ptr [EBP + -07ch],ESI
capture_0068f204_0068f422:
    MOV dword ptr [EBP + -060h],01h
capture_0068f204_0068f429:
    MOV dword ptr [EBP + -04h],03h
capture_0068f204_0068f430:
    MOV EDI,dword ptr [EBP + -074h]
capture_0068f204_0068f433:
    CMP dword ptr [EDI],00h
capture_0068f204_0068f436:
    JLE capture_0068f204_0068f441
capture_0068f204_0068f438:
    MOV dword ptr [EDI + 04h],01h
capture_0068f204_0068f43f:
    JMP capture_0068f204_0068f471
capture_0068f204_0068f441:
    MOV ESI,dword ptr [EDI + 0ch]
capture_0068f204_0068f444:
    MOV EAX,dword ptr [ESI]
capture_0068f204_0068f446:
    MOV ECX,ESI
capture_0068f204_0068f448:
    PUSH 01h
capture_0068f204_0068f44a:
    PUSH dword ptr [EDI + 08h]
capture_0068f204_0068f44d:
    CALL dword ptr [EAX + 020h]
capture_0068f204_0068f450:
    MOV EBX,EAX
capture_0068f204_0068f452:
    MOV EDX,dword ptr [ESI]
capture_0068f204_0068f454:
    MOV ECX,ESI
capture_0068f204_0068f456:
    PUSH EBX
capture_0068f204_0068f457:
    CALL dword ptr [EDX + 08h]
capture_0068f204_0068f45a:
    TEST EBX,EBX
capture_0068f204_0068f45c:
    JZ capture_0068f204_0068f8e9
capture_0068f204_0068f462:
    MOV dword ptr [EDI + 04h],01h
capture_0068f204_0068f469:
    SHR EAX,00h
capture_0068f204_0068f46c:
    MOV dword ptr [EDI],EAX
capture_0068f204_0068f46e:
    MOV dword ptr [EDI + 08h],EBX
capture_0068f204_0068f471:
    MOV EAX,dword ptr [EBP + -074h]
capture_0068f204_0068f474:
    MOV EDX,dword ptr [EAX + 08h]
capture_0068f204_0068f477:
    LEA EBX,[EBP + -068h]
capture_0068f204_0068f47a:
    MOV byte ptr [EDX],00h
capture_0068f204_0068f47d:
    MOV ECX,dword ptr [EBP + -074h]
capture_0068f204_0068f480:
    PUSH EBX
capture_0068f204_0068f481:
    PUSH dword ptr [EBP + -06ch]
capture_0068f204_0068f484:
    PUSH dword ptr [EBP + -070h]
capture_0068f204_0068f487:
    CALL captureFormat
capture_0068f204_0068f48c:
    MOV dword ptr [EBP + -04h],02h
capture_0068f204_0068f493:
    MOV EAX,01h
capture_0068f204_0068f498:
    MOV ECX,dword ptr [EBP + -080h]
capture_0068f204_0068f49b:
    TEST ECX,ECX
capture_0068f204_0068f49d:
    MOV dword ptr [EBP + -030h],EAX
capture_0068f204_0068f4a0:
    MOV dword ptr [EBP + -03ch],EAX
capture_0068f204_0068f4a3:
    JZ capture_0068f204_0068f8df
capture_0068f204_0068f4a9:
    CMP dword ptr [EBP + 0ffffff7ch],00h
capture_0068f204_0068f4b0:
    JLE capture_0068f204_0068f8df
capture_0068f204_0068f4b6:
    MOV EDX,010h
capture_0068f204_0068f4bb:
    CALL captureExists
capture_0068f204_0068f4c0:
    TEST EAX,EAX
capture_0068f204_0068f4c2:
    JZ capture_0068f204_0068f4ce
capture_0068f204_0068f4c4:
    MOV EAX,01h
capture_0068f204_0068f4c9:
    MOV dword ptr [EBP + -01ch],EAX
capture_0068f204_0068f4cc:
    JMP capture_0068f204_0068f4d3
capture_0068f204_0068f4ce:
    XOR EAX,EAX
capture_0068f204_0068f4d0:
    MOV dword ptr [EBP + -01ch],EAX
capture_0068f204_0068f4d3:
    CMP dword ptr [EBP + -030h],00h
capture_0068f204_0068f4d7:
    JZ capture_0068f204_0068f500
capture_0068f204_0068f4d9:
    LEA EAX,[EBP + 0ffffff78h]
capture_0068f204_0068f4df:
    MOV dword ptr [EBP + -064h],EAX
capture_0068f204_0068f4e2:
    MOV dword ptr [EBP + -04h],04h
capture_0068f204_0068f4e9:
    MOV dword ptr [EBP + -04h],01h
capture_0068f204_0068f4f0:
    MOV EAX,dword ptr [EBP + -080h]
capture_0068f204_0068f4f3:
    TEST EAX,EAX
capture_0068f204_0068f4f5:
    JZ capture_0068f204_0068f500
capture_0068f204_0068f4f7:
    MOV ECX,dword ptr [EBP + -07ch]
capture_0068f204_0068f4fa:
    MOV EDX,dword ptr [ECX]
capture_0068f204_0068f4fc:
    PUSH EAX
capture_0068f204_0068f4fd:
    CALL dword ptr [EDX + 024h]
capture_0068f204_0068f500:
    LEA EAX,[EBP + -05ch]
capture_0068f204_0068f503:
    MOV dword ptr [EBP + -034h],EAX
capture_0068f204_0068f506:
    MOV dword ptr [EBP + -04h],05h
capture_0068f204_0068f50d:
    MOV dword ptr [EBP + -04h],0ffffffffh
capture_0068f204_0068f514:
    MOV EAX,dword ptr [EBP + -054h]
capture_0068f204_0068f517:
    TEST EAX,EAX
capture_0068f204_0068f519:
    JZ capture_0068f204_0068f524
capture_0068f204_0068f51b:
    MOV ECX,dword ptr [EBP + -050h]
capture_0068f204_0068f51e:
    MOV EDX,dword ptr [ECX]
capture_0068f204_0068f520:
    PUSH EAX
capture_0068f204_0068f521:
    CALL dword ptr [EDX + 024h]
capture_0068f204_0068f524:
    MOV EAX,dword ptr [EBP + -01ch]
capture_0068f204_0068f527:
    TEST EAX,EAX
capture_0068f204_0068f529:
    JZ capture_0068f204_0068f53d
capture_0068f204_0068f52b:
    PUSH EAX
    MOV EAX,dword ptr [captureShotCounterCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f204_0068f531:
    INC ECX
capture_0068f204_0068f532:
    PUSH EAX
    MOV EAX,dword ptr [captureShotCounterCell]
    MOV dword ptr [EAX + 0],ECX
    POP EAX
capture_0068f204_0068f538:
    JMP capture_0068f204_0068f30b
capture_0068f204_0068f53d:
    PUSH EAX
    MOV EAX,dword ptr [captureShotCounterCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f204_0068f543:
    LEA EAX,[ECX + 01h]
capture_0068f204_0068f546:
    LEA EDX,[EBP + 0ffffff24h]
capture_0068f204_0068f54c:
    PUSH EDX
    MOV EDX,dword ptr [captureShotCounterCell]
    MOV [EDX + 0],EAX
    POP EDX
capture_0068f204_0068f551:
    MOV EDI,dword ptr [stringAllocator]
capture_0068f204_0068f557:
    XOR ESI,ESI
capture_0068f204_0068f559:
    MOV dword ptr [EBP + 0ffffff44h],EDX
capture_0068f204_0068f55f:
    MOV dword ptr [EBP + 0ffffff48h],0100h
capture_0068f204_0068f569:
    MOV dword ptr [EBP + 0ffffff4ch],offset captureText009f9ab0
capture_0068f204_0068f573:
    MOV dword ptr [EBP + 0ffffff50h],ECX
capture_0068f204_0068f579:
    MOV dword ptr [EBP + 0ffffff2ch],ESI
capture_0068f204_0068f57f:
    MOV dword ptr [EBP + 0ffffff28h],ESI
capture_0068f204_0068f585:
    MOV dword ptr [EBP + 0ffffff24h],ESI
capture_0068f204_0068f58b:
    MOV dword ptr [EBP + 0ffffff30h],EDI
capture_0068f204_0068f591:
    MOV dword ptr [EBP + 0ffffff64h],01h
capture_0068f204_0068f59b:
    MOV dword ptr [EBP + -04h],06h
capture_0068f204_0068f5a2:
    MOV ESI,dword ptr [EBP + 0ffffff44h]
capture_0068f204_0068f5a8:
    CMP dword ptr [ESI],00h
capture_0068f204_0068f5ab:
    JLE capture_0068f204_0068f5b6
capture_0068f204_0068f5ad:
    MOV dword ptr [ESI + 04h],01h
capture_0068f204_0068f5b4:
    JMP capture_0068f204_0068f5e8
capture_0068f204_0068f5b6:
    MOV ECX,dword ptr [ESI + 0ch]
capture_0068f204_0068f5b9:
    MOV EAX,dword ptr [ECX]
capture_0068f204_0068f5bb:
    MOV dword ptr [EBP + -01ch],ECX
capture_0068f204_0068f5be:
    PUSH 01h
capture_0068f204_0068f5c0:
    PUSH dword ptr [ESI + 08h]
capture_0068f204_0068f5c3:
    CALL dword ptr [EAX + 020h]
capture_0068f204_0068f5c6:
    MOV EBX,EAX
capture_0068f204_0068f5c8:
    MOV ECX,dword ptr [EBP + -01ch]
capture_0068f204_0068f5cb:
    MOV EDX,dword ptr [ECX]
capture_0068f204_0068f5cd:
    PUSH EBX
capture_0068f204_0068f5ce:
    CALL dword ptr [EDX + 08h]
capture_0068f204_0068f5d1:
    TEST EBX,EBX
capture_0068f204_0068f5d3:
    JZ capture_0068f204_0068f8d0
capture_0068f204_0068f5d9:
    MOV dword ptr [ESI + 04h],01h
capture_0068f204_0068f5e0:
    SHR EAX,00h
capture_0068f204_0068f5e3:
    MOV dword ptr [ESI],EAX
capture_0068f204_0068f5e5:
    MOV dword ptr [ESI + 08h],EBX
capture_0068f204_0068f5e8:
    MOV EAX,dword ptr [EBP + 0ffffff44h]
capture_0068f204_0068f5ee:
    MOV EDX,dword ptr [EAX + 08h]
capture_0068f204_0068f5f1:
    LEA EBX,[EBP + 0ffffff50h]
capture_0068f204_0068f5f7:
    MOV byte ptr [EDX],00h
capture_0068f204_0068f5fa:
    MOV ECX,dword ptr [EBP + 0ffffff44h]
capture_0068f204_0068f600:
    PUSH EBX
capture_0068f204_0068f601:
    PUSH dword ptr [EBP + 0ffffff4ch]
capture_0068f204_0068f607:
    PUSH dword ptr [EBP + 0ffffff48h]
capture_0068f204_0068f60d:
    CALL captureFormat
capture_0068f204_0068f612:
    MOV dword ptr [EBP + -04h],07h
capture_0068f204_0068f619:
    LEA EAX,[EBP + 0ffffff14h]
capture_0068f204_0068f61f:
    PUSH EAX
    MOV EAX,dword ptr [captureShotCounterCell]
    MOV EDX,dword ptr [EAX + 0]
    POP EAX
capture_0068f204_0068f625:
    DEC EDX
capture_0068f204_0068f626:
    MOV dword ptr [EBP + 0ffffff34h],EAX
capture_0068f204_0068f62c:
    MOV ESI,dword ptr [stringAllocator]
capture_0068f204_0068f632:
    XOR ECX,ECX
capture_0068f204_0068f634:
    MOV dword ptr [EBP + 0ffffff38h],0100h
capture_0068f204_0068f63e:
    MOV dword ptr [EBP + 0ffffff3ch],offset captureText009f9aa0
capture_0068f204_0068f648:
    MOV dword ptr [EBP + 0ffffff40h],EDX
capture_0068f204_0068f64e:
    MOV dword ptr [EBP + 0ffffff1ch],ECX
capture_0068f204_0068f654:
    MOV dword ptr [EBP + 0ffffff18h],ECX
capture_0068f204_0068f65a:
    MOV dword ptr [EBP + 0ffffff14h],ECX
capture_0068f204_0068f660:
    MOV dword ptr [EBP + 0ffffff20h],ESI
capture_0068f204_0068f666:
    MOV dword ptr [EBP + 0ffffff60h],01h
capture_0068f204_0068f670:
    MOV dword ptr [EBP + -04h],08h
capture_0068f204_0068f677:
    MOV ESI,dword ptr [EBP + 0ffffff34h]
capture_0068f204_0068f67d:
    CMP dword ptr [ESI],00h
capture_0068f204_0068f680:
    JLE capture_0068f204_0068f68b
capture_0068f204_0068f682:
    MOV dword ptr [ESI + 04h],01h
capture_0068f204_0068f689:
    JMP capture_0068f204_0068f6bd
capture_0068f204_0068f68b:
    MOV ECX,dword ptr [ESI + 0ch]
capture_0068f204_0068f68e:
    MOV EAX,dword ptr [ECX]
capture_0068f204_0068f690:
    MOV dword ptr [EBP + -01ch],ECX
capture_0068f204_0068f693:
    PUSH 01h
capture_0068f204_0068f695:
    PUSH dword ptr [ESI + 08h]
capture_0068f204_0068f698:
    CALL dword ptr [EAX + 020h]
capture_0068f204_0068f69b:
    MOV EBX,EAX
capture_0068f204_0068f69d:
    MOV ECX,dword ptr [EBP + -01ch]
capture_0068f204_0068f6a0:
    MOV EDX,dword ptr [ECX]
capture_0068f204_0068f6a2:
    PUSH EBX
capture_0068f204_0068f6a3:
    CALL dword ptr [EDX + 08h]
capture_0068f204_0068f6a6:
    TEST EBX,EBX
capture_0068f204_0068f6a8:
    JZ capture_0068f204_0068f8c1
capture_0068f204_0068f6ae:
    MOV dword ptr [ESI + 04h],01h
capture_0068f204_0068f6b5:
    SHR EAX,00h
capture_0068f204_0068f6b8:
    MOV dword ptr [ESI],EAX
capture_0068f204_0068f6ba:
    MOV dword ptr [ESI + 08h],EBX
capture_0068f204_0068f6bd:
    MOV EAX,dword ptr [EBP + 0ffffff34h]
capture_0068f204_0068f6c3:
    MOV EDX,dword ptr [EAX + 08h]
capture_0068f204_0068f6c6:
    LEA EBX,[EBP + 0ffffff40h]
capture_0068f204_0068f6cc:
    MOV byte ptr [EDX],00h
capture_0068f204_0068f6cf:
    MOV ECX,dword ptr [EBP + 0ffffff34h]
capture_0068f204_0068f6d5:
    PUSH EBX
capture_0068f204_0068f6d6:
    PUSH dword ptr [EBP + 0ffffff3ch]
capture_0068f204_0068f6dc:
    PUSH dword ptr [EBP + 0ffffff38h]
capture_0068f204_0068f6e2:
    CALL captureFormat
capture_0068f204_0068f6e7:
    MOV dword ptr [EBP + -04h],09h
capture_0068f204_0068f6ee:
    PUSH EDX
    MOV EDX,dword ptr [captureJpegQualityCell]
    MOV EAX,[EDX + 0]
    POP EDX
capture_0068f204_0068f6f3:
    CMP EAX,064h
capture_0068f204_0068f6f6:
    JLE capture_0068f204_0068f778
capture_0068f204_0068f6fc:
    MOV ECX,dword ptr [EBP + 0ffffff2ch]
capture_0068f204_0068f702:
    TEST ECX,ECX
capture_0068f204_0068f704:
    JZ capture_0068f204_0068f8a3
capture_0068f204_0068f70a:
    CMP dword ptr [EBP + 0ffffff28h],00h
capture_0068f204_0068f711:
    JLE capture_0068f204_0068f8a3
capture_0068f204_0068f717:
    PUSH dword ptr [EBP + 0ffffff70h]
capture_0068f204_0068f71d:
    MOV EDX,dword ptr [EBP + -018h]
capture_0068f204_0068f720:
    PUSH dword ptr [EBP + 0ffffff6ch]
capture_0068f204_0068f726:
    PUSH dword ptr [EBP + 0ffffff68h]
capture_0068f204_0068f72c:
    CALL captureTga
capture_0068f204_0068f731:
    TEST EAX,EAX
capture_0068f204_0068f733:
    JZ capture_0068f204_0068f7f3
capture_0068f204_0068f739:
    MOV EDX,dword ptr [EBP + 0ffffff2ch]
capture_0068f204_0068f73f:
    TEST EDX,EDX
capture_0068f204_0068f741:
    JZ capture_0068f204_0068f899
capture_0068f204_0068f747:
    CMP dword ptr [EBP + 0ffffff28h],00h
capture_0068f204_0068f74e:
    JLE capture_0068f204_0068f899
capture_0068f204_0068f754:
    MOV EAX,dword ptr [EBP + -014h]
capture_0068f204_0068f757:
    TEST EAX,EAX
capture_0068f204_0068f759:
    JZ capture_0068f204_0068f762
capture_0068f204_0068f75b:
    MOV EAX,offset captureText009f9adc
capture_0068f204_0068f760:
    JMP capture_0068f204_0068f767
capture_0068f204_0068f762:
    MOV EAX,offset captureText009bc520
capture_0068f204_0068f767:
    PUSH EAX
capture_0068f204_0068f768:
    PUSH EDX
capture_0068f204_0068f769:
    PUSH offset captureText009f9ac0
capture_0068f204_0068f76e:
    CALL captureConsole
capture_0068f204_0068f773:
    ADD ESP,0ch
capture_0068f204_0068f776:
    JMP capture_0068f204_0068f7f3
capture_0068f204_0068f778:
    MOV EDX,dword ptr [EBP + 0ffffff1ch]
capture_0068f204_0068f77e:
    TEST EDX,EDX
capture_0068f204_0068f780:
    JZ capture_0068f204_0068f8b7
capture_0068f204_0068f786:
    CMP dword ptr [EBP + 0ffffff18h],00h
capture_0068f204_0068f78d:
    JLE capture_0068f204_0068f8b7
capture_0068f204_0068f793:
    PUSH EDX
capture_0068f204_0068f794:
    MOV ECX,dword ptr [EBP + -018h]
capture_0068f204_0068f797:
    PUSH EAX
capture_0068f204_0068f798:
    MOV EDX,dword ptr [EBP + 0ffffff68h]
capture_0068f204_0068f79e:
    PUSH dword ptr [EBP + 0ffffff70h]
capture_0068f204_0068f7a4:
    PUSH dword ptr [EBP + 0ffffff6ch]
capture_0068f204_0068f7aa:
    CALL captureJpeg
capture_0068f204_0068f7af:
    MOVZX EAX,AL
capture_0068f204_0068f7b2:
    TEST EAX,EAX
capture_0068f204_0068f7b4:
    JZ capture_0068f204_0068f7f3
capture_0068f204_0068f7b6:
    MOV EDX,dword ptr [EBP + 0ffffff1ch]
capture_0068f204_0068f7bc:
    TEST EDX,EDX
capture_0068f204_0068f7be:
    JZ capture_0068f204_0068f8ad
capture_0068f204_0068f7c4:
    CMP dword ptr [EBP + 0ffffff18h],00h
capture_0068f204_0068f7cb:
    JLE capture_0068f204_0068f8ad
capture_0068f204_0068f7d1:
    MOV EAX,dword ptr [EBP + -014h]
capture_0068f204_0068f7d4:
    TEST EAX,EAX
capture_0068f204_0068f7d6:
    JZ capture_0068f204_0068f7df
capture_0068f204_0068f7d8:
    MOV EAX,offset captureText009f9adc
capture_0068f204_0068f7dd:
    JMP capture_0068f204_0068f7e4
capture_0068f204_0068f7df:
    MOV EAX,offset captureText009bc520
capture_0068f204_0068f7e4:
    PUSH EAX
capture_0068f204_0068f7e5:
    PUSH EDX
capture_0068f204_0068f7e6:
    PUSH offset captureText009f9ac0
capture_0068f204_0068f7eb:
    CALL captureConsole
capture_0068f204_0068f7f0:
    ADD ESP,0ch
capture_0068f204_0068f7f3:
    MOV EAX,dword ptr [EBP + -014h]
capture_0068f204_0068f7f6:
    TEST EAX,EAX
capture_0068f204_0068f7f8:
    JZ capture_0068f204_0068f80a
capture_0068f204_0068f7fa:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f204_0068f800:
    MOV EAX,dword ptr [ECX]
capture_0068f204_0068f802:
    CALL dword ptr [EAX + 0f4h]
capture_0068f204_0068f808:
    JMP capture_0068f204_0068f818
capture_0068f204_0068f80a:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f204_0068f810:
    MOV EAX,dword ptr [ECX]
capture_0068f204_0068f812:
    CALL dword ptr [EAX + 0fch]
capture_0068f204_0068f818:
    CALL captureMilliseconds
capture_0068f204_0068f81d:
    PUSH EDX
    MOV EDX,dword ptr [captureLastTickCell]
    MOV [EDX + 0],EAX
    POP EDX
capture_0068f204_0068f822:
    LEA EAX,[EBP + 0ffffff14h]
capture_0068f204_0068f828:
    MOV dword ptr [EBP + 0ffffff5ch],EAX
capture_0068f204_0068f82e:
    MOV dword ptr [EBP + -04h],0ah
capture_0068f204_0068f835:
    MOV dword ptr [EBP + -04h],07h
capture_0068f204_0068f83c:
    MOV EAX,dword ptr [EBP + 0ffffff1ch]
capture_0068f204_0068f842:
    TEST EAX,EAX
capture_0068f204_0068f844:
    JZ capture_0068f204_0068f852
capture_0068f204_0068f846:
    MOV ECX,dword ptr [EBP + 0ffffff20h]
capture_0068f204_0068f84c:
    MOV EDX,dword ptr [ECX]
capture_0068f204_0068f84e:
    PUSH EAX
capture_0068f204_0068f84f:
    CALL dword ptr [EDX + 024h]
capture_0068f204_0068f852:
    LEA EAX,[EBP + 0ffffff24h]
capture_0068f204_0068f858:
    MOV dword ptr [EBP + 0ffffff54h],EAX
capture_0068f204_0068f85e:
    MOV dword ptr [EBP + -04h],0bh
capture_0068f204_0068f865:
    MOV dword ptr [EBP + -04h],0ffffffffh
capture_0068f204_0068f86c:
    MOV EAX,dword ptr [EBP + 0ffffff2ch]
capture_0068f204_0068f872:
    TEST EAX,EAX
capture_0068f204_0068f874:
    JZ capture_0068f204_0068f882
capture_0068f204_0068f876:
    MOV ECX,dword ptr [EBP + 0ffffff30h]
capture_0068f204_0068f87c:
    MOV EDX,dword ptr [ECX]
capture_0068f204_0068f87e:
    PUSH EAX
capture_0068f204_0068f87f:
    CALL dword ptr [EDX + 024h]
capture_0068f204_0068f882:
    MOV EDI,dword ptr [EBP + -028h]
capture_0068f204_0068f885:
    MOV ESI,dword ptr [EBP + -024h]
capture_0068f204_0068f888:
    MOV EBX,dword ptr [EBP + -020h]
capture_0068f204_0068f88b:
    MOV ECX,dword ptr [EBP + -0ch]
capture_0068f204_0068f88e:
    MOV dword ptr FS:[00h],ECX
capture_0068f204_0068f895:
    MOV ESP,EBP
capture_0068f204_0068f897:
    POP EBP
capture_0068f204_0068f898:
    RET
capture_0068f204_0068f899:
    MOV EDX,offset captureText009bc520
capture_0068f204_0068f89e:
    JMP capture_0068f204_0068f754
capture_0068f204_0068f8a3:
    MOV ECX,offset captureText009bc520
capture_0068f204_0068f8a8:
    JMP capture_0068f204_0068f717
capture_0068f204_0068f8ad:
    MOV EDX,offset captureText009bc520
capture_0068f204_0068f8b2:
    JMP capture_0068f204_0068f7d1
capture_0068f204_0068f8b7:
    MOV EDX,offset captureText009bc520
capture_0068f204_0068f8bc:
    JMP capture_0068f204_0068f793
capture_0068f204_0068f8c1:
    MOV dword ptr [EBP + 0ffffff60h],00h
capture_0068f204_0068f8cb:
    JMP capture_0068f204_0068f6e7
capture_0068f204_0068f8d0:
    MOV dword ptr [EBP + 0ffffff64h],00h
capture_0068f204_0068f8da:
    JMP capture_0068f204_0068f612
capture_0068f204_0068f8df:
    MOV ECX,offset captureText009bc520
capture_0068f204_0068f8e4:
    JMP capture_0068f204_0068f4b6
capture_0068f204_0068f8e9:
    MOV dword ptr [EBP + -060h],00h
capture_0068f204_0068f8f0:
    JMP capture_0068f204_0068f493
capture_0068f204_0068f8f5:
    MOV ECX,offset captureText009bc520
capture_0068f204_0068f8fa:
    JMP capture_0068f204_0068f3bf
capture_0068f204_0068f8ff:
    MOV dword ptr [EBP + -02ch],00h
capture_0068f204_0068f906:
    JMP capture_0068f204_0068f3a3
capture_0068f204_0068f90b:
    CALL captureDriverError
capture_0068f204_0068f910:
    PUSH EAX
capture_0068f204_0068f911:
    PUSH offset captureText009f9ae4
capture_0068f204_0068f916:
    CALL captureConsole
capture_0068f204_0068f91b:
    ADD ESP,08h
capture_0068f204_0068f91e:
    JMP capture_0068f204_0068f882
capture_0068f204_0068f923:
    MOV ECX,offset captureText009f9a58
capture_0068f204_0068f928:
    MOV EDX,0248h
capture_0068f204_0068f92d:
    CALL captureDiagnostic
capture_0068f204_0068f932:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f204_0068f938:
    MOV EAX,dword ptr [ECX]
capture_0068f204_0068f93a:
    CALL dword ptr [EAX + 010h]
capture_0068f204_0068f93d:
    PUSH EAX
capture_0068f204_0068f93e:
    PUSH offset captureText009be0b8
capture_0068f204_0068f943:
    CALL captureFatal
capture_0068f204_0068f948:
    ADD ESP,08h
capture_0068f204_0068f94b:
    JMP capture_0068f204_0068f2ca
    }
}
__declspec(naked) void captureNative0068f950() {
    __asm {
capture_0068f950_0068f950:
    PUSH EBP
capture_0068f950_0068f951:
    MOV EBP,ESP
capture_0068f950_0068f953:
    PUSH -01h
capture_0068f950_0068f955:
    PUSH offset lrcFrameCaptureHandler0068f950
capture_0068f950_0068f95a:
    MOV EAX,FS:[00h]
capture_0068f950_0068f960:
    PUSH EAX
capture_0068f950_0068f961:
    MOV dword ptr FS:[00h],ESP
capture_0068f950_0068f968:
    SUB ESP,01fch
capture_0068f950_0068f96e:
    MOV dword ptr [EBP + -010h],ESP
capture_0068f950_0068f971:
    MOV dword ptr [EBP + -080h],EDI
capture_0068f950_0068f974:
    MOV dword ptr [EBP + -07ch],ESI
capture_0068f950_0068f977:
    MOV dword ptr [EBP + -078h],EBX
capture_0068f950_0068f97a:
    PUSH EAX
    MOV EAX,dword ptr [captureCubeCounterCell]
    MOV EDX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_0068f980:
    XOR EAX,EAX
capture_0068f950_0068f982:
    MOV dword ptr [EBP + -044h],EAX
capture_0068f950_0068f985:
    LEA EAX,[EBP + 0ffffff50h]
capture_0068f950_0068f98b:
    MOV EDI,dword ptr [stringAllocator]
capture_0068f950_0068f991:
    XOR ESI,ESI
capture_0068f950_0068f993:
    MOV dword ptr [EBP + 0ffffff60h],EAX
capture_0068f950_0068f999:
    MOV dword ptr [EBP + 0ffffff64h],0100h
capture_0068f950_0068f9a3:
    MOV dword ptr [EBP + 0ffffff68h],offset captureText009f9b34
capture_0068f950_0068f9ad:
    MOV dword ptr [EBP + 0ffffff6ch],EDX
capture_0068f950_0068f9b3:
    MOV EDX,dword ptr [EBP + -044h]
capture_0068f950_0068f9b6:
    MOV ECX,dword ptr [EDX*04h + captureFaceNames]
capture_0068f950_0068f9bd:
    MOV dword ptr [EBP + 0ffffff70h],ECX
capture_0068f950_0068f9c3:
    MOV dword ptr [EBP + 0ffffff58h],ESI
capture_0068f950_0068f9c9:
    MOV dword ptr [EBP + 0ffffff54h],ESI
capture_0068f950_0068f9cf:
    MOV dword ptr [EBP + 0ffffff50h],ESI
capture_0068f950_0068f9d5:
    MOV dword ptr [EBP + 0ffffff5ch],EDI
capture_0068f950_0068f9db:
    MOV dword ptr [EBP + 0ffffff7ch],01h
capture_0068f950_0068f9e5:
    MOV dword ptr [EBP + -04h],00h
capture_0068f950_0068f9ec:
    MOV EDI,dword ptr [EBP + 0ffffff60h]
capture_0068f950_0068f9f2:
    CMP dword ptr [EDI],00h
capture_0068f950_0068f9f5:
    JLE capture_0068f950_0068fa00
capture_0068f950_0068f9f7:
    MOV dword ptr [EDI + 04h],01h
capture_0068f950_0068f9fe:
    JMP capture_0068f950_0068fa30
capture_0068f950_0068fa00:
    MOV ESI,dword ptr [EDI + 0ch]
capture_0068f950_0068fa03:
    MOV EAX,dword ptr [ESI]
capture_0068f950_0068fa05:
    MOV ECX,ESI
capture_0068f950_0068fa07:
    PUSH 01h
capture_0068f950_0068fa09:
    PUSH dword ptr [EDI + 08h]
capture_0068f950_0068fa0c:
    CALL dword ptr [EAX + 020h]
capture_0068f950_0068fa0f:
    MOV EBX,EAX
capture_0068f950_0068fa11:
    MOV EDX,dword ptr [ESI]
capture_0068f950_0068fa13:
    MOV ECX,ESI
capture_0068f950_0068fa15:
    PUSH EBX
capture_0068f950_0068fa16:
    CALL dword ptr [EDX + 08h]
capture_0068f950_0068fa19:
    TEST EBX,EBX
capture_0068f950_0068fa1b:
    JZ capture_0068f950_00690b19
capture_0068f950_0068fa21:
    MOV dword ptr [EDI + 04h],01h
capture_0068f950_0068fa28:
    SHR EAX,00h
capture_0068f950_0068fa2b:
    MOV dword ptr [EDI],EAX
capture_0068f950_0068fa2d:
    MOV dword ptr [EDI + 08h],EBX
capture_0068f950_0068fa30:
    MOV EAX,dword ptr [EBP + 0ffffff60h]
capture_0068f950_0068fa36:
    MOV EDX,dword ptr [EAX + 08h]
capture_0068f950_0068fa39:
    LEA EBX,[EBP + 0ffffff6ch]
capture_0068f950_0068fa3f:
    MOV byte ptr [EDX],00h
capture_0068f950_0068fa42:
    MOV ECX,dword ptr [EBP + 0ffffff60h]
capture_0068f950_0068fa48:
    PUSH EBX
capture_0068f950_0068fa49:
    PUSH dword ptr [EBP + 0ffffff68h]
capture_0068f950_0068fa4f:
    PUSH dword ptr [EBP + 0ffffff64h]
capture_0068f950_0068fa55:
    CALL captureFormat
capture_0068f950_0068fa5a:
    MOV dword ptr [EBP + -04h],01h
capture_0068f950_0068fa61:
    MOV ECX,dword ptr [EBP + 0ffffff58h]
capture_0068f950_0068fa67:
    TEST ECX,ECX
capture_0068f950_0068fa69:
    JZ capture_0068f950_00690b0f
capture_0068f950_0068fa6f:
    CMP dword ptr [EBP + 0ffffff54h],00h
capture_0068f950_0068fa76:
    JLE capture_0068f950_00690b0f
capture_0068f950_0068fa7c:
    MOV EDX,010h
capture_0068f950_0068fa81:
    CALL captureExists
capture_0068f950_0068fa86:
    MOV dword ptr [EBP + -040h],EAX
capture_0068f950_0068fa89:
    LEA EAX,[EBP + 0ffffff50h]
capture_0068f950_0068fa8f:
    MOV dword ptr [EBP + 0ffffff78h],EAX
capture_0068f950_0068fa95:
    MOV dword ptr [EBP + -04h],02h
capture_0068f950_0068fa9c:
    MOV dword ptr [EBP + -04h],0ffffffffh
capture_0068f950_0068faa3:
    MOV EAX,dword ptr [EBP + 0ffffff58h]
capture_0068f950_0068faa9:
    TEST EAX,EAX
capture_0068f950_0068faab:
    JZ capture_0068f950_0068fab9
capture_0068f950_0068faad:
    MOV ECX,dword ptr [EBP + 0ffffff5ch]
capture_0068f950_0068fab3:
    MOV EDX,dword ptr [ECX]
capture_0068f950_0068fab5:
    PUSH EAX
capture_0068f950_0068fab6:
    CALL dword ptr [EDX + 024h]
capture_0068f950_0068fab9:
    MOV EAX,dword ptr [EBP + -040h]
capture_0068f950_0068fabc:
    TEST EAX,EAX
capture_0068f950_0068fabe:
    JNZ capture_0068f950_00690afd
capture_0068f950_0068fac4:
    MOV EAX,dword ptr [EBP + -044h]
capture_0068f950_0068fac7:
    INC EAX
capture_0068f950_0068fac8:
    CMP EAX,07h
capture_0068f950_0068facb:
    MOV dword ptr [EBP + -044h],EAX
capture_0068f950_0068face:
    JGE capture_0068f950_0068fadb
capture_0068f950_0068fad0:
    PUSH EAX
    MOV EAX,dword ptr [captureCubeCounterCell]
    MOV EDX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_0068fad6:
    JMP capture_0068f950_0068f985
capture_0068f950_0068fadb:
    PUSH EAX
    MOV EAX,dword ptr [captureCubeCounterCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_0068fae1:
    LEA EAX,[ECX + 01h]
capture_0068f950_0068fae4:
    LEA EDX,[EBP + 0fffffea4h]
capture_0068f950_0068faea:
    PUSH EDX
    MOV EDX,dword ptr [captureCubeCounterCell]
    MOV [EDX + 0],EAX
    POP EDX
capture_0068f950_0068faef:
    MOV EDI,dword ptr [stringAllocator]
capture_0068f950_0068faf5:
    XOR ESI,ESI
capture_0068f950_0068faf7:
    MOV dword ptr [EBP + 0fffffe48h],EDX
capture_0068f950_0068fafd:
    MOV dword ptr [EBP + 0fffffe4ch],0100h
capture_0068f950_0068fb07:
    MOV dword ptr [EBP + 0fffffe50h],offset captureText009f9b44
capture_0068f950_0068fb11:
    MOV dword ptr [EBP + 0fffffe54h],ECX
capture_0068f950_0068fb17:
    MOV dword ptr [EBP + 0fffffeach],ESI
capture_0068f950_0068fb1d:
    MOV dword ptr [EBP + 0fffffea8h],ESI
capture_0068f950_0068fb23:
    MOV dword ptr [EBP + 0fffffea4h],ESI
capture_0068f950_0068fb29:
    MOV dword ptr [EBP + 0fffffeb0h],EDI
capture_0068f950_0068fb2f:
    MOV dword ptr [EBP + 0fffffe68h],01h
capture_0068f950_0068fb39:
    MOV dword ptr [EBP + -04h],03h
capture_0068f950_0068fb40:
    MOV EDI,dword ptr [EBP + 0fffffe48h]
capture_0068f950_0068fb46:
    CMP dword ptr [EDI],00h
capture_0068f950_0068fb49:
    JLE capture_0068f950_0068fb54
capture_0068f950_0068fb4b:
    MOV dword ptr [EDI + 04h],01h
capture_0068f950_0068fb52:
    JMP capture_0068f950_0068fb84
capture_0068f950_0068fb54:
    MOV ESI,dword ptr [EDI + 0ch]
capture_0068f950_0068fb57:
    MOV EAX,dword ptr [ESI]
capture_0068f950_0068fb59:
    MOV ECX,ESI
capture_0068f950_0068fb5b:
    PUSH 01h
capture_0068f950_0068fb5d:
    PUSH dword ptr [EDI + 08h]
capture_0068f950_0068fb60:
    CALL dword ptr [EAX + 020h]
capture_0068f950_0068fb63:
    MOV EBX,EAX
capture_0068f950_0068fb65:
    MOV EDX,dword ptr [ESI]
capture_0068f950_0068fb67:
    MOV ECX,ESI
capture_0068f950_0068fb69:
    PUSH EBX
capture_0068f950_0068fb6a:
    CALL dword ptr [EDX + 08h]
capture_0068f950_0068fb6d:
    TEST EBX,EBX
capture_0068f950_0068fb6f:
    JZ capture_0068f950_00690aee
capture_0068f950_0068fb75:
    MOV dword ptr [EDI + 04h],01h
capture_0068f950_0068fb7c:
    SHR EAX,00h
capture_0068f950_0068fb7f:
    MOV dword ptr [EDI],EAX
capture_0068f950_0068fb81:
    MOV dword ptr [EDI + 08h],EBX
capture_0068f950_0068fb84:
    MOV EAX,dword ptr [EBP + 0fffffe48h]
capture_0068f950_0068fb8a:
    MOV EDX,dword ptr [EAX + 08h]
capture_0068f950_0068fb8d:
    LEA EBX,[EBP + 0fffffe54h]
capture_0068f950_0068fb93:
    MOV byte ptr [EDX],00h
capture_0068f950_0068fb96:
    MOV ECX,dword ptr [EBP + 0fffffe48h]
capture_0068f950_0068fb9c:
    PUSH EBX
capture_0068f950_0068fb9d:
    PUSH dword ptr [EBP + 0fffffe50h]
capture_0068f950_0068fba3:
    PUSH dword ptr [EBP + 0fffffe4ch]
capture_0068f950_0068fba9:
    CALL captureFormat
capture_0068f950_0068fbae:
    MOV dword ptr [EBP + -04h],04h
capture_0068f950_0068fbb5:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_0068fbbb:
    MOV EAX,dword ptr [ECX]
capture_0068f950_0068fbbd:
    CALL dword ptr [EAX + 0e4h]
capture_0068f950_0068fbc3:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_0068fbc9:
    MOV EBX,dword ptr [ECX]
capture_0068f950_0068fbcb:
    LEA EDX,[EBP + 0fffffe70h]
capture_0068f950_0068fbd1:
    LEA EAX,[EBP + 0fffffe6ch]
capture_0068f950_0068fbd7:
    PUSH EAX
capture_0068f950_0068fbd8:
    PUSH EDX
capture_0068f950_0068fbd9:
    CALL dword ptr [EBX + 0ech]
capture_0068f950_0068fbdf:
    MOV EAX,01h
capture_0068f950_0068fbe4:
    MOV ECX,dword ptr [EBP + 0fffffe70h]
capture_0068f950_0068fbea:
    TEST ECX,ECX
capture_0068f950_0068fbec:
    MOV dword ptr [EBP + -044h],EAX
capture_0068f950_0068fbef:
    JLE capture_0068f950_0068fc07
capture_0068f950_0068fbf1:
    MOV EDX,dword ptr [EBP + 0fffffe6ch]
capture_0068f950_0068fbf7:
    MOV EAX,dword ptr [EBP + -044h]
capture_0068f950_0068fbfa:
    CMP EAX,EDX
capture_0068f950_0068fbfc:
    JG capture_0068f950_0068fc07
capture_0068f950_0068fbfe:
    ADD EAX,EAX
capture_0068f950_0068fc00:
    CMP EAX,ECX
capture_0068f950_0068fc02:
    MOV dword ptr [EBP + -044h],EAX
capture_0068f950_0068fc05:
    JLE capture_0068f950_0068fbf7
capture_0068f950_0068fc07:
    SAR EAX,01h
capture_0068f950_0068fc09:
    LEA ECX,[EBP + 0fffffdf8h]
capture_0068f950_0068fc0f:
    MOV dword ptr [EBP + -044h],EAX
capture_0068f950_0068fc12:
    PUSH offset captureText009bd808
capture_0068f950_0068fc17:
    PUSH offset captureText0092d7e0
capture_0068f950_0068fc1c:
    CALL ConstructPhysicalIniFile
capture_0068f950_0068fc21:
    MOV dword ptr [EBP + -04h],05h
capture_0068f950_0068fc28:
    MOV EAX,dword ptr [EBP + -044h]
capture_0068f950_0068fc2b:
    LEA ECX,[EBP + 0fffffdf8h]
capture_0068f950_0068fc31:
    PUSH EAX
capture_0068f950_0068fc32:
    PUSH offset captureText009f9b4c
capture_0068f950_0068fc37:
    CALL PhysicalIniInt
capture_0068f950_0068fc3c:
    TEST EAX,EAX
capture_0068f950_0068fc3e:
    JLE capture_0068f950_0068fc4c
capture_0068f950_0068fc40:
    MOV EDX,dword ptr [EBP + -044h]
capture_0068f950_0068fc43:
    CMP EAX,EDX
capture_0068f950_0068fc45:
    JGE capture_0068f950_0068fc49
capture_0068f950_0068fc47:
    MOV EDX,EAX
capture_0068f950_0068fc49:
    MOV dword ptr [EBP + -044h],EDX
capture_0068f950_0068fc4c:
    MOV dword ptr [EBP + -04h],04h
capture_0068f950_0068fc53:
    LEA ECX,[EBP + 0fffffdf8h]
capture_0068f950_0068fc59:
    CALL DestroyPhysicalIni
capture_0068f950_0068fc5e:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_0068fc64:
    MOV EDX,dword ptr [ECX]
capture_0068f950_0068fc66:
    MOV EAX,dword ptr [EBP + -044h]
capture_0068f950_0068fc69:
    PUSH 01h
capture_0068f950_0068fc6b:
    PUSH 01206h
capture_0068f950_0068fc70:
    PUSH EAX
capture_0068f950_0068fc71:
    PUSH EAX
capture_0068f950_0068fc72:
    PUSH 00h
capture_0068f950_0068fc74:
    CALL dword ptr [EDX + 048h]
capture_0068f950_0068fc77:
    MOV dword ptr [EBP + -068h],EAX
capture_0068f950_0068fc7a:
    TEST EAX,EAX
capture_0068f950_0068fc7c:
    JZ capture_0068f950_00690ac1
capture_0068f950_0068fc82:
    PUSH EAX
    MOV EAX,dword ptr [capturePainterCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_0068fc88:
    MOV EAX,dword ptr [ECX]
capture_0068f950_0068fc8a:
    PUSH 00h
capture_0068f950_0068fc8c:
    CALL dword ptr [EAX + 0ch]
capture_0068f950_0068fc8f:
    MOV EAX,dword ptr [EBP + -044h]
capture_0068f950_0068fc92:
    LEA EDX,[EAX + EAX*01h]
capture_0068f950_0068fc95:
    ADD EDX,EDX
capture_0068f950_0068fc97:
    MOV dword ptr [EBP + -064h],EDX
capture_0068f950_0068fc9a:
    IMUL EAX,EDX
capture_0068f950_0068fc9d:
    MOV ECX,dword ptr [temporaryAllocator]
capture_0068f950_0068fca3:
    MOV EBX,dword ptr [ECX]
capture_0068f950_0068fca5:
    PUSH EAX
capture_0068f950_0068fca6:
    CALL dword ptr [EBX + 010h]
capture_0068f950_0068fca9:
    MOV dword ptr [EBP + -05ch],EAX
capture_0068f950_0068fcac:
    MOV EAX,dword ptr [EBP + -044h]
capture_0068f950_0068fcaf:
    LEA EDX,[EAX + EAX*01h]
capture_0068f950_0068fcb2:
    ADD EDX,EDX
capture_0068f950_0068fcb4:
    SUB EDX,EAX
capture_0068f950_0068fcb6:
    ADD EDX,EDX
capture_0068f950_0068fcb8:
    ADD EDX,EDX
capture_0068f950_0068fcba:
    ADD EDX,EDX
capture_0068f950_0068fcbc:
    IMUL EDX,EAX
capture_0068f950_0068fcbf:
    MOV ECX,dword ptr [temporaryAllocator]
capture_0068f950_0068fcc5:
    MOV EBX,dword ptr [ECX]
capture_0068f950_0068fcc7:
    PUSH EDX
capture_0068f950_0068fcc8:
    CALL dword ptr [EBX + 010h]
capture_0068f950_0068fccb:
    MOV dword ptr [EBP + -070h],EAX
capture_0068f950_0068fcce:
    XOR EAX,EAX
capture_0068f950_0068fcd0:
    MOV EBX,dword ptr [EBP + -044h]
capture_0068f950_0068fcd3:
    LEA EDX,[EBX + EBX*01h]
capture_0068f950_0068fcd6:
    MOV dword ptr [EBP + -040h],EAX
capture_0068f950_0068fcd9:
    ADD EDX,EDX
capture_0068f950_0068fcdb:
    LEA ECX,[EBX + EBX*01h]
capture_0068f950_0068fcde:
    MOV dword ptr [EBP + -074h],EDX
capture_0068f950_0068fce1:
    ADD ECX,ECX
capture_0068f950_0068fce3:
    SUB ECX,EBX
capture_0068f950_0068fce5:
    ADD ECX,ECX
capture_0068f950_0068fce7:
    ADD ECX,ECX
capture_0068f950_0068fce9:
    ADD ECX,ECX
capture_0068f950_0068fceb:
    MOV dword ptr [EBP + -06ch],ECX
capture_0068f950_0068fcee:
    LEA ESI,[EBX + EBX*01h]
capture_0068f950_0068fcf1:
    ADD ESI,ESI
capture_0068f950_0068fcf3:
    MOV dword ptr [EBP + -058h],ESI
capture_0068f950_0068fcf6:
    XOR EAX,EAX
capture_0068f950_0068fcf8:
    MOV dword ptr [EBP + 0ffffff20h],EAX
capture_0068f950_0068fcfe:
    MOV dword ptr [EBP + 0ffffff24h],EAX
capture_0068f950_0068fd04:
    MOV dword ptr [EBP + 0ffffff28h],EAX
capture_0068f950_0068fd0a:
    MOV dword ptr [EBP + 0ffffff2ch],EAX
capture_0068f950_0068fd10:
    MOV dword ptr [EBP + 0ffffff30h],EAX
capture_0068f950_0068fd16:
    MOV dword ptr [EBP + 0ffffff34h],EAX
capture_0068f950_0068fd1c:
    MOV dword ptr [EBP + 0ffffff38h],EAX
capture_0068f950_0068fd22:
    MOV dword ptr [EBP + 0ffffff3ch],EAX
capture_0068f950_0068fd28:
    MOV dword ptr [EBP + 0ffffff40h],EAX
capture_0068f950_0068fd2e:
    MOV dword ptr [EBP + 0ffffff44h],EAX
capture_0068f950_0068fd34:
    MOV dword ptr [EBP + 0ffffff48h],EAX
capture_0068f950_0068fd3a:
    MOV dword ptr [EBP + 0ffffff4ch],EAX
capture_0068f950_0068fd40:
    FLD dword ptr [captureConstant009041ac]
capture_0068f950_0068fd46:
    MOV EAX,03f800000h
capture_0068f950_0068fd4b:
    MOV EDX,dword ptr [EBP + -040h]
capture_0068f950_0068fd4e:
    FLD dword ptr [captureConstant009041ac]
capture_0068f950_0068fd54:
    TEST EDX,EDX
capture_0068f950_0068fd56:
    FLD dword ptr [captureConstant009041ac]
capture_0068f950_0068fd5c:
    FSTP dword ptr [EBP + -050h]
capture_0068f950_0068fd5f:
    MOV dword ptr [EBP + 0ffffff20h],EAX
capture_0068f950_0068fd65:
    JZ capture_0068f950_00690a77
capture_0068f950_0068fd6b:
    CMP EDX,01h
capture_0068f950_0068fd6e:
    JZ capture_0068f950_00690a29
capture_0068f950_0068fd74:
    CMP EDX,02h
capture_0068f950_0068fd77:
    JZ capture_0068f950_006909c6
capture_0068f950_0068fd7d:
    CMP EDX,03h
capture_0068f950_0068fd80:
    JZ capture_0068f950_0068fe49
capture_0068f950_0068fd86:
    FSTP ST(1)
capture_0068f950_0068fd88:
    MOV dword ptr [EBP + 0ffffff30h],EAX
capture_0068f950_0068fd8e:
    CMP EDX,04h
capture_0068f950_0068fd91:
    JNZ capture_0068f950_0068fdd5
capture_0068f950_0068fd93:
    FSTP ST(0)
capture_0068f950_0068fd95:
    FLD dword ptr [captureConstant009041b0]
capture_0068f950_0068fd9b:
    XOR EDX,EDX
capture_0068f950_0068fd9d:
    FSTP dword ptr [EBP + -048h]
capture_0068f950_0068fda0:
    MOV dword ptr [EBP + 0ffffff38h],EDX
capture_0068f950_0068fda6:
    FLD dword ptr [captureConstant009041b0]
capture_0068f950_0068fdac:
    FSTP dword ptr [EBP + -054h]
capture_0068f950_0068fdaf:
    MOV dword ptr [EBP + 0ffffff3ch],EDX
capture_0068f950_0068fdb5:
    FLD dword ptr [captureConstant009041ac]
capture_0068f950_0068fdbb:
    MOV dword ptr [EBP + 0ffffff40h],EAX
capture_0068f950_0068fdc1:
    FLD dword ptr [EBP + 0ffffff2ch]
capture_0068f950_0068fdc7:
    FSTP dword ptr [EBP + -04ch]
capture_0068f950_0068fdca:
    FLD dword ptr [EBP + 0ffffff34h]
capture_0068f950_0068fdd0:
    JMP capture_0068f950_0068fea1
capture_0068f950_0068fdd5:
    CMP EDX,05h
capture_0068f950_0068fdd8:
    JNZ capture_0068f950_0068fe20
capture_0068f950_0068fdda:
    FSTP ST(0)
capture_0068f950_0068fddc:
    FLD dword ptr [captureConstant009041b0]
capture_0068f950_0068fde2:
    XOR EAX,EAX
capture_0068f950_0068fde4:
    FSTP dword ptr [EBP + -048h]
capture_0068f950_0068fde7:
    MOV dword ptr [EBP + 0ffffff38h],EAX
capture_0068f950_0068fded:
    FLD dword ptr [captureConstant009041b0]
capture_0068f950_0068fdf3:
    FSTP dword ptr [EBP + -054h]
capture_0068f950_0068fdf6:
    MOV dword ptr [EBP + 0ffffff3ch],EAX
capture_0068f950_0068fdfc:
    FLD dword ptr [captureConstant009041b4]
capture_0068f950_0068fe02:
    MOV dword ptr [EBP + 0ffffff40h],0bf800000h
capture_0068f950_0068fe0c:
    FLD dword ptr [EBP + 0ffffff2ch]
capture_0068f950_0068fe12:
    FSTP dword ptr [EBP + -04ch]
capture_0068f950_0068fe15:
    FLD dword ptr [EBP + 0ffffff34h]
capture_0068f950_0068fe1b:
    JMP capture_0068f950_0068fea1
capture_0068f950_0068fe20:
    MOV dword ptr [EBP + 0ffffff40h],EAX
capture_0068f950_0068fe26:
    FLD dword ptr [EBP + 0ffffff38h]
capture_0068f950_0068fe2c:
    FSTP dword ptr [EBP + -048h]
capture_0068f950_0068fe2f:
    FLD dword ptr [EBP + 0ffffff3ch]
capture_0068f950_0068fe35:
    FSTP dword ptr [EBP + -054h]
capture_0068f950_0068fe38:
    FLD dword ptr [EBP + 0ffffff2ch]
capture_0068f950_0068fe3e:
    FSTP dword ptr [EBP + -04ch]
capture_0068f950_0068fe41:
    FLD dword ptr [EBP + 0ffffff34h]
capture_0068f950_0068fe47:
    JMP capture_0068f950_0068fea1
capture_0068f950_0068fe49:
    FSTP ST(0)
capture_0068f950_0068fe4b:
    FLD dword ptr [captureConstant009041b0]
capture_0068f950_0068fe51:
    XOR EDX,EDX
capture_0068f950_0068fe53:
    FLD dword ptr [captureConstant009041b0]
capture_0068f950_0068fe59:
    FSTP dword ptr [EBP + -048h]
capture_0068f950_0068fe5c:
    MOV dword ptr [EBP + 0ffffff38h],EDX
capture_0068f950_0068fe62:
    FLD dword ptr [captureConstant009041b4]
capture_0068f950_0068fe68:
    FSTP dword ptr [EBP + -054h]
capture_0068f950_0068fe6b:
    MOV dword ptr [EBP + 0ffffff3ch],0bf800000h
capture_0068f950_0068fe75:
    MOV dword ptr [EBP + 0ffffff40h],EDX
capture_0068f950_0068fe7b:
    FLD dword ptr [captureConstant009041b0]
capture_0068f950_0068fe81:
    FSTP dword ptr [EBP + -04ch]
capture_0068f950_0068fe84:
    MOV dword ptr [EBP + 0ffffff2ch],EDX
capture_0068f950_0068fe8a:
    FLD dword ptr [captureConstant009041b0]
capture_0068f950_0068fe90:
    FSTP dword ptr [EBP + -050h]
capture_0068f950_0068fe93:
    MOV dword ptr [EBP + 0ffffff30h],EDX
capture_0068f950_0068fe99:
    MOV dword ptr [EBP + 0ffffff34h],EAX
capture_0068f950_0068fe9f:
    FXCH ST(1)
capture_0068f950_0068fea1:
    FSTP dword ptr [EBP + -03ch]
capture_0068f950_0068fea4:
    FLD dword ptr [EBP + 0ffffff30h]
capture_0068f950_0068feaa:
    FLD dword ptr [EBP + 0ffffff34h]
capture_0068f950_0068feb0:
    FLD ST(0)
capture_0068f950_0068feb2:
    FLD ST(2)
capture_0068f950_0068feb4:
    FLD dword ptr [EBP + 0ffffff3ch]
capture_0068f950_0068feba:
    FMUL ST(2), ST(0)
capture_0068f950_0068febc:
    FLD dword ptr [EBP + 0ffffff40h]
capture_0068f950_0068fec2:
    FMUL ST(2), ST(0)
capture_0068f950_0068fec4:
    FXCH ST(3)
capture_0068f950_0068fec6:
    FSUBP ST(2), ST(0)
capture_0068f950_0068fec8:
    FXCH ST(1)
capture_0068f950_0068feca:
    FST dword ptr [EBP + -038h]
capture_0068f950_0068fecd:
    FLD dword ptr [EBP + -048h]
capture_0068f950_0068fed0:
    FMUL ST(4), ST(0)
capture_0068f950_0068fed2:
    FMUL ST(5), ST(0)
capture_0068f950_0068fed4:
    FLD dword ptr [EBP + -04ch]
capture_0068f950_0068fed7:
    FMUL ST(4), ST(0)
capture_0068f950_0068fed9:
    FXCH ST(4)
capture_0068f950_0068fedb:
    FSUBP ST(5), ST(0)
capture_0068f950_0068fedd:
    FXCH ST(4)
capture_0068f950_0068fedf:
    FST dword ptr [EBP + -034h]
capture_0068f950_0068fee2:
    FXCH ST(2)
capture_0068f950_0068fee4:
    FMUL st(0), ST(3)
capture_0068f950_0068fee6:
    FSUBRP ST(5), ST(0)
capture_0068f950_0068fee8:
    FXCH ST(4)
capture_0068f950_0068feea:
    FST dword ptr [EBP + -030h]
capture_0068f950_0068feed:
    FLD ST(5)
capture_0068f950_0068feef:
    FXCH ST(5)
capture_0068f950_0068fef1:
    FST dword ptr [EBP + 0ffffff0ch]
capture_0068f950_0068fef7:
    FXCH ST(2)
capture_0068f950_0068fef9:
    FST dword ptr [EBP + 0ffffff10h]
capture_0068f950_0068feff:
    FXCH ST(1)
capture_0068f950_0068ff01:
    FSTP dword ptr [EBP + 0ffffff14h]
capture_0068f950_0068ff07:
    MOV EAX,dword ptr [EBP + 0ffffff0ch]
capture_0068f950_0068ff0d:
    MOV dword ptr [EBP + 0ffffff20h],EAX
capture_0068f950_0068ff13:
    MOV EDX,dword ptr [EBP + 0ffffff10h]
capture_0068f950_0068ff19:
    MOV EBX,dword ptr [EBP + 0ffffff14h]
capture_0068f950_0068ff1f:
    MOV dword ptr [EBP + 0ffffff24h],EDX
capture_0068f950_0068ff25:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV ESI,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_0068ff2b:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV EDI,dword ptr [EAX + 4]
    POP EAX
capture_0068f950_0068ff31:
    MOV dword ptr [EBP + 0ffffff28h],EBX
capture_0068f950_0068ff37:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV ECX,dword ptr [EAX + 8]
    POP EAX
capture_0068f950_0068ff3d:
    MOV dword ptr [EBP + 0ffffff44h],ESI
capture_0068f950_0068ff43:
    MOV dword ptr [EBP + 0ffffff48h],EDI
capture_0068f950_0068ff49:
    MOV dword ptr [EBP + 0ffffff4ch],ECX
capture_0068f950_0068ff4f:
    FLD dword ptr [EBP + -050h]
capture_0068f950_0068ff52:
    FMUL st(0), ST(2)
capture_0068f950_0068ff54:
    FMUL ST(5), ST(0)
capture_0068f950_0068ff56:
    FSTP dword ptr [EBP + -02ch]
capture_0068f950_0068ff59:
    FXCH ST(4)
capture_0068f950_0068ff5b:
    FSTP dword ptr [EBP + -028h]
capture_0068f950_0068ff5e:
    FLD ST(1)
capture_0068f950_0068ff60:
    FXCH ST(2)
capture_0068f950_0068ff62:
    FMUL st(0), ST(4)
capture_0068f950_0068ff64:
    FLD dword ptr [EBP + -054h]
capture_0068f950_0068ff67:
    FMUL ST(3), ST(0)
capture_0068f950_0068ff69:
    FXCH ST(1)
capture_0068f950_0068ff6b:
    FMUL st(0), ST(6)
capture_0068f950_0068ff6d:
    FXCH ST(3)
capture_0068f950_0068ff6f:
    FSTP dword ptr [EBP + -024h]
capture_0068f950_0068ff72:
    FLD dword ptr [EBP + -03ch]
capture_0068f950_0068ff75:
    FLD ST(0)
capture_0068f950_0068ff77:
    FMULP ST(2), ST(0)
capture_0068f950_0068ff79:
    FXCH ST(2)
capture_0068f950_0068ff7b:
    FMULP ST(1), ST(0)
capture_0068f950_0068ff7d:
    FXCH ST(4)
capture_0068f950_0068ff7f:
    FMULP ST(1), ST(0)
capture_0068f950_0068ff81:
    FLD ST(2)
capture_0068f950_0068ff83:
    FXCH ST(1)
capture_0068f950_0068ff85:
    FST dword ptr [EBP + -020h]
capture_0068f950_0068ff88:
    FMULP ST(1), ST(0)
capture_0068f950_0068ff8a:
    FLD dword ptr [EBP + -028h]
capture_0068f950_0068ff8d:
    FADDP ST(1), ST(0)
capture_0068f950_0068ff8f:
    FLD dword ptr [EBP + -050h]
capture_0068f950_0068ff92:
    FLD ST(0)
capture_0068f950_0068ff94:
    FLD dword ptr [EBP + -030h]
capture_0068f950_0068ff97:
    FMUL ST(1), ST(0)
capture_0068f950_0068ff99:
    FXCH ST(5)
capture_0068f950_0068ff9b:
    FMULP ST(1), ST(0)
capture_0068f950_0068ff9d:
    FLD ST(1)
capture_0068f950_0068ff9f:
    FMUL st(0), ST(7)
capture_0068f950_0068ffa1:
    FXCH ST(5)
capture_0068f950_0068ffa3:
    FMUL dword ptr [EBP + -024h]
capture_0068f950_0068ffa6:
    FADDP ST(3), ST(0)
capture_0068f950_0068ffa8:
    FSUBP ST(2), ST(0)
capture_0068f950_0068ffaa:
    FXCH ST(2)
capture_0068f950_0068ffac:
    FSUBP ST(1), ST(0)
capture_0068f950_0068ffae:
    FSUBRP ST(3), ST(0)
capture_0068f950_0068ffb0:
    FLD dword ptr [EBP + -054h]
capture_0068f950_0068ffb3:
    FLD ST(0)
capture_0068f950_0068ffb5:
    FLD dword ptr [EBP + -03ch]
capture_0068f950_0068ffb8:
    FMUL ST(1), ST(0)
capture_0068f950_0068ffba:
    FXCH ST(1)
capture_0068f950_0068ffbc:
    FSUBP ST(4), ST(0)
capture_0068f950_0068ffbe:
    FXCH ST(3)
capture_0068f950_0068ffc0:
    FDIV st(0), ST(4)
capture_0068f950_0068ffc2:
    FST dword ptr [EBP + -01ch]
capture_0068f950_0068ffc5:
    FSTP dword ptr [EBP + 0fffffec4h]
capture_0068f950_0068ffcb:
    MOV ECX,dword ptr [EBP + 0fffffec4h]
capture_0068f950_0068ffd1:
    FLD dword ptr [EBP + -034h]
capture_0068f950_0068ffd4:
    FCHS
capture_0068f950_0068ffd6:
    FMUL st(0), ST(5)
capture_0068f950_0068ffd8:
    FLD dword ptr [EBP + -030h]
capture_0068f950_0068ffdb:
    FMUL ST(2), ST(0)
capture_0068f950_0068ffdd:
    FXCH ST(2)
capture_0068f950_0068ffdf:
    FADDP ST(1), ST(0)
capture_0068f950_0068ffe1:
    FDIV st(0), ST(4)
capture_0068f950_0068ffe3:
    FXCH ST(1)
capture_0068f950_0068ffe5:
    FMUL ST(2), ST(0)
capture_0068f950_0068ffe7:
    FXCH ST(1)
capture_0068f950_0068ffe9:
    FST dword ptr [EBP + -018h]
capture_0068f950_0068ffec:
    FSTP dword ptr [EBP + 0fffffec8h]
capture_0068f950_0068fff2:
    FLD dword ptr [EBP + -020h]
capture_0068f950_0068fff5:
    FSUBRP ST(2), ST(0)
capture_0068f950_0068fff7:
    FXCH ST(1)
capture_0068f950_0068fff9:
    FDIV st(0), ST(3)
capture_0068f950_0068fffb:
    FST dword ptr [EBP + -020h]
capture_0068f950_0068fffe:
    FSTP dword ptr [EBP + 0fffffecch]
capture_0068f950_00690004:
    FLD dword ptr [EBP + -04ch]
capture_0068f950_00690007:
    FLD ST(0)
capture_0068f950_00690009:
    FCHS
capture_0068f950_0069000b:
    FMUL st(0), ST(5)
capture_0068f950_0069000d:
    FLD dword ptr [EBP + -048h]
capture_0068f950_00690010:
    FLD ST(0)
capture_0068f950_00690012:
    FMUL st(0), ST(5)
capture_0068f950_00690014:
    FADDP ST(2), ST(0)
capture_0068f950_00690016:
    FXCH ST(1)
capture_0068f950_00690018:
    FDIV st(0), ST(5)
capture_0068f950_0069001a:
    FST dword ptr [EBP + -014h]
capture_0068f950_0069001d:
    FSTP dword ptr [EBP + 0fffffed0h]
capture_0068f950_00690023:
    FLD ST(0)
capture_0068f950_00690025:
    FMUL st(0), ST(3)
capture_0068f950_00690027:
    FLD dword ptr [EBP + -038h]
capture_0068f950_0069002a:
    FMUL ST(7), ST(0)
capture_0068f950_0069002c:
    FXCH ST(1)
capture_0068f950_0069002e:
    FSUBP ST(7), ST(0)
capture_0068f950_00690030:
    FXCH ST(5)
capture_0068f950_00690032:
    FDIV ST(6), ST(0)
capture_0068f950_00690034:
    FXCH ST(5)
capture_0068f950_00690036:
    FCHS
capture_0068f950_00690038:
    FMUL ST(4), ST(0)
capture_0068f950_0069003a:
    FXCH ST(6)
capture_0068f950_0069003c:
    FST dword ptr [EBP + 0fffffed4h]
capture_0068f950_00690042:
    FXCH ST(2)
capture_0068f950_00690044:
    FMUL ST(3), ST(0)
capture_0068f950_00690046:
    FXCH ST(3)
capture_0068f950_00690048:
    FADDP ST(4), ST(0)
capture_0068f950_0069004a:
    FXCH ST(3)
capture_0068f950_0069004c:
    FDIV st(0), ST(4)
capture_0068f950_0069004e:
    FST dword ptr [EBP + 0fffffed8h]
capture_0068f950_00690054:
    FLD dword ptr [EBP + -050h]
capture_0068f950_00690057:
    FMUL st(0), ST(4)
capture_0068f950_00690059:
    FLD dword ptr [EBP + -024h]
capture_0068f950_0069005c:
    FSUBRP ST(1), ST(0)
capture_0068f950_0069005e:
    FDIV st(0), ST(5)
capture_0068f950_00690060:
    FST dword ptr [EBP + 0fffffedch]
capture_0068f950_00690066:
    FXCH ST(6)
capture_0068f950_00690068:
    FMUL dword ptr [EBP + -054h]
capture_0068f950_0069006b:
    FLD dword ptr [EBP + -034h]
capture_0068f950_0069006e:
    FMUL ST(5), ST(0)
capture_0068f950_00690070:
    FXCH ST(5)
capture_0068f950_00690072:
    FADDP ST(1), ST(0)
capture_0068f950_00690074:
    FDIV st(0), ST(5)
capture_0068f950_00690076:
    FXCH ST(4)
capture_0068f950_00690078:
    FMULP ST(3), ST(0)
capture_0068f950_0069007a:
    FXCH ST(3)
capture_0068f950_0069007c:
    FST dword ptr [EBP + 0fffffee0h]
capture_0068f950_00690082:
    FLD dword ptr [EBP + -02ch]
capture_0068f950_00690085:
    FSUBRP ST(3), ST(0)
capture_0068f950_00690087:
    FXCH ST(4)
capture_0068f950_00690089:
    FDIVP ST(2), ST(0)
capture_0068f950_0069008b:
    FXCH ST(1)
capture_0068f950_0069008d:
    FST dword ptr [EBP + 0fffffee4h]
capture_0068f950_00690093:
    FLD dword ptr [EBP + -01ch]
capture_0068f950_00690096:
    FCHS
capture_0068f950_00690098:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    FMUL dword ptr [EAX + 0]
    POP EAX
capture_0068f950_0069009e:
    FLD dword ptr [EBP + -014h]
capture_0068f950_006900a1:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    FLD dword ptr [EAX + 4]
    POP EAX
capture_0068f950_006900a7:
    FMUL ST(1), ST(0)
capture_0068f950_006900a9:
    FXCH ST(1)
capture_0068f950_006900ab:
    FSUBP ST(2), ST(0)
capture_0068f950_006900ad:
    FMUL ST(3), ST(0)
capture_0068f950_006900af:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    FLD dword ptr [EAX + 8]
    POP EAX
capture_0068f950_006900b5:
    FMUL ST(7), ST(0)
capture_0068f950_006900b7:
    FXCH ST(7)
capture_0068f950_006900b9:
    FSUBP ST(2), ST(0)
capture_0068f950_006900bb:
    FXCH ST(1)
capture_0068f950_006900bd:
    FSTP dword ptr [EBP + 0fffffee8h]
capture_0068f950_006900c3:
    FXCH ST(4)
capture_0068f950_006900c5:
    FMUL st(0), ST(5)
capture_0068f950_006900c7:
    FXCH ST(3)
capture_0068f950_006900c9:
    FMULP ST(4), ST(0)
capture_0068f950_006900cb:
    FLD dword ptr [EBP + -018h]
capture_0068f950_006900ce:
    FCHS
capture_0068f950_006900d0:
    FXCH ST(1)
capture_0068f950_006900d2:
    FMULP ST(5), ST(0)
capture_0068f950_006900d4:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    FMUL dword ptr [EAX + 0]
    POP EAX
capture_0068f950_006900da:
    FSUBRP ST(1), ST(0)
capture_0068f950_006900dc:
    FSUBRP ST(1), ST(0)
capture_0068f950_006900de:
    FSTP dword ptr [EBP + 0fffffeech]
capture_0068f950_006900e4:
    FLD dword ptr [EBP + -020h]
capture_0068f950_006900e7:
    FCHS
capture_0068f950_006900e9:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    FMUL dword ptr [EAX + 0]
    POP EAX
capture_0068f950_006900ef:
    FSUBRP ST(1), ST(0)
capture_0068f950_006900f1:
    FSUBRP ST(1), ST(0)
capture_0068f950_006900f3:
    FSTP dword ptr [EBP + 0fffffef0h]
capture_0068f950_006900f9:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 12],ECX
    POP EAX
capture_0068f950_006900ff:
    MOV ECX,dword ptr [EBP + 0fffffec8h]
capture_0068f950_00690105:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 16],ECX
    POP EAX
capture_0068f950_0069010b:
    MOV ECX,dword ptr [EBP + 0fffffecch]
capture_0068f950_00690111:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 20],ECX
    POP EAX
capture_0068f950_00690117:
    MOV ECX,dword ptr [EBP + 0fffffed0h]
capture_0068f950_0069011d:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 24],ECX
    POP EAX
capture_0068f950_00690123:
    MOV ECX,dword ptr [EBP + 0fffffed4h]
capture_0068f950_00690129:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 28],ECX
    POP EAX
capture_0068f950_0069012f:
    MOV ECX,dword ptr [EBP + 0fffffed8h]
capture_0068f950_00690135:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 32],ECX
    POP EAX
capture_0068f950_0069013b:
    MOV ECX,dword ptr [EBP + 0fffffedch]
capture_0068f950_00690141:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 36],ECX
    POP EAX
capture_0068f950_00690147:
    MOV ECX,dword ptr [EBP + 0fffffee0h]
capture_0068f950_0069014d:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 40],ECX
    POP EAX
capture_0068f950_00690153:
    MOV ECX,dword ptr [EBP + 0fffffee4h]
capture_0068f950_00690159:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 44],ECX
    POP EAX
capture_0068f950_0069015f:
    MOV ECX,dword ptr [EBP + 0fffffee8h]
capture_0068f950_00690165:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 48],ECX
    POP EAX
capture_0068f950_0069016b:
    MOV ECX,dword ptr [EBP + 0fffffeech]
capture_0068f950_00690171:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 52],ECX
    POP EAX
capture_0068f950_00690177:
    MOV ECX,dword ptr [EBP + 0fffffef0h]
capture_0068f950_0069017d:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 56],ECX
    POP EAX
capture_0068f950_00690183:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 60],EAX
    POP EDX
capture_0068f950_00690188:
    MOV EAX,dword ptr [EBP + 0ffffff2ch]
capture_0068f950_0069018e:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_00690194:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 64],EDX
    POP EAX
capture_0068f950_0069019a:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 68],EBX
    POP EAX
capture_0068f950_006901a0:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 72],EAX
    POP EDX
capture_0068f950_006901a5:
    MOV EAX,dword ptr [EBP + 0ffffff30h]
capture_0068f950_006901ab:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 76],EAX
    POP EDX
capture_0068f950_006901b0:
    MOV EAX,dword ptr [EBP + 0ffffff34h]
capture_0068f950_006901b6:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 80],EAX
    POP EDX
capture_0068f950_006901bb:
    MOV EAX,dword ptr [EBP + 0ffffff38h]
capture_0068f950_006901c1:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 84],EAX
    POP EDX
capture_0068f950_006901c6:
    MOV EAX,dword ptr [EBP + 0ffffff3ch]
capture_0068f950_006901cc:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 88],EAX
    POP EDX
capture_0068f950_006901d1:
    MOV EAX,dword ptr [EBP + 0ffffff40h]
capture_0068f950_006901d7:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 92],EAX
    POP EDX
capture_0068f950_006901dc:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV EAX,[EDX + 8]
    POP EDX
capture_0068f950_006901e1:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 96],ESI
    POP EAX
capture_0068f950_006901e7:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 100],EDI
    POP EAX
capture_0068f950_006901ed:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 104],EAX
    POP EDX
capture_0068f950_006901f2:
    MOV EAX,dword ptr [ECX]
capture_0068f950_006901f4:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    LEA EAX,[EAX + 12]
    XCHG EAX,dword ptr [ESP]
capture_0068f950_006901f9:
    PUSH 02h
capture_0068f950_006901fb:
    CALL dword ptr [EAX + 0100h]
capture_0068f950_00690201:
    PUSH 00h
capture_0068f950_00690203:
    MOV ECX,dword ptr [captureRenderModulesBase]
    LEA ECX,[ECX + 0]
capture_0068f950_00690208:
    CALL capturePrepareModules
capture_0068f950_0069020d:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_00690213:
    MOV EDX,dword ptr [ECX]
capture_0068f950_00690215:
    MOV EAX,dword ptr [EBP + -068h]
capture_0068f950_00690218:
    PUSH 01h
capture_0068f950_0069021a:
    PUSH 00h
capture_0068f950_0069021c:
    PUSH EAX
capture_0068f950_0069021d:
    CALL dword ptr [EDX + 0e0h]
capture_0068f950_00690223:
    TEST EAX,EAX
capture_0068f950_00690225:
    JZ capture_0068f950_00690999
capture_0068f950_0069022b:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_00690231:
    MOV EAX,dword ptr [ECX]
capture_0068f950_00690233:
    CALL dword ptr [EAX + 012ch]
capture_0068f950_00690239:
    TEST EAX,EAX
capture_0068f950_0069023b:
    JZ capture_0068f950_00690599
capture_0068f950_00690241:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_00690247:
    MOV EBX,dword ptr [ECX]
capture_0068f950_00690249:
    XOR EDX,EDX
capture_0068f950_0069024b:
    PUSH 03f800000h
capture_0068f950_00690250:
    MOV EAX,dword ptr [EBP + -044h]
capture_0068f950_00690253:
    PUSH EDX
capture_0068f950_00690254:
    PUSH EAX
capture_0068f950_00690255:
    PUSH EAX
capture_0068f950_00690256:
    PUSH EDX
capture_0068f950_00690257:
    PUSH EDX
capture_0068f950_00690258:
    CALL dword ptr [EBX + 0120h]
capture_0068f950_0069025e:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_00690264:
    MOV EAX,03f800000h
capture_0068f950_00690269:
    MOV EDX,dword ptr [ECX]
capture_0068f950_0069026b:
    PUSH 044fa0000h
capture_0068f950_00690270:
    PUSH 03dcccccdh
capture_0068f950_00690275:
    PUSH EAX
capture_0068f950_00690276:
    PUSH EAX
capture_0068f950_00690277:
    CALL dword ptr [EDX + 0118h]
capture_0068f950_0069027d:
    FLD dword ptr [EBP + 0ffffff40h]
capture_0068f950_00690283:
    FLD ST(0)
capture_0068f950_00690285:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_0069028b:
    FLD dword ptr [EBP + 0ffffff30h]
capture_0068f950_00690291:
    FLD dword ptr [EBP + 0ffffff20h]
capture_0068f950_00690297:
    FLD ST(0)
capture_0068f950_00690299:
    FMUL st(0), ST(2)
capture_0068f950_0069029b:
    FMUL ST(3), ST(0)
capture_0068f950_0069029d:
    FSTP dword ptr [EBP + -014h]
capture_0068f950_006902a0:
    FLD dword ptr [EBP + 0ffffff3ch]
capture_0068f950_006902a6:
    FLD dword ptr [EBP + 0ffffff2ch]
capture_0068f950_006902ac:
    FLD ST(0)
capture_0068f950_006902ae:
    FMUL st(0), ST(2)
capture_0068f950_006902b0:
    FSTP dword ptr [EBP + -018h]
capture_0068f950_006902b3:
    FLD dword ptr [EBP + 0ffffff34h]
capture_0068f950_006902b9:
    FLD ST(0)
capture_0068f950_006902bb:
    FMULP ST(3), ST(0)
capture_0068f950_006902bd:
    FXCH ST(3)
capture_0068f950_006902bf:
    FMULP ST(2), ST(0)
capture_0068f950_006902c1:
    FLD dword ptr [EBP + 0ffffff24h]
capture_0068f950_006902c7:
    FLD ST(0)
capture_0068f950_006902c9:
    FMULP ST(2), ST(0)
capture_0068f950_006902cb:
    FXCH ST(1)
capture_0068f950_006902cd:
    FMUL st(0), ST(6)
capture_0068f950_006902cf:
    FXCH ST(3)
capture_0068f950_006902d1:
    FMULP ST(1), ST(0)
capture_0068f950_006902d3:
    FST dword ptr [EBP + -01ch]
capture_0068f950_006902d6:
    FLD dword ptr [EBP + 0ffffff38h]
capture_0068f950_006902dc:
    FLD ST(0)
capture_0068f950_006902de:
    FMULP ST(2), ST(0)
capture_0068f950_006902e0:
    FXCH ST(1)
capture_0068f950_006902e2:
    FADDP ST(5), ST(0)
capture_0068f950_006902e4:
    FLD dword ptr [EBP + 0ffffff28h]
capture_0068f950_006902ea:
    FLD ST(0)
capture_0068f950_006902ec:
    FMUL st(0), ST(5)
capture_0068f950_006902ee:
    FMULP ST(2), ST(0)
capture_0068f950_006902f0:
    FLD ST(4)
capture_0068f950_006902f2:
    FXCH ST(1)
capture_0068f950_006902f4:
    FMUL dword ptr [EBP + -018h]
capture_0068f950_006902f7:
    FADDP ST(6), ST(0)
capture_0068f950_006902f9:
    FXCH ST(1)
capture_0068f950_006902fb:
    FSUBP ST(5), ST(0)
capture_0068f950_006902fd:
    FXCH ST(2)
capture_0068f950_006902ff:
    FSUBP ST(4), ST(0)
capture_0068f950_00690301:
    FSUBP ST(3), ST(0)
capture_0068f950_00690303:
    FMUL st(0), ST(3)
capture_0068f950_00690305:
    FLD dword ptr [EBP + 0ffffff3ch]
capture_0068f950_0069030b:
    FLD ST(0)
capture_0068f950_0069030d:
    FLD dword ptr [EBP + 0ffffff34h]
capture_0068f950_00690313:
    FMUL ST(1), ST(0)
capture_0068f950_00690315:
    FXCH ST(1)
capture_0068f950_00690317:
    FSUBP ST(3), ST(0)
capture_0068f950_00690319:
    FXCH ST(2)
capture_0068f950_0069031b:
    FDIV st(0), ST(4)
capture_0068f950_0069031d:
    FST dword ptr [EBP + -020h]
capture_0068f950_00690320:
    FSTP dword ptr [EBP + 0fffffe74h]
capture_0068f950_00690326:
    FLD dword ptr [EBP + 0ffffff24h]
capture_0068f950_0069032c:
    FCHS
capture_0068f950_0069032e:
    FMUL st(0), ST(5)
capture_0068f950_00690330:
    FLD dword ptr [EBP + 0ffffff28h]
capture_0068f950_00690336:
    FMUL ST(2), ST(0)
capture_0068f950_00690338:
    FXCH ST(2)
capture_0068f950_0069033a:
    FADDP ST(1), ST(0)
capture_0068f950_0069033c:
    FDIV st(0), ST(4)
capture_0068f950_0069033e:
    FXCH ST(1)
capture_0068f950_00690340:
    FMUL ST(3), ST(0)
capture_0068f950_00690342:
    MOV EAX,dword ptr [EBP + 0fffffe74h]
capture_0068f950_00690348:
    FXCH ST(1)
capture_0068f950_0069034a:
    FST dword ptr [EBP + -024h]
capture_0068f950_0069034d:
    FSTP dword ptr [EBP + 0fffffe78h]
capture_0068f950_00690353:
    FLD dword ptr [EBP + -01ch]
capture_0068f950_00690356:
    FSUBRP ST(3), ST(0)
capture_0068f950_00690358:
    FXCH ST(2)
capture_0068f950_0069035a:
    FDIV st(0), ST(3)
capture_0068f950_0069035c:
    FST dword ptr [EBP + -01ch]
capture_0068f950_0069035f:
    MOV EDX,dword ptr [EBP + 0fffffe78h]
capture_0068f950_00690365:
    FSTP dword ptr [EBP + 0fffffe7ch]
capture_0068f950_0069036b:
    MOV EBX,dword ptr [EBP + 0fffffe7ch]
capture_0068f950_00690371:
    FLD dword ptr [EBP + 0ffffff2ch]
capture_0068f950_00690377:
    FLD ST(0)
capture_0068f950_00690379:
    FCHS
capture_0068f950_0069037b:
    FMUL st(0), ST(5)
capture_0068f950_0069037d:
    FLD dword ptr [EBP + 0ffffff38h]
capture_0068f950_00690383:
    FLD ST(0)
capture_0068f950_00690385:
    FMUL st(0), ST(4)
capture_0068f950_00690387:
    FADDP ST(2), ST(0)
capture_0068f950_00690389:
    FXCH ST(1)
capture_0068f950_0069038b:
    FDIV st(0), ST(5)
capture_0068f950_0069038d:
    FST dword ptr [EBP + -028h]
capture_0068f950_00690390:
    FSTP dword ptr [EBP + 0fffffe80h]
capture_0068f950_00690396:
    FLD ST(0)
capture_0068f950_00690398:
    FMUL st(0), ST(4)
capture_0068f950_0069039a:
    FLD dword ptr [EBP + 0ffffff20h]
capture_0068f950_006903a0:
    FMUL ST(7), ST(0)
capture_0068f950_006903a2:
    FXCH ST(1)
capture_0068f950_006903a4:
    FSUBP ST(7), ST(0)
capture_0068f950_006903a6:
    FXCH ST(5)
capture_0068f950_006903a8:
    FDIV ST(6), ST(0)
capture_0068f950_006903aa:
    FXCH ST(5)
capture_0068f950_006903ac:
    FCHS
capture_0068f950_006903ae:
    FMUL ST(3), ST(0)
capture_0068f950_006903b0:
    FXCH ST(6)
capture_0068f950_006903b2:
    FST dword ptr [EBP + 0fffffe84h]
capture_0068f950_006903b8:
    FXCH ST(2)
capture_0068f950_006903ba:
    FMUL ST(4), ST(0)
capture_0068f950_006903bc:
    FXCH ST(4)
capture_0068f950_006903be:
    FADDP ST(3), ST(0)
capture_0068f950_006903c0:
    FXCH ST(2)
capture_0068f950_006903c2:
    FDIV st(0), ST(4)
capture_0068f950_006903c4:
    MOV ESI,dword ptr [EBP + 0fffffe80h]
capture_0068f950_006903ca:
    MOV EDI,dword ptr [EBP + 0fffffe84h]
capture_0068f950_006903d0:
    FST dword ptr [EBP + 0fffffe88h]
capture_0068f950_006903d6:
    FLD dword ptr [EBP + 0ffffff30h]
capture_0068f950_006903dc:
    FMUL st(0), ST(3)
capture_0068f950_006903de:
    FLD dword ptr [EBP + -018h]
capture_0068f950_006903e1:
    FSUBRP ST(1), ST(0)
capture_0068f950_006903e3:
    FDIV st(0), ST(5)
capture_0068f950_006903e5:
    FST dword ptr [EBP + 0fffffe8ch]
capture_0068f950_006903eb:
    FXCH ST(6)
capture_0068f950_006903ed:
    FMUL dword ptr [EBP + 0ffffff3ch]
capture_0068f950_006903f3:
    FLD dword ptr [EBP + 0ffffff24h]
capture_0068f950_006903f9:
    FMUL ST(4), ST(0)
capture_0068f950_006903fb:
    FXCH ST(4)
capture_0068f950_006903fd:
    FADDP ST(1), ST(0)
capture_0068f950_006903ff:
    FDIV st(0), ST(5)
capture_0068f950_00690401:
    FXCH ST(3)
capture_0068f950_00690403:
    FMULP ST(4), ST(0)
capture_0068f950_00690405:
    FXCH ST(2)
capture_0068f950_00690407:
    FST dword ptr [EBP + 0fffffe90h]
capture_0068f950_0069040d:
    FLD dword ptr [EBP + -014h]
capture_0068f950_00690410:
    FSUBRP ST(4), ST(0)
capture_0068f950_00690412:
    FXCH ST(4)
capture_0068f950_00690414:
    FDIVP ST(3), ST(0)
capture_0068f950_00690416:
    FXCH ST(2)
capture_0068f950_00690418:
    FST dword ptr [EBP + 0fffffe94h]
capture_0068f950_0069041e:
    FLD dword ptr [EBP + 0ffffff48h]
capture_0068f950_00690424:
    FLD dword ptr [EBP + -020h]
capture_0068f950_00690427:
    FCHS
capture_0068f950_00690429:
    FXCH ST(1)
capture_0068f950_0069042b:
    FMUL ST(4), ST(0)
capture_0068f950_0069042d:
    FXCH ST(1)
capture_0068f950_0069042f:
    FMUL dword ptr [EBP + 0ffffff44h]
capture_0068f950_00690435:
    FLD dword ptr [EBP + -028h]
capture_0068f950_00690438:
    FMUL st(0), ST(2)
capture_0068f950_0069043a:
    FSUBP ST(1), ST(0)
capture_0068f950_0069043c:
    FXCH ST(3)
capture_0068f950_0069043e:
    FMULP ST(1), ST(0)
capture_0068f950_00690440:
    FLD dword ptr [EBP + 0ffffff4ch]
capture_0068f950_00690446:
    FMUL ST(6), ST(0)
capture_0068f950_00690448:
    FXCH ST(6)
capture_0068f950_0069044a:
    FSUBP ST(3), ST(0)
capture_0068f950_0069044c:
    FXCH ST(2)
capture_0068f950_0069044e:
    FSTP dword ptr [EBP + 0fffffe98h]
capture_0068f950_00690454:
    FXCH ST(3)
capture_0068f950_00690456:
    FMUL st(0), ST(4)
capture_0068f950_00690458:
    FXCH ST(3)
capture_0068f950_0069045a:
    FMULP ST(4), ST(0)
capture_0068f950_0069045c:
    FLD dword ptr [EBP + -024h]
capture_0068f950_0069045f:
    FCHS
capture_0068f950_00690461:
    FMUL dword ptr [EBP + 0ffffff44h]
capture_0068f950_00690467:
    FSUBRP ST(2), ST(0)
capture_0068f950_00690469:
    FXCH ST(2)
capture_0068f950_0069046b:
    FSUBP ST(1), ST(0)
capture_0068f950_0069046d:
    FSTP dword ptr [EBP + 0fffffe9ch]
capture_0068f950_00690473:
    FLD dword ptr [EBP + -01ch]
capture_0068f950_00690476:
    FCHS
capture_0068f950_00690478:
    FMUL dword ptr [EBP + 0ffffff44h]
capture_0068f950_0069047e:
    FSUBRP ST(1), ST(0)
capture_0068f950_00690480:
    FSUBRP ST(1), ST(0)
capture_0068f950_00690482:
    FSTP dword ptr [EBP + 0fffffea0h]
capture_0068f950_00690488:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 12],EAX
    POP EDX
capture_0068f950_0069048d:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 16],EDX
    POP EAX
capture_0068f950_00690493:
    MOV EAX,dword ptr [EBP + 0fffffe88h]
capture_0068f950_00690499:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 20],EBX
    POP EAX
capture_0068f950_0069049f:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 24],ESI
    POP EAX
capture_0068f950_006904a5:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    MOV dword ptr [EAX + 28],EDI
    POP EAX
capture_0068f950_006904ab:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 32],EAX
    POP EDX
capture_0068f950_006904b0:
    MOV EAX,dword ptr [EBP + 0fffffe8ch]
capture_0068f950_006904b6:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 36],EAX
    POP EDX
capture_0068f950_006904bb:
    MOV EAX,dword ptr [EBP + 0fffffe90h]
capture_0068f950_006904c1:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 40],EAX
    POP EDX
capture_0068f950_006904c6:
    MOV EAX,dword ptr [EBP + 0fffffe94h]
capture_0068f950_006904cc:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 44],EAX
    POP EDX
capture_0068f950_006904d1:
    MOV EAX,dword ptr [EBP + 0fffffe98h]
capture_0068f950_006904d7:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 48],EAX
    POP EDX
capture_0068f950_006904dc:
    MOV EAX,dword ptr [EBP + 0fffffe9ch]
capture_0068f950_006904e2:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 52],EAX
    POP EDX
capture_0068f950_006904e7:
    MOV EAX,dword ptr [EBP + 0fffffea0h]
capture_0068f950_006904ed:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 56],EAX
    POP EDX
capture_0068f950_006904f2:
    MOV EAX,dword ptr [EBP + 0ffffff20h]
capture_0068f950_006904f8:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 60],EAX
    POP EDX
capture_0068f950_006904fd:
    MOV EAX,dword ptr [EBP + 0ffffff24h]
capture_0068f950_00690503:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 64],EAX
    POP EDX
capture_0068f950_00690508:
    MOV EAX,dword ptr [EBP + 0ffffff28h]
capture_0068f950_0069050e:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 68],EAX
    POP EDX
capture_0068f950_00690513:
    MOV EAX,dword ptr [EBP + 0ffffff2ch]
capture_0068f950_00690519:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 72],EAX
    POP EDX
capture_0068f950_0069051e:
    MOV EAX,dword ptr [EBP + 0ffffff30h]
capture_0068f950_00690524:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 76],EAX
    POP EDX
capture_0068f950_00690529:
    MOV EAX,dword ptr [EBP + 0ffffff34h]
capture_0068f950_0069052f:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 80],EAX
    POP EDX
capture_0068f950_00690534:
    MOV EAX,dword ptr [EBP + 0ffffff38h]
capture_0068f950_0069053a:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 84],EAX
    POP EDX
capture_0068f950_0069053f:
    MOV EAX,dword ptr [EBP + 0ffffff3ch]
capture_0068f950_00690545:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 88],EAX
    POP EDX
capture_0068f950_0069054a:
    MOV EAX,dword ptr [EBP + 0ffffff40h]
capture_0068f950_00690550:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 92],EAX
    POP EDX
capture_0068f950_00690555:
    MOV EAX,dword ptr [EBP + 0ffffff44h]
capture_0068f950_0069055b:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 96],EAX
    POP EDX
capture_0068f950_00690560:
    MOV EAX,dword ptr [EBP + 0ffffff48h]
capture_0068f950_00690566:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 100],EAX
    POP EDX
capture_0068f950_0069056b:
    MOV EAX,dword ptr [EBP + 0ffffff4ch]
capture_0068f950_00690571:
    PUSH EDX
    MOV EDX,dword ptr [captureCameraBase]
    MOV [EDX + 104],EAX
    POP EDX
capture_0068f950_00690576:
    MOV EAX,dword ptr [ECX]
capture_0068f950_00690578:
    PUSH EAX
    MOV EAX,dword ptr [captureCameraBase]
    LEA EAX,[EAX + 12]
    XCHG EAX,dword ptr [ESP]
capture_0068f950_0069057d:
    PUSH 02h
capture_0068f950_0069057f:
    CALL dword ptr [EAX + 0100h]
capture_0068f950_00690585:
    MOV ECX,dword ptr [captureRenderModulesBase]
    LEA ECX,[ECX + 0]
capture_0068f950_0069058a:
    CALL captureBeforeModules
capture_0068f950_0069058f:
    MOV ECX,dword ptr [captureRenderModulesBase]
    LEA ECX,[ECX + 0]
capture_0068f950_00690594:
    CALL captureDrawModules
capture_0068f950_00690599:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_0069059f:
    MOV EAX,dword ptr [ECX]
capture_0068f950_006905a1:
    CALL dword ptr [EAX + 0130h]
capture_0068f950_006905a7:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_006905ad:
    MOV EAX,dword ptr [ECX]
capture_0068f950_006905af:
    CALL dword ptr [EAX + 0e4h]
capture_0068f950_006905b5:
    MOV ECX,dword ptr [EBP + -068h]
capture_0068f950_006905b8:
    MOV EAX,dword ptr [ECX]
capture_0068f950_006905ba:
    XOR EBX,EBX
capture_0068f950_006905bc:
    PUSH EBX
capture_0068f950_006905bd:
    MOV EDX,dword ptr [EBP + -044h]
capture_0068f950_006905c0:
    MOV ESI,dword ptr [EBP + -074h]
capture_0068f950_006905c3:
    PUSH EDX
capture_0068f950_006905c4:
    MOV EDI,dword ptr [EBP + -05ch]
capture_0068f950_006905c7:
    PUSH EDX
capture_0068f950_006905c8:
    PUSH EBX
capture_0068f950_006905c9:
    PUSH EBX
capture_0068f950_006905ca:
    PUSH ESI
capture_0068f950_006905cb:
    PUSH EDI
capture_0068f950_006905cc:
    CALL dword ptr [EAX + 054h]
capture_0068f950_006905cf:
    TEST EAX,EAX
capture_0068f950_006905d1:
    JZ capture_0068f950_00690616
capture_0068f950_006905d3:
    XOR ESI,ESI
capture_0068f950_006905d5:
    MOV EAX,dword ptr [EBP + -044h]
capture_0068f950_006905d8:
    TEST EAX,EAX
capture_0068f950_006905da:
    JLE capture_0068f950_00690826
capture_0068f950_006905e0:
    MOV EBX,dword ptr [EBP + -040h]
capture_0068f950_006905e3:
    IMUL EBX,dword ptr [EBP + -064h]
capture_0068f950_006905e7:
    ADD EBX,dword ptr [EBP + -070h]
capture_0068f950_006905ea:
    MOV ECX,ESI
capture_0068f950_006905ec:
    MOV EDX,ESI
capture_0068f950_006905ee:
    MOV EAX,dword ptr [EBP + -058h]
capture_0068f950_006905f1:
    IMUL ECX,dword ptr [EBP + -06ch]
capture_0068f950_006905f5:
    ADD ECX,EBX
capture_0068f950_006905f7:
    IMUL EDX,dword ptr [EBP + -064h]
capture_0068f950_006905fb:
    ADD EDX,dword ptr [EBP + -05ch]
capture_0068f950_006905fe:
    PUSH EAX
capture_0068f950_006905ff:
    PUSH EDX
capture_0068f950_00690600:
    PUSH ECX
capture_0068f950_00690601:
    CALL captureMoveMemory
capture_0068f950_00690606:
    ADD ESP,0ch
capture_0068f950_00690609:
    INC ESI
capture_0068f950_0069060a:
    MOV EAX,dword ptr [EBP + -044h]
capture_0068f950_0069060d:
    CMP ESI,EAX
capture_0068f950_0069060f:
    JL capture_0068f950_006905ea
capture_0068f950_00690611:
    JMP capture_0068f950_00690826
capture_0068f950_00690616:
    MOV EAX,dword ptr [EBP + -040h]
capture_0068f950_00690619:
    INC EAX
capture_0068f950_0069061a:
    CMP EAX,06h
capture_0068f950_0069061d:
    MOV dword ptr [EBP + -040h],EAX
capture_0068f950_00690620:
    JL capture_0068f950_0068fcf6
capture_0068f950_00690626:
    MOV EDX,dword ptr [EBP + 0fffffeach]
capture_0068f950_0069062c:
    TEST EDX,EDX
capture_0068f950_0069062e:
    JZ capture_0068f950_0069081c
capture_0068f950_00690634:
    CMP dword ptr [EBP + 0fffffea8h],00h
capture_0068f950_0069063b:
    JLE capture_0068f950_0069081c
capture_0068f950_00690641:
    LEA EAX,[EBP + 0fffffe20h]
capture_0068f950_00690647:
    MOV ECX,dword ptr [stringAllocator]
capture_0068f950_0069064d:
    MOV dword ptr [EBP + 0fffffe30h],EAX
capture_0068f950_00690653:
    MOV dword ptr [EBP + 0fffffe34h],0100h
capture_0068f950_0069065d:
    MOV dword ptr [EBP + 0fffffe38h],offset captureText009f9b5c
capture_0068f950_00690667:
    MOV dword ptr [EBP + 0fffffe3ch],EDX
capture_0068f950_0069066d:
    MOV dword ptr [EBP + 0fffffe40h],offset captureText009cb68c
capture_0068f950_00690677:
    XOR EDX,EDX
capture_0068f950_00690679:
    MOV dword ptr [EBP + 0fffffe28h],EDX
capture_0068f950_0069067f:
    MOV dword ptr [EBP + 0fffffe24h],EDX
capture_0068f950_00690685:
    MOV dword ptr [EBP + 0fffffe20h],EDX
capture_0068f950_0069068b:
    MOV dword ptr [EBP + 0fffffe2ch],ECX
capture_0068f950_00690691:
    MOV dword ptr [EBP + 0fffffe64h],01h
capture_0068f950_0069069b:
    MOV dword ptr [EBP + -04h],09h
capture_0068f950_006906a2:
    MOV ESI,dword ptr [EBP + 0fffffe30h]
capture_0068f950_006906a8:
    CMP dword ptr [ESI],00h
capture_0068f950_006906ab:
    JLE capture_0068f950_006906b6
capture_0068f950_006906ad:
    MOV dword ptr [ESI + 04h],01h
capture_0068f950_006906b4:
    JMP capture_0068f950_006906e8
capture_0068f950_006906b6:
    MOV ECX,dword ptr [ESI + 0ch]
capture_0068f950_006906b9:
    MOV EAX,dword ptr [ECX]
capture_0068f950_006906bb:
    MOV dword ptr [EBP + -074h],ECX
capture_0068f950_006906be:
    PUSH 01h
capture_0068f950_006906c0:
    PUSH dword ptr [ESI + 08h]
capture_0068f950_006906c3:
    CALL dword ptr [EAX + 020h]
capture_0068f950_006906c6:
    MOV EBX,EAX
capture_0068f950_006906c8:
    MOV ECX,dword ptr [EBP + -074h]
capture_0068f950_006906cb:
    MOV EDX,dword ptr [ECX]
capture_0068f950_006906cd:
    PUSH EBX
capture_0068f950_006906ce:
    CALL dword ptr [EDX + 08h]
capture_0068f950_006906d1:
    TEST EBX,EBX
capture_0068f950_006906d3:
    JZ capture_0068f950_0069080d
capture_0068f950_006906d9:
    MOV dword ptr [ESI + 04h],01h
capture_0068f950_006906e0:
    SHR EAX,00h
capture_0068f950_006906e3:
    MOV dword ptr [ESI],EAX
capture_0068f950_006906e5:
    MOV dword ptr [ESI + 08h],EBX
capture_0068f950_006906e8:
    MOV EAX,dword ptr [EBP + 0fffffe30h]
capture_0068f950_006906ee:
    MOV EDX,dword ptr [EAX + 08h]
capture_0068f950_006906f1:
    LEA EBX,[EBP + 0fffffe3ch]
capture_0068f950_006906f7:
    MOV byte ptr [EDX],00h
capture_0068f950_006906fa:
    MOV ECX,dword ptr [EBP + 0fffffe30h]
capture_0068f950_00690700:
    PUSH EBX
capture_0068f950_00690701:
    PUSH dword ptr [EBP + 0fffffe38h]
capture_0068f950_00690707:
    PUSH dword ptr [EBP + 0fffffe34h]
capture_0068f950_0069070d:
    CALL captureFormat
capture_0068f950_00690712:
    MOV dword ptr [EBP + -04h],0ah
capture_0068f950_00690719:
    MOV ECX,dword ptr [EBP + 0fffffe28h]
capture_0068f950_0069071f:
    TEST ECX,ECX
capture_0068f950_00690721:
    JZ capture_0068f950_00690803
capture_0068f950_00690727:
    CMP dword ptr [EBP + 0fffffe24h],00h
capture_0068f950_0069072e:
    JLE capture_0068f950_00690803
capture_0068f950_00690734:
    MOV EBX,dword ptr [EBP + -044h]
capture_0068f950_00690737:
    LEA ESI,[EBX + EBX*01h]
capture_0068f950_0069073a:
    ADD ESI,EBX
capture_0068f950_0069073c:
    ADD ESI,ESI
capture_0068f950_0069073e:
    MOV EAX,dword ptr [EBP + -06ch]
capture_0068f950_00690741:
    PUSH EAX
capture_0068f950_00690742:
    MOV EDX,dword ptr [EBP + -070h]
capture_0068f950_00690745:
    PUSH EBX
capture_0068f950_00690746:
    PUSH ESI
capture_0068f950_00690747:
    CALL captureTga
capture_0068f950_0069074c:
    LEA EAX,[EBP + 0fffffe20h]
capture_0068f950_00690752:
    MOV dword ptr [EBP + 0fffffe60h],EAX
capture_0068f950_00690758:
    MOV dword ptr [EBP + -04h],0bh
capture_0068f950_0069075f:
    MOV dword ptr [EBP + -04h],04h
capture_0068f950_00690766:
    MOV EAX,dword ptr [EBP + 0fffffe28h]
capture_0068f950_0069076c:
    TEST EAX,EAX
capture_0068f950_0069076e:
    JZ capture_0068f950_0069077c
capture_0068f950_00690770:
    MOV ECX,dword ptr [EBP + 0fffffe2ch]
capture_0068f950_00690776:
    MOV EDX,dword ptr [ECX]
capture_0068f950_00690778:
    PUSH EAX
capture_0068f950_00690779:
    CALL dword ptr [EDX + 024h]
capture_0068f950_0069077c:
    MOV ECX,dword ptr [EBP + -070h]
capture_0068f950_0069077f:
    CALL captureFreeAny
capture_0068f950_00690784:
    MOV ECX,dword ptr [EBP + -05ch]
capture_0068f950_00690787:
    CALL captureFreeAny
capture_0068f950_0069078c:
    MOV ECX,dword ptr [EBP + -068h]
capture_0068f950_0069078f:
    MOV EAX,dword ptr [ECX]
capture_0068f950_00690791:
    CALL dword ptr [EAX + 04h]
capture_0068f950_00690794:
    MOV EAX,dword ptr [EBP + 0fffffeach]
capture_0068f950_0069079a:
    TEST EAX,EAX
capture_0068f950_0069079c:
    JZ capture_0068f950_006907fc
capture_0068f950_0069079e:
    CMP dword ptr [EBP + 0fffffea8h],00h
capture_0068f950_006907a5:
    JLE capture_0068f950_006907fc
capture_0068f950_006907a7:
    PUSH EAX
capture_0068f950_006907a8:
    PUSH offset captureText009f9b68
capture_0068f950_006907ad:
    CALL captureConsole
capture_0068f950_006907b2:
    ADD ESP,08h
capture_0068f950_006907b5:
    LEA EAX,[EBP + 0fffffea4h]
capture_0068f950_006907bb:
    MOV dword ptr [EBP + 0fffffe58h],EAX
capture_0068f950_006907c1:
    MOV dword ptr [EBP + -04h],0ch
capture_0068f950_006907c8:
    MOV dword ptr [EBP + -04h],0ffffffffh
capture_0068f950_006907cf:
    MOV EAX,dword ptr [EBP + 0fffffeach]
capture_0068f950_006907d5:
    TEST EAX,EAX
capture_0068f950_006907d7:
    JZ capture_0068f950_006907e5
capture_0068f950_006907d9:
    MOV ECX,dword ptr [EBP + 0fffffeb0h]
capture_0068f950_006907df:
    MOV EDX,dword ptr [ECX]
capture_0068f950_006907e1:
    PUSH EAX
capture_0068f950_006907e2:
    CALL dword ptr [EDX + 024h]
capture_0068f950_006907e5:
    MOV EDI,dword ptr [EBP + -080h]
capture_0068f950_006907e8:
    MOV ESI,dword ptr [EBP + -07ch]
capture_0068f950_006907eb:
    MOV EBX,dword ptr [EBP + -078h]
capture_0068f950_006907ee:
    MOV ECX,dword ptr [EBP + -0ch]
capture_0068f950_006907f1:
    MOV dword ptr FS:[00h],ECX
capture_0068f950_006907f8:
    MOV ESP,EBP
capture_0068f950_006907fa:
    POP EBP
capture_0068f950_006907fb:
    RET
capture_0068f950_006907fc:
    MOV EAX,offset captureText009bc520
capture_0068f950_00690801:
    JMP capture_0068f950_006907a7
capture_0068f950_00690803:
    MOV ECX,offset captureText009bc520
capture_0068f950_00690808:
    JMP capture_0068f950_00690734
capture_0068f950_0069080d:
    MOV dword ptr [EBP + 0fffffe64h],00h
capture_0068f950_00690817:
    JMP capture_0068f950_00690712
capture_0068f950_0069081c:
    MOV EDX,offset captureText009bc520
capture_0068f950_00690821:
    JMP capture_0068f950_00690641
capture_0068f950_00690826:
    MOV EDX,dword ptr [EBP + 0fffffeach]
capture_0068f950_0069082c:
    TEST EDX,EDX
capture_0068f950_0069082e:
    JZ capture_0068f950_0069098f
capture_0068f950_00690834:
    CMP dword ptr [EBP + 0fffffea8h],00h
capture_0068f950_0069083b:
    JLE capture_0068f950_0069098f
capture_0068f950_00690841:
    LEA EAX,[EBP + 0fffffeb4h]
capture_0068f950_00690847:
    MOV EDI,dword ptr [stringAllocator]
capture_0068f950_0069084d:
    XOR ESI,ESI
capture_0068f950_0069084f:
    MOV dword ptr [EBP + 0fffffef8h],EAX
capture_0068f950_00690855:
    MOV dword ptr [EBP + 0fffffefch],0100h
capture_0068f950_0069085f:
    MOV dword ptr [EBP + 0ffffff00h],offset captureText009f9b5c
capture_0068f950_00690869:
    MOV dword ptr [EBP + 0ffffff04h],EDX
capture_0068f950_0069086f:
    MOV EDX,dword ptr [EBP + -040h]
capture_0068f950_00690872:
    MOV ECX,dword ptr [EDX*04h + captureFaceNames]
capture_0068f950_00690879:
    MOV dword ptr [EBP + 0ffffff08h],ECX
capture_0068f950_0069087f:
    MOV dword ptr [EBP + 0fffffebch],ESI
capture_0068f950_00690885:
    MOV dword ptr [EBP + 0fffffeb8h],ESI
capture_0068f950_0069088b:
    MOV dword ptr [EBP + 0fffffeb4h],ESI
capture_0068f950_00690891:
    MOV dword ptr [EBP + 0fffffec0h],EDI
capture_0068f950_00690897:
    MOV dword ptr [EBP + 0ffffff1ch],01h
capture_0068f950_006908a1:
    MOV dword ptr [EBP + -04h],06h
capture_0068f950_006908a8:
    MOV ESI,dword ptr [EBP + 0fffffef8h]
capture_0068f950_006908ae:
    CMP dword ptr [ESI],00h
capture_0068f950_006908b1:
    JLE capture_0068f950_006908bc
capture_0068f950_006908b3:
    MOV dword ptr [ESI + 04h],01h
capture_0068f950_006908ba:
    JMP capture_0068f950_006908ee
capture_0068f950_006908bc:
    MOV ECX,dword ptr [ESI + 0ch]
capture_0068f950_006908bf:
    MOV EAX,dword ptr [ECX]
capture_0068f950_006908c1:
    MOV dword ptr [EBP + -060h],ECX
capture_0068f950_006908c4:
    PUSH 01h
capture_0068f950_006908c6:
    PUSH dword ptr [ESI + 08h]
capture_0068f950_006908c9:
    CALL dword ptr [EAX + 020h]
capture_0068f950_006908cc:
    MOV EBX,EAX
capture_0068f950_006908ce:
    MOV ECX,dword ptr [EBP + -060h]
capture_0068f950_006908d1:
    MOV EDX,dword ptr [ECX]
capture_0068f950_006908d3:
    PUSH EBX
capture_0068f950_006908d4:
    CALL dword ptr [EDX + 08h]
capture_0068f950_006908d7:
    TEST EBX,EBX
capture_0068f950_006908d9:
    JZ capture_0068f950_00690983
capture_0068f950_006908df:
    MOV dword ptr [ESI + 04h],01h
capture_0068f950_006908e6:
    SHR EAX,00h
capture_0068f950_006908e9:
    MOV dword ptr [ESI],EAX
capture_0068f950_006908eb:
    MOV dword ptr [ESI + 08h],EBX
capture_0068f950_006908ee:
    MOV EAX,dword ptr [EBP + 0fffffef8h]
capture_0068f950_006908f4:
    MOV EDX,dword ptr [EAX + 08h]
capture_0068f950_006908f7:
    LEA EBX,[EBP + 0ffffff04h]
capture_0068f950_006908fd:
    MOV byte ptr [EDX],00h
capture_0068f950_00690900:
    MOV ECX,dword ptr [EBP + 0fffffef8h]
capture_0068f950_00690906:
    PUSH EBX
capture_0068f950_00690907:
    PUSH dword ptr [EBP + 0ffffff00h]
capture_0068f950_0069090d:
    PUSH dword ptr [EBP + 0fffffefch]
capture_0068f950_00690913:
    CALL captureFormat
capture_0068f950_00690918:
    MOV dword ptr [EBP + -04h],07h
capture_0068f950_0069091f:
    MOV ECX,dword ptr [EBP + 0fffffebch]
capture_0068f950_00690925:
    TEST ECX,ECX
capture_0068f950_00690927:
    JZ capture_0068f950_0069097c
capture_0068f950_00690929:
    CMP dword ptr [EBP + 0fffffeb8h],00h
capture_0068f950_00690930:
    JLE capture_0068f950_0069097c
capture_0068f950_00690932:
    MOV EAX,dword ptr [EBP + -074h]
capture_0068f950_00690935:
    MOV EBX,dword ptr [EBP + -044h]
capture_0068f950_00690938:
    PUSH EAX
capture_0068f950_00690939:
    MOV EDX,dword ptr [EBP + -05ch]
capture_0068f950_0069093c:
    PUSH EBX
capture_0068f950_0069093d:
    PUSH EBX
capture_0068f950_0069093e:
    CALL captureTga
capture_0068f950_00690943:
    LEA EAX,[EBP + 0fffffeb4h]
capture_0068f950_00690949:
    MOV dword ptr [EBP + 0ffffff18h],EAX
capture_0068f950_0069094f:
    MOV dword ptr [EBP + -04h],08h
capture_0068f950_00690956:
    MOV dword ptr [EBP + -04h],04h
capture_0068f950_0069095d:
    MOV EAX,dword ptr [EBP + 0fffffebch]
capture_0068f950_00690963:
    TEST EAX,EAX
capture_0068f950_00690965:
    JZ capture_0068f950_00690616
capture_0068f950_0069096b:
    MOV ECX,dword ptr [EBP + 0fffffec0h]
capture_0068f950_00690971:
    MOV EDX,dword ptr [ECX]
capture_0068f950_00690973:
    PUSH EAX
capture_0068f950_00690974:
    CALL dword ptr [EDX + 024h]
capture_0068f950_00690977:
    JMP capture_0068f950_00690616
capture_0068f950_0069097c:
    MOV ECX,offset captureText009bc520
capture_0068f950_00690981:
    JMP capture_0068f950_00690932
capture_0068f950_00690983:
    MOV dword ptr [EBP + 0ffffff1ch],00h
capture_0068f950_0069098d:
    JMP capture_0068f950_00690918
capture_0068f950_0069098f:
    MOV EDX,offset captureText009bc520
capture_0068f950_00690994:
    JMP capture_0068f950_00690841
capture_0068f950_00690999:
    MOV ECX,offset captureText009f9a58
capture_0068f950_0069099e:
    MOV EDX,02afh
capture_0068f950_006909a3:
    CALL captureDiagnostic
capture_0068f950_006909a8:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_006909ae:
    MOV EAX,dword ptr [ECX]
capture_0068f950_006909b0:
    CALL dword ptr [EAX + 010h]
capture_0068f950_006909b3:
    PUSH EAX
capture_0068f950_006909b4:
    PUSH offset captureText009be0b8
capture_0068f950_006909b9:
    CALL captureFatal
capture_0068f950_006909be:
    ADD ESP,08h
capture_0068f950_006909c1:
    JMP capture_0068f950_0069022b
capture_0068f950_006909c6:
    FSTP ST(0)
capture_0068f950_006909c8:
    FSTP ST(0)
capture_0068f950_006909ca:
    FLD dword ptr [captureConstant009041b0]
capture_0068f950_006909d0:
    XOR EDX,EDX
capture_0068f950_006909d2:
    FLD dword ptr [captureConstant009041b0]
capture_0068f950_006909d8:
    FSTP dword ptr [EBP + -048h]
capture_0068f950_006909db:
    MOV dword ptr [EBP + 0ffffff38h],EDX
capture_0068f950_006909e1:
    FLD dword ptr [captureConstant009041ac]
capture_0068f950_006909e7:
    FSTP dword ptr [EBP + -054h]
capture_0068f950_006909ea:
    MOV dword ptr [EBP + 0ffffff3ch],EAX
capture_0068f950_006909f0:
    MOV dword ptr [EBP + 0ffffff40h],EDX
capture_0068f950_006909f6:
    FLD dword ptr [captureConstant009041b0]
capture_0068f950_006909fc:
    FSTP dword ptr [EBP + -04ch]
capture_0068f950_006909ff:
    MOV dword ptr [EBP + 0ffffff2ch],EDX
capture_0068f950_00690a05:
    FLD dword ptr [captureConstant009041b0]
capture_0068f950_00690a0b:
    FSTP dword ptr [EBP + -050h]
capture_0068f950_00690a0e:
    MOV dword ptr [EBP + 0ffffff30h],EDX
capture_0068f950_00690a14:
    FLD dword ptr [captureConstant009041b4]
capture_0068f950_00690a1a:
    MOV dword ptr [EBP + 0ffffff34h],0bf800000h
capture_0068f950_00690a24:
    JMP capture_0068f950_0068fea1
capture_0068f950_00690a29:
    FSTP ST(0)
capture_0068f950_00690a2b:
    FSTP ST(0)
capture_0068f950_00690a2d:
    MOV dword ptr [EBP + 0ffffff30h],EAX
capture_0068f950_00690a33:
    XOR EAX,EAX
capture_0068f950_00690a35:
    FLD dword ptr [captureConstant009041b4]
capture_0068f950_00690a3b:
    FSTP dword ptr [EBP + -048h]
capture_0068f950_00690a3e:
    MOV dword ptr [EBP + 0ffffff38h],0bf800000h
capture_0068f950_00690a48:
    FLD dword ptr [captureConstant009041b0]
capture_0068f950_00690a4e:
    FLD dword ptr [captureConstant009041b0]
capture_0068f950_00690a54:
    FSTP dword ptr [EBP + -054h]
capture_0068f950_00690a57:
    MOV dword ptr [EBP + 0ffffff3ch],EAX
capture_0068f950_00690a5d:
    MOV dword ptr [EBP + 0ffffff40h],EAX
capture_0068f950_00690a63:
    FLD dword ptr [EBP + 0ffffff2ch]
capture_0068f950_00690a69:
    FSTP dword ptr [EBP + -04ch]
capture_0068f950_00690a6c:
    FLD dword ptr [EBP + 0ffffff34h]
capture_0068f950_00690a72:
    JMP capture_0068f950_0068fea1
capture_0068f950_00690a77:
    FSTP ST(0)
capture_0068f950_00690a79:
    FSTP ST(0)
capture_0068f950_00690a7b:
    MOV dword ptr [EBP + 0ffffff30h],EAX
capture_0068f950_00690a81:
    FLD dword ptr [captureConstant009041ac]
capture_0068f950_00690a87:
    FSTP dword ptr [EBP + -048h]
capture_0068f950_00690a8a:
    MOV dword ptr [EBP + 0ffffff38h],EAX
capture_0068f950_00690a90:
    FLD dword ptr [captureConstant009041b0]
capture_0068f950_00690a96:
    XOR EAX,EAX
capture_0068f950_00690a98:
    FLD dword ptr [captureConstant009041b0]
capture_0068f950_00690a9e:
    FSTP dword ptr [EBP + -054h]
capture_0068f950_00690aa1:
    MOV dword ptr [EBP + 0ffffff3ch],EAX
capture_0068f950_00690aa7:
    MOV dword ptr [EBP + 0ffffff40h],EAX
capture_0068f950_00690aad:
    FLD dword ptr [EBP + 0ffffff2ch]
capture_0068f950_00690ab3:
    FSTP dword ptr [EBP + -04ch]
capture_0068f950_00690ab6:
    FLD dword ptr [EBP + 0ffffff34h]
capture_0068f950_00690abc:
    JMP capture_0068f950_0068fea1
capture_0068f950_00690ac1:
    MOV ECX,offset captureText009f9a58
capture_0068f950_00690ac6:
    MOV EDX,0289h
capture_0068f950_00690acb:
    CALL captureDiagnostic
capture_0068f950_00690ad0:
    PUSH EAX
    MOV EAX,dword ptr [captureDriverCell]
    MOV ECX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_00690ad6:
    MOV EAX,dword ptr [ECX]
capture_0068f950_00690ad8:
    CALL dword ptr [EAX + 010h]
capture_0068f950_00690adb:
    PUSH EAX
capture_0068f950_00690adc:
    PUSH offset captureText009be0b8
capture_0068f950_00690ae1:
    CALL captureFatal
capture_0068f950_00690ae6:
    ADD ESP,08h
capture_0068f950_00690ae9:
    JMP capture_0068f950_0068fc82
capture_0068f950_00690aee:
    MOV dword ptr [EBP + 0fffffe68h],00h
capture_0068f950_00690af8:
    JMP capture_0068f950_0068fbae
capture_0068f950_00690afd:
    PUSH EAX
    MOV EAX,dword ptr [captureCubeCounterCell]
    MOV EDX,dword ptr [EAX + 0]
    POP EAX
capture_0068f950_00690b03:
    INC EDX
capture_0068f950_00690b04:
    PUSH EAX
    MOV EAX,dword ptr [captureCubeCounterCell]
    MOV dword ptr [EAX + 0],EDX
    POP EAX
capture_0068f950_00690b0a:
    JMP capture_0068f950_0068f980
capture_0068f950_00690b0f:
    MOV ECX,offset captureText009bc520
capture_0068f950_00690b14:
    JMP capture_0068f950_0068fa7c
capture_0068f950_00690b19:
    MOV dword ptr [EBP + 0ffffff7ch],00h
capture_0068f950_00690b23:
    JMP capture_0068f950_0068fa5a
    }
}
