// Generated from original PE by recovery/native/actor_gui_geometry_source.py.
// Complete internal branch closures; no original image calls at runtime.
// All x87 register destinations are explicit. Do not compile without /fp:strict.
namespace native_geometry {
void __fastcall evaluateHorizontal(const gui::WidgetGeometryExpression*,void*,const gui::WidgetGeometryMetrics*,const gui::WidgetGeometryRectangle*);
void __fastcall evaluateVertical(const gui::WidgetGeometryExpression*,void*,const gui::WidgetGeometryMetrics*,const gui::WidgetGeometryRectangle*);
void __fastcall computeGeometry(gui::WidgetGeometryRecord*,void*,const gui::WidgetGeometryMetrics*,const gui::WidgetGeometryRectangle*);
void __fastcall updateSliderGeometry(NativeGameGuiSliderRecord*,void*);
static const std::uint32_t constant_00901ac0=0x42c80000;
static const std::uint32_t constant_00901ac4=0x42c80000;
static const std::uint32_t constant_00901ac8=0x00000000;
static const std::uint32_t constant_00901acc=0x3f000000;
static const std::uint32_t constant_00902028=0x00000000;
static const std::uint32_t constant_0090202c=0x3f800000;
__declspec(naked) void __fastcall evaluateHorizontal(const gui::WidgetGeometryExpression*,void*,const gui::WidgetGeometryMetrics*,const gui::WidgetGeometryRectangle*) {
    __asm {
        evaluateHorizontal_005d904c: mov edx, dword ptr [esp + 4]
        evaluateHorizontal_005d9050: mov eax, dword ptr [esp + 8]
        evaluateHorizontal_005d9054: test edx, edx
        evaluateHorizontal_005d9056: fld dword ptr [ecx + 4]
        evaluateHorizontal_005d9059: je evaluateHorizontal_005d9088
        evaluateHorizontal_005d905b: fld dword ptr constant_00901ac0
        evaluateHorizontal_005d9061: fild dword ptr [edx + 8]
        evaluateHorizontal_005d9064: fmul dword ptr [ecx + 8]
        evaluateHorizontal_005d9067: fild dword ptr [edx + 0xc]
        evaluateHorizontal_005d906a: fmul dword ptr [ecx + 0xc]
        evaluateHorizontal_005d906d: faddp st(1), st(0)
        evaluateHorizontal_005d906f: fild dword ptr [edx]
        evaluateHorizontal_005d9071: fld dword ptr [ecx + 0x10]
        evaluateHorizontal_005d9074: fdiv st(0), st(3)
        evaluateHorizontal_005d9076: fmulp st(1), st(0)
        evaluateHorizontal_005d9078: faddp st(1), st(0)
        evaluateHorizontal_005d907a: fild dword ptr [edx + 4]
        evaluateHorizontal_005d907d: fld dword ptr [ecx + 0x14]
        evaluateHorizontal_005d9080: fdivrp st(3), st(0)
        evaluateHorizontal_005d9082: fmulp st(2), st(0)
        evaluateHorizontal_005d9084: faddp st(1), st(0)
        evaluateHorizontal_005d9086: faddp st(1), st(0)
        evaluateHorizontal_005d9088: test eax, eax
        evaluateHorizontal_005d908a: je evaluateHorizontal_005d90ab
        evaluateHorizontal_005d908c: fld dword ptr constant_00901ac0
        evaluateHorizontal_005d9092: fld dword ptr [ecx + 0x18]
        evaluateHorizontal_005d9095: fdiv st(0), st(1)
        evaluateHorizontal_005d9097: fmul dword ptr [eax + 8]
        evaluateHorizontal_005d909a: fld dword ptr [ecx + 0x1c]
        evaluateHorizontal_005d909d: fdivrp st(2), st(0)
        evaluateHorizontal_005d909f: fxch st(1)
        evaluateHorizontal_005d90a1: fmul dword ptr [eax + 0xc]
        evaluateHorizontal_005d90a4: faddp st(1), st(0)
        evaluateHorizontal_005d90a6: faddp st(1), st(0)
        evaluateHorizontal_005d90a8: ret 8
        evaluateHorizontal_005d90ab: test edx, edx
        evaluateHorizontal_005d90ad: je evaluateHorizontal_005d90a8
        evaluateHorizontal_005d90af: fld dword ptr constant_00901ac0
        evaluateHorizontal_005d90b5: fild dword ptr [edx]
        evaluateHorizontal_005d90b7: fld dword ptr [ecx + 0x18]
        evaluateHorizontal_005d90ba: fdiv st(0), st(2)
        evaluateHorizontal_005d90bc: fmulp st(1), st(0)
        evaluateHorizontal_005d90be: fild dword ptr [edx + 4]
        evaluateHorizontal_005d90c1: fld dword ptr [ecx + 0x1c]
        evaluateHorizontal_005d90c4: fdivrp st(3), st(0)
        evaluateHorizontal_005d90c6: fmulp st(2), st(0)
        evaluateHorizontal_005d90c8: faddp st(1), st(0)
        evaluateHorizontal_005d90ca: faddp st(1), st(0)
        evaluateHorizontal_005d90cc: ret 8
    }
}
__declspec(naked) void __fastcall evaluateVertical(const gui::WidgetGeometryExpression*,void*,const gui::WidgetGeometryMetrics*,const gui::WidgetGeometryRectangle*) {
    __asm {
        evaluateVertical_005d90d0: mov edx, dword ptr [esp + 4]
        evaluateVertical_005d90d4: mov eax, dword ptr [esp + 8]
        evaluateVertical_005d90d8: test edx, edx
        evaluateVertical_005d90da: fld dword ptr [ecx + 4]
        evaluateVertical_005d90dd: je evaluateVertical_005d910c
        evaluateVertical_005d90df: fld dword ptr constant_00901ac4
        evaluateVertical_005d90e5: fild dword ptr [edx + 8]
        evaluateVertical_005d90e8: fmul dword ptr [ecx + 8]
        evaluateVertical_005d90eb: fild dword ptr [edx + 0xc]
        evaluateVertical_005d90ee: fmul dword ptr [ecx + 0xc]
        evaluateVertical_005d90f1: faddp st(1), st(0)
        evaluateVertical_005d90f3: fild dword ptr [edx]
        evaluateVertical_005d90f5: fld dword ptr [ecx + 0x10]
        evaluateVertical_005d90f8: fdiv st(0), st(3)
        evaluateVertical_005d90fa: fmulp st(1), st(0)
        evaluateVertical_005d90fc: faddp st(1), st(0)
        evaluateVertical_005d90fe: fild dword ptr [edx + 4]
        evaluateVertical_005d9101: fld dword ptr [ecx + 0x14]
        evaluateVertical_005d9104: fdivrp st(3), st(0)
        evaluateVertical_005d9106: fmulp st(2), st(0)
        evaluateVertical_005d9108: faddp st(1), st(0)
        evaluateVertical_005d910a: faddp st(1), st(0)
        evaluateVertical_005d910c: test eax, eax
        evaluateVertical_005d910e: je evaluateVertical_005d912f
        evaluateVertical_005d9110: fld dword ptr constant_00901ac4
        evaluateVertical_005d9116: fld dword ptr [ecx + 0x18]
        evaluateVertical_005d9119: fdiv st(0), st(1)
        evaluateVertical_005d911b: fmul dword ptr [eax + 8]
        evaluateVertical_005d911e: fld dword ptr [ecx + 0x1c]
        evaluateVertical_005d9121: fdivrp st(2), st(0)
        evaluateVertical_005d9123: fxch st(1)
        evaluateVertical_005d9125: fmul dword ptr [eax + 0xc]
        evaluateVertical_005d9128: faddp st(1), st(0)
        evaluateVertical_005d912a: faddp st(1), st(0)
        evaluateVertical_005d912c: ret 8
        evaluateVertical_005d912f: test edx, edx
        evaluateVertical_005d9131: je evaluateVertical_005d912c
        evaluateVertical_005d9133: fld dword ptr constant_00901ac4
        evaluateVertical_005d9139: fild dword ptr [edx]
        evaluateVertical_005d913b: fld dword ptr [ecx + 0x18]
        evaluateVertical_005d913e: fdiv st(0), st(2)
        evaluateVertical_005d9140: fmulp st(1), st(0)
        evaluateVertical_005d9142: fild dword ptr [edx + 4]
        evaluateVertical_005d9145: fld dword ptr [ecx + 0x1c]
        evaluateVertical_005d9148: fdivrp st(3), st(0)
        evaluateVertical_005d914a: fmulp st(2), st(0)
        evaluateVertical_005d914c: faddp st(1), st(0)
        evaluateVertical_005d914e: faddp st(1), st(0)
        evaluateVertical_005d9150: ret 8
    }
}
__declspec(naked) void __fastcall computeGeometry(gui::WidgetGeometryRecord*,void*,const gui::WidgetGeometryMetrics*,const gui::WidgetGeometryRectangle*) {
    __asm {
        computeGeometry_005d938c: push edi
        computeGeometry_005d938d: push esi
        computeGeometry_005d938e: push ebp
        computeGeometry_005d938f: sub esp, 0x18
        computeGeometry_005d9392: mov edi, ecx
        computeGeometry_005d9394: mov esi, dword ptr [esp + 0x28]
        computeGeometry_005d9398: mov ebp, dword ptr [esp + 0x2c]
        computeGeometry_005d939c: lea ecx, [edi + 0x14]
        computeGeometry_005d939f: push ebp
        computeGeometry_005d93a0: push esi
        computeGeometry_005d93a1: call evaluateHorizontal
        computeGeometry_005d93a6: fstp dword ptr [esp + 0xc]
        computeGeometry_005d93aa: lea ecx, [edi + 0x3c]
        computeGeometry_005d93ad: push ebp
        computeGeometry_005d93ae: push esi
        computeGeometry_005d93af: call evaluateVertical
        computeGeometry_005d93b4: fstp dword ptr [esp + 0x10]
        computeGeometry_005d93b8: lea ecx, [edi + 0x64]
        computeGeometry_005d93bb: push ebp
        computeGeometry_005d93bc: push esi
        computeGeometry_005d93bd: call evaluateHorizontal
        computeGeometry_005d93c2: fstp dword ptr [esp + 0x14]
        computeGeometry_005d93c6: lea ecx, [edi + 0x8c]
        computeGeometry_005d93cc: push ebp
        computeGeometry_005d93cd: push esi
        computeGeometry_005d93ce: call evaluateVertical
        computeGeometry_005d93d3: fld dword ptr constant_00901ac8
        computeGeometry_005d93d9: fld dword ptr [esp + 0x14]
        computeGeometry_005d93dd: fcom st(1)
        computeGeometry_005d93df: fnstsw ax
        computeGeometry_005d93e1: sahf
        computeGeometry_005d93e2: fxch st(1)
        computeGeometry_005d93e4: jae computeGeometry_005d93e8
        computeGeometry_005d93e6: fst st(1)
        computeGeometry_005d93e8: fcom st(2)
        computeGeometry_005d93ea: fnstsw ax
        computeGeometry_005d93ec: sahf
        computeGeometry_005d93ed: fxch st(1)
        computeGeometry_005d93ef: fstp dword ptr [esp + 0x14]
        computeGeometry_005d93f3: jbe computeGeometry_005d93f7
        computeGeometry_005d93f5: fst st(1)
        computeGeometry_005d93f7: test ebp, ebp
        computeGeometry_005d93f9: je computeGeometry_005d9573
        computeGeometry_005d93ff: fstp st(0)
        computeGeometry_005d9401: fld dword ptr [ebp]
        computeGeometry_005d9404: fld dword ptr [ebp + 4]
        computeGeometry_005d9407: fld dword ptr [ebp + 8]
        computeGeometry_005d940a: fld dword ptr [ebp + 0xc]
        computeGeometry_005d940d: mov edx, dword ptr [edi + 0x10]
        computeGeometry_005d9410: mov eax, edx
        computeGeometry_005d9412: and eax, 3
        computeGeometry_005d9415: je computeGeometry_005d946d
        computeGeometry_005d9417: cmp eax, 1
        computeGeometry_005d941a: jne computeGeometry_005d943c
        computeGeometry_005d941c: fld dword ptr constant_00901acc
        computeGeometry_005d9422: fld dword ptr [esp + 0xc]
        computeGeometry_005d9426: faddp st(5), st(0)
        computeGeometry_005d9428: fxch st(2)
        computeGeometry_005d942a: fsub dword ptr [esp + 0x14]
        computeGeometry_005d942e: fmul st(0), st(2)
        computeGeometry_005d9430: faddp st(4), st(0)
        computeGeometry_005d9432: fxch st(3)
        computeGeometry_005d9434: fstp dword ptr [esp + 0xc]
        computeGeometry_005d9438: fxch st(2)
        computeGeometry_005d943a: jmp computeGeometry_005d9483
        computeGeometry_005d943c: fld dword ptr constant_00901acc
        computeGeometry_005d9442: cmp eax, 2
        computeGeometry_005d9445: jne computeGeometry_005d9461
        computeGeometry_005d9447: fld dword ptr [esp + 0xc]
        computeGeometry_005d944b: fadd dword ptr [esp + 0x14]
        computeGeometry_005d944f: fchs
        computeGeometry_005d9451: faddp st(5), st(0)
        computeGeometry_005d9453: fxch st(2)
        computeGeometry_005d9455: faddp st(4), st(0)
        computeGeometry_005d9457: fxch st(3)
        computeGeometry_005d9459: fstp dword ptr [esp + 0xc]
        computeGeometry_005d945d: fxch st(2)
        computeGeometry_005d945f: jmp computeGeometry_005d9483
        computeGeometry_005d9461: fstp st(4)
        computeGeometry_005d9463: fstp st(1)
        computeGeometry_005d9465: fld dword ptr [edi]
        computeGeometry_005d9467: fstp dword ptr [esp + 0xc]
        computeGeometry_005d946b: jmp computeGeometry_005d9483
        computeGeometry_005d946d: fstp st(1)
        computeGeometry_005d946f: fld dword ptr [esp + 0xc]
        computeGeometry_005d9473: faddp st(3), st(0)
        computeGeometry_005d9475: fxch st(2)
        computeGeometry_005d9477: fstp dword ptr [esp + 0xc]
        computeGeometry_005d947b: fld dword ptr constant_00901acc
        computeGeometry_005d9481: fxch st(2)
        computeGeometry_005d9483: and edx, 0xc
        computeGeometry_005d9486: je computeGeometry_005d94c3
        computeGeometry_005d9488: cmp edx, 4
        computeGeometry_005d948b: jne computeGeometry_005d949f
        computeGeometry_005d948d: fld dword ptr [esp + 0x10]
        computeGeometry_005d9491: faddp st(2), st(0)
        computeGeometry_005d9493: fsub st(0), st(3)
        computeGeometry_005d9495: fmul st(0), st(2)
        computeGeometry_005d9497: faddp st(1), st(0)
        computeGeometry_005d9499: fstp dword ptr [esp + 0x10]
        computeGeometry_005d949d: jmp computeGeometry_005d94cf
        computeGeometry_005d949f: cmp edx, 8
        computeGeometry_005d94a2: je computeGeometry_005d94b1
        computeGeometry_005d94a4: fstp st(1)
        computeGeometry_005d94a6: fstp st(0)
        computeGeometry_005d94a8: fld dword ptr [edi + 4]
        computeGeometry_005d94ab: fstp dword ptr [esp + 0x10]
        computeGeometry_005d94af: jmp computeGeometry_005d94cf
        computeGeometry_005d94b1: fld dword ptr [esp + 0x10]
        computeGeometry_005d94b5: fadd st(0), st(4)
        computeGeometry_005d94b7: fchs
        computeGeometry_005d94b9: faddp st(2), st(0)
        computeGeometry_005d94bb: faddp st(1), st(0)
        computeGeometry_005d94bd: fstp dword ptr [esp + 0x10]
        computeGeometry_005d94c1: jmp computeGeometry_005d94cf
        computeGeometry_005d94c3: fstp st(0)
        computeGeometry_005d94c5: fld dword ptr [esp + 0x10]
        computeGeometry_005d94c9: faddp st(1), st(0)
        computeGeometry_005d94cb: fstp dword ptr [esp + 0x10]
        computeGeometry_005d94cf: fld dword ptr [esp + 0xc]
        computeGeometry_005d94d3: fadd st(0), st(1)
        computeGeometry_005d94d5: fnstcw word ptr [esp]
        computeGeometry_005d94d8: movzx eax, word ptr [esp]
        computeGeometry_005d94dc: and eax, 0xfffff3ff
        computeGeometry_005d94e1: or eax, 0x400
        computeGeometry_005d94e6: mov dword ptr [esp + 8], eax
        computeGeometry_005d94ea: fldcw word ptr [esp + 8]
        computeGeometry_005d94ee: frndint
        computeGeometry_005d94f0: fldcw word ptr [esp]
        computeGeometry_005d94f3: fstp dword ptr [edi]
        computeGeometry_005d94f5: fld dword ptr [esp + 0x10]
        computeGeometry_005d94f9: fadd st(0), st(1)
        computeGeometry_005d94fb: fnstcw word ptr [esp]
        computeGeometry_005d94fe: movzx eax, word ptr [esp]
        computeGeometry_005d9502: and eax, 0xfffff3ff
        computeGeometry_005d9507: or eax, 0x400
        computeGeometry_005d950c: mov dword ptr [esp + 8], eax
        computeGeometry_005d9510: fldcw word ptr [esp + 8]
        computeGeometry_005d9514: frndint
        computeGeometry_005d9516: fldcw word ptr [esp]
        computeGeometry_005d9519: fstp dword ptr [edi + 4]
        computeGeometry_005d951c: fld dword ptr [esp + 0x14]
        computeGeometry_005d9520: fadd st(0), st(1)
        computeGeometry_005d9522: fxch st(2)
        computeGeometry_005d9524: faddp st(1), st(0)
        computeGeometry_005d9526: fxch st(1)
        computeGeometry_005d9528: fnstcw word ptr [esp]
        computeGeometry_005d952b: movzx eax, word ptr [esp]
        computeGeometry_005d952f: and eax, 0xfffff3ff
        computeGeometry_005d9534: or eax, 0x400
        computeGeometry_005d9539: mov dword ptr [esp + 8], eax
        computeGeometry_005d953d: fldcw word ptr [esp + 8]
        computeGeometry_005d9541: frndint
        computeGeometry_005d9543: fldcw word ptr [esp]
        computeGeometry_005d9546: fstp dword ptr [edi + 8]
        computeGeometry_005d9549: fnstcw word ptr [esp]
        computeGeometry_005d954c: movzx eax, word ptr [esp]
        computeGeometry_005d9550: and eax, 0xfffff3ff
        computeGeometry_005d9555: or eax, 0x400
        computeGeometry_005d955a: mov dword ptr [esp + 8], eax
        computeGeometry_005d955e: fldcw word ptr [esp + 8]
        computeGeometry_005d9562: frndint
        computeGeometry_005d9564: fldcw word ptr [esp]
        computeGeometry_005d9567: fstp dword ptr [edi + 0xc]
        computeGeometry_005d956a: add esp, 0x18
        computeGeometry_005d956d: pop ebp
        computeGeometry_005d956e: pop esi
        computeGeometry_005d956f: pop edi
        computeGeometry_005d9570: ret 8
        computeGeometry_005d9573: fld dword ptr constant_00901ac8
        computeGeometry_005d9579: test esi, esi
        computeGeometry_005d957b: je computeGeometry_005d9587
        computeGeometry_005d957d: fild dword ptr [esi]
        computeGeometry_005d957f: fild dword ptr [esi + 4]
        computeGeometry_005d9582: jmp computeGeometry_005d940d
        computeGeometry_005d9587: fld dword ptr [esp + 0x14]
        computeGeometry_005d958b: fld st(3)
        computeGeometry_005d958d: jmp computeGeometry_005d940d
    }
}
__declspec(naked) void __fastcall updateSliderGeometry(NativeGameGuiSliderRecord*,void*) {
    __asm {
        updateSliderGeometry_00608a94: push esi
        updateSliderGeometry_00608a95: push ebp
        updateSliderGeometry_00608a96: push ebx
        updateSliderGeometry_00608a97: push esi
        updateSliderGeometry_00608a98: mov esi, ecx
        updateSliderGeometry_00608a9a: lea ebp, [esi + 0x1ec]
        updateSliderGeometry_00608aa0: xor edx, edx
        updateSliderGeometry_00608aa2: lea ebx, [esi + 0x44]
        updateSliderGeometry_00608aa5: mov eax, dword ptr [esi + 0x50]
        updateSliderGeometry_00608aa8: mov dword ptr [esi + 0x21c], edx
        updateSliderGeometry_00608aae: mov dword ptr [esi + 0x218], edx
        updateSliderGeometry_00608ab4: mov dword ptr [esi + 0x214], edx
        updateSliderGeometry_00608aba: mov dword ptr [esi + 0x210], edx
        updateSliderGeometry_00608ac0: mov dword ptr [esi + 0x20c], edx
        updateSliderGeometry_00608ac6: mov dword ptr [esi + 0x208], edx
        updateSliderGeometry_00608acc: mov dword ptr [esi + 0x244], edx
        updateSliderGeometry_00608ad2: mov dword ptr [esi + 0x240], edx
        updateSliderGeometry_00608ad8: mov dword ptr [esi + 0x23c], edx
        updateSliderGeometry_00608ade: mov dword ptr [esi + 0x238], edx
        updateSliderGeometry_00608ae4: mov dword ptr [esi + 0x234], edx
        updateSliderGeometry_00608aea: mov dword ptr [esi + 0x230], edx
        updateSliderGeometry_00608af0: mov dword ptr [esi + 0x26c], edx
        updateSliderGeometry_00608af6: mov dword ptr [esi + 0x268], edx
        updateSliderGeometry_00608afc: mov dword ptr [esi + 0x264], edx
        updateSliderGeometry_00608b02: mov dword ptr [esi + 0x260], edx
        updateSliderGeometry_00608b08: mov dword ptr [esi + 0x25c], edx
        updateSliderGeometry_00608b0e: mov dword ptr [esi + 0x258], edx
        updateSliderGeometry_00608b14: mov dword ptr [esi + 0x294], edx
        updateSliderGeometry_00608b1a: mov dword ptr [esi + 0x290], edx
        updateSliderGeometry_00608b20: mov dword ptr [esi + 0x28c], edx
        updateSliderGeometry_00608b26: mov dword ptr [esi + 0x288], edx
        updateSliderGeometry_00608b2c: mov dword ptr [esi + 0x284], edx
        updateSliderGeometry_00608b32: mov dword ptr [esi + 0x280], edx
        updateSliderGeometry_00608b38: mov dword ptr [esi + 0x1fc], edx
        updateSliderGeometry_00608b3e: mov dword ptr [esi + 0x22c], edx
        updateSliderGeometry_00608b44: mov dword ptr [esi + 0x27c], eax
        updateSliderGeometry_00608b4a: mov eax, dword ptr [esi + 0x4c]
        updateSliderGeometry_00608b4d: mov dword ptr [esi + 0x204], edx
        updateSliderGeometry_00608b53: mov dword ptr [esi + 0x254], eax
        updateSliderGeometry_00608b59: movzx eax, byte ptr [esi + 0x2a0]
        updateSliderGeometry_00608b60: test eax, eax
        updateSliderGeometry_00608b62: je updateSliderGeometry_00608b6c
        updateSliderGeometry_00608b64: fld dword ptr [esi + 0x4c]
        updateSliderGeometry_00608b67: fstp dword ptr [esp]
        updateSliderGeometry_00608b6a: jmp updateSliderGeometry_00608b72
        updateSliderGeometry_00608b6c: fld dword ptr [esi + 0x50]
        updateSliderGeometry_00608b6f: fstp dword ptr [esp]
        updateSliderGeometry_00608b72: je updateSliderGeometry_00608b88
        updateSliderGeometry_00608b74: lea ecx, [esi + 0x1c4]
        updateSliderGeometry_00608b7a: push ebx
        updateSliderGeometry_00608b7b: push dword ptr [esi + 0x1a4]
        updateSliderGeometry_00608b81: call evaluateHorizontal
        updateSliderGeometry_00608b86: jmp updateSliderGeometry_00608b9a
        updateSliderGeometry_00608b88: lea ecx, [esi + 0x1c4]
        updateSliderGeometry_00608b8e: push ebx
        updateSliderGeometry_00608b8f: push dword ptr [esi + 0x1a4]
        updateSliderGeometry_00608b95: call evaluateVertical
        updateSliderGeometry_00608b9a: fld dword ptr [esi + 0x1b4]
        updateSliderGeometry_00608ba0: fsub dword ptr [esi + 0x1b0]
        updateSliderGeometry_00608ba6: fabs
        updateSliderGeometry_00608ba8: fld dword ptr [esi + 0x1c0]
        updateSliderGeometry_00608bae: fcom st(1)
        updateSliderGeometry_00608bb0: fnstsw ax
        updateSliderGeometry_00608bb2: sahf
        updateSliderGeometry_00608bb3: ja updateSliderGeometry_00608bc4
        updateSliderGeometry_00608bb5: fld dword ptr [esi + 0x1bc]
        updateSliderGeometry_00608bbb: fcom st(2)
        updateSliderGeometry_00608bbd: fnstsw ax
        updateSliderGeometry_00608bbf: sahf
        updateSliderGeometry_00608bc0: jbe updateSliderGeometry_00608bd5
        updateSliderGeometry_00608bc2: fstp st(0)
        updateSliderGeometry_00608bc4: fstp st(1)
        updateSliderGeometry_00608bc6: fstp st(0)
        updateSliderGeometry_00608bc8: fstp st(0)
        updateSliderGeometry_00608bca: fld dword ptr constant_00902028
        updateSliderGeometry_00608bd0: fld dword ptr [esp]
        updateSliderGeometry_00608bd3: jmp updateSliderGeometry_00608c1e
        updateSliderGeometry_00608bd5: fxch st(1)
        updateSliderGeometry_00608bd7: faddp st(2), st(0)
        updateSliderGeometry_00608bd9: fdivrp st(1), st(0)
        updateSliderGeometry_00608bdb: fld dword ptr constant_0090202c
        updateSliderGeometry_00608be1: fcom st(1)
        updateSliderGeometry_00608be3: fnstsw ax
        updateSliderGeometry_00608be5: sahf
        updateSliderGeometry_00608be6: jae updateSliderGeometry_00608bea
        updateSliderGeometry_00608be8: fst st(1)
        updateSliderGeometry_00608bea: fstp st(0)
        updateSliderGeometry_00608bec: fld dword ptr [esp]
        updateSliderGeometry_00608bef: fmul st(1), st(0)
        updateSliderGeometry_00608bf1: fxch st(2)
        updateSliderGeometry_00608bf3: fcom st(1)
        updateSliderGeometry_00608bf5: fnstsw ax
        updateSliderGeometry_00608bf7: sahf
        updateSliderGeometry_00608bf8: fxch st(1)
        updateSliderGeometry_00608bfa: ja updateSliderGeometry_00608bfe
        updateSliderGeometry_00608bfc: fst st(1)
        updateSliderGeometry_00608bfe: fstp st(0)
        updateSliderGeometry_00608c00: fsub st(1), st(0)
        updateSliderGeometry_00608c02: fld dword ptr [esi + 0x1b0]
        updateSliderGeometry_00608c08: fld dword ptr [esi + 0x1b4]
        updateSliderGeometry_00608c0e: fld dword ptr [esi + 0x1b8]
        updateSliderGeometry_00608c14: fsub st(0), st(2)
        updateSliderGeometry_00608c16: fxch st(2)
        updateSliderGeometry_00608c18: fsubp st(1), st(0)
        updateSliderGeometry_00608c1a: fdivp st(1), st(0)
        updateSliderGeometry_00608c1c: fmulp st(2), st(0)
        updateSliderGeometry_00608c1e: movzx eax, byte ptr [esi + 0x2a1]
        updateSliderGeometry_00608c25: test eax, eax
        updateSliderGeometry_00608c27: je updateSliderGeometry_00608c5e
        updateSliderGeometry_00608c29: fstp st(1)
        updateSliderGeometry_00608c2b: fld dword ptr [esi + 0x2a8]
        updateSliderGeometry_00608c31: fsub dword ptr [esi + 0x2a4]
        updateSliderGeometry_00608c37: fld dword ptr constant_00902028
        updateSliderGeometry_00608c3d: fcom st(1)
        updateSliderGeometry_00608c3f: fnstsw ax
        updateSliderGeometry_00608c41: sahf
        updateSliderGeometry_00608c42: jbe updateSliderGeometry_00608c4a
        updateSliderGeometry_00608c44: fstp st(1)
        updateSliderGeometry_00608c46: fxch st(1)
        updateSliderGeometry_00608c48: jmp updateSliderGeometry_00608c5e
        updateSliderGeometry_00608c4a: fstp st(0)
        updateSliderGeometry_00608c4c: fld dword ptr [esp]
        updateSliderGeometry_00608c4f: fsub st(0), st(2)
        updateSliderGeometry_00608c51: fcom st(1)
        updateSliderGeometry_00608c53: fnstsw ax
        updateSliderGeometry_00608c55: sahf
        updateSliderGeometry_00608c56: jae updateSliderGeometry_00608c5a
        updateSliderGeometry_00608c58: fst st(1)
        updateSliderGeometry_00608c5a: fstp st(0)
        updateSliderGeometry_00608c5c: fxch st(1)
        updateSliderGeometry_00608c5e: movzx eax, byte ptr [esi + 0x2a0]
        updateSliderGeometry_00608c65: test eax, eax
        updateSliderGeometry_00608c67: je updateSliderGeometry_00608c79
        updateSliderGeometry_00608c69: fxch st(1)
        updateSliderGeometry_00608c6b: fstp dword ptr [esi + 0x204]
        updateSliderGeometry_00608c71: fstp dword ptr [esi + 0x254]
        updateSliderGeometry_00608c77: jmp updateSliderGeometry_00608c87
        updateSliderGeometry_00608c79: fxch st(1)
        updateSliderGeometry_00608c7b: fstp dword ptr [esi + 0x22c]
        updateSliderGeometry_00608c81: fstp dword ptr [esi + 0x27c]
        updateSliderGeometry_00608c87: push ebx
        updateSliderGeometry_00608c88: mov ecx, ebp
        updateSliderGeometry_00608c8a: push dword ptr [esi + 0x1a4]
        updateSliderGeometry_00608c90: call computeGeometry
        updateSliderGeometry_00608c95: pop ecx
        updateSliderGeometry_00608c96: pop ebx
        updateSliderGeometry_00608c97: pop ebp
        updateSliderGeometry_00608c98: pop esi
        updateSliderGeometry_00608c99: ret
    }
}
} // namespace native_geometry
