// Complete 006e4eb0, source: recovery/native/output/garage_visual_registry_tail/function_006e4eb0.asm.txt.
// Relocated by recovery/native/garage_rasterizer_source.py; no calls into the EXE.
    native_006e4eb0:
        PUSH EDI
    native_006e4eb1:
        PUSH ESI
    native_006e4eb2:
        PUSH EBP
    native_006e4eb3:
        PUSH EBX
    native_006e4eb4:
        SUB ESP,0x8
    native_006e4eb7:
        MOV EBP,ECX
    native_006e4eb9:
        MOV ESI,dword ptr [ESP + 0x1c]
    native_006e4ebd:
        MOV EAX,dword ptr [EBP]
    native_006e4ec0:
        SHL EAX,0x5
    native_006e4ec3:
        CMP EAX,ESI
    native_006e4ec5:
        JL native_006e5048
    native_006e4ecb:
        MOV EDX,dword ptr [EBP + 0x4]
    native_006e4ece:
        CMP EDX,ESI
    native_006e4ed0:
        JL native_006e4f8b
    native_006e4ed6:
        JLE native_006e5153
    native_006e4edc:
        MOV dword ptr [EBP + 0x4],ESI
    native_006e4edf:
        MOV EAX,ESI
    native_006e4ee1:
        DEC EDX
    native_006e4ee2:
        CMP ESI,EDX
    native_006e4ee4:
        JLE native_006e4eea
    native_006e4ee6:
        MOV EAX,EDX
    native_006e4ee8:
        MOV EDX,ESI
    native_006e4eea:
        INC EDX
    native_006e4eeb:
        CMP EAX,EDX
    native_006e4eed:
        JZ native_006e4f1d
    native_006e4eef:
        MOV ECX,EAX
    native_006e4ef1:
        AND ECX,0x1f
    native_006e4ef4:
        JZ native_006e4f1d
    native_006e4ef6:
        MOV EDI,EAX
    native_006e4ef8:
        SAR EDI,0x5
    native_006e4efb:
        XOR ESI,ESI
    native_006e4efd:
        MOV EBX,0x1
    native_006e4f02:
        SHL EBX,CL
    native_006e4f04:
        TEST ECX,ECX
    native_006e4f06:
        JZ native_006e4f15
    native_006e4f08:
        CMP EAX,EDX
    native_006e4f0a:
        JGE native_006e4f15
    native_006e4f0c:
        OR ESI,EBX
    native_006e4f0e:
        ADD EBX,EBX
    native_006e4f10:
        INC EAX
    native_006e4f11:
        TEST AL,0x1f
    native_006e4f13:
        JNZ native_006e4f08
    native_006e4f15:
        MOV EBX,dword ptr [EBP + 0x8]
    native_006e4f18:
        NOT ESI
    native_006e4f1a:
        AND dword ptr [EBX + EDI*0x4],ESI
    native_006e4f1d:
        MOV ESI,EDX
    native_006e4f1f:
        AND ESI,0x1f
    native_006e4f22:
        JZ native_006e4f5c
    native_006e4f24:
        MOV EBX,EDX
    native_006e4f26:
        SAR EBX,0x5
    native_006e4f29:
        LEA ECX,[EDX + -0x1]
    native_006e4f2c:
        MOV dword ptr [ESP + 0x4],EBX
    native_006e4f30:
        XOR EBX,EBX
    native_006e4f32:
        MOV EDI,0x1
    native_006e4f37:
        SHL EDI,CL
    native_006e4f39:
        MOV dword ptr [ESP],EDI
    native_006e4f3c:
        TEST ESI,ESI
    native_006e4f3e:
        JZ native_006e4f50
    native_006e4f40:
        MOV ESI,EDI
    native_006e4f42:
        CMP EDX,EAX
    native_006e4f44:
        JLE native_006e4f50
    native_006e4f46:
        OR EBX,ESI
    native_006e4f48:
        SAR ESI,0x1
    native_006e4f4a:
        DEC EDX
    native_006e4f4b:
        TEST DL,0x1f
    native_006e4f4e:
        JNZ native_006e4f42
    native_006e4f50:
        MOV ESI,dword ptr [EBP + 0x8]
    native_006e4f53:
        NOT EBX
    native_006e4f55:
        MOV EDI,dword ptr [ESP + 0x4]
    native_006e4f59:
        AND dword ptr [ESI + EDI*0x4],EBX
    native_006e4f5c:
        CMP EDX,EAX
    native_006e4f5e:
        JZ native_006e4f7c
    native_006e4f60:
        SUB EDX,EAX
    native_006e4f62:
        INC EDX
    native_006e4f63:
        SAR EDX,0x3
    native_006e4f66:
        SAR EAX,0x5
    native_006e4f69:
        ADD EAX,EAX
    native_006e4f6b:
        ADD EAX,EAX
    native_006e4f6d:
        ADD EAX,dword ptr [EBP + 0x8]
    native_006e4f70:
        PUSH EDX
    native_006e4f71:
        PUSH 0x0
    native_006e4f73:
        PUSH EAX
    native_006e4f74:
        CALL lrcGarageMemset
    native_006e4f79:
        ADD ESP,0xc
    native_006e4f7c:
        MOV EAX,0x1
    native_006e4f81:
        ADD ESP,0x8
    native_006e4f84:
        POP EBX
    native_006e4f85:
        POP EBP
    native_006e4f86:
        POP ESI
    native_006e4f87:
        POP EDI
    native_006e4f88:
        RET 0x4
    native_006e4f8b:
        MOV dword ptr [EBP + 0x4],ESI
    native_006e4f8e:
        MOV EBX,EDX
    native_006e4f90:
        LEA EAX,[ESI + -0x1]
    native_006e4f93:
        CMP EDX,EAX
    native_006e4f95:
        JLE native_006e4f9b
    native_006e4f97:
        MOV EBX,EAX
    native_006e4f99:
        MOV EAX,EDX
    native_006e4f9b:
        INC EAX
    native_006e4f9c:
        CMP EBX,EAX
    native_006e4f9e:
        JZ native_006e4fcf
    native_006e4fa0:
        MOV ECX,EBX
    native_006e4fa2:
        AND ECX,0x1f
    native_006e4fa5:
        JZ native_006e4fcf
    native_006e4fa7:
        MOV EDI,EBX
    native_006e4fa9:
        SAR EDI,0x5
    native_006e4fac:
        XOR ESI,ESI
    native_006e4fae:
        MOV EDX,0x1
    native_006e4fb3:
        SHL EDX,CL
    native_006e4fb5:
        TEST ECX,ECX
    native_006e4fb7:
        JZ native_006e4fc7
    native_006e4fb9:
        CMP EBX,EAX
    native_006e4fbb:
        JGE native_006e4fc7
    native_006e4fbd:
        OR ESI,EDX
    native_006e4fbf:
        ADD EDX,EDX
    native_006e4fc1:
        INC EBX
    native_006e4fc2:
        TEST BL,0x1f
    native_006e4fc5:
        JNZ native_006e4fb9
    native_006e4fc7:
        MOV EDX,dword ptr [EBP + 0x8]
    native_006e4fca:
        NOT ESI
    native_006e4fcc:
        AND dword ptr [EDX + EDI*0x4],ESI
    native_006e4fcf:
        MOV ESI,EAX
    native_006e4fd1:
        AND ESI,0x1f
    native_006e4fd4:
        JZ native_006e5019
    native_006e4fd6:
        MOV EDX,EAX
    native_006e4fd8:
        SAR EDX,0x5
    native_006e4fdb:
        XOR EDI,EDI
    native_006e4fdd:
        MOV dword ptr [ESP + 0x4],EDI
    native_006e4fe1:
        LEA ECX,[EAX + -0x1]
    native_006e4fe4:
        MOV EDI,0x1
    native_006e4fe9:
        SHL EDI,CL
    native_006e4feb:
        MOV dword ptr [ESP],EDI
    native_006e4fee:
        TEST ESI,ESI
    native_006e4ff0:
        JZ native_006e500d
    native_006e4ff2:
        MOV ESI,EDI
    native_006e4ff4:
        MOV EDI,dword ptr [ESP + 0x4]
    native_006e4ff8:
        CMP EAX,EBX
    native_006e4ffa:
        JLE native_006e5162
    native_006e5000:
        OR EDI,ESI
    native_006e5002:
        SAR ESI,0x1
    native_006e5004:
        DEC EAX
    native_006e5005:
        TEST AL,0x1f
    native_006e5007:
        JNZ native_006e4ff8
    native_006e5009:
        MOV dword ptr [ESP + 0x4],EDI
    native_006e500d:
        MOV EDI,dword ptr [EBP + 0x8]
    native_006e5010:
        MOV ESI,dword ptr [ESP + 0x4]
    native_006e5014:
        NOT ESI
    native_006e5016:
        AND dword ptr [EDI + EDX*0x4],ESI
    native_006e5019:
        CMP EAX,EBX
    native_006e501b:
        JZ native_006e5039
    native_006e501d:
        SUB EAX,EBX
    native_006e501f:
        INC EAX
    native_006e5020:
        SAR EAX,0x3
    native_006e5023:
        SAR EBX,0x5
    native_006e5026:
        ADD EBX,EBX
    native_006e5028:
        ADD EBX,EBX
    native_006e502a:
        ADD EBX,dword ptr [EBP + 0x8]
    native_006e502d:
        PUSH EAX
    native_006e502e:
        PUSH 0x0
    native_006e5030:
        PUSH EBX
    native_006e5031:
        CALL lrcGarageMemset
    native_006e5036:
        ADD ESP,0xc
    native_006e5039:
        MOV EAX,0x1
    native_006e503e:
        ADD ESP,0x8
    native_006e5041:
        POP EBX
    native_006e5042:
        POP EBP
    native_006e5043:
        POP ESI
    native_006e5044:
        POP EDI
    native_006e5045:
        RET 0x4
    native_006e5048:
        MOV EDI,dword ptr [EBP + 0xc]
    native_006e504b:
        MOV EDX,dword ptr [EDI]
    native_006e504d:
        LEA EAX,[ESI + 0x1f]
    native_006e5050:
        SAR EAX,0x5
    native_006e5053:
        ADD EAX,EAX
    native_006e5055:
        ADD EAX,EAX
    native_006e5057:
        PUSH EAX
    native_006e5058:
        MOV ECX,EDI
    native_006e505a:
        PUSH dword ptr [EBP + 0x8]
    native_006e505d:
        CALL dword ptr [EDX + 0x20]
    native_006e5060:
        MOV EBX,EAX
    native_006e5062:
        MOV EDX,dword ptr [EDI]
    native_006e5064:
        MOV ECX,EDI
    native_006e5066:
        PUSH EBX
    native_006e5067:
        CALL dword ptr [EDX + 0x8]
    native_006e506a:
        TEST EBX,EBX
    native_006e506c:
        JZ native_006e517a
    native_006e5072:
        MOV ECX,0xffffffff
    native_006e5077:
        MOV EDX,dword ptr [EBP + 0x4]
    native_006e507a:
        CMP EDX,ESI
    native_006e507c:
        JGE native_006e5080
    native_006e507e:
        MOV ECX,EDX
    native_006e5080:
        MOV dword ptr [EBP + 0x4],ESI
    native_006e5083:
        SHR EAX,0x2
    native_006e5086:
        TEST ECX,ECX
    native_006e5088:
        MOV dword ptr [EBP],EAX
    native_006e508b:
        MOV dword ptr [EBP + 0x8],EBX
    native_006e508e:
        JL native_006e5153
    native_006e5094:
        MOV EDI,ECX
    native_006e5096:
        SHL EAX,0x5
    native_006e5099:
        DEC EAX
    native_006e509a:
        CMP ECX,EAX
    native_006e509c:
        JLE native_006e50a2
    native_006e509e:
        MOV EDI,EAX
    native_006e50a0:
        MOV EAX,ECX
    native_006e50a2:
        INC EAX
    native_006e50a3:
        CMP EDI,EAX
    native_006e50a5:
        JZ native_006e50ed
    native_006e50a7:
        MOV ECX,EDI
    native_006e50a9:
        AND ECX,0x1f
    native_006e50ac:
        JZ native_006e50ed
    native_006e50ae:
        MOV EDX,EDI
    native_006e50b0:
        SAR EDX,0x5
    native_006e50b3:
        XOR ESI,ESI
    native_006e50b5:
        MOV dword ptr [ESP + 0x4],ESI
    native_006e50b9:
        MOV ESI,0x1
    native_006e50be:
        SHL ESI,CL
    native_006e50c0:
        TEST ECX,ECX
    native_006e50c2:
        MOV dword ptr [ESP],ESI
    native_006e50c5:
        JZ native_006e50e4
    native_006e50c7:
        MOV ECX,dword ptr [ESP + 0x4]
    native_006e50cb:
        CMP EDI,EAX
    native_006e50cd:
        JGE native_006e516b
    native_006e50d3:
        OR ECX,ESI
    native_006e50d5:
        ADD ESI,ESI
    native_006e50d7:
        INC EDI
    native_006e50d8:
        TEST EDI,0x1f
    native_006e50de:
        JNZ native_006e50cb
    native_006e50e0:
        MOV dword ptr [ESP + 0x4],ECX
    native_006e50e4:
        MOV ESI,dword ptr [ESP + 0x4]
    native_006e50e8:
        NOT ESI
    native_006e50ea:
        AND dword ptr [EBX + EDX*0x4],ESI
    native_006e50ed:
        MOV EBX,EAX
    native_006e50ef:
        AND EBX,0x1f
    native_006e50f2:
        JZ native_006e5133
    native_006e50f4:
        MOV EDX,EAX
    native_006e50f6:
        SAR EDX,0x5
    native_006e50f9:
        XOR ESI,ESI
    native_006e50fb:
        MOV dword ptr [ESP + 0x4],ESI
    native_006e50ff:
        LEA ECX,[EAX + -0x1]
    native_006e5102:
        MOV ESI,0x1
    native_006e5107:
        SHL ESI,CL
    native_006e5109:
        MOV dword ptr [ESP],ESI
    native_006e510c:
        TEST EBX,EBX
    native_006e510e:
        JZ native_006e5127
    native_006e5110:
        MOV EBX,ESI
    native_006e5112:
        MOV ESI,dword ptr [ESP + 0x4]
    native_006e5116:
        CMP EAX,EDI
    native_006e5118:
        JLE native_006e5174
    native_006e511a:
        OR ESI,EBX
    native_006e511c:
        SAR EBX,0x1
    native_006e511e:
        DEC EAX
    native_006e511f:
        TEST AL,0x1f
    native_006e5121:
        JNZ native_006e5116
    native_006e5123:
        MOV dword ptr [ESP + 0x4],ESI
    native_006e5127:
        MOV ESI,dword ptr [EBP + 0x8]
    native_006e512a:
        MOV EBX,dword ptr [ESP + 0x4]
    native_006e512e:
        NOT EBX
    native_006e5130:
        AND dword ptr [ESI + EDX*0x4],EBX
    native_006e5133:
        CMP EAX,EDI
    native_006e5135:
        JZ native_006e5153
    native_006e5137:
        SUB EAX,EDI
    native_006e5139:
        INC EAX
    native_006e513a:
        SAR EAX,0x3
    native_006e513d:
        SAR EDI,0x5
    native_006e5140:
        ADD EDI,EDI
    native_006e5142:
        ADD EDI,EDI
    native_006e5144:
        ADD EDI,dword ptr [EBP + 0x8]
    native_006e5147:
        PUSH EAX
    native_006e5148:
        PUSH 0x0
    native_006e514a:
        PUSH EDI
    native_006e514b:
        CALL lrcGarageMemset
    native_006e5150:
        ADD ESP,0xc
    native_006e5153:
        MOV EAX,0x1
    native_006e5158:
        ADD ESP,0x8
    native_006e515b:
        POP EBX
    native_006e515c:
        POP EBP
    native_006e515d:
        POP ESI
    native_006e515e:
        POP EDI
    native_006e515f:
        RET 0x4
    native_006e5162:
        MOV dword ptr [ESP + 0x4],EDI
    native_006e5166:
        JMP native_006e500d
    native_006e516b:
        MOV dword ptr [ESP + 0x4],ECX
    native_006e516f:
        JMP native_006e50e4
    native_006e5174:
        MOV dword ptr [ESP + 0x4],ESI
    native_006e5178:
        JMP native_006e5127
    native_006e517a:
        XOR EAX,EAX
    native_006e517c:
        ADD ESP,0x8
    native_006e517f:
        POP EBX
    native_006e5180:
        POP EBP
    native_006e5181:
        POP ESI
    native_006e5182:
        POP EDI
    native_006e5183:
        RET 0x4
