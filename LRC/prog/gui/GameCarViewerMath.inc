// Original PE instructions with Capstone x87 operands and canonical storage aliases.
__declspec(align(8)) const std::uint8_t cv_data_008fc5f0[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0};
__declspec(align(8)) const std::uint8_t cv_data_008fc5f8[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0xf0,0x3f};
__declspec(align(8)) const std::uint8_t cv_data_008fc600[8] = {0x0,0x0,0x0,0x0,0xdb,0xf,0x49,0x40};
__declspec(align(8)) const std::uint8_t cv_data_008fc604[8] = {0xdb,0xf,0x49,0x40,0x0,0x0,0x34,0x43};
__declspec(align(8)) const std::uint8_t cv_data_008fc608[8] = {0x0,0x0,0x34,0x43,0x0,0x0,0x80,0x3f};
__declspec(align(8)) const std::uint8_t cv_data_008fc60c[8] = {0x0,0x0,0x80,0x3f,0x0,0x0,0x34,0x42};
__declspec(align(8)) const std::uint8_t cv_data_008fc634[8] = {0x0,0x0,0x0,0x0,0xdb,0xf,0xc9,0x40};
__declspec(align(8)) const std::uint8_t cv_data_008fc638[8] = {0xdb,0xf,0xc9,0x40,0xdb,0xf,0xc9,0xc0};
__declspec(align(8)) const std::uint8_t cv_data_008fc63c[8] = {0xdb,0xf,0xc9,0xc0,0x0,0x0,0x0,0x0};
__declspec(align(8)) const std::uint8_t cv_data_008fc640[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0x80,0x3f};
__declspec(align(8)) const std::uint8_t cv_data_008fc644[8] = {0x0,0x0,0x80,0x3f,0x0,0x0,0x0,0x3f};
__declspec(align(8)) const std::uint8_t cv_data_008fc648[8] = {0x0,0x0,0x0,0x3f,0xdb,0xf,0x49,0x40};
__declspec(align(8)) const std::uint8_t cv_data_008fc64c[8] = {0xdb,0xf,0x49,0x40,0xdb,0xf,0xc9,0xc0};
__declspec(align(8)) const std::uint8_t cv_data_008fc650[8] = {0xdb,0xf,0xc9,0xc0,0xdb,0xf,0x49,0xc0};
__declspec(align(8)) const std::uint8_t cv_data_008fc654[8] = {0xdb,0xf,0x49,0xc0,0xdb,0xf,0xc9,0x40};
__declspec(align(8)) const std::uint8_t cv_data_008fc658[8] = {0xdb,0xf,0xc9,0x40,0x0,0x0,0x0,0x0};
__declspec(align(8)) const std::uint8_t cv_data_008fc65c[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0};
__declspec(align(8)) const std::uint8_t cv_data_008fc660[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0xa0,0x40};
__declspec(align(8)) const std::uint8_t cv_data_008fc668[8] = {0x0,0x0,0x0,0x40,0xdb,0xf,0x49,0x40};
__declspec(align(8)) const std::uint8_t cv_data_008fc66c[8] = {0xdb,0xf,0x49,0x40,0xdb,0xf,0xc9,0xc0};
__declspec(align(8)) const std::uint8_t cv_data_008fc670[8] = {0xdb,0xf,0xc9,0xc0,0xdb,0xf,0x49,0xc0};
__declspec(align(8)) const std::uint8_t cv_data_008fc674[8] = {0xdb,0xf,0x49,0xc0,0xdb,0xf,0xc9,0x40};
__declspec(align(8)) const std::uint8_t cv_data_008fc678[8] = {0xdb,0xf,0xc9,0x40,0x0,0x0,0xa0,0xc0};
const char cv_text_009be2d4[] = "vel";
const char cv_text_009cdc48[] = "pos";
const char cv_text_009cdc4c[] = "ang";
const char cv_text_009d73d4[] = "scl";
const char cv_text_009d73d8[] = "origin";
const char cv_text_009d73e0[] = "tetaLim";
const char cv_text_009d73e8[] = "fovLim";

__declspec(naked) void __fastcall initializeViewerKernel(NativeCarViewerOrbit*, foundation::IniReader*) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 01bch
        push ebx
        push esi
        push edi
        mov ebx, ecx
        mov edi, edx
        cv_00534eec_00534f90:
        xor edx, edx
        cv_00534eec_00534f92:
        lea esi, [ebp - 0d4h]
        cv_00534eec_00534f98:
        mov ecx, edi
        cv_00534eec_00534f9a:
        mov dword ptr [ebx + 074h], edx
        cv_00534eec_00534f9d:
        mov dword ptr [ebx + 078h], edx
        cv_00534eec_00534fa0:
        mov dword ptr [ebx + 084h], edx
        cv_00534eec_00534fa6:
        mov dword ptr [ebx + 088h], edx
        cv_00534eec_00534fac:
        mov dword ptr [ebx + 08ch], edx
        cv_00534eec_00534fb2:
        mov dword ptr [ebx + 090h], edx
        cv_00534eec_00534fb8:
        mov dword ptr [ebx + 094h], edx
        cv_00534eec_00534fbe:
        mov dword ptr [ebx + 098h], edx
        cv_00534eec_00534fc4:
        mov dword ptr [ebx + 0c0h], edx
        cv_00534eec_00534fca:
        mov dword ptr [ebx + 0c4h], edx
        cv_00534eec_00534fd0:
        mov dword ptr [ebx + 0c8h], edx
        cv_00534eec_00534fd6:
        mov dword ptr [ebx + 0cch], edx
        cv_00534eec_00534fdc:
        mov dword ptr [ebx + 0d0h], edx
        cv_00534eec_00534fe2:
        mov dword ptr [ebx + 0d4h], edx
        cv_00534eec_00534fe8:
        mov dword ptr [ebx + 0e0h], edx
        cv_00534eec_00534fee:
        mov dword ptr [ebx + 0e4h], edx
        cv_00534eec_00534ff4:
        mov dword ptr [ebx + 0e8h], edx
        cv_00534eec_00534ffa:
        mov dword ptr [ebx + 0ech], edx
        cv_00534eec_00535000:
        mov dword ptr [ebp - 0d4h], edx
        cv_00534eec_00535006:
        mov dword ptr [ebp - 0d0h], edx
        cv_00534eec_0053500c:
        mov dword ptr [ebp - 0cch], edx
        cv_00534eec_00535012:
        lea edx, [ebp - 0e0h]
        cv_00534eec_00535018:
        push esi
        cv_00534eec_00535019:
        push offset cv_text_009cdc4c
        cv_00534eec_0053501e:
        push edx
        cv_00534eec_0053501f:
        call viewerIniPoint3
        cv_00534eec_00535024:
        fld dword ptr [ebp - 0e0h]
        cv_00534eec_0053502a:
        fchs
        cv_00534eec_0053502c:
        lea esi, [ebx + 0ch]
        cv_00534eec_0053502f:
        fld dword ptr [ebp - 0dch]
        cv_00534eec_00535035:
        fchs
        cv_00534eec_00535037:
        xor edx, edx
        cv_00534eec_00535039:
        fld dword ptr [ebp - 0d8h]
        cv_00534eec_0053503f:
        fchs
        cv_00534eec_00535041:
        fld dword ptr cv_data_008fc604
        cv_00534eec_00535047:
        fmul st(3), st(0)
        cv_00534eec_00535049:
        fmul st(2), st(0)
        cv_00534eec_0053504b:
        fmulp st(1), st(0)
        cv_00534eec_0053504d:
        fld dword ptr cv_data_008fc608
        cv_00534eec_00535053:
        fdiv st(3), st(0)
        cv_00534eec_00535055:
        fdiv st(2), st(0)
        cv_00534eec_00535057:
        fdivp st(1), st(0)
        cv_00534eec_00535059:
        fstp dword ptr [ebp - 020h]
        cv_00534eec_0053505c:
        mov dword ptr [esi], edx
        cv_00534eec_0053505e:
        mov dword ptr [esi + 4], edx
        cv_00534eec_00535061:
        mov dword ptr [esi + 8], edx
        cv_00534eec_00535064:
        mov dword ptr [esi + 0ch], edx
        cv_00534eec_00535067:
        mov dword ptr [esi + 010h], edx
        cv_00534eec_0053506a:
        mov dword ptr [esi + 014h], edx
        cv_00534eec_0053506d:
        mov dword ptr [esi + 018h], edx
        cv_00534eec_00535070:
        mov dword ptr [esi + 01ch], edx
        cv_00534eec_00535073:
        mov dword ptr [esi + 020h], edx
        cv_00534eec_00535076:
        mov dword ptr [esi + 024h], edx
        cv_00534eec_00535079:
        mov dword ptr [esi + 028h], edx
        cv_00534eec_0053507c:
        mov dword ptr [esi + 02ch], edx
        cv_00534eec_0053507f:
        mov edx, 03f800000h
        cv_00534eec_00535084:
        mov dword ptr [esi + 020h], edx
        cv_00534eec_00535087:
        mov dword ptr [esi], edx
        cv_00534eec_00535089:
        fxch st(1)
        cv_00534eec_0053508b:
        fcom dword ptr cv_data_008fc600
        cv_00534eec_00535091:
        fnstsw ax
        cv_00534eec_00535093:
        sahf
        cv_00534eec_00535094:
        je cv_00534eec_0053587c
        cv_00534eec_0053509a:
        fsincos
        cv_00534eec_0053509c:
        lea edx, [esi + 01ch]
        cv_00534eec_0053509f:
        lea ecx, [esi + 014h]
        cv_00534eec_005350a2:
        fst dword ptr [esi + 020h]
        cv_00534eec_005350a5:
        fstp dword ptr [esi + 010h]
        cv_00534eec_005350a8:
        fst dword ptr [edx]
        cv_00534eec_005350aa:
        fchs
        cv_00534eec_005350ac:
        fstp dword ptr [ecx]
        cv_00534eec_005350ae:
        xor eax, eax
        cv_00534eec_005350b0:
        mov dword ptr [ebp - 078h], eax
        cv_00534eec_005350b3:
        mov dword ptr [ebp - 074h], eax
        cv_00534eec_005350b6:
        mov dword ptr [ebp - 070h], eax
        cv_00534eec_005350b9:
        mov dword ptr [ebp - 06ch], eax
        cv_00534eec_005350bc:
        mov dword ptr [ebp - 068h], eax
        cv_00534eec_005350bf:
        mov dword ptr [ebp - 064h], eax
        cv_00534eec_005350c2:
        mov dword ptr [ebp - 060h], eax
        cv_00534eec_005350c5:
        mov dword ptr [ebp - 05ch], eax
        cv_00534eec_005350c8:
        mov dword ptr [ebp - 058h], eax
        cv_00534eec_005350cb:
        mov dword ptr [ebp - 054h], eax
        cv_00534eec_005350ce:
        mov dword ptr [ebp - 050h], eax
        cv_00534eec_005350d1:
        mov dword ptr [ebp - 04ch], eax
        cv_00534eec_005350d4:
        mov eax, 03f800000h
        cv_00534eec_005350d9:
        fld dword ptr cv_data_008fc60c
        cv_00534eec_005350df:
        mov dword ptr [ebp - 068h], eax
        cv_00534eec_005350e2:
        fld dword ptr cv_data_008fc60c
        cv_00534eec_005350e8:
        fxch st(2)
        cv_00534eec_005350ea:
        fcom dword ptr cv_data_008fc600
        cv_00534eec_005350f0:
        fnstsw ax
        cv_00534eec_005350f2:
        sahf
        cv_00534eec_005350f3:
        je cv_00534eec_0053585f
        cv_00534eec_005350f9:
        fstp st(2)
        cv_00534eec_005350fb:
        fstp st(0)
        cv_00534eec_005350fd:
        fsincos
        cv_00534eec_005350ff:
        fld st(0)
        cv_00534eec_00535101:
        fld st(2)
        cv_00534eec_00535103:
        fxch st(2)
        cv_00534eec_00535105:
        fst dword ptr [ebp - 078h]
        cv_00534eec_00535108:
        fxch st(2)
        cv_00534eec_0053510a:
        fchs
        cv_00534eec_0053510c:
        fxch st(2)
        cv_00534eec_0053510e:
        fst dword ptr [ebp - 058h]
        cv_00534eec_00535111:
        fxch st(3)
        cv_00534eec_00535113:
        fst dword ptr [ebp - 070h]
        cv_00534eec_00535116:
        fxch st(2)
        cv_00534eec_00535118:
        fst dword ptr [ebp - 01ch]
        cv_00534eec_0053511b:
        fstp dword ptr [ebp - 060h]
        cv_00534eec_0053511e:
        fxch st(2)
        cv_00534eec_00535120:
        fst dword ptr [ebp - 018h]
        cv_00534eec_00535123:
        fld st(0)
        cv_00534eec_00535125:
        fxch st(2)
        cv_00534eec_00535127:
        fst dword ptr [ebp - 014h]
        cv_00534eec_0053512a:
        fld dword ptr [esi]
        cv_00534eec_0053512c:
        fmul st(3), st(0)
        cv_00534eec_0053512e:
        fld dword ptr [esi + 0ch]
        cv_00534eec_00535131:
        fld st(0)
        cv_00534eec_00535133:
        fld st(1)
        cv_00534eec_00535135:
        fxch st(1)
        cv_00534eec_00535137:
        fmul dword ptr [ebp - 074h]
        cv_00534eec_0053513a:
        faddp st(6), st(0)
        cv_00534eec_0053513c:
        fld dword ptr [esi + 018h]
        cv_00534eec_0053513f:
        fmul st(4), st(0)
        cv_00534eec_00535141:
        fxch st(4)
        cv_00534eec_00535143:
        faddp st(6), st(0)
        cv_00534eec_00535145:
        fxch st(5)
        cv_00534eec_00535147:
        fstp dword ptr [ebp - 0170h]
        cv_00534eec_0053514d:
        fld st(1)
        cv_00534eec_0053514f:
        mov eax, dword ptr [ebp - 0170h]
        cv_00534eec_00535155:
        fmul dword ptr [ebp - 06ch]
        cv_00534eec_00535158:
        fld dword ptr cv_data_008fc60c
        cv_00534eec_0053515e:
        fmul st(0), st(2)
        cv_00534eec_00535160:
        faddp st(1), st(0)
        cv_00534eec_00535162:
        fld st(3)
        cv_00534eec_00535164:
        fmul dword ptr [ebp - 064h]
        cv_00534eec_00535167:
        faddp st(1), st(0)
        cv_00534eec_00535169:
        fstp dword ptr [ebp - 0164h]
        cv_00534eec_0053516f:
        fld dword ptr [ebp - 01ch]
        cv_00534eec_00535172:
        fmul st(0), st(2)
        cv_00534eec_00535174:
        fld dword ptr [ebp - 05ch]
        cv_00534eec_00535177:
        fmul st(6), st(0)
        cv_00534eec_00535179:
        fxch st(6)
        cv_00534eec_0053517b:
        faddp st(1), st(0)
        cv_00534eec_0053517d:
        fld st(6)
        cv_00534eec_0053517f:
        fmul st(0), st(4)
        cv_00534eec_00535181:
        faddp st(1), st(0)
        cv_00534eec_00535183:
        fstp dword ptr [ebp - 0158h]
        cv_00534eec_00535189:
        fxch st(1)
        cv_00534eec_0053518b:
        fmul dword ptr [ebp - 054h]
        cv_00534eec_0053518e:
        fadd dword ptr [esi + 024h]
        cv_00534eec_00535191:
        fxch st(1)
        cv_00534eec_00535193:
        fmul dword ptr [ebp - 050h]
        cv_00534eec_00535196:
        faddp st(1), st(0)
        cv_00534eec_00535198:
        fxch st(1)
        cv_00534eec_0053519a:
        fmul dword ptr [ebp - 04ch]
        cv_00534eec_0053519d:
        faddp st(1), st(0)
        cv_00534eec_0053519f:
        fstp dword ptr [ebp - 014ch]
        cv_00534eec_005351a5:
        fld dword ptr [esi + 4]
        cv_00534eec_005351a8:
        fmul st(1), st(0)
        cv_00534eec_005351aa:
        fld dword ptr [esi + 010h]
        cv_00534eec_005351ad:
        fld st(0)
        cv_00534eec_005351af:
        fmul dword ptr [ebp - 074h]
        cv_00534eec_005351b2:
        faddp st(3), st(0)
        cv_00534eec_005351b4:
        fld dword ptr [ebp - 014h]
        cv_00534eec_005351b7:
        fld dword ptr [edx]
        cv_00534eec_005351b9:
        fmul st(1), st(0)
        cv_00534eec_005351bb:
        fxch st(1)
        cv_00534eec_005351bd:
        faddp st(4), st(0)
        cv_00534eec_005351bf:
        fld st(2)
        cv_00534eec_005351c1:
        fxch st(4)
        cv_00534eec_005351c3:
        fstp dword ptr [ebp - 016ch]
        cv_00534eec_005351c9:
        fld st(0)
        cv_00534eec_005351cb:
        fxch st(4)
        cv_00534eec_005351cd:
        fmul dword ptr [ebp - 06ch]
        cv_00534eec_005351d0:
        fld dword ptr cv_data_008fc60c
        cv_00534eec_005351d6:
        fmul st(0), st(3)
        cv_00534eec_005351d8:
        faddp st(1), st(0)
        cv_00534eec_005351da:
        fld dword ptr [ebp - 064h]
        cv_00534eec_005351dd:
        fmul st(5), st(0)
        cv_00534eec_005351df:
        fxch st(5)
        cv_00534eec_005351e1:
        faddp st(1), st(0)
        cv_00534eec_005351e3:
        fstp dword ptr [ebp - 0160h]
        cv_00534eec_005351e9:
        fld st(1)
        cv_00534eec_005351eb:
        fmul st(0), st(5)
        cv_00534eec_005351ed:
        fld dword ptr [ebp - 01ch]
        cv_00534eec_005351f0:
        fmul st(0), st(4)
        cv_00534eec_005351f2:
        faddp st(1), st(0)
        cv_00534eec_005351f4:
        fld st(6)
        cv_00534eec_005351f6:
        fmul st(0), st(2)
        cv_00534eec_005351f8:
        faddp st(1), st(0)
        cv_00534eec_005351fa:
        fstp dword ptr [ebp - 0154h]
        cv_00534eec_00535200:
        fxch st(2)
        cv_00534eec_00535202:
        fmul dword ptr [ebp - 054h]
        cv_00534eec_00535205:
        fadd dword ptr [esi + 028h]
        cv_00534eec_00535208:
        fxch st(1)
        cv_00534eec_0053520a:
        fmul dword ptr [ebp - 050h]
        cv_00534eec_0053520d:
        faddp st(1), st(0)
        cv_00534eec_0053520f:
        fxch st(1)
        cv_00534eec_00535211:
        fmul dword ptr [ebp - 04ch]
        cv_00534eec_00535214:
        faddp st(1), st(0)
        cv_00534eec_00535216:
        fstp dword ptr [ebp - 0148h]
        cv_00534eec_0053521c:
        fld dword ptr [esi + 8]
        cv_00534eec_0053521f:
        fld dword ptr [ebp - 018h]
        cv_00534eec_00535222:
        fmul st(0), st(1)
        cv_00534eec_00535224:
        fld dword ptr [ecx]
        cv_00534eec_00535226:
        fld dword ptr [ebp - 074h]
        cv_00534eec_00535229:
        fmul st(0), st(1)
        cv_00534eec_0053522b:
        faddp st(2), st(0)
        cv_00534eec_0053522d:
        fld dword ptr [esi + 020h]
        cv_00534eec_00535230:
        fmul st(4), st(0)
        cv_00534eec_00535232:
        fxch st(1)
        cv_00534eec_00535234:
        fmul st(5), st(0)
        cv_00534eec_00535236:
        fld dword ptr [ebp - 014h]
        cv_00534eec_00535239:
        fmul st(0), st(2)
        cv_00534eec_0053523b:
        faddp st(3), st(0)
        cv_00534eec_0053523d:
        fxch st(2)
        cv_00534eec_0053523f:
        fstp dword ptr [ebp - 0168h]
        cv_00534eec_00535245:
        fmul st(5), st(0)
        cv_00534eec_00535247:
        fld dword ptr [ebp - 06ch]
        cv_00534eec_0053524a:
        fmul st(0), st(3)
        cv_00534eec_0053524c:
        fld dword ptr cv_data_008fc60c
        cv_00534eec_00535252:
        fmul st(0), st(3)
        cv_00534eec_00535254:
        faddp st(1), st(0)
        cv_00534eec_00535256:
        faddp st(4), st(0)
        cv_00534eec_00535258:
        fxch st(3)
        cv_00534eec_0053525a:
        fstp dword ptr [ebp - 015ch]
        cv_00534eec_00535260:
        fld dword ptr [ebp - 01ch]
        cv_00534eec_00535263:
        fmul st(0), st(2)
        cv_00534eec_00535265:
        faddp st(4), st(0)
        cv_00534eec_00535267:
        fxch st(4)
        cv_00534eec_00535269:
        faddp st(3), st(0)
        cv_00534eec_0053526b:
        fxch st(2)
        cv_00534eec_0053526d:
        fstp dword ptr [ebp - 0150h]
        cv_00534eec_00535273:
        fxch st(1)
        cv_00534eec_00535275:
        fmul dword ptr [ebp - 054h]
        cv_00534eec_00535278:
        fadd dword ptr [esi + 02ch]
        cv_00534eec_0053527b:
        fxch st(2)
        cv_00534eec_0053527d:
        fmul dword ptr [ebp - 050h]
        cv_00534eec_00535280:
        faddp st(2), st(0)
        cv_00534eec_00535282:
        fmul dword ptr [ebp - 04ch]
        cv_00534eec_00535285:
        faddp st(1), st(0)
        cv_00534eec_00535287:
        fstp dword ptr [ebp - 0144h]
        cv_00534eec_0053528d:
        mov dword ptr [ebx + 0ch], eax
        cv_00534eec_00535290:
        mov eax, dword ptr [ebp - 016ch]
        cv_00534eec_00535296:
        mov dword ptr [ebx + 010h], eax
        cv_00534eec_00535299:
        mov eax, dword ptr [ebp - 0168h]
        cv_00534eec_0053529f:
        mov dword ptr [ebx + 014h], eax
        cv_00534eec_005352a2:
        mov eax, dword ptr [ebp - 0164h]
        cv_00534eec_005352a8:
        mov dword ptr [ebx + 018h], eax
        cv_00534eec_005352ab:
        mov eax, dword ptr [ebp - 0160h]
        cv_00534eec_005352b1:
        mov dword ptr [ebx + 01ch], eax
        cv_00534eec_005352b4:
        mov eax, dword ptr [ebp - 015ch]
        cv_00534eec_005352ba:
        mov dword ptr [ebx + 020h], eax
        cv_00534eec_005352bd:
        mov eax, dword ptr [ebp - 0158h]
        cv_00534eec_005352c3:
        mov dword ptr [ebx + 024h], eax
        cv_00534eec_005352c6:
        mov eax, dword ptr [ebp - 0154h]
        cv_00534eec_005352cc:
        mov dword ptr [ebx + 028h], eax
        cv_00534eec_005352cf:
        mov eax, dword ptr [ebp - 0150h]
        cv_00534eec_005352d5:
        mov dword ptr [ebx + 02ch], eax
        cv_00534eec_005352d8:
        mov eax, dword ptr [ebp - 014ch]
        cv_00534eec_005352de:
        mov dword ptr [ebx + 030h], eax
        cv_00534eec_005352e1:
        mov eax, dword ptr [ebp - 0148h]
        cv_00534eec_005352e7:
        mov dword ptr [ebx + 034h], eax
        cv_00534eec_005352ea:
        mov eax, dword ptr [ebp - 0144h]
        cv_00534eec_005352f0:
        mov dword ptr [ebx + 038h], eax
        cv_00534eec_005352f3:
        xor eax, eax
        cv_00534eec_005352f5:
        mov dword ptr [ebp - 0a8h], eax
        cv_00534eec_005352fb:
        mov dword ptr [ebp - 0a4h], eax
        cv_00534eec_00535301:
        mov dword ptr [ebp - 0a0h], eax
        cv_00534eec_00535307:
        mov dword ptr [ebp - 09ch], eax
        cv_00534eec_0053530d:
        mov dword ptr [ebp - 098h], eax
        cv_00534eec_00535313:
        mov dword ptr [ebp - 094h], eax
        cv_00534eec_00535319:
        mov dword ptr [ebp - 090h], eax
        cv_00534eec_0053531f:
        mov dword ptr [ebp - 08ch], eax
        cv_00534eec_00535325:
        mov dword ptr [ebp - 088h], eax
        cv_00534eec_0053532b:
        mov dword ptr [ebp - 084h], eax
        cv_00534eec_00535331:
        mov dword ptr [ebp - 080h], eax
        cv_00534eec_00535334:
        mov dword ptr [ebp - 07ch], eax
        cv_00534eec_00535337:
        mov eax, 03f800000h
        cv_00534eec_0053533c:
        mov dword ptr [ebp - 088h], eax
        cv_00534eec_00535342:
        fld dword ptr cv_data_008fc60c
        cv_00534eec_00535348:
        fld dword ptr cv_data_008fc60c
        cv_00534eec_0053534e:
        fld dword ptr [ebp - 020h]
        cv_00534eec_00535351:
        fcomp dword ptr cv_data_008fc600
        cv_00534eec_00535357:
        fnstsw ax
        cv_00534eec_00535359:
        sahf
        cv_00534eec_0053535a:
        je cv_00534eec_00535834
        cv_00534eec_00535360:
        fstp st(1)
        cv_00534eec_00535362:
        fstp st(0)
        cv_00534eec_00535364:
        fld dword ptr [ebp - 020h]
        cv_00534eec_00535367:
        fsincos
        cv_00534eec_00535369:
        fxch st(1)
        cv_00534eec_0053536b:
        fst dword ptr [ebp - 020h]
        cv_00534eec_0053536e:
        fld st(1)
        cv_00534eec_00535370:
        fxch st(2)
        cv_00534eec_00535372:
        fst dword ptr [ebp - 098h]
        cv_00534eec_00535378:
        fst dword ptr [ebp - 0a8h]
        cv_00534eec_0053537e:
        fxch st(1)
        cv_00534eec_00535380:
        fst dword ptr [ebp - 09ch]
        cv_00534eec_00535386:
        fchs
        cv_00534eec_00535388:
        fst dword ptr [ebp - 0a4h]
        cv_00534eec_0053538e:
        fxch st(2)
        cv_00534eec_00535390:
        fst dword ptr [ebp - 014h]
        cv_00534eec_00535393:
        fld st(0)
        cv_00534eec_00535395:
        fxch st(2)
        cv_00534eec_00535397:
        fst dword ptr [ebp - 018h]
        cv_00534eec_0053539a:
        lea eax, [ebp - 0140h]
        cv_00534eec_005353a0:
        fxch st(3)
        cv_00534eec_005353a2:
        fst dword ptr [ebp - 01ch]
        cv_00534eec_005353a5:
        fld dword ptr [esi]
        cv_00534eec_005353a7:
        fmul st(3), st(0)
        cv_00534eec_005353a9:
        fld dword ptr [esi + 0ch]
        cv_00534eec_005353ac:
        fmul st(2), st(0)
        cv_00534eec_005353ae:
        fxch st(2)
        cv_00534eec_005353b0:
        faddp st(4), st(0)
        cv_00534eec_005353b2:
        fld dword ptr [esi + 018h]
        cv_00534eec_005353b5:
        fld st(0)
        cv_00534eec_005353b7:
        fxch st(3)
        cv_00534eec_005353b9:
        fmul st(6), st(0)
        cv_00534eec_005353bb:
        fld dword ptr [ebp - 0a0h]
        cv_00534eec_005353c1:
        fmul st(4), st(0)
        cv_00534eec_005353c3:
        fxch st(4)
        cv_00534eec_005353c5:
        faddp st(6), st(0)
        cv_00534eec_005353c7:
        fxch st(5)
        cv_00534eec_005353c9:
        fstp dword ptr [ebp - 01a0h]
        cv_00534eec_005353cf:
        fld st(4)
        cv_00534eec_005353d1:
        fld dword ptr [ebp - 020h]
        cv_00534eec_005353d4:
        fmul st(0), st(3)
        cv_00534eec_005353d6:
        faddp st(7), st(0)
        cv_00534eec_005353d8:
        fld st(1)
        cv_00534eec_005353da:
        fmul dword ptr [ebp - 094h]
        cv_00534eec_005353e0:
        faddp st(7), st(0)
        cv_00534eec_005353e2:
        fxch st(6)
        cv_00534eec_005353e4:
        fstp dword ptr [ebp - 0194h]
        cv_00534eec_005353ea:
        fld st(1)
        cv_00534eec_005353ec:
        fmul dword ptr [ebp - 090h]
        cv_00534eec_005353f2:
        fld dword ptr [ebp - 08ch]
        cv_00534eec_005353f8:
        fmul st(7), st(0)
        cv_00534eec_005353fa:
        fxch st(7)
        cv_00534eec_005353fc:
        faddp st(1), st(0)
        cv_00534eec_005353fe:
        fld dword ptr cv_data_008fc60c
        cv_00534eec_00535404:
        fmul st(0), st(2)
        cv_00534eec_00535406:
        faddp st(1), st(0)
        cv_00534eec_00535408:
        fstp dword ptr [ebp - 0188h]
        cv_00534eec_0053540e:
        fld dword ptr [ebp - 084h]
        cv_00534eec_00535414:
        fmul st(2), st(0)
        cv_00534eec_00535416:
        fxch st(2)
        cv_00534eec_00535418:
        fadd dword ptr [esi + 024h]
        cv_00534eec_0053541b:
        fxch st(5)
        cv_00534eec_0053541d:
        fmul dword ptr [ebp - 080h]
        cv_00534eec_00535420:
        faddp st(5), st(0)
        cv_00534eec_00535422:
        fmul dword ptr [ebp - 07ch]
        cv_00534eec_00535425:
        faddp st(4), st(0)
        cv_00534eec_00535427:
        fxch st(3)
        cv_00534eec_00535429:
        fstp dword ptr [ebp - 017ch]
        cv_00534eec_0053542f:
        fld dword ptr [edx]
        cv_00534eec_00535431:
        fld dword ptr [esi + 4]
        cv_00534eec_00535434:
        fmul st(3), st(0)
        cv_00534eec_00535436:
        mov edx, dword ptr [ebp - 01a0h]
        cv_00534eec_0053543c:
        fld dword ptr [ebp - 01ch]
        cv_00534eec_0053543f:
        fld dword ptr [esi + 010h]
        cv_00534eec_00535442:
        fmul st(1), st(0)
        cv_00534eec_00535444:
        fxch st(1)
        cv_00534eec_00535446:
        faddp st(5), st(0)
        cv_00534eec_00535448:
        fld st(2)
        cv_00534eec_0053544a:
        fmulp st(4), st(0)
        cv_00534eec_0053544c:
        fxch st(3)
        cv_00534eec_0053544e:
        faddp st(4), st(0)
        cv_00534eec_00535450:
        fxch st(3)
        cv_00534eec_00535452:
        fstp dword ptr [ebp - 019ch]
        cv_00534eec_00535458:
        fld dword ptr [ebp - 020h]
        cv_00534eec_0053545b:
        fmul st(0), st(3)
        cv_00534eec_0053545d:
        fld dword ptr [ebp - 018h]
        cv_00534eec_00535460:
        fmul st(0), st(3)
        cv_00534eec_00535462:
        faddp st(1), st(0)
        cv_00534eec_00535464:
        fld st(1)
        cv_00534eec_00535466:
        fld dword ptr [ebp - 094h]
        cv_00534eec_0053546c:
        fmul st(1), st(0)
        cv_00534eec_0053546e:
        fxch st(1)
        cv_00534eec_00535470:
        faddp st(2), st(0)
        cv_00534eec_00535472:
        fxch st(1)
        cv_00534eec_00535474:
        fstp dword ptr [ebp - 0190h]
        cv_00534eec_0053547a:
        fld st(3)
        cv_00534eec_0053547c:
        fld st(3)
        cv_00534eec_0053547e:
        fxch st(1)
        cv_00534eec_00535480:
        fmul dword ptr [ebp - 090h]
        cv_00534eec_00535486:
        fxch st(1)
        cv_00534eec_00535488:
        fmul st(0), st(7)
        cv_00534eec_0053548a:
        faddp st(1), st(0)
        cv_00534eec_0053548c:
        fld dword ptr cv_data_008fc60c
        cv_00534eec_00535492:
        fmul st(0), st(3)
        cv_00534eec_00535494:
        faddp st(1), st(0)
        cv_00534eec_00535496:
        fstp dword ptr [ebp - 0184h]
        cv_00534eec_0053549c:
        fxch st(3)
        cv_00534eec_0053549e:
        fmul st(0), st(4)
        cv_00534eec_005354a0:
        fadd dword ptr [esi + 028h]
        cv_00534eec_005354a3:
        fxch st(2)
        cv_00534eec_005354a5:
        fmul dword ptr [ebp - 080h]
        cv_00534eec_005354a8:
        faddp st(2), st(0)
        cv_00534eec_005354aa:
        fmul dword ptr [ebp - 07ch]
        cv_00534eec_005354ad:
        faddp st(1), st(0)
        cv_00534eec_005354af:
        fstp dword ptr [ebp - 0178h]
        cv_00534eec_005354b5:
        fld dword ptr [ecx]
        cv_00534eec_005354b7:
        fmul st(3), st(0)
        cv_00534eec_005354b9:
        mov ecx, edi
        cv_00534eec_005354bb:
        fld dword ptr [esi + 8]
        cv_00534eec_005354be:
        fld dword ptr [ebp - 014h]
        cv_00534eec_005354c1:
        fmul st(0), st(1)
        cv_00534eec_005354c3:
        fld dword ptr [ebp - 01ch]
        cv_00534eec_005354c6:
        fmul st(0), st(3)
        cv_00534eec_005354c8:
        faddp st(1), st(0)
        cv_00534eec_005354ca:
        fld dword ptr [esi + 020h]
        cv_00534eec_005354cd:
        fmul st(4), st(0)
        cv_00534eec_005354cf:
        fld dword ptr [ebp - 0a0h]
        cv_00534eec_005354d5:
        fmul st(0), st(1)
        cv_00534eec_005354d7:
        faddp st(2), st(0)
        cv_00534eec_005354d9:
        fxch st(1)
        cv_00534eec_005354db:
        fstp dword ptr [ebp - 0198h]
        cv_00534eec_005354e1:
        fld dword ptr [ebp - 020h]
        cv_00534eec_005354e4:
        fmul st(0), st(2)
        cv_00534eec_005354e6:
        fld dword ptr [ebp - 018h]
        cv_00534eec_005354e9:
        fmul st(0), st(4)
        cv_00534eec_005354eb:
        faddp st(1), st(0)
        cv_00534eec_005354ed:
        faddp st(4), st(0)
        cv_00534eec_005354ef:
        fxch st(3)
        cv_00534eec_005354f1:
        fstp dword ptr [ebp - 018ch]
        cv_00534eec_005354f7:
        fld dword ptr [ebp - 090h]
        cv_00534eec_005354fd:
        fmul st(0), st(1)
        cv_00534eec_005354ff:
        faddp st(5), st(0)
        cv_00534eec_00535501:
        fmulp st(3), st(0)
        cv_00534eec_00535503:
        fld dword ptr cv_data_008fc60c
        cv_00534eec_00535509:
        fmul st(0), st(2)
        cv_00534eec_0053550b:
        faddp st(4), st(0)
        cv_00534eec_0053550d:
        fxch st(3)
        cv_00534eec_0053550f:
        fstp dword ptr [ebp - 0180h]
        cv_00534eec_00535515:
        fxch st(1)
        cv_00534eec_00535517:
        fadd dword ptr [esi + 02ch]
        cv_00534eec_0053551a:
        fxch st(2)
        cv_00534eec_0053551c:
        fmul dword ptr [ebp - 080h]
        cv_00534eec_0053551f:
        faddp st(2), st(0)
        cv_00534eec_00535521:
        fmul dword ptr [ebp - 07ch]
        cv_00534eec_00535524:
        faddp st(1), st(0)
        cv_00534eec_00535526:
        fstp dword ptr [ebp - 0174h]
        cv_00534eec_0053552c:
        mov dword ptr [ebx + 0ch], edx
        cv_00534eec_0053552f:
        mov edx, dword ptr [ebp - 019ch]
        cv_00534eec_00535535:
        mov dword ptr [ebx + 010h], edx
        cv_00534eec_00535538:
        mov edx, dword ptr [ebp - 0198h]
        cv_00534eec_0053553e:
        mov dword ptr [ebx + 014h], edx
        cv_00534eec_00535541:
        mov edx, dword ptr [ebp - 0194h]
        cv_00534eec_00535547:
        mov dword ptr [ebx + 018h], edx
        cv_00534eec_0053554a:
        mov edx, dword ptr [ebp - 0190h]
        cv_00534eec_00535550:
        mov dword ptr [ebx + 01ch], edx
        cv_00534eec_00535553:
        mov edx, dword ptr [ebp - 018ch]
        cv_00534eec_00535559:
        mov dword ptr [ebx + 020h], edx
        cv_00534eec_0053555c:
        mov edx, dword ptr [ebp - 0188h]
        cv_00534eec_00535562:
        mov dword ptr [ebx + 024h], edx
        cv_00534eec_00535565:
        mov edx, dword ptr [ebp - 0184h]
        cv_00534eec_0053556b:
        mov dword ptr [ebx + 028h], edx
        cv_00534eec_0053556e:
        mov edx, dword ptr [ebp - 0180h]
        cv_00534eec_00535574:
        mov dword ptr [ebx + 02ch], edx
        cv_00534eec_00535577:
        mov edx, dword ptr [ebp - 017ch]
        cv_00534eec_0053557d:
        mov dword ptr [ebx + 030h], edx
        cv_00534eec_00535580:
        mov edx, dword ptr [ebp - 0178h]
        cv_00534eec_00535586:
        mov dword ptr [ebx + 034h], edx
        cv_00534eec_00535589:
        mov edx, dword ptr [ebp - 0174h]
        cv_00534eec_0053558f:
        mov dword ptr [ebx + 038h], edx
        cv_00534eec_00535592:
        mov edx, 03f800000h
        cv_00534eec_00535597:
        mov dword ptr [ebp - 0ech], edx
        cv_00534eec_0053559d:
        mov dword ptr [ebp - 0e8h], edx
        cv_00534eec_005355a3:
        mov dword ptr [ebp - 0e4h], edx
        cv_00534eec_005355a9:
        lea edx, [ebp - 0ech]
        cv_00534eec_005355af:
        push edx
        cv_00534eec_005355b0:
        push offset cv_text_009d73d4
        cv_00534eec_005355b5:
        push eax
        cv_00534eec_005355b6:
        call viewerIniPoint3
        cv_00534eec_005355bb:
        mov edx, dword ptr [ebp - 0140h]
        cv_00534eec_005355c1:
        lea eax, [ebp - 0104h]
        cv_00534eec_005355c7:
        mov ecx, edi
        cv_00534eec_005355c9:
        mov dword ptr [ebx + 0d8h], edx
        cv_00534eec_005355cf:
        mov dword ptr [ebx + 0dch], edx
        cv_00534eec_005355d5:
        xor edx, edx
        cv_00534eec_005355d7:
        mov dword ptr [ebp - 0f8h], edx
        cv_00534eec_005355dd:
        mov dword ptr [ebp - 0f4h], edx
        cv_00534eec_005355e3:
        mov dword ptr [ebp - 0f0h], edx
        cv_00534eec_005355e9:
        lea edx, [ebp - 0f8h]
        cv_00534eec_005355ef:
        push edx
        cv_00534eec_005355f0:
        push offset cv_text_009cdc48
        cv_00534eec_005355f5:
        push eax
        cv_00534eec_005355f6:
        call viewerIniPoint3
        cv_00534eec_005355fb:
        mov edx, dword ptr [ebp - 0104h]
        cv_00534eec_00535601:
        mov ecx, edi
        cv_00534eec_00535603:
        mov dword ptr [esi + 024h], edx
        cv_00534eec_00535606:
        mov edx, dword ptr [ebp - 0100h]
        cv_00534eec_0053560c:
        mov dword ptr [esi + 028h], edx
        cv_00534eec_0053560f:
        mov edx, dword ptr [ebp - 0fch]
        cv_00534eec_00535615:
        mov dword ptr [esi + 02ch], edx
        cv_00534eec_00535618:
        xor esi, esi
        cv_00534eec_0053561a:
        lea edx, [ebp - 0110h]
        cv_00534eec_00535620:
        mov dword ptr [ebp - 0110h], esi
        cv_00534eec_00535626:
        mov dword ptr [ebp - 010ch], esi
        cv_00534eec_0053562c:
        mov dword ptr [ebp - 0108h], 042340000h
        cv_00534eec_00535636:
        lea esi, [ebp - 011ch]
        cv_00534eec_0053563c:
        push edx
        cv_00534eec_0053563d:
        push offset cv_text_009d73d8
        cv_00534eec_00535642:
        push esi
        cv_00534eec_00535643:
        call viewerIniPoint3
        cv_00534eec_00535648:
        fld dword ptr cv_data_008fc604
        cv_00534eec_0053564e:
        mov edx, 041f00000h
        cv_00534eec_00535653:
        lea esi, [ebp - 0128h]
        cv_00534eec_00535659:
        fld dword ptr [ebp - 011ch]
        cv_00534eec_0053565f:
        fmul st(0), st(1)
        cv_00534eec_00535661:
        mov ecx, edi
        cv_00534eec_00535663:
        fld dword ptr [ebp - 0118h]
        cv_00534eec_00535669:
        fmul st(0), st(2)
        cv_00534eec_0053566b:
        fld dword ptr [ebp - 0114h]
        cv_00534eec_00535671:
        fmulp st(3), st(0)
        cv_00534eec_00535673:
        fld dword ptr cv_data_008fc608
        cv_00534eec_00535679:
        fdiv st(2), st(0)
        cv_00534eec_0053567b:
        fdiv st(1), st(0)
        cv_00534eec_0053567d:
        fdivp st(3), st(0)
        cv_00534eec_0053567f:
        fxch st(1)
        cv_00534eec_00535681:
        fst dword ptr [ebx + 060h]
        cv_00534eec_00535684:
        fxch st(1)
        cv_00534eec_00535686:
        fst dword ptr [ebx + 064h]
        cv_00534eec_00535689:
        fxch st(2)
        cv_00534eec_0053568b:
        fst dword ptr [ebx + 068h]
        cv_00534eec_0053568e:
        fxch st(1)
        cv_00534eec_00535690:
        fstp dword ptr [ebx]
        cv_00534eec_00535692:
        fxch st(1)
        cv_00534eec_00535694:
        fstp dword ptr [ebx + 4]
        cv_00534eec_00535697:
        fstp dword ptr [ebx + 8]
        cv_00534eec_0053569a:
        mov dword ptr [ebp - 0128h], edx
        cv_00534eec_005356a0:
        mov dword ptr [ebp - 0124h], edx
        cv_00534eec_005356a6:
        lea edx, [ebp - 0134h]
        cv_00534eec_005356ac:
        mov dword ptr [ebp - 0120h], 041c80000h
        cv_00534eec_005356b6:
        push esi
        cv_00534eec_005356b7:
        push offset cv_text_009be2d4
        cv_00534eec_005356bc:
        push edx
        cv_00534eec_005356bd:
        call viewerIniPoint3
        cv_00534eec_005356c2:
        fld dword ptr cv_data_008fc604
        cv_00534eec_005356c8:
        lea esi, [ebp - 0b8h]
        cv_00534eec_005356ce:
        lea edx, [ebp - 0b0h]
        cv_00534eec_005356d4:
        fld dword ptr [ebp - 0134h]
        cv_00534eec_005356da:
        fmul st(0), st(1)
        cv_00534eec_005356dc:
        mov ecx, edi
        cv_00534eec_005356de:
        fld dword ptr [ebp - 0130h]
        cv_00534eec_005356e4:
        fmul st(0), st(2)
        cv_00534eec_005356e6:
        fld dword ptr [ebp - 012ch]
        cv_00534eec_005356ec:
        fmulp st(3), st(0)
        cv_00534eec_005356ee:
        fld dword ptr cv_data_008fc608
        cv_00534eec_005356f4:
        fdiv st(2), st(0)
        cv_00534eec_005356f6:
        fdiv st(1), st(0)
        cv_00534eec_005356f8:
        fdivp st(3), st(0)
        cv_00534eec_005356fa:
        fxch st(1)
        cv_00534eec_005356fc:
        fst dword ptr [ebx + 054h]
        cv_00534eec_005356ff:
        fxch st(1)
        cv_00534eec_00535701:
        fst dword ptr [ebx + 058h]
        cv_00534eec_00535704:
        fxch st(2)
        cv_00534eec_00535706:
        fst dword ptr [ebx + 05ch]
        cv_00534eec_00535709:
        fxch st(1)
        cv_00534eec_0053570b:
        fstp dword ptr [ebx + 048h]
        cv_00534eec_0053570e:
        fxch st(1)
        cv_00534eec_00535710:
        fstp dword ptr [ebx + 04ch]
        cv_00534eec_00535713:
        fstp dword ptr [ebx + 050h]
        cv_00534eec_00535716:
        mov dword ptr [ebp - 0b0h], 0c1000000h
        cv_00534eec_00535720:
        mov dword ptr [ebp - 0ach], 0428c0000h
        cv_00534eec_0053572a:
        push edx
        cv_00534eec_0053572b:
        push offset cv_text_009d73e0
        cv_00534eec_00535730:
        push esi
        cv_00534eec_00535731:
        call viewerIniPoint2
        cv_00534eec_00535736:
        fld dword ptr cv_data_008fc604
        cv_00534eec_0053573c:
        lea esi, [ebp - 0c8h]
        cv_00534eec_00535742:
        lea edx, [ebp - 0c0h]
        cv_00534eec_00535748:
        fld dword ptr [ebp - 0b8h]
        cv_00534eec_0053574e:
        fmul st(0), st(1)
        cv_00534eec_00535750:
        mov ecx, edi
        cv_00534eec_00535752:
        fld dword ptr [ebp - 0b4h]
        cv_00534eec_00535758:
        fmulp st(2), st(0)
        cv_00534eec_0053575a:
        fld dword ptr cv_data_008fc608
        cv_00534eec_00535760:
        fdiv st(1), st(0)
        cv_00534eec_00535762:
        fdivp st(2), st(0)
        cv_00534eec_00535764:
        fstp dword ptr [ebx + 06ch]
        cv_00534eec_00535767:
        fstp dword ptr [ebx + 070h]
        cv_00534eec_0053576a:
        mov dword ptr [ebp - 0c0h], 040400000h
        cv_00534eec_00535774:
        mov dword ptr [ebp - 0bch], 042a00000h
        cv_00534eec_0053577e:
        push edx
        cv_00534eec_0053577f:
        push offset cv_text_009d73e8
        cv_00534eec_00535784:
        push esi
        cv_00534eec_00535785:
        call viewerIniPoint2
        cv_00534eec_0053578a:
        fld dword ptr cv_data_008fc604
        cv_00534eec_00535790:
        lea ecx, [ebx + 0f0h]
        cv_00534eec_00535796:
        xor edx, edx
        cv_00534eec_00535798:
        fld dword ptr [ebp - 0c8h]
        cv_00534eec_0053579e:
        fmul st(0), st(1)
        cv_00534eec_005357a0:
        fld dword ptr [ebp - 0c4h]
        cv_00534eec_005357a6:
        fmulp st(2), st(0)
        cv_00534eec_005357a8:
        fld dword ptr cv_data_008fc608
        cv_00534eec_005357ae:
        fdiv st(1), st(0)
        cv_00534eec_005357b0:
        fdivp st(2), st(0)
        cv_00534eec_005357b2:
        fstp dword ptr [ebx + 07ch]
        cv_00534eec_005357b5:
        fstp dword ptr [ebx + 080h]
        cv_00534eec_005357bb:
        mov dword ptr [ecx], edx
        cv_00534eec_005357bd:
        mov dword ptr [ecx + 4], edx
        cv_00534eec_005357c0:
        mov dword ptr [ecx + 8], edx
        cv_00534eec_005357c3:
        mov dword ptr [ecx + 0ch], edx
        cv_00534eec_005357c6:
        mov dword ptr [ecx + 010h], edx
        cv_00534eec_005357c9:
        mov dword ptr [ecx + 014h], edx
        cv_00534eec_005357cc:
        mov edx, dword ptr [ebx]
        cv_00534eec_005357ce:
        mov ecx, dword ptr [ebx + 4]
        cv_00534eec_005357d1:
        mov esi, dword ptr [ebx + 8]
        cv_00534eec_005357d4:
        mov dword ptr [ebx + 03ch], edx
        cv_00534eec_005357d7:
        mov dword ptr [ebx + 040h], ecx
        cv_00534eec_005357da:
        mov dword ptr [ebx + 044h], esi
        cv_00534eec_005357dd:
        jmp cv_ctor_done
        cv_00534eec_00535834:
        mov eax, 03f800000h
        cv_00534eec_00535839:
        mov dword ptr [ebp - 0a8h], eax
        cv_00534eec_0053583f:
        mov dword ptr [ebp - 098h], eax
        cv_00534eec_00535845:
        fld dword ptr [ebp - 09ch]
        cv_00534eec_0053584b:
        fstp dword ptr [ebp - 020h]
        cv_00534eec_0053584e:
        fld dword ptr [ebp - 0a4h]
        cv_00534eec_00535854:
        fxch st(2)
        cv_00534eec_00535856:
        fxch st(1)
        cv_00534eec_00535858:
        fxch st(2)
        cv_00534eec_0053585a:
        jmp cv_00534eec_0053538e
        cv_00534eec_0053585f:
        fstp st(0)
        cv_00534eec_00535861:
        mov eax, 03f800000h
        cv_00534eec_00535866:
        mov dword ptr [ebp - 078h], eax
        cv_00534eec_00535869:
        mov dword ptr [ebp - 058h], eax
        cv_00534eec_0053586c:
        fld dword ptr [ebp - 070h]
        cv_00534eec_0053586f:
        fld dword ptr [ebp - 060h]
        cv_00534eec_00535872:
        fstp dword ptr [ebp - 01ch]
        cv_00534eec_00535875:
        fxch st(1)
        cv_00534eec_00535877:
        jmp cv_00534eec_0053511e
        cv_00534eec_0053587c:
        fstp st(0)
        cv_00534eec_0053587e:
        mov dword ptr [esi + 010h], edx
        cv_00534eec_00535881:
        lea edx, [esi + 01ch]
        cv_00534eec_00535884:
        lea ecx, [esi + 014h]
        cv_00534eec_00535887:
        jmp cv_00534eec_005350ae
        cv_ctor_done:
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret
    }
}

__declspec(naked) void __fastcall changeAnglesKernel(const NativeScoreVector*, void*) {
    __asm {
        cv_00535ae8_00535ae8:
        push ebp
        cv_00535ae8_00535ae9:
        push esi
        cv_00535ae8_00535aea:
        mov edx, viewerCell
        mov edx, dword ptr [edx]
        cv_00535ae8_00535af0:
        test edx, edx
        cv_00535ae8_00535af2:
        je cv_00535ae8_00535cac
        cv_00535ae8_00535af8:
        fld dword ptr [ecx]
        cv_00535ae8_00535afa:
        fadd dword ptr [edx]
        cv_00535ae8_00535afc:
        fld dword ptr [ecx + 4]
        cv_00535ae8_00535aff:
        fadd dword ptr [edx + 4]
        cv_00535ae8_00535b02:
        fld dword ptr [ecx + 8]
        cv_00535ae8_00535b05:
        fadd dword ptr [edx + 8]
        cv_00535ae8_00535b08:
        fxch st(2)
        cv_00535ae8_00535b0a:
        fst dword ptr [edx + 03ch]
        cv_00535ae8_00535b0d:
        fxch st(1)
        cv_00535ae8_00535b0f:
        fst dword ptr [edx + 040h]
        cv_00535ae8_00535b12:
        fxch st(2)
        cv_00535ae8_00535b14:
        fstp dword ptr [edx + 044h]
        cv_00535ae8_00535b17:
        fld dword ptr [edx + 074h]
        cv_00535ae8_00535b1a:
        push eax
        mov eax, psiMinimumCell
        fcomp dword ptr [eax]
        pop eax
        cv_00535ae8_00535b20:
        fnstsw ax
        cv_00535ae8_00535b22:
        sahf
        cv_00535ae8_00535b23:
        je cv_00535ae8_00535cba
        cv_00535ae8_00535b29:
        mov eax, 1
        cv_00535ae8_00535b2e:
        test eax, eax
        cv_00535ae8_00535b30:
        jne cv_00535ae8_00535b39
        cv_00535ae8_00535b32:
        fstp st(0)
        cv_00535ae8_00535b34:
        jmp cv_00535ae8_00535c62
        cv_00535ae8_00535b39:
        fld dword ptr [edx + 074h]
        cv_00535ae8_00535b3c:
        mov ebp, dword ptr [edx + 074h]
        cv_00535ae8_00535b3f:
        fld st(1)
        cv_00535ae8_00535b41:
        fsub st(0), st(1)
        cv_00535ae8_00535b43:
        fld dword ptr cv_data_008fc634
        cv_00535ae8_00535b49:
        fcom st(1)
        cv_00535ae8_00535b4b:
        fnstsw ax
        cv_00535ae8_00535b4d:
        sahf
        cv_00535ae8_00535b4e:
        jbe cv_00535ae8_00535caf
        cv_00535ae8_00535b54:
        fld dword ptr cv_data_008fc638
        cv_00535ae8_00535b5a:
        fadd st(2), st(0)
        cv_00535ae8_00535b5c:
        fxch st(2)
        cv_00535ae8_00535b5e:
        fcom st(1)
        cv_00535ae8_00535b60:
        fnstsw ax
        cv_00535ae8_00535b62:
        sahf
        cv_00535ae8_00535b63:
        fxch st(2)
        cv_00535ae8_00535b65:
        jb cv_00535ae8_00535b5a
        cv_00535ae8_00535b67:
        fcom st(2)
        cv_00535ae8_00535b69:
        fnstsw ax
        cv_00535ae8_00535b6b:
        sahf
        cv_00535ae8_00535b6c:
        ja cv_00535ae8_00535b83
        cv_00535ae8_00535b6e:
        fld dword ptr cv_data_008fc63c
        cv_00535ae8_00535b74:
        fadd st(3), st(0)
        cv_00535ae8_00535b76:
        fxch st(3)
        cv_00535ae8_00535b78:
        fcom st(1)
        cv_00535ae8_00535b7a:
        fnstsw ax
        cv_00535ae8_00535b7c:
        sahf
        cv_00535ae8_00535b7d:
        fxch st(3)
        cv_00535ae8_00535b7f:
        jae cv_00535ae8_00535b74
        cv_00535ae8_00535b81:
        fstp st(0)
        cv_00535ae8_00535b83:
        fld dword ptr [edx + 078h]
        cv_00535ae8_00535b86:
        mov ecx, dword ptr [edx + 078h]
        cv_00535ae8_00535b89:
        fld st(4)
        cv_00535ae8_00535b8b:
        fsubr st(0), st(1)
        cv_00535ae8_00535b8d:
        fcom st(3)
        cv_00535ae8_00535b8f:
        fnstsw ax
        cv_00535ae8_00535b91:
        sahf
        cv_00535ae8_00535b92:
        jae cv_00535ae8_00535b9d
        cv_00535ae8_00535b94:
        fadd st(0), st(2)
        cv_00535ae8_00535b96:
        fcom st(3)
        cv_00535ae8_00535b98:
        fnstsw ax
        cv_00535ae8_00535b9a:
        sahf
        cv_00535ae8_00535b9b:
        jb cv_00535ae8_00535b94
        cv_00535ae8_00535b9d:
        fcom st(2)
        cv_00535ae8_00535b9f:
        fnstsw ax
        cv_00535ae8_00535ba1:
        sahf
        cv_00535ae8_00535ba2:
        jb cv_00535ae8_00535bc3
        cv_00535ae8_00535ba4:
        fxch st(7)
        cv_00535ae8_00535ba6:
        fstp dword ptr [esp]
        cv_00535ae8_00535ba9:
        fld dword ptr cv_data_008fc63c
        cv_00535ae8_00535baf:
        fadd st(7), st(0)
        cv_00535ae8_00535bb1:
        fxch st(7)
        cv_00535ae8_00535bb3:
        fcom st(2)
        cv_00535ae8_00535bb5:
        fnstsw ax
        cv_00535ae8_00535bb7:
        sahf
        cv_00535ae8_00535bb8:
        fxch st(7)
        cv_00535ae8_00535bba:
        jae cv_00535ae8_00535baf
        cv_00535ae8_00535bbc:
        fstp st(0)
        cv_00535ae8_00535bbe:
        fld dword ptr [esp]
        cv_00535ae8_00535bc1:
        fxch st(7)
        cv_00535ae8_00535bc3:
        fcomp st(4)
        cv_00535ae8_00535bc5:
        fxch st(3)
        cv_00535ae8_00535bc7:
        fstp st(0)
        cv_00535ae8_00535bc9:
        fnstsw ax
        cv_00535ae8_00535bcb:
        sahf
        cv_00535ae8_00535bcc:
        jb cv_00535ae8_00535bdd
        cv_00535ae8_00535bce:
        fstp st(1)
        cv_00535ae8_00535bd0:
        fstp st(0)
        cv_00535ae8_00535bd2:
        fstp st(2)
        cv_00535ae8_00535bd4:
        fstp st(0)
        cv_00535ae8_00535bd6:
        fstp st(0)
        cv_00535ae8_00535bd8:
        jmp cv_00535ae8_00535c62
        cv_00535ae8_00535bdd:
        fxch st(3)
        cv_00535ae8_00535bdf:
        fsub st(0), st(4)
        cv_00535ae8_00535be1:
        fcom st(1)
        cv_00535ae8_00535be3:
        fnstsw ax
        cv_00535ae8_00535be5:
        sahf
        cv_00535ae8_00535be6:
        jae cv_00535ae8_00535bf1
        cv_00535ae8_00535be8:
        fadd st(0), st(3)
        cv_00535ae8_00535bea:
        fcom st(1)
        cv_00535ae8_00535bec:
        fnstsw ax
        cv_00535ae8_00535bee:
        sahf
        cv_00535ae8_00535bef:
        jb cv_00535ae8_00535be8
        cv_00535ae8_00535bf1:
        fcom st(3)
        cv_00535ae8_00535bf3:
        fnstsw ax
        cv_00535ae8_00535bf5:
        sahf
        cv_00535ae8_00535bf6:
        jb cv_00535ae8_00535c0d
        cv_00535ae8_00535bf8:
        fld dword ptr cv_data_008fc63c
        cv_00535ae8_00535bfe:
        fadd st(1), st(0)
        cv_00535ae8_00535c00:
        fxch st(1)
        cv_00535ae8_00535c02:
        fcom st(4)
        cv_00535ae8_00535c04:
        fnstsw ax
        cv_00535ae8_00535c06:
        sahf
        cv_00535ae8_00535c07:
        fxch st(1)
        cv_00535ae8_00535c09:
        jae cv_00535ae8_00535bfe
        cv_00535ae8_00535c0b:
        fstp st(0)
        cv_00535ae8_00535c0d:
        fxch st(2)
        cv_00535ae8_00535c0f:
        fsubp st(4), st(0)
        cv_00535ae8_00535c11:
        fcom st(3)
        cv_00535ae8_00535c13:
        fnstsw ax
        cv_00535ae8_00535c15:
        sahf
        cv_00535ae8_00535c16:
        jbe cv_00535ae8_00535cd3
        cv_00535ae8_00535c1c:
        fxch st(2)
        cv_00535ae8_00535c1e:
        fadd st(3), st(0)
        cv_00535ae8_00535c20:
        fxch st(3)
        cv_00535ae8_00535c22:
        fcom st(2)
        cv_00535ae8_00535c24:
        fnstsw ax
        cv_00535ae8_00535c26:
        sahf
        cv_00535ae8_00535c27:
        fxch st(3)
        cv_00535ae8_00535c29:
        fxch st(2)
        cv_00535ae8_00535c2b:
        jb cv_00535ae8_00535c1c
        cv_00535ae8_00535c2d:
        fstp st(0)
        cv_00535ae8_00535c2f:
        fxch st(2)
        cv_00535ae8_00535c31:
        fcom st(1)
        cv_00535ae8_00535c33:
        fnstsw ax
        cv_00535ae8_00535c35:
        sahf
        cv_00535ae8_00535c36:
        jb cv_00535ae8_00535cda
        cv_00535ae8_00535c3c:
        fld dword ptr cv_data_008fc63c
        cv_00535ae8_00535c42:
        fadd st(1), st(0)
        cv_00535ae8_00535c44:
        fxch st(1)
        cv_00535ae8_00535c46:
        fcom st(2)
        cv_00535ae8_00535c48:
        fnstsw ax
        cv_00535ae8_00535c4a:
        sahf
        cv_00535ae8_00535c4b:
        fxch st(1)
        cv_00535ae8_00535c4d:
        jae cv_00535ae8_00535c42
        cv_00535ae8_00535c4f:
        fstp st(0)
        cv_00535ae8_00535c51:
        fstp st(1)
        cv_00535ae8_00535c53:
        fcompp
        cv_00535ae8_00535c55:
        fnstsw ax
        cv_00535ae8_00535c57:
        sahf
        cv_00535ae8_00535c58:
        jbe cv_00535ae8_00535c5f
        cv_00535ae8_00535c5a:
        mov dword ptr [edx + 03ch], ebp
        cv_00535ae8_00535c5d:
        jmp cv_00535ae8_00535c62
        cv_00535ae8_00535c5f:
        mov dword ptr [edx + 03ch], ecx
        cv_00535ae8_00535c62:
        mov ecx, dword ptr [edx + 06ch]
        cv_00535ae8_00535c65:
        fcom dword ptr [edx + 06ch]
        cv_00535ae8_00535c68:
        fnstsw ax
        cv_00535ae8_00535c6a:
        sahf
        cv_00535ae8_00535c6b:
        jae cv_00535ae8_00535c74
        cv_00535ae8_00535c6d:
        fstp st(0)
        cv_00535ae8_00535c6f:
        mov dword ptr [edx + 040h], ecx
        cv_00535ae8_00535c72:
        jmp cv_00535ae8_00535c82
        cv_00535ae8_00535c74:
        mov ecx, dword ptr [edx + 070h]
        cv_00535ae8_00535c77:
        fcomp dword ptr [edx + 070h]
        cv_00535ae8_00535c7a:
        fnstsw ax
        cv_00535ae8_00535c7c:
        sahf
        cv_00535ae8_00535c7d:
        jbe cv_00535ae8_00535c82
        cv_00535ae8_00535c7f:
        mov dword ptr [edx + 040h], ecx
        cv_00535ae8_00535c82:
        fld dword ptr [edx + 044h]
        cv_00535ae8_00535c85:
        mov ecx, dword ptr [edx + 07ch]
        cv_00535ae8_00535c88:
        fcom dword ptr [edx + 07ch]
        cv_00535ae8_00535c8b:
        fnstsw ax
        cv_00535ae8_00535c8d:
        sahf
        cv_00535ae8_00535c8e:
        jae cv_00535ae8_00535c98
        cv_00535ae8_00535c90:
        fstp st(0)
        cv_00535ae8_00535c92:
        mov dword ptr [edx + 044h], ecx
        cv_00535ae8_00535c95:
        pop ecx
        cv_00535ae8_00535c96:
        pop ebp
        cv_00535ae8_00535c97:
        ret
        cv_00535ae8_00535c98:
        mov ecx, dword ptr [edx + 080h]
        cv_00535ae8_00535c9e:
        fcomp dword ptr [edx + 080h]
        cv_00535ae8_00535ca4:
        fnstsw ax
        cv_00535ae8_00535ca6:
        sahf
        cv_00535ae8_00535ca7:
        jbe cv_00535ae8_00535cac
        cv_00535ae8_00535ca9:
        mov dword ptr [edx + 044h], ecx
        cv_00535ae8_00535cac:
        pop ecx
        cv_00535ae8_00535cad:
        pop ebp
        cv_00535ae8_00535cae:
        ret
        cv_00535ae8_00535caf:
        fld dword ptr cv_data_008fc638
        cv_00535ae8_00535cb5:
        jmp cv_00535ae8_00535b67
        cv_00535ae8_00535cba:
        fld dword ptr [edx + 078h]
        cv_00535ae8_00535cbd:
        push eax
        mov eax, psiMaximumCell
        fcomp dword ptr [eax]
        pop eax
        cv_00535ae8_00535cc3:
        fnstsw ax
        cv_00535ae8_00535cc5:
        sahf
        cv_00535ae8_00535cc6:
        jne cv_00535ae8_00535b29
        cv_00535ae8_00535ccc:
        xor eax, eax
        cv_00535ae8_00535cce:
        jmp cv_00535ae8_00535b2e
        cv_00535ae8_00535cd3:
        fstp st(0)
        cv_00535ae8_00535cd5:
        jmp cv_00535ae8_00535c2f
        cv_00535ae8_00535cda:
        fstp st(1)
        cv_00535ae8_00535cdc:
        jmp cv_00535ae8_00535c53
    }
}

__declspec(naked) void __fastcall transformKernel(NativeScoreTransform*, void*) {
    __asm {
        cv_00535d48_00535d48:
        push esi
        cv_00535d48_00535d49:
        push ebp
        cv_00535d48_00535d4a:
        sub esp, 0e4h
        cv_00535d48_00535d50:
        mov edx, viewerCell
        mov edx, dword ptr [edx]
        cv_00535d48_00535d56:
        test edx, edx
        cv_00535d48_00535d58:
        je cv_00535d48_005362f7
        cv_00535d48_00535d5e:
        fld dword ptr [edx]
        cv_00535d48_00535d60:
        fsincos
        cv_00535d48_00535d62:
        fld dword ptr [edx + 4]
        cv_00535d48_00535d65:
        fsincos
        cv_00535d48_00535d67:
        fmul st(2), st(0)
        cv_00535d48_00535d69:
        fmulp st(3), st(0)
        cv_00535d48_00535d6b:
        fxch st(1)
        cv_00535d48_00535d6d:
        fstp dword ptr [esp + 0cch]
        cv_00535d48_00535d74:
        fstp dword ptr [esp + 0d0h]
        cv_00535d48_00535d7b:
        fstp dword ptr [esp + 0d4h]
        cv_00535d48_00535d82:
        mov ebp, dword ptr [edx + 0ch]
        cv_00535d48_00535d85:
        mov dword ptr [esp + 024h], ebp
        cv_00535d48_00535d89:
        mov esi, dword ptr [edx + 010h]
        cv_00535d48_00535d8c:
        mov dword ptr [esp + 028h], esi
        cv_00535d48_00535d90:
        mov eax, dword ptr [edx + 014h]
        cv_00535d48_00535d93:
        mov dword ptr [esp + 02ch], eax
        cv_00535d48_00535d97:
        mov eax, dword ptr [edx + 018h]
        cv_00535d48_00535d9a:
        mov dword ptr [esp + 030h], eax
        cv_00535d48_00535d9e:
        mov eax, dword ptr [edx + 01ch]
        cv_00535d48_00535da1:
        mov dword ptr [esp + 034h], eax
        cv_00535d48_00535da5:
        mov eax, dword ptr [edx + 020h]
        cv_00535d48_00535da8:
        mov dword ptr [esp + 038h], eax
        cv_00535d48_00535dac:
        mov eax, dword ptr [edx + 024h]
        cv_00535d48_00535daf:
        mov dword ptr [esp + 03ch], eax
        cv_00535d48_00535db3:
        mov eax, dword ptr [edx + 028h]
        cv_00535d48_00535db6:
        mov dword ptr [esp + 040h], eax
        cv_00535d48_00535dba:
        mov eax, dword ptr [edx + 02ch]
        cv_00535d48_00535dbd:
        mov dword ptr [esp + 044h], eax
        cv_00535d48_00535dc1:
        mov eax, dword ptr [edx + 030h]
        cv_00535d48_00535dc4:
        mov dword ptr [esp + 048h], eax
        cv_00535d48_00535dc8:
        mov eax, dword ptr [edx + 034h]
        cv_00535d48_00535dcb:
        mov dword ptr [esp + 04ch], eax
        cv_00535d48_00535dcf:
        mov eax, dword ptr [edx + 038h]
        cv_00535d48_00535dd2:
        mov dword ptr [esp + 050h], eax
        cv_00535d48_00535dd6:
        fld dword ptr [edx + 0ch]
        cv_00535d48_00535dd9:
        fld dword ptr [edx + 010h]
        cv_00535d48_00535ddc:
        fld dword ptr [edx + 014h]
        cv_00535d48_00535ddf:
        fxch st(2)
        cv_00535d48_00535de1:
        fmul dword ptr [edx + 0d8h]
        cv_00535d48_00535de7:
        fxch st(1)
        cv_00535d48_00535de9:
        fmul dword ptr [edx + 0d8h]
        cv_00535d48_00535def:
        fst dword ptr [esp + 8]
        cv_00535d48_00535df3:
        fxch st(2)
        cv_00535d48_00535df5:
        fmul dword ptr [edx + 0d8h]
        cv_00535d48_00535dfb:
        fst dword ptr [esp + 0ch]
        cv_00535d48_00535dff:
        fxch st(1)
        cv_00535d48_00535e01:
        fstp dword ptr [esp + 0c0h]
        cv_00535d48_00535e08:
        fxch st(1)
        cv_00535d48_00535e0a:
        fstp dword ptr [esp + 0c4h]
        cv_00535d48_00535e11:
        fstp dword ptr [esp + 0c8h]
        cv_00535d48_00535e18:
        mov eax, dword ptr [esp + 0c0h]
        cv_00535d48_00535e1f:
        mov dword ptr [esp + 024h], eax
        cv_00535d48_00535e23:
        mov eax, dword ptr [esp + 0c4h]
        cv_00535d48_00535e2a:
        mov dword ptr [esp + 028h], eax
        cv_00535d48_00535e2e:
        mov eax, dword ptr [esp + 0c8h]
        cv_00535d48_00535e35:
        mov dword ptr [esp + 02ch], eax
        cv_00535d48_00535e39:
        fld dword ptr [edx + 018h]
        cv_00535d48_00535e3c:
        fld dword ptr [edx + 01ch]
        cv_00535d48_00535e3f:
        fld dword ptr [edx + 020h]
        cv_00535d48_00535e42:
        fxch st(2)
        cv_00535d48_00535e44:
        fmul dword ptr [edx + 0d8h]
        cv_00535d48_00535e4a:
        fxch st(1)
        cv_00535d48_00535e4c:
        fmul dword ptr [edx + 0d8h]
        cv_00535d48_00535e52:
        fst dword ptr [esp + 010h]
        cv_00535d48_00535e56:
        fxch st(2)
        cv_00535d48_00535e58:
        fmul dword ptr [edx + 0d8h]
        cv_00535d48_00535e5e:
        fst dword ptr [esp + 014h]
        cv_00535d48_00535e62:
        fxch st(1)
        cv_00535d48_00535e64:
        fst dword ptr [esp + 0b4h]
        cv_00535d48_00535e6b:
        fxch st(2)
        cv_00535d48_00535e6d:
        fstp dword ptr [esp + 0b8h]
        cv_00535d48_00535e74:
        fstp dword ptr [esp + 0bch]
        cv_00535d48_00535e7b:
        mov eax, dword ptr [esp + 0b4h]
        cv_00535d48_00535e82:
        mov dword ptr [esp + 030h], eax
        cv_00535d48_00535e86:
        mov eax, dword ptr [esp + 0b8h]
        cv_00535d48_00535e8d:
        mov dword ptr [esp + 034h], eax
        cv_00535d48_00535e91:
        mov eax, dword ptr [esp + 0bch]
        cv_00535d48_00535e98:
        mov dword ptr [esp + 038h], eax
        cv_00535d48_00535e9c:
        fld dword ptr [edx + 024h]
        cv_00535d48_00535e9f:
        fld dword ptr [edx + 028h]
        cv_00535d48_00535ea2:
        fld dword ptr [edx + 02ch]
        cv_00535d48_00535ea5:
        fxch st(2)
        cv_00535d48_00535ea7:
        fmul dword ptr [edx + 0d8h]
        cv_00535d48_00535ead:
        fst dword ptr [esp + 018h]
        cv_00535d48_00535eb1:
        fxch st(1)
        cv_00535d48_00535eb3:
        fmul dword ptr [edx + 0d8h]
        cv_00535d48_00535eb9:
        fst dword ptr [esp + 01ch]
        cv_00535d48_00535ebd:
        fxch st(2)
        cv_00535d48_00535ebf:
        fmul dword ptr [edx + 0d8h]
        cv_00535d48_00535ec5:
        fst dword ptr [esp + 020h]
        cv_00535d48_00535ec9:
        fxch st(1)
        cv_00535d48_00535ecb:
        fstp dword ptr [esp + 0a8h]
        cv_00535d48_00535ed2:
        fxch st(1)
        cv_00535d48_00535ed4:
        fstp dword ptr [esp + 0ach]
        cv_00535d48_00535edb:
        fstp dword ptr [esp + 0b0h]
        cv_00535d48_00535ee2:
        mov eax, dword ptr [esp + 0a8h]
        cv_00535d48_00535ee9:
        mov dword ptr [esp + 03ch], eax
        cv_00535d48_00535eed:
        mov eax, dword ptr [esp + 0ach]
        cv_00535d48_00535ef4:
        mov dword ptr [esp + 040h], eax
        cv_00535d48_00535ef8:
        mov eax, dword ptr [esp + 0b0h]
        cv_00535d48_00535eff:
        mov dword ptr [esp + 044h], eax
        cv_00535d48_00535f03:
        fld dword ptr [edx + 030h]
        cv_00535d48_00535f06:
        fld dword ptr [edx + 034h]
        cv_00535d48_00535f09:
        fld dword ptr [edx + 038h]
        cv_00535d48_00535f0c:
        fld dword ptr [edx + 0ch]
        cv_00535d48_00535f0f:
        fmul dword ptr [edx + 0c0h]
        cv_00535d48_00535f15:
        fld dword ptr [edx + 018h]
        cv_00535d48_00535f18:
        fmul dword ptr [edx + 0c4h]
        cv_00535d48_00535f1e:
        faddp st(1), st(0)
        cv_00535d48_00535f20:
        fld dword ptr [edx + 024h]
        cv_00535d48_00535f23:
        fmul dword ptr [edx + 0c8h]
        cv_00535d48_00535f29:
        faddp st(1), st(0)
        cv_00535d48_00535f2b:
        fst dword ptr [esp + 09ch]
        cv_00535d48_00535f32:
        faddp st(3), st(0)
        cv_00535d48_00535f34:
        fld dword ptr [edx + 010h]
        cv_00535d48_00535f37:
        fmul dword ptr [edx + 0c0h]
        cv_00535d48_00535f3d:
        fld dword ptr [edx + 01ch]
        cv_00535d48_00535f40:
        fmul dword ptr [edx + 0c4h]
        cv_00535d48_00535f46:
        faddp st(1), st(0)
        cv_00535d48_00535f48:
        fld dword ptr [edx + 028h]
        cv_00535d48_00535f4b:
        fmul dword ptr [edx + 0c8h]
        cv_00535d48_00535f51:
        faddp st(1), st(0)
        cv_00535d48_00535f53:
        fst dword ptr [esp + 0a0h]
        cv_00535d48_00535f5a:
        faddp st(2), st(0)
        cv_00535d48_00535f5c:
        fld dword ptr [edx + 014h]
        cv_00535d48_00535f5f:
        fmul dword ptr [edx + 0c0h]
        cv_00535d48_00535f65:
        fld dword ptr [edx + 020h]
        cv_00535d48_00535f68:
        fmul dword ptr [edx + 0c4h]
        cv_00535d48_00535f6e:
        faddp st(1), st(0)
        cv_00535d48_00535f70:
        fld dword ptr [edx + 02ch]
        cv_00535d48_00535f73:
        fmul dword ptr [edx + 0c8h]
        cv_00535d48_00535f79:
        faddp st(1), st(0)
        cv_00535d48_00535f7b:
        fst dword ptr [esp + 0a4h]
        cv_00535d48_00535f82:
        faddp st(1), st(0)
        cv_00535d48_00535f84:
        fxch st(2)
        cv_00535d48_00535f86:
        fst dword ptr [esp + 090h]
        cv_00535d48_00535f8d:
        fxch st(1)
        cv_00535d48_00535f8f:
        fst dword ptr [esp + 094h]
        cv_00535d48_00535f96:
        fxch st(2)
        cv_00535d48_00535f98:
        fst dword ptr [esp + 098h]
        cv_00535d48_00535f9f:
        mov eax, dword ptr [esp + 090h]
        cv_00535d48_00535fa6:
        mov dword ptr [esp + 048h], eax
        cv_00535d48_00535faa:
        mov eax, dword ptr [esp + 094h]
        cv_00535d48_00535fb1:
        mov dword ptr [esp + 04ch], eax
        cv_00535d48_00535fb5:
        mov eax, dword ptr [esp + 098h]
        cv_00535d48_00535fbc:
        mov dword ptr [esp + 050h], eax
        cv_00535d48_00535fc0:
        fld dword ptr [esp + 024h]
        cv_00535d48_00535fc4:
        fmul dword ptr [esp + 0cch]
        cv_00535d48_00535fcb:
        fadd st(0), st(2)
        cv_00535d48_00535fcd:
        fxch st(4)
        cv_00535d48_00535fcf:
        fmul dword ptr [esp + 0d0h]
        cv_00535d48_00535fd6:
        faddp st(4), st(0)
        cv_00535d48_00535fd8:
        fld dword ptr [esp + 018h]
        cv_00535d48_00535fdc:
        fmul dword ptr [esp + 0d4h]
        cv_00535d48_00535fe3:
        faddp st(4), st(0)
        cv_00535d48_00535fe5:
        fxch st(1)
        cv_00535d48_00535fe7:
        fsub st(0), st(3)
        cv_00535d48_00535fe9:
        fxch st(3)
        cv_00535d48_00535feb:
        fstp dword ptr [esp + 060h]
        cv_00535d48_00535fef:
        fld dword ptr [esp + 8]
        cv_00535d48_00535ff3:
        fmul dword ptr [esp + 0cch]
        cv_00535d48_00535ffa:
        fadd st(0), st(2)
        cv_00535d48_00535ffc:
        fld dword ptr [esp + 010h]
        cv_00535d48_00536000:
        fmul dword ptr [esp + 0d0h]
        cv_00535d48_00536007:
        faddp st(1), st(0)
        cv_00535d48_00536009:
        fld dword ptr [esp + 01ch]
        cv_00535d48_0053600d:
        fmul dword ptr [esp + 0d4h]
        cv_00535d48_00536014:
        faddp st(1), st(0)
        cv_00535d48_00536016:
        fstp dword ptr [esp + 064h]
        cv_00535d48_0053601a:
        fld dword ptr [esp + 0ch]
        cv_00535d48_0053601e:
        fmul dword ptr [esp + 0cch]
        cv_00535d48_00536025:
        fadd st(0), st(1)
        cv_00535d48_00536027:
        fld dword ptr [esp + 014h]
        cv_00535d48_0053602b:
        fmul dword ptr [esp + 0d0h]
        cv_00535d48_00536032:
        faddp st(1), st(0)
        cv_00535d48_00536034:
        fld dword ptr [esp + 020h]
        cv_00535d48_00536038:
        fmul dword ptr [esp + 0d4h]
        cv_00535d48_0053603f:
        faddp st(1), st(0)
        cv_00535d48_00536041:
        fld st(3)
        cv_00535d48_00536043:
        fxch st(1)
        cv_00535d48_00536045:
        fstp dword ptr [esp + 068h]
        cv_00535d48_00536049:
        mov eax, dword ptr [esp + 060h]
        cv_00535d48_0053604d:
        mov ebp, dword ptr [esp + 064h]
        cv_00535d48_00536051:
        mov dword ptr [esp + 0cch], eax
        cv_00535d48_00536058:
        mov esi, dword ptr [esp + 068h]
        cv_00535d48_0053605c:
        fmul st(0), st(0)
        cv_00535d48_0053605e:
        mov dword ptr [esp + 0d0h], ebp
        cv_00535d48_00536065:
        mov dword ptr [esp + 0d4h], esi
        cv_00535d48_0053606c:
        mov dword ptr [ecx + 024h], eax
        cv_00535d48_0053606f:
        mov dword ptr [ecx + 028h], ebp
        cv_00535d48_00536072:
        mov dword ptr [ecx + 02ch], esi
        cv_00535d48_00536075:
        fxch st(2)
        cv_00535d48_00536077:
        fsub dword ptr [esp + 064h]
        cv_00535d48_0053607b:
        fxch st(1)
        cv_00535d48_0053607d:
        fsub dword ptr [esp + 068h]
        cv_00535d48_00536081:
        fld st(1)
        cv_00535d48_00536083:
        fmul st(0), st(0)
        cv_00535d48_00536085:
        faddp st(3), st(0)
        cv_00535d48_00536087:
        fld st(0)
        cv_00535d48_00536089:
        fmul st(0), st(0)
        cv_00535d48_0053608b:
        faddp st(3), st(0)
        cv_00535d48_0053608d:
        fxch st(2)
        cv_00535d48_0053608f:
        fsqrt
        cv_00535d48_00536091:
        fld dword ptr cv_data_008fc640
        cv_00535d48_00536097:
        fcom st(1)
        cv_00535d48_00536099:
        fnstsw ax
        cv_00535d48_0053609b:
        sahf
        cv_00535d48_0053609c:
        je cv_00535d48_005362d8
        cv_00535d48_005360a2:
        fxch st(1)
        cv_00535d48_005360a4:
        fdiv st(4), st(0)
        cv_00535d48_005360a6:
        fdiv st(2), st(0)
        cv_00535d48_005360a8:
        fdivp st(3), st(0)
        cv_00535d48_005360aa:
        fxch st(3)
        cv_00535d48_005360ac:
        fstp dword ptr [esp + 054h]
        cv_00535d48_005360b0:
        fstp dword ptr [esp + 058h]
        cv_00535d48_005360b4:
        fstp dword ptr [esp + 05ch]
        cv_00535d48_005360b8:
        fld dword ptr [esp + 054h]
        cv_00535d48_005360bc:
        mov ebp, dword ptr [esp + 054h]
        cv_00535d48_005360c0:
        fstp dword ptr [esp + 8]
        cv_00535d48_005360c4:
        fld st(0)
        cv_00535d48_005360c6:
        fld dword ptr [esp + 054h]
        cv_00535d48_005360ca:
        fmul st(1), st(0)
        cv_00535d48_005360cc:
        mov dword ptr [ecx + 018h], ebp
        cv_00535d48_005360cf:
        mov esi, dword ptr [esp + 058h]
        cv_00535d48_005360d3:
        fld dword ptr [esp + 058h]
        cv_00535d48_005360d7:
        fmul st(0), st(3)
        cv_00535d48_005360d9:
        mov dword ptr [ecx + 01ch], esi
        cv_00535d48_005360dc:
        mov eax, dword ptr [esp + 05ch]
        cv_00535d48_005360e0:
        fld dword ptr [esp + 05ch]
        cv_00535d48_005360e4:
        fld st(0)
        cv_00535d48_005360e6:
        fsub st(0), st(2)
        cv_00535d48_005360e8:
        mov dword ptr [ecx + 020h], eax
        cv_00535d48_005360eb:
        fxch st(1)
        cv_00535d48_005360ed:
        fmul st(0), st(5)
        cv_00535d48_005360ef:
        faddp st(4), st(0)
        cv_00535d48_005360f1:
        fxch st(2)
        cv_00535d48_005360f3:
        fsubp st(1), st(0)
        cv_00535d48_005360f5:
        fld st(1)
        cv_00535d48_005360f7:
        fmul st(0), st(0)
        cv_00535d48_005360f9:
        fld st(3)
        cv_00535d48_005360fb:
        fmul st(0), st(0)
        cv_00535d48_005360fd:
        faddp st(1), st(0)
        cv_00535d48_005360ff:
        fld st(1)
        cv_00535d48_00536101:
        fmul st(0), st(0)
        cv_00535d48_00536103:
        faddp st(1), st(0)
        cv_00535d48_00536105:
        fsqrt
        cv_00535d48_00536107:
        fcom qword ptr cv_data_008fc5f0
        cv_00535d48_0053610d:
        fnstsw ax
        cv_00535d48_0053610f:
        sahf
        cv_00535d48_00536110:
        je cv_00535d48_005362a2
        cv_00535d48_00536116:
        fstp st(4)
        cv_00535d48_00536118:
        fxch st(1)
        cv_00535d48_0053611a:
        fdiv st(0), st(3)
        cv_00535d48_0053611c:
        fxch st(2)
        cv_00535d48_0053611e:
        fdiv st(0), st(3)
        cv_00535d48_00536120:
        fxch st(2)
        cv_00535d48_00536122:
        fst dword ptr [esp + 0d8h]
        cv_00535d48_00536129:
        fxch st(3)
        cv_00535d48_0053612b:
        fdivp st(1), st(0)
        cv_00535d48_0053612d:
        fxch st(1)
        cv_00535d48_0053612f:
        fst dword ptr [esp + 0dch]
        cv_00535d48_00536136:
        fxch st(1)
        cv_00535d48_00536138:
        fst dword ptr [esp + 0e0h]
        cv_00535d48_0053613f:
        fxch st(2)
        cv_00535d48_00536141:
        fxch st(1)
        cv_00535d48_00536143:
        fxch st(2)
        cv_00535d48_00536145:
        fld dword ptr [esp + 0d8h]
        cv_00535d48_0053614c:
        mov eax, dword ptr [esp + 0d8h]
        cv_00535d48_00536153:
        fld st(1)
        cv_00535d48_00536155:
        mov dword ptr [ecx], eax
        cv_00535d48_00536157:
        mov ebp, dword ptr [esp + 0dch]
        cv_00535d48_0053615e:
        fld st(4)
        cv_00535d48_00536160:
        mov dword ptr [ecx + 4], ebp
        cv_00535d48_00536163:
        mov esi, dword ptr [esp + 0e0h]
        cv_00535d48_0053616a:
        fchs
        cv_00535d48_0053616c:
        mov dword ptr [ecx + 8], esi
        cv_00535d48_0053616f:
        fxch st(3)
        cv_00535d48_00536171:
        fchs
        cv_00535d48_00536173:
        fld dword ptr [ecx + 01ch]
        cv_00535d48_00536176:
        fmul st(2), st(0)
        cv_00535d48_00536178:
        fld dword ptr [ecx + 020h]
        cv_00535d48_0053617b:
        fmul st(5), st(0)
        cv_00535d48_0053617d:
        fxch st(5)
        cv_00535d48_0053617f:
        faddp st(3), st(0)
        cv_00535d48_00536181:
        fld dword ptr [ecx + 018h]
        cv_00535d48_00536184:
        fmul st(2), st(0)
        cv_00535d48_00536186:
        fxch st(5)
        cv_00535d48_00536188:
        fmul st(0), st(6)
        cv_00535d48_0053618a:
        faddp st(2), st(0)
        cv_00535d48_0053618c:
        fxch st(6)
        cv_00535d48_0053618e:
        fmulp st(4), st(0)
        cv_00535d48_00536190:
        fxch st(4)
        cv_00535d48_00536192:
        fchs
        cv_00535d48_00536194:
        fmulp st(5), st(0)
        cv_00535d48_00536196:
        fxch st(4)
        cv_00535d48_00536198:
        faddp st(2), st(0)
        cv_00535d48_0053619a:
        fxch st(3)
        cv_00535d48_0053619c:
        fst dword ptr [esp + 084h]
        cv_00535d48_005361a3:
        fxch st(2)
        cv_00535d48_005361a5:
        fstp dword ptr [esp + 088h]
        cv_00535d48_005361ac:
        fstp dword ptr [esp + 08ch]
        cv_00535d48_005361b3:
        mov eax, dword ptr [esp + 084h]
        cv_00535d48_005361ba:
        mov dword ptr [ecx + 0ch], eax
        cv_00535d48_005361bd:
        mov eax, dword ptr [esp + 088h]
        cv_00535d48_005361c4:
        mov dword ptr [ecx + 010h], eax
        cv_00535d48_005361c7:
        mov eax, dword ptr [esp + 08ch]
        cv_00535d48_005361ce:
        mov dword ptr [ecx + 014h], eax
        cv_00535d48_005361d1:
        fld dword ptr [ecx + 024h]
        cv_00535d48_005361d4:
        fld dword ptr [ecx + 028h]
        cv_00535d48_005361d7:
        fld dword ptr [ecx + 02ch]
        cv_00535d48_005361da:
        fxch st(4)
        cv_00535d48_005361dc:
        fmul dword ptr [edx + 084h]
        cv_00535d48_005361e2:
        fxch st(3)
        cv_00535d48_005361e4:
        fmul dword ptr [edx + 088h]
        cv_00535d48_005361ea:
        faddp st(3), st(0)
        cv_00535d48_005361ec:
        fld dword ptr [esp + 8]
        cv_00535d48_005361f0:
        fmul dword ptr [edx + 08ch]
        cv_00535d48_005361f6:
        faddp st(3), st(0)
        cv_00535d48_005361f8:
        fxch st(2)
        cv_00535d48_005361fa:
        fst dword ptr [esp + 078h]
        cv_00535d48_005361fe:
        faddp st(1), st(0)
        cv_00535d48_00536200:
        fld dword ptr [ecx + 4]
        cv_00535d48_00536203:
        fmul dword ptr [edx + 084h]
        cv_00535d48_00536209:
        fld dword ptr [ecx + 010h]
        cv_00535d48_0053620c:
        fmul dword ptr [edx + 088h]
        cv_00535d48_00536212:
        faddp st(1), st(0)
        cv_00535d48_00536214:
        fld dword ptr [ecx + 01ch]
        cv_00535d48_00536217:
        fmul dword ptr [edx + 08ch]
        cv_00535d48_0053621d:
        faddp st(1), st(0)
        cv_00535d48_0053621f:
        fst dword ptr [esp + 07ch]
        cv_00535d48_00536223:
        faddp st(2), st(0)
        cv_00535d48_00536225:
        fld dword ptr [ecx + 8]
        cv_00535d48_00536228:
        fmul dword ptr [edx + 084h]
        cv_00535d48_0053622e:
        fld dword ptr [ecx + 014h]
        cv_00535d48_00536231:
        fmul dword ptr [edx + 088h]
        cv_00535d48_00536237:
        faddp st(1), st(0)
        cv_00535d48_00536239:
        fld dword ptr [ecx + 020h]
        cv_00535d48_0053623c:
        fmul dword ptr [edx + 08ch]
        cv_00535d48_00536242:
        faddp st(1), st(0)
        cv_00535d48_00536244:
        fst dword ptr [esp + 080h]
        cv_00535d48_0053624b:
        faddp st(3), st(0)
        cv_00535d48_0053624d:
        fstp dword ptr [esp + 06ch]
        cv_00535d48_00536251:
        fstp dword ptr [esp + 070h]
        cv_00535d48_00536255:
        fstp dword ptr [esp + 074h]
        cv_00535d48_00536259:
        mov eax, dword ptr [esp + 06ch]
        cv_00535d48_0053625d:
        mov dword ptr [ecx + 024h], eax
        cv_00535d48_00536260:
        mov eax, dword ptr [esp + 070h]
        cv_00535d48_00536264:
        mov dword ptr [ecx + 028h], eax
        cv_00535d48_00536267:
        mov eax, dword ptr [esp + 074h]
        cv_00535d48_0053626b:
        mov dword ptr [ecx + 02ch], eax
        cv_00535d48_0053626e:
        fld dword ptr [edx + 8]
        cv_00535d48_00536271:
        fmul dword ptr cv_data_008fc648
        cv_00535d48_00536277:
        fst dword ptr [esp + 8]
        cv_00535d48_0053627b:
        fstp qword ptr [esp]
        cv_00535d48_0053627e:
        call viewerTanDouble
        cv_00535d48_00536283:
        fdivr qword ptr cv_data_008fc5f8
        cv_00535d48_00536289:
        push eax
        mov eax, perspectiveScaleCell
        fstp dword ptr [eax]
        pop eax
        cv_00535d48_0053628f:
        fld dword ptr [esp + 8]
        cv_00535d48_00536293:
        push eax
        mov eax, projectionHalfFovCell
        fstp dword ptr [eax]
        pop eax
        cv_00535d48_00536299:
        add esp, 0e4h
        cv_00535d48_0053629f:
        pop ebp
        cv_00535d48_005362a0:
        pop esi
        cv_00535d48_005362a1:
        ret
        cv_00535d48_005362a2:
        fstp st(3)
        cv_00535d48_005362a4:
        fstp st(2)
        cv_00535d48_005362a6:
        fstp st(0)
        cv_00535d48_005362a8:
        fstp st(0)
        cv_00535d48_005362aa:
        fld dword ptr cv_data_008fc644
        cv_00535d48_005362b0:
        xor eax, eax
        cv_00535d48_005362b2:
        xor ebp, ebp
        cv_00535d48_005362b4:
        mov dword ptr [esp + 0d8h], 03f800000h
        cv_00535d48_005362bf:
        mov dword ptr [esp + 0dch], eax
        cv_00535d48_005362c6:
        fld dword ptr cv_data_008fc640
        cv_00535d48_005362cc:
        mov dword ptr [esp + 0e0h], ebp
        cv_00535d48_005362d3:
        jmp cv_00535d48_00536145
        cv_00535d48_005362d8:
        fstp st(4)
        cv_00535d48_005362da:
        fstp st(2)
        cv_00535d48_005362dc:
        fstp st(0)
        cv_00535d48_005362de:
        fstp st(0)
        cv_00535d48_005362e0:
        xor eax, eax
        cv_00535d48_005362e2:
        xor ebp, ebp
        cv_00535d48_005362e4:
        xor esi, esi
        cv_00535d48_005362e6:
        mov dword ptr [esp + 054h], eax
        cv_00535d48_005362ea:
        mov dword ptr [esp + 058h], ebp
        cv_00535d48_005362ee:
        mov dword ptr [esp + 05ch], esi
        cv_00535d48_005362f2:
        jmp cv_00535d48_005360b8
        cv_00535d48_005362f7:
        add esp, 0e4h
        cv_00535d48_005362fd:
        pop ebp
        cv_00535d48_005362fe:
        pop esi
        cv_00535d48_005362ff:
        ret
    }
}

__declspec(naked) void __stdcall advanceKernel(float) {
    __asm {
        cv_00536300_00536300:
        sub esp, 018h
        cv_00536300_00536303:
        mov edx, viewerCell
        mov edx, dword ptr [edx]
        cv_00536300_00536309:
        fld dword ptr [esp + 01ch]
        cv_00536300_0053630d:
        test edx, edx
        cv_00536300_0053630f:
        je cv_00536300_005366e1
        cv_00536300_00536315:
        fld dword ptr [edx + 03ch]
        cv_00536300_00536318:
        fsub dword ptr [edx]
        cv_00536300_0053631a:
        fld dword ptr cv_data_008fc64c
        cv_00536300_00536320:
        fcom st(1)
        cv_00536300_00536322:
        fnstsw ax
        cv_00536300_00536324:
        sahf
        cv_00536300_00536325:
        jae cv_00536300_0053633c
        cv_00536300_00536327:
        fld dword ptr cv_data_008fc650
        cv_00536300_0053632d:
        fadd st(2), st(0)
        cv_00536300_0053632f:
        fxch st(2)
        cv_00536300_00536331:
        fcom st(1)
        cv_00536300_00536333:
        fnstsw ax
        cv_00536300_00536335:
        sahf
        cv_00536300_00536336:
        fxch st(2)
        cv_00536300_00536338:
        ja cv_00536300_0053632d
        cv_00536300_0053633a:
        fstp st(0)
        cv_00536300_0053633c:
        fld dword ptr cv_data_008fc654
        cv_00536300_00536342:
        fcom st(2)
        cv_00536300_00536344:
        fnstsw ax
        cv_00536300_00536346:
        sahf
        cv_00536300_00536347:
        jbe cv_00536300_0053635e
        cv_00536300_00536349:
        fld dword ptr cv_data_008fc658
        cv_00536300_0053634f:
        fadd st(3), st(0)
        cv_00536300_00536351:
        fxch st(3)
        cv_00536300_00536353:
        fcom st(1)
        cv_00536300_00536355:
        fnstsw ax
        cv_00536300_00536357:
        sahf
        cv_00536300_00536358:
        fxch st(3)
        cv_00536300_0053635a:
        jb cv_00536300_0053634f
        cv_00536300_0053635c:
        fstp st(0)
        cv_00536300_0053635e:
        fld dword ptr [edx + 040h]
        cv_00536300_00536361:
        fsub dword ptr [edx + 4]
        cv_00536300_00536364:
        fcom st(2)
        cv_00536300_00536366:
        fnstsw ax
        cv_00536300_00536368:
        sahf
        cv_00536300_00536369:
        jbe cv_00536300_00536380
        cv_00536300_0053636b:
        fld dword ptr cv_data_008fc650
        cv_00536300_00536371:
        fadd st(1), st(0)
        cv_00536300_00536373:
        fxch st(1)
        cv_00536300_00536375:
        fcom st(3)
        cv_00536300_00536377:
        fnstsw ax
        cv_00536300_00536379:
        sahf
        cv_00536300_0053637a:
        fxch st(1)
        cv_00536300_0053637c:
        ja cv_00536300_00536371
        cv_00536300_0053637e:
        fstp st(0)
        cv_00536300_00536380:
        fcom st(1)
        cv_00536300_00536382:
        fnstsw ax
        cv_00536300_00536384:
        sahf
        cv_00536300_00536385:
        jae cv_00536300_0053639c
        cv_00536300_00536387:
        fld dword ptr cv_data_008fc658
        cv_00536300_0053638d:
        fadd st(1), st(0)
        cv_00536300_0053638f:
        fxch st(1)
        cv_00536300_00536391:
        fcom st(2)
        cv_00536300_00536393:
        fnstsw ax
        cv_00536300_00536395:
        sahf
        cv_00536300_00536396:
        fxch st(1)
        cv_00536300_00536398:
        jb cv_00536300_0053638d
        cv_00536300_0053639a:
        fstp st(0)
        cv_00536300_0053639c:
        fld dword ptr [edx + 044h]
        cv_00536300_0053639f:
        fsub dword ptr [edx + 8]
        cv_00536300_005363a2:
        fcom st(3)
        cv_00536300_005363a4:
        fnstsw ax
        cv_00536300_005363a6:
        sahf
        cv_00536300_005363a7:
        jbe cv_00536300_005366e9
        cv_00536300_005363ad:
        fld dword ptr cv_data_008fc650
        cv_00536300_005363b3:
        fadd st(1), st(0)
        cv_00536300_005363b5:
        fxch st(1)
        cv_00536300_005363b7:
        fcom st(4)
        cv_00536300_005363b9:
        fnstsw ax
        cv_00536300_005363bb:
        sahf
        cv_00536300_005363bc:
        fxch st(1)
        cv_00536300_005363be:
        ja cv_00536300_005363b3
        cv_00536300_005363c0:
        fstp st(4)
        cv_00536300_005363c2:
        fstp st(3)
        cv_00536300_005363c4:
        fxch st(2)
        cv_00536300_005363c6:
        fcom st(1)
        cv_00536300_005363c8:
        fnstsw ax
        cv_00536300_005363ca:
        sahf
        cv_00536300_005363cb:
        jae cv_00536300_005366f0
        cv_00536300_005363d1:
        fld dword ptr cv_data_008fc658
        cv_00536300_005363d7:
        fadd st(1), st(0)
        cv_00536300_005363d9:
        fxch st(1)
        cv_00536300_005363db:
        fcom st(2)
        cv_00536300_005363dd:
        fnstsw ax
        cv_00536300_005363df:
        sahf
        cv_00536300_005363e0:
        fxch st(1)
        cv_00536300_005363e2:
        jb cv_00536300_005363d7
        cv_00536300_005363e4:
        fstp st(2)
        cv_00536300_005363e6:
        fstp st(1)
        cv_00536300_005363e8:
        fxch st(2)
        cv_00536300_005363ea:
        fst dword ptr [esp + 0ch]
        cv_00536300_005363ee:
        fxch st(1)
        cv_00536300_005363f0:
        fstp dword ptr [esp + 010h]
        cv_00536300_005363f4:
        fxch st(1)
        cv_00536300_005363f6:
        fstp dword ptr [esp + 014h]
        cv_00536300_005363fa:
        fld dword ptr [edx + 048h]
        cv_00536300_005363fd:
        fmul st(0), st(2)
        cv_00536300_005363ff:
        fcom st(1)
        cv_00536300_00536401:
        fnstsw ax
        cv_00536300_00536403:
        sahf
        cv_00536300_00536404:
        fld dword ptr [edx + 04ch]
        cv_00536300_00536407:
        fmul st(0), st(3)
        cv_00536300_00536409:
        fld dword ptr [edx + 050h]
        cv_00536300_0053640c:
        fmul st(0), st(4)
        cv_00536300_0053640e:
        fxch st(2)
        cv_00536300_00536410:
        fst dword ptr [esp]
        cv_00536300_00536413:
        fxch st(1)
        cv_00536300_00536415:
        fstp dword ptr [esp + 4]
        cv_00536300_00536419:
        fxch st(1)
        cv_00536300_0053641b:
        fstp dword ptr [esp + 8]
        cv_00536300_0053641f:
        jae cv_00536300_00536429
        cv_00536300_00536421:
        fstp st(1)
        cv_00536300_00536423:
        fst dword ptr [esp + 0ch]
        cv_00536300_00536427:
        jmp cv_00536300_00536438
        cv_00536300_00536429:
        fchs
        cv_00536300_0053642b:
        fxch st(1)
        cv_00536300_0053642d:
        fcomp st(1)
        cv_00536300_0053642f:
        fnstsw ax
        cv_00536300_00536431:
        sahf
        cv_00536300_00536432:
        jae cv_00536300_00536438
        cv_00536300_00536434:
        fst dword ptr [esp + 0ch]
        cv_00536300_00536438:
        fstp st(0)
        cv_00536300_0053643a:
        fld dword ptr [esp + 010h]
        cv_00536300_0053643e:
        fcomp dword ptr [esp + 4]
        cv_00536300_00536442:
        fnstsw ax
        cv_00536300_00536444:
        sahf
        cv_00536300_00536445:
        jbe cv_00536300_00536451
        cv_00536300_00536447:
        mov eax, dword ptr [esp + 4]
        cv_00536300_0053644b:
        mov dword ptr [esp + 010h], eax
        cv_00536300_0053644f:
        jmp cv_00536300_0053646a
        cv_00536300_00536451:
        fld dword ptr [esp + 4]
        cv_00536300_00536455:
        fchs
        cv_00536300_00536457:
        fcomp dword ptr [esp + 010h]
        cv_00536300_0053645b:
        fnstsw ax
        cv_00536300_0053645d:
        sahf
        cv_00536300_0053645e:
        jbe cv_00536300_0053646a
        cv_00536300_00536460:
        fld dword ptr [esp + 4]
        cv_00536300_00536464:
        fchs
        cv_00536300_00536466:
        fstp dword ptr [esp + 010h]
        cv_00536300_0053646a:
        fld dword ptr [esp + 014h]
        cv_00536300_0053646e:
        fcomp dword ptr [esp + 8]
        cv_00536300_00536472:
        fnstsw ax
        cv_00536300_00536474:
        sahf
        cv_00536300_00536475:
        jbe cv_00536300_00536481
        cv_00536300_00536477:
        mov eax, dword ptr [esp + 8]
        cv_00536300_0053647b:
        mov dword ptr [esp + 014h], eax
        cv_00536300_0053647f:
        jmp cv_00536300_0053649a
        cv_00536300_00536481:
        fld dword ptr [esp + 8]
        cv_00536300_00536485:
        fchs
        cv_00536300_00536487:
        fcomp dword ptr [esp + 014h]
        cv_00536300_0053648b:
        fnstsw ax
        cv_00536300_0053648d:
        sahf
        cv_00536300_0053648e:
        jbe cv_00536300_0053649a
        cv_00536300_00536490:
        fld dword ptr [esp + 8]
        cv_00536300_00536494:
        fchs
        cv_00536300_00536496:
        fstp dword ptr [esp + 014h]
        cv_00536300_0053649a:
        fld dword ptr [esp + 0ch]
        cv_00536300_0053649e:
        fadd dword ptr [edx]
        cv_00536300_005364a0:
        fstp dword ptr [edx]
        cv_00536300_005364a2:
        fld dword ptr [esp + 010h]
        cv_00536300_005364a6:
        fadd dword ptr [edx + 4]
        cv_00536300_005364a9:
        fstp dword ptr [edx + 4]
        cv_00536300_005364ac:
        fld dword ptr [esp + 014h]
        cv_00536300_005364b0:
        fadd dword ptr [edx + 8]
        cv_00536300_005364b3:
        fstp dword ptr [edx + 8]
        cv_00536300_005364b6:
        fld dword ptr [edx + 0c0h]
        cv_00536300_005364bc:
        fld dword ptr [edx + 0cch]
        cv_00536300_005364c2:
        fsub st(0), st(1)
        cv_00536300_005364c4:
        fld dword ptr [edx + 0e4h]
        cv_00536300_005364ca:
        fmul st(0), st(3)
        cv_00536300_005364cc:
        fld dword ptr cv_data_008fc65c
        cv_00536300_005364d2:
        fcom st(1)
        cv_00536300_005364d4:
        fnstsw ax
        cv_00536300_005364d6:
        sahf
        cv_00536300_005364d7:
        jae cv_00536300_005364ec
        cv_00536300_005364d9:
        fxch st(1)
        cv_00536300_005364db:
        fcom st(2)
        cv_00536300_005364dd:
        fnstsw ax
        cv_00536300_005364df:
        sahf
        cv_00536300_005364e0:
        fxch st(1)
        cv_00536300_005364e2:
        jbe cv_00536300_00536500
        cv_00536300_005364e4:
        fstp st(1)
        cv_00536300_005364e6:
        fld st(1)
        cv_00536300_005364e8:
        fxch st(1)
        cv_00536300_005364ea:
        jmp cv_00536300_00536500
        cv_00536300_005364ec:
        fcom st(1)
        cv_00536300_005364ee:
        fnstsw ax
        cv_00536300_005364f0:
        sahf
        cv_00536300_005364f1:
        jbe cv_00536300_00536500
        cv_00536300_005364f3:
        fxch st(2)
        cv_00536300_005364f5:
        fcom st(1)
        cv_00536300_005364f7:
        fnstsw ax
        cv_00536300_005364f9:
        sahf
        cv_00536300_005364fa:
        jbe cv_00536300_005364fe
        cv_00536300_005364fc:
        fst st(1)
        cv_00536300_005364fe:
        fxch st(2)
        cv_00536300_00536500:
        fstp st(2)
        cv_00536300_00536502:
        faddp st(2), st(0)
        cv_00536300_00536504:
        fxch st(1)
        cv_00536300_00536506:
        fstp dword ptr [edx + 0c0h]
        cv_00536300_0053650c:
        fld dword ptr [edx + 0c4h]
        cv_00536300_00536512:
        fld dword ptr [edx + 0d0h]
        cv_00536300_00536518:
        fsub st(0), st(1)
        cv_00536300_0053651a:
        fld dword ptr [edx + 0e8h]
        cv_00536300_00536520:
        fmul st(0), st(4)
        cv_00536300_00536522:
        fcom st(3)
        cv_00536300_00536524:
        fnstsw ax
        cv_00536300_00536526:
        sahf
        cv_00536300_00536527:
        jbe cv_00536300_00536536
        cv_00536300_00536529:
        fcom st(1)
        cv_00536300_0053652b:
        fnstsw ax
        cv_00536300_0053652d:
        sahf
        cv_00536300_0053652e:
        jbe cv_00536300_0053654a
        cv_00536300_00536530:
        fstp st(0)
        cv_00536300_00536532:
        fld st(0)
        cv_00536300_00536534:
        jmp cv_00536300_0053654a
        cv_00536300_00536536:
        fcom st(3)
        cv_00536300_00536538:
        fnstsw ax
        cv_00536300_0053653a:
        sahf
        cv_00536300_0053653b:
        jae cv_00536300_0053654a
        cv_00536300_0053653d:
        fcom st(1)
        cv_00536300_0053653f:
        fnstsw ax
        cv_00536300_00536541:
        sahf
        cv_00536300_00536542:
        fxch st(1)
        cv_00536300_00536544:
        jae cv_00536300_00536548
        cv_00536300_00536546:
        fst st(1)
        cv_00536300_00536548:
        fxch st(1)
        cv_00536300_0053654a:
        fstp st(1)
        cv_00536300_0053654c:
        faddp st(1), st(0)
        cv_00536300_0053654e:
        fstp dword ptr [edx + 0c4h]
        cv_00536300_00536554:
        fld dword ptr [edx + 0c8h]
        cv_00536300_0053655a:
        fld dword ptr [edx + 0d4h]
        cv_00536300_00536560:
        fsub st(0), st(1)
        cv_00536300_00536562:
        fld dword ptr [edx + 0ech]
        cv_00536300_00536568:
        fmul st(0), st(4)
        cv_00536300_0053656a:
        fcom st(3)
        cv_00536300_0053656c:
        fnstsw ax
        cv_00536300_0053656e:
        sahf
        cv_00536300_0053656f:
        jbe cv_00536300_0053657e
        cv_00536300_00536571:
        fcom st(1)
        cv_00536300_00536573:
        fnstsw ax
        cv_00536300_00536575:
        sahf
        cv_00536300_00536576:
        jbe cv_00536300_00536592
        cv_00536300_00536578:
        fstp st(0)
        cv_00536300_0053657a:
        fld st(0)
        cv_00536300_0053657c:
        jmp cv_00536300_00536592
        cv_00536300_0053657e:
        fcom st(3)
        cv_00536300_00536580:
        fnstsw ax
        cv_00536300_00536582:
        sahf
        cv_00536300_00536583:
        jae cv_00536300_00536592
        cv_00536300_00536585:
        fcom st(1)
        cv_00536300_00536587:
        fnstsw ax
        cv_00536300_00536589:
        sahf
        cv_00536300_0053658a:
        fxch st(1)
        cv_00536300_0053658c:
        jae cv_00536300_00536590
        cv_00536300_0053658e:
        fst st(1)
        cv_00536300_00536590:
        fxch st(1)
        cv_00536300_00536592:
        fstp st(1)
        cv_00536300_00536594:
        faddp st(1), st(0)
        cv_00536300_00536596:
        fstp dword ptr [edx + 0c8h]
        cv_00536300_0053659c:
        fld dword ptr [edx + 084h]
        cv_00536300_005365a2:
        fld dword ptr [edx + 090h]
        cv_00536300_005365a8:
        fsub st(0), st(1)
        cv_00536300_005365aa:
        fld dword ptr [edx + 09ch]
        cv_00536300_005365b0:
        fmul st(0), st(4)
        cv_00536300_005365b2:
        fcom st(3)
        cv_00536300_005365b4:
        fnstsw ax
        cv_00536300_005365b6:
        sahf
        cv_00536300_005365b7:
        jbe cv_00536300_005365c6
        cv_00536300_005365b9:
        fcom st(1)
        cv_00536300_005365bb:
        fnstsw ax
        cv_00536300_005365bd:
        sahf
        cv_00536300_005365be:
        jbe cv_00536300_005365da
        cv_00536300_005365c0:
        fstp st(0)
        cv_00536300_005365c2:
        fld st(0)
        cv_00536300_005365c4:
        jmp cv_00536300_005365da
        cv_00536300_005365c6:
        fcom st(3)
        cv_00536300_005365c8:
        fnstsw ax
        cv_00536300_005365ca:
        sahf
        cv_00536300_005365cb:
        jae cv_00536300_005365da
        cv_00536300_005365cd:
        fcom st(1)
        cv_00536300_005365cf:
        fnstsw ax
        cv_00536300_005365d1:
        sahf
        cv_00536300_005365d2:
        fxch st(1)
        cv_00536300_005365d4:
        jae cv_00536300_005365d8
        cv_00536300_005365d6:
        fst st(1)
        cv_00536300_005365d8:
        fxch st(1)
        cv_00536300_005365da:
        fstp st(1)
        cv_00536300_005365dc:
        faddp st(1), st(0)
        cv_00536300_005365de:
        fstp dword ptr [edx + 084h]
        cv_00536300_005365e4:
        fld dword ptr [edx + 088h]
        cv_00536300_005365ea:
        fld dword ptr [edx + 094h]
        cv_00536300_005365f0:
        fsub st(0), st(1)
        cv_00536300_005365f2:
        fld dword ptr [edx + 0a0h]
        cv_00536300_005365f8:
        fmul st(0), st(4)
        cv_00536300_005365fa:
        fcom st(3)
        cv_00536300_005365fc:
        fnstsw ax
        cv_00536300_005365fe:
        sahf
        cv_00536300_005365ff:
        jbe cv_00536300_0053660e
        cv_00536300_00536601:
        fcom st(1)
        cv_00536300_00536603:
        fnstsw ax
        cv_00536300_00536605:
        sahf
        cv_00536300_00536606:
        jbe cv_00536300_00536622
        cv_00536300_00536608:
        fstp st(0)
        cv_00536300_0053660a:
        fld st(0)
        cv_00536300_0053660c:
        jmp cv_00536300_00536622
        cv_00536300_0053660e:
        fcom st(3)
        cv_00536300_00536610:
        fnstsw ax
        cv_00536300_00536612:
        sahf
        cv_00536300_00536613:
        jae cv_00536300_00536622
        cv_00536300_00536615:
        fcom st(1)
        cv_00536300_00536617:
        fnstsw ax
        cv_00536300_00536619:
        sahf
        cv_00536300_0053661a:
        fxch st(1)
        cv_00536300_0053661c:
        jae cv_00536300_00536620
        cv_00536300_0053661e:
        fst st(1)
        cv_00536300_00536620:
        fxch st(1)
        cv_00536300_00536622:
        fstp st(1)
        cv_00536300_00536624:
        faddp st(1), st(0)
        cv_00536300_00536626:
        fstp dword ptr [edx + 088h]
        cv_00536300_0053662c:
        fld dword ptr [edx + 08ch]
        cv_00536300_00536632:
        fld dword ptr [edx + 098h]
        cv_00536300_00536638:
        fsub st(0), st(1)
        cv_00536300_0053663a:
        fld dword ptr [edx + 0a4h]
        cv_00536300_00536640:
        fmul st(0), st(4)
        cv_00536300_00536642:
        fcom st(3)
        cv_00536300_00536644:
        fnstsw ax
        cv_00536300_00536646:
        sahf
        cv_00536300_00536647:
        jbe cv_00536300_00536656
        cv_00536300_00536649:
        fcom st(1)
        cv_00536300_0053664b:
        fnstsw ax
        cv_00536300_0053664d:
        sahf
        cv_00536300_0053664e:
        jbe cv_00536300_0053666a
        cv_00536300_00536650:
        fstp st(0)
        cv_00536300_00536652:
        fld st(0)
        cv_00536300_00536654:
        jmp cv_00536300_0053666a
        cv_00536300_00536656:
        fcom st(3)
        cv_00536300_00536658:
        fnstsw ax
        cv_00536300_0053665a:
        sahf
        cv_00536300_0053665b:
        jae cv_00536300_0053666a
        cv_00536300_0053665d:
        fcom st(1)
        cv_00536300_0053665f:
        fnstsw ax
        cv_00536300_00536661:
        sahf
        cv_00536300_00536662:
        fxch st(1)
        cv_00536300_00536664:
        jae cv_00536300_00536668
        cv_00536300_00536666:
        fst st(1)
        cv_00536300_00536668:
        fxch st(1)
        cv_00536300_0053666a:
        fstp st(1)
        cv_00536300_0053666c:
        faddp st(1), st(0)
        cv_00536300_0053666e:
        fstp dword ptr [edx + 08ch]
        cv_00536300_00536674:
        fld dword ptr [edx + 0e0h]
        cv_00536300_0053667a:
        fmulp st(2), st(0)
        cv_00536300_0053667c:
        fcom st(1)
        cv_00536300_0053667e:
        fnstsw ax
        cv_00536300_00536680:
        sahf
        cv_00536300_00536681:
        jae cv_00536300_0053669e
        cv_00536300_00536683:
        fld dword ptr [edx + 0dch]
        cv_00536300_00536689:
        fld dword ptr [edx + 0d8h]
        cv_00536300_0053668f:
        fsub st(1), st(0)
        cv_00536300_00536691:
        fxch st(3)
        cv_00536300_00536693:
        fcom st(1)
        cv_00536300_00536695:
        fnstsw ax
        cv_00536300_00536697:
        sahf
        cv_00536300_00536698:
        jbe cv_00536300_005366f7
        cv_00536300_0053669a:
        fstp st(0)
        cv_00536300_0053669c:
        jmp cv_00536300_005366c0
        cv_00536300_0053669e:
        fld dword ptr [edx + 0d8h]
        cv_00536300_005366a4:
        fxch st(2)
        cv_00536300_005366a6:
        fcom st(1)
        cv_00536300_005366a8:
        fnstsw ax
        cv_00536300_005366aa:
        sahf
        cv_00536300_005366ab:
        jae cv_00536300_005366c0
        cv_00536300_005366ad:
        fld dword ptr [edx + 0dch]
        cv_00536300_005366b3:
        fsub st(0), st(3)
        cv_00536300_005366b5:
        fcom st(1)
        cv_00536300_005366b7:
        fnstsw ax
        cv_00536300_005366b9:
        sahf
        cv_00536300_005366ba:
        jbe cv_00536300_005366be
        cv_00536300_005366bc:
        fst st(1)
        cv_00536300_005366be:
        fstp st(0)
        cv_00536300_005366c0:
        fcom st(1)
        cv_00536300_005366c2:
        fxch st(1)
        cv_00536300_005366c4:
        fstp st(0)
        cv_00536300_005366c6:
        fnstsw ax
        cv_00536300_005366c8:
        sahf
        cv_00536300_005366c9:
        jne cv_00536300_005366d3
        cv_00536300_005366cb:
        xor eax, eax
        cv_00536300_005366cd:
        mov dword ptr [edx + 0e0h], eax
        cv_00536300_005366d3:
        faddp st(1), st(0)
        cv_00536300_005366d5:
        fstp dword ptr [edx + 0d8h]
        cv_00536300_005366db:
        add esp, 018h
        cv_00536300_005366de:
        ret 4
        cv_00536300_005366e1:
        fstp st(0)
        cv_00536300_005366e3:
        add esp, 018h
        cv_00536300_005366e6:
        ret 4
        cv_00536300_005366e9:
        fstp st(3)
        cv_00536300_005366eb:
        jmp cv_00536300_005363c4
        cv_00536300_005366f0:
        fstp st(1)
        cv_00536300_005366f2:
        jmp cv_00536300_005363e8
        cv_00536300_005366f7:
        fstp st(2)
        cv_00536300_005366f9:
        fstp st(0)
        cv_00536300_005366fb:
        jmp cv_00536300_005366d3
    }
}

__declspec(naked) void __stdcall velocityKernel(float) {
    __asm {
        cv_00536700_00536700:
        sub esp, 034h
        cv_00536700_00536703:
        mov edx, viewerCell
        mov edx, dword ptr [edx]
        cv_00536700_00536709:
        fld dword ptr [esp + 038h]
        cv_00536700_0053670d:
        test edx, edx
        cv_00536700_0053670f:
        je cv_00536700_00536c46
        cv_00536700_00536715:
        mov ecx, dword ptr [edx + 074h]
        cv_00536700_00536718:
        mov dword ptr [esp], ecx
        cv_00536700_0053671b:
        mov eax, dword ptr [edx + 078h]
        cv_00536700_0053671e:
        mov dword ptr [esp + 4], eax
        cv_00536700_00536722:
        mov eax, dword ptr [edx + 06ch]
        cv_00536700_00536725:
        mov dword ptr [esp + 8], eax
        cv_00536700_00536729:
        mov eax, dword ptr [edx + 070h]
        cv_00536700_0053672c:
        mov dword ptr [esp + 0ch], eax
        cv_00536700_00536730:
        mov eax, dword ptr [edx + 07ch]
        cv_00536700_00536733:
        mov dword ptr [esp + 010h], eax
        cv_00536700_00536737:
        mov eax, dword ptr [edx + 080h]
        cv_00536700_0053673d:
        mov dword ptr [esp + 014h], eax
        cv_00536700_00536741:
        fld dword ptr cv_data_008fc660
        cv_00536700_00536747:
        fcom st(1)
        cv_00536700_00536749:
        fnstsw ax
        cv_00536700_0053674b:
        sahf
        cv_00536700_0053674c:
        jb cv_00536700_0053697a
        cv_00536700_00536752:
        fstp st(1)
        cv_00536700_00536754:
        mov ecx, dword ptr [edx + 054h]
        cv_00536700_00536757:
        mov eax, dword ptr [edx + 058h]
        cv_00536700_0053675a:
        mov dword ptr [edx + 048h], ecx
        cv_00536700_0053675d:
        mov dword ptr [edx + 04ch], eax
        cv_00536700_00536760:
        mov eax, dword ptr [edx + 05ch]
        cv_00536700_00536763:
        mov dword ptr [edx + 050h], eax
        cv_00536700_00536766:
        fld dword ptr [edx + 0dch]
        cv_00536700_0053676c:
        fcomp dword ptr [edx + 0d8h]
        cv_00536700_00536772:
        fnstsw ax
        cv_00536700_00536774:
        sahf
        cv_00536700_00536775:
        jae cv_00536700_00536783
        cv_00536700_00536777:
        mov dword ptr [edx + 0e0h], 0c0a00000h
        cv_00536700_00536781:
        jmp cv_00536700_0053678e
        cv_00536700_00536783:
        mov eax, 040a00000h
        cv_00536700_00536788:
        mov dword ptr [edx + 0e0h], eax
        cv_00536700_0053678e:
        fld dword ptr [edx + 0cch]
        cv_00536700_00536794:
        fsub dword ptr [edx + 0c0h]
        cv_00536700_0053679a:
        fld dword ptr [edx + 0d0h]
        cv_00536700_005367a0:
        fld st(1)
        cv_00536700_005367a2:
        fmul st(0), st(0)
        cv_00536700_005367a4:
        fxch st(1)
        cv_00536700_005367a6:
        fsub dword ptr [edx + 0c4h]
        cv_00536700_005367ac:
        fld st(0)
        cv_00536700_005367ae:
        fmul st(0), st(0)
        cv_00536700_005367b0:
        fld dword ptr [edx + 0d4h]
        cv_00536700_005367b6:
        fxch st(1)
        cv_00536700_005367b8:
        faddp st(3), st(0)
        cv_00536700_005367ba:
        fsub dword ptr [edx + 0c8h]
        cv_00536700_005367c0:
        fld st(0)
        cv_00536700_005367c2:
        fmul st(0), st(0)
        cv_00536700_005367c4:
        faddp st(3), st(0)
        cv_00536700_005367c6:
        fxch st(2)
        cv_00536700_005367c8:
        fsqrt
        cv_00536700_005367ca:
        fcom st(4)
        cv_00536700_005367cc:
        fnstsw ax
        cv_00536700_005367ce:
        sahf
        cv_00536700_005367cf:
        je cv_00536700_00536c25
        cv_00536700_005367d5:
        fdiv st(3), st(0)
        cv_00536700_005367d7:
        fdiv st(1), st(0)
        cv_00536700_005367d9:
        fdivp st(2), st(0)
        cv_00536700_005367db:
        fld dword ptr cv_data_008fc668
        cv_00536700_005367e1:
        fmul st(3), st(0)
        cv_00536700_005367e3:
        fmul st(1), st(0)
        cv_00536700_005367e5:
        fmul st(2), st(0)
        cv_00536700_005367e7:
        fxch st(3)
        cv_00536700_005367e9:
        fstp dword ptr [edx + 0e4h]
        cv_00536700_005367ef:
        fstp dword ptr [edx + 0e8h]
        cv_00536700_005367f5:
        fstp dword ptr [edx + 0ech]
        cv_00536700_005367fb:
        fld dword ptr [edx + 090h]
        cv_00536700_00536801:
        fsub dword ptr [edx + 084h]
        cv_00536700_00536807:
        fld dword ptr [edx + 094h]
        cv_00536700_0053680d:
        fld st(1)
        cv_00536700_0053680f:
        fmul st(0), st(0)
        cv_00536700_00536811:
        fxch st(1)
        cv_00536700_00536813:
        fsub dword ptr [edx + 088h]
        cv_00536700_00536819:
        fld st(0)
        cv_00536700_0053681b:
        fmul st(0), st(0)
        cv_00536700_0053681d:
        fld dword ptr [edx + 098h]
        cv_00536700_00536823:
        fxch st(1)
        cv_00536700_00536825:
        faddp st(3), st(0)
        cv_00536700_00536827:
        fsub dword ptr [edx + 08ch]
        cv_00536700_0053682d:
        fld st(0)
        cv_00536700_0053682f:
        fmul st(0), st(0)
        cv_00536700_00536831:
        faddp st(3), st(0)
        cv_00536700_00536833:
        fxch st(2)
        cv_00536700_00536835:
        fsqrt
        cv_00536700_00536837:
        fcom st(5)
        cv_00536700_00536839:
        fnstsw ax
        cv_00536700_0053683b:
        sahf
        cv_00536700_0053683c:
        je cv_00536700_00536c04
        cv_00536700_00536842:
        fdiv st(3), st(0)
        cv_00536700_00536844:
        fdiv st(1), st(0)
        cv_00536700_00536846:
        fdivp st(2), st(0)
        cv_00536700_00536848:
        fxch st(2)
        cv_00536700_0053684a:
        fmul st(0), st(3)
        cv_00536700_0053684c:
        fxch st(2)
        cv_00536700_0053684e:
        fmul st(0), st(3)
        cv_00536700_00536850:
        fxch st(1)
        cv_00536700_00536852:
        fmul st(0), st(3)
        cv_00536700_00536854:
        fxch st(2)
        cv_00536700_00536856:
        fstp dword ptr [edx + 09ch]
        cv_00536700_0053685c:
        fstp dword ptr [edx + 0a0h]
        cv_00536700_00536862:
        fstp dword ptr [edx + 0a4h]
        cv_00536700_00536868:
        fld dword ptr [edx + 0a8h]
        cv_00536700_0053686e:
        fsub dword ptr [esp]
        cv_00536700_00536871:
        fld st(0)
        cv_00536700_00536873:
        fmul st(0), st(0)
        cv_00536700_00536875:
        fld dword ptr [edx + 0ach]
        cv_00536700_0053687b:
        fsub dword ptr [esp + 4]
        cv_00536700_0053687f:
        fld st(0)
        cv_00536700_00536881:
        fmul st(0), st(0)
        cv_00536700_00536883:
        faddp st(2), st(0)
        cv_00536700_00536885:
        fxch st(1)
        cv_00536700_00536887:
        fsqrt
        cv_00536700_00536889:
        fcom st(4)
        cv_00536700_0053688b:
        fnstsw ax
        cv_00536700_0053688d:
        sahf
        cv_00536700_0053688e:
        je cv_00536700_00536bed
        cv_00536700_00536894:
        fdiv st(2), st(0)
        cv_00536700_00536896:
        fdivp st(1), st(0)
        cv_00536700_00536898:
        fxch st(1)
        cv_00536700_0053689a:
        fmul st(0), st(2)
        cv_00536700_0053689c:
        fxch st(1)
        cv_00536700_0053689e:
        fmul st(0), st(2)
        cv_00536700_005368a0:
        fxch st(1)
        cv_00536700_005368a2:
        fstp dword ptr [esp + 02ch]
        cv_00536700_005368a6:
        mov ecx, dword ptr [esp + 02ch]
        cv_00536700_005368aa:
        fstp dword ptr [esp + 030h]
        cv_00536700_005368ae:
        mov eax, dword ptr [esp + 030h]
        cv_00536700_005368b2:
        mov dword ptr [edx + 0f0h], ecx
        cv_00536700_005368b8:
        mov dword ptr [edx + 0f4h], eax
        cv_00536700_005368be:
        fld dword ptr [edx + 0b0h]
        cv_00536700_005368c4:
        fsub dword ptr [esp + 8]
        cv_00536700_005368c8:
        fld dword ptr [edx + 0b4h]
        cv_00536700_005368ce:
        fld st(1)
        cv_00536700_005368d0:
        fmul st(0), st(0)
        cv_00536700_005368d2:
        fxch st(1)
        cv_00536700_005368d4:
        fsub dword ptr [esp + 0ch]
        cv_00536700_005368d8:
        fld st(0)
        cv_00536700_005368da:
        fmul st(0), st(0)
        cv_00536700_005368dc:
        faddp st(2), st(0)
        cv_00536700_005368de:
        fxch st(1)
        cv_00536700_005368e0:
        fsqrt
        cv_00536700_005368e2:
        fcom st(4)
        cv_00536700_005368e4:
        fnstsw ax
        cv_00536700_005368e6:
        sahf
        cv_00536700_005368e7:
        je cv_00536700_00536bd6
        cv_00536700_005368ed:
        fdiv st(2), st(0)
        cv_00536700_005368ef:
        fdivp st(1), st(0)
        cv_00536700_005368f1:
        fxch st(1)
        cv_00536700_005368f3:
        fmul st(0), st(2)
        cv_00536700_005368f5:
        fxch st(1)
        cv_00536700_005368f7:
        fmul st(0), st(2)
        cv_00536700_005368f9:
        fxch st(1)
        cv_00536700_005368fb:
        fstp dword ptr [esp + 02ch]
        cv_00536700_005368ff:
        mov ecx, dword ptr [esp + 02ch]
        cv_00536700_00536903:
        fstp dword ptr [esp + 030h]
        cv_00536700_00536907:
        mov eax, dword ptr [esp + 030h]
        cv_00536700_0053690b:
        mov dword ptr [edx + 0f8h], ecx
        cv_00536700_00536911:
        mov dword ptr [edx + 0fch], eax
        cv_00536700_00536917:
        fld dword ptr [edx + 0b8h]
        cv_00536700_0053691d:
        fsub dword ptr [esp + 010h]
        cv_00536700_00536921:
        fld dword ptr [edx + 0bch]
        cv_00536700_00536927:
        fld st(1)
        cv_00536700_00536929:
        fmul st(0), st(0)
        cv_00536700_0053692b:
        fxch st(1)
        cv_00536700_0053692d:
        fsub dword ptr [esp + 014h]
        cv_00536700_00536931:
        fld st(0)
        cv_00536700_00536933:
        fmul st(0), st(0)
        cv_00536700_00536935:
        faddp st(2), st(0)
        cv_00536700_00536937:
        fxch st(1)
        cv_00536700_00536939:
        fsqrt
        cv_00536700_0053693b:
        fcom st(4)
        cv_00536700_0053693d:
        fnstsw ax
        cv_00536700_0053693f:
        sahf
        cv_00536700_00536940:
        je cv_00536700_00536bc3
        cv_00536700_00536946:
        fstp st(4)
        cv_00536700_00536948:
        fxch st(1)
        cv_00536700_0053694a:
        fdiv st(0), st(3)
        cv_00536700_0053694c:
        fxch st(3)
        cv_00536700_0053694e:
        fdivp st(1), st(0)
        cv_00536700_00536950:
        fxch st(1)
        cv_00536700_00536952:
        fmul st(2), st(0)
        cv_00536700_00536954:
        fmulp st(1), st(0)
        cv_00536700_00536956:
        fxch st(1)
        cv_00536700_00536958:
        fstp dword ptr [esp + 02ch]
        cv_00536700_0053695c:
        mov eax, dword ptr [esp + 02ch]
        cv_00536700_00536960:
        fstp dword ptr [esp + 030h]
        cv_00536700_00536964:
        mov ecx, dword ptr [esp + 030h]
        cv_00536700_00536968:
        mov dword ptr [edx + 0100h], eax
        cv_00536700_0053696e:
        mov dword ptr [edx + 0104h], ecx
        cv_00536700_00536974:
        add esp, 034h
        cv_00536700_00536977:
        ret 4
        cv_00536700_0053697a:
        fstp st(0)
        cv_00536700_0053697c:
        fld dword ptr [edx + 03ch]
        cv_00536700_0053697f:
        fsub dword ptr [edx]
        cv_00536700_00536981:
        fld dword ptr [edx + 040h]
        cv_00536700_00536984:
        fsub dword ptr [edx + 4]
        cv_00536700_00536987:
        fld dword ptr [edx + 044h]
        cv_00536700_0053698a:
        fsub dword ptr [edx + 8]
        cv_00536700_0053698d:
        fxch st(2)
        cv_00536700_0053698f:
        fst dword ptr [esp + 018h]
        cv_00536700_00536993:
        fxch st(1)
        cv_00536700_00536995:
        fstp dword ptr [esp + 01ch]
        cv_00536700_00536999:
        fxch st(1)
        cv_00536700_0053699b:
        fstp dword ptr [esp + 020h]
        cv_00536700_0053699f:
        fld dword ptr cv_data_008fc66c
        cv_00536700_005369a5:
        fcom st(1)
        cv_00536700_005369a7:
        fnstsw ax
        cv_00536700_005369a9:
        sahf
        cv_00536700_005369aa:
        jae cv_00536700_005369c1
        cv_00536700_005369ac:
        fld dword ptr cv_data_008fc670
        cv_00536700_005369b2:
        fadd st(2), st(0)
        cv_00536700_005369b4:
        fxch st(2)
        cv_00536700_005369b6:
        fcom st(1)
        cv_00536700_005369b8:
        fnstsw ax
        cv_00536700_005369ba:
        sahf
        cv_00536700_005369bb:
        fxch st(2)
        cv_00536700_005369bd:
        ja cv_00536700_005369b2
        cv_00536700_005369bf:
        fstp st(0)
        cv_00536700_005369c1:
        fld dword ptr cv_data_008fc674
        cv_00536700_005369c7:
        fcom st(2)
        cv_00536700_005369c9:
        fnstsw ax
        cv_00536700_005369cb:
        sahf
        cv_00536700_005369cc:
        jbe cv_00536700_005369e3
        cv_00536700_005369ce:
        fld dword ptr cv_data_008fc678
        cv_00536700_005369d4:
        fadd st(3), st(0)
        cv_00536700_005369d6:
        fxch st(3)
        cv_00536700_005369d8:
        fcom st(1)
        cv_00536700_005369da:
        fnstsw ax
        cv_00536700_005369dc:
        sahf
        cv_00536700_005369dd:
        fxch st(3)
        cv_00536700_005369df:
        jb cv_00536700_005369d4
        cv_00536700_005369e1:
        fstp st(0)
        cv_00536700_005369e3:
        fxch st(2)
        cv_00536700_005369e5:
        fabs
        cv_00536700_005369e7:
        fdiv st(0), st(3)
        cv_00536700_005369e9:
        fstp dword ptr [edx + 048h]
        cv_00536700_005369ec:
        fld dword ptr [esp + 01ch]
        cv_00536700_005369f0:
        fcom st(1)
        cv_00536700_005369f2:
        fnstsw ax
        cv_00536700_005369f4:
        sahf
        cv_00536700_005369f5:
        jbe cv_00536700_00536a0c
        cv_00536700_005369f7:
        fld dword ptr cv_data_008fc670
        cv_00536700_005369fd:
        fadd st(1), st(0)
        cv_00536700_005369ff:
        fxch st(1)
        cv_00536700_00536a01:
        fcom st(2)
        cv_00536700_00536a03:
        fnstsw ax
        cv_00536700_00536a05:
        sahf
        cv_00536700_00536a06:
        fxch st(1)
        cv_00536700_00536a08:
        ja cv_00536700_005369fd
        cv_00536700_00536a0a:
        fstp st(0)
        cv_00536700_00536a0c:
        fcom st(2)
        cv_00536700_00536a0e:
        fnstsw ax
        cv_00536700_00536a10:
        sahf
        cv_00536700_00536a11:
        jae cv_00536700_00536a28
        cv_00536700_00536a13:
        fld dword ptr cv_data_008fc678
        cv_00536700_00536a19:
        fadd st(1), st(0)
        cv_00536700_00536a1b:
        fxch st(1)
        cv_00536700_00536a1d:
        fcom st(3)
        cv_00536700_00536a1f:
        fnstsw ax
        cv_00536700_00536a21:
        sahf
        cv_00536700_00536a22:
        fxch st(1)
        cv_00536700_00536a24:
        jb cv_00536700_00536a19
        cv_00536700_00536a26:
        fstp st(0)
        cv_00536700_00536a28:
        fabs
        cv_00536700_00536a2a:
        fdiv st(0), st(3)
        cv_00536700_00536a2c:
        fstp dword ptr [edx + 04ch]
        cv_00536700_00536a2f:
        fld dword ptr [esp + 020h]
        cv_00536700_00536a33:
        fcom st(1)
        cv_00536700_00536a35:
        fnstsw ax
        cv_00536700_00536a37:
        sahf
        cv_00536700_00536a38:
        jbe cv_00536700_00536c4e
        cv_00536700_00536a3e:
        fld dword ptr cv_data_008fc670
        cv_00536700_00536a44:
        fadd st(1), st(0)
        cv_00536700_00536a46:
        fxch st(1)
        cv_00536700_00536a48:
        fcom st(2)
        cv_00536700_00536a4a:
        fnstsw ax
        cv_00536700_00536a4c:
        sahf
        cv_00536700_00536a4d:
        fxch st(1)
        cv_00536700_00536a4f:
        ja cv_00536700_00536a44
        cv_00536700_00536a51:
        fstp st(2)
        cv_00536700_00536a53:
        fstp st(1)
        cv_00536700_00536a55:
        fcom st(1)
        cv_00536700_00536a57:
        fnstsw ax
        cv_00536700_00536a59:
        sahf
        cv_00536700_00536a5a:
        jae cv_00536700_00536c55
        cv_00536700_00536a60:
        fld dword ptr cv_data_008fc678
        cv_00536700_00536a66:
        fadd st(1), st(0)
        cv_00536700_00536a68:
        fxch st(1)
        cv_00536700_00536a6a:
        fcom st(2)
        cv_00536700_00536a6c:
        fnstsw ax
        cv_00536700_00536a6e:
        sahf
        cv_00536700_00536a6f:
        fxch st(1)
        cv_00536700_00536a71:
        jb cv_00536700_00536a66
        cv_00536700_00536a73:
        fstp st(0)
        cv_00536700_00536a75:
        fstp st(1)
        cv_00536700_00536a77:
        fabs
        cv_00536700_00536a79:
        fdiv st(0), st(1)
        cv_00536700_00536a7b:
        fstp dword ptr [edx + 050h]
        cv_00536700_00536a7e:
        fld dword ptr [edx + 0dch]
        cv_00536700_00536a84:
        fsub dword ptr [edx + 0d8h]
        cv_00536700_00536a8a:
        fdiv st(0), st(1)
        cv_00536700_00536a8c:
        fstp dword ptr [edx + 0e0h]
        cv_00536700_00536a92:
        fld dword ptr [edx + 0cch]
        cv_00536700_00536a98:
        fsub dword ptr [edx + 0c0h]
        cv_00536700_00536a9e:
        fdiv st(0), st(1)
        cv_00536700_00536aa0:
        fld dword ptr [edx + 0d0h]
        cv_00536700_00536aa6:
        fsub dword ptr [edx + 0c4h]
        cv_00536700_00536aac:
        fld dword ptr [edx + 0d4h]
        cv_00536700_00536ab2:
        fxch st(1)
        cv_00536700_00536ab4:
        fdiv st(0), st(3)
        cv_00536700_00536ab6:
        fxch st(1)
        cv_00536700_00536ab8:
        fsub dword ptr [edx + 0c8h]
        cv_00536700_00536abe:
        fdiv st(0), st(3)
        cv_00536700_00536ac0:
        fxch st(2)
        cv_00536700_00536ac2:
        fstp dword ptr [edx + 0e4h]
        cv_00536700_00536ac8:
        fstp dword ptr [edx + 0e8h]
        cv_00536700_00536ace:
        fstp dword ptr [edx + 0ech]
        cv_00536700_00536ad4:
        fld dword ptr [edx + 090h]
        cv_00536700_00536ada:
        fsub dword ptr [edx + 084h]
        cv_00536700_00536ae0:
        fdiv st(0), st(1)
        cv_00536700_00536ae2:
        fld dword ptr [edx + 094h]
        cv_00536700_00536ae8:
        fsub dword ptr [edx + 088h]
        cv_00536700_00536aee:
        fld dword ptr [edx + 098h]
        cv_00536700_00536af4:
        fxch st(1)
        cv_00536700_00536af6:
        fdiv st(0), st(3)
        cv_00536700_00536af8:
        fxch st(1)
        cv_00536700_00536afa:
        fsub dword ptr [edx + 08ch]
        cv_00536700_00536b00:
        fdiv st(0), st(3)
        cv_00536700_00536b02:
        fxch st(2)
        cv_00536700_00536b04:
        fstp dword ptr [edx + 09ch]
        cv_00536700_00536b0a:
        fstp dword ptr [edx + 0a0h]
        cv_00536700_00536b10:
        fstp dword ptr [edx + 0a4h]
        cv_00536700_00536b16:
        fld dword ptr [edx + 0a8h]
        cv_00536700_00536b1c:
        fsub dword ptr [esp]
        cv_00536700_00536b1f:
        fdiv st(0), st(1)
        cv_00536700_00536b21:
        fld dword ptr [edx + 0ach]
        cv_00536700_00536b27:
        fsub dword ptr [esp + 4]
        cv_00536700_00536b2b:
        fdiv st(0), st(2)
        cv_00536700_00536b2d:
        fxch st(1)
        cv_00536700_00536b2f:
        fstp dword ptr [esp + 024h]
        cv_00536700_00536b33:
        fstp dword ptr [esp + 028h]
        cv_00536700_00536b37:
        mov eax, dword ptr [esp + 024h]
        cv_00536700_00536b3b:
        mov ecx, dword ptr [esp + 028h]
        cv_00536700_00536b3f:
        mov dword ptr [edx + 0f0h], eax
        cv_00536700_00536b45:
        mov dword ptr [edx + 0f4h], ecx
        cv_00536700_00536b4b:
        fld dword ptr [edx + 0b0h]
        cv_00536700_00536b51:
        fsub dword ptr [esp + 8]
        cv_00536700_00536b55:
        fld dword ptr [edx + 0b4h]
        cv_00536700_00536b5b:
        fxch st(1)
        cv_00536700_00536b5d:
        fdiv st(0), st(2)
        cv_00536700_00536b5f:
        fxch st(1)
        cv_00536700_00536b61:
        fsub dword ptr [esp + 0ch]
        cv_00536700_00536b65:
        fdiv st(0), st(2)
        cv_00536700_00536b67:
        fxch st(1)
        cv_00536700_00536b69:
        fstp dword ptr [esp + 024h]
        cv_00536700_00536b6d:
        mov eax, dword ptr [esp + 024h]
        cv_00536700_00536b71:
        fstp dword ptr [esp + 028h]
        cv_00536700_00536b75:
        mov dword ptr [edx + 0f8h], eax
        cv_00536700_00536b7b:
        mov eax, dword ptr [esp + 028h]
        cv_00536700_00536b7f:
        mov dword ptr [edx + 0fch], eax
        cv_00536700_00536b85:
        fld dword ptr [edx + 0b8h]
        cv_00536700_00536b8b:
        fsub dword ptr [esp + 010h]
        cv_00536700_00536b8f:
        fld dword ptr [edx + 0bch]
        cv_00536700_00536b95:
        fxch st(1)
        cv_00536700_00536b97:
        fdiv st(0), st(2)
        cv_00536700_00536b99:
        fxch st(1)
        cv_00536700_00536b9b:
        fsub dword ptr [esp + 014h]
        cv_00536700_00536b9f:
        fdivrp st(2), st(0)
        cv_00536700_00536ba1:
        fstp dword ptr [esp + 024h]
        cv_00536700_00536ba5:
        mov eax, dword ptr [esp + 024h]
        cv_00536700_00536ba9:
        fstp dword ptr [esp + 028h]
        cv_00536700_00536bad:
        mov dword ptr [edx + 0100h], eax
        cv_00536700_00536bb3:
        mov eax, dword ptr [esp + 028h]
        cv_00536700_00536bb7:
        mov dword ptr [edx + 0104h], eax
        cv_00536700_00536bbd:
        add esp, 034h
        cv_00536700_00536bc0:
        ret 4
        cv_00536700_00536bc3:
        fstp st(1)
        cv_00536700_00536bc5:
        fstp st(0)
        cv_00536700_00536bc7:
        fstp st(0)
        cv_00536700_00536bc9:
        fld dword ptr cv_data_008fc660
        cv_00536700_00536bcf:
        fxch st(2)
        cv_00536700_00536bd1:
        jmp cv_00536700_00536950
        cv_00536700_00536bd6:
        fstp st(0)
        cv_00536700_00536bd8:
        fstp st(1)
        cv_00536700_00536bda:
        fstp st(0)
        cv_00536700_00536bdc:
        fld dword ptr cv_data_008fc660
        cv_00536700_00536be2:
        fld dword ptr cv_data_008fc660
        cv_00536700_00536be8:
        jmp cv_00536700_005368f1
        cv_00536700_00536bed:
        fstp st(0)
        cv_00536700_00536bef:
        fstp st(1)
        cv_00536700_00536bf1:
        fstp st(0)
        cv_00536700_00536bf3:
        fld dword ptr cv_data_008fc660
        cv_00536700_00536bf9:
        fld dword ptr cv_data_008fc660
        cv_00536700_00536bff:
        jmp cv_00536700_00536898
        cv_00536700_00536c04:
        fstp st(0)
        cv_00536700_00536c06:
        fstp st(0)
        cv_00536700_00536c08:
        fstp st(1)
        cv_00536700_00536c0a:
        fstp st(0)
        cv_00536700_00536c0c:
        fld dword ptr cv_data_008fc660
        cv_00536700_00536c12:
        fld dword ptr cv_data_008fc660
        cv_00536700_00536c18:
        fld dword ptr cv_data_008fc660
        cv_00536700_00536c1e:
        fxch st(1)
        cv_00536700_00536c20:
        jmp cv_00536700_00536848
        cv_00536700_00536c25:
        fstp st(0)
        cv_00536700_00536c27:
        fstp st(0)
        cv_00536700_00536c29:
        fstp st(1)
        cv_00536700_00536c2b:
        fstp st(0)
        cv_00536700_00536c2d:
        fld dword ptr cv_data_008fc660
        cv_00536700_00536c33:
        fld dword ptr cv_data_008fc660
        cv_00536700_00536c39:
        fld dword ptr cv_data_008fc660
        cv_00536700_00536c3f:
        fxch st(1)
        cv_00536700_00536c41:
        jmp cv_00536700_005367db
        cv_00536700_00536c46:
        fstp st(0)
        cv_00536700_00536c48:
        add esp, 034h
        cv_00536700_00536c4b:
        ret 4
        cv_00536700_00536c4e:
        fstp st(1)
        cv_00536700_00536c50:
        jmp cv_00536700_00536a55
        cv_00536700_00536c55:
        fstp st(1)
        cv_00536700_00536c57:
        jmp cv_00536700_00536a77
    }
}
