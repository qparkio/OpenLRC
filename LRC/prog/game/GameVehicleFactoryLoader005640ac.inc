//Full native 005640ac; source only from output/garage_wheel_effect_and_loader_helpers.
loader_005640ac:
    PUSH EDI
loader_005640ad:
    PUSH ESI
loader_005640ae:
    PUSH EBP
loader_005640af:
    PUSH EBX
loader_005640b0:
    SUB ESP,0x10
loader_005640b3:
    MOV EBP,ECX
loader_005640b5:
    MOV EBX,dword ptr [ESP + 0x24]
loader_005640b9:
    MOV ESI,dword ptr [ESP + 0x2c]
loader_005640bd:
    MOV EAX,dword ptr [ESP + 0x30]
loader_005640c1:
    MOV EDX,dword ptr [ESP + 0x34]
loader_005640c5:
    MOV dword ptr [ESP],EAX
loader_005640c8:
    MOV dword ptr [ESP + 0x8],EDX
loader_005640cc:
    MOV EAX,dword ptr [ESI + 0x8]
loader_005640cf:
    TEST EAX,EAX
loader_005640d1:
    JZ loader_00564455
loader_005640d7:
    CMP dword ptr [ESI + 0x4],0x0
loader_005640db:
    JLE loader_00564455
loader_005640e1:
    PUSH 0x40
loader_005640e3:
    PUSH EAX
loader_005640e4:
    CALL loaderFindCharacter
loader_005640e9:
    ADD ESP,0x8
loader_005640ec:
    TEST EAX,EAX
loader_005640ee:
    JZ loader_00564446
loader_005640f4:
    MOV ECX,0x1
loader_005640f9:
    XOR EDX,EDX
loader_005640fb:
    INC EAX
loader_005640fc:
    MOV byte ptr [ESP + 0x4],0x0
loader_00564101:
    MOVZX ESI,byte ptr [EAX]
loader_00564104:
    CMP ESI,0x30
loader_00564107:
    JZ loader_0056410e
loader_00564109:
    CMP ESI,0x31
loader_0056410c:
    JNZ loader_00564124
loader_0056410e:
    CMP ESI,0x31
loader_00564111:
    JNZ loader_0056411c
loader_00564113:
    OR EDX,ECX
loader_00564115:
    MOVZX EDX,DL
loader_00564118:
    MOV byte ptr [ESP + 0x4],DL
loader_0056411c:
    ADD ECX,ECX
loader_0056411e:
    INC EAX
loader_0056411f:
    CMP ECX,0x8
loader_00564122:
    JL loader_00564101
loader_00564124:
    TEST EDX,EDX
loader_00564126:
    JNZ loader_00564164
loader_00564128:
    FLD dword ptr [EBX + 0x160]
loader_0056412e:
    FCOMP qword ptr [loaderConstant008fc920]
loader_00564134:
    FNSTSW AX
loader_00564136:
    SAHF
loader_00564137:
    JNZ loader_00564370
loader_0056413d:
    LEA EDI,[EBX + 0x100]
loader_00564143:
    MOV ESI,dword ptr [ESP + 0x28]
loader_00564147:
    MOV ECX,0x98
loader_0056414c:
    MOV EAX,ECX
loader_0056414e:
    SHR ECX,0x2
loader_00564151:
    rep movsd
loader_00564153:
    MOV ECX,EAX
loader_00564155:
    AND ECX,0x3
loader_00564158:
    rep movsb
loader_0056415a:
    ADD ESP,0x10
loader_0056415d:
    POP EBX
loader_0056415e:
    POP EBP
loader_0056415f:
    POP ESI
loader_00564160:
    POP EDI
loader_00564161:
    RET 0x14
loader_00564164:
    LEA EAX,[EBX + 0x88]
loader_0056416a:
    MOV EDI,dword ptr [EBX + 0x8c]
loader_00564170:
    LEA ESI,[EDI + 0x1]
loader_00564173:
    MOV dword ptr [ESP + 0xc],EAX
loader_00564177:
    MOV EDX,dword ptr [EBX + 0x88]
loader_0056417d:
    CMP ESI,EDX
loader_0056417f:
    JG loader_005641c3
loader_00564181:
    MOV EDX,dword ptr [ESP + 0x28]
loader_00564185:
    TEST EDX,EDX
loader_00564187:
    JZ loader_005641b8
loader_00564189:
    LEA ESI,[EDI + EDI*0x4]
loader_0056418c:
    ADD ESI,ESI
loader_0056418e:
    ADD ESI,ESI
loader_00564190:
    SUB ESI,EDI
loader_00564192:
    ADD ESI,ESI
loader_00564194:
    ADD ESI,ESI
loader_00564196:
    ADD ESI,ESI
loader_00564198:
    ADD ESI,dword ptr [EBX + 0x90]
loader_0056419e:
    PUSH 0x98
loader_005641a3:
    MOV EDX,dword ptr [ESP + 0x2c]
loader_005641a7:
    PUSH EDX
loader_005641a8:
    PUSH ESI
loader_005641a9:
    CALL loaderCopyBytes
loader_005641ae:
    ADD ESP,0xc
loader_005641b1:
    MOV ESI,dword ptr [EBX + 0x8c]
loader_005641b7:
    INC ESI
loader_005641b8:
    MOV dword ptr [EBX + 0x8c],ESI
loader_005641be:
    JMP loader_00564270
loader_005641c3:
    JLE loader_005641e0
loader_005641c5:
    ADD ESI,0x7
loader_005641c8:
    MOV EAX,0x80000001
loader_005641cd:
    IMUL ESI
loader_005641cf:
    ADD EDX,ESI
loader_005641d1:
    SAR EDX,0x2
loader_005641d4:
    SAR ESI,0x1f
loader_005641d7:
    SUB EDX,ESI
loader_005641d9:
    ADD EDX,EDX
loader_005641db:
    ADD EDX,EDX
loader_005641dd:
    LEA ESI,[EDX + EDX*0x1]
loader_005641e0:
    MOV EDI,dword ptr [EBX + 0x94]
loader_005641e6:
    LEA EAX,[ESI + ESI*0x4]
loader_005641e9:
    ADD EAX,EAX
loader_005641eb:
    ADD EAX,EAX
loader_005641ed:
    SUB EAX,ESI
loader_005641ef:
    ADD EAX,EAX
loader_005641f1:
    ADD EAX,EAX
loader_005641f3:
    ADD EAX,EAX
loader_005641f5:
    MOV EDX,dword ptr [EDI]
loader_005641f7:
    PUSH EAX
loader_005641f8:
    MOV ECX,EDI
loader_005641fa:
    PUSH dword ptr [EBX + 0x90]
loader_00564200:
    CALL dword ptr [EDX + 0x20]
loader_00564203:
    MOV ESI,EAX
loader_00564205:
    MOV EDX,dword ptr [EDI]
loader_00564207:
    MOV ECX,EDI
loader_00564209:
    PUSH ESI
loader_0056420a:
    CALL dword ptr [EDX + 0x8]
loader_0056420d:
    MOV EDX,EAX
loader_0056420f:
    TEST ESI,ESI
loader_00564211:
    JZ loader_0056440f
loader_00564217:
    SHR EDX,0x3
loader_0056421a:
    MOV EAX,0x1af286bd
loader_0056421f:
    MUL EDX
loader_00564221:
    SHR EDX,0x1
loader_00564223:
    MOV dword ptr [EBX + 0x88],EDX
loader_00564229:
    MOV EAX,dword ptr [EBX + 0x8c]
loader_0056422f:
    MOV EDI,EAX
loader_00564231:
    MOV dword ptr [EBX + 0x90],ESI
loader_00564237:
    MOV EDX,dword ptr [ESP + 0x28]
loader_0056423b:
    TEST EDX,EDX
loader_0056423d:
    JZ loader_00564269
loader_0056423f:
    LEA EDX,[EAX + EAX*0x4]
loader_00564242:
    ADD EDX,EDX
loader_00564244:
    ADD EDX,EDX
loader_00564246:
    SUB EDX,EAX
loader_00564248:
    ADD EDX,EDX
loader_0056424a:
    ADD EDX,EDX
loader_0056424c:
    ADD EDX,EDX
loader_0056424e:
    ADD EDX,ESI
loader_00564250:
    PUSH 0x98
loader_00564255:
    MOV ESI,dword ptr [ESP + 0x2c]
loader_00564259:
    PUSH ESI
loader_0056425a:
    PUSH EDX
loader_0056425b:
    CALL loaderCopyBytes
loader_00564260:
    ADD ESP,0xc
loader_00564263:
    MOV EAX,dword ptr [EBX + 0x8c]
loader_00564269:
    INC EAX
loader_0056426a:
    MOV dword ptr [EBX + 0x8c],EAX
loader_00564270:
    TEST EDI,EDI
loader_00564272:
    JL loader_005643da
loader_00564278:
    LEA EAX,[EBX + 0x98]
loader_0056427e:
    MOV EDX,dword ptr [EBX + 0x98]
loader_00564284:
    MOV dword ptr [ESP + 0xc],EAX
loader_00564288:
    MOV EAX,dword ptr [EBX + 0x9c]
loader_0056428e:
    LEA EDI,[EAX + 0x1]
loader_00564291:
    CMP EDI,EDX
loader_00564293:
    JG loader_005642ca
loader_00564295:
    LEA ESI,[EAX + EAX*0x1]
loader_00564298:
    ADD ESI,ESI
loader_0056429a:
    LEA EDX,[ESI + ESI*0x1]
loader_0056429d:
    ADD EDX,ESI
loader_0056429f:
    ADD EDX,dword ptr [EBX + 0xa0]
loader_005642a5:
    MOV EDI,dword ptr [ESP]
loader_005642a8:
    MOV ESI,dword ptr [ESP + 0x4]
loader_005642ac:
    MOV dword ptr [EDX],EDI
loader_005642ae:
    MOV dword ptr [EDX + 0x4],ESI
loader_005642b1:
    MOV ESI,dword ptr [ESP + 0x8]
loader_005642b5:
    MOV dword ptr [EDX + 0x8],ESI
loader_005642b8:
    MOV EDI,dword ptr [EBX + 0x9c]
loader_005642be:
    INC EDI
loader_005642bf:
    MOV dword ptr [EBX + 0x9c],EDI
loader_005642c5:
    JMP loader_00564361
loader_005642ca:
    JLE loader_005642e7
loader_005642cc:
    ADD EDI,0x7
loader_005642cf:
    MOV EAX,0x80000001
loader_005642d4:
    IMUL EDI
loader_005642d6:
    ADD EDX,EDI
loader_005642d8:
    SAR EDX,0x2
loader_005642db:
    SAR EDI,0x1f
loader_005642de:
    SUB EDX,EDI
loader_005642e0:
    ADD EDX,EDX
loader_005642e2:
    ADD EDX,EDX
loader_005642e4:
    LEA EDI,[EDX + EDX*0x1]
loader_005642e7:
    MOV ESI,dword ptr [EBX + 0xa4]
loader_005642ed:
    ADD EDI,EDI
loader_005642ef:
    ADD EDI,EDI
loader_005642f1:
    LEA EAX,[EDI + EDI*0x1]
loader_005642f4:
    ADD EAX,EDI
loader_005642f6:
    MOV EDX,dword ptr [ESI]
loader_005642f8:
    PUSH EAX
loader_005642f9:
    MOV ECX,ESI
loader_005642fb:
    PUSH dword ptr [EBX + 0xa0]
loader_00564301:
    CALL dword ptr [EDX + 0x20]
loader_00564304:
    MOV EDI,EAX
loader_00564306:
    MOV EDX,dword ptr [ESI]
loader_00564308:
    MOV ECX,ESI
loader_0056430a:
    PUSH EDI
loader_0056430b:
    CALL dword ptr [EDX + 0x8]
loader_0056430e:
    MOV EDX,EAX
loader_00564310:
    TEST EDI,EDI
loader_00564312:
    JZ loader_005643ac
loader_00564318:
    MOV EAX,0xaaaaaaab
loader_0056431d:
    MOV ESI,dword ptr [EBX + 0x9c]
loader_00564323:
    MUL EDX
loader_00564325:
    SHR EDX,0x3
loader_00564328:
    MOV dword ptr [EBX + 0x98],EDX
loader_0056432e:
    MOV EAX,ESI
loader_00564330:
    MOV dword ptr [EBX + 0xa0],EDI
loader_00564336:
    ADD ESI,ESI
loader_00564338:
    ADD ESI,ESI
loader_0056433a:
    LEA EDX,[ESI + ESI*0x1]
loader_0056433d:
    ADD EDX,ESI
loader_0056433f:
    ADD EDX,EDI
loader_00564341:
    MOV ESI,dword ptr [ESP]
loader_00564344:
    MOV dword ptr [EDX],ESI
loader_00564346:
    MOV EDI,dword ptr [ESP + 0x4]
loader_0056434a:
    MOV ESI,dword ptr [ESP + 0x8]
loader_0056434e:
    MOV dword ptr [EDX + 0x4],EDI
loader_00564351:
    MOV dword ptr [EDX + 0x8],ESI
loader_00564354:
    MOV ESI,dword ptr [EBX + 0x9c]
loader_0056435a:
    INC ESI
loader_0056435b:
    MOV dword ptr [EBX + 0x9c],ESI
loader_00564361:
    TEST EAX,EAX
loader_00564363:
    JL loader_0056437a
loader_00564365:
    MOVZX EAX,byte ptr [ESP + 0x4]
loader_0056436a:
    OR dword ptr [EBP + 0x10c],EAX
loader_00564370:
    ADD ESP,0x10
loader_00564373:
    POP EBX
loader_00564374:
    POP EBP
loader_00564375:
    POP ESI
loader_00564376:
    POP EDI
loader_00564377:
    RET 0x14
loader_0056437a:
    MOV ECX,offset loaderText009dc8a0
loader_0056437f:
    MOV EDX,0x1a5
loader_00564384:
    CALL loaderDiagnosticContext
loader_00564389:
    PUSH offset loaderText009dd31c
loader_0056438e:
    PUSH offset loaderText009dd2dc
loader_00564393:
    PUSH 0x1a5
loader_00564398:
    PUSH offset loaderText009dc8a0
loader_0056439d:
    PUSH offset loaderText009bdd44
loader_005643a2:
    CALL loaderDiagnosticFatal
loader_005643a7:
    ADD ESP,0x14
loader_005643aa:
    JMP loader_00564365
loader_005643ac:
    LEA ECX,[EBX + 0xa0]
loader_005643b2:
    LEA ESI,[EBX + 0x9c]
loader_005643b8:
    LEA EAX,[ESP]
loader_005643bb:
    PUSH 0x8
loader_005643bd:
    PUSH EAX
loader_005643be:
    PUSH 0xc
loader_005643c0:
    PUSH 0x1
loader_005643c2:
    PUSH dword ptr [EBX + 0x9c]
loader_005643c8:
    PUSH dword ptr [EBX + 0xa4]
loader_005643ce:
    PUSH ESI
loader_005643cf:
    MOV EDX,dword ptr [ESP + 0x28]
loader_005643d3:
    CALL loaderInsertArray
loader_005643d8:
    JMP loader_00564361
loader_005643da:
    MOV ECX,offset loaderText009dc8a0
loader_005643df:
    MOV EDX,0x1a4
loader_005643e4:
    CALL loaderDiagnosticContext
loader_005643e9:
    PUSH offset loaderText009dd2f8
loader_005643ee:
    PUSH offset loaderText009dd2dc
loader_005643f3:
    PUSH 0x1a4
loader_005643f8:
    PUSH offset loaderText009dc8a0
loader_005643fd:
    PUSH offset loaderText009bdd44
loader_00564402:
    CALL loaderDiagnosticFatal
loader_00564407:
    ADD ESP,0x14
loader_0056440a:
    JMP loader_00564278
loader_0056440f:
    LEA ECX,[EBX + 0x90]
loader_00564415:
    LEA ESI,[EBX + 0x8c]
loader_0056441b:
    PUSH 0x8
loader_0056441d:
    MOV EAX,dword ptr [ESP + 0x2c]
loader_00564421:
    PUSH EAX
loader_00564422:
    PUSH 0x98
loader_00564427:
    PUSH 0x1
loader_00564429:
    PUSH dword ptr [EBX + 0x8c]
loader_0056442f:
    PUSH dword ptr [EBX + 0x94]
loader_00564435:
    PUSH ESI
loader_00564436:
    MOV EDX,dword ptr [ESP + 0x28]
loader_0056443a:
    CALL loaderInsertArray
loader_0056443f:
    MOV EDI,EAX
loader_00564441:
    JMP loader_00564270
loader_00564446:
    MOV EDX,0x1
loader_0056444b:
    MOV byte ptr [ESP + 0x4],0x1
loader_00564450:
    JMP loader_00564124
loader_00564455:
    MOV EAX,offset loaderText009bc520
loader_0056445a:
    JMP loader_005640e1
