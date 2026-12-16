static const char vertexText009be0b8[] = "\x44\x72\x69\x76\x65\x72\x33\x64\x20\x65\x72\x72\x6f\x72\x3a\x0a\x25\x73";
static const char vertexText009f2830[] = "\x47\x6c\x6f\x62\x61\x6c\x56\x65\x72\x74\x65\x78\x44\x61\x74\x61\x53\x72\x63";
static const char vertexText009f2844[] = "\x2e\x2e\x2f\x2e\x2e\x5c\x70\x72\x6f\x67\x2f\x65\x6e\x67\x69\x6e\x65\x2f\x53\x68\x61\x64\x65\x72\x73\x5c\x53\x68\x61\x64\x65\x72\x4d\x65\x73\x68\x2e\x63\x70\x70";
static const char vertexText009f2900[] = "\x47\x6c\x6f\x62\x61\x6c\x56\x65\x72\x74\x65\x78\x44\x61\x74\x61";
static const char vertexText009f2b2c[] = "\x69\x44\x61\x74\x61\x33\x32\x20\x69\x73\x20\x65\x6d\x70\x74\x79";
__declspec(naked) void __cdecl vertexNative00647178() {
    __asm {
        vertex_00647178:
        //00647178 55
        push ebp
        vertex_00647179:
        //00647179 8bec
        mov ebp, esp
        vertex_0064717b:
        //0064717b 6aff
        push -1
        vertex_0064717d:
        //0064717d 6888f78c00
        push offset lrcVertexDataHandler00647178
        vertex_00647182:
        //00647182 64a100000000
        mov eax, dword ptr fs:[0]
        vertex_00647188:
        //00647188 50
        push eax
        vertex_00647189:
        //00647189 64892500000000
        mov dword ptr fs:[0], esp
        vertex_00647190:
        //00647190 83ec14
        sub esp, 014h
        vertex_00647193:
        //00647193 8965f0
        mov dword ptr [ebp - 010h], esp
        vertex_00647196:
        //00647196 897de4
        mov dword ptr [ebp - 01ch], edi
        vertex_00647199:
        //00647199 8975e8
        mov dword ptr [ebp - 018h], esi
        vertex_0064719c:
        //0064719c 895dec
        mov dword ptr [ebp - 014h], ebx
        vertex_0064719f:
        //0064719f 894de0
        mov dword ptr [ebp - 020h], ecx
        vertex_006471a2:
        //006471a2 c70110289f00
        push eax
        mov eax,dword ptr [vertexDataMethodsCell]
        mov dword ptr [ecx], eax
        pop eax
        vertex_006471a8:
        //006471a8 c745fc00000000
        mov dword ptr [ebp - 4], 0
        vertex_006471af:
        //006471af 8b45e0
        mov eax, dword ptr [ebp - 020h]
        vertex_006471b2:
        //006471b2 8b480c
        mov ecx, dword ptr [eax + 0ch]
        vertex_006471b5:
        //006471b5 85c9
        test ecx, ecx
        vertex_006471b7:
        //006471b7 7408
        je vertex_006471c1
        vertex_006471b9:
        //006471b9 8b01
        mov eax, dword ptr [ecx]
        vertex_006471bb:
        //006471bb ff5004
        call dword ptr [eax + 4]
        vertex_006471be:
        //006471be 8b45e0
        mov eax, dword ptr [ebp - 020h]
        vertex_006471c1:
        //006471c1 c7400c00000000
        mov dword ptr [eax + 0ch], 0
        vertex_006471c8:
        //006471c8 8b4810
        mov ecx, dword ptr [eax + 010h]
        vertex_006471cb:
        //006471cb 85c9
        test ecx, ecx
        vertex_006471cd:
        //006471cd 7408
        je vertex_006471d7
        vertex_006471cf:
        //006471cf 8b01
        mov eax, dword ptr [ecx]
        vertex_006471d1:
        //006471d1 ff5004
        call dword ptr [eax + 4]
        vertex_006471d4:
        //006471d4 8b45e0
        mov eax, dword ptr [ebp - 020h]
        vertex_006471d7:
        //006471d7 c7401000000000
        mov dword ptr [eax + 010h], 0
        vertex_006471de:
        //006471de c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        vertex_006471e5:
        //006471e5 8bc8
        mov ecx, eax
        vertex_006471e7:
        //006471e7 e8a40e0400
        call vertexDestroyReference
        vertex_006471ec:
        //006471ec 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        vertex_006471ef:
        //006471ef 64890d00000000
        mov dword ptr fs:[0], ecx
        vertex_006471f6:
        //006471f6 8be5
        mov esp, ebp
        vertex_006471f8:
        //006471f8 5d
        pop ebp
        vertex_006471f9:
        //006471f9 c3
        ret
    }
}
__declspec(naked) void __cdecl vertexNative00647230() {
    __asm {
        vertex_00647230:
        //00647230 53
        push ebx
        vertex_00647231:
        //00647231 8bd9
        mov ebx, ecx
        vertex_00647233:
        //00647233 8bcb
        mov ecx, ebx
        vertex_00647235:
        //00647235 e89a0c0400
        call vertexConstructReference
        vertex_0064723a:
        //0064723a c70310289f00
        push eax
        mov eax,dword ptr [vertexDataMethodsCell]
        mov dword ptr [ebx], eax
        pop eax
        vertex_00647240:
        //00647240 33d2
        xor edx, edx
        vertex_00647242:
        //00647242 8bc3
        mov eax, ebx
        vertex_00647244:
        //00647244 89530c
        mov dword ptr [ebx + 0ch], edx
        vertex_00647247:
        //00647247 895310
        mov dword ptr [ebx + 010h], edx
        vertex_0064724a:
        //0064724a c74314ffffffff
        mov dword ptr [ebx + 014h], 0ffffffffh
        vertex_00647251:
        //00647251 5b
        pop ebx
        vertex_00647252:
        //00647252 c3
        ret
    }
}
__declspec(naked) void __cdecl vertexNative00647254() {
    __asm {
        vertex_00647254:
        //00647254 57
        push edi
        vertex_00647255:
        //00647255 56
        push esi
        vertex_00647256:
        //00647256 55
        push ebp
        vertex_00647257:
        //00647257 53
        push ebx
        vertex_00647258:
        //00647258 83ec14
        sub esp, 014h
        vertex_0064725b:
        //0064725b 8bf9
        mov edi, ecx
        vertex_0064725d:
        //0064725d 8b742428
        mov esi, dword ptr [esp + 028h]
        vertex_00647261:
        //00647261 8b6c242c
        mov ebp, dword ptr [esp + 02ch]
        vertex_00647265:
        //00647265 8b4e50
        mov ecx, dword ptr [esi + 050h]
        vertex_00647268:
        //00647268 ff7658
        push dword ptr [esi + 058h]
        vertex_0064726b:
        //0064726b 8b564c
        mov edx, dword ptr [esi + 04ch]
        vertex_0064726e:
        //0064726e e815df0100
        call vertexDeclarationIndex
        vertex_00647273:
        //00647273 894714
        mov dword ptr [edi + 014h], eax
        vertex_00647276:
        //00647276 85ed
        test ebp, ebp
        vertex_00647278:
        //00647278 7422
        je vertex_0064729c
        vertex_0064727a:
        //0064727a 8b4500
        mov eax, dword ptr [ebp]
        vertex_0064727d:
        //0064727d 8bcd
        mov ecx, ebp
        vertex_0064727f:
        //0064727f 6883040000
        push 0483h
        vertex_00647284:
        //00647284 6844289f00
        push offset vertexText009f2844
        vertex_00647289:
        //00647289 ff10
        call dword ptr [eax]
        vertex_0064728b:
        //0064728b 8b4500
        mov eax, dword ptr [ebp]
        vertex_0064728e:
        //0064728e 8bcd
        mov ecx, ebp
        vertex_00647290:
        //00647290 6889040000
        push 0489h
        vertex_00647295:
        //00647295 6844289f00
        push offset vertexText009f2844
        vertex_0064729a:
        //0064729a ff10
        call dword ptr [eax]
        vertex_0064729c:
        //0064729c 8b0d0c569b00
        push eax
        mov eax,dword ptr [vertexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        vertex_006472a2:
        //006472a2 8b11
        mov edx, dword ptr [ecx]
        vertex_006472a4:
        //006472a4 33c0
        xor eax, eax
        vertex_006472a6:
        //006472a6 50
        push eax
        vertex_006472a7:
        //006472a7 ff7610
        push dword ptr [esi + 010h]
        vertex_006472aa:
        //006472aa 50
        push eax
        vertex_006472ab:
        //006472ab ff92cc000000
        call dword ptr [edx + 0cch]
        vertex_006472b1:
        //006472b1 89470c
        mov dword ptr [edi + 0ch], eax
        vertex_006472b4:
        //006472b4 85c0
        test eax, eax
        vertex_006472b6:
        //006472b6 0f849b040000
        je vertex_00647757
        vertex_006472bc:
        //006472bc 85ed
        test ebp, ebp
        vertex_006472be:
        //006472be 7411
        je vertex_006472d1
        vertex_006472c0:
        //006472c0 8b4500
        mov eax, dword ptr [ebp]
        vertex_006472c3:
        //006472c3 8bcd
        mov ecx, ebp
        vertex_006472c5:
        //006472c5 688d040000
        push 048dh
        vertex_006472ca:
        //006472ca 6844289f00
        push offset vertexText009f2844
        vertex_006472cf:
        //006472cf ff10
        call dword ptr [eax]
        vertex_006472d1:
        //006472d1 33db
        xor ebx, ebx
        vertex_006472d3:
        //006472d3 8b4f0c
        mov ecx, dword ptr [edi + 0ch]
        vertex_006472d6:
        //006472d6 8d542408
        lea edx, [esp + 8]
        vertex_006472da:
        //006472da 895c2408
        mov dword ptr [esp + 8], ebx
        vertex_006472de:
        //006472de 8b01
        mov eax, dword ptr [ecx]
        vertex_006472e0:
        //006472e0 6a04
        push 4
        vertex_006472e2:
        //006472e2 52
        push edx
        vertex_006472e3:
        //006472e3 53
        push ebx
        vertex_006472e4:
        //006472e4 53
        push ebx
        vertex_006472e5:
        //006472e5 ff5014
        call dword ptr [eax + 014h]
        vertex_006472e8:
        //006472e8 85c0
        test eax, eax
        vertex_006472ea:
        //006472ea 0f843a040000
        je vertex_0064772a
        vertex_006472f0:
        //006472f0 85ed
        test ebp, ebp
        vertex_006472f2:
        //006472f2 7411
        je vertex_00647305
        vertex_006472f4:
        //006472f4 8b4500
        mov eax, dword ptr [ebp]
        vertex_006472f7:
        //006472f7 8bcd
        mov ecx, ebp
        vertex_006472f9:
        //006472f9 6890040000
        push 0490h
        vertex_006472fe:
        //006472fe 6844289f00
        push offset vertexText009f2844
        vertex_00647303:
        //00647303 ff10
        call dword ptr [eax]
        vertex_00647305:
        //00647305 ff7610
        push dword ptr [esi + 010h]
        vertex_00647308:
        //00647308 ff7614
        push dword ptr [esi + 014h]
        vertex_0064730b:
        //0064730b ff742410
        push dword ptr [esp + 010h]
        vertex_0064730f:
        //0064730f e84c6b1700
        call vertexMoveMemory
        vertex_00647314:
        //00647314 83c40c
        add esp, 0ch
        vertex_00647317:
        //00647317 85ed
        test ebp, ebp
        vertex_00647319:
        //00647319 7411
        je vertex_0064732c
        vertex_0064731b:
        //0064731b 8b4500
        mov eax, dword ptr [ebp]
        vertex_0064731e:
        //0064731e 8bcd
        mov ecx, ebp
        vertex_00647320:
        //00647320 6892040000
        push 0492h
        vertex_00647325:
        //00647325 6844289f00
        push offset vertexText009f2844
        vertex_0064732a:
        //0064732a ff10
        call dword ptr [eax]
        vertex_0064732c:
        //0064732c 8b4f0c
        mov ecx, dword ptr [edi + 0ch]
        vertex_0064732f:
        //0064732f 8b01
        mov eax, dword ptr [ecx]
        vertex_00647331:
        //00647331 ff5018
        call dword ptr [eax + 018h]
        vertex_00647334:
        //00647334 85c0
        test eax, eax
        vertex_00647336:
        //00647336 0f84c1030000
        je vertex_006476fd
        vertex_0064733c:
        //0064733c 85ed
        test ebp, ebp
        vertex_0064733e:
        //0064733e 7411
        je vertex_00647351
        vertex_00647340:
        //00647340 8b4500
        mov eax, dword ptr [ebp]
        vertex_00647343:
        //00647343 8bcd
        mov ecx, ebp
        vertex_00647345:
        //00647345 6894040000
        push 0494h
        vertex_0064734a:
        //0064734a 6844289f00
        push offset vertexText009f2844
        vertex_0064734f:
        //0064734f ff10
        call dword ptr [eax]
        vertex_00647351:
        //00647351 837e4000
        cmp dword ptr [esi + 040h], 0
        vertex_00647355:
        //00647355 0f845b020000
        je vertex_006475b6
        vertex_0064735b:
        //0064735b 8b463c
        mov eax, dword ptr [esi + 03ch]
        vertex_0064735e:
        //0064735e 3dffff0000
        cmp eax, 0ffffh
        vertex_00647363:
        //00647363 0f8ddc000000
        jge vertex_00647445
        vertex_00647369:
        //00647369 85ed
        test ebp, ebp
        vertex_0064736b:
        //0064736b 7411
        je vertex_0064737e
        vertex_0064736d:
        //0064736d 8b4500
        mov eax, dword ptr [ebp]
        vertex_00647370:
        //00647370 8bcd
        mov ecx, ebp
        vertex_00647372:
        //00647372 689b040000
        push 049bh
        vertex_00647377:
        //00647377 6844289f00
        push offset vertexText009f2844
        vertex_0064737c:
        //0064737c ff10
        call dword ptr [eax]
        vertex_0064737e:
        //0064737e 8b0d0c569b00
        push eax
        mov eax,dword ptr [vertexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        vertex_00647384:
        //00647384 8b4620
        mov eax, dword ptr [esi + 020h]
        vertex_00647387:
        //00647387 03c0
        add eax, eax
        vertex_00647389:
        //00647389 8b11
        mov edx, dword ptr [ecx]
        vertex_0064738b:
        //0064738b 6a00
        push 0
        vertex_0064738d:
        //0064738d 50
        push eax
        vertex_0064738e:
        //0064738e ff92d0000000
        call dword ptr [edx + 0d0h]
        vertex_00647394:
        //00647394 894710
        mov dword ptr [edi + 010h], eax
        vertex_00647397:
        //00647397 85c0
        test eax, eax
        vertex_00647399:
        //00647399 0f847b020000
        je vertex_0064761a
        vertex_0064739f:
        //0064739f 85ed
        test ebp, ebp
        vertex_006473a1:
        //006473a1 7411
        je vertex_006473b4
        vertex_006473a3:
        //006473a3 8b4500
        mov eax, dword ptr [ebp]
        vertex_006473a6:
        //006473a6 8bcd
        mov ecx, ebp
        vertex_006473a8:
        //006473a8 689f040000
        push 049fh
        vertex_006473ad:
        //006473ad 6844289f00
        push offset vertexText009f2844
        vertex_006473b2:
        //006473b2 ff10
        call dword ptr [eax]
        vertex_006473b4:
        //006473b4 33db
        xor ebx, ebx
        vertex_006473b6:
        //006473b6 8b4f10
        mov ecx, dword ptr [edi + 010h]
        vertex_006473b9:
        //006473b9 8d542404
        lea edx, [esp + 4]
        vertex_006473bd:
        //006473bd 895c2404
        mov dword ptr [esp + 4], ebx
        vertex_006473c1:
        //006473c1 8b01
        mov eax, dword ptr [ecx]
        vertex_006473c3:
        //006473c3 6a04
        push 4
        vertex_006473c5:
        //006473c5 52
        push edx
        vertex_006473c6:
        //006473c6 53
        push ebx
        vertex_006473c7:
        //006473c7 53
        push ebx
        vertex_006473c8:
        //006473c8 ff5014
        call dword ptr [eax + 014h]
        vertex_006473cb:
        //006473cb 85c0
        test eax, eax
        vertex_006473cd:
        //006473cd 0f841a020000
        je vertex_006475ed
        vertex_006473d3:
        //006473d3 85ed
        test ebp, ebp
        vertex_006473d5:
        //006473d5 7411
        je vertex_006473e8
        vertex_006473d7:
        //006473d7 8b4500
        mov eax, dword ptr [ebp]
        vertex_006473da:
        //006473da 8bcd
        mov ecx, ebp
        vertex_006473dc:
        //006473dc 68a2040000
        push 04a2h
        vertex_006473e1:
        //006473e1 6844289f00
        push offset vertexText009f2844
        vertex_006473e6:
        //006473e6 ff10
        call dword ptr [eax]
        vertex_006473e8:
        //006473e8 8b4620
        mov eax, dword ptr [esi + 020h]
        vertex_006473eb:
        //006473eb 03c0
        add eax, eax
        vertex_006473ed:
        //006473ed 50
        push eax
        vertex_006473ee:
        //006473ee ff7624
        push dword ptr [esi + 024h]
        vertex_006473f1:
        //006473f1 ff74240c
        push dword ptr [esp + 0ch]
        vertex_006473f5:
        //006473f5 e8666a1700
        call vertexMoveMemory
        vertex_006473fa:
        //006473fa 83c40c
        add esp, 0ch
        vertex_006473fd:
        //006473fd 85ed
        test ebp, ebp
        vertex_006473ff:
        //006473ff 7411
        je vertex_00647412
        vertex_00647401:
        //00647401 8b4500
        mov eax, dword ptr [ebp]
        vertex_00647404:
        //00647404 8bcd
        mov ecx, ebp
        vertex_00647406:
        //00647406 68a4040000
        push 04a4h
        vertex_0064740b:
        //0064740b 6844289f00
        push offset vertexText009f2844
        vertex_00647410:
        //00647410 ff10
        call dword ptr [eax]
        vertex_00647412:
        //00647412 8b4f10
        mov ecx, dword ptr [edi + 010h]
        vertex_00647415:
        //00647415 8b01
        mov eax, dword ptr [ecx]
        vertex_00647417:
        //00647417 ff501c
        call dword ptr [eax + 01ch]
        vertex_0064741a:
        //0064741a 85c0
        test eax, eax
        vertex_0064741c:
        //0064741c 0f849e010000
        je vertex_006475c0
        vertex_00647422:
        //00647422 85ed
        test ebp, ebp
        vertex_00647424:
        //00647424 0f848c010000
        je vertex_006475b6
        vertex_0064742a:
        //0064742a 8b4500
        mov eax, dword ptr [ebp]
        vertex_0064742d:
        //0064742d 8bcd
        mov ecx, ebp
        vertex_0064742f:
        //0064742f 68a6040000
        push 04a6h
        vertex_00647434:
        //00647434 6844289f00
        push offset vertexText009f2844
        vertex_00647439:
        //00647439 ff10
        call dword ptr [eax]
        vertex_0064743b:
        //0064743b 83c414
        add esp, 014h
        vertex_0064743e:
        //0064743e 5b
        pop ebx
        vertex_0064743f:
        //0064743f 5d
        pop ebp
        vertex_00647440:
        //00647440 5e
        pop esi
        vertex_00647441:
        //00647441 5f
        pop edi
        vertex_00647442:
        //00647442 c20800
        ret 8
        vertex_00647445:
        //00647445 837e3000
        cmp dword ptr [esi + 030h], 0
        vertex_00647449:
        //00647449 0f858a000000
        jne vertex_006474d9
        vertex_0064744f:
        //0064744f 8b5e20
        mov ebx, dword ptr [esi + 020h]
        vertex_00647452:
        //00647452 85db
        test ebx, ebx
        vertex_00647454:
        //00647454 0f847f020000
        je vertex_006476d9
        vertex_0064745a:
        //0064745a 747d
        je vertex_006474d9
        vertex_0064745c:
        //0064745c 3b5e2c
        cmp ebx, dword ptr [esi + 02ch]
        vertex_0064745f:
        //0064745f 7f05
        jg vertex_00647466
        vertex_00647461:
        //00647461 895e30
        mov dword ptr [esi + 030h], ebx
        vertex_00647464:
        //00647464 eb41
        jmp vertex_006474a7
        vertex_00647466:
        //00647466 8b4e38
        mov ecx, dword ptr [esi + 038h]
        vertex_00647469:
        //00647469 8d141b
        lea edx, [ebx + ebx]
        vertex_0064746c:
        //0064746c 03d2
        add edx, edx
        vertex_0064746e:
        //0064746e 894c240c
        mov dword ptr [esp + 0ch], ecx
        vertex_00647472:
        //00647472 8b01
        mov eax, dword ptr [ecx]
        vertex_00647474:
        //00647474 52
        push edx
        vertex_00647475:
        //00647475 ff7634
        push dword ptr [esi + 034h]
        vertex_00647478:
        //00647478 ff5020
        call dword ptr [eax + 020h]
        vertex_0064747b:
        //0064747b 89442410
        mov dword ptr [esp + 010h], eax
        vertex_0064747f:
        //0064747f 8b4c240c
        mov ecx, dword ptr [esp + 0ch]
        vertex_00647483:
        //00647483 8b01
        mov eax, dword ptr [ecx]
        vertex_00647485:
        //00647485 8b542410
        mov edx, dword ptr [esp + 010h]
        vertex_00647489:
        //00647489 52
        push edx
        vertex_0064748a:
        //0064748a ff5008
        call dword ptr [eax + 8]
        vertex_0064748d:
        //0064748d 8b542410
        mov edx, dword ptr [esp + 010h]
        vertex_00647491:
        //00647491 85d2
        test edx, edx
        vertex_00647493:
        //00647493 0f84ae010000
        je vertex_00647647
        vertex_00647499:
        //00647499 895e30
        mov dword ptr [esi + 030h], ebx
        vertex_0064749c:
        //0064749c c1e802
        shr eax, 2
        vertex_0064749f:
        //0064749f 89462c
        mov dword ptr [esi + 02ch], eax
        vertex_006474a2:
        //006474a2 8bc2
        mov eax, edx
        vertex_006474a4:
        //006474a4 894634
        mov dword ptr [esi + 034h], eax
        vertex_006474a7:
        //006474a7 4b
        dec ebx
        vertex_006474a8:
        //006474a8 85db
        test ebx, ebx
        vertex_006474aa:
        //006474aa 7c12
        jl vertex_006474be
        vertex_006474ac:
        //006474ac 8b4624
        mov eax, dword ptr [esi + 024h]
        vertex_006474af:
        //006474af 0fb71458
        movzx edx, word ptr [eax + ebx*2]
        vertex_006474b3:
        //006474b3 8b4634
        mov eax, dword ptr [esi + 034h]
        vertex_006474b6:
        //006474b6 891498
        mov dword ptr [eax + ebx*4], edx
        vertex_006474b9:
        //006474b9 4b
        dec ebx
        vertex_006474ba:
        //006474ba 85db
        test ebx, ebx
        vertex_006474bc:
        //006474bc 7dee
        jge vertex_006474ac
        vertex_006474be:
        //006474be 8b4624
        mov eax, dword ptr [esi + 024h]
        vertex_006474c1:
        //006474c1 85c0
        test eax, eax
        vertex_006474c3:
        //006474c3 7409
        je vertex_006474ce
        vertex_006474c5:
        //006474c5 8b4e28
        mov ecx, dword ptr [esi + 028h]
        vertex_006474c8:
        //006474c8 8b11
        mov edx, dword ptr [ecx]
        vertex_006474ca:
        //006474ca 50
        push eax
        vertex_006474cb:
        //006474cb ff5224
        call dword ptr [edx + 024h]
        vertex_006474ce:
        //006474ce 33c0
        xor eax, eax
        vertex_006474d0:
        //006474d0 894624
        mov dword ptr [esi + 024h], eax
        vertex_006474d3:
        //006474d3 894620
        mov dword ptr [esi + 020h], eax
        vertex_006474d6:
        //006474d6 89461c
        mov dword ptr [esi + 01ch], eax
        vertex_006474d9:
        //006474d9 85ed
        test ebp, ebp
        vertex_006474db:
        //006474db 7411
        je vertex_006474ee
        vertex_006474dd:
        //006474dd 8b4500
        mov eax, dword ptr [ebp]
        vertex_006474e0:
        //006474e0 8bcd
        mov ecx, ebp
        vertex_006474e2:
        //006474e2 68b7040000
        push 04b7h
        vertex_006474e7:
        //006474e7 6844289f00
        push offset vertexText009f2844
        vertex_006474ec:
        //006474ec ff10
        call dword ptr [eax]
        vertex_006474ee:
        //006474ee 8b0d0c569b00
        push eax
        mov eax,dword ptr [vertexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        vertex_006474f4:
        //006474f4 8b4630
        mov eax, dword ptr [esi + 030h]
        vertex_006474f7:
        //006474f7 03c0
        add eax, eax
        vertex_006474f9:
        //006474f9 03c0
        add eax, eax
        vertex_006474fb:
        //006474fb 8b11
        mov edx, dword ptr [ecx]
        vertex_006474fd:
        //006474fd 6800020000
        push 0200h
        vertex_00647502:
        //00647502 50
        push eax
        vertex_00647503:
        //00647503 ff92d0000000
        call dword ptr [edx + 0d0h]
        vertex_00647509:
        //00647509 8bc8
        mov ecx, eax
        vertex_0064750b:
        //0064750b 894f10
        mov dword ptr [edi + 010h], ecx
        vertex_0064750e:
        //0064750e 85c9
        test ecx, ecx
        vertex_00647510:
        //00647510 0f8493010000
        je vertex_006476a9
        vertex_00647516:
        //00647516 85c9
        test ecx, ecx
        vertex_00647518:
        //00647518 0f84d5010000
        je vertex_006476f3
        vertex_0064751e:
        //0064751e 85ed
        test ebp, ebp
        vertex_00647520:
        //00647520 7414
        je vertex_00647536
        vertex_00647522:
        //00647522 8b4500
        mov eax, dword ptr [ebp]
        vertex_00647525:
        //00647525 8bcd
        mov ecx, ebp
        vertex_00647527:
        //00647527 68bc040000
        push 04bch
        vertex_0064752c:
        //0064752c 6844289f00
        push offset vertexText009f2844
        vertex_00647531:
        //00647531 ff10
        call dword ptr [eax]
        vertex_00647533:
        //00647533 8b4f10
        mov ecx, dword ptr [edi + 010h]
        vertex_00647536:
        //00647536 33c0
        xor eax, eax
        vertex_00647538:
        //00647538 8d1c24
        lea ebx, [esp]
        vertex_0064753b:
        //0064753b 890424
        mov dword ptr [esp], eax
        vertex_0064753e:
        //0064753e 8b11
        mov edx, dword ptr [ecx]
        vertex_00647540:
        //00647540 6a04
        push 4
        vertex_00647542:
        //00647542 53
        push ebx
        vertex_00647543:
        //00647543 50
        push eax
        vertex_00647544:
        //00647544 50
        push eax
        vertex_00647545:
        //00647545 ff5218
        call dword ptr [edx + 018h]
        vertex_00647548:
        //00647548 85c0
        test eax, eax
        vertex_0064754a:
        //0064754a 0f842c010000
        je vertex_0064767c
        vertex_00647550:
        //00647550 85ed
        test ebp, ebp
        vertex_00647552:
        //00647552 7411
        je vertex_00647565
        vertex_00647554:
        //00647554 8b4500
        mov eax, dword ptr [ebp]
        vertex_00647557:
        //00647557 8bcd
        mov ecx, ebp
        vertex_00647559:
        //00647559 68bf040000
        push 04bfh
        vertex_0064755e:
        //0064755e 6844289f00
        push offset vertexText009f2844
        vertex_00647563:
        //00647563 ff10
        call dword ptr [eax]
        vertex_00647565:
        //00647565 8b4630
        mov eax, dword ptr [esi + 030h]
        vertex_00647568:
        //00647568 03c0
        add eax, eax
        vertex_0064756a:
        //0064756a 03c0
        add eax, eax
        vertex_0064756c:
        //0064756c 50
        push eax
        vertex_0064756d:
        //0064756d ff7634
        push dword ptr [esi + 034h]
        vertex_00647570:
        //00647570 ff742408
        push dword ptr [esp + 8]
        vertex_00647574:
        //00647574 e8e7681700
        call vertexMoveMemory
        vertex_00647579:
        //00647579 83c40c
        add esp, 0ch
        vertex_0064757c:
        //0064757c 85ed
        test ebp, ebp
        vertex_0064757e:
        //0064757e 7411
        je vertex_00647591
        vertex_00647580:
        //00647580 8b4500
        mov eax, dword ptr [ebp]
        vertex_00647583:
        //00647583 8bcd
        mov ecx, ebp
        vertex_00647585:
        //00647585 68c1040000
        push 04c1h
        vertex_0064758a:
        //0064758a 6844289f00
        push offset vertexText009f2844
        vertex_0064758f:
        //0064758f ff10
        call dword ptr [eax]
        vertex_00647591:
        //00647591 8b4f10
        mov ecx, dword ptr [edi + 010h]
        vertex_00647594:
        //00647594 8b01
        mov eax, dword ptr [ecx]
        vertex_00647596:
        //00647596 ff501c
        call dword ptr [eax + 01ch]
        vertex_00647599:
        //00647599 85c0
        test eax, eax
        vertex_0064759b:
        //0064759b 0f84ae000000
        je vertex_0064764f
        vertex_006475a1:
        //006475a1 85ed
        test ebp, ebp
        vertex_006475a3:
        //006475a3 7411
        je vertex_006475b6
        vertex_006475a5:
        //006475a5 8b4500
        mov eax, dword ptr [ebp]
        vertex_006475a8:
        //006475a8 8bcd
        mov ecx, ebp
        vertex_006475aa:
        //006475aa 68c3040000
        push 04c3h
        vertex_006475af:
        //006475af 6844289f00
        push offset vertexText009f2844
        vertex_006475b4:
        //006475b4 ff10
        call dword ptr [eax]
        vertex_006475b6:
        //006475b6 83c414
        add esp, 014h
        vertex_006475b9:
        //006475b9 5b
        pop ebx
        vertex_006475ba:
        //006475ba 5d
        pop ebp
        vertex_006475bb:
        //006475bb 5e
        pop esi
        vertex_006475bc:
        //006475bc 5f
        pop edi
        vertex_006475bd:
        //006475bd c20800
        ret 8
        vertex_006475c0:
        //006475c0 b944289f00
        mov ecx, offset vertexText009f2844
        vertex_006475c5:
        //006475c5 baa5040000
        mov edx, 04a5h
        vertex_006475ca:
        //006475ca e88dcf1400
        call vertexDiagnosticContext
        vertex_006475cf:
        //006475cf 8b0d0c569b00
        push eax
        mov eax,dword ptr [vertexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        vertex_006475d5:
        //006475d5 8b01
        mov eax, dword ptr [ecx]
        vertex_006475d7:
        //006475d7 ff5010
        call dword ptr [eax + 010h]
        vertex_006475da:
        //006475da 50
        push eax
        vertex_006475db:
        //006475db 68b8e09b00
        push offset vertexText009be0b8
        vertex_006475e0:
        //006475e0 e8b7cc1400
        call vertexDiagnosticFatal
        vertex_006475e5:
        //006475e5 83c408
        add esp, 8
        vertex_006475e8:
        //006475e8 e935feffff
        jmp vertex_00647422
        vertex_006475ed:
        //006475ed b944289f00
        mov ecx, offset vertexText009f2844
        vertex_006475f2:
        //006475f2 baa1040000
        mov edx, 04a1h
        vertex_006475f7:
        //006475f7 e860cf1400
        call vertexDiagnosticContext
        vertex_006475fc:
        //006475fc 8b0d0c569b00
        push eax
        mov eax,dword ptr [vertexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        vertex_00647602:
        //00647602 8b01
        mov eax, dword ptr [ecx]
        vertex_00647604:
        //00647604 ff5010
        call dword ptr [eax + 010h]
        vertex_00647607:
        //00647607 50
        push eax
        vertex_00647608:
        //00647608 68b8e09b00
        push offset vertexText009be0b8
        vertex_0064760d:
        //0064760d e88acc1400
        call vertexDiagnosticFatal
        vertex_00647612:
        //00647612 83c408
        add esp, 8
        vertex_00647615:
        //00647615 e9b9fdffff
        jmp vertex_006473d3
        vertex_0064761a:
        //0064761a b944289f00
        mov ecx, offset vertexText009f2844
        vertex_0064761f:
        //0064761f ba9d040000
        mov edx, 049dh
        vertex_00647624:
        //00647624 e833cf1400
        call vertexDiagnosticContext
        vertex_00647629:
        //00647629 8b0d0c569b00
        push eax
        mov eax,dword ptr [vertexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        vertex_0064762f:
        //0064762f 8b01
        mov eax, dword ptr [ecx]
        vertex_00647631:
        //00647631 ff5010
        call dword ptr [eax + 010h]
        vertex_00647634:
        //00647634 50
        push eax
        vertex_00647635:
        //00647635 68b8e09b00
        push offset vertexText009be0b8
        vertex_0064763a:
        //0064763a e85dcc1400
        call vertexDiagnosticFatal
        vertex_0064763f:
        //0064763f 83c408
        add esp, 8
        vertex_00647642:
        //00647642 e958fdffff
        jmp vertex_0064739f
        vertex_00647647:
        //00647647 8b5e30
        mov ebx, dword ptr [esi + 030h]
        vertex_0064764a:
        //0064764a e958feffff
        jmp vertex_006474a7
        vertex_0064764f:
        //0064764f b944289f00
        mov ecx, offset vertexText009f2844
        vertex_00647654:
        //00647654 bac2040000
        mov edx, 04c2h
        vertex_00647659:
        //00647659 e8fece1400
        call vertexDiagnosticContext
        vertex_0064765e:
        //0064765e 8b0d0c569b00
        push eax
        mov eax,dword ptr [vertexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        vertex_00647664:
        //00647664 8b01
        mov eax, dword ptr [ecx]
        vertex_00647666:
        //00647666 ff5010
        call dword ptr [eax + 010h]
        vertex_00647669:
        //00647669 50
        push eax
        vertex_0064766a:
        //0064766a 68b8e09b00
        push offset vertexText009be0b8
        vertex_0064766f:
        //0064766f e828cc1400
        call vertexDiagnosticFatal
        vertex_00647674:
        //00647674 83c408
        add esp, 8
        vertex_00647677:
        //00647677 e925ffffff
        jmp vertex_006475a1
        vertex_0064767c:
        //0064767c b944289f00
        mov ecx, offset vertexText009f2844
        vertex_00647681:
        //00647681 babe040000
        mov edx, 04beh
        vertex_00647686:
        //00647686 e8d1ce1400
        call vertexDiagnosticContext
        vertex_0064768b:
        //0064768b 8b0d0c569b00
        push eax
        mov eax,dword ptr [vertexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        vertex_00647691:
        //00647691 8b01
        mov eax, dword ptr [ecx]
        vertex_00647693:
        //00647693 ff5010
        call dword ptr [eax + 010h]
        vertex_00647696:
        //00647696 50
        push eax
        vertex_00647697:
        //00647697 68b8e09b00
        push offset vertexText009be0b8
        vertex_0064769c:
        //0064769c e8fbcb1400
        call vertexDiagnosticFatal
        vertex_006476a1:
        //006476a1 83c408
        add esp, 8
        vertex_006476a4:
        //006476a4 e9a7feffff
        jmp vertex_00647550
        vertex_006476a9:
        //006476a9 b944289f00
        mov ecx, offset vertexText009f2844
        vertex_006476ae:
        //006476ae bab9040000
        mov edx, 04b9h
        vertex_006476b3:
        //006476b3 e8a4ce1400
        call vertexDiagnosticContext
        vertex_006476b8:
        //006476b8 8b0d0c569b00
        push eax
        mov eax,dword ptr [vertexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        vertex_006476be:
        //006476be 8b01
        mov eax, dword ptr [ecx]
        vertex_006476c0:
        //006476c0 ff5010
        call dword ptr [eax + 010h]
        vertex_006476c3:
        //006476c3 50
        push eax
        vertex_006476c4:
        //006476c4 68b8e09b00
        push offset vertexText009be0b8
        vertex_006476c9:
        //006476c9 e8cecb1400
        call vertexDiagnosticFatal
        vertex_006476ce:
        //006476ce 83c408
        add esp, 8
        vertex_006476d1:
        //006476d1 8b4f10
        mov ecx, dword ptr [edi + 010h]
        vertex_006476d4:
        //006476d4 e93dfeffff
        jmp vertex_00647516
        vertex_006476d9:
        //006476d9 b944289f00
        mov ecx, offset vertexText009f2844
        vertex_006476de:
        //006476de baae040000
        mov edx, 04aeh
        vertex_006476e3:
        //006476e3 e874ce1400
        call vertexDiagnosticContext
        vertex_006476e8:
        //006476e8 682c2b9f00
        push offset vertexText009f2b2c
        vertex_006476ed:
        //006476ed e8aacb1400
        call vertexDiagnosticFatal
        vertex_006476f2:
        //006476f2 59
        pop ecx
        vertex_006476f3:
        //006476f3 83c414
        add esp, 014h
        vertex_006476f6:
        //006476f6 5b
        pop ebx
        vertex_006476f7:
        //006476f7 5d
        pop ebp
        vertex_006476f8:
        //006476f8 5e
        pop esi
        vertex_006476f9:
        //006476f9 5f
        pop edi
        vertex_006476fa:
        //006476fa c20800
        ret 8
        vertex_006476fd:
        //006476fd b944289f00
        mov ecx, offset vertexText009f2844
        vertex_00647702:
        //00647702 ba93040000
        mov edx, 0493h
        vertex_00647707:
        //00647707 e850ce1400
        call vertexDiagnosticContext
        vertex_0064770c:
        //0064770c 8b0d0c569b00
        push eax
        mov eax,dword ptr [vertexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        vertex_00647712:
        //00647712 8b01
        mov eax, dword ptr [ecx]
        vertex_00647714:
        //00647714 ff5010
        call dword ptr [eax + 010h]
        vertex_00647717:
        //00647717 50
        push eax
        vertex_00647718:
        //00647718 68b8e09b00
        push offset vertexText009be0b8
        vertex_0064771d:
        //0064771d e87acb1400
        call vertexDiagnosticFatal
        vertex_00647722:
        //00647722 83c408
        add esp, 8
        vertex_00647725:
        //00647725 e912fcffff
        jmp vertex_0064733c
        vertex_0064772a:
        //0064772a b944289f00
        mov ecx, offset vertexText009f2844
        vertex_0064772f:
        //0064772f ba8f040000
        mov edx, 048fh
        vertex_00647734:
        //00647734 e823ce1400
        call vertexDiagnosticContext
        vertex_00647739:
        //00647739 8b0d0c569b00
        push eax
        mov eax,dword ptr [vertexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        vertex_0064773f:
        //0064773f 8b01
        mov eax, dword ptr [ecx]
        vertex_00647741:
        //00647741 ff5010
        call dword ptr [eax + 010h]
        vertex_00647744:
        //00647744 50
        push eax
        vertex_00647745:
        //00647745 68b8e09b00
        push offset vertexText009be0b8
        vertex_0064774a:
        //0064774a e84dcb1400
        call vertexDiagnosticFatal
        vertex_0064774f:
        //0064774f 83c408
        add esp, 8
        vertex_00647752:
        //00647752 e999fbffff
        jmp vertex_006472f0
        vertex_00647757:
        //00647757 b944289f00
        mov ecx, offset vertexText009f2844
        vertex_0064775c:
        //0064775c ba8b040000
        mov edx, 048bh
        vertex_00647761:
        //00647761 e8f6cd1400
        call vertexDiagnosticContext
        vertex_00647766:
        //00647766 8b0d0c569b00
        push eax
        mov eax,dword ptr [vertexDriverCell]
        mov ecx, dword ptr [eax + 00h]
        pop eax
        vertex_0064776c:
        //0064776c 8b01
        mov eax, dword ptr [ecx]
        vertex_0064776e:
        //0064776e ff5010
        call dword ptr [eax + 010h]
        vertex_00647771:
        //00647771 50
        push eax
        vertex_00647772:
        //00647772 68b8e09b00
        push offset vertexText009be0b8
        vertex_00647777:
        //00647777 e820cb1400
        call vertexDiagnosticFatal
        vertex_0064777c:
        //0064777c 83c408
        add esp, 8
        vertex_0064777f:
        //0064777f e938fbffff
        jmp vertex_006472bc
    }
}
__declspec(naked) void __cdecl vertexNative006479b0() {
    __asm {
        vertex_006479b0:
        //006479b0 56
        push esi
        vertex_006479b1:
        //006479b1 8bf1
        mov esi, ecx
        vertex_006479b3:
        //006479b3 8bce
        mov ecx, esi
        vertex_006479b5:
        //006479b5 e81a050400
        call vertexConstructReference
        vertex_006479ba:
        //006479ba c706f4279f00
        push eax
        mov eax,dword ptr [vertexSourceMethodsCell]
        mov dword ptr [esi], eax
        pop eax
        vertex_006479c0:
        //006479c0 a1286a9b00
        push edx
        mov edx,dword ptr [vertexDefaultAllocatorCell]
        mov eax, dword ptr [edx + 00h]
        pop edx
        vertex_006479c5:
        //006479c5 33d2
        xor edx, edx
        vertex_006479c7:
        //006479c7 895614
        mov dword ptr [esi + 014h], edx
        vertex_006479ca:
        //006479ca 895610
        mov dword ptr [esi + 010h], edx
        vertex_006479cd:
        //006479cd 89560c
        mov dword ptr [esi + 0ch], edx
        vertex_006479d0:
        //006479d0 894618
        mov dword ptr [esi + 018h], eax
        vertex_006479d3:
        //006479d3 a1286a9b00
        push edx
        mov edx,dword ptr [vertexDefaultAllocatorCell]
        mov eax, dword ptr [edx + 00h]
        pop edx
        vertex_006479d8:
        //006479d8 895624
        mov dword ptr [esi + 024h], edx
        vertex_006479db:
        //006479db 895620
        mov dword ptr [esi + 020h], edx
        vertex_006479de:
        //006479de 89561c
        mov dword ptr [esi + 01ch], edx
        vertex_006479e1:
        //006479e1 894628
        mov dword ptr [esi + 028h], eax
        vertex_006479e4:
        //006479e4 a1286a9b00
        push edx
        mov edx,dword ptr [vertexDefaultAllocatorCell]
        mov eax, dword ptr [edx + 00h]
        pop edx
        vertex_006479e9:
        //006479e9 895634
        mov dword ptr [esi + 034h], edx
        vertex_006479ec:
        //006479ec 895630
        mov dword ptr [esi + 030h], edx
        vertex_006479ef:
        //006479ef 89562c
        mov dword ptr [esi + 02ch], edx
        vertex_006479f2:
        //006479f2 894638
        mov dword ptr [esi + 038h], eax
        vertex_006479f5:
        //006479f5 89563c
        mov dword ptr [esi + 03ch], edx
        vertex_006479f8:
        //006479f8 a1286a9b00
        push edx
        mov edx,dword ptr [vertexDefaultAllocatorCell]
        mov eax, dword ptr [edx + 00h]
        pop edx
        vertex_006479fd:
        //006479fd 895640
        mov dword ptr [esi + 040h], edx
        vertex_00647a00:
        //00647a00 895644
        mov dword ptr [esi + 044h], edx
        vertex_00647a03:
        //00647a03 895650
        mov dword ptr [esi + 050h], edx
        vertex_00647a06:
        //00647a06 89564c
        mov dword ptr [esi + 04ch], edx
        vertex_00647a09:
        //00647a09 895648
        mov dword ptr [esi + 048h], edx
        vertex_00647a0c:
        //00647a0c 894654
        mov dword ptr [esi + 054h], eax
        vertex_00647a0f:
        //00647a0f 895658
        mov dword ptr [esi + 058h], edx
        vertex_00647a12:
        //00647a12 8bc6
        mov eax, esi
        vertex_00647a14:
        //00647a14 5e
        pop esi
        vertex_00647a15:
        //00647a15 c3
        ret
    }
}
__declspec(naked) void __cdecl vertexNative00647a18() {
    __asm {
        vertex_00647a18:
        //00647a18 55
        push ebp
        vertex_00647a19:
        //00647a19 8bec
        mov ebp, esp
        vertex_00647a1b:
        //00647a1b 6aff
        push -1
        vertex_00647a1d:
        //00647a1d 68ecf78c00
        push offset lrcVertexDataHandler00647a18
        vertex_00647a22:
        //00647a22 64a100000000
        mov eax, dword ptr fs:[0]
        vertex_00647a28:
        //00647a28 50
        push eax
        vertex_00647a29:
        //00647a29 64892500000000
        mov dword ptr fs:[0], esp
        vertex_00647a30:
        //00647a30 83ec20
        sub esp, 020h
        vertex_00647a33:
        //00647a33 8965f0
        mov dword ptr [ebp - 010h], esp
        vertex_00647a36:
        //00647a36 897dd8
        mov dword ptr [ebp - 028h], edi
        vertex_00647a39:
        //00647a39 8975dc
        mov dword ptr [ebp - 024h], esi
        vertex_00647a3c:
        //00647a3c 895de0
        mov dword ptr [ebp - 020h], ebx
        vertex_00647a3f:
        //00647a3f 8b4508
        mov eax, dword ptr [ebp + 8]
        vertex_00647a42:
        //00647a42 894dd4
        mov dword ptr [ebp - 02ch], ecx
        vertex_00647a45:
        //00647a45 8b550c
        mov edx, dword ptr [ebp + 0ch]
        vertex_00647a48:
        //00647a48 8945e4
        mov dword ptr [ebp - 01ch], eax
        vertex_00647a4b:
        //00647a4b 8955ec
        mov dword ptr [ebp - 014h], edx
        vertex_00647a4e:
        //00647a4e e881040400
        call vertexConstructReference
        vertex_00647a53:
        //00647a53 c745fc00000000
        mov dword ptr [ebp - 4], 0
        vertex_00647a5a:
        //00647a5a 8b4dd4
        mov ecx, dword ptr [ebp - 02ch]
        vertex_00647a5d:
        //00647a5d 33c0
        xor eax, eax
        vertex_00647a5f:
        //00647a5f c701f4279f00
        push eax
        mov eax,dword ptr [vertexSourceMethodsCell]
        mov dword ptr [ecx], eax
        pop eax
        vertex_00647a65:
        //00647a65 8b15286a9b00
        push eax
        mov eax,dword ptr [vertexDefaultAllocatorCell]
        mov edx, dword ptr [eax + 00h]
        pop eax
        vertex_00647a6b:
        //00647a6b 894114
        mov dword ptr [ecx + 014h], eax
        vertex_00647a6e:
        //00647a6e 894110
        mov dword ptr [ecx + 010h], eax
        vertex_00647a71:
        //00647a71 89410c
        mov dword ptr [ecx + 0ch], eax
        vertex_00647a74:
        //00647a74 895118
        mov dword ptr [ecx + 018h], edx
        vertex_00647a77:
        //00647a77 c745fc01000000
        mov dword ptr [ebp - 4], 1
        vertex_00647a7e:
        //00647a7e 8b4dd4
        mov ecx, dword ptr [ebp - 02ch]
        vertex_00647a81:
        //00647a81 8b15286a9b00
        push eax
        mov eax,dword ptr [vertexDefaultAllocatorCell]
        mov edx, dword ptr [eax + 00h]
        pop eax
        vertex_00647a87:
        //00647a87 33c0
        xor eax, eax
        vertex_00647a89:
        //00647a89 894124
        mov dword ptr [ecx + 024h], eax
        vertex_00647a8c:
        //00647a8c 894120
        mov dword ptr [ecx + 020h], eax
        vertex_00647a8f:
        //00647a8f 89411c
        mov dword ptr [ecx + 01ch], eax
        vertex_00647a92:
        //00647a92 895128
        mov dword ptr [ecx + 028h], edx
        vertex_00647a95:
        //00647a95 c745fc02000000
        mov dword ptr [ebp - 4], 2
        vertex_00647a9c:
        //00647a9c 8b4dd4
        mov ecx, dword ptr [ebp - 02ch]
        vertex_00647a9f:
        //00647a9f 8b15286a9b00
        push eax
        mov eax,dword ptr [vertexDefaultAllocatorCell]
        mov edx, dword ptr [eax + 00h]
        pop eax
        vertex_00647aa5:
        //00647aa5 33c0
        xor eax, eax
        vertex_00647aa7:
        //00647aa7 894134
        mov dword ptr [ecx + 034h], eax
        vertex_00647aaa:
        //00647aaa 894130
        mov dword ptr [ecx + 030h], eax
        vertex_00647aad:
        //00647aad 89412c
        mov dword ptr [ecx + 02ch], eax
        vertex_00647ab0:
        //00647ab0 895138
        mov dword ptr [ecx + 038h], edx
        vertex_00647ab3:
        //00647ab3 c745fc03000000
        mov dword ptr [ebp - 4], 3
        vertex_00647aba:
        //00647aba 8b4dd4
        mov ecx, dword ptr [ebp - 02ch]
        vertex_00647abd:
        //00647abd 33c0
        xor eax, eax
        vertex_00647abf:
        //00647abf 8b15286a9b00
        push eax
        mov eax,dword ptr [vertexDefaultAllocatorCell]
        mov edx, dword ptr [eax + 00h]
        pop eax
        vertex_00647ac5:
        //00647ac5 89413c
        mov dword ptr [ecx + 03ch], eax
        vertex_00647ac8:
        //00647ac8 894140
        mov dword ptr [ecx + 040h], eax
        vertex_00647acb:
        //00647acb 894144
        mov dword ptr [ecx + 044h], eax
        vertex_00647ace:
        //00647ace 894150
        mov dword ptr [ecx + 050h], eax
        vertex_00647ad1:
        //00647ad1 89414c
        mov dword ptr [ecx + 04ch], eax
        vertex_00647ad4:
        //00647ad4 894148
        mov dword ptr [ecx + 048h], eax
        vertex_00647ad7:
        //00647ad7 895154
        mov dword ptr [ecx + 054h], edx
        vertex_00647ada:
        //00647ada c745fc04000000
        mov dword ptr [ebp - 4], 4
        vertex_00647ae1:
        //00647ae1 8b7dd4
        mov edi, dword ptr [ebp - 02ch]
        vertex_00647ae4:
        //00647ae4 8b5f54
        mov ebx, dword ptr [edi + 054h]
        vertex_00647ae7:
        //00647ae7 8b45ec
        mov eax, dword ptr [ebp - 014h]
        vertex_00647aea:
        //00647aea c7475800000000
        mov dword ptr [edi + 058h], 0
        vertex_00647af1:
        //00647af1 8d1400
        lea edx, [eax + eax]
        vertex_00647af4:
        //00647af4 03d2
        add edx, edx
        vertex_00647af6:
        //00647af6 8d3412
        lea esi, [edx + edx]
        vertex_00647af9:
        //00647af9 03f2
        add esi, edx
        vertex_00647afb:
        //00647afb 8b03
        mov eax, dword ptr [ebx]
        vertex_00647afd:
        //00647afd 8975e8
        mov dword ptr [ebp - 018h], esi
        vertex_00647b00:
        //00647b00 8bcb
        mov ecx, ebx
        vertex_00647b02:
        //00647b02 56
        push esi
        vertex_00647b03:
        //00647b03 ff5010
        call dword ptr [eax + 010h]
        vertex_00647b06:
        //00647b06 8bf0
        mov esi, eax
        vertex_00647b08:
        //00647b08 8b13
        mov edx, dword ptr [ebx]
        vertex_00647b0a:
        //00647b0a 8bcb
        mov ecx, ebx
        vertex_00647b0c:
        //00647b0c 56
        push esi
        vertex_00647b0d:
        //00647b0d ff5208
        call dword ptr [edx + 8]
        vertex_00647b10:
        //00647b10 8bd8
        mov ebx, eax
        vertex_00647b12:
        //00647b12 85f6
        test esi, esi
        vertex_00647b14:
        //00647b14 7437
        je vertex_00647b4d
        vertex_00647b16:
        //00647b16 8b4750
        mov eax, dword ptr [edi + 050h]
        vertex_00647b19:
        //00647b19 85c0
        test eax, eax
        vertex_00647b1b:
        //00647b1b 7409
        je vertex_00647b26
        vertex_00647b1d:
        //00647b1d 8b4f54
        mov ecx, dword ptr [edi + 054h]
        vertex_00647b20:
        //00647b20 8b11
        mov edx, dword ptr [ecx]
        vertex_00647b22:
        //00647b22 50
        push eax
        vertex_00647b23:
        //00647b23 ff5224
        call dword ptr [edx + 024h]
        vertex_00647b26:
        //00647b26 897750
        mov dword ptr [edi + 050h], esi
        vertex_00647b29:
        //00647b29 8b4dec
        mov ecx, dword ptr [ebp - 014h]
        vertex_00647b2c:
        //00647b2c b8abaaaaaa
        mov eax, 0aaaaaaabh
        vertex_00647b31:
        //00647b31 f7e3
        mul ebx
        vertex_00647b33:
        //00647b33 c1ea03
        shr edx, 3
        vertex_00647b36:
        //00647b36 894f4c
        mov dword ptr [edi + 04ch], ecx
        vertex_00647b39:
        //00647b39 8b5de8
        mov ebx, dword ptr [ebp - 018h]
        vertex_00647b3c:
        //00647b3c 895748
        mov dword ptr [edi + 048h], edx
        vertex_00647b3f:
        //00647b3f 8b7de4
        mov edi, dword ptr [ebp - 01ch]
        vertex_00647b42:
        //00647b42 53
        push ebx
        vertex_00647b43:
        //00647b43 57
        push edi
        vertex_00647b44:
        //00647b44 56
        push esi
        vertex_00647b45:
        //00647b45 e816631700
        call vertexMoveMemory
        vertex_00647b4a:
        //00647b4a 83c40c
        add esp, 0ch
        vertex_00647b4d:
        //00647b4d 33db
        xor ebx, ebx
        vertex_00647b4f:
        //00647b4f 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        vertex_00647b52:
        //00647b52 8d4a48
        lea ecx, [edx + 048h]
        vertex_00647b55:
        //00647b55 83790400
        cmp dword ptr [ecx + 4], 0
        vertex_00647b59:
        //00647b59 7e24
        jle vertex_00647b7f
        vertex_00647b5b:
        //00647b5b 8d041b
        lea eax, [ebx + ebx]
        vertex_00647b5e:
        //00647b5e 03c0
        add eax, eax
        vertex_00647b60:
        //00647b60 8d1400
        lea edx, [eax + eax]
        vertex_00647b63:
        //00647b63 03d0
        add edx, eax
        vertex_00647b65:
        //00647b65 8b7108
        mov esi, dword ptr [ecx + 8]
        vertex_00647b68:
        //00647b68 8b0c32
        mov ecx, dword ptr [edx + esi]
        vertex_00647b6b:
        //00647b6b e860d10100
        call vertexChannelSize
        vertex_00647b70:
        //00647b70 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        vertex_00647b73:
        //00647b73 43
        inc ebx
        vertex_00647b74:
        //00647b74 8d4a48
        lea ecx, [edx + 048h]
        vertex_00647b77:
        //00647b77 014258
        add dword ptr [edx + 058h], eax
        vertex_00647b7a:
        //00647b7a 3b5904
        cmp ebx, dword ptr [ecx + 4]
        vertex_00647b7d:
        //00647b7d 7cdc
        jl vertex_00647b5b
        vertex_00647b7f:
        //00647b7f 8bc2
        mov eax, edx
        vertex_00647b81:
        //00647b81 8b7dd8
        mov edi, dword ptr [ebp - 028h]
        vertex_00647b84:
        //00647b84 8b75dc
        mov esi, dword ptr [ebp - 024h]
        vertex_00647b87:
        //00647b87 8b5de0
        mov ebx, dword ptr [ebp - 020h]
        vertex_00647b8a:
        //00647b8a 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        vertex_00647b8d:
        //00647b8d 64890d00000000
        mov dword ptr fs:[0], ecx
        vertex_00647b94:
        //00647b94 8be5
        mov esp, ebp
        vertex_00647b96:
        //00647b96 5d
        pop ebp
        vertex_00647b97:
        //00647b97 c20800
        ret 8
    }
}
__declspec(naked) void __cdecl vertexNative00647b9c() {
    __asm {
        vertex_00647b9c:
        //00647b9c 57
        push edi
        vertex_00647b9d:
        //00647b9d 56
        push esi
        vertex_00647b9e:
        //00647b9e 55
        push ebp
        vertex_00647b9f:
        //00647b9f 53
        push ebx
        vertex_00647ba0:
        //00647ba0 56
        push esi
        vertex_00647ba1:
        //00647ba1 8be9
        mov ebp, ecx
        vertex_00647ba3:
        //00647ba3 8b5c2418
        mov ebx, dword ptr [esp + 018h]
        vertex_00647ba7:
        //00647ba7 8b03
        mov eax, dword ptr [ebx]
        vertex_00647ba9:
        //00647ba9 8bcb
        mov ecx, ebx
        vertex_00647bab:
        //00647bab 6a04
        push 4
        vertex_00647bad:
        //00647bad 68e8a39b00
        push eax
        mov eax,dword ptr [vertexSerializedCountCell]
        lea eax,[eax + 00h]
        xchg eax,dword ptr [esp]
        vertex_00647bb2:
        //00647bb2 ff5004
        call dword ptr [eax + 4]
        vertex_00647bb5:
        //00647bb5 8b3de8a39b00
        push eax
        mov eax,dword ptr [vertexSerializedCountCell]
        mov edi, dword ptr [eax + 00h]
        pop eax
        vertex_00647bbb:
        //00647bbb 3b7d0c
        cmp edi, dword ptr [ebp + 0ch]
        vertex_00647bbe:
        //00647bbe 7f05
        jg vertex_00647bc5
        vertex_00647bc0:
        //00647bc0 897d10
        mov dword ptr [ebp + 010h], edi
        vertex_00647bc3:
        //00647bc3 eb2a
        jmp vertex_00647bef
        vertex_00647bc5:
        //00647bc5 8b4d18
        mov ecx, dword ptr [ebp + 018h]
        vertex_00647bc8:
        //00647bc8 8b01
        mov eax, dword ptr [ecx]
        vertex_00647bca:
        //00647bca 890c24
        mov dword ptr [esp], ecx
        vertex_00647bcd:
        //00647bcd 57
        push edi
        vertex_00647bce:
        //00647bce ff7514
        push dword ptr [ebp + 014h]
        vertex_00647bd1:
        //00647bd1 ff5020
        call dword ptr [eax + 020h]
        vertex_00647bd4:
        //00647bd4 8bf0
        mov esi, eax
        vertex_00647bd6:
        //00647bd6 8b0c24
        mov ecx, dword ptr [esp]
        vertex_00647bd9:
        //00647bd9 8b11
        mov edx, dword ptr [ecx]
        vertex_00647bdb:
        //00647bdb 56
        push esi
        vertex_00647bdc:
        //00647bdc ff5208
        call dword ptr [edx + 8]
        vertex_00647bdf:
        //00647bdf 85f6
        test esi, esi
        vertex_00647be1:
        //00647be1 740c
        je vertex_00647bef
        vertex_00647be3:
        //00647be3 897d10
        mov dword ptr [ebp + 010h], edi
        vertex_00647be6:
        //00647be6 c1e800
        shr eax, 0
        vertex_00647be9:
        //00647be9 89450c
        mov dword ptr [ebp + 0ch], eax
        vertex_00647bec:
        //00647bec 897514
        mov dword ptr [ebp + 014h], esi
        vertex_00647bef:
        //00647bef 85ff
        test edi, edi
        vertex_00647bf1:
        //00647bf1 740b
        je vertex_00647bfe
        vertex_00647bf3:
        //00647bf3 8b03
        mov eax, dword ptr [ebx]
        vertex_00647bf5:
        //00647bf5 8bcb
        mov ecx, ebx
        vertex_00647bf7:
        //00647bf7 57
        push edi
        vertex_00647bf8:
        //00647bf8 ff7514
        push dword ptr [ebp + 014h]
        vertex_00647bfb:
        //00647bfb ff5004
        call dword ptr [eax + 4]
        vertex_00647bfe:
        //00647bfe 8b03
        mov eax, dword ptr [ebx]
        vertex_00647c00:
        //00647c00 8bcb
        mov ecx, ebx
        vertex_00647c02:
        //00647c02 6a04
        push 4
        vertex_00647c04:
        //00647c04 68e8a39b00
        push eax
        mov eax,dword ptr [vertexSerializedCountCell]
        lea eax,[eax + 00h]
        xchg eax,dword ptr [esp]
        vertex_00647c09:
        //00647c09 ff5004
        call dword ptr [eax + 4]
        vertex_00647c0c:
        //00647c0c 8b3de8a39b00
        push eax
        mov eax,dword ptr [vertexSerializedCountCell]
        mov edi, dword ptr [eax + 00h]
        pop eax
        vertex_00647c12:
        //00647c12 3b7d1c
        cmp edi, dword ptr [ebp + 01ch]
        vertex_00647c15:
        //00647c15 7f05
        jg vertex_00647c1c
        vertex_00647c17:
        //00647c17 897d20
        mov dword ptr [ebp + 020h], edi
        vertex_00647c1a:
        //00647c1a eb2c
        jmp vertex_00647c48
        vertex_00647c1c:
        //00647c1c 8b4d28
        mov ecx, dword ptr [ebp + 028h]
        vertex_00647c1f:
        //00647c1f 8d043f
        lea eax, [edi + edi]
        vertex_00647c22:
        //00647c22 8b11
        mov edx, dword ptr [ecx]
        vertex_00647c24:
        //00647c24 890c24
        mov dword ptr [esp], ecx
        vertex_00647c27:
        //00647c27 50
        push eax
        vertex_00647c28:
        //00647c28 ff7524
        push dword ptr [ebp + 024h]
        vertex_00647c2b:
        //00647c2b ff5220
        call dword ptr [edx + 020h]
        vertex_00647c2e:
        //00647c2e 8bf0
        mov esi, eax
        vertex_00647c30:
        //00647c30 8b0c24
        mov ecx, dword ptr [esp]
        vertex_00647c33:
        //00647c33 8b11
        mov edx, dword ptr [ecx]
        vertex_00647c35:
        //00647c35 56
        push esi
        vertex_00647c36:
        //00647c36 ff5208
        call dword ptr [edx + 8]
        vertex_00647c39:
        //00647c39 85f6
        test esi, esi
        vertex_00647c3b:
        //00647c3b 740b
        je vertex_00647c48
        vertex_00647c3d:
        //00647c3d 897d20
        mov dword ptr [ebp + 020h], edi
        vertex_00647c40:
        //00647c40 d1e8
        shr eax, 1
        vertex_00647c42:
        //00647c42 89451c
        mov dword ptr [ebp + 01ch], eax
        vertex_00647c45:
        //00647c45 897524
        mov dword ptr [ebp + 024h], esi
        vertex_00647c48:
        //00647c48 85ff
        test edi, edi
        vertex_00647c4a:
        //00647c4a 740d
        je vertex_00647c59
        vertex_00647c4c:
        //00647c4c 8b03
        mov eax, dword ptr [ebx]
        vertex_00647c4e:
        //00647c4e 03ff
        add edi, edi
        vertex_00647c50:
        //00647c50 8bcb
        mov ecx, ebx
        vertex_00647c52:
        //00647c52 57
        push edi
        vertex_00647c53:
        //00647c53 ff7524
        push dword ptr [ebp + 024h]
        vertex_00647c56:
        //00647c56 ff5004
        call dword ptr [eax + 4]
        vertex_00647c59:
        //00647c59 8b13
        mov edx, dword ptr [ebx]
        vertex_00647c5b:
        //00647c5b 8d453c
        lea eax, [ebp + 03ch]
        vertex_00647c5e:
        //00647c5e 8bcb
        mov ecx, ebx
        vertex_00647c60:
        //00647c60 6a04
        push 4
        vertex_00647c62:
        //00647c62 50
        push eax
        vertex_00647c63:
        //00647c63 ff5204
        call dword ptr [edx + 4]
        vertex_00647c66:
        //00647c66 8b13
        mov edx, dword ptr [ebx]
        vertex_00647c68:
        //00647c68 8d4540
        lea eax, [ebp + 040h]
        vertex_00647c6b:
        //00647c6b 8bcb
        mov ecx, ebx
        vertex_00647c6d:
        //00647c6d 6a04
        push 4
        vertex_00647c6f:
        //00647c6f 50
        push eax
        vertex_00647c70:
        //00647c70 ff5204
        call dword ptr [edx + 4]
        vertex_00647c73:
        //00647c73 8b13
        mov edx, dword ptr [ebx]
        vertex_00647c75:
        //00647c75 8d4558
        lea eax, [ebp + 058h]
        vertex_00647c78:
        //00647c78 8bcb
        mov ecx, ebx
        vertex_00647c7a:
        //00647c7a 6a04
        push 4
        vertex_00647c7c:
        //00647c7c 50
        push eax
        vertex_00647c7d:
        //00647c7d ff5204
        call dword ptr [edx + 4]
        vertex_00647c80:
        //00647c80 8b13
        mov edx, dword ptr [ebx]
        vertex_00647c82:
        //00647c82 8d4544
        lea eax, [ebp + 044h]
        vertex_00647c85:
        //00647c85 8bcb
        mov ecx, ebx
        vertex_00647c87:
        //00647c87 6a04
        push 4
        vertex_00647c89:
        //00647c89 50
        push eax
        vertex_00647c8a:
        //00647c8a ff5204
        call dword ptr [edx + 4]
        vertex_00647c8d:
        //00647c8d 8b03
        mov eax, dword ptr [ebx]
        vertex_00647c8f:
        //00647c8f 8bcb
        mov ecx, ebx
        vertex_00647c91:
        //00647c91 6a04
        push 4
        vertex_00647c93:
        //00647c93 68e8a39b00
        push eax
        mov eax,dword ptr [vertexSerializedCountCell]
        lea eax,[eax + 00h]
        xchg eax,dword ptr [esp]
        vertex_00647c98:
        //00647c98 ff5004
        call dword ptr [eax + 4]
        vertex_00647c9b:
        //00647c9b 8b3de8a39b00
        push eax
        mov eax,dword ptr [vertexSerializedCountCell]
        mov edi, dword ptr [eax + 00h]
        pop eax
        vertex_00647ca1:
        //00647ca1 3b7d48
        cmp edi, dword ptr [ebp + 048h]
        vertex_00647ca4:
        //00647ca4 7f05
        jg vertex_00647cab
        vertex_00647ca6:
        //00647ca6 897d4c
        mov dword ptr [ebp + 04ch], edi
        vertex_00647ca9:
        //00647ca9 eb3d
        jmp vertex_00647ce8
        vertex_00647cab:
        //00647cab 8b4d54
        mov ecx, dword ptr [ebp + 054h]
        vertex_00647cae:
        //00647cae 8d043f
        lea eax, [edi + edi]
        vertex_00647cb1:
        //00647cb1 03c0
        add eax, eax
        vertex_00647cb3:
        //00647cb3 890c24
        mov dword ptr [esp], ecx
        vertex_00647cb6:
        //00647cb6 8d1400
        lea edx, [eax + eax]
        vertex_00647cb9:
        //00647cb9 03d0
        add edx, eax
        vertex_00647cbb:
        //00647cbb 8b31
        mov esi, dword ptr [ecx]
        vertex_00647cbd:
        //00647cbd 52
        push edx
        vertex_00647cbe:
        //00647cbe ff7550
        push dword ptr [ebp + 050h]
        vertex_00647cc1:
        //00647cc1 ff5620
        call dword ptr [esi + 020h]
        vertex_00647cc4:
        //00647cc4 8bf0
        mov esi, eax
        vertex_00647cc6:
        //00647cc6 8b0c24
        mov ecx, dword ptr [esp]
        vertex_00647cc9:
        //00647cc9 8b11
        mov edx, dword ptr [ecx]
        vertex_00647ccb:
        //00647ccb 56
        push esi
        vertex_00647ccc:
        //00647ccc ff5208
        call dword ptr [edx + 8]
        vertex_00647ccf:
        //00647ccf 8bd0
        mov edx, eax
        vertex_00647cd1:
        //00647cd1 85f6
        test esi, esi
        vertex_00647cd3:
        //00647cd3 7413
        je vertex_00647ce8
        vertex_00647cd5:
        //00647cd5 897d4c
        mov dword ptr [ebp + 04ch], edi
        vertex_00647cd8:
        //00647cd8 b8abaaaaaa
        mov eax, 0aaaaaaabh
        vertex_00647cdd:
        //00647cdd f7e2
        mul edx
        vertex_00647cdf:
        //00647cdf c1ea03
        shr edx, 3
        vertex_00647ce2:
        //00647ce2 895548
        mov dword ptr [ebp + 048h], edx
        vertex_00647ce5:
        //00647ce5 897550
        mov dword ptr [ebp + 050h], esi
        vertex_00647ce8:
        //00647ce8 85ff
        test edi, edi
        vertex_00647cea:
        //00647cea 7414
        je vertex_00647d00
        vertex_00647cec:
        //00647cec 8b13
        mov edx, dword ptr [ebx]
        vertex_00647cee:
        //00647cee 03ff
        add edi, edi
        vertex_00647cf0:
        //00647cf0 03ff
        add edi, edi
        vertex_00647cf2:
        //00647cf2 8d043f
        lea eax, [edi + edi]
        vertex_00647cf5:
        //00647cf5 03c7
        add eax, edi
        vertex_00647cf7:
        //00647cf7 8bcb
        mov ecx, ebx
        vertex_00647cf9:
        //00647cf9 50
        push eax
        vertex_00647cfa:
        //00647cfa ff7550
        push dword ptr [ebp + 050h]
        vertex_00647cfd:
        //00647cfd ff5204
        call dword ptr [edx + 4]
        vertex_00647d00:
        //00647d00 837d2000
        cmp dword ptr [ebp + 020h], 0
        vertex_00647d04:
        //00647d04 756a
        jne vertex_00647d70
        vertex_00647d06:
        //00647d06 8b453c
        mov eax, dword ptr [ebp + 03ch]
        vertex_00647d09:
        //00647d09 3dffff0000
        cmp eax, 0ffffh
        vertex_00647d0e:
        //00647d0e 7c60
        jl vertex_00647d70
        vertex_00647d10:
        //00647d10 8b03
        mov eax, dword ptr [ebx]
        vertex_00647d12:
        //00647d12 8bcb
        mov ecx, ebx
        vertex_00647d14:
        //00647d14 6a04
        push 4
        vertex_00647d16:
        //00647d16 68e8a39b00
        push eax
        mov eax,dword ptr [vertexSerializedCountCell]
        lea eax,[eax + 00h]
        xchg eax,dword ptr [esp]
        vertex_00647d1b:
        //00647d1b ff5004
        call dword ptr [eax + 4]
        vertex_00647d1e:
        //00647d1e 8b3de8a39b00
        push eax
        mov eax,dword ptr [vertexSerializedCountCell]
        mov edi, dword ptr [eax + 00h]
        pop eax
        vertex_00647d24:
        //00647d24 3b7d2c
        cmp edi, dword ptr [ebp + 02ch]
        vertex_00647d27:
        //00647d27 7f05
        jg vertex_00647d2e
        vertex_00647d29:
        //00647d29 897d30
        mov dword ptr [ebp + 030h], edi
        vertex_00647d2c:
        //00647d2c eb2f
        jmp vertex_00647d5d
        vertex_00647d2e:
        //00647d2e 8b4d38
        mov ecx, dword ptr [ebp + 038h]
        vertex_00647d31:
        //00647d31 8d043f
        lea eax, [edi + edi]
        vertex_00647d34:
        //00647d34 03c0
        add eax, eax
        vertex_00647d36:
        //00647d36 890c24
        mov dword ptr [esp], ecx
        vertex_00647d39:
        //00647d39 8b11
        mov edx, dword ptr [ecx]
        vertex_00647d3b:
        //00647d3b 50
        push eax
        vertex_00647d3c:
        //00647d3c ff7534
        push dword ptr [ebp + 034h]
        vertex_00647d3f:
        //00647d3f ff5220
        call dword ptr [edx + 020h]
        vertex_00647d42:
        //00647d42 8bf0
        mov esi, eax
        vertex_00647d44:
        //00647d44 8b0c24
        mov ecx, dword ptr [esp]
        vertex_00647d47:
        //00647d47 8b11
        mov edx, dword ptr [ecx]
        vertex_00647d49:
        //00647d49 56
        push esi
        vertex_00647d4a:
        //00647d4a ff5208
        call dword ptr [edx + 8]
        vertex_00647d4d:
        //00647d4d 85f6
        test esi, esi
        vertex_00647d4f:
        //00647d4f 740c
        je vertex_00647d5d
        vertex_00647d51:
        //00647d51 897d30
        mov dword ptr [ebp + 030h], edi
        vertex_00647d54:
        //00647d54 c1e802
        shr eax, 2
        vertex_00647d57:
        //00647d57 89452c
        mov dword ptr [ebp + 02ch], eax
        vertex_00647d5a:
        //00647d5a 897534
        mov dword ptr [ebp + 034h], esi
        vertex_00647d5d:
        //00647d5d 85ff
        test edi, edi
        vertex_00647d5f:
        //00647d5f 740f
        je vertex_00647d70
        vertex_00647d61:
        //00647d61 8b03
        mov eax, dword ptr [ebx]
        vertex_00647d63:
        //00647d63 03ff
        add edi, edi
        vertex_00647d65:
        //00647d65 03ff
        add edi, edi
        vertex_00647d67:
        //00647d67 57
        push edi
        vertex_00647d68:
        //00647d68 8bcb
        mov ecx, ebx
        vertex_00647d6a:
        //00647d6a ff7534
        push dword ptr [ebp + 034h]
        vertex_00647d6d:
        //00647d6d ff5004
        call dword ptr [eax + 4]
        vertex_00647d70:
        //00647d70 59
        pop ecx
        vertex_00647d71:
        //00647d71 5b
        pop ebx
        vertex_00647d72:
        //00647d72 5d
        pop ebp
        vertex_00647d73:
        //00647d73 5e
        pop esi
        vertex_00647d74:
        //00647d74 5f
        pop edi
        vertex_00647d75:
        //00647d75 c20400
        ret 4
    }
}
__declspec(naked) void __cdecl vertexNative00647054() {
    __asm {
        vertex_00647054:
        //00647054 53
        push ebx
        vertex_00647055:
        //00647055 8bd9
        mov ebx, ecx
        vertex_00647057:
        //00647057 8bcb
        mov ecx, ebx
        vertex_00647059:
        //00647059 e816000000
        call vertexNative00647074
        vertex_0064705e:
        //0064705e f644240801
        test byte ptr [esp + 8], 1
        vertex_00647063:
        //00647063 7504
        jne vertex_00647069
        vertex_00647065:
        //00647065 5b
        pop ebx
        vertex_00647066:
        //00647066 c20400
        ret 4
        vertex_00647069:
        //00647069 8bcb
        mov ecx, ebx
        vertex_0064706b:
        //0064706b e8bc081600
        call vertexReleaseMemory
        vertex_00647070:
        //00647070 5b
        pop ebx
        vertex_00647071:
        //00647071 c20400
        ret 4
    }
}
__declspec(naked) void __cdecl vertexNative00647074() {
    __asm {
        vertex_00647074:
        //00647074 55
        push ebp
        vertex_00647075:
        //00647075 8bec
        mov ebp, esp
        vertex_00647077:
        //00647077 6aff
        push -1
        vertex_00647079:
        //00647079 686cf78c00
        push offset lrcVertexDataHandler00647074
        vertex_0064707e:
        //0064707e 64a100000000
        mov eax, dword ptr fs:[0]
        vertex_00647084:
        //00647084 50
        push eax
        vertex_00647085:
        //00647085 64892500000000
        mov dword ptr fs:[0], esp
        vertex_0064708c:
        //0064708c 83ec14
        sub esp, 014h
        vertex_0064708f:
        //0064708f 8965f0
        mov dword ptr [ebp - 010h], esp
        vertex_00647092:
        //00647092 897de4
        mov dword ptr [ebp - 01ch], edi
        vertex_00647095:
        //00647095 8975e8
        mov dword ptr [ebp - 018h], esi
        vertex_00647098:
        //00647098 895dec
        mov dword ptr [ebp - 014h], ebx
        vertex_0064709b:
        //0064709b 894de0
        mov dword ptr [ebp - 020h], ecx
        vertex_0064709e:
        //0064709e c701f4279f00
        push eax
        mov eax,dword ptr [vertexSourceMethodsCell]
        mov dword ptr [ecx], eax
        pop eax
        vertex_006470a4:
        //006470a4 c745fc00000000
        mov dword ptr [ebp - 4], 0
        vertex_006470ab:
        //006470ab c745fc01000000
        mov dword ptr [ebp - 4], 1
        vertex_006470b2:
        //006470b2 c745fc02000000
        mov dword ptr [ebp - 4], 2
        vertex_006470b9:
        //006470b9 c745fc03000000
        mov dword ptr [ebp - 4], 3
        vertex_006470c0:
        //006470c0 c745fc04000000
        mov dword ptr [ebp - 4], 4
        vertex_006470c7:
        //006470c7 c745fc03000000
        mov dword ptr [ebp - 4], 3
        vertex_006470ce:
        //006470ce 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        vertex_006470d1:
        //006470d1 8d4148
        lea eax, [ecx + 048h]
        vertex_006470d4:
        //006470d4 8b5150
        mov edx, dword ptr [ecx + 050h]
        vertex_006470d7:
        //006470d7 85d2
        test edx, edx
        vertex_006470d9:
        //006470d9 740c
        je vertex_006470e7
        vertex_006470db:
        //006470db 8b480c
        mov ecx, dword ptr [eax + 0ch]
        vertex_006470de:
        //006470de 8b01
        mov eax, dword ptr [ecx]
        vertex_006470e0:
        //006470e0 52
        push edx
        vertex_006470e1:
        //006470e1 ff5024
        call dword ptr [eax + 024h]
        vertex_006470e4:
        //006470e4 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        vertex_006470e7:
        //006470e7 c745fc02000000
        mov dword ptr [ebp - 4], 2
        vertex_006470ee:
        //006470ee 8d412c
        lea eax, [ecx + 02ch]
        vertex_006470f1:
        //006470f1 8b5134
        mov edx, dword ptr [ecx + 034h]
        vertex_006470f4:
        //006470f4 85d2
        test edx, edx
        vertex_006470f6:
        //006470f6 740c
        je vertex_00647104
        vertex_006470f8:
        //006470f8 8b480c
        mov ecx, dword ptr [eax + 0ch]
        vertex_006470fb:
        //006470fb 8b01
        mov eax, dword ptr [ecx]
        vertex_006470fd:
        //006470fd 52
        push edx
        vertex_006470fe:
        //006470fe ff5024
        call dword ptr [eax + 024h]
        vertex_00647101:
        //00647101 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        vertex_00647104:
        //00647104 c745fc01000000
        mov dword ptr [ebp - 4], 1
        vertex_0064710b:
        //0064710b 8d411c
        lea eax, [ecx + 01ch]
        vertex_0064710e:
        //0064710e 8b5124
        mov edx, dword ptr [ecx + 024h]
        vertex_00647111:
        //00647111 85d2
        test edx, edx
        vertex_00647113:
        //00647113 740c
        je vertex_00647121
        vertex_00647115:
        //00647115 8b480c
        mov ecx, dword ptr [eax + 0ch]
        vertex_00647118:
        //00647118 8b01
        mov eax, dword ptr [ecx]
        vertex_0064711a:
        //0064711a 52
        push edx
        vertex_0064711b:
        //0064711b ff5024
        call dword ptr [eax + 024h]
        vertex_0064711e:
        //0064711e 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        vertex_00647121:
        //00647121 c745fc00000000
        mov dword ptr [ebp - 4], 0
        vertex_00647128:
        //00647128 8d410c
        lea eax, [ecx + 0ch]
        vertex_0064712b:
        //0064712b 8b5114
        mov edx, dword ptr [ecx + 014h]
        vertex_0064712e:
        //0064712e 85d2
        test edx, edx
        vertex_00647130:
        //00647130 740c
        je vertex_0064713e
        vertex_00647132:
        //00647132 8b480c
        mov ecx, dword ptr [eax + 0ch]
        vertex_00647135:
        //00647135 8b01
        mov eax, dword ptr [ecx]
        vertex_00647137:
        //00647137 52
        push edx
        vertex_00647138:
        //00647138 ff5024
        call dword ptr [eax + 024h]
        vertex_0064713b:
        //0064713b 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        vertex_0064713e:
        //0064713e c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        vertex_00647145:
        //00647145 e8460f0400
        call vertexDestroyReference
        vertex_0064714a:
        //0064714a 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        vertex_0064714d:
        //0064714d 64890d00000000
        mov dword ptr fs:[0], ecx
        vertex_00647154:
        //00647154 8be5
        mov esp, ebp
        vertex_00647156:
        //00647156 5d
        pop ebp
        vertex_00647157:
        //00647157 c3
        ret
    }
}
__declspec(naked) void __cdecl vertexNative00647158() {
    __asm {
        vertex_00647158:
        //00647158 53
        push ebx
        vertex_00647159:
        //00647159 8bd9
        mov ebx, ecx
        vertex_0064715b:
        //0064715b 8bcb
        mov ecx, ebx
        vertex_0064715d:
        //0064715d e816000000
        call vertexNative00647178
        vertex_00647162:
        //00647162 f644240801
        test byte ptr [esp + 8], 1
        vertex_00647167:
        //00647167 7504
        jne vertex_0064716d
        vertex_00647169:
        //00647169 5b
        pop ebx
        vertex_0064716a:
        //0064716a c20400
        ret 4
        vertex_0064716d:
        //0064716d 8bcb
        mov ecx, ebx
        vertex_0064716f:
        //0064716f e8b8071600
        call vertexReleaseMemory
        vertex_00647174:
        //00647174 5b
        pop ebx
        vertex_00647175:
        //00647175 c20400
        ret 4
    }
}
__declspec(naked) void __cdecl vertexNative00647220() {
    __asm {
        vertex_00647220:
        //00647220 b830289f00
        mov eax, offset vertexText009f2830
        vertex_00647225:
        //00647225 c3
        ret
    }
}
__declspec(naked) void __cdecl vertexNative00647228() {
    __asm {
        vertex_00647228:
        //00647228 b800299f00
        mov eax, offset vertexText009f2900
        vertex_0064722d:
        //0064722d c3
        ret
    }
}
