//Complete original007daff0; recovery\native\output\garage_physical_runtime_sound_and_ground_closure\function_007daff0.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_007daff0:
    PUSH EDI
physicalRuntime_007daff1:
    PUSH ESI
physicalRuntime_007daff2:
    PUSH EBP
physicalRuntime_007daff3:
    PUSH EBX
physicalRuntime_007daff4:
    SUB ESP,0x48
physicalRuntime_007daff7:
    MOV EBX,ECX
physicalRuntime_007daff9:
    MOV ESI,dword ptr [ESP + 0x5c]
physicalRuntime_007daffd:
    MOV EBP,dword ptr [ESP + 0x60]
physicalRuntime_007db001:
    TEST ESI,ESI
physicalRuntime_007db003:
    JZ physicalRuntime_007db650
physicalRuntime_007db009:
    FLD dword ptr [EBX + 0x2c]
physicalRuntime_007db00c:
    FLD dword ptr [EBX + 0x38]
physicalRuntime_007db00f:
    FCOM ST(1)
physicalRuntime_007db011:
    FNSTSW AX
physicalRuntime_007db013:
    SAHF
physicalRuntime_007db014:
    JC physicalRuntime_007db02c
physicalRuntime_007db016:
    FLD dword ptr [EBX + 0x30]
physicalRuntime_007db019:
    FCOMP dword ptr [EBX + 0x3c]
physicalRuntime_007db01c:
    FNSTSW AX
physicalRuntime_007db01e:
    SAHF
physicalRuntime_007db01f:
    JA physicalRuntime_007db02c
physicalRuntime_007db021:
    FLD dword ptr [EBX + 0x34]
physicalRuntime_007db024:
    FCOMP dword ptr [EBX + 0x40]
physicalRuntime_007db027:
    FNSTSW AX
physicalRuntime_007db029:
    SAHF
physicalRuntime_007db02a:
    JBE physicalRuntime_007db033
physicalRuntime_007db02c:
    MOV EAX,0x1
physicalRuntime_007db031:
    JMP physicalRuntime_007db035
physicalRuntime_007db033:
    XOR EAX,EAX
physicalRuntime_007db035:
    TEST EAX,EAX
physicalRuntime_007db037:
    JNZ physicalRuntime_007db098
physicalRuntime_007db039:
    FXCH ST(1)
physicalRuntime_007db03b:
    FCOMP dword ptr [EBP + 0xc]
physicalRuntime_007db03e:
    FNSTSW AX
physicalRuntime_007db040:
    SAHF
physicalRuntime_007db041:
    JA physicalRuntime_007db092
physicalRuntime_007db043:
    FCOMP dword ptr [EBP]
physicalRuntime_007db046:
    FNSTSW AX
physicalRuntime_007db048:
    SAHF
physicalRuntime_007db049:
    JC physicalRuntime_007db08e
physicalRuntime_007db04b:
    FLD dword ptr [EBX + 0x30]
physicalRuntime_007db04e:
    FCOMP dword ptr [EBP + 0x10]
physicalRuntime_007db051:
    FNSTSW AX
physicalRuntime_007db053:
    SAHF
physicalRuntime_007db054:
    JA physicalRuntime_007db08a
physicalRuntime_007db056:
    FLD dword ptr [EBX + 0x3c]
physicalRuntime_007db059:
    FCOMP dword ptr [EBP + 0x4]
physicalRuntime_007db05c:
    FNSTSW AX
physicalRuntime_007db05e:
    SAHF
physicalRuntime_007db05f:
    JC physicalRuntime_007db086
physicalRuntime_007db061:
    FLD dword ptr [EBX + 0x34]
physicalRuntime_007db064:
    FCOMP dword ptr [EBP + 0x14]
physicalRuntime_007db067:
    FNSTSW AX
physicalRuntime_007db069:
    SAHF
physicalRuntime_007db06a:
    JA physicalRuntime_007db082
physicalRuntime_007db06c:
    FLD dword ptr [EBX + 0x40]
physicalRuntime_007db06f:
    FCOMP dword ptr [EBP + 0x8]
physicalRuntime_007db072:
    FNSTSW AX
physicalRuntime_007db074:
    SAHF
physicalRuntime_007db075:
    JNC physicalRuntime_007db07b
physicalRuntime_007db077:
    XOR EAX,EAX
physicalRuntime_007db079:
    JMP physicalRuntime_007db09e
physicalRuntime_007db07b:
    MOV EAX,0x1
physicalRuntime_007db080:
    JMP physicalRuntime_007db09e
physicalRuntime_007db082:
    XOR EAX,EAX
physicalRuntime_007db084:
    JMP physicalRuntime_007db09e
physicalRuntime_007db086:
    XOR EAX,EAX
physicalRuntime_007db088:
    JMP physicalRuntime_007db09e
physicalRuntime_007db08a:
    XOR EAX,EAX
physicalRuntime_007db08c:
    JMP physicalRuntime_007db09e
physicalRuntime_007db08e:
    XOR EAX,EAX
physicalRuntime_007db090:
    JMP physicalRuntime_007db09e
physicalRuntime_007db092:
    FSTP ST(0)
physicalRuntime_007db094:
    XOR EAX,EAX
physicalRuntime_007db096:
    JMP physicalRuntime_007db09e
physicalRuntime_007db098:
    FSTP ST(1)
physicalRuntime_007db09a:
    FSTP ST(0)
physicalRuntime_007db09c:
    XOR EAX,EAX
physicalRuntime_007db09e:
    TEST EAX,EAX
physicalRuntime_007db0a0:
    JNZ physicalRuntime_007db15f
physicalRuntime_007db0a6:
    FLD dword ptr [EBP]
physicalRuntime_007db0a9:
    FCOM dword ptr [EBP + 0xc]
physicalRuntime_007db0ac:
    FNSTSW AX
physicalRuntime_007db0ae:
    SAHF
physicalRuntime_007db0af:
    JA physicalRuntime_007db0c7
physicalRuntime_007db0b1:
    FLD dword ptr [EBP + 0x4]
physicalRuntime_007db0b4:
    FCOMP dword ptr [EBP + 0x10]
physicalRuntime_007db0b7:
    FNSTSW AX
physicalRuntime_007db0b9:
    SAHF
physicalRuntime_007db0ba:
    JA physicalRuntime_007db0c7
physicalRuntime_007db0bc:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_007db0bf:
    FCOMP dword ptr [EBP + 0x14]
physicalRuntime_007db0c2:
    FNSTSW AX
physicalRuntime_007db0c4:
    SAHF
physicalRuntime_007db0c5:
    JBE physicalRuntime_007db0ce
physicalRuntime_007db0c7:
    MOV EAX,0x1
physicalRuntime_007db0cc:
    JMP physicalRuntime_007db0d0
physicalRuntime_007db0ce:
    XOR EAX,EAX
physicalRuntime_007db0d0:
    TEST EAX,EAX
physicalRuntime_007db0d2:
    JNZ physicalRuntime_007db149
physicalRuntime_007db0d4:
    FLD dword ptr [ESI + 0x8]
physicalRuntime_007db0d7:
    FCOM ST(1)
physicalRuntime_007db0d9:
    FNSTSW AX
physicalRuntime_007db0db:
    SAHF
physicalRuntime_007db0dc:
    JA physicalRuntime_007db0e0
physicalRuntime_007db0de:
    FST ST(1)
physicalRuntime_007db0e0:
    FSTP ST(0)
physicalRuntime_007db0e2:
    FSTP dword ptr [ESI + 0x8]
physicalRuntime_007db0e5:
    FLD dword ptr [EBP + 0xc]
physicalRuntime_007db0e8:
    FLD dword ptr [ESI + 0x14]
physicalRuntime_007db0eb:
    FCOM ST(1)
physicalRuntime_007db0ed:
    FNSTSW AX
physicalRuntime_007db0ef:
    SAHF
physicalRuntime_007db0f0:
    JC physicalRuntime_007db0f4
physicalRuntime_007db0f2:
    FST ST(1)
physicalRuntime_007db0f4:
    FSTP ST(0)
physicalRuntime_007db0f6:
    FSTP dword ptr [ESI + 0x14]
physicalRuntime_007db0f9:
    FLD dword ptr [EBP + 0x4]
physicalRuntime_007db0fc:
    FLD dword ptr [ESI + 0xc]
physicalRuntime_007db0ff:
    FCOM ST(1)
physicalRuntime_007db101:
    FNSTSW AX
physicalRuntime_007db103:
    SAHF
physicalRuntime_007db104:
    JA physicalRuntime_007db108
physicalRuntime_007db106:
    FST ST(1)
physicalRuntime_007db108:
    FSTP ST(0)
physicalRuntime_007db10a:
    FSTP dword ptr [ESI + 0xc]
physicalRuntime_007db10d:
    FLD dword ptr [EBP + 0x10]
physicalRuntime_007db110:
    FLD dword ptr [ESI + 0x18]
physicalRuntime_007db113:
    FCOM ST(1)
physicalRuntime_007db115:
    FNSTSW AX
physicalRuntime_007db117:
    SAHF
physicalRuntime_007db118:
    JC physicalRuntime_007db11c
physicalRuntime_007db11a:
    FST ST(1)
physicalRuntime_007db11c:
    FSTP ST(0)
physicalRuntime_007db11e:
    FSTP dword ptr [ESI + 0x18]
physicalRuntime_007db121:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_007db124:
    FLD dword ptr [ESI + 0x10]
physicalRuntime_007db127:
    FCOM ST(1)
physicalRuntime_007db129:
    FNSTSW AX
physicalRuntime_007db12b:
    SAHF
physicalRuntime_007db12c:
    JA physicalRuntime_007db130
physicalRuntime_007db12e:
    FST ST(1)
physicalRuntime_007db130:
    FSTP ST(0)
physicalRuntime_007db132:
    FSTP dword ptr [ESI + 0x10]
physicalRuntime_007db135:
    FLD dword ptr [EBP + 0x14]
physicalRuntime_007db138:
    FLD dword ptr [ESI + 0x1c]
physicalRuntime_007db13b:
    FCOM ST(1)
physicalRuntime_007db13d:
    FNSTSW AX
physicalRuntime_007db13f:
    SAHF
physicalRuntime_007db140:
    JC physicalRuntime_007db144
physicalRuntime_007db142:
    FST ST(1)
physicalRuntime_007db144:
    FSTP ST(0)
physicalRuntime_007db146:
    FST dword ptr [ESI + 0x1c]
physicalRuntime_007db149:
    FSTP ST(0)
physicalRuntime_007db14b:
    CMP dword ptr [ESI + 0x40],0x0
physicalRuntime_007db14f:
    JL physicalRuntime_007db65a
physicalRuntime_007db155:
    ADD ESP,0x48
physicalRuntime_007db158:
    POP EBX
physicalRuntime_007db159:
    POP EBP
physicalRuntime_007db15a:
    POP ESI
physicalRuntime_007db15b:
    POP EDI
physicalRuntime_007db15c:
    RET 0x8
physicalRuntime_007db15f:
    FLD dword ptr [ESI + 0x8]
physicalRuntime_007db162:
    FCOMP dword ptr [ESI + 0x14]
physicalRuntime_007db165:
    FNSTSW AX
physicalRuntime_007db167:
    SAHF
physicalRuntime_007db168:
    JA physicalRuntime_007db180
physicalRuntime_007db16a:
    FLD dword ptr [ESI + 0xc]
physicalRuntime_007db16d:
    FCOMP dword ptr [ESI + 0x18]
physicalRuntime_007db170:
    FNSTSW AX
physicalRuntime_007db172:
    SAHF
physicalRuntime_007db173:
    JA physicalRuntime_007db180
physicalRuntime_007db175:
    FLD dword ptr [ESI + 0x10]
physicalRuntime_007db178:
    FCOMP dword ptr [ESI + 0x1c]
physicalRuntime_007db17b:
    FNSTSW AX
physicalRuntime_007db17d:
    SAHF
physicalRuntime_007db17e:
    JBE physicalRuntime_007db187
physicalRuntime_007db180:
    MOV EAX,0x1
physicalRuntime_007db185:
    JMP physicalRuntime_007db189
physicalRuntime_007db187:
    XOR EAX,EAX
physicalRuntime_007db189:
    TEST EAX,EAX
physicalRuntime_007db18b:
    JNZ physicalRuntime_007db25a
physicalRuntime_007db191:
    FLD dword ptr [EBP]
physicalRuntime_007db194:
    FCOM dword ptr [ESI + 0x8]
physicalRuntime_007db197:
    FNSTSW AX
physicalRuntime_007db199:
    SAHF
physicalRuntime_007db19a:
    JC physicalRuntime_007db249
physicalRuntime_007db1a0:
    FLD dword ptr [EBP + 0xc]
physicalRuntime_007db1a3:
    FCOM dword ptr [ESI + 0x14]
physicalRuntime_007db1a6:
    FNSTSW AX
physicalRuntime_007db1a8:
    SAHF
physicalRuntime_007db1a9:
    JA physicalRuntime_007db233
physicalRuntime_007db1af:
    FLD dword ptr [EBP + 0x4]
physicalRuntime_007db1b2:
    FCOM dword ptr [ESI + 0xc]
physicalRuntime_007db1b5:
    FNSTSW AX
physicalRuntime_007db1b7:
    SAHF
physicalRuntime_007db1b8:
    JC physicalRuntime_007db220
physicalRuntime_007db1ba:
    FLD dword ptr [EBP + 0x10]
physicalRuntime_007db1bd:
    FCOM dword ptr [ESI + 0x18]
physicalRuntime_007db1c0:
    FNSTSW AX
physicalRuntime_007db1c2:
    SAHF
physicalRuntime_007db1c3:
    JA physicalRuntime_007db20e
physicalRuntime_007db1c5:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_007db1c8:
    FCOM dword ptr [ESI + 0x10]
physicalRuntime_007db1cb:
    FNSTSW AX
physicalRuntime_007db1cd:
    SAHF
physicalRuntime_007db1ce:
    JC physicalRuntime_007db1ff
physicalRuntime_007db1d0:
    FLD dword ptr [EBP + 0x14]
physicalRuntime_007db1d3:
    FCOM dword ptr [ESI + 0x1c]
physicalRuntime_007db1d6:
    FNSTSW AX
physicalRuntime_007db1d8:
    SAHF
physicalRuntime_007db1d9:
    FXCH ST(1)
physicalRuntime_007db1db:
    FXCH ST(3)
physicalRuntime_007db1dd:
    FXCH ST(4)
physicalRuntime_007db1df:
    FXCH ST(2)
physicalRuntime_007db1e1:
    FXCH ST(1)
physicalRuntime_007db1e3:
    JA physicalRuntime_007db26c
physicalRuntime_007db1e9:
    FSTP ST(3)
physicalRuntime_007db1eb:
    FSTP ST(3)
physicalRuntime_007db1ed:
    FSTP ST(3)
physicalRuntime_007db1ef:
    FSTP ST(0)
physicalRuntime_007db1f1:
    FSTP ST(1)
physicalRuntime_007db1f3:
    FSTP ST(0)
physicalRuntime_007db1f5:
    ADD ESP,0x48
physicalRuntime_007db1f8:
    POP EBX
physicalRuntime_007db1f9:
    POP EBP
physicalRuntime_007db1fa:
    POP ESI
physicalRuntime_007db1fb:
    POP EDI
physicalRuntime_007db1fc:
    RET 0x8
physicalRuntime_007db1ff:
    FLD dword ptr [EBP + 0x14]
physicalRuntime_007db202:
    FXCH ST(1)
physicalRuntime_007db204:
    FXCH ST(3)
physicalRuntime_007db206:
    FXCH ST(4)
physicalRuntime_007db208:
    FXCH ST(2)
physicalRuntime_007db20a:
    FXCH ST(1)
physicalRuntime_007db20c:
    JMP physicalRuntime_007db26c
physicalRuntime_007db20e:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_007db211:
    FLD dword ptr [EBP + 0x14]
physicalRuntime_007db214:
    FXCH ST(1)
physicalRuntime_007db216:
    FXCH ST(3)
physicalRuntime_007db218:
    FXCH ST(4)
physicalRuntime_007db21a:
    FXCH ST(2)
physicalRuntime_007db21c:
    FXCH ST(1)
physicalRuntime_007db21e:
    JMP physicalRuntime_007db26c
physicalRuntime_007db220:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_007db223:
    FLD dword ptr [EBP + 0x10]
physicalRuntime_007db226:
    FLD dword ptr [EBP + 0x14]
physicalRuntime_007db229:
    FXCH ST(2)
physicalRuntime_007db22b:
    FXCH ST(3)
physicalRuntime_007db22d:
    FXCH ST(4)
physicalRuntime_007db22f:
    FXCH ST(2)
physicalRuntime_007db231:
    JMP physicalRuntime_007db26c
physicalRuntime_007db233:
    FLD dword ptr [EBP + 0x4]
physicalRuntime_007db236:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_007db239:
    FLD dword ptr [EBP + 0x10]
physicalRuntime_007db23c:
    FLD dword ptr [EBP + 0x14]
physicalRuntime_007db23f:
    FXCH ST(2)
physicalRuntime_007db241:
    FXCH ST(3)
physicalRuntime_007db243:
    FXCH ST(4)
physicalRuntime_007db245:
    FXCH ST(2)
physicalRuntime_007db247:
    JMP physicalRuntime_007db26c
physicalRuntime_007db249:
    FLD dword ptr [EBP + 0x4]
physicalRuntime_007db24c:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_007db24f:
    FLD dword ptr [EBP + 0xc]
physicalRuntime_007db252:
    FLD dword ptr [EBP + 0x10]
physicalRuntime_007db255:
    FLD dword ptr [EBP + 0x14]
physicalRuntime_007db258:
    JMP physicalRuntime_007db26c
physicalRuntime_007db25a:
    FLD dword ptr [EBP]
physicalRuntime_007db25d:
    FLD dword ptr [EBP + 0x4]
physicalRuntime_007db260:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_007db263:
    FLD dword ptr [EBP + 0xc]
physicalRuntime_007db266:
    FLD dword ptr [EBP + 0x10]
physicalRuntime_007db269:
    FLD dword ptr [EBP + 0x14]
physicalRuntime_007db26c:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_007db270:
    FLD dword ptr [EBX + 0x58]
physicalRuntime_007db273:
    FDIV ST(5), ST(0)
physicalRuntime_007db275:
    FDIVP ST(2), ST(0)
physicalRuntime_007db277:
    FLD dword ptr [EBX + 0x5c]
physicalRuntime_007db27a:
    FDIV ST(4), ST(0)
physicalRuntime_007db27c:
    FDIVP ST(1), ST(0)
physicalRuntime_007db27e:
    FLD dword ptr [EBX + 0x60]
physicalRuntime_007db281:
    FDIV ST(3), ST(0)
physicalRuntime_007db283:
    FXCH ST(5)
physicalRuntime_007db285:
    FNSTCW word ptr [ESP]
physicalRuntime_007db288:
    MOVZX EAX,word ptr [ESP]
physicalRuntime_007db28c:
    AND EAX,0xfffff3ff
physicalRuntime_007db291:
    OR EAX,0x400
physicalRuntime_007db296:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_007db29a:
    FLDCW word ptr [ESP + 0x8]
physicalRuntime_007db29e:
    FISTP dword ptr [ESP + 0x10]
physicalRuntime_007db2a2:
    FLDCW word ptr [ESP]
physicalRuntime_007db2a5:
    MOV EDX,dword ptr [ESP + 0x10]
physicalRuntime_007db2a9:
    FXCH ST(3)
physicalRuntime_007db2ab:
    FNSTCW word ptr [ESP]
physicalRuntime_007db2ae:
    MOVZX EAX,word ptr [ESP]
physicalRuntime_007db2b2:
    AND EAX,0xfffff3ff
physicalRuntime_007db2b7:
    OR EAX,0x400
physicalRuntime_007db2bc:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_007db2c0:
    FLDCW word ptr [ESP + 0x8]
physicalRuntime_007db2c4:
    FISTP dword ptr [ESP + 0x10]
physicalRuntime_007db2c8:
    FLDCW word ptr [ESP]
physicalRuntime_007db2cb:
    MOV EBP,dword ptr [ESP + 0x10]
physicalRuntime_007db2cf:
    FXCH ST(1)
physicalRuntime_007db2d1:
    FNSTCW word ptr [ESP]
physicalRuntime_007db2d4:
    MOVZX EAX,word ptr [ESP]
physicalRuntime_007db2d8:
    AND EAX,0xfffff3ff
physicalRuntime_007db2dd:
    OR EAX,0x400
physicalRuntime_007db2e2:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_007db2e6:
    FLDCW word ptr [ESP + 0x8]
physicalRuntime_007db2ea:
    FISTP dword ptr [ESP + 0x10]
physicalRuntime_007db2ee:
    FLDCW word ptr [ESP]
physicalRuntime_007db2f1:
    MOV ESI,dword ptr [ESP + 0x10]
physicalRuntime_007db2f5:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_007db2f9:
    FDIVRP ST(3), ST(0)
physicalRuntime_007db2fb:
    FNSTCW word ptr [ESP]
physicalRuntime_007db2fe:
    MOVZX EAX,word ptr [ESP]
physicalRuntime_007db302:
    AND EAX,0xfffff3ff
physicalRuntime_007db307:
    OR EAX,0x400
physicalRuntime_007db30c:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_007db310:
    FLDCW word ptr [ESP + 0x8]
physicalRuntime_007db314:
    FISTP dword ptr [ESP + 0x10]
physicalRuntime_007db318:
    FLDCW word ptr [ESP]
physicalRuntime_007db31b:
    MOV EDI,dword ptr [ESP + 0x10]
physicalRuntime_007db31f:
    FNSTCW word ptr [ESP]
physicalRuntime_007db322:
    MOVZX EAX,word ptr [ESP]
physicalRuntime_007db326:
    AND EAX,0xfffff3ff
physicalRuntime_007db32b:
    OR EAX,0x400
physicalRuntime_007db330:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_007db334:
    FLDCW word ptr [ESP + 0x8]
physicalRuntime_007db338:
    FISTP dword ptr [ESP + 0x10]
physicalRuntime_007db33c:
    FLDCW word ptr [ESP]
physicalRuntime_007db33f:
    MOV ECX,dword ptr [ESP + 0x10]
physicalRuntime_007db343:
    FNSTCW word ptr [ESP]
physicalRuntime_007db346:
    MOVZX EAX,word ptr [ESP]
physicalRuntime_007db34a:
    AND EAX,0xfffff3ff
physicalRuntime_007db34f:
    OR EAX,0x400
physicalRuntime_007db354:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_007db358:
    FLDCW word ptr [ESP + 0x8]
physicalRuntime_007db35c:
    FISTP dword ptr [ESP + 0x10]
physicalRuntime_007db360:
    FLDCW word ptr [ESP]
physicalRuntime_007db363:
    MOV EAX,dword ptr [EBX + 0x64]
physicalRuntime_007db366:
    CMP EAX,EDX
physicalRuntime_007db368:
    JG physicalRuntime_007db36c
physicalRuntime_007db36a:
    MOV EAX,EDX
physicalRuntime_007db36c:
    MOV EDX,dword ptr [EBX + 0x78]
physicalRuntime_007db36f:
    MOV dword ptr [ESP + 0x18],EAX
physicalRuntime_007db373:
    MOV EAX,dword ptr [EBX + 0x68]
physicalRuntime_007db376:
    CMP EAX,EBP
physicalRuntime_007db378:
    JG physicalRuntime_007db37c
physicalRuntime_007db37a:
    MOV EAX,EBP
physicalRuntime_007db37c:
    MOV EBP,dword ptr [ESP + 0x60]
physicalRuntime_007db380:
    MOV dword ptr [ESP + 0x1c],EAX
physicalRuntime_007db384:
    MOV EAX,dword ptr [EBX + 0x6c]
physicalRuntime_007db387:
    CMP EAX,ESI
physicalRuntime_007db389:
    JG physicalRuntime_007db38d
physicalRuntime_007db38b:
    MOV EAX,ESI
physicalRuntime_007db38d:
    MOV dword ptr [ESP + 0x2c],EAX
physicalRuntime_007db391:
    MOV EAX,dword ptr [EBX + 0x70]
physicalRuntime_007db394:
    CMP EAX,EDI
physicalRuntime_007db396:
    JL physicalRuntime_007db39a
physicalRuntime_007db398:
    MOV EAX,EDI
physicalRuntime_007db39a:
    MOV dword ptr [ESP + 0x34],EAX
physicalRuntime_007db39e:
    MOV EAX,dword ptr [EBX + 0x74]
physicalRuntime_007db3a1:
    CMP EAX,ECX
physicalRuntime_007db3a3:
    JL physicalRuntime_007db3a7
physicalRuntime_007db3a5:
    MOV EAX,ECX
physicalRuntime_007db3a7:
    MOV ECX,EBX
physicalRuntime_007db3a9:
    MOV dword ptr [ESP + 0x20],EAX
physicalRuntime_007db3ad:
    MOV EAX,dword ptr [ESP + 0x10]
physicalRuntime_007db3b1:
    CMP EDX,EAX
physicalRuntime_007db3b3:
    JL physicalRuntime_007db3b7
physicalRuntime_007db3b5:
    MOV EDX,EAX
physicalRuntime_007db3b7:
    MOV dword ptr [ESP + 0x24],EDX
physicalRuntime_007db3bb:
    PUSH EBP
physicalRuntime_007db3bc:
    MOV ESI,dword ptr [ESP + 0x60]
physicalRuntime_007db3c0:
    PUSH ESI
physicalRuntime_007db3c1:
    CALL Native007dab88
physicalRuntime_007db3c6:
    MOV EDX,dword ptr [ESP + 0x18]
physicalRuntime_007db3ca:
    MOV EAX,dword ptr [ESP + 0x34]
physicalRuntime_007db3ce:
    CMP EAX,EDX
physicalRuntime_007db3d0:
    JL physicalRuntime_007db5a5
physicalRuntime_007db3d6:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_007db3da:
    MOV EAX,dword ptr [ESP + 0x20]
physicalRuntime_007db3de:
    CMP EAX,EDX
physicalRuntime_007db3e0:
    JL physicalRuntime_007db5a5
physicalRuntime_007db3e6:
    MOV EDX,dword ptr [ESP + 0x2c]
physicalRuntime_007db3ea:
    MOV EAX,dword ptr [ESP + 0x24]
physicalRuntime_007db3ee:
    CMP EAX,EDX
physicalRuntime_007db3f0:
    JL physicalRuntime_007db5a5
physicalRuntime_007db3f6:
    MOV EAX,EDX
physicalRuntime_007db3f8:
    MOV EDX,dword ptr [ESP + 0x24]
physicalRuntime_007db3fc:
    CMP EAX,EDX
physicalRuntime_007db3fe:
    JG physicalRuntime_007db5a5
physicalRuntime_007db404:
    MOV dword ptr [ESP + 0x30],EBX
physicalRuntime_007db408:
    MOV EDI,EDX
physicalRuntime_007db40a:
    MOV EDX,dword ptr [ESP + 0x20]
physicalRuntime_007db40e:
    MOV ECX,dword ptr [ESP + 0x34]
physicalRuntime_007db412:
    MOV ESI,EAX
physicalRuntime_007db414:
    MOV EBP,dword ptr [ESP + 0x1c]
physicalRuntime_007db418:
    MOV EBX,dword ptr [ESP + 0x18]
physicalRuntime_007db41c:
    MOV EAX,EBP
physicalRuntime_007db41e:
    CMP EBP,EDX
physicalRuntime_007db420:
    JG physicalRuntime_007db594
physicalRuntime_007db426:
    MOV dword ptr [ESP + 0x2c],ESI
physicalRuntime_007db42a:
    MOV EBP,EBX
physicalRuntime_007db42c:
    CMP EBX,ECX
physicalRuntime_007db42e:
    JG physicalRuntime_007db57f
physicalRuntime_007db434:
    MOV dword ptr [ESP + 0x38],EBP
physicalRuntime_007db438:
    MOV dword ptr [ESP + 0x28],EAX
physicalRuntime_007db43c:
    MOV EDX,dword ptr [ESP + 0x30]
physicalRuntime_007db440:
    MOV EAX,dword ptr [EDX + 0x98]
physicalRuntime_007db446:
    MOV EDX,dword ptr [EAX + 0xc]
physicalRuntime_007db449:
    MOV dword ptr [ESP + 0x40],EAX
physicalRuntime_007db44d:
    DEC EDX
physicalRuntime_007db44e:
    MOV EBX,dword ptr [ESP + 0x38]
physicalRuntime_007db452:
    MOV dword ptr [ESP + 0x3c],EDX
physicalRuntime_007db456:
    NOT EDX
physicalRuntime_007db458:
    AND EBX,EDX
physicalRuntime_007db45a:
    MOV ECX,dword ptr [ESP + 0x28]
physicalRuntime_007db45e:
    AND ECX,EDX
physicalRuntime_007db460:
    XOR EBP,EBP
physicalRuntime_007db462:
    AND EDX,dword ptr [ESP + 0x2c]
physicalRuntime_007db466:
    MOV EAX,dword ptr [EAX + 0x4]
physicalRuntime_007db469:
    TEST EAX,EAX
physicalRuntime_007db46b:
    JLE physicalRuntime_007db497
physicalRuntime_007db46d:
    MOV ESI,dword ptr [ESP + 0x40]
physicalRuntime_007db471:
    MOV EDI,dword ptr [ESI]
physicalRuntime_007db473:
    LEA ESI,[EBP + EBP*0x1]
physicalRuntime_007db477:
    ADD ESI,ESI
physicalRuntime_007db479:
    SUB ESI,EBP
physicalRuntime_007db47b:
    ADD ESI,ESI
physicalRuntime_007db47d:
    ADD ESI,ESI
physicalRuntime_007db47f:
    SUB ESI,EBP
physicalRuntime_007db481:
    ADD ESI,ESI
physicalRuntime_007db483:
    ADD ESI,ESI
physicalRuntime_007db485:
    CMP EBX,dword ptr [ESI + EDI*0x1 + 0x20]
physicalRuntime_007db489:
    JZ physicalRuntime_007db6a5
physicalRuntime_007db48f:
    ADD ESI,0x2c
physicalRuntime_007db492:
    INC EBP
physicalRuntime_007db493:
    CMP EBP,EAX
physicalRuntime_007db495:
    JL physicalRuntime_007db485
physicalRuntime_007db497:
    MOV EBP,0xffffffff
physicalRuntime_007db49c:
    TEST EBP,EBP
physicalRuntime_007db49e:
    JGE physicalRuntime_007db4ac
physicalRuntime_007db4a0:
    MOV EAX,dword ptr [ESP + 0x40]
physicalRuntime_007db4a4:
    MOV EAX,dword ptr [EAX + 0x8]
physicalRuntime_007db4a7:
    JMP physicalRuntime_007db54f
physicalRuntime_007db4ac:
    LEA EAX,[EBP + EBP*0x1]
physicalRuntime_007db4b0:
    ADD EAX,EAX
physicalRuntime_007db4b2:
    SUB EAX,EBP
physicalRuntime_007db4b4:
    ADD EAX,EAX
physicalRuntime_007db4b6:
    ADD EAX,EAX
physicalRuntime_007db4b8:
    SUB EAX,EBP
physicalRuntime_007db4ba:
    ADD EAX,EAX
physicalRuntime_007db4bc:
    ADD EAX,EAX
physicalRuntime_007db4be:
    MOV ESI,dword ptr [ESP + 0x40]
physicalRuntime_007db4c2:
    ADD EAX,dword ptr [ESI]
physicalRuntime_007db4c4:
    MOV EBP,dword ptr [ESP + 0x38]
physicalRuntime_007db4c8:
    MOV EDX,dword ptr [ESP + 0x3c]
physicalRuntime_007db4cc:
    AND EBP,EDX
physicalRuntime_007db4ce:
    MOV EBX,dword ptr [ESP + 0x28]
physicalRuntime_007db4d2:
    AND EBX,EDX
physicalRuntime_007db4d4:
    MOV ECX,dword ptr [ESI + 0x8]
physicalRuntime_007db4d7:
    AND EDX,dword ptr [ESP + 0x2c]
physicalRuntime_007db4db:
    MOV ESI,0x1
physicalRuntime_007db4e0:
    MOV dword ptr [ESP + 0x3c],EDX
physicalRuntime_007db4e4:
    SHL ESI,CL
physicalRuntime_007db4e6:
    SAR ESI,0x1
physicalRuntime_007db4e8:
    CMP ESI,0x1
physicalRuntime_007db4eb:
    JZ physicalRuntime_007db67e
physicalRuntime_007db4f1:
    TEST ESI,EBP
physicalRuntime_007db4f3:
    JZ physicalRuntime_007db4fc
physicalRuntime_007db4f5:
    MOV EDX,0x1
physicalRuntime_007db4fa:
    JMP physicalRuntime_007db4fe
physicalRuntime_007db4fc:
    XOR EDX,EDX
physicalRuntime_007db4fe:
    TEST EBX,ESI
physicalRuntime_007db500:
    JZ physicalRuntime_007db509
physicalRuntime_007db502:
    MOV ECX,0x1
physicalRuntime_007db507:
    JMP physicalRuntime_007db50b
physicalRuntime_007db509:
    XOR ECX,ECX
physicalRuntime_007db50b:
    MOV EDI,dword ptr [ESP + 0x3c]
physicalRuntime_007db50f:
    TEST EDI,ESI
physicalRuntime_007db511:
    JZ physicalRuntime_007db51a
physicalRuntime_007db513:
    MOV EDI,0x1
physicalRuntime_007db518:
    JMP physicalRuntime_007db51c
physicalRuntime_007db51a:
    XOR EDI,EDI
physicalRuntime_007db51c:
    ADD EDX,EDX
physicalRuntime_007db51e:
    ADD EDX,EDX
physicalRuntime_007db520:
    ADD EAX,EDX
physicalRuntime_007db522:
    ADD ECX,ECX
physicalRuntime_007db524:
    ADD ECX,ECX
physicalRuntime_007db526:
    ADD ECX,ECX
physicalRuntime_007db528:
    ADD EAX,ECX
physicalRuntime_007db52a:
    ADD EDI,EDI
physicalRuntime_007db52c:
    MOV ECX,dword ptr [EAX + EDI*0x8]
physicalRuntime_007db52f:
    TEST ECX,ECX
physicalRuntime_007db531:
    JNZ physicalRuntime_007db542
physicalRuntime_007db533:
    XOR EAX,EAX
physicalRuntime_007db535:
    TEST ESI,ESI
physicalRuntime_007db537:
    JZ physicalRuntime_007db54f
physicalRuntime_007db539:
    INC EAX
physicalRuntime_007db53a:
    SAR ESI,0x1
physicalRuntime_007db53c:
    TEST ESI,ESI
physicalRuntime_007db53e:
    JNZ physicalRuntime_007db539
physicalRuntime_007db540:
    JMP physicalRuntime_007db54f
physicalRuntime_007db542:
    PUSH ESI
physicalRuntime_007db543:
    MOV EAX,dword ptr [ESP + 0x40]
physicalRuntime_007db547:
    PUSH EAX
physicalRuntime_007db548:
    PUSH EBX
physicalRuntime_007db549:
    PUSH EBP
physicalRuntime_007db54a:
    CALL physicalRuntimeDependency007ddcd8
physicalRuntime_007db54f:
    CMP EAX,0xfffff
physicalRuntime_007db554:
    JA physicalRuntime_007db66a
physicalRuntime_007db55a:
    MOV EAX,dword ptr [ESP + 0x38]
physicalRuntime_007db55e:
    INC EAX
physicalRuntime_007db55f:
    MOV EDX,dword ptr [ESP + 0x34]
physicalRuntime_007db563:
    MOV dword ptr [ESP + 0x38],EAX
physicalRuntime_007db567:
    CMP EAX,EDX
physicalRuntime_007db569:
    JLE physicalRuntime_007db43c
physicalRuntime_007db56f:
    MOV EAX,dword ptr [ESP + 0x28]
physicalRuntime_007db573:
    MOV EDX,dword ptr [ESP + 0x20]
physicalRuntime_007db577:
    MOV ECX,dword ptr [ESP + 0x34]
physicalRuntime_007db57b:
    MOV EBX,dword ptr [ESP + 0x18]
physicalRuntime_007db57f:
    INC EAX
physicalRuntime_007db580:
    CMP EAX,EDX
physicalRuntime_007db582:
    JLE physicalRuntime_007db42a
physicalRuntime_007db588:
    MOV EDI,dword ptr [ESP + 0x24]
physicalRuntime_007db58c:
    MOV ESI,dword ptr [ESP + 0x2c]
physicalRuntime_007db590:
    MOV EBP,dword ptr [ESP + 0x1c]
physicalRuntime_007db594:
    INC ESI
physicalRuntime_007db595:
    CMP ESI,EDI
physicalRuntime_007db597:
    JLE physicalRuntime_007db41c
physicalRuntime_007db59d:
    MOV EBP,dword ptr [ESP + 0x60]
physicalRuntime_007db5a1:
    MOV ESI,dword ptr [ESP + 0x5c]
physicalRuntime_007db5a5:
    FLD dword ptr [EBP]
physicalRuntime_007db5a8:
    FCOM dword ptr [EBP + 0xc]
physicalRuntime_007db5ab:
    FNSTSW AX
physicalRuntime_007db5ad:
    SAHF
physicalRuntime_007db5ae:
    JA physicalRuntime_007db5c6
physicalRuntime_007db5b0:
    FLD dword ptr [EBP + 0x4]
physicalRuntime_007db5b3:
    FCOMP dword ptr [EBP + 0x10]
physicalRuntime_007db5b6:
    FNSTSW AX
physicalRuntime_007db5b8:
    SAHF
physicalRuntime_007db5b9:
    JA physicalRuntime_007db5c6
physicalRuntime_007db5bb:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_007db5be:
    FCOMP dword ptr [EBP + 0x14]
physicalRuntime_007db5c1:
    FNSTSW AX
physicalRuntime_007db5c3:
    SAHF
physicalRuntime_007db5c4:
    JBE physicalRuntime_007db5cd
physicalRuntime_007db5c6:
    MOV EAX,0x1
physicalRuntime_007db5cb:
    JMP physicalRuntime_007db5cf
physicalRuntime_007db5cd:
    XOR EAX,EAX
physicalRuntime_007db5cf:
    TEST EAX,EAX
physicalRuntime_007db5d1:
    JNZ physicalRuntime_007db648
physicalRuntime_007db5d3:
    FLD dword ptr [ESI + 0x8]
physicalRuntime_007db5d6:
    FCOM ST(1)
physicalRuntime_007db5d8:
    FNSTSW AX
physicalRuntime_007db5da:
    SAHF
physicalRuntime_007db5db:
    JA physicalRuntime_007db5df
physicalRuntime_007db5dd:
    FST ST(1)
physicalRuntime_007db5df:
    FSTP ST(0)
physicalRuntime_007db5e1:
    FSTP dword ptr [ESI + 0x8]
physicalRuntime_007db5e4:
    FLD dword ptr [EBP + 0xc]
physicalRuntime_007db5e7:
    FLD dword ptr [ESI + 0x14]
physicalRuntime_007db5ea:
    FCOM ST(1)
physicalRuntime_007db5ec:
    FNSTSW AX
physicalRuntime_007db5ee:
    SAHF
physicalRuntime_007db5ef:
    JC physicalRuntime_007db5f3
physicalRuntime_007db5f1:
    FST ST(1)
physicalRuntime_007db5f3:
    FSTP ST(0)
physicalRuntime_007db5f5:
    FSTP dword ptr [ESI + 0x14]
physicalRuntime_007db5f8:
    FLD dword ptr [EBP + 0x4]
physicalRuntime_007db5fb:
    FLD dword ptr [ESI + 0xc]
physicalRuntime_007db5fe:
    FCOM ST(1)
physicalRuntime_007db600:
    FNSTSW AX
physicalRuntime_007db602:
    SAHF
physicalRuntime_007db603:
    JA physicalRuntime_007db607
physicalRuntime_007db605:
    FST ST(1)
physicalRuntime_007db607:
    FSTP ST(0)
physicalRuntime_007db609:
    FSTP dword ptr [ESI + 0xc]
physicalRuntime_007db60c:
    FLD dword ptr [EBP + 0x10]
physicalRuntime_007db60f:
    FLD dword ptr [ESI + 0x18]
physicalRuntime_007db612:
    FCOM ST(1)
physicalRuntime_007db614:
    FNSTSW AX
physicalRuntime_007db616:
    SAHF
physicalRuntime_007db617:
    JC physicalRuntime_007db61b
physicalRuntime_007db619:
    FST ST(1)
physicalRuntime_007db61b:
    FSTP ST(0)
physicalRuntime_007db61d:
    FSTP dword ptr [ESI + 0x18]
physicalRuntime_007db620:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_007db623:
    FLD dword ptr [ESI + 0x10]
physicalRuntime_007db626:
    FCOM ST(1)
physicalRuntime_007db628:
    FNSTSW AX
physicalRuntime_007db62a:
    SAHF
physicalRuntime_007db62b:
    JA physicalRuntime_007db62f
physicalRuntime_007db62d:
    FST ST(1)
physicalRuntime_007db62f:
    FSTP ST(0)
physicalRuntime_007db631:
    FSTP dword ptr [ESI + 0x10]
physicalRuntime_007db634:
    FLD dword ptr [EBP + 0x14]
physicalRuntime_007db637:
    FLD dword ptr [ESI + 0x1c]
physicalRuntime_007db63a:
    FCOM ST(1)
physicalRuntime_007db63c:
    FNSTSW AX
physicalRuntime_007db63e:
    SAHF
physicalRuntime_007db63f:
    JC physicalRuntime_007db643
physicalRuntime_007db641:
    FST ST(1)
physicalRuntime_007db643:
    FSTP ST(0)
physicalRuntime_007db645:
    FST dword ptr [ESI + 0x1c]
physicalRuntime_007db648:
    FSTP ST(0)
physicalRuntime_007db64a:
    CMP dword ptr [ESI + 0x40],0x0
physicalRuntime_007db64e:
    JL physicalRuntime_007db6be
physicalRuntime_007db650:
    ADD ESP,0x48
physicalRuntime_007db653:
    POP EBX
physicalRuntime_007db654:
    POP EBP
physicalRuntime_007db655:
    POP ESI
physicalRuntime_007db656:
    POP EDI
physicalRuntime_007db657:
    RET 0x8
physicalRuntime_007db65a:
    MOV EAX,dword ptr [ESI + 0x24]
physicalRuntime_007db65d:
    MOV dword ptr [ESI + 0x40],EAX
physicalRuntime_007db660:
    ADD ESP,0x48
physicalRuntime_007db663:
    POP EBX
physicalRuntime_007db664:
    POP EBP
physicalRuntime_007db665:
    POP ESI
physicalRuntime_007db666:
    POP EDI
physicalRuntime_007db667:
    RET 0x8
physicalRuntime_007db66a:
    MOV ECX,dword ptr [EAX]
physicalRuntime_007db66c:
    TEST ECX,ECX
physicalRuntime_007db66e:
    JZ physicalRuntime_007db55a
physicalRuntime_007db674:
    CALL Native007dab58
physicalRuntime_007db679:
    JMP physicalRuntime_007db55a
physicalRuntime_007db67e:
    AND EBP,0x1
physicalRuntime_007db681:
    ADD EBP,EBP
physicalRuntime_007db683:
    ADD EBP,EBP
physicalRuntime_007db685:
    ADD EAX,EBP
physicalRuntime_007db687:
    AND EBX,0x1
physicalRuntime_007db68a:
    ADD EBX,EBX
physicalRuntime_007db68c:
    ADD EBX,EBX
physicalRuntime_007db68e:
    ADD EBX,EBX
physicalRuntime_007db690:
    ADD EAX,EBX
physicalRuntime_007db692:
    AND EDX,0x1
physicalRuntime_007db695:
    ADD EDX,EDX
physicalRuntime_007db697:
    ADD EDX,EDX
physicalRuntime_007db699:
    ADD EDX,EDX
physicalRuntime_007db69b:
    ADD EDX,EDX
physicalRuntime_007db69d:
    LEA EAX,[EAX + EDX*0x1]
physicalRuntime_007db6a0:
    JMP physicalRuntime_007db54f
physicalRuntime_007db6a5:
    CMP ECX,dword ptr [ESI + EDI*0x1 + 0x24]
physicalRuntime_007db6a9:
    JNZ physicalRuntime_007db48f
physicalRuntime_007db6af:
    CMP EDX,dword ptr [ESI + EDI*0x1 + 0x28]
physicalRuntime_007db6b3:
    JZ physicalRuntime_007db49c
physicalRuntime_007db6b9:
    JMP physicalRuntime_007db48f
physicalRuntime_007db6be:
    MOV EAX,dword ptr [ESI + 0x24]
physicalRuntime_007db6c1:
    MOV dword ptr [ESI + 0x40],EAX
physicalRuntime_007db6c4:
    ADD ESP,0x48
physicalRuntime_007db6c7:
    POP EBX
physicalRuntime_007db6c8:
    POP EBP
physicalRuntime_007db6c9:
    POP ESI
physicalRuntime_007db6ca:
    POP EDI
physicalRuntime_007db6cb:
    RET 0x8
