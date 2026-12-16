//Native 0071cb0c from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071cb0c:
    PUSH EBP
script_0071cb0d:
    MOV EBP,ESP
script_0071cb0f:
    PUSH -0x1
script_0071cb11:
    PUSH offset lrcTextureScriptHandler0071cb0c
script_0071cb16:
    MOV EAX,FS:[0x0]
script_0071cb1c:
    PUSH EAX
script_0071cb1d:
    MOV dword ptr FS:[0x0],ESP
script_0071cb24:
    SUB ESP,0x2c
script_0071cb27:
    MOV dword ptr [EBP + -0x10],ESP
script_0071cb2a:
    MOV dword ptr [EBP + -0x2c],EDI
script_0071cb2d:
    MOV dword ptr [EBP + -0x28],ESI
script_0071cb30:
    MOV dword ptr [EBP + -0x24],EBX
script_0071cb33:
    LEA EAX,[ECX + 0x8]
script_0071cb36:
    MOV dword ptr [EBP + -0x20],ECX
script_0071cb39:
    MOV dword ptr [EBP + -0x14],EAX
script_0071cb3c:
    MOV dword ptr [EBP + -0x38],EAX
script_0071cb3f:
    MOV dword ptr [EBP + -0x34],0xffffffff
script_0071cb46:
    MOV dword ptr [EBP + -0x30],0x1
script_0071cb4d:
    MOV dword ptr [EBP + -0x4],0x0
script_0071cb54:
    MOV EDX,dword ptr [ECX]
script_0071cb56:
    MOV EAX,dword ptr [EBP + 0x8]
script_0071cb59:
    PUSH EAX
script_0071cb5a:
    CALL dword ptr [EDX + 0x18]
script_0071cb5d:
    MOV EDI,EAX
script_0071cb5f:
    TEST EDI,EDI
script_0071cb61:
    JL script_0071d1cb
script_0071cb67:
    LEA EDX,[EDI + EDI*0x1]
script_0071cb6a:
    ADD EDX,EDX
script_0071cb6c:
    LEA EBX,[EDX + EDX*0x1]
script_0071cb6f:
    ADD EBX,EDX
script_0071cb71:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071cb74:
    MOV ESI,dword ptr [ECX + 0x10]
script_0071cb77:
    CMP dword ptr [EBX + ESI*0x1 + 0x4],0x0
script_0071cb7c:
    JZ script_0071cc6c
script_0071cb82:
    MOV EDX,dword ptr [ECX]
script_0071cb84:
    PUSH EDI
script_0071cb85:
    CALL dword ptr [EDX + 0x20]
script_0071cb88:
    MOV dword ptr [EBP + -0x14],EAX
script_0071cb8b:
    MOV dword ptr [EBP + -0x30],0x0
script_0071cb92:
    MOV EAX,dword ptr [EBP + -0x34]
script_0071cb95:
    TEST EAX,EAX
script_0071cb97:
    MOV dword ptr [EBP + -0x18],EAX
script_0071cb9a:
    JL script_0071cbf4
script_0071cb9c:
    MOV EDI,dword ptr [EBP + -0x38]
script_0071cb9f:
    MOV dword ptr [EBP + -0x20],EDI
script_0071cba2:
    MOV EDI,EAX
script_0071cba4:
    LEA EAX,[EDI + 0x1]
script_0071cba7:
    CMP EDI,EAX
script_0071cba9:
    JGE script_0071cc10
script_0071cbab:
    MOV EAX,EDI
script_0071cbad:
    LEA EDX,[EAX + 0x1]
script_0071cbb0:
    MOV dword ptr [EBP + -0x1c],EDX
script_0071cbb3:
    LEA EAX,[EDI + EDI*0x1]
script_0071cbb6:
    ADD EAX,EAX
script_0071cbb8:
    LEA ESI,[EAX + EAX*0x1]
script_0071cbbb:
    ADD ESI,EAX
script_0071cbbd:
    MOV EDX,dword ptr [EBP + -0x20]
script_0071cbc0:
    MOV EBX,dword ptr [EDX + 0x8]
script_0071cbc3:
    MOV EDX,dword ptr [ESI + EBX*0x1]
script_0071cbc6:
    TEST EDX,EDX
script_0071cbc8:
    JZ script_0071cbd6
script_0071cbca:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071cbd0:
    MOV EAX,dword ptr [ECX]
script_0071cbd2:
    PUSH EDX
script_0071cbd3:
    CALL dword ptr [EAX + 0x24]
script_0071cbd6:
    MOV EAX,dword ptr [ESI + EBX*0x1 + 0x4]
script_0071cbda:
    TEST EAX,EAX
script_0071cbdc:
    JZ script_0071cbea
script_0071cbde:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071cbe4:
    MOV EDX,dword ptr [ECX]
script_0071cbe6:
    PUSH EAX
script_0071cbe7:
    CALL dword ptr [EDX + 0x24]
script_0071cbea:
    INC EDI
script_0071cbeb:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071cbee:
    CMP EDI,EAX
script_0071cbf0:
    JL script_0071cbb3
script_0071cbf2:
    JMP script_0071cc10
script_0071cbf4:
    MOV EAX,dword ptr [EBP + -0x14]
script_0071cbf7:
    MOV EDI,dword ptr [EBP + -0x2c]
script_0071cbfa:
    MOV ESI,dword ptr [EBP + -0x28]
script_0071cbfd:
    MOV EBX,dword ptr [EBP + -0x24]
script_0071cc00:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071cc03:
    MOV dword ptr FS:[0x0],ECX
script_0071cc0a:
    MOV ESP,EBP
script_0071cc0c:
    POP EBP
script_0071cc0d:
    RET 0x4
script_0071cc10:
    MOV ESI,dword ptr [EBP + -0x20]
script_0071cc13:
    MOV ESI,dword ptr [ESI + 0x4]
script_0071cc16:
    MOV EAX,ESI
script_0071cc18:
    SUB EAX,dword ptr [EBP + -0x18]
script_0071cc1b:
    DEC EAX
script_0071cc1c:
    TEST EAX,EAX
script_0071cc1e:
    JLE script_0071cc63
script_0071cc20:
    MOV EBX,dword ptr [EBP + -0x18]
script_0071cc23:
    LEA EDI,[EBX + EBX*0x1]
script_0071cc26:
    ADD EDI,EDI
script_0071cc28:
    LEA ECX,[EDI + EDI*0x1]
script_0071cc2b:
    ADD ECX,EDI
script_0071cc2d:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071cc30:
    MOV EAX,dword ptr [EAX + 0x8]
script_0071cc33:
    LEA EDX,[ECX + EAX*0x1]
script_0071cc36:
    LEA EAX,[ECX + EAX*0x1 + 0xc]
script_0071cc3a:
    NEG EBX
script_0071cc3c:
    ADD EBX,EBX
script_0071cc3e:
    ADD EBX,EBX
script_0071cc40:
    LEA ECX,[EBX + EBX*0x1]
script_0071cc43:
    ADD ECX,EBX
script_0071cc45:
    ADD ESI,ESI
script_0071cc47:
    ADD ESI,ESI
script_0071cc49:
    LEA EBX,[ESI + ESI*0x1]
script_0071cc4c:
    ADD EBX,ESI
script_0071cc4e:
    LEA ESI,[ECX + EBX*0x1 + -0xc]
script_0071cc52:
    PUSH ESI
script_0071cc53:
    PUSH EAX
script_0071cc54:
    PUSH EDX
script_0071cc55:
    CALL scriptCopyBytes
script_0071cc5a:
    ADD ESP,0xc
script_0071cc5d:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071cc60:
    MOV ESI,dword ptr [EAX + 0x4]
script_0071cc63:
    DEC ESI
script_0071cc64:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071cc67:
    MOV dword ptr [EAX + 0x4],ESI
script_0071cc6a:
    JMP script_0071cbf4
script_0071cc6c:
    MOV ECX,dword ptr [EBP + 0x8]
script_0071cc6f:
    MOV EDX,0x1
script_0071cc74:
    CALL scriptFileOpen
script_0071cc79:
    MOV EBX,EAX
script_0071cc7b:
    TEST EBX,EBX
script_0071cc7d:
    JZ script_0071d0df
script_0071cc83:
    MOV ECX,EBX
script_0071cc85:
    CALL scriptFileSize
script_0071cc8a:
    MOV ESI,EAX
script_0071cc8c:
    CMP ESI,-0x1
script_0071cc8f:
    JNZ script_0071cd1c
script_0071cc95:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071cc98:
    MOV ESI,dword ptr [ECX]
script_0071cc9a:
    MOV EDX,dword ptr [EBP + 0x8]
script_0071cc9d:
    PUSH EDX
script_0071cc9e:
    CALL dword ptr [ESI + 0x30]
script_0071cca1:
    MOV ECX,EBX
script_0071cca3:
    CALL scriptFileClose
script_0071cca8:
    MOV dword ptr [EBP + -0x30],0x0
script_0071ccaf:
    MOV EAX,dword ptr [EBP + -0x34]
script_0071ccb2:
    TEST EAX,EAX
script_0071ccb4:
    MOV dword ptr [EBP + -0x18],EAX
script_0071ccb7:
    JL script_0071d154
script_0071ccbd:
    MOV EDI,dword ptr [EBP + -0x38]
script_0071ccc0:
    MOV dword ptr [EBP + -0x1c],EDI
script_0071ccc3:
    MOV EDI,EAX
script_0071ccc5:
    LEA EAX,[EDI + 0x1]
script_0071ccc8:
    CMP EDI,EAX
script_0071ccca:
    JGE script_0071cf4e
script_0071ccd0:
    MOV EAX,EDI
script_0071ccd2:
    LEA EDX,[EAX + 0x1]
script_0071ccd5:
    MOV dword ptr [EBP + -0x14],EDX
script_0071ccd8:
    LEA EAX,[EDI + EDI*0x1]
script_0071ccdb:
    ADD EAX,EAX
script_0071ccdd:
    LEA ESI,[EAX + EAX*0x1]
script_0071cce0:
    ADD ESI,EAX
script_0071cce2:
    MOV EDX,dword ptr [EBP + -0x1c]
script_0071cce5:
    MOV EBX,dword ptr [EDX + 0x8]
script_0071cce8:
    MOV EDX,dword ptr [ESI + EBX*0x1]
script_0071cceb:
    TEST EDX,EDX
script_0071cced:
    JZ script_0071ccfb
script_0071ccef:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071ccf5:
    MOV EAX,dword ptr [ECX]
script_0071ccf7:
    PUSH EDX
script_0071ccf8:
    CALL dword ptr [EAX + 0x24]
script_0071ccfb:
    MOV EAX,dword ptr [ESI + EBX*0x1 + 0x4]
script_0071ccff:
    TEST EAX,EAX
script_0071cd01:
    JZ script_0071cd0f
script_0071cd03:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071cd09:
    MOV EDX,dword ptr [ECX]
script_0071cd0b:
    PUSH EAX
script_0071cd0c:
    CALL dword ptr [EDX + 0x24]
script_0071cd0f:
    INC EDI
script_0071cd10:
    MOV EAX,dword ptr [EBP + -0x14]
script_0071cd13:
    CMP EDI,EAX
script_0071cd15:
    JL script_0071ccd8
script_0071cd17:
    JMP script_0071cf4e
script_0071cd1c:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071cd22:
    MOV EDX,dword ptr [ECX]
script_0071cd24:
    PUSH ESI
script_0071cd25:
    CALL dword ptr [EDX + 0x10]
script_0071cd28:
    MOV dword ptr [EBP + -0x14],EAX
script_0071cd2b:
    MOV dword ptr [EBP + -0x1c],EDI
script_0071cd2e:
    LEA EDI,[EDI + EDI*0x1]
script_0071cd31:
    ADD EDI,EDI
script_0071cd33:
    LEA EDX,[EDI + EDI*0x1]
script_0071cd36:
    ADD EDX,EDI
script_0071cd38:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071cd3b:
    MOV dword ptr [EBP + -0x18],EDX
script_0071cd3e:
    MOV EAX,dword ptr [ECX + 0x10]
script_0071cd41:
    MOV EDI,dword ptr [EBP + -0x14]
script_0071cd44:
    MOV dword ptr [EDX + EAX*0x1 + 0x4],EDI
script_0071cd48:
    MOV EAX,dword ptr [ECX + 0x10]
script_0071cd4b:
    CMP dword ptr [EDX + EAX*0x1 + 0x4],0x0
script_0071cd50:
    MOV EDI,dword ptr [EBP + -0x1c]
script_0071cd53:
    JZ script_0071d00c
script_0071cd59:
    MOV ECX,EBX
script_0071cd5b:
    MOV dword ptr [EDX + EAX*0x1 + 0x8],ESI
script_0071cd5f:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071cd62:
    MOV EAX,dword ptr [EAX + 0x10]
script_0071cd65:
    PUSH ESI
script_0071cd66:
    MOV EDX,dword ptr [EDX + EAX*0x1 + 0x4]
script_0071cd6a:
    CALL scriptFileRead
script_0071cd6f:
    CMP EAX,ESI
script_0071cd71:
    JZ script_0071cdfe
script_0071cd77:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071cd7a:
    MOV ESI,dword ptr [ECX]
script_0071cd7c:
    MOV EDX,dword ptr [EBP + 0x8]
script_0071cd7f:
    PUSH EDX
script_0071cd80:
    CALL dword ptr [ESI + 0x30]
script_0071cd83:
    MOV ECX,EBX
script_0071cd85:
    CALL scriptFileClose
script_0071cd8a:
    MOV dword ptr [EBP + -0x30],0x0
script_0071cd91:
    MOV EAX,dword ptr [EBP + -0x34]
script_0071cd94:
    TEST EAX,EAX
script_0071cd96:
    MOV dword ptr [EBP + -0x18],EAX
script_0071cd99:
    JL script_0071d154
script_0071cd9f:
    MOV EDI,dword ptr [EBP + -0x38]
script_0071cda2:
    MOV dword ptr [EBP + -0x20],EDI
script_0071cda5:
    MOV EDI,EAX
script_0071cda7:
    LEA EAX,[EDI + 0x1]
script_0071cdaa:
    CMP EDI,EAX
script_0071cdac:
    JGE script_0071cfad
script_0071cdb2:
    MOV EAX,EDI
script_0071cdb4:
    LEA EDX,[EAX + 0x1]
script_0071cdb7:
    MOV dword ptr [EBP + -0x1c],EDX
script_0071cdba:
    LEA EAX,[EDI + EDI*0x1]
script_0071cdbd:
    ADD EAX,EAX
script_0071cdbf:
    LEA ESI,[EAX + EAX*0x1]
script_0071cdc2:
    ADD ESI,EAX
script_0071cdc4:
    MOV EDX,dword ptr [EBP + -0x20]
script_0071cdc7:
    MOV EBX,dword ptr [EDX + 0x8]
script_0071cdca:
    MOV EDX,dword ptr [ESI + EBX*0x1]
script_0071cdcd:
    TEST EDX,EDX
script_0071cdcf:
    JZ script_0071cddd
script_0071cdd1:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071cdd7:
    MOV EAX,dword ptr [ECX]
script_0071cdd9:
    PUSH EDX
script_0071cdda:
    CALL dword ptr [EAX + 0x24]
script_0071cddd:
    MOV EAX,dword ptr [ESI + EBX*0x1 + 0x4]
script_0071cde1:
    TEST EAX,EAX
script_0071cde3:
    JZ script_0071cdf1
script_0071cde5:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071cdeb:
    MOV EDX,dword ptr [ECX]
script_0071cded:
    PUSH EAX
script_0071cdee:
    CALL dword ptr [EDX + 0x24]
script_0071cdf1:
    INC EDI
script_0071cdf2:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071cdf5:
    CMP EDI,EAX
script_0071cdf7:
    JL script_0071cdba
script_0071cdf9:
    JMP script_0071cfad
script_0071cdfe:
    MOV ECX,EBX
script_0071ce00:
    CALL scriptFileClose
script_0071ce05:
    MOV EDX,dword ptr [EBP + -0x20]
script_0071ce08:
    MOV EBX,dword ptr [EDX + 0x10]
script_0071ce0b:
    MOV ECX,dword ptr [EBP + -0x18]
script_0071ce0e:
    MOV ECX,dword ptr [ECX + EBX*0x1 + 0x4]
script_0071ce12:
    TEST ESI,ESI
script_0071ce14:
    JZ script_0071ce29
script_0071ce16:
    MOVZX EDX,byte ptr [ECX]
script_0071ce19:
    TEST EDX,EDX
script_0071ce1b:
    JZ script_0071ce22
script_0071ce1d:
    CMP EDX,0x1a
script_0071ce20:
    JNZ script_0071ce25
script_0071ce22:
    MOV byte ptr [ECX],0x20
script_0071ce25:
    INC ECX
script_0071ce26:
    DEC ESI
script_0071ce27:
    JNZ script_0071ce16
script_0071ce29:
    MOV dword ptr [EBP + -0x34],0xffffffff
script_0071ce30:
    MOV ECX,dword ptr [EBP + 0x8]
script_0071ce33:
    PUSH ECX
    MOV ECX,dword ptr [scriptGlobal009b6a34]
    MOV EDX,dword ptr [ECX]
    POP ECX
script_0071ce39:
    CALL scriptNative007a7e74
script_0071ce3e:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071ce41:
    MOV EDX,dword ptr [ECX + 0x10]
script_0071ce44:
    MOV EBX,dword ptr [EBP + -0x18]
script_0071ce47:
    MOV dword ptr [EBX + EDX*0x1],EAX
script_0071ce4a:
    MOV ESI,dword ptr [ECX + 0x10]
script_0071ce4d:
    CMP dword ptr [EBX + ESI*0x1],0x0
script_0071ce51:
    JZ script_0071cf44
script_0071ce57:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071ce5a:
    MOV EDX,dword ptr [ECX]
script_0071ce5c:
    PUSH EDI
script_0071ce5d:
    CALL dword ptr [EDX + 0x20]
script_0071ce60:
    MOV dword ptr [EBP + -0x20],EAX
script_0071ce63:
    MOV dword ptr [EBP + -0x4],0xffffffff
script_0071ce6a:
    MOV EAX,dword ptr [EBP + -0x34]
script_0071ce6d:
    TEST EAX,EAX
script_0071ce6f:
    MOV dword ptr [EBP + -0x18],EAX
script_0071ce72:
    JL script_0071cecc
script_0071ce74:
    MOV EDI,dword ptr [EBP + -0x38]
script_0071ce77:
    MOV dword ptr [EBP + -0x14],EDI
script_0071ce7a:
    MOV EDI,EAX
script_0071ce7c:
    LEA EAX,[EDI + 0x1]
script_0071ce7f:
    CMP EDI,EAX
script_0071ce81:
    JGE script_0071cee8
script_0071ce83:
    MOV EAX,EDI
script_0071ce85:
    LEA EDX,[EAX + 0x1]
script_0071ce88:
    MOV dword ptr [EBP + -0x1c],EDX
script_0071ce8b:
    LEA EAX,[EDI + EDI*0x1]
script_0071ce8e:
    ADD EAX,EAX
script_0071ce90:
    LEA ESI,[EAX + EAX*0x1]
script_0071ce93:
    ADD ESI,EAX
script_0071ce95:
    MOV EDX,dword ptr [EBP + -0x14]
script_0071ce98:
    MOV EBX,dword ptr [EDX + 0x8]
script_0071ce9b:
    MOV EDX,dword ptr [ESI + EBX*0x1]
script_0071ce9e:
    TEST EDX,EDX
script_0071cea0:
    JZ script_0071ceae
script_0071cea2:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071cea8:
    MOV EAX,dword ptr [ECX]
script_0071ceaa:
    PUSH EDX
script_0071ceab:
    CALL dword ptr [EAX + 0x24]
script_0071ceae:
    MOV EAX,dword ptr [ESI + EBX*0x1 + 0x4]
script_0071ceb2:
    TEST EAX,EAX
script_0071ceb4:
    JZ script_0071cec2
script_0071ceb6:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071cebc:
    MOV EDX,dword ptr [ECX]
script_0071cebe:
    PUSH EAX
script_0071cebf:
    CALL dword ptr [EDX + 0x24]
script_0071cec2:
    INC EDI
script_0071cec3:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071cec6:
    CMP EDI,EAX
script_0071cec8:
    JL script_0071ce8b
script_0071ceca:
    JMP script_0071cee8
script_0071cecc:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071cecf:
    MOV EDI,dword ptr [EBP + -0x2c]
script_0071ced2:
    MOV ESI,dword ptr [EBP + -0x28]
script_0071ced5:
    MOV EBX,dword ptr [EBP + -0x24]
script_0071ced8:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071cedb:
    MOV dword ptr FS:[0x0],ECX
script_0071cee2:
    MOV ESP,EBP
script_0071cee4:
    POP EBP
script_0071cee5:
    RET 0x4
script_0071cee8:
    MOV ESI,dword ptr [EBP + -0x14]
script_0071ceeb:
    MOV ESI,dword ptr [ESI + 0x4]
script_0071ceee:
    MOV EAX,ESI
script_0071cef0:
    SUB EAX,dword ptr [EBP + -0x18]
script_0071cef3:
    DEC EAX
script_0071cef4:
    TEST EAX,EAX
script_0071cef6:
    JLE script_0071cf3b
script_0071cef8:
    MOV EBX,dword ptr [EBP + -0x18]
script_0071cefb:
    LEA EDI,[EBX + EBX*0x1]
script_0071cefe:
    ADD EDI,EDI
script_0071cf00:
    LEA ECX,[EDI + EDI*0x1]
script_0071cf03:
    ADD ECX,EDI
script_0071cf05:
    MOV EAX,dword ptr [EBP + -0x14]
script_0071cf08:
    MOV EAX,dword ptr [EAX + 0x8]
script_0071cf0b:
    LEA EDX,[ECX + EAX*0x1]
script_0071cf0e:
    LEA EAX,[ECX + EAX*0x1 + 0xc]
script_0071cf12:
    NEG EBX
script_0071cf14:
    ADD EBX,EBX
script_0071cf16:
    ADD EBX,EBX
script_0071cf18:
    LEA ECX,[EBX + EBX*0x1]
script_0071cf1b:
    ADD ECX,EBX
script_0071cf1d:
    ADD ESI,ESI
script_0071cf1f:
    ADD ESI,ESI
script_0071cf21:
    LEA EBX,[ESI + ESI*0x1]
script_0071cf24:
    ADD EBX,ESI
script_0071cf26:
    LEA ESI,[ECX + EBX*0x1 + -0xc]
script_0071cf2a:
    PUSH ESI
script_0071cf2b:
    PUSH EAX
script_0071cf2c:
    PUSH EDX
script_0071cf2d:
    CALL scriptCopyBytes
script_0071cf32:
    ADD ESP,0xc
script_0071cf35:
    MOV EAX,dword ptr [EBP + -0x14]
script_0071cf38:
    MOV ESI,dword ptr [EAX + 0x4]
script_0071cf3b:
    DEC ESI
script_0071cf3c:
    MOV EAX,dword ptr [EBP + -0x14]
script_0071cf3f:
    MOV dword ptr [EAX + 0x4],ESI
script_0071cf42:
    JMP script_0071cecc
script_0071cf44:
    MOV EDX,dword ptr [ECX]
script_0071cf46:
    CALL dword ptr [EDX + 0x28]
script_0071cf49:
    JMP script_0071ce57
script_0071cf4e:
    MOV ESI,dword ptr [EBP + -0x1c]
script_0071cf51:
    MOV ESI,dword ptr [ESI + 0x4]
script_0071cf54:
    MOV EAX,ESI
script_0071cf56:
    SUB EAX,dword ptr [EBP + -0x18]
script_0071cf59:
    DEC EAX
script_0071cf5a:
    TEST EAX,EAX
script_0071cf5c:
    JLE script_0071cfa1
script_0071cf5e:
    MOV EBX,dword ptr [EBP + -0x18]
script_0071cf61:
    LEA EDI,[EBX + EBX*0x1]
script_0071cf64:
    ADD EDI,EDI
script_0071cf66:
    LEA ECX,[EDI + EDI*0x1]
script_0071cf69:
    ADD ECX,EDI
script_0071cf6b:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071cf6e:
    MOV EAX,dword ptr [EAX + 0x8]
script_0071cf71:
    LEA EDX,[ECX + EAX*0x1]
script_0071cf74:
    LEA EAX,[ECX + EAX*0x1 + 0xc]
script_0071cf78:
    NEG EBX
script_0071cf7a:
    ADD EBX,EBX
script_0071cf7c:
    ADD EBX,EBX
script_0071cf7e:
    LEA ECX,[EBX + EBX*0x1]
script_0071cf81:
    ADD ECX,EBX
script_0071cf83:
    ADD ESI,ESI
script_0071cf85:
    ADD ESI,ESI
script_0071cf87:
    LEA EBX,[ESI + ESI*0x1]
script_0071cf8a:
    ADD EBX,ESI
script_0071cf8c:
    LEA ESI,[ECX + EBX*0x1 + -0xc]
script_0071cf90:
    PUSH ESI
script_0071cf91:
    PUSH EAX
script_0071cf92:
    PUSH EDX
script_0071cf93:
    CALL scriptCopyBytes
script_0071cf98:
    ADD ESP,0xc
script_0071cf9b:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071cf9e:
    MOV ESI,dword ptr [EAX + 0x4]
script_0071cfa1:
    DEC ESI
script_0071cfa2:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071cfa5:
    MOV dword ptr [EAX + 0x4],ESI
script_0071cfa8:
    JMP script_0071d154
script_0071cfad:
    MOV ESI,dword ptr [EBP + -0x20]
script_0071cfb0:
    MOV ESI,dword ptr [ESI + 0x4]
script_0071cfb3:
    MOV EAX,ESI
script_0071cfb5:
    SUB EAX,dword ptr [EBP + -0x18]
script_0071cfb8:
    DEC EAX
script_0071cfb9:
    TEST EAX,EAX
script_0071cfbb:
    JLE script_0071d000
script_0071cfbd:
    MOV EBX,dword ptr [EBP + -0x18]
script_0071cfc0:
    LEA EDI,[EBX + EBX*0x1]
script_0071cfc3:
    ADD EDI,EDI
script_0071cfc5:
    LEA ECX,[EDI + EDI*0x1]
script_0071cfc8:
    ADD ECX,EDI
script_0071cfca:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071cfcd:
    MOV EAX,dword ptr [EAX + 0x8]
script_0071cfd0:
    LEA EDX,[ECX + EAX*0x1]
script_0071cfd3:
    LEA EAX,[ECX + EAX*0x1 + 0xc]
script_0071cfd7:
    NEG EBX
script_0071cfd9:
    ADD EBX,EBX
script_0071cfdb:
    ADD EBX,EBX
script_0071cfdd:
    LEA ECX,[EBX + EBX*0x1]
script_0071cfe0:
    ADD ECX,EBX
script_0071cfe2:
    ADD ESI,ESI
script_0071cfe4:
    ADD ESI,ESI
script_0071cfe6:
    LEA EBX,[ESI + ESI*0x1]
script_0071cfe9:
    ADD EBX,ESI
script_0071cfeb:
    LEA ESI,[ECX + EBX*0x1 + -0xc]
script_0071cfef:
    PUSH ESI
script_0071cff0:
    PUSH EAX
script_0071cff1:
    PUSH EDX
script_0071cff2:
    CALL scriptCopyBytes
script_0071cff7:
    ADD ESP,0xc
script_0071cffa:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071cffd:
    MOV ESI,dword ptr [EAX + 0x4]
script_0071d000:
    DEC ESI
script_0071d001:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071d004:
    MOV dword ptr [EAX + 0x4],ESI
script_0071d007:
    JMP script_0071d154
script_0071d00c:
    MOV EDX,dword ptr [ECX]
script_0071d00e:
    CALL dword ptr [EDX + 0x28]
script_0071d011:
    MOV ECX,EBX
script_0071d013:
    CALL scriptFileClose
script_0071d018:
    MOV dword ptr [EBP + -0x30],0x0
script_0071d01f:
    MOV EAX,dword ptr [EBP + -0x34]
script_0071d022:
    TEST EAX,EAX
script_0071d024:
    MOV dword ptr [EBP + -0x20],EAX
script_0071d027:
    JL script_0071d154
script_0071d02d:
    MOV EDI,dword ptr [EBP + -0x38]
script_0071d030:
    MOV dword ptr [EBP + -0x18],EDI
script_0071d033:
    MOV EDI,EAX
script_0071d035:
    LEA EAX,[EDI + 0x1]
script_0071d038:
    CMP EDI,EAX
script_0071d03a:
    JGE script_0071d083
script_0071d03c:
    MOV EAX,EDI
script_0071d03e:
    LEA EDX,[EAX + 0x1]
script_0071d041:
    MOV dword ptr [EBP + -0x1c],EDX
script_0071d044:
    LEA EAX,[EDI + EDI*0x1]
script_0071d047:
    ADD EAX,EAX
script_0071d049:
    LEA ESI,[EAX + EAX*0x1]
script_0071d04c:
    ADD ESI,EAX
script_0071d04e:
    MOV EDX,dword ptr [EBP + -0x18]
script_0071d051:
    MOV EBX,dword ptr [EDX + 0x8]
script_0071d054:
    MOV EDX,dword ptr [ESI + EBX*0x1]
script_0071d057:
    TEST EDX,EDX
script_0071d059:
    JZ script_0071d067
script_0071d05b:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071d061:
    MOV EAX,dword ptr [ECX]
script_0071d063:
    PUSH EDX
script_0071d064:
    CALL dword ptr [EAX + 0x24]
script_0071d067:
    MOV EAX,dword ptr [ESI + EBX*0x1 + 0x4]
script_0071d06b:
    TEST EAX,EAX
script_0071d06d:
    JZ script_0071d07b
script_0071d06f:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071d075:
    MOV EDX,dword ptr [ECX]
script_0071d077:
    PUSH EAX
script_0071d078:
    CALL dword ptr [EDX + 0x24]
script_0071d07b:
    INC EDI
script_0071d07c:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071d07f:
    CMP EDI,EAX
script_0071d081:
    JL script_0071d044
script_0071d083:
    MOV ESI,dword ptr [EBP + -0x18]
script_0071d086:
    MOV ESI,dword ptr [ESI + 0x4]
script_0071d089:
    MOV EAX,ESI
script_0071d08b:
    SUB EAX,dword ptr [EBP + -0x20]
script_0071d08e:
    DEC EAX
script_0071d08f:
    TEST EAX,EAX
script_0071d091:
    JLE script_0071d0d6
script_0071d093:
    MOV EBX,dword ptr [EBP + -0x20]
script_0071d096:
    LEA EDI,[EBX + EBX*0x1]
script_0071d099:
    ADD EDI,EDI
script_0071d09b:
    LEA ECX,[EDI + EDI*0x1]
script_0071d09e:
    ADD ECX,EDI
script_0071d0a0:
    MOV EAX,dword ptr [EBP + -0x18]
script_0071d0a3:
    MOV EAX,dword ptr [EAX + 0x8]
script_0071d0a6:
    LEA EDX,[ECX + EAX*0x1]
script_0071d0a9:
    LEA EAX,[ECX + EAX*0x1 + 0xc]
script_0071d0ad:
    NEG EBX
script_0071d0af:
    ADD EBX,EBX
script_0071d0b1:
    ADD EBX,EBX
script_0071d0b3:
    LEA ECX,[EBX + EBX*0x1]
script_0071d0b6:
    ADD ECX,EBX
script_0071d0b8:
    ADD ESI,ESI
script_0071d0ba:
    ADD ESI,ESI
script_0071d0bc:
    LEA EBX,[ESI + ESI*0x1]
script_0071d0bf:
    ADD EBX,ESI
script_0071d0c1:
    LEA ESI,[ECX + EBX*0x1 + -0xc]
script_0071d0c5:
    PUSH ESI
script_0071d0c6:
    PUSH EAX
script_0071d0c7:
    PUSH EDX
script_0071d0c8:
    CALL scriptCopyBytes
script_0071d0cd:
    ADD ESP,0xc
script_0071d0d0:
    MOV EAX,dword ptr [EBP + -0x18]
script_0071d0d3:
    MOV ESI,dword ptr [EAX + 0x4]
script_0071d0d6:
    DEC ESI
script_0071d0d7:
    MOV EAX,dword ptr [EBP + -0x18]
script_0071d0da:
    MOV dword ptr [EAX + 0x4],ESI
script_0071d0dd:
    JMP script_0071d154
script_0071d0df:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071d0e2:
    MOV EDX,dword ptr [ECX]
script_0071d0e4:
    MOV EAX,dword ptr [EBP + 0x8]
script_0071d0e7:
    PUSH EAX
script_0071d0e8:
    CALL dword ptr [EDX + 0x2c]
script_0071d0eb:
    MOV dword ptr [EBP + -0x30],0x0
script_0071d0f2:
    MOV EAX,dword ptr [EBP + -0x34]
script_0071d0f5:
    TEST EAX,EAX
script_0071d0f7:
    MOV dword ptr [EBP + -0x1c],EAX
script_0071d0fa:
    JL script_0071d154
script_0071d0fc:
    MOV EDI,dword ptr [EBP + -0x38]
script_0071d0ff:
    MOV dword ptr [EBP + -0x20],EDI
script_0071d102:
    MOV EDI,EAX
script_0071d104:
    LEA EAX,[EDI + 0x1]
script_0071d107:
    CMP EDI,EAX
script_0071d109:
    JGE script_0071d16f
script_0071d10b:
    MOV EAX,EDI
script_0071d10d:
    LEA EDX,[EAX + 0x1]
script_0071d110:
    MOV dword ptr [EBP + -0x18],EDX
script_0071d113:
    LEA EAX,[EDI + EDI*0x1]
script_0071d116:
    ADD EAX,EAX
script_0071d118:
    LEA ESI,[EAX + EAX*0x1]
script_0071d11b:
    ADD ESI,EAX
script_0071d11d:
    MOV EDX,dword ptr [EBP + -0x20]
script_0071d120:
    MOV EBX,dword ptr [EDX + 0x8]
script_0071d123:
    MOV EDX,dword ptr [ESI + EBX*0x1]
script_0071d126:
    TEST EDX,EDX
script_0071d128:
    JZ script_0071d136
script_0071d12a:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071d130:
    MOV EAX,dword ptr [ECX]
script_0071d132:
    PUSH EDX
script_0071d133:
    CALL dword ptr [EAX + 0x24]
script_0071d136:
    MOV EAX,dword ptr [ESI + EBX*0x1 + 0x4]
script_0071d13a:
    TEST EAX,EAX
script_0071d13c:
    JZ script_0071d14a
script_0071d13e:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071d144:
    MOV EDX,dword ptr [ECX]
script_0071d146:
    PUSH EAX
script_0071d147:
    CALL dword ptr [EDX + 0x24]
script_0071d14a:
    INC EDI
script_0071d14b:
    MOV EAX,dword ptr [EBP + -0x18]
script_0071d14e:
    CMP EDI,EAX
script_0071d150:
    JL script_0071d113
script_0071d152:
    JMP script_0071d16f
script_0071d154:
    XOR EAX,EAX
script_0071d156:
    MOV EDI,dword ptr [EBP + -0x2c]
script_0071d159:
    MOV ESI,dword ptr [EBP + -0x28]
script_0071d15c:
    MOV EBX,dword ptr [EBP + -0x24]
script_0071d15f:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071d162:
    MOV dword ptr FS:[0x0],ECX
script_0071d169:
    MOV ESP,EBP
script_0071d16b:
    POP EBP
script_0071d16c:
    RET 0x4
script_0071d16f:
    MOV ESI,dword ptr [EBP + -0x20]
script_0071d172:
    MOV ESI,dword ptr [ESI + 0x4]
script_0071d175:
    MOV EAX,ESI
script_0071d177:
    SUB EAX,dword ptr [EBP + -0x1c]
script_0071d17a:
    DEC EAX
script_0071d17b:
    TEST EAX,EAX
script_0071d17d:
    JLE script_0071d1c2
script_0071d17f:
    MOV EBX,dword ptr [EBP + -0x1c]
script_0071d182:
    LEA EDI,[EBX + EBX*0x1]
script_0071d185:
    ADD EDI,EDI
script_0071d187:
    LEA ECX,[EDI + EDI*0x1]
script_0071d18a:
    ADD ECX,EDI
script_0071d18c:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071d18f:
    MOV EAX,dword ptr [EAX + 0x8]
script_0071d192:
    LEA EDX,[ECX + EAX*0x1]
script_0071d195:
    LEA EAX,[ECX + EAX*0x1 + 0xc]
script_0071d199:
    NEG EBX
script_0071d19b:
    ADD EBX,EBX
script_0071d19d:
    ADD EBX,EBX
script_0071d19f:
    LEA ECX,[EBX + EBX*0x1]
script_0071d1a2:
    ADD ECX,EBX
script_0071d1a4:
    ADD ESI,ESI
script_0071d1a6:
    ADD ESI,ESI
script_0071d1a8:
    LEA EBX,[ESI + ESI*0x1]
script_0071d1ab:
    ADD EBX,ESI
script_0071d1ad:
    LEA ESI,[ECX + EBX*0x1 + -0xc]
script_0071d1b1:
    PUSH ESI
script_0071d1b2:
    PUSH EAX
script_0071d1b3:
    PUSH EDX
script_0071d1b4:
    CALL scriptCopyBytes
script_0071d1b9:
    ADD ESP,0xc
script_0071d1bc:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071d1bf:
    MOV ESI,dword ptr [EAX + 0x4]
script_0071d1c2:
    DEC ESI
script_0071d1c3:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071d1c6:
    MOV dword ptr [EAX + 0x4],ESI
script_0071d1c9:
    JMP script_0071d154
script_0071d1cb:
    MOV EDX,dword ptr [EBP + -0x20]
script_0071d1ce:
    MOV EDI,dword ptr [EDX + 0xc]
script_0071d1d1:
    LEA EAX,[EDI + 0x1]
script_0071d1d4:
    MOV EDX,dword ptr [EDX + 0x8]
script_0071d1d7:
    CMP EAX,EDX
script_0071d1d9:
    JG script_0071d1e3
script_0071d1db:
    MOV EDX,dword ptr [EBP + -0x20]
script_0071d1de:
    MOV dword ptr [EDX + 0xc],EAX
script_0071d1e1:
    JMP script_0071d243
script_0071d1e3:
    ADD EDX,0x8
script_0071d1e6:
    CMP EAX,EDX
script_0071d1e8:
    JG script_0071d1ec
script_0071d1ea:
    MOV EAX,EDX
script_0071d1ec:
    MOV EDX,dword ptr [EBP + -0x20]
script_0071d1ef:
    MOV EBX,dword ptr [EDX + 0x14]
script_0071d1f2:
    MOV EDI,dword ptr [EDX + 0x10]
script_0071d1f5:
    ADD EAX,EAX
script_0071d1f7:
    ADD EAX,EAX
script_0071d1f9:
    MOV dword ptr [EBP + -0x1c],EDI
script_0071d1fc:
    LEA ESI,[EAX + EAX*0x1]
script_0071d1ff:
    ADD ESI,EAX
script_0071d201:
    MOV EAX,dword ptr [EBX]
script_0071d203:
    MOV ECX,EBX
script_0071d205:
    PUSH ESI
script_0071d206:
    PUSH EDI
script_0071d207:
    CALL dword ptr [EAX + 0x1c]
script_0071d20a:
    MOV dword ptr [EBP + -0x18],EAX
script_0071d20d:
    MOV EDX,dword ptr [EBX]
script_0071d20f:
    MOV EAX,EDI
script_0071d211:
    MOV ECX,EBX
script_0071d213:
    PUSH EAX
script_0071d214:
    CALL dword ptr [EDX + 0x8]
script_0071d217:
    MOV EDX,EAX
script_0071d219:
    MOV ECX,dword ptr [EBP + -0x18]
script_0071d21c:
    MOVZX ECX,CL
script_0071d21f:
    TEST ECX,ECX
script_0071d221:
    JZ script_0071d357
script_0071d227:
    MOV EBX,dword ptr [EBP + -0x20]
script_0071d22a:
    MOV EDI,dword ptr [EBX + 0xc]
script_0071d22d:
    MOV EAX,0xaaaaaaab
script_0071d232:
    MUL EDX
script_0071d234:
    SHR EDX,0x3
script_0071d237:
    MOV dword ptr [EBX + 0x8],EDX
script_0071d23a:
    MOV dword ptr [EBX + 0x10],ECX
script_0071d23d:
    LEA ECX,[EDI + 0x1]
script_0071d240:
    MOV dword ptr [EBX + 0xc],ECX
script_0071d243:
    MOV EDX,EDI
script_0071d245:
    LEA ECX,[EDI + 0x1]
script_0071d248:
    CMP EDI,ECX
script_0071d24a:
    MOV dword ptr [EBP + -0x18],ECX
script_0071d24d:
    JGE script_0071d27a
script_0071d24f:
    LEA ECX,[EDX + EDX*0x1]
script_0071d252:
    ADD ECX,ECX
script_0071d254:
    LEA EAX,[ECX + ECX*0x1]
script_0071d257:
    ADD EAX,ECX
script_0071d259:
    MOV EBX,dword ptr [EBP + -0x20]
script_0071d25c:
    MOV EBX,dword ptr [EBX + 0x10]
script_0071d25f:
    MOV ESI,EAX
script_0071d261:
    ADD ESI,EBX
script_0071d263:
    JZ script_0071d272
script_0071d265:
    XOR ECX,ECX
script_0071d267:
    MOV dword ptr [EBX + EAX*0x1],ECX
script_0071d26a:
    MOV dword ptr [EBX + EAX*0x1 + 0x4],ECX
script_0071d26e:
    MOV dword ptr [EBX + EAX*0x1 + 0x8],ECX
script_0071d272:
    INC EDX
script_0071d273:
    MOV ECX,dword ptr [EBP + -0x18]
script_0071d276:
    CMP EDX,ECX
script_0071d278:
    JL script_0071d24f
script_0071d27a:
    MOV dword ptr [EBP + -0x34],EDI
script_0071d27d:
    TEST EDI,EDI
script_0071d27f:
    JGE script_0071cc6c
script_0071d285:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071d288:
    MOV EAX,dword ptr [ECX]
script_0071d28a:
    CALL dword ptr [EAX + 0x28]
script_0071d28d:
    MOV dword ptr [EBP + -0x30],0x0
script_0071d294:
    MOV EAX,dword ptr [EBP + -0x34]
script_0071d297:
    TEST EAX,EAX
script_0071d299:
    MOV dword ptr [EBP + -0x20],EAX
script_0071d29c:
    JL script_0071d154
script_0071d2a2:
    MOV EDI,dword ptr [EBP + -0x38]
script_0071d2a5:
    MOV dword ptr [EBP + -0x1c],EDI
script_0071d2a8:
    MOV EDI,EAX
script_0071d2aa:
    LEA EAX,[EDI + 0x1]
script_0071d2ad:
    CMP EDI,EAX
script_0071d2af:
    JGE script_0071d2f8
script_0071d2b1:
    MOV EAX,EDI
script_0071d2b3:
    LEA EDX,[EAX + 0x1]
script_0071d2b6:
    MOV dword ptr [EBP + -0x18],EDX
script_0071d2b9:
    LEA EAX,[EDI + EDI*0x1]
script_0071d2bc:
    ADD EAX,EAX
script_0071d2be:
    LEA ESI,[EAX + EAX*0x1]
script_0071d2c1:
    ADD ESI,EAX
script_0071d2c3:
    MOV EDX,dword ptr [EBP + -0x1c]
script_0071d2c6:
    MOV EBX,dword ptr [EDX + 0x8]
script_0071d2c9:
    MOV EDX,dword ptr [ESI + EBX*0x1]
script_0071d2cc:
    TEST EDX,EDX
script_0071d2ce:
    JZ script_0071d2dc
script_0071d2d0:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071d2d6:
    MOV EAX,dword ptr [ECX]
script_0071d2d8:
    PUSH EDX
script_0071d2d9:
    CALL dword ptr [EAX + 0x24]
script_0071d2dc:
    MOV EAX,dword ptr [ESI + EBX*0x1 + 0x4]
script_0071d2e0:
    TEST EAX,EAX
script_0071d2e2:
    JZ script_0071d2f0
script_0071d2e4:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071d2ea:
    MOV EDX,dword ptr [ECX]
script_0071d2ec:
    PUSH EAX
script_0071d2ed:
    CALL dword ptr [EDX + 0x24]
script_0071d2f0:
    INC EDI
script_0071d2f1:
    MOV EAX,dword ptr [EBP + -0x18]
script_0071d2f4:
    CMP EDI,EAX
script_0071d2f6:
    JL script_0071d2b9
script_0071d2f8:
    MOV ESI,dword ptr [EBP + -0x1c]
script_0071d2fb:
    MOV ESI,dword ptr [ESI + 0x4]
script_0071d2fe:
    MOV EAX,ESI
script_0071d300:
    SUB EAX,dword ptr [EBP + -0x20]
script_0071d303:
    DEC EAX
script_0071d304:
    TEST EAX,EAX
script_0071d306:
    JLE script_0071d34b
script_0071d308:
    MOV EBX,dword ptr [EBP + -0x20]
script_0071d30b:
    LEA EDI,[EBX + EBX*0x1]
script_0071d30e:
    ADD EDI,EDI
script_0071d310:
    LEA ECX,[EDI + EDI*0x1]
script_0071d313:
    ADD ECX,EDI
script_0071d315:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071d318:
    MOV EAX,dword ptr [EAX + 0x8]
script_0071d31b:
    LEA EDX,[ECX + EAX*0x1]
script_0071d31e:
    LEA EAX,[ECX + EAX*0x1 + 0xc]
script_0071d322:
    NEG EBX
script_0071d324:
    ADD EBX,EBX
script_0071d326:
    ADD EBX,EBX
script_0071d328:
    LEA ECX,[EBX + EBX*0x1]
script_0071d32b:
    ADD ECX,EBX
script_0071d32d:
    ADD ESI,ESI
script_0071d32f:
    ADD ESI,ESI
script_0071d331:
    LEA EBX,[ESI + ESI*0x1]
script_0071d334:
    ADD EBX,ESI
script_0071d336:
    LEA ESI,[ECX + EBX*0x1 + -0xc]
script_0071d33a:
    PUSH ESI
script_0071d33b:
    PUSH EAX
script_0071d33c:
    PUSH EDX
script_0071d33d:
    CALL scriptCopyBytes
script_0071d342:
    ADD ESP,0xc
script_0071d345:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071d348:
    MOV ESI,dword ptr [EAX + 0x4]
script_0071d34b:
    DEC ESI
script_0071d34c:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071d34f:
    MOV dword ptr [EAX + 0x4],ESI
script_0071d352:
    JMP script_0071d154
script_0071d357:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071d35a:
    LEA ECX,[EAX + 0x10]
script_0071d35d:
    LEA EBX,[EAX + 0xc]
script_0071d360:
    PUSH 0x8
script_0071d362:
    MOV EDX,dword ptr [EBP + -0x14]
script_0071d365:
    PUSH 0x0
script_0071d367:
    PUSH 0xc
script_0071d369:
    PUSH 0x1
script_0071d36b:
    PUSH dword ptr [EAX + 0xc]
script_0071d36e:
    PUSH dword ptr [EAX + 0x14]
script_0071d371:
    PUSH EBX
script_0071d372:
    CALL scriptInsertArray
script_0071d377:
    MOV EDI,EAX
script_0071d379:
    TEST EDI,EDI
script_0071d37b:
    JL script_0071d27a
script_0071d381:
    JMP script_0071d243
