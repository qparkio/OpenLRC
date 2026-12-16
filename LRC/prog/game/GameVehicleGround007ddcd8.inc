// Complete native007ddcd8 from output/garage_physics_trace_dependencies.
// Local compiled source; no original executable addresses or callbacks.
    native_007ddcd8:
        PUSH EDI
    native_007ddcd9:
        PUSH ESI
    native_007ddcda:
        PUSH EBP
    native_007ddcdb:
        PUSH EBX
    native_007ddcdc:
        MOV EBX,ECX
    native_007ddcde:
        MOV ECX,dword ptr [ESP + 0x14]
    native_007ddce2:
        MOV EDX,dword ptr [ESP + 0x18]
    native_007ddce6:
        MOV EAX,dword ptr [ESP + 0x20]
    native_007ddcea:
        SAR EAX,0x1
    native_007ddcec:
        CMP EAX,0x1
    native_007ddcef:
        JZ native_007ddd49
    native_007ddcf1:
        TEST EAX,ECX
    native_007ddcf3:
        JZ native_007ddcfc
    native_007ddcf5:
        MOV EBP,0x1
    native_007ddcfa:
        JMP native_007ddcfe
    native_007ddcfc:
        XOR EBP,EBP
    native_007ddcfe:
        TEST EDX,EAX
    native_007ddd00:
        JZ native_007ddd09
    native_007ddd02:
        MOV ESI,0x1
    native_007ddd07:
        JMP native_007ddd0b
    native_007ddd09:
        XOR ESI,ESI
    native_007ddd0b:
        MOV EDI,dword ptr [ESP + 0x1c]
    native_007ddd0f:
        TEST EDI,EAX
    native_007ddd11:
        JZ native_007ddd1a
    native_007ddd13:
        MOV EDI,0x1
    native_007ddd18:
        JMP native_007ddd1c
    native_007ddd1a:
        XOR EDI,EDI
    native_007ddd1c:
        ADD EBP,EBP
    native_007ddd1e:
        ADD EBP,EBP
    native_007ddd20:
        ADD EBX,EBP
    native_007ddd22:
        ADD ESI,ESI
    native_007ddd24:
        ADD ESI,ESI
    native_007ddd26:
        ADD ESI,ESI
    native_007ddd28:
        ADD EBX,ESI
    native_007ddd2a:
        ADD EDI,EDI
    native_007ddd2c:
        MOV EBX,dword ptr [EBX + EDI*0x8]
    native_007ddd2f:
        TEST EBX,EBX
    native_007ddd31:
        JNZ native_007ddcea
    native_007ddd33:
        XOR EDX,EDX
    native_007ddd35:
        TEST EAX,EAX
    native_007ddd37:
        JZ native_007ddd40
    native_007ddd39:
        INC EDX
    native_007ddd3a:
        SAR EAX,0x1
    native_007ddd3c:
        TEST EAX,EAX
    native_007ddd3e:
        JNZ native_007ddd39
    native_007ddd40:
        MOV EAX,EDX
    native_007ddd42:
        POP EBX
    native_007ddd43:
        POP EBP
    native_007ddd44:
        POP ESI
    native_007ddd45:
        POP EDI
    native_007ddd46:
        RET 0x10
    native_007ddd49:
        AND ECX,0x1
    native_007ddd4c:
        ADD ECX,ECX
    native_007ddd4e:
        ADD ECX,ECX
    native_007ddd50:
        ADD EBX,ECX
    native_007ddd52:
        AND EDX,0x1
    native_007ddd55:
        ADD EDX,EDX
    native_007ddd57:
        ADD EDX,EDX
    native_007ddd59:
        ADD EDX,EDX
    native_007ddd5b:
        ADD EBX,EDX
    native_007ddd5d:
        MOV EAX,dword ptr [ESP + 0x1c]
    native_007ddd61:
        AND EAX,0x1
    native_007ddd64:
        ADD EAX,EAX
    native_007ddd66:
        ADD EAX,EAX
    native_007ddd68:
        ADD EAX,EAX
    native_007ddd6a:
        ADD EAX,EAX
    native_007ddd6c:
        LEA EAX,[EBX + EAX*0x1]
    native_007ddd6f:
        POP EBX
    native_007ddd70:
        POP EBP
    native_007ddd71:
        POP ESI
    native_007ddd72:
        POP EDI
    native_007ddd73:
        RET 0x10
