//Native 0048e104: complete source from output/garage_physical_lifecycle_tables.
physicalLife_0048e104:
    PUSH EBP
physicalLife_0048e105:
    MOV EBP,ESP
physicalLife_0048e107:
    PUSH -0x1
physicalLife_0048e109:
    PUSH offset lrcPhysicalLifetimeHandler0048e104
physicalLife_0048e10e:
    MOV EAX,FS:[0x0]
physicalLife_0048e114:
    PUSH EAX
physicalLife_0048e115:
    MOV dword ptr FS:[0x0],ESP
physicalLife_0048e11c:
    SUB ESP,0xe8
physicalLife_0048e122:
    MOV dword ptr [EBP + -0x10],ESP
physicalLife_0048e125:
    MOV dword ptr [EBP + -0x24],EDI
physicalLife_0048e128:
    MOV dword ptr [EBP + -0x20],ESI
physicalLife_0048e12b:
    MOV dword ptr [EBP + -0x1c],EBX
physicalLife_0048e12e:
    MOV dword ptr [EBP + -0x28],ECX
physicalLife_0048e131:
    PUSH EDX
    MOV EDX,dword ptr [physicalLifetimeTable009c9520]
    MOV dword ptr [ECX],EDX
    POP EDX
physicalLife_0048e137:
    PUSH EDX
    MOV EDX,dword ptr [physicalLifetimeTable009c9600]
    MOV dword ptr [ECX + 0x5b0],EDX
    POP EDX
physicalLife_0048e141:
    PUSH EDX
    MOV EDX,dword ptr [physicalLifetimeTable009c96e0]
    MOV dword ptr [ECX + 0x5b4],EDX
    POP EDX
physicalLife_0048e14b:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_0048e152:
    MOV dword ptr [EBP + -0x4],0x1
physicalLife_0048e159:
    MOV dword ptr [EBP + -0x4],0x2
physicalLife_0048e160:
    MOV dword ptr [EBP + -0x4],0x3
physicalLife_0048e167:
    MOV dword ptr [EBP + -0x4],0x4
physicalLife_0048e16e:
    MOV dword ptr [EBP + -0x4],0x5
physicalLife_0048e175:
    MOV dword ptr [EBP + -0x4],0x6
physicalLife_0048e17c:
    MOV dword ptr [EBP + -0x4],0x7
physicalLife_0048e183:
    MOV dword ptr [EBP + -0x4],0x8
physicalLife_0048e18a:
    MOV dword ptr [EBP + -0x4],0x9
physicalLife_0048e191:
    MOV dword ptr [EBP + -0x4],0xa
physicalLife_0048e198:
    MOV dword ptr [EBP + -0x4],0xb
physicalLife_0048e19f:
    MOV dword ptr [EBP + -0x4],0xc
physicalLife_0048e1a6:
    MOV dword ptr [EBP + -0x4],0xd
physicalLife_0048e1ad:
    MOV dword ptr [EBP + -0x4],0xe
physicalLife_0048e1b4:
    MOV dword ptr [EBP + -0x4],0xf
physicalLife_0048e1bb:
    MOV dword ptr [EBP + -0x4],0x10
physicalLife_0048e1c2:
    MOV dword ptr [EBP + -0x4],0x11
physicalLife_0048e1c9:
    MOV dword ptr [EBP + -0x4],0x12
physicalLife_0048e1d0:
    MOV dword ptr [EBP + -0x4],0x13
physicalLife_0048e1d7:
    MOV dword ptr [EBP + -0x4],0x14
physicalLife_0048e1de:
    MOV dword ptr [EBP + -0x4],0x15
physicalLife_0048e1e5:
    MOV dword ptr [EBP + -0x4],0x16
physicalLife_0048e1ec:
    MOV dword ptr [EBP + -0x4],0x17
physicalLife_0048e1f3:
    MOV dword ptr [EBP + -0x4],0x18
physicalLife_0048e1fa:
    MOV dword ptr [EBP + -0x4],0x19
physicalLife_0048e201:
    MOV dword ptr [EBP + -0x4],0x1a
physicalLife_0048e208:
    MOV dword ptr [EBP + -0x4],0x1b
physicalLife_0048e20f:
    MOV dword ptr [EBP + -0x4],0x1c
physicalLife_0048e216:
    MOV dword ptr [EBP + -0x4],0x1d
physicalLife_0048e21d:
    MOV dword ptr [EBP + -0x4],0x1e
physicalLife_0048e224:
    MOV dword ptr [EBP + -0x4],0x1f
physicalLife_0048e22b:
    MOV dword ptr [EBP + -0x4],0x20
physicalLife_0048e232:
    MOV dword ptr [EBP + -0x4],0x21
physicalLife_0048e239:
    MOV dword ptr [EBP + -0x4],0x22
physicalLife_0048e240:
    MOV dword ptr [EBP + -0x4],0x23
physicalLife_0048e247:
    MOV dword ptr [EBP + -0x4],0x24
physicalLife_0048e24e:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e251:
    MOV ECX,dword ptr [EAX + 0x9b8]
physicalLife_0048e257:
    TEST ECX,ECX
physicalLife_0048e259:
    JZ physicalLife_0048e271
physicalLife_0048e25b:
    JZ physicalLife_0048e267
physicalLife_0048e25d:
    PUSH 0x1
physicalLife_0048e25f:
    CALL physicalLifetimeProperty
physicalLife_0048e264:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e267:
    MOV dword ptr [EAX + 0x9b8],0x0
physicalLife_0048e271:
    MOV dword ptr [EAX + 0x78c],0x0
physicalLife_0048e27b:
    MOV ECX,dword ptr [EAX + 0x784]
physicalLife_0048e281:
    TEST ECX,ECX
physicalLife_0048e283:
    JZ physicalLife_0048e29b
physicalLife_0048e285:
    JZ physicalLife_0048e291
physicalLife_0048e287:
    PUSH 0x1
physicalLife_0048e289:
    CALL physicalLifetimeProperty
physicalLife_0048e28e:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e291:
    MOV dword ptr [EAX + 0x784],0x0
physicalLife_0048e29b:
    MOV ECX,dword ptr [EAX + 0xa18]
physicalLife_0048e2a1:
    TEST ECX,ECX
physicalLife_0048e2a3:
    JZ physicalLife_0048e2bb
physicalLife_0048e2a5:
    JZ physicalLife_0048e2b1
physicalLife_0048e2a7:
    MOV EAX,dword ptr [ECX]
physicalLife_0048e2a9:
    PUSH 0x1
physicalLife_0048e2ab:
    CALL dword ptr [EAX + 0x20]
physicalLife_0048e2ae:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e2b1:
    MOV dword ptr [EAX + 0xa18],0x0
physicalLife_0048e2bb:
    MOV ECX,dword ptr [EAX + 0x794]
physicalLife_0048e2c1:
    TEST ECX,ECX
physicalLife_0048e2c3:
    JZ physicalLife_0048e2db
physicalLife_0048e2c5:
    JZ physicalLife_0048e2d1
physicalLife_0048e2c7:
    PUSH 0x1
physicalLife_0048e2c9:
    CALL physicalLifetimeNative00401cac
physicalLife_0048e2ce:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e2d1:
    MOV dword ptr [EAX + 0x794],0x0
physicalLife_0048e2db:
    MOV ECX,dword ptr [EAX + 0x798]
physicalLife_0048e2e1:
    TEST ECX,ECX
physicalLife_0048e2e3:
    JZ physicalLife_0048e2fa
physicalLife_0048e2e5:
    JZ physicalLife_0048e2f0
physicalLife_0048e2e7:
    MOV EAX,dword ptr [ECX]
physicalLife_0048e2e9:
    PUSH 0x1
physicalLife_0048e2eb:
    CALL dword ptr [EAX]
physicalLife_0048e2ed:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e2f0:
    MOV dword ptr [EAX + 0x798],0x0
physicalLife_0048e2fa:
    MOV ECX,dword ptr [EAX + 0x790]
physicalLife_0048e300:
    TEST ECX,ECX
physicalLife_0048e302:
    JZ physicalLife_0048e30d
physicalLife_0048e304:
    MOV EAX,dword ptr [ECX]
physicalLife_0048e306:
    PUSH 0x1
physicalLife_0048e308:
    CALL dword ptr [EAX]
physicalLife_0048e30a:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e30d:
    MOV ECX,dword ptr [EAX + 0x660]
physicalLife_0048e313:
    TEST ECX,ECX
physicalLife_0048e315:
    JZ physicalLife_0048e32d
physicalLife_0048e317:
    JZ physicalLife_0048e323
physicalLife_0048e319:
    MOV EAX,dword ptr [ECX]
physicalLife_0048e31b:
    PUSH 0x1
physicalLife_0048e31d:
    CALL dword ptr [EAX + 0x20]
physicalLife_0048e320:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e323:
    MOV dword ptr [EAX + 0x660],0x0
physicalLife_0048e32d:
    ADD EAX,0x944
physicalLife_0048e332:
    MOV dword ptr [EBP + -0x34],EAX
physicalLife_0048e335:
    MOV dword ptr [EBP + -0x4],0x25
physicalLife_0048e33c:
    MOV dword ptr [EBP + -0x4],0x23
physicalLife_0048e343:
    MOV EAX,dword ptr [EBP + -0x34]
physicalLife_0048e346:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_0048e349:
    TEST EDX,EDX
physicalLife_0048e34b:
    JZ physicalLife_0048e356
physicalLife_0048e34d:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_0048e350:
    MOV EAX,dword ptr [ECX]
physicalLife_0048e352:
    PUSH EDX
physicalLife_0048e353:
    CALL dword ptr [EAX + 0x24]
physicalLife_0048e356:
    MOV dword ptr [EBP + -0x4],0x22
physicalLife_0048e35d:
    MOV EBX,dword ptr [EBP + -0x28]
physicalLife_0048e360:
    MOV ECX,dword ptr [EBX + 0x900]
physicalLife_0048e366:
    TEST ECX,ECX
physicalLife_0048e368:
    JZ physicalLife_0048e36f
physicalLife_0048e36a:
    CALL physicalLifetimeReleaseMemory
physicalLife_0048e36f:
    MOV dword ptr [EBX + 0x900],0x0
physicalLife_0048e379:
    MOV dword ptr [EBP + -0x4],0x21
physicalLife_0048e380:
    MOV EBX,dword ptr [EBP + -0x28]
physicalLife_0048e383:
    MOV ECX,dword ptr [EBX + 0x7e4]
physicalLife_0048e389:
    TEST ECX,ECX
physicalLife_0048e38b:
    JZ physicalLife_0048e392
physicalLife_0048e38d:
    CALL physicalLifetimeReleaseMemory
physicalLife_0048e392:
    MOV dword ptr [EBX + 0x7e4],0x0
physicalLife_0048e39c:
    MOV ECX,dword ptr [EBX + 0x7d4]
physicalLife_0048e3a2:
    TEST ECX,ECX
physicalLife_0048e3a4:
    JZ physicalLife_0048e3ab
physicalLife_0048e3a6:
    CALL physicalLifetimeReleaseMemory
physicalLife_0048e3ab:
    MOV dword ptr [EBX + 0x7d4],0x0
physicalLife_0048e3b5:
    MOV ECX,dword ptr [EBX + 0x7bc]
physicalLife_0048e3bb:
    TEST ECX,ECX
physicalLife_0048e3bd:
    JZ physicalLife_0048e3c4
physicalLife_0048e3bf:
    CALL physicalLifetimeReleaseMemory
physicalLife_0048e3c4:
    MOV dword ptr [EBX + 0x7bc],0x0
physicalLife_0048e3ce:
    MOV dword ptr [EBP + -0x4],0x20
physicalLife_0048e3d5:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e3d8:
    MOV ECX,dword ptr [EAX + 0x77c]
physicalLife_0048e3de:
    TEST ECX,ECX
physicalLife_0048e3e0:
    MOV dword ptr [EAX + 0x77c],0x0
physicalLife_0048e3ea:
    JZ physicalLife_0048e3f1
physicalLife_0048e3ec:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e3f1:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e3f4:
    ADD EAX,0x770
physicalLife_0048e3f9:
    MOV dword ptr [EBP + -0x3c],EAX
physicalLife_0048e3fc:
    MOV dword ptr [EBP + -0x4],0x26
physicalLife_0048e403:
    MOV dword ptr [EBP + -0x4],0x1f
physicalLife_0048e40a:
    MOV EAX,dword ptr [EBP + -0x3c]
physicalLife_0048e40d:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e410:
    TEST ECX,ECX
physicalLife_0048e412:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e419:
    JZ physicalLife_0048e420
physicalLife_0048e41b:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e420:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e423:
    ADD EAX,0x764
physicalLife_0048e428:
    MOV dword ptr [EBP + -0x44],EAX
physicalLife_0048e42b:
    MOV dword ptr [EBP + -0x4],0x27
physicalLife_0048e432:
    MOV dword ptr [EBP + -0x4],0x1e
physicalLife_0048e439:
    MOV EAX,dword ptr [EBP + -0x44]
physicalLife_0048e43c:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e43f:
    TEST ECX,ECX
physicalLife_0048e441:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e448:
    JZ physicalLife_0048e44f
physicalLife_0048e44a:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e44f:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e452:
    ADD EAX,0x758
physicalLife_0048e457:
    MOV dword ptr [EBP + -0x4c],EAX
physicalLife_0048e45a:
    MOV dword ptr [EBP + -0x4],0x28
physicalLife_0048e461:
    MOV dword ptr [EBP + -0x4],0x1d
physicalLife_0048e468:
    MOV EAX,dword ptr [EBP + -0x4c]
physicalLife_0048e46b:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e46e:
    TEST ECX,ECX
physicalLife_0048e470:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e477:
    JZ physicalLife_0048e47e
physicalLife_0048e479:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e47e:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e481:
    ADD EAX,0x74c
physicalLife_0048e486:
    MOV dword ptr [EBP + -0x54],EAX
physicalLife_0048e489:
    MOV dword ptr [EBP + -0x4],0x29
physicalLife_0048e490:
    MOV dword ptr [EBP + -0x4],0x1c
physicalLife_0048e497:
    MOV EAX,dword ptr [EBP + -0x54]
physicalLife_0048e49a:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e49d:
    TEST ECX,ECX
physicalLife_0048e49f:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e4a6:
    JZ physicalLife_0048e4ad
physicalLife_0048e4a8:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e4ad:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e4b0:
    ADD EAX,0x740
physicalLife_0048e4b5:
    MOV dword ptr [EBP + -0x5c],EAX
physicalLife_0048e4b8:
    MOV dword ptr [EBP + -0x4],0x2a
physicalLife_0048e4bf:
    MOV dword ptr [EBP + -0x4],0x1b
physicalLife_0048e4c6:
    MOV EAX,dword ptr [EBP + -0x5c]
physicalLife_0048e4c9:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e4cc:
    TEST ECX,ECX
physicalLife_0048e4ce:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e4d5:
    JZ physicalLife_0048e4dc
physicalLife_0048e4d7:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e4dc:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e4df:
    ADD EAX,0x734
physicalLife_0048e4e4:
    MOV dword ptr [EBP + -0x64],EAX
physicalLife_0048e4e7:
    MOV dword ptr [EBP + -0x4],0x2b
physicalLife_0048e4ee:
    MOV dword ptr [EBP + -0x4],0x1a
physicalLife_0048e4f5:
    MOV EAX,dword ptr [EBP + -0x64]
physicalLife_0048e4f8:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e4fb:
    TEST ECX,ECX
physicalLife_0048e4fd:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e504:
    JZ physicalLife_0048e50b
physicalLife_0048e506:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e50b:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e50e:
    ADD EAX,0x728
physicalLife_0048e513:
    MOV dword ptr [EBP + -0x6c],EAX
physicalLife_0048e516:
    MOV dword ptr [EBP + -0x4],0x2c
physicalLife_0048e51d:
    MOV dword ptr [EBP + -0x4],0x19
physicalLife_0048e524:
    MOV EAX,dword ptr [EBP + -0x6c]
physicalLife_0048e527:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e52a:
    TEST ECX,ECX
physicalLife_0048e52c:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e533:
    JZ physicalLife_0048e53a
physicalLife_0048e535:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e53a:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e53d:
    ADD EAX,0x71c
physicalLife_0048e542:
    MOV dword ptr [EBP + -0x74],EAX
physicalLife_0048e545:
    MOV dword ptr [EBP + -0x4],0x2d
physicalLife_0048e54c:
    MOV dword ptr [EBP + -0x4],0x18
physicalLife_0048e553:
    MOV EAX,dword ptr [EBP + -0x74]
physicalLife_0048e556:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e559:
    TEST ECX,ECX
physicalLife_0048e55b:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e562:
    JZ physicalLife_0048e569
physicalLife_0048e564:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e569:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e56c:
    ADD EAX,0x710
physicalLife_0048e571:
    MOV dword ptr [EBP + -0x7c],EAX
physicalLife_0048e574:
    MOV dword ptr [EBP + -0x4],0x2e
physicalLife_0048e57b:
    MOV dword ptr [EBP + -0x4],0x17
physicalLife_0048e582:
    MOV EAX,dword ptr [EBP + -0x7c]
physicalLife_0048e585:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e588:
    TEST ECX,ECX
physicalLife_0048e58a:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e591:
    JZ physicalLife_0048e598
physicalLife_0048e593:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e598:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e59b:
    ADD EAX,0x704
physicalLife_0048e5a0:
    MOV dword ptr [EBP - 0x84],EAX
physicalLife_0048e5a6:
    MOV dword ptr [EBP + -0x4],0x2f
physicalLife_0048e5ad:
    MOV dword ptr [EBP + -0x4],0x16
physicalLife_0048e5b4:
    MOV EAX,dword ptr [EBP - 0x84]
physicalLife_0048e5ba:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e5bd:
    TEST ECX,ECX
physicalLife_0048e5bf:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e5c6:
    JZ physicalLife_0048e5cd
physicalLife_0048e5c8:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e5cd:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e5d0:
    ADD EAX,0x6f8
physicalLife_0048e5d5:
    MOV dword ptr [EBP - 0x8c],EAX
physicalLife_0048e5db:
    MOV dword ptr [EBP + -0x4],0x30
physicalLife_0048e5e2:
    MOV dword ptr [EBP + -0x4],0x15
physicalLife_0048e5e9:
    MOV EAX,dword ptr [EBP - 0x8c]
physicalLife_0048e5ef:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e5f2:
    TEST ECX,ECX
physicalLife_0048e5f4:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e5fb:
    JZ physicalLife_0048e602
physicalLife_0048e5fd:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e602:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e605:
    ADD EAX,0x6ec
physicalLife_0048e60a:
    MOV dword ptr [EBP - 0x94],EAX
physicalLife_0048e610:
    MOV dword ptr [EBP + -0x4],0x31
physicalLife_0048e617:
    MOV dword ptr [EBP + -0x4],0x14
physicalLife_0048e61e:
    MOV EAX,dword ptr [EBP - 0x94]
physicalLife_0048e624:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e627:
    TEST ECX,ECX
physicalLife_0048e629:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e630:
    JZ physicalLife_0048e637
physicalLife_0048e632:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e637:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e63a:
    ADD EAX,0x6e0
physicalLife_0048e63f:
    MOV dword ptr [EBP - 0x9c],EAX
physicalLife_0048e645:
    MOV dword ptr [EBP + -0x4],0x32
physicalLife_0048e64c:
    MOV dword ptr [EBP + -0x4],0x13
physicalLife_0048e653:
    MOV EAX,dword ptr [EBP - 0x9c]
physicalLife_0048e659:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e65c:
    TEST ECX,ECX
physicalLife_0048e65e:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e665:
    JZ physicalLife_0048e66c
physicalLife_0048e667:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e66c:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e66f:
    ADD EAX,0x6d4
physicalLife_0048e674:
    MOV dword ptr [EBP - 0xa4],EAX
physicalLife_0048e67a:
    MOV dword ptr [EBP + -0x4],0x33
physicalLife_0048e681:
    MOV dword ptr [EBP + -0x4],0x12
physicalLife_0048e688:
    MOV EAX,dword ptr [EBP - 0xa4]
physicalLife_0048e68e:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e691:
    TEST ECX,ECX
physicalLife_0048e693:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e69a:
    JZ physicalLife_0048e6a1
physicalLife_0048e69c:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e6a1:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e6a4:
    ADD EAX,0x6c8
physicalLife_0048e6a9:
    MOV dword ptr [EBP - 0xac],EAX
physicalLife_0048e6af:
    MOV dword ptr [EBP + -0x4],0x34
physicalLife_0048e6b6:
    MOV dword ptr [EBP + -0x4],0x11
physicalLife_0048e6bd:
    MOV EAX,dword ptr [EBP - 0xac]
physicalLife_0048e6c3:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e6c6:
    TEST ECX,ECX
physicalLife_0048e6c8:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e6cf:
    JZ physicalLife_0048e6d6
physicalLife_0048e6d1:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e6d6:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e6d9:
    ADD EAX,0x6bc
physicalLife_0048e6de:
    MOV dword ptr [EBP - 0xb4],EAX
physicalLife_0048e6e4:
    MOV dword ptr [EBP + -0x4],0x35
physicalLife_0048e6eb:
    MOV dword ptr [EBP + -0x4],0x10
physicalLife_0048e6f2:
    MOV EAX,dword ptr [EBP - 0xb4]
physicalLife_0048e6f8:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e6fb:
    TEST ECX,ECX
physicalLife_0048e6fd:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e704:
    JZ physicalLife_0048e70b
physicalLife_0048e706:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e70b:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e70e:
    ADD EAX,0x6b0
physicalLife_0048e713:
    MOV dword ptr [EBP - 0xbc],EAX
physicalLife_0048e719:
    MOV dword ptr [EBP + -0x4],0x36
physicalLife_0048e720:
    MOV dword ptr [EBP + -0x4],0xf
physicalLife_0048e727:
    MOV EAX,dword ptr [EBP - 0xbc]
physicalLife_0048e72d:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e730:
    TEST ECX,ECX
physicalLife_0048e732:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e739:
    JZ physicalLife_0048e740
physicalLife_0048e73b:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e740:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e743:
    ADD EAX,0x6a4
physicalLife_0048e748:
    MOV dword ptr [EBP - 0xc4],EAX
physicalLife_0048e74e:
    MOV dword ptr [EBP + -0x4],0x37
physicalLife_0048e755:
    MOV dword ptr [EBP + -0x4],0xe
physicalLife_0048e75c:
    MOV EAX,dword ptr [EBP - 0xc4]
physicalLife_0048e762:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e765:
    TEST ECX,ECX
physicalLife_0048e767:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e76e:
    JZ physicalLife_0048e775
physicalLife_0048e770:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e775:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e778:
    ADD EAX,0x698
physicalLife_0048e77d:
    MOV dword ptr [EBP - 0xcc],EAX
physicalLife_0048e783:
    MOV dword ptr [EBP + -0x4],0x38
physicalLife_0048e78a:
    MOV dword ptr [EBP + -0x4],0xd
physicalLife_0048e791:
    MOV EAX,dword ptr [EBP - 0xcc]
physicalLife_0048e797:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e79a:
    TEST ECX,ECX
physicalLife_0048e79c:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e7a3:
    JZ physicalLife_0048e7aa
physicalLife_0048e7a5:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e7aa:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e7ad:
    ADD EAX,0x68c
physicalLife_0048e7b2:
    MOV dword ptr [EBP - 0xd4],EAX
physicalLife_0048e7b8:
    MOV dword ptr [EBP + -0x4],0x39
physicalLife_0048e7bf:
    MOV dword ptr [EBP + -0x4],0xc
physicalLife_0048e7c6:
    MOV EAX,dword ptr [EBP - 0xd4]
physicalLife_0048e7cc:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e7cf:
    TEST ECX,ECX
physicalLife_0048e7d1:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e7d8:
    JZ physicalLife_0048e7df
physicalLife_0048e7da:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e7df:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e7e2:
    ADD EAX,0x680
physicalLife_0048e7e7:
    MOV dword ptr [EBP - 0xdc],EAX
physicalLife_0048e7ed:
    MOV dword ptr [EBP + -0x4],0x3a
physicalLife_0048e7f4:
    MOV dword ptr [EBP + -0x4],0xb
physicalLife_0048e7fb:
    MOV EAX,dword ptr [EBP - 0xdc]
physicalLife_0048e801:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e804:
    TEST ECX,ECX
physicalLife_0048e806:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e80d:
    JZ physicalLife_0048e814
physicalLife_0048e80f:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e814:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e817:
    ADD EAX,0x674
physicalLife_0048e81c:
    MOV dword ptr [EBP - 0xe4],EAX
physicalLife_0048e822:
    MOV dword ptr [EBP + -0x4],0x3b
physicalLife_0048e829:
    MOV dword ptr [EBP + -0x4],0xa
physicalLife_0048e830:
    MOV EAX,dword ptr [EBP - 0xe4]
physicalLife_0048e836:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e839:
    TEST ECX,ECX
physicalLife_0048e83b:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e842:
    JZ physicalLife_0048e849
physicalLife_0048e844:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e849:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e84c:
    ADD EAX,0x668
physicalLife_0048e851:
    MOV dword ptr [EBP - 0xec],EAX
physicalLife_0048e857:
    MOV dword ptr [EBP + -0x4],0x3c
physicalLife_0048e85e:
    MOV dword ptr [EBP + -0x4],0x9
physicalLife_0048e865:
    MOV EAX,dword ptr [EBP - 0xec]
physicalLife_0048e86b:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048e86e:
    TEST ECX,ECX
physicalLife_0048e870:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048e877:
    JZ physicalLife_0048e87e
physicalLife_0048e879:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e87e:
    MOV dword ptr [EBP + -0x4],0x8
physicalLife_0048e885:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e888:
    MOV ECX,dword ptr [EAX + 0x65c]
physicalLife_0048e88e:
    TEST ECX,ECX
physicalLife_0048e890:
    MOV dword ptr [EAX + 0x65c],0x0
physicalLife_0048e89a:
    JZ physicalLife_0048e8a1
physicalLife_0048e89c:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e8a1:
    MOV dword ptr [EBP + -0x4],0x7
physicalLife_0048e8a8:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e8ab:
    MOV ECX,dword ptr [EAX + 0x658]
physicalLife_0048e8b1:
    TEST ECX,ECX
physicalLife_0048e8b3:
    MOV dword ptr [EAX + 0x658],0x0
physicalLife_0048e8bd:
    JZ physicalLife_0048e8c4
physicalLife_0048e8bf:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e8c4:
    MOV dword ptr [EBP + -0x4],0x6
physicalLife_0048e8cb:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e8ce:
    MOV ECX,dword ptr [EAX + 0x654]
physicalLife_0048e8d4:
    TEST ECX,ECX
physicalLife_0048e8d6:
    MOV dword ptr [EAX + 0x654],0x0
physicalLife_0048e8e0:
    JZ physicalLife_0048e8e7
physicalLife_0048e8e2:
    CALL physicalLifetimeReleaseReference
physicalLife_0048e8e7:
    MOV dword ptr [EBP + -0x4],0x5
physicalLife_0048e8ee:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e8f1:
    LEA ESI,[EAX + 0x644]
physicalLife_0048e8f7:
    XOR ECX,ECX
physicalLife_0048e8f9:
    MOV EBX,dword ptr [EAX + 0x648]
physicalLife_0048e8ff:
    TEST EBX,EBX
physicalLife_0048e901:
    JLE physicalLife_0048e917
physicalLife_0048e903:
    CMP EBX,0x6
physicalLife_0048e906:
    JL physicalLife_0048e912
physicalLife_0048e908:
    LEA EDX,[EBX + -0x6]
physicalLife_0048e90b:
    ADD ECX,0x5
physicalLife_0048e90e:
    CMP ECX,EDX
physicalLife_0048e910:
    JLE physicalLife_0048e90b
physicalLife_0048e912:
    INC ECX
physicalLife_0048e913:
    CMP ECX,EBX
physicalLife_0048e915:
    JL physicalLife_0048e912
physicalLife_0048e917:
    MOV EDX,dword ptr [ESI + 0x8]
physicalLife_0048e91a:
    TEST EDX,EDX
physicalLife_0048e91c:
    JZ physicalLife_0048e92a
physicalLife_0048e91e:
    MOV ECX,dword ptr [ESI + 0xc]
physicalLife_0048e921:
    MOV EAX,dword ptr [ECX]
physicalLife_0048e923:
    PUSH EDX
physicalLife_0048e924:
    CALL dword ptr [EAX + 0x24]
physicalLife_0048e927:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048e92a:
    MOV dword ptr [EBP + -0x4],0x4
physicalLife_0048e931:
    LEA EDX,[EAX + 0x634]
physicalLife_0048e937:
    XOR ECX,ECX
physicalLife_0048e939:
    CMP dword ptr [EAX + 0x638],0x0
physicalLife_0048e940:
    MOV dword ptr [EBP + -0x18],EDX
physicalLife_0048e943:
    MOV dword ptr [EBP + -0x14],ECX
physicalLife_0048e946:
    JLE physicalLife_0048e98d
physicalLife_0048e948:
    MOV EAX,dword ptr [EBP + -0x14]
physicalLife_0048e94b:
    LEA ECX,[EAX + EAX*0x1]
physicalLife_0048e94e:
    ADD ECX,ECX
physicalLife_0048e950:
    ADD ECX,ECX
physicalLife_0048e952:
    ADD ECX,ECX
physicalLife_0048e954:
    MOV EDX,dword ptr [EBP + -0x18]
physicalLife_0048e957:
    ADD ECX,dword ptr [EDX + 0x8]
physicalLife_0048e95a:
    MOV dword ptr [EBP + -0x2c],ECX
physicalLife_0048e95d:
    MOV dword ptr [EBP + -0x4],0x3d
physicalLife_0048e964:
    MOV dword ptr [EBP + -0x4],0x4
physicalLife_0048e96b:
    MOV EAX,dword ptr [EBP + -0x2c]
physicalLife_0048e96e:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_0048e971:
    TEST EDX,EDX
physicalLife_0048e973:
    JZ physicalLife_0048e97e
physicalLife_0048e975:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_0048e978:
    MOV EAX,dword ptr [ECX]
physicalLife_0048e97a:
    PUSH EDX
physicalLife_0048e97b:
    CALL dword ptr [EAX + 0x24]
physicalLife_0048e97e:
    MOV EAX,dword ptr [EBP + -0x14]
physicalLife_0048e981:
    INC EAX
physicalLife_0048e982:
    MOV EDX,dword ptr [EBP + -0x18]
physicalLife_0048e985:
    MOV dword ptr [EBP + -0x14],EAX
physicalLife_0048e988:
    CMP EAX,dword ptr [EDX + 0x4]
physicalLife_0048e98b:
    JL physicalLife_0048e948
physicalLife_0048e98d:
    MOV EAX,EDX
physicalLife_0048e98f:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_0048e992:
    TEST EDX,EDX
physicalLife_0048e994:
    JZ physicalLife_0048e99f
physicalLife_0048e996:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_0048e999:
    MOV EBX,dword ptr [ECX]
physicalLife_0048e99b:
    PUSH EDX
physicalLife_0048e99c:
    CALL dword ptr [EBX + 0x24]
physicalLife_0048e99f:
    MOV dword ptr [EBP + -0x4],0x3
physicalLife_0048e9a6:
    MOV ECX,dword ptr [EBP + -0x28]
physicalLife_0048e9a9:
    LEA EAX,[ECX + 0x624]
physicalLife_0048e9af:
    MOV EDX,dword ptr [ECX + 0x62c]
physicalLife_0048e9b5:
    TEST EDX,EDX
physicalLife_0048e9b7:
    JZ physicalLife_0048e9c5
physicalLife_0048e9b9:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_0048e9bc:
    MOV EAX,dword ptr [ECX]
physicalLife_0048e9be:
    PUSH EDX
physicalLife_0048e9bf:
    CALL dword ptr [EAX + 0x24]
physicalLife_0048e9c2:
    MOV ECX,dword ptr [EBP + -0x28]
physicalLife_0048e9c5:
    MOV dword ptr [EBP + -0x4],0x2
physicalLife_0048e9cc:
    LEA EAX,[ECX + 0x614]
physicalLife_0048e9d2:
    MOV EDX,dword ptr [ECX + 0x61c]
physicalLife_0048e9d8:
    TEST EDX,EDX
physicalLife_0048e9da:
    JZ physicalLife_0048e9e8
physicalLife_0048e9dc:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_0048e9df:
    MOV EAX,dword ptr [ECX]
physicalLife_0048e9e1:
    PUSH EDX
physicalLife_0048e9e2:
    CALL dword ptr [EAX + 0x24]
physicalLife_0048e9e5:
    MOV ECX,dword ptr [EBP + -0x28]
physicalLife_0048e9e8:
    PUSH EDX
    MOV EDX,dword ptr [physicalLifetimeTable009c9388]
    MOV dword ptr [ECX + 0x5b0],EDX
    POP EDX
physicalLife_0048e9f2:
    ADD ECX,0x5bc
physicalLife_0048e9f8:
    MOV dword ptr [EBP - 0xf4],ECX
physicalLife_0048e9fe:
    MOV dword ptr [EBP + -0x4],0x3e
physicalLife_0048ea05:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_0048ea0c:
    PUSH offset physicalLifetimeNative00444e88
physicalLife_0048ea11:
    PUSH 0xc
physicalLife_0048ea13:
    PUSH 0x4
physicalLife_0048ea15:
    PUSH dword ptr [EBP - 0xf4]
physicalLife_0048ea1b:
    CALL DestroyPhysicalArray
physicalLife_0048ea20:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalLife_0048ea27:
    MOV ECX,dword ptr [EBP + -0x28]
physicalLife_0048ea2a:
    CALL physicalLifetimeNative0048eb44
physicalLife_0048ea2f:
    MOV EDI,dword ptr [EBP + -0x24]
physicalLife_0048ea32:
    MOV ESI,dword ptr [EBP + -0x20]
physicalLife_0048ea35:
    MOV EBX,dword ptr [EBP + -0x1c]
physicalLife_0048ea38:
    MOV ECX,dword ptr [EBP + -0xc]
physicalLife_0048ea3b:
    MOV dword ptr FS:[0x0],ECX
physicalLife_0048ea42:
    MOV ESP,EBP
physicalLife_0048ea44:
    POP EBP
physicalLife_0048ea45:
    RET
