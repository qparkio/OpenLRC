//Complete native 0045d138 from output/garage_engine_sound_owner; source only.
engine_0045d138:
    PUSH EDI
engine_0045d139:
    PUSH EBP
engine_0045d13a:
    SUB ESP,0x18
engine_0045d13d:
    MOV EBP,ECX
engine_0045d13f:
    CMP dword ptr [EBP + 0x2c],0x0
engine_0045d143:
    JZ engine_0045d28c
engine_0045d149:
    MOV EDX,dword ptr [EBP + 0x20]
engine_0045d14c:
    MOV EAX,dword ptr [EBP + 0x18]
engine_0045d14f:
    MOV EDI,dword ptr [ESP + 0x24]
engine_0045d153:
    FLD dword ptr [EBP + 0x24]
engine_0045d156:
    FSUB dword ptr [EAX + EDX*0x4]
engine_0045d159:
    FADD dword ptr [ESP + 0x24]
engine_0045d15d:
    MOV EDX,dword ptr [EBP + 0x20]
engine_0045d160:
    MOV EAX,dword ptr [EBP + 0x18]
engine_0045d163:
    FSTP dword ptr [EBP + 0x24]
engine_0045d166:
    MOV dword ptr [EAX + EDX*0x4],EDI
engine_0045d169:
    MOV EAX,dword ptr [EBP + 0x20]
engine_0045d16c:
    INC EAX
engine_0045d16d:
    MOV EDX,dword ptr [EBP + 0x1c]
engine_0045d170:
    MOV dword ptr [EBP + 0x20],EAX
engine_0045d173:
    CMP EAX,EDX
engine_0045d175:
    JL engine_0045d181
engine_0045d177:
    MOV dword ptr [EBP + 0x20],0x0
engine_0045d17e:
    MOV EDX,dword ptr [EBP + 0x1c]
engine_0045d181:
    MOV dword ptr [ESP + 0xc],EDX
engine_0045d185:
    LEA EAX,[ESP + 0x8]
engine_0045d189:
    FILD dword ptr [ESP + 0xc]
engine_0045d18d:
    FDIVR dword ptr [EBP + 0x24]
engine_0045d190:
    FSTP dword ptr [ESP + 0x14]
engine_0045d194:
    PUSH EAX
engine_0045d195:
    PUSH dword ptr [EBP + 0x2c]
engine_0045d198:
    CALL dword ptr [engineSoundIsPlaying]
engine_0045d19d:
    TEST EAX,EAX
engine_0045d19f:
    JZ engine_0045d1f3
engine_0045d1a1:
    MOV EDI,dword ptr [EBP + 0x28]
engine_0045d1a4:
    TEST EDI,EDI
engine_0045d1a6:
    JZ engine_0045d1e6
engine_0045d1a8:
    MOV ECX,dword ptr [EBP + 0xc]
engine_0045d1ab:
    TEST ECX,ECX
engine_0045d1ad:
    JZ engine_0045d2c6
engine_0045d1b3:
    CMP dword ptr [EBP + 0x8],0x0
engine_0045d1b7:
    JLE engine_0045d2c6
engine_0045d1bd:
    MOV EDX,dword ptr [EDI]
engine_0045d1bf:
    LEA EAX,[EBP + 0x2c]
engine_0045d1c2:
    PUSH EAX
engine_0045d1c3:
    PUSH ECX
engine_0045d1c4:
    PUSH EDI
engine_0045d1c5:
    CALL dword ptr [EDX + 0x14]
engine_0045d1c8:
    TEST EAX,EAX
engine_0045d1ca:
    JNZ engine_0045d1e6
engine_0045d1cc:
    LEA EAX,[EBP + 0x30]
engine_0045d1cf:
    PUSH EAX
engine_0045d1d0:
    PUSH offset engineSoundText009c662c
engine_0045d1d5:
    PUSH dword ptr [EBP + 0x2c]
engine_0045d1d8:
    CALL dword ptr [engineSoundGetParameter]
engine_0045d1dd:
    TEST EAX,EAX
engine_0045d1df:
    JZ engine_0045d1ee
engine_0045d1e1:
    JMP engine_0045d294
engine_0045d1e6:
    XOR EAX,EAX
engine_0045d1e8:
    MOV dword ptr [EBP + 0x2c],EAX
engine_0045d1eb:
    MOV dword ptr [EBP + 0x30],EAX
engine_0045d1ee:
    MOV byte ptr [ESP + 0x8],0x0
engine_0045d1f3:
    MOVZX EAX,byte ptr [ESP + 0x8]
engine_0045d1f8:
    TEST EAX,EAX
engine_0045d1fa:
    JNZ engine_0045d20e
engine_0045d1fc:
    PUSH dword ptr [EBP + 0x2c]
engine_0045d1ff:
    CALL dword ptr [engineSoundStart]
engine_0045d204:
    MOV EDI,EAX
engine_0045d206:
    TEST EDI,EDI
engine_0045d208:
    JNZ engine_0045d369
engine_0045d20e:
    FLD dword ptr [ESP + 0x14]
engine_0045d212:
    LEA EDX,[ESP + 0x4]
engine_0045d216:
    LEA EAX,[ESP]
engine_0045d219:
    FMUL dword ptr [engineSoundConstant008fa5b4]
engine_0045d21f:
    FDIV dword ptr [engineSoundConstant008fa5b8]
engine_0045d225:
    FSTP dword ptr [ESP + 0x14]
engine_0045d229:
    PUSH EAX
engine_0045d22a:
    PUSH EDX
engine_0045d22b:
    PUSH dword ptr [EBP + 0x30]
engine_0045d22e:
    CALL dword ptr [engineSoundGetRange]
engine_0045d233:
    TEST EAX,EAX
engine_0045d235:
    JNZ engine_0045d337
engine_0045d23b:
    FLD dword ptr [ESP + 0x4]
engine_0045d23f:
    FLD dword ptr [ESP + 0x14]
engine_0045d243:
    FCOMP ST(1)
engine_0045d245:
    FNSTSW AX
engine_0045d247:
    SAHF
engine_0045d248:
    JC engine_0045d25e
engine_0045d24a:
    FSTP ST(0)
engine_0045d24c:
    FLD dword ptr [ESP]
engine_0045d24f:
    FLD dword ptr [ESP + 0x14]
engine_0045d253:
    FCOM ST(1)
engine_0045d255:
    FNSTSW AX
engine_0045d257:
    SAHF
engine_0045d258:
    JA engine_0045d25c
engine_0045d25a:
    FST ST(1)
engine_0045d25c:
    FSTP ST(0)
engine_0045d25e:
    ADD ESP,-0x8
engine_0045d261:
    MOV EAX,dword ptr [EBP + 0x30]
engine_0045d264:
    MOV dword ptr [ESP],EAX
engine_0045d267:
    FSTP dword ptr [ESP + 0x4]
engine_0045d26b:
    CALL dword ptr [engineSoundSetValue]
engine_0045d270:
    TEST EAX,EAX
engine_0045d272:
    JNZ engine_0045d305
engine_0045d278:
    PUSH dword ptr [ESP + 0x2c]
engine_0045d27c:
    PUSH dword ptr [ESP + 0x2c]
engine_0045d280:
    PUSH dword ptr [EBP + 0x2c]
engine_0045d283:
    CALL dword ptr [engineSoundSet3DAttributes]
engine_0045d288:
    TEST EAX,EAX
engine_0045d28a:
    JNZ engine_0045d2d0
engine_0045d28c:
    ADD ESP,0x18
engine_0045d28f:
    POP EBP
engine_0045d290:
    POP EDI
engine_0045d291:
    RET 0x10
engine_0045d294:
    MOV ECX,offset engineSoundText009c65c0
engine_0045d299:
    MOV EDX,0x28
engine_0045d29e:
    CALL engineSoundDiagnosticContext
engine_0045d2a3:
    PUSH offset engineSoundText009c65f8
engine_0045d2a8:
    PUSH offset engineSoundText009c65e4
engine_0045d2ad:
    PUSH 0x28
engine_0045d2af:
    PUSH offset engineSoundText009c65c0
engine_0045d2b4:
    PUSH offset engineSoundText009bdd44
engine_0045d2b9:
    CALL engineSoundDiagnosticFatal
engine_0045d2be:
    ADD ESP,0x14
engine_0045d2c1:
    JMP engine_0045d1ee
engine_0045d2c6:
    MOV ECX,offset engineSoundText009bc520
engine_0045d2cb:
    JMP engine_0045d1bd
engine_0045d2d0:
    MOV ECX,offset engineSoundText009c65c0
engine_0045d2d5:
    MOV EDX,0x6b
engine_0045d2da:
    CALL engineSoundDiagnosticContext
engine_0045d2df:
    PUSH offset engineSoundText009c66c0
engine_0045d2e4:
    PUSH offset engineSoundText009c6644
engine_0045d2e9:
    PUSH 0x6b
engine_0045d2eb:
    PUSH offset engineSoundText009c65c0
engine_0045d2f0:
    PUSH offset engineSoundText009bdd44
engine_0045d2f5:
    CALL engineSoundDiagnosticFatal
engine_0045d2fa:
    ADD ESP,0x14
engine_0045d2fd:
    ADD ESP,0x18
engine_0045d300:
    POP EBP
engine_0045d301:
    POP EDI
engine_0045d302:
    RET 0x10
engine_0045d305:
    MOV ECX,offset engineSoundText009c65c0
engine_0045d30a:
    MOV EDX,0x6a
engine_0045d30f:
    CALL engineSoundDiagnosticContext
engine_0045d314:
    PUSH offset engineSoundText009c6688
engine_0045d319:
    PUSH offset engineSoundText009c6644
engine_0045d31e:
    PUSH 0x6a
engine_0045d320:
    PUSH offset engineSoundText009c65c0
engine_0045d325:
    PUSH offset engineSoundText009bdd44
engine_0045d32a:
    CALL engineSoundDiagnosticFatal
engine_0045d32f:
    ADD ESP,0x14
engine_0045d332:
    JMP engine_0045d278
engine_0045d337:
    MOV ECX,offset engineSoundText009c65c0
engine_0045d33c:
    MOV EDX,0x65
engine_0045d341:
    CALL engineSoundDiagnosticContext
engine_0045d346:
    PUSH offset engineSoundText009c6658
engine_0045d34b:
    PUSH offset engineSoundText009c6644
engine_0045d350:
    PUSH 0x65
engine_0045d352:
    PUSH offset engineSoundText009c65c0
engine_0045d357:
    PUSH offset engineSoundText009bdd44
engine_0045d35c:
    CALL engineSoundDiagnosticFatal
engine_0045d361:
    ADD ESP,0x14
engine_0045d364:
    JMP engine_0045d23b
engine_0045d369:
    MOV ECX,offset engineSoundText009c65c0
engine_0045d36e:
    MOV EDX,0x1b
engine_0045d373:
    CALL engineSoundDiagnosticContext
engine_0045d378:
    MOV ECX,EDI
engine_0045d37a:
    CALL engineSoundError
engine_0045d37f:
    PUSH EAX
engine_0045d380:
    PUSH offset engineSoundText009c1cf8
engine_0045d385:
    CALL engineSoundDiagnosticFatal
engine_0045d38a:
    ADD ESP,0x8
engine_0045d38d:
    JMP engine_0045d20e
