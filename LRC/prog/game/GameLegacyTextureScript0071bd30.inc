//Native 0071bd30 from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071bd30:
    PUSH EBP
script_0071bd31:
    MOV EBP,ESP
script_0071bd33:
    PUSH -0x1
script_0071bd35:
    PUSH offset lrcTextureScriptHandler0071bd30
script_0071bd3a:
    MOV EAX,FS:[0x0]
script_0071bd40:
    PUSH EAX
script_0071bd41:
    MOV dword ptr FS:[0x0],ESP
script_0071bd48:
    SUB ESP,0x38
script_0071bd4b:
    MOV dword ptr [EBP + -0x10],ESP
script_0071bd4e:
    MOV dword ptr [EBP + -0x1c],EDI
script_0071bd51:
    MOV dword ptr [EBP + -0x18],ESI
script_0071bd54:
    MOV dword ptr [EBP + -0x14],EBX
script_0071bd57:
    MOV dword ptr [EBP + -0x20],ECX
script_0071bd5a:
    MOV dword ptr [ECX],offset scriptBMethods
script_0071bd60:
    MOV dword ptr [EBP + -0x4],0x0
script_0071bd67:
    MOV dword ptr [EBP + -0x4],0x1
script_0071bd6e:
    MOV dword ptr [EBP + -0x4],0x2
script_0071bd75:
    MOV dword ptr [EBP + -0x4],0x3
script_0071bd7c:
    MOV dword ptr [EBP + -0x4],0x4
script_0071bd83:
    MOV dword ptr [EBP + -0x4],0x3
script_0071bd8a:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071bd8d:
    LEA EAX,[ECX + 0x90]
script_0071bd93:
    MOV EDX,dword ptr [ECX + 0x98]
script_0071bd99:
    TEST EDX,EDX
script_0071bd9b:
    JZ script_0071bda9
script_0071bd9d:
    MOV ECX,dword ptr [EAX + 0xc]
script_0071bda0:
    MOV EAX,dword ptr [ECX]
script_0071bda2:
    PUSH EDX
script_0071bda3:
    CALL dword ptr [EAX + 0x24]
script_0071bda6:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071bda9:
    ADD ECX,0x68
script_0071bdac:
    MOV dword ptr [EBP + -0x2c],ECX
script_0071bdaf:
    MOV dword ptr [EBP + -0x4],0x5
script_0071bdb6:
    MOV dword ptr [EBP + -0x4],0x2
script_0071bdbd:
    MOV EAX,dword ptr [EBP + -0x2c]
script_0071bdc0:
    MOV EDX,dword ptr [EAX + 0x8]
script_0071bdc3:
    TEST EDX,EDX
script_0071bdc5:
    JZ script_0071bdd0
script_0071bdc7:
    MOV ECX,dword ptr [EAX + 0xc]
script_0071bdca:
    MOV EAX,dword ptr [ECX]
script_0071bdcc:
    PUSH EDX
script_0071bdcd:
    CALL dword ptr [EAX + 0x24]
script_0071bdd0:
    MOV dword ptr [EBP + -0x4],0x1
script_0071bdd7:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071bdda:
    LEA EAX,[ECX + 0x58]
script_0071bddd:
    MOV EDX,dword ptr [ECX + 0x60]
script_0071bde0:
    TEST EDX,EDX
script_0071bde2:
    JZ script_0071bdf0
script_0071bde4:
    MOV ECX,dword ptr [EAX + 0xc]
script_0071bde7:
    MOV EAX,dword ptr [ECX]
script_0071bde9:
    PUSH EDX
script_0071bdea:
    CALL dword ptr [EAX + 0x24]
script_0071bded:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071bdf0:
    MOV dword ptr [EBP + -0x4],0x0
script_0071bdf7:
    LEA EAX,[ECX + 0x48]
script_0071bdfa:
    MOV EDX,dword ptr [ECX + 0x50]
script_0071bdfd:
    TEST EDX,EDX
script_0071bdff:
    JZ script_0071be0d
script_0071be01:
    MOV ECX,dword ptr [EAX + 0xc]
script_0071be04:
    MOV EAX,dword ptr [ECX]
script_0071be06:
    PUSH EDX
script_0071be07:
    CALL dword ptr [EAX + 0x24]
script_0071be0a:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071be0d:
    MOV dword ptr [EBP + -0x3c],ECX
script_0071be10:
    MOV dword ptr [ECX],offset scriptBaseMethods
script_0071be16:
    MOV dword ptr [EBP + -0x4],0x6
script_0071be1d:
    MOV dword ptr [EBP + -0x4],0x7
script_0071be24:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071be27:
    ADD EAX,0x24
script_0071be2a:
    MOV dword ptr [EBP + -0x24],EAX
script_0071be2d:
    MOV dword ptr [EBP + -0x4],0x8
script_0071be34:
    MOV EAX,dword ptr [EBP + -0x24]
script_0071be37:
    MOV dword ptr [EBP + -0x44],EAX
script_0071be3a:
    MOV dword ptr [EBP + -0x4],0x9
script_0071be41:
    MOV dword ptr [EBP + -0x4],0x6
script_0071be48:
    MOV EAX,dword ptr [EBP + -0x24]
script_0071be4b:
    MOV EDX,dword ptr [EAX + 0x8]
script_0071be4e:
    TEST EDX,EDX
script_0071be50:
    JZ script_0071be5b
script_0071be52:
    MOV ECX,dword ptr [EAX + 0xc]
script_0071be55:
    MOV EAX,dword ptr [ECX]
script_0071be57:
    PUSH EDX
script_0071be58:
    CALL dword ptr [EAX + 0x24]
script_0071be5b:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071be5e:
    ADD EAX,0x10
script_0071be61:
    MOV dword ptr [EBP + -0x34],EAX
script_0071be64:
    MOV dword ptr [EBP + -0x4],0xa
script_0071be6b:
    MOV dword ptr [EBP + -0x4],0xffffffff
script_0071be72:
    MOV EAX,dword ptr [EBP + -0x34]
script_0071be75:
    MOV EDX,dword ptr [EAX + 0x8]
script_0071be78:
    TEST EDX,EDX
script_0071be7a:
    JZ script_0071be85
script_0071be7c:
    MOV ECX,dword ptr [EAX + 0xc]
script_0071be7f:
    MOV EAX,dword ptr [ECX]
script_0071be81:
    PUSH EDX
script_0071be82:
    CALL dword ptr [EAX + 0x24]
script_0071be85:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071be88:
    MOV dword ptr FS:[0x0],ECX
script_0071be8f:
    MOV ESP,EBP
script_0071be91:
    POP EBP
script_0071be92:
    RET
