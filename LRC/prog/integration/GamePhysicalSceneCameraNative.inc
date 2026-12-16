//Complete finite native00493fac camera and00495220 transform blend.
//OriginalSHA256 809f75b584c6c06d16b0843903c9d98ce7e6c0bfa993eaff883ae0c053e9f724
//No original executable addresses are invoked; direct globals/calls are rebound.
//Both native bodies have no FH/unwind frame and own no allocated resources.
void __stdcall physicalCameraBlendNative(NativeScoreTransform*,const NativeScoreTransform*,const NativeScoreTransform*,float);
alignas(8) const unsigned char physicalCameraConstant008faca8[] = {0xac,0x3c,0x60,0xa2,0x6a,0x49,0xed,0x3f};
alignas(8) const unsigned char physicalCameraConstant008facb0[] = {0x7f,0x79,0x12,0x22,0x2a,0xde,0xe4,0x3f};
alignas(8) const unsigned char physicalCameraConstant008facb8[] = {0xac,0x3c,0x60,0xa2,0x6a,0x49,0xed,0x3f};
alignas(8) const unsigned char physicalCameraConstant008facc0[] = {0x7f,0x79,0x12,0x22,0x2a,0xde,0xe4,0x3f};
alignas(8) const unsigned char physicalCameraConstant008fae64[] = {0x00,0x00,0x80,0x3f};
alignas(8) const unsigned char physicalCameraConstant008fae68[] = {0x00,0x00,0x40,0x40};
alignas(8) const unsigned char physicalCameraConstant008fae6c[] = {0x00,0x00,0x80,0xbf};
alignas(8) const unsigned char physicalCameraConstant008fae70[] = {0x00,0x00,0x00,0x40};
alignas(8) const unsigned char physicalCameraConstant008fae74[] = {0x00,0x00,0x00,0x00};
alignas(8) const unsigned char physicalCameraConstant008fae78[] = {0x00,0x00,0x00,0x3f};
alignas(8) const unsigned char physicalCameraConstant008fae7c[] = {0xff,0xff,0x7f,0x7f};
alignas(8) const unsigned char physicalCameraConstant008fae80[] = {0x00,0x00,0x00,0xc0};
alignas(8) const unsigned char physicalCameraConstant008fae84[] = {0xd1,0xa2,0x52,0xbf};
alignas(8) const unsigned char physicalCameraConstant008fae88[] = {0xd1,0xe2,0x15,0x3f};
alignas(8) const unsigned char physicalCameraConstant008fae8c[] = {0x00,0x00,0x40,0xc0};
alignas(8) const unsigned char physicalCameraConstant008fae90[] = {0x63,0xbe,0x82,0x3f};
alignas(8) const unsigned char physicalCameraConstant008fae94[] = {0x59,0x85,0x75,0xbf};
alignas(8) const unsigned char physicalCameraConstant008fae98[] = {0xf1,0x52,0x08,0xbf};
alignas(8) const unsigned char physicalCameraConstant008fae9c[] = {0x00,0x00,0x00,0xbf};
alignas(8) const unsigned char physicalCameraConstant008faea0[] = {0x00,0x00,0x00,0x00};
alignas(8) const unsigned char physicalCameraConstant008faea4[] = {0x00,0x00,0x80,0x3f};
alignas(8) const unsigned char physicalCameraConstant008faea8[] = {0x00,0x00,0x00,0x3f};
alignas(8) const unsigned char physicalCameraConstant008faeac[] = {0xff,0xff,0x7f,0x7f};
alignas(8) const unsigned char physicalCameraConstant008faeb0[] = {0x00,0x00,0x00,0x40};
alignas(8) const unsigned char physicalCameraConstant008faeb4[] = {0x00,0x00,0x00,0xc0};
alignas(8) const unsigned char physicalCameraConstant008faeb8[] = {0xd1,0xa2,0x52,0xbf};
alignas(8) const unsigned char physicalCameraConstant008faebc[] = {0xd1,0xe2,0x15,0x3f};
alignas(8) const unsigned char physicalCameraConstant008faec0[] = {0x00,0x00,0x40,0xc0};
alignas(8) const unsigned char physicalCameraConstant008faec4[] = {0x63,0xbe,0x82,0x3f};
alignas(8) const unsigned char physicalCameraConstant008faec8[] = {0x59,0x85,0x75,0xbf};
alignas(8) const unsigned char physicalCameraConstant008faecc[] = {0xf1,0x52,0x08,0xbf};
alignas(8) const unsigned char physicalCameraConstant008faed0[] = {0x00,0x00,0x00,0xbf};
const char physicalCameraStartName[]="start"; //009c446c

__declspec(naked) std::uint32_t __fastcall physicalCameraNative(NativePhysicalSceneStorage*,void*,NativeScoreTransform*) {
    __asm {
        //00493fac
        push edi
        //00493fad
        push esi
        //00493fae
        push ebp
        //00493faf
        sub esp, 0x294
        //00493fb5
        mov edi, ecx
        //00493fb7
        mov esi, dword ptr [esp + 0x2a4]
        //00493fbe
        mov eax, dword ptr [edi + 4]
        //00493fc1
        test eax, eax
        //00493fc3
        je camera_00493fd6
        //00493fc5
        cmp dword ptr [eax + 0x24], 0
        //00493fc9
        je camera_00493fd2
        //00493fcb
        mov eax, 1
        //00493fd0
        jmp camera_00493fd8
    camera_00493fd2:
        //00493fd2
        xor eax, eax
        //00493fd4
        jmp camera_00493fd8
    camera_00493fd6:
        //00493fd6
        xor eax, eax
    camera_00493fd8:
        //00493fd8
        test eax, eax
        //00493fda
        je camera_00494048
        //00493fdc
        mov eax,dword ptr [physicalCameraVehicleCell]
        mov eax,dword ptr [eax]
        //00493fe1
        test eax, eax
        //00493fe3
        je camera_00494048
        //00493fe5
        movzx eax, byte ptr [eax + 0x800]
        //00493fec
        test eax, eax
        //00493fee
        je camera_00494048
        //00493ff0
        mov edx, dword ptr [edi + 0xc]
        //00493ff3
        mov dword ptr [esi], edx
        //00493ff5
        mov eax, dword ptr [edi + 0x10]
        //00493ff8
        mov dword ptr [esi + 4], eax
        //00493ffb
        mov ebp, dword ptr [edi + 0x14]
        //00493ffe
        mov dword ptr [esi + 8], ebp
        //00494001
        mov eax, dword ptr [edi + 0x18]
        //00494004
        mov dword ptr [esi + 0xc], eax
        //00494007
        mov eax, dword ptr [edi + 0x1c]
        //0049400a
        mov dword ptr [esi + 0x10], eax
        //0049400d
        mov eax, dword ptr [edi + 0x20]
        //00494010
        mov dword ptr [esi + 0x14], eax
        //00494013
        mov eax, dword ptr [edi + 0x24]
        //00494016
        mov dword ptr [esi + 0x18], eax
        //00494019
        mov eax, dword ptr [edi + 0x28]
        //0049401c
        mov dword ptr [esi + 0x1c], eax
        //0049401f
        mov eax, dword ptr [edi + 0x2c]
        //00494022
        mov dword ptr [esi + 0x20], eax
        //00494025
        mov eax, dword ptr [edi + 0x30]
        //00494028
        mov dword ptr [esi + 0x24], eax
        //0049402b
        mov eax, dword ptr [edi + 0x34]
        //0049402e
        mov dword ptr [esi + 0x28], eax
        //00494031
        mov ecx, dword ptr [edi + 0x38]
        //00494034
        mov eax, 1
        //00494039
        mov dword ptr [esi + 0x2c], ecx
        //0049403c
        add esp, 0x294
        //00494042
        pop ebp
        //00494043
        pop esi
        //00494044
        pop edi
        //00494045
        ret 4
    camera_00494048:
        //00494048
        call CurrentGameCarNetwork
        //0049404d
        mov ebp, eax
        //0049404f
        mov edx,dword ptr [physicalCameraVehicleCell]
        mov edx,dword ptr [edx]
        //00494055
        test edx, edx
        //00494057
        je camera_00495104
        //0049405d
        test ebp, ebp
        //0049405f
        je camera_00495104
        //00494065
        fld dword ptr [ebp + 0x20]
        //00494068
        fcomp dword ptr [physicalCameraConstant008fae64]
        //0049406e
        fnstsw ax
        //00494070
        sahf
        //00494071
        jbe camera_00495104
        //00494077
        test edx, edx
        //00494079
        je camera_00495218
        //0049407f
        add edx, 0x5b0
    camera_00494085:
        //00494085
        push edx
        //00494086
        mov ecx,dword ptr [physicalCameraGate]
        //0049408b
        call physicalCameraFindController
        //00494090
        push offset physicalCameraStartName
        //00494095
        mov ecx, eax
        //00494097
        call physicalCameraFindStart
        //0049409c
        mov ecx, eax
        //0049409e
        test ecx, ecx
        //004940a0
        je camera_004950fe
        //004940a6
        mov edx, dword ptr [ecx]
        //004940a8
        lea eax, [esp + 0xe0]
        //004940af
        push esi
        //004940b0
        push eax
        //004940b1
        call dword ptr [edx + 0x1c]
        //004940b4
        fld dword ptr [ebp + 0x20]
        //004940b7
        fcomp dword ptr [physicalCameraConstant008fae68]
        //004940bd
        fnstsw ax
        //004940bf
        sahf
        //004940c0
        jae camera_004950ed
        //004940c6
        mov ecx, dword ptr [edi + 0x170]
        //004940cc
        test ecx, ecx
        //004940ce
        je camera_004950ed
        //004940d4
        mov edx, dword ptr [ecx]
        //004940d6
        lea eax, [esp + 0xe0]
        //004940dd
        lea edi, [esp + 0x140]
        //004940e4
        push edi
        //004940e5
        push eax
        //004940e6
        call dword ptr [edx + 0x1c]
        //004940e9
        fld dword ptr [physicalCameraConstant008fae6c]
        //004940ef
        mov edx, dword ptr [esp + 0x140]
        //004940f6
        mov ecx, dword ptr [esp + 0x144]
        //004940fd
        fadd dword ptr [ebp + 0x20]
        //00494100
        mov ebp, dword ptr [esp + 0x148]
        //00494107
        mov edi, dword ptr [esp + 0x14c]
        //0049410e
        fdiv dword ptr [physicalCameraConstant008fae70]
        //00494114
        mov eax, dword ptr [esp + 0x150]
        //0049411b
        fstp dword ptr [esp + 0x18]
        //0049411f
        fld dword ptr [esp + 0x164]
        //00494126
        fstp dword ptr [esp + 0x24]
        //0049412a
        fld dword ptr [esp + 0x168]
        //00494131
        fstp dword ptr [esp + 0x28]
        //00494135
        fld dword ptr [esp + 0x16c]
        //0049413c
        fstp dword ptr [esp + 0x2c]
        //00494140
        fld dword ptr [esi + 0x24]
        //00494143
        fstp dword ptr [esp + 0x14]
        //00494147
        fld dword ptr [esi + 0x28]
        //0049414a
        fstp dword ptr [esp + 0x1c]
        //0049414e
        fld dword ptr [esi + 0x2c]
        //00494151
        fstp dword ptr [esp + 0x20]
        //00494155
        mov dword ptr [esp + 0x218], edx
        //0049415c
        fld dword ptr [esp + 0x144]
        //00494163
        fld st(0)
        //00494165
        fxch st(1)
        //00494167
        fst dword ptr [esp + 0x10]
        //0049416b
        mov dword ptr [esp + 0x21c], ecx
        //00494172
        fld dword ptr [esp + 0x148]
        //00494179
        fst dword ptr [esp + 0x44]
        //0049417d
        mov dword ptr [esp + 0x220], ebp
        //00494184
        fld dword ptr [esp + 0x14c]
        //0049418b
        //fmul st(2), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xca
        //0049418d
        fst dword ptr [esp + 0x34]
        //00494191
        mov dword ptr [esp + 0x224], edi
        //00494198
        mov dword ptr [esp + 0x228], eax
        //0049419f
        mov eax, dword ptr [esp + 0x154]
        //004941a6
        fld dword ptr [esp + 0x154]
        //004941ad
        //fmul st(4), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcc
        //004941af
        fst dword ptr [esp + 0x38]
        //004941b3
        mov dword ptr [esp + 0x22c], eax
        //004941ba
        mov eax, dword ptr [esp + 0x158]
        //004941c1
        fld dword ptr [esp + 0x158]
        //004941c8
        //fmul st(5), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcd
        //004941ca
        fst dword ptr [esp + 0x40]
        //004941ce
        mov dword ptr [esp + 0x230], eax
        //004941d5
        mov eax, dword ptr [esp + 0x15c]
        //004941dc
        fld dword ptr [esp + 0x15c]
        //004941e3
        fst dword ptr [esp + 0x3c]
        //004941e7
        //fmul st(2), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xca
        //004941e9
        mov dword ptr [esp + 0x234], eax
        //004941f0
        mov eax, dword ptr [esp + 0x160]
        //004941f7
        mov dword ptr [esp + 0x238], eax
        //004941fe
        mov eax, dword ptr [esp + 0x164]
        //00494205
        mov dword ptr [esp + 0x23c], eax
        //0049420c
        mov eax, dword ptr [esp + 0x168]
        //00494213
        mov dword ptr [esp + 0x240], eax
        //0049421a
        mov eax, dword ptr [esp + 0x16c]
        //00494221
        mov dword ptr [esp + 0x244], eax
        //00494228
        fld dword ptr [esp + 0x140]
        //0049422f
        fmul dword ptr [esp + 0x150]
        //00494236
        fmul dword ptr [esp + 0x160]
        //0049423d
        faddp st(7),st(0)
        //0049423f
        fmulp st(3),st(0)
        //00494241
        fxch st(2)
        //00494243
        //fmul st(3); exact native register bytes
        _emit 0xd8
        _emit 0xcb
        //00494245
        faddp st(5),st(0)
        //00494247
        fld dword ptr [esp + 0x150]
        //0049424e
        //fmul st(3), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcb
        //00494250
        fxch st(2)
        //00494252
        fmulp st(3),st(0)
        //00494254
        fxch st(2)
        //00494256
        fsubp st(4),st(0)
        //00494258
        fld dword ptr [esp + 0x160]
        //0049425f
        //fmul st(3), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcb
        //00494261
        fxch st(3)
        //00494263
        fsubp st(4),st(0)
        //00494265
        fld dword ptr [esp + 0x140]
        //0049426c
        //fmul st(2), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xca
        //0049426e
        fxch st(2)
        //00494270
        fsubp st(4),st(0)
        //00494272
        fxch st(3)
        //00494274
        fcomp dword ptr [physicalCameraConstant008fae74]
        //0049427a
        fnstsw ax
        //0049427c
        sahf
        //0049427d
        jae camera_004942e8
        //0049427f
        fstp st(1)
        //00494281
        fld dword ptr [esp + 0x234]
        //00494288
        fchs
        //0049428a
        fld dword ptr [esp + 0x238]
        //00494291
        fchs
        //00494293
        fld dword ptr [esp + 0x40]
        //00494297
        fchs
        //00494299
        fst dword ptr [esp + 0x40]
        //0049429d
        fxch st(2)
        //0049429f
        fst dword ptr [esp + 0x3c]
        //004942a3
        fxch st(2)
        //004942a5
        fstp dword ptr [esp + 0x17c]
        //004942ac
        fxch st(1)
        //004942ae
        fstp dword ptr [esp + 0x180]
        //004942b5
        fst dword ptr [esp + 0x184]
        //004942bc
        mov eax, dword ptr [esp + 0x17c]
        //004942c3
        mov edx, dword ptr [esp + 0x180]
        //004942ca
        mov dword ptr [esp + 0x230], eax
        //004942d1
        mov ecx, dword ptr [esp + 0x184]
        //004942d8
        mov dword ptr [esp + 0x234], edx
        //004942df
        mov dword ptr [esp + 0x238], ecx
        //004942e6
        fxch st(1)
    camera_004942e8:
        //004942e8
        fld st(0)
        //004942ea
        fld st(3)
        //004942ec
        fxch st(1)
        //004942ee
        fadd dword ptr [physicalCameraConstant008fae64]
        //004942f4
        //fsubr st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xe1
        //004942f6
        fxch st(1)
        //004942f8
        //fsub st(3); exact native register bytes
        _emit 0xd8
        _emit 0xe3
        //004942fa
        fcom dword ptr [physicalCameraConstant008fae74]
        //00494300
        fnstsw ax
        //00494302
        sahf
        //00494303
        jae camera_0049430f
        //00494305
        fstp st(0)
        //00494307
        fld dword ptr [physicalCameraConstant008fae74]
        //0049430d
        jmp camera_00494317
    camera_0049430f:
        //0049430f
        fsqrt
        //00494311
        fmul dword ptr [physicalCameraConstant008fae78]
    camera_00494317:
        //00494317
        fst dword ptr [esp + 0x28c]
        //0049431e
        fchs
        //00494320
        fstp dword ptr [esp + 0x290]
        //00494327
        fld st(3)
        //00494329
        fxch st(2)
        //0049432b
        fsubr dword ptr [physicalCameraConstant008fae64]
        //00494331
        //fadd st(2), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc2
        //00494333
        fxch st(2)
        //00494335
        //fsub st(3); exact native register bytes
        _emit 0xd8
        _emit 0xe3
        //00494337
        fcom dword ptr [physicalCameraConstant008fae74]
        //0049433d
        fnstsw ax
        //0049433f
        sahf
        //00494340
        jae camera_0049434c
        //00494342
        fstp st(0)
        //00494344
        fld dword ptr [physicalCameraConstant008fae74]
        //0049434a
        jmp camera_00494354
    camera_0049434c:
        //0049434c
        fsqrt
        //0049434e
        fmul dword ptr [physicalCameraConstant008fae78]
    camera_00494354:
        //00494354
        fst dword ptr [esp + 0x284]
        //0049435b
        fchs
        //0049435d
        fxch st(2)
        //0049435f
        //fsub st(4); exact native register bytes
        _emit 0xd8
        _emit 0xe4
        //00494361
        fxch st(2)
        //00494363
        fstp dword ptr [esp + 0x288]
        //0049436a
        fxch st(1)
        //0049436c
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //0049436e
        fcom dword ptr [physicalCameraConstant008fae74]
        //00494374
        fnstsw ax
        //00494376
        sahf
        //00494377
        jae camera_00494383
        //00494379
        fstp st(0)
        //0049437b
        fld dword ptr [physicalCameraConstant008fae74]
        //00494381
        jmp camera_0049438b
    camera_00494383:
        //00494383
        fsqrt
        //00494385
        fmul dword ptr [physicalCameraConstant008fae78]
    camera_0049438b:
        //0049438b
        fst dword ptr [esp + 0x27c]
        //00494392
        fchs
        //00494394
        fxch st(3)
        //00494396
        faddp st(1),st(0)
        //00494398
        fxch st(2)
        //0049439a
        fstp dword ptr [esp + 0x280]
        //004943a1
        faddp st(1),st(0)
        //004943a3
        fcom dword ptr [physicalCameraConstant008fae74]
        //004943a9
        fnstsw ax
        //004943ab
        sahf
        //004943ac
        jae camera_004943b8
        //004943ae
        fstp st(0)
        //004943b0
        fld dword ptr [physicalCameraConstant008fae74]
        //004943b6
        jmp camera_004943c0
    camera_004943b8:
        //004943b8
        fsqrt
        //004943ba
        fmul dword ptr [physicalCameraConstant008fae78]
    camera_004943c0:
        //004943c0
        fst dword ptr [esp + 0x274]
        //004943c7
        fld st(0)
        //004943c9
        fchs
        //004943cb
        fst dword ptr [esp + 0x278]
        //004943d2
        xor edx, edx
        //004943d4
        fldz
        //004943d6
        fld dword ptr [physicalCameraConstant008fae7c]
        //004943dc
        fldz
        //004943de
        fldz
        //004943e0
        fxch st(2)
        //004943e2
        fstp dword ptr [esp + 0x30]
        //004943e6
        fldz
        //004943e8
        fld dword ptr [physicalCameraConstant008fae7c]
        //004943ee
        fxch st(1)
        //004943f0
        fstp qword ptr [esp + 0x60]
        //004943f4
        fxch st(3)
        //004943f6
        fstp qword ptr [esp + 0x58]
        //004943fa
        fstp qword ptr [esp + 0x50]
        //004943fe
        fstp qword ptr [esp + 0x48]
        //00494402
        fstp dword ptr [esp + 0xa0]
        //00494409
        fstp dword ptr [esp + 0x9c]
        //00494410
        fld dword ptr [physicalCameraConstant008fae80]
        //00494416
        fld dword ptr [physicalCameraConstant008fae70]
        //0049441c
        fxch st(1)
        //0049441e
        fxch st(2)
    camera_00494420:
        //00494420
        xor ecx, ecx
        //00494422
        fld st(0)
        //00494424
        fld st(2)
        //00494426
        fld dword ptr [esp + edx*4 + 0x28c]
        //0049442d
        //fmul st(2), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xca
        //0049442f
        fxch st(1)
        //00494431
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //00494433
        fxch st(2)
        //00494435
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00494437
        fld st(5)
        //00494439
        fld dword ptr [esp + 0x9c]
        //00494440
        //fmul st(3); exact native register bytes
        _emit 0xd8
        _emit 0xcb
        //00494442
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //00494444
        //fmul st(6); exact native register bytes
        _emit 0xd8
        _emit 0xce
        //00494446
        fstp dword ptr [esp + 0x8c]
        //0049444d
        fstp dword ptr [esp + 0x90]
        //00494454
        fstp dword ptr [esp + 0x94]
        //0049445b
        fxch st(1)
        //0049445d
        fstp dword ptr [esp + 0x98]
        //00494464
        fstp dword ptr [esp + 0x84]
        //0049446b
        fstp dword ptr [esp + 0x88]
    camera_00494472:
        //00494472
        xor ebp, ebp
        //00494474
        fld st(0)
        //00494476
        fld st(1)
        //00494478
        fld dword ptr [esp + ecx*4 + 0x284]
        //0049447f
        fld dword ptr [esp + 0x84]
        //00494486
        fld st(0)
        //00494488
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //0049448a
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //0049448c
        fsub dword ptr [esp + 0x34]
        //00494490
        fxch st(1)
        //00494492
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //00494494
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00494496
        fsub dword ptr [esp + 0x10]
        //0049449a
        fld dword ptr [esp + 0x88]
        //004944a1
        //fmul st(3); exact native register bytes
        _emit 0xd8
        _emit 0xcb
        //004944a3
        //fmul st(5), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcd
        //004944a5
        fxch st(5)
        //004944a7
        fstp dword ptr [esp + 0x7c]
        //004944ab
        fxch st(4)
        //004944ad
        //fmul st(6); exact native register bytes
        _emit 0xd8
        _emit 0xce
        //004944af
        fld dword ptr [esp + 0x9c]
        //004944b6
        //fmul st(3); exact native register bytes
        _emit 0xd8
        _emit 0xcb
        //004944b8
        //fmul st(4), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcc
        //004944ba
        fxch st(4)
        //004944bc
        fstp dword ptr [esp + 0x80]
        //004944c3
        fxch st(3)
        //004944c5
        //fmul st(6); exact native register bytes
        _emit 0xd8
        _emit 0xce
        //004944c7
        fstp dword ptr [esp + 0x78]
        //004944cb
        fxch st(2)
        //004944cd
        fstp dword ptr [esp + 0x74]
        //004944d1
        fxch st(2)
        //004944d3
        fstp dword ptr [esp + 0x70]
        //004944d7
        fstp dword ptr [esp + 0x6c]
        //004944db
        fstp dword ptr [esp + 0x68]
        //004944df
        fstp st(1)
        //004944e1
        fstp st(0)
    camera_004944e3:
        //004944e3
        fld dword ptr [esp + ebp*4 + 0x27c]
        //004944ea
        inc ebp
        //004944eb
        fld dword ptr [esp + 0x88]
        //004944f2
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //004944f4
        fld dword ptr [physicalCameraConstant008fae80]
        //004944fa
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //004944fc
        fadd dword ptr [esp + 0x6c]
        //00494500
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494502
        fld dword ptr [esp + 0x84]
        //00494509
        fld st(0)
        //0049450b
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //0049450d
        fld dword ptr [physicalCameraConstant008fae70]
        //00494513
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //00494515
        //fmul st(4), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcc
        //00494517
        fxch st(1)
        //00494519
        fsub dword ptr [esp + 0x40]
        //0049451d
        fxch st(2)
        //0049451f
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00494521
        fxch st(2)
        //00494523
        fst dword ptr [esp + 8]
        //00494527
        fxch st(1)
        //00494529
        //fmul st(2), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xca
        //0049452b
        fld dword ptr [esp + 0x7c]
        //0049452f
        faddp st(2),st(0)
        //00494531
        fxch st(1)
        //00494533
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494535
        fxch st(4)
        //00494537
        fadd dword ptr [esp + 0x70]
        //0049453b
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //0049453d
        fxch st(4)
        //0049453f
        faddp st(3),st(0)
        //00494541
        fxch st(3)
        //00494543
        fstp dword ptr [esp + 4]
        //00494547
        fld dword ptr [esp + 0x68]
        //0049454b
        fld st(0)
        //0049454d
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //0049454f
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00494551
        fsub dword ptr [esp + 0x3c]
        //00494555
        fxch st(1)
        //00494557
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00494559
        fxch st(1)
        //0049455b
        fst dword ptr [esp]
        //0049455e
        fxch st(4)
        //00494560
        fmulp st(1),st(0)
        //00494562
        fld dword ptr [esp + 0x94]
        //00494569
        faddp st(4),st(0)
        //0049456b
        fxch st(3)
        //0049456d
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //0049456f
        fxch st(1)
        //00494571
        fsub dword ptr [esp + 0x44]
        //00494575
        fld dword ptr [esp + 0x74]
        //00494579
        //fadd st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc1
        //0049457b
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //0049457d
        fxch st(4)
        //0049457f
        fsub dword ptr [esp + 0x38]
        //00494583
        fld dword ptr [esp + 0x98]
        //0049458a
        //fadd st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc1
        //0049458c
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //0049458e
        fxch st(4)
        //00494590
        fadd dword ptr [esp + 4]
        //00494594
        faddp st(3),st(0)
        //00494596
        fxch st(4)
        //00494598
        faddp st(2),st(0)
        //0049459a
        fxch st(2)
        //0049459c
        faddp st(1),st(0)
        //0049459e
        fst dword ptr [esp + 0xc]
        //004945a2
        fcomp dword ptr [esp + 0xa0]
        //004945a9
        fnstsw ax
        //004945ab
        sahf
        //004945ac
        fld dword ptr [esp + 8]
        //004945b0
        fld dword ptr [esp]
        //004945b3
        jae camera_004945e6
        //004945b5
        fld dword ptr [esp + 0xc]
        //004945b9
        fstp dword ptr [esp + 0xa0]
        //004945c0
        fld dword ptr [esp + 0x84]
        //004945c7
        fstp qword ptr [esp + 0x48]
        //004945cb
        fld dword ptr [esp + 0x68]
        //004945cf
        fstp qword ptr [esp + 0x50]
        //004945d3
        fxch st(4)
        //004945d5
        fst qword ptr [esp + 0x58]
        //004945d9
        fld dword ptr [esp + 0x88]
        //004945e0
        fstp qword ptr [esp + 0x60]
        //004945e4
        fxch st(4)
    camera_004945e6:
        //004945e6
        fld st(4)
        //004945e8
        fmul dword ptr [esp + 0x9c]
        //004945ef
        fld dword ptr [physicalCameraConstant008fae80]
        //004945f5
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //004945f7
        fadd dword ptr [esp + 0x6c]
        //004945fb
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //004945fd
        fxch st(3)
        //004945ff
        fadd dword ptr [esp + 0x80]
        //00494606
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494608
        faddp st(3),st(0)
        //0049460a
        fmul dword ptr [physicalCameraConstant008fae70]
        //00494610
        fadd dword ptr [esp + 0x70]
        //00494614
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494616
        faddp st(2),st(0)
        //00494618
        fadd dword ptr [esp + 0x90]
        //0049461f
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494621
        faddp st(1),st(0)
        //00494623
        fxch st(1)
        //00494625
        fadd dword ptr [esp + 0x78]
        //00494629
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //0049462b
        faddp st(1),st(0)
        //0049462d
        fxch st(1)
        //0049462f
        fadd dword ptr [esp + 0x8c]
        //00494636
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494638
        faddp st(1),st(0)
        //0049463a
        fcom dword ptr [esp + 0xa0]
        //00494641
        fnstsw ax
        //00494643
        sahf
        //00494644
        jae camera_00494673
        //00494646
        fst dword ptr [esp + 0xa0]
        //0049464d
        fld dword ptr [esp + 0x84]
        //00494654
        fstp qword ptr [esp + 0x48]
        //00494658
        fld dword ptr [esp + 0x68]
        //0049465c
        fstp qword ptr [esp + 0x50]
        //00494660
        fxch st(1)
        //00494662
        fst qword ptr [esp + 0x58]
        //00494666
        fld dword ptr [esp + 0x9c]
        //0049466d
        fstp qword ptr [esp + 0x60]
        //00494671
        fxch st(1)
    camera_00494673:
        //00494673
        fstp st(1)
        //00494675
        fstp st(0)
        //00494677
        cmp ebp, 2
        //0049467a
        jl camera_004944e3
        //00494680
        fld dword ptr [physicalCameraConstant008fae80]
        //00494686
        inc ecx
        //00494687
        cmp ecx, 2
        //0049468a
        fld dword ptr [physicalCameraConstant008fae70]
        //00494690
        jl camera_00494472
        //00494696
        fld dword ptr [esp + 0x88]
        //0049469d
        inc edx
        //0049469e
        cmp edx, 2
        //004946a1
        jl camera_00494420
        //004946a7
        fstp st(0)
        //004946a9
        fstp st(1)
        //004946ab
        mov edx, dword ptr [esi]
        //004946ad
        fstp st(0)
        //004946af
        fld qword ptr [esp + 0x60]
        //004946b3
        fld qword ptr [esp + 0x58]
        //004946b7
        fld qword ptr [esp + 0x50]
        //004946bb
        fld qword ptr [esp + 0x48]
        //004946bf
        fstp qword ptr [esp + 0x48]
        //004946c3
        fstp qword ptr [esp + 0x50]
        //004946c7
        fstp qword ptr [esp + 0x58]
        //004946cb
        fstp qword ptr [esp + 0x60]
        //004946cf
        fld dword ptr [esi]
        //004946d1
        fst dword ptr [esp + 0xa0]
        //004946d8
        mov dword ptr [esp + 0x1e8], edx
        //004946df
        mov ecx, dword ptr [esi + 4]
        //004946e2
        fld dword ptr [esi + 4]
        //004946e5
        fst dword ptr [esp]
        //004946e8
        mov dword ptr [esp + 0x1ec], ecx
        //004946ef
        mov ebp, dword ptr [esi + 8]
        //004946f2
        fld dword ptr [esi + 8]
        //004946f5
        fstp dword ptr [esp + 8]
        //004946f9
        mov dword ptr [esp + 0x1f0], ebp
        //00494700
        mov edi, dword ptr [esi + 0xc]
        //00494703
        fld dword ptr [esi + 0xc]
        //00494706
        fst dword ptr [esp + 4]
        //0049470a
        mov dword ptr [esp + 0x1f4], edi
        //00494711
        mov eax, dword ptr [esi + 0x10]
        //00494714
        fld dword ptr [esi + 0x10]
        //00494717
        //fmul st(3), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcb
        //00494719
        fst dword ptr [esp + 0x44]
        //0049471d
        mov dword ptr [esp + 0x1f8], eax
        //00494724
        mov eax, dword ptr [esi + 0x14]
        //00494727
        fld dword ptr [esi + 0x14]
        //0049472a
        fst dword ptr [esp + 0xc]
        //0049472e
        mov dword ptr [esp + 0x1fc], eax
        //00494735
        mov eax, dword ptr [esi + 0x18]
        //00494738
        fld dword ptr [esi + 0x18]
        //0049473b
        fst dword ptr [esp + 0x10]
        //0049473f
        mov dword ptr [esp + 0x200], eax
        //00494746
        mov eax, dword ptr [esi + 0x1c]
        //00494749
        fld dword ptr [esi + 0x1c]
        //0049474c
        fst dword ptr [esp + 0x6c]
        //00494750
        mov dword ptr [esp + 0x204], eax
        //00494757
        mov eax, dword ptr [esi + 0x20]
        //0049475a
        fld dword ptr [esi + 0x20]
        //0049475d
        fst dword ptr [esp + 0x3c]
        //00494761
        fmulp st(7),st(0)
        //00494763
        fld st(5)
        //00494765
        mov dword ptr [esp + 0x208], eax
        //0049476c
        mov eax, dword ptr [esi + 0x24]
        //0049476f
        //fmul st(3); exact native register bytes
        _emit 0xd8
        _emit 0xcb
        //00494771
        mov dword ptr [esp + 0x20c], eax
        //00494778
        mov eax, dword ptr [esi + 0x28]
        //0049477b
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //0049477d
        mov dword ptr [esp + 0x210], eax
        //00494784
        mov eax, dword ptr [esi + 0x2c]
        //00494787
        faddp st(7),st(0)
        //00494789
        mov dword ptr [esp + 0x214], eax
        //00494790
        fld st(4)
        //00494792
        fmulp st(1),st(0)
        //00494794
        fld dword ptr [esp + 8]
        //00494798
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //0049479a
        fxch st(1)
        //0049479c
        faddp st(7),st(0)
        //0049479e
        fmulp st(3),st(0)
        //004947a0
        fmulp st(2),st(0)
        //004947a2
        fxch st(1)
        //004947a4
        fsubp st(4),st(0)
        //004947a6
        fxch st(1)
        //004947a8
        fmulp st(2),st(0)
        //004947aa
        fxch st(1)
        //004947ac
        fmul dword ptr [esp + 0x3c]
        //004947b0
        fsubp st(2),st(0)
        //004947b2
        fld dword ptr [esp + 0x6c]
        //004947b6
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //004947b8
        fld dword ptr [esp + 0xa0]
        //004947bf
        //fmul st(2), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xca
        //004947c1
        fxch st(2)
        //004947c3
        fsubp st(3),st(0)
        //004947c5
        fxch st(2)
        //004947c7
        fcomp dword ptr [physicalCameraConstant008fae74]
        //004947cd
        fnstsw ax
        //004947cf
        sahf
        //004947d0
        fld qword ptr [esp + 0x60]
        //004947d4
        fld qword ptr [esp + 0x58]
        //004947d8
        fld qword ptr [esp + 0x50]
        //004947dc
        fld qword ptr [esp + 0x48]
        //004947e0
        jae camera_0049483f
        //004947e2
        fstp st(5)
        //004947e4
        fld dword ptr [esp + 0x204]
        //004947eb
        fchs
        //004947ed
        fld dword ptr [esp + 0x208]
        //004947f4
        fchs
        //004947f6
        fld dword ptr [esp + 0x10]
        //004947fa
        fchs
        //004947fc
        fst dword ptr [esp + 0x10]
        //00494800
        fxch st(1)
        //00494802
        fst dword ptr [esp + 0x3c]
        //00494806
        fxch st(1)
        //00494808
        fstp dword ptr [esp + 0x170]
        //0049480f
        fxch st(1)
        //00494811
        fst dword ptr [esp + 0x174]
        //00494818
        fxch st(1)
        //0049481a
        fstp dword ptr [esp + 0x178]
        //00494821
        mov eax, dword ptr [esp + 0x170]
        //00494828
        mov edx, dword ptr [esp + 0x174]
        //0049482f
        mov dword ptr [esp + 0x200], eax
        //00494836
        mov dword ptr [esp + 0x204], edx
        //0049483d
        fxch st(5)
    camera_0049483f:
        //0049483f
        fld dword ptr [physicalCameraConstant008fae64]
        //00494845
        //fadd st(5); exact native register bytes
        _emit 0xd8
        _emit 0xc5
        //00494847
        fst dword ptr [esp + 0x40]
        //0049484b
        fld dword ptr [esp + 0x44]
        //0049484f
        fsubp st(1),st(0)
        //00494851
        fsub dword ptr [esp + 0x3c]
        //00494855
        fcom dword ptr [physicalCameraConstant008fae74]
        //0049485b
        fnstsw ax
        //0049485d
        sahf
        //0049485e
        jae camera_0049486a
        //00494860
        fstp st(0)
        //00494862
        fld dword ptr [physicalCameraConstant008fae74]
        //00494868
        jmp camera_00494872
    camera_0049486a:
        //0049486a
        fsqrt
        //0049486c
        fmul dword ptr [physicalCameraConstant008fae78]
    camera_00494872:
        //00494872
        fst dword ptr [esp + 0x26c]
        //00494879
        fchs
        //0049487b
        fstp dword ptr [esp + 0x270]
        //00494882
        fxch st(4)
        //00494884
        fsubr dword ptr [physicalCameraConstant008fae64]
        //0049488a
        fld dword ptr [esp + 0x44]
        //0049488e
        //fadd st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc1
        //00494890
        fsub dword ptr [esp + 0x3c]
        //00494894
        fcom dword ptr [physicalCameraConstant008fae74]
        //0049489a
        fnstsw ax
        //0049489c
        sahf
        //0049489d
        jae camera_004948a9
        //0049489f
        fstp st(0)
        //004948a1
        fld dword ptr [physicalCameraConstant008fae74]
        //004948a7
        jmp camera_004948b1
    camera_004948a9:
        //004948a9
        fsqrt
        //004948ab
        fmul dword ptr [physicalCameraConstant008fae78]
    camera_004948b1:
        //004948b1
        fst dword ptr [esp + 0x264]
        //004948b8
        fchs
        //004948ba
        fstp dword ptr [esp + 0x268]
        //004948c1
        fsub dword ptr [esp + 0x44]
        //004948c5
        fadd dword ptr [esp + 0x3c]
        //004948c9
        fcom dword ptr [physicalCameraConstant008fae74]
        //004948cf
        fnstsw ax
        //004948d1
        sahf
        //004948d2
        jae camera_004948de
        //004948d4
        fstp st(0)
        //004948d6
        fld dword ptr [physicalCameraConstant008fae74]
        //004948dc
        jmp camera_004948e6
    camera_004948de:
        //004948de
        fsqrt
        //004948e0
        fmul dword ptr [physicalCameraConstant008fae78]
    camera_004948e6:
        //004948e6
        fst dword ptr [esp + 0x25c]
        //004948ed
        fchs
        //004948ef
        fstp dword ptr [esp + 0x260]
        //004948f6
        fld dword ptr [esp + 0x40]
        //004948fa
        fadd dword ptr [esp + 0x44]
        //004948fe
        fadd dword ptr [esp + 0x3c]
        //00494902
        fst dword ptr [esp + 0x40]
        //00494906
        fcomp dword ptr [physicalCameraConstant008fae74]
        //0049490c
        fnstsw ax
        //0049490e
        sahf
        //0049490f
        jae camera_0049491d
        //00494911
        fld dword ptr [physicalCameraConstant008fae74]
        //00494917
        fstp dword ptr [esp + 0x40]
        //0049491b
        jmp camera_0049492d
    camera_0049491d:
        //0049491d
        fld dword ptr [esp + 0x40]
        //00494921
        fsqrt
        //00494923
        fmul dword ptr [physicalCameraConstant008fae78]
        //00494929
        fstp dword ptr [esp + 0x40]
    camera_0049492d:
        //0049492d
        fld dword ptr [esp + 0x40]
        //00494931
        xor edx, edx
        //00494933
        fldz
        //00494935
        fxch st(1)
        //00494937
        fst dword ptr [esp + 0x254]
        //0049493e
        fchs
        //00494940
        fst dword ptr [esp + 0x258]
        //00494947
        fldz
        //00494949
        fxch st(2)
        //0049494b
        fstp dword ptr [esp + 0x34]
        //0049494f
        fldz
        //00494951
        fxch st(2)
        //00494953
        fstp dword ptr [esp + 0x38]
        //00494957
        fxch st(1)
        //00494959
        fstp dword ptr [esp + 0x3c]
        //0049495d
        fldz
        //0049495f
        fstp dword ptr [esp + 0x44]
        //00494963
        fxch st(3)
        //00494965
        fstp qword ptr [esp + 0x60]
        //00494969
        fxch st(1)
        //0049496b
        fstp qword ptr [esp + 0x58]
        //0049496f
        fstp qword ptr [esp + 0x50]
        //00494973
        fxch st(1)
        //00494975
        fstp qword ptr [esp + 0x48]
        //00494979
        fstp dword ptr [esp + 0x68]
        //0049497d
        fld dword ptr [physicalCameraConstant008fae80]
        //00494983
        fld dword ptr [physicalCameraConstant008fae70]
        //00494989
        fxch st(1)
        //0049498b
        fxch st(2)
    camera_0049498d:
        //0049498d
        xor ecx, ecx
        //0049498f
        fld st(2)
        //00494991
        fld st(3)
        //00494993
        fld dword ptr [esp + edx*4 + 0x26c]
        //0049499a
        fld dword ptr [esp + 0x40]
        //0049499e
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //004949a0
        //fmul st(3), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcb
        //004949a2
        fxch st(3)
        //004949a4
        //fsub st(4); exact native register bytes
        _emit 0xd8
        _emit 0xe4
        //004949a6
        fxch st(3)
        //004949a8
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //004949aa
        fsub dword ptr [esp + 0xc]
        //004949ae
        fld dword ptr [esp + 0x68]
        //004949b2
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //004949b4
        //fmul st(3), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcb
        //004949b6
        //fmul st(6); exact native register bytes
        _emit 0xd8
        _emit 0xce
        //004949b8
        fstp dword ptr [esp + 0x7c]
        //004949bc
        fxch st(2)
        //004949be
        fstp dword ptr [esp + 0x78]
        //004949c2
        fxch st(1)
        //004949c4
        fstp dword ptr [esp + 0x74]
        //004949c8
        fxch st(1)
        //004949ca
        fstp dword ptr [esp + 0x70]
        //004949ce
        fstp dword ptr [esp + 0x80]
        //004949d5
        fstp dword ptr [esp + 0x6c]
    camera_004949d9:
        //004949d9
        xor ebp, ebp
        //004949db
        fld st(0)
        //004949dd
        fld st(1)
        //004949df
        fld dword ptr [esp + ecx*4 + 0x264]
        //004949e6
        fld dword ptr [esp + 0x80]
        //004949ed
        fld st(0)
        //004949ef
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //004949f1
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //004949f3
        fsub dword ptr [esp + 4]
        //004949f7
        fxch st(1)
        //004949f9
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //004949fb
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //004949fd
        fsub dword ptr [esp]
        //00494a00
        fld dword ptr [esp + 0x40]
        //00494a04
        //fmul st(3); exact native register bytes
        _emit 0xd8
        _emit 0xcb
        //00494a06
        //fmul st(5), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcd
        //00494a08
        fxch st(5)
        //00494a0a
        fsub dword ptr [esp + 0x10]
        //00494a0e
        fxch st(5)
        //00494a10
        //fmul st(7); exact native register bytes
        _emit 0xd8
        _emit 0xcf
        //00494a12
        fxch st(5)
        //00494a14
        fstp dword ptr [esp + 0x88]
        //00494a1b
        fxch st(4)
        //00494a1d
        fsub dword ptr [esp + 8]
        //00494a21
        fld dword ptr [esp + 0x68]
        //00494a25
        //fmul st(3); exact native register bytes
        _emit 0xd8
        _emit 0xcb
        //00494a27
        //fmul st(4), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcc
        //00494a29
        fxch st(4)
        //00494a2b
        fstp dword ptr [esp + 0x84]
        //00494a32
        fxch st(3)
        //00494a34
        //fmul st(6); exact native register bytes
        _emit 0xd8
        _emit 0xce
        //00494a36
        fstp dword ptr [esp + 0x8c]
        //00494a3d
        fxch st(2)
        //00494a3f
        fstp dword ptr [esp + 0x90]
        //00494a46
        fxch st(2)
        //00494a48
        fstp dword ptr [esp + 0x94]
        //00494a4f
        fstp dword ptr [esp + 0x98]
        //00494a56
        fstp dword ptr [esp + 0x9c]
        //00494a5d
        fstp st(1)
        //00494a5f
        fstp st(0)
    camera_00494a61:
        //00494a61
        fld dword ptr [esp + ebp*4 + 0x25c]
        //00494a68
        inc ebp
        //00494a69
        fld dword ptr [esp + 0x40]
        //00494a6d
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00494a6f
        fld dword ptr [physicalCameraConstant008fae80]
        //00494a75
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00494a77
        fadd dword ptr [esp + 0x98]
        //00494a7e
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494a80
        fld dword ptr [esp + 0x80]
        //00494a87
        fld st(0)
        //00494a89
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00494a8b
        fld dword ptr [physicalCameraConstant008fae70]
        //00494a91
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //00494a93
        //fmul st(4), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcc
        //00494a95
        fxch st(1)
        //00494a97
        fst dword ptr [esp + 0xa4]
        //00494a9e
        fxch st(2)
        //00494aa0
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00494aa2
        fld dword ptr [esp + 0x88]
        //00494aa9
        faddp st(3),st(0)
        //00494aab
        fxch st(2)
        //00494aad
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494aaf
        fxch st(4)
        //00494ab1
        fadd dword ptr [esp + 0x94]
        //00494ab8
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494aba
        fxch st(1)
        //00494abc
        //fmul st(2), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xca
        //00494abe
        fxch st(1)
        //00494ac0
        fstp dword ptr [esp + 0xa8]
        //00494ac7
        fxch st(3)
        //00494ac9
        faddp st(2),st(0)
        //00494acb
        fld dword ptr [esp + 0x9c]
        //00494ad2
        fld st(0)
        //00494ad4
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00494ad6
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00494ad8
        fxch st(1)
        //00494ada
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00494adc
        fxch st(1)
        //00494ade
        fst dword ptr [esp + 0xac]
        //00494ae5
        fxch st(4)
        //00494ae7
        fmulp st(1),st(0)
        //00494ae9
        fld dword ptr [esp + 0x70]
        //00494aed
        faddp st(4),st(0)
        //00494aef
        fxch st(3)
        //00494af1
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494af3
        fld dword ptr [esp + 0x90]
        //00494afa
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00494afc
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494afe
        fld dword ptr [esp + 0x74]
        //00494b02
        //fadd st(5); exact native register bytes
        _emit 0xd8
        _emit 0xc5
        //00494b04
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494b06
        fxch st(4)
        //00494b08
        fadd dword ptr [esp + 0xa8]
        //00494b0f
        faddp st(2),st(0)
        //00494b11
        faddp st(1),st(0)
        //00494b13
        faddp st(2),st(0)
        //00494b15
        fxch st(1)
        //00494b17
        fst dword ptr [esp + 0xa0]
        //00494b1e
        fcomp dword ptr [esp + 0x30]
        //00494b22
        fnstsw ax
        //00494b24
        sahf
        //00494b25
        fld dword ptr [esp + 0xa4]
        //00494b2c
        fld dword ptr [esp + 0xac]
        //00494b33
        jae camera_00494b66
        //00494b35
        fld dword ptr [esp + 0xa0]
        //00494b3c
        fstp dword ptr [esp + 0x30]
        //00494b40
        fld dword ptr [esp + 0x80]
        //00494b47
        fstp dword ptr [esp + 0x44]
        //00494b4b
        fld dword ptr [esp + 0x9c]
        //00494b52
        fstp dword ptr [esp + 0x3c]
        //00494b56
        fxch st(4)
        //00494b58
        fst dword ptr [esp + 0x38]
        //00494b5c
        fld dword ptr [esp + 0x40]
        //00494b60
        fstp dword ptr [esp + 0x34]
        //00494b64
        fxch st(4)
    camera_00494b66:
        //00494b66
        fld st(4)
        //00494b68
        fmul dword ptr [esp + 0x68]
        //00494b6c
        fld dword ptr [physicalCameraConstant008fae80]
        //00494b72
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00494b74
        fadd dword ptr [esp + 0x98]
        //00494b7b
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494b7d
        fxch st(3)
        //00494b7f
        fsub dword ptr [esp + 0x10]
        //00494b83
        fadd dword ptr [esp + 0x84]
        //00494b8a
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494b8c
        faddp st(3),st(0)
        //00494b8e
        fmul dword ptr [physicalCameraConstant008fae70]
        //00494b94
        fadd dword ptr [esp + 0x94]
        //00494b9b
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494b9d
        faddp st(2),st(0)
        //00494b9f
        fsub dword ptr [esp + 0x6c]
        //00494ba3
        fadd dword ptr [esp + 0x78]
        //00494ba7
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494ba9
        faddp st(1),st(0)
        //00494bab
        fxch st(1)
        //00494bad
        fsub dword ptr [esp + 8]
        //00494bb1
        fadd dword ptr [esp + 0x8c]
        //00494bb8
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494bba
        faddp st(1),st(0)
        //00494bbc
        fxch st(1)
        //00494bbe
        fsub dword ptr [esp + 0xc]
        //00494bc2
        fadd dword ptr [esp + 0x7c]
        //00494bc6
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494bc8
        faddp st(1),st(0)
        //00494bca
        fcom dword ptr [esp + 0x30]
        //00494bce
        fnstsw ax
        //00494bd0
        sahf
        //00494bd1
        jae camera_00494bfd
        //00494bd3
        fst dword ptr [esp + 0x30]
        //00494bd7
        fld dword ptr [esp + 0x80]
        //00494bde
        fstp dword ptr [esp + 0x44]
        //00494be2
        fld dword ptr [esp + 0x9c]
        //00494be9
        fstp dword ptr [esp + 0x3c]
        //00494bed
        fxch st(1)
        //00494bef
        fst dword ptr [esp + 0x38]
        //00494bf3
        fld dword ptr [esp + 0x68]
        //00494bf7
        fstp dword ptr [esp + 0x34]
        //00494bfb
        fxch st(1)
    camera_00494bfd:
        //00494bfd
        fstp st(1)
        //00494bff
        fstp st(0)
        //00494c01
        cmp ebp, 2
        //00494c04
        jl camera_00494a61
        //00494c0a
        fld dword ptr [physicalCameraConstant008fae80]
        //00494c10
        inc ecx
        //00494c11
        cmp ecx, 2
        //00494c14
        fld dword ptr [physicalCameraConstant008fae70]
        //00494c1a
        jl camera_004949d9
        //00494c20
        fld dword ptr [esp + 0x6c]
        //00494c24
        inc edx
        //00494c25
        cmp edx, 2
        //00494c28
        jl camera_0049498d
        //00494c2e
        fstp st(0)
        //00494c30
        fstp st(1)
        //00494c32
        fstp st(0)
        //00494c34
        fld qword ptr [esp + 0x60]
        //00494c38
        fld qword ptr [esp + 0x58]
        //00494c3c
        fld qword ptr [esp + 0x50]
        //00494c40
        fld qword ptr [esp + 0x48]
        //00494c44
        fxch st(1)
        //00494c46
        fstp qword ptr [esp + 0x50]
        //00494c4a
        fxch st(1)
        //00494c4c
        fstp qword ptr [esp + 0x58]
        //00494c50
        fxch st(1)
        //00494c52
        fstp qword ptr [esp + 0x60]
        //00494c56
        fld dword ptr [physicalCameraConstant008fae64]
        //00494c5c
        fld dword ptr [esp + 0x18]
        //00494c60
        //fsub st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xe9
        //00494c62
        fxch st(1)
        //00494c64
        fst dword ptr [esp + 0xac]
        //00494c6b
        fld dword ptr [esp + 0x24]
        //00494c6f
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00494c71
        fld dword ptr [esp + 0x28]
        //00494c75
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //00494c77
        fld dword ptr [esp + 0x2c]
        //00494c7b
        fmulp st(3),st(0)
        //00494c7d
        fld dword ptr [esp + 0x14]
        //00494c81
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00494c83
        faddp st(2),st(0)
        //00494c85
        fld dword ptr [esp + 0x1c]
        //00494c89
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00494c8b
        faddp st(1),st(0)
        //00494c8d
        fld dword ptr [esp + 0x20]
        //00494c91
        fmulp st(4),st(0)
        //00494c93
        fxch st(3)
        //00494c95
        faddp st(2),st(0)
        //00494c97
        fstp dword ptr [esp + 0x24]
        //00494c9b
        fxch st(1)
        //00494c9d
        fstp dword ptr [esp + 0x28]
        //00494ca1
        fstp dword ptr [esp + 0x2c]
        //00494ca5
        fld st(0)
        //00494ca7
        fmul dword ptr [esp + 0x44]
        //00494cab
        fld qword ptr [esp + 0x50]
        //00494caf
        fld st(0)
        //00494cb1
        fmul dword ptr [esp + 0x3c]
        //00494cb5
        faddp st(2),st(0)
        //00494cb7
        fld qword ptr [esp + 0x58]
        //00494cbb
        fld st(0)
        //00494cbd
        fmul dword ptr [esp + 0x38]
        //00494cc1
        faddp st(3),st(0)
        //00494cc3
        fld qword ptr [esp + 0x60]
        //00494cc7
        fld st(0)
        //00494cc9
        fmul dword ptr [esp + 0x34]
        //00494ccd
        faddp st(4),st(0)
        //00494ccf
        fxch st(3)
        //00494cd1
        fcom dword ptr [physicalCameraConstant008fae74]
        //00494cd7
        fnstsw ax
        //00494cd9
        sahf
        //00494cda
        fld dword ptr [esp + 0xac]
        //00494ce1
        jb camera_00494e25
        //00494ce7
        fld dword ptr [physicalCameraConstant008fae88]
        //00494ced
        fld dword ptr [esp + 0x18]
        //00494cf1
        fcomp dword ptr [physicalCameraConstant008fae78]
        //00494cf7
        fnstsw ax
        //00494cf9
        sahf
        //00494cfa
        ja camera_00494d3a
        //00494cfc
        fstp st(1)
        //00494cfe
        fxch st(4)
        //00494d00
        fstp qword ptr [esp + 0x60]
        //00494d04
        fmul dword ptr [physicalCameraConstant008fae84]
        //00494d0a
        fld dword ptr [physicalCameraConstant008fae64]
        //00494d10
        //fadd st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc1
        //00494d12
        fxch st(1)
        //00494d14
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494d16
        fmulp st(4),st(0)
        //00494d18
        fld dword ptr [esp + 0x18]
        //00494d1c
        fld st(0)
        //00494d1e
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00494d20
        fld dword ptr [physicalCameraConstant008fae8c]
        //00494d26
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00494d28
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00494d2a
        fmulp st(1),st(0)
        //00494d2c
        faddp st(2),st(0)
        //00494d2e
        fxch st(4)
        //00494d30
        faddp st(1),st(0)
        //00494d32
        fmulp st(3),st(0)
        //00494d34
        fld qword ptr [esp + 0x60]
        //00494d38
        jmp camera_00494d74
    camera_00494d3a:
        //00494d3a
        fxch st(5)
        //00494d3c
        fstp qword ptr [esp + 0x60]
        //00494d40
        fld st(0)
        //00494d42
        fxch st(2)
        //00494d44
        fmul dword ptr [physicalCameraConstant008fae84]
        //00494d4a
        fld dword ptr [physicalCameraConstant008fae64]
        //00494d50
        //fadd st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc1
        //00494d52
        fxch st(1)
        //00494d54
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494d56
        fmulp st(6),st(0)
        //00494d58
        fxch st(2)
        //00494d5a
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00494d5c
        fld dword ptr [physicalCameraConstant008fae8c]
        //00494d62
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00494d64
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00494d66
        fmulp st(1),st(0)
        //00494d68
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00494d6a
        faddp st(5),st(0)
        //00494d6c
        fmulp st(4),st(0)
        //00494d6e
        fsubrp st(3),st(0)
        //00494d70
        fld qword ptr [esp + 0x60]
    camera_00494d74:
        //00494d74
        fld dword ptr [esp + 0x44]
        //00494d78
        //fsub st(5); exact native register bytes
        _emit 0xd8
        _emit 0xe5
        //00494d7a
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00494d7c
        faddp st(5),st(0)
        //00494d7e
        fld dword ptr [esp + 0x3c]
        //00494d82
        //fsub st(3); exact native register bytes
        _emit 0xd8
        _emit 0xe3
        //00494d84
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00494d86
        faddp st(3),st(0)
        //00494d88
        fld dword ptr [esp + 0x38]
        //00494d8c
        //fsub st(2); exact native register bytes
        _emit 0xd8
        _emit 0xe2
        //00494d8e
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00494d90
        faddp st(2),st(0)
        //00494d92
        fld st(1)
        //00494d94
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494d96
        fld dword ptr [esp + 0x34]
        //00494d9a
        //fsub st(2); exact native register bytes
        _emit 0xd8
        _emit 0xe2
        //00494d9c
        fmulp st(5),st(0)
        //00494d9e
        fxch st(4)
        //00494da0
        faddp st(1),st(0)
        //00494da2
        fld st(4)
        //00494da4
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494da6
        fld st(3)
        //00494da8
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494daa
        faddp st(1),st(0)
        //00494dac
        faddp st(4),st(0)
        //00494dae
        fld st(0)
        //00494db0
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494db2
        faddp st(4),st(0)
        //00494db4
        fld dword ptr [physicalCameraConstant008fae94]
        //00494dba
        //fadd st(4); exact native register bytes
        _emit 0xd8
        _emit 0xc4
        //00494dbc
        fmul dword ptr [physicalCameraConstant008fae98]
        //00494dc2
        fadd dword ptr [physicalCameraConstant008fae90]
        //00494dc8
        fxch st(4)
        //00494dca
        fcom qword ptr [physicalCameraConstant008faca8]
        //00494dd0
        fnstsw ax
        //00494dd2
        sahf
        //00494dd3
        ja camera_00494e14
        //00494dd5
        fld st(4)
        //00494dd7
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494dd9
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00494ddb
        fadd dword ptr [physicalCameraConstant008fae94]
        //00494de1
        fmul dword ptr [physicalCameraConstant008fae98]
        //00494de7
        fadd dword ptr [physicalCameraConstant008fae90]
        //00494ded
        fmulp st(5),st(0)
        //00494def
        fcom qword ptr [physicalCameraConstant008facb0]
        //00494df5
        fnstsw ax
        //00494df7
        sahf
        //00494df8
        ja camera_00494e14
        //00494dfa
        fld st(4)
        //00494dfc
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494dfe
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00494e00
        fadd dword ptr [physicalCameraConstant008fae94]
        //00494e06
        fmul dword ptr [physicalCameraConstant008fae98]
        //00494e0c
        fadd dword ptr [physicalCameraConstant008fae90]
        //00494e12
        fmulp st(5),st(0)
    camera_00494e14:
        //00494e14
        fstp st(0)
        //00494e16
        fxch st(3)
        //00494e18
        //fmul st(4), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcc
        //00494e1a
        //fmul st(2), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xca
        //00494e1c
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //00494e1e
        fmulp st(3),st(0)
        //00494e20
        jmp camera_00494f8c
    camera_00494e25:
        //00494e25
        fld dword ptr [esp + 0x44]
        //00494e29
        fchs
        //00494e2b
        fxch st(2)
        //00494e2d
        fchs
        //00494e2f
        fxch st(2)
        //00494e31
        fstp dword ptr [esp + 0x44]
        //00494e35
        fld dword ptr [esp + 0x3c]
        //00494e39
        fchs
        //00494e3b
        fstp dword ptr [esp + 0x3c]
        //00494e3f
        fld dword ptr [esp + 0x38]
        //00494e43
        fchs
        //00494e45
        fstp dword ptr [esp + 0x38]
        //00494e49
        fld dword ptr [esp + 0x34]
        //00494e4d
        fchs
        //00494e4f
        fstp dword ptr [esp + 0x34]
        //00494e53
        fld dword ptr [physicalCameraConstant008fae88]
        //00494e59
        fld dword ptr [esp + 0x18]
        //00494e5d
        fcomp dword ptr [physicalCameraConstant008fae78]
        //00494e63
        fnstsw ax
        //00494e65
        sahf
        //00494e66
        ja camera_00494ea6
        //00494e68
        fstp st(1)
        //00494e6a
        fxch st(4)
        //00494e6c
        fstp qword ptr [esp + 0x60]
        //00494e70
        fmul dword ptr [physicalCameraConstant008fae84]
        //00494e76
        fld dword ptr [physicalCameraConstant008fae64]
        //00494e7c
        //fadd st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc1
        //00494e7e
        fxch st(1)
        //00494e80
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494e82
        fmulp st(4),st(0)
        //00494e84
        fld dword ptr [esp + 0x18]
        //00494e88
        fld st(0)
        //00494e8a
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00494e8c
        fld dword ptr [physicalCameraConstant008fae8c]
        //00494e92
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00494e94
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00494e96
        fmulp st(1),st(0)
        //00494e98
        faddp st(2),st(0)
        //00494e9a
        fxch st(4)
        //00494e9c
        faddp st(1),st(0)
        //00494e9e
        fmulp st(3),st(0)
        //00494ea0
        fld qword ptr [esp + 0x60]
        //00494ea4
        jmp camera_00494ee0
    camera_00494ea6:
        //00494ea6
        fxch st(5)
        //00494ea8
        fstp qword ptr [esp + 0x60]
        //00494eac
        fld st(0)
        //00494eae
        fxch st(2)
        //00494eb0
        fmul dword ptr [physicalCameraConstant008fae84]
        //00494eb6
        fld dword ptr [physicalCameraConstant008fae64]
        //00494ebc
        //fadd st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc1
        //00494ebe
        fxch st(1)
        //00494ec0
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494ec2
        fmulp st(6),st(0)
        //00494ec4
        fxch st(2)
        //00494ec6
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00494ec8
        fld dword ptr [physicalCameraConstant008fae8c]
        //00494ece
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00494ed0
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00494ed2
        fmulp st(1),st(0)
        //00494ed4
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00494ed6
        faddp st(5),st(0)
        //00494ed8
        fmulp st(4),st(0)
        //00494eda
        fsubrp st(3),st(0)
        //00494edc
        fld qword ptr [esp + 0x60]
    camera_00494ee0:
        //00494ee0
        fld dword ptr [esp + 0x44]
        //00494ee4
        //fsub st(5); exact native register bytes
        _emit 0xd8
        _emit 0xe5
        //00494ee6
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00494ee8
        faddp st(5),st(0)
        //00494eea
        fld dword ptr [esp + 0x3c]
        //00494eee
        //fsub st(3); exact native register bytes
        _emit 0xd8
        _emit 0xe3
        //00494ef0
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00494ef2
        faddp st(3),st(0)
        //00494ef4
        fld dword ptr [esp + 0x38]
        //00494ef8
        //fsub st(2); exact native register bytes
        _emit 0xd8
        _emit 0xe2
        //00494efa
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00494efc
        faddp st(2),st(0)
        //00494efe
        fld st(1)
        //00494f00
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494f02
        fld dword ptr [esp + 0x34]
        //00494f06
        //fsub st(2); exact native register bytes
        _emit 0xd8
        _emit 0xe2
        //00494f08
        fmulp st(5),st(0)
        //00494f0a
        fxch st(4)
        //00494f0c
        faddp st(1),st(0)
        //00494f0e
        fld st(4)
        //00494f10
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494f12
        fld st(3)
        //00494f14
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494f16
        faddp st(1),st(0)
        //00494f18
        faddp st(4),st(0)
        //00494f1a
        fld st(0)
        //00494f1c
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494f1e
        faddp st(4),st(0)
        //00494f20
        fld dword ptr [physicalCameraConstant008fae94]
        //00494f26
        //fadd st(4); exact native register bytes
        _emit 0xd8
        _emit 0xc4
        //00494f28
        fmul dword ptr [physicalCameraConstant008fae98]
        //00494f2e
        fadd dword ptr [physicalCameraConstant008fae90]
        //00494f34
        fxch st(4)
        //00494f36
        fcom qword ptr [physicalCameraConstant008faca8]
        //00494f3c
        fnstsw ax
        //00494f3e
        sahf
        //00494f3f
        ja camera_00494f80
        //00494f41
        fld st(4)
        //00494f43
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494f45
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00494f47
        fadd dword ptr [physicalCameraConstant008fae94]
        //00494f4d
        fmul dword ptr [physicalCameraConstant008fae98]
        //00494f53
        fadd dword ptr [physicalCameraConstant008fae90]
        //00494f59
        fmulp st(5),st(0)
        //00494f5b
        fcom qword ptr [physicalCameraConstant008facb0]
        //00494f61
        fnstsw ax
        //00494f63
        sahf
        //00494f64
        ja camera_00494f80
        //00494f66
        fld st(4)
        //00494f68
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494f6a
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00494f6c
        fadd dword ptr [physicalCameraConstant008fae94]
        //00494f72
        fmul dword ptr [physicalCameraConstant008fae98]
        //00494f78
        fadd dword ptr [physicalCameraConstant008fae90]
        //00494f7e
        fmulp st(5),st(0)
    camera_00494f80:
        //00494f80
        fstp st(0)
        //00494f82
        fxch st(3)
        //00494f84
        //fmul st(4), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcc
        //00494f86
        //fmul st(2), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xca
        //00494f88
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //00494f8a
        fmulp st(3),st(0)
    camera_00494f8c:
        //00494f8c
        fxch st(2)
        //00494f8e
        fst qword ptr [esp + 0x60]
        //00494f92
        fld st(0)
        //00494f94
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494f96
        fld st(4)
        //00494f98
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494f9a
        fld st(4)
        //00494f9c
        fxch st(1)
        //00494f9e
        fadd dword ptr [physicalCameraConstant008fae9c]
        //00494fa4
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00494fa6
        fxch st(1)
        //00494fa8
        //fmul st(3); exact native register bytes
        _emit 0xd8
        _emit 0xcb
        //00494faa
        fld dword ptr [physicalCameraConstant008fae70]
        //00494fb0
        //fmul st(2), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xca
        //00494fb2
        fxch st(2)
        //00494fb4
        fstp dword ptr [esp + 0x1b8]
        //00494fbb
        fld st(6)
        //00494fbd
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00494fbf
        //fsub st(1); exact native register bytes
        _emit 0xd8
        _emit 0xe1
        //00494fc1
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //00494fc3
        mov eax, dword ptr [esp + 0x1b8]
        //00494fca
        fstp dword ptr [esp + 0x1c4]
        //00494fd1
        fld st(4)
        //00494fd3
        fmulp st(4),st(0)
        //00494fd5
        fld st(6)
        //00494fd7
        //fmul st(6); exact native register bytes
        _emit 0xd8
        _emit 0xce
        //00494fd9
        //fadd st(4); exact native register bytes
        _emit 0xd8
        _emit 0xc4
        //00494fdb
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //00494fdd
        mov ebp, dword ptr [esp + 0x1c4]
        //00494fe4
        fstp dword ptr [esp + 0x1d0]
        //00494feb
        fld st(4)
        //00494fed
        //fmul st(7); exact native register bytes
        _emit 0xd8
        _emit 0xcf
        //00494fef
        faddp st(1),st(0)
        //00494ff1
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00494ff3
        fstp dword ptr [esp + 0x1bc]
        //00494ffa
        fld st(3)
        //00494ffc
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00494ffe
        fadd dword ptr [physicalCameraConstant008fae9c]
        //00495004
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00495006
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00495008
        fstp dword ptr [esp + 0x1c8]
        //0049500f
        fld st(3)
        //00495011
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00495013
        fld qword ptr [esp + 0x60]
        //00495017
        //fmul st(7); exact native register bytes
        _emit 0xd8
        _emit 0xcf
        //00495019
        //fsub st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xe9
        //0049501b
        fxch st(1)
        //0049501d
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //0049501f
        fxch st(6)
        //00495021
        //fmul st(7), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcf
        //00495023
        fxch st(4)
        //00495025
        fsubp st(7),st(0)
        //00495027
        fxch st(5)
        //00495029
        fstp dword ptr [esp + 0x1d4]
        //00495030
        //fmul st(5), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcd
        //00495032
        fxch st(2)
        //00495034
        //fmul st(3), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcb
        //00495036
        fxch st(5)
        //00495038
        fstp dword ptr [esp + 0x1c0]
        //0049503f
        fxch st(3)
        //00495041
        faddp st(2),st(0)
        //00495043
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //00495045
        fxch st(1)
        //00495047
        fstp dword ptr [esp + 0x1cc]
        //0049504e
        fxch st(2)
        //00495050
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495052
        mov edx, dword ptr [esp + 0x1bc]
        //00495059
        fadd dword ptr [physicalCameraConstant008fae9c]
        //0049505f
        faddp st(1),st(0)
        //00495061
        fmulp st(1),st(0)
        //00495063
        fstp dword ptr [esp + 0x1d8]
        //0049506a
        mov ecx, dword ptr [esp + 0x1c0]
        //00495071
        mov edi, dword ptr [esp + 0x1c8]
        //00495078
        fld dword ptr [esp + 0x24]
        //0049507c
        fstp dword ptr [esp + 0x1dc]
        //00495083
        fld dword ptr [esp + 0x28]
        //00495087
        fstp dword ptr [esp + 0x1e0]
        //0049508e
        fld dword ptr [esp + 0x2c]
        //00495092
        fstp dword ptr [esp + 0x1e4]
        //00495099
        mov dword ptr [esi], eax
        //0049509b
        mov eax, dword ptr [esp + 0x1cc]
        //004950a2
        mov dword ptr [esi + 4], edx
        //004950a5
        mov dword ptr [esi + 8], ecx
        //004950a8
        mov dword ptr [esi + 0xc], ebp
        //004950ab
        mov dword ptr [esi + 0x10], edi
        //004950ae
        mov dword ptr [esi + 0x14], eax
        //004950b1
        mov eax, dword ptr [esp + 0x1d0]
        //004950b8
        mov dword ptr [esi + 0x18], eax
        //004950bb
        mov eax, dword ptr [esp + 0x1d4]
        //004950c2
        mov dword ptr [esi + 0x1c], eax
        //004950c5
        mov eax, dword ptr [esp + 0x1d8]
        //004950cc
        mov dword ptr [esi + 0x20], eax
        //004950cf
        mov eax, dword ptr [esp + 0x1dc]
        //004950d6
        mov dword ptr [esi + 0x24], eax
        //004950d9
        mov eax, dword ptr [esp + 0x1e0]
        //004950e0
        mov dword ptr [esi + 0x28], eax
        //004950e3
        mov eax, dword ptr [esp + 0x1e4]
        //004950ea
        mov dword ptr [esi + 0x2c], eax
    camera_004950ed:
        //004950ed
        mov eax, 1
        //004950f2
        add esp, 0x294
        //004950f8
        pop ebp
        //004950f9
        pop esi
        //004950fa
        pop edi
        //004950fb
        ret 4
    camera_004950fe:
        //004950fe
        mov edx,dword ptr [physicalCameraVehicleCell]
        mov edx,dword ptr [edx]
    camera_00495104:
        //00495104
        test edx, edx
        //00495106
        je camera_0049511b
        //00495108
        mov ecx, dword ptr [edx + 0x98c]
        //0049510e
        test ecx, ecx
        //00495110
        je camera_0049511b
        //00495112
        cmp dword ptr [edx + 0x994], 0
        //00495119
        jne camera_0049516a
    camera_0049511b:
        //0049511b
        mov ecx, dword ptr [edi + 0x170]
        //00495121
        test ecx, ecx
        //00495123
        je camera_00495159
        //00495125
        mov edx, dword ptr [ecx]
        //00495127
        lea eax, [esp + 0x188]
        //0049512e
        push esi
        //0049512f
        push eax
        //00495130
        call dword ptr [edx + 0x1c]
        //00495133
        mov edx, dword ptr [esi + 0x24]
        //00495136
        mov eax, dword ptr [esi + 0x28]
        //00495139
        mov esi, dword ptr [esi + 0x2c]
        //0049513c
        mov dword ptr [esp + 0x248], edx
        //00495143
        mov dword ptr [esp + 0x24c], eax
        //0049514a
        mov dword ptr [esp + 0x250], esi
        //00495151
        push esi
        //00495152
        push eax
        //00495153
        push edx
        //00495154
        call SetPhysicalSceneEnvironmentPosition006F48E0
    camera_00495159:
        //00495159
        mov eax, 1
        //0049515e
        add esp, 0x294
        //00495164
        pop ebp
        //00495165
        pop esi
        //00495166
        pop edi
        //00495167
        ret 4
    camera_0049516a:
        //0049516a
        mov edx, dword ptr [ecx]
        //0049516c
        lea eax, [esp + 0x110]
        //00495173
        push esi
        //00495174
        push eax
        //00495175
        call dword ptr [edx + 0x1c]
        //00495178
        mov eax,dword ptr [physicalCameraVehicleCell]
        mov eax,dword ptr [eax]
        //0049517d
        mov edx, dword ptr [eax + 0x994]
        //00495183
        cmp edx, 1
        //00495186
        je camera_0049519e
        //00495188
        cmp edx, 3
        //0049518b
        je camera_0049519e
    camera_0049518d:
        //0049518d
        mov eax, 1
        //00495192
        add esp, 0x294
        //00495198
        pop ebp
        //00495199
        pop esi
        //0049519a
        pop edi
        //0049519b
        ret 4
    camera_0049519e:
        //0049519e
        mov ecx, dword ptr [edi + 0x170]
        //004951a4
        test ecx, ecx
        //004951a6
        je camera_0049518d
        //004951a8
        fld dword ptr [eax + 0x998]
        //004951ae
        fdiv dword ptr [eax + 0x99c]
        //004951b4
        fld dword ptr [physicalCameraConstant008fae64]
        //004951ba
        //fcom st(1); exact native register bytes
        _emit 0xd8
        _emit 0xd1
        //004951bc
        fnstsw ax
        //004951be
        sahf
        //004951bf
        jae camera_004951c3
        //004951c1
        fst st(1)
    camera_004951c3:
        //004951c3
        cmp edx, 3
        //004951c6
        fxch st(1)
        //004951c8
        fstp dword ptr [esp + 0x44]
        //004951cc
        jne camera_004951d8
        //004951ce
        fld dword ptr [esp + 0x44]
        //004951d2
        //fsubr st(1); exact native register bytes
        _emit 0xd8
        _emit 0xe9
        //004951d4
        fstp dword ptr [esp + 0x44]
    camera_004951d8:
        //004951d8
        fstp st(0)
        //004951da
        mov eax, dword ptr [ecx]
        //004951dc
        lea ebp, [esp + 0x110]
        //004951e3
        lea edx, [esp + 0xb0]
        //004951ea
        push edx
        //004951eb
        push ebp
        //004951ec
        call dword ptr [eax + 0x1c]
        //004951ef
        add esp, -0x10
        //004951f2
        lea eax, [esp + 0xc0]
        //004951f9
        mov ecx, edi
        //004951fb
        mov dword ptr [esp], esi
        //004951fe
        mov dword ptr [esp + 4], eax
        //00495202
        mov dword ptr [esp + 8], esi
        //00495206
        fld dword ptr [esp + 0x54]
        //0049520a
        fstp dword ptr [esp + 0xc]
        //0049520e
        call physicalCameraBlendNative
        //00495213
        jmp camera_0049518d
    camera_00495218:
        //00495218
        xor edx, edx
        //0049521a
        jmp camera_00494085
    }
}

__declspec(naked) void __stdcall physicalCameraBlendNative(NativeScoreTransform*,const NativeScoreTransform*,const NativeScoreTransform*,float) {
    __asm {
        //00495220
        push edi
        //00495221
        push esi
        //00495222
        push ebp
        //00495223
        sub esp, 0x198
        //00495229
        mov ecx, dword ptr [esp + 0x1a8]
        //00495230
        mov edi, dword ptr [esp + 0x1ac]
        //00495237
        mov edx, dword ptr [esp + 0x1b0]
        //0049523e
        mov eax, dword ptr [edi]
        //00495240
        fld dword ptr [edi + 0x24]
        //00495243
        fstp dword ptr [esp + 0x20]
        //00495247
        fld dword ptr [edi + 0x28]
        //0049524a
        fstp dword ptr [esp + 0x24]
        //0049524e
        fld dword ptr [edi + 0x2c]
        //00495251
        fstp dword ptr [esp + 0x28]
        //00495255
        fld dword ptr [edx + 0x24]
        //00495258
        fstp dword ptr [esp + 0x14]
        //0049525c
        fld dword ptr [edx + 0x28]
        //0049525f
        fstp dword ptr [esp + 0x18]
        //00495263
        fld dword ptr [edx + 0x2c]
        //00495266
        fstp dword ptr [esp + 0x1c]
        //0049526a
        fld dword ptr [edi]
        //0049526c
        fst dword ptr [esp + 0xa0]
        //00495273
        mov dword ptr [esp + 0x128], eax
        //0049527a
        mov eax, dword ptr [edi + 4]
        //0049527d
        fld dword ptr [edi + 4]
        //00495280
        fst dword ptr [esp + 0xc]
        //00495284
        mov dword ptr [esp + 0x12c], eax
        //0049528b
        mov eax, dword ptr [edi + 8]
        //0049528e
        fld dword ptr [edi + 8]
        //00495291
        fstp dword ptr [esp + 0x40]
        //00495295
        mov dword ptr [esp + 0x130], eax
        //0049529c
        mov eax, dword ptr [edi + 0xc]
        //0049529f
        fld dword ptr [edi + 0xc]
        //004952a2
        fst dword ptr [esp + 0x30]
        //004952a6
        mov dword ptr [esp + 0x134], eax
        //004952ad
        mov eax, dword ptr [edi + 0x10]
        //004952b0
        fld dword ptr [edi + 0x10]
        //004952b3
        //fmul st(3), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcb
        //004952b5
        mov dword ptr [esp + 0x138], eax
        //004952bc
        mov eax, dword ptr [edi + 0x14]
        //004952bf
        fld dword ptr [edi + 0x14]
        //004952c2
        fst dword ptr [esp + 0x10]
        //004952c6
        mov dword ptr [esp + 0x13c], eax
        //004952cd
        mov eax, dword ptr [edi + 0x18]
        //004952d0
        fld dword ptr [edi + 0x18]
        //004952d3
        fst dword ptr [esp + 0x3c]
        //004952d7
        mov dword ptr [esp + 0x140], eax
        //004952de
        mov eax, dword ptr [edi + 0x1c]
        //004952e1
        fld dword ptr [edi + 0x1c]
        //004952e4
        fst dword ptr [esp + 0x38]
        //004952e8
        mov dword ptr [esp + 0x144], eax
        //004952ef
        mov eax, dword ptr [edi + 0x20]
        //004952f2
        fld dword ptr [edi + 0x20]
        //004952f5
        //fmul st(7), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcf
        //004952f7
        fstp dword ptr [esp + 0x98]
        //004952fe
        fld st(5)
        //00495300
        //fmul st(3); exact native register bytes
        _emit 0xd8
        _emit 0xcb
        //00495302
        mov dword ptr [esp + 0x148], eax
        //00495309
        mov eax, dword ptr [edi + 0x24]
        //0049530c
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //0049530e
        mov dword ptr [esp + 0x14c], eax
        //00495315
        mov eax, dword ptr [edi + 0x28]
        //00495318
        faddp st(7),st(0)
        //0049531a
        mov dword ptr [esp + 0x150], eax
        //00495321
        mov eax, dword ptr [edi + 0x2c]
        //00495324
        fld st(4)
        //00495326
        mov dword ptr [esp + 0x154], eax
        //0049532d
        fmulp st(1),st(0)
        //0049532f
        fld dword ptr [esp + 0x40]
        //00495333
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //00495335
        fxch st(1)
        //00495337
        faddp st(7),st(0)
        //00495339
        //fmul st(3); exact native register bytes
        _emit 0xd8
        _emit 0xcb
        //0049533b
        fmulp st(1),st(0)
        //0049533d
        fsubp st(5),st(0)
        //0049533f
        fxch st(2)
        //00495341
        fmulp st(3),st(0)
        //00495343
        fld dword ptr [esp + 0x98]
        //0049534a
        //fmul st(3), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcb
        //0049534c
        fxch st(3)
        //0049534e
        fsubp st(4),st(0)
        //00495350
        fxch st(1)
        //00495352
        fmul dword ptr [esp + 0x38]
        //00495356
        fld dword ptr [esp + 0xa0]
        //0049535d
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //0049535f
        fxch st(1)
        //00495361
        fsubp st(4),st(0)
        //00495363
        fxch st(3)
        //00495365
        fcomp dword ptr [physicalCameraConstant008faea0]
        //0049536b
        fnstsw ax
        //0049536d
        sahf
        //0049536e
        jae camera_004953d9
        //00495370
        fstp st(1)
        //00495372
        fld dword ptr [esp + 0x144]
        //00495379
        fchs
        //0049537b
        fld dword ptr [esp + 0x148]
        //00495382
        fchs
        //00495384
        fld dword ptr [esp + 0x3c]
        //00495388
        fchs
        //0049538a
        fst dword ptr [esp + 0x3c]
        //0049538e
        fxch st(2)
        //00495390
        fst dword ptr [esp + 0x38]
        //00495394
        fxch st(2)
        //00495396
        fstp dword ptr [esp + 0xbc]
        //0049539d
        fxch st(1)
        //0049539f
        fstp dword ptr [esp + 0xc0]
        //004953a6
        fst dword ptr [esp + 0xc4]
        //004953ad
        mov eax, dword ptr [esp + 0xbc]
        //004953b4
        mov edi, dword ptr [esp + 0xc0]
        //004953bb
        mov dword ptr [esp + 0x140], eax
        //004953c2
        mov eax, dword ptr [esp + 0xc4]
        //004953c9
        mov dword ptr [esp + 0x144], edi
        //004953d0
        mov dword ptr [esp + 0x148], eax
        //004953d7
        fxch st(1)
    camera_004953d9:
        //004953d9
        fld st(2)
        //004953db
        fld st(1)
        //004953dd
        fxch st(1)
        //004953df
        fadd dword ptr [physicalCameraConstant008faea4]
        //004953e5
        //fsubr st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xe1
        //004953e7
        fxch st(1)
        //004953e9
        //fsub st(3); exact native register bytes
        _emit 0xd8
        _emit 0xe3
        //004953eb
        fcom dword ptr [physicalCameraConstant008faea0]
        //004953f1
        fnstsw ax
        //004953f3
        sahf
        //004953f4
        jae camera_00495400
        //004953f6
        fstp st(0)
        //004953f8
        fld dword ptr [physicalCameraConstant008faea0]
        //004953fe
        jmp camera_00495408
    camera_00495400:
        //00495400
        fsqrt
        //00495402
        fmul dword ptr [physicalCameraConstant008faea8]
    camera_00495408:
        //00495408
        fst dword ptr [esp + 0x190]
        //0049540f
        fchs
        //00495411
        fstp dword ptr [esp + 0x194]
        //00495418
        fld st(1)
        //0049541a
        fxch st(4)
        //0049541c
        fsubr dword ptr [physicalCameraConstant008faea4]
        //00495422
        //fadd st(4), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc4
        //00495424
        fxch st(3)
        //00495426
        //fsub st(4), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xec
        //00495428
        fxch st(4)
        //0049542a
        fcom dword ptr [physicalCameraConstant008faea0]
        //00495430
        fnstsw ax
        //00495432
        sahf
        //00495433
        jae camera_0049543f
        //00495435
        fstp st(0)
        //00495437
        fld dword ptr [physicalCameraConstant008faea0]
        //0049543d
        jmp camera_00495447
    camera_0049543f:
        //0049543f
        fsqrt
        //00495441
        fmul dword ptr [physicalCameraConstant008faea8]
    camera_00495447:
        //00495447
        fst dword ptr [esp + 0x188]
        //0049544e
        fchs
        //00495450
        fxch st(2)
        //00495452
        //fsub st(3), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xeb
        //00495454
        fxch st(2)
        //00495456
        fstp dword ptr [esp + 0x18c]
        //0049545d
        fxch st(2)
        //0049545f
        //fadd st(3); exact native register bytes
        _emit 0xd8
        _emit 0xc3
        //00495461
        fcom dword ptr [physicalCameraConstant008faea0]
        //00495467
        fnstsw ax
        //00495469
        sahf
        //0049546a
        jae camera_00495476
        //0049546c
        fstp st(0)
        //0049546e
        fld dword ptr [physicalCameraConstant008faea0]
        //00495474
        jmp camera_0049547e
    camera_00495476:
        //00495476
        fsqrt
        //00495478
        fmul dword ptr [physicalCameraConstant008faea8]
    camera_0049547e:
        //0049547e
        fst dword ptr [esp + 0x180]
        //00495485
        fchs
        //00495487
        fxch st(1)
        //00495489
        faddp st(2),st(0)
        //0049548b
        fstp dword ptr [esp + 0x184]
        //00495492
        faddp st(1),st(0)
        //00495494
        fcom dword ptr [physicalCameraConstant008faea0]
        //0049549a
        fnstsw ax
        //0049549c
        sahf
        //0049549d
        jae camera_004954a9
        //0049549f
        fstp st(0)
        //004954a1
        fld dword ptr [physicalCameraConstant008faea0]
        //004954a7
        jmp camera_004954b1
    camera_004954a9:
        //004954a9
        fsqrt
        //004954ab
        fmul dword ptr [physicalCameraConstant008faea8]
    camera_004954b1:
        //004954b1
        fst dword ptr [esp + 0x178]
        //004954b8
        fld st(0)
        //004954ba
        fchs
        //004954bc
        fst dword ptr [esp + 0x17c]
        //004954c3
        xor edi, edi
        //004954c5
        fldz
        //004954c7
        fld dword ptr [physicalCameraConstant008faeac]
        //004954cd
        fldz
        //004954cf
        fldz
        //004954d1
        fxch st(2)
        //004954d3
        fstp dword ptr [esp + 0x2c]
        //004954d7
        fldz
        //004954d9
        fld dword ptr [physicalCameraConstant008faeac]
        //004954df
        fxch st(1)
        //004954e1
        fstp qword ptr [esp + 0x60]
        //004954e5
        fxch st(3)
        //004954e7
        fstp qword ptr [esp + 0x58]
        //004954eb
        fstp qword ptr [esp + 0x50]
        //004954ef
        fstp qword ptr [esp + 0x48]
        //004954f3
        fstp dword ptr [esp + 0xa0]
        //004954fa
        fxch st(1)
        //004954fc
        fstp dword ptr [esp + 0x9c]
        //00495503
        fld dword ptr [physicalCameraConstant008faeb4]
        //00495509
        fld dword ptr [physicalCameraConstant008faeb0]
        //0049550f
        fxch st(1)
        //00495511
        fxch st(2)
    camera_00495513:
        //00495513
        xor ebp, ebp
        //00495515
        fld st(1)
        //00495517
        fld st(1)
        //00495519
        fld dword ptr [esp + edi*4 + 0x190]
        //00495520
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //00495522
        fld st(5)
        //00495524
        fld dword ptr [esp + 0x9c]
        //0049552b
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //0049552d
        //fmul st(4), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcc
        //0049552f
        //fmul st(7); exact native register bytes
        _emit 0xd8
        _emit 0xcf
        //00495531
        fxch st(1)
        //00495533
        //fmul st(3); exact native register bytes
        _emit 0xd8
        _emit 0xcb
        //00495535
        fxch st(3)
        //00495537
        //fmul st(6); exact native register bytes
        _emit 0xd8
        _emit 0xce
        //00495539
        fstp dword ptr [esp + 0x8c]
        //00495540
        fxch st(2)
        //00495542
        fstp dword ptr [esp + 0x90]
        //00495549
        fxch st(1)
        //0049554b
        fstp dword ptr [esp + 0x94]
        //00495552
        fxch st(1)
        //00495554
        fstp dword ptr [esp + 0x98]
        //0049555b
        fstp dword ptr [esp + 0x84]
        //00495562
        fstp dword ptr [esp + 0x88]
    camera_00495569:
        //00495569
        xor esi, esi
        //0049556b
        fld st(0)
        //0049556d
        fld st(1)
        //0049556f
        fld dword ptr [esp + ebp*4 + 0x188]
        //00495576
        fld dword ptr [esp + 0x84]
        //0049557d
        fld st(0)
        //0049557f
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //00495581
        fxch st(1)
        //00495583
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //00495585
        fxch st(1)
        //00495587
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00495589
        fxch st(1)
        //0049558b
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //0049558d
        fxch st(1)
        //0049558f
        fsub dword ptr [esp + 0x30]
        //00495593
        fxch st(1)
        //00495595
        fsub dword ptr [esp + 0xc]
        //00495599
        fld dword ptr [esp + 0x9c]
        //004955a0
        //fmul st(3); exact native register bytes
        _emit 0xd8
        _emit 0xcb
        //004955a2
        //fmul st(5), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcd
        //004955a4
        fxch st(5)
        //004955a6
        fstp dword ptr [esp + 0x7c]
        //004955aa
        fxch st(4)
        //004955ac
        //fmul st(6); exact native register bytes
        _emit 0xd8
        _emit 0xce
        //004955ae
        fld dword ptr [esp + 0x88]
        //004955b5
        //fmul st(3); exact native register bytes
        _emit 0xd8
        _emit 0xcb
        //004955b7
        //fmul st(4), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcc
        //004955b9
        fxch st(4)
        //004955bb
        fstp dword ptr [esp + 0x80]
        //004955c2
        fxch st(3)
        //004955c4
        //fmul st(6); exact native register bytes
        _emit 0xd8
        _emit 0xce
        //004955c6
        fstp dword ptr [esp + 0x78]
        //004955ca
        fxch st(2)
        //004955cc
        fstp dword ptr [esp + 0x74]
        //004955d0
        fxch st(2)
        //004955d2
        fstp dword ptr [esp + 0x70]
        //004955d6
        fstp dword ptr [esp + 0x6c]
        //004955da
        fstp dword ptr [esp + 0x68]
        //004955de
        fstp st(1)
        //004955e0
        fstp st(0)
    camera_004955e2:
        //004955e2
        fld dword ptr [esp + esi*4 + 0x180]
        //004955e9
        inc esi
        //004955ea
        fld dword ptr [esp + 0x9c]
        //004955f1
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //004955f3
        fld dword ptr [physicalCameraConstant008faeb4]
        //004955f9
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //004955fb
        fadd dword ptr [esp + 0x6c]
        //004955ff
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495601
        fld dword ptr [esp + 0x84]
        //00495608
        fld st(0)
        //0049560a
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //0049560c
        fld dword ptr [physicalCameraConstant008faeb0]
        //00495612
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //00495614
        //fmul st(4), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcc
        //00495616
        fxch st(1)
        //00495618
        fsub dword ptr [esp + 0x3c]
        //0049561c
        fxch st(2)
        //0049561e
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00495620
        fxch st(2)
        //00495622
        fst dword ptr [esp + 8]
        //00495626
        fxch st(1)
        //00495628
        //fmul st(2), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xca
        //0049562a
        fld dword ptr [esp + 0x7c]
        //0049562e
        faddp st(2),st(0)
        //00495630
        fxch st(1)
        //00495632
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495634
        fxch st(4)
        //00495636
        fadd dword ptr [esp + 0x70]
        //0049563a
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //0049563c
        fxch st(4)
        //0049563e
        faddp st(3),st(0)
        //00495640
        fxch st(3)
        //00495642
        fstp dword ptr [esp + 4]
        //00495646
        fld dword ptr [esp + 0x68]
        //0049564a
        fld st(0)
        //0049564c
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //0049564e
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00495650
        fsub dword ptr [esp + 0x38]
        //00495654
        fxch st(1)
        //00495656
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00495658
        fxch st(1)
        //0049565a
        fst dword ptr [esp]
        //0049565d
        fxch st(4)
        //0049565f
        fmulp st(1),st(0)
        //00495661
        fld dword ptr [esp + 0x94]
        //00495668
        faddp st(4),st(0)
        //0049566a
        fxch st(3)
        //0049566c
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //0049566e
        fxch st(1)
        //00495670
        fsub dword ptr [esp + 0x40]
        //00495674
        fld dword ptr [esp + 0x74]
        //00495678
        //fadd st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc1
        //0049567a
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //0049567c
        fxch st(4)
        //0049567e
        fsub dword ptr [esp + 0x10]
        //00495682
        fld dword ptr [esp + 0x98]
        //00495689
        //fadd st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc1
        //0049568b
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //0049568d
        fxch st(4)
        //0049568f
        fadd dword ptr [esp + 4]
        //00495693
        faddp st(3),st(0)
        //00495695
        fxch st(4)
        //00495697
        faddp st(2),st(0)
        //00495699
        fxch st(2)
        //0049569b
        faddp st(1),st(0)
        //0049569d
        fst dword ptr [esp + 0x34]
        //004956a1
        fcomp dword ptr [esp + 0xa0]
        //004956a8
        fnstsw ax
        //004956aa
        sahf
        //004956ab
        fld dword ptr [esp + 8]
        //004956af
        fld dword ptr [esp]
        //004956b2
        jae camera_004956e5
        //004956b4
        fld dword ptr [esp + 0x34]
        //004956b8
        fstp dword ptr [esp + 0xa0]
        //004956bf
        fld dword ptr [esp + 0x84]
        //004956c6
        fstp qword ptr [esp + 0x48]
        //004956ca
        fld dword ptr [esp + 0x68]
        //004956ce
        fstp qword ptr [esp + 0x50]
        //004956d2
        fxch st(4)
        //004956d4
        fst qword ptr [esp + 0x58]
        //004956d8
        fld dword ptr [esp + 0x9c]
        //004956df
        fstp qword ptr [esp + 0x60]
        //004956e3
        fxch st(4)
    camera_004956e5:
        //004956e5
        fld st(4)
        //004956e7
        fmul dword ptr [esp + 0x88]
        //004956ee
        fld dword ptr [physicalCameraConstant008faeb4]
        //004956f4
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //004956f6
        fadd dword ptr [esp + 0x6c]
        //004956fa
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //004956fc
        fxch st(3)
        //004956fe
        fadd dword ptr [esp + 0x80]
        //00495705
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495707
        faddp st(3),st(0)
        //00495709
        fmul dword ptr [physicalCameraConstant008faeb0]
        //0049570f
        fadd dword ptr [esp + 0x70]
        //00495713
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495715
        faddp st(2),st(0)
        //00495717
        fadd dword ptr [esp + 0x90]
        //0049571e
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495720
        faddp st(1),st(0)
        //00495722
        fxch st(1)
        //00495724
        fadd dword ptr [esp + 0x78]
        //00495728
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //0049572a
        faddp st(1),st(0)
        //0049572c
        fxch st(1)
        //0049572e
        fadd dword ptr [esp + 0x8c]
        //00495735
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495737
        faddp st(1),st(0)
        //00495739
        fcom dword ptr [esp + 0xa0]
        //00495740
        fnstsw ax
        //00495742
        sahf
        //00495743
        jae camera_00495772
        //00495745
        fst dword ptr [esp + 0xa0]
        //0049574c
        fld dword ptr [esp + 0x84]
        //00495753
        fstp qword ptr [esp + 0x48]
        //00495757
        fld dword ptr [esp + 0x68]
        //0049575b
        fstp qword ptr [esp + 0x50]
        //0049575f
        fxch st(1)
        //00495761
        fst qword ptr [esp + 0x58]
        //00495765
        fld dword ptr [esp + 0x88]
        //0049576c
        fstp qword ptr [esp + 0x60]
        //00495770
        fxch st(1)
    camera_00495772:
        //00495772
        fstp st(1)
        //00495774
        fstp st(0)
        //00495776
        cmp esi, 2
        //00495779
        jl camera_004955e2
        //0049577f
        fld dword ptr [physicalCameraConstant008faeb4]
        //00495785
        inc ebp
        //00495786
        cmp ebp, 2
        //00495789
        fld dword ptr [physicalCameraConstant008faeb0]
        //0049578f
        jl camera_00495569
        //00495795
        fld dword ptr [esp + 0x88]
        //0049579c
        inc edi
        //0049579d
        cmp edi, 2
        //004957a0
        jl camera_00495513
        //004957a6
        fstp st(0)
        //004957a8
        fstp st(1)
        //004957aa
        mov edi, dword ptr [edx]
        //004957ac
        fstp st(0)
        //004957ae
        fld qword ptr [esp + 0x60]
        //004957b2
        fld qword ptr [esp + 0x58]
        //004957b6
        fld qword ptr [esp + 0x50]
        //004957ba
        fld qword ptr [esp + 0x48]
        //004957be
        fstp qword ptr [esp + 0x48]
        //004957c2
        fstp qword ptr [esp + 0x50]
        //004957c6
        fstp qword ptr [esp + 0x58]
        //004957ca
        fstp qword ptr [esp + 0x60]
        //004957ce
        fld dword ptr [edx]
        //004957d0
        fst dword ptr [esp + 0xa0]
        //004957d7
        mov dword ptr [esp + 0xf8], edi
        //004957de
        mov eax, dword ptr [edx + 4]
        //004957e1
        fld dword ptr [edx + 4]
        //004957e4
        fst dword ptr [esp + 4]
        //004957e8
        mov dword ptr [esp + 0xfc], eax
        //004957ef
        mov eax, dword ptr [edx + 8]
        //004957f2
        fld dword ptr [edx + 8]
        //004957f5
        fstp dword ptr [esp + 0xc]
        //004957f9
        mov dword ptr [esp + 0x100], eax
        //00495800
        mov eax, dword ptr [edx + 0xc]
        //00495803
        fld dword ptr [edx + 0xc]
        //00495806
        fst dword ptr [esp + 8]
        //0049580a
        mov dword ptr [esp + 0x104], eax
        //00495811
        mov eax, dword ptr [edx + 0x10]
        //00495814
        fld dword ptr [edx + 0x10]
        //00495817
        //fmul st(3), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcb
        //00495819
        fst dword ptr [esp + 0x40]
        //0049581d
        mov dword ptr [esp + 0x108], eax
        //00495824
        mov eax, dword ptr [edx + 0x14]
        //00495827
        fld dword ptr [edx + 0x14]
        //0049582a
        fst dword ptr [esp]
        //0049582d
        mov dword ptr [esp + 0x10c], eax
        //00495834
        mov eax, dword ptr [edx + 0x18]
        //00495837
        fld dword ptr [edx + 0x18]
        //0049583a
        fst dword ptr [esp + 0x10]
        //0049583e
        mov dword ptr [esp + 0x110], eax
        //00495845
        mov eax, dword ptr [edx + 0x1c]
        //00495848
        fld dword ptr [edx + 0x1c]
        //0049584b
        fst dword ptr [esp + 0x6c]
        //0049584f
        mov dword ptr [esp + 0x114], eax
        //00495856
        mov eax, dword ptr [edx + 0x20]
        //00495859
        fld dword ptr [edx + 0x20]
        //0049585c
        fst dword ptr [esp + 0x3c]
        //00495860
        fmulp st(7),st(0)
        //00495862
        fld st(5)
        //00495864
        mov dword ptr [esp + 0x118], eax
        //0049586b
        mov eax, dword ptr [edx + 0x24]
        //0049586e
        //fmul st(3); exact native register bytes
        _emit 0xd8
        _emit 0xcb
        //00495870
        mov dword ptr [esp + 0x11c], eax
        //00495877
        mov eax, dword ptr [edx + 0x28]
        //0049587a
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //0049587c
        mov dword ptr [esp + 0x120], eax
        //00495883
        mov edx, dword ptr [edx + 0x2c]
        //00495886
        faddp st(7),st(0)
        //00495888
        mov dword ptr [esp + 0x124], edx
        //0049588f
        fld st(4)
        //00495891
        fmulp st(1),st(0)
        //00495893
        fld dword ptr [esp + 0xc]
        //00495897
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //00495899
        fxch st(1)
        //0049589b
        faddp st(7),st(0)
        //0049589d
        fmulp st(3),st(0)
        //0049589f
        fmulp st(2),st(0)
        //004958a1
        fxch st(1)
        //004958a3
        fsubp st(4),st(0)
        //004958a5
        fxch st(1)
        //004958a7
        fmulp st(2),st(0)
        //004958a9
        fxch st(1)
        //004958ab
        fmul dword ptr [esp + 0x3c]
        //004958af
        fsubp st(2),st(0)
        //004958b1
        fld dword ptr [esp + 0x6c]
        //004958b5
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //004958b7
        fld dword ptr [esp + 0xa0]
        //004958be
        //fmul st(2), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xca
        //004958c0
        fxch st(2)
        //004958c2
        fsubp st(3),st(0)
        //004958c4
        fxch st(2)
        //004958c6
        fcomp dword ptr [physicalCameraConstant008faea0]
        //004958cc
        fnstsw ax
        //004958ce
        sahf
        //004958cf
        fld qword ptr [esp + 0x60]
        //004958d3
        fld qword ptr [esp + 0x58]
        //004958d7
        fld qword ptr [esp + 0x50]
        //004958db
        fld qword ptr [esp + 0x48]
        //004958df
        jae camera_0049593e
        //004958e1
        fstp st(5)
        //004958e3
        fld dword ptr [esp + 0x114]
        //004958ea
        fchs
        //004958ec
        fld dword ptr [esp + 0x118]
        //004958f3
        fchs
        //004958f5
        fld dword ptr [esp + 0x10]
        //004958f9
        fchs
        //004958fb
        fst dword ptr [esp + 0x10]
        //004958ff
        fxch st(1)
        //00495901
        fst dword ptr [esp + 0x3c]
        //00495905
        fxch st(1)
        //00495907
        fstp dword ptr [esp + 0xb0]
        //0049590e
        fxch st(1)
        //00495910
        fst dword ptr [esp + 0xb4]
        //00495917
        fxch st(1)
        //00495919
        fstp dword ptr [esp + 0xb8]
        //00495920
        mov eax, dword ptr [esp + 0xb0]
        //00495927
        mov edx, dword ptr [esp + 0xb4]
        //0049592e
        mov dword ptr [esp + 0x110], eax
        //00495935
        mov dword ptr [esp + 0x114], edx
        //0049593c
        fxch st(5)
    camera_0049593e:
        //0049593e
        fld dword ptr [physicalCameraConstant008faea4]
        //00495944
        //fadd st(5); exact native register bytes
        _emit 0xd8
        _emit 0xc5
        //00495946
        fst dword ptr [esp + 0x30]
        //0049594a
        fld dword ptr [esp + 0x40]
        //0049594e
        fsubp st(1),st(0)
        //00495950
        fsub dword ptr [esp + 0x3c]
        //00495954
        fcom dword ptr [physicalCameraConstant008faea0]
        //0049595a
        fnstsw ax
        //0049595c
        sahf
        //0049595d
        jae camera_00495969
        //0049595f
        fstp st(0)
        //00495961
        fld dword ptr [physicalCameraConstant008faea0]
        //00495967
        jmp camera_00495971
    camera_00495969:
        //00495969
        fsqrt
        //0049596b
        fmul dword ptr [physicalCameraConstant008faea8]
    camera_00495971:
        //00495971
        fst dword ptr [esp + 0x170]
        //00495978
        fchs
        //0049597a
        fstp dword ptr [esp + 0x174]
        //00495981
        fxch st(4)
        //00495983
        fsubr dword ptr [physicalCameraConstant008faea4]
        //00495989
        fld dword ptr [esp + 0x40]
        //0049598d
        //fadd st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc1
        //0049598f
        fsub dword ptr [esp + 0x3c]
        //00495993
        fcom dword ptr [physicalCameraConstant008faea0]
        //00495999
        fnstsw ax
        //0049599b
        sahf
        //0049599c
        jae camera_004959a8
        //0049599e
        fstp st(0)
        //004959a0
        fld dword ptr [physicalCameraConstant008faea0]
        //004959a6
        jmp camera_004959b0
    camera_004959a8:
        //004959a8
        fsqrt
        //004959aa
        fmul dword ptr [physicalCameraConstant008faea8]
    camera_004959b0:
        //004959b0
        fst dword ptr [esp + 0x168]
        //004959b7
        fchs
        //004959b9
        fstp dword ptr [esp + 0x16c]
        //004959c0
        fsub dword ptr [esp + 0x40]
        //004959c4
        fadd dword ptr [esp + 0x3c]
        //004959c8
        fcom dword ptr [physicalCameraConstant008faea0]
        //004959ce
        fnstsw ax
        //004959d0
        sahf
        //004959d1
        jae camera_004959dd
        //004959d3
        fstp st(0)
        //004959d5
        fld dword ptr [physicalCameraConstant008faea0]
        //004959db
        jmp camera_004959e5
    camera_004959dd:
        //004959dd
        fsqrt
        //004959df
        fmul dword ptr [physicalCameraConstant008faea8]
    camera_004959e5:
        //004959e5
        fst dword ptr [esp + 0x160]
        //004959ec
        fchs
        //004959ee
        fstp dword ptr [esp + 0x164]
        //004959f5
        fld dword ptr [esp + 0x30]
        //004959f9
        fadd dword ptr [esp + 0x40]
        //004959fd
        fadd dword ptr [esp + 0x3c]
        //00495a01
        fst dword ptr [esp + 0x30]
        //00495a05
        fcomp dword ptr [physicalCameraConstant008faea0]
        //00495a0b
        fnstsw ax
        //00495a0d
        sahf
        //00495a0e
        jae camera_00495a1c
        //00495a10
        fld dword ptr [physicalCameraConstant008faea0]
        //00495a16
        fstp dword ptr [esp + 0x30]
        //00495a1a
        jmp camera_00495a2c
    camera_00495a1c:
        //00495a1c
        fld dword ptr [esp + 0x30]
        //00495a20
        fsqrt
        //00495a22
        fmul dword ptr [physicalCameraConstant008faea8]
        //00495a28
        fstp dword ptr [esp + 0x30]
    camera_00495a2c:
        //00495a2c
        fld dword ptr [esp + 0x30]
        //00495a30
        xor edx, edx
        //00495a32
        fldz
        //00495a34
        fxch st(1)
        //00495a36
        fst dword ptr [esp + 0x158]
        //00495a3d
        fchs
        //00495a3f
        fst dword ptr [esp + 0x15c]
        //00495a46
        fldz
        //00495a48
        fxch st(2)
        //00495a4a
        fstp dword ptr [esp + 0x34]
        //00495a4e
        fldz
        //00495a50
        fxch st(2)
        //00495a52
        fstp dword ptr [esp + 0x38]
        //00495a56
        fxch st(1)
        //00495a58
        fstp dword ptr [esp + 0x3c]
        //00495a5c
        fldz
        //00495a5e
        fstp dword ptr [esp + 0x40]
        //00495a62
        fxch st(3)
        //00495a64
        fstp qword ptr [esp + 0x60]
        //00495a68
        fxch st(1)
        //00495a6a
        fstp qword ptr [esp + 0x58]
        //00495a6e
        fstp qword ptr [esp + 0x50]
        //00495a72
        fxch st(1)
        //00495a74
        fstp qword ptr [esp + 0x48]
        //00495a78
        fstp dword ptr [esp + 0x68]
        //00495a7c
        fld dword ptr [physicalCameraConstant008faeb4]
        //00495a82
        fld dword ptr [physicalCameraConstant008faeb0]
        //00495a88
        fxch st(1)
        //00495a8a
        fxch st(2)
    camera_00495a8c:
        //00495a8c
        xor ebp, ebp
        //00495a8e
        fld st(2)
        //00495a90
        fld st(3)
        //00495a92
        fld dword ptr [esp + edx*4 + 0x170]
        //00495a99
        fld dword ptr [esp + 0x30]
        //00495a9d
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00495a9f
        //fmul st(3), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcb
        //00495aa1
        fxch st(3)
        //00495aa3
        //fsub st(4); exact native register bytes
        _emit 0xd8
        _emit 0xe4
        //00495aa5
        fxch st(3)
        //00495aa7
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00495aa9
        fsub dword ptr [esp]
        //00495aac
        fld dword ptr [esp + 0x68]
        //00495ab0
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //00495ab2
        //fmul st(3), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcb
        //00495ab4
        //fmul st(6); exact native register bytes
        _emit 0xd8
        _emit 0xce
        //00495ab6
        fstp dword ptr [esp + 0x7c]
        //00495aba
        fxch st(2)
        //00495abc
        fstp dword ptr [esp + 0x78]
        //00495ac0
        fxch st(1)
        //00495ac2
        fstp dword ptr [esp + 0x74]
        //00495ac6
        fxch st(1)
        //00495ac8
        fstp dword ptr [esp + 0x70]
        //00495acc
        fstp dword ptr [esp + 0x80]
        //00495ad3
        fstp dword ptr [esp + 0x6c]
    camera_00495ad7:
        //00495ad7
        xor edi, edi
        //00495ad9
        fld st(0)
        //00495adb
        fld st(1)
        //00495add
        fld dword ptr [esp + ebp*4 + 0x168]
        //00495ae4
        fld dword ptr [esp + 0x80]
        //00495aeb
        fld st(0)
        //00495aed
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //00495aef
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00495af1
        fsub dword ptr [esp + 8]
        //00495af5
        fxch st(1)
        //00495af7
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //00495af9
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00495afb
        fsub dword ptr [esp + 4]
        //00495aff
        fld dword ptr [esp + 0x30]
        //00495b03
        //fmul st(3); exact native register bytes
        _emit 0xd8
        _emit 0xcb
        //00495b05
        //fmul st(5), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcd
        //00495b07
        fxch st(5)
        //00495b09
        fsub dword ptr [esp + 0x10]
        //00495b0d
        fxch st(5)
        //00495b0f
        //fmul st(7); exact native register bytes
        _emit 0xd8
        _emit 0xcf
        //00495b11
        fxch st(5)
        //00495b13
        fstp dword ptr [esp + 0x88]
        //00495b1a
        fxch st(4)
        //00495b1c
        fsub dword ptr [esp + 0xc]
        //00495b20
        fld dword ptr [esp + 0x68]
        //00495b24
        //fmul st(3); exact native register bytes
        _emit 0xd8
        _emit 0xcb
        //00495b26
        //fmul st(4), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcc
        //00495b28
        fxch st(4)
        //00495b2a
        fstp dword ptr [esp + 0x84]
        //00495b31
        fxch st(3)
        //00495b33
        //fmul st(6); exact native register bytes
        _emit 0xd8
        _emit 0xce
        //00495b35
        fstp dword ptr [esp + 0x8c]
        //00495b3c
        fxch st(2)
        //00495b3e
        fstp dword ptr [esp + 0x90]
        //00495b45
        fxch st(2)
        //00495b47
        fstp dword ptr [esp + 0x94]
        //00495b4e
        fstp dword ptr [esp + 0x98]
        //00495b55
        fstp dword ptr [esp + 0x9c]
        //00495b5c
        fstp st(1)
        //00495b5e
        fstp st(0)
    camera_00495b60:
        //00495b60
        fld dword ptr [esp + edi*4 + 0x160]
        //00495b67
        inc edi
        //00495b68
        fld dword ptr [esp + 0x30]
        //00495b6c
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00495b6e
        fld dword ptr [physicalCameraConstant008faeb4]
        //00495b74
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00495b76
        fadd dword ptr [esp + 0x98]
        //00495b7d
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495b7f
        fld dword ptr [esp + 0x80]
        //00495b86
        fld st(0)
        //00495b88
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00495b8a
        fld dword ptr [physicalCameraConstant008faeb0]
        //00495b90
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //00495b92
        //fmul st(4), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcc
        //00495b94
        fxch st(1)
        //00495b96
        fst dword ptr [esp + 0xa4]
        //00495b9d
        fxch st(2)
        //00495b9f
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00495ba1
        fld dword ptr [esp + 0x88]
        //00495ba8
        faddp st(3),st(0)
        //00495baa
        fxch st(2)
        //00495bac
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495bae
        fxch st(4)
        //00495bb0
        fadd dword ptr [esp + 0x94]
        //00495bb7
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495bb9
        fxch st(1)
        //00495bbb
        //fmul st(2), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xca
        //00495bbd
        fxch st(1)
        //00495bbf
        fstp dword ptr [esp + 0xa8]
        //00495bc6
        fxch st(3)
        //00495bc8
        faddp st(2),st(0)
        //00495bca
        fld dword ptr [esp + 0x9c]
        //00495bd1
        fld st(0)
        //00495bd3
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00495bd5
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00495bd7
        fxch st(1)
        //00495bd9
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00495bdb
        fxch st(1)
        //00495bdd
        fst dword ptr [esp + 0xac]
        //00495be4
        fxch st(4)
        //00495be6
        fmulp st(1),st(0)
        //00495be8
        fld dword ptr [esp + 0x70]
        //00495bec
        faddp st(4),st(0)
        //00495bee
        fxch st(3)
        //00495bf0
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495bf2
        fld dword ptr [esp + 0x90]
        //00495bf9
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00495bfb
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495bfd
        fld dword ptr [esp + 0x74]
        //00495c01
        //fadd st(5); exact native register bytes
        _emit 0xd8
        _emit 0xc5
        //00495c03
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495c05
        fxch st(4)
        //00495c07
        fadd dword ptr [esp + 0xa8]
        //00495c0e
        faddp st(2),st(0)
        //00495c10
        faddp st(1),st(0)
        //00495c12
        faddp st(2),st(0)
        //00495c14
        fxch st(1)
        //00495c16
        fst dword ptr [esp + 0xa0]
        //00495c1d
        fcomp dword ptr [esp + 0x2c]
        //00495c21
        fnstsw ax
        //00495c23
        sahf
        //00495c24
        fld dword ptr [esp + 0xa4]
        //00495c2b
        fld dword ptr [esp + 0xac]
        //00495c32
        jae camera_00495c65
        //00495c34
        fld dword ptr [esp + 0xa0]
        //00495c3b
        fstp dword ptr [esp + 0x2c]
        //00495c3f
        fld dword ptr [esp + 0x80]
        //00495c46
        fstp dword ptr [esp + 0x40]
        //00495c4a
        fld dword ptr [esp + 0x9c]
        //00495c51
        fstp dword ptr [esp + 0x3c]
        //00495c55
        fxch st(4)
        //00495c57
        fst dword ptr [esp + 0x38]
        //00495c5b
        fld dword ptr [esp + 0x30]
        //00495c5f
        fstp dword ptr [esp + 0x34]
        //00495c63
        fxch st(4)
    camera_00495c65:
        //00495c65
        fld st(4)
        //00495c67
        fmul dword ptr [esp + 0x68]
        //00495c6b
        fld dword ptr [physicalCameraConstant008faeb4]
        //00495c71
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00495c73
        fadd dword ptr [esp + 0x98]
        //00495c7a
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495c7c
        fxch st(3)
        //00495c7e
        fsub dword ptr [esp + 0x10]
        //00495c82
        fadd dword ptr [esp + 0x84]
        //00495c89
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495c8b
        faddp st(3),st(0)
        //00495c8d
        fmul dword ptr [physicalCameraConstant008faeb0]
        //00495c93
        fadd dword ptr [esp + 0x94]
        //00495c9a
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495c9c
        faddp st(2),st(0)
        //00495c9e
        fsub dword ptr [esp + 0x6c]
        //00495ca2
        fadd dword ptr [esp + 0x78]
        //00495ca6
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495ca8
        faddp st(1),st(0)
        //00495caa
        fxch st(1)
        //00495cac
        fsub dword ptr [esp + 0xc]
        //00495cb0
        fadd dword ptr [esp + 0x8c]
        //00495cb7
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495cb9
        faddp st(1),st(0)
        //00495cbb
        fxch st(1)
        //00495cbd
        fsub dword ptr [esp]
        //00495cc0
        fadd dword ptr [esp + 0x7c]
        //00495cc4
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495cc6
        faddp st(1),st(0)
        //00495cc8
        fcom dword ptr [esp + 0x2c]
        //00495ccc
        fnstsw ax
        //00495cce
        sahf
        //00495ccf
        jae camera_00495cfb
        //00495cd1
        fst dword ptr [esp + 0x2c]
        //00495cd5
        fld dword ptr [esp + 0x80]
        //00495cdc
        fstp dword ptr [esp + 0x40]
        //00495ce0
        fld dword ptr [esp + 0x9c]
        //00495ce7
        fstp dword ptr [esp + 0x3c]
        //00495ceb
        fxch st(1)
        //00495ced
        fst dword ptr [esp + 0x38]
        //00495cf1
        fld dword ptr [esp + 0x68]
        //00495cf5
        fstp dword ptr [esp + 0x34]
        //00495cf9
        fxch st(1)
    camera_00495cfb:
        //00495cfb
        fstp st(1)
        //00495cfd
        fstp st(0)
        //00495cff
        cmp edi, 2
        //00495d02
        jl camera_00495b60
        //00495d08
        fld dword ptr [physicalCameraConstant008faeb4]
        //00495d0e
        inc ebp
        //00495d0f
        cmp ebp, 2
        //00495d12
        fld dword ptr [physicalCameraConstant008faeb0]
        //00495d18
        jl camera_00495ad7
        //00495d1e
        fld dword ptr [esp + 0x6c]
        //00495d22
        inc edx
        //00495d23
        cmp edx, 2
        //00495d26
        jl camera_00495a8c
        //00495d2c
        fstp st(0)
        //00495d2e
        fstp st(1)
        //00495d30
        fstp st(0)
        //00495d32
        fld qword ptr [esp + 0x60]
        //00495d36
        fld qword ptr [esp + 0x58]
        //00495d3a
        fld qword ptr [esp + 0x50]
        //00495d3e
        fld qword ptr [esp + 0x48]
        //00495d42
        fxch st(1)
        //00495d44
        fstp qword ptr [esp + 0x50]
        //00495d48
        fxch st(1)
        //00495d4a
        fstp qword ptr [esp + 0x58]
        //00495d4e
        fxch st(1)
        //00495d50
        fstp qword ptr [esp + 0x60]
        //00495d54
        fld dword ptr [physicalCameraConstant008faea4]
        //00495d5a
        fld dword ptr [esp + 0x1b4]
        //00495d61
        //fsub st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xe9
        //00495d63
        fxch st(1)
        //00495d65
        fst dword ptr [esp + 0xac]
        //00495d6c
        fld dword ptr [esp + 0x20]
        //00495d70
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00495d72
        fld dword ptr [esp + 0x24]
        //00495d76
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //00495d78
        fld dword ptr [esp + 0x28]
        //00495d7c
        fmulp st(3),st(0)
        //00495d7e
        fld dword ptr [esp + 0x14]
        //00495d82
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00495d84
        faddp st(2),st(0)
        //00495d86
        fld dword ptr [esp + 0x18]
        //00495d8a
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00495d8c
        faddp st(1),st(0)
        //00495d8e
        fld dword ptr [esp + 0x1c]
        //00495d92
        fmulp st(4),st(0)
        //00495d94
        fxch st(3)
        //00495d96
        faddp st(2),st(0)
        //00495d98
        fstp dword ptr [esp + 0x20]
        //00495d9c
        fxch st(1)
        //00495d9e
        fstp dword ptr [esp + 0x24]
        //00495da2
        fstp dword ptr [esp + 0x28]
        //00495da6
        fld st(0)
        //00495da8
        fmul dword ptr [esp + 0x40]
        //00495dac
        fld qword ptr [esp + 0x50]
        //00495db0
        fld st(0)
        //00495db2
        fmul dword ptr [esp + 0x3c]
        //00495db6
        faddp st(2),st(0)
        //00495db8
        fld qword ptr [esp + 0x58]
        //00495dbc
        fld st(0)
        //00495dbe
        fmul dword ptr [esp + 0x38]
        //00495dc2
        faddp st(3),st(0)
        //00495dc4
        fld qword ptr [esp + 0x60]
        //00495dc8
        fld st(0)
        //00495dca
        fmul dword ptr [esp + 0x34]
        //00495dce
        faddp st(4),st(0)
        //00495dd0
        fxch st(3)
        //00495dd2
        fcom dword ptr [physicalCameraConstant008faea0]
        //00495dd8
        fnstsw ax
        //00495dda
        sahf
        //00495ddb
        fld dword ptr [esp + 0xac]
        //00495de2
        jb camera_00495f2c
        //00495de8
        fld dword ptr [physicalCameraConstant008faebc]
        //00495dee
        fld dword ptr [esp + 0x1b4]
        //00495df5
        fcomp dword ptr [physicalCameraConstant008faea8]
        //00495dfb
        fnstsw ax
        //00495dfd
        sahf
        //00495dfe
        ja camera_00495e41
        //00495e00
        fstp st(1)
        //00495e02
        fxch st(4)
        //00495e04
        fstp qword ptr [esp + 0x60]
        //00495e08
        fmul dword ptr [physicalCameraConstant008faeb8]
        //00495e0e
        fld dword ptr [physicalCameraConstant008faea4]
        //00495e14
        //fadd st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc1
        //00495e16
        fxch st(1)
        //00495e18
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495e1a
        fmulp st(4),st(0)
        //00495e1c
        fld dword ptr [esp + 0x1b4]
        //00495e23
        fld st(0)
        //00495e25
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00495e27
        fld dword ptr [physicalCameraConstant008faec0]
        //00495e2d
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00495e2f
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00495e31
        fmulp st(1),st(0)
        //00495e33
        faddp st(2),st(0)
        //00495e35
        fxch st(4)
        //00495e37
        faddp st(1),st(0)
        //00495e39
        fmulp st(3),st(0)
        //00495e3b
        fld qword ptr [esp + 0x60]
        //00495e3f
        jmp camera_00495e7b
    camera_00495e41:
        //00495e41
        fxch st(5)
        //00495e43
        fstp qword ptr [esp + 0x60]
        //00495e47
        fld st(0)
        //00495e49
        fxch st(2)
        //00495e4b
        fmul dword ptr [physicalCameraConstant008faeb8]
        //00495e51
        fld dword ptr [physicalCameraConstant008faea4]
        //00495e57
        //fadd st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc1
        //00495e59
        fxch st(1)
        //00495e5b
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495e5d
        fmulp st(6),st(0)
        //00495e5f
        fxch st(2)
        //00495e61
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00495e63
        fld dword ptr [physicalCameraConstant008faec0]
        //00495e69
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00495e6b
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00495e6d
        fmulp st(1),st(0)
        //00495e6f
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00495e71
        faddp st(5),st(0)
        //00495e73
        fmulp st(4),st(0)
        //00495e75
        fsubrp st(3),st(0)
        //00495e77
        fld qword ptr [esp + 0x60]
    camera_00495e7b:
        //00495e7b
        fld dword ptr [esp + 0x40]
        //00495e7f
        //fsub st(5); exact native register bytes
        _emit 0xd8
        _emit 0xe5
        //00495e81
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00495e83
        faddp st(5),st(0)
        //00495e85
        fld dword ptr [esp + 0x3c]
        //00495e89
        //fsub st(3); exact native register bytes
        _emit 0xd8
        _emit 0xe3
        //00495e8b
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00495e8d
        faddp st(3),st(0)
        //00495e8f
        fld dword ptr [esp + 0x38]
        //00495e93
        //fsub st(2); exact native register bytes
        _emit 0xd8
        _emit 0xe2
        //00495e95
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00495e97
        faddp st(2),st(0)
        //00495e99
        fld st(1)
        //00495e9b
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495e9d
        fld dword ptr [esp + 0x34]
        //00495ea1
        //fsub st(2); exact native register bytes
        _emit 0xd8
        _emit 0xe2
        //00495ea3
        fmulp st(5),st(0)
        //00495ea5
        fxch st(4)
        //00495ea7
        faddp st(1),st(0)
        //00495ea9
        fld st(4)
        //00495eab
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495ead
        fld st(3)
        //00495eaf
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495eb1
        faddp st(1),st(0)
        //00495eb3
        faddp st(4),st(0)
        //00495eb5
        fld st(0)
        //00495eb7
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495eb9
        faddp st(4),st(0)
        //00495ebb
        fld dword ptr [physicalCameraConstant008faec8]
        //00495ec1
        //fadd st(4); exact native register bytes
        _emit 0xd8
        _emit 0xc4
        //00495ec3
        fmul dword ptr [physicalCameraConstant008faecc]
        //00495ec9
        fadd dword ptr [physicalCameraConstant008faec4]
        //00495ecf
        fxch st(4)
        //00495ed1
        fcom qword ptr [physicalCameraConstant008facb8]
        //00495ed7
        fnstsw ax
        //00495ed9
        sahf
        //00495eda
        ja camera_00495f1b
        //00495edc
        fld st(4)
        //00495ede
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495ee0
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00495ee2
        fadd dword ptr [physicalCameraConstant008faec8]
        //00495ee8
        fmul dword ptr [physicalCameraConstant008faecc]
        //00495eee
        fadd dword ptr [physicalCameraConstant008faec4]
        //00495ef4
        fmulp st(5),st(0)
        //00495ef6
        fcom qword ptr [physicalCameraConstant008facc0]
        //00495efc
        fnstsw ax
        //00495efe
        sahf
        //00495eff
        ja camera_00495f1b
        //00495f01
        fld st(4)
        //00495f03
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495f05
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00495f07
        fadd dword ptr [physicalCameraConstant008faec8]
        //00495f0d
        fmul dword ptr [physicalCameraConstant008faecc]
        //00495f13
        fadd dword ptr [physicalCameraConstant008faec4]
        //00495f19
        fmulp st(5),st(0)
    camera_00495f1b:
        //00495f1b
        fstp st(0)
        //00495f1d
        fxch st(3)
        //00495f1f
        //fmul st(4), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcc
        //00495f21
        //fmul st(2), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xca
        //00495f23
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //00495f25
        fmulp st(3),st(0)
        //00495f27
        jmp camera_00496099
    camera_00495f2c:
        //00495f2c
        fld dword ptr [esp + 0x40]
        //00495f30
        fchs
        //00495f32
        fxch st(2)
        //00495f34
        fchs
        //00495f36
        fxch st(2)
        //00495f38
        fstp dword ptr [esp + 0x40]
        //00495f3c
        fld dword ptr [esp + 0x3c]
        //00495f40
        fchs
        //00495f42
        fstp dword ptr [esp + 0x3c]
        //00495f46
        fld dword ptr [esp + 0x38]
        //00495f4a
        fchs
        //00495f4c
        fstp dword ptr [esp + 0x38]
        //00495f50
        fld dword ptr [esp + 0x34]
        //00495f54
        fchs
        //00495f56
        fstp dword ptr [esp + 0x34]
        //00495f5a
        fld dword ptr [physicalCameraConstant008faebc]
        //00495f60
        fld dword ptr [esp + 0x1b4]
        //00495f67
        fcomp dword ptr [physicalCameraConstant008faea8]
        //00495f6d
        fnstsw ax
        //00495f6f
        sahf
        //00495f70
        ja camera_00495fb3
        //00495f72
        fstp st(1)
        //00495f74
        fxch st(4)
        //00495f76
        fstp qword ptr [esp + 0x60]
        //00495f7a
        fmul dword ptr [physicalCameraConstant008faeb8]
        //00495f80
        fld dword ptr [physicalCameraConstant008faea4]
        //00495f86
        //fadd st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc1
        //00495f88
        fxch st(1)
        //00495f8a
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495f8c
        fmulp st(4),st(0)
        //00495f8e
        fld dword ptr [esp + 0x1b4]
        //00495f95
        fld st(0)
        //00495f97
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00495f99
        fld dword ptr [physicalCameraConstant008faec0]
        //00495f9f
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00495fa1
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00495fa3
        fmulp st(1),st(0)
        //00495fa5
        faddp st(2),st(0)
        //00495fa7
        fxch st(4)
        //00495fa9
        faddp st(1),st(0)
        //00495fab
        fmulp st(3),st(0)
        //00495fad
        fld qword ptr [esp + 0x60]
        //00495fb1
        jmp camera_00495fed
    camera_00495fb3:
        //00495fb3
        fxch st(5)
        //00495fb5
        fstp qword ptr [esp + 0x60]
        //00495fb9
        fld st(0)
        //00495fbb
        fxch st(2)
        //00495fbd
        fmul dword ptr [physicalCameraConstant008faeb8]
        //00495fc3
        fld dword ptr [physicalCameraConstant008faea4]
        //00495fc9
        //fadd st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc1
        //00495fcb
        fxch st(1)
        //00495fcd
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00495fcf
        fmulp st(6),st(0)
        //00495fd1
        fxch st(2)
        //00495fd3
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00495fd5
        fld dword ptr [physicalCameraConstant008faec0]
        //00495fdb
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00495fdd
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00495fdf
        fmulp st(1),st(0)
        //00495fe1
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00495fe3
        faddp st(5),st(0)
        //00495fe5
        fmulp st(4),st(0)
        //00495fe7
        fsubrp st(3),st(0)
        //00495fe9
        fld qword ptr [esp + 0x60]
    camera_00495fed:
        //00495fed
        fld dword ptr [esp + 0x40]
        //00495ff1
        //fsub st(5); exact native register bytes
        _emit 0xd8
        _emit 0xe5
        //00495ff3
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00495ff5
        faddp st(5),st(0)
        //00495ff7
        fld dword ptr [esp + 0x3c]
        //00495ffb
        //fsub st(3); exact native register bytes
        _emit 0xd8
        _emit 0xe3
        //00495ffd
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00495fff
        faddp st(3),st(0)
        //00496001
        fld dword ptr [esp + 0x38]
        //00496005
        //fsub st(2); exact native register bytes
        _emit 0xd8
        _emit 0xe2
        //00496007
        //fmul st(4); exact native register bytes
        _emit 0xd8
        _emit 0xcc
        //00496009
        faddp st(2),st(0)
        //0049600b
        fld st(1)
        //0049600d
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //0049600f
        fld dword ptr [esp + 0x34]
        //00496013
        //fsub st(2); exact native register bytes
        _emit 0xd8
        _emit 0xe2
        //00496015
        fmulp st(5),st(0)
        //00496017
        fxch st(4)
        //00496019
        faddp st(1),st(0)
        //0049601b
        fld st(4)
        //0049601d
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //0049601f
        fld st(3)
        //00496021
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00496023
        faddp st(1),st(0)
        //00496025
        faddp st(4),st(0)
        //00496027
        fld st(0)
        //00496029
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //0049602b
        faddp st(4),st(0)
        //0049602d
        fld dword ptr [physicalCameraConstant008faec8]
        //00496033
        //fadd st(4); exact native register bytes
        _emit 0xd8
        _emit 0xc4
        //00496035
        fmul dword ptr [physicalCameraConstant008faecc]
        //0049603b
        fadd dword ptr [physicalCameraConstant008faec4]
        //00496041
        fxch st(4)
        //00496043
        fcom qword ptr [physicalCameraConstant008facb8]
        //00496049
        fnstsw ax
        //0049604b
        sahf
        //0049604c
        ja camera_0049608d
        //0049604e
        fld st(4)
        //00496050
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00496052
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00496054
        fadd dword ptr [physicalCameraConstant008faec8]
        //0049605a
        fmul dword ptr [physicalCameraConstant008faecc]
        //00496060
        fadd dword ptr [physicalCameraConstant008faec4]
        //00496066
        fmulp st(5),st(0)
        //00496068
        fcom qword ptr [physicalCameraConstant008facc0]
        //0049606e
        fnstsw ax
        //00496070
        sahf
        //00496071
        ja camera_0049608d
        //00496073
        fld st(4)
        //00496075
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00496077
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00496079
        fadd dword ptr [physicalCameraConstant008faec8]
        //0049607f
        fmul dword ptr [physicalCameraConstant008faecc]
        //00496085
        fadd dword ptr [physicalCameraConstant008faec4]
        //0049608b
        fmulp st(5),st(0)
    camera_0049608d:
        //0049608d
        fstp st(0)
        //0049608f
        fxch st(3)
        //00496091
        //fmul st(4), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcc
        //00496093
        //fmul st(2), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xca
        //00496095
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //00496097
        fmulp st(3),st(0)
    camera_00496099:
        //00496099
        fxch st(2)
        //0049609b
        fst qword ptr [esp + 0x60]
        //0049609f
        fld st(0)
        //004960a1
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //004960a3
        fld st(4)
        //004960a5
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //004960a7
        fld st(4)
        //004960a9
        fxch st(1)
        //004960ab
        fadd dword ptr [physicalCameraConstant008faed0]
        //004960b1
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //004960b3
        fxch st(1)
        //004960b5
        //fmul st(3); exact native register bytes
        _emit 0xd8
        _emit 0xcb
        //004960b7
        fld dword ptr [physicalCameraConstant008faeb0]
        //004960bd
        //fmul st(2), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xca
        //004960bf
        fxch st(2)
        //004960c1
        fstp dword ptr [esp + 0xc8]
        //004960c8
        fld st(6)
        //004960ca
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //004960cc
        //fsub st(1); exact native register bytes
        _emit 0xd8
        _emit 0xe1
        //004960ce
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //004960d0
        mov eax, dword ptr [esp + 0xc8]
        //004960d7
        fstp dword ptr [esp + 0xd4]
        //004960de
        fld st(4)
        //004960e0
        fmulp st(4),st(0)
        //004960e2
        fld st(6)
        //004960e4
        //fmul st(6); exact native register bytes
        _emit 0xd8
        _emit 0xce
        //004960e6
        //fadd st(4); exact native register bytes
        _emit 0xd8
        _emit 0xc4
        //004960e8
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //004960ea
        fstp dword ptr [esp + 0xe0]
        //004960f1
        fld st(4)
        //004960f3
        //fmul st(7); exact native register bytes
        _emit 0xd8
        _emit 0xcf
        //004960f5
        faddp st(1),st(0)
        //004960f7
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //004960f9
        fstp dword ptr [esp + 0xcc]
        //00496100
        fld st(3)
        //00496102
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //00496104
        mov edx, dword ptr [esp + 0xcc]
        //0049610b
        fadd dword ptr [physicalCameraConstant008faed0]
        //00496111
        //fadd st(2); exact native register bytes
        _emit 0xd8
        _emit 0xc2
        //00496113
        //fmul st(1); exact native register bytes
        _emit 0xd8
        _emit 0xc9
        //00496115
        fstp dword ptr [esp + 0xd8]
        //0049611c
        fld st(3)
        //0049611e
        //fmul st(5); exact native register bytes
        _emit 0xd8
        _emit 0xcd
        //00496120
        fld qword ptr [esp + 0x60]
        //00496124
        //fmul st(7); exact native register bytes
        _emit 0xd8
        _emit 0xcf
        //00496126
        //fsub st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xe9
        //00496128
        fxch st(1)
        //0049612a
        //fmul st(2); exact native register bytes
        _emit 0xd8
        _emit 0xca
        //0049612c
        fxch st(6)
        //0049612e
        //fmul st(7), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcf
        //00496130
        fxch st(4)
        //00496132
        fsubp st(7),st(0)
        //00496134
        fxch st(5)
        //00496136
        fstp dword ptr [esp + 0xe4]
        //0049613d
        //fmul st(5), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcd
        //0049613f
        fxch st(2)
        //00496141
        //fmul st(3), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xcb
        //00496143
        fxch st(5)
        //00496145
        fstp dword ptr [esp + 0xd0]
        //0049614c
        fxch st(3)
        //0049614e
        faddp st(2),st(0)
        //00496150
        //fmul st(1), st(0); exact native register bytes
        _emit 0xdc
        _emit 0xc9
        //00496152
        fxch st(1)
        //00496154
        fstp dword ptr [esp + 0xdc]
        //0049615b
        fxch st(2)
        //0049615d
        //fmul st(0); exact native register bytes
        _emit 0xd8
        _emit 0xc8
        //0049615f
        mov edi, dword ptr [esp + 0xd0]
        //00496166
        fadd dword ptr [physicalCameraConstant008faed0]
        //0049616c
        faddp st(1),st(0)
        //0049616e
        fmulp st(1),st(0)
        //00496170
        fstp dword ptr [esp + 0xe8]
        //00496177
        fld dword ptr [esp + 0x20]
        //0049617b
        fstp dword ptr [esp + 0xec]
        //00496182
        fld dword ptr [esp + 0x24]
        //00496186
        fstp dword ptr [esp + 0xf0]
        //0049618d
        fld dword ptr [esp + 0x28]
        //00496191
        fstp dword ptr [esp + 0xf4]
        //00496198
        mov dword ptr [ecx], eax
        //0049619a
        mov dword ptr [ecx + 4], edx
        //0049619d
        mov eax, dword ptr [esp + 0xd4]
        //004961a4
        mov dword ptr [ecx + 8], edi
        //004961a7
        mov dword ptr [ecx + 0xc], eax
        //004961aa
        mov eax, dword ptr [esp + 0xd8]
        //004961b1
        mov dword ptr [ecx + 0x10], eax
        //004961b4
        mov eax, dword ptr [esp + 0xdc]
        //004961bb
        mov dword ptr [ecx + 0x14], eax
        //004961be
        mov eax, dword ptr [esp + 0xe0]
        //004961c5
        mov dword ptr [ecx + 0x18], eax
        //004961c8
        mov eax, dword ptr [esp + 0xe4]
        //004961cf
        mov dword ptr [ecx + 0x1c], eax
        //004961d2
        mov eax, dword ptr [esp + 0xe8]
        //004961d9
        mov dword ptr [ecx + 0x20], eax
        //004961dc
        mov eax, dword ptr [esp + 0xec]
        //004961e3
        mov dword ptr [ecx + 0x24], eax
        //004961e6
        mov eax, dword ptr [esp + 0xf0]
        //004961ed
        mov dword ptr [ecx + 0x28], eax
        //004961f0
        mov eax, dword ptr [esp + 0xf4]
        //004961f7
        mov dword ptr [ecx + 0x2c], eax
        //004961fa
        add esp, 0x198
        //00496200
        pop ebp
        //00496201
        pop esi
        //00496202
        pop edi
        //00496203
        ret 0x10
    }
}
