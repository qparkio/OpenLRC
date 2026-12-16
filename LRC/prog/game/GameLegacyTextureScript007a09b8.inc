//Native 007a09b8 from output/garage_bparser_input_and_hud_speed; complete source body and original ownership.
script_007a09b8:
    MOV EDX,dword ptr [ECX + 0x4]
script_007a09bb:
    TEST EDX,EDX
script_007a09bd:
    JLE script_007a09e1
script_007a09bf:
    DEC EDX
script_007a09c0:
    TEST EDX,EDX
script_007a09c2:
    JLE script_007a09e0
script_007a09c4:
    MOV EAX,dword ptr [ECX + 0x8]
script_007a09c7:
    MOVZX EAX,byte ptr [EDX + EAX*0x1 + -0x1]
script_007a09cc:
    CMP EAX,0x5c
script_007a09cf:
    JZ script_007a09e0
script_007a09d1:
    CMP EAX,0x2f
script_007a09d4:
    JZ script_007a09e0
script_007a09d6:
    PUSH offset scriptText009c3dc0
script_007a09db:
    CALL scriptNative00795a68
script_007a09e0:
    RET
script_007a09e1:
    XOR EDX,EDX
script_007a09e3:
    JMP script_007a09c0
