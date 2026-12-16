// Native control arithmetic; source transcribed from original PE bytes.
// Live ST0 comparisons and FST/FSTP boundaries are retained.
namespace native_control_math {
void __fastcall setValue(NativeGameGuiSliderRecord*,void*,float);
void __fastcall setStep(NativeGameGuiSliderRecord*,void*,float);
void __fastcall setPage(NativeGameGuiSliderRecord*,void*,float);
std::uint32_t __fastcall assignAndCompare(NativeGameGuiSliderRecord*,void*,float);
void __fastcall calculateBounds(NativeGameGuiNodeListDrawRecord*,void*,std::uint32_t,std::uint32_t);
static const std::uint32_t constant_00901ff8=0x00000000;
static const std::uint32_t constant_00901ffc=0x3f000000;
static const std::uint32_t constant_00902020=0x00000000;
static const std::uint32_t constant_00902024=0x3f000000;
static const std::uint32_t constant_00902034=0x00000000;
static const std::uint32_t constant_00902038=0x00000000;
static const std::uint32_t constant_00902080=0x40000000;
__declspec(naked) void __fastcall setValue(NativeGameGuiSliderRecord*,void*,float) {
    __asm {
        setValue_00607bf4: push edi
        setValue_00607bf5: push esi
        setValue_00607bf6: sub esp, 0xc
        setValue_00607bf9: mov esi, ecx
        setValue_00607bfb: fld dword ptr [esp + 0x18]
        setValue_00607bff: fld dword ptr [esi + 0x1c0]
        setValue_00607c05: fcom dword ptr constant_00901ff8
        setValue_00607c0b: fnstsw ax
        setValue_00607c0d: sahf
        setValue_00607c0e: jbe setValue_00607c3c
        setValue_00607c10: fdiv st(1), st(0)
        setValue_00607c12: fxch st(1)
        setValue_00607c14: fadd dword ptr constant_00901ffc
        setValue_00607c1a: fnstcw word ptr [esp]
        setValue_00607c1d: movzx eax, word ptr [esp]
        setValue_00607c21: and eax, 0xfffff3ff
        setValue_00607c26: or eax, 0x400
        setValue_00607c2b: mov dword ptr [esp + 8], eax
        setValue_00607c2f: fldcw word ptr [esp + 8]
        setValue_00607c33: frndint
        setValue_00607c35: fldcw word ptr [esp]
        setValue_00607c38: fmul st(0), st(1)
        setValue_00607c3a: fxch st(1)
        setValue_00607c3c: fstp st(0)
        setValue_00607c3e: lea edx, [esi + 0x1b0]
        setValue_00607c44: lea ecx, [esi + 0x1b4]
        setValue_00607c4a: fld dword ptr [edx]
        setValue_00607c4c: fld dword ptr [edx + 4]
        setValue_00607c4f: fcom st(1)
        setValue_00607c51: fnstsw ax
        setValue_00607c53: sahf
        setValue_00607c54: jbe setValue_00607c5a
        setValue_00607c56: mov edi, edx
        setValue_00607c58: jmp setValue_00607c5c
        setValue_00607c5a: mov edi, ecx
        setValue_00607c5c: fxch st(2)
        setValue_00607c5e: fcom dword ptr [edi]
        setValue_00607c60: fnstsw ax
        setValue_00607c62: sahf
        setValue_00607c63: jae setValue_00607c74
        setValue_00607c65: fstp st(0)
        setValue_00607c67: fcompp
        setValue_00607c69: fnstsw ax
        setValue_00607c6b: sahf
        setValue_00607c6c: jb setValue_00607c70
        setValue_00607c6e: mov edx, ecx
        setValue_00607c70: fld dword ptr [edx]
        setValue_00607c72: jmp setValue_00607c9f
        setValue_00607c74: fxch st(1)
        setValue_00607c76: fcom st(2)
        setValue_00607c78: fnstsw ax
        setValue_00607c7a: sahf
        setValue_00607c7b: jbe setValue_00607c81
        setValue_00607c7d: mov edi, edx
        setValue_00607c7f: jmp setValue_00607c83
        setValue_00607c81: mov edi, ecx
        setValue_00607c83: fxch st(1)
        setValue_00607c85: fcom dword ptr [edi]
        setValue_00607c87: fnstsw ax
        setValue_00607c89: sahf
        setValue_00607c8a: jbe setValue_00607c9b
        setValue_00607c8c: fstp st(0)
        setValue_00607c8e: fcompp
        setValue_00607c90: fnstsw ax
        setValue_00607c92: sahf
        setValue_00607c93: ja setValue_00607c97
        setValue_00607c95: mov edx, ecx
        setValue_00607c97: fld dword ptr [edx]
        setValue_00607c99: jmp setValue_00607c9f
        setValue_00607c9b: fstp st(1)
        setValue_00607c9d: fstp st(1)
        setValue_00607c9f: fstp dword ptr [esi + 0x1b8]
        setValue_00607ca5: add esp, 0xc
        setValue_00607ca8: pop esi
        setValue_00607ca9: pop edi
        setValue_00607caa: ret 4
    }
}
__declspec(naked) void __fastcall setStep(NativeGameGuiSliderRecord*,void*,float) {
    __asm {
        setStep_00609134: fld dword ptr [esp + 4]
        setStep_00609138: fld dword ptr constant_00902034
        setStep_0060913e: fcom st(1)
        setStep_00609140: fnstsw ax
        setStep_00609142: sahf
        setStep_00609143: fxch st(1)
        setStep_00609145: ja setStep_00609149
        setStep_00609147: fst st(1)
        setStep_00609149: fstp st(0)
        setStep_0060914b: fstp dword ptr [ecx + 0x1c0]
        setStep_00609151: ret 4
    }
}
__declspec(naked) void __fastcall setPage(NativeGameGuiSliderRecord*,void*,float) {
    __asm {
        setPage_00609154: fld dword ptr [esp + 4]
        setPage_00609158: fld dword ptr constant_00902038
        setPage_0060915e: fcom st(1)
        setPage_00609160: fnstsw ax
        setPage_00609162: sahf
        setPage_00609163: fxch st(1)
        setPage_00609165: ja setPage_00609169
        setPage_00609167: fst st(1)
        setPage_00609169: fstp st(0)
        setPage_0060916b: fstp dword ptr [ecx + 0x1bc]
        setPage_00609171: ret 4
    }
}
__declspec(naked) std::uint32_t __fastcall assignAndCompare(NativeGameGuiSliderRecord*,void*,float) {
    __asm {
        push ebp
        mov ebp,esp
        sub esp,0x30
        push ebx
        push esi
        push edi
        mov [ebp-0x14],ecx
        assignAndCompare_00608712: fld dword ptr [ebp + 8]
        assignAndCompare_00608715: fld dword ptr [ecx + 0x1b8]
        assignAndCompare_0060871b: fld dword ptr [ecx + 0x1c0]
        assignAndCompare_00608721: fcom dword ptr constant_00902020
        assignAndCompare_00608727: fnstsw ax
        assignAndCompare_00608729: sahf
        assignAndCompare_0060872a: jbe assignAndCompare_00608756
        assignAndCompare_0060872c: fdiv st(2), st(0)
        assignAndCompare_0060872e: fxch st(2)
        assignAndCompare_00608730: fadd dword ptr constant_00902024
        assignAndCompare_00608736: fnstcw word ptr [ebp - 0x2c]
        assignAndCompare_00608739: movzx eax, word ptr [ebp - 0x2c]
        assignAndCompare_0060873d: and eax, 0xfffff3ff
        assignAndCompare_00608742: or eax, 0x400
        assignAndCompare_00608747: mov dword ptr [ebp - 0x24], eax
        assignAndCompare_0060874a: fldcw word ptr [ebp - 0x24]
        assignAndCompare_0060874d: frndint
        assignAndCompare_0060874f: fldcw word ptr [ebp - 0x2c]
        assignAndCompare_00608752: fmul st(0), st(2)
        assignAndCompare_00608754: fxch st(2)
        assignAndCompare_00608756: fstp st(0)
        assignAndCompare_00608758: mov edx, ecx
        assignAndCompare_0060875a: lea ebx, [edx + 0x1b0]
        assignAndCompare_00608760: lea ecx, [edx + 0x1b4]
        assignAndCompare_00608766: fld dword ptr [ebx]
        assignAndCompare_00608768: fld dword ptr [ebx + 4]
        assignAndCompare_0060876b: fcom st(1)
        assignAndCompare_0060876d: fnstsw ax
        assignAndCompare_0060876f: sahf
        assignAndCompare_00608770: jbe assignAndCompare_00608776
        assignAndCompare_00608772: mov edx, ebx
        assignAndCompare_00608774: jmp assignAndCompare_00608778
        assignAndCompare_00608776: mov edx, ecx
        assignAndCompare_00608778: fxch st(3)
        assignAndCompare_0060877a: fcom dword ptr [edx]
        assignAndCompare_0060877c: fnstsw ax
        assignAndCompare_0060877e: sahf
        assignAndCompare_0060877f: jae assignAndCompare_00608796
        assignAndCompare_00608781: fstp st(0)
        assignAndCompare_00608783: fcomp st(2)
        assignAndCompare_00608785: fxch st(1)
        assignAndCompare_00608787: fstp st(0)
        assignAndCompare_00608789: fnstsw ax
        assignAndCompare_0060878b: sahf
        assignAndCompare_0060878c: jb assignAndCompare_00608790
        assignAndCompare_0060878e: mov ebx, ecx
        assignAndCompare_00608790: fld dword ptr [ebx]
        assignAndCompare_00608792: fxch st(1)
        assignAndCompare_00608794: jmp assignAndCompare_006087c7
        assignAndCompare_00608796: fxch st(1)
        assignAndCompare_00608798: fcom st(3)
        assignAndCompare_0060879a: fnstsw ax
        assignAndCompare_0060879c: sahf
        assignAndCompare_0060879d: jbe assignAndCompare_006087a3
        assignAndCompare_0060879f: mov edx, ebx
        assignAndCompare_006087a1: jmp assignAndCompare_006087a5
        assignAndCompare_006087a3: mov edx, ecx
        assignAndCompare_006087a5: fxch st(1)
        assignAndCompare_006087a7: fcom dword ptr [edx]
        assignAndCompare_006087a9: fnstsw ax
        assignAndCompare_006087ab: sahf
        assignAndCompare_006087ac: jbe assignAndCompare_006087c3
        assignAndCompare_006087ae: fstp st(0)
        assignAndCompare_006087b0: fcomp st(2)
        assignAndCompare_006087b2: fxch st(1)
        assignAndCompare_006087b4: fstp st(0)
        assignAndCompare_006087b6: fnstsw ax
        assignAndCompare_006087b8: sahf
        assignAndCompare_006087b9: ja assignAndCompare_006087bd
        assignAndCompare_006087bb: mov ebx, ecx
        assignAndCompare_006087bd: fld dword ptr [ebx]
        assignAndCompare_006087bf: fxch st(1)
        assignAndCompare_006087c1: jmp assignAndCompare_006087c7
        assignAndCompare_006087c3: fstp st(1)
        assignAndCompare_006087c5: fstp st(2)
        assignAndCompare_006087c7: mov edx, dword ptr [ebp - 0x14]
        assignAndCompare_006087ca: fcomp st(1)
        assignAndCompare_006087cc: fnstsw ax
        assignAndCompare_006087ce: sahf
        assignAndCompare_006087cf: fstp dword ptr [edx + 0x1b8]
        setne al
        movzx eax,al
        pop edi
        pop esi
        pop ebx
        mov esp,ebp
        pop ebp
        ret 4
    }
}
__declspec(naked) void __fastcall calculateBounds(NativeGameGuiNodeListDrawRecord*,void*,std::uint32_t,std::uint32_t) {
    __asm {
        push ebp
        mov ebp,esp
        sub esp,0x20
        push ebx
        push esi
        push edi
        mov [ebp-0x18],ecx
        mov eax,[ebp+8]
        mov [ebp-0x20],eax
        mov eax,[ebp+0xc]
        mov [ebp-0x1c],eax
        mov eax,ecx
        mov ecx,[eax+0x104]
        calculateBounds_0060d080: mov edx, dword ptr [eax + 0x108]
        calculateBounds_0060d086: mov ebx, dword ptr [edx]
        calculateBounds_0060d088: fld dword ptr [ebx + 0x48]
        calculateBounds_0060d08b: fld st(0)
        calculateBounds_0060d08d: mov esi, 1
        calculateBounds_0060d092: fld dword ptr [eax + 0x48]
        calculateBounds_0060d095: fsub st(1), st(0)
        calculateBounds_0060d097: cmp ecx, 1
        calculateBounds_0060d09a: fxch st(2)
        calculateBounds_0060d09c: fadd dword ptr [ebx + 0x50]
        calculateBounds_0060d09f: fsub st(0), st(2)
        calculateBounds_0060d0a1: fld dword ptr [ebx + 0x44]
        calculateBounds_0060d0a4: fld st(0)
        calculateBounds_0060d0a6: fld dword ptr [eax + 0x44]
        calculateBounds_0060d0a9: fsub st(1), st(0)
        calculateBounds_0060d0ab: fxch st(2)
        calculateBounds_0060d0ad: fadd dword ptr [ebx + 0x4c]
        calculateBounds_0060d0b0: fsub st(0), st(2)
        calculateBounds_0060d0b2: jle calculateBounds_008cbdae
        calculateBounds_0060d0b8: mov ebx, dword ptr [edx + esi*4]
        calculateBounds_0060d0bb: fld dword ptr [ebx + 0x48]
        calculateBounds_0060d0be: fsub st(0), st(6)
        calculateBounds_0060d0c0: fcom st(5)
        calculateBounds_0060d0c2: fnstsw ax
        calculateBounds_0060d0c4: sahf
        calculateBounds_0060d0c5: jae calculateBounds_0060d0cd
        calculateBounds_0060d0c7: fstp st(5)
        calculateBounds_0060d0c9: fld st(4)
        calculateBounds_0060d0cb: fxch st(5)
        calculateBounds_0060d0cd: fld dword ptr [ebx + 0x50]
        calculateBounds_0060d0d0: fadd st(0), st(1)
        calculateBounds_0060d0d2: fcom st(5)
        calculateBounds_0060d0d4: fnstsw ax
        calculateBounds_0060d0d6: sahf
        calculateBounds_0060d0d7: jbe calculateBounds_0060d0df
        calculateBounds_0060d0d9: fstp st(5)
        calculateBounds_0060d0db: fld st(4)
        calculateBounds_0060d0dd: fxch st(5)
        calculateBounds_0060d0df: fstp st(0)
        calculateBounds_0060d0e1: fld dword ptr [ebx + 0x44]
        calculateBounds_0060d0e4: fxch st(1)
        //Approved original quirk: compare relativeY with minX (not relativeX).
        calculateBounds_0060d0e6: fcomp st(3)
        calculateBounds_0060d0e8: fnstsw ax
        calculateBounds_0060d0ea: sahf
        calculateBounds_0060d0eb: jb calculateBounds_0060d0f1
        calculateBounds_0060d0ed: fsub st(0), st(3)
        calculateBounds_0060d0ef: jmp calculateBounds_0060d0fd
        calculateBounds_0060d0f1: fstp st(2)
        calculateBounds_0060d0f3: fxch st(1)
        calculateBounds_0060d0f5: fsub st(0), st(2)
        calculateBounds_0060d0f7: fld st(0)
        calculateBounds_0060d0f9: fxch st(2)
        calculateBounds_0060d0fb: fxch st(1)
        calculateBounds_0060d0fd: fadd dword ptr [ebx + 0x4c]
        calculateBounds_0060d100: fcom st(1)
        calculateBounds_0060d102: fnstsw ax
        calculateBounds_0060d104: sahf
        calculateBounds_0060d105: jbe calculateBounds_0060d109
        calculateBounds_0060d107: fst st(1)
        calculateBounds_0060d109: fstp st(0)
        calculateBounds_0060d10b: inc esi
        calculateBounds_0060d10c: cmp esi, ecx
        calculateBounds_0060d10e: jl calculateBounds_0060d0b8
        calculateBounds_0060d110: fstp st(2)
        calculateBounds_0060d112: fstp st(4)
        calculateBounds_0060d114: fstp dword ptr [ebp - 0x14]
        calculateBounds_0060d117: mov esi, dword ptr [ebp - 0x18]
        calculateBounds_0060d11a: fld st(1)
        calculateBounds_0060d11c: fld dword ptr [esi + 0x200]
        calculateBounds_0060d122: fld st(0)
        calculateBounds_0060d124: mov edx, dword ptr [ebp - 0x20]
        calculateBounds_0060d127: fld dword ptr [esi + 0x1d8]
        calculateBounds_0060d12d: fadd st(1), st(0)
        calculateBounds_0060d12f: fxch st(1)
        calculateBounds_0060d131: fsubr st(3), st(0)
        calculateBounds_0060d133: fxch st(3)
        calculateBounds_0060d135: fchs
        calculateBounds_0060d137: fxch st(3)
        calculateBounds_0060d139: fsub st(0), st(6)
        calculateBounds_0060d13b: fchs
        calculateBounds_0060d13d: fld dword ptr constant_00902080
        calculateBounds_0060d143: fmul st(3), st(0)
        calculateBounds_0060d145: fmulp st(2), st(0)
        calculateBounds_0060d147: fld dword ptr [esi + 0x50]
        calculateBounds_0060d14a: fsubr st(0), st(3)
        calculateBounds_0060d14c: fadd st(0), st(2)
        calculateBounds_0060d14e: fadd st(0), st(4)
        calculateBounds_0060d150: fsubrp st(6), st(0)
        calculateBounds_0060d152: fxch st(4)
        calculateBounds_0060d154: faddp st(5), st(0)
        calculateBounds_0060d156: fld dword ptr [esi + 0x1b0]
        calculateBounds_0060d15c: fcom st(3)
        calculateBounds_0060d15e: fnstsw ax
        calculateBounds_0060d160: sahf
        calculateBounds_0060d161: jae calculateBounds_0060d165
        calculateBounds_0060d163: fst st(3)
        calculateBounds_0060d165: fcom st(5)
        calculateBounds_0060d167: fnstsw ax
        calculateBounds_0060d169: sahf
        calculateBounds_0060d16a: fxch st(3)
        calculateBounds_0060d16c: fstp dword ptr [esi + 0x1b8]
        calculateBounds_0060d172: mov ebx, dword ptr [ebp - 0x1c]
        calculateBounds_0060d17b: fxch st(4)
        calculateBounds_0060d17d: ja calculateBounds_0060d181
        calculateBounds_0060d17f: fst st(2)
        calculateBounds_0060d181: fstp st(0)
        calculateBounds_0060d189: fxch st(1)
        calculateBounds_0060d18b: fstp dword ptr [esi + 0x1b4]
        calculateBounds_0060d191: fsub dword ptr [esi + 0x4c]
        calculateBounds_0060d194: faddp st(2), st(0)
        calculateBounds_0060d196: fadd st(1), st(0)
        calculateBounds_0060d198: fxch st(2)
        calculateBounds_0060d19a: fsubp st(1), st(0)
        calculateBounds_0060d19c: fadd dword ptr [ebp - 0x14]
        calculateBounds_0060d19f: fld dword ptr [esi + 0x1c0]
        calculateBounds_0060d1a5: fcom st(2)
        calculateBounds_0060d1a7: fnstsw ax
        calculateBounds_0060d1a9: sahf
        calculateBounds_0060d1aa: fcom st(1)
        calculateBounds_0060d1ac: fnstsw ax
        calculateBounds_0060d1ae: jae calculateBounds_0060d1b2
        calculateBounds_0060d1b0: fst st(2)
        calculateBounds_0060d1b2: sahf
        calculateBounds_0060d1b3: fxch st(2)
        calculateBounds_0060d1b5: fstp dword ptr [esi + 0x1c8]
        calculateBounds_0060d1bb: ja calculateBounds_0060d1bf
        calculateBounds_0060d1bd: fst st(1)
        calculateBounds_0060d1bf: fstp st(0)
        calculateBounds_0060d1c1: fstp dword ptr [esi + 0x1c4]
        calculateBounds_0060d1c7: mov byte ptr [esi + 0x1d0], 1
        calculateBounds_0060d1ce: mov dword ptr [esi + 0x1bc], edx
        calculateBounds_0060d1d4: mov dword ptr [esi + 0x1cc], ebx
        jmp calculateBounds_return
        calculateBounds_008cbdae: fstp st(2)
        calculateBounds_008cbdb0: fstp st(4)
        calculateBounds_008cbdb2: jmp calculateBounds_0060d114
        calculateBounds_return: pop edi
        pop esi
        pop ebx
        mov esp,ebp
        pop ebp
        ret 8
    }
}
} // namespace native_control_math
