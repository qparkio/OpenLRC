//Complete original004a9a18; recovery\native\output\garage_physical_runtime_helper_owners\function_004a9a18.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a9a18:
    SUB ESP,0x18
physicalRuntime_004a9a1b:
    MOV EDX,0x7f7fffff
physicalRuntime_004a9a20:
    MOV EAX,0xff7fffff
physicalRuntime_004a9a25:
    MOV dword ptr [ESP + 0xc],EDX
physicalRuntime_004a9a29:
    MOV dword ptr [ESP + 0x10],EDX
physicalRuntime_004a9a2d:
    MOV dword ptr [ESP + 0x14],EDX
physicalRuntime_004a9a31:
    MOV dword ptr [ECX + 0x6c],0x7f7fffff
physicalRuntime_004a9a38:
    MOV dword ptr [ECX + 0x70],0x7f7fffff
physicalRuntime_004a9a3f:
    MOV dword ptr [ECX + 0x74],0x7f7fffff
physicalRuntime_004a9a46:
    MOV dword ptr [ESP],EAX
physicalRuntime_004a9a49:
    MOV dword ptr [ESP + 0x4],EAX
physicalRuntime_004a9a4d:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_004a9a51:
    MOV EAX,ECX
physicalRuntime_004a9a53:
    MOV dword ptr [ECX + 0x78],0xff7fffff
physicalRuntime_004a9a5a:
    MOV dword ptr [ECX + 0x7c],0xff7fffff
physicalRuntime_004a9a61:
    MOV dword ptr [ECX + 0x80],0xff7fffff
physicalRuntime_004a9a6b:
    ADD ESP,0x18
physicalRuntime_004a9a6e:
    RET
