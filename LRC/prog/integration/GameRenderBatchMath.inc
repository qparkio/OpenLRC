//0064d138 adapter: original instruction order and exact Capstone x87 operands.
__declspec(align(8)) const std::uint8_t batch_data_00903040[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0};
__declspec(align(8)) const std::uint8_t batch_data_0090306c[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0};
__declspec(naked) void beginNativeRenderBatch() {
    __asm {
        batch_0064d138:
        push ebp
        batch_0064d139:
        mov ebp, esp
        batch_0064d13b:
        and esp, 0fffffff8h
        batch_0064d13e:
        push edi
        batch_0064d13f:
        push esi
        batch_0064d140:
        push ebx
        batch_0064d141:
        sub esp, 01c4h
        batch_0064d147:
        xor eax, eax
        batch_0064d149:
        push esi
        mov esi, renderInverseValidCell
        mov byte ptr [esi], al
        pop esi
        batch_0064d14e:
        mov edi, renderClipMaskCell
        mov edi, dword ptr [edi]
        batch_0064d154:
        test edi, edi
        batch_0064d156:
        push esi
        mov esi, renderWorldValidCell
        mov byte ptr [esi], al
        pop esi
        batch_0064d15b:
        je batch_0064d7da
        batch_0064d161:
        mov ecx, renderDriverCell
        mov ecx, dword ptr [ecx]
        batch_0064d167:
        mov eax, dword ptr [ecx]
        batch_0064d169:
        lea edx, [esp + 0e0h]
        batch_0064d170:
        push edx
        batch_0064d171:
        push 3
        batch_0064d173:
        call dword ptr [eax + 010ch]
        batch_0064d179:
        mov ecx, renderDriverCell
        mov ecx, dword ptr [ecx]
        batch_0064d17f:
        mov eax, dword ptr [ecx]
        batch_0064d181:
        lea edx, [esp + 0a0h]
        batch_0064d188:
        push edx
        batch_0064d189:
        push 2
        batch_0064d18b:
        call dword ptr [eax + 010ch]
        batch_0064d191:
        fld dword ptr batch_data_0090306c
        batch_0064d197:
        xor ecx, ecx
        batch_0064d199:
        xor edx, edx
        batch_0064d19b:
        mov eax, ecx
        batch_0064d19d:
        fld dword ptr [esp + ecx + 0ach]
        batch_0064d1a4:
        fld dword ptr [esp + ecx + 0a8h]
        batch_0064d1ab:
        fld dword ptr [esp + ecx + 0a4h]
        batch_0064d1b2:
        fld dword ptr [esp + ecx + 0a0h]
        batch_0064d1b9:
        jmp batch_0064d1c2
        batch_0064d1bb:
        fstp dword ptr [esp + eax + 016ch]
        batch_0064d1c2:
        fld dword ptr [esp + edx*4 + 0e0h]
        batch_0064d1c9:
        fmul st(0), st(1)
        batch_0064d1cb:
        fadd st(0), st(5)
        batch_0064d1cd:
        fld dword ptr [esp + edx*4 + 0f0h]
        batch_0064d1d4:
        fmul st(0), st(3)
        batch_0064d1d6:
        faddp st(1), st(0)
        batch_0064d1d8:
        fld dword ptr [esp + edx*4 + 0100h]
        batch_0064d1df:
        fmul st(0), st(4)
        batch_0064d1e1:
        faddp st(1), st(0)
        batch_0064d1e3:
        fld dword ptr [esp + edx*4 + 0110h]
        batch_0064d1ea:
        fmul st(0), st(5)
        batch_0064d1ec:
        faddp st(1), st(0)
        batch_0064d1ee:
        add eax, 4
        batch_0064d1f1:
        inc edx
        batch_0064d1f2:
        cmp edx, 4
        batch_0064d1f5:
        jl batch_0064d1bb
        batch_0064d1f7:
        fstp dword ptr [esp + eax + 016ch]
        batch_0064d1fe:
        fstp st(0)
        batch_0064d200:
        fstp st(0)
        batch_0064d202:
        fstp st(0)
        batch_0064d204:
        fstp st(0)
        batch_0064d206:
        add ecx, 010h
        batch_0064d209:
        cmp ecx, 040h
        batch_0064d20c:
        jl batch_0064d199
        batch_0064d20e:
        fstp st(0)
        batch_0064d210:
        fld dword ptr [esp + 0184h]
        batch_0064d217:
        fld st(0)
        batch_0064d219:
        fld dword ptr [esp + 0198h]
        batch_0064d220:
        fmul st(1), st(0)
        batch_0064d222:
        xor eax, eax
        batch_0064d224:
        fxch st(1)
        batch_0064d226:
        fst dword ptr [esp + 030h]
        batch_0064d22a:
        fld dword ptr [esp + 019ch]
        batch_0064d231:
        fmul st(3), st(0)
        batch_0064d233:
        fxch st(3)
        batch_0064d235:
        fstp dword ptr [esp + 034h]
        batch_0064d239:
        fld dword ptr [esp + 0188h]
        batch_0064d240:
        fmulp st(3), st(0)
        batch_0064d242:
        fld dword ptr [esp + 01a4h]
        batch_0064d249:
        fld st(0)
        batch_0064d24b:
        fchs
        batch_0064d24d:
        fst dword ptr [esp + 038h]
        batch_0064d251:
        fxch st(1)
        batch_0064d253:
        fmul st(0), st(4)
        batch_0064d255:
        fld dword ptr [esp + 018ch]
        batch_0064d25c:
        fld st(0)
        batch_0064d25e:
        fmulp st(5), st(0)
        batch_0064d260:
        fxch st(2)
        batch_0064d262:
        fmul st(0), st(4)
        batch_0064d264:
        fxch st(2)
        batch_0064d266:
        fmul dword ptr [esp + 0194h]
        batch_0064d26d:
        fst dword ptr [esp + 03ch]
        batch_0064d271:
        fld dword ptr [esp + 01a8h]
        batch_0064d278:
        fld st(0)
        batch_0064d27a:
        fchs
        batch_0064d27c:
        fstp dword ptr [esp + 040h]
        batch_0064d280:
        fld dword ptr [esp + 01ach]
        batch_0064d287:
        fmulp st(5), st(0)
        batch_0064d289:
        fxch st(2)
        batch_0064d28b:
        faddp st(4), st(0)
        batch_0064d28d:
        fld st(1)
        batch_0064d28f:
        fmulp st(1), st(0)
        batch_0064d291:
        faddp st(3), st(0)
        batch_0064d293:
        fxch st(1)
        batch_0064d295:
        faddp st(2), st(0)
        batch_0064d297:
        fld dword ptr [esp + 040h]
        batch_0064d29b:
        fmul dword ptr [esp + 034h]
        batch_0064d29f:
        faddp st(2), st(0)
        batch_0064d2a1:
        fld dword ptr [esp + 0194h]
        batch_0064d2a8:
        fchs
        batch_0064d2aa:
        fmul dword ptr [esp + 0188h]
        batch_0064d2b1:
        fld dword ptr [esp + 01ach]
        batch_0064d2b8:
        fmul st(1), st(0)
        batch_0064d2ba:
        fxch st(1)
        batch_0064d2bc:
        faddp st(3), st(0)
        batch_0064d2be:
        fxch st(2)
        batch_0064d2c0:
        fmul dword ptr [esp + 0170h]
        batch_0064d2c7:
        fadd qword ptr batch_data_00903040
        batch_0064d2cd:
        fstp qword ptr [esp + 010h]
        batch_0064d2d1:
        fld dword ptr [esp + 0180h]
        batch_0064d2d8:
        fld dword ptr [esp + 019ch]
        batch_0064d2df:
        fmul st(0), st(1)
        batch_0064d2e1:
        fstp dword ptr [esp + 044h]
        batch_0064d2e5:
        fld dword ptr [esp + 0198h]
        batch_0064d2ec:
        fmulp st(1), st(0)
        batch_0064d2ee:
        fst dword ptr [esp + 048h]
        batch_0064d2f2:
        fld dword ptr [esp + 01a0h]
        batch_0064d2f9:
        fld st(0)
        batch_0064d2fb:
        fchs
        batch_0064d2fd:
        fstp dword ptr [esp + 04ch]
        batch_0064d301:
        fmul st(5), st(0)
        batch_0064d303:
        fld dword ptr [esp + 0190h]
        batch_0064d30a:
        fld st(0)
        batch_0064d30c:
        fchs
        batch_0064d30e:
        fstp dword ptr [esp + 050h]
        batch_0064d312:
        fld dword ptr [esp + 018ch]
        batch_0064d319:
        fmulp st(1), st(0)
        batch_0064d31b:
        fld st(4)
        batch_0064d31d:
        fmulp st(3), st(0)
        batch_0064d31f:
        fxch st(6)
        batch_0064d321:
        faddp st(2), st(0)
        batch_0064d323:
        fxch st(2)
        batch_0064d325:
        fmul st(0), st(5)
        batch_0064d327:
        faddp st(1), st(0)
        batch_0064d329:
        fld dword ptr [esp + 04ch]
        batch_0064d32d:
        fmul st(4), st(0)
        batch_0064d32f:
        fxch st(4)
        batch_0064d331:
        faddp st(1), st(0)
        batch_0064d333:
        fld dword ptr [esp + 040h]
        batch_0064d337:
        fld dword ptr [esp + 044h]
        batch_0064d33b:
        fmul st(1), st(0)
        batch_0064d33d:
        fxch st(1)
        batch_0064d33f:
        faddp st(2), st(0)
        batch_0064d341:
        fld dword ptr [esp + 0188h]
        batch_0064d348:
        fld dword ptr [esp + 050h]
        batch_0064d34c:
        fmul st(1), st(0)
        batch_0064d34e:
        fxch st(1)
        batch_0064d350:
        fmul st(0), st(5)
        batch_0064d352:
        faddp st(3), st(0)
        batch_0064d354:
        fxch st(2)
        batch_0064d356:
        fmul dword ptr [esp + 0174h]
        batch_0064d35d:
        fchs
        batch_0064d35f:
        fld qword ptr [esp + 010h]
        batch_0064d363:
        faddp st(1), st(0)
        batch_0064d365:
        fstp qword ptr [esp + 010h]
        batch_0064d369:
        fld dword ptr [esp + 0180h]
        batch_0064d370:
        fmul dword ptr [esp + 0194h]
        batch_0064d377:
        fst dword ptr [esp + 054h]
        batch_0064d37b:
        fld dword ptr [esp + 0184h]
        batch_0064d382:
        fmulp st(3), st(0)
        batch_0064d384:
        fld st(4)
        batch_0064d386:
        fmulp st(1), st(0)
        batch_0064d388:
        fxch st(2)
        batch_0064d38a:
        fmul st(4), st(0)
        batch_0064d38c:
        fld dword ptr [esp + 034h]
        batch_0064d390:
        fmul st(0), st(4)
        batch_0064d392:
        faddp st(3), st(0)
        batch_0064d394:
        fld dword ptr [esp + 01a4h]
        batch_0064d39b:
        fmul st(7), st(0)
        batch_0064d39d:
        fxch st(7)
        batch_0064d39f:
        faddp st(3), st(0)
        batch_0064d3a1:
        fld dword ptr [esp + 03ch]
        batch_0064d3a5:
        fmul st(0), st(6)
        batch_0064d3a7:
        faddp st(3), st(0)
        batch_0064d3a9:
        fld dword ptr [esp + 038h]
        batch_0064d3ad:
        fmul st(2), st(0)
        batch_0064d3af:
        fxch st(2)
        batch_0064d3b1:
        faddp st(3), st(0)
        batch_0064d3b3:
        fxch st(4)
        batch_0064d3b5:
        faddp st(2), st(0)
        batch_0064d3b7:
        fxch st(1)
        batch_0064d3b9:
        fmul dword ptr [esp + 0178h]
        batch_0064d3c0:
        fld qword ptr [esp + 010h]
        batch_0064d3c4:
        faddp st(1), st(0)
        batch_0064d3c6:
        fstp qword ptr [esp + 010h]
        batch_0064d3ca:
        fld dword ptr [esp + 054h]
        batch_0064d3ce:
        fld dword ptr [esp + 01a8h]
        batch_0064d3d5:
        fmul st(1), st(0)
        batch_0064d3d7:
        fmulp st(4), st(0)
        batch_0064d3d9:
        fld dword ptr [esp + 030h]
        batch_0064d3dd:
        fmulp st(3), st(0)
        batch_0064d3df:
        faddp st(2), st(0)
        batch_0064d3e1:
        fld dword ptr [esp + 0188h]
        batch_0064d3e8:
        fld dword ptr [esp + 0190h]
        batch_0064d3ef:
        fmul st(0), st(1)
        batch_0064d3f1:
        fmulp st(6), st(0)
        batch_0064d3f3:
        fxch st(5)
        batch_0064d3f5:
        faddp st(2), st(0)
        batch_0064d3f7:
        fxch st(4)
        batch_0064d3f9:
        fmul dword ptr [esp + 0194h]
        batch_0064d400:
        fmulp st(3), st(0)
        batch_0064d402:
        faddp st(2), st(0)
        batch_0064d404:
        fld dword ptr [esp + 048h]
        batch_0064d408:
        fmulp st(3), st(0)
        batch_0064d40a:
        fxch st(2)
        batch_0064d40c:
        faddp st(1), st(0)
        batch_0064d40e:
        faddp st(1), st(0)
        batch_0064d410:
        fmul dword ptr [esp + 017ch]
        batch_0064d417:
        fchs
        batch_0064d419:
        fld qword ptr [esp + 010h]
        batch_0064d41d:
        faddp st(1), st(0)
        batch_0064d41f:
        mov dword ptr [esp + 4], edi
        batch_0064d423:
        xor edi, edi
        batch_0064d425:
        mov esi, 1
        batch_0064d42a:
        mov ecx, 2
        batch_0064d42f:
        test eax, eax
        batch_0064d431:
        jne batch_0064d43f
        batch_0064d433:
        mov edi, 1
        batch_0064d438:
        cmp eax, 1
        batch_0064d43b:
        je batch_0064d444
        batch_0064d43d:
        jmp batch_0064d455
        batch_0064d43f:
        cmp eax, 1
        batch_0064d442:
        jne batch_0064d44b
        batch_0064d444:
        mov esi, 2
        batch_0064d449:
        jmp batch_0064d455
        batch_0064d44b:
        cmp eax, 2
        batch_0064d44e:
        jne batch_0064d455
        batch_0064d450:
        mov ecx, 3
        batch_0064d455:
        cmp esi, edi
        batch_0064d457:
        jne batch_0064d45a
        batch_0064d459:
        inc esi
        batch_0064d45a:
        cmp ecx, esi
        batch_0064d45c:
        jne batch_0064d45f
        batch_0064d45e:
        inc ecx
        batch_0064d45f:
        xor edx, edx
        batch_0064d461:
        add edi, edi
        batch_0064d463:
        add edi, edi
        batch_0064d465:
        mov dword ptr [esp + 02ch], edx
        batch_0064d469:
        lea edx, [eax + eax]
        batch_0064d46c:
        add edx, edx
        batch_0064d46e:
        add edx, edx
        batch_0064d470:
        add edx, edx
        batch_0064d472:
        add edi, edi
        batch_0064d474:
        add edi, edi
        batch_0064d476:
        add esi, esi
        batch_0064d478:
        add esi, esi
        batch_0064d47a:
        add esi, esi
        batch_0064d47c:
        add esi, esi
        batch_0064d47e:
        add ecx, ecx
        batch_0064d480:
        add ecx, ecx
        batch_0064d482:
        add ecx, ecx
        batch_0064d484:
        add ecx, ecx
        batch_0064d486:
        xor ebx, ebx
        batch_0064d488:
        mov dword ptr [esp + 028h], ebx
        batch_0064d48c:
        mov ebx, eax
        batch_0064d48e:
        mov dword ptr [esp + 018h], ecx
        batch_0064d492:
        mov dword ptr [esp + 024h], esi
        batch_0064d496:
        mov esi, dword ptr [esp + 02ch]
        batch_0064d49a:
        mov dword ptr [esp + 020h], edi
        batch_0064d49e:
        mov dword ptr [esp + 8], edx
        batch_0064d4a2:
        mov dword ptr [esp], eax
        batch_0064d4a5:
        fstp qword ptr [esp + 010h]
        batch_0064d4a9:
        xor eax, eax
        batch_0064d4ab:
        mov edx, 1
        batch_0064d4b0:
        mov ecx, 2
        batch_0064d4b5:
        test esi, esi
        batch_0064d4b7:
        jne batch_0064d4c5
        batch_0064d4b9:
        mov eax, 1
        batch_0064d4be:
        cmp esi, 1
        batch_0064d4c1:
        je batch_0064d4ca
        batch_0064d4c3:
        jmp batch_0064d4db
        batch_0064d4c5:
        cmp esi, 1
        batch_0064d4c8:
        jne batch_0064d4d1
        batch_0064d4ca:
        mov edx, 2
        batch_0064d4cf:
        jmp batch_0064d4db
        batch_0064d4d1:
        cmp esi, 2
        batch_0064d4d4:
        jne batch_0064d4db
        batch_0064d4d6:
        mov ecx, 3
        batch_0064d4db:
        cmp edx, eax
        batch_0064d4dd:
        jne batch_0064d4e0
        batch_0064d4df:
        inc edx
        batch_0064d4e0:
        cmp ecx, edx
        batch_0064d4e2:
        jne batch_0064d4e5
        batch_0064d4e4:
        inc ecx
        batch_0064d4e5:
        mov dword ptr [esp + 058h], ebx
        batch_0064d4e9:
        mov ebx, dword ptr [esp + 8]
        batch_0064d4ed:
        add eax, eax
        batch_0064d4ef:
        mov dword ptr [esp + 02ch], esi
        batch_0064d4f3:
        mov esi, dword ptr [esp + 028h]
        batch_0064d4f7:
        lea ebx, [ebx + esi]
        batch_0064d4fa:
        mov dword ptr [esp + 01ch], ebx
        batch_0064d4fe:
        add eax, eax
        batch_0064d500:
        mov edi, dword ptr [esp + 020h]
        batch_0064d504:
        lea ebx, [edi + eax]
        batch_0064d507:
        mov esi, dword ptr [esp + 024h]
        batch_0064d50b:
        add edx, edx
        batch_0064d50d:
        fld dword ptr [esp + ebx + 0170h]
        batch_0064d514:
        lea ebx, [esi + eax]
        batch_0064d517:
        add edx, edx
        batch_0064d519:
        fst dword ptr [esp + 054h]
        batch_0064d51d:
        add ecx, ecx
        batch_0064d51f:
        add ecx, ecx
        batch_0064d521:
        fld dword ptr [esp + ebx + 0170h]
        batch_0064d528:
        lea ebx, [esi + edx]
        batch_0064d52b:
        fld dword ptr [esp + ebx + 0170h]
        batch_0064d532:
        lea ebx, [edi + edx]
        batch_0064d535:
        fmul st(2), st(0)
        batch_0064d537:
        fld dword ptr [esp + ebx + 0170h]
        batch_0064d53e:
        mov ebx, dword ptr [esp + 018h]
        batch_0064d542:
        add eax, ebx
        batch_0064d544:
        fst dword ptr [esp + 050h]
        batch_0064d548:
        add edx, ebx
        batch_0064d54a:
        fld dword ptr [esp + eax + 0170h]
        batch_0064d551:
        lea eax, [edi + ecx]
        batch_0064d554:
        fld dword ptr [esp + edx + 0170h]
        batch_0064d55b:
        lea edx, [esi + ecx]
        batch_0064d55e:
        add ecx, ebx
        batch_0064d560:
        fld dword ptr [esp + eax + 0170h]
        batch_0064d567:
        mov ebx, dword ptr [esp + 058h]
        batch_0064d56b:
        test bl, 1
        batch_0064d56e:
        fld dword ptr [esp + edx + 0170h]
        batch_0064d575:
        fmul st(4), st(0)
        batch_0064d577:
        fxch st(3)
        batch_0064d579:
        fmul st(4), st(0)
        batch_0064d57b:
        fxch st(7)
        batch_0064d57d:
        fmul dword ptr [esp + ecx + 0170h]
        batch_0064d584:
        faddp st(4), st(0)
        batch_0064d586:
        fld st(0)
        batch_0064d588:
        fmul st(0), st(6)
        batch_0064d58a:
        fmul st(0), st(2)
        batch_0064d58c:
        faddp st(4), st(0)
        batch_0064d58e:
        fmulp st(4), st(0)
        batch_0064d590:
        fxch st(5)
        batch_0064d592:
        fchs
        batch_0064d594:
        fmulp st(3), st(0)
        batch_0064d596:
        fxch st(2)
        batch_0064d598:
        faddp st(1), st(0)
        batch_0064d59a:
        fxch st(3)
        batch_0064d59c:
        fchs
        batch_0064d59e:
        fxch st(2)
        batch_0064d5a0:
        fchs
        batch_0064d5a2:
        fld dword ptr [esp + 054h]
        batch_0064d5a6:
        fmulp st(2), st(0)
        batch_0064d5a8:
        fxch st(2)
        batch_0064d5aa:
        fmulp st(1), st(0)
        batch_0064d5ac:
        faddp st(2), st(0)
        batch_0064d5ae:
        mov esi, dword ptr [esp + 02ch]
        batch_0064d5b2:
        fld dword ptr [esp + 050h]
        batch_0064d5b6:
        fmulp st(1), st(0)
        batch_0064d5b8:
        fmul dword ptr [esp + ecx + 0170h]
        batch_0064d5bf:
        faddp st(1), st(0)
        batch_0064d5c1:
        fdiv qword ptr [esp + 010h]
        batch_0064d5c5:
        je batch_0064d5d3
        batch_0064d5c7:
        fchs
        batch_0064d5c9:
        mov eax, dword ptr [esp + 01ch]
        batch_0064d5cd:
        fstp dword ptr [esp + eax + 060h]
        batch_0064d5d1:
        jmp batch_0064d5db
        batch_0064d5d3:
        mov eax, dword ptr [esp + 01ch]
        batch_0064d5d7:
        fstp dword ptr [esp + eax + 060h]
        batch_0064d5db:
        add dword ptr [esp + 028h], 4
        batch_0064d5e0:
        inc ebx
        batch_0064d5e1:
        inc esi
        batch_0064d5e2:
        cmp esi, 4
        batch_0064d5e5:
        jl batch_0064d4a9
        batch_0064d5eb:
        mov eax, dword ptr [esp]
        batch_0064d5ee:
        inc eax
        batch_0064d5ef:
        cmp eax, 4
        batch_0064d5f2:
        fld qword ptr [esp + 010h]
        batch_0064d5f6:
        jl batch_0064d423
        batch_0064d5fc:
        fstp st(0)
        batch_0064d5fe:
        mov edi, dword ptr [esp + 4]
        batch_0064d602:
        mov eax, dword ptr [esp + 060h]
        batch_0064d606:
        mov edx, dword ptr [esp + 064h]
        batch_0064d60a:
        mov dword ptr [esp + 0130h], eax
        batch_0064d611:
        mov ecx, dword ptr [esp + 068h]
        batch_0064d615:
        mov eax, dword ptr [esp + 06ch]
        batch_0064d619:
        mov dword ptr [esp + 0134h], edx
        batch_0064d620:
        mov dword ptr [esp + 0138h], ecx
        batch_0064d627:
        mov dword ptr [esp + 013ch], eax
        batch_0064d62e:
        mov eax, dword ptr [esp + 070h]
        batch_0064d632:
        mov dword ptr [esp + 0140h], eax
        batch_0064d639:
        mov eax, dword ptr [esp + 074h]
        batch_0064d63d:
        mov dword ptr [esp + 0144h], eax
        batch_0064d644:
        mov eax, dword ptr [esp + 078h]
        batch_0064d648:
        mov dword ptr [esp + 0148h], eax
        batch_0064d64f:
        mov eax, dword ptr [esp + 07ch]
        batch_0064d653:
        mov dword ptr [esp + 014ch], eax
        batch_0064d65a:
        mov eax, dword ptr [esp + 080h]
        batch_0064d661:
        mov dword ptr [esp + 0150h], eax
        batch_0064d668:
        mov eax, dword ptr [esp + 084h]
        batch_0064d66f:
        mov dword ptr [esp + 0154h], eax
        batch_0064d676:
        mov eax, dword ptr [esp + 088h]
        batch_0064d67d:
        mov dword ptr [esp + 0158h], eax
        batch_0064d684:
        mov eax, dword ptr [esp + 08ch]
        batch_0064d68b:
        mov dword ptr [esp + 015ch], eax
        batch_0064d692:
        mov eax, dword ptr [esp + 090h]
        batch_0064d699:
        mov dword ptr [esp + 0160h], eax
        batch_0064d6a0:
        mov eax, dword ptr [esp + 094h]
        batch_0064d6a7:
        mov dword ptr [esp + 0164h], eax
        batch_0064d6ae:
        mov eax, dword ptr [esp + 098h]
        batch_0064d6b5:
        mov dword ptr [esp + 0168h], eax
        batch_0064d6bc:
        mov eax, dword ptr [esp + 09ch]
        batch_0064d6c3:
        mov dword ptr [esp + 016ch], eax
        batch_0064d6ca:
        xor eax, eax
        batch_0064d6cc:
        mov ebx, eax
        batch_0064d6ce:
        test edi, edi
        batch_0064d6d0:
        je batch_0064d7da
        batch_0064d6d6:
        test edi, 1
        batch_0064d6dc:
        je batch_0064d7ce
        batch_0064d6e2:
        mov ecx, renderDriverCell
        mov ecx, dword ptr [ecx]
        batch_0064d6e8:
        lea esi, [ebx + ebx]
        batch_0064d6eb:
        lea edx, [esi + esi]
        batch_0064d6ee:
        add edx, edx
        batch_0064d6f0:
        push esi
        mov esi, renderClipPlanesBase
        lea edx, [edx + edx + 0]
        lea edx, [edx + esi]
        pop esi
        batch_0064d6f7:
        mov eax, dword ptr [ecx]
        batch_0064d6f9:
        push edx
        batch_0064d6fa:
        push ebx
        batch_0064d6fb:
        call dword ptr [eax + 0230h]
        batch_0064d701:
        xor ecx, ecx
        batch_0064d703:
        xor edx, edx
        batch_0064d705:
        fld dword ptr batch_data_0090306c
        batch_0064d70b:
        jmp batch_0064d714
        batch_0064d70d:
        fstp dword ptr [esp + ecx*4 + 01ach]
        batch_0064d714:
        mov dword ptr [esp + ecx*4 + 01b0h], edx
        batch_0064d71b:
        push eax
        mov eax, renderClipPlanesBase
        fld dword ptr [esi*8 + eax]
        pop eax
        batch_0064d722:
        fmul dword ptr [esp + ecx*4 + 0130h]
        batch_0064d729:
        fadd st(0), st(1)
        batch_0064d72b:
        fst dword ptr [esp + ecx*4 + 01b0h]
        batch_0064d732:
        push eax
        mov eax, renderClipPlanesBase
        fld dword ptr [esi*8 + eax + 4]
        pop eax
        batch_0064d739:
        fmul dword ptr [esp + ecx*4 + 0140h]
        batch_0064d740:
        faddp st(1), st(0)
        batch_0064d742:
        fst dword ptr [esp + ecx*4 + 01b0h]
        batch_0064d749:
        push eax
        mov eax, renderClipPlanesBase
        fld dword ptr [esi*8 + eax + 8]
        pop eax
        batch_0064d750:
        fmul dword ptr [esp + ecx*4 + 0150h]
        batch_0064d757:
        faddp st(1), st(0)
        batch_0064d759:
        fst dword ptr [esp + ecx*4 + 01b0h]
        batch_0064d760:
        push eax
        mov eax, renderClipPlanesBase
        fld dword ptr [esi*8 + eax + 12]
        pop eax
        batch_0064d767:
        fmul dword ptr [esp + ecx*4 + 0160h]
        batch_0064d76e:
        faddp st(1), st(0)
        batch_0064d770:
        inc ecx
        batch_0064d771:
        cmp ecx, 4
        batch_0064d774:
        jl batch_0064d70d
        batch_0064d776:
        fstp dword ptr [esp + ecx*4 + 01ach]
        batch_0064d77d:
        fstp st(0)
        batch_0064d77f:
        mov edx, dword ptr [esp + 01b0h]
        batch_0064d786:
        mov esi, dword ptr [esp + 01b4h]
        batch_0064d78d:
        mov ecx, renderDriverCell
        mov ecx, dword ptr [ecx]
        batch_0064d793:
        mov dword ptr [esp + 0120h], edx
        batch_0064d79a:
        mov edx, dword ptr [esp + 01b8h]
        batch_0064d7a1:
        mov dword ptr [esp + 0124h], esi
        batch_0064d7a8:
        mov dword ptr [esp + 0128h], edx
        batch_0064d7af:
        mov edx, dword ptr [esp + 01bch]
        batch_0064d7b6:
        mov dword ptr [esp + 012ch], edx
        batch_0064d7bd:
        mov esi, dword ptr [ecx]
        batch_0064d7bf:
        lea edx, [esp + 0120h]
        batch_0064d7c6:
        push edx
        batch_0064d7c7:
        push ebx
        batch_0064d7c8:
        call dword ptr [esi + 022ch]
        batch_0064d7ce:
        inc ebx
        batch_0064d7cf:
        shr edi, 1
        batch_0064d7d1:
        cmp ebx, 020h
        batch_0064d7d4:
        jl batch_0064d6ce
        batch_0064d7da:
        call resetNativeShaderMatrices
        batch_0064d7df:
        add esp, 01c4h
        batch_0064d7e5:
        pop ebx
        batch_0064d7e6:
        pop esi
        batch_0064d7e7:
        pop edi
        batch_0064d7e8:
        mov esp, ebp
        batch_0064d7ea:
        pop ebp
        batch_0064d7eb:
        ret
    }
}
