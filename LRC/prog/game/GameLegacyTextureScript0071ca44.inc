//Native 0071ca44 from output/garage_texture_script_cleanup_and_strings; complete source body and original ownership.
script_0071ca44:
    PUSH EDI
script_0071ca45:
    PUSH ESI
script_0071ca46:
    PUSH EBP
script_0071ca47:
    SUB ESP,0xc
script_0071ca4a:
    MOV EAX,ECX
script_0071ca4c:
    MOV ECX,dword ptr [EAX + 0x4]
script_0071ca4f:
    TEST ECX,ECX
script_0071ca51:
    JL script_0071cb03
script_0071ca57:
    MOV EDI,dword ptr [EAX]
script_0071ca59:
    MOV ESI,ECX
script_0071ca5b:
    LEA EAX,[ECX + 0x1]
script_0071ca5e:
    CMP ECX,EAX
script_0071ca60:
    JGE script_0071cab8
script_0071ca62:
    LEA EDX,[ECX + 0x1]
script_0071ca65:
    LEA EAX,[ESI + ESI*0x1]
script_0071ca68:
    ADD EAX,EAX
script_0071ca6a:
    LEA EBP,[EAX + EAX*0x1]
script_0071ca6d:
    ADD EBP,EAX
script_0071ca6f:
    MOV dword ptr [ESP + 0x8],EDX
script_0071ca73:
    MOV dword ptr [ESP],ECX
script_0071ca76:
    MOV dword ptr [ESP + 0x4],EBX
script_0071ca7a:
    MOV EBX,dword ptr [EDI + 0x8]
script_0071ca7d:
    MOV EDX,dword ptr [EBP + EBX*0x1]
script_0071ca81:
    TEST EDX,EDX
script_0071ca83:
    JZ script_0071ca91
script_0071ca85:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071ca8b:
    MOV EAX,dword ptr [ECX]
script_0071ca8d:
    PUSH EDX
script_0071ca8e:
    CALL dword ptr [EAX + 0x24]
script_0071ca91:
    MOV EAX,dword ptr [EBP + EBX*0x1 + 0x4]
script_0071ca95:
    TEST EAX,EAX
script_0071ca97:
    JZ script_0071caa5
script_0071ca99:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071ca9f:
    MOV EDX,dword ptr [ECX]
script_0071caa1:
    PUSH EAX
script_0071caa2:
    CALL dword ptr [EDX + 0x24]
script_0071caa5:
    ADD EBP,0xc
script_0071caa8:
    INC ESI
script_0071caa9:
    MOV EAX,dword ptr [ESP + 0x8]
script_0071caad:
    CMP ESI,EAX
script_0071caaf:
    JL script_0071ca7a
script_0071cab1:
    MOV ECX,dword ptr [ESP]
script_0071cab4:
    MOV EBX,dword ptr [ESP + 0x4]
script_0071cab8:
    MOV EAX,dword ptr [EDI + 0x4]
script_0071cabb:
    MOV EDX,EAX
script_0071cabd:
    SUB EDX,ECX
script_0071cabf:
    DEC EDX
script_0071cac0:
    TEST EDX,EDX
script_0071cac2:
    JLE script_0071caff
script_0071cac4:
    LEA EDX,[ECX + ECX*0x1]
script_0071cac7:
    ADD EDX,EDX
script_0071cac9:
    LEA EBP,[EDX + EDX*0x1]
script_0071cacc:
    ADD EBP,EDX
script_0071cace:
    MOV ESI,dword ptr [EDI + 0x8]
script_0071cad1:
    LEA EDX,[EBP + ESI*0x1]
script_0071cad5:
    LEA ESI,[EBP + ESI*0x1 + 0xc]
script_0071cad9:
    NEG ECX
script_0071cadb:
    ADD ECX,ECX
script_0071cadd:
    ADD ECX,ECX
script_0071cadf:
    LEA EBP,[ECX + ECX*0x1]
script_0071cae2:
    ADD EBP,ECX
script_0071cae4:
    ADD EAX,EAX
script_0071cae6:
    ADD EAX,EAX
script_0071cae8:
    LEA ECX,[EAX + EAX*0x1]
script_0071caeb:
    ADD ECX,EAX
script_0071caed:
    LEA EAX,[EBP + ECX*0x1 + -0xc]
script_0071caf1:
    PUSH EAX
script_0071caf2:
    PUSH ESI
script_0071caf3:
    PUSH EDX
script_0071caf4:
    CALL scriptCopyBytes
script_0071caf9:
    ADD ESP,0xc
script_0071cafc:
    MOV EAX,dword ptr [EDI + 0x4]
script_0071caff:
    DEC EAX
script_0071cb00:
    MOV dword ptr [EDI + 0x4],EAX
script_0071cb03:
    ADD ESP,0xc
script_0071cb06:
    POP EBP
script_0071cb07:
    POP ESI
script_0071cb08:
    POP EDI
script_0071cb09:
    RET
