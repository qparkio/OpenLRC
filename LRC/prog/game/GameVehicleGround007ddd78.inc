// Complete native007ddd78 from output/garage_physics_trace_dependencies.
// Local compiled source; no original executable addresses or callbacks.
    native_007ddd78:
        PUSH EDI
    native_007ddd79:
        PUSH ESI
    native_007ddd7a:
        PUSH EBP
    native_007ddd7b:
        PUSH EBX
    native_007ddd7c:
        SUB ESP,0x58
    native_007ddd7f:
        MOV EDI,ECX
    native_007ddd81:
        MOV ESI,dword ptr [ESP + 0x6c]
    native_007ddd85:
        MOV EBP,dword ptr [ESP + 0x78]
    native_007ddd89:
        FLD dword ptr [EBP]
    native_007ddd8c:
        FSUB dword ptr [ESI]
    native_007ddd8e:
        FLD dword ptr [EBP + 0x4]
    native_007ddd91:
        FLD ST(1)
    native_007ddd93:
        FMUL st(0), ST(0)
    native_007ddd95:
        FXCH ST(1)
    native_007ddd97:
        FSUB dword ptr [ESI + 0x4]
    native_007ddd9a:
        FLD ST(0)
    native_007ddd9c:
        FMUL st(0), ST(0)
    native_007ddd9e:
        FLD dword ptr [EBP + 0x8]
    native_007ddda1:
        FXCH ST(1)
    native_007ddda3:
        FADDP ST(3), ST(0)
    native_007ddda5:
        FSUB dword ptr [ESI + 0x8]
    native_007ddda8:
        FLD ST(0)
    native_007dddaa:
        FMUL st(0), ST(0)
    native_007dddac:
        FADDP ST(3), ST(0)
    native_007dddae:
        FXCH ST(2)
    native_007dddb0:
        FSUB dword ptr [EBP + 0xc]
    native_007dddb3:
        FLD dword ptr [groundFloat00925dc8]
    native_007dddb9:
        FCOM ST(1)
    native_007dddbb:
        FNSTSW AX
    native_007dddbd:
        SAHF
    native_007dddbe:
        JBE native_007dddcc
    native_007dddc0:
        FSTP ST(0)
    native_007dddc2:
        FSTP ST(1)
    native_007dddc4:
        FSTP ST(1)
    native_007dddc6:
        FSTP ST(0)
    native_007dddc8:
        FSTP ST(0)
    native_007dddca:
        JMP native_007dde02
    native_007dddcc:
        MOV EDX,dword ptr [ESP + 0x70]
    native_007dddd0:
        FXCH ST(4)
    native_007dddd2:
        FMUL dword ptr [EDX]
    native_007dddd4:
        FXCH ST(2)
    native_007dddd6:
        FMUL dword ptr [EDX + 0x4]
    native_007dddd9:
        FADDP ST(2), ST(0)
    native_007ddddb:
        FXCH ST(2)
    native_007ddddd:
        FMUL dword ptr [EDX + 0x8]
    native_007ddde0:
        FADDP ST(1), ST(0)
    native_007ddde2:
        FCOM ST(2)
    native_007ddde4:
        FNSTSW AX
    native_007ddde6:
        SAHF
    native_007ddde7:
        JC native_007dddf8
    native_007ddde9:
        FMUL st(0), ST(0)
    native_007dddeb:
        FSUBRP ST(1), ST(0)
    native_007ddded:
        FCOMPP
    native_007dddef:
        FNSTSW AX
    native_007dddf1:
        SAHF
    native_007dddf2:
        JNC native_007dde02
    native_007dddf4:
        XOR EAX,EAX
    native_007dddf6:
        JMP native_007dde07
    native_007dddf8:
        FSTP ST(2)
    native_007dddfa:
        FSTP ST(0)
    native_007dddfc:
        FSTP ST(0)
    native_007dddfe:
        XOR EAX,EAX
    native_007dde00:
        JMP native_007dde07
    native_007dde02:
        MOV EAX,0x1
    native_007dde07:
        TEST EAX,EAX
    native_007dde09:
        JZ native_007ddebb
    native_007dde0f:
        MOV EAX,dword ptr [EBP + 0x10]
    native_007dde12:
        TEST EAX,EAX
    native_007dde14:
        JNZ native_007dde7e
    native_007dde16:
        MOV EDX,0xffffffff
    native_007dde1b:
        MOV EBX,dword ptr [EBP + 0x14]
    native_007dde1e:
        MOV EAX,dword ptr [EBP + 0x18]
    native_007dde21:
        CMP EBX,EAX
    native_007dde23:
        JNC native_007dde72
    native_007dde25:
        FLDZ
    native_007dde27:
        FLDZ
    native_007dde29:
        MOV dword ptr [ESP + 0x4],EDX
    native_007dde2d:
        MOV dword ptr [ESP + 0x48],EAX
    native_007dde31:
        MOV dword ptr [ESP + 0x4c],EDI
    native_007dde35:
        FXCH ST(1)
    native_007dde37:
        FSTP dword ptr [ESP + 0x8]
    native_007dde3b:
        FSTP dword ptr [ESP + 0xc]
    native_007dde3f:
        MOV EBP,dword ptr [EBX]
    native_007dde41:
        AND EBP,0xffffff
    native_007dde47:
        MOV EAX,EBP
    native_007dde49:
        SAR EAX,0x5
    native_007dde4c:
        MOV EDX,dword ptr [ESP + 0x4c]
    native_007dde50:
        MOV EDI,dword ptr [EDX + 0x1c]
    native_007dde53:
        MOV ESI,dword ptr [EDI + EAX*0x4]
    native_007dde56:
        MOV ECX,EBP
    native_007dde58:
        MOV EDX,0x1
    native_007dde5d:
        SHL EDX,CL
    native_007dde5f:
        TEST EDX,ESI
    native_007dde61:
        JZ native_007ddeca
    native_007dde63:
        ADD EBX,0x4
    native_007dde66:
        MOV EAX,dword ptr [ESP + 0x48]
    native_007dde6a:
        CMP EBX,EAX
    native_007dde6c:
        JC native_007dde3f
    native_007dde6e:
        MOV EDX,dword ptr [ESP + 0x4]
    native_007dde72:
        MOV EAX,EDX
    native_007dde74:
        ADD ESP,0x58
    native_007dde77:
        POP EBX
    native_007dde78:
        POP EBP
    native_007dde79:
        POP ESI
    native_007dde7a:
        POP EDI
    native_007dde7b:
        RET 0x10
    native_007dde7e:
        PUSH EAX
    native_007dde7f:
        MOV EAX,dword ptr [ESP + 0x78]
    native_007dde83:
        MOV ECX,EDI
    native_007dde85:
        PUSH EAX
    native_007dde86:
        MOV EDX,dword ptr [ESP + 0x78]
    native_007dde8a:
        PUSH EDX
    native_007dde8b:
        PUSH ESI
    native_007dde8c:
        CALL groundHierarchyTrace
    native_007dde91:
        MOV EBX,EAX
    native_007dde93:
        PUSH dword ptr [EBP + 0x14]
    native_007dde96:
        MOV EDX,dword ptr [ESP + 0x78]
    native_007dde9a:
        MOV ECX,EDI
    native_007dde9c:
        PUSH EDX
    native_007dde9d:
        MOV EBP,dword ptr [ESP + 0x78]
    native_007ddea1:
        PUSH EBP
    native_007ddea2:
        PUSH ESI
    native_007ddea3:
        CALL groundHierarchyTrace
    native_007ddea8:
        CMP EAX,-0x1
    native_007ddeab:
        JZ native_007de5ea
    native_007ddeb1:
        ADD ESP,0x58
    native_007ddeb4:
        POP EBX
    native_007ddeb5:
        POP EBP
    native_007ddeb6:
        POP ESI
    native_007ddeb7:
        POP EDI
    native_007ddeb8:
        RET 0x10
    native_007ddebb:
        MOV EAX,0xffffffff
    native_007ddec0:
        ADD ESP,0x58
    native_007ddec3:
        POP EBX
    native_007ddec4:
        POP EBP
    native_007ddec5:
        POP ESI
    native_007ddec6:
        POP EDI
    native_007ddec7:
        RET 0x10
    native_007ddeca:
        OR ESI,EDX
    native_007ddecc:
        MOV dword ptr [EDI + EAX*0x4],ESI
    native_007ddecf:
        MOV ESI,dword ptr [ESP + 0x4c]
    native_007dded3:
        MOV EDX,dword ptr [ESI + 0x24]
    native_007dded6:
        CMP EBP,EDX
    native_007dded8:
        JGE native_007ddedc
    native_007ddeda:
        MOV EDX,EBP
    native_007ddedc:
        MOV EAX,dword ptr [ESI + 0x28]
    native_007ddedf:
        CMP EBP,EAX
    native_007ddee1:
        MOV dword ptr [ESI + 0x24],EDX
    native_007ddee4:
        JLE native_007ddee8
    native_007ddee6:
        MOV EAX,EBP
    native_007ddee8:
        MOV dword ptr [ESI + 0x28],EAX
    native_007ddeeb:
        MOVZX EDX,byte ptr [EBX + 0x3]
    native_007ddeef:
        TEST dword ptr [ESI + 0x10],EDX
    native_007ddef2:
        JNZ native_007dde63
    native_007ddef8:
        MOV EAX,ESI
    native_007ddefa:
        TEST dword ptr [EAX + 0xc],EDX
    native_007ddefd:
        JZ native_007dde63
    native_007ddf03:
        LEA EDI,[EBP + EBP*0x1]
    native_007ddf07:
        ADD EDI,EDI
    native_007ddf09:
        LEA ESI,[EDI + EDI*0x1]
    native_007ddf0c:
        ADD ESI,ESI
    native_007ddf0e:
        ADD ESI,ESI
    native_007ddf10:
        SUB ESI,EDI
    native_007ddf12:
        MOV EDI,dword ptr [EAX + 0x8c]
    native_007ddf18:
        MOV EAX,dword ptr [ESP + 0x6c]
    native_007ddf1c:
        FLD dword ptr [EAX]
    native_007ddf1e:
        FST dword ptr [ESP + 0x44]
    native_007ddf22:
        FLD dword ptr [EDI + ESI*0x1 + 0xc]
    native_007ddf26:
        FSUBRP ST(1), ST(0)
    native_007ddf28:
        FLD dword ptr [EAX + 0x4]
    native_007ddf2b:
        FST dword ptr [ESP + 0x3c]
    native_007ddf2f:
        FLD dword ptr [EDI + ESI*0x1 + 0x10]
    native_007ddf33:
        FSUBRP ST(1), ST(0)
    native_007ddf35:
        FLD ST(0)
    native_007ddf37:
        FLD dword ptr [EAX + 0x8]
    native_007ddf3a:
        FXCH ST(1)
    native_007ddf3c:
        FMUL st(0), ST(0)
    native_007ddf3e:
        FXCH ST(1)
    native_007ddf40:
        FST dword ptr [ESP + 0x40]
    native_007ddf44:
        FLD dword ptr [EDI + ESI*0x1 + 0x14]
    native_007ddf48:
        FSUBRP ST(1), ST(0)
    native_007ddf4a:
        FLD ST(3)
    native_007ddf4c:
        FMUL st(0), ST(0)
    native_007ddf4e:
        FADDP ST(2), ST(0)
    native_007ddf50:
        FLD ST(0)
    native_007ddf52:
        FMUL st(0), ST(0)
    native_007ddf54:
        FADDP ST(2), ST(0)
    native_007ddf56:
        FXCH ST(1)
    native_007ddf58:
        FSUB dword ptr [EDI + ESI*0x1 + 0x18]
    native_007ddf5c:
        FLD dword ptr [groundFloat00925dc8]
    native_007ddf62:
        FCOM ST(1)
    native_007ddf64:
        FNSTSW AX
    native_007ddf66:
        SAHF
    native_007ddf67:
        JBE native_007ddf75
    native_007ddf69:
        FSTP ST(3)
    native_007ddf6b:
        FSTP ST(3)
    native_007ddf6d:
        FSTP ST(0)
    native_007ddf6f:
        FSTP ST(1)
    native_007ddf71:
        FSTP ST(0)
    native_007ddf73:
        JMP native_007ddfad
    native_007ddf75:
        MOV ESI,dword ptr [ESP + 0x70]
    native_007ddf79:
        FXCH ST(4)
    native_007ddf7b:
        FMUL dword ptr [ESI]
    native_007ddf7d:
        FXCH ST(3)
    native_007ddf7f:
        FMUL dword ptr [ESI + 0x4]
    native_007ddf82:
        FADDP ST(3), ST(0)
    native_007ddf84:
        FXCH ST(1)
    native_007ddf86:
        FMUL dword ptr [ESI + 0x8]
    native_007ddf89:
        FADDP ST(2), ST(0)
    native_007ddf8b:
        FXCH ST(1)
    native_007ddf8d:
        FCOM ST(2)
    native_007ddf8f:
        FNSTSW AX
    native_007ddf91:
        SAHF
    native_007ddf92:
        JC native_007ddfa3
    native_007ddf94:
        FMUL st(0), ST(0)
    native_007ddf96:
        FSUBRP ST(1), ST(0)
    native_007ddf98:
        FCOMPP
    native_007ddf9a:
        FNSTSW AX
    native_007ddf9c:
        SAHF
    native_007ddf9d:
        JNC native_007ddfad
    native_007ddf9f:
        XOR EAX,EAX
    native_007ddfa1:
        JMP native_007ddfb2
    native_007ddfa3:
        FSTP ST(0)
    native_007ddfa5:
        FSTP ST(0)
    native_007ddfa7:
        FSTP ST(0)
    native_007ddfa9:
        XOR EAX,EAX
    native_007ddfab:
        JMP native_007ddfb2
    native_007ddfad:
        MOV EAX,0x1
    native_007ddfb2:
        TEST EAX,EAX
    native_007ddfb4:
        JZ native_007dde63
    native_007ddfba:
        MOV dword ptr [ESP + 0x50],EBX
    native_007ddfbe:
        LEA ESI,[EBP + EBP*0x1]
    native_007ddfc2:
        ADD ESI,ESI
    native_007ddfc4:
        MOV dword ptr [ESP + 0x54],EBP
    native_007ddfc8:
        LEA EBP,[ESI + ESI*0x1]
    native_007ddfcb:
        ADD EBP,ESI
    native_007ddfcd:
        MOV EDI,dword ptr [ESP + 0x4c]
    native_007ddfd1:
        MOV EBX,dword ptr [EDI + 0x84]
    native_007ddfd7:
        MOV ESI,dword ptr [EBX + EBP*0x1]
    native_007ddfda:
        MOV ECX,dword ptr [EDI + 0x7c]
    native_007ddfdd:
        ADD ESI,ESI
    native_007ddfdf:
        ADD ESI,ESI
    native_007ddfe1:
        LEA EAX,[ESI + ESI*0x1]
    native_007ddfe4:
        ADD EAX,ESI
    native_007ddfe6:
        MOV ESI,dword ptr [EBX + EBP*0x1 + 0x4]
    native_007ddfea:
        ADD ESI,ESI
    native_007ddfec:
        ADD ESI,ESI
    native_007ddfee:
        LEA EDI,[ESI + ESI*0x1]
    native_007ddff1:
        ADD EDI,ESI
    native_007ddff3:
        AND EDX,0x3
    native_007ddff6:
        FLD dword ptr [ECX + EAX*0x1]
    native_007ddff9:
        FST dword ptr [ESP + 0x30]
    native_007ddffd:
        FLD dword ptr [ECX + EDI*0x1]
    native_007de000:
        FSUB st(0), ST(1)
    native_007de002:
        FSTP dword ptr [ESP + 0x14]
    native_007de006:
        FLD dword ptr [ECX + EAX*0x1 + 0x4]
    native_007de00a:
        FST dword ptr [ESP + 0x2c]
    native_007de00e:
        FLD dword ptr [ECX + EDI*0x1 + 0x4]
    native_007de012:
        FSUB st(0), ST(1)
    native_007de014:
        FSTP dword ptr [ESP + 0x10]
    native_007de018:
        FLD dword ptr [ECX + EAX*0x1 + 0x8]
    native_007de01c:
        MOV EAX,dword ptr [EBX + EBP*0x1 + 0x8]
    native_007de020:
        ADD EAX,EAX
    native_007de022:
        FST dword ptr [ESP + 0x18]
    native_007de026:
        ADD EAX,EAX
    native_007de028:
        LEA EBX,[EAX + EAX*0x1]
    native_007de02b:
        FLD dword ptr [ECX + EDI*0x1 + 0x8]
    native_007de02f:
        FSUB st(0), ST(1)
    native_007de031:
        ADD EBX,EAX
    native_007de033:
        FSTP dword ptr [ESP + 0x38]
    native_007de037:
        CMP EDX,0x3
    native_007de03a:
        MOV EBP,dword ptr [ESP + 0x54]
    native_007de03e:
        FLD dword ptr [ECX + EBX*0x1]
    native_007de041:
        FSUBRP ST(3), ST(0)
    native_007de043:
        FXCH ST(2)
    native_007de045:
        FSTP dword ptr [ESP + 0x20]
    native_007de049:
        FLD dword ptr [ECX + EBX*0x1 + 0x4]
    native_007de04d:
        FSUBRP ST(1), ST(0)
    native_007de04f:
        FSTP dword ptr [ESP + 0x24]
    native_007de053:
        FLD dword ptr [ECX + EBX*0x1 + 0x8]
    native_007de057:
        FSUBRP ST(1), ST(0)
    native_007de059:
        MOV EBX,dword ptr [ESP + 0x50]
    native_007de05d:
        FSTP dword ptr [ESP + 0x34]
    native_007de061:
        JZ native_007de420
    native_007de067:
        CMP EDX,0x2
    native_007de06a:
        JZ native_007de253
    native_007de070:
        MOV EDX,dword ptr [ESP + 0x70]
    native_007de074:
        FLD dword ptr [EDX + 0x8]
    native_007de077:
        FLD ST(0)
    native_007de079:
        FCHS
    native_007de07b:
        FLD dword ptr [EDX + 0x4]
    native_007de07e:
        FLD dword ptr [ESP + 0x24]
    native_007de082:
        FMUL ST(2), ST(0)
    native_007de084:
        FLD dword ptr [ESP + 0x34]
    native_007de088:
        FLD ST(0)
    native_007de08a:
        FMUL st(0), ST(3)
    native_007de08c:
        FADDP ST(4), ST(0)
    native_007de08e:
        FLD dword ptr [EDX]
    native_007de090:
        FLD ST(0)
    native_007de092:
        FCHS
    native_007de094:
        FLD dword ptr [ESP + 0x20]
    native_007de098:
        FMUL ST(7), ST(0)
    native_007de09a:
        FXCH ST(3)
    native_007de09c:
        FMULP ST(1), ST(0)
    native_007de09e:
        FADDP ST(6), ST(0)
    native_007de0a0:
        FXCH ST(3)
    native_007de0a2:
        FCHS
    native_007de0a4:
        FMULP ST(1), ST(0)
    native_007de0a6:
        FXCH ST(1)
    native_007de0a8:
        FMULP ST(2), ST(0)
    native_007de0aa:
        FADDP ST(1), ST(0)
    native_007de0ac:
        FLD dword ptr [ESP + 0x14]
    native_007de0b0:
        FMUL st(0), ST(2)
    native_007de0b2:
        FLD dword ptr [ESP + 0x10]
    native_007de0b6:
        FMUL st(0), ST(4)
    native_007de0b8:
        FADDP ST(1), ST(0)
    native_007de0ba:
        FLD dword ptr [ESP + 0x38]
    native_007de0be:
        FMUL st(0), ST(2)
    native_007de0c0:
        FADDP ST(1), ST(0)
    native_007de0c2:
        FST dword ptr [ESP + 0x28]
    native_007de0c6:
        FCOMP dword ptr [groundFloat00925dcc]
    native_007de0cc:
        FNSTSW AX
    native_007de0ce:
        SAHF
    native_007de0cf:
        JNC native_007de0de
    native_007de0d1:
        FSTP ST(0)
    native_007de0d3:
        FSTP ST(1)
    native_007de0d5:
        FSTP ST(0)
    native_007de0d7:
        XOR EAX,EAX
    native_007de0d9:
        JMP native_007de230
    native_007de0de:
        FLD dword ptr [ESP + 0x44]
    native_007de0e2:
        FSUB dword ptr [ESP + 0x30]
    native_007de0e6:
        FST dword ptr [ESP + 0x44]
    native_007de0ea:
        FMULP ST(2), ST(0)
    native_007de0ec:
        FLD dword ptr [ESP + 0x3c]
    native_007de0f0:
        FSUB dword ptr [ESP + 0x2c]
    native_007de0f4:
        FST dword ptr [ESP + 0x3c]
    native_007de0f8:
        FMULP ST(3), ST(0)
    native_007de0fa:
        FXCH ST(2)
    native_007de0fc:
        FADDP ST(1), ST(0)
    native_007de0fe:
        FLD dword ptr [ESP + 0x40]
    native_007de102:
        FSUB dword ptr [ESP + 0x18]
    native_007de106:
        FMUL ST(2), ST(0)
    native_007de108:
        FXCH ST(2)
    native_007de10a:
        FADDP ST(1), ST(0)
    native_007de10c:
        FXCH ST(1)
    native_007de10e:
        FSTP dword ptr [ESP + 0x40]
    native_007de112:
        FST dword ptr [ESP + 0xc]
    native_007de116:
        FSTP dword ptr [ESP]
    native_007de119:
        CALL groundSignBit
    native_007de11e:
        TEST EAX,EAX
    native_007de120:
        JNZ native_007de12f
    native_007de122:
        FLD dword ptr [ESP + 0xc]
    native_007de126:
        FCOMP dword ptr [ESP + 0x28]
    native_007de12a:
        FNSTSW AX
    native_007de12c:
        SAHF
    native_007de12d:
        JBE native_007de136
    native_007de12f:
        XOR EAX,EAX
    native_007de131:
        JMP native_007de230
    native_007de136:
        FLD dword ptr [ESP + 0x3c]
    native_007de13a:
        FLD ST(0)
    native_007de13c:
        MOV EAX,dword ptr [ESP + 0x70]
    native_007de140:
        FLD dword ptr [ESP + 0x38]
    native_007de144:
        FMUL ST(1), ST(0)
    native_007de146:
        FCHS
    native_007de148:
        FLD dword ptr [ESP + 0x10]
    native_007de14c:
        FLD ST(0)
    native_007de14e:
        FCHS
    native_007de150:
        FLD dword ptr [ESP + 0x40]
    native_007de154:
        FMUL ST(1), ST(0)
    native_007de156:
        FXCH ST(1)
    native_007de158:
        FADDP ST(4), ST(0)
    native_007de15a:
        FXCH ST(3)
    native_007de15c:
        FST dword ptr [ESP + 0x1c]
    native_007de160:
        FLD dword ptr [ESP + 0x44]
    native_007de164:
        FMUL ST(3), ST(0)
    native_007de166:
        FMULP ST(2), ST(0)
    native_007de168:
        FLD dword ptr [ESP + 0x14]
    native_007de16c:
        FMUL ST(4), ST(0)
    native_007de16e:
        FXCH ST(4)
    native_007de170:
        FADDP ST(3), ST(0)
    native_007de172:
        FXCH ST(2)
    native_007de174:
        FST dword ptr [ESP + 0x38]
    native_007de178:
        FXCH ST(3)
    native_007de17a:
        FCHS
    native_007de17c:
        FMULP ST(4), ST(0)
    native_007de17e:
        FADDP ST(3), ST(0)
    native_007de180:
        FXCH ST(2)
    native_007de182:
        FST dword ptr [ESP + 0x44]
    native_007de186:
        FLD dword ptr [EAX]
    native_007de188:
        FMULP ST(3), ST(0)
    native_007de18a:
        FLD dword ptr [EAX + 0x4]
    native_007de18d:
        FMULP ST(2), ST(0)
    native_007de18f:
        FXCH ST(1)
    native_007de191:
        FADDP ST(2), ST(0)
    native_007de193:
        FLD dword ptr [EAX + 0x8]
    native_007de196:
        FMULP ST(1), ST(0)
    native_007de198:
        FADDP ST(1), ST(0)
    native_007de19a:
        FST dword ptr [ESP + 0x8]
    native_007de19e:
        FSTP dword ptr [ESP]
    native_007de1a1:
        CALL groundSignBit
    native_007de1a6:
        TEST EAX,EAX
    native_007de1a8:
        JNZ native_007de1bd
    native_007de1aa:
        FLD dword ptr [ESP + 0xc]
    native_007de1ae:
        FADD dword ptr [ESP + 0x8]
    native_007de1b2:
        FLD dword ptr [ESP + 0x28]
    native_007de1b6:
        FCOMPP
    native_007de1b8:
        FNSTSW AX
    native_007de1ba:
        SAHF
    native_007de1bb:
        JNC native_007de1c1
    native_007de1bd:
        XOR EAX,EAX
    native_007de1bf:
        JMP native_007de230
    native_007de1c1:
        FLD dword ptr [ESP + 0x20]
    native_007de1c5:
        FMUL dword ptr [ESP + 0x1c]
    native_007de1c9:
        FLD dword ptr [ESP + 0x24]
    native_007de1cd:
        FMUL dword ptr [ESP + 0x38]
    native_007de1d1:
        FADDP ST(1), ST(0)
    native_007de1d3:
        FLD dword ptr [ESP + 0x34]
    native_007de1d7:
        FMUL dword ptr [ESP + 0x44]
    native_007de1db:
        FADDP ST(1), ST(0)
    native_007de1dd:
        FDIV dword ptr [ESP + 0x28]
    native_007de1e1:
        FST dword ptr [ESP + 0x20]
    native_007de1e5:
        FCOMP dword ptr [groundFloat00925dc8]
    native_007de1eb:
        FNSTSW AX
    native_007de1ed:
        SAHF
    native_007de1ee:
        JBE native_007de22e
    native_007de1f0:
        MOV EDX,dword ptr [ESP + 0x74]
    native_007de1f4:
        FLD dword ptr [ESP + 0x20]
    native_007de1f8:
        FCOMP dword ptr [EDX]
    native_007de1fa:
        FNSTSW AX
    native_007de1fc:
        SAHF
    native_007de1fd:
        JC native_007de203
    native_007de1ff:
        XOR EAX,EAX
    native_007de201:
        JMP native_007de230
    native_007de203:
        FLD dword ptr [ESP + 0xc]
    native_007de207:
        MOV EAX,dword ptr [ESP + 0x74]
    native_007de20b:
        FLD dword ptr [ESP + 0x28]
    native_007de20f:
        FDIV ST(1), ST(0)
    native_007de211:
        FXCH ST(1)
    native_007de213:
        FSTP dword ptr [ESP + 0xc]
    native_007de217:
        FLD dword ptr [ESP + 0x8]
    native_007de21b:
        FDIVRP ST(1), ST(0)
    native_007de21d:
        FSTP dword ptr [ESP + 0x8]
    native_007de221:
        FLD dword ptr [ESP + 0x20]
    native_007de225:
        FSTP dword ptr [EAX]
    native_007de227:
        MOV EAX,0x1
    native_007de22c:
        JMP native_007de230
    native_007de22e:
        XOR EAX,EAX
    native_007de230:
        TEST EAX,EAX
    native_007de232:
        JZ native_007dde63
    native_007de238:
        FLD dword ptr [ESP + 0xc]
    native_007de23c:
        MOV EAX,dword ptr [ESP + 0x4c]
    native_007de240:
        FSTP dword ptr [EAX + 0x4]
    native_007de243:
        FLD dword ptr [ESP + 0x8]
    native_007de247:
        FSTP dword ptr [EAX + 0x8]
    native_007de24a:
        MOV dword ptr [ESP + 0x4],EBP
    native_007de24e:
        JMP native_007dde63
    native_007de253:
        MOV EDX,dword ptr [ESP + 0x70]
    native_007de257:
        FLD dword ptr [EDX + 0x8]
    native_007de25a:
        FLD ST(0)
    native_007de25c:
        FCHS
    native_007de25e:
        FLD dword ptr [EDX + 0x4]
    native_007de261:
        FLD dword ptr [ESP + 0x10]
    native_007de265:
        FMUL ST(2), ST(0)
    native_007de267:
        FLD dword ptr [ESP + 0x38]
    native_007de26b:
        FLD ST(0)
    native_007de26d:
        FMUL st(0), ST(3)
    native_007de26f:
        FADDP ST(4), ST(0)
    native_007de271:
        FLD dword ptr [EDX]
    native_007de273:
        FLD ST(0)
    native_007de275:
        FCHS
    native_007de277:
        FLD dword ptr [ESP + 0x14]
    native_007de27b:
        FMUL ST(7), ST(0)
    native_007de27d:
        FXCH ST(3)
    native_007de27f:
        FMULP ST(1), ST(0)
    native_007de281:
        FADDP ST(6), ST(0)
    native_007de283:
        FXCH ST(3)
    native_007de285:
        FCHS
    native_007de287:
        FMULP ST(1), ST(0)
    native_007de289:
        FXCH ST(1)
    native_007de28b:
        FMULP ST(2), ST(0)
    native_007de28d:
        FADDP ST(1), ST(0)
    native_007de28f:
        FLD dword ptr [ESP + 0x20]
    native_007de293:
        FMUL st(0), ST(2)
    native_007de295:
        FLD dword ptr [ESP + 0x24]
    native_007de299:
        FMUL st(0), ST(4)
    native_007de29b:
        FADDP ST(1), ST(0)
    native_007de29d:
        FLD dword ptr [ESP + 0x34]
    native_007de2a1:
        FMUL st(0), ST(2)
    native_007de2a3:
        FADDP ST(1), ST(0)
    native_007de2a5:
        FST dword ptr [ESP + 0x1c]
    native_007de2a9:
        FCOMP dword ptr [groundFloat00925dcc]
    native_007de2af:
        FNSTSW AX
    native_007de2b1:
        SAHF
    native_007de2b2:
        JNC native_007de2c1
    native_007de2b4:
        FSTP ST(0)
    native_007de2b6:
        FSTP ST(1)
    native_007de2b8:
        FSTP ST(0)
    native_007de2ba:
        XOR EAX,EAX
    native_007de2bc:
        JMP native_007de413
    native_007de2c1:
        FLD dword ptr [ESP + 0x44]
    native_007de2c5:
        FSUB dword ptr [ESP + 0x30]
    native_007de2c9:
        FST dword ptr [ESP + 0x44]
    native_007de2cd:
        FMULP ST(2), ST(0)
    native_007de2cf:
        FLD dword ptr [ESP + 0x3c]
    native_007de2d3:
        FSUB dword ptr [ESP + 0x2c]
    native_007de2d7:
        FST dword ptr [ESP + 0x3c]
    native_007de2db:
        FMULP ST(3), ST(0)
    native_007de2dd:
        FXCH ST(2)
    native_007de2df:
        FADDP ST(1), ST(0)
    native_007de2e1:
        FLD dword ptr [ESP + 0x40]
    native_007de2e5:
        FSUB dword ptr [ESP + 0x18]
    native_007de2e9:
        FMUL ST(2), ST(0)
    native_007de2eb:
        FXCH ST(2)
    native_007de2ed:
        FADDP ST(1), ST(0)
    native_007de2ef:
        FXCH ST(1)
    native_007de2f1:
        FSTP dword ptr [ESP + 0x40]
    native_007de2f5:
        FST dword ptr [ESP + 0x8]
    native_007de2f9:
        FSTP dword ptr [ESP]
    native_007de2fc:
        CALL groundSignBit
    native_007de301:
        TEST EAX,EAX
    native_007de303:
        JNZ native_007de312
    native_007de305:
        FLD dword ptr [ESP + 0x8]
    native_007de309:
        FCOMP dword ptr [ESP + 0x1c]
    native_007de30d:
        FNSTSW AX
    native_007de30f:
        SAHF
    native_007de310:
        JBE native_007de319
    native_007de312:
        XOR EAX,EAX
    native_007de314:
        JMP native_007de413
    native_007de319:
        FLD dword ptr [ESP + 0x3c]
    native_007de31d:
        FLD ST(0)
    native_007de31f:
        MOV EAX,dword ptr [ESP + 0x70]
    native_007de323:
        FLD dword ptr [ESP + 0x34]
    native_007de327:
        FMUL ST(1), ST(0)
    native_007de329:
        FCHS
    native_007de32b:
        FLD dword ptr [ESP + 0x24]
    native_007de32f:
        FLD ST(0)
    native_007de331:
        FCHS
    native_007de333:
        FLD dword ptr [ESP + 0x40]
    native_007de337:
        FMUL ST(1), ST(0)
    native_007de339:
        FXCH ST(1)
    native_007de33b:
        FADDP ST(4), ST(0)
    native_007de33d:
        FXCH ST(3)
    native_007de33f:
        FST dword ptr [ESP + 0x18]
    native_007de343:
        FLD dword ptr [ESP + 0x44]
    native_007de347:
        FMUL ST(3), ST(0)
    native_007de349:
        FMULP ST(2), ST(0)
    native_007de34b:
        FLD dword ptr [ESP + 0x20]
    native_007de34f:
        FMUL ST(4), ST(0)
    native_007de351:
        FXCH ST(4)
    native_007de353:
        FADDP ST(3), ST(0)
    native_007de355:
        FXCH ST(2)
    native_007de357:
        FST dword ptr [ESP + 0x34]
    native_007de35b:
        FXCH ST(3)
    native_007de35d:
        FCHS
    native_007de35f:
        FMULP ST(4), ST(0)
    native_007de361:
        FADDP ST(3), ST(0)
    native_007de363:
        FXCH ST(2)
    native_007de365:
        FST dword ptr [ESP + 0x44]
    native_007de369:
        FLD dword ptr [EAX]
    native_007de36b:
        FMULP ST(3), ST(0)
    native_007de36d:
        FLD dword ptr [EAX + 0x4]
    native_007de370:
        FMULP ST(2), ST(0)
    native_007de372:
        FXCH ST(1)
    native_007de374:
        FADDP ST(2), ST(0)
    native_007de376:
        FLD dword ptr [EAX + 0x8]
    native_007de379:
        FMULP ST(1), ST(0)
    native_007de37b:
        FADDP ST(1), ST(0)
    native_007de37d:
        FST dword ptr [ESP + 0xc]
    native_007de381:
        FSTP dword ptr [ESP]
    native_007de384:
        CALL groundSignBit
    native_007de389:
        TEST EAX,EAX
    native_007de38b:
        JNZ native_007de3a0
    native_007de38d:
        FLD dword ptr [ESP + 0x8]
    native_007de391:
        FADD dword ptr [ESP + 0xc]
    native_007de395:
        FLD dword ptr [ESP + 0x1c]
    native_007de399:
        FCOMPP
    native_007de39b:
        FNSTSW AX
    native_007de39d:
        SAHF
    native_007de39e:
        JNC native_007de3a4
    native_007de3a0:
        XOR EAX,EAX
    native_007de3a2:
        JMP native_007de413
    native_007de3a4:
        FLD dword ptr [ESP + 0x14]
    native_007de3a8:
        FMUL dword ptr [ESP + 0x18]
    native_007de3ac:
        FLD dword ptr [ESP + 0x10]
    native_007de3b0:
        FMUL dword ptr [ESP + 0x34]
    native_007de3b4:
        FADDP ST(1), ST(0)
    native_007de3b6:
        FLD dword ptr [ESP + 0x38]
    native_007de3ba:
        FMUL dword ptr [ESP + 0x44]
    native_007de3be:
        FADDP ST(1), ST(0)
    native_007de3c0:
        FDIV dword ptr [ESP + 0x1c]
    native_007de3c4:
        FST dword ptr [ESP + 0x14]
    native_007de3c8:
        FCOMP dword ptr [groundFloat00925dc8]
    native_007de3ce:
        FNSTSW AX
    native_007de3d0:
        SAHF
    native_007de3d1:
        JBE native_007de411
    native_007de3d3:
        MOV EDX,dword ptr [ESP + 0x74]
    native_007de3d7:
        FLD dword ptr [ESP + 0x14]
    native_007de3db:
        FCOMP dword ptr [EDX]
    native_007de3dd:
        FNSTSW AX
    native_007de3df:
        SAHF
    native_007de3e0:
        JC native_007de3e6
    native_007de3e2:
        XOR EAX,EAX
    native_007de3e4:
        JMP native_007de413
    native_007de3e6:
        FLD dword ptr [ESP + 0x8]
    native_007de3ea:
        MOV EAX,dword ptr [ESP + 0x74]
    native_007de3ee:
        FLD dword ptr [ESP + 0x1c]
    native_007de3f2:
        FDIV ST(1), ST(0)
    native_007de3f4:
        FXCH ST(1)
    native_007de3f6:
        FSTP dword ptr [ESP + 0x8]
    native_007de3fa:
        FLD dword ptr [ESP + 0xc]
    native_007de3fe:
        FDIVRP ST(1), ST(0)
    native_007de400:
        FSTP dword ptr [ESP + 0xc]
    native_007de404:
        FLD dword ptr [ESP + 0x14]
    native_007de408:
        FSTP dword ptr [EAX]
    native_007de40a:
        MOV EAX,0x1
    native_007de40f:
        JMP native_007de413
    native_007de411:
        XOR EAX,EAX
    native_007de413:
        TEST EAX,EAX
    native_007de415:
        JZ native_007dde63
    native_007de41b:
        JMP native_007de238
    native_007de420:
        MOV EDX,dword ptr [ESP + 0x70]
    native_007de424:
        FLD dword ptr [EDX + 0x8]
    native_007de427:
        FLD ST(0)
    native_007de429:
        FCHS
    native_007de42b:
        FLD dword ptr [EDX + 0x4]
    native_007de42e:
        FLD dword ptr [ESP + 0x24]
    native_007de432:
        FMUL ST(2), ST(0)
    native_007de434:
        FLD dword ptr [ESP + 0x34]
    native_007de438:
        FLD ST(0)
    native_007de43a:
        FMUL st(0), ST(3)
    native_007de43c:
        FADDP ST(4), ST(0)
    native_007de43e:
        FLD dword ptr [EDX]
    native_007de440:
        FLD ST(0)
    native_007de442:
        FCHS
    native_007de444:
        FLD dword ptr [ESP + 0x20]
    native_007de448:
        FMUL ST(7), ST(0)
    native_007de44a:
        FXCH ST(3)
    native_007de44c:
        FMULP ST(1), ST(0)
    native_007de44e:
        FADDP ST(6), ST(0)
    native_007de450:
        FXCH ST(3)
    native_007de452:
        FCHS
    native_007de454:
        FMULP ST(1), ST(0)
    native_007de456:
        FXCH ST(1)
    native_007de458:
        FMULP ST(2), ST(0)
    native_007de45a:
        FADDP ST(1), ST(0)
    native_007de45c:
        FLD dword ptr [ESP + 0x14]
    native_007de460:
        FMUL st(0), ST(2)
    native_007de462:
        FLD dword ptr [ESP + 0x10]
    native_007de466:
        FMUL st(0), ST(4)
    native_007de468:
        FADDP ST(1), ST(0)
    native_007de46a:
        FLD dword ptr [ESP + 0x38]
    native_007de46e:
        FMUL st(0), ST(2)
    native_007de470:
        FADDP ST(1), ST(0)
    native_007de472:
        FST dword ptr [ESP + 0x1c]
    native_007de476:
        FCOMP dword ptr [groundFloat00925dd0]
    native_007de47c:
        FNSTSW AX
    native_007de47e:
        SAHF
    native_007de47f:
        JBE native_007de49d
    native_007de481:
        FLD dword ptr [ESP + 0x1c]
    native_007de485:
        FCOMP dword ptr [groundFloat00925dcc]
    native_007de48b:
        FNSTSW AX
    native_007de48d:
        SAHF
    native_007de48e:
        JNC native_007de49d
    native_007de490:
        FSTP ST(0)
    native_007de492:
        FSTP ST(1)
    native_007de494:
        FSTP ST(0)
    native_007de496:
        XOR EAX,EAX
    native_007de498:
        JMP native_007de5dd
    native_007de49d:
        FLD dword ptr [ESP + 0x44]
    native_007de4a1:
        FSUB dword ptr [ESP + 0x30]
    native_007de4a5:
        FST dword ptr [ESP + 0x44]
    native_007de4a9:
        FMULP ST(2), ST(0)
    native_007de4ab:
        FLD dword ptr [ESP + 0x3c]
    native_007de4af:
        FSUB dword ptr [ESP + 0x2c]
    native_007de4b3:
        FST dword ptr [ESP + 0x3c]
    native_007de4b7:
        FMULP ST(3), ST(0)
    native_007de4b9:
        FXCH ST(2)
    native_007de4bb:
        FADDP ST(1), ST(0)
    native_007de4bd:
        FLD dword ptr [ESP + 0x40]
    native_007de4c1:
        FSUB dword ptr [ESP + 0x18]
    native_007de4c5:
        FST dword ptr [ESP + 0x40]
    native_007de4c9:
        FMULP ST(2), ST(0)
    native_007de4cb:
        FADDP ST(1), ST(0)
    native_007de4cd:
        FLD dword ptr [ESP + 0x1c]
    native_007de4d1:
        FDIVP ST(1), ST(0)
    native_007de4d3:
        FST dword ptr [ESP + 0xc]
    native_007de4d7:
        FSTP dword ptr [ESP]
    native_007de4da:
        CALL groundSignBit
    native_007de4df:
        TEST EAX,EAX
    native_007de4e1:
        JNZ native_007de4f2
    native_007de4e3:
        FLD dword ptr [ESP + 0xc]
    native_007de4e7:
        FCOMP dword ptr [groundFloat00925dd4]
    native_007de4ed:
        FNSTSW AX
    native_007de4ef:
        SAHF
    native_007de4f0:
        JBE native_007de4f9
    native_007de4f2:
        XOR EAX,EAX
    native_007de4f4:
        JMP native_007de5dd
    native_007de4f9:
        FLD dword ptr [ESP + 0x3c]
    native_007de4fd:
        FLD ST(0)
    native_007de4ff:
        MOV EAX,dword ptr [ESP + 0x70]
    native_007de503:
        FLD dword ptr [ESP + 0x38]
    native_007de507:
        FMUL ST(1), ST(0)
    native_007de509:
        FCHS
    native_007de50b:
        FLD dword ptr [ESP + 0x10]
    native_007de50f:
        FLD ST(0)
    native_007de511:
        FCHS
    native_007de513:
        FLD dword ptr [ESP + 0x40]
    native_007de517:
        FMUL ST(1), ST(0)
    native_007de519:
        FXCH ST(1)
    native_007de51b:
        FADDP ST(4), ST(0)
    native_007de51d:
        FXCH ST(3)
    native_007de51f:
        FST dword ptr [ESP + 0x18]
    native_007de523:
        FLD dword ptr [ESP + 0x44]
    native_007de527:
        FMUL ST(3), ST(0)
    native_007de529:
        FMULP ST(2), ST(0)
    native_007de52b:
        FLD dword ptr [ESP + 0x14]
    native_007de52f:
        FMUL ST(4), ST(0)
    native_007de531:
        FXCH ST(4)
    native_007de533:
        FADDP ST(3), ST(0)
    native_007de535:
        FXCH ST(2)
    native_007de537:
        FST dword ptr [ESP + 0x38]
    native_007de53b:
        FXCH ST(3)
    native_007de53d:
        FCHS
    native_007de53f:
        FMULP ST(4), ST(0)
    native_007de541:
        FADDP ST(3), ST(0)
    native_007de543:
        FXCH ST(2)
    native_007de545:
        FST dword ptr [ESP + 0x44]
    native_007de549:
        FLD dword ptr [EAX]
    native_007de54b:
        FMULP ST(3), ST(0)
    native_007de54d:
        FLD dword ptr [EAX + 0x4]
    native_007de550:
        FMULP ST(2), ST(0)
    native_007de552:
        FXCH ST(1)
    native_007de554:
        FADDP ST(2), ST(0)
    native_007de556:
        FLD dword ptr [EAX + 0x8]
    native_007de559:
        FMULP ST(1), ST(0)
    native_007de55b:
        FADDP ST(1), ST(0)
    native_007de55d:
        FDIV dword ptr [ESP + 0x1c]
    native_007de561:
        FST dword ptr [ESP + 0x8]
    native_007de565:
        FSTP dword ptr [ESP]
    native_007de568:
        CALL groundSignBit
    native_007de56d:
        TEST EAX,EAX
    native_007de56f:
        JNZ native_007de584
    native_007de571:
        FLD dword ptr [ESP + 0xc]
    native_007de575:
        FADD dword ptr [ESP + 0x8]
    native_007de579:
        FCOMP dword ptr [groundFloat00925dd4]
    native_007de57f:
        FNSTSW AX
    native_007de581:
        SAHF
    native_007de582:
        JBE native_007de588
    native_007de584:
        XOR EAX,EAX
    native_007de586:
        JMP native_007de5dd
    native_007de588:
        FLD dword ptr [ESP + 0x20]
    native_007de58c:
        FMUL dword ptr [ESP + 0x18]
    native_007de590:
        FLD dword ptr [ESP + 0x24]
    native_007de594:
        FMUL dword ptr [ESP + 0x38]
    native_007de598:
        FADDP ST(1), ST(0)
    native_007de59a:
        FLD dword ptr [ESP + 0x34]
    native_007de59e:
        FMUL dword ptr [ESP + 0x44]
    native_007de5a2:
        FADDP ST(1), ST(0)
    native_007de5a4:
        FDIV dword ptr [ESP + 0x1c]
    native_007de5a8:
        FST dword ptr [ESP + 0x20]
    native_007de5ac:
        FCOMP dword ptr [groundFloat00925dc8]
    native_007de5b2:
        FNSTSW AX
    native_007de5b4:
        SAHF
    native_007de5b5:
        JBE native_007de5db
    native_007de5b7:
        MOV EDX,dword ptr [ESP + 0x74]
    native_007de5bb:
        FLD dword ptr [ESP + 0x20]
    native_007de5bf:
        FCOMP dword ptr [EDX]
    native_007de5c1:
        FNSTSW AX
    native_007de5c3:
        SAHF
    native_007de5c4:
        JC native_007de5ca
    native_007de5c6:
        XOR EAX,EAX
    native_007de5c8:
        JMP native_007de5dd
    native_007de5ca:
        MOV EAX,dword ptr [ESP + 0x74]
    native_007de5ce:
        FLD dword ptr [ESP + 0x20]
    native_007de5d2:
        FSTP dword ptr [EAX]
    native_007de5d4:
        MOV EAX,0x1
    native_007de5d9:
        JMP native_007de5dd
    native_007de5db:
        XOR EAX,EAX
    native_007de5dd:
        TEST EAX,EAX
    native_007de5df:
        JZ native_007dde63
    native_007de5e5:
        JMP native_007de238
    native_007de5ea:
        MOV EAX,EBX
    native_007de5ec:
        ADD ESP,0x58
    native_007de5ef:
        POP EBX
    native_007de5f0:
        POP EBP
    native_007de5f1:
        POP ESI
    native_007de5f2:
        POP EDI
    native_007de5f3:
        RET 0x10
