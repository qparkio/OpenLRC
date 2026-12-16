const std::uint32_t videoConstant_00a24018[2] = {0x00100010u,0x00100010u};
const std::uint32_t videoConstant_00a24020[2] = {0x00800080u,0x00800080u};
const std::uint32_t videoConstant_00a24028[2] = {0x00800080u,0x00800080u};
const std::uint32_t videoConstant_00a24030[2] = {0x004a004au,0x004a004au};
const std::uint32_t videoConstant_00a24038[2] = {0x00190019u,0x00190019u};
const std::uint32_t videoConstant_00a24040[2] = {0x00340034u,0x00340034u};
const std::uint32_t videoConstant_00a24048[2] = {0x00810081u,0x00810081u};
const std::uint32_t videoConstant_00a24050[2] = {0x00660066u,0x00660066u};
__declspec(naked) void __cdecl videoYuvKernel(void*,std::int32_t,const unsigned char*,const unsigned char*,const unsigned char*,std::int32_t,std::int32_t,std::int32_t,std::int32_t,std::int32_t) { //00583960
    __asm {
    videoYuvKernel_00583960:
        PUSH ebx
    videoYuvKernel_00583961:
        PUSH esi
    videoYuvKernel_00583962:
        PUSH edi
    videoYuvKernel_00583963:
        PUSH ebp
    videoYuvKernel_00583964:
        SUB esp, 0x44
    videoYuvKernel_0058396a:
        MOV eax, dword ptr [esp + 0x74]
    videoYuvKernel_0058396e:
        ADD eax, 0xf
    videoYuvKernel_00583973:
        AND eax, 0xfffffff0
    videoYuvKernel_00583978:
        MOV dword ptr [esp + 0x34], eax
    videoYuvKernel_0058397c:
        MOV ebx, dword ptr [esp + 0x5c]
    videoYuvKernel_00583980:
        SUB ebx, eax
    videoYuvKernel_00583982:
        SUB ebx, eax
    videoYuvKernel_00583984:
        SUB ebx, eax
    videoYuvKernel_00583986:
        SUB ebx, eax
    videoYuvKernel_00583988:
        MOV dword ptr [esp + 0x40], ebx
    videoYuvKernel_0058398c:
        MOV ebx, dword ptr [esp + 0x6c]
    videoYuvKernel_00583990:
        SUB ebx, eax
    videoYuvKernel_00583992:
        MOV dword ptr [esp + 0x3c], ebx
    videoYuvKernel_00583996:
        MOV ebx, dword ptr [esp + 0x70]
    videoYuvKernel_0058399a:
        MOV ecx, eax
    videoYuvKernel_0058399c:
        SHR ecx, 1
    videoYuvKernel_0058399e:
        SUB ebx, ecx
    videoYuvKernel_005839a0:
        MOV dword ptr [esp + 0x38], ebx
    videoYuvKernel_005839a4:
        MOV esi, dword ptr [esp + 0x60]
    videoYuvKernel_005839a8:
        MOV edi, dword ptr [esp + 0x58]
    videoYuvKernel_005839ac:
        MOV edx, dword ptr [esp + 0x5c]
    videoYuvKernel_005839b0:
        MOV ebp, dword ptr [esp + 0x78]
    videoYuvKernel_005839b4:
        MOV ebx, dword ptr [esp + 0x7c]
    videoYuvKernel_005839b8:
        OR ebx, ebx
    videoYuvKernel_005839ba:
        JE videoYuvKernel_005839db
    videoYuvKernel_005839bc:
        XOR ebx, ebx
    videoYuvKernel_005839be:
        SUB ebx, eax
    videoYuvKernel_005839c0:
        SUB ebx, eax
    videoYuvKernel_005839c2:
        SUB ebx, eax
    videoYuvKernel_005839c4:
        SUB ebx, eax
    videoYuvKernel_005839c6:
        SUB ebx, edx
    videoYuvKernel_005839c8:
        MOV dword ptr [esp + 0x40], ebx
    videoYuvKernel_005839cc:
        MOV eax, ebp
    videoYuvKernel_005839ce:
        SUB eax, 1
    videoYuvKernel_005839d3:
        PUSH edx
    videoYuvKernel_005839d4:
        MUL edx
    videoYuvKernel_005839d6:
        POP edx
    videoYuvKernel_005839d7:
        ADD edi, eax
    videoYuvKernel_005839d9:
        NEG edx
    videoYuvKernel_005839db:
        MOV eax, dword ptr [esp + 0x6c]
    videoYuvKernel_005839df:
        MOV ebx, dword ptr [esp + 0x64]
    videoYuvKernel_005839e3:
        MOV ecx, dword ptr [esp + 0x68]
    videoYuvKernel_005839e7:
        PXOR mm7, mm7
    videoYuvKernel_005839ea:
        MOV dword ptr [esp + 0x30], ebp
    videoYuvKernel_005839ee:
        MOV ebp, dword ptr [esp + 0x34]
    videoYuvKernel_005839f2:
        MOVD mm2, dword ptr [ebx]
    videoYuvKernel_005839f5:
        MOVD mm3, dword ptr [ecx]
    videoYuvKernel_005839f8:
        PUNPCKLBW mm2, mm7
    videoYuvKernel_005839fb:
        PUNPCKLBW mm3, mm7
    videoYuvKernel_005839fe:
        PSUBSW mm2, qword ptr [videoConstant_00a24020]
    videoYuvKernel_00583a05:
        PSUBSW mm3, qword ptr [videoConstant_00a24028]
    videoYuvKernel_00583a0c:
        MOVQ mm4, mm2
    videoYuvKernel_00583a0f:
        MOVQ mm5, mm3
    videoYuvKernel_00583a12:
        PMULLW mm2, qword ptr [videoConstant_00a24038]
    videoYuvKernel_00583a19:
        PMULLW mm3, qword ptr [videoConstant_00a24040]
    videoYuvKernel_00583a20:
        MOVQ mm6, mm2
    videoYuvKernel_00583a23:
        PUNPCKHWD mm2, mm2
    videoYuvKernel_00583a26:
        PUNPCKLWD mm6, mm6
    videoYuvKernel_00583a29:
        PMULLW mm4, qword ptr [videoConstant_00a24048]
    videoYuvKernel_00583a30:
        MOVQ mm0, mm3
    videoYuvKernel_00583a33:
        PUNPCKHWD mm3, mm3
    videoYuvKernel_00583a36:
        PUNPCKLWD mm0, mm0
    videoYuvKernel_00583a39:
        PADDSW mm2, mm3
    videoYuvKernel_00583a3c:
        PADDSW mm6, mm0
    videoYuvKernel_00583a3f:
        PMULLW mm5, qword ptr [videoConstant_00a24050]
    videoYuvKernel_00583a46:
        MOVQ mm0, qword ptr [esi]
    videoYuvKernel_00583a49:
        MOVQ mm1, mm0
    videoYuvKernel_00583a4c:
        PUNPCKHBW mm1, mm7
    videoYuvKernel_00583a4f:
        PUNPCKLBW mm0, mm7
    videoYuvKernel_00583a52:
        PSUBSW mm0, qword ptr [videoConstant_00a24018]
    videoYuvKernel_00583a59:
        PSUBSW mm1, qword ptr [videoConstant_00a24018]
    videoYuvKernel_00583a60:
        PMULLW mm1, qword ptr [videoConstant_00a24030]
    videoYuvKernel_00583a67:
        PMULLW mm0, qword ptr [videoConstant_00a24030]
    videoYuvKernel_00583a6e:
        MOVQ qword ptr [esp + 8], mm1
    videoYuvKernel_00583a73:
        MOVQ qword ptr [esp], mm0
    videoYuvKernel_00583a77:
        PSUBSW mm1, mm2
    videoYuvKernel_00583a7a:
        PSUBSW mm0, mm6
    videoYuvKernel_00583a7d:
        PSRAW mm1, 6
    videoYuvKernel_00583a81:
        PSRAW mm0, 6
    videoYuvKernel_00583a85:
        PACKUSWB mm0, mm1
    videoYuvKernel_00583a88:
        MOVQ qword ptr [esp + 0x10], mm0
    videoYuvKernel_00583a8d:
        MOVQ mm0, qword ptr [esi + eax]
    videoYuvKernel_00583a91:
        MOVQ mm1, mm0
    videoYuvKernel_00583a94:
        PUNPCKHBW mm1, mm7
    videoYuvKernel_00583a97:
        PUNPCKLBW mm0, mm7
    videoYuvKernel_00583a9a:
        PSUBSW mm0, qword ptr [videoConstant_00a24018]
    videoYuvKernel_00583aa1:
        PSUBSW mm1, qword ptr [videoConstant_00a24018]
    videoYuvKernel_00583aa8:
        PMULLW mm1, qword ptr [videoConstant_00a24030]
    videoYuvKernel_00583aaf:
        PMULLW mm0, qword ptr [videoConstant_00a24030]
    videoYuvKernel_00583ab6:
        MOVQ mm3, mm1
    videoYuvKernel_00583ab9:
        PSUBSW mm1, mm2
    videoYuvKernel_00583abc:
        MOVQ mm2, mm0
    videoYuvKernel_00583abf:
        PSUBSW mm0, mm6
    videoYuvKernel_00583ac2:
        PSRAW mm1, 6
    videoYuvKernel_00583ac6:
        PSRAW mm0, 6
    videoYuvKernel_00583aca:
        PACKUSWB mm0, mm1
    videoYuvKernel_00583acd:
        MOVQ qword ptr [esp + 0x18], mm0
    videoYuvKernel_00583ad2:
        MOVQ mm0, mm4
    videoYuvKernel_00583ad5:
        PUNPCKHWD mm4, mm4
    videoYuvKernel_00583ad8:
        PUNPCKLWD mm0, mm0
    videoYuvKernel_00583adb:
        MOVQ mm1, mm3
    videoYuvKernel_00583ade:
        PADDSW mm3, mm4
    videoYuvKernel_00583ae1:
        MOVQ mm7, mm2
    videoYuvKernel_00583ae4:
        PADDSW mm2, mm0
    videoYuvKernel_00583ae7:
        PSRAW mm3, 6
    videoYuvKernel_00583aeb:
        PSRAW mm2, 6
    videoYuvKernel_00583aef:
        PACKUSWB mm2, mm3
    videoYuvKernel_00583af2:
        MOVQ qword ptr [esp + 0x28], mm2
    videoYuvKernel_00583af7:
        MOVQ mm3, qword ptr [esp + 8]
    videoYuvKernel_00583afc:
        MOVQ mm2, qword ptr [esp]
    videoYuvKernel_00583b00:
        MOVQ mm6, mm3
    videoYuvKernel_00583b03:
        PADDSW mm3, mm4
    videoYuvKernel_00583b06:
        MOVQ mm4, mm2
    videoYuvKernel_00583b09:
        PADDSW mm2, mm0
    videoYuvKernel_00583b0c:
        PSRAW mm3, 6
    videoYuvKernel_00583b10:
        PSRAW mm2, 6
    videoYuvKernel_00583b14:
        PACKUSWB mm2, mm3
    videoYuvKernel_00583b17:
        MOVQ qword ptr [esp + 0x20], mm2
    videoYuvKernel_00583b1c:
        MOVQ mm0, mm5
    videoYuvKernel_00583b1f:
        PUNPCKHWD mm5, mm5
    videoYuvKernel_00583b22:
        PUNPCKLWD mm0, mm0
    videoYuvKernel_00583b25:
        PADDSW mm1, mm5
    videoYuvKernel_00583b28:
        PADDSW mm7, mm0
    videoYuvKernel_00583b2b:
        PSRAW mm1, 6
    videoYuvKernel_00583b2f:
        PSRAW mm7, 6
    videoYuvKernel_00583b33:
        PACKUSWB mm7, mm1
    videoYuvKernel_00583b36:
        PADDSW mm6, mm5
    videoYuvKernel_00583b39:
        PADDSW mm4, mm0
    videoYuvKernel_00583b3c:
        PSRAW mm6, 6
    videoYuvKernel_00583b40:
        PSRAW mm4, 6
    videoYuvKernel_00583b44:
        PACKUSWB mm4, mm6
    videoYuvKernel_00583b47:
        MOVQ mm0, qword ptr [esp + 0x20]
    videoYuvKernel_00583b4c:
        MOVQ mm1, qword ptr [esp + 0x10]
    videoYuvKernel_00583b51:
        MOVQ mm6, mm7
    videoYuvKernel_00583b54:
        MOVQ mm2, mm0
    videoYuvKernel_00583b57:
        PUNPCKLBW mm2, mm4
    videoYuvKernel_00583b5a:
        PUNPCKHBW mm0, mm4
    videoYuvKernel_00583b5d:
        PXOR mm7, mm7
    videoYuvKernel_00583b60:
        MOVQ mm3, mm1
    videoYuvKernel_00583b63:
        PUNPCKLBW mm1, mm7
    videoYuvKernel_00583b66:
        PUNPCKHBW mm3, mm7
    videoYuvKernel_00583b69:
        MOVQ mm4, mm2
    videoYuvKernel_00583b6c:
        PUNPCKLBW mm2, mm1
    videoYuvKernel_00583b6f:
        PUNPCKHBW mm4, mm1
    videoYuvKernel_00583b72:
        MOVQ mm5, mm0
    videoYuvKernel_00583b75:
        PUNPCKLBW mm0, mm3
    videoYuvKernel_00583b78:
        PUNPCKHBW mm5, mm3
    videoYuvKernel_00583b7b:
        MOVQ qword ptr [edi], mm2
    videoYuvKernel_00583b7e:
        MOVQ qword ptr [edi + 8], mm4
    videoYuvKernel_00583b82:
        MOVQ qword ptr [edi + 0x10], mm0
    videoYuvKernel_00583b86:
        MOVQ qword ptr [edi + 0x18], mm5
    videoYuvKernel_00583b8a:
        MOVQ mm0, qword ptr [esp + 0x28]
    videoYuvKernel_00583b8f:
        MOVQ mm1, qword ptr [esp + 0x18]
    videoYuvKernel_00583b94:
        MOVQ mm2, mm0
    videoYuvKernel_00583b97:
        PUNPCKLBW mm2, mm6
    videoYuvKernel_00583b9a:
        PUNPCKHBW mm0, mm6
    videoYuvKernel_00583b9d:
        MOVQ mm3, mm1
    videoYuvKernel_00583ba0:
        PUNPCKLBW mm1, mm7
    videoYuvKernel_00583ba3:
        PUNPCKHBW mm3, mm7
    videoYuvKernel_00583ba6:
        MOVQ mm4, mm2
    videoYuvKernel_00583ba9:
        PUNPCKLBW mm2, mm1
    videoYuvKernel_00583bac:
        PUNPCKHBW mm4, mm1
    videoYuvKernel_00583baf:
        MOVQ mm5, mm0
    videoYuvKernel_00583bb2:
        PUNPCKLBW mm0, mm3
    videoYuvKernel_00583bb5:
        PUNPCKHBW mm5, mm3
    videoYuvKernel_00583bb8:
        MOVQ qword ptr [edi + edx], mm2
    videoYuvKernel_00583bbc:
        MOVQ qword ptr [edi + edx + 8], mm4
    videoYuvKernel_00583bc1:
        MOVQ qword ptr [edi + edx + 0x10], mm0
    videoYuvKernel_00583bc6:
        MOVQ qword ptr [edi + edx + 0x18], mm5
    videoYuvKernel_00583bcb:
        ADD edi, 0x20
    videoYuvKernel_00583bd1:
        ADD esi, 8
    videoYuvKernel_00583bd7:
        ADD ebx, 4
    videoYuvKernel_00583bdd:
        ADD ecx, 4
    videoYuvKernel_00583be3:
        SUB ebp, 8
    videoYuvKernel_00583be9:
        JG videoYuvKernel_005839f2
    videoYuvKernel_00583bef:
        MOV ebp, dword ptr [esp + 0x30]
    videoYuvKernel_00583bf3:
        ADD edi, dword ptr [esp + 0x40]
    videoYuvKernel_00583bf7:
        ADD esi, dword ptr [esp + 0x3c]
    videoYuvKernel_00583bfb:
        ADD edi, edx
    videoYuvKernel_00583bfd:
        ADD esi, eax
    videoYuvKernel_00583bff:
        ADD ebx, dword ptr [esp + 0x38]
    videoYuvKernel_00583c03:
        ADD ecx, dword ptr [esp + 0x38]
    videoYuvKernel_00583c07:
        SUB ebp, 2
    videoYuvKernel_00583c0d:
        JG videoYuvKernel_005839ea
    videoYuvKernel_00583c13:
        ADD esp, 0x44
    videoYuvKernel_00583c19:
        POP ebp
    videoYuvKernel_00583c1a:
        POP edi
    videoYuvKernel_00583c1b:
        POP esi
    videoYuvKernel_00583c1c:
        POP ebx
    videoYuvKernel_00583c1d:
        RET
    }
}
const std::uint32_t videoConstant_008fcd60 = 0x00000000u;
__declspec(naked) void __fastcall videoBudgetKernel(std::int32_t) { //00583784
    __asm {
    videoBudgetKernel_00583784:
        PUSH edi
    videoBudgetKernel_00583785:
        PUSH esi
    videoBudgetKernel_00583786:
        PUSH ebp
    videoBudgetKernel_00583787:
        PUSH ebx
    videoBudgetKernel_00583788:
        SUB esp, 0x2c
    videoBudgetKernel_0058378b:
        MOV ebp, ecx
    videoBudgetKernel_0058378d:
        PUSH eax
        MOV eax, dword ptr [videoPlayers]
        MOV ebx, dword ptr [eax + 4]
        POP eax
    videoBudgetKernel_00583793:
        TEST ebx, ebx
    videoBudgetKernel_00583795:
        JNE videoBudgetKernel_0058379f
    videoBudgetKernel_00583797:
        ADD esp, 0x2c
    videoBudgetKernel_0058379a:
        POP ebx
    videoBudgetKernel_0058379b:
        POP ebp
    videoBudgetKernel_0058379c:
        POP esi
    videoBudgetKernel_0058379d:
        POP edi
    videoBudgetKernel_0058379e:
        RET
    videoBudgetKernel_0058379f:
        FLD dword ptr [videoConstant_008fcd60]
    videoBudgetKernel_005837a5:
        PUSH eax
        MOV eax, dword ptr [videoWeights]
        CMP ebx, dword ptr [eax]
        POP eax
    videoBudgetKernel_005837ab:
        FSTP dword ptr [esp + 0x28]
    videoBudgetKernel_005837af:
        JG videoBudgetKernel_005837b9
    videoBudgetKernel_005837b1:
        PUSH eax
        MOV eax, dword ptr [videoWeights]
        MOV dword ptr [eax + 4], ebx
        POP eax
    videoBudgetKernel_005837b7:
        JMP videoBudgetKernel_005837f4
    videoBudgetKernel_005837b9:
        PUSH eax
        MOV eax, dword ptr [videoWeights]
        MOV edi, dword ptr [eax + 12]
        POP eax
    videoBudgetKernel_005837bf:
        LEA eax, [ebx + ebx]
    videoBudgetKernel_005837c2:
        ADD eax, eax
    videoBudgetKernel_005837c4:
        MOV edx, dword ptr [edi]
    videoBudgetKernel_005837c6:
        MOV ecx, edi
    videoBudgetKernel_005837c8:
        PUSH eax
    videoBudgetKernel_005837c9:
        PUSH eax
        MOV eax, dword ptr [videoWeights]
        MOV eax, dword ptr [eax + 8]
        XCHG eax, dword ptr [esp]
    videoBudgetKernel_005837cf:
        CALL dword ptr [edx + 0x20]
    videoBudgetKernel_005837d2:
        MOV esi, eax
    videoBudgetKernel_005837d4:
        MOV edx, dword ptr [edi]
    videoBudgetKernel_005837d6:
        MOV ecx, edi
    videoBudgetKernel_005837d8:
        PUSH esi
    videoBudgetKernel_005837d9:
        CALL dword ptr [edx + 8]
    videoBudgetKernel_005837dc:
        TEST esi, esi
    videoBudgetKernel_005837de:
        JE videoBudgetKernel_005837f4
    videoBudgetKernel_005837e0:
        PUSH eax
        MOV eax, dword ptr [videoWeights]
        MOV dword ptr [eax + 4], ebx
        POP eax
    videoBudgetKernel_005837e6:
        SHR eax, 2
    videoBudgetKernel_005837e9:
        PUSH ecx
        MOV ecx, dword ptr [videoWeights]
        MOV dword ptr [ecx], eax
        POP ecx
    videoBudgetKernel_005837ee:
        PUSH eax
        MOV eax, dword ptr [videoWeights]
        MOV dword ptr [eax + 8], esi
        POP eax
    videoBudgetKernel_005837f4:
        XOR eax, eax
    videoBudgetKernel_005837f6:
        TEST ebx, ebx
    videoBudgetKernel_005837f8:
        JLE videoBudgetKernel_0058384a
    videoBudgetKernel_005837fa:
        FLD dword ptr [esp + 0x28]
    videoBudgetKernel_005837fe:
        PUSH eax
        MOV eax, dword ptr [videoPlayers]
        MOV edx, dword ptr [eax + 8]
        POP eax
    videoBudgetKernel_00583804:
        MOV edx, dword ptr [edx + eax*4]
    videoBudgetKernel_00583807:
        MOVZX ecx, byte ptr [edx + 0x2c0]
    videoBudgetKernel_0058380e:
        INC eax
    videoBudgetKernel_0058380f:
        TEST ecx, ecx
    videoBudgetKernel_00583811:
        JNE videoBudgetKernel_00583823
    videoBudgetKernel_00583813:
        PUSH eax
        MOV eax, dword ptr [videoWeights]
        MOV edx, dword ptr [eax + 8]
        POP eax
    videoBudgetKernel_00583819:
        MOV dword ptr [edx + eax*4 - 4], 0
    videoBudgetKernel_00583821:
        JMP videoBudgetKernel_00583842
    videoBudgetKernel_00583823:
        MOV ecx, dword ptr [edx + 0x2b8]
    videoBudgetKernel_00583829:
        IMUL ecx, dword ptr [edx + 0x2bc]
    videoBudgetKernel_00583830:
        MOV dword ptr [esp], ecx
    videoBudgetKernel_00583833:
        PUSH eax
        MOV eax, dword ptr [videoWeights]
        MOV edx, dword ptr [eax + 8]
        POP eax
    videoBudgetKernel_00583839:
        FILD dword ptr [esp]
    videoBudgetKernel_0058383c:
        FADD st(1), st(0)
    videoBudgetKernel_0058383e:
        FSTP dword ptr [edx + eax*4 - 4]
    videoBudgetKernel_00583842:
        CMP eax, ebx
    videoBudgetKernel_00583844:
        JL videoBudgetKernel_005837fe
    videoBudgetKernel_00583846:
        FSTP dword ptr [esp + 0x28]
    videoBudgetKernel_0058384a:
        XOR ebx, ebx
    videoBudgetKernel_0058384c:
        PUSH eax
        MOV eax, dword ptr [videoPlayers]
        MOV edx, dword ptr [eax + 4]
        POP eax
    videoBudgetKernel_00583852:
        TEST edx, edx
    videoBudgetKernel_00583854:
        JLE videoBudgetKernel_005838b7
    videoBudgetKernel_00583856:
        PUSH eax
        MOV eax, dword ptr [videoWeights]
        MOV ecx, dword ptr [eax + 8]
        POP eax
    videoBudgetKernel_0058385c:
        FLD dword ptr [ecx + ebx*4]
    videoBudgetKernel_0058385f:
        FCOM dword ptr [videoConstant_008fcd60]
    videoBudgetKernel_00583865:
        FNSTSW ax
    videoBudgetKernel_00583867:
        SAHF
    videoBudgetKernel_00583868:
        JA videoBudgetKernel_0058386e
    videoBudgetKernel_0058386a:
        FSTP st(0)
    videoBudgetKernel_0058386c:
        JMP videoBudgetKernel_005838b2
    videoBudgetKernel_0058386e:
        FDIV dword ptr [esp + 0x28]
    videoBudgetKernel_00583872:
        PUSH ecx
        MOV ecx, dword ptr [videoPlayers]
        MOV eax, dword ptr [ecx + 8]
        POP ecx
    videoBudgetKernel_00583877:
        MOV ecx, dword ptr [eax + ebx*4]
    videoBudgetKernel_0058387a:
        MOV dword ptr [esp + 8], ebp
    videoBudgetKernel_0058387e:
        MOV esi, dword ptr [ecx]
    videoBudgetKernel_00583880:
        FILD dword ptr [esp + 8]
    videoBudgetKernel_00583884:
        FMULP st(1), st(0)
    videoBudgetKernel_00583886:
        FNSTCW word ptr [esp + 0x10]
    videoBudgetKernel_0058388a:
        MOVZX eax, word ptr [esp + 0x10]
    videoBudgetKernel_0058388f:
        OR eax, 0xc00
    videoBudgetKernel_00583894:
        MOV dword ptr [esp + 0x18], eax
    videoBudgetKernel_00583898:
        FLDCW word ptr [esp + 0x18]
    videoBudgetKernel_0058389c:
        FISTP dword ptr [esp + 0x20]
    videoBudgetKernel_005838a0:
        FLDCW word ptr [esp + 0x10]
    videoBudgetKernel_005838a4:
        MOV edx, dword ptr [esp + 0x20]
    videoBudgetKernel_005838a8:
        PUSH edx
    videoBudgetKernel_005838a9:
        CALL dword ptr [esi + 0x18]
    videoBudgetKernel_005838ac:
        PUSH eax
        MOV eax, dword ptr [videoPlayers]
        MOV edx, dword ptr [eax + 4]
        POP eax
    videoBudgetKernel_005838b2:
        INC ebx
    videoBudgetKernel_005838b3:
        CMP ebx, edx
    videoBudgetKernel_005838b5:
        JL videoBudgetKernel_00583856
    videoBudgetKernel_005838b7:
        ADD esp, 0x2c
    videoBudgetKernel_005838ba:
        POP ebx
    videoBudgetKernel_005838bb:
        POP ebp
    videoBudgetKernel_005838bc:
        POP esi
    videoBudgetKernel_005838bd:
        POP edi
    videoBudgetKernel_005838be:
        RET
    }
}
