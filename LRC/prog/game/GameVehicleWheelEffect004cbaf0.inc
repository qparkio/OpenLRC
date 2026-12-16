// Native 004cbaf0; complete source transcription from output/garage_resource_queries_and_wheel_effect.
native_004cbaf0:
    PUSH EDI
native_004cbaf1:
    PUSH ESI
native_004cbaf2:
    PUSH EBP
native_004cbaf3:
    PUSH EBX
native_004cbaf4:
    SUB ESP,0xa0
native_004cbafa:
    MOV EBP,ECX
native_004cbafc:
    MOV EDX,dword ptr [EBP + 0x4]
native_004cbaff:
    TEST EDX,EDX
native_004cbb01:
    JZ native_004cc222
native_004cbb07:
    FLD dword ptr [EBP + 0x8]
native_004cbb0a:
    MOV EAX,dword ptr [EDX + 0x30]
native_004cbb0d:
    CMP EAX,0x4
native_004cbb10:
    FLD dword ptr [EBP + 0x14]
native_004cbb13:
    FSUBR st(0), ST(1)
native_004cbb15:
    FST dword ptr [ESP + 0x28]
native_004cbb19:
    FMUL st(0), ST(0)
native_004cbb1b:
    FLD dword ptr [EBP + 0xc]
native_004cbb1e:
    FLD dword ptr [EBP + 0x18]
native_004cbb21:
    FSUBR st(0), ST(1)
native_004cbb23:
    FST dword ptr [ESP + 0x30]
native_004cbb27:
    FLD dword ptr [EBP + 0x10]
native_004cbb2a:
    FXCH ST(1)
native_004cbb2c:
    FMUL st(0), ST(0)
native_004cbb2e:
    FLD dword ptr [EBP + 0x1c]
native_004cbb31:
    FSUBR st(0), ST(2)
native_004cbb33:
    FXCH ST(1)
native_004cbb35:
    FADDP ST(4), ST(0)
native_004cbb37:
    FST dword ptr [ESP + 0x2c]
native_004cbb3b:
    FMUL st(0), ST(0)
native_004cbb3d:
    FADDP ST(3), ST(0)
native_004cbb3f:
    FXCH ST(2)
native_004cbb41:
    FSQRT
native_004cbb43:
    FSTP dword ptr [ESP + 0x24]
native_004cbb47:
    JG native_004cbb65
native_004cbb49:
    FSTP ST(1)
native_004cbb4b:
    FSTP ST(0)
native_004cbb4d:
    FSTP ST(0)
native_004cbb4f:
    MOV byte ptr [EDX],0x0
native_004cbb52:
    MOV ECX,dword ptr [EBP + 0x4]
native_004cbb55:
    CALL wheelReturnStorage
native_004cbb5a:
    FLD dword ptr [wheelConstant008fb924]
native_004cbb60:
    JMP native_004cc218
native_004cbb65:
    FLD dword ptr [wheelConstant008fb924]
native_004cbb6b:
    FLD dword ptr [ESP + 0x24]
native_004cbb6f:
    FCOMP ST(1)
native_004cbb71:
    FNSTSW AX
native_004cbb73:
    SAHF
native_004cbb74:
    JZ native_004cc293
native_004cbb7a:
    FLD dword ptr [ESP + 0x24]
native_004cbb7e:
    FLD dword ptr [ESP + 0x28]
native_004cbb82:
    FDIV st(0), ST(1)
native_004cbb84:
    FSTP dword ptr [ESP + 0x28]
native_004cbb88:
    FLD dword ptr [ESP + 0x30]
native_004cbb8c:
    FDIV st(0), ST(1)
native_004cbb8e:
    FSTP dword ptr [ESP + 0x30]
native_004cbb92:
    FLD dword ptr [ESP + 0x2c]
native_004cbb96:
    FDIVRP ST(1), ST(0)
native_004cbb98:
    FSTP dword ptr [ESP + 0x2c]
native_004cbb9c:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a20]
    FLD dword ptr [EDX]
    POP EDX
native_004cbba2:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a28]
    MOV EAX,[EDX]
    POP EDX
native_004cbba7:
    ADD EAX,0x2
native_004cbbaa:
    FLD dword ptr [ESP + 0x28]
native_004cbbae:
    FMUL st(0), ST(1)
native_004cbbb0:
    FADDP ST(5), ST(0)
native_004cbbb2:
    FLD dword ptr [ESP + 0x30]
native_004cbbb6:
    FMUL st(0), ST(1)
native_004cbbb8:
    FADDP ST(3), ST(0)
native_004cbbba:
    FMUL dword ptr [ESP + 0x2c]
native_004cbbbe:
    FADDP ST(3), ST(0)
native_004cbbc0:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal0092a7b8]
    CMP EAX,dword ptr [EDX]
    POP EDX
native_004cbbc6:
    FXCH ST(3)
native_004cbbc8:
    FSTP dword ptr [ESP + 0xc]
native_004cbbcc:
    FSTP dword ptr [ESP + 0x10]
native_004cbbd0:
    FSTP dword ptr [ESP + 0x14]
native_004cbbd4:
    FLD dword ptr [ESP + 0x24]
native_004cbbd8:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a20]
    FADD dword ptr [EDX]
    POP EDX
native_004cbbde:
    FADD dword ptr [EBP + 0x30]
native_004cbbe1:
    FSTP dword ptr [ESP + 0x24]
native_004cbbe5:
    JLE native_004cbc07
native_004cbbe7:
    FSTP ST(0)
native_004cbbe9:
    CALL wheelRecycleStorage
native_004cbbee:
    MOVZX EAX,AL
native_004cbbf1:
    TEST EAX,EAX
native_004cbbf3:
    JZ native_004cbbfd
native_004cbbf5:
    FLD dword ptr [wheelConstant008fb924]
native_004cbbfb:
    JMP native_004cbc07
native_004cbbfd:
    XOR EAX,EAX
native_004cbbff:
    FLD dword ptr [wheelConstant008fb924]
native_004cbc05:
    JMP native_004cbc0c
native_004cbc07:
    MOV EAX,0x1
native_004cbc0c:
    TEST EAX,EAX
native_004cbc0e:
    JZ native_004cc212
native_004cbc14:
    FLD dword ptr [ESP + 0x28]
native_004cbc18:
    FCHS
native_004cbc1a:
    FLD dword ptr [ESP + 0x30]
native_004cbc1e:
    FCHS
native_004cbc20:
    FLD dword ptr [ESP + 0x2c]
native_004cbc24:
    FCHS
native_004cbc26:
    FLD dword ptr [EBP + 0x24]
native_004cbc29:
    FLD ST(0)
native_004cbc2b:
    FMUL st(0), ST(2)
native_004cbc2d:
    FLD dword ptr [EBP + 0x28]
native_004cbc30:
    FLD ST(0)
native_004cbc32:
    FMUL st(0), ST(5)
native_004cbc34:
    FSUBP ST(2), ST(0)
native_004cbc36:
    FMUL st(0), ST(5)
native_004cbc38:
    FXCH ST(1)
native_004cbc3a:
    FST dword ptr [ESP + 0x20]
native_004cbc3e:
    FXCH ST(2)
native_004cbc40:
    FMUL ST(5), ST(0)
native_004cbc42:
    FLD dword ptr [EBP + 0x20]
native_004cbc45:
    FMUL ST(4), ST(0)
native_004cbc47:
    FXCH ST(4)
native_004cbc49:
    FSUBP ST(2), ST(0)
native_004cbc4b:
    FXCH ST(3)
native_004cbc4d:
    FMUL ST(4), ST(0)
native_004cbc4f:
    FXCH ST(5)
native_004cbc51:
    FSUBP ST(4), ST(0)
native_004cbc53:
    FXCH ST(1)
native_004cbc55:
    FMUL st(0), ST(0)
native_004cbc57:
    FXCH ST(3)
native_004cbc59:
    FST dword ptr [ESP + 0x30]
native_004cbc5d:
    FLD ST(1)
native_004cbc5f:
    FMUL st(0), ST(0)
native_004cbc61:
    FADDP ST(4), ST(0)
native_004cbc63:
    FMUL st(0), ST(0)
native_004cbc65:
    FADDP ST(3), ST(0)
native_004cbc67:
    FXCH ST(2)
native_004cbc69:
    FSQRT
native_004cbc6b:
    FCOM ST(4)
native_004cbc6d:
    FNSTSW AX
native_004cbc6f:
    SAHF
native_004cbc70:
    FLD dword ptr [EBP + 0x28]
native_004cbc73:
    JZ native_004cc27c
native_004cbc79:
    FSTP ST(5)
native_004cbc7b:
    FLD dword ptr [ESP + 0x20]
native_004cbc7f:
    FDIV st(0), ST(1)
native_004cbc81:
    FXCH ST(1)
native_004cbc83:
    FDIV ST(3), ST(0)
native_004cbc85:
    FLD dword ptr [ESP + 0x30]
native_004cbc89:
    FDIVRP ST(1), ST(0)
native_004cbc8b:
    FSTP dword ptr [ESP + 0x30]
native_004cbc8f:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal0092a7bc]
    FLD dword ptr [EDX]
    POP EDX
native_004cbc95:
    FMUL ST(4), ST(0)
native_004cbc97:
    FMUL ST(2), ST(0)
native_004cbc99:
    FMULP ST(5), ST(0)
native_004cbc9b:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal0092a7c0]
    FLD dword ptr [EDX]
    POP EDX
native_004cbca1:
    FMUL dword ptr [wheelConstant008fb928]
native_004cbca7:
    FMUL ST(1), ST(0)
native_004cbca9:
    FMUL ST(3), ST(0)
native_004cbcab:
    FXCH ST(3)
native_004cbcad:
    FST dword ptr [ESP + 0x34]
native_004cbcb1:
    FLD dword ptr [ESP + 0x30]
native_004cbcb5:
    FMULP ST(4), ST(0)
native_004cbcb7:
    FLD dword ptr [ESP + 0xc]
native_004cbcbb:
    FSUB st(0), ST(2)
native_004cbcbd:
    FADD st(0), ST(5)
native_004cbcbf:
    FLD dword ptr [ESP + 0x10]
native_004cbcc3:
    FSUBRP ST(2), ST(0)
native_004cbcc5:
    FXCH ST(1)
native_004cbcc7:
    FADD st(0), ST(3)
native_004cbcc9:
    FLD dword ptr [ESP + 0x14]
native_004cbccd:
    FSUB st(0), ST(5)
native_004cbccf:
    FADD st(0), ST(7)
native_004cbcd1:
    FXCH ST(2)
native_004cbcd3:
    FSTP dword ptr [ESP + 0x78]
native_004cbcd7:
    MOV EAX,dword ptr [ESP + 0x78]
native_004cbcdb:
    FSTP dword ptr [ESP + 0x7c]
native_004cbcdf:
    MOV EDX,dword ptr [ESP + 0x7c]
native_004cbce3:
    FSTP dword ptr [ESP + 0x80]
native_004cbcea:
    MOV EBX,dword ptr [ESP + 0x80]
native_004cbcf1:
    MOV dword ptr [ESP + 0x3c],EAX
native_004cbcf5:
    MOV dword ptr [ESP + 0x40],EDX
native_004cbcf9:
    MOV dword ptr [ESP + 0x44],EBX
native_004cbcfd:
    FADD dword ptr [ESP + 0xc]
native_004cbd01:
    FLD dword ptr [ESP + 0x34]
native_004cbd05:
    FXCH ST(1)
native_004cbd07:
    FADDP ST(4), ST(0)
native_004cbd09:
    FADD dword ptr [ESP + 0x10]
native_004cbd0d:
    FADDP ST(1), ST(0)
native_004cbd0f:
    FXCH ST(1)
native_004cbd11:
    FADD dword ptr [ESP + 0x14]
native_004cbd15:
    FADDP ST(3), ST(0)
native_004cbd17:
    FXCH ST(1)
native_004cbd19:
    FSTP dword ptr [ESP + 0x6c]
native_004cbd1d:
    MOV ESI,dword ptr [ESP + 0x6c]
native_004cbd21:
    FSTP dword ptr [ESP + 0x70]
native_004cbd25:
    MOV EDI,dword ptr [ESP + 0x70]
native_004cbd29:
    FSTP dword ptr [ESP + 0x74]
native_004cbd2d:
    MOV EAX,dword ptr [ESP + 0x74]
native_004cbd31:
    MOV dword ptr [ESP + 0x54],ESI
native_004cbd35:
    MOV dword ptr [ESP + 0x58],EDI
native_004cbd39:
    MOV dword ptr [ESP + 0x5c],EAX
native_004cbd3d:
    FLD dword ptr [EBP + 0x38]
native_004cbd40:
    FLD dword ptr [wheelConstant008fb92c]
native_004cbd46:
    FADD ST(1), ST(0)
native_004cbd48:
    FXCH ST(1)
native_004cbd4a:
    FSTP dword ptr [ESP + 0x9c]
native_004cbd51:
    MOV EAX,dword ptr [ESP + 0x9c]
native_004cbd58:
    CMP EAX,0x40000000
native_004cbd5d:
    JC native_004cbd66
native_004cbd5f:
    MOV EAX,0xff
native_004cbd64:
    JMP native_004cbd77
native_004cbd66:
    CMP EAX,0x3f800000
native_004cbd6b:
    JA native_004cbd71
native_004cbd6d:
    XOR EAX,EAX
native_004cbd6f:
    JMP native_004cbd77
native_004cbd71:
    SHR EAX,0xf
native_004cbd74:
    MOVZX EAX,AL
native_004cbd77:
    FLD dword ptr [EBP + 0x3c]
native_004cbd7a:
    FADD st(0), ST(1)
native_004cbd7c:
    FSTP dword ptr [ESP + 0x98]
native_004cbd83:
    MOV EDX,dword ptr [ESP + 0x98]
native_004cbd8a:
    CMP EDX,0x40000000
native_004cbd90:
    JC native_004cbd99
native_004cbd92:
    MOV EDX,0xff
native_004cbd97:
    JMP native_004cbdab
native_004cbd99:
    CMP EDX,0x3f800000
native_004cbd9f:
    JA native_004cbda5
native_004cbda1:
    XOR EDX,EDX
native_004cbda3:
    JMP native_004cbdab
native_004cbda5:
    SHR EDX,0xf
native_004cbda8:
    MOVZX EDX,DL
native_004cbdab:
    FLD dword ptr [EBP + 0x40]
native_004cbdae:
    FADDP ST(1), ST(0)
native_004cbdb0:
    FSTP dword ptr [ESP + 0x94]
native_004cbdb7:
    MOV EBX,dword ptr [ESP + 0x94]
native_004cbdbe:
    CMP EBX,0x40000000
native_004cbdc4:
    JC native_004cbdcd
native_004cbdc6:
    MOV EBX,0xff
native_004cbdcb:
    JMP native_004cbddf
native_004cbdcd:
    CMP EBX,0x3f800000
native_004cbdd3:
    JA native_004cbdd9
native_004cbdd5:
    XOR EBX,EBX
native_004cbdd7:
    JMP native_004cbddf
native_004cbdd9:
    SHR EBX,0xf
native_004cbddc:
    MOVZX EBX,BL
native_004cbddf:
    SHL EAX,0x10
native_004cbde2:
    OR EAX,0xff000000
native_004cbde7:
    SHL EDX,0x8
native_004cbdea:
    OR EAX,EDX
native_004cbdec:
    OR EAX,EBX
native_004cbdee:
    XOR EBX,EBX
native_004cbdf0:
    MOV dword ptr [ESP + 0x60],EAX
native_004cbdf4:
    MOV dword ptr [ESP + 0x48],EAX
native_004cbdf8:
    MOV byte ptr [ESP + 0x63],BL
native_004cbdfc:
    MOV byte ptr [ESP + 0x4b],BL
native_004cbe00:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal0092a7c4]
    FLD dword ptr [EDX]
    POP EDX
native_004cbe06:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a2c]
    FILD dword ptr [EDX]
    POP EDX
native_004cbe0c:
    FILD dword ptr [EBP + 0x2c]
native_004cbe0f:
    FDIV st(0), ST(1)
native_004cbe11:
    FADD st(0), ST(2)
native_004cbe13:
    FSTP dword ptr [ESP + 0x8c]
native_004cbe1a:
    MOV EAX,dword ptr [ESP + 0x8c]
native_004cbe21:
    FLD dword ptr [ESP + 0x24]
native_004cbe25:
    FST dword ptr [ESP + 0x90]
native_004cbe2c:
    MOV dword ptr [ESP + 0x4c],EAX
native_004cbe30:
    MOV EDX,dword ptr [ESP + 0x90]
native_004cbe37:
    MOV dword ptr [ESP + 0x50],EDX
native_004cbe3b:
    MOV ESI,dword ptr [EBP + 0x2c]
native_004cbe3e:
    INC ESI
native_004cbe3f:
    MOV dword ptr [ESP],ESI
native_004cbe42:
    FILD dword ptr [ESP]
native_004cbe45:
    FDIVRP ST(2), ST(0)
native_004cbe47:
    FXCH ST(2)
native_004cbe49:
    FSUBP ST(1), ST(0)
native_004cbe4b:
    FSTP dword ptr [ESP + 0x84]
native_004cbe52:
    MOV EDI,dword ptr [ESP + 0x84]
native_004cbe59:
    FSTP dword ptr [ESP + 0x88]
native_004cbe60:
    MOV EAX,dword ptr [ESP + 0x88]
native_004cbe67:
    MOV dword ptr [ESP + 0x64],EDI
native_004cbe6b:
    MOV dword ptr [ESP + 0x68],EAX
native_004cbe6f:
    MOV EBX,dword ptr [EBP + 0x4]
native_004cbe72:
    LEA EAX,[EBX + 0x2c]
native_004cbe75:
    MOV ECX,dword ptr [EBX + 0x30]
native_004cbe78:
    MOV dword ptr [ESP + 0x18],EAX
native_004cbe7c:
    LEA EDX,[ECX + 0x2]
native_004cbe7f:
    MOV EAX,dword ptr [EBX + 0x2c]
native_004cbe82:
    CMP EDX,EAX
native_004cbe84:
    JG native_004cbef7
native_004cbe86:
    LEA EAX,[ECX + ECX*0x1]
native_004cbe89:
    ADD EAX,EAX
native_004cbe8b:
    SUB EAX,ECX
native_004cbe8d:
    ADD EAX,EAX
native_004cbe8f:
    ADD EAX,EAX
native_004cbe91:
    ADD EAX,EAX
native_004cbe93:
    ADD EAX,dword ptr [EBX + 0x34]
native_004cbe96:
    MOV EDX,dword ptr [ESP + 0x3c]
native_004cbe9a:
    MOV ESI,dword ptr [ESP + 0x40]
native_004cbe9e:
    MOV dword ptr [EAX],EDX
native_004cbea0:
    MOV EDI,dword ptr [ESP + 0x44]
native_004cbea4:
    MOV EDX,dword ptr [ESP + 0x48]
native_004cbea8:
    MOV dword ptr [EAX + 0x4],ESI
native_004cbeab:
    MOV dword ptr [EAX + 0x8],EDI
native_004cbeae:
    MOV dword ptr [EAX + 0xc],EDX
native_004cbeb1:
    MOV EDX,dword ptr [ESP + 0x4c]
native_004cbeb5:
    MOV dword ptr [EAX + 0x10],EDX
native_004cbeb8:
    MOV EDX,dword ptr [ESP + 0x50]
native_004cbebc:
    MOV dword ptr [EAX + 0x14],EDX
native_004cbebf:
    MOV EDX,dword ptr [ESP + 0x54]
native_004cbec3:
    MOV dword ptr [EAX + 0x18],EDX
native_004cbec6:
    MOV EDX,dword ptr [ESP + 0x58]
native_004cbeca:
    MOV dword ptr [EAX + 0x1c],EDX
native_004cbecd:
    MOV EDX,dword ptr [ESP + 0x5c]
native_004cbed1:
    MOV dword ptr [EAX + 0x20],EDX
native_004cbed4:
    MOV EDX,dword ptr [ESP + 0x60]
native_004cbed8:
    MOV dword ptr [EAX + 0x24],EDX
native_004cbedb:
    MOV EDX,dword ptr [ESP + 0x64]
native_004cbedf:
    MOV dword ptr [EAX + 0x28],EDX
native_004cbee2:
    MOV EDX,dword ptr [ESP + 0x68]
native_004cbee6:
    MOV dword ptr [EAX + 0x2c],EDX
native_004cbee9:
    MOV EDX,dword ptr [EBX + 0x30]
native_004cbeec:
    ADD EDX,0x2
native_004cbeef:
    MOV dword ptr [EBX + 0x30],EDX
native_004cbef2:
    JMP native_004cbfc0
native_004cbef7:
    JLE native_004cbf13
native_004cbef9:
    ADD ECX,0x9
native_004cbefc:
    MOV EAX,0x80000001
native_004cbf01:
    IMUL ECX
native_004cbf03:
    ADD EDX,ECX
native_004cbf05:
    SAR EDX,0x2
native_004cbf08:
    SAR ECX,0x1f
native_004cbf0b:
    SUB EDX,ECX
native_004cbf0d:
    ADD EDX,EDX
native_004cbf0f:
    ADD EDX,EDX
native_004cbf11:
    ADD EDX,EDX
native_004cbf13:
    MOV ESI,dword ptr [EBX + 0x38]
native_004cbf16:
    LEA EAX,[EDX + EDX*0x1]
native_004cbf19:
    ADD EAX,EAX
native_004cbf1b:
    SUB EAX,EDX
native_004cbf1d:
    ADD EAX,EAX
native_004cbf1f:
    ADD EAX,EAX
native_004cbf21:
    ADD EAX,EAX
native_004cbf23:
    MOV EDX,dword ptr [ESI]
native_004cbf25:
    MOV ECX,ESI
native_004cbf27:
    PUSH EAX
native_004cbf28:
    PUSH dword ptr [EBX + 0x34]
native_004cbf2b:
    CALL dword ptr [EDX + 0x20]
native_004cbf2e:
    MOV EDI,EAX
native_004cbf30:
    MOV EDX,dword ptr [ESI]
native_004cbf32:
    MOV ECX,ESI
native_004cbf34:
    PUSH EDI
native_004cbf35:
    CALL dword ptr [EDX + 0x8]
native_004cbf38:
    MOV EDX,EAX
native_004cbf3a:
    TEST EDI,EDI
native_004cbf3c:
    JZ native_004cc253
native_004cbf42:
    MOV EAX,0xaaaaaaab
native_004cbf47:
    MUL EDX
native_004cbf49:
    SHR EDX,0x4
native_004cbf4c:
    MOV dword ptr [EBX + 0x2c],EDX
native_004cbf4f:
    MOV EDX,dword ptr [EBX + 0x30]
native_004cbf52:
    MOV dword ptr [EBX + 0x34],EDI
native_004cbf55:
    LEA ECX,[EDX + EDX*0x1]
native_004cbf58:
    ADD ECX,ECX
native_004cbf5a:
    SUB ECX,EDX
native_004cbf5c:
    ADD ECX,ECX
native_004cbf5e:
    ADD ECX,ECX
native_004cbf60:
    ADD ECX,ECX
native_004cbf62:
    ADD ECX,EDI
native_004cbf64:
    MOV EAX,dword ptr [ESP + 0x3c]
native_004cbf68:
    MOV EDX,dword ptr [ESP + 0x40]
native_004cbf6c:
    MOV dword ptr [ECX],EAX
native_004cbf6e:
    MOV ESI,dword ptr [ESP + 0x44]
native_004cbf72:
    MOV EDI,dword ptr [ESP + 0x48]
native_004cbf76:
    MOV dword ptr [ECX + 0x4],EDX
native_004cbf79:
    MOV EAX,dword ptr [ESP + 0x4c]
native_004cbf7d:
    MOV dword ptr [ECX + 0x8],ESI
native_004cbf80:
    MOV dword ptr [ECX + 0xc],EDI
native_004cbf83:
    MOV dword ptr [ECX + 0x10],EAX
native_004cbf86:
    MOV EAX,dword ptr [ESP + 0x50]
native_004cbf8a:
    MOV dword ptr [ECX + 0x14],EAX
native_004cbf8d:
    MOV EAX,dword ptr [ESP + 0x54]
native_004cbf91:
    MOV dword ptr [ECX + 0x18],EAX
native_004cbf94:
    MOV EAX,dword ptr [ESP + 0x58]
native_004cbf98:
    MOV dword ptr [ECX + 0x1c],EAX
native_004cbf9b:
    MOV EAX,dword ptr [ESP + 0x5c]
native_004cbf9f:
    MOV dword ptr [ECX + 0x20],EAX
native_004cbfa2:
    MOV EAX,dword ptr [ESP + 0x60]
native_004cbfa6:
    MOV dword ptr [ECX + 0x24],EAX
native_004cbfa9:
    MOV EAX,dword ptr [ESP + 0x64]
native_004cbfad:
    MOV dword ptr [ECX + 0x28],EAX
native_004cbfb0:
    MOV EAX,dword ptr [ESP + 0x68]
native_004cbfb4:
    MOV dword ptr [ECX + 0x2c],EAX
native_004cbfb7:
    MOV EDX,dword ptr [EBX + 0x30]
native_004cbfba:
    ADD EDX,0x2
native_004cbfbd:
    MOV dword ptr [EBX + 0x30],EDX
native_004cbfc0:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a28]
    MOV EAX,[EDX]
    POP EDX
native_004cbfc5:
    ADD EAX,0x2
native_004cbfc8:
    CMP EDX,0x2
native_004cbfcb:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a28]
    MOV [EDX],EAX
    POP EDX
native_004cbfd0:
    JLE native_004cc0a9
native_004cbfd6:
    LEA EAX,[EBX + 0x3c]
native_004cbfd9:
    MOV ESI,dword ptr [EBX + 0x4c]
native_004cbfdc:
    CMP ESI,dword ptr [EBX + 0x40]
native_004cbfdf:
    JNZ native_004cc0a3
native_004cbfe5:
    ADD EDX,-0x4
native_004cbfe8:
    XOR ESI,ESI
native_004cbfea:
    MOV dword ptr [ESP + 0x1c],EDX
native_004cbfee:
    MOV dword ptr [ESP + 0x18],EAX
native_004cbff2:
    MOV dword ptr [ESP + 0x8],EBP
native_004cbff6:
    MOVZX EAX,word ptr [ESI + wheelIndexPattern]
native_004cbffd:
    ADD ESI,0x2
native_004cc000:
    ADD EAX,dword ptr [ESP + 0x1c]
native_004cc004:
    MOV dword ptr [ESP + 0x38],EAX
native_004cc008:
    MOV ECX,dword ptr [EBX + 0x40]
native_004cc00b:
    LEA EAX,[ECX + 0x1]
native_004cc00e:
    MOV EDX,dword ptr [EBX + 0x3c]
native_004cc011:
    CMP EAX,EDX
native_004cc013:
    JG native_004cc02b
native_004cc015:
    ADD ECX,ECX
native_004cc017:
    ADD ECX,ECX
native_004cc019:
    ADD ECX,dword ptr [EBX + 0x44]
native_004cc01c:
    MOV EAX,dword ptr [ESP + 0x38]
native_004cc020:
    MOV dword ptr [ECX],EAX
native_004cc022:
    MOV EAX,dword ptr [EBX + 0x40]
native_004cc025:
    INC EAX
native_004cc026:
    MOV dword ptr [EBX + 0x40],EAX
native_004cc029:
    JMP native_004cc093
native_004cc02b:
    JLE native_004cc04e
native_004cc02d:
    ADD ECX,0x30
native_004cc030:
    MOV EAX,0x2aaaaaab
native_004cc035:
    IMUL ECX
native_004cc037:
    SAR EDX,0x3
native_004cc03a:
    SAR ECX,0x1f
native_004cc03d:
    SUB EDX,ECX
native_004cc03f:
    LEA EAX,[EDX + EDX*0x1]
native_004cc042:
    ADD EAX,EAX
native_004cc044:
    SUB EAX,EDX
native_004cc046:
    ADD EAX,EAX
native_004cc048:
    ADD EAX,EAX
native_004cc04a:
    ADD EAX,EAX
native_004cc04c:
    ADD EAX,EAX
native_004cc04e:
    MOV EBP,dword ptr [EBX + 0x48]
native_004cc051:
    ADD EAX,EAX
native_004cc053:
    ADD EAX,EAX
native_004cc055:
    MOV EDX,dword ptr [EBP]
native_004cc058:
    MOV ECX,EBP
native_004cc05a:
    PUSH EAX
native_004cc05b:
    PUSH dword ptr [EBX + 0x44]
native_004cc05e:
    CALL dword ptr [EDX + 0x20]
native_004cc061:
    MOV EDI,EAX
native_004cc063:
    MOV EDX,dword ptr [EBP]
native_004cc066:
    MOV ECX,EBP
native_004cc068:
    PUSH EDI
native_004cc069:
    CALL dword ptr [EDX + 0x8]
native_004cc06c:
    TEST EDI,EDI
native_004cc06e:
    JZ native_004cc22d
native_004cc074:
    SHR EAX,0x2
native_004cc077:
    MOV EDX,dword ptr [EBX + 0x40]
native_004cc07a:
    MOV dword ptr [EBX + 0x3c],EAX
native_004cc07d:
    MOV dword ptr [EBX + 0x44],EDI
native_004cc080:
    ADD EDX,EDX
native_004cc082:
    ADD EDX,EDX
native_004cc084:
    ADD EDX,EDI
native_004cc086:
    MOV EAX,dword ptr [ESP + 0x38]
native_004cc08a:
    MOV dword ptr [EDX],EAX
native_004cc08c:
    MOV EDX,dword ptr [EBX + 0x40]
native_004cc08f:
    INC EDX
native_004cc090:
    MOV dword ptr [EBX + 0x40],EDX
native_004cc093:
    CMP ESI,0xc
native_004cc096:
    JL native_004cbff6
native_004cc09c:
    MOV EBP,dword ptr [ESP + 0x8]
native_004cc0a0:
    MOV ESI,dword ptr [EBX + 0x4c]
native_004cc0a3:
    ADD ESI,0x6
native_004cc0a6:
    MOV dword ptr [EBX + 0x4c],ESI
native_004cc0a9:
    FLD dword ptr [ESP + 0x3c]
native_004cc0ad:
    FLD dword ptr [EBX + 0x4]
native_004cc0b0:
    FCOM ST(1)
native_004cc0b2:
    FNSTSW AX
native_004cc0b4:
    SAHF
native_004cc0b5:
    JA native_004cc0b9
native_004cc0b7:
    FST ST(1)
native_004cc0b9:
    FSTP ST(0)
native_004cc0bb:
    FST dword ptr [EBX + 0x4]
native_004cc0be:
    FLD dword ptr [ESP + 0x3c]
native_004cc0c2:
    FLD dword ptr [EBX + 0x10]
native_004cc0c5:
    FCOM ST(1)
native_004cc0c7:
    FNSTSW AX
native_004cc0c9:
    SAHF
native_004cc0ca:
    JC native_004cc0ce
native_004cc0cc:
    FST ST(1)
native_004cc0ce:
    FSTP ST(0)
native_004cc0d0:
    FST dword ptr [EBX + 0x10]
native_004cc0d3:
    FLD dword ptr [ESP + 0x40]
native_004cc0d7:
    FLD dword ptr [EBX + 0x8]
native_004cc0da:
    FCOM ST(1)
native_004cc0dc:
    FNSTSW AX
native_004cc0de:
    SAHF
native_004cc0df:
    JA native_004cc0e3
native_004cc0e1:
    FST ST(1)
native_004cc0e3:
    FSTP ST(0)
native_004cc0e5:
    FST dword ptr [EBX + 0x8]
native_004cc0e8:
    FLD dword ptr [ESP + 0x40]
native_004cc0ec:
    FLD dword ptr [EBX + 0x14]
native_004cc0ef:
    FCOM ST(1)
native_004cc0f1:
    FNSTSW AX
native_004cc0f3:
    SAHF
native_004cc0f4:
    JC native_004cc0f8
native_004cc0f6:
    FST ST(1)
native_004cc0f8:
    FSTP ST(0)
native_004cc0fa:
    FST dword ptr [EBX + 0x14]
native_004cc0fd:
    FLD dword ptr [ESP + 0x44]
native_004cc101:
    FLD dword ptr [EBX + 0xc]
native_004cc104:
    FCOM ST(1)
native_004cc106:
    FNSTSW AX
native_004cc108:
    SAHF
native_004cc109:
    JA native_004cc10d
native_004cc10b:
    FST ST(1)
native_004cc10d:
    FSTP ST(0)
native_004cc10f:
    FST dword ptr [EBX + 0xc]
native_004cc112:
    FLD dword ptr [ESP + 0x44]
native_004cc116:
    FLD dword ptr [EBX + 0x18]
native_004cc119:
    FCOM ST(1)
native_004cc11b:
    FNSTSW AX
native_004cc11d:
    SAHF
native_004cc11e:
    JC native_004cc122
native_004cc120:
    FST ST(1)
native_004cc122:
    FSTP ST(0)
native_004cc124:
    FST dword ptr [ESP + 0x20]
native_004cc128:
    FSTP dword ptr [EBX + 0x18]
native_004cc12b:
    FLD dword ptr [ESP + 0x54]
native_004cc12f:
    FCOM ST(5)
native_004cc131:
    FNSTSW AX
native_004cc133:
    SAHF
native_004cc134:
    FXCH ST(5)
native_004cc136:
    JC native_004cc13a
native_004cc138:
    FST ST(5)
native_004cc13a:
    FSTP ST(0)
native_004cc13c:
    FXCH ST(4)
native_004cc13e:
    FST dword ptr [EBX + 0x4]
native_004cc141:
    FLD dword ptr [ESP + 0x54]
native_004cc145:
    FCOM ST(4)
native_004cc147:
    FNSTSW AX
native_004cc149:
    SAHF
native_004cc14a:
    FXCH ST(4)
native_004cc14c:
    JA native_004cc150
native_004cc14e:
    FST ST(4)
native_004cc150:
    FSTP ST(0)
native_004cc152:
    FXCH ST(3)
native_004cc154:
    FST dword ptr [EBX + 0x10]
native_004cc157:
    FLD dword ptr [ESP + 0x58]
native_004cc15b:
    FCOM ST(3)
native_004cc15d:
    FNSTSW AX
native_004cc15f:
    SAHF
native_004cc160:
    FXCH ST(3)
native_004cc162:
    JC native_004cc166
native_004cc164:
    FST ST(3)
native_004cc166:
    FSTP ST(0)
native_004cc168:
    FADD st(0), ST(3)
native_004cc16a:
    FXCH ST(2)
native_004cc16c:
    FST dword ptr [EBX + 0x8]
native_004cc16f:
    FLD dword ptr [ESP + 0x58]
native_004cc173:
    FCOM ST(2)
native_004cc175:
    FNSTSW AX
native_004cc177:
    SAHF
native_004cc178:
    FXCH ST(2)
native_004cc17a:
    JA native_004cc17e
native_004cc17c:
    FST ST(2)
native_004cc17e:
    FSTP ST(0)
native_004cc180:
    FXCH ST(1)
native_004cc182:
    FST dword ptr [EBX + 0x14]
native_004cc185:
    FLD dword ptr [ESP + 0x5c]
native_004cc189:
    FCOM ST(5)
native_004cc18b:
    FNSTSW AX
native_004cc18d:
    SAHF
native_004cc18e:
    FXCH ST(5)
native_004cc190:
    JC native_004cc194
native_004cc192:
    FST ST(5)
native_004cc194:
    FSTP ST(0)
native_004cc196:
    FADD st(0), ST(1)
native_004cc198:
    FXCH ST(4)
native_004cc19a:
    FST dword ptr [EBX + 0xc]
native_004cc19d:
    FLD dword ptr [ESP + 0x5c]
native_004cc1a1:
    FLD dword ptr [ESP + 0x20]
native_004cc1a5:
    FCOM ST(1)
native_004cc1a7:
    FNSTSW AX
native_004cc1a9:
    SAHF
native_004cc1aa:
    JC native_004cc1ae
native_004cc1ac:
    FST ST(1)
native_004cc1ae:
    FSTP ST(0)
native_004cc1b0:
    FST dword ptr [EBX + 0x18]
native_004cc1b3:
    FADD st(0), ST(1)
native_004cc1b5:
    FXCH ST(3)
native_004cc1b7:
    FDIV dword ptr [wheelConstant008fb930]
native_004cc1bd:
    FXCH ST(5)
native_004cc1bf:
    FDIV dword ptr [wheelConstant008fb930]
native_004cc1c5:
    FXCH ST(4)
native_004cc1c7:
    FSUB st(0), ST(5)
native_004cc1c9:
    FXCH ST(2)
native_004cc1cb:
    FSUB st(0), ST(4)
native_004cc1cd:
    FXCH ST(3)
native_004cc1cf:
    FDIV dword ptr [wheelConstant008fb930]
native_004cc1d5:
    FSUB ST(1), ST(0)
native_004cc1d7:
    FXCH ST(2)
native_004cc1d9:
    FMUL st(0), ST(0)
native_004cc1db:
    FXCH ST(5)
native_004cc1dd:
    FSTP dword ptr [EBX + 0x1c]
native_004cc1e0:
    FXCH ST(2)
native_004cc1e2:
    FMUL st(0), ST(0)
native_004cc1e4:
    FADDP ST(4), ST(0)
native_004cc1e6:
    FXCH ST(2)
native_004cc1e8:
    FSTP dword ptr [EBX + 0x20]
native_004cc1eb:
    FMUL st(0), ST(0)
native_004cc1ed:
    FADDP ST(2), ST(0)
native_004cc1ef:
    FSTP dword ptr [EBX + 0x24]
native_004cc1f2:
    FSQRT
native_004cc1f4:
    FSTP dword ptr [EBX + 0x28]
native_004cc1f7:
    FLD dword ptr [ESP + 0xc]
native_004cc1fb:
    FSTP dword ptr [EBP + 0x8]
native_004cc1fe:
    FLD dword ptr [ESP + 0x10]
native_004cc202:
    FSTP dword ptr [EBP + 0xc]
native_004cc205:
    FLD dword ptr [ESP + 0x14]
native_004cc209:
    FSTP dword ptr [EBP + 0x10]
native_004cc20c:
    FLD dword ptr [wheelConstant008fb924]
native_004cc212:
    MOV EAX,dword ptr [EBP + 0x4]
native_004cc215:
    MOV byte ptr [EAX],0x0
native_004cc218:
    MOV dword ptr [EBP + 0x4],0x0
native_004cc21f:
    FSTP dword ptr [EBP + 0x34]
native_004cc222:
    ADD ESP,0xa0
native_004cc228:
    POP EBX
native_004cc229:
    POP EBP
native_004cc22a:
    POP ESI
native_004cc22b:
    POP EDI
native_004cc22c:
    RET
native_004cc22d:
    LEA ECX,[EBX + 0x44]
native_004cc230:
    LEA EBP,[EBX + 0x40]
native_004cc233:
    LEA EAX,[ESP + 0x38]
native_004cc237:
    PUSH 0x30
native_004cc239:
    PUSH EAX
native_004cc23a:
    PUSH 0x4
native_004cc23c:
    PUSH 0x1
native_004cc23e:
    PUSH dword ptr [EBX + 0x40]
native_004cc241:
    PUSH dword ptr [EBX + 0x48]
native_004cc244:
    PUSH EBP
native_004cc245:
    MOV EDX,dword ptr [ESP + 0x34]
native_004cc249:
    CALL wheelInsertArray
native_004cc24e:
    JMP native_004cc093
native_004cc253:
    LEA ECX,[EBX + 0x34]
native_004cc256:
    LEA ESI,[EBX + 0x30]
native_004cc259:
    LEA EAX,[ESP + 0x3c]
native_004cc25d:
    PUSH 0x8
native_004cc25f:
    PUSH EAX
native_004cc260:
    PUSH 0x18
native_004cc262:
    PUSH 0x2
native_004cc264:
    PUSH dword ptr [EBX + 0x30]
native_004cc267:
    PUSH dword ptr [EBX + 0x38]
native_004cc26a:
    PUSH ESI
native_004cc26b:
    MOV EDX,dword ptr [ESP + 0x34]
native_004cc26f:
    CALL wheelInsertArray
native_004cc274:
    MOV EDX,dword ptr [EBX + 0x30]
native_004cc277:
    JMP native_004cbfc0
native_004cc27c:
    FSTP ST(3)
native_004cc27e:
    FSTP ST(0)
native_004cc280:
    FLD ST(3)
native_004cc282:
    FXCH ST(4)
native_004cc284:
    FST dword ptr [ESP + 0x30]
native_004cc288:
    FXCH ST(2)
native_004cc28a:
    FXCH ST(4)
native_004cc28c:
    FXCH ST(2)
native_004cc28e:
    JMP native_004cbc8f
native_004cc293:
    FLD dword ptr [wheelConstant008fb924]
native_004cc299:
    FSTP dword ptr [ESP + 0x2c]
native_004cc29d:
    FLD dword ptr [wheelConstant008fb924]
native_004cc2a3:
    FSTP dword ptr [ESP + 0x30]
native_004cc2a7:
    FLD dword ptr [wheelConstant008fb924]
native_004cc2ad:
    FSTP dword ptr [ESP + 0x28]
native_004cc2b1:
    JMP native_004cbb9c
