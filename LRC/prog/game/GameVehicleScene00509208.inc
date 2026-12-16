// Complete source00509208 from output/replay_all_existing; garage_scene_source.py.
// Compiled calls/required mutable owners replace all absolute EXE dependencies.
    scene_00509208:
        PUSH EDI
    scene_00509209:
        PUSH ESI
    scene_0050920a:
        PUSH EBX
    scene_0050920b:
        SUB ESP,0x94
    scene_00509211:
        MOV EDI,EDX
    scene_00509213:
        MOV ESI,ECX
    scene_00509215:
        PUSH EDI
    scene_00509216:
        PUSH ESI
    scene_00509217:
        PUSH EAX
        MOV EAX,sceneReplayFrame
        MOV EAX,dword ptr [EAX]
        XCHG EAX,dword ptr [ESP]
    scene_0050921d:
        MOV ECX,sceneReplayStorage
        MOV ECX,dword ptr [ECX]
    scene_00509223:
        CALL sceneReplaySample
    scene_00509228:
        FLD dword ptr [EAX]
    scene_0050922a:
        MOV ECX,ESI
    scene_0050922c:
        FSTP dword ptr [ESP + 0x18]
    scene_00509230:
        FLD dword ptr [EAX + 0x4]
    scene_00509233:
        FSTP dword ptr [ESP + 0x20]
    scene_00509237:
        FLD dword ptr [EAX + 0x8]
    scene_0050923a:
        FSTP dword ptr [ESP + 0x1c]
    scene_0050923e:
        FLD dword ptr [EAX + 0xc]
    scene_00509241:
        FSTP qword ptr [ESP + 0x28]
    scene_00509245:
        FLD dword ptr [EAX + 0x10]
    scene_00509248:
        FSTP qword ptr [ESP + 0x30]
    scene_0050924c:
        FLD dword ptr [EAX + 0x14]
    scene_0050924f:
        FSTP qword ptr [ESP + 0x40]
    scene_00509253:
        FLD dword ptr [EAX + 0x18]
    scene_00509256:
        FSTP qword ptr [ESP + 0x38]
    scene_0050925a:
        CALL sceneResetTransition
    scene_0050925f:
        MOV EBX,EAX
    scene_00509261:
        MOV ECX,sceneReplayStorage
        MOV ECX,dword ptr [ECX]
    scene_00509267:
        MOV EAX,dword ptr [ECX]
    scene_00509269:
        MOV EDX,sceneReplayFrame
        MOV EDX,dword ptr [EDX]
    scene_0050926f:
        DEC EAX
    scene_00509270:
        CMP EDX,EAX
    scene_00509272:
        JGE scene_0050969b
    scene_00509278:
        CMP EBX,-0x1
    scene_0050927b:
        JZ scene_0050969b
    scene_00509281:
        INC EDX
    scene_00509282:
        PUSH EDI
    scene_00509283:
        PUSH ESI
    scene_00509284:
        PUSH EDX
    scene_00509285:
        CALL sceneReplaySample
    scene_0050928a:
        MOV EDX,EAX
    scene_0050928c:
        CMP EBX,0x1
    scene_0050928f:
        JNZ scene_005092c6
    scene_00509291:
        FLD dword ptr [EDX]
    scene_00509293:
        FSTP dword ptr [ESP + 0x18]
    scene_00509297:
        FLD dword ptr [EDX + 0x4]
    scene_0050929a:
        FSTP dword ptr [ESP + 0x20]
    scene_0050929e:
        FLD dword ptr [EDX + 0x8]
    scene_005092a1:
        FSTP dword ptr [ESP + 0x1c]
    scene_005092a5:
        FLD dword ptr [EDX + 0xc]
    scene_005092a8:
        FSTP qword ptr [ESP + 0x28]
    scene_005092ac:
        FLD dword ptr [EDX + 0x10]
    scene_005092af:
        FSTP qword ptr [ESP + 0x30]
    scene_005092b3:
        FLD dword ptr [EDX + 0x14]
    scene_005092b6:
        FSTP qword ptr [ESP + 0x40]
    scene_005092ba:
        FLD dword ptr [EDX + 0x18]
    scene_005092bd:
        FSTP qword ptr [ESP + 0x38]
    scene_005092c1:
        JMP scene_0050969b
    scene_005092c6:
        PUSH EAX
        MOV EAX,sceneReplayInterpolation
        FLD dword ptr [EAX]
        POP EAX
    scene_005092cc:
        FLD dword ptr [sceneConstant008fc184]
    scene_005092d2:
        FSUB st(0), ST(1)
    scene_005092d4:
        FST dword ptr [ESP + 0x4]
    scene_005092d8:
        FLD dword ptr [ESP + 0x18]
    scene_005092dc:
        FMUL st(0), ST(1)
    scene_005092de:
        FLD dword ptr [ESP + 0x20]
    scene_005092e2:
        FMUL st(0), ST(2)
    scene_005092e4:
        FLD dword ptr [ESP + 0x1c]
    scene_005092e8:
        FMULP ST(3), ST(0)
    scene_005092ea:
        FLD dword ptr [EDX]
    scene_005092ec:
        FMUL st(0), ST(4)
    scene_005092ee:
        FADDP ST(2), ST(0)
    scene_005092f0:
        FLD dword ptr [EDX + 0x4]
    scene_005092f3:
        FMUL st(0), ST(4)
    scene_005092f5:
        FADDP ST(1), ST(0)
    scene_005092f7:
        FLD dword ptr [EDX + 0x8]
    scene_005092fa:
        FMUL st(0), ST(4)
    scene_005092fc:
        FADDP ST(3), ST(0)
    scene_005092fe:
        FXCH ST(1)
    scene_00509300:
        FSTP dword ptr [ESP + 0x18]
    scene_00509304:
        FSTP dword ptr [ESP + 0x20]
    scene_00509308:
        FSTP dword ptr [ESP + 0x1c]
    scene_0050930c:
        FLD dword ptr [EDX + 0xc]
    scene_0050930f:
        FST dword ptr [ESP]
    scene_00509312:
        FLD dword ptr [EDX + 0x10]
    scene_00509315:
        FST dword ptr [ESP + 0x8]
    scene_00509319:
        FLD dword ptr [EDX + 0x14]
    scene_0050931c:
        FST dword ptr [ESP + 0x10]
    scene_00509320:
        FLD dword ptr [EDX + 0x18]
    scene_00509323:
        FST dword ptr [ESP + 0xc]
    scene_00509327:
        FLD qword ptr [ESP + 0x28]
    scene_0050932b:
        FMULP ST(4), ST(0)
    scene_0050932d:
        FLD qword ptr [ESP + 0x30]
    scene_00509331:
        FMULP ST(3), ST(0)
    scene_00509333:
        FXCH ST(2)
    scene_00509335:
        FADDP ST(3), ST(0)
    scene_00509337:
        FLD qword ptr [ESP + 0x40]
    scene_0050933b:
        FMULP ST(1), ST(0)
    scene_0050933d:
        FADDP ST(2), ST(0)
    scene_0050933f:
        FLD qword ptr [ESP + 0x38]
    scene_00509343:
        FMULP ST(1), ST(0)
    scene_00509345:
        FADDP ST(1), ST(0)
    scene_00509347:
        FST dword ptr [ESP + 0x14]
    scene_0050934b:
        FCOMP dword ptr [sceneConstant008fc188]
    scene_00509351:
        FNSTSW AX
    scene_00509353:
        SAHF
    scene_00509354:
        JC scene_005094eb
    scene_0050935a:
        FLD dword ptr [sceneConstant008fc190]
    scene_00509360:
        FLD dword ptr [sceneConstant008fc194]
    scene_00509366:
        FXCH ST(2)
    scene_00509368:
        FCOM dword ptr [sceneConstant008fc18c]
    scene_0050936e:
        FNSTSW AX
    scene_00509370:
        SAHF
    scene_00509371:
        JA scene_005093a1
    scene_00509373:
        FLD dword ptr [ESP + 0x14]
    scene_00509377:
        FMULP ST(2), ST(0)
    scene_00509379:
        FLD dword ptr [sceneConstant008fc184]
    scene_0050937f:
        FADD ST(2), ST(0)
    scene_00509381:
        FXCH ST(2)
    scene_00509383:
        FMUL st(0), ST(0)
    scene_00509385:
        FMULP ST(3), ST(0)
    scene_00509387:
        FLD ST(0)
    scene_00509389:
        FMUL st(0), ST(3)
    scene_0050938b:
        FLD dword ptr [sceneConstant008fc198]
    scene_00509391:
        FADD st(0), ST(2)
    scene_00509393:
        FADD st(0), ST(2)
    scene_00509395:
        FMULP ST(1), ST(0)
    scene_00509397:
        FADDP ST(2), ST(0)
    scene_00509399:
        FXCH ST(2)
    scene_0050939b:
        FADDP ST(1), ST(0)
    scene_0050939d:
        FMULP ST(1), ST(0)
    scene_0050939f:
        JMP scene_005093d3
    scene_005093a1:
        FSTP ST(0)
    scene_005093a3:
        FLD dword ptr [ESP + 0x14]
    scene_005093a7:
        FMULP ST(1), ST(0)
    scene_005093a9:
        FLD dword ptr [sceneConstant008fc184]
    scene_005093af:
        FADD ST(1), ST(0)
    scene_005093b1:
        FXCH ST(1)
    scene_005093b3:
        FMUL st(0), ST(0)
    scene_005093b5:
        FMULP ST(2), ST(0)
    scene_005093b7:
        FLD dword ptr [ESP + 0x4]
    scene_005093bb:
        FLD ST(0)
    scene_005093bd:
        FMUL st(0), ST(3)
    scene_005093bf:
        FLD dword ptr [sceneConstant008fc198]
    scene_005093c5:
        FADD st(0), ST(2)
    scene_005093c7:
        FADD st(0), ST(2)
    scene_005093c9:
        FMULP ST(1), ST(0)
    scene_005093cb:
        FADD st(0), ST(2)
    scene_005093cd:
        FADDP ST(3), ST(0)
    scene_005093cf:
        FMULP ST(2), ST(0)
    scene_005093d1:
        FSUBRP ST(1), ST(0)
    scene_005093d3:
        FLD dword ptr [ESP]
    scene_005093d6:
        FLD qword ptr [ESP + 0x28]
    scene_005093da:
        FSUB ST(1), ST(0)
    scene_005093dc:
        FXCH ST(1)
    scene_005093de:
        FMUL st(0), ST(2)
    scene_005093e0:
        FADDP ST(1), ST(0)
    scene_005093e2:
        FST qword ptr [ESP + 0x28]
    scene_005093e6:
        FST dword ptr [ESP + 0x78]
    scene_005093ea:
        FLD dword ptr [EDX + 0x10]
    scene_005093ed:
        FXCH ST(1)
    scene_005093ef:
        FMUL st(0), ST(0)
    scene_005093f1:
        FLD qword ptr [ESP + 0x30]
    scene_005093f5:
        FSUB ST(2), ST(0)
    scene_005093f7:
        FXCH ST(2)
    scene_005093f9:
        FMUL st(0), ST(3)
    scene_005093fb:
        FADDP ST(2), ST(0)
    scene_005093fd:
        FXCH ST(1)
    scene_005093ff:
        FST qword ptr [ESP + 0x30]
    scene_00509403:
        FST dword ptr [ESP + 0x7c]
    scene_00509407:
        FMUL st(0), ST(0)
    scene_00509409:
        FLD dword ptr [EDX + 0x14]
    scene_0050940c:
        FXCH ST(1)
    scene_0050940e:
        FADDP ST(2), ST(0)
    scene_00509410:
        FLD qword ptr [ESP + 0x40]
    scene_00509414:
        FSUB ST(1), ST(0)
    scene_00509416:
        FXCH ST(1)
    scene_00509418:
        FMUL st(0), ST(3)
    scene_0050941a:
        FADDP ST(1), ST(0)
    scene_0050941c:
        FST qword ptr [ESP + 0x40]
    scene_00509420:
        FST dword ptr [ESP + 0x80]
    scene_00509427:
        FMUL st(0), ST(0)
    scene_00509429:
        FLD dword ptr [EDX + 0x18]
    scene_0050942c:
        FXCH ST(1)
    scene_0050942e:
        FADDP ST(2), ST(0)
    scene_00509430:
        FLD qword ptr [ESP + 0x38]
    scene_00509434:
        FSUB ST(1), ST(0)
    scene_00509436:
        FXCH ST(1)
    scene_00509438:
        FMULP ST(3), ST(0)
    scene_0050943a:
        FADDP ST(2), ST(0)
    scene_0050943c:
        FXCH ST(1)
    scene_0050943e:
        FST qword ptr [ESP + 0x38]
    scene_00509442:
        FMUL st(0), ST(0)
    scene_00509444:
        FADDP ST(1), ST(0)
    scene_00509446:
        FLD dword ptr [sceneConstant008fc19c]
    scene_0050944c:
        FLD dword ptr [sceneConstant008fc1a0]
    scene_00509452:
        FADD st(0), ST(2)
    scene_00509454:
        FLD dword ptr [sceneConstant008fc1a4]
    scene_0050945a:
        FMUL ST(1), ST(0)
    scene_0050945c:
        FXCH ST(1)
    scene_0050945e:
        FADD st(0), ST(2)
    scene_00509460:
        FXCH ST(3)
    scene_00509462:
        FCOM qword ptr [sceneConstant008fc118]
    scene_00509468:
        FNSTSW AX
    scene_0050946a:
        SAHF
    scene_0050946b:
        JA scene_005094a2
    scene_0050946d:
        FLD ST(3)
    scene_0050946f:
        FMUL st(0), ST(0)
    scene_00509471:
        FMUL st(0), ST(1)
    scene_00509473:
        FLD dword ptr [sceneConstant008fc1a0]
    scene_00509479:
        FADDP ST(1), ST(0)
    scene_0050947b:
        FMUL st(0), ST(2)
    scene_0050947d:
        FADD st(0), ST(3)
    scene_0050947f:
        FMULP ST(4), ST(0)
    scene_00509481:
        FCOM qword ptr [sceneConstant008fc120]
    scene_00509487:
        FNSTSW AX
    scene_00509489:
        SAHF
    scene_0050948a:
        JA scene_005094a2
    scene_0050948c:
        FLD ST(3)
    scene_0050948e:
        FMUL st(0), ST(0)
    scene_00509490:
        FMULP ST(1), ST(0)
    scene_00509492:
        FLD dword ptr [sceneConstant008fc1a0]
    scene_00509498:
        FADD ST(1), ST(0)
    scene_0050949a:
        FXCH ST(1)
    scene_0050949c:
        FMUL st(0), ST(2)
    scene_0050949e:
        FADD st(0), ST(3)
    scene_005094a0:
        FMULP ST(4), ST(0)
    scene_005094a2:
        FSTP ST(2)
    scene_005094a4:
        FSTP ST(0)
    scene_005094a6:
        FSTP ST(0)
    scene_005094a8:
        FLD qword ptr [ESP + 0x28]
    scene_005094ac:
        FMUL st(0), ST(1)
    scene_005094ae:
        FST qword ptr [ESP + 0x28]
    scene_005094b2:
        FSTP dword ptr [ESP + 0x78]
    scene_005094b6:
        FLD qword ptr [ESP + 0x30]
    scene_005094ba:
        FMUL st(0), ST(1)
    scene_005094bc:
        FST qword ptr [ESP + 0x30]
    scene_005094c0:
        FSTP dword ptr [ESP + 0x7c]
    scene_005094c4:
        FLD qword ptr [ESP + 0x40]
    scene_005094c8:
        FMUL st(0), ST(1)
    scene_005094ca:
        FST qword ptr [ESP + 0x40]
    scene_005094ce:
        FSTP dword ptr [ESP + 0x80]
    scene_005094d5:
        FLD qword ptr [ESP + 0x38]
    scene_005094d9:
        FMULP ST(1), ST(0)
    scene_005094db:
        FST qword ptr [ESP + 0x38]
    scene_005094df:
        FSTP dword ptr [ESP + 0x84]
    scene_005094e6:
        JMP scene_0050969b
    scene_005094eb:
        FLD dword ptr [ESP]
    scene_005094ee:
        FCHS
    scene_005094f0:
        FSTP dword ptr [ESP]
    scene_005094f3:
        FLD dword ptr [ESP + 0x8]
    scene_005094f7:
        FCHS
    scene_005094f9:
        FSTP dword ptr [ESP + 0x8]
    scene_005094fd:
        FLD dword ptr [ESP + 0x10]
    scene_00509501:
        FCHS
    scene_00509503:
        FSTP dword ptr [ESP + 0x10]
    scene_00509507:
        FLD dword ptr [ESP + 0xc]
    scene_0050950b:
        FCHS
    scene_0050950d:
        FSTP dword ptr [ESP + 0xc]
    scene_00509511:
        FLD dword ptr [ESP + 0x14]
    scene_00509515:
        FCHS
    scene_00509517:
        FSTP dword ptr [ESP + 0x14]
    scene_0050951b:
        FLD dword ptr [sceneConstant008fc190]
    scene_00509521:
        FLD dword ptr [sceneConstant008fc194]
    scene_00509527:
        FXCH ST(2)
    scene_00509529:
        FCOM dword ptr [sceneConstant008fc18c]
    scene_0050952f:
        FNSTSW AX
    scene_00509531:
        SAHF
    scene_00509532:
        JA scene_00509562
    scene_00509534:
        FLD dword ptr [ESP + 0x14]
    scene_00509538:
        FMULP ST(2), ST(0)
    scene_0050953a:
        FLD dword ptr [sceneConstant008fc184]
    scene_00509540:
        FADD ST(2), ST(0)
    scene_00509542:
        FXCH ST(2)
    scene_00509544:
        FMUL st(0), ST(0)
    scene_00509546:
        FMULP ST(3), ST(0)
    scene_00509548:
        FLD ST(0)
    scene_0050954a:
        FMUL st(0), ST(3)
    scene_0050954c:
        FLD dword ptr [sceneConstant008fc198]
    scene_00509552:
        FADD st(0), ST(2)
    scene_00509554:
        FADD st(0), ST(2)
    scene_00509556:
        FMULP ST(1), ST(0)
    scene_00509558:
        FADDP ST(2), ST(0)
    scene_0050955a:
        FXCH ST(2)
    scene_0050955c:
        FADDP ST(1), ST(0)
    scene_0050955e:
        FMULP ST(1), ST(0)
    scene_00509560:
        JMP scene_00509594
    scene_00509562:
        FSTP ST(0)
    scene_00509564:
        FLD dword ptr [ESP + 0x14]
    scene_00509568:
        FMULP ST(1), ST(0)
    scene_0050956a:
        FLD dword ptr [sceneConstant008fc184]
    scene_00509570:
        FADD ST(1), ST(0)
    scene_00509572:
        FXCH ST(1)
    scene_00509574:
        FMUL st(0), ST(0)
    scene_00509576:
        FMULP ST(2), ST(0)
    scene_00509578:
        FLD dword ptr [ESP + 0x4]
    scene_0050957c:
        FLD ST(0)
    scene_0050957e:
        FMUL st(0), ST(3)
    scene_00509580:
        FLD dword ptr [sceneConstant008fc198]
    scene_00509586:
        FADD st(0), ST(2)
    scene_00509588:
        FADD st(0), ST(2)
    scene_0050958a:
        FMULP ST(1), ST(0)
    scene_0050958c:
        FADD st(0), ST(2)
    scene_0050958e:
        FADDP ST(3), ST(0)
    scene_00509590:
        FMULP ST(2), ST(0)
    scene_00509592:
        FSUBRP ST(1), ST(0)
    scene_00509594:
        FLD dword ptr [ESP]
    scene_00509597:
        FLD qword ptr [ESP + 0x28]
    scene_0050959b:
        FSUB ST(1), ST(0)
    scene_0050959d:
        FXCH ST(1)
    scene_0050959f:
        FMUL st(0), ST(2)
    scene_005095a1:
        FADDP ST(1), ST(0)
    scene_005095a3:
        FST qword ptr [ESP + 0x28]
    scene_005095a7:
        FMUL st(0), ST(0)
    scene_005095a9:
        FLD dword ptr [ESP + 0x8]
    scene_005095ad:
        FLD qword ptr [ESP + 0x30]
    scene_005095b1:
        FSUB ST(1), ST(0)
    scene_005095b3:
        FXCH ST(1)
    scene_005095b5:
        FMUL st(0), ST(3)
    scene_005095b7:
        FADDP ST(1), ST(0)
    scene_005095b9:
        FST qword ptr [ESP + 0x30]
    scene_005095bd:
        FMUL st(0), ST(0)
    scene_005095bf:
        FLD dword ptr [ESP + 0x10]
    scene_005095c3:
        FXCH ST(1)
    scene_005095c5:
        FADDP ST(2), ST(0)
    scene_005095c7:
        FLD qword ptr [ESP + 0x40]
    scene_005095cb:
        FSUB ST(1), ST(0)
    scene_005095cd:
        FXCH ST(1)
    scene_005095cf:
        FMUL st(0), ST(3)
    scene_005095d1:
        FADDP ST(1), ST(0)
    scene_005095d3:
        FST qword ptr [ESP + 0x40]
    scene_005095d7:
        FLD dword ptr [ESP + 0xc]
    scene_005095db:
        FXCH ST(1)
    scene_005095dd:
        FMUL st(0), ST(0)
    scene_005095df:
        FLD qword ptr [ESP + 0x38]
    scene_005095e3:
        FSUB ST(2), ST(0)
    scene_005095e5:
        FXCH ST(2)
    scene_005095e7:
        FMULP ST(4), ST(0)
    scene_005095e9:
        FXCH ST(3)
    scene_005095eb:
        FADDP ST(1), ST(0)
    scene_005095ed:
        FXCH ST(2)
    scene_005095ef:
        FADDP ST(1), ST(0)
    scene_005095f1:
        FXCH ST(1)
    scene_005095f3:
        FST qword ptr [ESP + 0x38]
    scene_005095f7:
        FMUL st(0), ST(0)
    scene_005095f9:
        FADDP ST(1), ST(0)
    scene_005095fb:
        FLD dword ptr [sceneConstant008fc19c]
    scene_00509601:
        FLD dword ptr [sceneConstant008fc1a0]
    scene_00509607:
        FADD st(0), ST(2)
    scene_00509609:
        FLD dword ptr [sceneConstant008fc1a4]
    scene_0050960f:
        FMUL ST(1), ST(0)
    scene_00509611:
        FXCH ST(1)
    scene_00509613:
        FADD st(0), ST(2)
    scene_00509615:
        FXCH ST(3)
    scene_00509617:
        FCOM qword ptr [sceneConstant008fc118]
    scene_0050961d:
        FNSTSW AX
    scene_0050961f:
        SAHF
    scene_00509620:
        JA scene_00509657
    scene_00509622:
        FLD ST(3)
    scene_00509624:
        FMUL st(0), ST(0)
    scene_00509626:
        FMUL st(0), ST(1)
    scene_00509628:
        FLD dword ptr [sceneConstant008fc1a0]
    scene_0050962e:
        FADDP ST(1), ST(0)
    scene_00509630:
        FMUL st(0), ST(2)
    scene_00509632:
        FADD st(0), ST(3)
    scene_00509634:
        FMULP ST(4), ST(0)
    scene_00509636:
        FCOM qword ptr [sceneConstant008fc120]
    scene_0050963c:
        FNSTSW AX
    scene_0050963e:
        SAHF
    scene_0050963f:
        JA scene_00509657
    scene_00509641:
        FLD ST(3)
    scene_00509643:
        FMUL st(0), ST(0)
    scene_00509645:
        FMULP ST(1), ST(0)
    scene_00509647:
        FLD dword ptr [sceneConstant008fc1a0]
    scene_0050964d:
        FADD ST(1), ST(0)
    scene_0050964f:
        FXCH ST(1)
    scene_00509651:
        FMUL st(0), ST(2)
    scene_00509653:
        FADD st(0), ST(3)
    scene_00509655:
        FMULP ST(4), ST(0)
    scene_00509657:
        FSTP ST(2)
    scene_00509659:
        FSTP ST(0)
    scene_0050965b:
        FSTP ST(0)
    scene_0050965d:
        FLD qword ptr [ESP + 0x28]
    scene_00509661:
        FMUL st(0), ST(1)
    scene_00509663:
        FST qword ptr [ESP + 0x28]
    scene_00509667:
        FSTP dword ptr [ESP + 0x78]
    scene_0050966b:
        FLD qword ptr [ESP + 0x30]
    scene_0050966f:
        FMUL st(0), ST(1)
    scene_00509671:
        FST qword ptr [ESP + 0x30]
    scene_00509675:
        FSTP dword ptr [ESP + 0x7c]
    scene_00509679:
        FLD qword ptr [ESP + 0x40]
    scene_0050967d:
        FMUL st(0), ST(1)
    scene_0050967f:
        FST qword ptr [ESP + 0x40]
    scene_00509683:
        FSTP dword ptr [ESP + 0x80]
    scene_0050968a:
        FLD qword ptr [ESP + 0x38]
    scene_0050968e:
        FMULP ST(1), ST(0)
    scene_00509690:
        FST qword ptr [ESP + 0x38]
    scene_00509694:
        FSTP dword ptr [ESP + 0x84]
    scene_0050969b:
        FLD qword ptr [ESP + 0x38]
    scene_0050969f:
        FLD ST(0)
    scene_005096a1:
        FMUL st(0), ST(0)
    scene_005096a3:
        FLD qword ptr [ESP + 0x28]
    scene_005096a7:
        FLD ST(0)
    scene_005096a9:
        FMUL st(0), ST(0)
    scene_005096ab:
        FADD dword ptr [sceneConstant008fc1a8]
    scene_005096b1:
        FADD st(0), ST(2)
    scene_005096b3:
        MOV EAX,dword ptr [ESP + 0xa4]
    scene_005096ba:
        FMUL dword ptr [sceneConstant008fc1ac]
    scene_005096c0:
        FSTP dword ptr [ESP + 0x48]
    scene_005096c4:
        FLD qword ptr [ESP + 0x40]
    scene_005096c8:
        FLD ST(0)
    scene_005096ca:
        FMUL st(0), ST(4)
    scene_005096cc:
        FLD ST(2)
    scene_005096ce:
        MOV EDX,dword ptr [ESP + 0x48]
    scene_005096d2:
        FLD qword ptr [ESP + 0x30]
    scene_005096d6:
        FMUL ST(1), ST(0)
    scene_005096d8:
        FXCH ST(1)
    scene_005096da:
        FSUB st(0), ST(2)
    scene_005096dc:
        FMUL dword ptr [sceneConstant008fc1ac]
    scene_005096e2:
        FLD ST(1)
    scene_005096e4:
        FMUL st(0), ST(7)
    scene_005096e6:
        FXCH ST(1)
    scene_005096e8:
        FSTP dword ptr [ESP + 0x54]
    scene_005096ec:
        FLD ST(4)
    scene_005096ee:
        FMUL st(0), ST(4)
    scene_005096f0:
        FADD st(0), ST(1)
    scene_005096f2:
        FXCH ST(5)
    scene_005096f4:
        FMUL ST(7), ST(0)
    scene_005096f6:
        MOV ESI,dword ptr [ESP + 0x54]
    scene_005096fa:
        FXCH ST(5)
    scene_005096fc:
        FMUL dword ptr [sceneConstant008fc1ac]
    scene_00509702:
        FST dword ptr [ESP + 0x14]
    scene_00509706:
        FSTP dword ptr [ESP + 0x60]
    scene_0050970a:
        FLD ST(1)
    scene_0050970c:
        FMUL st(0), ST(5)
    scene_0050970e:
        FADDP ST(3), ST(0)
    scene_00509710:
        FXCH ST(3)
    scene_00509712:
        FMUL ST(4), ST(0)
    scene_00509714:
        FXCH ST(3)
    scene_00509716:
        FSUBP ST(4), ST(0)
    scene_00509718:
        FXCH ST(1)
    scene_0050971a:
        FMUL dword ptr [sceneConstant008fc1ac]
    scene_00509720:
        FSTP dword ptr [ESP + 0x4c]
    scene_00509724:
        FLD ST(0)
    scene_00509726:
        FMUL st(0), ST(0)
    scene_00509728:
        MOV ECX,dword ptr [ESP + 0x4c]
    scene_0050972c:
        FADD dword ptr [sceneConstant008fc1a8]
    scene_00509732:
        FADD st(0), ST(4)
    scene_00509734:
        FMUL dword ptr [sceneConstant008fc1ac]
    scene_0050973a:
        FSTP dword ptr [ESP + 0x58]
    scene_0050973e:
        FLD ST(0)
    scene_00509740:
        FMUL st(0), ST(2)
    scene_00509742:
        FSUB st(0), ST(5)
    scene_00509744:
        FMUL dword ptr [sceneConstant008fc1ac]
    scene_0050974a:
        FXCH ST(1)
    scene_0050974c:
        FMUL st(0), ST(2)
    scene_0050974e:
        FADDP ST(5), ST(0)
    scene_00509750:
        FST dword ptr [ESP + 0x64]
    scene_00509754:
        FXCH ST(1)
    scene_00509756:
        FMUL st(0), ST(0)
    scene_00509758:
        MOV EDI,dword ptr [ESP + 0x58]
    scene_0050975c:
        FXCH ST(2)
    scene_0050975e:
        FMUL dword ptr [sceneConstant008fc1ac]
    scene_00509764:
        FXCH ST(1)
    scene_00509766:
        FCHS
    scene_00509768:
        FXCH ST(1)
    scene_0050976a:
        FSTP dword ptr [ESP + 0x50]
    scene_0050976e:
        MOV EBX,dword ptr [ESP + 0x50]
    scene_00509772:
        FXCH ST(3)
    scene_00509774:
        FMUL dword ptr [sceneConstant008fc1ac]
    scene_0050977a:
        FSTP dword ptr [ESP + 0x5c]
    scene_0050977e:
        FADD dword ptr [sceneConstant008fc1a8]
    scene_00509784:
        FADDP ST(1), ST(0)
    scene_00509786:
        FMUL dword ptr [sceneConstant008fc1ac]
    scene_0050978c:
        FST dword ptr [ESP + 0x68]
    scene_00509790:
        FLD dword ptr [ESP + 0x18]
    scene_00509794:
        FXCH ST(1)
    scene_00509796:
        FCHS
    scene_00509798:
        FXCH ST(1)
    scene_0050979a:
        FSTP dword ptr [ESP + 0x6c]
    scene_0050979e:
        FLD dword ptr [ESP + 0x20]
    scene_005097a2:
        FSTP dword ptr [ESP + 0x70]
    scene_005097a6:
        FLD dword ptr [ESP + 0x1c]
    scene_005097aa:
        FSTP dword ptr [ESP + 0x74]
    scene_005097ae:
        MOV dword ptr [EAX],EDX
    scene_005097b0:
        MOV dword ptr [EAX + 0x4],ECX
    scene_005097b3:
        MOV EDX,dword ptr [ESP + 0x5c]
    scene_005097b7:
        MOV dword ptr [EAX + 0x8],EBX
    scene_005097ba:
        MOV dword ptr [EAX + 0xc],ESI
    scene_005097bd:
        MOV dword ptr [EAX + 0x10],EDI
    scene_005097c0:
        MOV dword ptr [EAX + 0x14],EDX
    scene_005097c3:
        MOV EDX,dword ptr [ESP + 0x60]
    scene_005097c7:
        MOV dword ptr [EAX + 0x18],EDX
    scene_005097ca:
        MOV EDX,dword ptr [ESP + 0x64]
    scene_005097ce:
        MOV dword ptr [EAX + 0x1c],EDX
    scene_005097d1:
        MOV EDX,dword ptr [ESP + 0x68]
    scene_005097d5:
        MOV dword ptr [EAX + 0x20],EDX
    scene_005097d8:
        MOV EDX,dword ptr [ESP + 0x6c]
    scene_005097dc:
        MOV dword ptr [EAX + 0x24],EDX
    scene_005097df:
        MOV EDX,dword ptr [ESP + 0x70]
    scene_005097e3:
        MOV dword ptr [EAX + 0x28],EDX
    scene_005097e6:
        MOV EDX,dword ptr [ESP + 0x74]
    scene_005097ea:
        MOV dword ptr [EAX + 0x2c],EDX
    scene_005097ed:
        FLD dword ptr [ESP + 0x14]
    scene_005097f1:
        FCHS
    scene_005097f3:
        FSTP dword ptr [ESP + 0x88]
    scene_005097fa:
        FXCH ST(1)
    scene_005097fc:
        FSTP dword ptr [ESP + 0x8c]
    scene_00509803:
        FSTP dword ptr [ESP + 0x90]
    scene_0050980a:
        MOV EDX,dword ptr [ESP + 0x88]
    scene_00509811:
        MOV dword ptr [EAX + 0x18],EDX
    scene_00509814:
        MOV EDX,dword ptr [ESP + 0x8c]
    scene_0050981b:
        MOV dword ptr [EAX + 0x1c],EDX
    scene_0050981e:
        MOV EDX,dword ptr [ESP + 0x90]
    scene_00509825:
        MOV dword ptr [EAX + 0x20],EDX
    scene_00509828:
        ADD ESP,0x94
    scene_0050982e:
        POP EBX
    scene_0050982f:
        POP ESI
    scene_00509830:
        POP EDI
    scene_00509831:
        RET 0x4
