//Complete original004a4fa8; recovery\native\output\garage_physical_runtime_helper_owners\function_004a4fa8.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a4fa8:
    PUSH EDI
physicalRuntime_004a4fa9:
    PUSH ESI
physicalRuntime_004a4faa:
    PUSH EBX
physicalRuntime_004a4fab:
    SUB ESP,0x194
physicalRuntime_004a4fb1:
    MOV ESI,ECX
physicalRuntime_004a4fb3:
    MOV EAX,0x7f7fffff
physicalRuntime_004a4fb8:
    MOV EBX,0xff7fffff
physicalRuntime_004a4fbd:
    MOV dword ptr [ESP + 0x58],EAX
physicalRuntime_004a4fc1:
    MOV dword ptr [ESP + 0x5c],EAX
physicalRuntime_004a4fc5:
    MOV dword ptr [ESP + 0x60],EAX
physicalRuntime_004a4fc9:
    MOV dword ptr [ESP + 0xe4],0x7f7fffff
physicalRuntime_004a4fd4:
    MOV dword ptr [ESP + 0xe8],0x7f7fffff
physicalRuntime_004a4fdf:
    MOV dword ptr [ESP + 0xec],0x7f7fffff
physicalRuntime_004a4fea:
    MOV dword ptr [ESP + 0x4c],EBX
physicalRuntime_004a4fee:
    MOV dword ptr [ESP + 0x50],EBX
physicalRuntime_004a4ff2:
    MOV dword ptr [ESP + 0x54],EBX
physicalRuntime_004a4ff6:
    MOV dword ptr [ESP + 0xf0],0xff7fffff
physicalRuntime_004a5001:
    MOV dword ptr [ESP + 0xf4],0xff7fffff
physicalRuntime_004a500c:
    MOV dword ptr [ESP + 0xf8],0xff7fffff
physicalRuntime_004a5017:
    MOV dword ptr [ESP + 0x40],EAX
physicalRuntime_004a501b:
    MOV dword ptr [ESP + 0x44],EAX
physicalRuntime_004a501f:
    MOV dword ptr [ESP + 0x48],EAX
physicalRuntime_004a5023:
    MOV dword ptr [ESP + 0x17c],0x7f7fffff
physicalRuntime_004a502e:
    MOV dword ptr [ESP + 0x180],0x7f7fffff
physicalRuntime_004a5039:
    MOV dword ptr [ESP + 0x184],0x7f7fffff
physicalRuntime_004a5044:
    MOV dword ptr [ESP + 0x34],EBX
physicalRuntime_004a5048:
    MOV dword ptr [ESP + 0x38],EBX
physicalRuntime_004a504c:
    MOV dword ptr [ESP + 0x3c],EBX
physicalRuntime_004a5050:
    MOV EBX,0x40a00000
physicalRuntime_004a5055:
    MOV dword ptr [ESP + 0x188],0xff7fffff
physicalRuntime_004a5060:
    MOV dword ptr [ESP + 0x18c],0xff7fffff
physicalRuntime_004a506b:
    MOV dword ptr [ESP + 0x190],0xff7fffff
physicalRuntime_004a5076:
    MOV EAX,dword ptr [EDX]
physicalRuntime_004a5078:
    FLD dword ptr [EDX]
physicalRuntime_004a507a:
    MOV dword ptr [ESP + 0x64],EAX
physicalRuntime_004a507e:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_004a5081:
    MOV EAX,dword ptr [EDX + 0x4]
physicalRuntime_004a5084:
    MOV dword ptr [ESP + 0x68],EAX
physicalRuntime_004a5088:
    MOV EAX,dword ptr [EDX + 0x8]
physicalRuntime_004a508b:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_004a508e:
    FST dword ptr [ESP + 0xc]
physicalRuntime_004a5092:
    MOV dword ptr [ESP + 0x6c],EAX
physicalRuntime_004a5096:
    MOV EAX,dword ptr [EDX]
physicalRuntime_004a5098:
    FLD dword ptr [EDX]
physicalRuntime_004a509a:
    FST dword ptr [ESP + 0x8]
physicalRuntime_004a509e:
    MOV dword ptr [ESP + 0x70],EAX
physicalRuntime_004a50a2:
    MOV EAX,dword ptr [EDX + 0x4]
physicalRuntime_004a50a5:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_004a50a8:
    FXCH ST(1)
physicalRuntime_004a50aa:
    FSUB st(0), ST(4)
physicalRuntime_004a50ac:
    FXCH ST(1)
physicalRuntime_004a50ae:
    FST dword ptr [ESP + 0x4]
physicalRuntime_004a50b2:
    FSUB st(0), ST(3)
physicalRuntime_004a50b4:
    MOV dword ptr [ESP + 0x74],EAX
physicalRuntime_004a50b8:
    MOV EAX,dword ptr [EDX + 0x8]
physicalRuntime_004a50bb:
    FLD ST(0)
physicalRuntime_004a50bd:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_004a50c0:
    FXCH ST(1)
physicalRuntime_004a50c2:
    FMUL st(0), ST(0)
physicalRuntime_004a50c4:
    FXCH ST(1)
physicalRuntime_004a50c6:
    FST dword ptr [ESP]
physicalRuntime_004a50c9:
    FSUBRP ST(4), ST(0)
physicalRuntime_004a50cb:
    MOV dword ptr [ESP + 0x78],EAX
physicalRuntime_004a50cf:
    FLD ST(2)
physicalRuntime_004a50d1:
    FMUL st(0), ST(0)
physicalRuntime_004a50d3:
    FADDP ST(1), ST(0)
physicalRuntime_004a50d5:
    FLD ST(3)
physicalRuntime_004a50d7:
    FMUL st(0), ST(0)
physicalRuntime_004a50d9:
    FADDP ST(1), ST(0)
physicalRuntime_004a50db:
    FLD dword ptr [physicalRuntimeConstant008fb054]
physicalRuntime_004a50e1:
    FCOM ST(1)
physicalRuntime_004a50e3:
    FNSTSW AX
physicalRuntime_004a50e5:
    SAHF
physicalRuntime_004a50e6:
    JBE physicalRuntime_004a50ea
physicalRuntime_004a50e8:
    FST ST(1)
physicalRuntime_004a50ea:
    FSTP ST(0)
physicalRuntime_004a50ec:
    FST dword ptr [ESP + 0xd0]
physicalRuntime_004a50f3:
    FSQRT
physicalRuntime_004a50f5:
    FST dword ptr [ESP + 0xcc]
physicalRuntime_004a50fc:
    FCOM dword ptr [physicalRuntimeConstant008fb058]
physicalRuntime_004a5102:
    FNSTSW AX
physicalRuntime_004a5104:
    SAHF
physicalRuntime_004a5105:
    JZ physicalRuntime_004a5ca0
physicalRuntime_004a510b:
    FDIV ST(2), ST(0)
physicalRuntime_004a510d:
    FDIV ST(1), ST(0)
physicalRuntime_004a510f:
    FDIVP ST(3), ST(0)
physicalRuntime_004a5111:
    FXCH ST(1)
physicalRuntime_004a5113:
    FST dword ptr [ESP + 0x7c]
physicalRuntime_004a5117:
    FXCH ST(1)
physicalRuntime_004a5119:
    FST dword ptr [ESP + 0x80]
physicalRuntime_004a5120:
    FXCH ST(2)
physicalRuntime_004a5122:
    FST dword ptr [ESP + 0x84]
physicalRuntime_004a5129:
    FXCH ST(2)
physicalRuntime_004a512b:
    FXCH ST(1)
physicalRuntime_004a512d:
    FXCH ST(2)
physicalRuntime_004a512f:
    FLD ST(2)
physicalRuntime_004a5131:
    FCHS
physicalRuntime_004a5133:
    FLD ST(2)
physicalRuntime_004a5135:
    FCHS
physicalRuntime_004a5137:
    FLD ST(2)
physicalRuntime_004a5139:
    FCHS
physicalRuntime_004a513b:
    FXCH ST(7)
physicalRuntime_004a513d:
    FMULP ST(2), ST(0)
physicalRuntime_004a513f:
    FMULP ST(5), ST(0)
physicalRuntime_004a5141:
    FADDP ST(4), ST(0)
physicalRuntime_004a5143:
    FXCH ST(4)
physicalRuntime_004a5145:
    FMUL dword ptr [ESP + 0xc]
physicalRuntime_004a5149:
    FADDP ST(3), ST(0)
physicalRuntime_004a514b:
    MOV EAX,dword ptr [EDX + 0x4]
physicalRuntime_004a514e:
    FXCH ST(2)
physicalRuntime_004a5150:
    FSTP dword ptr [ESP + 0xd4]
physicalRuntime_004a5157:
    FMUL dword ptr [ESP + 0x8]
physicalRuntime_004a515b:
    FXCH ST(1)
physicalRuntime_004a515d:
    FMUL dword ptr [ESP + 0x4]
physicalRuntime_004a5161:
    FADDP ST(1), ST(0)
physicalRuntime_004a5163:
    FXCH ST(1)
physicalRuntime_004a5165:
    FMUL dword ptr [ESP]
physicalRuntime_004a5168:
    FADDP ST(1), ST(0)
physicalRuntime_004a516a:
    FSTP dword ptr [ESP + 0xd8]
physicalRuntime_004a5171:
    MOV dword ptr [ESP + 0xc4],EBX
physicalRuntime_004a5178:
    MOV dword ptr [ESP + 0xc8],0x41c80000
physicalRuntime_004a5183:
    MOV EBX,dword ptr [EDX]
physicalRuntime_004a5185:
    MOV dword ptr [ESP + 0x88],EBX
physicalRuntime_004a518c:
    MOV dword ptr [ESP + 0x8c],EAX
physicalRuntime_004a5193:
    MOV EAX,dword ptr [EDX + 0x8]
physicalRuntime_004a5196:
    MOV dword ptr [ESP + 0x90],EAX
physicalRuntime_004a519d:
    MOV dword ptr [ESP + 0xf0],EBX
physicalRuntime_004a51a4:
    MOV EAX,dword ptr [ESP + 0x8c]
physicalRuntime_004a51ab:
    MOV dword ptr [ESP + 0xf4],EAX
physicalRuntime_004a51b2:
    MOV ECX,dword ptr [ESP + 0x90]
physicalRuntime_004a51b9:
    MOV dword ptr [ESP + 0xf8],ECX
physicalRuntime_004a51c0:
    MOV dword ptr [ESP + 0xe4],EBX
physicalRuntime_004a51c7:
    MOV dword ptr [ESP + 0xe8],EAX
physicalRuntime_004a51ce:
    MOV dword ptr [ESP + 0xec],ECX
physicalRuntime_004a51d5:
    FLD dword ptr [EDX]
physicalRuntime_004a51d7:
    MOV EAX,dword ptr [EDX]
physicalRuntime_004a51d9:
    MOV dword ptr [ESP + 0x94],EAX
physicalRuntime_004a51e0:
    MOV EAX,dword ptr [EDX + 0x4]
physicalRuntime_004a51e3:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_004a51e6:
    MOV dword ptr [ESP + 0x98],EAX
physicalRuntime_004a51ed:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_004a51f0:
    MOV EDX,dword ptr [EDX + 0x8]
physicalRuntime_004a51f3:
    MOV dword ptr [ESP + 0x9c],EDX
physicalRuntime_004a51fa:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_004a5201:
    FSUBR st(0), ST(3)
physicalRuntime_004a5203:
    FLD ST(0)
physicalRuntime_004a5205:
    FMUL st(0), ST(0)
physicalRuntime_004a5207:
    FXCH ST(3)
physicalRuntime_004a5209:
    FSUB dword ptr [ESP + 0x8c]
physicalRuntime_004a5210:
    FLD ST(0)
physicalRuntime_004a5212:
    FMUL st(0), ST(0)
physicalRuntime_004a5214:
    FXCH ST(3)
physicalRuntime_004a5216:
    FSUB dword ptr [ESP + 0x90]
physicalRuntime_004a521d:
    FXCH ST(3)
physicalRuntime_004a521f:
    FADDP ST(4), ST(0)
physicalRuntime_004a5221:
    FLD ST(2)
physicalRuntime_004a5223:
    FXCH ST(2)
physicalRuntime_004a5225:
    FST dword ptr [ESP + 0xa0]
physicalRuntime_004a522c:
    FXCH ST(2)
physicalRuntime_004a522e:
    FMUL st(0), ST(0)
physicalRuntime_004a5230:
    FADDP ST(4), ST(0)
physicalRuntime_004a5232:
    FST dword ptr [ESP + 0xa4]
physicalRuntime_004a5239:
    FXCH ST(2)
physicalRuntime_004a523b:
    FST dword ptr [ESP + 0xa8]
physicalRuntime_004a5242:
    FLD dword ptr [physicalRuntimeConstant008fb054]
physicalRuntime_004a5248:
    FCOM ST(4)
physicalRuntime_004a524a:
    FNSTSW AX
physicalRuntime_004a524c:
    SAHF
physicalRuntime_004a524d:
    JBE physicalRuntime_004a5251
physicalRuntime_004a524f:
    FST ST(4)
physicalRuntime_004a5251:
    FSTP ST(0)
physicalRuntime_004a5253:
    FLD ST(3)
physicalRuntime_004a5255:
    FSQRT
physicalRuntime_004a5257:
    FXCH ST(4)
physicalRuntime_004a5259:
    FST dword ptr [ESP + 0xd0]
physicalRuntime_004a5260:
    FXCH ST(4)
physicalRuntime_004a5262:
    FST dword ptr [ESP + 0xcc]
physicalRuntime_004a5269:
    FCOM dword ptr [physicalRuntimeConstant008fb058]
physicalRuntime_004a526f:
    FNSTSW AX
physicalRuntime_004a5271:
    SAHF
physicalRuntime_004a5272:
    JZ physicalRuntime_004a5c7c
physicalRuntime_004a5278:
    FLD ST(2)
physicalRuntime_004a527a:
    FDIV st(0), ST(1)
physicalRuntime_004a527c:
    FLD ST(4)
physicalRuntime_004a527e:
    FXCH ST(1)
physicalRuntime_004a5280:
    FSTP dword ptr [ESP + 0xac]
physicalRuntime_004a5287:
    FDIV st(0), ST(1)
physicalRuntime_004a5289:
    FXCH ST(1)
physicalRuntime_004a528b:
    FDIVR st(0), ST(2)
physicalRuntime_004a528d:
    FXCH ST(1)
physicalRuntime_004a528f:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_004a5296:
    FSTP dword ptr [ESP + 0xb4]
physicalRuntime_004a529d:
    FXCH ST(1)
physicalRuntime_004a529f:
    FDIV st(0), ST(3)
physicalRuntime_004a52a1:
    FXCH ST(2)
physicalRuntime_004a52a3:
    FDIV st(0), ST(3)
physicalRuntime_004a52a5:
    FXCH ST(3)
physicalRuntime_004a52a7:
    FDIVP ST(1), ST(0)
physicalRuntime_004a52a9:
    FXCH ST(1)
physicalRuntime_004a52ab:
    FSTP dword ptr [ESP + 0xb8]
physicalRuntime_004a52b2:
    XOR EBX,EBX
physicalRuntime_004a52b4:
    FXCH ST(1)
physicalRuntime_004a52b6:
    FSTP dword ptr [ESP + 0xbc]
physicalRuntime_004a52bd:
    FSTP dword ptr [ESP + 0xc0]
physicalRuntime_004a52c4:
    FLD dword ptr [ESP + 0xe4]
physicalRuntime_004a52cb:
    FCOM ST(1)
physicalRuntime_004a52cd:
    FNSTSW AX
physicalRuntime_004a52cf:
    SAHF
physicalRuntime_004a52d0:
    FXCH ST(1)
physicalRuntime_004a52d2:
    JBE physicalRuntime_004a52d6
physicalRuntime_004a52d4:
    FST ST(1)
physicalRuntime_004a52d6:
    FLD dword ptr [ESP + 0xf0]
physicalRuntime_004a52dd:
    FCOM ST(1)
physicalRuntime_004a52df:
    FNSTSW AX
physicalRuntime_004a52e1:
    SAHF
physicalRuntime_004a52e2:
    JC physicalRuntime_004a52e6
physicalRuntime_004a52e4:
    FST ST(1)
physicalRuntime_004a52e6:
    FSTP ST(0)
physicalRuntime_004a52e8:
    FST dword ptr [ESP + 0xf0]
physicalRuntime_004a52ef:
    FLD dword ptr [ESP + 0x98]
physicalRuntime_004a52f6:
    FLD dword ptr [ESP + 0xe8]
physicalRuntime_004a52fd:
    FCOM ST(1)
physicalRuntime_004a52ff:
    FNSTSW AX
physicalRuntime_004a5301:
    SAHF
physicalRuntime_004a5302:
    FXCH ST(1)
physicalRuntime_004a5304:
    JBE physicalRuntime_004a5308
physicalRuntime_004a5306:
    FST ST(1)
physicalRuntime_004a5308:
    FLD dword ptr [ESP + 0xf4]
physicalRuntime_004a530f:
    FCOM ST(1)
physicalRuntime_004a5311:
    FNSTSW AX
physicalRuntime_004a5313:
    SAHF
physicalRuntime_004a5314:
    JC physicalRuntime_004a5318
physicalRuntime_004a5316:
    FST ST(1)
physicalRuntime_004a5318:
    FSTP ST(0)
physicalRuntime_004a531a:
    FST dword ptr [ESP + 0xf4]
physicalRuntime_004a5321:
    FLD dword ptr [ESP + 0x9c]
physicalRuntime_004a5328:
    FLD dword ptr [ESP + 0xec]
physicalRuntime_004a532f:
    FCOM ST(1)
physicalRuntime_004a5331:
    FNSTSW AX
physicalRuntime_004a5333:
    SAHF
physicalRuntime_004a5334:
    FXCH ST(1)
physicalRuntime_004a5336:
    JBE physicalRuntime_004a533a
physicalRuntime_004a5338:
    FST ST(1)
physicalRuntime_004a533a:
    FLD dword ptr [ESP + 0xf8]
physicalRuntime_004a5341:
    FCOM ST(1)
physicalRuntime_004a5343:
    FNSTSW AX
physicalRuntime_004a5345:
    SAHF
physicalRuntime_004a5346:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931310]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004a534b:
    JC physicalRuntime_004a534f
physicalRuntime_004a534d:
    FST ST(1)
physicalRuntime_004a534f:
    FSTP ST(0)
physicalRuntime_004a5351:
    TEST EAX,EAX
physicalRuntime_004a5353:
    FST dword ptr [ESP + 0xf8]
physicalRuntime_004a535a:
    FLD dword ptr [ESP + 0xc4]
physicalRuntime_004a5361:
    FSUB ST(6), ST(0)
physicalRuntime_004a5363:
    FSUB ST(4), ST(0)
physicalRuntime_004a5365:
    FSUBP ST(2), ST(0)
physicalRuntime_004a5367:
    FXCH ST(5)
physicalRuntime_004a5369:
    FSTP dword ptr [ESP + 0xe4]
physicalRuntime_004a5370:
    FXCH ST(2)
physicalRuntime_004a5372:
    FSTP dword ptr [ESP + 0xe8]
physicalRuntime_004a5379:
    FXCH ST(1)
physicalRuntime_004a537b:
    FSTP dword ptr [ESP + 0xec]
physicalRuntime_004a5382:
    FLD dword ptr [ESP + 0xc4]
physicalRuntime_004a5389:
    FADD ST(2), ST(0)
physicalRuntime_004a538b:
    FADD ST(1), ST(0)
physicalRuntime_004a538d:
    FADDP ST(3), ST(0)
physicalRuntime_004a538f:
    FXCH ST(1)
physicalRuntime_004a5391:
    FSTP dword ptr [ESP + 0xf0]
physicalRuntime_004a5398:
    FSTP dword ptr [ESP + 0xf4]
physicalRuntime_004a539f:
    FSTP dword ptr [ESP + 0xf8]
physicalRuntime_004a53a6:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_004a53ad:
    FLD ST(0)
physicalRuntime_004a53af:
    FCHS
physicalRuntime_004a53b1:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_004a53b8:
    FLD ST(0)
physicalRuntime_004a53ba:
    FCHS
physicalRuntime_004a53bc:
    FLD dword ptr [ESP + 0xb4]
physicalRuntime_004a53c3:
    FLD ST(0)
physicalRuntime_004a53c5:
    FCHS
physicalRuntime_004a53c7:
    FXCH ST(4)
physicalRuntime_004a53c9:
    FMUL dword ptr [ESP + 0x88]
physicalRuntime_004a53d0:
    FXCH ST(2)
physicalRuntime_004a53d2:
    FMUL dword ptr [ESP + 0x8c]
physicalRuntime_004a53d9:
    FADDP ST(2), ST(0)
physicalRuntime_004a53db:
    FXCH ST(3)
physicalRuntime_004a53dd:
    FMUL dword ptr [ESP + 0x90]
physicalRuntime_004a53e4:
    FADDP ST(1), ST(0)
physicalRuntime_004a53e6:
    FLD dword ptr [ESP + 0x94]
physicalRuntime_004a53ed:
    FMULP ST(4), ST(0)
physicalRuntime_004a53ef:
    FLD dword ptr [ESP + 0x98]
physicalRuntime_004a53f6:
    FMULP ST(2), ST(0)
physicalRuntime_004a53f8:
    FXCH ST(1)
physicalRuntime_004a53fa:
    FADDP ST(3), ST(0)
physicalRuntime_004a53fc:
    FLD dword ptr [ESP + 0x9c]
physicalRuntime_004a5403:
    FMULP ST(2), ST(0)
physicalRuntime_004a5405:
    FXCH ST(1)
physicalRuntime_004a5407:
    FADDP ST(2), ST(0)
physicalRuntime_004a5409:
    JLE physicalRuntime_004a5ce5
physicalRuntime_004a540f:
    FXCH ST(1)
physicalRuntime_004a5411:
    FSTP dword ptr [ESP + 0xe0]
physicalRuntime_004a5418:
    FSTP dword ptr [ESP + 0xdc]
physicalRuntime_004a541f:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931314]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_004a5425:
    MOV EDI,dword ptr [EDX + EBX*0x4]
physicalRuntime_004a5428:
    TEST EDI,EDI
physicalRuntime_004a542a:
    JZ physicalRuntime_004a5bf7
physicalRuntime_004a5430:
    CMP EDI,ESI
physicalRuntime_004a5432:
    JZ physicalRuntime_004a5bf7
physicalRuntime_004a5438:
    FLD dword ptr [physicalRuntimeConstant008fb060]
physicalRuntime_004a543e:
    MOV EAX,dword ptr [EDI]
physicalRuntime_004a5440:
    MOV ECX,EDI
physicalRuntime_004a5442:
    FLD dword ptr [EDI + 0x168]
physicalRuntime_004a5448:
    FMUL st(0), ST(1)
physicalRuntime_004a544a:
    FLD dword ptr [EDI + 0x16c]
physicalRuntime_004a5450:
    FMUL st(0), ST(2)
physicalRuntime_004a5452:
    FLD dword ptr [EDI + 0x170]
physicalRuntime_004a5458:
    FMULP ST(3), ST(0)
physicalRuntime_004a545a:
    FXCH ST(1)
physicalRuntime_004a545c:
    FADD dword ptr [EDI + 0x180]
physicalRuntime_004a5462:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_004a5466:
    FADD dword ptr [EDI + 0x184]
physicalRuntime_004a546c:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_004a5470:
    FADD dword ptr [EDI + 0x188]
physicalRuntime_004a5476:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_004a547a:
    PUSH 0x10000001
physicalRuntime_004a547f:
    CALL dword ptr [EAX + 0x78]
physicalRuntime_004a5482:
    MOVZX EAX,AL
physicalRuntime_004a5485:
    TEST EAX,EAX
physicalRuntime_004a5487:
    JZ physicalRuntime_004a5495
physicalRuntime_004a5489:
    FLD dword ptr [physicalRuntimeConstant008fb064]
physicalRuntime_004a548f:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_004a5493:
    JMP physicalRuntime_004a549f
physicalRuntime_004a5495:
    FLD dword ptr [EDI + 0x1b0]
physicalRuntime_004a549b:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_004a549f:
    FLD dword ptr [EDI + 0x180]
physicalRuntime_004a54a5:
    MOV EDX,dword ptr [EDI + 0x180]
physicalRuntime_004a54ab:
    FST dword ptr [ESP + 0x4]
physicalRuntime_004a54af:
    MOV dword ptr [ESP + 0xfc],EDX
physicalRuntime_004a54b6:
    FLD dword ptr [EDI + 0x184]
physicalRuntime_004a54bc:
    MOV EAX,dword ptr [EDI + 0x184]
physicalRuntime_004a54c2:
    FST dword ptr [ESP + 0x8]
physicalRuntime_004a54c6:
    MOV dword ptr [ESP + 0x100],EAX
physicalRuntime_004a54cd:
    FLD dword ptr [EDI + 0x188]
physicalRuntime_004a54d3:
    MOV EAX,dword ptr [EDI + 0x188]
physicalRuntime_004a54d9:
    FST dword ptr [ESP + 0xc]
physicalRuntime_004a54dd:
    MOV dword ptr [ESP + 0x104],EAX
physicalRuntime_004a54e4:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004a54e8:
    FST dword ptr [ESP + 0x108]
physicalRuntime_004a54ef:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004a54f3:
    FXCH ST(4)
physicalRuntime_004a54f5:
    FSUBP ST(1), ST(0)
physicalRuntime_004a54f7:
    FXCH ST(3)
physicalRuntime_004a54f9:
    FST dword ptr [ESP + 0x10c]
physicalRuntime_004a5500:
    FSUBRP ST(2), ST(0)
physicalRuntime_004a5502:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_004a5506:
    FLD ST(3)
physicalRuntime_004a5508:
    FMUL st(0), ST(0)
physicalRuntime_004a550a:
    FXCH ST(1)
physicalRuntime_004a550c:
    FST dword ptr [ESP + 0x110]
physicalRuntime_004a5513:
    FSUBRP ST(2), ST(0)
physicalRuntime_004a5515:
    FLD ST(2)
physicalRuntime_004a5517:
    FMUL st(0), ST(0)
physicalRuntime_004a5519:
    FADDP ST(1), ST(0)
physicalRuntime_004a551b:
    FLD ST(1)
physicalRuntime_004a551d:
    FMUL st(0), ST(0)
physicalRuntime_004a551f:
    FADDP ST(1), ST(0)
physicalRuntime_004a5521:
    FLD dword ptr [physicalRuntimeConstant008fb054]
physicalRuntime_004a5527:
    FCOM ST(1)
physicalRuntime_004a5529:
    FNSTSW AX
physicalRuntime_004a552b:
    SAHF
physicalRuntime_004a552c:
    JBE physicalRuntime_004a5530
physicalRuntime_004a552e:
    FST ST(1)
physicalRuntime_004a5530:
    FXCH ST(1)
physicalRuntime_004a5532:
    FST dword ptr [ESP + 0x168]
physicalRuntime_004a5539:
    FSQRT
physicalRuntime_004a553b:
    FST dword ptr [ESP + 0x164]
physicalRuntime_004a5542:
    FCOM dword ptr [physicalRuntimeConstant008fb058]
physicalRuntime_004a5548:
    FNSTSW AX
physicalRuntime_004a554a:
    SAHF
physicalRuntime_004a554b:
    JZ physicalRuntime_004a5c40
physicalRuntime_004a5551:
    FDIV ST(4), ST(0)
physicalRuntime_004a5553:
    FDIV ST(3), ST(0)
physicalRuntime_004a5555:
    FDIVP ST(2), ST(0)
physicalRuntime_004a5557:
    FXCH ST(3)
physicalRuntime_004a5559:
    FST dword ptr [ESP + 0x114]
physicalRuntime_004a5560:
    FXCH ST(2)
physicalRuntime_004a5562:
    FST dword ptr [ESP + 0x118]
physicalRuntime_004a5569:
    FXCH ST(1)
physicalRuntime_004a556b:
    FST dword ptr [ESP + 0x11c]
physicalRuntime_004a5572:
    FLD ST(2)
physicalRuntime_004a5574:
    FCHS
physicalRuntime_004a5576:
    FLD ST(2)
physicalRuntime_004a5578:
    FCHS
physicalRuntime_004a557a:
    FLD ST(2)
physicalRuntime_004a557c:
    FCHS
physicalRuntime_004a557e:
    FXCH ST(2)
physicalRuntime_004a5580:
    FMUL dword ptr [ESP + 0x4]
physicalRuntime_004a5584:
    FXCH ST(1)
physicalRuntime_004a5586:
    FMUL dword ptr [ESP + 0x8]
physicalRuntime_004a558a:
    FADDP ST(1), ST(0)
physicalRuntime_004a558c:
    FXCH ST(1)
physicalRuntime_004a558e:
    FMUL dword ptr [ESP + 0xc]
physicalRuntime_004a5592:
    FADDP ST(1), ST(0)
physicalRuntime_004a5594:
    FSTP dword ptr [ESP + 0x16c]
physicalRuntime_004a559b:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004a559f:
    FMUL ST(3), ST(0)
physicalRuntime_004a55a1:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004a55a5:
    FMUL ST(3), ST(0)
physicalRuntime_004a55a7:
    FXCH ST(3)
physicalRuntime_004a55a9:
    FADDP ST(4), ST(0)
physicalRuntime_004a55ab:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_004a55af:
    FMUL ST(2), ST(0)
physicalRuntime_004a55b1:
    FXCH ST(2)
physicalRuntime_004a55b3:
    FADDP ST(4), ST(0)
physicalRuntime_004a55b5:
    FXCH ST(3)
physicalRuntime_004a55b7:
    FSTP dword ptr [ESP + 0x170]
physicalRuntime_004a55be:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004a55c2:
    FST dword ptr [ESP + 0x15c]
physicalRuntime_004a55c9:
    FMUL st(0), ST(0)
physicalRuntime_004a55cb:
    FSTP dword ptr [ESP + 0x160]
physicalRuntime_004a55d2:
    MOV EDX,dword ptr [EDI + 0x180]
physicalRuntime_004a55d8:
    MOV dword ptr [ESP + 0x120],EDX
physicalRuntime_004a55df:
    MOV EAX,dword ptr [EDI + 0x184]
physicalRuntime_004a55e5:
    MOV dword ptr [ESP + 0x124],EAX
physicalRuntime_004a55ec:
    MOV EDI,dword ptr [EDI + 0x188]
physicalRuntime_004a55f2:
    MOV dword ptr [ESP + 0x128],EDI
physicalRuntime_004a55f9:
    MOV dword ptr [ESP + 0x188],EDX
physicalRuntime_004a5600:
    MOV EAX,dword ptr [ESP + 0x124]
physicalRuntime_004a5607:
    MOV dword ptr [ESP + 0x18c],EAX
physicalRuntime_004a560e:
    MOV EDI,dword ptr [ESP + 0x128]
physicalRuntime_004a5615:
    MOV dword ptr [ESP + 0x190],EDI
physicalRuntime_004a561c:
    MOV dword ptr [ESP + 0x17c],EDX
physicalRuntime_004a5623:
    MOV dword ptr [ESP + 0x180],EAX
physicalRuntime_004a562a:
    MOV dword ptr [ESP + 0x184],EDI
physicalRuntime_004a5631:
    FXCH ST(2)
physicalRuntime_004a5633:
    FST dword ptr [ESP + 0x12c]
physicalRuntime_004a563a:
    FXCH ST(1)
physicalRuntime_004a563c:
    FST dword ptr [ESP + 0x130]
physicalRuntime_004a5643:
    FXCH ST(2)
physicalRuntime_004a5645:
    FST dword ptr [ESP + 0x134]
physicalRuntime_004a564c:
    FLD dword ptr [ESP + 0x120]
physicalRuntime_004a5653:
    FSUBP ST(2), ST(0)
physicalRuntime_004a5655:
    FLD ST(1)
physicalRuntime_004a5657:
    FXCH ST(3)
physicalRuntime_004a5659:
    FSUB dword ptr [ESP + 0x124]
physicalRuntime_004a5660:
    FXCH ST(3)
physicalRuntime_004a5662:
    FMUL st(0), ST(0)
physicalRuntime_004a5664:
    FXCH ST(3)
physicalRuntime_004a5666:
    FST dword ptr [ESP + 0x14]
physicalRuntime_004a566a:
    FXCH ST(1)
physicalRuntime_004a566c:
    FSUB dword ptr [ESP + 0x128]
physicalRuntime_004a5673:
    FST dword ptr [ESP + 0x18]
physicalRuntime_004a5677:
    FXCH ST(2)
physicalRuntime_004a5679:
    FST dword ptr [ESP + 0x138]
physicalRuntime_004a5680:
    FXCH ST(1)
physicalRuntime_004a5682:
    FST dword ptr [ESP + 0x13c]
physicalRuntime_004a5689:
    FMUL st(0), ST(0)
physicalRuntime_004a568b:
    FXCH ST(2)
physicalRuntime_004a568d:
    FST dword ptr [ESP + 0x140]
physicalRuntime_004a5694:
    FXCH ST(2)
physicalRuntime_004a5696:
    FADDP ST(3), ST(0)
physicalRuntime_004a5698:
    FXCH ST(1)
physicalRuntime_004a569a:
    FMUL st(0), ST(0)
physicalRuntime_004a569c:
    FADDP ST(2), ST(0)
physicalRuntime_004a569e:
    FXCH ST(2)
physicalRuntime_004a56a0:
    FCOM ST(1)
physicalRuntime_004a56a2:
    FNSTSW AX
physicalRuntime_004a56a4:
    SAHF
physicalRuntime_004a56a5:
    JBE physicalRuntime_004a56a9
physicalRuntime_004a56a7:
    FST ST(1)
physicalRuntime_004a56a9:
    FSTP ST(0)
physicalRuntime_004a56ab:
    FST dword ptr [ESP + 0x168]
physicalRuntime_004a56b2:
    FLD ST(0)
physicalRuntime_004a56b4:
    FSQRT
physicalRuntime_004a56b6:
    FST dword ptr [ESP + 0x164]
physicalRuntime_004a56bd:
    FCOM dword ptr [physicalRuntimeConstant008fb058]
physicalRuntime_004a56c3:
    FNSTSW AX
physicalRuntime_004a56c5:
    SAHF
physicalRuntime_004a56c6:
    JZ physicalRuntime_004a5c1c
physicalRuntime_004a56cc:
    FLD ST(2)
physicalRuntime_004a56ce:
    FDIV st(0), ST(1)
physicalRuntime_004a56d0:
    FSTP dword ptr [ESP + 0x144]
physicalRuntime_004a56d7:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004a56db:
    FDIV st(0), ST(1)
physicalRuntime_004a56dd:
    FSTP dword ptr [ESP + 0x148]
physicalRuntime_004a56e4:
    FDIVR dword ptr [ESP + 0x18]
physicalRuntime_004a56e8:
    FSTP dword ptr [ESP + 0x14c]
physicalRuntime_004a56ef:
    FDIV ST(1), ST(0)
physicalRuntime_004a56f1:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004a56f5:
    FDIV st(0), ST(1)
physicalRuntime_004a56f7:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_004a56fb:
    FDIVRP ST(2), ST(0)
physicalRuntime_004a56fd:
    FXCH ST(2)
physicalRuntime_004a56ff:
    FSTP dword ptr [ESP + 0x150]
physicalRuntime_004a5706:
    FXCH ST(1)
physicalRuntime_004a5708:
    FSTP dword ptr [ESP + 0x154]
physicalRuntime_004a570f:
    FSTP dword ptr [ESP + 0x158]
physicalRuntime_004a5716:
    FLD dword ptr [ESP + 0x17c]
physicalRuntime_004a571d:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004a5721:
    FCOM ST(1)
physicalRuntime_004a5723:
    FNSTSW AX
physicalRuntime_004a5725:
    SAHF
physicalRuntime_004a5726:
    JNC physicalRuntime_004a572a
physicalRuntime_004a5728:
    FST ST(1)
physicalRuntime_004a572a:
    FLD dword ptr [ESP + 0x188]
physicalRuntime_004a5731:
    FCOM ST(1)
physicalRuntime_004a5733:
    FNSTSW AX
physicalRuntime_004a5735:
    SAHF
physicalRuntime_004a5736:
    JC physicalRuntime_004a573a
physicalRuntime_004a5738:
    FST ST(1)
physicalRuntime_004a573a:
    FSTP ST(0)
physicalRuntime_004a573c:
    FST dword ptr [ESP + 0x188]
physicalRuntime_004a5743:
    FLD dword ptr [ESP + 0x130]
physicalRuntime_004a574a:
    FLD dword ptr [ESP + 0x180]
physicalRuntime_004a5751:
    FCOM ST(1)
physicalRuntime_004a5753:
    FNSTSW AX
physicalRuntime_004a5755:
    SAHF
physicalRuntime_004a5756:
    FXCH ST(1)
physicalRuntime_004a5758:
    JBE physicalRuntime_004a575c
physicalRuntime_004a575a:
    FST ST(1)
physicalRuntime_004a575c:
    FLD dword ptr [ESP + 0x18c]
physicalRuntime_004a5763:
    FCOM ST(1)
physicalRuntime_004a5765:
    FNSTSW AX
physicalRuntime_004a5767:
    SAHF
physicalRuntime_004a5768:
    JC physicalRuntime_004a576c
physicalRuntime_004a576a:
    FST ST(1)
physicalRuntime_004a576c:
    FSTP ST(0)
physicalRuntime_004a576e:
    FST dword ptr [ESP + 0x18c]
physicalRuntime_004a5775:
    FLD dword ptr [ESP + 0x134]
physicalRuntime_004a577c:
    FLD dword ptr [ESP + 0x184]
physicalRuntime_004a5783:
    FCOM ST(1)
physicalRuntime_004a5785:
    FNSTSW AX
physicalRuntime_004a5787:
    SAHF
physicalRuntime_004a5788:
    FXCH ST(1)
physicalRuntime_004a578a:
    JBE physicalRuntime_004a578e
physicalRuntime_004a578c:
    FST ST(1)
physicalRuntime_004a578e:
    FLD dword ptr [ESP + 0x190]
physicalRuntime_004a5795:
    FCOM ST(1)
physicalRuntime_004a5797:
    FNSTSW AX
physicalRuntime_004a5799:
    SAHF
physicalRuntime_004a579a:
    JC physicalRuntime_004a579e
physicalRuntime_004a579c:
    FST ST(1)
physicalRuntime_004a579e:
    FSTP ST(0)
physicalRuntime_004a57a0:
    FST dword ptr [ESP + 0x190]
physicalRuntime_004a57a7:
    FXCH ST(5)
physicalRuntime_004a57a9:
    FSUB dword ptr [ESP + 0x15c]
physicalRuntime_004a57b0:
    FST dword ptr [ESP + 0x18]
physicalRuntime_004a57b4:
    FSTP dword ptr [ESP + 0x17c]
physicalRuntime_004a57bb:
    FXCH ST(2)
physicalRuntime_004a57bd:
    FSUB dword ptr [ESP + 0x15c]
physicalRuntime_004a57c4:
    FSTP dword ptr [ESP + 0x180]
physicalRuntime_004a57cb:
    FXCH ST(1)
physicalRuntime_004a57cd:
    FSUB dword ptr [ESP + 0x15c]
physicalRuntime_004a57d4:
    FSTP dword ptr [ESP + 0x184]
physicalRuntime_004a57db:
    FLD dword ptr [ESP + 0x15c]
physicalRuntime_004a57e2:
    FADD ST(2), ST(0)
physicalRuntime_004a57e4:
    FADD ST(1), ST(0)
physicalRuntime_004a57e6:
    FADDP ST(3), ST(0)
physicalRuntime_004a57e8:
    FXCH ST(1)
physicalRuntime_004a57ea:
    FSTP dword ptr [ESP + 0x188]
physicalRuntime_004a57f1:
    FSTP dword ptr [ESP + 0x18c]
physicalRuntime_004a57f8:
    FSTP dword ptr [ESP + 0x190]
physicalRuntime_004a57ff:
    FLD dword ptr [ESP + 0x144]
physicalRuntime_004a5806:
    FLD ST(0)
physicalRuntime_004a5808:
    FCHS
physicalRuntime_004a580a:
    FLD dword ptr [ESP + 0x148]
physicalRuntime_004a5811:
    FLD ST(0)
physicalRuntime_004a5813:
    FCHS
physicalRuntime_004a5815:
    FLD dword ptr [ESP + 0x14c]
physicalRuntime_004a581c:
    FCHS
physicalRuntime_004a581e:
    FLD dword ptr [ESP + 0x120]
physicalRuntime_004a5825:
    FMUL ST(4), ST(0)
physicalRuntime_004a5827:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_004a582b:
    FLD dword ptr [ESP + 0x124]
physicalRuntime_004a5832:
    FST dword ptr [ESP + 0x14]
physicalRuntime_004a5836:
    FMULP ST(2), ST(0)
physicalRuntime_004a5838:
    FXCH ST(1)
physicalRuntime_004a583a:
    FADDP ST(3), ST(0)
physicalRuntime_004a583c:
    FLD dword ptr [ESP + 0x128]
physicalRuntime_004a5843:
    FMUL ST(1), ST(0)
physicalRuntime_004a5845:
    FXCH ST(1)
physicalRuntime_004a5847:
    FADDP ST(3), ST(0)
physicalRuntime_004a5849:
    FXCH ST(2)
physicalRuntime_004a584b:
    FSTP dword ptr [ESP + 0x174]
physicalRuntime_004a5852:
    FLD dword ptr [ESP + 0x12c]
physicalRuntime_004a5859:
    FMUL st(0), ST(3)
physicalRuntime_004a585b:
    FLD dword ptr [ESP + 0x130]
physicalRuntime_004a5862:
    FMUL st(0), ST(2)
physicalRuntime_004a5864:
    FADDP ST(1), ST(0)
physicalRuntime_004a5866:
    FLD dword ptr [ESP + 0x134]
physicalRuntime_004a586d:
    FLD dword ptr [ESP + 0x14c]
physicalRuntime_004a5874:
    FMUL ST(1), ST(0)
physicalRuntime_004a5876:
    FXCH ST(1)
physicalRuntime_004a5878:
    FADDP ST(2), ST(0)
physicalRuntime_004a587a:
    FXCH ST(1)
physicalRuntime_004a587c:
    FSTP dword ptr [ESP + 0x178]
physicalRuntime_004a5883:
    FLD dword ptr [ESP + 0x188]
physicalRuntime_004a588a:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_004a588e:
    FCOM ST(1)
physicalRuntime_004a5890:
    FNSTSW AX
physicalRuntime_004a5892:
    SAHF
physicalRuntime_004a5893:
    JA physicalRuntime_004a58bb
physicalRuntime_004a5895:
    FLD dword ptr [ESP + 0x180]
physicalRuntime_004a589c:
    FCOMP dword ptr [ESP + 0x18c]
physicalRuntime_004a58a3:
    FNSTSW AX
physicalRuntime_004a58a5:
    SAHF
physicalRuntime_004a58a6:
    JA physicalRuntime_004a58bb
physicalRuntime_004a58a8:
    FLD dword ptr [ESP + 0x184]
physicalRuntime_004a58af:
    FCOMP dword ptr [ESP + 0x190]
physicalRuntime_004a58b6:
    FNSTSW AX
physicalRuntime_004a58b8:
    SAHF
physicalRuntime_004a58b9:
    JBE physicalRuntime_004a58c2
physicalRuntime_004a58bb:
    MOV EAX,0x1
physicalRuntime_004a58c0:
    JMP physicalRuntime_004a58c4
physicalRuntime_004a58c2:
    XOR EAX,EAX
physicalRuntime_004a58c4:
    TEST EAX,EAX
physicalRuntime_004a58c6:
    JNZ physicalRuntime_004a5951
physicalRuntime_004a58cc:
    FCOMP dword ptr [ESP + 0xf0]
physicalRuntime_004a58d3:
    FNSTSW AX
physicalRuntime_004a58d5:
    SAHF
physicalRuntime_004a58d6:
    JA physicalRuntime_004a594b
physicalRuntime_004a58d8:
    FCOMP dword ptr [ESP + 0xe4]
physicalRuntime_004a58df:
    FNSTSW AX
physicalRuntime_004a58e1:
    SAHF
physicalRuntime_004a58e2:
    JC physicalRuntime_004a5947
physicalRuntime_004a58e4:
    FLD dword ptr [ESP + 0x180]
physicalRuntime_004a58eb:
    FCOMP dword ptr [ESP + 0xf4]
physicalRuntime_004a58f2:
    FNSTSW AX
physicalRuntime_004a58f4:
    SAHF
physicalRuntime_004a58f5:
    JA physicalRuntime_004a5943
physicalRuntime_004a58f7:
    FLD dword ptr [ESP + 0x18c]
physicalRuntime_004a58fe:
    FCOMP dword ptr [ESP + 0xe8]
physicalRuntime_004a5905:
    FNSTSW AX
physicalRuntime_004a5907:
    SAHF
physicalRuntime_004a5908:
    JC physicalRuntime_004a593f
physicalRuntime_004a590a:
    FLD dword ptr [ESP + 0x184]
physicalRuntime_004a5911:
    FCOMP dword ptr [ESP + 0xf8]
physicalRuntime_004a5918:
    FNSTSW AX
physicalRuntime_004a591a:
    SAHF
physicalRuntime_004a591b:
    JA physicalRuntime_004a593b
physicalRuntime_004a591d:
    FLD dword ptr [ESP + 0x190]
physicalRuntime_004a5924:
    FCOMP dword ptr [ESP + 0xec]
physicalRuntime_004a592b:
    FNSTSW AX
physicalRuntime_004a592d:
    SAHF
physicalRuntime_004a592e:
    JNC physicalRuntime_004a5934
physicalRuntime_004a5930:
    XOR EAX,EAX
physicalRuntime_004a5932:
    JMP physicalRuntime_004a5957
physicalRuntime_004a5934:
    MOV EAX,0x1
physicalRuntime_004a5939:
    JMP physicalRuntime_004a5957
physicalRuntime_004a593b:
    XOR EAX,EAX
physicalRuntime_004a593d:
    JMP physicalRuntime_004a5957
physicalRuntime_004a593f:
    XOR EAX,EAX
physicalRuntime_004a5941:
    JMP physicalRuntime_004a5957
physicalRuntime_004a5943:
    XOR EAX,EAX
physicalRuntime_004a5945:
    JMP physicalRuntime_004a5957
physicalRuntime_004a5947:
    XOR EAX,EAX
physicalRuntime_004a5949:
    JMP physicalRuntime_004a5957
physicalRuntime_004a594b:
    FSTP ST(0)
physicalRuntime_004a594d:
    XOR EAX,EAX
physicalRuntime_004a594f:
    JMP physicalRuntime_004a5957
physicalRuntime_004a5951:
    FSTP ST(0)
physicalRuntime_004a5953:
    FSTP ST(0)
physicalRuntime_004a5955:
    XOR EAX,EAX
physicalRuntime_004a5957:
    TEST EAX,EAX
physicalRuntime_004a5959:
    JNZ physicalRuntime_004a596a
physicalRuntime_004a595b:
    FSTP ST(2)
physicalRuntime_004a595d:
    FSTP ST(0)
physicalRuntime_004a595f:
    FSTP ST(0)
physicalRuntime_004a5961:
    FSTP ST(0)
physicalRuntime_004a5963:
    XOR EAX,EAX
physicalRuntime_004a5965:
    JMP physicalRuntime_004a5bea
physicalRuntime_004a596a:
    FST dword ptr [ESP + 0x20]
physicalRuntime_004a596e:
    FLD ST(3)
physicalRuntime_004a5970:
    FXCH ST(2)
physicalRuntime_004a5972:
    FST dword ptr [ESP + 0x24]
physicalRuntime_004a5976:
    FXCH ST(3)
physicalRuntime_004a5978:
    FST dword ptr [ESP + 0x28]
physicalRuntime_004a597c:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_004a5983:
    FMUL ST(3), ST(0)
physicalRuntime_004a5985:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004a5989:
    FLD ST(3)
physicalRuntime_004a598b:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_004a5992:
    FMUL ST(1), ST(0)
physicalRuntime_004a5994:
    FXCH ST(1)
physicalRuntime_004a5996:
    FADDP ST(4), ST(0)
physicalRuntime_004a5998:
    FST dword ptr [ESP]
physicalRuntime_004a599b:
    FLD ST(2)
physicalRuntime_004a599d:
    FLD dword ptr [ESP + 0xb4]
physicalRuntime_004a59a4:
    FMUL ST(1), ST(0)
physicalRuntime_004a59a6:
    FXCH ST(1)
physicalRuntime_004a59a8:
    FADDP ST(5), ST(0)
physicalRuntime_004a59aa:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_004a59ae:
    FXCH ST(3)
physicalRuntime_004a59b0:
    FMUL ST(4), ST(0)
physicalRuntime_004a59b2:
    FMUL ST(2), ST(0)
physicalRuntime_004a59b4:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_004a59b8:
    FXCH ST(4)
physicalRuntime_004a59ba:
    FSUBRP ST(5), ST(0)
physicalRuntime_004a59bc:
    FXCH ST(3)
physicalRuntime_004a59be:
    FSUB dword ptr [ESP + 0x88]
physicalRuntime_004a59c5:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_004a59c9:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_004a59d0:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_004a59d4:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004a59d8:
    FSUBRP ST(1), ST(0)
physicalRuntime_004a59da:
    FLD ST(5)
physicalRuntime_004a59dc:
    FXCH ST(1)
physicalRuntime_004a59de:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_004a59e2:
    FMUL st(0), ST(3)
physicalRuntime_004a59e4:
    FXCH ST(3)
physicalRuntime_004a59e6:
    FMUL st(0), ST(0)
physicalRuntime_004a59e8:
    FXCH ST(1)
physicalRuntime_004a59ea:
    FSUB dword ptr [ESP + 0x90]
physicalRuntime_004a59f1:
    FXCH ST(3)
physicalRuntime_004a59f3:
    FSUBR dword ptr [ESP + 0xac]
physicalRuntime_004a59fa:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_004a59fe:
    FXCH ST(1)
physicalRuntime_004a5a00:
    FSUBR dword ptr [ESP + 0xb4]
physicalRuntime_004a5a07:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_004a5a0b:
    FXCH ST(1)
physicalRuntime_004a5a0d:
    FMULP ST(3), ST(0)
physicalRuntime_004a5a0f:
    FMUL dword ptr [ESP + 0x30]
physicalRuntime_004a5a13:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004a5a17:
    FMULP ST(4), ST(0)
physicalRuntime_004a5a19:
    FADDP ST(3), ST(0)
physicalRuntime_004a5a1b:
    FXCH ST(1)
physicalRuntime_004a5a1d:
    FADDP ST(2), ST(0)
physicalRuntime_004a5a1f:
    FSUBR dword ptr [physicalRuntimeConstant008fb05c]
physicalRuntime_004a5a25:
    FST dword ptr [ESP + 0xc]
physicalRuntime_004a5a29:
    FCOMP dword ptr [physicalRuntimeConstant008fb058]
physicalRuntime_004a5a2f:
    FNSTSW AX
physicalRuntime_004a5a31:
    SAHF
physicalRuntime_004a5a32:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_004a5a39:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_004a5a3d:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_004a5a44:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_004a5a48:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004a5a4c:
    JZ physicalRuntime_004a5c0f
physicalRuntime_004a5a52:
    FXCH ST(5)
physicalRuntime_004a5a54:
    FDIV dword ptr [ESP + 0xc]
physicalRuntime_004a5a58:
    FCOM dword ptr [physicalRuntimeConstant008fb058]
physicalRuntime_004a5a5e:
    FNSTSW AX
physicalRuntime_004a5a60:
    SAHF
physicalRuntime_004a5a61:
    JNC physicalRuntime_004a5a71
physicalRuntime_004a5a63:
    FSTP ST(0)
physicalRuntime_004a5a65:
    FLD dword ptr [physicalRuntimeConstant008fb058]
physicalRuntime_004a5a6b:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_004a5a6f:
    JMP physicalRuntime_004a5a89
physicalRuntime_004a5a71:
    FLD dword ptr [ESP + 0xcc]
physicalRuntime_004a5a78:
    FCOM ST(1)
physicalRuntime_004a5a7a:
    FNSTSW AX
physicalRuntime_004a5a7c:
    SAHF
physicalRuntime_004a5a7d:
    FXCH ST(1)
physicalRuntime_004a5a7f:
    JC physicalRuntime_004a5a83
physicalRuntime_004a5a81:
    FST ST(1)
physicalRuntime_004a5a83:
    FSTP ST(0)
physicalRuntime_004a5a85:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_004a5a89:
    FXCH ST(4)
physicalRuntime_004a5a8b:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_004a5a8f:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_004a5a93:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004a5a97:
    FMUL ST(1), ST(0)
physicalRuntime_004a5a99:
    FXCH ST(1)
physicalRuntime_004a5a9b:
    FADD st(0), ST(4)
physicalRuntime_004a5a9d:
    FLD dword ptr [ESP]
physicalRuntime_004a5aa0:
    FMUL st(0), ST(2)
physicalRuntime_004a5aa2:
    FXCH ST(2)
physicalRuntime_004a5aa4:
    FMUL dword ptr [ESP + 0x18]
physicalRuntime_004a5aa8:
    FADD st(0), ST(3)
physicalRuntime_004a5aaa:
    FSUB st(0), ST(4)
physicalRuntime_004a5aac:
    FXCH ST(2)
physicalRuntime_004a5aae:
    FADD dword ptr [ESP + 0x1c]
physicalRuntime_004a5ab2:
    FXCH ST(1)
physicalRuntime_004a5ab4:
    FSUB dword ptr [ESP + 0x8]
physicalRuntime_004a5ab8:
    FXCH ST(1)
physicalRuntime_004a5aba:
    FSUB dword ptr [ESP + 0x14]
physicalRuntime_004a5abe:
    FXCH ST(1)
physicalRuntime_004a5ac0:
    FMUL st(0), ST(7)
physicalRuntime_004a5ac2:
    FXCH ST(1)
physicalRuntime_004a5ac4:
    FMUL st(0), ST(6)
physicalRuntime_004a5ac6:
    FADDP ST(1), ST(0)
physicalRuntime_004a5ac8:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004a5acc:
    FMUL ST(2), ST(0)
physicalRuntime_004a5ace:
    FXCH ST(2)
physicalRuntime_004a5ad0:
    FADDP ST(1), ST(0)
physicalRuntime_004a5ad2:
    FST dword ptr [ESP + 0xc]
physicalRuntime_004a5ad6:
    FCOMP dword ptr [physicalRuntimeConstant008fb058]
physicalRuntime_004a5adc:
    FNSTSW AX
physicalRuntime_004a5ade:
    SAHF
physicalRuntime_004a5adf:
    JNC physicalRuntime_004a5ae9
physicalRuntime_004a5ae1:
    FLD dword ptr [physicalRuntimeConstant008fb058]
physicalRuntime_004a5ae7:
    JMP physicalRuntime_004a5aff
physicalRuntime_004a5ae9:
    FLD dword ptr [ESP + 0x164]
physicalRuntime_004a5af0:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_004a5af4:
    FCOM ST(1)
physicalRuntime_004a5af6:
    FNSTSW AX
physicalRuntime_004a5af8:
    SAHF
physicalRuntime_004a5af9:
    JA physicalRuntime_004a5afd
physicalRuntime_004a5afb:
    FST ST(1)
physicalRuntime_004a5afd:
    FSTP ST(0)
physicalRuntime_004a5aff:
    FMUL ST(6), ST(0)
physicalRuntime_004a5b01:
    FMUL ST(5), ST(0)
physicalRuntime_004a5b03:
    FMULP ST(1), ST(0)
physicalRuntime_004a5b05:
    FXCH ST(4)
physicalRuntime_004a5b07:
    FST dword ptr [ESP + 0x24]
physicalRuntime_004a5b0b:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_004a5b0f:
    FADD st(0), ST(6)
physicalRuntime_004a5b11:
    FSUB st(0), ST(4)
physicalRuntime_004a5b13:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004a5b17:
    FADDP ST(2), ST(0)
physicalRuntime_004a5b19:
    FLD ST(3)
physicalRuntime_004a5b1b:
    FADD st(0), ST(6)
physicalRuntime_004a5b1d:
    FSUB st(0), ST(3)
physicalRuntime_004a5b1f:
    FXCH ST(2)
physicalRuntime_004a5b21:
    FSUB dword ptr [ESP + 0x1c]
physicalRuntime_004a5b25:
    FXCH ST(1)
physicalRuntime_004a5b27:
    FMUL dword ptr [ESP + 0x4]
physicalRuntime_004a5b2b:
    FXCH ST(1)
physicalRuntime_004a5b2d:
    FMUL dword ptr [ESP]
physicalRuntime_004a5b30:
    FADDP ST(1), ST(0)
physicalRuntime_004a5b32:
    FXCH ST(1)
physicalRuntime_004a5b34:
    FMUL dword ptr [ESP + 0x18]
physicalRuntime_004a5b38:
    FADDP ST(1), ST(0)
physicalRuntime_004a5b3a:
    FST dword ptr [ESP + 0xc]
physicalRuntime_004a5b3e:
    FCOMP dword ptr [physicalRuntimeConstant008fb058]
physicalRuntime_004a5b44:
    FNSTSW AX
physicalRuntime_004a5b46:
    SAHF
physicalRuntime_004a5b47:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_004a5b4b:
    JNC physicalRuntime_004a5b55
physicalRuntime_004a5b4d:
    FLD dword ptr [physicalRuntimeConstant008fb058]
physicalRuntime_004a5b53:
    JMP physicalRuntime_004a5b6b
physicalRuntime_004a5b55:
    FLD dword ptr [ESP + 0xcc]
physicalRuntime_004a5b5c:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_004a5b60:
    FCOM ST(1)
physicalRuntime_004a5b62:
    FNSTSW AX
physicalRuntime_004a5b64:
    SAHF
physicalRuntime_004a5b65:
    JA physicalRuntime_004a5b69
physicalRuntime_004a5b67:
    FST ST(1)
physicalRuntime_004a5b69:
    FSTP ST(0)
physicalRuntime_004a5b6b:
    FXCH ST(3)
physicalRuntime_004a5b6d:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_004a5b71:
    FXCH ST(4)
physicalRuntime_004a5b73:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_004a5b77:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_004a5b7b:
    FMUL st(0), ST(2)
physicalRuntime_004a5b7d:
    FADDP ST(3), ST(0)
physicalRuntime_004a5b7f:
    FLD dword ptr [ESP]
physicalRuntime_004a5b82:
    FMUL st(0), ST(2)
physicalRuntime_004a5b84:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_004a5b88:
    FMULP ST(3), ST(0)
physicalRuntime_004a5b8a:
    FXCH ST(2)
physicalRuntime_004a5b8c:
    FADDP ST(1), ST(0)
physicalRuntime_004a5b8e:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004a5b92:
    FADDP ST(2), ST(0)
physicalRuntime_004a5b94:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_004a5b98:
    FADDP ST(5), ST(0)
physicalRuntime_004a5b9a:
    FXCH ST(4)
physicalRuntime_004a5b9c:
    FSUBP ST(2), ST(0)
physicalRuntime_004a5b9e:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004a5ba2:
    FADDP ST(3), ST(0)
physicalRuntime_004a5ba4:
    FSUBRP ST(2), ST(0)
physicalRuntime_004a5ba6:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_004a5baa:
    FXCH ST(1)
physicalRuntime_004a5bac:
    FMUL st(0), ST(0)
physicalRuntime_004a5bae:
    FXCH ST(2)
physicalRuntime_004a5bb0:
    FMUL st(0), ST(0)
physicalRuntime_004a5bb2:
    FXCH ST(1)
physicalRuntime_004a5bb4:
    FADD dword ptr [ESP + 0x20]
physicalRuntime_004a5bb8:
    FSUBP ST(3), ST(0)
physicalRuntime_004a5bba:
    FADDP ST(1), ST(0)
physicalRuntime_004a5bbc:
    FXCH ST(1)
physicalRuntime_004a5bbe:
    FMUL st(0), ST(0)
physicalRuntime_004a5bc0:
    FADDP ST(1), ST(0)
physicalRuntime_004a5bc2:
    FSQRT
physicalRuntime_004a5bc4:
    FLD dword ptr [ESP + 0xc4]
physicalRuntime_004a5bcb:
    FADD dword ptr [ESP + 0x15c]
physicalRuntime_004a5bd2:
    FCHS
physicalRuntime_004a5bd4:
    FADDP ST(1), ST(0)
physicalRuntime_004a5bd6:
    FCOMP dword ptr [physicalRuntimeConstant008fb058]
physicalRuntime_004a5bdc:
    FNSTSW AX
physicalRuntime_004a5bde:
    SAHF
physicalRuntime_004a5bdf:
    JC physicalRuntime_004a5be5
physicalRuntime_004a5be1:
    XOR EAX,EAX
physicalRuntime_004a5be3:
    JMP physicalRuntime_004a5bea
physicalRuntime_004a5be5:
    MOV EAX,0x1
physicalRuntime_004a5bea:
    TEST EAX,EAX
physicalRuntime_004a5bec:
    JNZ physicalRuntime_004a5cd9
physicalRuntime_004a5bf2:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931310]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004a5bf7:
    INC EBX
physicalRuntime_004a5bf8:
    CMP EBX,EAX
physicalRuntime_004a5bfa:
    JL physicalRuntime_004a541f
physicalRuntime_004a5c00:
    MOV EAX,0x1
physicalRuntime_004a5c05:
    ADD ESP,0x194
physicalRuntime_004a5c0b:
    POP EBX
physicalRuntime_004a5c0c:
    POP ESI
physicalRuntime_004a5c0d:
    POP EDI
physicalRuntime_004a5c0e:
    RET
physicalRuntime_004a5c0f:
    FSTP ST(5)
physicalRuntime_004a5c11:
    FLD dword ptr [physicalRuntimeConstant008fb068]
physicalRuntime_004a5c17:
    JMP physicalRuntime_004a5a71
physicalRuntime_004a5c1c:
    FSTP ST(0)
physicalRuntime_004a5c1e:
    MOV dword ptr [ESP + 0x144],0x3f800000
physicalRuntime_004a5c29:
    XOR EAX,EAX
physicalRuntime_004a5c2b:
    XOR EDX,EDX
physicalRuntime_004a5c2d:
    MOV dword ptr [ESP + 0x148],EAX
physicalRuntime_004a5c34:
    MOV dword ptr [ESP + 0x14c],EDX
physicalRuntime_004a5c3b:
    JMP physicalRuntime_004a56ef
physicalRuntime_004a5c40:
    FSTP ST(0)
physicalRuntime_004a5c42:
    FSTP ST(1)
physicalRuntime_004a5c44:
    FSTP ST(1)
physicalRuntime_004a5c46:
    FSTP ST(1)
physicalRuntime_004a5c48:
    FLD dword ptr [physicalRuntimeConstant008fb05c]
physicalRuntime_004a5c4e:
    XOR EAX,EAX
physicalRuntime_004a5c50:
    XOR EDX,EDX
physicalRuntime_004a5c52:
    MOV dword ptr [ESP + 0x114],0x3f800000
physicalRuntime_004a5c5d:
    FLD dword ptr [physicalRuntimeConstant008fb058]
physicalRuntime_004a5c63:
    MOV dword ptr [ESP + 0x118],EAX
physicalRuntime_004a5c6a:
    FLD dword ptr [physicalRuntimeConstant008fb058]
physicalRuntime_004a5c70:
    MOV dword ptr [ESP + 0x11c],EDX
physicalRuntime_004a5c77:
    JMP physicalRuntime_004a5572
physicalRuntime_004a5c7c:
    FSTP ST(0)
physicalRuntime_004a5c7e:
    MOV dword ptr [ESP + 0xac],0x3f800000
physicalRuntime_004a5c89:
    XOR EAX,EAX
physicalRuntime_004a5c8b:
    XOR EDX,EDX
physicalRuntime_004a5c8d:
    MOV dword ptr [ESP + 0xb0],EAX
physicalRuntime_004a5c94:
    MOV dword ptr [ESP + 0xb4],EDX
physicalRuntime_004a5c9b:
    JMP physicalRuntime_004a529d
physicalRuntime_004a5ca0:
    FSTP ST(0)
physicalRuntime_004a5ca2:
    FSTP ST(2)
physicalRuntime_004a5ca4:
    FSTP ST(1)
physicalRuntime_004a5ca6:
    FSTP ST(0)
physicalRuntime_004a5ca8:
    FLD dword ptr [physicalRuntimeConstant008fb05c]
physicalRuntime_004a5cae:
    XOR EAX,EAX
physicalRuntime_004a5cb0:
    MOV dword ptr [ESP + 0x7c],0x3f800000
physicalRuntime_004a5cb8:
    FLD dword ptr [physicalRuntimeConstant008fb058]
physicalRuntime_004a5cbe:
    MOV dword ptr [ESP + 0x80],EAX
physicalRuntime_004a5cc5:
    XOR EAX,EAX
physicalRuntime_004a5cc7:
    FLD dword ptr [physicalRuntimeConstant008fb058]
physicalRuntime_004a5ccd:
    MOV dword ptr [ESP + 0x84],EAX
physicalRuntime_004a5cd4:
    JMP physicalRuntime_004a512f
physicalRuntime_004a5cd9:
    XOR EAX,EAX
physicalRuntime_004a5cdb:
    ADD ESP,0x194
physicalRuntime_004a5ce1:
    POP EBX
physicalRuntime_004a5ce2:
    POP ESI
physicalRuntime_004a5ce3:
    POP EDI
physicalRuntime_004a5ce4:
    RET
physicalRuntime_004a5ce5:
    FSTP ST(1)
physicalRuntime_004a5ce7:
    FSTP ST(0)
physicalRuntime_004a5ce9:
    JMP physicalRuntime_004a5c00
