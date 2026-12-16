//Complete original00482a68; recovery\native\output\contact_dispatch_and_score_owner\function_00482a68.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00482a68:
    PUSH EDI
physicalRuntime_00482a69:
    PUSH ESI
physicalRuntime_00482a6a:
    PUSH EBP
physicalRuntime_00482a6b:
    MOV EBP,ECX
physicalRuntime_00482a6d:
    MOV ECX,dword ptr [EBP + 0x4]
physicalRuntime_00482a70:
    LEA EDX,[ECX + 0x1]
physicalRuntime_00482a73:
    MOV EAX,dword ptr [EBP]
physicalRuntime_00482a76:
    CMP EDX,EAX
physicalRuntime_00482a78:
    JG physicalRuntime_00482a94
physicalRuntime_00482a7a:
    ADD ECX,ECX
physicalRuntime_00482a7c:
    ADD ECX,ECX
physicalRuntime_00482a7e:
    ADD ECX,dword ptr [EBP + 0x8]
physicalRuntime_00482a81:
    MOV EAX,dword ptr [ESP + 0x10]
physicalRuntime_00482a85:
    MOV dword ptr [ECX],EAX
physicalRuntime_00482a87:
    MOV EDX,dword ptr [EBP + 0x4]
physicalRuntime_00482a8a:
    INC EDX
physicalRuntime_00482a8b:
    MOV dword ptr [EBP + 0x4],EDX
physicalRuntime_00482a8e:
    POP EBP
physicalRuntime_00482a8f:
    POP ESI
physicalRuntime_00482a90:
    POP EDI
physicalRuntime_00482a91:
    RET 0x4
physicalRuntime_00482a94:
    JLE physicalRuntime_00482ab0
physicalRuntime_00482a96:
    ADD ECX,0x8
physicalRuntime_00482a99:
    MOV EAX,0x80000001
physicalRuntime_00482a9e:
    IMUL ECX
physicalRuntime_00482aa0:
    ADD EDX,ECX
physicalRuntime_00482aa2:
    SAR EDX,0x2
physicalRuntime_00482aa5:
    SAR ECX,0x1f
physicalRuntime_00482aa8:
    SUB EDX,ECX
physicalRuntime_00482aaa:
    ADD EDX,EDX
physicalRuntime_00482aac:
    ADD EDX,EDX
physicalRuntime_00482aae:
    ADD EDX,EDX
physicalRuntime_00482ab0:
    MOV EDI,dword ptr [EBP + 0xc]
physicalRuntime_00482ab3:
    ADD EDX,EDX
physicalRuntime_00482ab5:
    ADD EDX,EDX
physicalRuntime_00482ab7:
    MOV EAX,dword ptr [EDI]
physicalRuntime_00482ab9:
    MOV ECX,EDI
physicalRuntime_00482abb:
    PUSH EDX
physicalRuntime_00482abc:
    PUSH dword ptr [EBP + 0x8]
physicalRuntime_00482abf:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_00482ac2:
    MOV ESI,EAX
physicalRuntime_00482ac4:
    MOV EDX,dword ptr [EDI]
physicalRuntime_00482ac6:
    MOV ECX,EDI
physicalRuntime_00482ac8:
    PUSH ESI
physicalRuntime_00482ac9:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_00482acc:
    TEST ESI,ESI
physicalRuntime_00482ace:
    JZ physicalRuntime_00482af5
physicalRuntime_00482ad0:
    SHR EAX,0x2
physicalRuntime_00482ad3:
    MOV EDX,dword ptr [EBP + 0x4]
physicalRuntime_00482ad6:
    MOV dword ptr [EBP],EAX
physicalRuntime_00482ad9:
    MOV dword ptr [EBP + 0x8],ESI
physicalRuntime_00482adc:
    ADD EDX,EDX
physicalRuntime_00482ade:
    ADD EDX,EDX
physicalRuntime_00482ae0:
    ADD EDX,ESI
physicalRuntime_00482ae2:
    MOV EAX,dword ptr [ESP + 0x10]
physicalRuntime_00482ae6:
    MOV dword ptr [EDX],EAX
physicalRuntime_00482ae8:
    MOV EDX,dword ptr [EBP + 0x4]
physicalRuntime_00482aeb:
    INC EDX
physicalRuntime_00482aec:
    MOV dword ptr [EBP + 0x4],EDX
physicalRuntime_00482aef:
    POP EBP
physicalRuntime_00482af0:
    POP ESI
physicalRuntime_00482af1:
    POP EDI
physicalRuntime_00482af2:
    RET 0x4
physicalRuntime_00482af5:
    LEA ECX,[EBP + 0x8]
physicalRuntime_00482af8:
    LEA ESI,[EBP + 0x4]
physicalRuntime_00482afb:
    LEA EAX,[ESP + 0x10]
physicalRuntime_00482aff:
    PUSH 0x8
physicalRuntime_00482b01:
    MOV EDX,EBP
physicalRuntime_00482b03:
    PUSH EAX
physicalRuntime_00482b04:
    PUSH 0x4
physicalRuntime_00482b06:
    PUSH 0x1
physicalRuntime_00482b08:
    PUSH dword ptr [EBP + 0x4]
physicalRuntime_00482b0b:
    PUSH dword ptr [EBP + 0xc]
physicalRuntime_00482b0e:
    PUSH ESI
physicalRuntime_00482b0f:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_00482b14:
    POP EBP
physicalRuntime_00482b15:
    POP ESI
physicalRuntime_00482b16:
    POP EDI
physicalRuntime_00482b17:
    RET 0x4
