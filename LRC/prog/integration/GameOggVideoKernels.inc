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
