//Complete original004a8214; recovery\native\output\garage_physical_lifecycle_tables\function_004a8214.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a8214:
    PUSH EDI
physicalRuntime_004a8215:
    PUSH ESI
physicalRuntime_004a8216:
    MOV EDI,ECX
physicalRuntime_004a8218:
    MOV ESI,dword ptr [ESP + 0x10]
physicalRuntime_004a821c:
    TEST ESI,ESI
physicalRuntime_004a821e:
    JL physicalRuntime_004a8225
physicalRuntime_004a8220:
    CALL physicalRuntimeDependency006b78e4
physicalRuntime_004a8225:
    CMP dword ptr [EDI + 0x794],0x0
physicalRuntime_004a822c:
    JZ physicalRuntime_004a823b
physicalRuntime_004a822e:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_004a8232:
    CMP dword ptr [EAX + 0xe4],0x0
physicalRuntime_004a8239:
    JL physicalRuntime_004a826d
physicalRuntime_004a823b:
    MOV ECX,ESI
physicalRuntime_004a823d:
    CALL physicalRuntimeDependency006b7c8c
physicalRuntime_004a8242:
    FLD dword ptr [EAX + 0x2c]
physicalRuntime_004a8245:
    FCOMP dword ptr [physicalRuntimeConstant008fb11c]
physicalRuntime_004a824b:
    FNSTSW AX
physicalRuntime_004a824d:
    SAHF
physicalRuntime_004a824e:
    JC physicalRuntime_004a8268
physicalRuntime_004a8250:
    MOV byte ptr [EDI + 0x940],0x1
physicalRuntime_004a8257:
    MOV ECX,ESI
physicalRuntime_004a8259:
    CALL physicalRuntimeDependency006b7c8c
physicalRuntime_004a825e:
    MOVZX EAX,byte ptr [EAX + 0x30]
physicalRuntime_004a8262:
    MOV byte ptr [EDI + 0x941],AL
physicalRuntime_004a8268:
    POP ESI
physicalRuntime_004a8269:
    POP EDI
physicalRuntime_004a826a:
    RET 0xc
physicalRuntime_004a826d:
    MOV ECX,ESI
physicalRuntime_004a826f:
    CALL physicalRuntimeDependency006b7c8c
physicalRuntime_004a8274:
    MOVZX EAX,byte ptr [EAX + 0x31]
physicalRuntime_004a8278:
    MOV ECX,dword ptr [EDI + 0x794]
physicalRuntime_004a827e:
    PUSH EAX
physicalRuntime_004a827f:
    PUSH dword ptr [ESP + 0x10]
physicalRuntime_004a8283:
    CALL physicalRuntimeDependency004d027c
physicalRuntime_004a8288:
    JMP physicalRuntime_004a823b
