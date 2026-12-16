//Complete original00465fdc; recovery\native\output\garage_damage_owner_tails\function_00465fdc.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00465fdc:
    PUSH EBP
physicalRuntime_00465fdd:
    MOV EBP,ESP
physicalRuntime_00465fdf:
    PUSH -0x1
physicalRuntime_00465fe1:
    PUSH offset lrcPhysicalRuntimeHandler00465fdc
physicalRuntime_00465fe6:
    MOV EAX,FS:[0x0]
physicalRuntime_00465fec:
    PUSH EAX
physicalRuntime_00465fed:
    MOV dword ptr FS:[0x0],ESP
physicalRuntime_00465ff4:
    SUB ESP,0x100
physicalRuntime_00465ffa:
    MOV dword ptr [EBP + -0x10],ESP
physicalRuntime_00465ffd:
    MOV dword ptr [EBP + -0x54],EDI
physicalRuntime_00466000:
    MOV dword ptr [EBP + -0x50],ESI
physicalRuntime_00466003:
    MOV dword ptr [EBP + -0x4c],EBX
physicalRuntime_00466006:
    MOV ESI,dword ptr [EBP + 0x8]
physicalRuntime_00466009:
    MOV dword ptr [EBP + -0x14],ECX
physicalRuntime_0046600c:
    MOV EAX,dword ptr [ECX + 0x4]
physicalRuntime_0046600f:
    MOV EBX,dword ptr [EAX + 0x4b8]
physicalRuntime_00466015:
    CMP EBX,dword ptr [ECX + 0x98]
physicalRuntime_0046601b:
    JG physicalRuntime_00466027
physicalRuntime_0046601d:
    MOV EAX,ECX
physicalRuntime_0046601f:
    MOV dword ptr [EAX + 0x9c],EBX
physicalRuntime_00466025:
    JMP physicalRuntime_0046606e
physicalRuntime_00466027:
    MOV EDI,ECX
physicalRuntime_00466029:
    MOV ECX,dword ptr [EDI + 0xa4]
physicalRuntime_0046602f:
    LEA EDX,[EBX + EBX*0x1]
physicalRuntime_00466032:
    MOV dword ptr [EBP + -0x3c],ECX
physicalRuntime_00466035:
    ADD EDX,EDX
physicalRuntime_00466037:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00466039:
    PUSH EDX
physicalRuntime_0046603a:
    PUSH dword ptr [EDI + 0xa0]
physicalRuntime_00466040:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_00466043:
    MOV EDI,EAX
physicalRuntime_00466045:
    MOV ECX,dword ptr [EBP + -0x3c]
physicalRuntime_00466048:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0046604a:
    PUSH EDI
physicalRuntime_0046604b:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_0046604e:
    TEST EDI,EDI
physicalRuntime_00466050:
    JZ physicalRuntime_00466839
physicalRuntime_00466056:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00466059:
    SHR EAX,0x2
physicalRuntime_0046605c:
    MOV dword ptr [EDX + 0x9c],EBX
physicalRuntime_00466062:
    MOV dword ptr [EDX + 0x98],EAX
physicalRuntime_00466068:
    MOV dword ptr [EDX + 0xa0],EDI
physicalRuntime_0046606e:
    XOR ECX,ECX
physicalRuntime_00466070:
    TEST EBX,EBX
physicalRuntime_00466072:
    JLE physicalRuntime_0046608b
physicalRuntime_00466074:
    XOR EDX,EDX
physicalRuntime_00466076:
    MOV EBX,dword ptr [EBP + -0x14]
physicalRuntime_00466079:
    MOV EAX,dword ptr [EBX + 0xa0]
physicalRuntime_0046607f:
    MOV dword ptr [EAX + ECX*0x4],EDX
physicalRuntime_00466082:
    INC ECX
physicalRuntime_00466083:
    CMP ECX,dword ptr [EBX + 0x9c]
physicalRuntime_00466089:
    JL physicalRuntime_00466076
physicalRuntime_0046608b:
    TEST ESI,ESI
physicalRuntime_0046608d:
    JNZ physicalRuntime_004660a8
physicalRuntime_0046608f:
    MOV EDI,dword ptr [EBP + -0x54]
physicalRuntime_00466092:
    MOV ESI,dword ptr [EBP + -0x50]
physicalRuntime_00466095:
    MOV EBX,dword ptr [EBP + -0x4c]
physicalRuntime_00466098:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_0046609b:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_004660a2:
    MOV ESP,EBP
physicalRuntime_004660a4:
    POP EBP
physicalRuntime_004660a5:
    RET 0x4
physicalRuntime_004660a8:
    PUSH ESI
physicalRuntime_004660a9:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_004660ac:
    CALL Native00465ef4
physicalRuntime_004660b1:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_004660b4:
    CMP dword ptr [EAX + 0x20],0x0
physicalRuntime_004660b8:
    JZ physicalRuntime_00466159
physicalRuntime_004660be:
    PUSH offset physicalRuntimeText009bf250
physicalRuntime_004660c3:
    MOV ECX,ESI
physicalRuntime_004660c5:
    CALL physicalRuntimeDependency007990a8
physicalRuntime_004660ca:
    PUSH 0x1
physicalRuntime_004660cc:
    MOV ECX,ESI
physicalRuntime_004660ce:
    PUSH offset physicalRuntimeText009bff80
physicalRuntime_004660d3:
    CALL physicalRuntimeDependency00799384
physicalRuntime_004660d8:
    TEST EAX,EAX
physicalRuntime_004660da:
    JNZ physicalRuntime_004660e6
physicalRuntime_004660dc:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_004660df:
    MOV dword ptr [EAX + 0x20],0x0
physicalRuntime_004660e6:
    PUSH 0x3f4ccccd
physicalRuntime_004660eb:
    MOV ECX,ESI
physicalRuntime_004660ed:
    PUSH offset physicalRuntimeText009c6f04
physicalRuntime_004660f2:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_004660f7:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_004660fa:
    MOV ECX,ESI
physicalRuntime_004660fc:
    FSTP dword ptr [EAX + 0x24]
physicalRuntime_004660ff:
    PUSH 0x3f4ccccd
physicalRuntime_00466104:
    PUSH offset physicalRuntimeText009c6f08
physicalRuntime_00466109:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0046610e:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00466111:
    MOV ECX,ESI
physicalRuntime_00466113:
    FSTP dword ptr [EAX + 0x28]
physicalRuntime_00466116:
    PUSH 0x40c00000
physicalRuntime_0046611b:
    PUSH offset physicalRuntimeText009c6f0c
physicalRuntime_00466120:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_00466125:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00466128:
    MOV ECX,ESI
physicalRuntime_0046612a:
    FSTP dword ptr [EAX + 0x2c]
physicalRuntime_0046612d:
    PUSH 0x43480000
physicalRuntime_00466132:
    PUSH offset physicalRuntimeText009c6f10
physicalRuntime_00466137:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0046613c:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0046613f:
    MOV ECX,ESI
physicalRuntime_00466141:
    FSTP dword ptr [EAX + 0x34]
physicalRuntime_00466144:
    PUSH 0x41300000
physicalRuntime_00466149:
    PUSH offset physicalRuntimeText009c43b4
physicalRuntime_0046614e:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_00466153:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00466156:
    FSTP dword ptr [EAX + 0x30]
physicalRuntime_00466159:
    PUSH offset physicalRuntimeText009c6d64
physicalRuntime_0046615e:
    MOV ECX,ESI
physicalRuntime_00466160:
    CALL physicalRuntimeDependency007990a8
physicalRuntime_00466165:
    PUSH 0x1
physicalRuntime_00466167:
    MOV ECX,ESI
physicalRuntime_00466169:
    PUSH offset physicalRuntimeText009c6f14
physicalRuntime_0046616e:
    CALL physicalRuntimeDependency00799384
physicalRuntime_00466173:
    TEST EAX,EAX
physicalRuntime_00466175:
    MOV EAX,0x0
physicalRuntime_0046617a:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_0046617d:
    SETNZ AL
physicalRuntime_00466180:
    MOV ECX,ESI
physicalRuntime_00466182:
    MOV byte ptr [EDX + 0xa8],AL
physicalRuntime_00466188:
    PUSH 0x0
physicalRuntime_0046618a:
    PUSH offset physicalRuntimeText009c6f24
physicalRuntime_0046618f:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_00466194:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00466197:
    MOV ECX,ESI
physicalRuntime_00466199:
    FNSTCW word ptr [EBP + -0x6c]
physicalRuntime_0046619c:
    MOVZX EAX,word ptr [EBP + -0x6c]
physicalRuntime_004661a0:
    OR EAX,0xc00
physicalRuntime_004661a5:
    MOV dword ptr [EBP + -0x64],EAX
physicalRuntime_004661a8:
    FLDCW word ptr [EBP + -0x64]
physicalRuntime_004661ab:
    FISTP dword ptr [EDX + 0xac]
physicalRuntime_004661b1:
    FLDCW word ptr [EBP + -0x6c]
physicalRuntime_004661b4:
    PUSH 0x0
physicalRuntime_004661b6:
    PUSH offset physicalRuntimeText009c6f3c
physicalRuntime_004661bb:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_004661c0:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_004661c3:
    MOV ECX,ESI
physicalRuntime_004661c5:
    FNSTCW word ptr [EBP + -0x6c]
physicalRuntime_004661c8:
    MOVZX EAX,word ptr [EBP + -0x6c]
physicalRuntime_004661cc:
    OR EAX,0xc00
physicalRuntime_004661d1:
    MOV dword ptr [EBP + -0x64],EAX
physicalRuntime_004661d4:
    FLDCW word ptr [EBP + -0x64]
physicalRuntime_004661d7:
    FISTP dword ptr [EDX + 0xb0]
physicalRuntime_004661dd:
    FLDCW word ptr [EBP + -0x6c]
physicalRuntime_004661e0:
    PUSH 0x44ed8000
physicalRuntime_004661e5:
    PUSH offset physicalRuntimeText009c6f54
physicalRuntime_004661ea:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_004661ef:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_004661f2:
    MOV ECX,ESI
physicalRuntime_004661f4:
    FSTP dword ptr [EAX + 0xb4]
physicalRuntime_004661fa:
    PUSH 0x44fa0000
physicalRuntime_004661ff:
    PUSH offset physicalRuntimeText009c6f68
physicalRuntime_00466204:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_00466209:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0046620c:
    MOV ECX,ESI
physicalRuntime_0046620e:
    FSTP dword ptr [EAX + 0xb8]
physicalRuntime_00466214:
    PUSH 0x3f800000
physicalRuntime_00466219:
    PUSH offset physicalRuntimeText009c6f7c
physicalRuntime_0046621e:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_00466223:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00466226:
    MOV ECX,ESI
physicalRuntime_00466228:
    FSTP dword ptr [EAX + 0xbc]
physicalRuntime_0046622e:
    PUSH 0x41200000
physicalRuntime_00466233:
    PUSH offset physicalRuntimeText009c6f90
physicalRuntime_00466238:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0046623d:
    MOV EDI,dword ptr [EBP + -0x14]
physicalRuntime_00466240:
    MOV EAX,0x60
physicalRuntime_00466245:
    LEA EDX,[EBP - 0xd8]
physicalRuntime_0046624b:
    FSTP dword ptr [EDI + 0xc0]
physicalRuntime_00466251:
    MOV ECX,ESI
physicalRuntime_00466253:
    MOV byte ptr [EBP - 0xa0],AL
physicalRuntime_00466259:
    MOV byte ptr [EBP - 0x9f],AL
physicalRuntime_0046625f:
    MOV byte ptr [EBP - 0x9e],AL
physicalRuntime_00466265:
    MOV byte ptr [EBP - 0x9d],0xc8
physicalRuntime_0046626c:
    PUSH dword ptr [EBP - 0xa0]
physicalRuntime_00466272:
    PUSH offset physicalRuntimeText009c6fa4
physicalRuntime_00466277:
    PUSH EDX
physicalRuntime_00466278:
    CALL physicalRuntimeDependency00799834
physicalRuntime_0046627d:
    MOV EDI,dword ptr [EBP - 0xd8]
physicalRuntime_00466283:
    MOV EAX,EDI
physicalRuntime_00466285:
    SHR EAX,0x10
physicalRuntime_00466288:
    FLD dword ptr [physicalRuntimeConstant008fa7b4]
physicalRuntime_0046628e:
    MOVZX EAX,AL
physicalRuntime_00466291:
    MOV EDX,EDI
physicalRuntime_00466293:
    MOV dword ptr [EBP + -0x5c],EAX
physicalRuntime_00466296:
    SHR EDX,0x8
physicalRuntime_00466299:
    MOVZX EDX,DL
physicalRuntime_0046629c:
    FILD dword ptr [EBP + -0x5c]
physicalRuntime_0046629f:
    FDIV st(0), ST(1)
physicalRuntime_004662a1:
    MOV EBX,EDI
physicalRuntime_004662a3:
    AND EBX,0xff
physicalRuntime_004662a9:
    MOV dword ptr [EBP + -0x5c],EDX
physicalRuntime_004662ac:
    SHR EDI,0x18
physicalRuntime_004662af:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_004662b2:
    FILD dword ptr [EBP + -0x5c]
physicalRuntime_004662b5:
    FDIV st(0), ST(2)
physicalRuntime_004662b7:
    MOV ECX,ESI
physicalRuntime_004662b9:
    MOV dword ptr [EBP + -0x5c],EBX
physicalRuntime_004662bc:
    FILD dword ptr [EBP + -0x5c]
physicalRuntime_004662bf:
    FDIV st(0), ST(3)
physicalRuntime_004662c1:
    MOV dword ptr [EBP + -0x5c],EDI
physicalRuntime_004662c4:
    FILD dword ptr [EBP + -0x5c]
physicalRuntime_004662c7:
    FDIVRP ST(4), ST(0)
physicalRuntime_004662c9:
    FXCH ST(2)
physicalRuntime_004662cb:
    FSTP dword ptr [EAX + 0xc4]
physicalRuntime_004662d1:
    FSTP dword ptr [EAX + 0xc8]
physicalRuntime_004662d7:
    FSTP dword ptr [EAX + 0xcc]
physicalRuntime_004662dd:
    FSTP dword ptr [EAX + 0xd0]
physicalRuntime_004662e3:
    MOV EAX,0x20
physicalRuntime_004662e8:
    MOV byte ptr [EBP - 0xa4],AL
physicalRuntime_004662ee:
    MOV byte ptr [EBP - 0xa3],AL
physicalRuntime_004662f4:
    MOV byte ptr [EBP - 0xa2],AL
physicalRuntime_004662fa:
    MOV byte ptr [EBP - 0xa1],0xff
physicalRuntime_00466301:
    LEA EAX,[EBP - 0xdc]
physicalRuntime_00466307:
    PUSH dword ptr [EBP - 0xa4]
physicalRuntime_0046630d:
    PUSH offset physicalRuntimeText009c6fb8
physicalRuntime_00466312:
    PUSH EAX
physicalRuntime_00466313:
    CALL physicalRuntimeDependency00799834
physicalRuntime_00466318:
    MOV EAX,dword ptr [EBP - 0xdc]
physicalRuntime_0046631e:
    MOV EDX,EAX
physicalRuntime_00466320:
    SHR EDX,0x10
physicalRuntime_00466323:
    FLD dword ptr [physicalRuntimeConstant008fa7b4]
physicalRuntime_00466329:
    MOVZX EDX,DL
physicalRuntime_0046632c:
    MOV EBX,EAX
physicalRuntime_0046632e:
    MOV dword ptr [EBP + -0x5c],EDX
physicalRuntime_00466331:
    SHR EBX,0x8
physicalRuntime_00466334:
    MOVZX EBX,BL
physicalRuntime_00466337:
    FILD dword ptr [EBP + -0x5c]
physicalRuntime_0046633a:
    FDIV st(0), ST(1)
physicalRuntime_0046633c:
    MOVZX EDI,AL
physicalRuntime_0046633f:
    MOV dword ptr [EBP + -0x5c],EBX
physicalRuntime_00466342:
    SHR EAX,0x18
physicalRuntime_00466345:
    MOV ECX,ESI
physicalRuntime_00466347:
    FILD dword ptr [EBP + -0x5c]
physicalRuntime_0046634a:
    FDIV st(0), ST(2)
physicalRuntime_0046634c:
    MOV dword ptr [EBP + -0x5c],EDI
physicalRuntime_0046634f:
    FILD dword ptr [EBP + -0x5c]
physicalRuntime_00466352:
    FDIV st(0), ST(3)
physicalRuntime_00466354:
    MOV dword ptr [EBP + -0x5c],EAX
physicalRuntime_00466357:
    FILD dword ptr [EBP + -0x5c]
physicalRuntime_0046635a:
    FDIVRP ST(4), ST(0)
physicalRuntime_0046635c:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0046635f:
    FXCH ST(2)
physicalRuntime_00466361:
    FSTP dword ptr [EAX + 0xd4]
physicalRuntime_00466367:
    FSTP dword ptr [EAX + 0xd8]
physicalRuntime_0046636d:
    FSTP dword ptr [EAX + 0xdc]
physicalRuntime_00466373:
    FSTP dword ptr [EAX + 0xe0]
physicalRuntime_00466379:
    PUSH 0x3dcccccd
physicalRuntime_0046637e:
    PUSH offset physicalRuntimeText009c6fcc
physicalRuntime_00466383:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_00466388:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0046638b:
    MOV ECX,ESI
physicalRuntime_0046638d:
    FSTP dword ptr [EAX + 0xf0]
physicalRuntime_00466393:
    PUSH 0x3f800000
physicalRuntime_00466398:
    PUSH offset physicalRuntimeText009c6fe0
physicalRuntime_0046639d:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_004663a2:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_004663a5:
    MOV ECX,dword ptr [EAX + 0x4]
physicalRuntime_004663a8:
    LEA EDX,[EBP - 0xd4]
physicalRuntime_004663ae:
    FSTP dword ptr [EAX + 0xf4]
physicalRuntime_004663b4:
    MOV dword ptr [EAX + 0xf8],0x0
physicalRuntime_004663be:
    MOV EBX,dword ptr [ECX]
physicalRuntime_004663c0:
    PUSH EDX
physicalRuntime_004663c1:
    CALL dword ptr [EBX]
physicalRuntime_004663c3:
    FLD dword ptr [EBP - 0xc4]
physicalRuntime_004663c9:
    XOR EBX,EBX
physicalRuntime_004663cb:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_004663ce:
    FLD dword ptr [EBP - 0xd4]
physicalRuntime_004663d4:
    FMUL st(0), ST(1)
physicalRuntime_004663d6:
    CMP dword ptr [EAX + 0x4c],0x0
physicalRuntime_004663da:
    FST dword ptr [EBP + -0x28]
physicalRuntime_004663dd:
    FLD dword ptr [EBP - 0xd0]
physicalRuntime_004663e3:
    FLD ST(0)
physicalRuntime_004663e5:
    FMUL dword ptr [EBP - 0xc0]
physicalRuntime_004663eb:
    FST dword ptr [EBP + -0x2c]
physicalRuntime_004663ee:
    FLD dword ptr [EBP - 0xc8]
physicalRuntime_004663f4:
    FLD ST(0)
physicalRuntime_004663f6:
    FMUL dword ptr [EBP - 0xb8]
physicalRuntime_004663fc:
    FST dword ptr [EBP + -0x24]
physicalRuntime_004663ff:
    FLD dword ptr [EBP - 0xb4]
physicalRuntime_00466405:
    FMULP ST(5), ST(0)
physicalRuntime_00466407:
    FLD dword ptr [EBP - 0xbc]
physicalRuntime_0046640d:
    FLD ST(0)
physicalRuntime_0046640f:
    FMULP ST(4), ST(0)
physicalRuntime_00466411:
    FXCH ST(3)
physicalRuntime_00466413:
    FADDP ST(5), ST(0)
physicalRuntime_00466415:
    FLD dword ptr [EBP - 0xcc]
physicalRuntime_0046641b:
    FLD ST(0)
physicalRuntime_0046641d:
    FMULP ST(2), ST(0)
physicalRuntime_0046641f:
    FXCH ST(1)
physicalRuntime_00466421:
    FADDP ST(5), ST(0)
physicalRuntime_00466423:
    FMUL st(0), ST(5)
physicalRuntime_00466425:
    FMULP ST(2), ST(0)
physicalRuntime_00466427:
    FXCH ST(1)
physicalRuntime_00466429:
    FSUBP ST(3), ST(0)
physicalRuntime_0046642b:
    FLD ST(1)
physicalRuntime_0046642d:
    FMULP ST(1), ST(0)
physicalRuntime_0046642f:
    FLD ST(3)
physicalRuntime_00466431:
    FLD dword ptr [EBP - 0xb4]
physicalRuntime_00466437:
    FMUL ST(2), ST(0)
physicalRuntime_00466439:
    FXCH ST(2)
physicalRuntime_0046643b:
    FSUBP ST(4), ST(0)
physicalRuntime_0046643d:
    FLD dword ptr [EBP - 0xc0]
physicalRuntime_00466443:
    FLD ST(0)
physicalRuntime_00466445:
    FXCH ST(2)
physicalRuntime_00466447:
    FMUL st(0), ST(3)
physicalRuntime_00466449:
    FLD dword ptr [EBP - 0xb8]
physicalRuntime_0046644f:
    FMUL ST(3), ST(0)
physicalRuntime_00466451:
    FXCH ST(5)
physicalRuntime_00466453:
    FCHS
physicalRuntime_00466455:
    FXCH ST(3)
physicalRuntime_00466457:
    FMUL dword ptr [EBP - 0xd4]
physicalRuntime_0046645d:
    FSUBP ST(6), ST(0)
physicalRuntime_0046645f:
    FLD ST(4)
physicalRuntime_00466461:
    FMUL st(0), ST(2)
physicalRuntime_00466463:
    FSUBP ST(1), ST(0)
physicalRuntime_00466465:
    FDIV st(0), ST(5)
physicalRuntime_00466467:
    FSTP dword ptr [EBP + -0x38]
physicalRuntime_0046646a:
    FXCH ST(1)
physicalRuntime_0046646c:
    FMUL st(0), ST(2)
physicalRuntime_0046646e:
    FLD dword ptr [EBP - 0xcc]
physicalRuntime_00466474:
    FMUL ST(4), ST(0)
physicalRuntime_00466476:
    FXCH ST(4)
physicalRuntime_00466478:
    FADDP ST(1), ST(0)
physicalRuntime_0046647a:
    FDIV st(0), ST(4)
physicalRuntime_0046647c:
    FXCH ST(3)
physicalRuntime_0046647e:
    FMUL ST(5), ST(0)
physicalRuntime_00466480:
    FXCH ST(3)
physicalRuntime_00466482:
    FSTP dword ptr [EBP + -0x34]
physicalRuntime_00466485:
    FLD dword ptr [EBP + -0x2c]
physicalRuntime_00466488:
    FSUBRP ST(5), ST(0)
physicalRuntime_0046648a:
    FXCH ST(3)
physicalRuntime_0046648c:
    FDIV ST(4), ST(0)
physicalRuntime_0046648e:
    FXCH ST(4)
physicalRuntime_00466490:
    FSTP dword ptr [EBP + -0x2c]
physicalRuntime_00466493:
    FLD dword ptr [EBP - 0xc8]
physicalRuntime_00466499:
    FLD ST(0)
physicalRuntime_0046649b:
    FCHS
physicalRuntime_0046649d:
    FMUL st(0), ST(2)
physicalRuntime_0046649f:
    FLD dword ptr [EBP - 0xbc]
physicalRuntime_004664a5:
    FLD ST(0)
physicalRuntime_004664a7:
    FMUL st(0), ST(6)
physicalRuntime_004664a9:
    FADDP ST(2), ST(0)
physicalRuntime_004664ab:
    FXCH ST(1)
physicalRuntime_004664ad:
    FDIV st(0), ST(6)
physicalRuntime_004664af:
    FSTP dword ptr [EBP + -0x30]
physicalRuntime_004664b2:
    FLD ST(0)
physicalRuntime_004664b4:
    FMUL st(0), ST(4)
physicalRuntime_004664b6:
    FLD dword ptr [EBP - 0xd4]
physicalRuntime_004664bc:
    FMUL ST(4), ST(0)
physicalRuntime_004664be:
    FXCH ST(1)
physicalRuntime_004664c0:
    FSUBP ST(4), ST(0)
physicalRuntime_004664c2:
    FXCH ST(3)
physicalRuntime_004664c4:
    FDIV st(0), ST(6)
physicalRuntime_004664c6:
    FXCH ST(3)
physicalRuntime_004664c8:
    FCHS
physicalRuntime_004664ca:
    FMUL ST(5), ST(0)
physicalRuntime_004664cc:
    FXCH ST(3)
physicalRuntime_004664ce:
    FST dword ptr [EBP + -0x1c]
physicalRuntime_004664d1:
    FXCH ST(2)
physicalRuntime_004664d3:
    FMUL ST(4), ST(0)
physicalRuntime_004664d5:
    FXCH ST(4)
physicalRuntime_004664d7:
    FADDP ST(5), ST(0)
physicalRuntime_004664d9:
    FXCH ST(4)
physicalRuntime_004664db:
    FDIV st(0), ST(5)
physicalRuntime_004664dd:
    FST dword ptr [EBP + -0x20]
physicalRuntime_004664e0:
    FLD dword ptr [EBP - 0xc4]
physicalRuntime_004664e6:
    FMUL st(0), ST(5)
physicalRuntime_004664e8:
    FLD dword ptr [EBP + -0x24]
physicalRuntime_004664eb:
    FSUBRP ST(1), ST(0)
physicalRuntime_004664ed:
    FDIV st(0), ST(6)
physicalRuntime_004664ef:
    FST dword ptr [EBP + -0x24]
physicalRuntime_004664f2:
    FXCH ST(3)
physicalRuntime_004664f4:
    FMUL dword ptr [EBP - 0xb8]
physicalRuntime_004664fa:
    FLD dword ptr [EBP - 0xd0]
physicalRuntime_00466500:
    FMUL ST(6), ST(0)
physicalRuntime_00466502:
    FXCH ST(6)
physicalRuntime_00466504:
    FADDP ST(1), ST(0)
physicalRuntime_00466506:
    FDIV st(0), ST(6)
physicalRuntime_00466508:
    FXCH ST(5)
physicalRuntime_0046650a:
    FMULP ST(4), ST(0)
physicalRuntime_0046650c:
    FXCH ST(4)
physicalRuntime_0046650e:
    FST dword ptr [EBP + -0x18]
physicalRuntime_00466511:
    FLD dword ptr [EBP + -0x28]
physicalRuntime_00466514:
    FSUBRP ST(4), ST(0)
physicalRuntime_00466516:
    FXCH ST(5)
physicalRuntime_00466518:
    FDIVP ST(3), ST(0)
physicalRuntime_0046651a:
    FXCH ST(2)
physicalRuntime_0046651c:
    FST dword ptr [EBP + -0x28]
physicalRuntime_0046651f:
    FLD dword ptr [EBP - 0xa8]
physicalRuntime_00466525:
    FCHS
physicalRuntime_00466527:
    FLD ST(0)
physicalRuntime_00466529:
    FMULP ST(3), ST(0)
physicalRuntime_0046652b:
    FLD dword ptr [EBP - 0xac]
physicalRuntime_00466531:
    FCHS
physicalRuntime_00466533:
    FLD ST(0)
physicalRuntime_00466535:
    FMUL dword ptr [EBP + -0x30]
physicalRuntime_00466538:
    FADDP ST(4), ST(0)
physicalRuntime_0046653a:
    FLD dword ptr [EBP + -0x38]
physicalRuntime_0046653d:
    FCHS
physicalRuntime_0046653f:
    FMUL dword ptr [EBP - 0xb0]
physicalRuntime_00466545:
    FADDP ST(4), ST(0)
physicalRuntime_00466547:
    FLD ST(1)
physicalRuntime_00466549:
    FXCH ST(4)
physicalRuntime_0046654b:
    FSTP dword ptr [EBP + -0x48]
physicalRuntime_0046654e:
    FXCH ST(6)
physicalRuntime_00466550:
    FMULP ST(3), ST(0)
physicalRuntime_00466552:
    FLD ST(5)
physicalRuntime_00466554:
    FMULP ST(4), ST(0)
physicalRuntime_00466556:
    FXCH ST(3)
physicalRuntime_00466558:
    FADDP ST(2), ST(0)
physicalRuntime_0046655a:
    FMULP ST(2), ST(0)
physicalRuntime_0046655c:
    FLD dword ptr [EBP + -0x34]
physicalRuntime_0046655f:
    FCHS
physicalRuntime_00466561:
    FXCH ST(3)
physicalRuntime_00466563:
    FMULP ST(4), ST(0)
physicalRuntime_00466565:
    FXCH ST(2)
physicalRuntime_00466567:
    FMUL dword ptr [EBP - 0xb0]
physicalRuntime_0046656d:
    FADDP ST(2), ST(0)
physicalRuntime_0046656f:
    FADDP ST(2), ST(0)
physicalRuntime_00466571:
    FSTP dword ptr [EBP + -0x44]
physicalRuntime_00466574:
    FLD dword ptr [EBP + -0x2c]
physicalRuntime_00466577:
    FCHS
physicalRuntime_00466579:
    FMUL dword ptr [EBP - 0xb0]
physicalRuntime_0046657f:
    FADDP ST(1), ST(0)
physicalRuntime_00466581:
    FSTP dword ptr [EBP + -0x40]
physicalRuntime_00466584:
    JLE physicalRuntime_00466788
physicalRuntime_0046658a:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_0046658d:
    MOV EAX,dword ptr [ECX + 0x50]
physicalRuntime_00466590:
    LEA EDX,[EBX + EBX*0x1]
physicalRuntime_00466593:
    ADD EDX,EDX
physicalRuntime_00466595:
    SUB EDX,EBX
physicalRuntime_00466597:
    ADD EDX,EDX
physicalRuntime_00466599:
    FLD dword ptr [EAX + EDX*0x8]
physicalRuntime_0046659c:
    INC EBX
physicalRuntime_0046659d:
    FLD dword ptr [EAX + EDX*0x8 + 0x4]
physicalRuntime_004665a1:
    FLD dword ptr [EBP + -0x38]
physicalRuntime_004665a4:
    FLD ST(0)
physicalRuntime_004665a6:
    FMUL st(0), ST(3)
physicalRuntime_004665a8:
    FLD dword ptr [EBP + -0x30]
physicalRuntime_004665ab:
    FLD ST(0)
physicalRuntime_004665ad:
    FMUL st(0), ST(4)
physicalRuntime_004665af:
    FADDP ST(2), ST(0)
physicalRuntime_004665b1:
    FLD dword ptr [EBP + -0x24]
physicalRuntime_004665b4:
    FLD ST(0)
physicalRuntime_004665b6:
    FLD ST(1)
physicalRuntime_004665b8:
    FXCH ST(1)
physicalRuntime_004665ba:
    FMUL dword ptr [EAX + EDX*0x8 + 0x8]
physicalRuntime_004665be:
    FADDP ST(4), ST(0)
physicalRuntime_004665c0:
    FLD ST(2)
physicalRuntime_004665c2:
    FXCH ST(4)
physicalRuntime_004665c4:
    FSTP dword ptr [EBP - 0x9c]
physicalRuntime_004665ca:
    FLD ST(4)
physicalRuntime_004665cc:
    MOV ESI,dword ptr [EBP - 0x9c]
physicalRuntime_004665d2:
    FMUL dword ptr [EAX + EDX*0x8 + 0xc]
physicalRuntime_004665d6:
    FXCH ST(4)
physicalRuntime_004665d8:
    FMUL dword ptr [EAX + EDX*0x8 + 0x10]
physicalRuntime_004665dc:
    FADDP ST(4), ST(0)
physicalRuntime_004665de:
    FLD ST(1)
physicalRuntime_004665e0:
    FMUL dword ptr [EAX + EDX*0x8 + 0x14]
physicalRuntime_004665e4:
    FADDP ST(4), ST(0)
physicalRuntime_004665e6:
    FLD ST(2)
physicalRuntime_004665e8:
    FXCH ST(4)
physicalRuntime_004665ea:
    FSTP dword ptr [EBP - 0x90]
physicalRuntime_004665f0:
    FLD ST(4)
physicalRuntime_004665f2:
    FMUL dword ptr [EAX + EDX*0x8 + 0x18]
physicalRuntime_004665f6:
    FXCH ST(4)
physicalRuntime_004665f8:
    FMUL dword ptr [EAX + EDX*0x8 + 0x1c]
physicalRuntime_004665fc:
    FADDP ST(4), ST(0)
physicalRuntime_004665fe:
    FLD dword ptr [EAX + EDX*0x8 + 0x20]
physicalRuntime_00466602:
    FMUL ST(1), ST(0)
physicalRuntime_00466604:
    FXCH ST(1)
physicalRuntime_00466606:
    FADDP ST(4), ST(0)
physicalRuntime_00466608:
    FXCH ST(3)
physicalRuntime_0046660a:
    FSTP dword ptr [EBP - 0x84]
physicalRuntime_00466610:
    FLD dword ptr [EAX + EDX*0x8 + 0x24]
physicalRuntime_00466614:
    FMUL ST(4), ST(0)
physicalRuntime_00466616:
    FXCH ST(4)
physicalRuntime_00466618:
    FADD dword ptr [EBP + -0x48]
physicalRuntime_0046661b:
    FXCH ST(2)
physicalRuntime_0046661d:
    FMUL dword ptr [EAX + EDX*0x8 + 0x28]
physicalRuntime_00466621:
    FADDP ST(2), ST(0)
physicalRuntime_00466623:
    FMUL dword ptr [EAX + EDX*0x8 + 0x2c]
physicalRuntime_00466627:
    FADDP ST(1), ST(0)
physicalRuntime_00466629:
    FSTP dword ptr [EBP + -0x78]
physicalRuntime_0046662c:
    FLD dword ptr [EBP + -0x34]
physicalRuntime_0046662f:
    FLD ST(0)
physicalRuntime_00466631:
    FMULP ST(5), ST(0)
physicalRuntime_00466633:
    FLD dword ptr [EBP + -0x1c]
physicalRuntime_00466636:
    FLD ST(0)
physicalRuntime_00466638:
    FMULP ST(5), ST(0)
physicalRuntime_0046663a:
    FXCH ST(4)
physicalRuntime_0046663c:
    FADDP ST(5), ST(0)
physicalRuntime_0046663e:
    FLD ST(3)
physicalRuntime_00466640:
    FLD dword ptr [EBP + -0x18]
physicalRuntime_00466643:
    FLD ST(0)
physicalRuntime_00466645:
    FMUL dword ptr [EAX + EDX*0x8 + 0x8]
physicalRuntime_00466649:
    FADDP ST(7), ST(0)
physicalRuntime_0046664b:
    FLD ST(2)
physicalRuntime_0046664d:
    FXCH ST(7)
physicalRuntime_0046664f:
    FSTP dword ptr [EBP - 0x98]
physicalRuntime_00466655:
    FLD ST(5)
physicalRuntime_00466657:
    FXCH ST(7)
physicalRuntime_00466659:
    FMUL dword ptr [EAX + EDX*0x8 + 0xc]
physicalRuntime_0046665d:
    MOV EDI,dword ptr [EBP - 0x98]
physicalRuntime_00466663:
    FXCH ST(7)
physicalRuntime_00466665:
    FMUL dword ptr [EAX + EDX*0x8 + 0x10]
physicalRuntime_00466669:
    FADDP ST(7), ST(0)
physicalRuntime_0046666b:
    FLD ST(0)
physicalRuntime_0046666d:
    FMUL dword ptr [EAX + EDX*0x8 + 0x14]
physicalRuntime_00466671:
    FADDP ST(7), ST(0)
physicalRuntime_00466673:
    FXCH ST(6)
physicalRuntime_00466675:
    FSTP dword ptr [EBP - 0x8c]
physicalRuntime_0046667b:
    FLD ST(1)
physicalRuntime_0046667d:
    FMUL dword ptr [EAX + EDX*0x8 + 0x18]
physicalRuntime_00466681:
    FXCH ST(2)
physicalRuntime_00466683:
    FMUL st(0), ST(4)
physicalRuntime_00466685:
    FLD dword ptr [EAX + EDX*0x8 + 0x1c]
physicalRuntime_00466689:
    FMUL ST(2), ST(0)
physicalRuntime_0046668b:
    FXCH ST(2)
physicalRuntime_0046668d:
    FADDP ST(3), ST(0)
physicalRuntime_0046668f:
    FLD ST(6)
physicalRuntime_00466691:
    FMUL st(0), ST(4)
physicalRuntime_00466693:
    FADDP ST(3), ST(0)
physicalRuntime_00466695:
    FXCH ST(2)
physicalRuntime_00466697:
    FSTP dword ptr [EBP + -0x80]
physicalRuntime_0046669a:
    FXCH ST(1)
physicalRuntime_0046669c:
    FADD dword ptr [EBP + -0x44]
physicalRuntime_0046669f:
    FXCH ST(4)
physicalRuntime_004666a1:
    FMUL dword ptr [EAX + EDX*0x8 + 0x28]
physicalRuntime_004666a5:
    FADDP ST(4), ST(0)
physicalRuntime_004666a7:
    FXCH ST(4)
physicalRuntime_004666a9:
    FMUL dword ptr [EAX + EDX*0x8 + 0x2c]
physicalRuntime_004666ad:
    FADDP ST(3), ST(0)
physicalRuntime_004666af:
    FXCH ST(2)
physicalRuntime_004666b1:
    FSTP dword ptr [EBP + -0x74]
physicalRuntime_004666b4:
    FLD dword ptr [EBP + -0x2c]
physicalRuntime_004666b7:
    FMUL ST(1), ST(0)
physicalRuntime_004666b9:
    FLD dword ptr [EAX + EDX*0x8]
physicalRuntime_004666bc:
    FMUL st(0), ST(1)
physicalRuntime_004666be:
    FLD dword ptr [EBP + -0x20]
physicalRuntime_004666c1:
    FMUL ST(5), ST(0)
physicalRuntime_004666c3:
    FLD dword ptr [EAX + EDX*0x8 + 0x4]
physicalRuntime_004666c7:
    FMUL st(0), ST(1)
physicalRuntime_004666c9:
    FADDP ST(2), ST(0)
physicalRuntime_004666cb:
    FLD dword ptr [EBP + -0x28]
physicalRuntime_004666ce:
    FMUL ST(5), ST(0)
physicalRuntime_004666d0:
    FLD dword ptr [EAX + EDX*0x8 + 0x8]
physicalRuntime_004666d4:
    FMUL st(0), ST(1)
physicalRuntime_004666d6:
    FADDP ST(3), ST(0)
physicalRuntime_004666d8:
    FXCH ST(2)
physicalRuntime_004666da:
    FSTP dword ptr [EBP - 0x94]
physicalRuntime_004666e0:
    FLD dword ptr [EAX + EDX*0x8 + 0xc]
physicalRuntime_004666e4:
    FMUL st(0), ST(3)
physicalRuntime_004666e6:
    FLD dword ptr [EAX + EDX*0x8 + 0x10]
physicalRuntime_004666ea:
    FMUL st(0), ST(2)
physicalRuntime_004666ec:
    FADDP ST(1), ST(0)
physicalRuntime_004666ee:
    FLD dword ptr [EAX + EDX*0x8 + 0x14]
physicalRuntime_004666f2:
    FMUL st(0), ST(3)
physicalRuntime_004666f4:
    FADDP ST(1), ST(0)
physicalRuntime_004666f6:
    FSTP dword ptr [EBP - 0x88]
physicalRuntime_004666fc:
    FLD dword ptr [EAX + EDX*0x8 + 0x18]
physicalRuntime_00466700:
    FMULP ST(3), ST(0)
physicalRuntime_00466702:
    FXCH ST(5)
physicalRuntime_00466704:
    FADDP ST(2), ST(0)
physicalRuntime_00466706:
    FXCH ST(3)
physicalRuntime_00466708:
    FADDP ST(1), ST(0)
physicalRuntime_0046670a:
    FSTP dword ptr [EBP + -0x7c]
physicalRuntime_0046670d:
    FADD dword ptr [EBP + -0x40]
physicalRuntime_00466710:
    FLD dword ptr [EAX + EDX*0x8 + 0x28]
physicalRuntime_00466714:
    FMULP ST(3), ST(0)
physicalRuntime_00466716:
    FADDP ST(2), ST(0)
physicalRuntime_00466718:
    FLD dword ptr [EAX + EDX*0x8 + 0x2c]
physicalRuntime_0046671c:
    FMULP ST(1), ST(0)
physicalRuntime_0046671e:
    FADDP ST(1), ST(0)
physicalRuntime_00466720:
    FSTP dword ptr [EBP + -0x70]
physicalRuntime_00466723:
    MOV dword ptr [EAX + EDX*0x8],ESI
physicalRuntime_00466726:
    MOV dword ptr [EAX + EDX*0x8 + 0x4],EDI
physicalRuntime_0046672a:
    MOV ESI,dword ptr [EBP - 0x94]
physicalRuntime_00466730:
    MOV dword ptr [EAX + EDX*0x8 + 0x8],ESI
physicalRuntime_00466734:
    MOV ESI,dword ptr [EBP - 0x90]
physicalRuntime_0046673a:
    MOV dword ptr [EAX + EDX*0x8 + 0xc],ESI
physicalRuntime_0046673e:
    MOV ESI,dword ptr [EBP - 0x8c]
physicalRuntime_00466744:
    MOV dword ptr [EAX + EDX*0x8 + 0x10],ESI
physicalRuntime_00466748:
    MOV ESI,dword ptr [EBP - 0x88]
physicalRuntime_0046674e:
    MOV dword ptr [EAX + EDX*0x8 + 0x14],ESI
physicalRuntime_00466752:
    MOV ESI,dword ptr [EBP - 0x84]
physicalRuntime_00466758:
    MOV dword ptr [EAX + EDX*0x8 + 0x18],ESI
physicalRuntime_0046675c:
    MOV ESI,dword ptr [EBP + -0x80]
physicalRuntime_0046675f:
    MOV dword ptr [EAX + EDX*0x8 + 0x1c],ESI
physicalRuntime_00466763:
    MOV ESI,dword ptr [EBP + -0x7c]
physicalRuntime_00466766:
    MOV dword ptr [EAX + EDX*0x8 + 0x20],ESI
physicalRuntime_0046676a:
    MOV ESI,dword ptr [EBP + -0x78]
physicalRuntime_0046676d:
    MOV dword ptr [EAX + EDX*0x8 + 0x24],ESI
physicalRuntime_00466771:
    MOV ESI,dword ptr [EBP + -0x74]
physicalRuntime_00466774:
    MOV dword ptr [EAX + EDX*0x8 + 0x28],ESI
physicalRuntime_00466778:
    MOV ESI,dword ptr [EBP + -0x70]
physicalRuntime_0046677b:
    MOV dword ptr [EAX + EDX*0x8 + 0x2c],ESI
physicalRuntime_0046677f:
    CMP EBX,dword ptr [ECX + 0x4c]
physicalRuntime_00466782:
    JL physicalRuntime_0046658a
physicalRuntime_00466788:
    PUSH offset physicalRuntimeText009be5f4
physicalRuntime_0046678d:
    LEA ECX,[EBP - 0x10c]
physicalRuntime_00466793:
    CALL physicalRuntimeDependency00682000
physicalRuntime_00466798:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_0046679f:
    PUSH offset physicalRuntimeText009c6ff4
physicalRuntime_004667a4:
    LEA ECX,[EBP - 0x10c]
physicalRuntime_004667aa:
    CALL physicalRuntimeDependency00686cb0
physicalRuntime_004667af:
    PUSH EAX
physicalRuntime_004667b0:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_004667b3:
    CALL physicalRuntimeDependency00466ab8
physicalRuntime_004667b8:
    PUSH offset physicalRuntimeText009c7000
physicalRuntime_004667bd:
    LEA ECX,[EBP - 0x10c]
physicalRuntime_004667c3:
    CALL physicalRuntimeDependency00686cb0
physicalRuntime_004667c8:
    PUSH EAX
physicalRuntime_004667c9:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_004667cc:
    CALL physicalRuntimeDependency00466934
physicalRuntime_004667d1:
    PUSH offset physicalRuntimeText009c7010
physicalRuntime_004667d6:
    LEA ECX,[EBP - 0x10c]
physicalRuntime_004667dc:
    CALL physicalRuntimeDependency00686cb0
physicalRuntime_004667e1:
    PUSH EAX
physicalRuntime_004667e2:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_004667e5:
    CALL physicalRuntimeDependency00466878
physicalRuntime_004667ea:
    MOV EDI,dword ptr [EBP + -0x14]
physicalRuntime_004667ed:
    MOV EAX,dword ptr [EDI + 0x60]
physicalRuntime_004667f0:
    MOV EDX,dword ptr [EDI + 0x64]
physicalRuntime_004667f3:
    MOV dword ptr [EDI + 0x74],EAX
physicalRuntime_004667f6:
    MOV ECX,dword ptr [EDI + 0x68]
physicalRuntime_004667f9:
    MOV EBX,dword ptr [EDI + 0x6c]
physicalRuntime_004667fc:
    MOV dword ptr [EDI + 0x78],EDX
physicalRuntime_004667ff:
    MOV ESI,dword ptr [EDI + 0x5c]
physicalRuntime_00466802:
    MOV dword ptr [EDI + 0x7c],ECX
physicalRuntime_00466805:
    MOV dword ptr [EDI + 0x80],EBX
physicalRuntime_0046680b:
    MOV dword ptr [EDI + 0x70],ESI
physicalRuntime_0046680e:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_00466815:
    LEA ECX,[EBP - 0x10c]
physicalRuntime_0046681b:
    CALL physicalRuntimeDependency00680464
physicalRuntime_00466820:
    MOV EDI,dword ptr [EBP + -0x54]
physicalRuntime_00466823:
    MOV ESI,dword ptr [EBP + -0x50]
physicalRuntime_00466826:
    MOV EBX,dword ptr [EBP + -0x4c]
physicalRuntime_00466829:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_0046682c:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_00466833:
    MOV ESP,EBP
physicalRuntime_00466835:
    POP EBP
physicalRuntime_00466836:
    RET 0x4
physicalRuntime_00466839:
    MOV ECX,offset physicalRuntimeText009c6c34
physicalRuntime_0046683e:
    MOV EDX,0x14b
physicalRuntime_00466843:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00466848:
    PUSH offset physicalRuntimeText009c6ed4
physicalRuntime_0046684d:
    PUSH offset physicalRuntimeText009c6eb4
physicalRuntime_00466852:
    PUSH 0x14b
physicalRuntime_00466857:
    PUSH offset physicalRuntimeText009c6c34
physicalRuntime_0046685c:
    PUSH offset physicalRuntimeText009bdd44
physicalRuntime_00466861:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00466866:
    ADD ESP,0x14
physicalRuntime_00466869:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0046686c:
    MOV EBX,dword ptr [EAX + 0x9c]
physicalRuntime_00466872:
    JMP physicalRuntime_0046606e
