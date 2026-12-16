//Complete original0046517c; recovery\native\output\garage_physical_contacts_car_network_and_visibility\function_0046517c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0046517c:
    PUSH EDI
physicalRuntime_0046517d:
    PUSH ESI
physicalRuntime_0046517e:
    SUB ESP,0x20
physicalRuntime_00465181:
    MOV EDI,ECX
physicalRuntime_00465183:
    MOV ESI,dword ptr [EDI + 0x4]
physicalRuntime_00465186:
    MOVZX EAX,byte ptr [ESI + 0x5f2]
physicalRuntime_0046518d:
    TEST AL,0x1
physicalRuntime_0046518f:
    FLD dword ptr [physicalRuntimeConstant008fa724]
physicalRuntime_00465195:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_00465199:
    JNZ physicalRuntime_00465299
physicalRuntime_0046519f:
    FLD dword ptr [physicalRuntimeConstant008fa72c]
physicalRuntime_004651a5:
    FLD dword ptr [EDI + 0x130]
physicalRuntime_004651ab:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004651af:
    FMUL ST(1), ST(0)
physicalRuntime_004651b1:
    FLD dword ptr [EDI + 0x134]
physicalRuntime_004651b7:
    FMUL st(0), ST(1)
physicalRuntime_004651b9:
    FLD dword ptr [EDI + 0x138]
physicalRuntime_004651bf:
    FMUL st(0), ST(2)
physicalRuntime_004651c1:
    FLD dword ptr [EDI + 0x13c]
physicalRuntime_004651c7:
    FMULP ST(3), ST(0)
physicalRuntime_004651c9:
    FXCH ST(2)
physicalRuntime_004651cb:
    FADD st(0), ST(4)
physicalRuntime_004651cd:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_004651d1:
    MOV EDX,dword ptr [ESP + 0x10]
physicalRuntime_004651d5:
    CMP EDX,0x40000000
physicalRuntime_004651db:
    JC physicalRuntime_004651e4
physicalRuntime_004651dd:
    MOV EDX,0xff
physicalRuntime_004651e2:
    JMP physicalRuntime_004651f6
physicalRuntime_004651e4:
    CMP EDX,0x3f800000
physicalRuntime_004651ea:
    JA physicalRuntime_004651f0
physicalRuntime_004651ec:
    XOR EDX,EDX
physicalRuntime_004651ee:
    JMP physicalRuntime_004651f6
physicalRuntime_004651f0:
    SHR EDX,0xf
physicalRuntime_004651f3:
    MOVZX EDX,DL
physicalRuntime_004651f6:
    FXCH ST(2)
physicalRuntime_004651f8:
    FADD st(0), ST(3)
physicalRuntime_004651fa:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_004651fe:
    MOV EAX,dword ptr [ESP + 0xc]
physicalRuntime_00465202:
    CMP EAX,0x40000000
physicalRuntime_00465207:
    JC physicalRuntime_00465210
physicalRuntime_00465209:
    MOV EAX,0xff
physicalRuntime_0046520e:
    JMP physicalRuntime_00465221
physicalRuntime_00465210:
    CMP EAX,0x3f800000
physicalRuntime_00465215:
    JA physicalRuntime_0046521b
physicalRuntime_00465217:
    XOR EAX,EAX
physicalRuntime_00465219:
    JMP physicalRuntime_00465221
physicalRuntime_0046521b:
    SHR EAX,0xf
physicalRuntime_0046521e:
    MOVZX EAX,AL
physicalRuntime_00465221:
    FXCH ST(1)
physicalRuntime_00465223:
    FADD st(0), ST(2)
physicalRuntime_00465225:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_00465229:
    MOV ECX,dword ptr [ESP + 0x8]
physicalRuntime_0046522d:
    CMP ECX,0x40000000
physicalRuntime_00465233:
    JC physicalRuntime_0046523c
physicalRuntime_00465235:
    MOV ECX,0xff
physicalRuntime_0046523a:
    JMP physicalRuntime_0046524e
physicalRuntime_0046523c:
    CMP ECX,0x3f800000
physicalRuntime_00465242:
    JA physicalRuntime_00465248
physicalRuntime_00465244:
    XOR ECX,ECX
physicalRuntime_00465246:
    JMP physicalRuntime_0046524e
physicalRuntime_00465248:
    SHR ECX,0xf
physicalRuntime_0046524b:
    MOVZX ECX,CL
physicalRuntime_0046524e:
    FADDP ST(1), ST(0)
physicalRuntime_00465250:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_00465254:
    MOV ESI,dword ptr [ESP + 0x4]
physicalRuntime_00465258:
    CMP ESI,0x40000000
physicalRuntime_0046525e:
    JC physicalRuntime_00465267
physicalRuntime_00465260:
    MOV ESI,0xff
physicalRuntime_00465265:
    JMP physicalRuntime_0046527c
physicalRuntime_00465267:
    CMP ESI,0x3f800000
physicalRuntime_0046526d:
    JA physicalRuntime_00465273
physicalRuntime_0046526f:
    XOR ESI,ESI
physicalRuntime_00465271:
    JMP physicalRuntime_0046527c
physicalRuntime_00465273:
    SHR ESI,0xf
physicalRuntime_00465276:
    AND ESI,0xff
physicalRuntime_0046527c:
    SHL EDX,0x18
physicalRuntime_0046527f:
    SHL EAX,0x10
physicalRuntime_00465282:
    OR EDX,EAX
physicalRuntime_00465284:
    SHL ECX,0x8
physicalRuntime_00465287:
    OR EDX,ECX
physicalRuntime_00465289:
    OR EDX,ESI
physicalRuntime_0046528b:
    MOV EAX,dword ptr [ESP + 0x2c]
physicalRuntime_0046528f:
    MOV dword ptr [EAX],EDX
physicalRuntime_00465291:
    ADD ESP,0x20
physicalRuntime_00465294:
    POP ESI
physicalRuntime_00465295:
    POP EDI
physicalRuntime_00465296:
    RET 0x8
physicalRuntime_00465299:
    MOV EDX,dword ptr [ESP + 0x30]
physicalRuntime_0046529d:
    FLD dword ptr [EDX + 0x10]
physicalRuntime_004652a0:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004652a4:
    FCOM ST(1)
physicalRuntime_004652a6:
    FNSTSW AX
physicalRuntime_004652a8:
    SAHF
physicalRuntime_004652a9:
    FXCH ST(1)
physicalRuntime_004652ab:
    JA physicalRuntime_004652af
physicalRuntime_004652ad:
    FST ST(1)
physicalRuntime_004652af:
    FSTP ST(0)
physicalRuntime_004652b1:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_004652b5:
    CALL physicalRuntimeDependency0050c980
physicalRuntime_004652ba:
    MOVZX EAX,AL
physicalRuntime_004652bd:
    TEST EAX,EAX
physicalRuntime_004652bf:
    JNZ physicalRuntime_004652c9
physicalRuntime_004652c1:
    FLD dword ptr [ESI + 0x848]
physicalRuntime_004652c7:
    JMP physicalRuntime_004652dc
physicalRuntime_004652c9:
    CALL physicalRuntimeDependency00793d3c
physicalRuntime_004652ce:
    MOV dword ptr [ESP + 0x14],EAX
physicalRuntime_004652d2:
    FILD dword ptr [ESP + 0x14]
physicalRuntime_004652d6:
    FMUL dword ptr [physicalRuntimeConstant008fa728]
physicalRuntime_004652dc:
    FMUL dword ptr [EDI + 0x140]
physicalRuntime_004652e2:
    FSTP dword ptr [ESP]
physicalRuntime_004652e5:
    CALL physicalRuntimeDependency007abc50
physicalRuntime_004652ea:
    FLD dword ptr [physicalRuntimeConstant008fa72c]
physicalRuntime_004652f0:
    FSUBR ST(1), ST(0)
physicalRuntime_004652f2:
    FXCH ST(1)
physicalRuntime_004652f4:
    FMUL dword ptr [physicalRuntimeConstant008fa730]
physicalRuntime_004652fa:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004652fe:
    FMULP ST(1), ST(0)
physicalRuntime_00465300:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_00465304:
    JMP physicalRuntime_004651a5
