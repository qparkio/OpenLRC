//Native 00713150 from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_00713150:
    PUSH EBP
script_00713151:
    MOV EBP,ESP
script_00713153:
    PUSH -0x1
script_00713155:
    PUSH offset lrcTextureScriptHandler00713150
script_0071315a:
    MOV EAX,FS:[0x0]
script_00713160:
    PUSH EAX
script_00713161:
    MOV dword ptr FS:[0x0],ESP
script_00713168:
    SUB ESP,0x5c
script_0071316b:
    MOV dword ptr [EBP + -0x10],ESP
script_0071316e:
    MOV dword ptr [EBP + -0x30],EDI
script_00713171:
    MOV dword ptr [EBP + -0x2c],ESI
script_00713174:
    MOV dword ptr [EBP + -0x28],EBX
script_00713177:
    MOV ESI,dword ptr [ECX + 0xf8]
script_0071317d:
    MOV dword ptr [EBP + -0x14],ECX
script_00713180:
    XOR EAX,EAX
script_00713182:
    MOV dword ptr [EBP + -0x50],ESI
script_00713185:
    MOV dword ptr [EBP + -0x58],EAX
script_00713188:
    MOV dword ptr [EBP + -0x5c],EAX
script_0071318b:
    MOV EAX,dword ptr [ECX + 0xf0]
script_00713191:
    TEST EAX,EAX
script_00713193:
    JNZ script_007131a2
script_00713195:
    XOR EBX,EBX
script_00713197:
    XOR EAX,EAX
script_00713199:
    MOV dword ptr [EBP + -0x54],0x0
script_007131a0:
    JMP script_007131bf
script_007131a2:
    MOV EDX,dword ptr [ESI]
script_007131a4:
    MOV ECX,ESI
script_007131a6:
    PUSH EAX
script_007131a7:
    CALL dword ptr [EDX + 0x10]
script_007131aa:
    MOV EBX,EAX
script_007131ac:
    MOV EDX,dword ptr [ESI]
script_007131ae:
    MOV ECX,ESI
script_007131b0:
    PUSH EBX
script_007131b1:
    CALL dword ptr [EDX + 0x8]
script_007131b4:
    MOV dword ptr [EBP + -0x54],EBX
script_007131b7:
    TEST EBX,EBX
script_007131b9:
    JZ script_007131de
script_007131bf:
    MOV ECX,dword ptr [EBP + -0x14]
script_007131c2:
    MOV EDX,dword ptr [ECX + 0xf0]
script_007131c8:
    MOV dword ptr [EBP + -0x58],EDX
script_007131cb:
    MOV dword ptr [EBP + -0x5c],EAX
script_007131ce:
    PUSH EDX
script_007131cf:
    PUSH dword ptr [ECX + 0xf4]
script_007131d5:
    PUSH EBX
script_007131d6:
    CALL scriptCopyBytes
script_007131db:
    ADD ESP,0xc
script_007131de:
    MOV dword ptr [EBP + -0x4],0x0
script_007131e5:
    PUSH dword ptr [EBP + 0x8]
script_007131e8:
    LEA ECX,[EBP + -0x5c]
script_007131eb:
    CALL scriptNative00795a68
script_007131f0:
    LEA ECX,[EBP + -0x5c]
script_007131f3:
    CALL scriptNative007a0528
script_007131f8:
    XOR EAX,EAX
script_007131fa:
    MOV EDX,dword ptr [EBP + -0x14]
script_007131fd:
    LEA ESI,[EDX + 0x10c]
script_00713203:
    MOV dword ptr [EBP + -0x4c],0x0
script_0071320a:
    MOV ECX,dword ptr [EDX + 0x110]
script_00713210:
    TEST ECX,ECX
script_00713212:
    MOV dword ptr [EBP + -0x18],ECX
script_00713215:
    JLE script_00713284
script_00713217:
    ADD EAX,EAX
script_00713219:
    MOV EDX,dword ptr [EBP + -0x14]
script_0071321c:
    MOV EDX,dword ptr [EDX + 0x114]
script_00713222:
    MOV ECX,dword ptr [EDX + EAX*0x8 + 0x8]
script_00713226:
    TEST ECX,ECX
script_00713228:
    JZ script_007137fe
script_0071322e:
    CMP dword ptr [EDX + EAX*0x8 + 0x4],0x0
script_00713233:
    JLE script_007137fe
script_00713239:
    MOV EAX,dword ptr [EBP + -0x54]
script_0071323c:
    TEST EAX,EAX
script_0071323e:
    JZ script_007137f4
script_00713244:
    CMP dword ptr [EBP + -0x58],0x0
script_00713248:
    JLE script_007137f4
script_0071324e:
    PUSH EAX
script_0071324f:
    PUSH ECX
script_00713250:
    CALL scriptCompareInsensitive
script_00713255:
    ADD ESP,0x8
script_00713258:
    TEST EAX,EAX
script_0071325a:
    JZ script_00713275
script_0071325c:
    MOV EAX,dword ptr [EBP + -0x4c]
script_0071325f:
    INC EAX
script_00713260:
    MOV EDX,dword ptr [EBP + -0x14]
script_00713263:
    MOV dword ptr [EBP + -0x4c],EAX
script_00713266:
    MOV ECX,dword ptr [EDX + 0x110]
script_0071326c:
    CMP EAX,ECX
script_0071326e:
    MOV dword ptr [EBP + -0x18],ECX
script_00713271:
    JL script_00713217
script_00713273:
    JMP script_00713284
script_00713275:
    MOV EAX,dword ptr [EBP + -0x4c]
script_00713278:
    MOV EDX,dword ptr [EBP + -0x14]
script_0071327b:
    MOV ECX,dword ptr [EDX + 0x110]
script_00713281:
    MOV dword ptr [EBP + -0x18],ECX
script_00713284:
    MOV EDX,ECX
script_00713286:
    CMP EAX,EDX
script_00713288:
    JGE script_0071335a
script_0071328e:
    MOV EAX,dword ptr [EBP + -0x14]
script_00713291:
    MOV EBX,dword ptr [EAX + 0x11c]
script_00713297:
    LEA ESI,[EBX + 0x10]
script_0071329a:
    MOV ECX,dword ptr [EBX + 0x14]
script_0071329d:
    LEA EDX,[ECX + 0x1]
script_007132a0:
    MOV EAX,dword ptr [EBX + 0x10]
script_007132a3:
    CMP EDX,EAX
script_007132a5:
    JG script_007132bc
script_007132a7:
    ADD ECX,ECX
script_007132a9:
    ADD ECX,ECX
script_007132ab:
    ADD ECX,dword ptr [ESI + 0x8]
script_007132ae:
    MOV EAX,dword ptr [EBP + -0x4c]
script_007132b1:
    MOV dword ptr [ECX],EAX
script_007132b3:
    MOV EDX,dword ptr [ESI + 0x4]
script_007132b6:
    INC EDX
script_007132b7:
    MOV dword ptr [ESI + 0x4],EDX
script_007132ba:
    JMP script_0071331d
script_007132bc:
    JLE script_007132dc
script_007132be:
    ADD ECX,0x20
script_007132c1:
    MOV EAX,0x80000001
script_007132c6:
    IMUL ECX
script_007132c8:
    ADD EDX,ECX
script_007132ca:
    SAR EDX,0x4
script_007132cd:
    SAR ECX,0x1f
script_007132d0:
    SUB EDX,ECX
script_007132d2:
    ADD EDX,EDX
script_007132d4:
    ADD EDX,EDX
script_007132d6:
    ADD EDX,EDX
script_007132d8:
    ADD EDX,EDX
script_007132da:
    ADD EDX,EDX
script_007132dc:
    MOV EBX,dword ptr [ESI + 0xc]
script_007132df:
    ADD EDX,EDX
script_007132e1:
    ADD EDX,EDX
script_007132e3:
    MOV EAX,dword ptr [EBX]
script_007132e5:
    MOV ECX,EBX
script_007132e7:
    PUSH EDX
script_007132e8:
    PUSH dword ptr [ESI + 0x8]
script_007132eb:
    CALL dword ptr [EAX + 0x20]
script_007132ee:
    MOV EDI,EAX
script_007132f0:
    MOV EDX,dword ptr [EBX]
script_007132f2:
    MOV ECX,EBX
script_007132f4:
    PUSH EDI
script_007132f5:
    CALL dword ptr [EDX + 0x8]
script_007132f8:
    TEST EDI,EDI
script_007132fa:
    JZ script_0071370b
script_00713300:
    SHR EAX,0x2
script_00713303:
    MOV EDX,dword ptr [ESI + 0x4]
script_00713306:
    MOV dword ptr [ESI],EAX
script_00713308:
    MOV dword ptr [ESI + 0x8],EDI
script_0071330b:
    ADD EDX,EDX
script_0071330d:
    ADD EDX,EDX
script_0071330f:
    ADD EDX,EDI
script_00713311:
    MOV EAX,dword ptr [EBP + -0x4c]
script_00713314:
    MOV dword ptr [EDX],EAX
script_00713316:
    MOV EDX,dword ptr [ESI + 0x4]
script_00713319:
    INC EDX
script_0071331a:
    MOV dword ptr [ESI + 0x4],EDX
script_0071331d:
    LEA EAX,[EBP + -0x5c]
script_00713320:
    MOV dword ptr [EBP + -0x60],EAX
script_00713323:
    MOV dword ptr [EBP + -0x4],0x4
script_0071332a:
    MOV dword ptr [EBP + -0x4],0xffffffff
script_00713331:
    MOV EAX,dword ptr [EBP + -0x54]
script_00713334:
    TEST EAX,EAX
script_00713336:
    JZ script_00713341
script_00713338:
    MOV ECX,dword ptr [EBP + -0x50]
script_0071333b:
    MOV EDX,dword ptr [ECX]
script_0071333d:
    PUSH EAX
script_0071333e:
    CALL dword ptr [EDX + 0x24]
script_00713341:
    MOV EDI,dword ptr [EBP + -0x30]
script_00713344:
    MOV ESI,dword ptr [EBP + -0x2c]
script_00713347:
    MOV EBX,dword ptr [EBP + -0x28]
script_0071334a:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071334d:
    MOV dword ptr FS:[0x0],ECX
script_00713354:
    MOV ESP,EBP
script_00713356:
    POP EBP
script_00713357:
    RET 0x4
script_0071335a:
    MOV EAX,EDX
script_0071335c:
    LEA EAX,[EAX + 0x1]
script_0071335f:
    MOV EDX,dword ptr [EBP + -0x14]
script_00713362:
    MOV EDX,dword ptr [EDX + 0x10c]
script_00713368:
    CMP EAX,EDX
script_0071336a:
    JG script_0071337d
script_0071336c:
    MOV EDX,dword ptr [EBP + -0x14]
script_0071336f:
    MOV EBX,dword ptr [EDX + 0x114]
script_00713375:
    MOV dword ptr [EDX + 0x110],EAX
script_0071337b:
    JMP script_007133e5
script_0071337d:
    ADD EDX,0x8
script_00713380:
    CMP EAX,EDX
script_00713382:
    JG script_00713386
script_00713384:
    MOV EAX,EDX
script_00713386:
    MOV EDX,dword ptr [EBP + -0x14]
script_00713389:
    MOV EBX,dword ptr [EDX + 0x118]
script_0071338f:
    MOV EDI,dword ptr [EDX + 0x114]
script_00713395:
    ADD EAX,EAX
script_00713397:
    ADD EAX,EAX
script_00713399:
    MOV dword ptr [EBP + -0x20],EDI
script_0071339c:
    ADD EAX,EAX
script_0071339e:
    ADD EAX,EAX
script_007133a0:
    MOV EDX,dword ptr [EBX]
script_007133a2:
    MOV ECX,EBX
script_007133a4:
    PUSH EAX
script_007133a5:
    PUSH EDI
script_007133a6:
    CALL dword ptr [EDX + 0x1c]
script_007133a9:
    MOV dword ptr [EBP + -0x24],EAX
script_007133ac:
    MOV EDX,dword ptr [EBX]
script_007133ae:
    MOV EAX,EDI
script_007133b0:
    MOV ECX,EBX
script_007133b2:
    PUSH EAX
script_007133b3:
    CALL dword ptr [EDX + 0x8]
script_007133b6:
    MOV EBX,dword ptr [EBP + -0x24]
script_007133b9:
    MOVZX EBX,BL
script_007133bc:
    TEST EBX,EBX
script_007133be:
    JZ script_007137a6
script_007133c4:
    MOV ECX,dword ptr [EBP + -0x14]
script_007133c7:
    MOV EDX,dword ptr [ECX + 0x110]
script_007133cd:
    SHR EAX,0x4
script_007133d0:
    MOV dword ptr [EBP + -0x18],EDX
script_007133d3:
    MOV dword ptr [ECX + 0x10c],EAX
script_007133d9:
    MOV dword ptr [ECX + 0x114],EBX
script_007133df:
    INC dword ptr [ECX + 0x110]
script_007133e5:
    MOV EAX,dword ptr [EBP + -0x18]
script_007133e8:
    LEA EDX,[EAX + 0x1]
script_007133eb:
    CMP EAX,EDX
script_007133ed:
    MOV dword ptr [EBP + -0x20],EDX
script_007133f0:
    JGE script_0071345b
script_007133f2:
    MOV EAX,dword ptr [EBP + -0x18]
script_007133f5:
    LEA EDX,[EAX + EAX*0x1]
script_007133f8:
    ADD EDX,EDX
script_007133fa:
    ADD EDX,EDX
script_007133fc:
    ADD EDX,EDX
script_007133fe:
    ADD EDX,EBX
script_00713400:
    MOV dword ptr [EBP + -0x1c],EDX
script_00713403:
    JZ script_0071344d
script_00713405:
    MOV dword ptr [EBP + -0x4],0x2
script_0071340c:
    MOV ESI,EDX
script_0071340e:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV EAX,[EDX]
    POP EDX
script_00713413:
    MOV EDX,0x0
script_00713418:
    MOV dword ptr [EBP + -0x68],ESI
script_0071341b:
    MOV dword ptr [EBP + -0x64],EAX
script_0071341e:
    MOV dword ptr [ESI + 0x8],EDX
script_00713421:
    MOV dword ptr [ESI + 0x4],EDX
script_00713424:
    MOV dword ptr [ESI],EDX
script_00713426:
    MOV ECX,dword ptr [EBP + -0x64]
script_00713429:
    MOV dword ptr [ESI + 0xc],ECX
script_0071342c:
    MOV dword ptr [EBP + -0x4],0x3
script_00713433:
    CMP dword ptr [EBP + -0x64],0x0
script_00713437:
    JZ script_0071372e
script_0071343d:
    MOV dword ptr [EBP + -0x4],0x0
script_00713444:
    MOV EAX,dword ptr [EBP + -0x14]
script_00713447:
    MOV EBX,dword ptr [EAX + 0x114]
script_0071344d:
    MOV EAX,dword ptr [EBP + -0x18]
script_00713450:
    INC EAX
script_00713451:
    MOV EDX,dword ptr [EBP + -0x20]
script_00713454:
    MOV dword ptr [EBP + -0x18],EAX
script_00713457:
    CMP EAX,EDX
script_00713459:
    JL script_007133f2
script_0071345b:
    MOV EAX,dword ptr [EBP + -0x4c]
script_0071345e:
    ADD EAX,EAX
script_00713460:
    ADD EAX,EAX
script_00713462:
    ADD EAX,EAX
script_00713464:
    ADD EAX,EAX
script_00713466:
    ADD EBX,EAX
script_00713468:
    MOV EDI,dword ptr [EBP + -0x54]
script_0071346b:
    TEST EDI,EDI
script_0071346d:
    JZ script_00713701
script_00713473:
    CMP dword ptr [EBP + -0x58],0x0
script_00713477:
    JLE script_00713701
script_0071347d:
    TEST EDI,EDI
script_0071347f:
    JZ script_007136b8
script_00713485:
    XOR EAX,EAX
script_00713487:
    MOV DH,byte ptr [EDI]
script_00713489:
    MOV ECX,EDI
script_0071348b:
    TEST DH,DH
script_0071348d:
    JZ script_00713497
script_0071348f:
    INC ECX
script_00713490:
    INC EAX
script_00713491:
    MOV DL,byte ptr [ECX]
script_00713493:
    TEST DL,DL
script_00713495:
    JNZ script_0071348f
script_00713497:
    MOV ESI,EAX
script_00713499:
    INC ESI
script_0071349a:
    CMP ESI,dword ptr [EBX]
script_0071349c:
    JG script_007134a9
script_0071349e:
    MOV dword ptr [EBX + 0x4],ESI
script_007134a1:
    MOV EDX,dword ptr [EBX + 0x8]
script_007134a4:
    MOV dword ptr [EBP + -0x24],EDX
script_007134a7:
    JMP script_007134d6
script_007134a9:
    MOV ECX,dword ptr [EBX + 0xc]
script_007134ac:
    MOV EDX,dword ptr [ECX]
script_007134ae:
    MOV dword ptr [EBP + -0x20],ECX
script_007134b1:
    PUSH ESI
script_007134b2:
    PUSH dword ptr [EBX + 0x8]
script_007134b5:
    CALL dword ptr [EDX + 0x20]
script_007134b8:
    MOV dword ptr [EBP + -0x24],EAX
script_007134bb:
    MOV ECX,dword ptr [EBP + -0x20]
script_007134be:
    MOV EDX,dword ptr [ECX]
script_007134c0:
    PUSH EAX
script_007134c1:
    CALL dword ptr [EDX + 0x8]
script_007134c4:
    MOV EDX,dword ptr [EBP + -0x24]
script_007134c7:
    TEST EDX,EDX
script_007134c9:
    JZ script_007134e3
script_007134cb:
    MOV dword ptr [EBX + 0x4],ESI
script_007134ce:
    SHR EAX,0x0
script_007134d1:
    MOV dword ptr [EBX],EAX
script_007134d3:
    MOV dword ptr [EBX + 0x8],EDX
script_007134d6:
    PUSH ESI
script_007134d7:
    MOV EAX,EDX
script_007134d9:
    PUSH EDI
script_007134da:
    PUSH EAX
script_007134db:
    CALL scriptCopyBytes
script_007134e0:
    ADD ESP,0xc
script_007134e3:
    MOV EAX,dword ptr [EBP + -0x14]
script_007134e6:
    MOV EDI,dword ptr [EAX + 0x11c]
script_007134ec:
    MOV ECX,dword ptr [EDI + 0x4]
script_007134ef:
    LEA EDX,[ECX + 0x1]
script_007134f2:
    MOV EAX,dword ptr [EDI]
script_007134f4:
    CMP EDX,EAX
script_007134f6:
    JG script_007134fd
script_007134f8:
    MOV dword ptr [EDI + 0x4],EDX
script_007134fb:
    JMP script_0071354c
script_007134fd:
    JLE script_0071351d
script_007134ff:
    ADD ECX,0x20
script_00713502:
    MOV EAX,0x80000001
script_00713507:
    IMUL ECX
script_00713509:
    ADD EDX,ECX
script_0071350b:
    SAR EDX,0x4
script_0071350e:
    SAR ECX,0x1f
script_00713511:
    SUB EDX,ECX
script_00713513:
    ADD EDX,EDX
script_00713515:
    ADD EDX,EDX
script_00713517:
    ADD EDX,EDX
script_00713519:
    ADD EDX,EDX
script_0071351b:
    ADD EDX,EDX
script_0071351d:
    MOV ESI,dword ptr [EDI + 0xc]
script_00713520:
    ADD EDX,EDX
script_00713522:
    ADD EDX,EDX
script_00713524:
    MOV EAX,dword ptr [ESI]
script_00713526:
    MOV ECX,ESI
script_00713528:
    PUSH EDX
script_00713529:
    PUSH dword ptr [EDI + 0x8]
script_0071352c:
    CALL dword ptr [EAX + 0x20]
script_0071352f:
    MOV EBX,EAX
script_00713531:
    MOV EDX,dword ptr [ESI]
script_00713533:
    MOV ECX,ESI
script_00713535:
    PUSH EBX
script_00713536:
    CALL dword ptr [EDX + 0x8]
script_00713539:
    TEST EBX,EBX
script_0071353b:
    JZ script_00713697
script_00713541:
    SHR EAX,0x2
script_00713544:
    MOV dword ptr [EDI],EAX
script_00713546:
    MOV dword ptr [EDI + 0x8],EBX
script_00713549:
    INC dword ptr [EDI + 0x4]
script_0071354c:
    MOV EAX,dword ptr [EBP + -0x14]
script_0071354f:
    MOV EBX,dword ptr [EAX + 0x11c]
script_00713555:
    MOV EDI,dword ptr [EBP + -0x4c]
script_00713558:
    MOV ESI,dword ptr [EBX + 0x8]
script_0071355b:
    MOV ECX,offset scriptText00a04d40
script_00713560:
    MOV EDX,0x1fb
script_00713565:
    MOV dword ptr [ESI + EDI*0x4],0x0
script_0071356c:
    CALL scriptLoadingSource
script_00713571:
    MOV EAX,dword ptr [EBP + -0x14]
script_00713574:
    MOV ECX,dword ptr [EAX + 0x120]
script_0071357a:
    MOV ESI,dword ptr [EBP + -0x54]
script_0071357d:
    TEST ESI,ESI
script_0071357f:
    JZ script_0071368d
script_00713585:
    CMP dword ptr [EBP + -0x58],0x0
script_00713589:
    JLE script_0071368d
script_0071358f:
    MOV EBX,dword ptr [ECX]
script_00713591:
    MOVZX EDX,byte ptr [EAX + 0x13c]
script_00713598:
    PUSH EDX
script_00713599:
    PUSH ESI
script_0071359a:
    CALL dword ptr [EBX]
script_0071359c:
    MOV EBX,dword ptr [EBP + -0x14]
script_0071359f:
    MOV ESI,dword ptr [EBX + 0x11c]
script_007135a5:
    MOV ECX,dword ptr [EBP + -0x4c]
script_007135a8:
    MOV EDI,dword ptr [ESI + 0x8]
script_007135ab:
    MOV EDX,0x1fd
script_007135b0:
    MOV dword ptr [EDI + ECX*0x4],EAX
script_007135b3:
    MOV ECX,offset scriptText00a04d40
script_007135b8:
    CALL scriptLoadingSource
script_007135bd:
    MOV EAX,EBX
script_007135bf:
    MOV EBX,dword ptr [EAX + 0x11c]
script_007135c5:
    MOV EDX,dword ptr [EBP + -0x4c]
script_007135c8:
    MOV EAX,dword ptr [EBX + 0x8]
script_007135cb:
    CMP dword ptr [EAX + EDX*0x4],0x0
script_007135cf:
    JZ script_00713297
script_007135d5:
    MOV ECX,dword ptr [EAX + EDX*0x4]
script_007135d8:
    MOV EDX,dword ptr [ECX]
script_007135da:
    MOV EAX,dword ptr [EBP + -0x14]
script_007135dd:
    PUSH dword ptr [EAX + 0x130]
script_007135e3:
    CALL dword ptr [EDX + 0x1c]
script_007135e6:
    MOV ESI,dword ptr [EBP + -0x14]
script_007135e9:
    MOV EAX,dword ptr [ESI + 0x11c]
script_007135ef:
    MOV EBX,dword ptr [EBP + -0x4c]
script_007135f2:
    MOV EDX,dword ptr [EAX + 0x8]
script_007135f5:
    MOV ECX,dword ptr [EDX + EBX*0x4]
script_007135f8:
    MOV EDI,dword ptr [ECX]
script_007135fa:
    PUSH dword ptr [ESI + 0x134]
script_00713600:
    CALL dword ptr [EDI + 0x20]
script_00713603:
    MOV EAX,dword ptr [ESI + 0x11c]
script_00713609:
    MOV EBX,dword ptr [EBP + -0x4c]
script_0071360c:
    MOV EDX,dword ptr [EAX + 0x8]
script_0071360f:
    MOV ECX,dword ptr [EDX + EBX*0x4]
script_00713612:
    MOV EDI,dword ptr [ECX]
script_00713614:
    PUSH dword ptr [ESI + 0x138]
script_0071361a:
    CALL dword ptr [EDI + 0x24]
script_0071361d:
    MOV EAX,ESI
script_0071361f:
    MOVZX EDX,byte ptr [EAX + 0x128]
script_00713626:
    TEST EDX,EDX
script_00713628:
    JZ script_00713644
script_0071362a:
    MOV EAX,dword ptr [ESI + 0x11c]
script_00713630:
    MOV EBX,dword ptr [EBP + -0x4c]
script_00713633:
    MOV EDX,dword ptr [EAX + 0x8]
script_00713636:
    MOV ECX,dword ptr [EDX + EBX*0x4]
script_00713639:
    MOV EDI,dword ptr [ECX]
script_0071363b:
    PUSH dword ptr [ESI + 0x124]
script_00713641:
    CALL dword ptr [EDI + 0x30]
script_00713644:
    MOV EAX,dword ptr [ESI + 0x11c]
script_0071364a:
    MOV EBX,dword ptr [EBP + -0x4c]
script_0071364d:
    MOV EDX,dword ptr [EAX + 0x8]
script_00713650:
    MOV ECX,dword ptr [EDX + EBX*0x4]
script_00713653:
    MOV EDX,dword ptr [ECX]
script_00713655:
    FLD dword ptr [ESI + 0x12c]
script_0071365b:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal0092d178]
    FMUL dword ptr [EDX]
    POP EDX
script_00713661:
    FNSTCW word ptr [EBP + -0x48]
script_00713664:
    MOVZX EAX,word ptr [EBP + -0x48]
script_00713668:
    OR EAX,0xc00
script_0071366d:
    MOV dword ptr [EBP + -0x40],EAX
script_00713670:
    FLDCW word ptr [EBP + -0x40]
script_00713673:
    FISTP dword ptr [EBP + -0x38]
script_00713676:
    FLDCW word ptr [EBP + -0x48]
script_00713679:
    MOV EDI,dword ptr [EBP + -0x38]
script_0071367c:
    PUSH EDI
script_0071367d:
    CALL dword ptr [EDX + 0x38]
script_00713680:
    MOV EAX,ESI
script_00713682:
    MOV EBX,dword ptr [EAX + 0x11c]
script_00713688:
    JMP script_00713297
script_0071368d:
    MOV ESI,offset scriptText009bc520
script_00713692:
    JMP script_0071358f
script_00713697:
    LEA ECX,[EDI + 0x8]
script_0071369a:
    LEA EAX,[EDI + 0x4]
script_0071369d:
    PUSH 0x20
script_0071369f:
    MOV EDX,EDI
script_007136a1:
    PUSH 0x0
script_007136a3:
    PUSH 0x4
script_007136a5:
    PUSH 0x1
script_007136a7:
    PUSH dword ptr [EDI + 0x4]
script_007136aa:
    PUSH dword ptr [EDI + 0xc]
script_007136ad:
    PUSH EAX
script_007136ae:
    CALL scriptInsertArray
script_007136b3:
    JMP script_0071354c
script_007136b8:
    CMP dword ptr [EBX],0x0
script_007136bb:
    JLE script_007136c9
script_007136bd:
    MOV dword ptr [EBX + 0x4],0x1
script_007136c4:
    MOV ESI,dword ptr [EBX + 0x8]
script_007136c7:
    JMP script_007136f9
script_007136c9:
    MOV EDI,dword ptr [EBX + 0xc]
script_007136cc:
    MOV EAX,dword ptr [EDI]
script_007136ce:
    MOV ECX,EDI
script_007136d0:
    PUSH 0x1
script_007136d2:
    PUSH dword ptr [EBX + 0x8]
script_007136d5:
    CALL dword ptr [EAX + 0x20]
script_007136d8:
    MOV ESI,EAX
script_007136da:
    MOV EDX,dword ptr [EDI]
script_007136dc:
    MOV ECX,EDI
script_007136de:
    PUSH ESI
script_007136df:
    CALL dword ptr [EDX + 0x8]
script_007136e2:
    TEST ESI,ESI
script_007136e4:
    JZ script_007134e3
script_007136ea:
    MOV dword ptr [EBX + 0x4],0x1
script_007136f1:
    SHR EAX,0x0
script_007136f4:
    MOV dword ptr [EBX],EAX
script_007136f6:
    MOV dword ptr [EBX + 0x8],ESI
script_007136f9:
    MOV byte ptr [ESI],0x0
script_007136fc:
    JMP script_007134e3
script_00713701:
    MOV EDI,offset scriptText009bc520
script_00713706:
    JMP script_0071347d
script_0071370b:
    LEA ECX,[ESI + 0x8]
script_0071370e:
    LEA EBX,[ESI + 0x4]
script_00713711:
    LEA EAX,[EBP + -0x4c]
script_00713714:
    PUSH 0x20
script_00713716:
    MOV EDX,ESI
script_00713718:
    PUSH EAX
script_00713719:
    PUSH 0x4
script_0071371b:
    PUSH 0x1
script_0071371d:
    PUSH dword ptr [ESI + 0x4]
script_00713720:
    PUSH dword ptr [ESI + 0xc]
script_00713723:
    PUSH EBX
script_00713724:
    CALL scriptInsertArray
script_00713729:
    JMP script_0071331d
script_0071372e:
    CALL scriptStringAllocator
script_00713733:
    MOV ESI,EAX
script_00713735:
    MOV EDX,dword ptr [EBP + -0x1c]
script_00713738:
    CMP ESI,dword ptr [EDX + 0xc]
script_0071373b:
    JZ script_0071343d
script_00713741:
    CMP dword ptr [EDX + 0x8],0x0
script_00713745:
    JZ script_0071379e
script_00713747:
    MOV EBX,dword ptr [ESI]
script_00713749:
    MOV ECX,ESI
script_0071374b:
    PUSH dword ptr [EDX + 0x4]
script_0071374e:
    CALL dword ptr [EBX + 0x10]
script_00713751:
    MOV EBX,EAX
script_00713753:
    MOV EDX,dword ptr [ESI]
script_00713755:
    MOV ECX,ESI
script_00713757:
    PUSH EBX
script_00713758:
    CALL dword ptr [EDX + 0x8]
script_0071375b:
    MOV dword ptr [EBP + -0x24],EAX
script_0071375e:
    TEST EBX,EBX
script_00713760:
    JZ script_0071343d
script_00713766:
    MOV EDX,dword ptr [EBP + -0x1c]
script_00713769:
    PUSH dword ptr [EDX + 0x4]
script_0071376c:
    PUSH dword ptr [EDX + 0x8]
script_0071376f:
    PUSH EBX
script_00713770:
    CALL scriptCopyBytes
script_00713775:
    ADD ESP,0xc
script_00713778:
    MOV EDX,dword ptr [EBP + -0x1c]
script_0071377b:
    MOV EDI,dword ptr [EDX + 0x8]
script_0071377e:
    TEST EDI,EDI
script_00713780:
    JZ script_0071378b
script_00713782:
    MOV ECX,dword ptr [EDX + 0xc]
script_00713785:
    MOV EDX,dword ptr [ECX]
script_00713787:
    PUSH EDI
script_00713788:
    CALL dword ptr [EDX + 0x24]
script_0071378b:
    MOV EDX,dword ptr [EBP + -0x1c]
script_0071378e:
    MOV dword ptr [EDX + 0xc],ESI
script_00713791:
    MOV dword ptr [EDX + 0x8],EBX
script_00713794:
    MOV EBX,dword ptr [EBP + -0x24]
script_00713797:
    MOV dword ptr [EDX],EBX
script_00713799:
    JMP script_0071343d
script_0071379e:
    MOV dword ptr [EDX + 0xc],ESI
script_007137a1:
    JMP script_0071343d
script_007137a6:
    MOV EAX,dword ptr [EBP + -0x14]
script_007137a9:
    LEA ECX,[EAX + 0x114]
script_007137af:
    LEA EBX,[EAX + 0x110]
script_007137b5:
    PUSH 0x8
script_007137b7:
    MOV EDX,ESI
script_007137b9:
    PUSH 0x0
script_007137bb:
    PUSH 0x10
script_007137bd:
    PUSH 0x1
script_007137bf:
    PUSH dword ptr [EAX + 0x110]
script_007137c5:
    PUSH dword ptr [EAX + 0x118]
script_007137cb:
    PUSH EBX
script_007137cc:
    CALL scriptInsertArray
script_007137d1:
    MOV dword ptr [EBP + -0x18],EAX
script_007137d4:
    TEST EAX,EAX
script_007137d6:
    JL script_007137e6
script_007137d8:
    MOV EAX,dword ptr [EBP + -0x14]
script_007137db:
    MOV EBX,dword ptr [EAX + 0x114]
script_007137e1:
    JMP script_007133e5
script_007137e6:
    MOV EAX,dword ptr [EBP + -0x14]
script_007137e9:
    MOV EBX,dword ptr [EAX + 0x114]
script_007137ef:
    JMP script_0071345b
script_007137f4:
    MOV EAX,offset scriptText009bc520
script_007137f9:
    JMP script_0071324e
script_007137fe:
    MOV ECX,offset scriptText009bc520
script_00713803:
    JMP script_00713239
