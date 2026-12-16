//Complete original0046f10c; recovery\native\output\garage_physical_runtime_tails\function_0046f10c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0046f10c:
    PUSH EDI
physicalRuntime_0046f10d:
    PUSH ESI
physicalRuntime_0046f10e:
    PUSH EBP
physicalRuntime_0046f10f:
    PUSH EBX
physicalRuntime_0046f110:
    SUB ESP,0x94
physicalRuntime_0046f116:
    MOV EBP,ECX
physicalRuntime_0046f118:
    MOV EBX,dword ptr [ESP + 0xa8]
physicalRuntime_0046f11f:
    MOV EAX,dword ptr [EBX + 0x44]
physicalRuntime_0046f122:
    FLD dword ptr [EBX + 0x44]
physicalRuntime_0046f125:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_0046f129:
    MOV dword ptr [EBP + 0x40],EAX
physicalRuntime_0046f12c:
    MOV EDX,dword ptr [EBX + 0x48]
physicalRuntime_0046f12f:
    FLD dword ptr [EBX + 0x48]
physicalRuntime_0046f132:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_0046f136:
    MOV dword ptr [EBP + 0x44],EDX
physicalRuntime_0046f139:
    MOV EAX,dword ptr [EBX + 0x4c]
physicalRuntime_0046f13c:
    FLD dword ptr [EBX + 0x4c]
physicalRuntime_0046f13f:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_0046f143:
    MOV dword ptr [EBP + 0x48],EAX
physicalRuntime_0046f146:
    MOV EAX,dword ptr [EBX + 0x50]
physicalRuntime_0046f149:
    FLD dword ptr [EBX + 0x50]
physicalRuntime_0046f14c:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_0046f150:
    MOV dword ptr [EBP + 0x4c],EAX
physicalRuntime_0046f153:
    MOV EAX,dword ptr [EBX + 0x54]
physicalRuntime_0046f156:
    FLD dword ptr [EBX + 0x54]
physicalRuntime_0046f159:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_0046f15d:
    MOV dword ptr [EBP + 0x50],EAX
physicalRuntime_0046f160:
    MOV EAX,dword ptr [EBX + 0x58]
physicalRuntime_0046f163:
    FLD dword ptr [EBX + 0x58]
physicalRuntime_0046f166:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_0046f16a:
    MOV dword ptr [EBP + 0x54],EAX
physicalRuntime_0046f16d:
    MOV EAX,dword ptr [EBX + 0x5c]
physicalRuntime_0046f170:
    FLD dword ptr [EBX + 0x5c]
physicalRuntime_0046f173:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_0046f177:
    MOV dword ptr [EBP + 0x58],EAX
physicalRuntime_0046f17a:
    MOV EAX,dword ptr [EBX + 0x60]
physicalRuntime_0046f17d:
    FLD dword ptr [EBX + 0x60]
physicalRuntime_0046f180:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_0046f184:
    MOV dword ptr [EBP + 0x5c],EAX
physicalRuntime_0046f187:
    MOV EAX,dword ptr [EBX + 0x64]
physicalRuntime_0046f18a:
    FLD dword ptr [EBX + 0x64]
physicalRuntime_0046f18d:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_0046f191:
    MOV dword ptr [EBP + 0x60],EAX
physicalRuntime_0046f194:
    MOV EAX,dword ptr [EBX + 0x68]
physicalRuntime_0046f197:
    FLD dword ptr [EBX + 0x68]
physicalRuntime_0046f19a:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_0046f19e:
    MOV dword ptr [EBP + 0x64],EAX
physicalRuntime_0046f1a1:
    MOV EAX,dword ptr [EBX + 0x6c]
physicalRuntime_0046f1a4:
    FLD dword ptr [EBX + 0x6c]
physicalRuntime_0046f1a7:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_0046f1ab:
    MOV dword ptr [EBP + 0x68],EAX
physicalRuntime_0046f1ae:
    MOV EAX,dword ptr [EBX + 0x70]
physicalRuntime_0046f1b1:
    FLD dword ptr [EBX + 0x70]
physicalRuntime_0046f1b4:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_0046f1b8:
    MOV dword ptr [EBP + 0x6c],EAX
physicalRuntime_0046f1bb:
    MOV EAX,dword ptr [EBP + 0x70]
physicalRuntime_0046f1be:
    FLD dword ptr [EAX + 0x1c]
physicalRuntime_0046f1c1:
    FLD dword ptr [EAX + 0x2c]
physicalRuntime_0046f1c4:
    FMUL ST(1), ST(0)
physicalRuntime_0046f1c6:
    FXCH ST(1)
physicalRuntime_0046f1c8:
    FST dword ptr [ESP + 0x38]
physicalRuntime_0046f1cc:
    FLD dword ptr [EAX + 0x20]
physicalRuntime_0046f1cf:
    FLD ST(0)
physicalRuntime_0046f1d1:
    FMUL dword ptr [EAX + 0x30]
physicalRuntime_0046f1d4:
    FST dword ptr [ESP + 0x3c]
physicalRuntime_0046f1d8:
    FLD dword ptr [EAX + 0x28]
physicalRuntime_0046f1db:
    FLD ST(0)
physicalRuntime_0046f1dd:
    FMUL dword ptr [EAX + 0x38]
physicalRuntime_0046f1e0:
    FST dword ptr [ESP + 0x40]
physicalRuntime_0046f1e4:
    FLD dword ptr [EAX + 0x3c]
physicalRuntime_0046f1e7:
    FMULP ST(5), ST(0)
physicalRuntime_0046f1e9:
    FLD dword ptr [EAX + 0x34]
physicalRuntime_0046f1ec:
    FLD ST(0)
physicalRuntime_0046f1ee:
    FMULP ST(4), ST(0)
physicalRuntime_0046f1f0:
    FXCH ST(3)
physicalRuntime_0046f1f2:
    FADDP ST(5), ST(0)
physicalRuntime_0046f1f4:
    FLD dword ptr [EAX + 0x24]
physicalRuntime_0046f1f7:
    FLD ST(0)
physicalRuntime_0046f1f9:
    FMULP ST(2), ST(0)
physicalRuntime_0046f1fb:
    FXCH ST(1)
physicalRuntime_0046f1fd:
    FADDP ST(5), ST(0)
physicalRuntime_0046f1ff:
    FMUL st(0), ST(5)
physicalRuntime_0046f201:
    FMULP ST(2), ST(0)
physicalRuntime_0046f203:
    FXCH ST(1)
physicalRuntime_0046f205:
    FSUBP ST(3), ST(0)
physicalRuntime_0046f207:
    FLD ST(1)
physicalRuntime_0046f209:
    FMULP ST(1), ST(0)
physicalRuntime_0046f20b:
    FLD dword ptr [EAX + 0x3c]
physicalRuntime_0046f20e:
    FMUL ST(1), ST(0)
physicalRuntime_0046f210:
    FXCH ST(1)
physicalRuntime_0046f212:
    FSUBP ST(3), ST(0)
physicalRuntime_0046f214:
    FLD dword ptr [EAX + 0x30]
physicalRuntime_0046f217:
    FLD ST(0)
physicalRuntime_0046f219:
    FLD ST(5)
physicalRuntime_0046f21b:
    FLD dword ptr [EAX + 0x38]
physicalRuntime_0046f21e:
    FMUL ST(2), ST(0)
physicalRuntime_0046f220:
    FXCH ST(1)
physicalRuntime_0046f222:
    FMUL st(0), ST(4)
physicalRuntime_0046f224:
    FXCH ST(2)
physicalRuntime_0046f226:
    FMUL dword ptr [EAX + 0x1c]
physicalRuntime_0046f229:
    FSUBP ST(6), ST(0)
physicalRuntime_0046f22b:
    FLD ST(0)
physicalRuntime_0046f22d:
    FMUL st(0), ST(3)
physicalRuntime_0046f22f:
    FSUBP ST(2), ST(0)
physicalRuntime_0046f231:
    FXCH ST(1)
physicalRuntime_0046f233:
    FDIV st(0), ST(5)
physicalRuntime_0046f235:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_0046f239:
    FXCH ST(3)
physicalRuntime_0046f23b:
    FCHS
physicalRuntime_0046f23d:
    FMUL st(0), ST(2)
physicalRuntime_0046f23f:
    FLD dword ptr [EAX + 0x24]
physicalRuntime_0046f242:
    FMUL ST(4), ST(0)
physicalRuntime_0046f244:
    FXCH ST(4)
physicalRuntime_0046f246:
    FADDP ST(1), ST(0)
physicalRuntime_0046f248:
    FDIV st(0), ST(4)
physicalRuntime_0046f24a:
    FXCH ST(3)
physicalRuntime_0046f24c:
    FMUL ST(5), ST(0)
physicalRuntime_0046f24e:
    FXCH ST(3)
physicalRuntime_0046f250:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_0046f254:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_0046f258:
    FSUBRP ST(5), ST(0)
physicalRuntime_0046f25a:
    FXCH ST(3)
physicalRuntime_0046f25c:
    FDIV ST(4), ST(0)
physicalRuntime_0046f25e:
    FXCH ST(4)
physicalRuntime_0046f260:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_0046f264:
    FLD dword ptr [EAX + 0x28]
physicalRuntime_0046f267:
    FLD ST(0)
physicalRuntime_0046f269:
    FCHS
physicalRuntime_0046f26b:
    FMUL st(0), ST(2)
physicalRuntime_0046f26d:
    FLD dword ptr [EAX + 0x34]
physicalRuntime_0046f270:
    FLD ST(0)
physicalRuntime_0046f272:
    FMUL st(0), ST(6)
physicalRuntime_0046f274:
    FADDP ST(2), ST(0)
physicalRuntime_0046f276:
    FXCH ST(1)
physicalRuntime_0046f278:
    FDIV st(0), ST(6)
physicalRuntime_0046f27a:
    FLD ST(1)
physicalRuntime_0046f27c:
    FXCH ST(1)
physicalRuntime_0046f27e:
    FSTP dword ptr [ESP + 0x4c]
physicalRuntime_0046f282:
    FMUL st(0), ST(4)
physicalRuntime_0046f284:
    FXCH ST(2)
physicalRuntime_0046f286:
    FMUL ST(4), ST(0)
physicalRuntime_0046f288:
    FLD dword ptr [EAX + 0x1c]
physicalRuntime_0046f28b:
    FMUL ST(4), ST(0)
physicalRuntime_0046f28d:
    FXCH ST(3)
physicalRuntime_0046f28f:
    FSUBP ST(4), ST(0)
physicalRuntime_0046f291:
    FXCH ST(3)
physicalRuntime_0046f293:
    FDIV st(0), ST(6)
physicalRuntime_0046f295:
    FXCH ST(2)
physicalRuntime_0046f297:
    FCHS
physicalRuntime_0046f299:
    FMUL ST(5), ST(0)
physicalRuntime_0046f29b:
    FXCH ST(2)
physicalRuntime_0046f29d:
    FST dword ptr [ESP + 0x50]
physicalRuntime_0046f2a1:
    FXCH ST(4)
physicalRuntime_0046f2a3:
    FADDP ST(5), ST(0)
physicalRuntime_0046f2a5:
    FXCH ST(4)
physicalRuntime_0046f2a7:
    FDIV st(0), ST(5)
physicalRuntime_0046f2a9:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_0046f2ad:
    FLD dword ptr [EAX + 0x2c]
physicalRuntime_0046f2b0:
    FMUL st(0), ST(4)
physicalRuntime_0046f2b2:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_0046f2b6:
    FSUBRP ST(1), ST(0)
physicalRuntime_0046f2b8:
    FDIV st(0), ST(5)
physicalRuntime_0046f2ba:
    FST dword ptr [ESP + 0x40]
physicalRuntime_0046f2be:
    FXCH ST(1)
physicalRuntime_0046f2c0:
    FMUL dword ptr [EAX + 0x38]
physicalRuntime_0046f2c3:
    FLD dword ptr [EAX + 0x20]
physicalRuntime_0046f2c6:
    FMUL ST(5), ST(0)
physicalRuntime_0046f2c8:
    FXCH ST(5)
physicalRuntime_0046f2ca:
    FADDP ST(1), ST(0)
physicalRuntime_0046f2cc:
    FDIV st(0), ST(5)
physicalRuntime_0046f2ce:
    FXCH ST(4)
physicalRuntime_0046f2d0:
    FMULP ST(2), ST(0)
physicalRuntime_0046f2d2:
    FXCH ST(3)
physicalRuntime_0046f2d4:
    FST dword ptr [ESP + 0x58]
physicalRuntime_0046f2d8:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_0046f2dc:
    FSUBRP ST(2), ST(0)
physicalRuntime_0046f2de:
    FXCH ST(4)
physicalRuntime_0046f2e0:
    FDIVP ST(1), ST(0)
physicalRuntime_0046f2e2:
    FST dword ptr [ESP + 0x38]
physicalRuntime_0046f2e6:
    FLD dword ptr [EAX + 0x48]
physicalRuntime_0046f2e9:
    FLD dword ptr [EAX + 0x44]
physicalRuntime_0046f2ec:
    FLD ST(1)
physicalRuntime_0046f2ee:
    FMULP ST(5), ST(0)
physicalRuntime_0046f2f0:
    FLD ST(0)
physicalRuntime_0046f2f2:
    FMUL dword ptr [ESP + 0x4c]
physicalRuntime_0046f2f6:
    FADDP ST(5), ST(0)
physicalRuntime_0046f2f8:
    FXCH ST(4)
physicalRuntime_0046f2fa:
    FCHS
physicalRuntime_0046f2fc:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_0046f300:
    FLD ST(0)
physicalRuntime_0046f302:
    FCHS
physicalRuntime_0046f304:
    FMUL dword ptr [EAX + 0x40]
physicalRuntime_0046f307:
    FADDP ST(2), ST(0)
physicalRuntime_0046f309:
    FLD ST(2)
physicalRuntime_0046f30b:
    FMULP ST(7), ST(0)
physicalRuntime_0046f30d:
    FLD ST(5)
physicalRuntime_0046f30f:
    FMULP ST(5), ST(0)
physicalRuntime_0046f311:
    FXCH ST(4)
physicalRuntime_0046f313:
    FADDP ST(6), ST(0)
physicalRuntime_0046f315:
    FXCH ST(5)
physicalRuntime_0046f317:
    FCHS
physicalRuntime_0046f319:
    FXCH ST(2)
physicalRuntime_0046f31b:
    FMULP ST(1), ST(0)
physicalRuntime_0046f31d:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0046f321:
    FLD ST(0)
physicalRuntime_0046f323:
    FCHS
physicalRuntime_0046f325:
    FMUL dword ptr [EAX + 0x40]
physicalRuntime_0046f328:
    FADDP ST(3), ST(0)
physicalRuntime_0046f32a:
    FXCH ST(2)
physicalRuntime_0046f32c:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_0046f330:
    FXCH ST(3)
physicalRuntime_0046f332:
    FMUL dword ptr [ESP + 0x54]
physicalRuntime_0046f336:
    FADDP ST(3), ST(0)
physicalRuntime_0046f338:
    FXCH ST(2)
physicalRuntime_0046f33a:
    FCHS
physicalRuntime_0046f33c:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_0046f340:
    FCHS
physicalRuntime_0046f342:
    FMUL dword ptr [EAX + 0x40]
physicalRuntime_0046f345:
    FADDP ST(1), ST(0)
physicalRuntime_0046f347:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_0046f34b:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_0046f34f:
    FLD ST(0)
physicalRuntime_0046f351:
    FMUL st(0), ST(2)
physicalRuntime_0046f353:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_0046f357:
    FXCH ST(2)
physicalRuntime_0046f359:
    FMUL st(0), ST(4)
physicalRuntime_0046f35b:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_0046f35f:
    FMUL ST(3), ST(0)
physicalRuntime_0046f361:
    FXCH ST(3)
physicalRuntime_0046f363:
    FADDP ST(2), ST(0)
physicalRuntime_0046f365:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0046f369:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_0046f36d:
    FMUL ST(1), ST(0)
physicalRuntime_0046f36f:
    FXCH ST(1)
physicalRuntime_0046f371:
    FADDP ST(3), ST(0)
physicalRuntime_0046f373:
    FXCH ST(2)
physicalRuntime_0046f375:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_0046f379:
    MOV EAX,dword ptr [ESP + 0x64]
physicalRuntime_0046f37d:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_0046f381:
    FMUL st(0), ST(4)
physicalRuntime_0046f383:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_0046f387:
    FMUL st(0), ST(4)
physicalRuntime_0046f389:
    FADDP ST(1), ST(0)
physicalRuntime_0046f38b:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0046f38f:
    FMUL st(0), ST(3)
physicalRuntime_0046f391:
    FADDP ST(1), ST(0)
physicalRuntime_0046f393:
    FSTP dword ptr [ESP + 0x70]
physicalRuntime_0046f397:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_0046f39b:
    FMUL st(0), ST(4)
physicalRuntime_0046f39d:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_0046f3a1:
    FMUL st(0), ST(4)
physicalRuntime_0046f3a3:
    FADDP ST(1), ST(0)
physicalRuntime_0046f3a5:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0046f3a9:
    FMUL st(0), ST(3)
physicalRuntime_0046f3ab:
    FADDP ST(1), ST(0)
physicalRuntime_0046f3ad:
    FSTP dword ptr [ESP + 0x7c]
physicalRuntime_0046f3b1:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0046f3b5:
    FMUL ST(4), ST(0)
physicalRuntime_0046f3b7:
    FXCH ST(4)
physicalRuntime_0046f3b9:
    FADDP ST(6), ST(0)
physicalRuntime_0046f3bb:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_0046f3bf:
    FMUL ST(3), ST(0)
physicalRuntime_0046f3c1:
    FXCH ST(3)
physicalRuntime_0046f3c3:
    FADDP ST(6), ST(0)
physicalRuntime_0046f3c5:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_0046f3c9:
    FMUL ST(2), ST(0)
physicalRuntime_0046f3cb:
    FXCH ST(2)
physicalRuntime_0046f3cd:
    FADDP ST(6), ST(0)
physicalRuntime_0046f3cf:
    FXCH ST(5)
physicalRuntime_0046f3d1:
    FSTP dword ptr [ESP + 0x88]
physicalRuntime_0046f3d8:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_0046f3dc:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_0046f3e0:
    FMUL ST(1), ST(0)
physicalRuntime_0046f3e2:
    FXCH ST(1)
physicalRuntime_0046f3e4:
    FADDP ST(6), ST(0)
physicalRuntime_0046f3e6:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0046f3ea:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_0046f3ee:
    FMUL ST(1), ST(0)
physicalRuntime_0046f3f0:
    FXCH ST(1)
physicalRuntime_0046f3f2:
    FADDP ST(7), ST(0)
physicalRuntime_0046f3f4:
    FXCH ST(6)
physicalRuntime_0046f3f6:
    FSTP dword ptr [ESP + 0x68]
physicalRuntime_0046f3fa:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_0046f3fe:
    FMUL st(0), ST(5)
physicalRuntime_0046f400:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_0046f404:
    FMUL st(0), ST(2)
physicalRuntime_0046f406:
    FADDP ST(1), ST(0)
physicalRuntime_0046f408:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0046f40c:
    FMUL st(0), ST(7)
physicalRuntime_0046f40e:
    FADDP ST(1), ST(0)
physicalRuntime_0046f410:
    FSTP dword ptr [ESP + 0x74]
physicalRuntime_0046f414:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_0046f418:
    FMUL st(0), ST(5)
physicalRuntime_0046f41a:
    FXCH ST(4)
physicalRuntime_0046f41c:
    FMUL ST(5), ST(0)
physicalRuntime_0046f41e:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_0046f422:
    FMUL st(0), ST(2)
physicalRuntime_0046f424:
    FADDP ST(5), ST(0)
physicalRuntime_0046f426:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0046f42a:
    FMUL st(0), ST(7)
physicalRuntime_0046f42c:
    FADDP ST(5), ST(0)
physicalRuntime_0046f42e:
    FXCH ST(4)
physicalRuntime_0046f430:
    FSTP dword ptr [ESP + 0x80]
physicalRuntime_0046f437:
    FMUL st(0), ST(2)
physicalRuntime_0046f439:
    FXCH ST(1)
physicalRuntime_0046f43b:
    FMUL ST(5), ST(0)
physicalRuntime_0046f43d:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_0046f441:
    FADDP ST(5), ST(0)
physicalRuntime_0046f443:
    FXCH ST(1)
physicalRuntime_0046f445:
    FADDP ST(4), ST(0)
physicalRuntime_0046f447:
    FXCH ST(4)
physicalRuntime_0046f449:
    FADDP ST(3), ST(0)
physicalRuntime_0046f44b:
    FXCH ST(2)
physicalRuntime_0046f44d:
    FSTP dword ptr [ESP + 0x8c]
physicalRuntime_0046f454:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_0046f458:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_0046f45c:
    FMUL ST(1), ST(0)
physicalRuntime_0046f45e:
    FMUL ST(2), ST(0)
physicalRuntime_0046f460:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_0046f464:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_0046f468:
    FMUL ST(1), ST(0)
physicalRuntime_0046f46a:
    FXCH ST(1)
physicalRuntime_0046f46c:
    FADDP ST(3), ST(0)
physicalRuntime_0046f46e:
    FMUL ST(4), ST(0)
physicalRuntime_0046f470:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0046f474:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_0046f478:
    FMUL ST(1), ST(0)
physicalRuntime_0046f47a:
    FXCH ST(1)
physicalRuntime_0046f47c:
    FADDP ST(4), ST(0)
physicalRuntime_0046f47e:
    FMUL ST(6), ST(0)
physicalRuntime_0046f480:
    FXCH ST(3)
physicalRuntime_0046f482:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_0046f486:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_0046f48a:
    FMUL st(0), ST(2)
physicalRuntime_0046f48c:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_0046f490:
    FMUL st(0), ST(2)
physicalRuntime_0046f492:
    FADDP ST(1), ST(0)
physicalRuntime_0046f494:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0046f498:
    FMUL st(0), ST(4)
physicalRuntime_0046f49a:
    FADDP ST(1), ST(0)
physicalRuntime_0046f49c:
    FSTP dword ptr [ESP + 0x78]
physicalRuntime_0046f4a0:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_0046f4a4:
    FMULP ST(2), ST(0)
physicalRuntime_0046f4a6:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_0046f4aa:
    FMULP ST(1), ST(0)
physicalRuntime_0046f4ac:
    FADDP ST(1), ST(0)
physicalRuntime_0046f4ae:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0046f4b2:
    FMULP ST(2), ST(0)
physicalRuntime_0046f4b4:
    FADDP ST(1), ST(0)
physicalRuntime_0046f4b6:
    FSTP dword ptr [ESP + 0x84]
physicalRuntime_0046f4bd:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_0046f4c1:
    FADDP ST(1), ST(0)
physicalRuntime_0046f4c3:
    FADDP ST(1), ST(0)
physicalRuntime_0046f4c5:
    FADDP ST(1), ST(0)
physicalRuntime_0046f4c7:
    FSTP dword ptr [ESP + 0x90]
physicalRuntime_0046f4ce:
    MOV dword ptr [EBP + 0x10],EAX
physicalRuntime_0046f4d1:
    MOV EAX,dword ptr [ESP + 0x68]
physicalRuntime_0046f4d5:
    MOV dword ptr [EBP + 0x14],EAX
physicalRuntime_0046f4d8:
    MOV EAX,dword ptr [ESP + 0x6c]
physicalRuntime_0046f4dc:
    MOV dword ptr [EBP + 0x18],EAX
physicalRuntime_0046f4df:
    MOV EAX,dword ptr [ESP + 0x70]
physicalRuntime_0046f4e3:
    MOV dword ptr [EBP + 0x1c],EAX
physicalRuntime_0046f4e6:
    MOV EAX,dword ptr [ESP + 0x74]
physicalRuntime_0046f4ea:
    MOV dword ptr [EBP + 0x20],EAX
physicalRuntime_0046f4ed:
    MOV EAX,dword ptr [ESP + 0x78]
physicalRuntime_0046f4f1:
    MOV dword ptr [EBP + 0x24],EAX
physicalRuntime_0046f4f4:
    MOV EAX,dword ptr [ESP + 0x7c]
physicalRuntime_0046f4f8:
    MOV dword ptr [EBP + 0x28],EAX
physicalRuntime_0046f4fb:
    MOV EAX,dword ptr [ESP + 0x80]
physicalRuntime_0046f502:
    MOV dword ptr [EBP + 0x2c],EAX
physicalRuntime_0046f505:
    MOV EAX,dword ptr [ESP + 0x84]
physicalRuntime_0046f50c:
    MOV dword ptr [EBP + 0x30],EAX
physicalRuntime_0046f50f:
    MOV EAX,dword ptr [ESP + 0x88]
physicalRuntime_0046f516:
    MOV dword ptr [EBP + 0x34],EAX
physicalRuntime_0046f519:
    MOV EAX,dword ptr [ESP + 0x8c]
physicalRuntime_0046f520:
    MOV dword ptr [EBP + 0x38],EAX
physicalRuntime_0046f523:
    MOV EAX,dword ptr [ESP + 0x90]
physicalRuntime_0046f52a:
    MOV dword ptr [EBP + 0x3c],EAX
physicalRuntime_0046f52d:
    MOV EAX,dword ptr [EBX + 0x88]
physicalRuntime_0046f533:
    TEST EAX,EAX
physicalRuntime_0046f535:
    MOV dword ptr [ESP + 0x4],EAX
physicalRuntime_0046f539:
    JZ physicalRuntime_0046f5b1
physicalRuntime_0046f53b:
    MOV EDI,EAX
physicalRuntime_0046f53d:
    XOR EAX,EAX
physicalRuntime_0046f53f:
    MOV DH,byte ptr [EDI]
physicalRuntime_0046f541:
    MOV ECX,EDI
physicalRuntime_0046f543:
    TEST DH,DH
physicalRuntime_0046f545:
    JZ physicalRuntime_0046f54f
physicalRuntime_0046f547:
    INC ECX
physicalRuntime_0046f548:
    INC EAX
physicalRuntime_0046f549:
    MOV DL,byte ptr [ECX]
physicalRuntime_0046f54b:
    TEST DL,DL
physicalRuntime_0046f54d:
    JNZ physicalRuntime_0046f547
physicalRuntime_0046f54f:
    MOV EDI,EAX
physicalRuntime_0046f551:
    INC EDI
physicalRuntime_0046f552:
    CMP EDI,dword ptr [EBP]
physicalRuntime_0046f555:
    JG physicalRuntime_0046f55f
physicalRuntime_0046f557:
    MOV dword ptr [EBP + 0x4],EDI
physicalRuntime_0046f55a:
    MOV ESI,dword ptr [EBP + 0x8]
physicalRuntime_0046f55d:
    JMP physicalRuntime_0046f589
physicalRuntime_0046f55f:
    MOV ECX,dword ptr [EBP + 0xc]
physicalRuntime_0046f562:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0046f564:
    MOV dword ptr [ESP],ECX
physicalRuntime_0046f567:
    PUSH EDI
physicalRuntime_0046f568:
    PUSH dword ptr [EBP + 0x8]
physicalRuntime_0046f56b:
    CALL dword ptr [EDX + 0x20]
physicalRuntime_0046f56e:
    MOV ESI,EAX
physicalRuntime_0046f570:
    MOV ECX,dword ptr [ESP]
physicalRuntime_0046f573:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0046f575:
    PUSH ESI
physicalRuntime_0046f576:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_0046f579:
    TEST ESI,ESI
physicalRuntime_0046f57b:
    JZ physicalRuntime_0046f598
physicalRuntime_0046f57d:
    MOV dword ptr [EBP + 0x4],EDI
physicalRuntime_0046f580:
    SHR EAX,0x0
physicalRuntime_0046f583:
    MOV dword ptr [EBP],EAX
physicalRuntime_0046f586:
    MOV dword ptr [EBP + 0x8],ESI
physicalRuntime_0046f589:
    PUSH EDI
physicalRuntime_0046f58a:
    MOV EDX,dword ptr [ESP + 0x8]
physicalRuntime_0046f58e:
    PUSH EDX
physicalRuntime_0046f58f:
    PUSH ESI
physicalRuntime_0046f590:
    CALL physicalRuntimeDependency007bde60
physicalRuntime_0046f595:
    ADD ESP,0xc
physicalRuntime_0046f598:
    MOV EAX,dword ptr [EBX + 0x84]
physicalRuntime_0046f59e:
    AND EAX,0x1
physicalRuntime_0046f5a1:
    MOV byte ptr [EBP + 0x74],AL
physicalRuntime_0046f5a4:
    ADD ESP,0x94
physicalRuntime_0046f5aa:
    POP EBX
physicalRuntime_0046f5ab:
    POP EBP
physicalRuntime_0046f5ac:
    POP ESI
physicalRuntime_0046f5ad:
    POP EDI
physicalRuntime_0046f5ae:
    RET 0x4
physicalRuntime_0046f5b1:
    CMP dword ptr [EBP],0x0
physicalRuntime_0046f5b5:
    JLE physicalRuntime_0046f5c3
physicalRuntime_0046f5b7:
    MOV dword ptr [EBP + 0x4],0x1
physicalRuntime_0046f5be:
    MOV ESI,dword ptr [EBP + 0x8]
physicalRuntime_0046f5c1:
    JMP physicalRuntime_0046f5f0
physicalRuntime_0046f5c3:
    MOV EDI,dword ptr [EBP + 0xc]
physicalRuntime_0046f5c6:
    MOV EAX,dword ptr [EDI]
physicalRuntime_0046f5c8:
    MOV ECX,EDI
physicalRuntime_0046f5ca:
    PUSH 0x1
physicalRuntime_0046f5cc:
    PUSH dword ptr [EBP + 0x8]
physicalRuntime_0046f5cf:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_0046f5d2:
    MOV ESI,EAX
physicalRuntime_0046f5d4:
    MOV EDX,dword ptr [EDI]
physicalRuntime_0046f5d6:
    MOV ECX,EDI
physicalRuntime_0046f5d8:
    PUSH ESI
physicalRuntime_0046f5d9:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_0046f5dc:
    TEST ESI,ESI
physicalRuntime_0046f5de:
    JZ physicalRuntime_0046f598
physicalRuntime_0046f5e0:
    MOV dword ptr [EBP + 0x4],0x1
physicalRuntime_0046f5e7:
    SHR EAX,0x0
physicalRuntime_0046f5ea:
    MOV dword ptr [EBP],EAX
physicalRuntime_0046f5ed:
    MOV dword ptr [EBP + 0x8],ESI
physicalRuntime_0046f5f0:
    MOV byte ptr [ESI],0x0
physicalRuntime_0046f5f3:
    JMP physicalRuntime_0046f598
