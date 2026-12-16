//Complete original004780e8; recovery\native\output\garage_physical_runtime_tails\function_004780e8.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004780e8:
    PUSH EDI
physicalRuntime_004780e9:
    SUB ESP,0x6c
physicalRuntime_004780ec:
    MOV EDI,ECX
physicalRuntime_004780ee:
    MOV ECX,EDI
physicalRuntime_004780f0:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_004780f5:
    LEA ECX,[ESP + 0x24]
physicalRuntime_004780f9:
    LEA EDX,[ESP + 0x48]
physicalRuntime_004780fd:
    PUSH dword ptr [EDI + 0x1c4]
physicalRuntime_00478103:
    PUSH EDX
physicalRuntime_00478104:
    PUSH ECX
physicalRuntime_00478105:
    LEA EDX,[ESP + 0x18]
physicalRuntime_00478109:
    MOV ECX,EAX
physicalRuntime_0047810b:
    PUSH EDX
physicalRuntime_0047810c:
    LEA EDX,[ESP + 0x10]
physicalRuntime_00478110:
    PUSH EDX
physicalRuntime_00478111:
    CALL Native0046ff38
physicalRuntime_00478116:
    FLD dword ptr [ESP]
physicalRuntime_00478119:
    FSUB dword ptr [ESP + 0xc]
physicalRuntime_0047811d:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_00478121:
    FSUB dword ptr [ESP + 0x10]
physicalRuntime_00478125:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_00478129:
    FSUB dword ptr [ESP + 0x14]
physicalRuntime_0047812d:
    FLD dword ptr [ESP + 0x74]
physicalRuntime_00478131:
    FDIV ST(3), ST(0)
physicalRuntime_00478133:
    FDIV ST(2), ST(0)
physicalRuntime_00478135:
    FDIVP ST(1), ST(0)
physicalRuntime_00478137:
    FXCH ST(2)
physicalRuntime_00478139:
    FSTP dword ptr [EDI + 0x168]
physicalRuntime_0047813f:
    FSTP dword ptr [EDI + 0x16c]
physicalRuntime_00478145:
    FSTP dword ptr [EDI + 0x170]
physicalRuntime_0047814b:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_0047814f:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_00478153:
    FMUL st(0), ST(1)
physicalRuntime_00478155:
    FST dword ptr [ESP + 0x54]
physicalRuntime_00478159:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0047815d:
    FLD ST(0)
physicalRuntime_0047815f:
    FMUL dword ptr [ESP + 0x38]
physicalRuntime_00478163:
    FST dword ptr [ESP + 0x58]
physicalRuntime_00478167:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_0047816b:
    FLD ST(0)
physicalRuntime_0047816d:
    FMUL dword ptr [ESP + 0x40]
physicalRuntime_00478171:
    FST dword ptr [ESP + 0x5c]
physicalRuntime_00478175:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_00478179:
    FMULP ST(5), ST(0)
physicalRuntime_0047817b:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_0047817f:
    FLD ST(0)
physicalRuntime_00478181:
    FMULP ST(4), ST(0)
physicalRuntime_00478183:
    FXCH ST(3)
physicalRuntime_00478185:
    FADDP ST(5), ST(0)
physicalRuntime_00478187:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0047818b:
    FLD ST(0)
physicalRuntime_0047818d:
    FMULP ST(2), ST(0)
physicalRuntime_0047818f:
    FXCH ST(1)
physicalRuntime_00478191:
    FADDP ST(5), ST(0)
physicalRuntime_00478193:
    FMUL st(0), ST(5)
physicalRuntime_00478195:
    FMULP ST(2), ST(0)
physicalRuntime_00478197:
    FXCH ST(1)
physicalRuntime_00478199:
    FSUBP ST(3), ST(0)
physicalRuntime_0047819b:
    FLD ST(1)
physicalRuntime_0047819d:
    FMULP ST(1), ST(0)
physicalRuntime_0047819f:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_004781a3:
    FMUL ST(1), ST(0)
physicalRuntime_004781a5:
    FXCH ST(1)
physicalRuntime_004781a7:
    FSUBP ST(3), ST(0)
physicalRuntime_004781a9:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_004781ad:
    FLD ST(0)
physicalRuntime_004781af:
    FLD ST(5)
physicalRuntime_004781b1:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_004781b5:
    FMUL ST(2), ST(0)
physicalRuntime_004781b7:
    FXCH ST(1)
physicalRuntime_004781b9:
    FMUL st(0), ST(4)
physicalRuntime_004781bb:
    FXCH ST(2)
physicalRuntime_004781bd:
    FMUL dword ptr [ESP + 0x24]
physicalRuntime_004781c1:
    FSUBP ST(6), ST(0)
physicalRuntime_004781c3:
    FLD ST(0)
physicalRuntime_004781c5:
    FMUL st(0), ST(3)
physicalRuntime_004781c7:
    FSUBP ST(2), ST(0)
physicalRuntime_004781c9:
    FXCH ST(1)
physicalRuntime_004781cb:
    FDIV st(0), ST(5)
physicalRuntime_004781cd:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_004781d1:
    FXCH ST(3)
physicalRuntime_004781d3:
    FCHS
physicalRuntime_004781d5:
    FMUL st(0), ST(2)
physicalRuntime_004781d7:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_004781db:
    FMUL ST(4), ST(0)
physicalRuntime_004781dd:
    FXCH ST(4)
physicalRuntime_004781df:
    FADDP ST(1), ST(0)
physicalRuntime_004781e1:
    FDIV st(0), ST(4)
physicalRuntime_004781e3:
    FXCH ST(3)
physicalRuntime_004781e5:
    FMUL ST(5), ST(0)
physicalRuntime_004781e7:
    FXCH ST(3)
physicalRuntime_004781e9:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_004781ed:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_004781f1:
    FSUBRP ST(5), ST(0)
physicalRuntime_004781f3:
    FXCH ST(3)
physicalRuntime_004781f5:
    FDIV ST(4), ST(0)
physicalRuntime_004781f7:
    FXCH ST(4)
physicalRuntime_004781f9:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_004781fd:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_00478201:
    FLD ST(0)
physicalRuntime_00478203:
    FCHS
physicalRuntime_00478205:
    FMUL st(0), ST(2)
physicalRuntime_00478207:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_0047820b:
    FLD ST(0)
physicalRuntime_0047820d:
    FMUL st(0), ST(6)
physicalRuntime_0047820f:
    FADDP ST(2), ST(0)
physicalRuntime_00478211:
    FXCH ST(1)
physicalRuntime_00478213:
    FDIV st(0), ST(6)
physicalRuntime_00478215:
    FLD ST(1)
physicalRuntime_00478217:
    FXCH ST(1)
physicalRuntime_00478219:
    FSTP dword ptr [ESP + 0x68]
physicalRuntime_0047821d:
    FMUL st(0), ST(4)
physicalRuntime_0047821f:
    FXCH ST(2)
physicalRuntime_00478221:
    FMUL ST(4), ST(0)
physicalRuntime_00478223:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_00478227:
    FMUL ST(4), ST(0)
physicalRuntime_00478229:
    FXCH ST(3)
physicalRuntime_0047822b:
    FSUBP ST(4), ST(0)
physicalRuntime_0047822d:
    FXCH ST(3)
physicalRuntime_0047822f:
    FDIV st(0), ST(6)
physicalRuntime_00478231:
    FXCH ST(2)
physicalRuntime_00478233:
    FCHS
physicalRuntime_00478235:
    FMUL ST(5), ST(0)
physicalRuntime_00478237:
    FXCH ST(4)
physicalRuntime_00478239:
    FADDP ST(5), ST(0)
physicalRuntime_0047823b:
    FXCH ST(4)
physicalRuntime_0047823d:
    FDIV st(0), ST(5)
physicalRuntime_0047823f:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_00478243:
    FMUL st(0), ST(5)
physicalRuntime_00478245:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_00478249:
    FSUBRP ST(1), ST(0)
physicalRuntime_0047824b:
    FDIV st(0), ST(6)
physicalRuntime_0047824d:
    FXCH ST(4)
physicalRuntime_0047824f:
    FMUL dword ptr [ESP + 0x40]
physicalRuntime_00478253:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_00478257:
    FMUL ST(6), ST(0)
physicalRuntime_00478259:
    FXCH ST(6)
physicalRuntime_0047825b:
    FADDP ST(1), ST(0)
physicalRuntime_0047825d:
    FDIV st(0), ST(6)
physicalRuntime_0047825f:
    FXCH ST(5)
physicalRuntime_00478261:
    FMULP ST(3), ST(0)
physicalRuntime_00478263:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_00478267:
    FSUBRP ST(3), ST(0)
physicalRuntime_00478269:
    FXCH ST(5)
physicalRuntime_0047826b:
    FDIVP ST(2), ST(0)
physicalRuntime_0047826d:
    FXCH ST(2)
physicalRuntime_0047826f:
    FMUL dword ptr [ESP + 0x50]
physicalRuntime_00478273:
    FLD dword ptr [ESP + 0x68]
physicalRuntime_00478277:
    FMUL dword ptr [ESP + 0x4c]
physicalRuntime_0047827b:
    FADDP ST(1), ST(0)
physicalRuntime_0047827d:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_00478281:
    FMUL dword ptr [ESP + 0x48]
physicalRuntime_00478285:
    FADDP ST(1), ST(0)
physicalRuntime_00478287:
    FST dword ptr [ESP + 0x18]
physicalRuntime_0047828b:
    FXCH ST(3)
physicalRuntime_0047828d:
    FMUL dword ptr [ESP + 0x50]
physicalRuntime_00478291:
    FXCH ST(2)
physicalRuntime_00478293:
    FMUL dword ptr [ESP + 0x4c]
physicalRuntime_00478297:
    FADDP ST(2), ST(0)
physicalRuntime_00478299:
    FLD dword ptr [ESP + 0x64]
physicalRuntime_0047829d:
    FMUL dword ptr [ESP + 0x48]
physicalRuntime_004782a1:
    FADDP ST(2), ST(0)
physicalRuntime_004782a3:
    FXCH ST(1)
physicalRuntime_004782a5:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_004782a9:
    FXCH ST(1)
physicalRuntime_004782ab:
    FMUL dword ptr [ESP + 0x50]
physicalRuntime_004782af:
    FXCH ST(3)
physicalRuntime_004782b1:
    FMUL dword ptr [ESP + 0x4c]
physicalRuntime_004782b5:
    FADDP ST(3), ST(0)
physicalRuntime_004782b7:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_004782bb:
    FMUL dword ptr [ESP + 0x48]
physicalRuntime_004782bf:
    FADDP ST(3), ST(0)
physicalRuntime_004782c1:
    FXCH ST(2)
physicalRuntime_004782c3:
    FST dword ptr [ESP + 0x20]
physicalRuntime_004782c7:
    FLD dword ptr [ESP + 0x74]
physicalRuntime_004782cb:
    FDIV ST(2), ST(0)
physicalRuntime_004782cd:
    FDIV ST(3), ST(0)
physicalRuntime_004782cf:
    FDIVP ST(1), ST(0)
physicalRuntime_004782d1:
    FXCH ST(1)
physicalRuntime_004782d3:
    FSTP dword ptr [EDI + 0x174]
physicalRuntime_004782d9:
    FXCH ST(1)
physicalRuntime_004782db:
    FSTP dword ptr [EDI + 0x178]
physicalRuntime_004782e1:
    FSTP dword ptr [EDI + 0x17c]
physicalRuntime_004782e7:
    ADD ESP,0x6c
physicalRuntime_004782ea:
    POP EDI
physicalRuntime_004782eb:
    RET 0x4
