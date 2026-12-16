const std::uint32_t pictureConstant_00904d80=0x00000000u;
const std::uint32_t pictureConstant_00904d84=0x3f800000u;
__declspec(naked) void __fastcall pictureWriteUV(NativeGuiPictureRecord*,void*,
    const gui::GuiPicturePoint*,const gui::GuiPicturePoint*,const gui::GuiPicturePoint*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x60
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EBX,EBP
        MOV ESI,ECX
        XOR EDI,EDI
    pictureUV_006fcec5:
        MOV edx, dword ptr [ebx + 0xc]
    pictureUV_006fcec8:
        MOV ecx, dword ptr [ebx + 0xc]
    pictureUV_006fcecb:
        FLD dword ptr [edx]
    pictureUV_006fcecd:
        MOV eax, dword ptr [ebx + 0x10]
    pictureUV_006fced0:
        FLD dword ptr [ecx + 4]
    pictureUV_006fced3:
        FLD dword ptr [eax]
    pictureUV_006fced5:
        MOV eax, dword ptr [ebx + 0x10]
    pictureUV_006fced8:
        FLD dword ptr [eax + 4]
    pictureUV_006fcedb:
        FLD dword ptr [pictureConstant_00904d80]
    pictureUV_006fcee1:
        FCOM st(2)
    pictureUV_006fcee3:
        FNSTSW ax
    pictureUV_006fcee5:
        SAHF 
    pictureUV_006fcee6:
        JE pictureUV_006fd422
    pictureUV_006fceec:
        FCOM st(1)
    pictureUV_006fceee:
        FNSTSW ax
    pictureUV_006fcef0:
        SAHF 
    pictureUV_006fcef1:
        JE pictureUV_006fd429
    pictureUV_006fcef7:
        FXCH st(2)
    pictureUV_006fcef9:
        FADD st(0), st(4)
    pictureUV_006fcefb:
        FXCH st(1)
    pictureUV_006fcefd:
        FADD st(0), st(3)
    pictureUV_006fceff:
        MOV edx, dword ptr [ebx + 8]
    pictureUV_006fcf02:
        FLD dword ptr [edx]
    pictureUV_006fcf04:
        FDIV st(5), st(0)
    pictureUV_006fcf06:
        MOV ecx, dword ptr [ebx + 8]
    pictureUV_006fcf09:
        FLD dword ptr [ecx + 4]
    pictureUV_006fcf0c:
        FDIV st(5), st(0)
    pictureUV_006fcf0e:
        FXCH st(1)
    pictureUV_006fcf10:
        FDIVP st(3), st(0)
    pictureUV_006fcf12:
        FDIVP st(1), st(0)
    pictureUV_006fcf14:
        FLD dword ptr [pictureConstant_00904d84]
    pictureUV_006fcf1a:
        FCOM st(5)
    pictureUV_006fcf1c:
        FNSTSW ax
    pictureUV_006fcf1e:
        SAHF 
    pictureUV_006fcf1f:
        JA pictureUV_006fcf2c
    pictureUV_006fcf21:
        FSTP st(0)
    pictureUV_006fcf23:
        FSTP st(2)
    pictureUV_006fcf25:
        FXCH st(1)
    pictureUV_006fcf27:
        JMP pictureUV_006fd1cf
    pictureUV_006fcf2c:
        FCOMP st(4)
    pictureUV_006fcf2e:
        FNSTSW ax
    pictureUV_006fcf30:
        SAHF 
    pictureUV_006fcf31:
        JA pictureUV_006fcf3c
    pictureUV_006fcf33:
        FSTP st(2)
    pictureUV_006fcf35:
        FXCH st(1)
    pictureUV_006fcf37:
        JMP pictureUV_006fd1cf
    pictureUV_006fcf3c:
        FXCH st(1)
    pictureUV_006fcf3e:
        FCOM st(2)
    pictureUV_006fcf40:
        FNSTSW ax
    pictureUV_006fcf42:
        SAHF 
    pictureUV_006fcf43:
        JA pictureUV_006fcf4c
    pictureUV_006fcf45:
        FSTP st(2)
    pictureUV_006fcf47:
        JMP pictureUV_006fd1cf
    pictureUV_006fcf4c:
        FXCH st(2)
    pictureUV_006fcf4e:
        FCOMP st(1)
    pictureUV_006fcf50:
        FNSTSW ax
    pictureUV_006fcf52:
        SAHF 
    pictureUV_006fcf53:
        JAE pictureUV_006fd1cf
    pictureUV_006fcf59:
        PUSH ecx
        MOV ecx,dword ptr [pictureClampLow]
        FLD dword ptr [ecx]
        POP ecx
    pictureUV_006fcf5f:
        PUSH ecx
        MOV ecx,dword ptr [pictureClampHigh]
        FLD dword ptr [ecx]
        POP ecx
    pictureUV_006fcf65:
        FCOM st(1)
    pictureUV_006fcf67:
        FNSTSW ax
    pictureUV_006fcf69:
        SAHF 
    pictureUV_006fcf6a:
        JBE pictureUV_006fcf73
    pictureUV_006fcf6c:
        MOV edx, dword ptr [pictureClampLow]
    pictureUV_006fcf71:
        JMP pictureUV_006fcf78
    pictureUV_006fcf73:
        MOV edx, dword ptr [pictureClampHigh]
    pictureUV_006fcf78:
        FXCH st(5)
    pictureUV_006fcf7a:
        FCOM dword ptr [edx]
    pictureUV_006fcf7c:
        FNSTSW ax
    pictureUV_006fcf7e:
        SAHF 
    pictureUV_006fcf7f:
        JAE pictureUV_006fcf9f
    pictureUV_006fcf81:
        FSTP st(0)
    pictureUV_006fcf83:
        FCOM st(4)
    pictureUV_006fcf85:
        FNSTSW ax
    pictureUV_006fcf87:
        SAHF 
    pictureUV_006fcf88:
        JAE pictureUV_006fcf91
    pictureUV_006fcf8a:
        MOV eax, dword ptr [pictureClampLow]
    pictureUV_006fcf8f:
        JMP pictureUV_006fcf96
    pictureUV_006fcf91:
        MOV eax, dword ptr [pictureClampHigh]
    pictureUV_006fcf96:
        FLD dword ptr [eax]
    pictureUV_006fcf98:
        MOV eax, dword ptr [eax]
    pictureUV_006fcf9a:
        MOV dword ptr [ebp - 0x40], eax
    pictureUV_006fcf9d:
        JMP pictureUV_006fcfde
    pictureUV_006fcf9f:
        FXCH st(1)
    pictureUV_006fcfa1:
        FCOM st(5)
    pictureUV_006fcfa3:
        FNSTSW ax
    pictureUV_006fcfa5:
        SAHF 
    pictureUV_006fcfa6:
        JBE pictureUV_006fcfaf
    pictureUV_006fcfa8:
        MOV edx, dword ptr [pictureClampLow]
    pictureUV_006fcfad:
        JMP pictureUV_006fcfb4
    pictureUV_006fcfaf:
        MOV edx, dword ptr [pictureClampHigh]
    pictureUV_006fcfb4:
        FXCH st(1)
    pictureUV_006fcfb6:
        FCOM dword ptr [edx]
    pictureUV_006fcfb8:
        FNSTSW ax
    pictureUV_006fcfba:
        SAHF 
    pictureUV_006fcfbb:
        JBE pictureUV_006fcfdb
    pictureUV_006fcfbd:
        FSTP st(0)
    pictureUV_006fcfbf:
        FCOM st(4)
    pictureUV_006fcfc1:
        FNSTSW ax
    pictureUV_006fcfc3:
        SAHF 
    pictureUV_006fcfc4:
        JBE pictureUV_006fcfcd
    pictureUV_006fcfc6:
        MOV eax, dword ptr [pictureClampLow]
    pictureUV_006fcfcb:
        JMP pictureUV_006fcfd2
    pictureUV_006fcfcd:
        MOV eax, dword ptr [pictureClampHigh]
    pictureUV_006fcfd2:
        FLD dword ptr [eax]
    pictureUV_006fcfd4:
        MOV eax, dword ptr [eax]
    pictureUV_006fcfd6:
        MOV dword ptr [ebp - 0x40], eax
    pictureUV_006fcfd9:
        JMP pictureUV_006fcfde
    pictureUV_006fcfdb:
        FST dword ptr [ebp - 0x40]
    pictureUV_006fcfde:
        FXCH st(1)
    pictureUV_006fcfe0:
        FCOM st(5)
    pictureUV_006fcfe2:
        FNSTSW ax
    pictureUV_006fcfe4:
        SAHF 
    pictureUV_006fcfe5:
        JAE pictureUV_006fcfee
    pictureUV_006fcfe7:
        MOV edx, dword ptr [pictureClampLow]
    pictureUV_006fcfec:
        JMP pictureUV_006fcff3
    pictureUV_006fcfee:
        MOV edx, dword ptr [pictureClampHigh]
    pictureUV_006fcff3:
        FXCH st(4)
    pictureUV_006fcff5:
        FCOM dword ptr [edx]
    pictureUV_006fcff7:
        FNSTSW ax
    pictureUV_006fcff9:
        SAHF 
    pictureUV_006fcffa:
        JAE pictureUV_006fd022
    pictureUV_006fcffc:
        FSTP st(0)
    pictureUV_006fcffe:
        FXCH st(3)
    pictureUV_006fd000:
        FCOM st(4)
    pictureUV_006fd002:
        FNSTSW ax
    pictureUV_006fd004:
        SAHF 
    pictureUV_006fd005:
        JAE pictureUV_006fd00e
    pictureUV_006fd007:
        MOV eax, dword ptr [pictureClampLow]
    pictureUV_006fd00c:
        JMP pictureUV_006fd013
    pictureUV_006fd00e:
        MOV eax, dword ptr [pictureClampHigh]
    pictureUV_006fd013:
        FLD dword ptr [eax]
    pictureUV_006fd015:
        MOV eax, dword ptr [eax]
    pictureUV_006fd017:
        MOV dword ptr [ebp - 0x3c], eax
    pictureUV_006fd01a:
        FXCH st(4)
    pictureUV_006fd01c:
        FXCH st(1)
    pictureUV_006fd01e:
        FXCH st(4)
    pictureUV_006fd020:
        JMP pictureUV_006fd069
    pictureUV_006fd022:
        FXCH st(4)
    pictureUV_006fd024:
        FCOM st(5)
    pictureUV_006fd026:
        FNSTSW ax
    pictureUV_006fd028:
        SAHF 
    pictureUV_006fd029:
        JBE pictureUV_006fd032
    pictureUV_006fd02b:
        MOV edx, dword ptr [pictureClampLow]
    pictureUV_006fd030:
        JMP pictureUV_006fd037
    pictureUV_006fd032:
        MOV edx, dword ptr [pictureClampHigh]
    pictureUV_006fd037:
        FXCH st(4)
    pictureUV_006fd039:
        FCOM dword ptr [edx]
    pictureUV_006fd03b:
        FNSTSW ax
    pictureUV_006fd03d:
        SAHF 
    pictureUV_006fd03e:
        JBE pictureUV_006fd066
    pictureUV_006fd040:
        FSTP st(0)
    pictureUV_006fd042:
        FXCH st(3)
    pictureUV_006fd044:
        FCOM st(4)
    pictureUV_006fd046:
        FNSTSW ax
    pictureUV_006fd048:
        SAHF 
    pictureUV_006fd049:
        JBE pictureUV_006fd052
    pictureUV_006fd04b:
        MOV eax, dword ptr [pictureClampLow]
    pictureUV_006fd050:
        JMP pictureUV_006fd057
    pictureUV_006fd052:
        MOV eax, dword ptr [pictureClampHigh]
    pictureUV_006fd057:
        FLD dword ptr [eax]
    pictureUV_006fd059:
        MOV eax, dword ptr [eax]
    pictureUV_006fd05b:
        MOV dword ptr [ebp - 0x3c], eax
    pictureUV_006fd05e:
        FXCH st(4)
    pictureUV_006fd060:
        FXCH st(1)
    pictureUV_006fd062:
        FXCH st(4)
    pictureUV_006fd064:
        JMP pictureUV_006fd069
    pictureUV_006fd066:
        FST dword ptr [ebp - 0x3c]
    pictureUV_006fd069:
        FXCH st(4)
    pictureUV_006fd06b:
        FCOM st(5)
    pictureUV_006fd06d:
        FNSTSW ax
    pictureUV_006fd06f:
        SAHF 
    pictureUV_006fd070:
        JAE pictureUV_006fd079
    pictureUV_006fd072:
        MOV edx, dword ptr [pictureClampLow]
    pictureUV_006fd077:
        JMP pictureUV_006fd07e
    pictureUV_006fd079:
        MOV edx, dword ptr [pictureClampHigh]
    pictureUV_006fd07e:
        FXCH st(3)
    pictureUV_006fd080:
        FCOM dword ptr [edx]
    pictureUV_006fd082:
        FNSTSW ax
    pictureUV_006fd084:
        SAHF 
    pictureUV_006fd085:
        JAE pictureUV_006fd0ad
    pictureUV_006fd087:
        FSTP st(0)
    pictureUV_006fd089:
        FXCH st(2)
    pictureUV_006fd08b:
        FCOM st(4)
    pictureUV_006fd08d:
        FNSTSW ax
    pictureUV_006fd08f:
        SAHF 
    pictureUV_006fd090:
        JAE pictureUV_006fd099
    pictureUV_006fd092:
        MOV eax, dword ptr [pictureClampLow]
    pictureUV_006fd097:
        JMP pictureUV_006fd09e
    pictureUV_006fd099:
        MOV eax, dword ptr [pictureClampHigh]
    pictureUV_006fd09e:
        FLD dword ptr [eax]
    pictureUV_006fd0a0:
        MOV eax, dword ptr [eax]
    pictureUV_006fd0a2:
        MOV dword ptr [ebp - 0x38], eax
    pictureUV_006fd0a5:
        FXCH st(3)
    pictureUV_006fd0a7:
        FXCH st(1)
    pictureUV_006fd0a9:
        FXCH st(3)
    pictureUV_006fd0ab:
        JMP pictureUV_006fd0f4
    pictureUV_006fd0ad:
        FXCH st(3)
    pictureUV_006fd0af:
        FCOM st(5)
    pictureUV_006fd0b1:
        FNSTSW ax
    pictureUV_006fd0b3:
        SAHF 
    pictureUV_006fd0b4:
        JBE pictureUV_006fd0bd
    pictureUV_006fd0b6:
        MOV edx, dword ptr [pictureClampLow]
    pictureUV_006fd0bb:
        JMP pictureUV_006fd0c2
    pictureUV_006fd0bd:
        MOV edx, dword ptr [pictureClampHigh]
    pictureUV_006fd0c2:
        FXCH st(3)
    pictureUV_006fd0c4:
        FCOM dword ptr [edx]
    pictureUV_006fd0c6:
        FNSTSW ax
    pictureUV_006fd0c8:
        SAHF 
    pictureUV_006fd0c9:
        JBE pictureUV_006fd0f1
    pictureUV_006fd0cb:
        FSTP st(0)
    pictureUV_006fd0cd:
        FXCH st(2)
    pictureUV_006fd0cf:
        FCOM st(4)
    pictureUV_006fd0d1:
        FNSTSW ax
    pictureUV_006fd0d3:
        SAHF 
    pictureUV_006fd0d4:
        JBE pictureUV_006fd0dd
    pictureUV_006fd0d6:
        MOV eax, dword ptr [pictureClampLow]
    pictureUV_006fd0db:
        JMP pictureUV_006fd0e2
    pictureUV_006fd0dd:
        MOV eax, dword ptr [pictureClampHigh]
    pictureUV_006fd0e2:
        FLD dword ptr [eax]
    pictureUV_006fd0e4:
        MOV eax, dword ptr [eax]
    pictureUV_006fd0e6:
        MOV dword ptr [ebp - 0x38], eax
    pictureUV_006fd0e9:
        FXCH st(3)
    pictureUV_006fd0eb:
        FXCH st(1)
    pictureUV_006fd0ed:
        FXCH st(3)
    pictureUV_006fd0ef:
        JMP pictureUV_006fd0f4
    pictureUV_006fd0f1:
        FST dword ptr [ebp - 0x38]
    pictureUV_006fd0f4:
        FXCH st(3)
    pictureUV_006fd0f6:
        FCOM st(5)
    pictureUV_006fd0f8:
        FNSTSW ax
    pictureUV_006fd0fa:
        SAHF 
    pictureUV_006fd0fb:
        JAE pictureUV_006fd104
    pictureUV_006fd0fd:
        MOV edx, dword ptr [pictureClampLow]
    pictureUV_006fd102:
        JMP pictureUV_006fd109
    pictureUV_006fd104:
        MOV edx, dword ptr [pictureClampHigh]
    pictureUV_006fd109:
        FXCH st(2)
    pictureUV_006fd10b:
        FCOM dword ptr [edx]
    pictureUV_006fd10d:
        FNSTSW ax
    pictureUV_006fd10f:
        SAHF 
    pictureUV_006fd110:
        JAE pictureUV_006fd136
    pictureUV_006fd112:
        FSTP st(0)
    pictureUV_006fd114:
        FXCH st(1)
    pictureUV_006fd116:
        FCOMP st(4)
    pictureUV_006fd118:
        FXCH st(3)
    pictureUV_006fd11a:
        FSTP st(0)
    pictureUV_006fd11c:
        FNSTSW ax
    pictureUV_006fd11e:
        SAHF 
    pictureUV_006fd11f:
        JAE pictureUV_006fd128
    pictureUV_006fd121:
        MOV eax, dword ptr [pictureClampLow]
    pictureUV_006fd126:
        JMP pictureUV_006fd12d
    pictureUV_006fd128:
        MOV eax, dword ptr [pictureClampHigh]
    pictureUV_006fd12d:
        FLD dword ptr [eax]
    pictureUV_006fd12f:
        MOV eax, dword ptr [eax]
    pictureUV_006fd131:
        MOV dword ptr [ebp - 0x34], eax
    pictureUV_006fd134:
        JMP pictureUV_006fd17f
    pictureUV_006fd136:
        FXCH st(2)
    pictureUV_006fd138:
        FCOM st(5)
    pictureUV_006fd13a:
        FNSTSW ax
    pictureUV_006fd13c:
        SAHF 
    pictureUV_006fd13d:
        JBE pictureUV_006fd146
    pictureUV_006fd13f:
        MOV edx, dword ptr [pictureClampLow]
    pictureUV_006fd144:
        JMP pictureUV_006fd14b
    pictureUV_006fd146:
        MOV edx, dword ptr [pictureClampHigh]
    pictureUV_006fd14b:
        FXCH st(2)
    pictureUV_006fd14d:
        FCOM dword ptr [edx]
    pictureUV_006fd14f:
        FNSTSW ax
    pictureUV_006fd151:
        SAHF 
    pictureUV_006fd152:
        JBE pictureUV_006fd178
    pictureUV_006fd154:
        FSTP st(0)
    pictureUV_006fd156:
        FXCH st(1)
    pictureUV_006fd158:
        FCOMP st(4)
    pictureUV_006fd15a:
        FXCH st(3)
    pictureUV_006fd15c:
        FSTP st(0)
    pictureUV_006fd15e:
        FNSTSW ax
    pictureUV_006fd160:
        SAHF 
    pictureUV_006fd161:
        JBE pictureUV_006fd16a
    pictureUV_006fd163:
        MOV eax, dword ptr [pictureClampLow]
    pictureUV_006fd168:
        JMP pictureUV_006fd16f
    pictureUV_006fd16a:
        MOV eax, dword ptr [pictureClampHigh]
    pictureUV_006fd16f:
        FLD dword ptr [eax]
    pictureUV_006fd171:
        MOV eax, dword ptr [eax]
    pictureUV_006fd173:
        MOV dword ptr [ebp - 0x34], eax
    pictureUV_006fd176:
        JMP pictureUV_006fd17f
    pictureUV_006fd178:
        FSTP st(2)
    pictureUV_006fd17a:
        FSTP st(4)
    pictureUV_006fd17c:
        FST dword ptr [ebp - 0x34]
    pictureUV_006fd17f:
        MOV eax, dword ptr [ebp - 0x40]
    pictureUV_006fd182:
        MOV edx, dword ptr [ebp - 0x3c]
    pictureUV_006fd185:
        MOV dword ptr [esi + edi*8 + 0x10], eax
    pictureUV_006fd189:
        MOV dword ptr [esi + edi*8 + 0x14], edx
    pictureUV_006fd18d:
        FXCH st(3)
    pictureUV_006fd18f:
        FST dword ptr [ebp - 0x50]
    pictureUV_006fd192:
        MOV ecx, dword ptr [ebp - 0x50]
    pictureUV_006fd195:
        FXCH st(3)
    pictureUV_006fd197:
        FST dword ptr [ebp - 0x4c]
    pictureUV_006fd19a:
        MOV eax, dword ptr [ebp - 0x4c]
    pictureUV_006fd19d:
        MOV dword ptr [esi + edi*8 + 0x18], ecx
    pictureUV_006fd1a1:
        MOV dword ptr [esi + edi*8 + 0x1c], eax
    pictureUV_006fd1a5:
        MOV eax, dword ptr [ebp - 0x38]
    pictureUV_006fd1a8:
        MOV dword ptr [esi + edi*8 + 0x20], eax
    pictureUV_006fd1ac:
        MOV eax, dword ptr [ebp - 0x34]
    pictureUV_006fd1af:
        MOV dword ptr [esi + edi*8 + 0x24], eax
    pictureUV_006fd1b3:
        FXCH st(1)
    pictureUV_006fd1b5:
        FST dword ptr [ebp - 0x58]
    pictureUV_006fd1b8:
        MOV eax, dword ptr [ebp - 0x58]
    pictureUV_006fd1bb:
        FXCH st(2)
    pictureUV_006fd1bd:
        FST dword ptr [ebp - 0x54]
    pictureUV_006fd1c0:
        MOV dword ptr [esi + edi*8 + 0x28], eax
    pictureUV_006fd1c4:
        MOV eax, dword ptr [ebp - 0x54]
    pictureUV_006fd1c7:
        MOV dword ptr [esi + edi*8 + 0x2c], eax
    pictureUV_006fd1cb:
        FXCH st(2)
    pictureUV_006fd1cd:
        FXCH st(1)
    pictureUV_006fd1cf:
        FSTP st(1)
    pictureUV_006fd1d1:
        FSTP st(1)
    pictureUV_006fd1d3:
        FSTP st(1)
    pictureUV_006fd1d5:
        FSTP st(0)
        JMP pictureUV_return
    pictureUV_006fd422:
        FSTP st(0)
    pictureUV_006fd424:
        JMP pictureUV_006fd1cf
    pictureUV_006fd429:
        FSTP st(0)
    pictureUV_006fd42b:
        JMP pictureUV_006fd1cf
    pictureUV_return:
        POP EDI
        POP ESI
        POP EBX
        MOV ESP,EBP
        POP EBP
        RET 0xc
    }
}
__declspec(naked) gui::GuiPicturePoint* __fastcall pictureCachedExtent(NativeGuiPictureSlot*,void*) {
    __asm {
    pictureCached_006fa8fc:
        PUSH edi
    pictureCached_006fa8fd:
        PUSH ebp
    pictureCached_006fa8fe:
        SUB esp, 8
    pictureCached_006fa901:
        MOV edi, ecx
    pictureCached_006fa903:
        LEA ebp, [edi + 0x2c]
    pictureCached_006fa906:
        FLD dword ptr [pictureConstant_00904d80]
    pictureCached_006fa90c:
        FCOM dword ptr [edi + 0x2c]
    pictureCached_006fa90f:
        FNSTSW ax
    pictureCached_006fa911:
        SAHF 
    pictureCached_006fa912:
        JE pictureCached_006fa943
    pictureCached_006fa914:
        FSTP st(0)
    pictureCached_006fa916:
        XOR edx, edx
    pictureCached_006fa918:
        TEST edx, edx
    pictureCached_006fa91a:
        JE pictureCached_006fa93b
    pictureCached_006fa91c:
        PUSH ebp
    pictureCached_006fa91d:
        MOV ecx, dword ptr [edi]
    pictureCached_006fa91f:
        LEA edx, [esp + 4]
    pictureCached_006fa923:
        CALL GetGameGuiPictureDimensions
    pictureCached_006fa928:
        FLD dword ptr [edi + 0x2c]
    pictureCached_006fa92b:
        FMUL dword ptr [esp]
    pictureCached_006fa92e:
        FSTP dword ptr [edi + 0x2c]
    pictureCached_006fa931:
        FLD dword ptr [edi + 0x30]
    pictureCached_006fa934:
        FMUL dword ptr [esp + 4]
    pictureCached_006fa938:
        FSTP dword ptr [edi + 0x30]
    pictureCached_006fa93b:
        MOV eax, ebp
    pictureCached_006fa93d:
        ADD esp, 8
    pictureCached_006fa940:
        POP ebp
    pictureCached_006fa941:
        POP edi
    pictureCached_006fa942:
        RET 
    pictureCached_006fa943:
        FCOM dword ptr [edi + 0x30]
    pictureCached_006fa946:
        FNSTSW ax
    pictureCached_006fa948:
        SAHF 
    pictureCached_006fa949:
        JNE pictureCached_006fa914
    pictureCached_006fa94b:
        FSTP st(0)
    pictureCached_006fa94d:
        MOV edx, 1
    pictureCached_006fa952:
        JMP pictureCached_006fa918
    }
}
