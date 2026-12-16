//Complete original00461f98; recovery\native\output\garage_physical_runtime_tails\function_00461f98.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00461f98:
    PUSH EDI
physicalRuntime_00461f99:
    PUSH ESI
physicalRuntime_00461f9a:
    PUSH EBP
physicalRuntime_00461f9b:
    PUSH EBX
physicalRuntime_00461f9c:
    SUB ESP,0xd8
physicalRuntime_00461fa2:
    MOV EBX,ECX
physicalRuntime_00461fa4:
    MOV ESI,dword ptr [EBX + 0x4]
physicalRuntime_00461fa7:
    MOV EDX,dword ptr [ESI]
physicalRuntime_00461fa9:
    LEA EAX,[ESP + 0x6c]
physicalRuntime_00461fad:
    PUSH EAX
physicalRuntime_00461fae:
    MOV ECX,ESI
physicalRuntime_00461fb0:
    CALL dword ptr [EDX]
physicalRuntime_00461fb2:
    MOVZX EAX,byte ptr [ESI + 0x800]
physicalRuntime_00461fb9:
    TEST EAX,EAX
physicalRuntime_00461fbb:
    JZ physicalRuntime_00461feb
physicalRuntime_00461fbd:
    LEA EAX,[ESP + 0x18]
physicalRuntime_00461fc1:
    MOV ECX,dword ptr [EBX + 0x4]
physicalRuntime_00461fc4:
    PUSH EAX
physicalRuntime_00461fc5:
    CALL physicalRuntimeDependency0048297c
physicalRuntime_00461fca:
    MOV EDX,dword ptr [EBX + 0x4]
physicalRuntime_00461fcd:
    ADD EDX,0x168
physicalRuntime_00461fd3:
    LEA EAX,[EBX + 0x8c]
physicalRuntime_00461fd9:
    PUSH EAX
physicalRuntime_00461fda:
    MOV EAX,dword ptr [ESP + 0xf0]
physicalRuntime_00461fe1:
    PUSH EAX
physicalRuntime_00461fe2:
    LEA ECX,[ESP + 0x20]
physicalRuntime_00461fe6:
    CALL physicalRuntimeDependency004152a4
physicalRuntime_00461feb:
    MOVZX EAX,byte ptr [ESI + 0x5f7]
physicalRuntime_00461ff2:
    TEST AL,0x1
physicalRuntime_00461ff4:
    JZ physicalRuntime_0046203a
physicalRuntime_00461ff6:
    MOV EDX,dword ptr [EBX + 0x4]
physicalRuntime_00461ff9:
    MOV EAX,dword ptr [EDX + 0x47c]
physicalRuntime_00461fff:
    TEST EAX,EAX
physicalRuntime_00462001:
    JZ physicalRuntime_00462580
physicalRuntime_00462007:
    MOV ECX,dword ptr [EAX + 0x54]
physicalRuntime_0046200a:
    MOV dword ptr [ESP + 0x24],ECX
physicalRuntime_0046200e:
    MOV ECX,dword ptr [EAX + 0x58]
physicalRuntime_00462011:
    MOV dword ptr [ESP + 0x28],ECX
physicalRuntime_00462015:
    MOV EAX,dword ptr [EAX + 0x5c]
physicalRuntime_00462018:
    LEA ECX,[ESP + 0x24]
physicalRuntime_0046201c:
    MOV dword ptr [ESP + 0x2c],EAX
physicalRuntime_00462020:
    ADD EDX,0x168
physicalRuntime_00462026:
    LEA EAX,[EBX + 0x94]
physicalRuntime_0046202c:
    PUSH EAX
physicalRuntime_0046202d:
    MOV EAX,dword ptr [ESP + 0xf0]
physicalRuntime_00462034:
    PUSH EAX
physicalRuntime_00462035:
    CALL physicalRuntimeDependency004188e4
physicalRuntime_0046203a:
    MOVZX EAX,byte ptr [ESI + 0x5ef]
physicalRuntime_00462041:
    TEST AL,0x1
physicalRuntime_00462043:
    JZ physicalRuntime_00462187
physicalRuntime_00462049:
    XOR ECX,ECX
physicalRuntime_0046204b:
    MOV EAX,dword ptr [ESI + 0x4b8]
physicalRuntime_00462051:
    TEST EAX,EAX
physicalRuntime_00462053:
    JLE physicalRuntime_00462187
physicalRuntime_00462059:
    LEA EDX,[ECX + ECX*0x1]
physicalRuntime_0046205c:
    ADD EDX,EDX
physicalRuntime_0046205e:
    MOV EBP,ECX
physicalRuntime_00462060:
    MOV dword ptr [ESP],EBX
physicalRuntime_00462063:
    MOV EBX,EDX
physicalRuntime_00462065:
    CMP EBP,dword ptr [ESI + 0x4cc]
physicalRuntime_0046206b:
    JZ physicalRuntime_00462079
physicalRuntime_0046206d:
    CMP EBP,dword ptr [ESI + 0x4d0]
physicalRuntime_00462073:
    JNZ physicalRuntime_00462178
physicalRuntime_00462079:
    LEA EAX,[EBP + EBP*0x4]
physicalRuntime_0046207d:
    ADD EAX,EAX
physicalRuntime_0046207f:
    ADD EAX,EAX
physicalRuntime_00462081:
    LEA EDI,[EAX + EAX*0x1]
physicalRuntime_00462084:
    ADD EDI,EDI
physicalRuntime_00462086:
    ADD EDI,EDI
physicalRuntime_00462088:
    ADD EDI,EDI
physicalRuntime_0046208a:
    SUB EDI,EAX
physicalRuntime_0046208c:
    MOV EAX,dword ptr [ESI + 0x4bc]
physicalRuntime_00462092:
    MOV dword ptr [ESP + 0x4],EAX
physicalRuntime_00462096:
    CALL physicalRuntimeDependency0050c980
physicalRuntime_0046209b:
    MOVZX EAX,AL
physicalRuntime_0046209e:
    TEST EAX,EAX
physicalRuntime_004620a0:
    JZ physicalRuntime_004620d2
physicalRuntime_004620a2:
    MOV EAX,dword ptr [ESP + 0x4]
physicalRuntime_004620a6:
    MOV EDX,ESI
physicalRuntime_004620a8:
    PUSH dword ptr [EDI + EAX*0x1 + 0x90]
physicalRuntime_004620af:
    LEA ECX,[ESP + 0x34]
physicalRuntime_004620b3:
    CALL physicalRuntimeDependency00509bbc
physicalRuntime_004620b8:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_004620bc:
    MOV EDI,dword ptr [ESP + 0x34]
physicalRuntime_004620c0:
    MOV dword ptr [ESP + 0x3c],EAX
physicalRuntime_004620c4:
    MOV EAX,dword ptr [ESP + 0x38]
physicalRuntime_004620c8:
    MOV dword ptr [ESP + 0x40],EDI
physicalRuntime_004620cc:
    MOV dword ptr [ESP + 0x44],EAX
physicalRuntime_004620d0:
    JMP physicalRuntime_00462125
physicalRuntime_004620d2:
    MOV ECX,dword ptr [ESP + 0x4]
physicalRuntime_004620d6:
    MOV EAX,dword ptr [EDI + ECX*0x1 + 0x7c]
physicalRuntime_004620da:
    MOV EDX,dword ptr [ESI + 0x1c4]
physicalRuntime_004620e0:
    ADD EAX,EAX
physicalRuntime_004620e2:
    ADD EAX,EAX
physicalRuntime_004620e4:
    ADD EAX,EAX
physicalRuntime_004620e6:
    MOV EDI,dword ptr [EDI + ECX*0x1 + 0x80]
physicalRuntime_004620ed:
    ADD EDI,EDI
physicalRuntime_004620ef:
    ADD EDI,EDI
physicalRuntime_004620f1:
    ADD EDI,EDI
physicalRuntime_004620f3:
    FLD dword ptr [EDX + EAX*0x8 + 0x20]
physicalRuntime_004620f7:
    FADD dword ptr [EDX + EDI*0x8 + 0x20]
physicalRuntime_004620fb:
    FLD dword ptr [EDX + EAX*0x8 + 0x24]
physicalRuntime_004620ff:
    FADD dword ptr [EDX + EDI*0x8 + 0x24]
physicalRuntime_00462103:
    FLD dword ptr [EDX + EAX*0x8 + 0x28]
physicalRuntime_00462107:
    FADD dword ptr [EDX + EDI*0x8 + 0x28]
physicalRuntime_0046210b:
    FLD dword ptr [physicalRuntimeConstant008fa6a4]
physicalRuntime_00462111:
    FMUL ST(3), ST(0)
physicalRuntime_00462113:
    FMUL ST(2), ST(0)
physicalRuntime_00462115:
    FMULP ST(1), ST(0)
physicalRuntime_00462117:
    FXCH ST(2)
physicalRuntime_00462119:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_0046211d:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_00462121:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00462125:
    FLD dword ptr [ESP + 0x78]
physicalRuntime_00462129:
    FCHS
physicalRuntime_0046212b:
    MOV EDI,EBX
physicalRuntime_0046212d:
    FLD dword ptr [ESP + 0x7c]
physicalRuntime_00462131:
    FCHS
physicalRuntime_00462133:
    MOV EAX,dword ptr [ESP]
physicalRuntime_00462136:
    FLD dword ptr [ESP + 0x80]
physicalRuntime_0046213d:
    FCHS
physicalRuntime_0046213f:
    FXCH ST(2)
physicalRuntime_00462141:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_00462145:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_00462149:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_0046214d:
    ADD EDI,dword ptr [EAX + 0xa0]
physicalRuntime_00462153:
    MOV EAX,dword ptr [EAX + 0x4]
physicalRuntime_00462156:
    ADD EAX,0x168
physicalRuntime_0046215b:
    PUSH EDI
physicalRuntime_0046215c:
    PUSH EAX
physicalRuntime_0046215d:
    MOV EAX,dword ptr [ESP + 0xf4]
physicalRuntime_00462164:
    PUSH EAX
physicalRuntime_00462165:
    LEA ECX,[ESP + 0x48]
physicalRuntime_00462169:
    LEA EDX,[ESP + 0x60]
physicalRuntime_0046216d:
    CALL physicalRuntimeDependency00415f24
physicalRuntime_00462172:
    MOV EAX,dword ptr [ESI + 0x4b8]
physicalRuntime_00462178:
    ADD EBX,0x4
physicalRuntime_0046217b:
    INC EBP
physicalRuntime_0046217c:
    CMP EBP,EAX
physicalRuntime_0046217e:
    JL physicalRuntime_00462065
physicalRuntime_00462184:
    MOV EBX,dword ptr [ESP]
physicalRuntime_00462187:
    MOVZX EDX,byte ptr [ESI + 0x5f4]
physicalRuntime_0046218e:
    MOVZX EAX,byte ptr [ESI + 0x5f5]
physicalRuntime_00462195:
    OR EDX,EAX
physicalRuntime_00462197:
    TEST DL,0x1
physicalRuntime_0046219a:
    JZ physicalRuntime_00462323
physicalRuntime_004621a0:
    XOR EDX,EDX
physicalRuntime_004621a2:
    CMP dword ptr [ESI + 0x4b8],0x0
physicalRuntime_004621a9:
    JLE physicalRuntime_00462323
physicalRuntime_004621af:
    LEA ECX,[EDX + EDX*0x4]
physicalRuntime_004621b2:
    ADD ECX,ECX
physicalRuntime_004621b4:
    ADD ECX,ECX
physicalRuntime_004621b6:
    LEA EAX,[ECX + ECX*0x1]
physicalRuntime_004621b9:
    ADD EAX,EAX
physicalRuntime_004621bb:
    ADD EAX,EAX
physicalRuntime_004621bd:
    ADD EAX,EAX
physicalRuntime_004621bf:
    SUB EAX,ECX
physicalRuntime_004621c1:
    LEA ECX,[EDX + EDX*0x1]
physicalRuntime_004621c4:
    ADD ECX,ECX
physicalRuntime_004621c6:
    MOV EBP,EAX
physicalRuntime_004621c8:
    MOV dword ptr [ESP + 0x8],ESI
physicalRuntime_004621cc:
    MOV ESI,EDX
physicalRuntime_004621ce:
    MOV dword ptr [ESP],EBX
physicalRuntime_004621d1:
    MOV EBX,ECX
physicalRuntime_004621d3:
    MOV EDI,dword ptr [ESP + 0x8]
physicalRuntime_004621d7:
    MOV EDI,dword ptr [EDI + 0x4bc]
physicalRuntime_004621dd:
    CALL physicalRuntimeDependency0050c980
physicalRuntime_004621e2:
    MOVZX EAX,AL
physicalRuntime_004621e5:
    TEST EAX,EAX
physicalRuntime_004621e7:
    JZ physicalRuntime_00462217
physicalRuntime_004621e9:
    PUSH dword ptr [EBP + EDI*0x1 + 0x90]
physicalRuntime_004621f0:
    LEA ECX,[ESP + 0x4c]
physicalRuntime_004621f4:
    MOV EDX,dword ptr [ESP + 0xc]
physicalRuntime_004621f8:
    CALL physicalRuntimeDependency00509bbc
physicalRuntime_004621fd:
    MOV EAX,dword ptr [ESP + 0x48]
physicalRuntime_00462201:
    MOV dword ptr [ESP + 0x60],EAX
physicalRuntime_00462205:
    MOV EAX,dword ptr [ESP + 0x4c]
physicalRuntime_00462209:
    MOV dword ptr [ESP + 0x64],EAX
physicalRuntime_0046220d:
    MOV EAX,dword ptr [ESP + 0x50]
physicalRuntime_00462211:
    MOV dword ptr [ESP + 0x68],EAX
physicalRuntime_00462215:
    JMP physicalRuntime_0046226a
physicalRuntime_00462217:
    MOV ECX,dword ptr [EBP + EDI*0x1 + 0x7c]
physicalRuntime_0046221b:
    MOV EAX,dword ptr [ESP + 0x8]
physicalRuntime_0046221f:
    MOV EAX,dword ptr [EAX + 0x1c4]
physicalRuntime_00462225:
    ADD ECX,ECX
physicalRuntime_00462227:
    ADD ECX,ECX
physicalRuntime_00462229:
    ADD ECX,ECX
physicalRuntime_0046222b:
    MOV EDX,dword ptr [EBP + EDI*0x1 + 0x80]
physicalRuntime_00462232:
    ADD EDX,EDX
physicalRuntime_00462234:
    ADD EDX,EDX
physicalRuntime_00462236:
    ADD EDX,EDX
physicalRuntime_00462238:
    FLD dword ptr [EAX + ECX*0x8 + 0x20]
physicalRuntime_0046223c:
    FADD dword ptr [EAX + EDX*0x8 + 0x20]
physicalRuntime_00462240:
    FLD dword ptr [EAX + ECX*0x8 + 0x24]
physicalRuntime_00462244:
    FADD dword ptr [EAX + EDX*0x8 + 0x24]
physicalRuntime_00462248:
    FLD dword ptr [EAX + ECX*0x8 + 0x28]
physicalRuntime_0046224c:
    FADD dword ptr [EAX + EDX*0x8 + 0x28]
physicalRuntime_00462250:
    FLD dword ptr [physicalRuntimeConstant008fa6a4]
physicalRuntime_00462256:
    FMUL ST(3), ST(0)
physicalRuntime_00462258:
    FMUL ST(2), ST(0)
physicalRuntime_0046225a:
    FMULP ST(1), ST(0)
physicalRuntime_0046225c:
    FXCH ST(2)
physicalRuntime_0046225e:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_00462262:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_00462266:
    FSTP dword ptr [ESP + 0x68]
physicalRuntime_0046226a:
    FLD dword ptr [ESP + 0x6c]
physicalRuntime_0046226e:
    MOV EAX,dword ptr [ESP + 0x6c]
physicalRuntime_00462272:
    MOV dword ptr [ESP + 0xb4],EAX
physicalRuntime_00462279:
    MOV EAX,dword ptr [ESP + 0x70]
physicalRuntime_0046227d:
    FLD dword ptr [ESP + 0x70]
physicalRuntime_00462281:
    MOV dword ptr [ESP + 0xb8],EAX
physicalRuntime_00462288:
    FLD dword ptr [ESP + 0x74]
physicalRuntime_0046228c:
    MOV EAX,dword ptr [ESP + 0x74]
physicalRuntime_00462290:
    MOV dword ptr [ESP + 0xbc],EAX
physicalRuntime_00462297:
    FLD dword ptr [EBP + EDI*0x1 + 0xf0]
physicalRuntime_0046229e:
    FCOMP dword ptr [physicalRuntimeConstant008fa6a8]
physicalRuntime_004622a4:
    FNSTSW AX
physicalRuntime_004622a6:
    SAHF
physicalRuntime_004622a7:
    JNC physicalRuntime_004622d0
physicalRuntime_004622a9:
    FXCH ST(2)
physicalRuntime_004622ab:
    FCHS
physicalRuntime_004622ad:
    FXCH ST(1)
physicalRuntime_004622af:
    FCHS
physicalRuntime_004622b1:
    FXCH ST(2)
physicalRuntime_004622b3:
    FCHS
physicalRuntime_004622b5:
    FXCH ST(1)
physicalRuntime_004622b7:
    FST dword ptr [ESP + 0xb4]
physicalRuntime_004622be:
    FXCH ST(2)
physicalRuntime_004622c0:
    FST dword ptr [ESP + 0xb8]
physicalRuntime_004622c7:
    FXCH ST(1)
physicalRuntime_004622c9:
    FST dword ptr [ESP + 0xbc]
physicalRuntime_004622d0:
    FSTP ST(0)
physicalRuntime_004622d2:
    FSTP ST(0)
physicalRuntime_004622d4:
    FSTP ST(0)
physicalRuntime_004622d6:
    MOV EAX,EBX
physicalRuntime_004622d8:
    MOV EDI,dword ptr [ESP]
physicalRuntime_004622db:
    ADD EAX,dword ptr [EDI + 0xa0]
physicalRuntime_004622e1:
    MOV EDI,dword ptr [EDI + 0x4]
physicalRuntime_004622e4:
    ADD EDI,0x168
physicalRuntime_004622ea:
    PUSH EAX
physicalRuntime_004622eb:
    PUSH EDI
physicalRuntime_004622ec:
    MOV EDI,dword ptr [ESP + 0xf4]
physicalRuntime_004622f3:
    PUSH EDI
physicalRuntime_004622f4:
    LEA ECX,[ESP + 0x6c]
physicalRuntime_004622f8:
    LEA EDX,[ESP + 0xc0]
physicalRuntime_004622ff:
    CALL physicalRuntimeDependency00416300
physicalRuntime_00462304:
    ADD EBP,0x12c
physicalRuntime_0046230a:
    ADD EBX,0x4
physicalRuntime_0046230d:
    INC ESI
physicalRuntime_0046230e:
    MOV EDI,dword ptr [ESP + 0x8]
physicalRuntime_00462312:
    CMP ESI,dword ptr [EDI + 0x4b8]
physicalRuntime_00462318:
    JL physicalRuntime_004621d3
physicalRuntime_0046231e:
    MOV ESI,EDI
physicalRuntime_00462320:
    MOV EBX,dword ptr [ESP]
physicalRuntime_00462323:
    MOVZX EAX,byte ptr [ESI + 0x5f1]
physicalRuntime_0046232a:
    TEST AL,0x1
physicalRuntime_0046232c:
    JZ physicalRuntime_00462507
physicalRuntime_00462332:
    XOR EAX,EAX
physicalRuntime_00462334:
    CMP dword ptr [EBX + 0x4c],0x0
physicalRuntime_00462338:
    JLE physicalRuntime_00462507
physicalRuntime_0046233e:
    LEA EDX,[EBX + 0x90]
physicalRuntime_00462344:
    LEA ESI,[EAX + EAX*0x1]
physicalRuntime_00462347:
    ADD ESI,ESI
physicalRuntime_00462349:
    SUB ESI,EAX
physicalRuntime_0046234b:
    ADD ESI,ESI
physicalRuntime_0046234d:
    ADD ESI,ESI
physicalRuntime_0046234f:
    ADD ESI,ESI
physicalRuntime_00462351:
    ADD ESI,ESI
physicalRuntime_00462353:
    MOV EBP,EAX
physicalRuntime_00462355:
    MOV dword ptr [ESP + 0x8],EDX
physicalRuntime_00462359:
    MOV EDI,dword ptr [ESP + 0xec]
physicalRuntime_00462360:
    MOV EAX,dword ptr [EBX + 0x50]
physicalRuntime_00462363:
    MOV EDX,dword ptr [ESI + EAX*0x1 + 0x24]
physicalRuntime_00462367:
    FLD dword ptr [ESI + EAX*0x1 + 0x24]
physicalRuntime_0046236b:
    MOV dword ptr [ESP + 0xcc],EDX
physicalRuntime_00462372:
    MOV EDX,dword ptr [ESI + EAX*0x1 + 0x28]
physicalRuntime_00462376:
    FLD dword ptr [ESI + EAX*0x1 + 0x28]
physicalRuntime_0046237a:
    MOV dword ptr [ESP + 0xd0],EDX
physicalRuntime_00462381:
    MOV EDX,dword ptr [ESI + EAX*0x1 + 0x2c]
physicalRuntime_00462385:
    FLD dword ptr [ESI + EAX*0x1 + 0x2c]
physicalRuntime_00462389:
    MOV dword ptr [ESP + 0xd4],EDX
physicalRuntime_00462390:
    FXCH ST(2)
physicalRuntime_00462392:
    FMUL dword ptr [ESP + 0x6c]
physicalRuntime_00462396:
    FADD dword ptr [ESP + 0x90]
physicalRuntime_0046239d:
    FXCH ST(1)
physicalRuntime_0046239f:
    FMUL dword ptr [ESP + 0x78]
physicalRuntime_004623a3:
    FADDP ST(1), ST(0)
physicalRuntime_004623a5:
    FXCH ST(1)
physicalRuntime_004623a7:
    FMUL dword ptr [ESP + 0x84]
physicalRuntime_004623ae:
    FADDP ST(1), ST(0)
physicalRuntime_004623b0:
    FSTP dword ptr [ESP + 0x9c]
physicalRuntime_004623b7:
    FLD dword ptr [ESP + 0x70]
physicalRuntime_004623bb:
    FMUL dword ptr [ESP + 0xcc]
physicalRuntime_004623c2:
    FADD dword ptr [ESP + 0x94]
physicalRuntime_004623c9:
    FLD dword ptr [ESP + 0x7c]
physicalRuntime_004623cd:
    FMUL dword ptr [ESP + 0xd0]
physicalRuntime_004623d4:
    FADDP ST(1), ST(0)
physicalRuntime_004623d6:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_004623dd:
    FMUL dword ptr [ESP + 0xd4]
physicalRuntime_004623e4:
    FADDP ST(1), ST(0)
physicalRuntime_004623e6:
    FSTP dword ptr [ESP + 0xa0]
physicalRuntime_004623ed:
    FLD dword ptr [ESP + 0x74]
physicalRuntime_004623f1:
    FMUL dword ptr [ESP + 0xcc]
physicalRuntime_004623f8:
    FADD dword ptr [ESP + 0x98]
physicalRuntime_004623ff:
    FLD dword ptr [ESP + 0x80]
physicalRuntime_00462406:
    FMUL dword ptr [ESP + 0xd0]
physicalRuntime_0046240d:
    FADDP ST(1), ST(0)
physicalRuntime_0046240f:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_00462416:
    FMUL dword ptr [ESP + 0xd4]
physicalRuntime_0046241d:
    FADDP ST(1), ST(0)
physicalRuntime_0046241f:
    FSTP dword ptr [ESP + 0xa4]
physicalRuntime_00462426:
    MOV EAX,dword ptr [EBX + 0x50]
physicalRuntime_00462429:
    MOV EDX,dword ptr [ESI + EAX*0x1 + 0x18]
physicalRuntime_0046242d:
    FLD dword ptr [ESI + EAX*0x1 + 0x18]
physicalRuntime_00462431:
    MOV dword ptr [ESP + 0xc0],EDX
physicalRuntime_00462438:
    MOV EDX,dword ptr [ESI + EAX*0x1 + 0x1c]
physicalRuntime_0046243c:
    FLD dword ptr [ESI + EAX*0x1 + 0x1c]
physicalRuntime_00462440:
    MOV dword ptr [ESP + 0xc4],EDX
physicalRuntime_00462447:
    MOV EDX,dword ptr [ESI + EAX*0x1 + 0x20]
physicalRuntime_0046244b:
    FLD dword ptr [ESI + EAX*0x1 + 0x20]
physicalRuntime_0046244f:
    MOV dword ptr [ESP + 0xc8],EDX
physicalRuntime_00462456:
    FXCH ST(2)
physicalRuntime_00462458:
    FMUL dword ptr [ESP + 0x6c]
physicalRuntime_0046245c:
    MOV EDX,dword ptr [ESP + 0x8]
physicalRuntime_00462460:
    FXCH ST(1)
physicalRuntime_00462462:
    FMUL dword ptr [ESP + 0x78]
physicalRuntime_00462466:
    FADDP ST(1), ST(0)
physicalRuntime_00462468:
    FXCH ST(1)
physicalRuntime_0046246a:
    FMUL dword ptr [ESP + 0x84]
physicalRuntime_00462471:
    FADDP ST(1), ST(0)
physicalRuntime_00462473:
    FSTP dword ptr [ESP + 0xa8]
physicalRuntime_0046247a:
    FLD dword ptr [ESP + 0x70]
physicalRuntime_0046247e:
    FMUL dword ptr [ESP + 0xc0]
physicalRuntime_00462485:
    FLD dword ptr [ESP + 0x7c]
physicalRuntime_00462489:
    FMUL dword ptr [ESP + 0xc4]
physicalRuntime_00462490:
    FADDP ST(1), ST(0)
physicalRuntime_00462492:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_00462499:
    FMUL dword ptr [ESP + 0xc8]
physicalRuntime_004624a0:
    FADDP ST(1), ST(0)
physicalRuntime_004624a2:
    FSTP dword ptr [ESP + 0xac]
physicalRuntime_004624a9:
    FLD dword ptr [ESP + 0x74]
physicalRuntime_004624ad:
    FMUL dword ptr [ESP + 0xc0]
physicalRuntime_004624b4:
    FLD dword ptr [ESP + 0x80]
physicalRuntime_004624bb:
    FMUL dword ptr [ESP + 0xc4]
physicalRuntime_004624c2:
    FADDP ST(1), ST(0)
physicalRuntime_004624c4:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_004624cb:
    FMUL dword ptr [ESP + 0xc8]
physicalRuntime_004624d2:
    FADDP ST(1), ST(0)
physicalRuntime_004624d4:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_004624db:
    MOV ECX,dword ptr [EBX + 0x4]
physicalRuntime_004624de:
    ADD ECX,0x168
physicalRuntime_004624e4:
    PUSH EDX
physicalRuntime_004624e5:
    PUSH ECX
physicalRuntime_004624e6:
    PUSH EDI
physicalRuntime_004624e7:
    LEA ECX,[ESP + 0xa8]
physicalRuntime_004624ee:
    LEA EDX,[ESP + 0xb4]
physicalRuntime_004624f5:
    CALL physicalRuntimeDependency00415b48
physicalRuntime_004624fa:
    ADD ESI,0x30
physicalRuntime_004624fd:
    INC EBP
physicalRuntime_004624fe:
    CMP EBP,dword ptr [EBX + 0x4c]
physicalRuntime_00462501:
    JL physicalRuntime_00462360
physicalRuntime_00462507:
    FLD dword ptr [EBX + 0x88]
physicalRuntime_0046250d:
    FADD dword ptr [ESP + 0xec]
physicalRuntime_00462514:
    FCOM dword ptr [physicalRuntimeConstant008fa6ac]
physicalRuntime_0046251a:
    FNSTSW AX
physicalRuntime_0046251c:
    SAHF
physicalRuntime_0046251d:
    JBE physicalRuntime_0046252d
physicalRuntime_0046251f:
    FSTP ST(0)
physicalRuntime_00462521:
    MOV dword ptr [EBX + 0x88],0x0
physicalRuntime_0046252b:
    JMP physicalRuntime_00462533
physicalRuntime_0046252d:
    FSTP dword ptr [EBX + 0x88]
physicalRuntime_00462533:
    XOR ECX,ECX
physicalRuntime_00462535:
    MOV EDX,dword ptr [EBX + 0x14]
physicalRuntime_00462538:
    TEST EDX,EDX
physicalRuntime_0046253a:
    JLE physicalRuntime_00462573
physicalRuntime_0046253c:
    FLD dword ptr [physicalRuntimeConstant008fa6a8]
physicalRuntime_00462542:
    FLD dword ptr [ESP + 0xec]
physicalRuntime_00462549:
    MOV ESI,dword ptr [EBX + 0x18]
physicalRuntime_0046254c:
    MOV ESI,dword ptr [ESI + ECX*0x4]
physicalRuntime_0046254f:
    FLD dword ptr [ESI + 0x38]
physicalRuntime_00462552:
    FCOM ST(2)
physicalRuntime_00462554:
    FNSTSW AX
physicalRuntime_00462556:
    SAHF
physicalRuntime_00462557:
    JBE physicalRuntime_00462568
physicalRuntime_00462559:
    FLD ST(1)
physicalRuntime_0046255b:
    FCHS
physicalRuntime_0046255d:
    FMUL dword ptr [ESI + 0x3c]
physicalRuntime_00462560:
    FADDP ST(1), ST(0)
physicalRuntime_00462562:
    FST dword ptr [ESI + 0x38]
physicalRuntime_00462565:
    MOV EDX,dword ptr [EBX + 0x14]
physicalRuntime_00462568:
    FSTP ST(0)
physicalRuntime_0046256a:
    INC ECX
physicalRuntime_0046256b:
    CMP ECX,EDX
physicalRuntime_0046256d:
    JL physicalRuntime_00462549
physicalRuntime_0046256f:
    FSTP ST(1)
physicalRuntime_00462571:
    FSTP ST(0)
physicalRuntime_00462573:
    ADD ESP,0xd8
physicalRuntime_00462579:
    POP EBX
physicalRuntime_0046257a:
    POP EBP
physicalRuntime_0046257b:
    POP ESI
physicalRuntime_0046257c:
    POP EDI
physicalRuntime_0046257d:
    RET 0x4
physicalRuntime_00462580:
    LEA EAX,[ESP + 0xc]
physicalRuntime_00462584:
    MOV ECX,EDX
physicalRuntime_00462586:
    PUSH EAX
physicalRuntime_00462587:
    CALL physicalRuntimeDependency0048297c
physicalRuntime_0046258c:
    LEA ECX,[ESP + 0xc]
physicalRuntime_00462590:
    MOV EDX,dword ptr [EBX + 0x4]
physicalRuntime_00462593:
    JMP physicalRuntime_00462020
