extern "C" {
void __cdecl lrcShaderMeshHandler00647da0();
void __cdecl lrcShaderMeshHandler00647e68();
void __cdecl lrcShaderMeshHandler00647fe0();
void __cdecl lrcShaderMeshHandler00648d08();
void __cdecl lrcShaderMeshHandler0064a754();
void __cdecl lrcShaderMeshHandler0064a7d4();
void __cdecl lrcShaderMeshHandler0064c1dc();
void __cdecl lrcShaderMeshHandler0064c2d4();
void __cdecl lrcShaderMeshHandler0064c4c4();
void __cdecl lrcShaderMeshHandler0069b148();
void __cdecl lrcShaderMeshHandler0069b4cc();
void __cdecl lrcShaderMeshHandler0069e288();
}
void meshNative00647d78();
void meshNative00647e68();
void meshNative00647fe0();
void meshNative0064c1dc();
void meshNative0064c2d4();
void meshNative0064c4a8();
void meshNative0064c4c4();
void meshNative0041b278();
void meshNative00647784();
void meshNative00647da0();
void meshNative00648d08();
void meshNative0064a754();
void meshNative0064a7d4();
void meshNative0069adc4();
void meshNative0069b148();
void meshNative0069cea8();
void meshNative0069d794();
void meshNative0069af88();
void meshNative0069b394();
void meshNative0069b4cc();
void meshNative0069e060();
void meshNative0069e288();
void meshNative0069e714();
void meshNative006471fc();
void meshNative0064dc38();
const NativeGameMeshVertexFactoryMethods meshDefaultFactoryMethods{
reinterpret_cast<decltype(NativeGameMeshVertexFactoryMethods::acquire)>(&meshNative0041b278)};
struct MeshChannelCollectorMethods { void (__thiscall* add)(void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t,std::int32_t,std::int32_t); };
const MeshChannelCollectorMethods meshChannelCollectorMethods{
reinterpret_cast<decltype(MeshChannelCollectorMethods::add)>(&meshNative00647784)};
const NativeGameMeshColorTransformMethods meshDefaultColorTransformMethods{
reinterpret_cast<decltype(NativeGameMeshColorTransformMethods::transform)>(&meshNative006471fc)};
alignas(8) const std::uint8_t meshData00903048[4] = {0x0,0x0,0x0,0x0};
alignas(8) const std::uint8_t meshData0090304c[4] = {0x0,0x0,0x80,0x3f};
alignas(8) const std::uint8_t meshData00903050[4] = {0x0,0x0,0x7f,0x43};
alignas(8) const std::uint8_t meshData00903054[4] = {0x0,0x0,0x80,0x46};
alignas(8) const std::uint8_t meshData00903058[4] = {0x0,0x0,0x0,0x46};
alignas(8) const std::uint8_t meshData0090305c[4] = {0x0,0x0,0x80,0x45};
alignas(8) const std::uint8_t meshData00903060[4] = {0x0,0x0,0x0,0x45};
alignas(8) const std::uint8_t meshData00903064[4] = {0x0,0x0,0x80,0x44};
alignas(8) const std::uint8_t meshData00903068[4] = {0x0,0x0,0x0,0x40};
alignas(8) const std::uint8_t meshData009043cc[4] = {0x0,0x0,0x0,0x0};
alignas(8) const std::uint8_t meshData009043ec[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0};
alignas(8) const std::uint8_t meshData009043f0[8] = {0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0};
alignas(8) const std::uint8_t meshData009bdd44[36] = {0x76,0x65,0x72,0x69,0x66,0x79,0x20,0x66,0x61,0x69,0x6c,0x65,0x64,0x20,0x69,0x6e,0x20,0x25,0x73,0x3a,0x25,0x69,0x2c,0x25,0x73,0x28,0x29,0x20,0x3a,0xa,0x22,0x25,0x73,0x22,0xa,0x0};
alignas(8) const std::uint8_t meshData009f2844[41] = {0x2e,0x2e,0x2f,0x2e,0x2e,0x5c,0x70,0x72,0x6f,0x67,0x2f,0x65,0x6e,0x67,0x69,0x6e,0x65,0x2f,0x53,0x68,0x61,0x64,0x65,0x72,0x73,0x5c,0x53,0x68,0x61,0x64,0x65,0x72,0x4d,0x65,0x73,0x68,0x2e,0x63,0x70,0x70,0x0};
alignas(8) const std::uint8_t meshData009f2870[23] = {0x75,0x6e,0x6b,0x6e,0x6f,0x77,0x6e,0x20,0x70,0x6f,0x73,0x20,0x63,0x68,0x61,0x6e,0x6e,0x65,0x6c,0x20,0x25,0x64,0x0};
alignas(8) const std::uint8_t meshData009f2888[24] = {0x75,0x6e,0x6b,0x6e,0x6f,0x77,0x6e,0x20,0x6e,0x6f,0x72,0x6d,0x20,0x63,0x68,0x61,0x6e,0x6e,0x65,0x6c,0x20,0x25,0x64,0x0};
alignas(8) const std::uint8_t meshData009f28a0[19] = {0x6e,0x6f,0x20,0x6e,0x6f,0x72,0x6d,0x61,0x6c,0x73,0x20,0x69,0x6e,0x20,0x6d,0x65,0x73,0x68,0x0};
alignas(8) const std::uint8_t meshData009f28b4[24] = {0x75,0x6e,0x6b,0x6e,0x6f,0x77,0x6e,0x20,0x76,0x63,0x6f,0x6c,0x20,0x63,0x68,0x61,0x6e,0x6e,0x65,0x6c,0x20,0x25,0x64,0x0};
alignas(8) const std::uint8_t meshData009f28cc[22] = {0x75,0x6e,0x6b,0x6e,0x6f,0x77,0x6e,0x20,0x74,0x63,0x20,0x63,0x68,0x61,0x6e,0x6e,0x65,0x6c,0x20,0x25,0x64,0x0};
alignas(8) const std::uint8_t meshData009f28e4[27] = {0x75,0x6e,0x6b,0x6e,0x6f,0x77,0x6e,0x20,0x73,0x68,0x61,0x64,0x65,0x72,0x20,0x63,0x68,0x61,0x6e,0x6e,0x65,0x6c,0x20,0x23,0x25,0x64,0x0};
alignas(8) const std::uint8_t meshData009f2980[22] = {0x53,0x68,0x61,0x64,0x65,0x72,0x4d,0x65,0x73,0x68,0x44,0x61,0x74,0x61,0x3a,0x3a,0x62,0x75,0x69,0x6c,0x64,0x0};
alignas(8) const std::uint8_t meshData009f2998[48] = {0x6d,0x2e,0x63,0x72,0x65,0x61,0x74,0x65,0x54,0x65,0x78,0x74,0x75,0x72,0x65,0x53,0x70,0x61,0x63,0x65,0x44,0x61,0x74,0x61,0x28,0x53,0x43,0x55,0x53,0x41,0x47,0x45,0x5f,0x45,0x58,0x54,0x52,0x41,0x2c,0x20,0x35,0x30,0x2c,0x20,0x35,0x31,0x29,0x0};
alignas(8) const std::uint8_t meshData009f29c8[22] = {0x6d,0x2e,0x73,0x6f,0x72,0x74,0x5f,0x66,0x61,0x63,0x65,0x73,0x5f,0x62,0x79,0x5f,0x6d,0x61,0x74,0x28,0x29,0x0};
alignas(8) const std::uint8_t meshData009f29e0[32] = {0x6d,0x2e,0x67,0x65,0x74,0x5f,0x76,0x65,0x72,0x74,0x32,0x66,0x61,0x63,0x65,0x6d,0x61,0x70,0x5f,0x66,0x61,0x73,0x74,0x28,0x66,0x32,0x76,0x6d,0x61,0x70,0x29,0x0};
alignas(8) const std::uint8_t meshData009f2ac0[49] = {0x75,0x6e,0x6b,0x6e,0x6f,0x77,0x6e,0x20,0x73,0x68,0x61,0x64,0x65,0x72,0x20,0x63,0x68,0x61,0x6e,0x6e,0x65,0x6c,0x20,0x23,0x25,0x64,0x20,0x28,0x76,0x62,0x75,0x3d,0x25,0x64,0x20,0x76,0x62,0x75,0x69,0x3d,0x25,0x64,0x20,0x74,0x3d,0x25,0x64,0x29,0x0};
alignas(8) const std::uint8_t meshData009f2af4[54] = {0x75,0x6e,0x6b,0x6e,0x6f,0x77,0x6e,0x20,0x73,0x68,0x61,0x64,0x65,0x72,0x20,0x63,0x68,0x61,0x6e,0x6e,0x65,0x6c,0x20,0x74,0x79,0x70,0x65,0x20,0x23,0x25,0x64,0x20,0x28,0x75,0x3d,0x25,0x64,0x20,0x76,0x62,0x75,0x3d,0x25,0x64,0x20,0x76,0x62,0x75,0x69,0x3d,0x25,0x64,0x29,0x0};
__declspec(naked) void meshNative00647d78() {
    __asm {
        //00647d78 8bc1
        mov eax, ecx
        //00647d7a 8b0d286a9b00
        mov ecx, dword ptr [defaultAllocator]
        //00647d80 33d2
        xor edx, edx
        //00647d82 895008
        mov dword ptr [eax + 8], edx
        //00647d85 895004
        mov dword ptr [eax + 4], edx
        //00647d88 8910
        mov dword ptr [eax], edx
        //00647d8a 89480c
        mov dword ptr [eax + 0ch], ecx
        //00647d8d 8b0d286a9b00
        mov ecx, dword ptr [defaultAllocator]
        //00647d93 895018
        mov dword ptr [eax + 018h], edx
        //00647d96 895014
        mov dword ptr [eax + 014h], edx
        //00647d99 895010
        mov dword ptr [eax + 010h], edx
        //00647d9c 89481c
        mov dword ptr [eax + 01ch], ecx
        //00647d9f c3
        ret
    }
}
__declspec(naked) void meshNative00647e68() {
    __asm {
        //00647e68 55
        push ebp
        //00647e69 8bec
        mov ebp, esp
        //00647e6b 6aff
        push -1
        //00647e6d 6888f88c00
        push offset lrcShaderMeshHandler00647e68
        //00647e72 64a100000000
        mov eax, dword ptr fs:[0]
        //00647e78 50
        push eax
        //00647e79 64892500000000
        mov dword ptr fs:[0], esp
        //00647e80 83ec28
        sub esp, 028h
        //00647e83 8965f0
        mov dword ptr [ebp - 010h], esp
        //00647e86 897ddc
        mov dword ptr [ebp - 024h], edi
        //00647e89 8975e0
        mov dword ptr [ebp - 020h], esi
        //00647e8c 895de4
        mov dword ptr [ebp - 01ch], ebx
        //00647e8f 894dd8
        mov dword ptr [ebp - 028h], ecx
        //00647e92 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //00647e99 c745fc01000000
        mov dword ptr [ebp - 4], 1
        //00647ea0 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //00647ea7 8b55d8
        mov edx, dword ptr [ebp - 028h]
        //00647eaa 33c0
        xor eax, eax
        //00647eac 837a1400
        cmp dword ptr [edx + 014h], 0
        //00647eb0 8955e8
        mov dword ptr [ebp - 018h], edx
        //00647eb3 8945ec
        mov dword ptr [ebp - 014h], eax
        //00647eb6 7e69
        jle mesh_647f21
        mesh_647eb8:
        //00647eb8 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00647ebb 8d1400
        lea edx, [eax + eax]
        //00647ebe 03d2
        add edx, edx
        //00647ec0 8d34d2
        lea esi, [edx + edx*8]
        //00647ec3 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //00647ec6 037118
        add esi, dword ptr [ecx + 018h]
        //00647ec9 8975d4
        mov dword ptr [ebp - 02ch], esi
        //00647ecc c745fc02000000
        mov dword ptr [ebp - 4], 2
        //00647ed3 c745fc03000000
        mov dword ptr [ebp - 4], 3
        //00647eda c745fc02000000
        mov dword ptr [ebp - 4], 2
        //00647ee1 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //00647ee4 8b4808
        mov ecx, dword ptr [eax + 8]
        //00647ee7 85c9
        test ecx, ecx
        //00647ee9 c7400800000000
        mov dword ptr [eax + 8], 0
        //00647ef0 7405
        je mesh_647ef7
        //00647ef2 e80d020400
        call meshReleaseReference
        mesh_647ef7:
        //00647ef7 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //00647efe 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //00647f01 8b08
        mov ecx, dword ptr [eax]
        //00647f03 85c9
        test ecx, ecx
        //00647f05 c70000000000
        mov dword ptr [eax], 0
        //00647f0b 7405
        je mesh_647f12
        //00647f0d e8f2010400
        call meshReleaseReference
        mesh_647f12:
        //00647f12 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00647f15 40
        inc eax
        //00647f16 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //00647f19 8945ec
        mov dword ptr [ebp - 014h], eax
        //00647f1c 3b4214
        cmp eax, dword ptr [edx + 014h]
        //00647f1f 7c97
        jl mesh_647eb8
        mesh_647f21:
        //00647f21 8bc2
        mov eax, edx
        //00647f23 8b5018
        mov edx, dword ptr [eax + 018h]
        //00647f26 85d2
        test edx, edx
        //00647f28 7409
        je mesh_647f33
        //00647f2a 8b481c
        mov ecx, dword ptr [eax + 01ch]
        //00647f2d 8b19
        mov ebx, dword ptr [ecx]
        //00647f2f 52
        push edx
        //00647f30 ff5324
        call dword ptr [ebx + 024h]
        mesh_647f33:
        //00647f33 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //00647f3a 8b55d8
        mov edx, dword ptr [ebp - 028h]
        //00647f3d 33c0
        xor eax, eax
        //00647f3f 837a0400
        cmp dword ptr [edx + 4], 0
        //00647f43 8955e8
        mov dword ptr [ebp - 018h], edx
        //00647f46 8945ec
        mov dword ptr [ebp - 014h], eax
        //00647f49 7e69
        jle mesh_647fb4
        mesh_647f4b:
        //00647f4b 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00647f4e 8d1400
        lea edx, [eax + eax]
        //00647f51 03d2
        add edx, edx
        //00647f53 8d34d2
        lea esi, [edx + edx*8]
        //00647f56 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //00647f59 037108
        add esi, dword ptr [ecx + 8]
        //00647f5c 8975cc
        mov dword ptr [ebp - 034h], esi
        //00647f5f c745fc04000000
        mov dword ptr [ebp - 4], 4
        //00647f66 c745fc05000000
        mov dword ptr [ebp - 4], 5
        //00647f6d c745fc04000000
        mov dword ptr [ebp - 4], 4
        //00647f74 8b45cc
        mov eax, dword ptr [ebp - 034h]
        //00647f77 8b4808
        mov ecx, dword ptr [eax + 8]
        //00647f7a 85c9
        test ecx, ecx
        //00647f7c c7400800000000
        mov dword ptr [eax + 8], 0
        //00647f83 7405
        je mesh_647f8a
        //00647f85 e87a010400
        call meshReleaseReference
        mesh_647f8a:
        //00647f8a c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //00647f91 8b45cc
        mov eax, dword ptr [ebp - 034h]
        //00647f94 8b08
        mov ecx, dword ptr [eax]
        //00647f96 85c9
        test ecx, ecx
        //00647f98 c70000000000
        mov dword ptr [eax], 0
        //00647f9e 7405
        je mesh_647fa5
        //00647fa0 e85f010400
        call meshReleaseReference
        mesh_647fa5:
        //00647fa5 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00647fa8 40
        inc eax
        //00647fa9 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //00647fac 8945ec
        mov dword ptr [ebp - 014h], eax
        //00647faf 3b4204
        cmp eax, dword ptr [edx + 4]
        //00647fb2 7c97
        jl mesh_647f4b
        mesh_647fb4:
        //00647fb4 8bc2
        mov eax, edx
        //00647fb6 8b5008
        mov edx, dword ptr [eax + 8]
        //00647fb9 85d2
        test edx, edx
        //00647fbb 7409
        je mesh_647fc6
        //00647fbd 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //00647fc0 8b19
        mov ebx, dword ptr [ecx]
        //00647fc2 52
        push edx
        //00647fc3 ff5324
        call dword ptr [ebx + 024h]
        mesh_647fc6:
        //00647fc6 8b7ddc
        mov edi, dword ptr [ebp - 024h]
        //00647fc9 8b75e0
        mov esi, dword ptr [ebp - 020h]
        //00647fcc 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        //00647fcf 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //00647fd2 64890d00000000
        mov dword ptr fs:[0], ecx
        //00647fd9 8be5
        mov esp, ebp
        //00647fdb 5d
        pop ebp
        //00647fdc c3
        ret
    }
}
__declspec(naked) void meshNative00647fe0() {
    __asm {
        //00647fe0 55
        push ebp
        //00647fe1 8bec
        mov ebp, esp
        //00647fe3 6aff
        push -1
        //00647fe5 6854fa8c00
        push offset lrcShaderMeshHandler00647fe0
        //00647fea 64a100000000
        mov eax, dword ptr fs:[0]
        //00647ff0 50
        push eax
        //00647ff1 64892500000000
        mov dword ptr fs:[0], esp
        //00647ff8 81ec1c010000
        sub esp, 011ch
        //00647ffe 8965f0
        mov dword ptr [ebp - 010h], esp
        //00648001 897db0
        mov dword ptr [ebp - 050h], edi
        //00648004 8975b4
        mov dword ptr [ebp - 04ch], esi
        //00648007 895db8
        mov dword ptr [ebp - 048h], ebx
        //0064800a 894dc8
        mov dword ptr [ebp - 038h], ecx
        //0064800d 8b4d08
        mov ecx, dword ptr [ebp + 8]
        //00648010 6a32
        push 032h
        //00648012 6a05
        push 5
        //00648014 e8ab2d0500
        call meshNative0069adc4
        //00648019 8bd8
        mov ebx, eax
        //0064801b 6a33
        push 033h
        //0064801d 8b4d08
        mov ecx, dword ptr [ebp + 8]
        //00648020 6a05
        push 5
        //00648022 e89d2d0500
        call meshNative0069adc4
        //00648027 85db
        test ebx, ebx
        //00648029 0f8cd70a0000
        jl mesh_648b06
        //0064802f 85c0
        test eax, eax
        //00648031 0f8ccf0a0000
        jl mesh_648b06
        mesh_648037:
        //00648037 33c9
        xor ecx, ecx
        //00648039 8b4508
        mov eax, dword ptr [ebp + 8]
        //0064803c 8b5814
        mov ebx, dword ptr [eax + 014h]
        //0064803f 85db
        test ebx, ebx
        //00648041 7e2b
        jle mesh_64806e
        mesh_648043:
        //00648043 8b4508
        mov eax, dword ptr [ebp + 8]
        //00648046 8b4018
        mov eax, dword ptr [eax + 018h]
        //00648049 8d1489
        lea edx, [ecx + ecx*4]
        //0064804c 0fb7749010
        movzx esi, word ptr [eax + edx*4 + 010h]
        //00648051 8b7d10
        mov edi, dword ptr [ebp + 010h]
        //00648054 3bf7
        cmp esi, edi
        //00648056 7c11
        jl mesh_648069
        //00648058 8b5d10
        mov ebx, dword ptr [ebp + 010h]
        //0064805b 8d73ff
        lea esi, [ebx - 1]
        //0064805e 6689749010
        mov word ptr [eax + edx*4 + 010h], si
        //00648063 8b4508
        mov eax, dword ptr [ebp + 8]
        //00648066 8b5814
        mov ebx, dword ptr [eax + 014h]
        mesh_648069:
        //00648069 41
        inc ecx
        //0064806a 3bcb
        cmp ecx, ebx
        //0064806c 7cd5
        jl mesh_648043
        mesh_64806e:
        //0064806e ba01000000
        mov edx, 1
        //00648073 83fb01
        cmp ebx, 1
        //00648076 7e1f
        jle mesh_648097
        //00648078 8b4508
        mov eax, dword ptr [ebp + 8]
        //0064807b 8b4018
        mov eax, dword ptr [eax + 018h]
        mesh_64807e:
        //0064807e 8d0c92
        lea ecx, [edx + edx*4]
        //00648081 8d3492
        lea esi, [edx + edx*4]
        //00648084 0fb77c88fc
        movzx edi, word ptr [eax + ecx*4 - 4]
        //00648089 0fb74cb010
        movzx ecx, word ptr [eax + esi*4 + 010h]
        //0064808e 3bf9
        cmp edi, ecx
        //00648090 7f05
        jg mesh_648097
        //00648092 42
        inc edx
        //00648093 3bd3
        cmp edx, ebx
        //00648095 7ce7
        jl mesh_64807e
        mesh_648097:
        //00648097 3bd3
        cmp edx, ebx
        //00648099 7d10
        jge mesh_6480ab
        //0064809b 8b4d08
        mov ecx, dword ptr [ebp + 8]
        //0064809e e8a5300500
        call meshNative0069b148
        //006480a3 85c0
        test eax, eax
        //006480a5 0f84260a0000
        je mesh_648ad1
        mesh_6480ab:
        //006480ab c7856cffffff2c289f00
        mov dword ptr [ebp - 094h], offset meshChannelCollectorMethods
        //006480b5 8b15286a9b00
        mov edx, dword ptr [defaultAllocator]
        //006480bb b800000000
        mov eax, 0
        //006480c0 898578ffffff
        mov dword ptr [ebp - 088h], eax
        //006480c6 898574ffffff
        mov dword ptr [ebp - 08ch], eax
        //006480cc 898570ffffff
        mov dword ptr [ebp - 090h], eax
        //006480d2 89957cffffff
        mov dword ptr [ebp - 084h], edx
        //006480d8 894588
        mov dword ptr [ebp - 078h], eax
        //006480db 894584
        mov dword ptr [ebp - 07ch], eax
        //006480de 894580
        mov dword ptr [ebp - 080h], eax
        //006480e1 89558c
        mov dword ptr [ebp - 074h], edx
        //006480e4 c745fc05000000
        mov dword ptr [ebp - 4], 5
        //006480eb 8d85e4feffff
        lea eax, [ebp - 011ch]
        //006480f1 898558ffffff
        mov dword ptr [ebp - 0a8h], eax
        //006480f7 e830fd1500
        call meshRequiredAllocator
        //006480fc ba00000000
        mov edx, 0
        //00648101 8995ecfeffff
        mov dword ptr [ebp - 0114h], edx
        //00648107 8995e8feffff
        mov dword ptr [ebp - 0118h], edx
        //0064810d 8995e4feffff
        mov dword ptr [ebp - 011ch], edx
        //00648113 8985f0feffff
        mov dword ptr [ebp - 0110h], eax
        //00648119 c745fc06000000
        mov dword ptr [ebp - 4], 6
        //00648120 e807fd1500
        call meshRequiredAllocator
        //00648125 ba00000000
        mov edx, 0
        //0064812a 8995fcfeffff
        mov dword ptr [ebp - 0104h], edx
        //00648130 8995f8feffff
        mov dword ptr [ebp - 0108h], edx
        //00648136 8995f4feffff
        mov dword ptr [ebp - 010ch], edx
        //0064813c 898500ffffff
        mov dword ptr [ebp - 0100h], eax
        //00648142 c745fc07000000
        mov dword ptr [ebp - 4], 7
        //00648149 8d85e4feffff
        lea eax, [ebp - 011ch]
        //0064814f 8b4d08
        mov ecx, dword ptr [ebp + 8]
        //00648152 6aff
        push -1
        //00648154 6a00
        push 0
        //00648156 50
        push eax
        //00648157 e84c4d0500
        call meshNative0069cea8
        //0064815c 0fb6c0
        movzx eax, al
        //0064815f 85c0
        test eax, eax
        //00648161 0f8435090000
        je mesh_648a9c
        mesh_648167:
        //00648167 8b15286a9b00
        mov edx, dword ptr [defaultAllocator]
        //0064816d b800000000
        mov eax, 0
        //00648172 898528ffffff
        mov dword ptr [ebp - 0d8h], eax
        //00648178 898524ffffff
        mov dword ptr [ebp - 0dch], eax
        //0064817e 898520ffffff
        mov dword ptr [ebp - 0e0h], eax
        //00648184 89952cffffff
        mov dword ptr [ebp - 0d4h], edx
        //0064818a c745fc08000000
        mov dword ptr [ebp - 4], 8
        //00648191 8b4508
        mov eax, dword ptr [ebp + 8]
        //00648194 8b7004
        mov esi, dword ptr [eax + 4]
        //00648197 3bb520ffffff
        cmp esi, dword ptr [ebp - 0e0h]
        //0064819d 7f08
        jg mesh_6481a7
        //0064819f 89b524ffffff
        mov dword ptr [ebp - 0dch], esi
        //006481a5 eb39
        jmp mesh_6481e0
        mesh_6481a7:
        //006481a7 8b8d2cffffff
        mov ecx, dword ptr [ebp - 0d4h]
        //006481ad 8b01
        mov eax, dword ptr [ecx]
        //006481af 894dc0
        mov dword ptr [ebp - 040h], ecx
        //006481b2 56
        push esi
        //006481b3 ffb528ffffff
        push dword ptr [ebp - 0d8h]
        //006481b9 ff5020
        call dword ptr [eax + 020h]
        //006481bc 8bd8
        mov ebx, eax
        //006481be 8b4dc0
        mov ecx, dword ptr [ebp - 040h]
        //006481c1 8b11
        mov edx, dword ptr [ecx]
        //006481c3 53
        push ebx
        //006481c4 ff5208
        call dword ptr [edx + 8]
        //006481c7 85db
        test ebx, ebx
        //006481c9 7415
        je mesh_6481e0
        //006481cb 89b524ffffff
        mov dword ptr [ebp - 0dch], esi
        //006481d1 c1e800
        shr eax, 0
        //006481d4 898520ffffff
        mov dword ptr [ebp - 0e0h], eax
        //006481da 899d28ffffff
        mov dword ptr [ebp - 0d8h], ebx
        mesh_6481e0:
        //006481e0 8b15286a9b00
        mov edx, dword ptr [defaultAllocator]
        //006481e6 b800000000
        mov eax, 0
        //006481eb 8945a0
        mov dword ptr [ebp - 060h], eax
        //006481ee 89459c
        mov dword ptr [ebp - 064h], eax
        //006481f1 894598
        mov dword ptr [ebp - 068h], eax
        //006481f4 8955a4
        mov dword ptr [ebp - 05ch], edx
        //006481f7 c745fc09000000
        mov dword ptr [ebp - 4], 9
        //006481fe 33c0
        xor eax, eax
        //00648200 8b5508
        mov edx, dword ptr [ebp + 8]
        //00648203 8b5a14
        mov ebx, dword ptr [edx + 014h]
        //00648206 8945dc
        mov dword ptr [ebp - 024h], eax
        //00648209 85db
        test ebx, ebx
        //0064820b 0f8e9c070000
        jle mesh_6489ad
        //00648211 8b45c8
        mov eax, dword ptr [ebp - 038h]
        //00648214 8d5010
        lea edx, [eax + 010h]
        //00648217 8955bc
        mov dword ptr [ebp - 044h], edx
        mesh_64821a:
        //0064821a 8b4d08
        mov ecx, dword ptr [ebp + 8]
        //0064821d 8b4918
        mov ecx, dword ptr [ecx + 018h]
        //00648220 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //00648223 8d1480
        lea edx, [eax + eax*4]
        //00648226 0fb7549110
        movzx edx, word ptr [ecx + edx*4 + 010h]
        //0064822b 8d7001
        lea esi, [eax + 1]
        //0064822e 8975ec
        mov dword ptr [ebp - 014h], esi
        //00648231 3bf3
        cmp esi, ebx
        //00648233 7d3c
        jge mesh_648271
        //00648235 8bf0
        mov esi, eax
        //00648237 f7de
        neg esi
        //00648239 8d0436
        lea eax, [esi + esi]
        //0064823c 03c6
        add eax, esi
        mesh_64823e:
        //0064823e 8b75ec
        mov esi, dword ptr [ebp - 014h]
        //00648241 8d3cb6
        lea edi, [esi + esi*4]
        //00648244 0fb774b910
        movzx esi, word ptr [ecx + edi*4 + 010h]
        //00648249 3bf2
        cmp esi, edx
        //0064824b 7524
        jne mesh_648271
        //0064824d 0fb6751c
        movzx esi, byte ptr [ebp + 01ch]
        //00648251 85f6
        test esi, esi
        //00648253 0f8564020000
        jne mesh_6484bd
        //00648259 8b75ec
        mov esi, dword ptr [ebp - 014h]
        //0064825c 8d3c36
        lea edi, [esi + esi]
        //0064825f 03fe
        add edi, esi
        //00648261 8d743803
        lea esi, [eax + edi + 3]
        //00648265 81fefeff0000
        cmp esi, 0fffeh
        //0064826b 0f8c4c020000
        jl mesh_6484bd
        mesh_648271:
        //00648271 8b450c
        mov eax, dword ptr [ebp + 0ch]
        //00648274 8b1490
        mov edx, dword ptr [eax + edx*4]
        //00648277 85d2
        test edx, edx
        //00648279 8955d0
        mov dword ptr [ebp - 030h], edx
        //0064827c 0f8428020000
        je mesh_6484aa
        //00648282 33c0
        xor eax, eax
        //00648284 8bca
        mov ecx, edx
        //00648286 8d9d6cffffff
        lea ebx, [ebp - 094h]
        //0064828c 898574ffffff
        mov dword ptr [ebp - 08ch], eax
        //00648292 8d5594
        lea edx, [ebp - 06ch]
        //00648295 894584
        mov dword ptr [ebp - 07ch], eax
        //00648298 8b31
        mov esi, dword ptr [ecx]
        //0064829a 52
        push edx
        //0064829b ff7514
        push dword ptr [ebp + 014h]
        //0064829e 53
        push ebx
        //0064829f ff5658
        call dword ptr [esi + 058h]
        //006482a2 0fb6c0
        movzx eax, al
        //006482a5 85c0
        test eax, eax
        //006482a7 0f84f7010000
        je mesh_6484a4
        //006482ad f6459401
        test byte ptr [ebp - 06ch], 1
        //006482b1 0f84f9000000
        je mesh_6483b0
        //006482b7 8b55c8
        mov edx, dword ptr [ebp - 038h]
        //006482ba 8b4214
        mov eax, dword ptr [edx + 014h]
        //006482bd 8b5210
        mov edx, dword ptr [edx + 010h]
        //006482c0 8945d4
        mov dword ptr [ebp - 02ch], eax
        //006482c3 8d4001
        lea eax, [eax + 1]
        //006482c6 3bc2
        cmp eax, edx
        //006482c8 7f0e
        jg mesh_6482d8
        //006482ca 8b55c8
        mov edx, dword ptr [ebp - 038h]
        //006482cd 894214
        mov dword ptr [edx + 014h], eax
        //006482d0 8b4218
        mov eax, dword ptr [edx + 018h]
        //006482d3 8945e4
        mov dword ptr [ebp - 01ch], eax
        //006482d6 eb64
        jmp mesh_64833c
        mesh_6482d8:
        //006482d8 83c208
        add edx, 8
        //006482db 3bc2
        cmp eax, edx
        //006482dd 7f02
        jg mesh_6482e1
        //006482df 8bc2
        mov eax, edx
        mesh_6482e1:
        //006482e1 8b55c8
        mov edx, dword ptr [ebp - 038h]
        //006482e4 8b5a1c
        mov ebx, dword ptr [edx + 01ch]
        //006482e7 8b7218
        mov esi, dword ptr [edx + 018h]
        //006482ea 03c0
        add eax, eax
        //006482ec 03c0
        add eax, eax
        //006482ee 8975c0
        mov dword ptr [ebp - 040h], esi
        //006482f1 8d04c0
        lea eax, [eax + eax*8]
        //006482f4 8b3b
        mov edi, dword ptr [ebx]
        //006482f6 50
        push eax
        //006482f7 8bcb
        mov ecx, ebx
        //006482f9 56
        push esi
        //006482fa ff571c
        call dword ptr [edi + 01ch]
        //006482fd 8945c4
        mov dword ptr [ebp - 03ch], eax
        //00648300 8b13
        mov edx, dword ptr [ebx]
        //00648302 8bc6
        mov eax, esi
        //00648304 8bcb
        mov ecx, ebx
        //00648306 50
        push eax
        //00648307 ff5208
        call dword ptr [edx + 8]
        //0064830a 8bf0
        mov esi, eax
        //0064830c 8b55c4
        mov edx, dword ptr [ebp - 03ch]
        //0064830f 0fb6d2
        movzx edx, dl
        //00648312 85d2
        test edx, edx
        //00648314 8955e4
        mov dword ptr [ebp - 01ch], edx
        //00648317 0f84fe050000
        je mesh_64891b
        //0064831d 8b4dc8
        mov ecx, dword ptr [ebp - 038h]
        //00648320 8b5914
        mov ebx, dword ptr [ecx + 014h]
        //00648323 b8398ee338
        mov eax, 038e38e39h
        //00648328 f7e6
        mul esi
        //0064832a c1ea03
        shr edx, 3
        //0064832d 895dd4
        mov dword ptr [ebp - 02ch], ebx
        //00648330 8b75e4
        mov esi, dword ptr [ebp - 01ch]
        //00648333 895110
        mov dword ptr [ecx + 010h], edx
        //00648336 897118
        mov dword ptr [ecx + 018h], esi
        //00648339 ff4114
        inc dword ptr [ecx + 014h]
        mesh_64833c:
        //0064833c 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //0064833f 8d4201
        lea eax, [edx + 1]
        //00648342 8945cc
        mov dword ptr [ebp - 034h], eax
        //00648345 3bd0
        cmp edx, eax
        //00648347 0f8d84010000
        jge mesh_6484d1
        mesh_64834d:
        //0064834d 8d0412
        lea eax, [edx + edx]
        //00648350 03c0
        add eax, eax
        //00648352 8d04c0
        lea eax, [eax + eax*8]
        //00648355 0345e4
        add eax, dword ptr [ebp - 01ch]
        //00648358 7449
        je mesh_6483a3
        //0064835a c745fc10000000
        mov dword ptr [ebp - 4], 010h
        //00648361 898568ffffff
        mov dword ptr [ebp - 098h], eax
        //00648367 c70000000000
        mov dword ptr [eax], 0
        //0064836d c745fc11000000
        mov dword ptr [ebp - 4], 011h
        //00648374 33db
        xor ebx, ebx
        //00648376 b9ffffffff
        mov ecx, 0ffffffffh
        //0064837b 895804
        mov dword ptr [eax + 4], ebx
        //0064837e 895808
        mov dword ptr [eax + 8], ebx
        //00648381 89480c
        mov dword ptr [eax + 0ch], ecx
        //00648384 895810
        mov dword ptr [eax + 010h], ebx
        //00648387 894814
        mov dword ptr [eax + 014h], ecx
        //0064838a 895818
        mov dword ptr [eax + 018h], ebx
        //0064838d 89481c
        mov dword ptr [eax + 01ch], ecx
        //00648390 895820
        mov dword ptr [eax + 020h], ebx
        //00648393 c745fc09000000
        mov dword ptr [ebp - 4], 9
        //0064839a 8b45c8
        mov eax, dword ptr [ebp - 038h]
        //0064839d 8b4818
        mov ecx, dword ptr [eax + 018h]
        //006483a0 894de4
        mov dword ptr [ebp - 01ch], ecx
        mesh_6483a3:
        //006483a3 42
        inc edx
        //006483a4 8b45cc
        mov eax, dword ptr [ebp - 034h]
        //006483a7 3bd0
        cmp edx, eax
        //006483a9 7ca2
        jl mesh_64834d
        //006483ab e921010000
        jmp mesh_6484d1
        mesh_6483b0:
        //006483b0 8b55c8
        mov edx, dword ptr [ebp - 038h]
        //006483b3 8b4204
        mov eax, dword ptr [edx + 4]
        //006483b6 8b12
        mov edx, dword ptr [edx]
        //006483b8 8945d8
        mov dword ptr [ebp - 028h], eax
        //006483bb 8d4001
        lea eax, [eax + 1]
        //006483be 3bc2
        cmp eax, edx
        //006483c0 7f0e
        jg mesh_6483d0
        //006483c2 8b55c8
        mov edx, dword ptr [ebp - 038h]
        //006483c5 894204
        mov dword ptr [edx + 4], eax
        //006483c8 8b4208
        mov eax, dword ptr [edx + 8]
        //006483cb 8945e4
        mov dword ptr [ebp - 01ch], eax
        //006483ce eb63
        jmp mesh_648433
        mesh_6483d0:
        //006483d0 83c208
        add edx, 8
        //006483d3 3bc2
        cmp eax, edx
        //006483d5 7f02
        jg mesh_6483d9
        //006483d7 8bc2
        mov eax, edx
        mesh_6483d9:
        //006483d9 8b55c8
        mov edx, dword ptr [ebp - 038h]
        //006483dc 8b5a0c
        mov ebx, dword ptr [edx + 0ch]
        //006483df 8b7208
        mov esi, dword ptr [edx + 8]
        //006483e2 03c0
        add eax, eax
        //006483e4 03c0
        add eax, eax
        //006483e6 8975cc
        mov dword ptr [ebp - 034h], esi
        //006483e9 8d04c0
        lea eax, [eax + eax*8]
        //006483ec 8b3b
        mov edi, dword ptr [ebx]
        //006483ee 50
        push eax
        //006483ef 8bcb
        mov ecx, ebx
        //006483f1 56
        push esi
        //006483f2 ff571c
        call dword ptr [edi + 01ch]
        //006483f5 8945c4
        mov dword ptr [ebp - 03ch], eax
        //006483f8 8b13
        mov edx, dword ptr [ebx]
        //006483fa 8bc6
        mov eax, esi
        //006483fc 8bcb
        mov ecx, ebx
        //006483fe 50
        push eax
        //006483ff ff5208
        call dword ptr [edx + 8]
        //00648402 8bf0
        mov esi, eax
        //00648404 8b55c4
        mov edx, dword ptr [ebp - 03ch]
        //00648407 0fb6d2
        movzx edx, dl
        //0064840a 85d2
        test edx, edx
        //0064840c 8955e4
        mov dword ptr [ebp - 01ch], edx
        //0064840f 0f845b050000
        je mesh_648970
        //00648415 8b4dc8
        mov ecx, dword ptr [ebp - 038h]
        //00648418 8b5904
        mov ebx, dword ptr [ecx + 4]
        //0064841b b8398ee338
        mov eax, 038e38e39h
        //00648420 f7e6
        mul esi
        //00648422 c1ea03
        shr edx, 3
        //00648425 895dd8
        mov dword ptr [ebp - 028h], ebx
        //00648428 8b75e4
        mov esi, dword ptr [ebp - 01ch]
        //0064842b 8911
        mov dword ptr [ecx], edx
        //0064842d 897108
        mov dword ptr [ecx + 8], esi
        //00648430 ff4104
        inc dword ptr [ecx + 4]
        mesh_648433:
        //00648433 8b55d8
        mov edx, dword ptr [ebp - 028h]
        //00648436 8d4201
        lea eax, [edx + 1]
        //00648439 8945cc
        mov dword ptr [ebp - 034h], eax
        //0064843c 3bd0
        cmp edx, eax
        //0064843e 0f8d1a050000
        jge mesh_64895e
        mesh_648444:
        //00648444 8d0412
        lea eax, [edx + edx]
        //00648447 03c0
        add eax, eax
        //00648449 8d04c0
        lea eax, [eax + eax*8]
        //0064844c 0345e4
        add eax, dword ptr [ebp - 01ch]
        //0064844f 7446
        je mesh_648497
        //00648451 c745fc0c000000
        mov dword ptr [ebp - 4], 0ch
        //00648458 894590
        mov dword ptr [ebp - 070h], eax
        //0064845b c70000000000
        mov dword ptr [eax], 0
        //00648461 c745fc0d000000
        mov dword ptr [ebp - 4], 0dh
        //00648468 33db
        xor ebx, ebx
        //0064846a b9ffffffff
        mov ecx, 0ffffffffh
        //0064846f 895804
        mov dword ptr [eax + 4], ebx
        //00648472 895808
        mov dword ptr [eax + 8], ebx
        //00648475 89480c
        mov dword ptr [eax + 0ch], ecx
        //00648478 895810
        mov dword ptr [eax + 010h], ebx
        //0064847b 894814
        mov dword ptr [eax + 014h], ecx
        //0064847e 895818
        mov dword ptr [eax + 018h], ebx
        //00648481 89481c
        mov dword ptr [eax + 01ch], ecx
        //00648484 895820
        mov dword ptr [eax + 020h], ebx
        //00648487 c745fc09000000
        mov dword ptr [ebp - 4], 9
        //0064848e 8b45c8
        mov eax, dword ptr [ebp - 038h]
        //00648491 8b4808
        mov ecx, dword ptr [eax + 8]
        //00648494 894de4
        mov dword ptr [ebp - 01ch], ecx
        mesh_648497:
        //00648497 42
        inc edx
        //00648498 8b45cc
        mov eax, dword ptr [ebp - 034h]
        //0064849b 3bd0
        cmp edx, eax
        //0064849d 7ca5
        jl mesh_648444
        //0064849f e9ba040000
        jmp mesh_64895e
        mesh_6484a4:
        //006484a4 8b4508
        mov eax, dword ptr [ebp + 8]
        //006484a7 8b5814
        mov ebx, dword ptr [eax + 014h]
        mesh_6484aa:
        //006484aa 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //006484ad 3bc3
        cmp eax, ebx
        //006484af 8945dc
        mov dword ptr [ebp - 024h], eax
        //006484b2 0f8c62fdffff
        jl mesh_64821a
        //006484b8 e9f0040000
        jmp mesh_6489ad
        mesh_6484bd:
        //006484bd 8b75ec
        mov esi, dword ptr [ebp - 014h]
        //006484c0 46
        inc esi
        //006484c1 3bf3
        cmp esi, ebx
        //006484c3 8975ec
        mov dword ptr [ebp - 014h], esi
        //006484c6 0f8c72fdffff
        jl mesh_64823e
        //006484cc e9a0fdffff
        jmp mesh_648271
        mesh_6484d1:
        //006484d1 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //006484d4 03c0
        add eax, eax
        //006484d6 03c0
        add eax, eax
        //006484d8 8d14c0
        lea edx, [eax + eax*8]
        //006484db 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        //006484de 03da
        add ebx, edx
        //006484e0 895de4
        mov dword ptr [ebp - 01ch], ebx
        //006484e3 8b4b04
        mov ecx, dword ptr [ebx + 4]
        //006484e6 83c901
        or ecx, 1
        //006484e9 894b04
        mov dword ptr [ebx + 4], ecx
        mesh_6484ec:
        //006484ec 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //006484ef 33d2
        xor edx, edx
        //006484f1 2b45dc
        sub eax, dword ptr [ebp - 024h]
        //006484f4 8b4d9c
        mov ecx, dword ptr [ebp - 064h]
        //006484f7 85c9
        test ecx, ecx
        //006484f9 8945d4
        mov dword ptr [ebp - 02ch], eax
        //006484fc 8955e8
        mov dword ptr [ebp - 018h], edx
        //006484ff 894dcc
        mov dword ptr [ebp - 034h], ecx
        //00648502 0f8ebf000000
        jle mesh_6485c7
        //00648508 8b7588
        mov esi, dword ptr [ebp - 078h]
        //0064850b 8b45a0
        mov eax, dword ptr [ebp - 060h]
        //0064850e 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //00648511 8975e0
        mov dword ptr [ebp - 020h], esi
        //00648514 8b7584
        mov esi, dword ptr [ebp - 07ch]
        //00648517 8d0c12
        lea ecx, [edx + edx]
        //0064851a 8945c4
        mov dword ptr [ebp - 03ch], eax
        //0064851d 03ca
        add ecx, edx
        //0064851f 894dd8
        mov dword ptr [ebp - 028h], ecx
        mesh_648522:
        //00648522 8b45c4
        mov eax, dword ptr [ebp - 03ch]
        //00648525 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //00648528 8b1c90
        mov ebx, dword ptr [eax + edx*4]
        //0064852b 3b734c
        cmp esi, dword ptr [ebx + 04ch]
        //0064852e 7404
        je mesh_648534
        //00648530 33c0
        xor eax, eax
        //00648532 eb27
        jmp mesh_64855b
        mesh_648534:
        //00648534 8d0436
        lea eax, [esi + esi]
        //00648537 03c0
        add eax, eax
        //00648539 8d1400
        lea edx, [eax + eax]
        //0064853c 03d0
        add edx, eax
        //0064853e 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        //00648541 52
        push edx
        //00648542 51
        push ecx
        //00648543 ff7350
        push dword ptr [ebx + 050h]
        //00648546 e89d7a1800
        call meshCompareBytes
        //0064854b 83c40c
        add esp, 0ch
        //0064854e 85c0
        test eax, eax
        //00648550 7507
        jne mesh_648559
        //00648552 b801000000
        mov eax, 1
        //00648557 eb02
        jmp mesh_64855b
        mesh_648559:
        //00648559 33c0
        xor eax, eax
        mesh_64855b:
        //0064855b 85c0
        test eax, eax
        //0064855d 0f8470030000
        je mesh_6488d3
        //00648563 0fb6451c
        movzx eax, byte ptr [ebp + 01ch]
        //00648567 85c0
        test eax, eax
        //00648569 742b
        je mesh_648596
        //0064856b 8b433c
        mov eax, dword ptr [ebx + 03ch]
        //0064856e 0345d8
        add eax, dword ptr [ebp - 028h]
        //00648571 3dffffff7f
        cmp eax, 07fffffffh
        //00648576 7f1a
        jg mesh_648592
        //00648578 8b4340
        mov eax, dword ptr [ebx + 040h]
        //0064857b 8d1400
        lea edx, [eax + eax]
        //0064857e 03d0
        add edx, eax
        //00648580 0355d8
        add edx, dword ptr [ebp - 028h]
        //00648583 81faffffff7f
        cmp edx, 07fffffffh
        //00648589 7f07
        jg mesh_648592
        //0064858b b801000000
        mov eax, 1
        //00648590 eb2d
        jmp mesh_6485bf
        mesh_648592:
        //00648592 33c0
        xor eax, eax
        //00648594 eb29
        jmp mesh_6485bf
        mesh_648596:
        //00648596 8b433c
        mov eax, dword ptr [ebx + 03ch]
        //00648599 0345d8
        add eax, dword ptr [ebp - 028h]
        //0064859c 3dfeff0000
        cmp eax, 0fffeh
        //006485a1 7f1a
        jg mesh_6485bd
        //006485a3 8b4340
        mov eax, dword ptr [ebx + 040h]
        //006485a6 8d1400
        lea edx, [eax + eax]
        //006485a9 03d0
        add edx, eax
        //006485ab 0355d8
        add edx, dword ptr [ebp - 028h]
        //006485ae 81fafeff0000
        cmp edx, 0fffeh
        //006485b4 7f07
        jg mesh_6485bd
        //006485b6 b801000000
        mov eax, 1
        //006485bb eb02
        jmp mesh_6485bf
        mesh_6485bd:
        //006485bd 33c0
        xor eax, eax
        mesh_6485bf:
        //006485bf 85c0
        test eax, eax
        //006485c1 0f840c030000
        je mesh_6488d3
        mesh_6485c7:
        //006485c7 8b55cc
        mov edx, dword ptr [ebp - 034h]
        //006485ca 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //006485cd 3bc2
        cmp eax, edx
        //006485cf 0f8cff010000
        jl mesh_6487d4
        //006485d5 8bc2
        mov eax, edx
        //006485d7 8d5001
        lea edx, [eax + 1]
        //006485da 8b4598
        mov eax, dword ptr [ebp - 068h]
        //006485dd 3bd0
        cmp edx, eax
        //006485df 7f0b
        jg mesh_6485ec
        //006485e1 89559c
        mov dword ptr [ebp - 064h], edx
        //006485e4 8b45cc
        mov eax, dword ptr [ebp - 034h]
        //006485e7 8945e8
        mov dword ptr [ebp - 018h], eax
        //006485ea eb5a
        jmp mesh_648646
        mesh_6485ec:
        //006485ec 7e1d
        jle mesh_64860b
        //006485ee 8b4dcc
        mov ecx, dword ptr [ebp - 034h]
        //006485f1 83c108
        add ecx, 8
        //006485f4 b801000080
        mov eax, 080000001h
        //006485f9 f7e9
        imul ecx
        //006485fb 03d1
        add edx, ecx
        //006485fd c1fa02
        sar edx, 2
        //00648600 c1f91f
        sar ecx, 01fh
        //00648603 2bd1
        sub edx, ecx
        //00648605 03d2
        add edx, edx
        //00648607 03d2
        add edx, edx
        //00648609 03d2
        add edx, edx
        mesh_64860b:
        //0064860b 8b4da4
        mov ecx, dword ptr [ebp - 05ch]
        //0064860e 03d2
        add edx, edx
        //00648610 03d2
        add edx, edx
        //00648612 894dc4
        mov dword ptr [ebp - 03ch], ecx
        //00648615 8b01
        mov eax, dword ptr [ecx]
        //00648617 52
        push edx
        //00648618 ff75a0
        push dword ptr [ebp - 060h]
        //0064861b ff5020
        call dword ptr [eax + 020h]
        //0064861e 8bd8
        mov ebx, eax
        //00648620 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        //00648623 8b11
        mov edx, dword ptr [ecx]
        //00648625 53
        push ebx
        //00648626 ff5208
        call dword ptr [edx + 8]
        //00648629 85db
        test ebx, ebx
        //0064862b 0f84c5020000
        je mesh_6488f6
        //00648631 c1e802
        shr eax, 2
        //00648634 894598
        mov dword ptr [ebp - 068h], eax
        //00648637 895da0
        mov dword ptr [ebp - 060h], ebx
        //0064863a 8b459c
        mov eax, dword ptr [ebp - 064h]
        //0064863d 8d5001
        lea edx, [eax + 1]
        //00648640 8945e8
        mov dword ptr [ebp - 018h], eax
        //00648643 89559c
        mov dword ptr [ebp - 064h], edx
        mesh_648646:
        //00648646 8b0d286a9b00
        mov ecx, dword ptr [defaultAllocator]
        //0064864c 8b01
        mov eax, dword ptr [ecx]
        //0064864e 6a5c
        push 05ch
        //00648650 ff5010
        call dword ptr [eax + 010h]
        //00648653 8945d8
        mov dword ptr [ebp - 028h], eax
        //00648656 85c0
        test eax, eax
        //00648658 0f8465010000
        je mesh_6487c3
        //0064865e 8b5588
        mov edx, dword ptr [ebp - 078h]
        //00648661 8b4584
        mov eax, dword ptr [ebp - 07ch]
        //00648664 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //00648667 8945c0
        mov dword ptr [ebp - 040h], eax
        //0064866a 898d08ffffff
        mov dword ptr [ebp - 0f8h], ecx
        //00648670 89950cffffff
        mov dword ptr [ebp - 0f4h], edx
        //00648676 e859f80300
        call meshConstructReference
        //0064867b c745fc12000000
        mov dword ptr [ebp - 4], 012h
        //00648682 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //00648685 b800000000
        mov eax, 0
        //0064868a c701f4279f00
        push edx
        mov edx,dword ptr [meshSourceMethods]
        mov dword ptr [ecx], edx
        pop edx
        //00648690 8b15286a9b00
        mov edx, dword ptr [defaultAllocator]
        //00648696 894114
        mov dword ptr [ecx + 014h], eax
        //00648699 894110
        mov dword ptr [ecx + 010h], eax
        //0064869c 89410c
        mov dword ptr [ecx + 0ch], eax
        //0064869f 895118
        mov dword ptr [ecx + 018h], edx
        //006486a2 c745fc13000000
        mov dword ptr [ebp - 4], 013h
        //006486a9 8b15286a9b00
        mov edx, dword ptr [defaultAllocator]
        //006486af b800000000
        mov eax, 0
        //006486b4 894124
        mov dword ptr [ecx + 024h], eax
        //006486b7 894120
        mov dword ptr [ecx + 020h], eax
        //006486ba 89411c
        mov dword ptr [ecx + 01ch], eax
        //006486bd 895128
        mov dword ptr [ecx + 028h], edx
        //006486c0 c745fc14000000
        mov dword ptr [ebp - 4], 014h
        //006486c7 8b15286a9b00
        mov edx, dword ptr [defaultAllocator]
        //006486cd b800000000
        mov eax, 0
        //006486d2 894134
        mov dword ptr [ecx + 034h], eax
        //006486d5 894130
        mov dword ptr [ecx + 030h], eax
        //006486d8 89412c
        mov dword ptr [ecx + 02ch], eax
        //006486db 895138
        mov dword ptr [ecx + 038h], edx
        //006486de c745fc15000000
        mov dword ptr [ebp - 4], 015h
        //006486e5 33d2
        xor edx, edx
        //006486e7 8bf1
        mov esi, ecx
        //006486e9 8d4648
        lea eax, [esi + 048h]
        //006486ec 89563c
        mov dword ptr [esi + 03ch], edx
        //006486ef 8b0d286a9b00
        mov ecx, dword ptr [defaultAllocator]
        //006486f5 895640
        mov dword ptr [esi + 040h], edx
        //006486f8 895644
        mov dword ptr [esi + 044h], edx
        //006486fb 8945e0
        mov dword ptr [ebp - 020h], eax
        //006486fe 895650
        mov dword ptr [esi + 050h], edx
        //00648701 89564c
        mov dword ptr [esi + 04ch], edx
        //00648704 895648
        mov dword ptr [esi + 048h], edx
        //00648707 894e54
        mov dword ptr [esi + 054h], ecx
        //0064870a c745fc16000000
        mov dword ptr [ebp - 4], 016h
        //00648711 8bc6
        mov eax, esi
        //00648713 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //00648716 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //00648719 c7405800000000
        mov dword ptr [eax + 058h], 0
        //00648720 8b4a0c
        mov ecx, dword ptr [edx + 0ch]
        //00648723 8d341b
        lea esi, [ebx + ebx]
        //00648726 894dcc
        mov dword ptr [ebp - 034h], ecx
        //00648729 03f6
        add esi, esi
        //0064872b 8d3c36
        lea edi, [esi + esi]
        //0064872e 03fe
        add edi, esi
        //00648730 8b01
        mov eax, dword ptr [ecx]
        //00648732 897dc4
        mov dword ptr [ebp - 03ch], edi
        //00648735 57
        push edi
        //00648736 ff5010
        call dword ptr [eax + 010h]
        //00648739 8bf0
        mov esi, eax
        //0064873b 8b4dcc
        mov ecx, dword ptr [ebp - 034h]
        //0064873e 8b11
        mov edx, dword ptr [ecx]
        //00648740 56
        push esi
        //00648741 ff5208
        call dword ptr [edx + 8]
        //00648744 8bd8
        mov ebx, eax
        //00648746 85f6
        test esi, esi
        //00648748 743e
        je mesh_648788
        //0064874a 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //0064874d 8b7a08
        mov edi, dword ptr [edx + 8]
        //00648750 85ff
        test edi, edi
        //00648752 7409
        je mesh_64875d
        //00648754 8b4a0c
        mov ecx, dword ptr [edx + 0ch]
        //00648757 8b11
        mov edx, dword ptr [ecx]
        //00648759 57
        push edi
        //0064875a ff5224
        call dword ptr [edx + 024h]
        mesh_64875d:
        //0064875d 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        //00648760 8b7dc0
        mov edi, dword ptr [ebp - 040h]
        //00648763 b8abaaaaaa
        mov eax, 0aaaaaaabh
        //00648768 f7e3
        mul ebx
        //0064876a c1ea03
        shr edx, 3
        //0064876d 897108
        mov dword ptr [ecx + 8], esi
        //00648770 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        //00648773 897904
        mov dword ptr [ecx + 4], edi
        //00648776 8911
        mov dword ptr [ecx], edx
        //00648778 53
        push ebx
        //00648779 ffb50cffffff
        push dword ptr [ebp - 0f4h]
        //0064877f 56
        push esi
        //00648780 e8db561700
        call meshCopyBytes
        //00648785 83c40c
        add esp, 0ch
        mesh_648788:
        //00648788 33db
        xor ebx, ebx
        //0064878a 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //0064878d 83780400
        cmp dword ptr [eax + 4], 0
        //00648791 0f8e53010000
        jle mesh_6488ea
        mesh_648797:
        //00648797 8d041b
        lea eax, [ebx + ebx]
        //0064879a 03c0
        add eax, eax
        //0064879c 8d3400
        lea esi, [eax + eax]
        //0064879f 03f0
        add esi, eax
        //006487a1 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //006487a4 8b7a08
        mov edi, dword ptr [edx + 8]
        //006487a7 8b0c3e
        mov ecx, dword ptr [esi + edi]
        //006487aa e821c50100
        call meshChannelTypeSize
        //006487af 8b55d8
        mov edx, dword ptr [ebp - 028h]
        //006487b2 43
        inc ebx
        //006487b3 014258
        add dword ptr [edx + 058h], eax
        //006487b6 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //006487b9 3b5804
        cmp ebx, dword ptr [eax + 4]
        //006487bc 7cd9
        jl mesh_648797
        //006487be e927010000
        jmp mesh_6488ea
        mesh_6487c3:
        //006487c3 33c0
        xor eax, eax
        //006487c5 8945d8
        mov dword ptr [ebp - 028h], eax
        mesh_6487c8:
        //006487c8 8b55a0
        mov edx, dword ptr [ebp - 060h]
        //006487cb 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //006487ce 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //006487d1 89048a
        mov dword ptr [edx + ecx*4], eax
        mesh_6487d4:
        //006487d4 8b45a0
        mov eax, dword ptr [ebp - 060h]
        //006487d7 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //006487da 8b0c90
        mov ecx, dword ptr [eax + edx*4]
        //006487dd 894dac
        mov dword ptr [ebp - 054h], ecx
        //006487e0 85c9
        test ecx, ecx
        //006487e2 0f8405000000
        je mesh_6487ed
        //006487e8 e8fff80300
        call meshAddReference
        mesh_6487ed:
        //006487ed c745fc17000000
        mov dword ptr [ebp - 4], 017h
        //006487f4 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //006487f7 8d7008
        lea esi, [eax + 8]
        //006487fa 8b5808
        mov ebx, dword ptr [eax + 8]
        //006487fd 8b4dac
        mov ecx, dword ptr [ebp - 054h]
        //00648800 85c9
        test ecx, ecx
        //00648802 894808
        mov dword ptr [eax + 8], ecx
        //00648805 7405
        je mesh_64880c
        //00648807 e8e0f80300
        call meshAddReference
        mesh_64880c:
        //0064880c 85db
        test ebx, ebx
        //0064880e 7407
        je mesh_648817
        //00648810 8bcb
        mov ecx, ebx
        //00648812 e8edf80300
        call meshReleaseReference
        mesh_648817:
        //00648817 c745fc09000000
        mov dword ptr [ebp - 4], 9
        //0064881e 8b4dac
        mov ecx, dword ptr [ebp - 054h]
        //00648821 85c9
        test ecx, ecx
        //00648823 c745ac00000000
        mov dword ptr [ebp - 054h], 0
        //0064882a 7405
        je mesh_648831
        //0064882c e8d3f80300
        call meshReleaseReference
        mesh_648831:
        //00648831 8b06
        mov eax, dword ptr [esi]
        //00648833 8b5044
        mov edx, dword ptr [eax + 044h]
        //00648836 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        //00648839 895110
        mov dword ptr [ecx + 010h], edx
        //0064883c 8b1e
        mov ebx, dword ptr [esi]
        //0064883e 8b75d0
        mov esi, dword ptr [ebp - 030h]
        //00648841 ff4344
        inc dword ptr [ebx + 044h]
        //00648844 85f6
        test esi, esi
        //00648846 8975a8
        mov dword ptr [ebp - 058h], esi
        //00648849 0f8407000000
        je mesh_648856
        //0064884f 8bce
        mov ecx, esi
        //00648851 e896f80300
        call meshAddReference
        mesh_648856:
        //00648856 c745fc18000000
        mov dword ptr [ebp - 4], 018h
        //0064885d 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //00648860 8b18
        mov ebx, dword ptr [eax]
        //00648862 8b4da8
        mov ecx, dword ptr [ebp - 058h]
        //00648865 8908
        mov dword ptr [eax], ecx
        //00648867 85c9
        test ecx, ecx
        //00648869 7405
        je mesh_648870
        //0064886b e87cf80300
        call meshAddReference
        mesh_648870:
        //00648870 85db
        test ebx, ebx
        //00648872 7407
        je mesh_64887b
        //00648874 8bcb
        mov ecx, ebx
        //00648876 e889f80300
        call meshReleaseReference
        mesh_64887b:
        //0064887b c745fc09000000
        mov dword ptr [ebp - 4], 9
        //00648882 8b4da8
        mov ecx, dword ptr [ebp - 058h]
        //00648885 85c9
        test ecx, ecx
        //00648887 c745a800000000
        mov dword ptr [ebp - 058h], 0
        //0064888e 7405
        je mesh_648895
        //00648890 e86ff80300
        call meshReleaseReference
        mesh_648895:
        //00648895 8d9de4feffff
        lea ebx, [ebp - 011ch]
        //0064889b 0fb6451c
        movzx eax, byte ptr [ebp + 01ch]
        //0064889f 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //006488a2 50
        push eax
        //006488a3 8b75d4
        mov esi, dword ptr [ebp - 02ch]
        //006488a6 8b7ddc
        mov edi, dword ptr [ebp - 024h]
        //006488a9 ff7518
        push dword ptr [ebp + 018h]
        //006488ac 8b4d08
        mov ecx, dword ptr [ebp + 8]
        //006488af 52
        push edx
        //006488b0 ffb578ffffff
        push dword ptr [ebp - 088h]
        //006488b6 ffb528ffffff
        push dword ptr [ebp - 0d8h]
        //006488bc 53
        push ebx
        //006488bd 56
        push esi
        //006488be 57
        push edi
        //006488bf 51
        push ecx
        //006488c0 8b4dc8
        mov ecx, dword ptr [ebp - 038h]
        //006488c3 e840040000
        call meshNative00648d08
        //006488c8 8b4508
        mov eax, dword ptr [ebp + 8]
        //006488cb 8b5814
        mov ebx, dword ptr [eax + 014h]
        //006488ce e9d7fbffff
        jmp mesh_6484aa
        mesh_6488d3:
        //006488d3 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //006488d6 40
        inc eax
        //006488d7 8b55cc
        mov edx, dword ptr [ebp - 034h]
        //006488da 8945e8
        mov dword ptr [ebp - 018h], eax
        //006488dd 3bc2
        cmp eax, edx
        //006488df 0f8c3dfcffff
        jl mesh_648522
        //006488e5 e9ddfcffff
        jmp mesh_6485c7
        mesh_6488ea:
        //006488ea c745fc09000000
        mov dword ptr [ebp - 4], 9
        //006488f1 e9d2feffff
        jmp mesh_6487c8
        mesh_6488f6:
        //006488f6 8d459c
        lea eax, [ebp - 064h]
        //006488f9 8d4da0
        lea ecx, [ebp - 060h]
        //006488fc 8d5598
        lea edx, [ebp - 068h]
        //006488ff 6a08
        push 8
        //00648901 6a00
        push 0
        //00648903 6a04
        push 4
        //00648905 6a01
        push 1
        //00648907 ff759c
        push dword ptr [ebp - 064h]
        //0064890a ff75a4
        push dword ptr [ebp - 05ch]
        //0064890d 50
        push eax
        //0064890e e85de41400
        call lrc_score_host::insertArray
        //00648913 8945e8
        mov dword ptr [ebp - 018h], eax
        //00648916 e92bfdffff
        jmp mesh_648646
        mesh_64891b:
        //0064891b 8b45c8
        mov eax, dword ptr [ebp - 038h]
        //0064891e 8d4818
        lea ecx, [eax + 018h]
        //00648921 8d5814
        lea ebx, [eax + 014h]
        //00648924 6a08
        push 8
        //00648926 8b55bc
        mov edx, dword ptr [ebp - 044h]
        //00648929 6a00
        push 0
        //0064892b 6a24
        push 024h
        //0064892d 6a01
        push 1
        //0064892f ff7014
        push dword ptr [eax + 014h]
        //00648932 ff701c
        push dword ptr [eax + 01ch]
        //00648935 53
        push ebx
        //00648936 e835e41400
        call lrc_score_host::insertArray
        //0064893b 8945d4
        mov dword ptr [ebp - 02ch], eax
        //0064893e 85c0
        test eax, eax
        //00648940 7c0e
        jl mesh_648950
        //00648942 8b45c8
        mov eax, dword ptr [ebp - 038h]
        //00648945 8b5018
        mov edx, dword ptr [eax + 018h]
        //00648948 8955e4
        mov dword ptr [ebp - 01ch], edx
        //0064894b e9ecf9ffff
        jmp mesh_64833c
        mesh_648950:
        //00648950 8b45c8
        mov eax, dword ptr [ebp - 038h]
        //00648953 8b5018
        mov edx, dword ptr [eax + 018h]
        //00648956 8955e4
        mov dword ptr [ebp - 01ch], edx
        //00648959 e973fbffff
        jmp mesh_6484d1
        mesh_64895e:
        //0064895e 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //00648961 03c0
        add eax, eax
        //00648963 03c0
        add eax, eax
        //00648965 8d14c0
        lea edx, [eax + eax*8]
        //00648968 0155e4
        add dword ptr [ebp - 01ch], edx
        //0064896b e97cfbffff
        jmp mesh_6484ec
        mesh_648970:
        //00648970 8b55c8
        mov edx, dword ptr [ebp - 038h]
        //00648973 8d4a08
        lea ecx, [edx + 8]
        //00648976 8d4204
        lea eax, [edx + 4]
        //00648979 6a08
        push 8
        //0064897b 6a00
        push 0
        //0064897d 6a24
        push 024h
        //0064897f 6a01
        push 1
        //00648981 ff7204
        push dword ptr [edx + 4]
        //00648984 ff720c
        push dword ptr [edx + 0ch]
        //00648987 50
        push eax
        //00648988 e8e3e31400
        call lrc_score_host::insertArray
        //0064898d 8945d8
        mov dword ptr [ebp - 028h], eax
        //00648990 85c0
        test eax, eax
        //00648992 7c0e
        jl mesh_6489a2
        //00648994 8b45c8
        mov eax, dword ptr [ebp - 038h]
        //00648997 8b5008
        mov edx, dword ptr [eax + 8]
        //0064899a 8955e4
        mov dword ptr [ebp - 01ch], edx
        //0064899d e991faffff
        jmp mesh_648433
        mesh_6489a2:
        //006489a2 8b45c8
        mov eax, dword ptr [ebp - 038h]
        //006489a5 8b5008
        mov edx, dword ptr [eax + 8]
        //006489a8 8955e4
        mov dword ptr [ebp - 01ch], edx
        //006489ab ebb1
        jmp mesh_64895e
        mesh_6489ad:
        //006489ad c745fc08000000
        mov dword ptr [ebp - 4], 8
        //006489b4 8b45a0
        mov eax, dword ptr [ebp - 060h]
        //006489b7 85c0
        test eax, eax
        //006489b9 7409
        je mesh_6489c4
        //006489bb 8b4da4
        mov ecx, dword ptr [ebp - 05ch]
        //006489be 8b11
        mov edx, dword ptr [ecx]
        //006489c0 50
        push eax
        //006489c1 ff5224
        call dword ptr [edx + 024h]
        mesh_6489c4:
        //006489c4 c745fc07000000
        mov dword ptr [ebp - 4], 7
        //006489cb 8b8528ffffff
        mov eax, dword ptr [ebp - 0d8h]
        //006489d1 85c0
        test eax, eax
        //006489d3 740c
        je mesh_6489e1
        //006489d5 8b8d2cffffff
        mov ecx, dword ptr [ebp - 0d4h]
        //006489db 8b11
        mov edx, dword ptr [ecx]
        //006489dd 50
        push eax
        //006489de ff5224
        call dword ptr [edx + 024h]
        mesh_6489e1:
        //006489e1 8d85e4feffff
        lea eax, [ebp - 011ch]
        //006489e7 8985e0feffff
        mov dword ptr [ebp - 0120h], eax
        //006489ed c745fc19000000
        mov dword ptr [ebp - 4], 019h
        //006489f4 c745fc1a000000
        mov dword ptr [ebp - 4], 01ah
        //006489fb c745fc19000000
        mov dword ptr [ebp - 4], 019h
        //00648a02 8b85fcfeffff
        mov eax, dword ptr [ebp - 0104h]
        //00648a08 85c0
        test eax, eax
        //00648a0a 740c
        je mesh_648a18
        //00648a0c 8b8d00ffffff
        mov ecx, dword ptr [ebp - 0100h]
        //00648a12 8b11
        mov edx, dword ptr [ecx]
        //00648a14 50
        push eax
        //00648a15 ff5224
        call dword ptr [edx + 024h]
        mesh_648a18:
        //00648a18 c745fc05000000
        mov dword ptr [ebp - 4], 5
        //00648a1f 8b85ecfeffff
        mov eax, dword ptr [ebp - 0114h]
        //00648a25 85c0
        test eax, eax
        //00648a27 740c
        je mesh_648a35
        //00648a29 8b8df0feffff
        mov ecx, dword ptr [ebp - 0110h]
        //00648a2f 8b11
        mov edx, dword ptr [ecx]
        //00648a31 50
        push eax
        //00648a32 ff5224
        call dword ptr [edx + 024h]
        mesh_648a35:
        //00648a35 8d856cffffff
        lea eax, [ebp - 094h]
        //00648a3b 8985d8feffff
        mov dword ptr [ebp - 0128h], eax
        //00648a41 c745fc1b000000
        mov dword ptr [ebp - 4], 01bh
        //00648a48 c745fc1c000000
        mov dword ptr [ebp - 4], 01ch
        //00648a4f c745fc1b000000
        mov dword ptr [ebp - 4], 01bh
        //00648a56 8b4588
        mov eax, dword ptr [ebp - 078h]
        //00648a59 85c0
        test eax, eax
        //00648a5b 7409
        je mesh_648a66
        //00648a5d 8b4d8c
        mov ecx, dword ptr [ebp - 074h]
        //00648a60 8b11
        mov edx, dword ptr [ecx]
        //00648a62 50
        push eax
        //00648a63 ff5224
        call dword ptr [edx + 024h]
        mesh_648a66:
        //00648a66 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //00648a6d 8b8578ffffff
        mov eax, dword ptr [ebp - 088h]
        //00648a73 85c0
        test eax, eax
        //00648a75 740c
        je mesh_648a83
        //00648a77 8b8d7cffffff
        mov ecx, dword ptr [ebp - 084h]
        //00648a7d 8b11
        mov edx, dword ptr [ecx]
        //00648a7f 50
        push eax
        //00648a80 ff5224
        call dword ptr [edx + 024h]
        mesh_648a83:
        //00648a83 8b7db0
        mov edi, dword ptr [ebp - 050h]
        //00648a86 8b75b4
        mov esi, dword ptr [ebp - 04ch]
        //00648a89 8b5db8
        mov ebx, dword ptr [ebp - 048h]
        //00648a8c 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //00648a8f 64890d00000000
        mov dword ptr fs:[0], ecx
        //00648a96 8be5
        mov esp, ebp
        //00648a98 5d
        pop ebp
        //00648a99 c21800
        ret 018h
        mesh_648a9c:
        //00648a9c b944289f00
        mov ecx, offset meshData009f2844
        //00648aa1 bac6010000
        mov edx, 01c6h
        //00648aa6 e8b1ba1400
        call meshDiagnosticContext
        //00648aab 68e0299f00
        push offset meshData009f29e0
        //00648ab0 6880299f00
        push offset meshData009f2980
        //00648ab5 68c6010000
        push 01c6h
        //00648aba 6844289f00
        push offset meshData009f2844
        //00648abf 6844dd9b00
        push offset meshData009bdd44
        //00648ac4 e8d3b71400
        call meshDiagnosticFatal
        //00648ac9 83c414
        add esp, 014h
        //00648acc e996f6ffff
        jmp mesh_648167
        mesh_648ad1:
        //00648ad1 b944289f00
        mov ecx, offset meshData009f2844
        //00648ad6 bac0010000
        mov edx, 01c0h
        //00648adb e87cba1400
        call meshDiagnosticContext
        //00648ae0 68c8299f00
        push offset meshData009f29c8
        //00648ae5 6880299f00
        push offset meshData009f2980
        //00648aea 68c0010000
        push 01c0h
        //00648aef 6844289f00
        push offset meshData009f2844
        //00648af4 6844dd9b00
        push offset meshData009bdd44
        //00648af9 e89eb71400
        call meshDiagnosticFatal
        //00648afe 83c414
        add esp, 014h
        //00648b01 e9a5f5ffff
        jmp mesh_6480ab
        mesh_648b06:
        //00648b06 33c0
        xor eax, eax
        //00648b08 33d2
        xor edx, edx
        //00648b0a 8b4d10
        mov ecx, dword ptr [ebp + 010h]
        //00648b0d 8945bc
        mov dword ptr [ebp - 044h], eax
        //00648b10 85c9
        test ecx, ecx
        //00648b12 8955c4
        mov dword ptr [ebp - 03ch], edx
        //00648b15 0f8613010000
        jbe mesh_648c2e
        mesh_648b1b:
        //00648b1b c78534ffffff2c289f00
        mov dword ptr [ebp - 0cch], offset meshChannelCollectorMethods
        //00648b25 8b15286a9b00
        mov edx, dword ptr [defaultAllocator]
        //00648b2b 33c0
        xor eax, eax
        //00648b2d 898540ffffff
        mov dword ptr [ebp - 0c0h], eax
        //00648b33 89853cffffff
        mov dword ptr [ebp - 0c4h], eax
        //00648b39 898538ffffff
        mov dword ptr [ebp - 0c8h], eax
        //00648b3f 899544ffffff
        mov dword ptr [ebp - 0bch], edx
        //00648b45 898550ffffff
        mov dword ptr [ebp - 0b0h], eax
        //00648b4b 89854cffffff
        mov dword ptr [ebp - 0b4h], eax
        //00648b51 898548ffffff
        mov dword ptr [ebp - 0b8h], eax
        //00648b57 899554ffffff
        mov dword ptr [ebp - 0ach], edx
        //00648b5d c78530ffffff01000000
        mov dword ptr [ebp - 0d0h], 1
        //00648b67 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //00648b6e 33c0
        xor eax, eax
        //00648b70 8b550c
        mov edx, dword ptr [ebp + 0ch]
        //00648b73 8b5dc4
        mov ebx, dword ptr [ebp - 03ch]
        //00648b76 89853cffffff
        mov dword ptr [ebp - 0c4h], eax
        //00648b7c 8dbd34ffffff
        lea edi, [ebp - 0cch]
        //00648b82 8db51cffffff
        lea esi, [ebp - 0e4h]
        //00648b88 89854cffffff
        mov dword ptr [ebp - 0b4h], eax
        //00648b8e 8b0c9a
        mov ecx, dword ptr [edx + ebx*4]
        //00648b91 8b11
        mov edx, dword ptr [ecx]
        //00648b93 56
        push esi
        //00648b94 50
        push eax
        //00648b95 57
        push edi
        //00648b96 ff5258
        call dword ptr [edx + 058h]
        //00648b99 0fb6c0
        movzx eax, al
        //00648b9c 85c0
        test eax, eax
        //00648b9e 7428
        je mesh_648bc8
        //00648ba0 33db
        xor ebx, ebx
        //00648ba2 8b8d3cffffff
        mov ecx, dword ptr [ebp - 0c4h]
        //00648ba8 85c9
        test ecx, ecx
        //00648baa 761c
        jbe mesh_648bc8
        //00648bac 8b9540ffffff
        mov edx, dword ptr [ebp - 0c0h]
        mesh_648bb2:
        //00648bb2 8d041b
        lea eax, [ebx + ebx]
        //00648bb5 03c0
        add eax, eax
        //00648bb7 2bc3
        sub eax, ebx
        //00648bb9 833cc205
        cmp dword ptr [edx + eax*8], 5
        //00648bbd 0f84c4000000
        je mesh_648c87
        mesh_648bc3:
        //00648bc3 43
        inc ebx
        //00648bc4 3bd9
        cmp ebx, ecx
        //00648bc6 72ea
        jb mesh_648bb2
        mesh_648bc8:
        //00648bc8 8d8534ffffff
        lea eax, [ebp - 0cch]
        //00648bce 898560ffffff
        mov dword ptr [ebp - 0a0h], eax
        //00648bd4 c745fc03000000
        mov dword ptr [ebp - 4], 3
        //00648bdb c745fc04000000
        mov dword ptr [ebp - 4], 4
        //00648be2 c745fc03000000
        mov dword ptr [ebp - 4], 3
        //00648be9 8b8550ffffff
        mov eax, dword ptr [ebp - 0b0h]
        //00648bef 85c0
        test eax, eax
        //00648bf1 740c
        je mesh_648bff
        //00648bf3 8b8d54ffffff
        mov ecx, dword ptr [ebp - 0ach]
        //00648bf9 8b11
        mov edx, dword ptr [ecx]
        //00648bfb 50
        push eax
        //00648bfc ff5224
        call dword ptr [edx + 024h]
        mesh_648bff:
        //00648bff c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //00648c06 8b8540ffffff
        mov eax, dword ptr [ebp - 0c0h]
        //00648c0c 85c0
        test eax, eax
        //00648c0e 740c
        je mesh_648c1c
        //00648c10 8b8d44ffffff
        mov ecx, dword ptr [ebp - 0bch]
        //00648c16 8b11
        mov edx, dword ptr [ecx]
        //00648c18 50
        push eax
        //00648c19 ff5224
        call dword ptr [edx + 024h]
        mesh_648c1c:
        //00648c1c 8b45c4
        mov eax, dword ptr [ebp - 03ch]
        //00648c1f 40
        inc eax
        //00648c20 8b5510
        mov edx, dword ptr [ebp + 010h]
        //00648c23 8945c4
        mov dword ptr [ebp - 03ch], eax
        //00648c26 3bc2
        cmp eax, edx
        //00648c28 0f82edfeffff
        jb mesh_648b1b
        mesh_648c2e:
        //00648c2e 8b45bc
        mov eax, dword ptr [ebp - 044h]
        //00648c31 85c0
        test eax, eax
        //00648c33 0f84fef3ffff
        je mesh_648037
        //00648c39 6a33
        push 033h
        //00648c3b 8b4d08
        mov ecx, dword ptr [ebp + 8]
        //00648c3e 6a32
        push 032h
        //00648c40 6a05
        push 5
        //00648c42 e84d4b0500
        call meshNative0069d794
        //00648c47 0fb6c0
        movzx eax, al
        //00648c4a 85c0
        test eax, eax
        //00648c4c 0f85e5f3ffff
        jne mesh_648037
        //00648c52 b944289f00
        mov ecx, offset meshData009f2844
        //00648c57 bab3010000
        mov edx, 01b3h
        //00648c5c e8fbb81400
        call meshDiagnosticContext
        //00648c61 6898299f00
        push offset meshData009f2998
        //00648c66 6880299f00
        push offset meshData009f2980
        //00648c6b 68b3010000
        push 01b3h
        //00648c70 6844289f00
        push offset meshData009f2844
        //00648c75 6844dd9b00
        push offset meshData009bdd44
        //00648c7a e81db61400
        call meshDiagnosticFatal
        //00648c7f 83c414
        add esp, 014h
        //00648c82 e9b0f3ffff
        jmp mesh_648037
        mesh_648c87:
        //00648c87 8b44c204
        mov eax, dword ptr [edx + eax*8 + 4]
        //00648c8b 83f832
        cmp eax, 032h
        //00648c8e 7409
        je mesh_648c99
        //00648c90 83f833
        cmp eax, 033h
        //00648c93 0f852affffff
        jne mesh_648bc3
        mesh_648c99:
        //00648c99 b801000000
        mov eax, 1
        //00648c9e 8d9534ffffff
        lea edx, [ebp - 0cch]
        //00648ca4 8945bc
        mov dword ptr [ebp - 044h], eax
        //00648ca7 c78530ffffff00000000
        mov dword ptr [ebp - 0d0h], 0
        //00648cb1 899518ffffff
        mov dword ptr [ebp - 0e8h], edx
        //00648cb7 c745fc01000000
        mov dword ptr [ebp - 4], 1
        //00648cbe c745fc02000000
        mov dword ptr [ebp - 4], 2
        //00648cc5 c745fc01000000
        mov dword ptr [ebp - 4], 1
        //00648ccc 8b8550ffffff
        mov eax, dword ptr [ebp - 0b0h]
        //00648cd2 85c0
        test eax, eax
        //00648cd4 740c
        je mesh_648ce2
        //00648cd6 8b8d54ffffff
        mov ecx, dword ptr [ebp - 0ach]
        //00648cdc 8b11
        mov edx, dword ptr [ecx]
        //00648cde 50
        push eax
        //00648cdf ff5224
        call dword ptr [edx + 024h]
        mesh_648ce2:
        //00648ce2 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //00648ce9 8b8540ffffff
        mov eax, dword ptr [ebp - 0c0h]
        //00648cef 85c0
        test eax, eax
        //00648cf1 0f8437ffffff
        je mesh_648c2e
        //00648cf7 8b8d44ffffff
        mov ecx, dword ptr [ebp - 0bch]
        //00648cfd 8b11
        mov edx, dword ptr [ecx]
        //00648cff 50
        push eax
        //00648d00 ff5224
        call dword ptr [edx + 024h]
        //00648d03 e926ffffff
        jmp mesh_648c2e
    }
}
__declspec(naked) void meshNative0064c1dc() {
    __asm {
        //0064c1dc 55
        push ebp
        //0064c1dd 8bec
        mov ebp, esp
        //0064c1df 6aff
        push -1
        //0064c1e1 6820fd8c00
        push offset lrcShaderMeshHandler0064c1dc
        //0064c1e6 64a100000000
        mov eax, dword ptr fs:[0]
        //0064c1ec 50
        push eax
        //0064c1ed 64892500000000
        mov dword ptr fs:[0], esp
        //0064c1f4 83ec1c
        sub esp, 01ch
        //0064c1f7 8965f0
        mov dword ptr [ebp - 010h], esp
        //0064c1fa 897ddc
        mov dword ptr [ebp - 024h], edi
        //0064c1fd 8975e0
        mov dword ptr [ebp - 020h], esi
        //0064c200 895de4
        mov dword ptr [ebp - 01ch], ebx
        //0064c203 33c0
        xor eax, eax
        //0064c205 894de8
        mov dword ptr [ebp - 018h], ecx
        //0064c208 83790400
        cmp dword ptr [ecx + 4], 0
        //0064c20c 8945ec
        mov dword ptr [ebp - 014h], eax
        //0064c20f 0f8e94000000
        jle mesh_64c2a9
        mesh_64c215:
        //0064c215 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0064c218 8d0c00
        lea ecx, [eax + eax]
        //0064c21b 03c9
        add ecx, ecx
        //0064c21d 03c9
        add ecx, ecx
        //0064c21f 03c9
        add ecx, ecx
        //0064c221 03c9
        add ecx, ecx
        //0064c223 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0064c226 034a08
        add ecx, dword ptr [edx + 8]
        //0064c229 894dd8
        mov dword ptr [ebp - 028h], ecx
        //0064c22c c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0064c233 c745fc01000000
        mov dword ptr [ebp - 4], 1
        //0064c23a c745fc02000000
        mov dword ptr [ebp - 4], 2
        //0064c241 c745fc01000000
        mov dword ptr [ebp - 4], 1
        //0064c248 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0064c24b 8b4808
        mov ecx, dword ptr [eax + 8]
        //0064c24e 85c9
        test ecx, ecx
        //0064c250 c7400800000000
        mov dword ptr [eax + 8], 0
        //0064c257 7405
        je mesh_64c25e
        //0064c259 e8a6be0300
        call meshReleaseReference
        mesh_64c25e:
        //0064c25e c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0064c265 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0064c268 8b4804
        mov ecx, dword ptr [eax + 4]
        //0064c26b 85c9
        test ecx, ecx
        //0064c26d c7400400000000
        mov dword ptr [eax + 4], 0
        //0064c274 7405
        je mesh_64c27b
        //0064c276 e889be0300
        call meshReleaseReference
        mesh_64c27b:
        //0064c27b c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0064c282 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0064c285 8b08
        mov ecx, dword ptr [eax]
        //0064c287 85c9
        test ecx, ecx
        //0064c289 c70000000000
        mov dword ptr [eax], 0
        //0064c28f 7405
        je mesh_64c296
        //0064c291 e86ebe0300
        call meshReleaseReference
        mesh_64c296:
        //0064c296 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0064c299 40
        inc eax
        //0064c29a 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0064c29d 8945ec
        mov dword ptr [ebp - 014h], eax
        //0064c2a0 3b4204
        cmp eax, dword ptr [edx + 4]
        //0064c2a3 0f8c6cffffff
        jl mesh_64c215
        mesh_64c2a9:
        //0064c2a9 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0064c2ac 8b5008
        mov edx, dword ptr [eax + 8]
        //0064c2af 85d2
        test edx, edx
        //0064c2b1 7409
        je mesh_64c2bc
        //0064c2b3 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //0064c2b6 8b19
        mov ebx, dword ptr [ecx]
        //0064c2b8 52
        push edx
        //0064c2b9 ff5324
        call dword ptr [ebx + 024h]
        mesh_64c2bc:
        //0064c2bc 8b7ddc
        mov edi, dword ptr [ebp - 024h]
        //0064c2bf 8b75e0
        mov esi, dword ptr [ebp - 020h]
        //0064c2c2 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        //0064c2c5 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0064c2c8 64890d00000000
        mov dword ptr fs:[0], ecx
        //0064c2cf 8be5
        mov esp, ebp
        //0064c2d1 5d
        pop ebp
        //0064c2d2 c3
        ret
    }
}
__declspec(naked) void meshNative0064c2d4() {
    __asm {
        //0064c2d4 55
        push ebp
        //0064c2d5 8bec
        mov ebp, esp
        //0064c2d7 6aff
        push -1
        //0064c2d9 68b4fd8c00
        push offset lrcShaderMeshHandler0064c2d4
        //0064c2de 64a100000000
        mov eax, dword ptr fs:[0]
        //0064c2e4 50
        push eax
        //0064c2e5 64892500000000
        mov dword ptr fs:[0], esp
        //0064c2ec 83ec28
        sub esp, 028h
        //0064c2ef 8965f0
        mov dword ptr [ebp - 010h], esp
        //0064c2f2 897ddc
        mov dword ptr [ebp - 024h], edi
        //0064c2f5 8975e0
        mov dword ptr [ebp - 020h], esi
        //0064c2f8 895de4
        mov dword ptr [ebp - 01ch], ebx
        //0064c2fb 894dd8
        mov dword ptr [ebp - 028h], ecx
        //0064c2fe c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0064c305 c745fc01000000
        mov dword ptr [ebp - 4], 1
        //0064c30c c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0064c313 8b55d8
        mov edx, dword ptr [ebp - 028h]
        //0064c316 33c0
        xor eax, eax
        //0064c318 837a1400
        cmp dword ptr [edx + 014h], 0
        //0064c31c 8955e8
        mov dword ptr [ebp - 018h], edx
        //0064c31f 8945ec
        mov dword ptr [ebp - 014h], eax
        //0064c322 0f8e94000000
        jle mesh_64c3bc
        mesh_64c328:
        //0064c328 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0064c32b 8d0c00
        lea ecx, [eax + eax]
        //0064c32e 03c9
        add ecx, ecx
        //0064c330 03c9
        add ecx, ecx
        //0064c332 03c9
        add ecx, ecx
        //0064c334 03c9
        add ecx, ecx
        //0064c336 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0064c339 034a18
        add ecx, dword ptr [edx + 018h]
        //0064c33c 894dd4
        mov dword ptr [ebp - 02ch], ecx
        //0064c33f c745fc02000000
        mov dword ptr [ebp - 4], 2
        //0064c346 c745fc03000000
        mov dword ptr [ebp - 4], 3
        //0064c34d c745fc04000000
        mov dword ptr [ebp - 4], 4
        //0064c354 c745fc03000000
        mov dword ptr [ebp - 4], 3
        //0064c35b 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //0064c35e 8b4808
        mov ecx, dword ptr [eax + 8]
        //0064c361 85c9
        test ecx, ecx
        //0064c363 c7400800000000
        mov dword ptr [eax + 8], 0
        //0064c36a 7405
        je mesh_64c371
        //0064c36c e893bd0300
        call meshReleaseReference
        mesh_64c371:
        //0064c371 c745fc02000000
        mov dword ptr [ebp - 4], 2
        //0064c378 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //0064c37b 8b4804
        mov ecx, dword ptr [eax + 4]
        //0064c37e 85c9
        test ecx, ecx
        //0064c380 c7400400000000
        mov dword ptr [eax + 4], 0
        //0064c387 7405
        je mesh_64c38e
        //0064c389 e876bd0300
        call meshReleaseReference
        mesh_64c38e:
        //0064c38e c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0064c395 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //0064c398 8b08
        mov ecx, dword ptr [eax]
        //0064c39a 85c9
        test ecx, ecx
        //0064c39c c70000000000
        mov dword ptr [eax], 0
        //0064c3a2 7405
        je mesh_64c3a9
        //0064c3a4 e85bbd0300
        call meshReleaseReference
        mesh_64c3a9:
        //0064c3a9 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0064c3ac 40
        inc eax
        //0064c3ad 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0064c3b0 8945ec
        mov dword ptr [ebp - 014h], eax
        //0064c3b3 3b4214
        cmp eax, dword ptr [edx + 014h]
        //0064c3b6 0f8c6cffffff
        jl mesh_64c328
        mesh_64c3bc:
        //0064c3bc 8bc2
        mov eax, edx
        //0064c3be 8b5018
        mov edx, dword ptr [eax + 018h]
        //0064c3c1 85d2
        test edx, edx
        //0064c3c3 7409
        je mesh_64c3ce
        //0064c3c5 8b481c
        mov ecx, dword ptr [eax + 01ch]
        //0064c3c8 8b19
        mov ebx, dword ptr [ecx]
        //0064c3ca 52
        push edx
        //0064c3cb ff5324
        call dword ptr [ebx + 024h]
        mesh_64c3ce:
        //0064c3ce c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0064c3d5 8b55d8
        mov edx, dword ptr [ebp - 028h]
        //0064c3d8 33c0
        xor eax, eax
        //0064c3da 837a0400
        cmp dword ptr [edx + 4], 0
        //0064c3de 8955e8
        mov dword ptr [ebp - 018h], edx
        //0064c3e1 8945ec
        mov dword ptr [ebp - 014h], eax
        //0064c3e4 0f8e94000000
        jle mesh_64c47e
        mesh_64c3ea:
        //0064c3ea 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0064c3ed 8d0c00
        lea ecx, [eax + eax]
        //0064c3f0 03c9
        add ecx, ecx
        //0064c3f2 03c9
        add ecx, ecx
        //0064c3f4 03c9
        add ecx, ecx
        //0064c3f6 03c9
        add ecx, ecx
        //0064c3f8 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0064c3fb 034a08
        add ecx, dword ptr [edx + 8]
        //0064c3fe 894dcc
        mov dword ptr [ebp - 034h], ecx
        //0064c401 c745fc05000000
        mov dword ptr [ebp - 4], 5
        //0064c408 c745fc06000000
        mov dword ptr [ebp - 4], 6
        //0064c40f c745fc07000000
        mov dword ptr [ebp - 4], 7
        //0064c416 c745fc06000000
        mov dword ptr [ebp - 4], 6
        //0064c41d 8b45cc
        mov eax, dword ptr [ebp - 034h]
        //0064c420 8b4808
        mov ecx, dword ptr [eax + 8]
        //0064c423 85c9
        test ecx, ecx
        //0064c425 c7400800000000
        mov dword ptr [eax + 8], 0
        //0064c42c 7405
        je mesh_64c433
        //0064c42e e8d1bc0300
        call meshReleaseReference
        mesh_64c433:
        //0064c433 c745fc05000000
        mov dword ptr [ebp - 4], 5
        //0064c43a 8b45cc
        mov eax, dword ptr [ebp - 034h]
        //0064c43d 8b4804
        mov ecx, dword ptr [eax + 4]
        //0064c440 85c9
        test ecx, ecx
        //0064c442 c7400400000000
        mov dword ptr [eax + 4], 0
        //0064c449 7405
        je mesh_64c450
        //0064c44b e8b4bc0300
        call meshReleaseReference
        mesh_64c450:
        //0064c450 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0064c457 8b45cc
        mov eax, dword ptr [ebp - 034h]
        //0064c45a 8b08
        mov ecx, dword ptr [eax]
        //0064c45c 85c9
        test ecx, ecx
        //0064c45e c70000000000
        mov dword ptr [eax], 0
        //0064c464 7405
        je mesh_64c46b
        //0064c466 e899bc0300
        call meshReleaseReference
        mesh_64c46b:
        //0064c46b 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0064c46e 40
        inc eax
        //0064c46f 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0064c472 8945ec
        mov dword ptr [ebp - 014h], eax
        //0064c475 3b4204
        cmp eax, dword ptr [edx + 4]
        //0064c478 0f8c6cffffff
        jl mesh_64c3ea
        mesh_64c47e:
        //0064c47e 8bc2
        mov eax, edx
        //0064c480 8b5008
        mov edx, dword ptr [eax + 8]
        //0064c483 85d2
        test edx, edx
        //0064c485 7409
        je mesh_64c490
        //0064c487 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //0064c48a 8b19
        mov ebx, dword ptr [ecx]
        //0064c48c 52
        push edx
        //0064c48d ff5324
        call dword ptr [ebx + 024h]
        mesh_64c490:
        //0064c490 8b7ddc
        mov edi, dword ptr [ebp - 024h]
        //0064c493 8b75e0
        mov esi, dword ptr [ebp - 020h]
        //0064c496 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        //0064c499 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0064c49c 64890d00000000
        mov dword ptr fs:[0], ecx
        //0064c4a3 8be5
        mov esp, ebp
        //0064c4a5 5d
        pop ebp
        //0064c4a6 c3
        ret
    }
}
__declspec(naked) void meshNative0064c4a8() {
    __asm {
        //0064c4a8 ff742410
        push dword ptr [esp + 010h]
        //0064c4ac 6a00
        push 0
        //0064c4ae ff742414
        push dword ptr [esp + 014h]
        //0064c4b2 ff742414
        push dword ptr [esp + 014h]
        //0064c4b6 ff742414
        push dword ptr [esp + 014h]
        //0064c4ba e805000000
        call meshNative0064c4c4
        //0064c4bf c21000
        ret 010h
    }
}
__declspec(naked) void meshNative0064c4c4() {
    __asm {
        //0064c4c4 55
        push ebp
        //0064c4c5 8bec
        mov ebp, esp
        //0064c4c7 6aff
        push -1
        //0064c4c9 6882ff8c00
        push offset lrcShaderMeshHandler0064c4c4
        //0064c4ce 64a100000000
        mov eax, dword ptr fs:[0]
        //0064c4d4 50
        push eax
        //0064c4d5 64892500000000
        mov dword ptr fs:[0], esp
        //0064c4dc 81ec88000000
        sub esp, 088h
        //0064c4e2 8965f0
        mov dword ptr [ebp - 010h], esp
        //0064c4e5 897dc8
        mov dword ptr [ebp - 038h], edi
        //0064c4e8 8975cc
        mov dword ptr [ebp - 034h], esi
        //0064c4eb 895dd0
        mov dword ptr [ebp - 030h], ebx
        //0064c4ee 894de4
        mov dword ptr [ebp - 01ch], ecx
        //0064c4f1 33c0
        xor eax, eax
        //0064c4f3 898578ffffff
        mov dword ptr [ebp - 088h], eax
        //0064c4f9 89857cffffff
        mov dword ptr [ebp - 084h], eax
        //0064c4ff c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0064c506 8b4514
        mov eax, dword ptr [ebp + 014h]
        //0064c509 85c0
        test eax, eax
        //0064c50b 0f849b080000
        je mesh_64cdac
        //0064c511 8b4514
        mov eax, dword ptr [ebp + 014h]
        //0064c514 8945dc
        mov dword ptr [ebp - 024h], eax
        mesh_64c517:
        //0064c517 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0064c51e 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        //0064c521 8b4508
        mov eax, dword ptr [ebp + 8]
        //0064c524 c7412000000000
        mov dword ptr [ecx + 020h], 0
        //0064c52b 8b5004
        mov edx, dword ptr [eax + 4]
        //0064c52e 3b11
        cmp edx, dword ptr [ecx]
        //0064c530 8955e0
        mov dword ptr [ebp - 020h], edx
        //0064c533 0f8f23010000
        jg mesh_64c65c
        //0064c539 8b4904
        mov ecx, dword ptr [ecx + 4]
        //0064c53c 8bc2
        mov eax, edx
        //0064c53e 3bc8
        cmp ecx, eax
        //0064c540 7d76
        jge mesh_64c5b8
        //0064c542 3bc8
        cmp ecx, eax
        //0064c544 0f8d68020000
        jge mesh_64c7b2
        mesh_64c54a:
        //0064c54a 8d1409
        lea edx, [ecx + ecx]
        //0064c54d 03d2
        add edx, edx
        //0064c54f 8d1c12
        lea ebx, [edx + edx]
        //0064c552 03db
        add ebx, ebx
        //0064c554 03db
        add ebx, ebx
        //0064c556 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0064c559 8b4008
        mov eax, dword ptr [eax + 8]
        //0064c55c 03d8
        add ebx, eax
        //0064c55e 895dd8
        mov dword ptr [ebp - 028h], ebx
        //0064c561 7448
        je mesh_64c5ab
        //0064c563 c745fc04000000
        mov dword ptr [ebp - 4], 4
        //0064c56a 895dac
        mov dword ptr [ebp - 054h], ebx
        //0064c56d c704d000000000
        mov dword ptr [eax + edx*8], 0
        //0064c574 c745fc05000000
        mov dword ptr [ebp - 4], 5
        //0064c57b c744d00400000000
        mov dword ptr [eax + edx*8 + 4], 0
        //0064c583 c745fc06000000
        mov dword ptr [ebp - 4], 6
        //0064c58a 33db
        xor ebx, ebx
        //0064c58c 895cd008
        mov dword ptr [eax + edx*8 + 8], ebx
        //0064c590 895cd00c
        mov dword ptr [eax + edx*8 + 0ch], ebx
        //0064c594 895cd010
        mov dword ptr [eax + edx*8 + 010h], ebx
        //0064c598 895cd014
        mov dword ptr [eax + edx*8 + 014h], ebx
        //0064c59c 895cd018
        mov dword ptr [eax + edx*8 + 018h], ebx
        //0064c5a0 895cd01c
        mov dword ptr [eax + edx*8 + 01ch], ebx
        //0064c5a4 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        mesh_64c5ab:
        //0064c5ab 41
        inc ecx
        //0064c5ac 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //0064c5af 3bc8
        cmp ecx, eax
        //0064c5b1 7c97
        jl mesh_64c54a
        //0064c5b3 e9fa010000
        jmp mesh_64c7b2
        mesh_64c5b8:
        //0064c5b8 3bc1
        cmp eax, ecx
        //0064c5ba 8945d8
        mov dword ptr [ebp - 028h], eax
        //0064c5bd 0f8def010000
        jge mesh_64c7b2
        mesh_64c5c3:
        //0064c5c3 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0064c5c6 8d0c00
        lea ecx, [eax + eax]
        //0064c5c9 03c9
        add ecx, ecx
        //0064c5cb 03c9
        add ecx, ecx
        //0064c5cd 03c9
        add ecx, ecx
        //0064c5cf 03c9
        add ecx, ecx
        //0064c5d1 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0064c5d4 034a08
        add ecx, dword ptr [edx + 8]
        //0064c5d7 894dbc
        mov dword ptr [ebp - 044h], ecx
        //0064c5da c745fc01000000
        mov dword ptr [ebp - 4], 1
        //0064c5e1 c745fc02000000
        mov dword ptr [ebp - 4], 2
        //0064c5e8 c745fc03000000
        mov dword ptr [ebp - 4], 3
        //0064c5ef c745fc02000000
        mov dword ptr [ebp - 4], 2
        //0064c5f6 8b45bc
        mov eax, dword ptr [ebp - 044h]
        //0064c5f9 8b4808
        mov ecx, dword ptr [eax + 8]
        //0064c5fc 85c9
        test ecx, ecx
        //0064c5fe c7400800000000
        mov dword ptr [eax + 8], 0
        //0064c605 7405
        je mesh_64c60c
        //0064c607 e8f8ba0300
        call meshReleaseReference
        mesh_64c60c:
        //0064c60c c745fc01000000
        mov dword ptr [ebp - 4], 1
        //0064c613 8b45bc
        mov eax, dword ptr [ebp - 044h]
        //0064c616 8b4804
        mov ecx, dword ptr [eax + 4]
        //0064c619 85c9
        test ecx, ecx
        //0064c61b c7400400000000
        mov dword ptr [eax + 4], 0
        //0064c622 7405
        je mesh_64c629
        //0064c624 e8dbba0300
        call meshReleaseReference
        mesh_64c629:
        //0064c629 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0064c630 8b45bc
        mov eax, dword ptr [ebp - 044h]
        //0064c633 8b08
        mov ecx, dword ptr [eax]
        //0064c635 85c9
        test ecx, ecx
        //0064c637 c70000000000
        mov dword ptr [eax], 0
        //0064c63d 7405
        je mesh_64c644
        //0064c63f e8c0ba0300
        call meshReleaseReference
        mesh_64c644:
        //0064c644 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0064c647 40
        inc eax
        //0064c648 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0064c64b 8945d8
        mov dword ptr [ebp - 028h], eax
        //0064c64e 3b4204
        cmp eax, dword ptr [edx + 4]
        //0064c651 0f8c6cffffff
        jl mesh_64c5c3
        //0064c657 e956010000
        jmp mesh_64c7b2
        mesh_64c65c:
        //0064c65c 8bd9
        mov ebx, ecx
        //0064c65e 8b4b0c
        mov ecx, dword ptr [ebx + 0ch]
        //0064c661 8bc2
        mov eax, edx
        //0064c663 894dd4
        mov dword ptr [ebp - 02ch], ecx
        //0064c666 8d1400
        lea edx, [eax + eax]
        //0064c669 03d2
        add edx, edx
        //0064c66b 03d2
        add edx, edx
        //0064c66d 03d2
        add edx, edx
        //0064c66f 03d2
        add edx, edx
        //0064c671 8b31
        mov esi, dword ptr [ecx]
        //0064c673 52
        push edx
        //0064c674 ff7308
        push dword ptr [ebx + 8]
        //0064c677 ff5620
        call dword ptr [esi + 020h]
        //0064c67a 8bd8
        mov ebx, eax
        //0064c67c 8b4dd4
        mov ecx, dword ptr [ebp - 02ch]
        //0064c67f 8b11
        mov edx, dword ptr [ecx]
        //0064c681 53
        push ebx
        //0064c682 ff5208
        call dword ptr [edx + 8]
        //0064c685 85db
        test ebx, ebx
        //0064c687 0f8411070000
        je mesh_64cd9e
        //0064c68d c1e805
        shr eax, 5
        //0064c690 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0064c693 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        //0064c696 8902
        mov dword ptr [edx], eax
        //0064c698 895a08
        mov dword ptr [edx + 8], ebx
        //0064c69b 8b5204
        mov edx, dword ptr [edx + 4]
        //0064c69e 3bd1
        cmp edx, ecx
        //0064c6a0 7d6b
        jge mesh_64c70d
        //0064c6a2 3bd1
        cmp edx, ecx
        //0064c6a4 0f8de6060000
        jge mesh_64cd90
        mesh_64c6aa:
        //0064c6aa 8d0412
        lea eax, [edx + edx]
        //0064c6ad 03c0
        add eax, eax
        //0064c6af 03c0
        add eax, eax
        //0064c6b1 03c0
        add eax, eax
        //0064c6b3 03c0
        add eax, eax
        //0064c6b5 03c3
        add eax, ebx
        //0064c6b7 7440
        je mesh_64c6f9
        //0064c6b9 c745fc0a000000
        mov dword ptr [ebp - 4], 0ah
        //0064c6c0 89458c
        mov dword ptr [ebp - 074h], eax
        //0064c6c3 c70000000000
        mov dword ptr [eax], 0
        //0064c6c9 c745fc0b000000
        mov dword ptr [ebp - 4], 0bh
        //0064c6d0 c7400400000000
        mov dword ptr [eax + 4], 0
        //0064c6d7 c745fc0c000000
        mov dword ptr [ebp - 4], 0ch
        //0064c6de 33c9
        xor ecx, ecx
        //0064c6e0 894808
        mov dword ptr [eax + 8], ecx
        //0064c6e3 89480c
        mov dword ptr [eax + 0ch], ecx
        //0064c6e6 894810
        mov dword ptr [eax + 010h], ecx
        //0064c6e9 894814
        mov dword ptr [eax + 014h], ecx
        //0064c6ec 894818
        mov dword ptr [eax + 018h], ecx
        //0064c6ef 89481c
        mov dword ptr [eax + 01ch], ecx
        //0064c6f2 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        mesh_64c6f9:
        //0064c6f9 42
        inc edx
        //0064c6fa 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //0064c6fd 3bd0
        cmp edx, eax
        //0064c6ff 0f8d8b060000
        jge mesh_64cd90
        //0064c705 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0064c708 8b5808
        mov ebx, dword ptr [eax + 8]
        //0064c70b eb9d
        jmp mesh_64c6aa
        mesh_64c70d:
        //0064c70d 3bca
        cmp ecx, edx
        //0064c70f 894dd8
        mov dword ptr [ebp - 028h], ecx
        //0064c712 0f8d78060000
        jge mesh_64cd90
        mesh_64c718:
        //0064c718 8b55d8
        mov edx, dword ptr [ebp - 028h]
        //0064c71b 8d0c12
        lea ecx, [edx + edx]
        //0064c71e 03c9
        add ecx, ecx
        //0064c720 03c9
        add ecx, ecx
        //0064c722 03c9
        add ecx, ecx
        //0064c724 03c9
        add ecx, ecx
        //0064c726 03cb
        add ecx, ebx
        //0064c728 894d9c
        mov dword ptr [ebp - 064h], ecx
        //0064c72b c745fc07000000
        mov dword ptr [ebp - 4], 7
        //0064c732 c745fc08000000
        mov dword ptr [ebp - 4], 8
        //0064c739 c745fc09000000
        mov dword ptr [ebp - 4], 9
        //0064c740 c745fc08000000
        mov dword ptr [ebp - 4], 8
        //0064c747 8b459c
        mov eax, dword ptr [ebp - 064h]
        //0064c74a 8b4808
        mov ecx, dword ptr [eax + 8]
        //0064c74d 85c9
        test ecx, ecx
        //0064c74f c7400800000000
        mov dword ptr [eax + 8], 0
        //0064c756 7405
        je mesh_64c75d
        //0064c758 e8a7b90300
        call meshReleaseReference
        mesh_64c75d:
        //0064c75d c745fc07000000
        mov dword ptr [ebp - 4], 7
        //0064c764 8b459c
        mov eax, dword ptr [ebp - 064h]
        //0064c767 8b4804
        mov ecx, dword ptr [eax + 4]
        //0064c76a 85c9
        test ecx, ecx
        //0064c76c c7400400000000
        mov dword ptr [eax + 4], 0
        //0064c773 7405
        je mesh_64c77a
        //0064c775 e88ab90300
        call meshReleaseReference
        mesh_64c77a:
        //0064c77a c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0064c781 8b459c
        mov eax, dword ptr [ebp - 064h]
        //0064c784 8b08
        mov ecx, dword ptr [eax]
        //0064c786 85c9
        test ecx, ecx
        //0064c788 c70000000000
        mov dword ptr [eax], 0
        //0064c78e 7405
        je mesh_64c795
        //0064c790 e86fb90300
        call meshReleaseReference
        mesh_64c795:
        //0064c795 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0064c798 40
        inc eax
        //0064c799 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0064c79c 8945d8
        mov dword ptr [ebp - 028h], eax
        //0064c79f 3b4204
        cmp eax, dword ptr [edx + 4]
        //0064c7a2 0f8de8050000
        jge mesh_64cd90
        //0064c7a8 8bc2
        mov eax, edx
        //0064c7aa 8b5808
        mov ebx, dword ptr [eax + 8]
        //0064c7ad e966ffffff
        jmp mesh_64c718
        mesh_64c7b2:
        //0064c7b2 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //0064c7b5 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0064c7b8 894204
        mov dword ptr [edx + 4], eax
        mesh_64c7bb:
        //0064c7bb 33c0
        xor eax, eax
        //0064c7bd 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //0064c7c0 85d2
        test edx, edx
        //0064c7c2 8945d8
        mov dword ptr [ebp - 028h], eax
        //0064c7c5 0f8e6a010000
        jle mesh_64c935
        mesh_64c7cb:
        //0064c7cb 8b7dd8
        mov edi, dword ptr [ebp - 028h]
        //0064c7ce 8d1c3f
        lea ebx, [edi + edi]
        //0064c7d1 03db
        add ebx, ebx
        //0064c7d3 8d0cdb
        lea ecx, [ebx + ebx*8]
        //0064c7d6 8b7508
        mov esi, dword ptr [ebp + 8]
        //0064c7d9 8b5608
        mov edx, dword ptr [esi + 8]
        //0064c7dc 894dd4
        mov dword ptr [ebp - 02ch], ecx
        //0064c7df 8d043f
        lea eax, [edi + edi]
        //0064c7e2 03c0
        add eax, eax
        //0064c7e4 8955e0
        mov dword ptr [ebp - 020h], edx
        //0064c7e7 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        //0064c7ea 8b7308
        mov esi, dword ptr [ebx + 8]
        //0064c7ed 8945e8
        mov dword ptr [ebp - 018h], eax
        //0064c7f0 8b5cc604
        mov ebx, dword ptr [esi + eax*8 + 4]
        //0064c7f4 8b0c11
        mov ecx, dword ptr [ecx + edx]
        //0064c7f7 8975ec
        mov dword ptr [ebp - 014h], esi
        //0064c7fa 85c9
        test ecx, ecx
        //0064c7fc 894cc604
        mov dword ptr [esi + eax*8 + 4], ecx
        //0064c800 7405
        je mesh_64c807
        //0064c802 e8e5b80300
        call meshAddReference
        mesh_64c807:
        //0064c807 85db
        test ebx, ebx
        //0064c809 7407
        je mesh_64c812
        //0064c80b 8bcb
        mov ecx, ebx
        //0064c80d e8f2b80300
        call meshReleaseReference
        mesh_64c812:
        //0064c812 8bc6
        mov eax, esi
        //0064c814 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0064c817 8b4cd004
        mov ecx, dword ptr [eax + edx*8 + 4]
        //0064c81b 8b01
        mov eax, dword ptr [ecx]
        //0064c81d 8b5d18
        mov ebx, dword ptr [ebp + 018h]
        //0064c820 8b7510
        mov esi, dword ptr [ebp + 010h]
        //0064c823 53
        push ebx
        //0064c824 8b7d0c
        mov edi, dword ptr [ebp + 0ch]
        //0064c827 56
        push esi
        //0064c828 57
        push edi
        //0064c829 ff505c
        call dword ptr [eax + 05ch]
        //0064c82c 8945c4
        mov dword ptr [ebp - 03ch], eax
        //0064c82f 85c0
        test eax, eax
        //0064c831 0f8407000000
        je mesh_64c83e
        //0064c837 8bc8
        mov ecx, eax
        //0064c839 e8aeb80300
        call meshAddReference
        mesh_64c83e:
        //0064c83e c745fc0d000000
        mov dword ptr [ebp - 4], 0dh
        //0064c845 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0064c848 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0064c84b 8b1cd0
        mov ebx, dword ptr [eax + edx*8]
        //0064c84e 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        //0064c851 85c9
        test ecx, ecx
        //0064c853 890cd0
        mov dword ptr [eax + edx*8], ecx
        //0064c856 7405
        je mesh_64c85d
        //0064c858 e88fb80300
        call meshAddReference
        mesh_64c85d:
        //0064c85d 85db
        test ebx, ebx
        //0064c85f 7407
        je mesh_64c868
        //0064c861 8bcb
        mov ecx, ebx
        //0064c863 e89cb80300
        call meshReleaseReference
        mesh_64c868:
        //0064c868 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0064c86f 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        //0064c872 85c9
        test ecx, ecx
        //0064c874 c745c400000000
        mov dword ptr [ebp - 03ch], 0
        //0064c87b 7405
        je mesh_64c882
        //0064c87d e882b80300
        call meshReleaseReference
        mesh_64c882:
        //0064c882 8b75e0
        mov esi, dword ptr [ebp - 020h]
        //0064c885 8b7dd4
        mov edi, dword ptr [ebp - 02ch]
        //0064c888 8b443714
        mov eax, dword ptr [edi + esi + 014h]
        //0064c88c 8b5dec
        mov ebx, dword ptr [ebp - 014h]
        //0064c88f 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0064c892 8944d310
        mov dword ptr [ebx + edx*8 + 010h], eax
        //0064c896 8b443718
        mov eax, dword ptr [edi + esi + 018h]
        //0064c89a 8944d314
        mov dword ptr [ebx + edx*8 + 014h], eax
        //0064c89e 8b44371c
        mov eax, dword ptr [edi + esi + 01ch]
        //0064c8a2 8944d318
        mov dword ptr [ebx + edx*8 + 018h], eax
        //0064c8a6 8b443720
        mov eax, dword ptr [edi + esi + 020h]
        //0064c8aa 8944d31c
        mov dword ptr [ebx + edx*8 + 01ch], eax
        //0064c8ae 8b4c3710
        mov ecx, dword ptr [edi + esi + 010h]
        //0064c8b2 894cd30c
        mov dword ptr [ebx + edx*8 + 0ch], ecx
        //0064c8b6 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0064c8b9 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //0064c8bc 014220
        add dword ptr [edx + 020h], eax
        //0064c8bf 8b01
        mov eax, dword ptr [ecx]
        //0064c8c1 ff74370c
        push dword ptr [edi + esi + 0ch]
        //0064c8c5 ff743708
        push dword ptr [edi + esi + 8]
        //0064c8c9 ff10
        call dword ptr [eax]
        //0064c8cb 8945c0
        mov dword ptr [ebp - 040h], eax
        //0064c8ce 85c0
        test eax, eax
        //0064c8d0 0f8407000000
        je mesh_64c8dd
        //0064c8d6 8bc8
        mov ecx, eax
        //0064c8d8 e80fb80300
        call meshAddReference
        mesh_64c8dd:
        //0064c8dd c745fc0e000000
        mov dword ptr [ebp - 4], 0eh
        //0064c8e4 8bc3
        mov eax, ebx
        //0064c8e6 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0064c8e9 8b5cd008
        mov ebx, dword ptr [eax + edx*8 + 8]
        //0064c8ed 8b4dc0
        mov ecx, dword ptr [ebp - 040h]
        //0064c8f0 85c9
        test ecx, ecx
        //0064c8f2 894cd008
        mov dword ptr [eax + edx*8 + 8], ecx
        //0064c8f6 7405
        je mesh_64c8fd
        //0064c8f8 e8efb70300
        call meshAddReference
        mesh_64c8fd:
        //0064c8fd 85db
        test ebx, ebx
        //0064c8ff 7407
        je mesh_64c908
        //0064c901 8bcb
        mov ecx, ebx
        //0064c903 e8fcb70300
        call meshReleaseReference
        mesh_64c908:
        //0064c908 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0064c90f 8b4dc0
        mov ecx, dword ptr [ebp - 040h]
        //0064c912 85c9
        test ecx, ecx
        //0064c914 c745c000000000
        mov dword ptr [ebp - 040h], 0
        //0064c91b 7405
        je mesh_64c922
        //0064c91d e8e2b70300
        call meshReleaseReference
        mesh_64c922:
        //0064c922 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0064c925 40
        inc eax
        //0064c926 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0064c929 8945d8
        mov dword ptr [ebp - 028h], eax
        //0064c92c 3b4204
        cmp eax, dword ptr [edx + 4]
        //0064c92f 0f8c96feffff
        jl mesh_64c7cb
        mesh_64c935:
        //0064c935 8b4508
        mov eax, dword ptr [ebp + 8]
        //0064c938 8b5014
        mov edx, dword ptr [eax + 014h]
        //0064c93b 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        //0064c93e 8955d8
        mov dword ptr [ebp - 028h], edx
        //0064c941 3b5110
        cmp edx, dword ptr [ecx + 010h]
        //0064c944 0f8f23010000
        jg mesh_64ca6d
        //0064c94a 8b4914
        mov ecx, dword ptr [ecx + 014h]
        //0064c94d 8bc2
        mov eax, edx
        //0064c94f 3bc8
        cmp ecx, eax
        //0064c951 7d76
        jge mesh_64c9c9
        //0064c953 3bc8
        cmp ecx, eax
        //0064c955 0f8d6c020000
        jge mesh_64cbc7
        mesh_64c95b:
        //0064c95b 8d1409
        lea edx, [ecx + ecx]
        //0064c95e 03d2
        add edx, edx
        //0064c960 8d1c12
        lea ebx, [edx + edx]
        //0064c963 03db
        add ebx, ebx
        //0064c965 03db
        add ebx, ebx
        //0064c967 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0064c96a 8b4018
        mov eax, dword ptr [eax + 018h]
        //0064c96d 03d8
        add ebx, eax
        //0064c96f 895dd4
        mov dword ptr [ebp - 02ch], ebx
        //0064c972 7448
        je mesh_64c9bc
        //0064c974 c745fc12000000
        mov dword ptr [ebp - 4], 012h
        //0064c97b 895d94
        mov dword ptr [ebp - 06ch], ebx
        //0064c97e c704d000000000
        mov dword ptr [eax + edx*8], 0
        //0064c985 c745fc13000000
        mov dword ptr [ebp - 4], 013h
        //0064c98c c744d00400000000
        mov dword ptr [eax + edx*8 + 4], 0
        //0064c994 c745fc14000000
        mov dword ptr [ebp - 4], 014h
        //0064c99b 33db
        xor ebx, ebx
        //0064c99d 895cd008
        mov dword ptr [eax + edx*8 + 8], ebx
        //0064c9a1 895cd00c
        mov dword ptr [eax + edx*8 + 0ch], ebx
        //0064c9a5 895cd010
        mov dword ptr [eax + edx*8 + 010h], ebx
        //0064c9a9 895cd014
        mov dword ptr [eax + edx*8 + 014h], ebx
        //0064c9ad 895cd018
        mov dword ptr [eax + edx*8 + 018h], ebx
        //0064c9b1 895cd01c
        mov dword ptr [eax + edx*8 + 01ch], ebx
        //0064c9b5 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        mesh_64c9bc:
        //0064c9bc 41
        inc ecx
        //0064c9bd 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0064c9c0 3bc8
        cmp ecx, eax
        //0064c9c2 7c97
        jl mesh_64c95b
        //0064c9c4 e9fe010000
        jmp mesh_64cbc7
        mesh_64c9c9:
        //0064c9c9 3bc1
        cmp eax, ecx
        //0064c9cb 8945e0
        mov dword ptr [ebp - 020h], eax
        //0064c9ce 0f8df3010000
        jge mesh_64cbc7
        mesh_64c9d4:
        //0064c9d4 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //0064c9d7 8d0c00
        lea ecx, [eax + eax]
        //0064c9da 03c9
        add ecx, ecx
        //0064c9dc 03c9
        add ecx, ecx
        //0064c9de 03c9
        add ecx, ecx
        //0064c9e0 03c9
        add ecx, ecx
        //0064c9e2 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0064c9e5 034a18
        add ecx, dword ptr [edx + 018h]
        //0064c9e8 894da4
        mov dword ptr [ebp - 05ch], ecx
        //0064c9eb c745fc0f000000
        mov dword ptr [ebp - 4], 0fh
        //0064c9f2 c745fc10000000
        mov dword ptr [ebp - 4], 010h
        //0064c9f9 c745fc11000000
        mov dword ptr [ebp - 4], 011h
        //0064ca00 c745fc10000000
        mov dword ptr [ebp - 4], 010h
        //0064ca07 8b45a4
        mov eax, dword ptr [ebp - 05ch]
        //0064ca0a 8b4808
        mov ecx, dword ptr [eax + 8]
        //0064ca0d 85c9
        test ecx, ecx
        //0064ca0f c7400800000000
        mov dword ptr [eax + 8], 0
        //0064ca16 7405
        je mesh_64ca1d
        //0064ca18 e8e7b60300
        call meshReleaseReference
        mesh_64ca1d:
        //0064ca1d c745fc0f000000
        mov dword ptr [ebp - 4], 0fh
        //0064ca24 8b45a4
        mov eax, dword ptr [ebp - 05ch]
        //0064ca27 8b4804
        mov ecx, dword ptr [eax + 4]
        //0064ca2a 85c9
        test ecx, ecx
        //0064ca2c c7400400000000
        mov dword ptr [eax + 4], 0
        //0064ca33 7405
        je mesh_64ca3a
        //0064ca35 e8cab60300
        call meshReleaseReference
        mesh_64ca3a:
        //0064ca3a c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0064ca41 8b45a4
        mov eax, dword ptr [ebp - 05ch]
        //0064ca44 8b08
        mov ecx, dword ptr [eax]
        //0064ca46 85c9
        test ecx, ecx
        //0064ca48 c70000000000
        mov dword ptr [eax], 0
        //0064ca4e 7405
        je mesh_64ca55
        //0064ca50 e8afb60300
        call meshReleaseReference
        mesh_64ca55:
        //0064ca55 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //0064ca58 40
        inc eax
        //0064ca59 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0064ca5c 8945e0
        mov dword ptr [ebp - 020h], eax
        //0064ca5f 3b4214
        cmp eax, dword ptr [edx + 014h]
        //0064ca62 0f8c6cffffff
        jl mesh_64c9d4
        //0064ca68 e95a010000
        jmp mesh_64cbc7
        mesh_64ca6d:
        //0064ca6d 8bd9
        mov ebx, ecx
        //0064ca6f 8b4b1c
        mov ecx, dword ptr [ebx + 01ch]
        //0064ca72 8bc2
        mov eax, edx
        //0064ca74 894dd4
        mov dword ptr [ebp - 02ch], ecx
        //0064ca77 8d1400
        lea edx, [eax + eax]
        //0064ca7a 03d2
        add edx, edx
        //0064ca7c 03d2
        add edx, edx
        //0064ca7e 03d2
        add edx, edx
        //0064ca80 03d2
        add edx, edx
        //0064ca82 8b31
        mov esi, dword ptr [ecx]
        //0064ca84 52
        push edx
        //0064ca85 ff7318
        push dword ptr [ebx + 018h]
        //0064ca88 ff5620
        call dword ptr [esi + 020h]
        //0064ca8b 8bd8
        mov ebx, eax
        //0064ca8d 8b4dd4
        mov ecx, dword ptr [ebp - 02ch]
        //0064ca90 8b11
        mov edx, dword ptr [ecx]
        //0064ca92 53
        push ebx
        //0064ca93 ff5208
        call dword ptr [edx + 8]
        //0064ca96 85db
        test ebx, ebx
        //0064ca98 0f84e4020000
        je mesh_64cd82
        //0064ca9e c1e805
        shr eax, 5
        //0064caa1 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0064caa4 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //0064caa7 894210
        mov dword ptr [edx + 010h], eax
        //0064caaa 895a18
        mov dword ptr [edx + 018h], ebx
        //0064caad 8b5214
        mov edx, dword ptr [edx + 014h]
        //0064cab0 3bd1
        cmp edx, ecx
        //0064cab2 7d6e
        jge mesh_64cb22
        //0064cab4 3bd1
        cmp edx, ecx
        //0064cab6 0f8db8020000
        jge mesh_64cd74
        mesh_64cabc:
        //0064cabc 8d0412
        lea eax, [edx + edx]
        //0064cabf 03c0
        add eax, eax
        //0064cac1 03c0
        add eax, eax
        //0064cac3 03c0
        add eax, eax
        //0064cac5 03c0
        add eax, eax
        //0064cac7 03c3
        add eax, ebx
        //0064cac9 7443
        je mesh_64cb0e
        //0064cacb c745fc18000000
        mov dword ptr [ebp - 4], 018h
        //0064cad2 898574ffffff
        mov dword ptr [ebp - 08ch], eax
        //0064cad8 c70000000000
        mov dword ptr [eax], 0
        //0064cade c745fc19000000
        mov dword ptr [ebp - 4], 019h
        //0064cae5 c7400400000000
        mov dword ptr [eax + 4], 0
        //0064caec c745fc1a000000
        mov dword ptr [ebp - 4], 01ah
        //0064caf3 33c9
        xor ecx, ecx
        //0064caf5 894808
        mov dword ptr [eax + 8], ecx
        //0064caf8 89480c
        mov dword ptr [eax + 0ch], ecx
        //0064cafb 894810
        mov dword ptr [eax + 010h], ecx
        //0064cafe 894814
        mov dword ptr [eax + 014h], ecx
        //0064cb01 894818
        mov dword ptr [eax + 018h], ecx
        //0064cb04 89481c
        mov dword ptr [eax + 01ch], ecx
        //0064cb07 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        mesh_64cb0e:
        //0064cb0e 42
        inc edx
        //0064cb0f 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0064cb12 3bd0
        cmp edx, eax
        //0064cb14 0f8d5a020000
        jge mesh_64cd74
        //0064cb1a 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0064cb1d 8b5818
        mov ebx, dword ptr [eax + 018h]
        //0064cb20 eb9a
        jmp mesh_64cabc
        mesh_64cb22:
        //0064cb22 3bca
        cmp ecx, edx
        //0064cb24 894dd4
        mov dword ptr [ebp - 02ch], ecx
        //0064cb27 0f8d47020000
        jge mesh_64cd74
        mesh_64cb2d:
        //0064cb2d 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //0064cb30 8d0c12
        lea ecx, [edx + edx]
        //0064cb33 03c9
        add ecx, ecx
        //0064cb35 03c9
        add ecx, ecx
        //0064cb37 03c9
        add ecx, ecx
        //0064cb39 03c9
        add ecx, ecx
        //0064cb3b 03cb
        add ecx, ebx
        //0064cb3d 894d84
        mov dword ptr [ebp - 07ch], ecx
        //0064cb40 c745fc15000000
        mov dword ptr [ebp - 4], 015h
        //0064cb47 c745fc16000000
        mov dword ptr [ebp - 4], 016h
        //0064cb4e c745fc17000000
        mov dword ptr [ebp - 4], 017h
        //0064cb55 c745fc16000000
        mov dword ptr [ebp - 4], 016h
        //0064cb5c 8b4584
        mov eax, dword ptr [ebp - 07ch]
        //0064cb5f 8b4808
        mov ecx, dword ptr [eax + 8]
        //0064cb62 85c9
        test ecx, ecx
        //0064cb64 c7400800000000
        mov dword ptr [eax + 8], 0
        //0064cb6b 7405
        je mesh_64cb72
        //0064cb6d e892b50300
        call meshReleaseReference
        mesh_64cb72:
        //0064cb72 c745fc15000000
        mov dword ptr [ebp - 4], 015h
        //0064cb79 8b4584
        mov eax, dword ptr [ebp - 07ch]
        //0064cb7c 8b4804
        mov ecx, dword ptr [eax + 4]
        //0064cb7f 85c9
        test ecx, ecx
        //0064cb81 c7400400000000
        mov dword ptr [eax + 4], 0
        //0064cb88 7405
        je mesh_64cb8f
        //0064cb8a e875b50300
        call meshReleaseReference
        mesh_64cb8f:
        //0064cb8f c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0064cb96 8b4584
        mov eax, dword ptr [ebp - 07ch]
        //0064cb99 8b08
        mov ecx, dword ptr [eax]
        //0064cb9b 85c9
        test ecx, ecx
        //0064cb9d c70000000000
        mov dword ptr [eax], 0
        //0064cba3 7405
        je mesh_64cbaa
        //0064cba5 e85ab50300
        call meshReleaseReference
        mesh_64cbaa:
        //0064cbaa 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //0064cbad 40
        inc eax
        //0064cbae 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0064cbb1 8945d4
        mov dword ptr [ebp - 02ch], eax
        //0064cbb4 3b4214
        cmp eax, dword ptr [edx + 014h]
        //0064cbb7 0f8db7010000
        jge mesh_64cd74
        //0064cbbd 8bc2
        mov eax, edx
        //0064cbbf 8b5818
        mov ebx, dword ptr [eax + 018h]
        //0064cbc2 e966ffffff
        jmp mesh_64cb2d
        mesh_64cbc7:
        //0064cbc7 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0064cbca 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0064cbcd 894214
        mov dword ptr [edx + 014h], eax
        mesh_64cbd0:
        //0064cbd0 33c0
        xor eax, eax
        //0064cbd2 8b55d8
        mov edx, dword ptr [ebp - 028h]
        //0064cbd5 85d2
        test edx, edx
        //0064cbd7 8945e0
        mov dword ptr [ebp - 020h], eax
        //0064cbda 0f8e6a010000
        jle mesh_64cd4a
        mesh_64cbe0:
        //0064cbe0 8b7de0
        mov edi, dword ptr [ebp - 020h]
        //0064cbe3 8d1c3f
        lea ebx, [edi + edi]
        //0064cbe6 03db
        add ebx, ebx
        //0064cbe8 8d0cdb
        lea ecx, [ebx + ebx*8]
        //0064cbeb 8b7508
        mov esi, dword ptr [ebp + 8]
        //0064cbee 8b5618
        mov edx, dword ptr [esi + 018h]
        //0064cbf1 894dec
        mov dword ptr [ebp - 014h], ecx
        //0064cbf4 8d043f
        lea eax, [edi + edi]
        //0064cbf7 03c0
        add eax, eax
        //0064cbf9 8955e8
        mov dword ptr [ebp - 018h], edx
        //0064cbfc 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        //0064cbff 8b7318
        mov esi, dword ptr [ebx + 018h]
        //0064cc02 8945d4
        mov dword ptr [ebp - 02ch], eax
        //0064cc05 8b5cc604
        mov ebx, dword ptr [esi + eax*8 + 4]
        //0064cc09 8b0c11
        mov ecx, dword ptr [ecx + edx]
        //0064cc0c 8975d8
        mov dword ptr [ebp - 028h], esi
        //0064cc0f 85c9
        test ecx, ecx
        //0064cc11 894cc604
        mov dword ptr [esi + eax*8 + 4], ecx
        //0064cc15 7405
        je mesh_64cc1c
        //0064cc17 e8d0b40300
        call meshAddReference
        mesh_64cc1c:
        //0064cc1c 85db
        test ebx, ebx
        //0064cc1e 7407
        je mesh_64cc27
        //0064cc20 8bcb
        mov ecx, ebx
        //0064cc22 e8ddb40300
        call meshReleaseReference
        mesh_64cc27:
        //0064cc27 8bc6
        mov eax, esi
        //0064cc29 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //0064cc2c 8b4cd004
        mov ecx, dword ptr [eax + edx*8 + 4]
        //0064cc30 8b01
        mov eax, dword ptr [ecx]
        //0064cc32 8b5d18
        mov ebx, dword ptr [ebp + 018h]
        //0064cc35 8b7510
        mov esi, dword ptr [ebp + 010h]
        //0064cc38 53
        push ebx
        //0064cc39 8b7d0c
        mov edi, dword ptr [ebp + 0ch]
        //0064cc3c 56
        push esi
        //0064cc3d 57
        push edi
        //0064cc3e ff505c
        call dword ptr [eax + 05ch]
        //0064cc41 8945b4
        mov dword ptr [ebp - 04ch], eax
        //0064cc44 85c0
        test eax, eax
        //0064cc46 0f8407000000
        je mesh_64cc53
        //0064cc4c 8bc8
        mov ecx, eax
        //0064cc4e e899b40300
        call meshAddReference
        mesh_64cc53:
        //0064cc53 c745fc1b000000
        mov dword ptr [ebp - 4], 01bh
        //0064cc5a 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0064cc5d 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //0064cc60 8b1cd0
        mov ebx, dword ptr [eax + edx*8]
        //0064cc63 8b4db4
        mov ecx, dword ptr [ebp - 04ch]
        //0064cc66 85c9
        test ecx, ecx
        //0064cc68 890cd0
        mov dword ptr [eax + edx*8], ecx
        //0064cc6b 7405
        je mesh_64cc72
        //0064cc6d e87ab40300
        call meshAddReference
        mesh_64cc72:
        //0064cc72 85db
        test ebx, ebx
        //0064cc74 7407
        je mesh_64cc7d
        //0064cc76 8bcb
        mov ecx, ebx
        //0064cc78 e887b40300
        call meshReleaseReference
        mesh_64cc7d:
        //0064cc7d c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0064cc84 8b4db4
        mov ecx, dword ptr [ebp - 04ch]
        //0064cc87 85c9
        test ecx, ecx
        //0064cc89 c745b400000000
        mov dword ptr [ebp - 04ch], 0
        //0064cc90 7405
        je mesh_64cc97
        //0064cc92 e86db40300
        call meshReleaseReference
        mesh_64cc97:
        //0064cc97 8b75e8
        mov esi, dword ptr [ebp - 018h]
        //0064cc9a 8b7dec
        mov edi, dword ptr [ebp - 014h]
        //0064cc9d 8b443714
        mov eax, dword ptr [edi + esi + 014h]
        //0064cca1 8b5dd8
        mov ebx, dword ptr [ebp - 028h]
        //0064cca4 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //0064cca7 8944d310
        mov dword ptr [ebx + edx*8 + 010h], eax
        //0064ccab 8b443718
        mov eax, dword ptr [edi + esi + 018h]
        //0064ccaf 8944d314
        mov dword ptr [ebx + edx*8 + 014h], eax
        //0064ccb3 8b44371c
        mov eax, dword ptr [edi + esi + 01ch]
        //0064ccb7 8944d318
        mov dword ptr [ebx + edx*8 + 018h], eax
        //0064ccbb 8b443720
        mov eax, dword ptr [edi + esi + 020h]
        //0064ccbf 8944d31c
        mov dword ptr [ebx + edx*8 + 01ch], eax
        //0064ccc3 8b4c3710
        mov ecx, dword ptr [edi + esi + 010h]
        //0064ccc7 894cd30c
        mov dword ptr [ebx + edx*8 + 0ch], ecx
        //0064cccb 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0064ccce 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //0064ccd1 014220
        add dword ptr [edx + 020h], eax
        //0064ccd4 8b01
        mov eax, dword ptr [ecx]
        //0064ccd6 ff74370c
        push dword ptr [edi + esi + 0ch]
        //0064ccda ff743708
        push dword ptr [edi + esi + 8]
        //0064ccde ff10
        call dword ptr [eax]
        //0064cce0 8945b0
        mov dword ptr [ebp - 050h], eax
        //0064cce3 85c0
        test eax, eax
        //0064cce5 0f8407000000
        je mesh_64ccf2
        //0064cceb 8bc8
        mov ecx, eax
        //0064cced e8fab30300
        call meshAddReference
        mesh_64ccf2:
        //0064ccf2 c745fc1c000000
        mov dword ptr [ebp - 4], 01ch
        //0064ccf9 8bc3
        mov eax, ebx
        //0064ccfb 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //0064ccfe 8b5cd008
        mov ebx, dword ptr [eax + edx*8 + 8]
        //0064cd02 8b4db0
        mov ecx, dword ptr [ebp - 050h]
        //0064cd05 85c9
        test ecx, ecx
        //0064cd07 894cd008
        mov dword ptr [eax + edx*8 + 8], ecx
        //0064cd0b 7405
        je mesh_64cd12
        //0064cd0d e8dab30300
        call meshAddReference
        mesh_64cd12:
        //0064cd12 85db
        test ebx, ebx
        //0064cd14 7407
        je mesh_64cd1d
        //0064cd16 8bcb
        mov ecx, ebx
        //0064cd18 e8e7b30300
        call meshReleaseReference
        mesh_64cd1d:
        //0064cd1d c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0064cd24 8b4db0
        mov ecx, dword ptr [ebp - 050h]
        //0064cd27 85c9
        test ecx, ecx
        //0064cd29 c745b000000000
        mov dword ptr [ebp - 050h], 0
        //0064cd30 7405
        je mesh_64cd37
        //0064cd32 e8cdb30300
        call meshReleaseReference
        mesh_64cd37:
        //0064cd37 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //0064cd3a 40
        inc eax
        //0064cd3b 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0064cd3e 8945e0
        mov dword ptr [ebp - 020h], eax
        //0064cd41 3b4214
        cmp eax, dword ptr [edx + 014h]
        //0064cd44 0f8c96feffff
        jl mesh_64cbe0
        mesh_64cd4a:
        //0064cd4a 8b4514
        mov eax, dword ptr [ebp + 014h]
        //0064cd4d 85c0
        test eax, eax
        //0064cd4f 7419
        je mesh_64cd6a
        mesh_64cd51:
        //0064cd51 8b7dc8
        mov edi, dword ptr [ebp - 038h]
        //0064cd54 8b75cc
        mov esi, dword ptr [ebp - 034h]
        //0064cd57 8b5dd0
        mov ebx, dword ptr [ebp - 030h]
        //0064cd5a 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0064cd5d 64890d00000000
        mov dword ptr fs:[0], ecx
        //0064cd64 8be5
        mov esp, ebp
        //0064cd66 5d
        pop ebp
        //0064cd67 c21400
        ret 014h
        mesh_64cd6a:
        //0064cd6a 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //0064cd6d e8baab1500
        call meshDeleteMemory
        //0064cd72 ebdd
        jmp mesh_64cd51
        mesh_64cd74:
        //0064cd74 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0064cd77 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0064cd7a 894214
        mov dword ptr [edx + 014h], eax
        //0064cd7d e94efeffff
        jmp mesh_64cbd0
        mesh_64cd82:
        //0064cd82 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0064cd85 8b5014
        mov edx, dword ptr [eax + 014h]
        //0064cd88 8955d8
        mov dword ptr [ebp - 028h], edx
        //0064cd8b e940feffff
        jmp mesh_64cbd0
        mesh_64cd90:
        //0064cd90 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //0064cd93 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0064cd96 894204
        mov dword ptr [edx + 4], eax
        //0064cd99 e91dfaffff
        jmp mesh_64c7bb
        mesh_64cd9e:
        //0064cd9e 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0064cda1 8b5004
        mov edx, dword ptr [eax + 4]
        //0064cda4 8955e0
        mov dword ptr [ebp - 020h], edx
        //0064cda7 e90ffaffff
        jmp mesh_64c7bb
        mesh_64cdac:
        //0064cdac 8b0d386a9b00
        mov ecx, dword ptr [temporaryAllocator]
        //0064cdb2 8b01
        mov eax, dword ptr [ecx]
        //0064cdb4 6a14
        push 014h
        //0064cdb6 ff5010
        call dword ptr [eax + 010h]
        //0064cdb9 8945dc
        mov dword ptr [ebp - 024h], eax
        //0064cdbc 85c0
        test eax, eax
        //0064cdbe 89856cffffff
        mov dword ptr [ebp - 094h], eax
        //0064cdc4 7430
        je mesh_64cdf6
        //0064cdc6 c7857cffffff01000000
        mov dword ptr [ebp - 084h], 1
        //0064cdd0 8bd0
        mov edx, eax
        //0064cdd2 33c9
        xor ecx, ecx
        //0064cdd4 c702ccec9b00
        mov dword ptr [edx], offset meshDefaultFactoryMethods
        //0064cdda a1286a9b00
        mov eax, dword ptr [defaultAllocator]
        //0064cddf 894a0c
        mov dword ptr [edx + 0ch], ecx
        //0064cde2 894a08
        mov dword ptr [edx + 8], ecx
        //0064cde5 894a04
        mov dword ptr [edx + 4], ecx
        //0064cde8 894210
        mov dword ptr [edx + 010h], eax
        //0064cdeb 898d78ffffff
        mov dword ptr [ebp - 088h], ecx
        //0064cdf1 e921f7ffff
        jmp mesh_64c517
        mesh_64cdf6:
        //0064cdf6 33c0
        xor eax, eax
        //0064cdf8 8945dc
        mov dword ptr [ebp - 024h], eax
        //0064cdfb e917f7ffff
        jmp mesh_64c517
    }
}
__declspec(naked) void meshNative0041b278() {
    __asm {
        //0041b278 57
        push edi
        //0041b279 56
        push esi
        //0041b27a 55
        push ebp
        //0041b27b 53
        push ebx
        //0041b27c 83ec08
        sub esp, 8
        //0041b27f 8bf9
        mov edi, ecx
        //0041b281 8b74241c
        mov esi, dword ptr [esp + 01ch]
        //0041b285 33d2
        xor edx, edx
        //0041b287 8d6f04
        lea ebp, [edi + 4]
        //0041b28a 8b4708
        mov eax, dword ptr [edi + 8]
        //0041b28d 85c0
        test eax, eax
        //0041b28f 0f8eee000000
        jle mesh_41b383
        //0041b295 8b5f0c
        mov ebx, dword ptr [edi + 0ch]
        //0041b298 8d0c12
        lea ecx, [edx + edx]
        //0041b29b 03c9
        add ecx, ecx
        //0041b29d 03c9
        add ecx, ecx
        //0041b29f 893c24
        mov dword ptr [esp], edi
        mesh_41b2a2:
        //0041b2a2 8d3c0b
        lea edi, [ebx + ecx]
        //0041b2a5 3b74d304
        cmp esi, dword ptr [ebx + edx*8 + 4]
        //0041b2a9 0f84dc000000
        je mesh_41b38b
        //0041b2af 83c108
        add ecx, 8
        //0041b2b2 42
        inc edx
        //0041b2b3 3bd0
        cmp edx, eax
        //0041b2b5 7ceb
        jl mesh_41b2a2
        //0041b2b7 8b3c24
        mov edi, dword ptr [esp]
        mesh_41b2ba:
        //0041b2ba 8d4801
        lea ecx, [eax + 1]
        //0041b2bd 8b5704
        mov edx, dword ptr [edi + 4]
        //0041b2c0 3bca
        cmp ecx, edx
        //0041b2c2 7f05
        jg mesh_41b2c9
        //0041b2c4 894f08
        mov dword ptr [edi + 8], ecx
        //0041b2c7 eb55
        jmp mesh_41b31e
        mesh_41b2c9:
        //0041b2c9 7e1b
        jle mesh_41b2e6
        //0041b2cb 83c107
        add ecx, 7
        //0041b2ce b801000080
        mov eax, 080000001h
        //0041b2d3 f7e9
        imul ecx
        //0041b2d5 03d1
        add edx, ecx
        //0041b2d7 c1fa02
        sar edx, 2
        //0041b2da c1f91f
        sar ecx, 01fh
        //0041b2dd 2bd1
        sub edx, ecx
        //0041b2df 03d2
        add edx, edx
        //0041b2e1 03d2
        add edx, edx
        //0041b2e3 8d0c12
        lea ecx, [edx + edx]
        mesh_41b2e6:
        //0041b2e6 8b5710
        mov edx, dword ptr [edi + 010h]
        //0041b2e9 03c9
        add ecx, ecx
        //0041b2eb 03c9
        add ecx, ecx
        //0041b2ed 89542404
        mov dword ptr [esp + 4], edx
        //0041b2f1 03c9
        add ecx, ecx
        //0041b2f3 8b02
        mov eax, dword ptr [edx]
        //0041b2f5 51
        push ecx
        //0041b2f6 8bca
        mov ecx, edx
        //0041b2f8 53
        push ebx
        //0041b2f9 ff5020
        call dword ptr [eax + 020h]
        //0041b2fc 8bd8
        mov ebx, eax
        //0041b2fe 8b4c2404
        mov ecx, dword ptr [esp + 4]
        //0041b302 8b01
        mov eax, dword ptr [ecx]
        //0041b304 53
        push ebx
        //0041b305 ff5008
        call dword ptr [eax + 8]
        //0041b308 85db
        test ebx, ebx
        //0041b30a 7453
        je mesh_41b35f
        //0041b30c c1e803
        shr eax, 3
        //0041b30f 894704
        mov dword ptr [edi + 4], eax
        //0041b312 895f0c
        mov dword ptr [edi + 0ch], ebx
        //0041b315 8b4708
        mov eax, dword ptr [edi + 8]
        //0041b318 8d5001
        lea edx, [eax + 1]
        //0041b31b 895708
        mov dword ptr [edi + 8], edx
        mesh_41b31e:
        //0041b31e 03c0
        add eax, eax
        //0041b320 03c0
        add eax, eax
        //0041b322 03c0
        add eax, eax
        //0041b324 03d8
        add ebx, eax
        //0041b326 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //0041b32c 897304
        mov dword ptr [ebx + 4], esi
        //0041b32f 8b11
        mov edx, dword ptr [ecx]
        //0041b331 6a18
        push 018h
        //0041b333 ff5210
        call dword ptr [edx + 010h]
        //0041b336 8be8
        mov ebp, eax
        //0041b338 85ed
        test ebp, ebp
        //0041b33a 7409
        je mesh_41b345
        //0041b33c 8bcd
        mov ecx, ebp
        //0041b33e e8edbe2200
        call meshConstructVertices
        //0041b343 eb02
        jmp mesh_41b347
        mesh_41b345:
        //0041b345 33ed
        xor ebp, ebp
        mesh_41b347:
        //0041b347 892b
        mov dword ptr [ebx], ebp
        //0041b349 8bcd
        mov ecx, ebp
        //0041b34b 6a00
        push 0
        //0041b34d 56
        push esi
        //0041b34e e801bf2200
        call meshUploadVertices
        //0041b353 8b03
        mov eax, dword ptr [ebx]
        //0041b355 83c408
        add esp, 8
        //0041b358 5b
        pop ebx
        //0041b359 5d
        pop ebp
        //0041b35a 5e
        pop esi
        //0041b35b 5f
        pop edi
        //0041b35c c20800
        ret 8
        mesh_41b35f:
        //0041b35f 8d4f0c
        lea ecx, [edi + 0ch]
        //0041b362 8d5f08
        lea ebx, [edi + 8]
        //0041b365 b808000000
        mov eax, 8
        //0041b36a 50
        push eax
        //0041b36b 8bd5
        mov edx, ebp
        //0041b36d 6a00
        push 0
        //0041b36f 50
        push eax
        //0041b370 6a01
        push 1
        //0041b372 ff7708
        push dword ptr [edi + 8]
        //0041b375 ff7710
        push dword ptr [edi + 010h]
        //0041b378 53
        push ebx
        //0041b379 e8f2b93700
        call lrc_score_host::insertArray
        //0041b37e 8b5f0c
        mov ebx, dword ptr [edi + 0ch]
        //0041b381 eb9b
        jmp mesh_41b31e
        mesh_41b383:
        //0041b383 8b5f0c
        mov ebx, dword ptr [edi + 0ch]
        //0041b386 e92fffffff
        jmp mesh_41b2ba
        mesh_41b38b:
        //0041b38b 8b07
        mov eax, dword ptr [edi]
        //0041b38d 83c408
        add esp, 8
        //0041b390 5b
        pop ebx
        //0041b391 5d
        pop ebp
        //0041b392 5e
        pop esi
        //0041b393 5f
        pop edi
        //0041b394 c20800
        ret 8
    }
}
__declspec(naked) void meshNative00647784() {
    __asm {
        //00647784 57
        push edi
        //00647785 56
        push esi
        //00647786 55
        push ebp
        //00647787 53
        push ebx
        //00647788 83ec08
        sub esp, 8
        //0064778b 8bd9
        mov ebx, ecx
        //0064778d 33ff
        xor edi, edi
        //0064778f 8d4304
        lea eax, [ebx + 4]
        //00647792 8b6b08
        mov ebp, dword ptr [ebx + 8]
        //00647795 890424
        mov dword ptr [esp], eax
        //00647798 85ed
        test ebp, ebp
        //0064779a 7e59
        jle mesh_6477f5
        //0064779c 8d343f
        lea esi, [edi + edi]
        //0064779f 03f6
        add esi, esi
        //006477a1 2bf7
        sub esi, edi
        //006477a3 03f6
        add esi, esi
        //006477a5 03f6
        add esi, esi
        //006477a7 03f6
        add esi, esi
        //006477a9 03730c
        add esi, dword ptr [ebx + 0ch]
        //006477ac 8b542424
        mov edx, dword ptr [esp + 024h]
        //006477b0 8b4c2420
        mov ecx, dword ptr [esp + 020h]
        //006477b4 895c2404
        mov dword ptr [esp + 4], ebx
        //006477b8 8b5c241c
        mov ebx, dword ptr [esp + 01ch]
        mesh_6477bc:
        //006477bc 3b1e
        cmp ebx, dword ptr [esi]
        //006477be 7529
        jne mesh_6477e9
        //006477c0 3b4e04
        cmp ecx, dword ptr [esi + 4]
        //006477c3 7524
        jne mesh_6477e9
        //006477c5 3b5608
        cmp edx, dword ptr [esi + 8]
        //006477c8 751f
        jne mesh_6477e9
        //006477ca 8b442428
        mov eax, dword ptr [esp + 028h]
        //006477ce 3b460c
        cmp eax, dword ptr [esi + 0ch]
        //006477d1 7516
        jne mesh_6477e9
        //006477d3 8b44242c
        mov eax, dword ptr [esp + 02ch]
        //006477d7 3b4610
        cmp eax, dword ptr [esi + 010h]
        //006477da 750d
        jne mesh_6477e9
        //006477dc 8b442430
        mov eax, dword ptr [esp + 030h]
        //006477e0 3b4614
        cmp eax, dword ptr [esi + 014h]
        //006477e3 0f84bc010000
        je mesh_6479a5
        mesh_6477e9:
        //006477e9 83c618
        add esi, 018h
        //006477ec 47
        inc edi
        //006477ed 3bfd
        cmp edi, ebp
        //006477ef 7ccb
        jl mesh_6477bc
        //006477f1 8b5c2404
        mov ebx, dword ptr [esp + 4]
        mesh_6477f5:
        //006477f5 8d7d01
        lea edi, [ebp + 1]
        //006477f8 8b5304
        mov edx, dword ptr [ebx + 4]
        //006477fb 3bfa
        cmp edi, edx
        //006477fd 7f05
        jg mesh_647804
        //006477ff 897b08
        mov dword ptr [ebx + 8], edi
        //00647802 eb69
        jmp mesh_64786d
        mesh_647804:
        //00647804 7e1f
        jle mesh_647825
        //00647806 83c71f
        add edi, 01fh
        //00647809 b801000080
        mov eax, 080000001h
        //0064780e f7ef
        imul edi
        //00647810 03d7
        add edx, edi
        //00647812 c1fa04
        sar edx, 4
        //00647815 c1ff1f
        sar edi, 01fh
        //00647818 2bd7
        sub edx, edi
        //0064781a 03d2
        add edx, edx
        //0064781c 03d2
        add edx, edx
        //0064781e 03d2
        add edx, edx
        //00647820 03d2
        add edx, edx
        //00647822 8d3c12
        lea edi, [edx + edx]
        mesh_647825:
        //00647825 8b7310
        mov esi, dword ptr [ebx + 010h]
        //00647828 8d043f
        lea eax, [edi + edi]
        //0064782b 03c0
        add eax, eax
        //0064782d 2bc7
        sub eax, edi
        //0064782f 03c0
        add eax, eax
        //00647831 03c0
        add eax, eax
        //00647833 03c0
        add eax, eax
        //00647835 8b16
        mov edx, dword ptr [esi]
        //00647837 8bce
        mov ecx, esi
        //00647839 50
        push eax
        //0064783a ff730c
        push dword ptr [ebx + 0ch]
        //0064783d ff5220
        call dword ptr [edx + 020h]
        //00647840 8be8
        mov ebp, eax
        //00647842 8b16
        mov edx, dword ptr [esi]
        //00647844 8bce
        mov ecx, esi
        //00647846 55
        push ebp
        //00647847 ff5208
        call dword ptr [edx + 8]
        //0064784a 8bd0
        mov edx, eax
        //0064784c 85ed
        test ebp, ebp
        //0064784e 0f842c010000
        je mesh_647980
        //00647854 b8abaaaaaa
        mov eax, 0aaaaaaabh
        //00647859 f7e2
        mul edx
        //0064785b c1ea04
        shr edx, 4
        //0064785e 895304
        mov dword ptr [ebx + 4], edx
        //00647861 896b0c
        mov dword ptr [ebx + 0ch], ebp
        //00647864 8b6b08
        mov ebp, dword ptr [ebx + 8]
        //00647867 8d7501
        lea esi, [ebp + 1]
        //0064786a 897308
        mov dword ptr [ebx + 8], esi
        mesh_64786d:
        //0064786d 8d5314
        lea edx, [ebx + 014h]
        //00647870 8b7b18
        mov edi, dword ptr [ebx + 018h]
        //00647873 8b7314
        mov esi, dword ptr [ebx + 014h]
        //00647876 891424
        mov dword ptr [esp], edx
        //00647879 8d5701
        lea edx, [edi + 1]
        //0064787c 3bd6
        cmp edx, esi
        //0064787e 7f05
        jg mesh_647885
        //00647880 895318
        mov dword ptr [ebx + 018h], edx
        //00647883 eb5e
        jmp mesh_6478e3
        mesh_647885:
        //00647885 7e1e
        jle mesh_6478a5
        //00647887 83c720
        add edi, 020h
        //0064788a b801000080
        mov eax, 080000001h
        //0064788f f7ef
        imul edi
        //00647891 03d7
        add edx, edi
        //00647893 c1fa04
        sar edx, 4
        //00647896 c1ff1f
        sar edi, 01fh
        //00647899 2bd7
        sub edx, edi
        //0064789b 03d2
        add edx, edx
        //0064789d 03d2
        add edx, edx
        //0064789f 03d2
        add edx, edx
        //006478a1 03d2
        add edx, edx
        //006478a3 03d2
        add edx, edx
        mesh_6478a5:
        //006478a5 8b7b20
        mov edi, dword ptr [ebx + 020h]
        //006478a8 03d2
        add edx, edx
        //006478aa 03d2
        add edx, edx
        //006478ac 8d3412
        lea esi, [edx + edx]
        //006478af 03f2
        add esi, edx
        //006478b1 8b17
        mov edx, dword ptr [edi]
        //006478b3 56
        push esi
        //006478b4 8bcf
        mov ecx, edi
        //006478b6 ff731c
        push dword ptr [ebx + 01ch]
        //006478b9 ff5220
        call dword ptr [edx + 020h]
        //006478bc 8bf0
        mov esi, eax
        //006478be 8b17
        mov edx, dword ptr [edi]
        //006478c0 8bcf
        mov ecx, edi
        //006478c2 56
        push esi
        //006478c3 ff5208
        call dword ptr [edx + 8]
        //006478c6 8bd0
        mov edx, eax
        //006478c8 85f6
        test esi, esi
        //006478ca 0f848d000000
        je mesh_64795d
        //006478d0 b8abaaaaaa
        mov eax, 0aaaaaaabh
        //006478d5 f7e2
        mul edx
        //006478d7 c1ea03
        shr edx, 3
        //006478da 895314
        mov dword ptr [ebx + 014h], edx
        //006478dd 89731c
        mov dword ptr [ebx + 01ch], esi
        //006478e0 ff4318
        inc dword ptr [ebx + 018h]
        mesh_6478e3:
        //006478e3 8d4c2d00
        lea ecx, [ebp + ebp]
        //006478e7 03c9
        add ecx, ecx
        //006478e9 2bcd
        sub ecx, ebp
        //006478eb 8b7b0c
        mov edi, dword ptr [ebx + 0ch]
        //006478ee 8b74241c
        mov esi, dword ptr [esp + 01ch]
        //006478f2 8b542420
        mov edx, dword ptr [esp + 020h]
        //006478f6 8934cf
        mov dword ptr [edi + ecx*8], esi
        //006478f9 8b730c
        mov esi, dword ptr [ebx + 0ch]
        //006478fc 03ed
        add ebp, ebp
        //006478fe 8954ce04
        mov dword ptr [esi + ecx*8 + 4], edx
        //00647902 8b730c
        mov esi, dword ptr [ebx + 0ch]
        //00647905 8b542424
        mov edx, dword ptr [esp + 024h]
        //00647909 8954ce08
        mov dword ptr [esi + ecx*8 + 8], edx
        //0064790d 8b730c
        mov esi, dword ptr [ebx + 0ch]
        //00647910 8b542428
        mov edx, dword ptr [esp + 028h]
        //00647914 8954ce0c
        mov dword ptr [esi + ecx*8 + 0ch], edx
        //00647918 8b730c
        mov esi, dword ptr [ebx + 0ch]
        //0064791b 8b54242c
        mov edx, dword ptr [esp + 02ch]
        //0064791f 8954ce10
        mov dword ptr [esi + ecx*8 + 010h], edx
        //00647923 8b730c
        mov esi, dword ptr [ebx + 0ch]
        //00647926 8b542430
        mov edx, dword ptr [esp + 030h]
        //0064792a 8954ce14
        mov dword ptr [esi + ecx*8 + 014h], edx
        //0064792e 03ed
        add ebp, ebp
        //00647930 8d542d00
        lea edx, [ebp + ebp]
        //00647934 03d5
        add edx, ebp
        //00647936 8b431c
        mov eax, dword ptr [ebx + 01ch]
        //00647939 8b730c
        mov esi, dword ptr [ebx + 0ch]
        //0064793c 8b5cce08
        mov ebx, dword ptr [esi + ecx*8 + 8]
        //00647940 891c02
        mov dword ptr [edx + eax], ebx
        //00647943 8b6cce0c
        mov ebp, dword ptr [esi + ecx*8 + 0ch]
        //00647947 896c0204
        mov dword ptr [edx + eax + 4], ebp
        //0064794b 8b4cce10
        mov ecx, dword ptr [esi + ecx*8 + 010h]
        //0064794f 894c0208
        mov dword ptr [edx + eax + 8], ecx
        //00647953 83c408
        add esp, 8
        //00647956 5b
        pop ebx
        //00647957 5d
        pop ebp
        //00647958 5e
        pop esi
        //00647959 5f
        pop edi
        //0064795a c21800
        ret 018h
        mesh_64795d:
        //0064795d 8d4b1c
        lea ecx, [ebx + 01ch]
        //00647960 8d7318
        lea esi, [ebx + 018h]
        //00647963 6a20
        push 020h
        //00647965 6a00
        push 0
        //00647967 6a0c
        push 0ch
        //00647969 6a01
        push 1
        //0064796b ff7318
        push dword ptr [ebx + 018h]
        //0064796e ff7320
        push dword ptr [ebx + 020h]
        //00647971 56
        push esi
        //00647972 8b54241c
        mov edx, dword ptr [esp + 01ch]
        //00647976 e8f5f31400
        call lrc_score_host::insertArray
        //0064797b e963ffffff
        jmp mesh_6478e3
        mesh_647980:
        //00647980 8d4b0c
        lea ecx, [ebx + 0ch]
        //00647983 8d4308
        lea eax, [ebx + 8]
        //00647986 6a20
        push 020h
        //00647988 6a00
        push 0
        //0064798a 6a18
        push 018h
        //0064798c 6a01
        push 1
        //0064798e ff7308
        push dword ptr [ebx + 8]
        //00647991 ff7310
        push dword ptr [ebx + 010h]
        //00647994 50
        push eax
        //00647995 8b54241c
        mov edx, dword ptr [esp + 01ch]
        //00647999 e8d2f31400
        call lrc_score_host::insertArray
        //0064799e 8be8
        mov ebp, eax
        //006479a0 e9c8feffff
        jmp mesh_64786d
        mesh_6479a5:
        //006479a5 83c408
        add esp, 8
        //006479a8 5b
        pop ebx
        //006479a9 5d
        pop ebp
        //006479aa 5e
        pop esi
        //006479ab 5f
        pop edi
        //006479ac c21800
        ret 018h
    }
}
__declspec(naked) void meshNative00647da0() {
    __asm {
        //00647da0 55
        push ebp
        //00647da1 8bec
        mov ebp, esp
        //00647da3 6aff
        push -1
        //00647da5 681af88c00
        push offset lrcShaderMeshHandler00647da0
        //00647daa 64a100000000
        mov eax, dword ptr fs:[0]
        //00647db0 50
        push eax
        //00647db1 64892500000000
        mov dword ptr fs:[0], esp
        //00647db8 83ec1c
        sub esp, 01ch
        //00647dbb 8965f0
        mov dword ptr [ebp - 010h], esp
        //00647dbe 897ddc
        mov dword ptr [ebp - 024h], edi
        //00647dc1 8975e0
        mov dword ptr [ebp - 020h], esi
        //00647dc4 895de4
        mov dword ptr [ebp - 01ch], ebx
        //00647dc7 33c0
        xor eax, eax
        //00647dc9 894de8
        mov dword ptr [ebp - 018h], ecx
        //00647dcc 83790400
        cmp dword ptr [ecx + 4], 0
        //00647dd0 8945ec
        mov dword ptr [ebp - 014h], eax
        //00647dd3 7e69
        jle mesh_647e3e
        mesh_647dd5:
        //00647dd5 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00647dd8 8d1400
        lea edx, [eax + eax]
        //00647ddb 03d2
        add edx, edx
        //00647ddd 8d34d2
        lea esi, [edx + edx*8]
        //00647de0 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //00647de3 037108
        add esi, dword ptr [ecx + 8]
        //00647de6 8975d8
        mov dword ptr [ebp - 028h], esi
        //00647de9 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //00647df0 c745fc01000000
        mov dword ptr [ebp - 4], 1
        //00647df7 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //00647dfe 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //00647e01 8b4808
        mov ecx, dword ptr [eax + 8]
        //00647e04 85c9
        test ecx, ecx
        //00647e06 c7400800000000
        mov dword ptr [eax + 8], 0
        //00647e0d 7405
        je mesh_647e14
        //00647e0f e8f0020400
        call meshReleaseReference
        mesh_647e14:
        //00647e14 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //00647e1b 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //00647e1e 8b08
        mov ecx, dword ptr [eax]
        //00647e20 85c9
        test ecx, ecx
        //00647e22 c70000000000
        mov dword ptr [eax], 0
        //00647e28 7405
        je mesh_647e2f
        //00647e2a e8d5020400
        call meshReleaseReference
        mesh_647e2f:
        //00647e2f 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00647e32 40
        inc eax
        //00647e33 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //00647e36 8945ec
        mov dword ptr [ebp - 014h], eax
        //00647e39 3b4204
        cmp eax, dword ptr [edx + 4]
        //00647e3c 7c97
        jl mesh_647dd5
        mesh_647e3e:
        //00647e3e 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //00647e41 8b5008
        mov edx, dword ptr [eax + 8]
        //00647e44 85d2
        test edx, edx
        //00647e46 7409
        je mesh_647e51
        //00647e48 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //00647e4b 8b19
        mov ebx, dword ptr [ecx]
        //00647e4d 52
        push edx
        //00647e4e ff5324
        call dword ptr [ebx + 024h]
        mesh_647e51:
        //00647e51 8b7ddc
        mov edi, dword ptr [ebp - 024h]
        //00647e54 8b75e0
        mov esi, dword ptr [ebp - 020h]
        //00647e57 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        //00647e5a 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //00647e5d 64890d00000000
        mov dword ptr fs:[0], ecx
        //00647e64 8be5
        mov esp, ebp
        //00647e66 5d
        pop ebp
        //00647e67 c3
        ret
    }
}
__declspec(naked) void meshNative00648d08() {
    __asm {
        //00648d08 55
        push ebp
        //00648d09 8bec
        mov ebp, esp
        //00648d0b 6aff
        push -1
        //00648d0d 6884fa8c00
        push offset lrcShaderMeshHandler00648d08
        //00648d12 64a100000000
        mov eax, dword ptr fs:[0]
        //00648d18 50
        push eax
        //00648d19 64892500000000
        mov dword ptr fs:[0], esp
        //00648d20 81ec54010000
        sub esp, 0154h
        //00648d26 8965f0
        mov dword ptr [ebp - 010h], esp
        //00648d29 897d94
        mov dword ptr [ebp - 06ch], edi
        //00648d2c 897598
        mov dword ptr [ebp - 068h], esi
        //00648d2f 895d9c
        mov dword ptr [ebp - 064h], ebx
        //00648d32 8b4508
        mov eax, dword ptr [ebp + 8]
        //00648d35 8b5518
        mov edx, dword ptr [ebp + 018h]
        //00648d38 ff7004
        push dword ptr [eax + 4]
        //00648d3b 6a00
        push 0
        //00648d3d 52
        push edx
        //00648d3e e8dd521700
        call meshFillBytes
        //00648d43 83c40c
        add esp, 0ch
        //00648d46 8b4510
        mov eax, dword ptr [ebp + 010h]
        //00648d49 8b750c
        mov esi, dword ptr [ebp + 0ch]
        //00648d4c 8d1406
        lea edx, [esi + eax]
        //00648d4f 8955c0
        mov dword ptr [ebp - 040h], edx
        //00648d52 3bf2
        cmp esi, edx
        //00648d54 7d33
        jge mesh_648d89
        mesh_648d56:
        //00648d56 8d0cb6
        lea ecx, [esi + esi*4]
        //00648d59 8b5d08
        mov ebx, dword ptr [ebp + 8]
        //00648d5c 8b7b18
        mov edi, dword ptr [ebx + 018h]
        //00648d5f 8b3c8f
        mov edi, dword ptr [edi + ecx*4]
        //00648d62 b801000000
        mov eax, 1
        //00648d67 8b5518
        mov edx, dword ptr [ebp + 018h]
        //00648d6a 880417
        mov byte ptr [edi + edx], al
        //00648d6d 8b7b18
        mov edi, dword ptr [ebx + 018h]
        //00648d70 8b7c8f04
        mov edi, dword ptr [edi + ecx*4 + 4]
        //00648d74 880417
        mov byte ptr [edi + edx], al
        //00648d77 8b5b18
        mov ebx, dword ptr [ebx + 018h]
        //00648d7a 8b4c8b08
        mov ecx, dword ptr [ebx + ecx*4 + 8]
        //00648d7e 880411
        mov byte ptr [ecx + edx], al
        //00648d81 46
        inc esi
        //00648d82 8b45c0
        mov eax, dword ptr [ebp - 040h]
        //00648d85 3bf0
        cmp esi, eax
        //00648d87 7ccd
        jl mesh_648d56
        mesh_648d89:
        //00648d89 8b4520
        mov eax, dword ptr [ebp + 020h]
        //00648d8c 8b5008
        mov edx, dword ptr [eax + 8]
        //00648d8f 8b35286a9b00
        mov esi, dword ptr [defaultAllocator]
        //00648d95 8955bc
        mov dword ptr [ebp - 044h], edx
        //00648d98 b900000000
        mov ecx, 0
        //00648d9d 898d14ffffff
        mov dword ptr [ebp - 0ech], ecx
        //00648da3 898d10ffffff
        mov dword ptr [ebp - 0f0h], ecx
        //00648da9 898d0cffffff
        mov dword ptr [ebp - 0f4h], ecx
        //00648daf 89b518ffffff
        mov dword ptr [ebp - 0e8h], esi
        //00648db5 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //00648dbc 8b15286a9b00
        mov edx, dword ptr [defaultAllocator]
        //00648dc2 b800000000
        mov eax, 0
        //00648dc7 89856cffffff
        mov dword ptr [ebp - 094h], eax
        //00648dcd 898568ffffff
        mov dword ptr [ebp - 098h], eax
        //00648dd3 898564ffffff
        mov dword ptr [ebp - 09ch], eax
        //00648dd9 899570ffffff
        mov dword ptr [ebp - 090h], edx
        //00648ddf c745fc01000000
        mov dword ptr [ebp - 4], 1
        //00648de6 8b75bc
        mov esi, dword ptr [ebp - 044h]
        //00648de9 8b764c
        mov esi, dword ptr [esi + 04ch]
        //00648dec 8b4510
        mov eax, dword ptr [ebp + 010h]
        //00648def 8d1400
        lea edx, [eax + eax]
        //00648df2 03d0
        add edx, eax
        //00648df4 8955a4
        mov dword ptr [ebp - 05ch], edx
        //00648df7 0fafd6
        imul edx, esi
        //00648dfa 85d2
        test edx, edx
        //00648dfc 7e58
        jle mesh_648e56
        //00648dfe 8b9d10ffffff
        mov ebx, dword ptr [ebp - 0f0h]
        //00648e04 8d041a
        lea eax, [edx + ebx]
        //00648e07 3b850cffffff
        cmp eax, dword ptr [ebp - 0f4h]
        //00648e0d 7e47
        jle mesh_648e56
        //00648e0f 8b8d18ffffff
        mov ecx, dword ptr [ebp - 0e8h]
        //00648e15 03db
        add ebx, ebx
        //00648e17 03db
        add ebx, ebx
        //00648e19 894db8
        mov dword ptr [ebp - 048h], ecx
        //00648e1c 03d2
        add edx, edx
        //00648e1e 03d2
        add edx, edx
        //00648e20 03da
        add ebx, edx
        //00648e22 8b01
        mov eax, dword ptr [ecx]
        //00648e24 53
        push ebx
        //00648e25 ffb514ffffff
        push dword ptr [ebp - 0ech]
        //00648e2b ff5020
        call dword ptr [eax + 020h]
        //00648e2e 8bd8
        mov ebx, eax
        //00648e30 8b4db8
        mov ecx, dword ptr [ebp - 048h]
        //00648e33 8b11
        mov edx, dword ptr [ecx]
        //00648e35 53
        push ebx
        //00648e36 ff5208
        call dword ptr [edx + 8]
        //00648e39 85db
        test ebx, ebx
        //00648e3b 0f8408190000
        je mesh_64a749
        //00648e41 c1e802
        shr eax, 2
        //00648e44 89850cffffff
        mov dword ptr [ebp - 0f4h], eax
        //00648e4a 899d14ffffff
        mov dword ptr [ebp - 0ech], ebx
        //00648e50 8b45bc
        mov eax, dword ptr [ebp - 044h]
        //00648e53 8b704c
        mov esi, dword ptr [eax + 04ch]
        mesh_648e56:
        //00648e56 3bb564ffffff
        cmp esi, dword ptr [ebp - 09ch]
        //00648e5c 7f08
        jg mesh_648e66
        //00648e5e 89b568ffffff
        mov dword ptr [ebp - 098h], esi
        //00648e64 eb3e
        jmp mesh_648ea4
        mesh_648e66:
        //00648e66 8b8d70ffffff
        mov ecx, dword ptr [ebp - 090h]
        //00648e6c 8d0436
        lea eax, [esi + esi]
        //00648e6f 03c0
        add eax, eax
        //00648e71 894db8
        mov dword ptr [ebp - 048h], ecx
        //00648e74 8b11
        mov edx, dword ptr [ecx]
        //00648e76 50
        push eax
        //00648e77 ffb56cffffff
        push dword ptr [ebp - 094h]
        //00648e7d ff5220
        call dword ptr [edx + 020h]
        //00648e80 8bd8
        mov ebx, eax
        //00648e82 8b4db8
        mov ecx, dword ptr [ebp - 048h]
        //00648e85 8b11
        mov edx, dword ptr [ecx]
        //00648e87 53
        push ebx
        //00648e88 ff5208
        call dword ptr [edx + 8]
        //00648e8b 85db
        test ebx, ebx
        //00648e8d 7415
        je mesh_648ea4
        //00648e8f 89b568ffffff
        mov dword ptr [ebp - 098h], esi
        //00648e95 c1e802
        shr eax, 2
        //00648e98 898564ffffff
        mov dword ptr [ebp - 09ch], eax
        //00648e9e 899d6cffffff
        mov dword ptr [ebp - 094h], ebx
        mesh_648ea4:
        //00648ea4 8b4dbc
        mov ecx, dword ptr [ebp - 044h]
        //00648ea7 8b593c
        mov ebx, dword ptr [ecx + 03ch]
        //00648eaa 8b4520
        mov eax, dword ptr [ebp + 020h]
        //00648ead 895814
        mov dword ptr [eax + 014h], ebx
        //00648eb0 8b5510
        mov edx, dword ptr [ebp + 010h]
        //00648eb3 33db
        xor ebx, ebx
        //00648eb5 895020
        mov dword ptr [eax + 020h], edx
        //00648eb8 8b7508
        mov esi, dword ptr [ebp + 8]
        //00648ebb 015140
        add dword ptr [ecx + 040h], edx
        //00648ebe 8b4e04
        mov ecx, dword ptr [esi + 4]
        //00648ec1 49
        dec ecx
        //00648ec2 85c9
        test ecx, ecx
        //00648ec4 7c34
        jl mesh_648efa
        mesh_648ec6:
        //00648ec6 8b4518
        mov eax, dword ptr [ebp + 018h]
        //00648ec9 0fb61401
        movzx edx, byte ptr [ecx + eax]
        //00648ecd 85d2
        test edx, edx
        //00648ecf 7424
        je mesh_648ef5
        //00648ed1 8d7901
        lea edi, [ecx + 1]
        //00648ed4 8b7514
        mov esi, dword ptr [ebp + 014h]
        //00648ed7 8b4618
        mov eax, dword ptr [esi + 018h]
        //00648eda 8d1409
        lea edx, [ecx + ecx]
        //00648edd 3b7e14
        cmp edi, dword ptr [esi + 014h]
        //00648ee0 7d08
        jge mesh_648eea
        //00648ee2 8b34b8
        mov esi, dword ptr [eax + edi*4]
        //00648ee5 2b3450
        sub esi, dword ptr [eax + edx*2]
        //00648ee8 eb09
        jmp mesh_648ef3
        mesh_648eea:
        //00648eea 8b7514
        mov esi, dword ptr [ebp + 014h]
        //00648eed 8b7604
        mov esi, dword ptr [esi + 4]
        //00648ef0 2b3450
        sub esi, dword ptr [eax + edx*2]
        mesh_648ef3:
        //00648ef3 03de
        add ebx, esi
        mesh_648ef5:
        //00648ef5 49
        dec ecx
        //00648ef6 85c9
        test ecx, ecx
        //00648ef8 7dcc
        jge mesh_648ec6
        mesh_648efa:
        //00648efa 8b45a4
        mov eax, dword ptr [ebp - 05ch]
        //00648efd 3bc3
        cmp eax, ebx
        //00648eff ba00000000
        mov edx, 0
        //00648f04 7d02
        jge mesh_648f08
        //00648f06 8bd8
        mov ebx, eax
        mesh_648f08:
        //00648f08 8b4dbc
        mov ecx, dword ptr [ebp - 044h]
        //00648f0b 8955b4
        mov dword ptr [ebp - 04ch], edx
        //00648f0e 03593c
        add ebx, dword ptr [ecx + 03ch]
        //00648f11 81fbffff0000
        cmp ebx, 0ffffh
        //00648f17 0f8db0000000
        jge mesh_648fcd
        //00648f1d 8bc1
        mov eax, ecx
        //00648f1f 8d501c
        lea edx, [eax + 01ch]
        //00648f22 8b4da4
        mov ecx, dword ptr [ebp - 05ch]
        //00648f25 8955ac
        mov dword ptr [ebp - 054h], edx
        //00648f28 85c9
        test ecx, ecx
        //00648f2a 0f8ead170000
        jle mesh_64a6dd
        //00648f30 8b5020
        mov edx, dword ptr [eax + 020h]
        //00648f33 8bd9
        mov ebx, ecx
        //00648f35 8d1c13
        lea ebx, [ebx + edx]
        //00648f38 8b401c
        mov eax, dword ptr [eax + 01ch]
        //00648f3b 3bd8
        cmp ebx, eax
        //00648f3d 7f08
        jg mesh_648f47
        //00648f3f 8b45bc
        mov eax, dword ptr [ebp - 044h]
        //00648f42 895820
        mov dword ptr [eax + 020h], ebx
        //00648f45 eb5a
        jmp mesh_648fa1
        mesh_648f47:
        //00648f47 7e1b
        jle mesh_648f64
        //00648f49 83c307
        add ebx, 7
        //00648f4c b801000080
        mov eax, 080000001h
        //00648f51 f7eb
        imul ebx
        //00648f53 03d3
        add edx, ebx
        //00648f55 c1fa02
        sar edx, 2
        //00648f58 c1fb1f
        sar ebx, 01fh
        //00648f5b 2bd3
        sub edx, ebx
        //00648f5d 03d2
        add edx, edx
        //00648f5f 03d2
        add edx, edx
        //00648f61 8d1c12
        lea ebx, [edx + edx]
        mesh_648f64:
        //00648f64 8b45bc
        mov eax, dword ptr [ebp - 044h]
        //00648f67 8b4828
        mov ecx, dword ptr [eax + 028h]
        //00648f6a 03db
        add ebx, ebx
        //00648f6c 894db0
        mov dword ptr [ebp - 050h], ecx
        //00648f6f 8b11
        mov edx, dword ptr [ecx]
        //00648f71 53
        push ebx
        //00648f72 ff7024
        push dword ptr [eax + 024h]
        //00648f75 ff5220
        call dword ptr [edx + 020h]
        //00648f78 8bd8
        mov ebx, eax
        //00648f7a 8b4db0
        mov ecx, dword ptr [ebp - 050h]
        //00648f7d 8b11
        mov edx, dword ptr [ecx]
        //00648f7f 53
        push ebx
        //00648f80 ff5208
        call dword ptr [edx + 8]
        //00648f83 85db
        test ebx, ebx
        //00648f85 0f8429170000
        je mesh_64a6b4
        //00648f8b d1e8
        shr eax, 1
        //00648f8d 8b4dbc
        mov ecx, dword ptr [ebp - 044h]
        //00648f90 8b5120
        mov edx, dword ptr [ecx + 020h]
        //00648f93 89411c
        mov dword ptr [ecx + 01ch], eax
        //00648f96 8b45a4
        mov eax, dword ptr [ebp - 05ch]
        //00648f99 03c2
        add eax, edx
        //00648f9b 895924
        mov dword ptr [ecx + 024h], ebx
        //00648f9e 894120
        mov dword ptr [ecx + 020h], eax
        mesh_648fa1:
        //00648fa1 8b4520
        mov eax, dword ptr [ebp + 020h]
        //00648fa4 8b4dbc
        mov ecx, dword ptr [ebp - 044h]
        //00648fa7 89501c
        mov dword ptr [eax + 01ch], edx
        //00648faa 3b5120
        cmp edx, dword ptr [ecx + 020h]
        //00648fad 0f8deb110000
        jge mesh_64a19e
        mesh_648fb3:
        //00648fb3 8b5dbc
        mov ebx, dword ptr [ebp - 044h]
        //00648fb6 8b4b24
        mov ecx, dword ptr [ebx + 024h]
        //00648fb9 b800020000
        mov eax, 0200h
        //00648fbe 66890451
        mov word ptr [ecx + edx*2], ax
        //00648fc2 42
        inc edx
        //00648fc3 3b5320
        cmp edx, dword ptr [ebx + 020h]
        //00648fc6 7ceb
        jl mesh_648fb3
        //00648fc8 e946170000
        jmp mesh_64a713
        mesh_648fcd:
        //00648fcd 8bc1
        mov eax, ecx
        //00648fcf 8b7820
        mov edi, dword ptr [eax + 020h]
        //00648fd2 85ff
        test edi, edi
        //00648fd4 7461
        je mesh_649037
        //00648fd6 8d582c
        lea ebx, [eax + 02ch]
        //00648fd9 3b3b
        cmp edi, dword ptr [ebx]
        //00648fdb 7f05
        jg mesh_648fe2
        //00648fdd 897b04
        mov dword ptr [ebx + 4], edi
        //00648fe0 eb32
        jmp mesh_649014
        mesh_648fe2:
        //00648fe2 8b4b0c
        mov ecx, dword ptr [ebx + 0ch]
        //00648fe5 8d043f
        lea eax, [edi + edi]
        //00648fe8 03c0
        add eax, eax
        //00648fea 894da8
        mov dword ptr [ebp - 058h], ecx
        //00648fed 8b11
        mov edx, dword ptr [ecx]
        //00648fef 50
        push eax
        //00648ff0 ff7308
        push dword ptr [ebx + 8]
        //00648ff3 ff5220
        call dword ptr [edx + 020h]
        //00648ff6 8bf0
        mov esi, eax
        //00648ff8 8b4da8
        mov ecx, dword ptr [ebp - 058h]
        //00648ffb 8b11
        mov edx, dword ptr [ecx]
        //00648ffd 56
        push esi
        //00648ffe ff5208
        call dword ptr [edx + 8]
        //00649001 85f6
        test esi, esi
        //00649003 0f8402170000
        je mesh_64a70b
        //00649009 897b04
        mov dword ptr [ebx + 4], edi
        //0064900c c1e802
        shr eax, 2
        //0064900f 8903
        mov dword ptr [ebx], eax
        //00649011 897308
        mov dword ptr [ebx + 8], esi
        mesh_649014:
        //00649014 4f
        dec edi
        //00649015 85ff
        test edi, edi
        //00649017 0f8cc8160000
        jl mesh_64a6e5
        mesh_64901d:
        //0064901d 8b45bc
        mov eax, dword ptr [ebp - 044h]
        //00649020 8b5024
        mov edx, dword ptr [eax + 024h]
        //00649023 0fb70c7a
        movzx ecx, word ptr [edx + edi*2]
        //00649027 8b7308
        mov esi, dword ptr [ebx + 8]
        //0064902a 890cbe
        mov dword ptr [esi + edi*4], ecx
        //0064902d 4f
        dec edi
        //0064902e 85ff
        test edi, edi
        //00649030 7deb
        jge mesh_64901d
        //00649032 e9ae160000
        jmp mesh_64a6e5
        mesh_649037:
        //00649037 8d582c
        lea ebx, [eax + 02ch]
        mesh_64903a:
        //0064903a 8b45a4
        mov eax, dword ptr [ebp - 05ch]
        //0064903d 85c0
        test eax, eax
        //0064903f 0f8efc160000
        jle mesh_64a741
        //00649045 8b4304
        mov eax, dword ptr [ebx + 4]
        //00649048 8b55a4
        mov edx, dword ptr [ebp - 05ch]
        //0064904b 8d3402
        lea esi, [edx + eax]
        //0064904e 8b13
        mov edx, dword ptr [ebx]
        //00649050 3bf2
        cmp esi, edx
        //00649052 7f05
        jg mesh_649059
        //00649054 897304
        mov dword ptr [ebx + 4], esi
        //00649057 eb56
        jmp mesh_6490af
        mesh_649059:
        //00649059 7e1b
        jle mesh_649076
        //0064905b 83c607
        add esi, 7
        //0064905e b801000080
        mov eax, 080000001h
        //00649063 f7ee
        imul esi
        //00649065 03d6
        add edx, esi
        //00649067 c1fa02
        sar edx, 2
        //0064906a c1fe1f
        sar esi, 01fh
        //0064906d 2bd6
        sub edx, esi
        //0064906f 03d2
        add edx, edx
        //00649071 03d2
        add edx, edx
        //00649073 8d3412
        lea esi, [edx + edx]
        mesh_649076:
        //00649076 8b4b0c
        mov ecx, dword ptr [ebx + 0ch]
        //00649079 03f6
        add esi, esi
        //0064907b 03f6
        add esi, esi
        //0064907d 894db0
        mov dword ptr [ebp - 050h], ecx
        //00649080 8b01
        mov eax, dword ptr [ecx]
        //00649082 56
        push esi
        //00649083 ff7308
        push dword ptr [ebx + 8]
        //00649086 ff5020
        call dword ptr [eax + 020h]
        //00649089 8bf0
        mov esi, eax
        //0064908b 8b4db0
        mov ecx, dword ptr [ebp - 050h]
        //0064908e 8b11
        mov edx, dword ptr [ecx]
        //00649090 56
        push esi
        //00649091 ff5208
        call dword ptr [edx + 8]
        //00649094 85f6
        test esi, esi
        //00649096 0f8482160000
        je mesh_64a71e
        //0064909c c1e802
        shr eax, 2
        //0064909f 8b55a4
        mov edx, dword ptr [ebp - 05ch]
        //006490a2 8903
        mov dword ptr [ebx], eax
        //006490a4 8b4304
        mov eax, dword ptr [ebx + 4]
        //006490a7 03d0
        add edx, eax
        //006490a9 897308
        mov dword ptr [ebx + 8], esi
        //006490ac 895304
        mov dword ptr [ebx + 4], edx
        mesh_6490af:
        //006490af 8b5520
        mov edx, dword ptr [ebp + 020h]
        //006490b2 89421c
        mov dword ptr [edx + 01ch], eax
        //006490b5 3b4304
        cmp eax, dword ptr [ebx + 4]
        //006490b8 7d16
        jge mesh_6490d0
        mesh_6490ba:
        //006490ba 8b5308
        mov edx, dword ptr [ebx + 8]
        //006490bd c7048200020000
        mov dword ptr [edx + eax*4], 0200h
        //006490c4 40
        inc eax
        //006490c5 3b4304
        cmp eax, dword ptr [ebx + 4]
        //006490c8 7cf0
        jl mesh_6490ba
        //006490ca 8b4520
        mov eax, dword ptr [ebp + 020h]
        //006490cd 8b401c
        mov eax, dword ptr [eax + 01ch]
        mesh_6490d0:
        //006490d0 03c0
        add eax, eax
        //006490d2 03c0
        add eax, eax
        //006490d4 33d2
        xor edx, edx
        //006490d6 034308
        add eax, dword ptr [ebx + 8]
        //006490d9 8b7508
        mov esi, dword ptr [ebp + 8]
        //006490dc 8b4d0c
        mov ecx, dword ptr [ebp + 0ch]
        //006490df 8955d0
        mov dword ptr [ebp - 030h], edx
        //006490e2 8b5604
        mov edx, dword ptr [esi + 4]
        //006490e5 f7d9
        neg ecx
        //006490e7 03c9
        add ecx, ecx
        //006490e9 03c9
        add ecx, ecx
        //006490eb 8d1c09
        lea ebx, [ecx + ecx]
        //006490ee 03d9
        add ebx, ecx
        //006490f0 03d8
        add ebx, eax
        //006490f2 895da0
        mov dword ptr [ebp - 060h], ebx
        //006490f5 8d86e0010000
        lea eax, [esi + 01e0h]
        //006490fb 8945e8
        mov dword ptr [ebp - 018h], eax
        mesh_6490fe:
        //006490fe 8b45d0
        mov eax, dword ptr [ebp - 030h]
        //00649101 3bc2
        cmp eax, edx
        //00649103 0f8de2040000
        jge mesh_6495eb
        //00649109 8b4d18
        mov ecx, dword ptr [ebp + 018h]
        //0064910c 0fb61c08
        movzx ebx, byte ptr [eax + ecx]
        //00649110 85db
        test ebx, ebx
        //00649112 750b
        jne mesh_64911f
        //00649114 8d4801
        lea ecx, [eax + 1]
        //00649117 894db8
        mov dword ptr [ebp - 048h], ecx
        //0064911a e9e2030000
        jmp mesh_649501
        mesh_64911f:
        //0064911f 8b8510ffffff
        mov eax, dword ptr [ebp - 0f0h]
        //00649125 8b55b4
        mov edx, dword ptr [ebp - 04ch]
        //00649128 8b4dd0
        mov ecx, dword ptr [ebp - 030h]
        //0064912b 8945b0
        mov dword ptr [ebp - 050h], eax
        //0064912e 8d7101
        lea esi, [ecx + 1]
        //00649131 8b7d14
        mov edi, dword ptr [ebp + 014h]
        //00649134 8955ac
        mov dword ptr [ebp - 054h], edx
        //00649137 8b4718
        mov eax, dword ptr [edi + 018h]
        //0064913a 8d1c09
        lea ebx, [ecx + ecx]
        //0064913d 8975b8
        mov dword ptr [ebp - 048h], esi
        //00649140 3b7714
        cmp esi, dword ptr [edi + 014h]
        //00649143 895dcc
        mov dword ptr [ebp - 034h], ebx
        //00649146 7d10
        jge mesh_649158
        //00649148 8bd6
        mov edx, esi
        //0064914a 8b1c90
        mov ebx, dword ptr [eax + edx*4]
        //0064914d 8b4dcc
        mov ecx, dword ptr [ebp - 034h]
        //00649150 2b1c48
        sub ebx, dword ptr [eax + ecx*2]
        //00649153 895dd4
        mov dword ptr [ebp - 02ch], ebx
        //00649156 eb0f
        jmp mesh_649167
        mesh_649158:
        //00649158 8b5514
        mov edx, dword ptr [ebp + 014h]
        //0064915b 8b5a04
        mov ebx, dword ptr [edx + 4]
        //0064915e 8b4dcc
        mov ecx, dword ptr [ebp - 034h]
        //00649161 2b1c48
        sub ebx, dword ptr [eax + ecx*2]
        //00649164 895dd4
        mov dword ptr [ebp - 02ch], ebx
        mesh_649167:
        //00649167 33c0
        xor eax, eax
        //00649169 8945e0
        mov dword ptr [ebp - 020h], eax
        mesh_64916c:
        //0064916c 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //0064916f 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //00649172 3bc2
        cmp eax, edx
        //00649174 0f8d81030000
        jge mesh_6494fb
        //0064917a 8b5d14
        mov ebx, dword ptr [ebp + 014h]
        //0064917d 8b5318
        mov edx, dword ptr [ebx + 018h]
        //00649180 8b4dcc
        mov ecx, dword ptr [ebp - 034h]
        //00649183 8b7308
        mov esi, dword ptr [ebx + 8]
        //00649186 03044a
        add eax, dword ptr [edx + ecx*2]
        //00649189 8b3c86
        mov edi, dword ptr [esi + eax*4]
        //0064918c 8b450c
        mov eax, dword ptr [ebp + 0ch]
        //0064918f 897dec
        mov dword ptr [ebp - 014h], edi
        //00649192 3bf8
        cmp edi, eax
        //00649194 0f8c59030000
        jl mesh_6494f3
        //0064919a 8b55c0
        mov edx, dword ptr [ebp - 040h]
        //0064919d 8bc7
        mov eax, edi
        //0064919f 3bc2
        cmp eax, edx
        //006491a1 0f8d4c030000
        jge mesh_6494f3
        //006491a7 33db
        xor ebx, ebx
        //006491a9 8d0c80
        lea ecx, [eax + eax*4]
        //006491ac 03c9
        add ecx, ecx
        //006491ae 03c9
        add ecx, ecx
        //006491b0 8b5508
        mov edx, dword ptr [ebp + 8]
        //006491b3 034a18
        add ecx, dword ptr [edx + 018h]
        mesh_6491b6:
        //006491b6 8d141b
        lea edx, [ebx + ebx]
        //006491b9 03d2
        add edx, edx
        //006491bb 8b45d0
        mov eax, dword ptr [ebp - 030h]
        //006491be 8955e4
        mov dword ptr [ebp - 01ch], edx
        //006491c1 3b0411
        cmp eax, dword ptr [ecx + edx]
        //006491c4 740e
        je mesh_6491d4
        //006491c6 43
        inc ebx
        //006491c7 83fb02
        cmp ebx, 2
        //006491ca 7cea
        jl mesh_6491b6
        //006491cc 03db
        add ebx, ebx
        //006491ce 8d041b
        lea eax, [ebx + ebx]
        //006491d1 8945e4
        mov dword ptr [ebp - 01ch], eax
        mesh_6491d4:
        //006491d4 33db
        xor ebx, ebx
        mesh_6491d6:
        //006491d6 8bb568ffffff
        mov esi, dword ptr [ebp - 098h]
        //006491dc 3bde
        cmp ebx, esi
        //006491de 0f8d8b010000
        jge mesh_64936f
        //006491e4 bfffffffff
        mov edi, 0ffffffffh
        //006491e9 8d341b
        lea esi, [ebx + ebx]
        //006491ec 03f6
        add esi, esi
        //006491ee 2bf3
        sub esi, ebx
        //006491f0 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //006491f3 8b4d08
        mov ecx, dword ptr [ebp + 8]
        //006491f6 ff74f004
        push dword ptr [eax + esi*8 + 4]
        //006491fa ff34f0
        push dword ptr [eax + esi*8]
        //006491fd e8c21b0500
        call meshNative0069adc4
        //00649202 85c0
        test eax, eax
        //00649204 7c34
        jl mesh_64923a
        //00649206 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //00649209 8b5208
        mov edx, dword ptr [edx + 8]
        //0064920c 03c0
        add eax, eax
        //0064920e 03c0
        add eax, eax
        //00649210 8d04c0
        lea eax, [eax + eax*8]
        //00649213 837c100400
        cmp dword ptr [eax + edx + 4], 0
        //00649218 0f8442010000
        je mesh_649360
        //0064921e 8b4dec
        mov ecx, dword ptr [ebp - 014h]
        //00649221 8d3409
        lea esi, [ecx + ecx]
        //00649224 03f6
        add esi, esi
        //00649226 8d3c36
        lea edi, [esi + esi]
        //00649229 03fe
        add edi, esi
        //0064922b 037c1008
        add edi, dword ptr [eax + edx + 8]
        //0064922f 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //00649232 8b3c07
        mov edi, dword ptr [edi + eax]
        //00649235 e926010000
        jmp mesh_649360
        mesh_64923a:
        //0064923a 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //0064923d 8b04f0
        mov eax, dword ptr [eax + esi*8]
        //00649240 85c0
        test eax, eax
        //00649242 0f843a030000
        je mesh_649582
        //00649248 83f801
        cmp eax, 1
        //0064924b 0f84d5000000
        je mesh_649326
        //00649251 83f802
        cmp eax, 2
        //00649254 7561
        jne mesh_6492b7
        //00649256 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //00649259 8b44f004
        mov eax, dword ptr [eax + esi*8 + 4]
        //0064925d 85c0
        test eax, eax
        //0064925f 7c02
        jl mesh_649263
        //00649261 7e23
        jle mesh_649286
        mesh_649263:
        //00649263 b944289f00
        mov ecx, offset meshData009f2844
        //00649268 ba50020000
        mov edx, 0250h
        //0064926d e8eab21400
        call meshDiagnosticContext
        //00649272 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //00649275 ff74f004
        push dword ptr [eax + esi*8 + 4]
        //00649279 68b4289f00
        push offset meshData009f28b4
        //0064927e e819b01400
        call meshDiagnosticFatal
        //00649283 83c408
        add esp, 8
        mesh_649286:
        //00649286 8b4508
        mov eax, dword ptr [ebp + 8]
        //00649289 83b87401000000
        cmp dword ptr [eax + 0174h], 0
        //00649290 0f84ca000000
        je mesh_649360
        //00649296 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00649299 8d1400
        lea edx, [eax + eax]
        //0064929c 03d2
        add edx, edx
        //0064929e 8d3412
        lea esi, [edx + edx]
        //006492a1 03f2
        add esi, edx
        //006492a3 8b4d08
        mov ecx, dword ptr [ebp + 8]
        //006492a6 03b178010000
        add esi, dword ptr [ecx + 0178h]
        //006492ac 8b7de4
        mov edi, dword ptr [ebp - 01ch]
        //006492af 8b3c3e
        mov edi, dword ptr [esi + edi]
        //006492b2 e9a9000000
        jmp mesh_649360
        mesh_6492b7:
        //006492b7 83f803
        cmp eax, 3
        //006492ba 7546
        jne mesh_649302
        //006492bc 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //006492bf 8b44f004
        mov eax, dword ptr [eax + esi*8 + 4]
        //006492c3 85c0
        test eax, eax
        //006492c5 0f8c41020000
        jl mesh_64950c
        //006492cb 83f80a
        cmp eax, 0ah
        //006492ce 0f8d38020000
        jge mesh_64950c
        mesh_6492d4:
        //006492d4 03c0
        add eax, eax
        //006492d6 8b5508
        mov edx, dword ptr [ebp + 8]
        //006492d9 83bcc2c400000000
        cmp dword ptr [edx + eax*8 + 0c4h], 0
        //006492e1 747d
        je mesh_649360
        //006492e3 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //006492e6 8d0c12
        lea ecx, [edx + edx]
        //006492e9 03c9
        add ecx, ecx
        //006492eb 8d3c09
        lea edi, [ecx + ecx]
        //006492ee 03f9
        add edi, ecx
        //006492f0 8b7508
        mov esi, dword ptr [ebp + 8]
        //006492f3 03bcc6c8000000
        add edi, dword ptr [esi + eax*8 + 0c8h]
        //006492fa 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //006492fd 8b3c07
        mov edi, dword ptr [edi + eax]
        //00649300 eb5e
        jmp mesh_649360
        mesh_649302:
        //00649302 b944289f00
        mov ecx, offset meshData009f2844
        //00649307 ba5b020000
        mov edx, 025bh
        //0064930c e84bb21400
        call meshDiagnosticContext
        //00649311 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //00649314 ff34f0
        push dword ptr [eax + esi*8]
        //00649317 68e4289f00
        push offset meshData009f28e4
        //0064931c e87baf1400
        call meshDiagnosticFatal
        //00649321 83c408
        add esp, 8
        //00649324 eb3a
        jmp mesh_649360
        mesh_649326:
        //00649326 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //00649329 837cf00400
        cmp dword ptr [eax + esi*8 + 4], 0
        //0064932e 0f8526020000
        jne mesh_64955a
        mesh_649334:
        //00649334 8b4508
        mov eax, dword ptr [ebp + 8]
        //00649337 83b8a401000000
        cmp dword ptr [eax + 01a4h], 0
        //0064933e 0f84f7010000
        je mesh_64953b
        mesh_649344:
        //00649344 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //00649347 8d1400
        lea edx, [eax + eax]
        //0064934a 03d2
        add edx, edx
        //0064934c 8d3412
        lea esi, [edx + edx]
        //0064934f 03f2
        add esi, edx
        //00649351 8b4d08
        mov ecx, dword ptr [ebp + 8]
        //00649354 03b1a8010000
        add esi, dword ptr [ecx + 01a8h]
        //0064935a 8b7de4
        mov edi, dword ptr [ebp - 01ch]
        //0064935d 8b3c3e
        mov edi, dword ptr [esi + edi]
        mesh_649360:
        //00649360 8b856cffffff
        mov eax, dword ptr [ebp - 094h]
        //00649366 893c98
        mov dword ptr [eax + ebx*4], edi
        //00649369 43
        inc ebx
        //0064936a e967feffff
        jmp mesh_6491d6
        mesh_64936f:
        //0064936f 8b55b0
        mov edx, dword ptr [ebp - 050h]
        //00649372 8b45ac
        mov eax, dword ptr [ebp - 054h]
        //00649375 8b8d10ffffff
        mov ecx, dword ptr [ebp - 0f0h]
        //0064937b 8955dc
        mov dword ptr [ebp - 024h], edx
        //0064937e 3bd1
        cmp edx, ecx
        //00649380 8945d8
        mov dword ptr [ebp - 028h], eax
        //00649383 894da4
        mov dword ptr [ebp - 05ch], ecx
        //00649386 7d4c
        jge mesh_6493d4
        //00649388 8b8514ffffff
        mov eax, dword ptr [ebp - 0ech]
        //0064938e 8b956cffffff
        mov edx, dword ptr [ebp - 094h]
        //00649394 8d0c36
        lea ecx, [esi + esi]
        //00649397 8945a8
        mov dword ptr [ebp - 058h], eax
        //0064939a 03c9
        add ecx, ecx
        //0064939c 8955c4
        mov dword ptr [ebp - 03ch], edx
        //0064939f 894dc8
        mov dword ptr [ebp - 038h], ecx
        mesh_6493a2:
        //006493a2 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //006493a5 8d1c00
        lea ebx, [eax + eax]
        //006493a8 03db
        add ebx, ebx
        //006493aa 035da8
        add ebx, dword ptr [ebp - 058h]
        //006493ad 8b55c8
        mov edx, dword ptr [ebp - 038h]
        //006493b0 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        //006493b3 52
        push edx
        //006493b4 51
        push ecx
        //006493b5 53
        push ebx
        //006493b6 e82d6c1800
        call meshCompareBytes
        //006493bb 83c40c
        add esp, 0ch
        //006493be 85c0
        test eax, eax
        //006493c0 7412
        je mesh_6493d4
        //006493c2 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //006493c5 03c6
        add eax, esi
        //006493c7 8b55a4
        mov edx, dword ptr [ebp - 05ch]
        //006493ca 8945dc
        mov dword ptr [ebp - 024h], eax
        //006493cd ff45d8
        inc dword ptr [ebp - 028h]
        //006493d0 3bc2
        cmp eax, edx
        //006493d2 7cce
        jl mesh_6493a2
        mesh_6493d4:
        //006493d4 8b55a4
        mov edx, dword ptr [ebp - 05ch]
        //006493d7 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //006493da 3bc2
        cmp eax, edx
        //006493dc 0f8cf3000000
        jl mesh_6494d5
        //006493e2 8b856cffffff
        mov eax, dword ptr [ebp - 094h]
        //006493e8 85f6
        test esi, esi
        //006493ea 8945a8
        mov dword ptr [ebp - 058h], eax
        //006493ed 0f8ed8000000
        jle mesh_6494cb
        //006493f3 8bc2
        mov eax, edx
        //006493f5 8d1430
        lea edx, [eax + esi]
        //006493f8 8b850cffffff
        mov eax, dword ptr [ebp - 0f4h]
        //006493fe 3bd0
        cmp edx, eax
        //00649400 7f3a
        jg mesh_64943c
        //00649402 8b45a8
        mov eax, dword ptr [ebp - 058h]
        //00649405 85c0
        test eax, eax
        //00649407 7428
        je mesh_649431
        //00649409 8b4da4
        mov ecx, dword ptr [ebp - 05ch]
        //0064940c 03c9
        add ecx, ecx
        //0064940e 03c9
        add ecx, ecx
        //00649410 038d14ffffff
        add ecx, dword ptr [ebp - 0ech]
        //00649416 8d0436
        lea eax, [esi + esi]
        //00649419 03c0
        add eax, eax
        //0064941b 50
        push eax
        //0064941c 8b55a8
        mov edx, dword ptr [ebp - 058h]
        //0064941f 52
        push edx
        //00649420 51
        push ecx
        //00649421 e83a4a1700
        call meshCopyBytes
        //00649426 83c40c
        add esp, 0ch
        //00649429 8b9510ffffff
        mov edx, dword ptr [ebp - 0f0h]
        //0064942f 03d6
        add edx, esi
        mesh_649431:
        //00649431 899510ffffff
        mov dword ptr [ebp - 0f0h], edx
        //00649437 e98f000000
        jmp mesh_6494cb
        mesh_64943c:
        //0064943c 7e1e
        jle mesh_64945c
        //0064943e 8b4da4
        mov ecx, dword ptr [ebp - 05ch]
        //00649441 8d5c3107
        lea ebx, [ecx + esi + 7]
        //00649445 b801000080
        mov eax, 080000001h
        //0064944a f7eb
        imul ebx
        //0064944c 03d3
        add edx, ebx
        //0064944e c1fa02
        sar edx, 2
        //00649451 c1fb1f
        sar ebx, 01fh
        //00649454 2bd3
        sub edx, ebx
        //00649456 03d2
        add edx, edx
        //00649458 03d2
        add edx, edx
        //0064945a 03d2
        add edx, edx
        mesh_64945c:
        //0064945c 8b8d18ffffff
        mov ecx, dword ptr [ebp - 0e8h]
        //00649462 03d2
        add edx, edx
        //00649464 03d2
        add edx, edx
        //00649466 894da4
        mov dword ptr [ebp - 05ch], ecx
        //00649469 8b01
        mov eax, dword ptr [ecx]
        //0064946b 52
        push edx
        //0064946c ffb514ffffff
        push dword ptr [ebp - 0ech]
        //00649472 ff5020
        call dword ptr [eax + 020h]
        //00649475 8bd8
        mov ebx, eax
        //00649477 8b4da4
        mov ecx, dword ptr [ebp - 05ch]
        //0064947a 8b11
        mov edx, dword ptr [ecx]
        //0064947c 53
        push ebx
        //0064947d ff5208
        call dword ptr [edx + 8]
        //00649480 85db
        test ebx, ebx
        //00649482 0f8431010000
        je mesh_6495b9
        //00649488 c1e802
        shr eax, 2
        //0064948b 8b8d10ffffff
        mov ecx, dword ptr [ebp - 0f0h]
        //00649491 8b55a8
        mov edx, dword ptr [ebp - 058h]
        //00649494 89850cffffff
        mov dword ptr [ebp - 0f4h], eax
        //0064949a 85d2
        test edx, edx
        //0064949c 899d14ffffff
        mov dword ptr [ebp - 0ech], ebx
        //006494a2 741f
        je mesh_6494c3
        //006494a4 03c9
        add ecx, ecx
        //006494a6 03c9
        add ecx, ecx
        //006494a8 03d9
        add ebx, ecx
        //006494aa 8d1436
        lea edx, [esi + esi]
        //006494ad 03d2
        add edx, edx
        //006494af 8b4da8
        mov ecx, dword ptr [ebp - 058h]
        //006494b2 52
        push edx
        //006494b3 51
        push ecx
        //006494b4 53
        push ebx
        //006494b5 e8a6491700
        call meshCopyBytes
        //006494ba 83c40c
        add esp, 0ch
        //006494bd 8b8d10ffffff
        mov ecx, dword ptr [ebp - 0f0h]
        mesh_6494c3:
        //006494c3 03ce
        add ecx, esi
        //006494c5 898d10ffffff
        mov dword ptr [ebp - 0f0h], ecx
        mesh_6494cb:
        //006494cb 8b45b4
        mov eax, dword ptr [ebp - 04ch]
        //006494ce 8945d8
        mov dword ptr [ebp - 028h], eax
        //006494d1 40
        inc eax
        //006494d2 8945b4
        mov dword ptr [ebp - 04ch], eax
        mesh_6494d5:
        //006494d5 8b4520
        mov eax, dword ptr [ebp + 020h]
        //006494d8 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //006494db 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //006494de 034814
        add ecx, dword ptr [eax + 014h]
        //006494e1 03d2
        add edx, edx
        //006494e3 03d2
        add edx, edx
        //006494e5 8d3412
        lea esi, [edx + edx]
        //006494e8 03f2
        add esi, edx
        //006494ea 8b5de4
        mov ebx, dword ptr [ebp - 01ch]
        //006494ed 0375a0
        add esi, dword ptr [ebp - 060h]
        //006494f0 890c33
        mov dword ptr [ebx + esi], ecx
        mesh_6494f3:
        //006494f3 ff45e0
        inc dword ptr [ebp - 020h]
        //006494f6 e971fcffff
        jmp mesh_64916c
        mesh_6494fb:
        //006494fb 8b4508
        mov eax, dword ptr [ebp + 8]
        //006494fe 8b5004
        mov edx, dword ptr [eax + 4]
        mesh_649501:
        //00649501 8b45b8
        mov eax, dword ptr [ebp - 048h]
        //00649504 8945d0
        mov dword ptr [ebp - 030h], eax
        //00649507 e9f2fbffff
        jmp mesh_6490fe
        mesh_64950c:
        //0064950c b944289f00
        mov ecx, offset meshData009f2844
        //00649511 ba56020000
        mov edx, 0256h
        //00649516 e841b01400
        call meshDiagnosticContext
        //0064951b 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //0064951e ff74f004
        push dword ptr [eax + esi*8 + 4]
        //00649522 68cc289f00
        push offset meshData009f28cc
        //00649527 e870ad1400
        call meshDiagnosticFatal
        //0064952c 83c408
        add esp, 8
        //0064952f 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //00649532 8b44f004
        mov eax, dword ptr [eax + esi*8 + 4]
        //00649536 e999fdffff
        jmp mesh_6492d4
        mesh_64953b:
        //0064953b b944289f00
        mov ecx, offset meshData009f2844
        //00649540 ba4b020000
        mov edx, 024bh
        //00649545 e812b01400
        call meshDiagnosticContext
        //0064954a 68a0289f00
        push offset meshData009f28a0
        //0064954f e848ad1400
        call meshDiagnosticFatal
        //00649554 59
        pop ecx
        //00649555 e9eafdffff
        jmp mesh_649344
        mesh_64955a:
        //0064955a b944289f00
        mov ecx, offset meshData009f2844
        //0064955f ba4a020000
        mov edx, 024ah
        //00649564 e8f3af1400
        call meshDiagnosticContext
        //00649569 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //0064956c ff74f004
        push dword ptr [eax + esi*8 + 4]
        //00649570 6888289f00
        push offset meshData009f2888
        //00649575 e822ad1400
        call meshDiagnosticFatal
        //0064957a 83c408
        add esp, 8
        //0064957d e9b2fdffff
        jmp mesh_649334
        mesh_649582:
        //00649582 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //00649585 837cf00400
        cmp dword ptr [eax + esi*8 + 4], 0
        //0064958a 7508
        jne mesh_649594
        mesh_64958c:
        //0064958c 8b7dd0
        mov edi, dword ptr [ebp - 030h]
        //0064958f e9ccfdffff
        jmp mesh_649360
        mesh_649594:
        //00649594 b944289f00
        mov ecx, offset meshData009f2844
        //00649599 ba46020000
        mov edx, 0246h
        //0064959e e8b9af1400
        call meshDiagnosticContext
        //006495a3 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //006495a6 ff74f004
        push dword ptr [eax + esi*8 + 4]
        //006495aa 6870289f00
        push offset meshData009f2870
        //006495af e8e8ac1400
        call meshDiagnosticFatal
        //006495b4 83c408
        add esp, 8
        //006495b7 ebd3
        jmp mesh_64958c
        mesh_6495b9:
        //006495b9 8d9d10ffffff
        lea ebx, [ebp - 0f0h]
        //006495bf 8b45a8
        mov eax, dword ptr [ebp - 058h]
        //006495c2 8d8d14ffffff
        lea ecx, [ebp - 0ech]
        //006495c8 6a08
        push 8
        //006495ca 8d950cffffff
        lea edx, [ebp - 0f4h]
        //006495d0 50
        push eax
        //006495d1 6a04
        push 4
        //006495d3 56
        push esi
        //006495d4 ffb510ffffff
        push dword ptr [ebp - 0f0h]
        //006495da ffb518ffffff
        push dword ptr [ebp - 0e8h]
        //006495e0 53
        push ebx
        //006495e1 e88ad71400
        call lrc_score_host::insertArray
        //006495e6 e9e0feffff
        jmp mesh_6494cb
        mesh_6495eb:
        //006495eb 8b45b4
        mov eax, dword ptr [ebp - 04ch]
        //006495ee 8b5d20
        mov ebx, dword ptr [ebp + 020h]
        //006495f1 8b4dbc
        mov ecx, dword ptr [ebp - 044h]
        //006495f4 894318
        mov dword ptr [ebx + 018h], eax
        //006495f7 8d510c
        lea edx, [ecx + 0ch]
        //006495fa 8b7158
        mov esi, dword ptr [ecx + 058h]
        //006495fd 01413c
        add dword ptr [ecx + 03ch], eax
        //00649600 8955b4
        mov dword ptr [ebp - 04ch], edx
        //00649603 0faf7318
        imul esi, dword ptr [ebx + 018h]
        //00649607 85f6
        test esi, esi
        //00649609 8975c0
        mov dword ptr [ebp - 040h], esi
        //0064960c 0f8e7c0b0000
        jle mesh_64a18e
        //00649612 8bd1
        mov edx, ecx
        //00649614 8b4210
        mov eax, dword ptr [edx + 010h]
        //00649617 8bde
        mov ebx, esi
        //00649619 8d1c03
        lea ebx, [ebx + eax]
        //0064961c 8b520c
        mov edx, dword ptr [edx + 0ch]
        //0064961f 3bda
        cmp ebx, edx
        //00649621 7f0d
        jg mesh_649630
        //00649623 8bd1
        mov edx, ecx
        //00649625 8b4a14
        mov ecx, dword ptr [edx + 014h]
        //00649628 895a10
        mov dword ptr [edx + 010h], ebx
        //0064962b 894de0
        mov dword ptr [ebp - 020h], ecx
        //0064962e eb5e
        jmp mesh_64968e
        mesh_649630:
        //00649630 7e1b
        jle mesh_64964d
        //00649632 83c307
        add ebx, 7
        //00649635 b801000080
        mov eax, 080000001h
        //0064963a f7eb
        imul ebx
        //0064963c 03d3
        add edx, ebx
        //0064963e c1fa02
        sar edx, 2
        //00649641 c1fb1f
        sar ebx, 01fh
        //00649644 2bd3
        sub edx, ebx
        //00649646 03d2
        add edx, edx
        //00649648 03d2
        add edx, edx
        //0064964a 8d1c12
        lea ebx, [edx + edx]
        mesh_64964d:
        //0064964d 8bc1
        mov eax, ecx
        //0064964f 8b4818
        mov ecx, dword ptr [eax + 018h]
        //00649652 8b11
        mov edx, dword ptr [ecx]
        //00649654 894db8
        mov dword ptr [ebp - 048h], ecx
        //00649657 53
        push ebx
        //00649658 ff7014
        push dword ptr [eax + 014h]
        //0064965b ff5220
        call dword ptr [edx + 020h]
        //0064965e 8945e0
        mov dword ptr [ebp - 020h], eax
        //00649661 8b4db8
        mov ecx, dword ptr [ebp - 048h]
        //00649664 8b11
        mov edx, dword ptr [ecx]
        //00649666 50
        push eax
        //00649667 ff5208
        call dword ptr [edx + 8]
        //0064966a 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //0064966d 85d2
        test edx, edx
        //0064966f 0f84ea0a0000
        je mesh_64a15f
        //00649675 c1e800
        shr eax, 0
        //00649678 8b4dbc
        mov ecx, dword ptr [ebp - 044h]
        //0064967b 8bd6
        mov edx, esi
        //0064967d 89410c
        mov dword ptr [ecx + 0ch], eax
        //00649680 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //00649683 894114
        mov dword ptr [ecx + 014h], eax
        //00649686 8b4110
        mov eax, dword ptr [ecx + 010h]
        //00649689 03d0
        add edx, eax
        //0064968b 895110
        mov dword ptr [ecx + 010h], edx
        mesh_64968e:
        //0064968e 0145e0
        add dword ptr [ebp - 020h], eax
        //00649691 33c0
        xor eax, eax
        //00649693 8945e4
        mov dword ptr [ebp - 01ch], eax
        mesh_649696:
        //00649696 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //00649699 3b8510ffffff
        cmp eax, dword ptr [ebp - 0f0h]
        //0064969f 0f8d670a0000
        jge mesh_64a10c
        //006496a5 33f6
        xor esi, esi
        mesh_6496a7:
        //006496a7 3bb568ffffff
        cmp esi, dword ptr [ebp - 098h]
        //006496ad 7de7
        jge mesh_649696
        //006496af 8b8514ffffff
        mov eax, dword ptr [ebp - 0ech]
        //006496b5 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //006496b8 8b1c90
        mov ebx, dword ptr [eax + edx*4]
        //006496bb 85db
        test ebx, ebx
        //006496bd 0f8c1c0a0000
        jl mesh_64a0df
        //006496c3 8d3c36
        lea edi, [esi + esi]
        //006496c6 03ff
        add edi, edi
        //006496c8 2bfe
        sub edi, esi
        //006496ca 03ff
        add edi, edi
        //006496cc 03ff
        add edi, edi
        //006496ce 03ff
        add edi, edi
        //006496d0 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //006496d3 8d1438
        lea edx, [eax + edi]
        //006496d6 8b4d08
        mov ecx, dword ptr [ebp + 8]
        //006496d9 8955ec
        mov dword ptr [ebp - 014h], edx
        //006496dc ff7204
        push dword ptr [edx + 4]
        //006496df ff32
        push dword ptr [edx]
        //006496e1 e8de160500
        call meshNative0069adc4
        //006496e6 85c0
        test eax, eax
        //006496e8 0f8cf3000000
        jl mesh_6497e1
        //006496ee 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //006496f1 8b5108
        mov edx, dword ptr [ecx + 8]
        //006496f4 03c0
        add eax, eax
        //006496f6 03c0
        add eax, eax
        //006496f8 8d04c0
        lea eax, [eax + eax*8]
        //006496fb 0fb64c1021
        movzx ecx, byte ptr [eax + edx + 021h]
        //00649700 0fafd9
        imul ebx, ecx
        //00649703 8b4c1018
        mov ecx, dword ptr [eax + edx + 018h]
        //00649707 0fb6441020
        movzx eax, byte ptr [eax + edx + 020h]
        //0064970c 894dec
        mov dword ptr [ebp - 014h], ecx
        //0064970f 83f801
        cmp eax, 1
        //00649712 0f8440060000
        je mesh_649d58
        //00649718 83f802
        cmp eax, 2
        //0064971b 0f840c060000
        je mesh_649d2d
        //00649721 83f803
        cmp eax, 3
        //00649724 0f848e000000
        je mesh_6497b8
        //0064972a 83f804
        cmp eax, 4
        //0064972d 752b
        jne mesh_64975a
        //0064972f 8bc1
        mov eax, ecx
        //00649731 8b1403
        mov edx, dword ptr [ebx + eax]
        //00649734 899574ffffff
        mov dword ptr [ebp - 08ch], edx
        //0064973a 8b4c0304
        mov ecx, dword ptr [ebx + eax + 4]
        //0064973e 898d78ffffff
        mov dword ptr [ebp - 088h], ecx
        //00649744 8b540308
        mov edx, dword ptr [ebx + eax + 8]
        //00649748 89957cffffff
        mov dword ptr [ebp - 084h], edx
        //0064974e 8b5c030c
        mov ebx, dword ptr [ebx + eax + 0ch]
        //00649752 895d80
        mov dword ptr [ebp - 080h], ebx
        //00649755 e9d0010000
        jmp mesh_64992a
        mesh_64975a:
        //0064975a 83f805
        cmp eax, 5
        //0064975d 0f85c7010000
        jne mesh_64992a
        //00649763 d90550309000
        fld dword ptr [offset meshData00903050]
        //00649769 8bc1
        mov eax, ecx
        //0064976b 0fb6540302
        movzx edx, byte ptr [ebx + eax + 2]
        //00649770 895584
        mov dword ptr [ebp - 07ch], edx
        //00649773 db4584
        fild dword ptr [ebp - 07ch]
        //00649776 d8f1
        fdiv st(0), st(1)
        //00649778 d99d74ffffff
        fstp dword ptr [ebp - 08ch]
        //0064977e 0fb64c0301
        movzx ecx, byte ptr [ebx + eax + 1]
        //00649783 894d8c
        mov dword ptr [ebp - 074h], ecx
        //00649786 db458c
        fild dword ptr [ebp - 074h]
        //00649789 d8f1
        fdiv st(0), st(1)
        //0064978b d99d78ffffff
        fstp dword ptr [ebp - 088h]
        //00649791 0fb61403
        movzx edx, byte ptr [ebx + eax]
        //00649795 89558c
        mov dword ptr [ebp - 074h], edx
        //00649798 db458c
        fild dword ptr [ebp - 074h]
        //0064979b d8f1
        fdiv st(0), st(1)
        //0064979d d99d7cffffff
        fstp dword ptr [ebp - 084h]
        //006497a3 0fb65c0303
        movzx ebx, byte ptr [ebx + eax + 3]
        //006497a8 895d8c
        mov dword ptr [ebp - 074h], ebx
        //006497ab db458c
        fild dword ptr [ebp - 074h]
        //006497ae def1
        fdivrp st(1), st(0)
        //006497b0 d95d80
        fstp dword ptr [ebp - 080h]
        //006497b3 e972010000
        jmp mesh_64992a
        mesh_6497b8:
        //006497b8 8b040b
        mov eax, dword ptr [ebx + ecx]
        //006497bb 898574ffffff
        mov dword ptr [ebp - 08ch], eax
        //006497c1 8b540b04
        mov edx, dword ptr [ebx + ecx + 4]
        //006497c5 899578ffffff
        mov dword ptr [ebp - 088h], edx
        //006497cb 8b5c0b08
        mov ebx, dword ptr [ebx + ecx + 8]
        //006497cf 899d7cffffff
        mov dword ptr [ebp - 084h], ebx
        //006497d5 c745800000803f
        mov dword ptr [ebp - 080h], 03f800000h
        //006497dc e949010000
        jmp mesh_64992a
        mesh_6497e1:
        //006497e1 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //006497e4 8b0407
        mov eax, dword ptr [edi + eax]
        //006497e7 85c0
        test eax, eax
        //006497e9 0f84b2080000
        je mesh_64a0a1
        //006497ef 83f801
        cmp eax, 1
        //006497f2 0f84f0000000
        je mesh_6498e8
        //006497f8 83f802
        cmp eax, 2
        //006497fb 7578
        jne mesh_649875
        //006497fd 897ddc
        mov dword ptr [ebp - 024h], edi
        //00649800 03db
        add ebx, ebx
        //00649802 03db
        add ebx, ebx
        //00649804 03db
        add ebx, ebx
        //00649806 03db
        add ebx, ebx
        //00649808 8b7d08
        mov edi, dword ptr [ebp + 8]
        //0064980b 039f68010000
        add ebx, dword ptr [edi + 0168h]
        //00649811 8b4d24
        mov ecx, dword ptr [ebp + 024h]
        //00649814 8b01
        mov eax, dword ptr [ecx]
        //00649816 8b00
        mov eax, dword ptr [eax]
        //00649818 83c4ec
        add esp, -014h
        //0064981b 8d95a0feffff
        lea edx, [ebp - 0160h]
        //00649821 891424
        mov dword ptr [esp], edx
        //00649824 8d542404
        lea edx, [esp + 4]
        //00649828 8b3b
        mov edi, dword ptr [ebx]
        //0064982a 893a
        mov dword ptr [edx], edi
        //0064982c 8b7b04
        mov edi, dword ptr [ebx + 4]
        //0064982f 897a04
        mov dword ptr [edx + 4], edi
        //00649832 8b7b08
        mov edi, dword ptr [ebx + 8]
        //00649835 8b5b0c
        mov ebx, dword ptr [ebx + 0ch]
        //00649838 897a08
        mov dword ptr [edx + 8], edi
        //0064983b 8b7ddc
        mov edi, dword ptr [ebp - 024h]
        //0064983e 895a0c
        mov dword ptr [edx + 0ch], ebx
        //00649841 ffd0
        call eax
        //00649843 8b85a0feffff
        mov eax, dword ptr [ebp - 0160h]
        //00649849 898574ffffff
        mov dword ptr [ebp - 08ch], eax
        //0064984f 8b95a4feffff
        mov edx, dword ptr [ebp - 015ch]
        //00649855 899578ffffff
        mov dword ptr [ebp - 088h], edx
        //0064985b 8b8da8feffff
        mov ecx, dword ptr [ebp - 0158h]
        //00649861 898d7cffffff
        mov dword ptr [ebp - 084h], ecx
        //00649867 8b9dacfeffff
        mov ebx, dword ptr [ebp - 0154h]
        //0064986d 895d80
        mov dword ptr [ebp - 080h], ebx
        //00649870 e9b5000000
        jmp mesh_64992a
        mesh_649875:
        //00649875 83f803
        cmp eax, 3
        //00649878 753e
        jne mesh_6498b8
        //0064987a 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0064987d 8b4804
        mov ecx, dword ptr [eax + 4]
        //00649880 03c9
        add ecx, ecx
        //00649882 8b5508
        mov edx, dword ptr [ebp + 8]
        //00649885 8b4cca28
        mov ecx, dword ptr [edx + ecx*8 + 028h]
        //00649889 8b0cd9
        mov ecx, dword ptr [ecx + ebx*8]
        //0064988c 898d74ffffff
        mov dword ptr [ebp - 08ch], ecx
        //00649892 8b4004
        mov eax, dword ptr [eax + 4]
        //00649895 03c0
        add eax, eax
        //00649897 8b44c228
        mov eax, dword ptr [edx + eax*8 + 028h]
        //0064989b 8b5cd804
        mov ebx, dword ptr [eax + ebx*8 + 4]
        //0064989f 899d78ffffff
        mov dword ptr [ebp - 088h], ebx
        //006498a5 c7857cffffff00000000
        mov dword ptr [ebp - 084h], 0
        //006498af c745800000803f
        mov dword ptr [ebp - 080h], 03f800000h
        //006498b6 eb72
        jmp mesh_64992a
        mesh_6498b8:
        //006498b8 b944289f00
        mov ecx, offset meshData009f2844
        //006498bd baf9020000
        mov edx, 02f9h
        //006498c2 e895ac1400
        call meshDiagnosticContext
        //006498c7 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //006498ca ff740708
        push dword ptr [edi + eax + 8]
        //006498ce ff740710
        push dword ptr [edi + eax + 010h]
        //006498d2 ff74070c
        push dword ptr [edi + eax + 0ch]
        //006498d6 ff3407
        push dword ptr [edi + eax]
        //006498d9 68c02a9f00
        push offset meshData009f2ac0
        //006498de e8b9a91400
        call meshDiagnosticFatal
        //006498e3 83c414
        add esp, 014h
        //006498e6 eb42
        jmp mesh_64992a
        mesh_6498e8:
        //006498e8 03db
        add ebx, ebx
        //006498ea 03db
        add ebx, ebx
        //006498ec 8d041b
        lea eax, [ebx + ebx]
        //006498ef 03c3
        add eax, ebx
        //006498f1 8b5d08
        mov ebx, dword ptr [ebp + 8]
        //006498f4 8b93c8010000
        mov edx, dword ptr [ebx + 01c8h]
        //006498fa 8b0c10
        mov ecx, dword ptr [eax + edx]
        //006498fd 898d74ffffff
        mov dword ptr [ebp - 08ch], ecx
        //00649903 8b93c8010000
        mov edx, dword ptr [ebx + 01c8h]
        //00649909 8b541004
        mov edx, dword ptr [eax + edx + 4]
        //0064990d 899578ffffff
        mov dword ptr [ebp - 088h], edx
        //00649913 8b93c8010000
        mov edx, dword ptr [ebx + 01c8h]
        //00649919 8b441008
        mov eax, dword ptr [eax + edx + 8]
        //0064991d 89857cffffff
        mov dword ptr [ebp - 084h], eax
        //00649923 c7458000000000
        mov dword ptr [ebp - 080h], 0
        mesh_64992a:
        //0064992a 0fb60560459300
        push edx
        mov edx,dword ptr [meshGlobal00934560]
        movzx eax, byte ptr [edx]
        pop edx
        //00649931 a801
        test al, 1
        //00649933 7523
        jne mesh_649958
        //00649935 0d01ffffff
        or eax, 0ffffff01h
        //0064993a a260459300
        push edx
        mov edx,dword ptr [meshGlobal00934560]
        mov byte ptr [edx], al
        pop edx
        //0064993f b80000803f
        mov eax, 03f800000h
        //00649944 a364459300
        push edx
        mov edx,dword ptr [meshGlobal00934564]
        mov dword ptr [edx], eax
        pop edx
        //00649949 a368459300
        push edx
        mov edx,dword ptr [meshGlobal00934568]
        mov dword ptr [edx], eax
        pop edx
        //0064994e a36c459300
        push edx
        mov edx,dword ptr [meshGlobal0093456c]
        mov dword ptr [edx], eax
        pop edx
        //00649953 a370459300
        push edx
        mov edx,dword ptr [meshGlobal00934570]
        mov dword ptr [edx], eax
        pop edx
        mesh_649958:
        //00649958 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //0064995b 8b440714
        mov eax, dword ptr [edi + eax + 014h]
        //0064995f 83f801
        cmp eax, 1
        //00649962 0f84d6060000
        je mesh_64a03e
        //00649968 83f802
        cmp eax, 2
        //0064996b 0f8474060000
        je mesh_649fe5
        //00649971 83f803
        cmp eax, 3
        //00649974 0f842e060000
        je mesh_649fa8
        //0064997a 83f804
        cmp eax, 4
        //0064997d 0f84e8050000
        je mesh_649f6b
        //00649983 83f805
        cmp eax, 5
        //00649986 0f847e000000
        je mesh_649a0a
        //0064998c 83f806
        cmp eax, 6
        //0064998f 753a
        jne mesh_6499cb
        //00649991 d90558309000
        fld dword ptr [offset meshData00903058]
        //00649997 d98574ffffff
        fld dword ptr [ebp - 08ch]
        //0064999d d8c9
        fmul st(0), st(1)
        //0064999f d99d74ffffff
        fstp dword ptr [ebp - 08ch]
        //006499a5 d98578ffffff
        fld dword ptr [ebp - 088h]
        //006499ab d8c9
        fmul st(0), st(1)
        //006499ad d99d78ffffff
        fstp dword ptr [ebp - 088h]
        //006499b3 d9857cffffff
        fld dword ptr [ebp - 084h]
        //006499b9 d8c9
        fmul st(0), st(1)
        //006499bb d99d7cffffff
        fstp dword ptr [ebp - 084h]
        //006499c1 d94580
        fld dword ptr [ebp - 080h]
        //006499c4 dec9
        fmulp st(1), st(0)
        //006499c6 d95d80
        fstp dword ptr [ebp - 080h]
        //006499c9 eb77
        jmp mesh_649a42
        mesh_6499cb:
        //006499cb 83f807
        cmp eax, 7
        //006499ce 7572
        jne mesh_649a42
        //006499d0 d90554309000
        fld dword ptr [offset meshData00903054]
        //006499d6 d98574ffffff
        fld dword ptr [ebp - 08ch]
        //006499dc d8c9
        fmul st(0), st(1)
        //006499de d99d74ffffff
        fstp dword ptr [ebp - 08ch]
        //006499e4 d98578ffffff
        fld dword ptr [ebp - 088h]
        //006499ea d8c9
        fmul st(0), st(1)
        //006499ec d99d78ffffff
        fstp dword ptr [ebp - 088h]
        //006499f2 d9857cffffff
        fld dword ptr [ebp - 084h]
        //006499f8 d8c9
        fmul st(0), st(1)
        //006499fa d99d7cffffff
        fstp dword ptr [ebp - 084h]
        //00649a00 d94580
        fld dword ptr [ebp - 080h]
        //00649a03 dec9
        fmulp st(1), st(0)
        //00649a05 d95d80
        fstp dword ptr [ebp - 080h]
        //00649a08 eb38
        jmp mesh_649a42
        mesh_649a0a:
        //00649a0a d9055c309000
        fld dword ptr [offset meshData0090305c]
        //00649a10 d98574ffffff
        fld dword ptr [ebp - 08ch]
        //00649a16 d8c9
        fmul st(0), st(1)
        //00649a18 d99d74ffffff
        fstp dword ptr [ebp - 08ch]
        //00649a1e d98578ffffff
        fld dword ptr [ebp - 088h]
        //00649a24 d8c9
        fmul st(0), st(1)
        //00649a26 d99d78ffffff
        fstp dword ptr [ebp - 088h]
        //00649a2c d9857cffffff
        fld dword ptr [ebp - 084h]
        //00649a32 d8c9
        fmul st(0), st(1)
        //00649a34 d99d7cffffff
        fstp dword ptr [ebp - 084h]
        //00649a3a d94580
        fld dword ptr [ebp - 080h]
        //00649a3d dec9
        fmulp st(1), st(0)
        //00649a3f d95d80
        fstp dword ptr [ebp - 080h]
        mesh_649a42:
        //00649a42 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //00649a45 8b440708
        mov eax, dword ptr [edi + eax + 8]
        //00649a49 85c0
        test eax, eax
        //00649a4b 0f8404050000
        je mesh_649f55
        //00649a51 3d00000100
        cmp eax, 010000h
        //00649a56 0f84da040000
        je mesh_649f36
        //00649a5c 3d00000200
        cmp eax, 020000h
        //00649a61 0f84a7040000
        je mesh_649f0e
        //00649a67 3d00000300
        cmp eax, 030000h
        //00649a6c 0f846e040000
        je mesh_649ee0
        //00649a72 3d00000400
        cmp eax, 040000h
        //00649a77 0f8400030000
        je mesh_649d7d
        //00649a7d 3d00000500
        cmp eax, 050000h
        //00649a82 0f843e010000
        je mesh_649bc6
        //00649a88 3d00000600
        cmp eax, 060000h
        //00649a8d 7559
        jne mesh_649ae8
        //00649a8f 8b8574ffffff
        mov eax, dword ptr [ebp - 08ch]
        //00649a95 898530ffffff
        mov dword ptr [ebp - 0d0h], eax
        //00649a9b d98530ffffff
        fld dword ptr [ebp - 0d0h]
        //00649aa1 db9d20ffffff
        fistp dword ptr [ebp - 0e0h]
        //00649aa7 8b8520ffffff
        mov eax, dword ptr [ebp - 0e0h]
        //00649aad 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //00649ab0 668902
        mov word ptr [edx], ax
        //00649ab3 83c202
        add edx, 2
        //00649ab6 8b8d78ffffff
        mov ecx, dword ptr [ebp - 088h]
        //00649abc 8955e0
        mov dword ptr [ebp - 020h], edx
        //00649abf 898d28ffffff
        mov dword ptr [ebp - 0d8h], ecx
        //00649ac5 d98528ffffff
        fld dword ptr [ebp - 0d8h]
        //00649acb db9d1cffffff
        fistp dword ptr [ebp - 0e4h]
        //00649ad1 8b851cffffff
        mov eax, dword ptr [ebp - 0e4h]
        //00649ad7 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //00649ada 668902
        mov word ptr [edx], ax
        //00649add 83c202
        add edx, 2
        //00649ae0 8955e0
        mov dword ptr [ebp - 020h], edx
        //00649ae3 e93c020000
        jmp mesh_649d24
        mesh_649ae8:
        //00649ae8 3d00000700
        cmp eax, 070000h
        //00649aed 0f85a0000000
        jne mesh_649b93
        //00649af3 8b8574ffffff
        mov eax, dword ptr [ebp - 08ch]
        //00649af9 898560ffffff
        mov dword ptr [ebp - 0a0h], eax
        //00649aff d98560ffffff
        fld dword ptr [ebp - 0a0h]
        //00649b05 db9d40ffffff
        fistp dword ptr [ebp - 0c0h]
        //00649b0b 8b8540ffffff
        mov eax, dword ptr [ebp - 0c0h]
        //00649b11 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //00649b14 668902
        mov word ptr [edx], ax
        //00649b17 83c202
        add edx, 2
        //00649b1a 8b8d78ffffff
        mov ecx, dword ptr [ebp - 088h]
        //00649b20 8955e0
        mov dword ptr [ebp - 020h], edx
        //00649b23 898d58ffffff
        mov dword ptr [ebp - 0a8h], ecx
        //00649b29 d98558ffffff
        fld dword ptr [ebp - 0a8h]
        //00649b2f db9d3cffffff
        fistp dword ptr [ebp - 0c4h]
        //00649b35 8b853cffffff
        mov eax, dword ptr [ebp - 0c4h]
        //00649b3b 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //00649b3e 668902
        mov word ptr [edx], ax
        //00649b41 8b8d7cffffff
        mov ecx, dword ptr [ebp - 084h]
        //00649b47 898d50ffffff
        mov dword ptr [ebp - 0b0h], ecx
        //00649b4d d98550ffffff
        fld dword ptr [ebp - 0b0h]
        //00649b53 db9d38ffffff
        fistp dword ptr [ebp - 0c8h]
        //00649b59 8b8538ffffff
        mov eax, dword ptr [ebp - 0c8h]
        //00649b5f 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //00649b62 66894202
        mov word ptr [edx + 2], ax
        //00649b66 8b4d80
        mov ecx, dword ptr [ebp - 080h]
        //00649b69 898d48ffffff
        mov dword ptr [ebp - 0b8h], ecx
        //00649b6f d98548ffffff
        fld dword ptr [ebp - 0b8h]
        //00649b75 db9d34ffffff
        fistp dword ptr [ebp - 0cch]
        //00649b7b 8b8534ffffff
        mov eax, dword ptr [ebp - 0cch]
        //00649b81 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //00649b84 66894204
        mov word ptr [edx + 4], ax
        //00649b88 83c206
        add edx, 6
        //00649b8b 8955e0
        mov dword ptr [ebp - 020h], edx
        //00649b8e e991010000
        jmp mesh_649d24
        mesh_649b93:
        //00649b93 b944289f00
        mov ecx, offset meshData009f2844
        //00649b98 ba3f030000
        mov edx, 033fh
        //00649b9d e8baa91400
        call meshDiagnosticContext
        //00649ba2 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //00649ba5 ff740710
        push dword ptr [edi + eax + 010h]
        //00649ba9 ff74070c
        push dword ptr [edi + eax + 0ch]
        //00649bad ff3407
        push dword ptr [edi + eax]
        //00649bb0 ff740708
        push dword ptr [edi + eax + 8]
        //00649bb4 68f42a9f00
        push offset meshData009f2af4
        //00649bb9 e8dea61400
        call meshDiagnosticFatal
        //00649bbe 83c414
        add esp, 014h
        //00649bc1 e95e010000
        jmp mesh_649d24
        mesh_649bc6:
        //00649bc6 d98574ffffff
        fld dword ptr [ebp - 08ch]
        //00649bcc d90548309000
        fld dword ptr [offset meshData00903048]
        //00649bd2 d8d1
        fcom st(1)
        //00649bd4 dfe0
        fnstsw ax
        //00649bd6 9e
        sahf
        //00649bd7 7341
        jae mesh_649c1a
        //00649bd9 d9c9
        fxch st(1)
        //00649bdb d8154c309000
        fcom dword ptr [offset meshData0090304c]
        //00649be1 dfe0
        fnstsw ax
        //00649be3 9e
        sahf
        //00649be4 7209
        jb mesh_649bef
        //00649be6 ddd8
        fstp st(0)
        //00649be8 b8ff000000
        mov eax, 0ffh
        //00649bed eb2f
        jmp mesh_649c1e
        mesh_649bef:
        //00649bef ddd9
        fstp st(1)
        //00649bf1 d90550309000
        fld dword ptr [offset meshData00903050]
        //00649bf7 dec9
        fmulp st(1), st(0)
        //00649bf9 d99d08ffffff
        fstp dword ptr [ebp - 0f8h]
        //00649bff d98508ffffff
        fld dword ptr [ebp - 0f8h]
        //00649c05 db9dccfeffff
        fistp dword ptr [ebp - 0134h]
        //00649c0b 0fb685ccfeffff
        movzx eax, byte ptr [ebp - 0134h]
        //00649c12 d90548309000
        fld dword ptr [offset meshData00903048]
        //00649c18 eb04
        jmp mesh_649c1e
        mesh_649c1a:
        //00649c1a ddd9
        fstp st(1)
        //00649c1c 33c0
        xor eax, eax
        mesh_649c1e:
        //00649c1e 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //00649c21 8802
        mov byte ptr [edx], al
        //00649c23 d98578ffffff
        fld dword ptr [ebp - 088h]
        //00649c29 d8d1
        fcom st(1)
        //00649c2b dfe0
        fnstsw ax
        //00649c2d 9e
        sahf
        //00649c2e 763f
        jbe mesh_649c6f
        //00649c30 d8154c309000
        fcom dword ptr [offset meshData0090304c]
        //00649c36 dfe0
        fnstsw ax
        //00649c38 9e
        sahf
        //00649c39 7209
        jb mesh_649c44
        //00649c3b ddd8
        fstp st(0)
        //00649c3d b8ff000000
        mov eax, 0ffh
        //00649c42 eb2f
        jmp mesh_649c73
        mesh_649c44:
        //00649c44 ddd9
        fstp st(1)
        //00649c46 d90550309000
        fld dword ptr [offset meshData00903050]
        //00649c4c dec9
        fmulp st(1), st(0)
        //00649c4e d99d00ffffff
        fstp dword ptr [ebp - 0100h]
        //00649c54 d98500ffffff
        fld dword ptr [ebp - 0100h]
        //00649c5a db9dc8feffff
        fistp dword ptr [ebp - 0138h]
        //00649c60 0fb685c8feffff
        movzx eax, byte ptr [ebp - 0138h]
        //00649c67 d90548309000
        fld dword ptr [offset meshData00903048]
        //00649c6d eb04
        jmp mesh_649c73
        mesh_649c6f:
        //00649c6f ddd8
        fstp st(0)
        //00649c71 33c0
        xor eax, eax
        mesh_649c73:
        //00649c73 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //00649c76 884201
        mov byte ptr [edx + 1], al
        //00649c79 d9857cffffff
        fld dword ptr [ebp - 084h]
        //00649c7f d8d1
        fcom st(1)
        //00649c81 dfe0
        fnstsw ax
        //00649c83 9e
        sahf
        //00649c84 763f
        jbe mesh_649cc5
        //00649c86 d8154c309000
        fcom dword ptr [offset meshData0090304c]
        //00649c8c dfe0
        fnstsw ax
        //00649c8e 9e
        sahf
        //00649c8f 7209
        jb mesh_649c9a
        //00649c91 ddd8
        fstp st(0)
        //00649c93 b8ff000000
        mov eax, 0ffh
        //00649c98 eb2f
        jmp mesh_649cc9
        mesh_649c9a:
        //00649c9a ddd9
        fstp st(1)
        //00649c9c d90550309000
        fld dword ptr [offset meshData00903050]
        //00649ca2 dec9
        fmulp st(1), st(0)
        //00649ca4 d99df8feffff
        fstp dword ptr [ebp - 0108h]
        //00649caa d985f8feffff
        fld dword ptr [ebp - 0108h]
        //00649cb0 db9dc4feffff
        fistp dword ptr [ebp - 013ch]
        //00649cb6 0fb685c4feffff
        movzx eax, byte ptr [ebp - 013ch]
        //00649cbd d90548309000
        fld dword ptr [offset meshData00903048]
        //00649cc3 eb04
        jmp mesh_649cc9
        mesh_649cc5:
        //00649cc5 ddd8
        fstp st(0)
        //00649cc7 33c0
        xor eax, eax
        mesh_649cc9:
        //00649cc9 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //00649ccc 884202
        mov byte ptr [edx + 2], al
        //00649ccf d94580
        fld dword ptr [ebp - 080h]
        //00649cd2 d8d1
        fcom st(1)
        //00649cd4 d9c9
        fxch st(1)
        //00649cd6 ddd8
        fstp st(0)
        //00649cd8 dfe0
        fnstsw ax
        //00649cda 9e
        sahf
        //00649cdb 7637
        jbe mesh_649d14
        //00649cdd d8154c309000
        fcom dword ptr [offset meshData0090304c]
        //00649ce3 dfe0
        fnstsw ax
        //00649ce5 9e
        sahf
        //00649ce6 7209
        jb mesh_649cf1
        //00649ce8 ddd8
        fstp st(0)
        //00649cea b8ff000000
        mov eax, 0ffh
        //00649cef eb27
        jmp mesh_649d18
        mesh_649cf1:
        //00649cf1 d90550309000
        fld dword ptr [offset meshData00903050]
        //00649cf7 dec9
        fmulp st(1), st(0)
        //00649cf9 d99df0feffff
        fstp dword ptr [ebp - 0110h]
        //00649cff d985f0feffff
        fld dword ptr [ebp - 0110h]
        //00649d05 db9dc0feffff
        fistp dword ptr [ebp - 0140h]
        //00649d0b 0fb685c0feffff
        movzx eax, byte ptr [ebp - 0140h]
        //00649d12 eb04
        jmp mesh_649d18
        mesh_649d14:
        //00649d14 ddd8
        fstp st(0)
        //00649d16 33c0
        xor eax, eax
        mesh_649d18:
        //00649d18 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //00649d1b 884203
        mov byte ptr [edx + 3], al
        //00649d1e 83c204
        add edx, 4
        //00649d21 8955e0
        mov dword ptr [ebp - 020h], edx
        mesh_649d24:
        //00649d24 46
        inc esi
        //00649d25 ff45e4
        inc dword ptr [ebp - 01ch]
        //00649d28 e97af9ffff
        jmp mesh_6496a7
        mesh_649d2d:
        //00649d2d 8bd1
        mov edx, ecx
        //00649d2f 8b0413
        mov eax, dword ptr [ebx + edx]
        //00649d32 898574ffffff
        mov dword ptr [ebp - 08ch], eax
        //00649d38 8b4c1304
        mov ecx, dword ptr [ebx + edx + 4]
        //00649d3c 898d78ffffff
        mov dword ptr [ebp - 088h], ecx
        //00649d42 c7857cffffff00000000
        mov dword ptr [ebp - 084h], 0
        //00649d4c c745800000803f
        mov dword ptr [ebp - 080h], 03f800000h
        //00649d53 e9d2fbffff
        jmp mesh_64992a
        mesh_649d58:
        //00649d58 8bc1
        mov eax, ecx
        //00649d5a 8b1403
        mov edx, dword ptr [ebx + eax]
        //00649d5d 33c9
        xor ecx, ecx
        //00649d5f 899574ffffff
        mov dword ptr [ebp - 08ch], edx
        //00649d65 898d78ffffff
        mov dword ptr [ebp - 088h], ecx
        //00649d6b 898d7cffffff
        mov dword ptr [ebp - 084h], ecx
        //00649d71 c745800000803f
        mov dword ptr [ebp - 080h], 03f800000h
        //00649d78 e9adfbffff
        jmp mesh_64992a
        mesh_649d7d:
        //00649d7d d9857cffffff
        fld dword ptr [ebp - 084h]
        //00649d83 d90548309000
        fld dword ptr [offset meshData00903048]
        //00649d89 d8d1
        fcom st(1)
        //00649d8b dfe0
        fnstsw ax
        //00649d8d 9e
        sahf
        //00649d8e 7341
        jae mesh_649dd1
        //00649d90 d9c9
        fxch st(1)
        //00649d92 d8154c309000
        fcom dword ptr [offset meshData0090304c]
        //00649d98 dfe0
        fnstsw ax
        //00649d9a 9e
        sahf
        //00649d9b 7209
        jb mesh_649da6
        //00649d9d ddd8
        fstp st(0)
        //00649d9f b8ff000000
        mov eax, 0ffh
        //00649da4 eb2f
        jmp mesh_649dd5
        mesh_649da6:
        //00649da6 ddd9
        fstp st(1)
        //00649da8 d90550309000
        fld dword ptr [offset meshData00903050]
        //00649dae dec9
        fmulp st(1), st(0)
        //00649db0 d99de8feffff
        fstp dword ptr [ebp - 0118h]
        //00649db6 d985e8feffff
        fld dword ptr [ebp - 0118h]
        //00649dbc db9dbcfeffff
        fistp dword ptr [ebp - 0144h]
        //00649dc2 0fb685bcfeffff
        movzx eax, byte ptr [ebp - 0144h]
        //00649dc9 d90548309000
        fld dword ptr [offset meshData00903048]
        //00649dcf eb04
        jmp mesh_649dd5
        mesh_649dd1:
        //00649dd1 ddd9
        fstp st(1)
        //00649dd3 33c0
        xor eax, eax
        mesh_649dd5:
        //00649dd5 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //00649dd8 8802
        mov byte ptr [edx], al
        //00649dda d98578ffffff
        fld dword ptr [ebp - 088h]
        //00649de0 d8d1
        fcom st(1)
        //00649de2 dfe0
        fnstsw ax
        //00649de4 9e
        sahf
        //00649de5 763f
        jbe mesh_649e26
        //00649de7 d8154c309000
        fcom dword ptr [offset meshData0090304c]
        //00649ded dfe0
        fnstsw ax
        //00649def 9e
        sahf
        //00649df0 7209
        jb mesh_649dfb
        //00649df2 ddd8
        fstp st(0)
        //00649df4 b8ff000000
        mov eax, 0ffh
        //00649df9 eb2f
        jmp mesh_649e2a
        mesh_649dfb:
        //00649dfb ddd9
        fstp st(1)
        //00649dfd d90550309000
        fld dword ptr [offset meshData00903050]
        //00649e03 dec9
        fmulp st(1), st(0)
        //00649e05 d99de0feffff
        fstp dword ptr [ebp - 0120h]
        //00649e0b d985e0feffff
        fld dword ptr [ebp - 0120h]
        //00649e11 db9db8feffff
        fistp dword ptr [ebp - 0148h]
        //00649e17 0fb685b8feffff
        movzx eax, byte ptr [ebp - 0148h]
        //00649e1e d90548309000
        fld dword ptr [offset meshData00903048]
        //00649e24 eb04
        jmp mesh_649e2a
        mesh_649e26:
        //00649e26 ddd8
        fstp st(0)
        //00649e28 33c0
        xor eax, eax
        mesh_649e2a:
        //00649e2a 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //00649e2d 884201
        mov byte ptr [edx + 1], al
        //00649e30 d98574ffffff
        fld dword ptr [ebp - 08ch]
        //00649e36 d8d1
        fcom st(1)
        //00649e38 dfe0
        fnstsw ax
        //00649e3a 9e
        sahf
        //00649e3b 763f
        jbe mesh_649e7c
        //00649e3d d8154c309000
        fcom dword ptr [offset meshData0090304c]
        //00649e43 dfe0
        fnstsw ax
        //00649e45 9e
        sahf
        //00649e46 7209
        jb mesh_649e51
        //00649e48 ddd8
        fstp st(0)
        //00649e4a b8ff000000
        mov eax, 0ffh
        //00649e4f eb2f
        jmp mesh_649e80
        mesh_649e51:
        //00649e51 ddd9
        fstp st(1)
        //00649e53 d90550309000
        fld dword ptr [offset meshData00903050]
        //00649e59 dec9
        fmulp st(1), st(0)
        //00649e5b d99dd8feffff
        fstp dword ptr [ebp - 0128h]
        //00649e61 d985d8feffff
        fld dword ptr [ebp - 0128h]
        //00649e67 db9db4feffff
        fistp dword ptr [ebp - 014ch]
        //00649e6d 0fb685b4feffff
        movzx eax, byte ptr [ebp - 014ch]
        //00649e74 d90548309000
        fld dword ptr [offset meshData00903048]
        //00649e7a eb04
        jmp mesh_649e80
        mesh_649e7c:
        //00649e7c ddd8
        fstp st(0)
        //00649e7e 33c0
        xor eax, eax
        mesh_649e80:
        //00649e80 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //00649e83 884202
        mov byte ptr [edx + 2], al
        //00649e86 d94580
        fld dword ptr [ebp - 080h]
        //00649e89 d8d1
        fcom st(1)
        //00649e8b d9c9
        fxch st(1)
        //00649e8d ddd8
        fstp st(0)
        //00649e8f dfe0
        fnstsw ax
        //00649e91 9e
        sahf
        //00649e92 7637
        jbe mesh_649ecb
        //00649e94 d8154c309000
        fcom dword ptr [offset meshData0090304c]
        //00649e9a dfe0
        fnstsw ax
        //00649e9c 9e
        sahf
        //00649e9d 7209
        jb mesh_649ea8
        //00649e9f ddd8
        fstp st(0)
        //00649ea1 b8ff000000
        mov eax, 0ffh
        //00649ea6 eb27
        jmp mesh_649ecf
        mesh_649ea8:
        //00649ea8 d90550309000
        fld dword ptr [offset meshData00903050]
        //00649eae dec9
        fmulp st(1), st(0)
        //00649eb0 d99dd0feffff
        fstp dword ptr [ebp - 0130h]
        //00649eb6 d985d0feffff
        fld dword ptr [ebp - 0130h]
        //00649ebc db9db0feffff
        fistp dword ptr [ebp - 0150h]
        //00649ec2 0fb685b0feffff
        movzx eax, byte ptr [ebp - 0150h]
        //00649ec9 eb04
        jmp mesh_649ecf
        mesh_649ecb:
        //00649ecb ddd8
        fstp st(0)
        //00649ecd 33c0
        xor eax, eax
        mesh_649ecf:
        //00649ecf 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //00649ed2 884203
        mov byte ptr [edx + 3], al
        //00649ed5 83c204
        add edx, 4
        //00649ed8 8955e0
        mov dword ptr [ebp - 020h], edx
        //00649edb e944feffff
        jmp mesh_649d24
        mesh_649ee0:
        //00649ee0 8b8574ffffff
        mov eax, dword ptr [ebp - 08ch]
        //00649ee6 8b7de0
        mov edi, dword ptr [ebp - 020h]
        //00649ee9 8907
        mov dword ptr [edi], eax
        //00649eeb 8b9578ffffff
        mov edx, dword ptr [ebp - 088h]
        //00649ef1 895704
        mov dword ptr [edi + 4], edx
        //00649ef4 8b8d7cffffff
        mov ecx, dword ptr [ebp - 084h]
        //00649efa 894f08
        mov dword ptr [edi + 8], ecx
        //00649efd 8b5d80
        mov ebx, dword ptr [ebp - 080h]
        //00649f00 895f0c
        mov dword ptr [edi + 0ch], ebx
        //00649f03 83c710
        add edi, 010h
        //00649f06 897de0
        mov dword ptr [ebp - 020h], edi
        //00649f09 e916feffff
        jmp mesh_649d24
        mesh_649f0e:
        //00649f0e 8b8574ffffff
        mov eax, dword ptr [ebp - 08ch]
        //00649f14 8b5de0
        mov ebx, dword ptr [ebp - 020h]
        //00649f17 8903
        mov dword ptr [ebx], eax
        //00649f19 8b9578ffffff
        mov edx, dword ptr [ebp - 088h]
        //00649f1f 895304
        mov dword ptr [ebx + 4], edx
        //00649f22 8b8d7cffffff
        mov ecx, dword ptr [ebp - 084h]
        //00649f28 894b08
        mov dword ptr [ebx + 8], ecx
        //00649f2b 83c30c
        add ebx, 0ch
        //00649f2e 895de0
        mov dword ptr [ebp - 020h], ebx
        //00649f31 e9eefdffff
        jmp mesh_649d24
        mesh_649f36:
        //00649f36 8b8574ffffff
        mov eax, dword ptr [ebp - 08ch]
        //00649f3c 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        //00649f3f 8901
        mov dword ptr [ecx], eax
        //00649f41 8b9578ffffff
        mov edx, dword ptr [ebp - 088h]
        //00649f47 895104
        mov dword ptr [ecx + 4], edx
        //00649f4a 83c108
        add ecx, 8
        //00649f4d 894de0
        mov dword ptr [ebp - 020h], ecx
        //00649f50 e9cffdffff
        jmp mesh_649d24
        mesh_649f55:
        //00649f55 8b8574ffffff
        mov eax, dword ptr [ebp - 08ch]
        //00649f5b 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //00649f5e 8902
        mov dword ptr [edx], eax
        //00649f60 83c204
        add edx, 4
        //00649f63 8955e0
        mov dword ptr [ebp - 020h], edx
        //00649f66 e9b9fdffff
        jmp mesh_649d24
        mesh_649f6b:
        //00649f6b d90560309000
        fld dword ptr [offset meshData00903060]
        //00649f71 d98574ffffff
        fld dword ptr [ebp - 08ch]
        //00649f77 d8c9
        fmul st(0), st(1)
        //00649f79 d99d74ffffff
        fstp dword ptr [ebp - 08ch]
        //00649f7f d98578ffffff
        fld dword ptr [ebp - 088h]
        //00649f85 d8c9
        fmul st(0), st(1)
        //00649f87 d99d78ffffff
        fstp dword ptr [ebp - 088h]
        //00649f8d d9857cffffff
        fld dword ptr [ebp - 084h]
        //00649f93 d8c9
        fmul st(0), st(1)
        //00649f95 d99d7cffffff
        fstp dword ptr [ebp - 084h]
        //00649f9b d94580
        fld dword ptr [ebp - 080h]
        //00649f9e dec9
        fmulp st(1), st(0)
        //00649fa0 d95d80
        fstp dword ptr [ebp - 080h]
        //00649fa3 e99afaffff
        jmp mesh_649a42
        mesh_649fa8:
        //00649fa8 d90564309000
        fld dword ptr [offset meshData00903064]
        //00649fae d98574ffffff
        fld dword ptr [ebp - 08ch]
        //00649fb4 d8c9
        fmul st(0), st(1)
        //00649fb6 d99d74ffffff
        fstp dword ptr [ebp - 08ch]
        //00649fbc d98578ffffff
        fld dword ptr [ebp - 088h]
        //00649fc2 d8c9
        fmul st(0), st(1)
        //00649fc4 d99d78ffffff
        fstp dword ptr [ebp - 088h]
        //00649fca d9857cffffff
        fld dword ptr [ebp - 084h]
        //00649fd0 d8c9
        fmul st(0), st(1)
        //00649fd2 d99d7cffffff
        fstp dword ptr [ebp - 084h]
        //00649fd8 d94580
        fld dword ptr [ebp - 080h]
        //00649fdb dec9
        fmulp st(1), st(0)
        //00649fdd d95d80
        fstp dword ptr [ebp - 080h]
        //00649fe0 e95dfaffff
        jmp mesh_649a42
        mesh_649fe5:
        //00649fe5 d98574ffffff
        fld dword ptr [ebp - 08ch]
        //00649feb d80564459300
        push edx
        mov edx,dword ptr [meshGlobal00934564]
        fadd dword ptr [edx]
        pop edx
        //00649ff1 d98578ffffff
        fld dword ptr [ebp - 088h]
        //00649ff7 d80568459300
        push edx
        mov edx,dword ptr [meshGlobal00934568]
        fadd dword ptr [edx]
        pop edx
        //00649ffd d9857cffffff
        fld dword ptr [ebp - 084h]
        //0064a003 d8056c459300
        push edx
        mov edx,dword ptr [meshGlobal0093456c]
        fadd dword ptr [edx]
        pop edx
        //0064a009 d94580
        fld dword ptr [ebp - 080h]
        //0064a00c d80570459300
        push edx
        mov edx,dword ptr [meshGlobal00934570]
        fadd dword ptr [edx]
        pop edx
        //0064a012 d90568309000
        fld dword ptr [offset meshData00903068]
        //0064a018 dcfc
        fdiv st(4), st(0)
        //0064a01a dcfb
        fdiv st(3), st(0)
        //0064a01c dcfa
        fdiv st(2), st(0)
        //0064a01e def9
        fdivp st(1), st(0)
        //0064a020 d9cb
        fxch st(3)
        //0064a022 d99d74ffffff
        fstp dword ptr [ebp - 08ch]
        //0064a028 d9c9
        fxch st(1)
        //0064a02a d99d78ffffff
        fstp dword ptr [ebp - 088h]
        //0064a030 d99d7cffffff
        fstp dword ptr [ebp - 084h]
        //0064a036 d95d80
        fstp dword ptr [ebp - 080h]
        //0064a039 e904faffff
        jmp mesh_649a42
        mesh_64a03e:
        //0064a03e d90568309000
        fld dword ptr [offset meshData00903068]
        //0064a044 d98574ffffff
        fld dword ptr [ebp - 08ch]
        //0064a04a d8c9
        fmul st(0), st(1)
        //0064a04c d98578ffffff
        fld dword ptr [ebp - 088h]
        //0064a052 d8ca
        fmul st(0), st(2)
        //0064a054 d9857cffffff
        fld dword ptr [ebp - 084h]
        //0064a05a d8cb
        fmul st(0), st(3)
        //0064a05c d94580
        fld dword ptr [ebp - 080h]
        //0064a05f decc
        fmulp st(4), st(0)
        //0064a061 d9ca
        fxch st(2)
        //0064a063 d82564459300
        push edx
        mov edx,dword ptr [meshGlobal00934564]
        fsub dword ptr [edx]
        pop edx
        //0064a069 d9c9
        fxch st(1)
        //0064a06b d82568459300
        push edx
        mov edx,dword ptr [meshGlobal00934568]
        fsub dword ptr [edx]
        pop edx
        //0064a071 d9ca
        fxch st(2)
        //0064a073 d8256c459300
        push edx
        mov edx,dword ptr [meshGlobal0093456c]
        fsub dword ptr [edx]
        pop edx
        //0064a079 d9cb
        fxch st(3)
        //0064a07b d82570459300
        push edx
        mov edx,dword ptr [meshGlobal00934570]
        fsub dword ptr [edx]
        pop edx
        //0064a081 d9c9
        fxch st(1)
        //0064a083 d99d74ffffff
        fstp dword ptr [ebp - 08ch]
        //0064a089 d9c9
        fxch st(1)
        //0064a08b d99d78ffffff
        fstp dword ptr [ebp - 088h]
        //0064a091 d9c9
        fxch st(1)
        //0064a093 d99d7cffffff
        fstp dword ptr [ebp - 084h]
        //0064a099 d95d80
        fstp dword ptr [ebp - 080h]
        //0064a09c e9a1f9ffff
        jmp mesh_649a42
        mesh_64a0a1:
        //0064a0a1 03db
        add ebx, ebx
        //0064a0a3 03db
        add ebx, ebx
        //0064a0a5 8d041b
        lea eax, [ebx + ebx]
        //0064a0a8 03c3
        add eax, ebx
        //0064a0aa 8b5d08
        mov ebx, dword ptr [ebp + 8]
        //0064a0ad 8b5308
        mov edx, dword ptr [ebx + 8]
        //0064a0b0 8b0c10
        mov ecx, dword ptr [eax + edx]
        //0064a0b3 898d74ffffff
        mov dword ptr [ebp - 08ch], ecx
        //0064a0b9 8b5308
        mov edx, dword ptr [ebx + 8]
        //0064a0bc 8b541004
        mov edx, dword ptr [eax + edx + 4]
        //0064a0c0 899578ffffff
        mov dword ptr [ebp - 088h], edx
        //0064a0c6 8b5308
        mov edx, dword ptr [ebx + 8]
        //0064a0c9 8b441008
        mov eax, dword ptr [eax + edx + 8]
        //0064a0cd 89857cffffff
        mov dword ptr [ebp - 084h], eax
        //0064a0d3 c745800000803f
        mov dword ptr [ebp - 080h], 03f800000h
        //0064a0da e94bf8ffff
        jmp mesh_64992a
        mesh_64a0df:
        //0064a0df 33c0
        xor eax, eax
        //0064a0e1 8d3c36
        lea edi, [esi + esi]
        //0064a0e4 03ff
        add edi, edi
        //0064a0e6 898574ffffff
        mov dword ptr [ebp - 08ch], eax
        //0064a0ec 2bfe
        sub edi, esi
        //0064a0ee 03ff
        add edi, edi
        //0064a0f0 898578ffffff
        mov dword ptr [ebp - 088h], eax
        //0064a0f6 03ff
        add edi, edi
        //0064a0f8 03ff
        add edi, edi
        //0064a0fa 89857cffffff
        mov dword ptr [ebp - 084h], eax
        //0064a100 c745800000803f
        mov dword ptr [ebp - 080h], 03f800000h
        //0064a107 e91ef8ffff
        jmp mesh_64992a
        mesh_64a10c:
        //0064a10c c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0064a113 8b856cffffff
        mov eax, dword ptr [ebp - 094h]
        //0064a119 85c0
        test eax, eax
        //0064a11b 740c
        je mesh_64a129
        //0064a11d 8b8d70ffffff
        mov ecx, dword ptr [ebp - 090h]
        //0064a123 8b11
        mov edx, dword ptr [ecx]
        //0064a125 50
        push eax
        //0064a126 ff5224
        call dword ptr [edx + 024h]
        mesh_64a129:
        //0064a129 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0064a130 8b8514ffffff
        mov eax, dword ptr [ebp - 0ech]
        //0064a136 85c0
        test eax, eax
        //0064a138 740c
        je mesh_64a146
        //0064a13a 8b8d18ffffff
        mov ecx, dword ptr [ebp - 0e8h]
        //0064a140 8b11
        mov edx, dword ptr [ecx]
        //0064a142 50
        push eax
        //0064a143 ff5224
        call dword ptr [edx + 024h]
        mesh_64a146:
        //0064a146 8b7d94
        mov edi, dword ptr [ebp - 06ch]
        //0064a149 8b7598
        mov esi, dword ptr [ebp - 068h]
        //0064a14c 8b5d9c
        mov ebx, dword ptr [ebp - 064h]
        //0064a14f 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0064a152 64890d00000000
        mov dword ptr fs:[0], ecx
        //0064a159 8be5
        mov esp, ebp
        //0064a15b 5d
        pop ebp
        //0064a15c c22400
        ret 024h
        mesh_64a15f:
        //0064a15f 8b5dbc
        mov ebx, dword ptr [ebp - 044h]
        //0064a162 8d4b14
        lea ecx, [ebx + 014h]
        //0064a165 8d7310
        lea esi, [ebx + 010h]
        //0064a168 6a08
        push 8
        //0064a16a 8b45c0
        mov eax, dword ptr [ebp - 040h]
        //0064a16d 6a00
        push 0
        //0064a16f 8b55b4
        mov edx, dword ptr [ebp - 04ch]
        //0064a172 6a01
        push 1
        //0064a174 50
        push eax
        //0064a175 ff7310
        push dword ptr [ebx + 010h]
        //0064a178 ff7318
        push dword ptr [ebx + 018h]
        //0064a17b 56
        push esi
        //0064a17c e8efcb1400
        call lrc_score_host::insertArray
        //0064a181 8bd3
        mov edx, ebx
        //0064a183 8b4a14
        mov ecx, dword ptr [edx + 014h]
        //0064a186 894de0
        mov dword ptr [ebp - 020h], ecx
        //0064a189 e900f5ffff
        jmp mesh_64968e
        mesh_64a18e:
        //0064a18e 8bd1
        mov edx, ecx
        //0064a190 8b4210
        mov eax, dword ptr [edx + 010h]
        //0064a193 8b4a14
        mov ecx, dword ptr [edx + 014h]
        //0064a196 894de0
        mov dword ptr [ebp - 020h], ecx
        //0064a199 e9f0f4ffff
        jmp mesh_64968e
        mesh_64a19e:
        //0064a19e 03d2
        add edx, edx
        //0064a1a0 8b45bc
        mov eax, dword ptr [ebp - 044h]
        //0064a1a3 33c9
        xor ecx, ecx
        //0064a1a5 035024
        add edx, dword ptr [eax + 024h]
        //0064a1a8 8b7d08
        mov edi, dword ptr [ebp + 8]
        //0064a1ab 8b4704
        mov eax, dword ptr [edi + 4]
        //0064a1ae 894dd0
        mov dword ptr [ebp - 030h], ecx
        //0064a1b1 8b5d0c
        mov ebx, dword ptr [ebp + 0ch]
        //0064a1b4 f7db
        neg ebx
        //0064a1b6 8d341b
        lea esi, [ebx + ebx]
        //0064a1b9 03f3
        add esi, ebx
        //0064a1bb 03f6
        add esi, esi
        //0064a1bd 03f2
        add esi, edx
        //0064a1bf 8d97e0010000
        lea edx, [edi + 01e0h]
        //0064a1c5 8975a0
        mov dword ptr [ebp - 060h], esi
        //0064a1c8 8955e8
        mov dword ptr [ebp - 018h], edx
        mesh_64a1cb:
        //0064a1cb 8b55d0
        mov edx, dword ptr [ebp - 030h]
        //0064a1ce 3bd0
        cmp edx, eax
        //0064a1d0 0f8d15f4ffff
        jge mesh_6495eb
        //0064a1d6 8b4d18
        mov ecx, dword ptr [ebp + 018h]
        //0064a1d9 0fb61c0a
        movzx ebx, byte ptr [edx + ecx]
        //0064a1dd 85db
        test ebx, ebx
        //0064a1df 750b
        jne mesh_64a1ec
        //0064a1e1 8d4a01
        lea ecx, [edx + 1]
        //0064a1e4 894db8
        mov dword ptr [ebp - 048h], ecx
        //0064a1e7 e9de030000
        jmp mesh_64a5ca
        mesh_64a1ec:
        //0064a1ec 8b8510ffffff
        mov eax, dword ptr [ebp - 0f0h]
        //0064a1f2 8b55b4
        mov edx, dword ptr [ebp - 04ch]
        //0064a1f5 8b4dd0
        mov ecx, dword ptr [ebp - 030h]
        //0064a1f8 8945b0
        mov dword ptr [ebp - 050h], eax
        //0064a1fb 8d7101
        lea esi, [ecx + 1]
        //0064a1fe 8b7d14
        mov edi, dword ptr [ebp + 014h]
        //0064a201 8955ac
        mov dword ptr [ebp - 054h], edx
        //0064a204 8b4718
        mov eax, dword ptr [edi + 018h]
        //0064a207 8d1c09
        lea ebx, [ecx + ecx]
        //0064a20a 8975b8
        mov dword ptr [ebp - 048h], esi
        //0064a20d 3b7714
        cmp esi, dword ptr [edi + 014h]
        //0064a210 895dcc
        mov dword ptr [ebp - 034h], ebx
        //0064a213 7d10
        jge mesh_64a225
        //0064a215 8bd6
        mov edx, esi
        //0064a217 8b1c90
        mov ebx, dword ptr [eax + edx*4]
        //0064a21a 8b4dcc
        mov ecx, dword ptr [ebp - 034h]
        //0064a21d 2b1c48
        sub ebx, dword ptr [eax + ecx*2]
        //0064a220 895dd4
        mov dword ptr [ebp - 02ch], ebx
        //0064a223 eb0f
        jmp mesh_64a234
        mesh_64a225:
        //0064a225 8b5514
        mov edx, dword ptr [ebp + 014h]
        //0064a228 8b5a04
        mov ebx, dword ptr [edx + 4]
        //0064a22b 8b4dcc
        mov ecx, dword ptr [ebp - 034h]
        //0064a22e 2b1c48
        sub ebx, dword ptr [eax + ecx*2]
        //0064a231 895dd4
        mov dword ptr [ebp - 02ch], ebx
        mesh_64a234:
        //0064a234 33c0
        xor eax, eax
        //0064a236 8945e0
        mov dword ptr [ebp - 020h], eax
        mesh_64a239:
        //0064a239 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //0064a23c 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //0064a23f 3bc2
        cmp eax, edx
        //0064a241 0f8d7d030000
        jge mesh_64a5c4
        //0064a247 8b5d14
        mov ebx, dword ptr [ebp + 014h]
        //0064a24a 8b5318
        mov edx, dword ptr [ebx + 018h]
        //0064a24d 8b4dcc
        mov ecx, dword ptr [ebp - 034h]
        //0064a250 8b7308
        mov esi, dword ptr [ebx + 8]
        //0064a253 03044a
        add eax, dword ptr [edx + ecx*2]
        //0064a256 8b3c86
        mov edi, dword ptr [esi + eax*4]
        //0064a259 8b450c
        mov eax, dword ptr [ebp + 0ch]
        //0064a25c 897dec
        mov dword ptr [ebp - 014h], edi
        //0064a25f 3bf8
        cmp edi, eax
        //0064a261 0f8c55030000
        jl mesh_64a5bc
        //0064a267 8b55c0
        mov edx, dword ptr [ebp - 040h]
        //0064a26a 8bc7
        mov eax, edi
        //0064a26c 3bc2
        cmp eax, edx
        //0064a26e 0f8d48030000
        jge mesh_64a5bc
        //0064a274 33c0
        xor eax, eax
        //0064a276 8bd7
        mov edx, edi
        //0064a278 8d1c92
        lea ebx, [edx + edx*4]
        //0064a27b 8945e4
        mov dword ptr [ebp - 01ch], eax
        //0064a27e 03db
        add ebx, ebx
        //0064a280 03db
        add ebx, ebx
        //0064a282 8b4d08
        mov ecx, dword ptr [ebp + 8]
        //0064a285 035918
        add ebx, dword ptr [ecx + 018h]
        mesh_64a288:
        //0064a288 8b45d0
        mov eax, dword ptr [ebp - 030h]
        //0064a28b 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0064a28e 3b0493
        cmp eax, dword ptr [ebx + edx*4]
        //0064a291 740b
        je mesh_64a29e
        //0064a293 8bc2
        mov eax, edx
        //0064a295 40
        inc eax
        //0064a296 83f802
        cmp eax, 2
        //0064a299 8945e4
        mov dword ptr [ebp - 01ch], eax
        //0064a29c 7cea
        jl mesh_64a288
        mesh_64a29e:
        //0064a29e 33db
        xor ebx, ebx
        mesh_64a2a0:
        //0064a2a0 8bb568ffffff
        mov esi, dword ptr [ebp - 098h]
        //0064a2a6 3bde
        cmp ebx, esi
        //0064a2a8 0f8d8b010000
        jge mesh_64a439
        //0064a2ae bfffffffff
        mov edi, 0ffffffffh
        //0064a2b3 8d341b
        lea esi, [ebx + ebx]
        //0064a2b6 03f6
        add esi, esi
        //0064a2b8 2bf3
        sub esi, ebx
        //0064a2ba 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //0064a2bd 8b4d08
        mov ecx, dword ptr [ebp + 8]
        //0064a2c0 ff74f004
        push dword ptr [eax + esi*8 + 4]
        //0064a2c4 ff34f0
        push dword ptr [eax + esi*8]
        //0064a2c7 e8f80a0500
        call meshNative0069adc4
        //0064a2cc 85c0
        test eax, eax
        //0064a2ce 7c34
        jl mesh_64a304
        //0064a2d0 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0064a2d3 8b5208
        mov edx, dword ptr [edx + 8]
        //0064a2d6 03c0
        add eax, eax
        //0064a2d8 03c0
        add eax, eax
        //0064a2da 8d04c0
        lea eax, [eax + eax*8]
        //0064a2dd 837c100400
        cmp dword ptr [eax + edx + 4], 0
        //0064a2e2 0f8442010000
        je mesh_64a42a
        //0064a2e8 8b4dec
        mov ecx, dword ptr [ebp - 014h]
        //0064a2eb 8d3409
        lea esi, [ecx + ecx]
        //0064a2ee 03f6
        add esi, esi
        //0064a2f0 8d3c36
        lea edi, [esi + esi]
        //0064a2f3 03fe
        add edi, esi
        //0064a2f5 037c1008
        add edi, dword ptr [eax + edx + 8]
        //0064a2f9 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0064a2fc 8b3c87
        mov edi, dword ptr [edi + eax*4]
        //0064a2ff e926010000
        jmp mesh_64a42a
        mesh_64a304:
        //0064a304 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //0064a307 8b04f0
        mov eax, dword ptr [eax + esi*8]
        //0064a30a 85c0
        test eax, eax
        //0064a30c 0f8439030000
        je mesh_64a64b
        //0064a312 83f801
        cmp eax, 1
        //0064a315 0f84d5000000
        je mesh_64a3f0
        //0064a31b 83f802
        cmp eax, 2
        //0064a31e 7561
        jne mesh_64a381
        //0064a320 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //0064a323 8b44f004
        mov eax, dword ptr [eax + esi*8 + 4]
        //0064a327 85c0
        test eax, eax
        //0064a329 7c02
        jl mesh_64a32d
        //0064a32b 7e23
        jle mesh_64a350
        mesh_64a32d:
        //0064a32d b944289f00
        mov ecx, offset meshData009f2844
        //0064a332 ba50020000
        mov edx, 0250h
        //0064a337 e820a21400
        call meshDiagnosticContext
        //0064a33c 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //0064a33f ff74f004
        push dword ptr [eax + esi*8 + 4]
        //0064a343 68b4289f00
        push offset meshData009f28b4
        //0064a348 e84f9f1400
        call meshDiagnosticFatal
        //0064a34d 83c408
        add esp, 8
        mesh_64a350:
        //0064a350 8b4508
        mov eax, dword ptr [ebp + 8]
        //0064a353 83b87401000000
        cmp dword ptr [eax + 0174h], 0
        //0064a35a 0f84ca000000
        je mesh_64a42a
        //0064a360 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0064a363 8d1400
        lea edx, [eax + eax]
        //0064a366 03d2
        add edx, edx
        //0064a368 8d3412
        lea esi, [edx + edx]
        //0064a36b 03f2
        add esi, edx
        //0064a36d 8b4d08
        mov ecx, dword ptr [ebp + 8]
        //0064a370 03b178010000
        add esi, dword ptr [ecx + 0178h]
        //0064a376 8b7de4
        mov edi, dword ptr [ebp - 01ch]
        //0064a379 8b3cbe
        mov edi, dword ptr [esi + edi*4]
        //0064a37c e9a9000000
        jmp mesh_64a42a
        mesh_64a381:
        //0064a381 83f803
        cmp eax, 3
        //0064a384 7546
        jne mesh_64a3cc
        //0064a386 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //0064a389 8b44f004
        mov eax, dword ptr [eax + esi*8 + 4]
        //0064a38d 85c0
        test eax, eax
        //0064a38f 0f8c40020000
        jl mesh_64a5d5
        //0064a395 83f80a
        cmp eax, 0ah
        //0064a398 0f8d37020000
        jge mesh_64a5d5
        mesh_64a39e:
        //0064a39e 03c0
        add eax, eax
        //0064a3a0 8b5508
        mov edx, dword ptr [ebp + 8]
        //0064a3a3 83bcc2c400000000
        cmp dword ptr [edx + eax*8 + 0c4h], 0
        //0064a3ab 747d
        je mesh_64a42a
        //0064a3ad 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //0064a3b0 8d0c12
        lea ecx, [edx + edx]
        //0064a3b3 03c9
        add ecx, ecx
        //0064a3b5 8d3c09
        lea edi, [ecx + ecx]
        //0064a3b8 03f9
        add edi, ecx
        //0064a3ba 8b7508
        mov esi, dword ptr [ebp + 8]
        //0064a3bd 03bcc6c8000000
        add edi, dword ptr [esi + eax*8 + 0c8h]
        //0064a3c4 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0064a3c7 8b3c87
        mov edi, dword ptr [edi + eax*4]
        //0064a3ca eb5e
        jmp mesh_64a42a
        mesh_64a3cc:
        //0064a3cc b944289f00
        mov ecx, offset meshData009f2844
        //0064a3d1 ba5b020000
        mov edx, 025bh
        //0064a3d6 e881a11400
        call meshDiagnosticContext
        //0064a3db 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //0064a3de ff34f0
        push dword ptr [eax + esi*8]
        //0064a3e1 68e4289f00
        push offset meshData009f28e4
        //0064a3e6 e8b19e1400
        call meshDiagnosticFatal
        //0064a3eb 83c408
        add esp, 8
        //0064a3ee eb3a
        jmp mesh_64a42a
        mesh_64a3f0:
        //0064a3f0 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //0064a3f3 837cf00400
        cmp dword ptr [eax + esi*8 + 4], 0
        //0064a3f8 0f8525020000
        jne mesh_64a623
        mesh_64a3fe:
        //0064a3fe 8b4508
        mov eax, dword ptr [ebp + 8]
        //0064a401 83b8a401000000
        cmp dword ptr [eax + 01a4h], 0
        //0064a408 0f84f6010000
        je mesh_64a604
        mesh_64a40e:
        //0064a40e 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0064a411 8d1400
        lea edx, [eax + eax]
        //0064a414 03d2
        add edx, edx
        //0064a416 8d3412
        lea esi, [edx + edx]
        //0064a419 03f2
        add esi, edx
        //0064a41b 8b4d08
        mov ecx, dword ptr [ebp + 8]
        //0064a41e 03b1a8010000
        add esi, dword ptr [ecx + 01a8h]
        //0064a424 8b7de4
        mov edi, dword ptr [ebp - 01ch]
        //0064a427 8b3cbe
        mov edi, dword ptr [esi + edi*4]
        mesh_64a42a:
        //0064a42a 8b856cffffff
        mov eax, dword ptr [ebp - 094h]
        //0064a430 893c98
        mov dword ptr [eax + ebx*4], edi
        //0064a433 43
        inc ebx
        //0064a434 e967feffff
        jmp mesh_64a2a0
        mesh_64a439:
        //0064a439 8b55b0
        mov edx, dword ptr [ebp - 050h]
        //0064a43c 8b45ac
        mov eax, dword ptr [ebp - 054h]
        //0064a43f 8b8d10ffffff
        mov ecx, dword ptr [ebp - 0f0h]
        //0064a445 8955dc
        mov dword ptr [ebp - 024h], edx
        //0064a448 3bd1
        cmp edx, ecx
        //0064a44a 8945d8
        mov dword ptr [ebp - 028h], eax
        //0064a44d 894da4
        mov dword ptr [ebp - 05ch], ecx
        //0064a450 7d4c
        jge mesh_64a49e
        //0064a452 8b8514ffffff
        mov eax, dword ptr [ebp - 0ech]
        //0064a458 8b956cffffff
        mov edx, dword ptr [ebp - 094h]
        //0064a45e 8d0c36
        lea ecx, [esi + esi]
        //0064a461 8945a8
        mov dword ptr [ebp - 058h], eax
        //0064a464 03c9
        add ecx, ecx
        //0064a466 8955c4
        mov dword ptr [ebp - 03ch], edx
        //0064a469 894dc8
        mov dword ptr [ebp - 038h], ecx
        mesh_64a46c:
        //0064a46c 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //0064a46f 8d1c00
        lea ebx, [eax + eax]
        //0064a472 03db
        add ebx, ebx
        //0064a474 035da8
        add ebx, dword ptr [ebp - 058h]
        //0064a477 8b55c8
        mov edx, dword ptr [ebp - 038h]
        //0064a47a 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        //0064a47d 52
        push edx
        //0064a47e 51
        push ecx
        //0064a47f 53
        push ebx
        //0064a480 e8635b1800
        call meshCompareBytes
        //0064a485 83c40c
        add esp, 0ch
        //0064a488 85c0
        test eax, eax
        //0064a48a 7412
        je mesh_64a49e
        //0064a48c 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //0064a48f 03c6
        add eax, esi
        //0064a491 8b55a4
        mov edx, dword ptr [ebp - 05ch]
        //0064a494 8945dc
        mov dword ptr [ebp - 024h], eax
        //0064a497 ff45d8
        inc dword ptr [ebp - 028h]
        //0064a49a 3bc2
        cmp eax, edx
        //0064a49c 7cce
        jl mesh_64a46c
        mesh_64a49e:
        //0064a49e 8b55a4
        mov edx, dword ptr [ebp - 05ch]
        //0064a4a1 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //0064a4a4 3bc2
        cmp eax, edx
        //0064a4a6 0f8cf3000000
        jl mesh_64a59f
        //0064a4ac 8b856cffffff
        mov eax, dword ptr [ebp - 094h]
        //0064a4b2 85f6
        test esi, esi
        //0064a4b4 8945a8
        mov dword ptr [ebp - 058h], eax
        //0064a4b7 0f8ed8000000
        jle mesh_64a595
        //0064a4bd 8bc2
        mov eax, edx
        //0064a4bf 8d1430
        lea edx, [eax + esi]
        //0064a4c2 8b850cffffff
        mov eax, dword ptr [ebp - 0f4h]
        //0064a4c8 3bd0
        cmp edx, eax
        //0064a4ca 7f3a
        jg mesh_64a506
        //0064a4cc 8b45a8
        mov eax, dword ptr [ebp - 058h]
        //0064a4cf 85c0
        test eax, eax
        //0064a4d1 7428
        je mesh_64a4fb
        //0064a4d3 8b4da4
        mov ecx, dword ptr [ebp - 05ch]
        //0064a4d6 03c9
        add ecx, ecx
        //0064a4d8 03c9
        add ecx, ecx
        //0064a4da 038d14ffffff
        add ecx, dword ptr [ebp - 0ech]
        //0064a4e0 8d0436
        lea eax, [esi + esi]
        //0064a4e3 03c0
        add eax, eax
        //0064a4e5 50
        push eax
        //0064a4e6 8b55a8
        mov edx, dword ptr [ebp - 058h]
        //0064a4e9 52
        push edx
        //0064a4ea 51
        push ecx
        //0064a4eb e870391700
        call meshCopyBytes
        //0064a4f0 83c40c
        add esp, 0ch
        //0064a4f3 8b9510ffffff
        mov edx, dword ptr [ebp - 0f0h]
        //0064a4f9 03d6
        add edx, esi
        mesh_64a4fb:
        //0064a4fb 899510ffffff
        mov dword ptr [ebp - 0f0h], edx
        //0064a501 e98f000000
        jmp mesh_64a595
        mesh_64a506:
        //0064a506 7e1e
        jle mesh_64a526
        //0064a508 8b4da4
        mov ecx, dword ptr [ebp - 05ch]
        //0064a50b 8d5c3107
        lea ebx, [ecx + esi + 7]
        //0064a50f b801000080
        mov eax, 080000001h
        //0064a514 f7eb
        imul ebx
        //0064a516 03d3
        add edx, ebx
        //0064a518 c1fa02
        sar edx, 2
        //0064a51b c1fb1f
        sar ebx, 01fh
        //0064a51e 2bd3
        sub edx, ebx
        //0064a520 03d2
        add edx, edx
        //0064a522 03d2
        add edx, edx
        //0064a524 03d2
        add edx, edx
        mesh_64a526:
        //0064a526 8b8d18ffffff
        mov ecx, dword ptr [ebp - 0e8h]
        //0064a52c 03d2
        add edx, edx
        //0064a52e 03d2
        add edx, edx
        //0064a530 894da4
        mov dword ptr [ebp - 05ch], ecx
        //0064a533 8b01
        mov eax, dword ptr [ecx]
        //0064a535 52
        push edx
        //0064a536 ffb514ffffff
        push dword ptr [ebp - 0ech]
        //0064a53c ff5020
        call dword ptr [eax + 020h]
        //0064a53f 8bd8
        mov ebx, eax
        //0064a541 8b4da4
        mov ecx, dword ptr [ebp - 05ch]
        //0064a544 8b11
        mov edx, dword ptr [ecx]
        //0064a546 53
        push ebx
        //0064a547 ff5208
        call dword ptr [edx + 8]
        //0064a54a 85db
        test ebx, ebx
        //0064a54c 0f8430010000
        je mesh_64a682
        //0064a552 c1e802
        shr eax, 2
        //0064a555 8b8d10ffffff
        mov ecx, dword ptr [ebp - 0f0h]
        //0064a55b 8b55a8
        mov edx, dword ptr [ebp - 058h]
        //0064a55e 89850cffffff
        mov dword ptr [ebp - 0f4h], eax
        //0064a564 85d2
        test edx, edx
        //0064a566 899d14ffffff
        mov dword ptr [ebp - 0ech], ebx
        //0064a56c 741f
        je mesh_64a58d
        //0064a56e 03c9
        add ecx, ecx
        //0064a570 03c9
        add ecx, ecx
        //0064a572 03d9
        add ebx, ecx
        //0064a574 8d1436
        lea edx, [esi + esi]
        //0064a577 03d2
        add edx, edx
        //0064a579 8b4da8
        mov ecx, dword ptr [ebp - 058h]
        //0064a57c 52
        push edx
        //0064a57d 51
        push ecx
        //0064a57e 53
        push ebx
        //0064a57f e8dc381700
        call meshCopyBytes
        //0064a584 83c40c
        add esp, 0ch
        //0064a587 8b8d10ffffff
        mov ecx, dword ptr [ebp - 0f0h]
        mesh_64a58d:
        //0064a58d 03ce
        add ecx, esi
        //0064a58f 898d10ffffff
        mov dword ptr [ebp - 0f0h], ecx
        mesh_64a595:
        //0064a595 8b45b4
        mov eax, dword ptr [ebp - 04ch]
        //0064a598 8945d8
        mov dword ptr [ebp - 028h], eax
        //0064a59b 40
        inc eax
        //0064a59c 8945b4
        mov dword ptr [ebp - 04ch], eax
        mesh_64a59f:
        //0064a59f 8b4520
        mov eax, dword ptr [ebp + 020h]
        //0064a5a2 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //0064a5a5 8b55ec
        mov edx, dword ptr [ebp - 014h]
        //0064a5a8 034814
        add ecx, dword ptr [eax + 014h]
        //0064a5ab 8d1c12
        lea ebx, [edx + edx]
        //0064a5ae 03da
        add ebx, edx
        //0064a5b0 03db
        add ebx, ebx
        //0064a5b2 8b75e4
        mov esi, dword ptr [ebp - 01ch]
        //0064a5b5 035da0
        add ebx, dword ptr [ebp - 060h]
        //0064a5b8 66890c73
        mov word ptr [ebx + esi*2], cx
        mesh_64a5bc:
        //0064a5bc ff45e0
        inc dword ptr [ebp - 020h]
        //0064a5bf e975fcffff
        jmp mesh_64a239
        mesh_64a5c4:
        //0064a5c4 8b4508
        mov eax, dword ptr [ebp + 8]
        //0064a5c7 8b4004
        mov eax, dword ptr [eax + 4]
        mesh_64a5ca:
        //0064a5ca 8b55b8
        mov edx, dword ptr [ebp - 048h]
        //0064a5cd 8955d0
        mov dword ptr [ebp - 030h], edx
        //0064a5d0 e9f6fbffff
        jmp mesh_64a1cb
        mesh_64a5d5:
        //0064a5d5 b944289f00
        mov ecx, offset meshData009f2844
        //0064a5da ba56020000
        mov edx, 0256h
        //0064a5df e8789f1400
        call meshDiagnosticContext
        //0064a5e4 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //0064a5e7 ff74f004
        push dword ptr [eax + esi*8 + 4]
        //0064a5eb 68cc289f00
        push offset meshData009f28cc
        //0064a5f0 e8a79c1400
        call meshDiagnosticFatal
        //0064a5f5 83c408
        add esp, 8
        //0064a5f8 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //0064a5fb 8b44f004
        mov eax, dword ptr [eax + esi*8 + 4]
        //0064a5ff e99afdffff
        jmp mesh_64a39e
        mesh_64a604:
        //0064a604 b944289f00
        mov ecx, offset meshData009f2844
        //0064a609 ba4b020000
        mov edx, 024bh
        //0064a60e e8499f1400
        call meshDiagnosticContext
        //0064a613 68a0289f00
        push offset meshData009f28a0
        //0064a618 e87f9c1400
        call meshDiagnosticFatal
        //0064a61d 59
        pop ecx
        //0064a61e e9ebfdffff
        jmp mesh_64a40e
        mesh_64a623:
        //0064a623 b944289f00
        mov ecx, offset meshData009f2844
        //0064a628 ba4a020000
        mov edx, 024ah
        //0064a62d e82a9f1400
        call meshDiagnosticContext
        //0064a632 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //0064a635 ff74f004
        push dword ptr [eax + esi*8 + 4]
        //0064a639 6888289f00
        push offset meshData009f2888
        //0064a63e e8599c1400
        call meshDiagnosticFatal
        //0064a643 83c408
        add esp, 8
        //0064a646 e9b3fdffff
        jmp mesh_64a3fe
        mesh_64a64b:
        //0064a64b 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //0064a64e 837cf00400
        cmp dword ptr [eax + esi*8 + 4], 0
        //0064a653 7508
        jne mesh_64a65d
        mesh_64a655:
        //0064a655 8b7dd0
        mov edi, dword ptr [ebp - 030h]
        //0064a658 e9cdfdffff
        jmp mesh_64a42a
        mesh_64a65d:
        //0064a65d b944289f00
        mov ecx, offset meshData009f2844
        //0064a662 ba46020000
        mov edx, 0246h
        //0064a667 e8f09e1400
        call meshDiagnosticContext
        //0064a66c 8b451c
        mov eax, dword ptr [ebp + 01ch]
        //0064a66f ff74f004
        push dword ptr [eax + esi*8 + 4]
        //0064a673 6870289f00
        push offset meshData009f2870
        //0064a678 e81f9c1400
        call meshDiagnosticFatal
        //0064a67d 83c408
        add esp, 8
        //0064a680 ebd3
        jmp mesh_64a655
        mesh_64a682:
        //0064a682 8d9d10ffffff
        lea ebx, [ebp - 0f0h]
        //0064a688 8b45a8
        mov eax, dword ptr [ebp - 058h]
        //0064a68b 8d8d14ffffff
        lea ecx, [ebp - 0ech]
        //0064a691 6a08
        push 8
        //0064a693 8d950cffffff
        lea edx, [ebp - 0f4h]
        //0064a699 50
        push eax
        //0064a69a 6a04
        push 4
        //0064a69c 56
        push esi
        //0064a69d ffb510ffffff
        push dword ptr [ebp - 0f0h]
        //0064a6a3 ffb518ffffff
        push dword ptr [ebp - 0e8h]
        //0064a6a9 53
        push ebx
        //0064a6aa e8c1c61400
        call lrc_score_host::insertArray
        //0064a6af e9e1feffff
        jmp mesh_64a595
        mesh_64a6b4:
        //0064a6b4 8b5dbc
        mov ebx, dword ptr [ebp - 044h]
        //0064a6b7 8d4b24
        lea ecx, [ebx + 024h]
        //0064a6ba 8d7320
        lea esi, [ebx + 020h]
        //0064a6bd 6a08
        push 8
        //0064a6bf 8b45a4
        mov eax, dword ptr [ebp - 05ch]
        //0064a6c2 6a00
        push 0
        //0064a6c4 8b55ac
        mov edx, dword ptr [ebp - 054h]
        //0064a6c7 6a02
        push 2
        //0064a6c9 50
        push eax
        //0064a6ca ff7320
        push dword ptr [ebx + 020h]
        //0064a6cd ff7328
        push dword ptr [ebx + 028h]
        //0064a6d0 56
        push esi
        //0064a6d1 e89ac61400
        call lrc_score_host::insertArray
        //0064a6d6 8bd0
        mov edx, eax
        //0064a6d8 e9c4e8ffff
        jmp mesh_648fa1
        mesh_64a6dd:
        //0064a6dd 8b5020
        mov edx, dword ptr [eax + 020h]
        //0064a6e0 e9bce8ffff
        jmp mesh_648fa1
        mesh_64a6e5:
        //0064a6e5 8b45bc
        mov eax, dword ptr [ebp - 044h]
        //0064a6e8 8b5024
        mov edx, dword ptr [eax + 024h]
        //0064a6eb 85d2
        test edx, edx
        //0064a6ed 7409
        je mesh_64a6f8
        //0064a6ef 8b4828
        mov ecx, dword ptr [eax + 028h]
        //0064a6f2 8b31
        mov esi, dword ptr [ecx]
        //0064a6f4 52
        push edx
        //0064a6f5 ff5624
        call dword ptr [esi + 024h]
        mesh_64a6f8:
        //0064a6f8 33c0
        xor eax, eax
        //0064a6fa 8b55bc
        mov edx, dword ptr [ebp - 044h]
        //0064a6fd 894224
        mov dword ptr [edx + 024h], eax
        //0064a700 894220
        mov dword ptr [edx + 020h], eax
        //0064a703 89421c
        mov dword ptr [edx + 01ch], eax
        //0064a706 e92fe9ffff
        jmp mesh_64903a
        mesh_64a70b:
        //0064a70b 8b7b04
        mov edi, dword ptr [ebx + 4]
        //0064a70e e901e9ffff
        jmp mesh_649014
        mesh_64a713:
        //0064a713 8b4520
        mov eax, dword ptr [ebp + 020h]
        //0064a716 8b501c
        mov edx, dword ptr [eax + 01ch]
        //0064a719 e980faffff
        jmp mesh_64a19e
        mesh_64a71e:
        //0064a71e 8d4b08
        lea ecx, [ebx + 8]
        //0064a721 8d7304
        lea esi, [ebx + 4]
        //0064a724 8b45a4
        mov eax, dword ptr [ebp - 05ch]
        //0064a727 6a08
        push 8
        //0064a729 8bd3
        mov edx, ebx
        //0064a72b 6a00
        push 0
        //0064a72d 6a04
        push 4
        //0064a72f 50
        push eax
        //0064a730 ff7304
        push dword ptr [ebx + 4]
        //0064a733 ff730c
        push dword ptr [ebx + 0ch]
        //0064a736 56
        push esi
        //0064a737 e834c61400
        call lrc_score_host::insertArray
        //0064a73c e96ee9ffff
        jmp mesh_6490af
        mesh_64a741:
        //0064a741 8b4304
        mov eax, dword ptr [ebx + 4]
        //0064a744 e966e9ffff
        jmp mesh_6490af
        mesh_64a749:
        //0064a749 8b45bc
        mov eax, dword ptr [ebp - 044h]
        //0064a74c 8b704c
        mov esi, dword ptr [eax + 04ch]
        //0064a74f e902e7ffff
        jmp mesh_648e56
    }
}
__declspec(naked) void meshNative0064a754() {
    __asm {
        //0064a754 55
        push ebp
        //0064a755 8bec
        mov ebp, esp
        //0064a757 6aff
        push -1
        //0064a759 68b4fa8c00
        push offset lrcShaderMeshHandler0064a754
        //0064a75e 64a100000000
        mov eax, dword ptr fs:[0]
        //0064a764 50
        push eax
        //0064a765 64892500000000
        mov dword ptr fs:[0], esp
        //0064a76c 83ec14
        sub esp, 014h
        //0064a76f 8965f0
        mov dword ptr [ebp - 010h], esp
        //0064a772 897de4
        mov dword ptr [ebp - 01ch], edi
        //0064a775 8975e8
        mov dword ptr [ebp - 018h], esi
        //0064a778 895dec
        mov dword ptr [ebp - 014h], ebx
        //0064a77b 894de0
        mov dword ptr [ebp - 020h], ecx
        //0064a77e c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0064a785 c745fc01000000
        mov dword ptr [ebp - 4], 1
        //0064a78c c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0064a793 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        //0064a796 8d4114
        lea eax, [ecx + 014h]
        //0064a799 8b511c
        mov edx, dword ptr [ecx + 01ch]
        //0064a79c 85d2
        test edx, edx
        //0064a79e 740c
        je mesh_64a7ac
        //0064a7a0 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //0064a7a3 8b01
        mov eax, dword ptr [ecx]
        //0064a7a5 52
        push edx
        //0064a7a6 ff5024
        call dword ptr [eax + 024h]
        //0064a7a9 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        mesh_64a7ac:
        //0064a7ac c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0064a7b3 8d4104
        lea eax, [ecx + 4]
        //0064a7b6 8b510c
        mov edx, dword ptr [ecx + 0ch]
        //0064a7b9 85d2
        test edx, edx
        //0064a7bb 7409
        je mesh_64a7c6
        //0064a7bd 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //0064a7c0 8b01
        mov eax, dword ptr [ecx]
        //0064a7c2 52
        push edx
        //0064a7c3 ff5024
        call dword ptr [eax + 024h]
        mesh_64a7c6:
        //0064a7c6 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0064a7c9 64890d00000000
        mov dword ptr fs:[0], ecx
        //0064a7d0 8be5
        mov esp, ebp
        //0064a7d2 5d
        pop ebp
        //0064a7d3 c3
        ret
    }
}
__declspec(naked) void meshNative0064a7d4() {
    __asm {
        //0064a7d4 55
        push ebp
        //0064a7d5 8bec
        mov ebp, esp
        //0064a7d7 6aff
        push -1
        //0064a7d9 68e2fa8c00
        push offset lrcShaderMeshHandler0064a7d4
        //0064a7de 64a100000000
        mov eax, dword ptr fs:[0]
        //0064a7e4 50
        push eax
        //0064a7e5 64892500000000
        mov dword ptr fs:[0], esp
        //0064a7ec 83ec14
        sub esp, 014h
        //0064a7ef 8965f0
        mov dword ptr [ebp - 010h], esp
        //0064a7f2 897de4
        mov dword ptr [ebp - 01ch], edi
        //0064a7f5 8975e8
        mov dword ptr [ebp - 018h], esi
        //0064a7f8 895dec
        mov dword ptr [ebp - 014h], ebx
        //0064a7fb 894de0
        mov dword ptr [ebp - 020h], ecx
        //0064a7fe c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0064a805 c745fc01000000
        mov dword ptr [ebp - 4], 1
        //0064a80c c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0064a813 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        //0064a816 8d4110
        lea eax, [ecx + 010h]
        //0064a819 8b5118
        mov edx, dword ptr [ecx + 018h]
        //0064a81c 85d2
        test edx, edx
        //0064a81e 740c
        je mesh_64a82c
        //0064a820 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //0064a823 8b01
        mov eax, dword ptr [ecx]
        //0064a825 52
        push edx
        //0064a826 ff5024
        call dword ptr [eax + 024h]
        //0064a829 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        mesh_64a82c:
        //0064a82c c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0064a833 8b4108
        mov eax, dword ptr [ecx + 8]
        //0064a836 85c0
        test eax, eax
        //0064a838 7409
        je mesh_64a843
        //0064a83a 8b490c
        mov ecx, dword ptr [ecx + 0ch]
        //0064a83d 8b11
        mov edx, dword ptr [ecx]
        //0064a83f 50
        push eax
        //0064a840 ff5224
        call dword ptr [edx + 024h]
        mesh_64a843:
        //0064a843 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0064a846 64890d00000000
        mov dword ptr fs:[0], ecx
        //0064a84d 8be5
        mov esp, ebp
        //0064a84f 5d
        pop ebp
        //0064a850 c3
        ret
    }
}
__declspec(naked) void meshNative0069adc4() {
    __asm {
        //0069adc4 56
        push esi
        //0069adc5 53
        push ebx
        //0069adc6 8bc1
        mov eax, ecx
        //0069adc8 33f6
        xor esi, esi
        //0069adca 8b88e4010000
        mov ecx, dword ptr [eax + 01e4h]
        //0069add0 85c9
        test ecx, ecx
        //0069add2 7e2c
        jle mesh_69ae00
        //0069add4 8b90e8010000
        mov edx, dword ptr [eax + 01e8h]
        //0069adda 8d0436
        lea eax, [esi + esi]
        //0069addd 03c0
        add eax, eax
        //0069addf 8d04c0
        lea eax, [eax + eax*8]
        mesh_69ade2:
        //0069ade2 0fb65c1022
        movzx ebx, byte ptr [eax + edx + 022h]
        //0069ade7 3b5c240c
        cmp ebx, dword ptr [esp + 0ch]
        //0069adeb 750b
        jne mesh_69adf8
        //0069aded 0fb65c1023
        movzx ebx, byte ptr [eax + edx + 023h]
        //0069adf2 3b5c2410
        cmp ebx, dword ptr [esp + 010h]
        //0069adf6 7412
        je mesh_69ae0a
        mesh_69adf8:
        //0069adf8 83c024
        add eax, 024h
        //0069adfb 46
        inc esi
        //0069adfc 3bf1
        cmp esi, ecx
        //0069adfe 7ce2
        jl mesh_69ade2
        mesh_69ae00:
        //0069ae00 b8ffffffff
        mov eax, 0ffffffffh
        //0069ae05 5b
        pop ebx
        //0069ae06 5e
        pop esi
        //0069ae07 c20800
        ret 8
        mesh_69ae0a:
        //0069ae0a 8bc6
        mov eax, esi
        //0069ae0c 5b
        pop ebx
        //0069ae0d 5e
        pop esi
        //0069ae0e c20800
        ret 8
    }
}
__declspec(naked) void meshNative0069b148() {
    __asm {
        //0069b148 55
        push ebp
        //0069b149 8bec
        mov ebp, esp
        //0069b14b 6aff
        push -1
        //0069b14d 68ee4e8d00
        push offset lrcShaderMeshHandler0069b148
        //0069b152 64a100000000
        mov eax, dword ptr fs:[0]
        //0069b158 50
        push eax
        //0069b159 64892500000000
        mov dword ptr fs:[0], esp
        //0069b160 83ec40
        sub esp, 040h
        //0069b163 8965f0
        mov dword ptr [ebp - 010h], esp
        //0069b166 897dc8
        mov dword ptr [ebp - 038h], edi
        //0069b169 8975cc
        mov dword ptr [ebp - 034h], esi
        //0069b16c 895dd0
        mov dword ptr [ebp - 030h], ebx
        //0069b16f 894dd8
        mov dword ptr [ebp - 028h], ecx
        //0069b172 8b15286a9b00
        mov edx, dword ptr [defaultAllocator]
        //0069b178 33c0
        xor eax, eax
        //0069b17a 8945c0
        mov dword ptr [ebp - 040h], eax
        //0069b17d 8945bc
        mov dword ptr [ebp - 044h], eax
        //0069b180 8945b8
        mov dword ptr [ebp - 048h], eax
        //0069b183 8955c4
        mov dword ptr [ebp - 03ch], edx
        //0069b186 c745b401000000
        mov dword ptr [ebp - 04ch], 1
        //0069b18d c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0069b194 8bc1
        mov eax, ecx
        //0069b196 8b5014
        mov edx, dword ptr [eax + 014h]
        //0069b199 3b55b8
        cmp edx, dword ptr [ebp - 048h]
        //0069b19c 8955e0
        mov dword ptr [ebp - 020h], edx
        //0069b19f 7f0a
        jg mesh_69b1ab
        //0069b1a1 8bc2
        mov eax, edx
        //0069b1a3 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069b1a6 8945bc
        mov dword ptr [ebp - 044h], eax
        //0069b1a9 eb36
        jmp mesh_69b1e1
        mesh_69b1ab:
        //0069b1ab 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        //0069b1ae 8bc2
        mov eax, edx
        //0069b1b0 8d1400
        lea edx, [eax + eax]
        //0069b1b3 03d2
        add edx, edx
        //0069b1b5 8b1e
        mov ebx, dword ptr [esi]
        //0069b1b7 8bce
        mov ecx, esi
        //0069b1b9 52
        push edx
        //0069b1ba ff75c0
        push dword ptr [ebp - 040h]
        //0069b1bd ff5320
        call dword ptr [ebx + 020h]
        //0069b1c0 8bd8
        mov ebx, eax
        //0069b1c2 8b16
        mov edx, dword ptr [esi]
        //0069b1c4 8bce
        mov ecx, esi
        //0069b1c6 53
        push ebx
        //0069b1c7 ff5208
        call dword ptr [edx + 8]
        //0069b1ca 85db
        test ebx, ebx
        //0069b1cc 0f8495010000
        je mesh_69b367
        //0069b1d2 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //0069b1d5 c1e802
        shr eax, 2
        //0069b1d8 8955bc
        mov dword ptr [ebp - 044h], edx
        //0069b1db 8945b8
        mov dword ptr [ebp - 048h], eax
        //0069b1de 895dc0
        mov dword ptr [ebp - 040h], ebx
        mesh_69b1e1:
        //0069b1e1 33f6
        xor esi, esi
        //0069b1e3 85d2
        test edx, edx
        //0069b1e5 7e16
        jle mesh_69b1fd
        mesh_69b1e7:
        //0069b1e7 8934b3
        mov dword ptr [ebx + esi*4], esi
        //0069b1ea 8b45bc
        mov eax, dword ptr [ebp - 044h]
        //0069b1ed 46
        inc esi
        //0069b1ee 8945e0
        mov dword ptr [ebp - 020h], eax
        //0069b1f1 3bf0
        cmp esi, eax
        //0069b1f3 7d05
        jge mesh_69b1fa
        //0069b1f5 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069b1f8 ebed
        jmp mesh_69b1e7
        mesh_69b1fa:
        //0069b1fa 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        mesh_69b1fd:
        //0069b1fd 8b55d8
        mov edx, dword ptr [ebp - 028h]
        //0069b200 8b7a18
        mov edi, dword ptr [edx + 018h]
        //0069b203 85db
        test ebx, ebx
        //0069b205 893d30159a00
        push edx
        mov edx,dword ptr [meshGlobal009a1530]
        mov dword ptr [edx], edi
        pop edx
        //0069b20b 7408
        je mesh_69b215
        //0069b20d 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //0069b210 83fa02
        cmp edx, 2
        //0069b213 7d3f
        jge mesh_69b254
        mesh_69b215:
        //0069b215 6aff
        push -1
        //0069b217 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //0069b21a 6a00
        push 0
        //0069b21c 53
        push ebx
        //0069b21d e8aa020000
        call meshNative0069b4cc
        //0069b222 8bd8
        mov ebx, eax
        //0069b224 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0069b22b 8b55c0
        mov edx, dword ptr [ebp - 040h]
        //0069b22e 85d2
        test edx, edx
        //0069b230 7409
        je mesh_69b23b
        //0069b232 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        //0069b235 8b31
        mov esi, dword ptr [ecx]
        //0069b237 52
        push edx
        //0069b238 ff5624
        call dword ptr [esi + 024h]
        mesh_69b23b:
        //0069b23b 8bc3
        mov eax, ebx
        //0069b23d 8b7dc8
        mov edi, dword ptr [ebp - 038h]
        //0069b240 8b75cc
        mov esi, dword ptr [ebp - 034h]
        //0069b243 8b5dd0
        mov ebx, dword ptr [ebp - 030h]
        //0069b246 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0069b249 64890d00000000
        mov dword ptr fs:[0], ecx
        //0069b250 8be5
        mov esp, ebp
        //0069b252 5d
        pop ebp
        //0069b253 c3
        ret
        mesh_69b254:
        //0069b254 be01000000
        mov esi, 1
        //0069b259 8b03
        mov eax, dword ptr [ebx]
        //0069b25b 8975e8
        mov dword ptr [ebp - 018h], esi
        //0069b25e 8bca
        mov ecx, edx
        //0069b260 d1f9
        sar ecx, 1
        //0069b262 8955ec
        mov dword ptr [ebp - 014h], edx
        //0069b265 8b348b
        mov esi, dword ptr [ebx + ecx*4]
        //0069b268 83fa01
        cmp edx, 1
        //0069b26b 8933
        mov dword ptr [ebx], esi
        //0069b26d 8bf2
        mov esi, edx
        //0069b26f 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0069b272 89048b
        mov dword ptr [ebx + ecx*4], eax
        //0069b275 8b03
        mov eax, dword ptr [ebx]
        //0069b277 7e6f
        jle mesh_69b2e8
        //0069b279 8d0480
        lea eax, [eax + eax*4]
        //0069b27c 8945d4
        mov dword ptr [ebp - 02ch], eax
        mesh_69b27f:
        //0069b27f 8b0c93
        mov ecx, dword ptr [ebx + edx*4]
        //0069b282 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //0069b285 0fb7448710
        movzx eax, word ptr [edi + eax*4 + 010h]
        //0069b28a 894ddc
        mov dword ptr [ebp - 024h], ecx
        //0069b28d 8d0c89
        lea ecx, [ecx + ecx*4]
        //0069b290 0fb74c8f10
        movzx ecx, word ptr [edi + ecx*4 + 010h]
        //0069b295 8945e4
        mov dword ptr [ebp - 01ch], eax
        //0069b298 2bc8
        sub ecx, eax
        //0069b29a 85c9
        test ecx, ecx
        //0069b29c 0f8ebf000000
        jle mesh_69b361
        //0069b2a2 4e
        dec esi
        //0069b2a3 3bd6
        cmp edx, esi
        //0069b2a5 0f8dae000000
        jge mesh_69b359
        //0069b2ab 8b04b3
        mov eax, dword ptr [ebx + esi*4]
        //0069b2ae 8d0c80
        lea ecx, [eax + eax*4]
        //0069b2b1 0fb74c8f10
        movzx ecx, word ptr [edi + ecx*4 + 010h]
        //0069b2b6 2b4de4
        sub ecx, dword ptr [ebp - 01ch]
        //0069b2b9 85c9
        test ecx, ecx
        //0069b2bb 7c1c
        jl mesh_69b2d9
        mesh_69b2bd:
        //0069b2bd 4e
        dec esi
        //0069b2be 3bd6
        cmp edx, esi
        //0069b2c0 7d14
        jge mesh_69b2d6
        //0069b2c2 8b04b3
        mov eax, dword ptr [ebx + esi*4]
        //0069b2c5 8d0c80
        lea ecx, [eax + eax*4]
        //0069b2c8 0fb74c8f10
        movzx ecx, word ptr [edi + ecx*4 + 010h]
        //0069b2cd 2b4de4
        sub ecx, dword ptr [ebp - 01ch]
        //0069b2d0 85c9
        test ecx, ecx
        //0069b2d2 7de9
        jge mesh_69b2bd
        //0069b2d4 eb03
        jmp mesh_69b2d9
        mesh_69b2d6:
        //0069b2d6 8b04b3
        mov eax, dword ptr [ebx + esi*4]
        mesh_69b2d9:
        //0069b2d9 890493
        mov dword ptr [ebx + edx*4], eax
        //0069b2dc 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //0069b2df 8904b3
        mov dword ptr [ebx + esi*4], eax
        mesh_69b2e2:
        //0069b2e2 3bd6
        cmp edx, esi
        //0069b2e4 7c99
        jl mesh_69b27f
        //0069b2e6 8b03
        mov eax, dword ptr [ebx]
        mesh_69b2e8:
        //0069b2e8 8d4aff
        lea ecx, [edx - 1]
        //0069b2eb 8b7c93fc
        mov edi, dword ptr [ebx + edx*4 - 4]
        //0069b2ef 83f901
        cmp ecx, 1
        //0069b2f2 894dd4
        mov dword ptr [ebp - 02ch], ecx
        //0069b2f5 893b
        mov dword ptr [ebx], edi
        //0069b2f7 894493fc
        mov dword ptr [ebx + edx*4 - 4], eax
        //0069b2fb 7e41
        jle mesh_69b33e
        //0069b2fd 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //0069b300 2bd6
        sub edx, esi
        //0069b302 83fa01
        cmp edx, 1
        //0069b305 8955e0
        mov dword ptr [ebp - 020h], edx
        //0069b308 7f12
        jg mesh_69b31c
        //0069b30a 8bcb
        mov ecx, ebx
        //0069b30c 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //0069b30f e880000000
        call meshNative0069b394
        //0069b314 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069b317 e9f9feffff
        jmp mesh_69b215
        mesh_69b31c:
        //0069b31c 8bcb
        mov ecx, ebx
        //0069b31e 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //0069b321 e86e000000
        call meshNative0069b394
        //0069b326 03f6
        add esi, esi
        //0069b328 03f6
        add esi, esi
        //0069b32a 03de
        add ebx, esi
        //0069b32c 8bcb
        mov ecx, ebx
        //0069b32e 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //0069b331 e85e000000
        call meshNative0069b394
        //0069b336 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069b339 e9d7feffff
        jmp mesh_69b215
        mesh_69b33e:
        //0069b33e 8d3c36
        lea edi, [esi + esi]
        //0069b341 03ff
        add edi, edi
        //0069b343 03df
        add ebx, edi
        //0069b345 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //0069b348 2bd6
        sub edx, esi
        //0069b34a 8bcb
        mov ecx, ebx
        //0069b34c e843000000
        call meshNative0069b394
        //0069b351 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069b354 e9bcfeffff
        jmp mesh_69b215
        mesh_69b359:
        //0069b359 8b04b3
        mov eax, dword ptr [ebx + esi*4]
        //0069b35c e978ffffff
        jmp mesh_69b2d9
        mesh_69b361:
        //0069b361 42
        inc edx
        //0069b362 e97bffffff
        jmp mesh_69b2e2
        mesh_69b367:
        //0069b367 c745b400000000
        mov dword ptr [ebp - 04ch], 0
        //0069b36e 8b45c0
        mov eax, dword ptr [ebp - 040h]
        //0069b371 85c0
        test eax, eax
        //0069b373 7409
        je mesh_69b37e
        //0069b375 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        //0069b378 8b11
        mov edx, dword ptr [ecx]
        //0069b37a 50
        push eax
        //0069b37b ff5224
        call dword ptr [edx + 024h]
        mesh_69b37e:
        //0069b37e 33c0
        xor eax, eax
        //0069b380 8b75cc
        mov esi, dword ptr [ebp - 034h]
        //0069b383 8b5dd0
        mov ebx, dword ptr [ebp - 030h]
        //0069b386 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0069b389 64890d00000000
        mov dword ptr fs:[0], ecx
        //0069b390 8be5
        mov esp, ebp
        //0069b392 5d
        pop ebp
        //0069b393 c3
        ret
    }
}
__declspec(naked) void meshNative0069cea8() {
    __asm {
        //0069cea8 57
        push edi
        //0069cea9 56
        push esi
        //0069ceaa 55
        push ebp
        //0069ceab 53
        push ebx
        //0069ceac 83ec18
        sub esp, 018h
        //0069ceaf 8bf1
        mov esi, ecx
        //0069ceb1 8b7c2430
        mov edi, dword ptr [esp + 030h]
        //0069ceb5 8b442434
        mov eax, dword ptr [esp + 034h]
        //0069ceb9 85c0
        test eax, eax
        //0069cebb 0f8c74020000
        jl mesh_69d135
        //0069cec1 8d1c38
        lea ebx, [eax + edi]
        mesh_69cec4:
        //0069cec4 8bc7
        mov eax, edi
        //0069cec6 f7d8
        neg eax
        //0069cec8 8d2c00
        lea ebp, [eax + eax]
        //0069cecb 03e8
        add ebp, eax
        //0069cecd 8d141b
        lea edx, [ebx + ebx]
        //0069ced0 03d3
        add edx, ebx
        //0069ced2 03ea
        add ebp, edx
        //0069ced4 33c0
        xor eax, eax
        //0069ced6 8b54242c
        mov edx, dword ptr [esp + 02ch]
        //0069ceda 894204
        mov dword ptr [edx + 4], eax
        //0069cedd 3b2a
        cmp ebp, dword ptr [edx]
        //0069cedf 894214
        mov dword ptr [edx + 014h], eax
        //0069cee2 7f09
        jg mesh_69ceed
        //0069cee4 8b44242c
        mov eax, dword ptr [esp + 02ch]
        //0069cee8 896804
        mov dword ptr [eax + 4], ebp
        //0069ceeb eb53
        jmp mesh_69cf40
        mesh_69ceed:
        //0069ceed 896c2410
        mov dword ptr [esp + 010h], ebp
        //0069cef1 8b54242c
        mov edx, dword ptr [esp + 02ch]
        //0069cef5 8b4a0c
        mov ecx, dword ptr [edx + 0ch]
        //0069cef8 894c240c
        mov dword ptr [esp + 0ch], ecx
        //0069cefc 8d6c2d00
        lea ebp, [ebp + ebp]
        //0069cf00 03ed
        add ebp, ebp
        //0069cf02 8b01
        mov eax, dword ptr [ecx]
        //0069cf04 55
        push ebp
        //0069cf05 ff7208
        push dword ptr [edx + 8]
        //0069cf08 8b6c2418
        mov ebp, dword ptr [esp + 018h]
        //0069cf0c ff5020
        call dword ptr [eax + 020h]
        //0069cf0f 89442408
        mov dword ptr [esp + 8], eax
        //0069cf13 8b4c240c
        mov ecx, dword ptr [esp + 0ch]
        //0069cf17 8b01
        mov eax, dword ptr [ecx]
        //0069cf19 8b542408
        mov edx, dword ptr [esp + 8]
        //0069cf1d 52
        push edx
        //0069cf1e ff5008
        call dword ptr [eax + 8]
        //0069cf21 8b542408
        mov edx, dword ptr [esp + 8]
        //0069cf25 85d2
        test edx, edx
        //0069cf27 0f8412020000
        je mesh_69d13f
        //0069cf2d 8b54242c
        mov edx, dword ptr [esp + 02ch]
        //0069cf31 c1e802
        shr eax, 2
        //0069cf34 896a04
        mov dword ptr [edx + 4], ebp
        //0069cf37 8902
        mov dword ptr [edx], eax
        //0069cf39 8b442408
        mov eax, dword ptr [esp + 8]
        //0069cf3d 894208
        mov dword ptr [edx + 8], eax
        mesh_69cf40:
        //0069cf40 8b5604
        mov edx, dword ptr [esi + 4]
        //0069cf43 8d0412
        lea eax, [edx + edx]
        //0069cf46 8b6c242c
        mov ebp, dword ptr [esp + 02ch]
        //0069cf4a 89442408
        mov dword ptr [esp + 8], eax
        //0069cf4e 3b4510
        cmp eax, dword ptr [ebp + 010h]
        //0069cf51 7f0c
        jg mesh_69cf5f
        //0069cf53 8b54242c
        mov edx, dword ptr [esp + 02ch]
        //0069cf57 8b6a18
        mov ebp, dword ptr [edx + 018h]
        //0069cf5a 894214
        mov dword ptr [edx + 014h], eax
        //0069cf5d eb42
        jmp mesh_69cfa1
        mesh_69cf5f:
        //0069cf5f 8b6c242c
        mov ebp, dword ptr [esp + 02ch]
        //0069cf63 8b4d1c
        mov ecx, dword ptr [ebp + 01ch]
        //0069cf66 03d2
        add edx, edx
        //0069cf68 894c240c
        mov dword ptr [esp + 0ch], ecx
        //0069cf6c 03d2
        add edx, edx
        //0069cf6e 03d2
        add edx, edx
        //0069cf70 8b01
        mov eax, dword ptr [ecx]
        //0069cf72 52
        push edx
        //0069cf73 ff7518
        push dword ptr [ebp + 018h]
        //0069cf76 ff5020
        call dword ptr [eax + 020h]
        //0069cf79 8be8
        mov ebp, eax
        //0069cf7b 8b4c240c
        mov ecx, dword ptr [esp + 0ch]
        //0069cf7f 8b11
        mov edx, dword ptr [ecx]
        //0069cf81 55
        push ebp
        //0069cf82 ff5208
        call dword ptr [edx + 8]
        //0069cf85 85ed
        test ebp, ebp
        //0069cf87 0f84b2010000
        je mesh_69d13f
        //0069cf8d 8b542408
        mov edx, dword ptr [esp + 8]
        //0069cf91 8b4c242c
        mov ecx, dword ptr [esp + 02ch]
        //0069cf95 c1e802
        shr eax, 2
        //0069cf98 895114
        mov dword ptr [ecx + 014h], edx
        //0069cf9b 894110
        mov dword ptr [ecx + 010h], eax
        //0069cf9e 896918
        mov dword ptr [ecx + 018h], ebp
        mesh_69cfa1:
        //0069cfa1 8b5604
        mov edx, dword ptr [esi + 4]
        //0069cfa4 03d2
        add edx, edx
        //0069cfa6 03d2
        add edx, edx
        //0069cfa8 03d2
        add edx, edx
        //0069cfaa 52
        push edx
        //0069cfab 6a00
        push 0
        //0069cfad 55
        push ebp
        //0069cfae e86d101200
        call meshFillBytes
        //0069cfb3 83c40c
        add esp, 0ch
        //0069cfb6 8bcf
        mov ecx, edi
        //0069cfb8 3bfb
        cmp edi, ebx
        //0069cfba 7d41
        jge mesh_69cffd
        //0069cfbc 8d1489
        lea edx, [ecx + ecx*4]
        //0069cfbf 03d2
        add edx, edx
        //0069cfc1 03d2
        add edx, edx
        //0069cfc3 893c24
        mov dword ptr [esp], edi
        //0069cfc6 8b44242c
        mov eax, dword ptr [esp + 02ch]
        mesh_69cfca:
        //0069cfca 8b6e18
        mov ebp, dword ptr [esi + 018h]
        //0069cfcd 8b2c2a
        mov ebp, dword ptr [edx + ebp]
        //0069cfd0 8b7818
        mov edi, dword ptr [eax + 018h]
        //0069cfd3 ff04af
        inc dword ptr [edi + ebp*4]
        //0069cfd6 8b6e18
        mov ebp, dword ptr [esi + 018h]
        //0069cfd9 8b7c2a04
        mov edi, dword ptr [edx + ebp + 4]
        //0069cfdd 8b6818
        mov ebp, dword ptr [eax + 018h]
        //0069cfe0 41
        inc ecx
        //0069cfe1 ff44bd00
        inc dword ptr [ebp + edi*4]
        //0069cfe5 8b6e18
        mov ebp, dword ptr [esi + 018h]
        //0069cfe8 8b7c2a08
        mov edi, dword ptr [edx + ebp + 8]
        //0069cfec 8b6818
        mov ebp, dword ptr [eax + 018h]
        //0069cfef 83c214
        add edx, 014h
        //0069cff2 ff44bd00
        inc dword ptr [ebp + edi*4]
        //0069cff6 3bcb
        cmp ecx, ebx
        //0069cff8 7cd0
        jl mesh_69cfca
        //0069cffa 8b3c24
        mov edi, dword ptr [esp]
        mesh_69cffd:
        //0069cffd 33c9
        xor ecx, ecx
        //0069cfff 33d2
        xor edx, edx
        //0069d001 8b6e04
        mov ebp, dword ptr [esi + 4]
        //0069d004 85ed
        test ebp, ebp
        //0069d006 7e1f
        jle mesh_69d027
        //0069d008 893c24
        mov dword ptr [esp], edi
        //0069d00b 8b44242c
        mov eax, dword ptr [esp + 02ch]
        mesh_69d00f:
        //0069d00f 8b6818
        mov ebp, dword ptr [eax + 018h]
        //0069d012 8b7c9500
        mov edi, dword ptr [ebp + edx*4]
        //0069d016 894c9500
        mov dword ptr [ebp + edx*4], ecx
        //0069d01a 03cf
        add ecx, edi
        //0069d01c 8b6e04
        mov ebp, dword ptr [esi + 4]
        //0069d01f 42
        inc edx
        //0069d020 3bd5
        cmp edx, ebp
        //0069d022 7ceb
        jl mesh_69d00f
        //0069d024 8b3c24
        mov edi, dword ptr [esp]
        mesh_69d027:
        //0069d027 3bfb
        cmp edi, ebx
        //0069d029 0f8daf000000
        jge mesh_69d0de
        //0069d02f 8d04bf
        lea eax, [edi + edi*4]
        //0069d032 03c0
        add eax, eax
        //0069d034 03c0
        add eax, eax
        //0069d036 89442408
        mov dword ptr [esp + 8], eax
        //0069d03a 8b44242c
        mov eax, dword ptr [esp + 02ch]
        //0069d03e 896c240c
        mov dword ptr [esp + 0ch], ebp
        //0069d042 895c2404
        mov dword ptr [esp + 4], ebx
        //0069d046 eb07
        jmp mesh_69d04f
        mesh_69d048:
        //0069d048 8b5604
        mov edx, dword ptr [esi + 4]
        //0069d04b 8954240c
        mov dword ptr [esp + 0ch], edx
        mesh_69d04f:
        //0069d04f 8b6e18
        mov ebp, dword ptr [esi + 018h]
        //0069d052 8b5c2408
        mov ebx, dword ptr [esp + 8]
        //0069d056 8b0c2b
        mov ecx, dword ptr [ebx + ebp]
        //0069d059 8b542b04
        mov edx, dword ptr [ebx + ebp + 4]
        //0069d05d 89542410
        mov dword ptr [esp + 010h], edx
        //0069d061 8b542b08
        mov edx, dword ptr [ebx + ebp + 8]
        //0069d065 8b5818
        mov ebx, dword ptr [eax + 018h]
        //0069d068 8b6c240c
        mov ebp, dword ptr [esp + 0ch]
        //0069d06c 89542414
        mov dword ptr [esp + 014h], edx
        //0069d070 03e9
        add ebp, ecx
        //0069d072 8b148b
        mov edx, dword ptr [ebx + ecx*4]
        //0069d075 0314ab
        add edx, dword ptr [ebx + ebp*4]
        //0069d078 8b5808
        mov ebx, dword ptr [eax + 8]
        //0069d07b 8b6c2410
        mov ebp, dword ptr [esp + 010h]
        //0069d07f 893c93
        mov dword ptr [ebx + edx*4], edi
        //0069d082 8b5018
        mov edx, dword ptr [eax + 018h]
        //0069d085 034e04
        add ecx, dword ptr [esi + 4]
        //0069d088 ff048a
        inc dword ptr [edx + ecx*4]
        //0069d08b 8b5018
        mov edx, dword ptr [eax + 018h]
        //0069d08e 8b4e04
        mov ecx, dword ptr [esi + 4]
        //0069d091 03cd
        add ecx, ebp
        //0069d093 8b1caa
        mov ebx, dword ptr [edx + ebp*4]
        //0069d096 031c8a
        add ebx, dword ptr [edx + ecx*4]
        //0069d099 8b5008
        mov edx, dword ptr [eax + 8]
        //0069d09c 8b4c2414
        mov ecx, dword ptr [esp + 014h]
        //0069d0a0 893c9a
        mov dword ptr [edx + ebx*4], edi
        //0069d0a3 8b5018
        mov edx, dword ptr [eax + 018h]
        //0069d0a6 036e04
        add ebp, dword ptr [esi + 4]
        //0069d0a9 ff04aa
        inc dword ptr [edx + ebp*4]
        //0069d0ac 8b5818
        mov ebx, dword ptr [eax + 018h]
        //0069d0af 8b6e04
        mov ebp, dword ptr [esi + 4]
        //0069d0b2 03e9
        add ebp, ecx
        //0069d0b4 8b148b
        mov edx, dword ptr [ebx + ecx*4]
        //0069d0b7 0314ab
        add edx, dword ptr [ebx + ebp*4]
        //0069d0ba 8b5808
        mov ebx, dword ptr [eax + 8]
        //0069d0bd 893c93
        mov dword ptr [ebx + edx*4], edi
        //0069d0c0 034e04
        add ecx, dword ptr [esi + 4]
        //0069d0c3 8b5018
        mov edx, dword ptr [eax + 018h]
        //0069d0c6 47
        inc edi
        //0069d0c7 ff048a
        inc dword ptr [edx + ecx*4]
        //0069d0ca 8b542404
        mov edx, dword ptr [esp + 4]
        //0069d0ce 8344240814
        add dword ptr [esp + 8], 014h
        //0069d0d3 3bfa
        cmp edi, edx
        //0069d0d5 0f8c6dffffff
        jl mesh_69d048
        //0069d0db 8b6e04
        mov ebp, dword ptr [esi + 4]
        mesh_69d0de:
        //0069d0de 8b44242c
        mov eax, dword ptr [esp + 02ch]
        //0069d0e2 3b6810
        cmp ebp, dword ptr [eax + 010h]
        //0069d0e5 7f09
        jg mesh_69d0f0
        //0069d0e7 8b44242c
        mov eax, dword ptr [esp + 02ch]
        //0069d0eb 896814
        mov dword ptr [eax + 014h], ebp
        //0069d0ee eb36
        jmp mesh_69d126
        mesh_69d0f0:
        //0069d0f0 8b54242c
        mov edx, dword ptr [esp + 02ch]
        //0069d0f4 8b721c
        mov esi, dword ptr [edx + 01ch]
        //0069d0f7 8d442d00
        lea eax, [ebp + ebp]
        //0069d0fb 03c0
        add eax, eax
        //0069d0fd 8b1e
        mov ebx, dword ptr [esi]
        //0069d0ff 8bce
        mov ecx, esi
        //0069d101 50
        push eax
        //0069d102 ff7218
        push dword ptr [edx + 018h]
        //0069d105 ff5320
        call dword ptr [ebx + 020h]
        //0069d108 8bd8
        mov ebx, eax
        //0069d10a 8b16
        mov edx, dword ptr [esi]
        //0069d10c 8bce
        mov ecx, esi
        //0069d10e 53
        push ebx
        //0069d10f ff5208
        call dword ptr [edx + 8]
        //0069d112 85db
        test ebx, ebx
        //0069d114 7410
        je mesh_69d126
        //0069d116 8b54242c
        mov edx, dword ptr [esp + 02ch]
        //0069d11a c1e802
        shr eax, 2
        //0069d11d 896a14
        mov dword ptr [edx + 014h], ebp
        //0069d120 894210
        mov dword ptr [edx + 010h], eax
        //0069d123 895a18
        mov dword ptr [edx + 018h], ebx
        mesh_69d126:
        //0069d126 b801000000
        mov eax, 1
        //0069d12b 83c418
        add esp, 018h
        //0069d12e 5b
        pop ebx
        //0069d12f 5d
        pop ebp
        //0069d130 5e
        pop esi
        //0069d131 5f
        pop edi
        //0069d132 c20c00
        ret 0ch
        mesh_69d135:
        //0069d135 8b5e14
        mov ebx, dword ptr [esi + 014h]
        //0069d138 2bdf
        sub ebx, edi
        //0069d13a e985fdffff
        jmp mesh_69cec4
        mesh_69d13f:
        //0069d13f 33c0
        xor eax, eax
        //0069d141 83c418
        add esp, 018h
        //0069d144 5b
        pop ebx
        //0069d145 5d
        pop ebp
        //0069d146 5e
        pop esi
        //0069d147 5f
        pop edi
        //0069d148 c20c00
        ret 0ch
    }
}
__declspec(naked) void meshNative0069d794() {
    __asm {
        //0069d794 57
        push edi
        //0069d795 56
        push esi
        //0069d796 55
        push ebp
        //0069d797 53
        push ebx
        //0069d798 81ec84000000
        sub esp, 084h
        //0069d79e 8bd9
        mov ebx, ecx
        //0069d7a0 8b83c4000000
        mov eax, dword ptr [ebx + 0c4h]
        //0069d7a6 3b4314
        cmp eax, dword ptr [ebx + 014h]
        //0069d7a9 740f
        je mesh_69d7ba
        //0069d7ab 33c0
        xor eax, eax
        //0069d7ad 81c484000000
        add esp, 084h
        //0069d7b3 5b
        pop ebx
        //0069d7b4 5d
        pop ebp
        //0069d7b5 5e
        pop esi
        //0069d7b6 5f
        pop edi
        //0069d7b7 c20c00
        ret 0ch
        mesh_69d7ba:
        //0069d7ba 33ff
        xor edi, edi
        //0069d7bc 8b83e4010000
        mov eax, dword ptr [ebx + 01e4h]
        //0069d7c2 85c0
        test eax, eax
        //0069d7c4 7e3e
        jle mesh_69d804
        //0069d7c6 8bb3e8010000
        mov esi, dword ptr [ebx + 01e8h]
        //0069d7cc 8d143f
        lea edx, [edi + edi]
        //0069d7cf 03d2
        add edx, edx
        //0069d7d1 8d2cd2
        lea ebp, [edx + edx*8]
        //0069d7d4 8b94249c000000
        mov edx, dword ptr [esp + 09ch]
        //0069d7db 8b8c2498000000
        mov ecx, dword ptr [esp + 098h]
        //0069d7e2 895c2420
        mov dword ptr [esp + 020h], ebx
        mesh_69d7e6:
        //0069d7e6 0fb65c3522
        movzx ebx, byte ptr [ebp + esi + 022h]
        //0069d7eb 3bd9
        cmp ebx, ecx
        //0069d7ed 7509
        jne mesh_69d7f8
        //0069d7ef 0fb65c3523
        movzx ebx, byte ptr [ebp + esi + 023h]
        //0069d7f4 3bda
        cmp ebx, edx
        //0069d7f6 7424
        je mesh_69d81c
        mesh_69d7f8:
        //0069d7f8 83c524
        add ebp, 024h
        //0069d7fb 47
        inc edi
        //0069d7fc 3bf8
        cmp edi, eax
        //0069d7fe 7ce6
        jl mesh_69d7e6
        //0069d800 8b5c2420
        mov ebx, dword ptr [esp + 020h]
        mesh_69d804:
        //0069d804 bfffffffff
        mov edi, 0ffffffffh
        mesh_69d809:
        //0069d809 85ff
        test edi, edi
        //0069d80b 7c15
        jl mesh_69d822
        //0069d80d 33c0
        xor eax, eax
        //0069d80f 81c484000000
        add esp, 084h
        //0069d815 5b
        pop ebx
        //0069d816 5d
        pop ebp
        //0069d817 5e
        pop esi
        //0069d818 5f
        pop edi
        //0069d819 c20c00
        ret 0ch
        mesh_69d81c:
        //0069d81c 8b5c2420
        mov ebx, dword ptr [esp + 020h]
        //0069d820 ebe7
        jmp mesh_69d809
        mesh_69d822:
        //0069d822 33ff
        xor edi, edi
        //0069d824 85c0
        test eax, eax
        //0069d826 7e3e
        jle mesh_69d866
        //0069d828 8bb3e8010000
        mov esi, dword ptr [ebx + 01e8h]
        //0069d82e 8d143f
        lea edx, [edi + edi]
        //0069d831 03d2
        add edx, edx
        //0069d833 8d2cd2
        lea ebp, [edx + edx*8]
        //0069d836 8b942498000000
        mov edx, dword ptr [esp + 098h]
        //0069d83d 895c2420
        mov dword ptr [esp + 020h], ebx
        mesh_69d841:
        //0069d841 0fb64c3522
        movzx ecx, byte ptr [ebp + esi + 022h]
        //0069d846 3bca
        cmp ecx, edx
        //0069d848 7510
        jne mesh_69d85a
        //0069d84a 0fb64c3523
        movzx ecx, byte ptr [ebp + esi + 023h]
        //0069d84f 8b9c24a0000000
        mov ebx, dword ptr [esp + 0a0h]
        //0069d856 3bcb
        cmp ecx, ebx
        //0069d858 7424
        je mesh_69d87e
        mesh_69d85a:
        //0069d85a 83c524
        add ebp, 024h
        //0069d85d 47
        inc edi
        //0069d85e 3bf8
        cmp edi, eax
        //0069d860 7cdf
        jl mesh_69d841
        //0069d862 8b5c2420
        mov ebx, dword ptr [esp + 020h]
        mesh_69d866:
        //0069d866 bfffffffff
        mov edi, 0ffffffffh
        mesh_69d86b:
        //0069d86b 85ff
        test edi, edi
        //0069d86d 7c15
        jl mesh_69d884
        mesh_69d86f:
        //0069d86f 33c0
        xor eax, eax
        //0069d871 81c484000000
        add esp, 084h
        //0069d877 5b
        pop ebx
        //0069d878 5d
        pop ebp
        //0069d879 5e
        pop esi
        //0069d87a 5f
        pop edi
        //0069d87b c20c00
        ret 0ch
        mesh_69d87e:
        //0069d87e 8b5c2420
        mov ebx, dword ptr [esp + 020h]
        //0069d882 ebe7
        jmp mesh_69d86b
        mesh_69d884:
        //0069d884 8b84249c000000
        mov eax, dword ptr [esp + 09ch]
        //0069d88b 8bcb
        mov ecx, ebx
        //0069d88d 50
        push eax
        //0069d88e 8b94249c000000
        mov edx, dword ptr [esp + 09ch]
        //0069d895 52
        push edx
        //0069d896 6a03
        push 3
        //0069d898 e8eb090000
        call meshNative0069e288
        //0069d89d 8bf0
        mov esi, eax
        //0069d89f 85f6
        test esi, esi
        //0069d8a1 7ccc
        jl mesh_69d86f
        //0069d8a3 8b9424a0000000
        mov edx, dword ptr [esp + 0a0h]
        //0069d8aa 8bcb
        mov ecx, ebx
        //0069d8ac 52
        push edx
        //0069d8ad 8bac249c000000
        mov ebp, dword ptr [esp + 09ch]
        //0069d8b4 55
        push ebp
        //0069d8b5 6a03
        push 3
        //0069d8b7 e8cc090000
        call meshNative0069e288
        //0069d8bc 85c0
        test eax, eax
        //0069d8be 7caf
        jl mesh_69d86f
        //0069d8c0 8babe8010000
        mov ebp, dword ptr [ebx + 01e8h]
        //0069d8c6 03f6
        add esi, esi
        //0069d8c8 03f6
        add esi, esi
        //0069d8ca 8d3cf6
        lea edi, [esi + esi*8]
        //0069d8cd 8d743d00
        lea esi, [ebp + edi]
        //0069d8d1 03c0
        add eax, eax
        //0069d8d3 8974241c
        mov dword ptr [esp + 01ch], esi
        //0069d8d7 03c0
        add eax, eax
        //0069d8d9 8d34c0
        lea esi, [eax + eax*8]
        //0069d8dc 8d443500
        lea eax, [ebp + esi]
        //0069d8e0 8b93a4010000
        mov edx, dword ptr [ebx + 01a4h]
        //0069d8e6 3b5314
        cmp edx, dword ptr [ebx + 014h]
        //0069d8e9 89442418
        mov dword ptr [esp + 018h], eax
        //0069d8ed 7407
        je mesh_69d8f6
        //0069d8ef 8bcb
        mov ecx, ebx
        //0069d8f1 e8020f0000
        call BuildGameMeshNormalGroups
        mesh_69d8f6:
        //0069d8f6 8b93c4010000
        mov edx, dword ptr [ebx + 01c4h]
        //0069d8fc 85d2
        test edx, edx
        //0069d8fe 740f
        je mesh_69d90f
        //0069d900 8b83b4010000
        mov eax, dword ptr [ebx + 01b4h]
        //0069d906 3b4314
        cmp eax, dword ptr [ebx + 014h]
        //0069d909 0f8498010000
        je mesh_69daa7
        mesh_69d90f:
        //0069d90f 8bcb
        mov ecx, ebx
        //0069d911 e872d6ffff
        call meshNative0069af88
        //0069d916 85c0
        test eax, eax
        //0069d918 750b
        jne mesh_69d925
        //0069d91a 8b93c4010000
        mov edx, dword ptr [ebx + 01c4h]
        //0069d920 e982010000
        jmp mesh_69daa7
        mesh_69d925:
        //0069d925 8b8394010000
        mov eax, dword ptr [ebx + 0194h]
        //0069d92b 3b83c4010000
        cmp eax, dword ptr [ebx + 01c4h]
        //0069d931 89442410
        mov dword ptr [esp + 010h], eax
        //0069d935 0f8488000000
        je mesh_69d9c3
        //0069d93b 3b83c0010000
        cmp eax, dword ptr [ebx + 01c0h]
        //0069d941 7f12
        jg mesh_69d955
        //0069d943 8b9394010000
        mov edx, dword ptr [ebx + 0194h]
        //0069d949 8983c4010000
        mov dword ptr [ebx + 01c4h], eax
        //0069d94f 89542410
        mov dword ptr [esp + 010h], edx
        //0069d953 eb6e
        jmp mesh_69d9c3
        mesh_69d955:
        //0069d955 8b8bcc010000
        mov ecx, dword ptr [ebx + 01cch]
        //0069d95b 8d0400
        lea eax, [eax + eax]
        //0069d95e 894c240c
        mov dword ptr [esp + 0ch], ecx
        //0069d962 03c0
        add eax, eax
        //0069d964 8d1400
        lea edx, [eax + eax]
        //0069d967 03d0
        add edx, eax
        //0069d969 8b01
        mov eax, dword ptr [ecx]
        //0069d96b 52
        push edx
        //0069d96c ffb3c8010000
        push dword ptr [ebx + 01c8h]
        //0069d972 ff5020
        call dword ptr [eax + 020h]
        //0069d975 89442414
        mov dword ptr [esp + 014h], eax
        //0069d979 8b4c240c
        mov ecx, dword ptr [esp + 0ch]
        //0069d97d 8b01
        mov eax, dword ptr [ecx]
        //0069d97f 8b542414
        mov edx, dword ptr [esp + 014h]
        //0069d983 52
        push edx
        //0069d984 ff5008
        call dword ptr [eax + 8]
        //0069d987 8bd0
        mov edx, eax
        //0069d989 8b442414
        mov eax, dword ptr [esp + 014h]
        //0069d98d 85c0
        test eax, eax
        //0069d98f 0f84bf060000
        je mesh_69e054
        //0069d995 8b442410
        mov eax, dword ptr [esp + 010h]
        //0069d999 8983c4010000
        mov dword ptr [ebx + 01c4h], eax
        //0069d99f b8abaaaaaa
        mov eax, 0aaaaaaabh
        //0069d9a4 f7e2
        mul edx
        //0069d9a6 c1ea03
        shr edx, 3
        //0069d9a9 8b442414
        mov eax, dword ptr [esp + 014h]
        //0069d9ad 8993c0010000
        mov dword ptr [ebx + 01c0h], edx
        //0069d9b3 8983c8010000
        mov dword ptr [ebx + 01c8h], eax
        //0069d9b9 8b8394010000
        mov eax, dword ptr [ebx + 0194h]
        //0069d9bf 89442410
        mov dword ptr [esp + 010h], eax
        mesh_69d9c3:
        //0069d9c3 33c9
        xor ecx, ecx
        //0069d9c5 8b442410
        mov eax, dword ptr [esp + 010h]
        //0069d9c9 85c0
        test eax, eax
        //0069d9cb 0f8e78060000
        jle mesh_69e049
        //0069d9d1 d905ec439000
        fld dword ptr [offset meshData009043ec]
        //0069d9d7 8d0409
        lea eax, [ecx + ecx]
        //0069d9da 03c0
        add eax, eax
        //0069d9dc 8d1400
        lea edx, [eax + eax]
        //0069d9df 03d0
        add edx, eax
        //0069d9e1 893424
        mov dword ptr [esp], esi
        //0069d9e4 897c2404
        mov dword ptr [esp + 4], edi
        //0069d9e8 896c2408
        mov dword ptr [esp + 8], ebp
        mesh_69d9ec:
        //0069d9ec d905ec439000
        fld dword ptr [offset meshData009043ec]
        //0069d9f2 8b8398010000
        mov eax, dword ptr [ebx + 0198h]
        //0069d9f8 8b3c88
        mov edi, dword ptr [eax + ecx*4]
        //0069d9fb d905ec439000
        fld dword ptr [offset meshData009043ec]
        //0069da01 8b8388010000
        mov eax, dword ptr [ebx + 0188h]
        //0069da07 8b34b8
        mov esi, dword ptr [eax + edi*4]
        //0069da0a d905ec439000
        fld dword ptr [offset meshData009043ec]
        //0069da10 85f6
        test esi, esi
        //0069da12 743a
        je mesh_69da4e
        //0069da14 8babb8010000
        mov ebp, dword ptr [ebx + 01b8h]
        //0069da1a 8d44b804
        lea eax, [eax + edi*4 + 4]
        //0069da1e 895c2420
        mov dword ptr [esp + 020h], ebx
        mesh_69da22:
        //0069da22 8b18
        mov ebx, dword ptr [eax]
        //0069da24 03db
        add ebx, ebx
        //0069da26 03db
        add ebx, ebx
        //0069da28 8d3c1b
        lea edi, [ebx + ebx]
        //0069da2b 03fb
        add edi, ebx
        //0069da2d 83c004
        add eax, 4
        //0069da30 d9ca
        fxch st(2)
        //0069da32 d8042f
        fadd dword ptr [edi + ebp]
        //0069da35 4e
        dec esi
        //0069da36 d9c9
        fxch st(1)
        //0069da38 d8442f04
        fadd dword ptr [edi + ebp + 4]
        //0069da3c d9ca
        fxch st(2)
        //0069da3e d8442f08
        fadd dword ptr [edi + ebp + 8]
        //0069da42 d9ca
        fxch st(2)
        //0069da44 d9c9
        fxch st(1)
        //0069da46 d9ca
        fxch st(2)
        //0069da48 75d8
        jne mesh_69da22
        //0069da4a 8b5c2420
        mov ebx, dword ptr [esp + 020h]
        mesh_69da4e:
        //0069da4e d9c2
        fld st(2)
        //0069da50 d8c8
        fmul st(0), st(0)
        //0069da52 d9c2
        fld st(2)
        //0069da54 d8c8
        fmul st(0), st(0)
        //0069da56 dec1
        faddp st(1), st(0)
        //0069da58 d9c1
        fld st(1)
        //0069da5a d8c8
        fmul st(0), st(0)
        //0069da5c dec1
        faddp st(1), st(0)
        //0069da5e d9fa
        fsqrt
        //0069da60 d8d4
        fcom st(4)
        //0069da62 dfe0
        fnstsw ax
        //0069da64 9e
        sahf
        //0069da65 0f84bf050000
        je mesh_69e02a
        //0069da6b dcfb
        fdiv st(3), st(0)
        //0069da6d dcfa
        fdiv st(2), st(0)
        //0069da6f def9
        fdivp st(1), st(0)
        mesh_69da71:
        //0069da71 8b83c8010000
        mov eax, dword ptr [ebx + 01c8h]
        //0069da77 41
        inc ecx
        //0069da78 d9ca
        fxch st(2)
        //0069da7a d91c02
        fstp dword ptr [edx + eax]
        //0069da7d d95c0204
        fstp dword ptr [edx + eax + 4]
        //0069da81 d95c0208
        fstp dword ptr [edx + eax + 8]
        //0069da85 83c20c
        add edx, 0ch
        //0069da88 3b8b94010000
        cmp ecx, dword ptr [ebx + 0194h]
        //0069da8e 0f8c58ffffff
        jl mesh_69d9ec
        //0069da94 ddd8
        fstp st(0)
        //0069da96 8b3424
        mov esi, dword ptr [esp]
        //0069da99 8b7c2404
        mov edi, dword ptr [esp + 4]
        //0069da9d 8b6c2408
        mov ebp, dword ptr [esp + 8]
        //0069daa1 8b93c4010000
        mov edx, dword ptr [ebx + 01c4h]
        mesh_69daa7:
        //0069daa7 0fb6442f20
        movzx eax, byte ptr [edi + ebp + 020h]
        //0069daac 50
        push eax
        //0069daad 52
        push edx
        //0069daae 8b4c2424
        mov ecx, dword ptr [esp + 024h]
        //0069dab2 e85d0c0000
        call meshNative0069e714
        //0069dab7 8b4314
        mov eax, dword ptr [ebx + 014h]
        //0069daba 3b042f
        cmp eax, dword ptr [edi + ebp]
        //0069dabd 8944241c
        mov dword ptr [esp + 01ch], eax
        //0069dac1 7f06
        jg mesh_69dac9
        //0069dac3 89442f04
        mov dword ptr [edi + ebp + 4], eax
        //0069dac7 eb55
        jmp mesh_69db1e
        mesh_69dac9:
        //0069dac9 8b4c2f0c
        mov ecx, dword ptr [edi + ebp + 0ch]
        //0069dacd 8d0400
        lea eax, [eax + eax]
        //0069dad0 894c2410
        mov dword ptr [esp + 010h], ecx
        //0069dad4 03c0
        add eax, eax
        //0069dad6 8d1400
        lea edx, [eax + eax]
        //0069dad9 03d0
        add edx, eax
        //0069dadb 8b01
        mov eax, dword ptr [ecx]
        //0069dadd 52
        push edx
        //0069dade ff742f08
        push dword ptr [edi + ebp + 8]
        //0069dae2 ff5020
        call dword ptr [eax + 020h]
        //0069dae5 89442414
        mov dword ptr [esp + 014h], eax
        //0069dae9 8b4c2410
        mov ecx, dword ptr [esp + 010h]
        //0069daed 8b01
        mov eax, dword ptr [ecx]
        //0069daef 8b542414
        mov edx, dword ptr [esp + 014h]
        //0069daf3 52
        push edx
        //0069daf4 ff5008
        call dword ptr [eax + 8]
        //0069daf7 8bd0
        mov edx, eax
        //0069daf9 8b442414
        mov eax, dword ptr [esp + 014h]
        //0069dafd 85c0
        test eax, eax
        //0069daff 741d
        je mesh_69db1e
        //0069db01 8b44241c
        mov eax, dword ptr [esp + 01ch]
        //0069db05 89442f04
        mov dword ptr [edi + ebp + 4], eax
        //0069db09 b8abaaaaaa
        mov eax, 0aaaaaaabh
        //0069db0e f7e2
        mul edx
        //0069db10 c1ea03
        shr edx, 3
        //0069db13 8b442414
        mov eax, dword ptr [esp + 014h]
        //0069db17 89142f
        mov dword ptr [edi + ebp], edx
        //0069db1a 89442f08
        mov dword ptr [edi + ebp + 8], eax
        mesh_69db1e:
        //0069db1e 0fb6442e20
        movzx eax, byte ptr [esi + ebp + 020h]
        //0069db23 50
        push eax
        //0069db24 ffb3c4010000
        push dword ptr [ebx + 01c4h]
        //0069db2a 8b4c2420
        mov ecx, dword ptr [esp + 020h]
        //0069db2e e8e10b0000
        call meshNative0069e714
        //0069db33 8b4314
        mov eax, dword ptr [ebx + 014h]
        //0069db36 3b042e
        cmp eax, dword ptr [esi + ebp]
        //0069db39 8944241c
        mov dword ptr [esp + 01ch], eax
        //0069db3d 7f06
        jg mesh_69db45
        //0069db3f 89442e04
        mov dword ptr [esi + ebp + 4], eax
        //0069db43 eb55
        jmp mesh_69db9a
        mesh_69db45:
        //0069db45 8b4c2e0c
        mov ecx, dword ptr [esi + ebp + 0ch]
        //0069db49 8d0400
        lea eax, [eax + eax]
        //0069db4c 894c2418
        mov dword ptr [esp + 018h], ecx
        //0069db50 03c0
        add eax, eax
        //0069db52 8d1400
        lea edx, [eax + eax]
        //0069db55 03d0
        add edx, eax
        //0069db57 8b01
        mov eax, dword ptr [ecx]
        //0069db59 52
        push edx
        //0069db5a ff742e08
        push dword ptr [esi + ebp + 8]
        //0069db5e ff5020
        call dword ptr [eax + 020h]
        //0069db61 89442414
        mov dword ptr [esp + 014h], eax
        //0069db65 8b4c2418
        mov ecx, dword ptr [esp + 018h]
        //0069db69 8b01
        mov eax, dword ptr [ecx]
        //0069db6b 8b542414
        mov edx, dword ptr [esp + 014h]
        //0069db6f 52
        push edx
        //0069db70 ff5008
        call dword ptr [eax + 8]
        //0069db73 8bd0
        mov edx, eax
        //0069db75 8b442414
        mov eax, dword ptr [esp + 014h]
        //0069db79 85c0
        test eax, eax
        //0069db7b 741d
        je mesh_69db9a
        //0069db7d 8b44241c
        mov eax, dword ptr [esp + 01ch]
        //0069db81 89442e04
        mov dword ptr [esi + ebp + 4], eax
        //0069db85 b8abaaaaaa
        mov eax, 0aaaaaaabh
        //0069db8a f7e2
        mul edx
        //0069db8c c1ea03
        shr edx, 3
        //0069db8f 8b442414
        mov eax, dword ptr [esp + 014h]
        //0069db93 89142e
        mov dword ptr [esi + ebp], edx
        //0069db96 89442e08
        mov dword ptr [esi + ebp + 8], eax
        mesh_69db9a:
        //0069db9a 8b442f18
        mov eax, dword ptr [edi + ebp + 018h]
        //0069db9e 8b542e18
        mov edx, dword ptr [esi + ebp + 018h]
        //0069dba2 33c9
        xor ecx, ecx
        //0069dba4 89442410
        mov dword ptr [esp + 010h], eax
        //0069dba8 8b83c4010000
        mov eax, dword ptr [ebx + 01c4h]
        //0069dbae 85c0
        test eax, eax
        //0069dbb0 8954240c
        mov dword ptr [esp + 0ch], edx
        //0069dbb4 7e4e
        jle mesh_69dc04
        //0069dbb6 8d0409
        lea eax, [ecx + ecx]
        //0069dbb9 03c0
        add eax, eax
        //0069dbbb 8d1400
        lea edx, [eax + eax]
        //0069dbbe 03d0
        add edx, eax
        //0069dbc0 893424
        mov dword ptr [esp], esi
        //0069dbc3 897c2404
        mov dword ptr [esp + 4], edi
        //0069dbc7 8b74240c
        mov esi, dword ptr [esp + 0ch]
        //0069dbcb 8b7c2410
        mov edi, dword ptr [esp + 010h]
        //0069dbcf 896c2408
        mov dword ptr [esp + 8], ebp
        //0069dbd3 33ed
        xor ebp, ebp
        mesh_69dbd5:
        //0069dbd5 892c3a
        mov dword ptr [edx + edi], ebp
        //0069dbd8 41
        inc ecx
        //0069dbd9 896c3a04
        mov dword ptr [edx + edi + 4], ebp
        //0069dbdd 896c3a08
        mov dword ptr [edx + edi + 8], ebp
        //0069dbe1 892c32
        mov dword ptr [edx + esi], ebp
        //0069dbe4 896c3204
        mov dword ptr [edx + esi + 4], ebp
        //0069dbe8 896c3208
        mov dword ptr [edx + esi + 8], ebp
        //0069dbec 8b83c4010000
        mov eax, dword ptr [ebx + 01c4h]
        //0069dbf2 83c20c
        add edx, 0ch
        //0069dbf5 3bc8
        cmp ecx, eax
        //0069dbf7 7cdc
        jl mesh_69dbd5
        //0069dbf9 8b3424
        mov esi, dword ptr [esp]
        //0069dbfc 8b7c2404
        mov edi, dword ptr [esp + 4]
        //0069dc00 8b6c2408
        mov ebp, dword ptr [esp + 8]
        mesh_69dc04:
        //0069dc04 33d2
        xor edx, edx
        //0069dc06 837b1400
        cmp dword ptr [ebx + 014h], 0
        //0069dc0a 0f8e27030000
        jle mesh_69df37
        //0069dc10 8d0492
        lea eax, [edx + edx*4]
        //0069dc13 03c0
        add eax, eax
        //0069dc15 03c0
        add eax, eax
        //0069dc17 8944241c
        mov dword ptr [esp + 01ch], eax
        //0069dc1b 8d0412
        lea eax, [edx + edx]
        //0069dc1e 03c0
        add eax, eax
        //0069dc20 8d0c00
        lea ecx, [eax + eax]
        //0069dc23 03c8
        add ecx, eax
        //0069dc25 894c2418
        mov dword ptr [esp + 018h], ecx
        //0069dc29 89542414
        mov dword ptr [esp + 014h], edx
        //0069dc2d 893424
        mov dword ptr [esp], esi
        //0069dc30 8bf1
        mov esi, ecx
        //0069dc32 897c2404
        mov dword ptr [esp + 4], edi
        mesh_69dc36:
        //0069dc36 8b5318
        mov edx, dword ptr [ebx + 018h]
        //0069dc39 8b44241c
        mov eax, dword ptr [esp + 01ch]
        //0069dc3d 8b1410
        mov edx, dword ptr [eax + edx]
        //0069dc40 03d2
        add edx, edx
        //0069dc42 03d2
        add edx, edx
        //0069dc44 8d3c12
        lea edi, [edx + edx]
        //0069dc47 03fa
        add edi, edx
        //0069dc49 8b5308
        mov edx, dword ptr [ebx + 8]
        //0069dc4c 8b0c17
        mov ecx, dword ptr [edi + edx]
        //0069dc4f 894c243c
        mov dword ptr [esp + 03ch], ecx
        //0069dc53 8b4c1704
        mov ecx, dword ptr [edi + edx + 4]
        //0069dc57 894c2440
        mov dword ptr [esp + 040h], ecx
        //0069dc5b 8b541708
        mov edx, dword ptr [edi + edx + 8]
        //0069dc5f 89542444
        mov dword ptr [esp + 044h], edx
        //0069dc63 8b5318
        mov edx, dword ptr [ebx + 018h]
        //0069dc66 8b541004
        mov edx, dword ptr [eax + edx + 4]
        //0069dc6a 03d2
        add edx, edx
        //0069dc6c 03d2
        add edx, edx
        //0069dc6e 8d3c12
        lea edi, [edx + edx]
        //0069dc71 03fa
        add edi, edx
        //0069dc73 8b5308
        mov edx, dword ptr [ebx + 8]
        //0069dc76 8b0c17
        mov ecx, dword ptr [edi + edx]
        //0069dc79 894c2430
        mov dword ptr [esp + 030h], ecx
        //0069dc7d 8b4c1704
        mov ecx, dword ptr [edi + edx + 4]
        //0069dc81 894c2434
        mov dword ptr [esp + 034h], ecx
        //0069dc85 8b541708
        mov edx, dword ptr [edi + edx + 8]
        //0069dc89 89542438
        mov dword ptr [esp + 038h], edx
        //0069dc8d 8b5318
        mov edx, dword ptr [ebx + 018h]
        //0069dc90 8b441008
        mov eax, dword ptr [eax + edx + 8]
        //0069dc94 03c0
        add eax, eax
        //0069dc96 03c0
        add eax, eax
        //0069dc98 8d3c00
        lea edi, [eax + eax]
        //0069dc9b 03f8
        add edi, eax
        //0069dc9d 8b5308
        mov edx, dword ptr [ebx + 8]
        //0069dca0 8b0417
        mov eax, dword ptr [edi + edx]
        //0069dca3 89442424
        mov dword ptr [esp + 024h], eax
        //0069dca7 8b441704
        mov eax, dword ptr [edi + edx + 4]
        //0069dcab 89442428
        mov dword ptr [esp + 028h], eax
        //0069dcaf 8b441708
        mov eax, dword ptr [edi + edx + 8]
        //0069dcb3 8944242c
        mov dword ptr [esp + 02ch], eax
        //0069dcb7 8b83c8000000
        mov eax, dword ptr [ebx + 0c8h]
        //0069dcbd 8b3c06
        mov edi, dword ptr [esi + eax]
        //0069dcc0 8b5328
        mov edx, dword ptr [ebx + 028h]
        //0069dcc3 8b04fa
        mov eax, dword ptr [edx + edi*8]
        //0069dcc6 89442458
        mov dword ptr [esp + 058h], eax
        //0069dcca 8b44fa04
        mov eax, dword ptr [edx + edi*8 + 4]
        //0069dcce 8944245c
        mov dword ptr [esp + 05ch], eax
        //0069dcd2 8b83c8000000
        mov eax, dword ptr [ebx + 0c8h]
        //0069dcd8 8b7c0604
        mov edi, dword ptr [esi + eax + 4]
        //0069dcdc 8b5328
        mov edx, dword ptr [ebx + 028h]
        //0069dcdf 8b04fa
        mov eax, dword ptr [edx + edi*8]
        //0069dce2 89442450
        mov dword ptr [esp + 050h], eax
        //0069dce6 8b44fa04
        mov eax, dword ptr [edx + edi*8 + 4]
        //0069dcea 89442454
        mov dword ptr [esp + 054h], eax
        //0069dcee 8b83c8000000
        mov eax, dword ptr [ebx + 0c8h]
        //0069dcf4 8b7c0608
        mov edi, dword ptr [esi + eax + 8]
        //0069dcf8 8b5328
        mov edx, dword ptr [ebx + 028h]
        //0069dcfb 8b04fa
        mov eax, dword ptr [edx + edi*8]
        //0069dcfe 89442448
        mov dword ptr [esp + 048h], eax
        //0069dd02 8b44fa04
        mov eax, dword ptr [edx + edi*8 + 4]
        //0069dd06 8d7c2448
        lea edi, [esp + 048h]
        //0069dd0a 8944244c
        mov dword ptr [esp + 04ch], eax
        //0069dd0e 8b83b8010000
        mov eax, dword ptr [ebx + 01b8h]
        //0069dd14 8d54246c
        lea edx, [esp + 06ch]
        //0069dd18 d90406
        fld dword ptr [esi + eax]
        //0069dd1b d9e0
        fchs
        //0069dd1d d9440604
        fld dword ptr [esi + eax + 4]
        //0069dd21 d9e0
        fchs
        //0069dd23 d9440608
        fld dword ptr [esi + eax + 8]
        //0069dd27 d9e0
        fchs
        //0069dd29 8d442478
        lea eax, [esp + 078h]
        //0069dd2d d9ca
        fxch st(2)
        //0069dd2f d95c2460
        fstp dword ptr [esp + 060h]
        //0069dd33 d95c2464
        fstp dword ptr [esp + 064h]
        //0069dd37 d95c2468
        fstp dword ptr [esp + 068h]
        //0069dd3b 50
        push eax
        //0069dd3c 52
        push edx
        //0069dd3d 57
        push edi
        //0069dd3e 8d44245c
        lea eax, [esp + 05ch]
        //0069dd42 50
        push eax
        //0069dd43 8d442468
        lea eax, [esp + 068h]
        //0069dd47 50
        push eax
        //0069dd48 8d442438
        lea eax, [esp + 038h]
        //0069dd4c 50
        push eax
        //0069dd4d 8d442448
        lea eax, [esp + 048h]
        //0069dd51 50
        push eax
        //0069dd52 8d4c247c
        lea ecx, [esp + 07ch]
        //0069dd56 8d542458
        lea edx, [esp + 058h]
        //0069dd5a e801030000
        call meshNative0069e060
        //0069dd5f 895c2420
        mov dword ptr [esp + 020h], ebx
        //0069dd63 8b83a8010000
        mov eax, dword ptr [ebx + 01a8h]
        //0069dd69 8b0406
        mov eax, dword ptr [esi + eax]
        //0069dd6c 8b7c2404
        mov edi, dword ptr [esp + 4]
        //0069dd70 8b542f08
        mov edx, dword ptr [edi + ebp + 8]
        //0069dd74 890416
        mov dword ptr [esi + edx], eax
        //0069dd77 8b83a8010000
        mov eax, dword ptr [ebx + 01a8h]
        //0069dd7d 8b440604
        mov eax, dword ptr [esi + eax + 4]
        //0069dd81 8b542f08
        mov edx, dword ptr [edi + ebp + 8]
        //0069dd85 89441604
        mov dword ptr [esi + edx + 4], eax
        //0069dd89 8b83a8010000
        mov eax, dword ptr [ebx + 01a8h]
        //0069dd8f 8b440608
        mov eax, dword ptr [esi + eax + 8]
        //0069dd93 8b542f08
        mov edx, dword ptr [edi + ebp + 8]
        //0069dd97 89441608
        mov dword ptr [esi + edx + 8], eax
        //0069dd9b 8b83a8010000
        mov eax, dword ptr [ebx + 01a8h]
        //0069dda1 8b0406
        mov eax, dword ptr [esi + eax]
        //0069dda4 8b1424
        mov edx, dword ptr [esp]
        //0069dda7 8b4c2a08
        mov ecx, dword ptr [edx + ebp + 8]
        //0069ddab 89040e
        mov dword ptr [esi + ecx], eax
        //0069ddae 8b83a8010000
        mov eax, dword ptr [ebx + 01a8h]
        //0069ddb4 8b440604
        mov eax, dword ptr [esi + eax + 4]
        //0069ddb8 8b4c2a08
        mov ecx, dword ptr [edx + ebp + 8]
        //0069ddbc 89440e04
        mov dword ptr [esi + ecx + 4], eax
        //0069ddc0 8b83a8010000
        mov eax, dword ptr [ebx + 01a8h]
        //0069ddc6 8b440608
        mov eax, dword ptr [esi + eax + 8]
        //0069ddca 8b4c2a08
        mov ecx, dword ptr [edx + ebp + 8]
        //0069ddce 89440e08
        mov dword ptr [esi + ecx + 8], eax
        //0069ddd2 8b442f08
        mov eax, dword ptr [edi + ebp + 8]
        //0069ddd6 8b0406
        mov eax, dword ptr [esi + eax]
        //0069ddd9 03c0
        add eax, eax
        //0069dddb 03c0
        add eax, eax
        //0069dddd 8d0c00
        lea ecx, [eax + eax]
        //0069dde0 03c8
        add ecx, eax
        //0069dde2 8b442410
        mov eax, dword ptr [esp + 010h]
        //0069dde6 d944246c
        fld dword ptr [esp + 06ch]
        //0069ddea d80401
        fadd dword ptr [ecx + eax]
        //0069dded d91c01
        fstp dword ptr [ecx + eax]
        //0069ddf0 d9442470
        fld dword ptr [esp + 070h]
        //0069ddf4 d8440104
        fadd dword ptr [ecx + eax + 4]
        //0069ddf8 d95c0104
        fstp dword ptr [ecx + eax + 4]
        //0069ddfc d9442474
        fld dword ptr [esp + 074h]
        //0069de00 d8440108
        fadd dword ptr [ecx + eax + 8]
        //0069de04 d95c0108
        fstp dword ptr [ecx + eax + 8]
        //0069de08 8b4c2f08
        mov ecx, dword ptr [edi + ebp + 8]
        //0069de0c 8b4c0e04
        mov ecx, dword ptr [esi + ecx + 4]
        //0069de10 03c9
        add ecx, ecx
        //0069de12 03c9
        add ecx, ecx
        //0069de14 8d1c09
        lea ebx, [ecx + ecx]
        //0069de17 03d9
        add ebx, ecx
        //0069de19 d944246c
        fld dword ptr [esp + 06ch]
        //0069de1d d80403
        fadd dword ptr [ebx + eax]
        //0069de20 d91c03
        fstp dword ptr [ebx + eax]
        //0069de23 d9442470
        fld dword ptr [esp + 070h]
        //0069de27 d8440304
        fadd dword ptr [ebx + eax + 4]
        //0069de2b d95c0304
        fstp dword ptr [ebx + eax + 4]
        //0069de2f d9442474
        fld dword ptr [esp + 074h]
        //0069de33 d8440308
        fadd dword ptr [ebx + eax + 8]
        //0069de37 d95c0308
        fstp dword ptr [ebx + eax + 8]
        //0069de3b 8b4c2f08
        mov ecx, dword ptr [edi + ebp + 8]
        //0069de3f 8b4c0e08
        mov ecx, dword ptr [esi + ecx + 8]
        //0069de43 03c9
        add ecx, ecx
        //0069de45 03c9
        add ecx, ecx
        //0069de47 8d1c09
        lea ebx, [ecx + ecx]
        //0069de4a 03d9
        add ebx, ecx
        //0069de4c d944246c
        fld dword ptr [esp + 06ch]
        //0069de50 d80403
        fadd dword ptr [ebx + eax]
        //0069de53 d91c03
        fstp dword ptr [ebx + eax]
        //0069de56 d9442470
        fld dword ptr [esp + 070h]
        //0069de5a d8440304
        fadd dword ptr [ebx + eax + 4]
        //0069de5e d95c0304
        fstp dword ptr [ebx + eax + 4]
        //0069de62 d9442474
        fld dword ptr [esp + 074h]
        //0069de66 d8440308
        fadd dword ptr [ebx + eax + 8]
        //0069de6a d95c0308
        fstp dword ptr [ebx + eax + 8]
        //0069de6e 8b442a08
        mov eax, dword ptr [edx + ebp + 8]
        //0069de72 8b0406
        mov eax, dword ptr [esi + eax]
        //0069de75 03c0
        add eax, eax
        //0069de77 03c0
        add eax, eax
        //0069de79 8d0c00
        lea ecx, [eax + eax]
        //0069de7c 03c8
        add ecx, eax
        //0069de7e 8b5c240c
        mov ebx, dword ptr [esp + 0ch]
        //0069de82 d9442478
        fld dword ptr [esp + 078h]
        //0069de86 d80419
        fadd dword ptr [ecx + ebx]
        //0069de89 d91c19
        fstp dword ptr [ecx + ebx]
        //0069de8c d944247c
        fld dword ptr [esp + 07ch]
        //0069de90 d8441904
        fadd dword ptr [ecx + ebx + 4]
        //0069de94 d95c1904
        fstp dword ptr [ecx + ebx + 4]
        //0069de98 d9842480000000
        fld dword ptr [esp + 080h]
        //0069de9f d8441908
        fadd dword ptr [ecx + ebx + 8]
        //0069dea3 d95c1908
        fstp dword ptr [ecx + ebx + 8]
        //0069dea7 8b442a08
        mov eax, dword ptr [edx + ebp + 8]
        //0069deab 8b440604
        mov eax, dword ptr [esi + eax + 4]
        //0069deaf 03c0
        add eax, eax
        //0069deb1 03c0
        add eax, eax
        //0069deb3 8d0c00
        lea ecx, [eax + eax]
        //0069deb6 03c8
        add ecx, eax
        //0069deb8 d9442478
        fld dword ptr [esp + 078h]
        //0069debc d80419
        fadd dword ptr [ecx + ebx]
        //0069debf d91c19
        fstp dword ptr [ecx + ebx]
        //0069dec2 d944247c
        fld dword ptr [esp + 07ch]
        //0069dec6 d8441904
        fadd dword ptr [ecx + ebx + 4]
        //0069deca d95c1904
        fstp dword ptr [ecx + ebx + 4]
        //0069dece d9842480000000
        fld dword ptr [esp + 080h]
        //0069ded5 d8441908
        fadd dword ptr [ecx + ebx + 8]
        //0069ded9 d95c1908
        fstp dword ptr [ecx + ebx + 8]
        //0069dedd 8b442a08
        mov eax, dword ptr [edx + ebp + 8]
        //0069dee1 8b440608
        mov eax, dword ptr [esi + eax + 8]
        //0069dee5 03c0
        add eax, eax
        //0069dee7 03c0
        add eax, eax
        //0069dee9 8d1400
        lea edx, [eax + eax]
        //0069deec 03d0
        add edx, eax
        //0069deee d9442478
        fld dword ptr [esp + 078h]
        //0069def2 83c60c
        add esi, 0ch
        //0069def5 8b442414
        mov eax, dword ptr [esp + 014h]
        //0069def9 d8041a
        fadd dword ptr [edx + ebx]
        //0069defc 40
        inc eax
        //0069defd d91c1a
        fstp dword ptr [edx + ebx]
        //0069df00 d944247c
        fld dword ptr [esp + 07ch]
        //0069df04 d8441a04
        fadd dword ptr [edx + ebx + 4]
        //0069df08 d95c1a04
        fstp dword ptr [edx + ebx + 4]
        //0069df0c d9842480000000
        fld dword ptr [esp + 080h]
        //0069df13 d8441a08
        fadd dword ptr [edx + ebx + 8]
        //0069df17 d95c1a08
        fstp dword ptr [edx + ebx + 8]
        //0069df1b 8b5c2420
        mov ebx, dword ptr [esp + 020h]
        //0069df1f 8344241c14
        add dword ptr [esp + 01ch], 014h
        //0069df24 3b4314
        cmp eax, dword ptr [ebx + 014h]
        //0069df27 89442414
        mov dword ptr [esp + 014h], eax
        //0069df2b 0f8c05fdffff
        jl mesh_69dc36
        //0069df31 8b83c4010000
        mov eax, dword ptr [ebx + 01c4h]
        mesh_69df37:
        //0069df37 33f6
        xor esi, esi
        //0069df39 85c0
        test eax, eax
        //0069df3b 0f8eaa000000
        jle mesh_69dfeb
        //0069df41 d905ec439000
        fld dword ptr [offset meshData009043ec]
        //0069df47 33ed
        xor ebp, ebp
        //0069df49 8d0436
        lea eax, [esi + esi]
        //0069df4c 03c0
        add eax, eax
        //0069df4e 8d1400
        lea edx, [eax + eax]
        //0069df51 03d0
        add edx, eax
        //0069df53 8b7c240c
        mov edi, dword ptr [esp + 0ch]
        //0069df57 8b4c2410
        mov ecx, dword ptr [esp + 010h]
        mesh_69df5b:
        //0069df5b d90411
        fld dword ptr [ecx + edx]
        //0069df5e d9c0
        fld st(0)
        //0069df60 d8c8
        fmul st(0), st(0)
        //0069df62 d9441104
        fld dword ptr [ecx + edx + 4]
        //0069df66 d9c0
        fld st(0)
        //0069df68 d8c8
        fmul st(0), st(0)
        //0069df6a d9441108
        fld dword ptr [ecx + edx + 8]
        //0069df6e d9c9
        fxch st(1)
        //0069df70 dec3
        faddp st(3), st(0)
        //0069df72 d9c0
        fld st(0)
        //0069df74 d8c8
        fmul st(0), st(0)
        //0069df76 dec3
        faddp st(3), st(0)
        //0069df78 d9ca
        fxch st(2)
        //0069df7a d9fa
        fsqrt
        //0069df7c d8d4
        fcom st(4)
        //0069df7e dfe0
        fnstsw ax
        //0069df80 9e
        sahf
        //0069df81 0f848b000000
        je mesh_69e012
        //0069df87 dcfb
        fdiv st(3), st(0)
        //0069df89 dcf9
        fdiv st(1), st(0)
        //0069df8b defa
        fdivp st(2), st(0)
        //0069df8d d9ca
        fxch st(2)
        //0069df8f d91c11
        fstp dword ptr [ecx + edx]
        //0069df92 d9c9
        fxch st(1)
        //0069df94 d95c1104
        fstp dword ptr [ecx + edx + 4]
        //0069df98 d95c1108
        fstp dword ptr [ecx + edx + 8]
        mesh_69df9c:
        //0069df9c d9043a
        fld dword ptr [edx + edi]
        //0069df9f d9c0
        fld st(0)
        //0069dfa1 d8c8
        fmul st(0), st(0)
        //0069dfa3 d9443a04
        fld dword ptr [edx + edi + 4]
        //0069dfa7 d9c0
        fld st(0)
        //0069dfa9 d8c8
        fmul st(0), st(0)
        //0069dfab d9443a08
        fld dword ptr [edx + edi + 8]
        //0069dfaf d9c9
        fxch st(1)
        //0069dfb1 dec3
        faddp st(3), st(0)
        //0069dfb3 d9c0
        fld st(0)
        //0069dfb5 d8c8
        fmul st(0), st(0)
        //0069dfb7 dec3
        faddp st(3), st(0)
        //0069dfb9 d9ca
        fxch st(2)
        //0069dfbb d9fa
        fsqrt
        //0069dfbd d8d4
        fcom st(4)
        //0069dfbf dfe0
        fnstsw ax
        //0069dfc1 9e
        sahf
        //0069dfc2 7439
        je mesh_69dffd
        //0069dfc4 dcfb
        fdiv st(3), st(0)
        //0069dfc6 dcf9
        fdiv st(1), st(0)
        //0069dfc8 defa
        fdivp st(2), st(0)
        //0069dfca d9ca
        fxch st(2)
        //0069dfcc d91c3a
        fstp dword ptr [edx + edi]
        //0069dfcf d9c9
        fxch st(1)
        //0069dfd1 d95c3a04
        fstp dword ptr [edx + edi + 4]
        //0069dfd5 d95c3a08
        fstp dword ptr [edx + edi + 8]
        mesh_69dfd9:
        //0069dfd9 83c20c
        add edx, 0ch
        //0069dfdc 46
        inc esi
        //0069dfdd 3bb3c4010000
        cmp esi, dword ptr [ebx + 01c4h]
        //0069dfe3 0f8c72ffffff
        jl mesh_69df5b
        //0069dfe9 ddd8
        fstp st(0)
        mesh_69dfeb:
        //0069dfeb b801000000
        mov eax, 1
        //0069dff0 81c484000000
        add esp, 084h
        //0069dff6 5b
        pop ebx
        //0069dff7 5d
        pop ebp
        //0069dff8 5e
        pop esi
        //0069dff9 5f
        pop edi
        //0069dffa c20c00
        ret 0ch
        mesh_69dffd:
        //0069dffd dddb
        fstp st(3)
        //0069dfff ddd8
        fstp st(0)
        //0069e001 ddd9
        fstp st(1)
        //0069e003 ddd8
        fstp st(0)
        //0069e005 896c3a08
        mov dword ptr [edx + edi + 8], ebp
        //0069e009 896c3a04
        mov dword ptr [edx + edi + 4], ebp
        //0069e00d 892c3a
        mov dword ptr [edx + edi], ebp
        //0069e010 ebc7
        jmp mesh_69dfd9
        mesh_69e012:
        //0069e012 dddb
        fstp st(3)
        //0069e014 ddd8
        fstp st(0)
        //0069e016 ddd9
        fstp st(1)
        //0069e018 ddd8
        fstp st(0)
        //0069e01a 896c1108
        mov dword ptr [ecx + edx + 8], ebp
        //0069e01e 896c1104
        mov dword ptr [ecx + edx + 4], ebp
        //0069e022 892c11
        mov dword ptr [ecx + edx], ebp
        //0069e025 e972ffffff
        jmp mesh_69df9c
        mesh_69e02a:
        //0069e02a ddd9
        fstp st(1)
        //0069e02c ddd9
        fstp st(1)
        //0069e02e ddd9
        fstp st(1)
        //0069e030 ddd8
        fstp st(0)
        //0069e032 d905ec439000
        fld dword ptr [offset meshData009043ec]
        //0069e038 d905ec439000
        fld dword ptr [offset meshData009043ec]
        //0069e03e d905ec439000
        fld dword ptr [offset meshData009043ec]
        //0069e044 e928faffff
        jmp mesh_69da71
        mesh_69e049:
        //0069e049 8b93c4010000
        mov edx, dword ptr [ebx + 01c4h]
        //0069e04f e953faffff
        jmp mesh_69daa7
        mesh_69e054:
        //0069e054 8b93c4010000
        mov edx, dword ptr [ebx + 01c4h]
        //0069e05a e948faffff
        jmp mesh_69daa7
    }
}
__declspec(naked) void meshNative0069af88() {
    __asm {
        //0069af88 57
        push edi
        //0069af89 56
        push esi
        //0069af8a 55
        push ebp
        //0069af8b 53
        push ebx
        //0069af8c 83ec0c
        sub esp, 0ch
        //0069af8f 8bd9
        mov ebx, ecx
        //0069af91 8b7b14
        mov edi, dword ptr [ebx + 014h]
        //0069af94 3bbbb4010000
        cmp edi, dword ptr [ebx + 01b4h]
        //0069af9a 7464
        je mesh_69b000
        //0069af9c 3bbbb0010000
        cmp edi, dword ptr [ebx + 01b0h]
        //0069afa2 7f0b
        jg mesh_69afaf
        //0069afa4 89bbb4010000
        mov dword ptr [ebx + 01b4h], edi
        //0069afaa 8b7b14
        mov edi, dword ptr [ebx + 014h]
        //0069afad eb51
        jmp mesh_69b000
        mesh_69afaf:
        //0069afaf 8bb3bc010000
        mov esi, dword ptr [ebx + 01bch]
        //0069afb5 8d043f
        lea eax, [edi + edi]
        //0069afb8 03c0
        add eax, eax
        //0069afba 8d1400
        lea edx, [eax + eax]
        //0069afbd 03d0
        add edx, eax
        //0069afbf 8b2e
        mov ebp, dword ptr [esi]
        //0069afc1 52
        push edx
        //0069afc2 8bce
        mov ecx, esi
        //0069afc4 ffb3b8010000
        push dword ptr [ebx + 01b8h]
        //0069afca ff5520
        call dword ptr [ebp + 020h]
        //0069afcd 8be8
        mov ebp, eax
        //0069afcf 8b16
        mov edx, dword ptr [esi]
        //0069afd1 8bce
        mov ecx, esi
        //0069afd3 55
        push ebp
        //0069afd4 ff5208
        call dword ptr [edx + 8]
        //0069afd7 8bd0
        mov edx, eax
        //0069afd9 85ed
        test ebp, ebp
        //0069afdb 0f845a010000
        je mesh_69b13b
        //0069afe1 89bbb4010000
        mov dword ptr [ebx + 01b4h], edi
        //0069afe7 b8abaaaaaa
        mov eax, 0aaaaaaabh
        //0069afec 8b7b14
        mov edi, dword ptr [ebx + 014h]
        //0069afef f7e2
        mul edx
        //0069aff1 c1ea03
        shr edx, 3
        //0069aff4 8993b0010000
        mov dword ptr [ebx + 01b0h], edx
        //0069affa 89abb8010000
        mov dword ptr [ebx + 01b8h], ebp
        mesh_69b000:
        //0069b000 33d2
        xor edx, edx
        //0069b002 85ff
        test edi, edi
        //0069b004 0f8e04010000
        jle mesh_69b10e
        //0069b00a d905cc439000
        fld dword ptr [offset meshData009043cc]
        //0069b010 8d3492
        lea esi, [edx + edx*4]
        //0069b013 03f6
        add esi, esi
        //0069b015 03f6
        add esi, esi
        //0069b017 8d0412
        lea eax, [edx + edx]
        //0069b01a 03c0
        add eax, eax
        //0069b01c 8d2c00
        lea ebp, [eax + eax]
        //0069b01f 03e8
        add ebp, eax
        //0069b021 896c2408
        mov dword ptr [esp + 8], ebp
        //0069b025 89542404
        mov dword ptr [esp + 4], edx
        //0069b029 891c24
        mov dword ptr [esp], ebx
        //0069b02c ddd8
        fstp st(0)
        mesh_69b02e:
        //0069b02e 8b3c24
        mov edi, dword ptr [esp]
        //0069b031 8b6f18
        mov ebp, dword ptr [edi + 018h]
        //0069b034 8b442e08
        mov eax, dword ptr [esi + ebp + 8]
        //0069b038 8b5f08
        mov ebx, dword ptr [edi + 8]
        //0069b03b 03c0
        add eax, eax
        //0069b03d 03c0
        add eax, eax
        //0069b03f 8d0c00
        lea ecx, [eax + eax]
        //0069b042 03c8
        add ecx, eax
        //0069b044 8b142e
        mov edx, dword ptr [esi + ebp]
        //0069b047 8d0412
        lea eax, [edx + edx]
        //0069b04a 03c0
        add eax, eax
        //0069b04c 8d3c00
        lea edi, [eax + eax]
        //0069b04f 03f8
        add edi, eax
        //0069b051 8b442e04
        mov eax, dword ptr [esi + ebp + 4]
        //0069b055 03c0
        add eax, eax
        //0069b057 d90419
        fld dword ptr [ecx + ebx]
        //0069b05a 03c0
        add eax, eax
        //0069b05c 03d2
        add edx, edx
        //0069b05e d8241f
        fsub dword ptr [edi + ebx]
        //0069b061 03d2
        add edx, edx
        //0069b063 d9441904
        fld dword ptr [ecx + ebx + 4]
        //0069b067 d8641f04
        fsub dword ptr [edi + ebx + 4]
        //0069b06b d9441908
        fld dword ptr [ecx + ebx + 8]
        //0069b06f 8d0c00
        lea ecx, [eax + eax]
        //0069b072 03c8
        add ecx, eax
        //0069b074 d8641f08
        fsub dword ptr [edi + ebx + 8]
        //0069b078 8d0412
        lea eax, [edx + edx]
        //0069b07b 03c2
        add eax, edx
        //0069b07d d90419
        fld dword ptr [ecx + ebx]
        //0069b080 d9c1
        fld st(1)
        //0069b082 d9c3
        fld st(3)
        //0069b084 d9ca
        fxch st(2)
        //0069b086 d82418
        fsub dword ptr [eax + ebx]
        //0069b089 dccb
        fmul st(3), st(0)
        //0069b08b decc
        fmulp st(4), st(0)
        //0069b08d d9441904
        fld dword ptr [ecx + ebx + 4]
        //0069b091 d8641804
        fsub dword ptr [eax + ebx + 4]
        //0069b095 d9441908
        fld dword ptr [ecx + ebx + 8]
        //0069b099 d9c9
        fxch st(1)
        //0069b09b dcca
        fmul st(2), st(0)
        //0069b09d d9c9
        fxch st(1)
        //0069b09f d8641808
        fsub dword ptr [eax + ebx + 8]
        //0069b0a3 dccb
        fmul st(3), st(0)
        //0069b0a5 d9ca
        fxch st(2)
        //0069b0a7 deeb
        fsubp st(3), st(0)
        //0069b0a9 d9c9
        fxch st(1)
        //0069b0ab d8cd
        fmul st(0), st(5)
        //0069b0ad deeb
        fsubp st(3), st(0)
        //0069b0af decc
        fmulp st(4), st(0)
        //0069b0b1 d9ca
        fxch st(2)
        //0069b0b3 deeb
        fsubp st(3), st(0)
        //0069b0b5 d9c1
        fld st(1)
        //0069b0b7 d8c8
        fmul st(0), st(0)
        //0069b0b9 d9c1
        fld st(1)
        //0069b0bb d8c8
        fmul st(0), st(0)
        //0069b0bd dec1
        faddp st(1), st(0)
        //0069b0bf d9c3
        fld st(3)
        //0069b0c1 d8c8
        fmul st(0), st(0)
        //0069b0c3 dec1
        faddp st(1), st(0)
        //0069b0c5 d9fa
        fsqrt
        //0069b0c7 d815cc439000
        fcom dword ptr [offset meshData009043cc]
        //0069b0cd dfe0
        fnstsw ax
        //0069b0cf 9e
        sahf
        //0069b0d0 7449
        je mesh_69b11b
        //0069b0d2 dcfa
        fdiv st(2), st(0)
        //0069b0d4 dcf9
        fdiv st(1), st(0)
        //0069b0d6 defb
        fdivp st(3), st(0)
        mesh_69b0d8:
        //0069b0d8 8b1c24
        mov ebx, dword ptr [esp]
        //0069b0db 8b83b8010000
        mov eax, dword ptr [ebx + 01b8h]
        //0069b0e1 8b542408
        mov edx, dword ptr [esp + 8]
        //0069b0e5 d9c9
        fxch st(1)
        //0069b0e7 d91c02
        fstp dword ptr [edx + eax]
        //0069b0ea 83c614
        add esi, 014h
        //0069b0ed 8b4c2404
        mov ecx, dword ptr [esp + 4]
        //0069b0f1 d95c0204
        fstp dword ptr [edx + eax + 4]
        //0069b0f5 41
        inc ecx
        //0069b0f6 d95c0208
        fstp dword ptr [edx + eax + 8]
        //0069b0fa 83c20c
        add edx, 0ch
        //0069b0fd 3b4b14
        cmp ecx, dword ptr [ebx + 014h]
        //0069b100 89542408
        mov dword ptr [esp + 8], edx
        //0069b104 894c2404
        mov dword ptr [esp + 4], ecx
        //0069b108 0f8c20ffffff
        jl mesh_69b02e
        mesh_69b10e:
        //0069b10e b801000000
        mov eax, 1
        //0069b113 83c40c
        add esp, 0ch
        //0069b116 5b
        pop ebx
        //0069b117 5d
        pop ebp
        //0069b118 5e
        pop esi
        //0069b119 5f
        pop edi
        //0069b11a c3
        ret
        mesh_69b11b:
        //0069b11b ddd9
        fstp st(1)
        //0069b11d ddd9
        fstp st(1)
        //0069b11f ddd9
        fstp st(1)
        //0069b121 ddd8
        fstp st(0)
        //0069b123 d905cc439000
        fld dword ptr [offset meshData009043cc]
        //0069b129 d905cc439000
        fld dword ptr [offset meshData009043cc]
        //0069b12f d905cc439000
        fld dword ptr [offset meshData009043cc]
        //0069b135 d9ca
        fxch st(2)
        //0069b137 d9c9
        fxch st(1)
        //0069b139 eb9d
        jmp mesh_69b0d8
        mesh_69b13b:
        //0069b13b 33c0
        xor eax, eax
        //0069b13d 83c40c
        add esp, 0ch
        //0069b140 5b
        pop ebx
        //0069b141 5d
        pop ebp
        //0069b142 5e
        pop esi
        //0069b143 5f
        pop edi
        //0069b144 c3
        ret
    }
}
__declspec(naked) void meshNative0069b394() {
    __asm {
        //0069b394 57
        push edi
        //0069b395 56
        push esi
        //0069b396 55
        push ebp
        //0069b397 53
        push ebx
        //0069b398 83ec14
        sub esp, 014h
        //0069b39b 8bc2
        mov eax, edx
        //0069b39d 8be8
        mov ebp, eax
        //0069b39f 8bd9
        mov ebx, ecx
        mesh_69b3a1:
        //0069b3a1 83fd01
        cmp ebp, 1
        //0069b3a4 0f8e0b010000
        jle mesh_69b4b5
        //0069b3aa bf01000000
        mov edi, 1
        //0069b3af 8bf5
        mov esi, ebp
        //0069b3b1 8b03
        mov eax, dword ptr [ebx]
        //0069b3b3 8bcd
        mov ecx, ebp
        //0069b3b5 d1f9
        sar ecx, 1
        //0069b3b7 8b148b
        mov edx, dword ptr [ebx + ecx*4]
        //0069b3ba 8913
        mov dword ptr [ebx], edx
        //0069b3bc 83fd01
        cmp ebp, 1
        //0069b3bf 89048b
        mov dword ptr [ebx + ecx*4], eax
        //0069b3c2 8b13
        mov edx, dword ptr [ebx]
        //0069b3c4 0f8eaa000000
        jle mesh_69b474
        //0069b3ca a130159a00
        push edx
        mov edx,dword ptr [meshGlobal009a1530]
        mov eax, dword ptr [edx]
        pop edx
        //0069b3cf 8d1492
        lea edx, [edx + edx*4]
        //0069b3d2 89542404
        mov dword ptr [esp + 4], edx
        //0069b3d6 892c24
        mov dword ptr [esp], ebp
        mesh_69b3d9:
        //0069b3d9 8b0cbb
        mov ecx, dword ptr [ebx + edi*4]
        //0069b3dc 8b6c2404
        mov ebp, dword ptr [esp + 4]
        //0069b3e0 0fb754a810
        movzx edx, word ptr [eax + ebp*4 + 010h]
        //0069b3e5 894c2408
        mov dword ptr [esp + 8], ecx
        //0069b3e9 8d2c89
        lea ebp, [ecx + ecx*4]
        //0069b3ec 0fb76ca810
        movzx ebp, word ptr [eax + ebp*4 + 010h]
        //0069b3f1 8954240c
        mov dword ptr [esp + 0ch], edx
        //0069b3f5 2bea
        sub ebp, edx
        //0069b3f7 85ed
        test ebp, ebp
        //0069b3f9 0f8ec9000000
        jle mesh_69b4c8
        //0069b3ff 4e
        dec esi
        //0069b400 3bfe
        cmp edi, esi
        //0069b402 0f8db5000000
        jge mesh_69b4bd
        //0069b408 8d0c36
        lea ecx, [esi + esi]
        //0069b40b 03c9
        add ecx, ecx
        //0069b40d 03cb
        add ecx, ebx
        //0069b40f 8b29
        mov ebp, dword ptr [ecx]
        //0069b411 8d54ad00
        lea edx, [ebp + ebp*4]
        //0069b415 0fb7549010
        movzx edx, word ptr [eax + edx*4 + 010h]
        //0069b41a 2b54240c
        sub edx, dword ptr [esp + 0ch]
        //0069b41e 85d2
        test edx, edx
        //0069b420 7c3c
        jl mesh_69b45e
        //0069b422 8d1436
        lea edx, [esi + esi]
        //0069b425 03d2
        add edx, edx
        //0069b427 897c2410
        mov dword ptr [esp + 010h], edi
        mesh_69b42b:
        //0069b42b 83c2fc
        add edx, -4
        //0069b42e 4e
        dec esi
        //0069b42f 8b6c2410
        mov ebp, dword ptr [esp + 010h]
        //0069b433 3bee
        cmp ebp, esi
        //0069b435 7d1c
        jge mesh_69b453
        //0069b437 8d0c13
        lea ecx, [ebx + edx]
        //0069b43a 8b29
        mov ebp, dword ptr [ecx]
        //0069b43c 8d7cad00
        lea edi, [ebp + ebp*4]
        //0069b440 0fb77cb810
        movzx edi, word ptr [eax + edi*4 + 010h]
        //0069b445 2b7c240c
        sub edi, dword ptr [esp + 0ch]
        //0069b449 85ff
        test edi, edi
        //0069b44b 7dde
        jge mesh_69b42b
        //0069b44d 8b7c2410
        mov edi, dword ptr [esp + 010h]
        //0069b451 eb0b
        jmp mesh_69b45e
        mesh_69b453:
        //0069b453 8bfd
        mov edi, ebp
        //0069b455 8d0c36
        lea ecx, [esi + esi]
        //0069b458 03c9
        add ecx, ecx
        //0069b45a 03cb
        add ecx, ebx
        //0069b45c 8b29
        mov ebp, dword ptr [ecx]
        mesh_69b45e:
        //0069b45e 892cbb
        mov dword ptr [ebx + edi*4], ebp
        //0069b461 8b542408
        mov edx, dword ptr [esp + 8]
        //0069b465 8911
        mov dword ptr [ecx], edx
        mesh_69b467:
        //0069b467 3bfe
        cmp edi, esi
        //0069b469 0f8c6affffff
        jl mesh_69b3d9
        //0069b46f 8b2c24
        mov ebp, dword ptr [esp]
        //0069b472 8b13
        mov edx, dword ptr [ebx]
        mesh_69b474:
        //0069b474 8d47ff
        lea eax, [edi - 1]
        //0069b477 8b4cbbfc
        mov ecx, dword ptr [ebx + edi*4 - 4]
        //0069b47b 83f801
        cmp eax, 1
        //0069b47e 890b
        mov dword ptr [ebx], ecx
        //0069b480 8954bbfc
        mov dword ptr [ebx + edi*4 - 4], edx
        //0069b484 7e22
        jle mesh_69b4a8
        //0069b486 2bee
        sub ebp, esi
        //0069b488 83fd01
        cmp ebp, 1
        //0069b48b 7f07
        jg mesh_69b494
        //0069b48d 8be8
        mov ebp, eax
        //0069b48f e90dffffff
        jmp mesh_69b3a1
        mesh_69b494:
        //0069b494 8bcb
        mov ecx, ebx
        //0069b496 8bd0
        mov edx, eax
        //0069b498 e8f7feffff
        call meshNative0069b394
        //0069b49d 03f6
        add esi, esi
        //0069b49f 03f6
        add esi, esi
        //0069b4a1 03de
        add ebx, esi
        //0069b4a3 e9f9feffff
        jmp mesh_69b3a1
        mesh_69b4a8:
        //0069b4a8 2bee
        sub ebp, esi
        //0069b4aa 03f6
        add esi, esi
        //0069b4ac 03f6
        add esi, esi
        //0069b4ae 03de
        add ebx, esi
        //0069b4b0 e9ecfeffff
        jmp mesh_69b3a1
        mesh_69b4b5:
        //0069b4b5 83c414
        add esp, 014h
        //0069b4b8 5b
        pop ebx
        //0069b4b9 5d
        pop ebp
        //0069b4ba 5e
        pop esi
        //0069b4bb 5f
        pop edi
        //0069b4bc c3
        ret
        mesh_69b4bd:
        //0069b4bd 8d0c36
        lea ecx, [esi + esi]
        //0069b4c0 03c9
        add ecx, ecx
        //0069b4c2 03cb
        add ecx, ebx
        //0069b4c4 8b29
        mov ebp, dword ptr [ecx]
        //0069b4c6 eb96
        jmp mesh_69b45e
        mesh_69b4c8:
        //0069b4c8 47
        inc edi
        //0069b4c9 eb9c
        jmp mesh_69b467
    }
}
__declspec(naked) void meshNative0069b4cc() {
    __asm {
        //0069b4cc 55
        push ebp
        //0069b4cd 8bec
        mov ebp, esp
        //0069b4cf 6aff
        push -1
        //0069b4d1 680e4f8d00
        push offset lrcShaderMeshHandler0069b4cc
        //0069b4d6 64a100000000
        mov eax, dword ptr fs:[0]
        //0069b4dc 50
        push eax
        //0069b4dd 64892500000000
        mov dword ptr fs:[0], esp
        //0069b4e4 83ec40
        sub esp, 040h
        //0069b4e7 8965f0
        mov dword ptr [ebp - 010h], esp
        //0069b4ea 897dc8
        mov dword ptr [ebp - 038h], edi
        //0069b4ed 8975cc
        mov dword ptr [ebp - 034h], esi
        //0069b4f0 895dd0
        mov dword ptr [ebp - 030h], ebx
        //0069b4f3 894de4
        mov dword ptr [ebp - 01ch], ecx
        //0069b4f6 8b4510
        mov eax, dword ptr [ebp + 010h]
        //0069b4f9 85c0
        test eax, eax
        //0069b4fb 8945e8
        mov dword ptr [ebp - 018h], eax
        //0069b4fe 0f8ceb050000
        jl mesh_69baef
        mesh_69b504:
        //0069b504 8bd9
        mov ebx, ecx
        //0069b506 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b509 8b0d386a9b00
        mov ecx, dword ptr [temporaryAllocator]
        //0069b50f c783b401000000000000
        mov dword ptr [ebx + 01b4h], 0
        //0069b519 8d1c80
        lea ebx, [eax + eax*4]
        //0069b51c 03db
        add ebx, ebx
        //0069b51e 03db
        add ebx, ebx
        //0069b520 8b11
        mov edx, dword ptr [ecx]
        //0069b522 53
        push ebx
        //0069b523 ff5210
        call dword ptr [edx + 010h]
        //0069b526 8945dc
        mov dword ptr [ebp - 024h], eax
        //0069b529 85c0
        test eax, eax
        //0069b52b 0f8495050000
        je mesh_69bac6
        //0069b531 8b450c
        mov eax, dword ptr [ebp + 0ch]
        //0069b534 8d0c80
        lea ecx, [eax + eax*4]
        //0069b537 03c9
        add ecx, ecx
        //0069b539 03c9
        add ecx, ecx
        //0069b53b 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069b53e 034a18
        add ecx, dword ptr [edx + 018h]
        //0069b541 53
        push ebx
        //0069b542 51
        push ecx
        //0069b543 8b5ddc
        mov ebx, dword ptr [ebp - 024h]
        //0069b546 53
        push ebx
        //0069b547 e814291200
        call meshCopyBytes
        //0069b54c 83c40c
        add esp, 0ch
        //0069b54f 33f6
        xor esi, esi
        //0069b551 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b554 85c0
        test eax, eax
        //0069b556 7e4f
        jle mesh_69b5a7
        mesh_69b558:
        //0069b558 8b4508
        mov eax, dword ptr [ebp + 8]
        //0069b55b 8b04b0
        mov eax, dword ptr [eax + esi*4]
        //0069b55e 3bc6
        cmp eax, esi
        //0069b560 743d
        je mesh_69b59f
        //0069b562 8b7d0c
        mov edi, dword ptr [ebp + 0ch]
        //0069b565 8d143e
        lea edx, [esi + edi]
        //0069b568 8d1c92
        lea ebx, [edx + edx*4]
        //0069b56b 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069b56e 8b4a18
        mov ecx, dword ptr [edx + 018h]
        //0069b571 8d1480
        lea edx, [eax + eax*4]
        //0069b574 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //0069b577 8b3c90
        mov edi, dword ptr [eax + edx*4]
        //0069b57a 893c99
        mov dword ptr [ecx + ebx*4], edi
        //0069b57d 8b7c9004
        mov edi, dword ptr [eax + edx*4 + 4]
        //0069b581 897c9904
        mov dword ptr [ecx + ebx*4 + 4], edi
        //0069b585 8b7c9008
        mov edi, dword ptr [eax + edx*4 + 8]
        //0069b589 897c9908
        mov dword ptr [ecx + ebx*4 + 8], edi
        //0069b58d 8b7c900c
        mov edi, dword ptr [eax + edx*4 + 0ch]
        //0069b591 897c990c
        mov dword ptr [ecx + ebx*4 + 0ch], edi
        //0069b595 0fb7449010
        movzx eax, word ptr [eax + edx*4 + 010h]
        //0069b59a 6689449910
        mov word ptr [ecx + ebx*4 + 010h], ax
        mesh_69b59f:
        //0069b59f 46
        inc esi
        //0069b5a0 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b5a3 3bf0
        cmp esi, eax
        //0069b5a5 7cb1
        jl mesh_69b558
        mesh_69b5a7:
        //0069b5a7 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //0069b5aa e87dc31000
        call meshDeleteMemory
        //0069b5af 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b5b2 8d1400
        lea edx, [eax + eax]
        //0069b5b5 03d2
        add edx, edx
        //0069b5b7 8d1c12
        lea ebx, [edx + edx]
        //0069b5ba 03da
        add ebx, edx
        //0069b5bc 8b0d386a9b00
        mov ecx, dword ptr [temporaryAllocator]
        //0069b5c2 895ddc
        mov dword ptr [ebp - 024h], ebx
        //0069b5c5 8b31
        mov esi, dword ptr [ecx]
        //0069b5c7 53
        push ebx
        //0069b5c8 ff5610
        call dword ptr [esi + 010h]
        //0069b5cb 8945d8
        mov dword ptr [ebp - 028h], eax
        //0069b5ce 85c0
        test eax, eax
        //0069b5d0 0f84f0040000
        je mesh_69bac6
        //0069b5d6 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b5d9 83b8d401000000
        cmp dword ptr [eax + 01d4h], 0
        //0069b5e0 0f8544010000
        jne mesh_69b72a
        mesh_69b5e6:
        //0069b5e6 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b5e9 83b87401000000
        cmp dword ptr [eax + 0174h], 0
        //0069b5f0 0f85af000000
        jne mesh_69b6a5
        mesh_69b5f6:
        //0069b5f6 33db
        xor ebx, ebx
        //0069b5f8 8b450c
        mov eax, dword ptr [ebp + 0ch]
        //0069b5fb 8d1400
        lea edx, [eax + eax]
        //0069b5fe 03d2
        add edx, edx
        //0069b600 8d0c12
        lea ecx, [edx + edx]
        //0069b603 03ca
        add ecx, edx
        //0069b605 894dd4
        mov dword ptr [ebp - 02ch], ecx
        mesh_69b608:
        //0069b608 8d141b
        lea edx, [ebx + ebx]
        //0069b60b 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b60e 83bcd0c400000000
        cmp dword ptr [eax + edx*8 + 0c4h], 0
        //0069b616 8955e0
        mov dword ptr [ebp - 020h], edx
        //0069b619 750b
        jne mesh_69b626
        mesh_69b61b:
        //0069b61b 43
        inc ebx
        //0069b61c 83fb0a
        cmp ebx, 0ah
        //0069b61f 7ce7
        jl mesh_69b608
        //0069b621 e95b010000
        jmp mesh_69b781
        mesh_69b626:
        //0069b626 8bb4d0c8000000
        mov esi, dword ptr [eax + edx*8 + 0c8h]
        //0069b62d 0375d4
        add esi, dword ptr [ebp - 02ch]
        //0069b630 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //0069b633 8b7dd8
        mov edi, dword ptr [ebp - 028h]
        //0069b636 51
        push ecx
        //0069b637 56
        push esi
        //0069b638 57
        push edi
        //0069b639 e822281200
        call meshCopyBytes
        //0069b63e 83c40c
        add esp, 0ch
        //0069b641 33c0
        xor eax, eax
        //0069b643 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0069b646 85d2
        test edx, edx
        //0069b648 7ed1
        jle mesh_69b61b
        mesh_69b64a:
        //0069b64a 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069b64d 8b3c82
        mov edi, dword ptr [edx + eax*4]
        //0069b650 3bf8
        cmp edi, eax
        //0069b652 7444
        je mesh_69b698
        //0069b654 8945ec
        mov dword ptr [ebp - 014h], eax
        //0069b657 8b550c
        mov edx, dword ptr [ebp + 0ch]
        //0069b65a 8d0410
        lea eax, [eax + edx]
        //0069b65d 03c0
        add eax, eax
        //0069b65f 03c0
        add eax, eax
        //0069b661 8d3400
        lea esi, [eax + eax]
        //0069b664 03f0
        add esi, eax
        //0069b666 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //0069b669 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b66c 8b8cd0c8000000
        mov ecx, dword ptr [eax + edx*8 + 0c8h]
        //0069b673 03ff
        add edi, edi
        //0069b675 03ff
        add edi, edi
        //0069b677 8d143f
        lea edx, [edi + edi]
        //0069b67a 03d7
        add edx, edi
        //0069b67c 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0069b67f 8b3c02
        mov edi, dword ptr [edx + eax]
        //0069b682 893c0e
        mov dword ptr [esi + ecx], edi
        //0069b685 8b7c0204
        mov edi, dword ptr [edx + eax + 4]
        //0069b689 897c0e04
        mov dword ptr [esi + ecx + 4], edi
        //0069b68d 8b440208
        mov eax, dword ptr [edx + eax + 8]
        //0069b691 89440e08
        mov dword ptr [esi + ecx + 8], eax
        //0069b695 8b45ec
        mov eax, dword ptr [ebp - 014h]
        mesh_69b698:
        //0069b698 40
        inc eax
        //0069b699 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0069b69c 3bc2
        cmp eax, edx
        //0069b69e 7caa
        jl mesh_69b64a
        //0069b6a0 e976ffffff
        jmp mesh_69b61b
        mesh_69b6a5:
        //0069b6a5 8b450c
        mov eax, dword ptr [ebp + 0ch]
        //0069b6a8 8d1400
        lea edx, [eax + eax]
        //0069b6ab 03d2
        add edx, edx
        //0069b6ad 8d3412
        lea esi, [edx + edx]
        //0069b6b0 03f2
        add esi, edx
        //0069b6b2 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        //0069b6b5 03b178010000
        add esi, dword ptr [ecx + 0178h]
        //0069b6bb 8b5ddc
        mov ebx, dword ptr [ebp - 024h]
        //0069b6be 8b7dd8
        mov edi, dword ptr [ebp - 028h]
        //0069b6c1 53
        push ebx
        //0069b6c2 56
        push esi
        //0069b6c3 57
        push edi
        //0069b6c4 e897271200
        call meshCopyBytes
        //0069b6c9 83c40c
        add esp, 0ch
        //0069b6cc 33f6
        xor esi, esi
        //0069b6ce 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b6d1 85c0
        test eax, eax
        //0069b6d3 0f8e1dffffff
        jle mesh_69b5f6
        mesh_69b6d9:
        //0069b6d9 8b4508
        mov eax, dword ptr [ebp + 8]
        //0069b6dc 8b04b0
        mov eax, dword ptr [eax + esi*4]
        //0069b6df 3bc6
        cmp eax, esi
        //0069b6e1 743a
        je mesh_69b71d
        //0069b6e3 8b7d0c
        mov edi, dword ptr [ebp + 0ch]
        //0069b6e6 8d143e
        lea edx, [esi + edi]
        //0069b6e9 03d2
        add edx, edx
        //0069b6eb 03d2
        add edx, edx
        //0069b6ed 8d1c12
        lea ebx, [edx + edx]
        //0069b6f0 03da
        add ebx, edx
        //0069b6f2 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069b6f5 8b8a78010000
        mov ecx, dword ptr [edx + 0178h]
        //0069b6fb 03c0
        add eax, eax
        //0069b6fd 03c0
        add eax, eax
        //0069b6ff 8d1400
        lea edx, [eax + eax]
        //0069b702 03d0
        add edx, eax
        //0069b704 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0069b707 8b3c02
        mov edi, dword ptr [edx + eax]
        //0069b70a 893c0b
        mov dword ptr [ebx + ecx], edi
        //0069b70d 8b7c0204
        mov edi, dword ptr [edx + eax + 4]
        //0069b711 897c0b04
        mov dword ptr [ebx + ecx + 4], edi
        //0069b715 8b440208
        mov eax, dword ptr [edx + eax + 8]
        //0069b719 89440b08
        mov dword ptr [ebx + ecx + 8], eax
        mesh_69b71d:
        //0069b71d 46
        inc esi
        //0069b71e 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b721 3bf0
        cmp esi, eax
        //0069b723 7cb4
        jl mesh_69b6d9
        //0069b725 e9ccfeffff
        jmp mesh_69b5f6
        mesh_69b72a:
        //0069b72a 8b88d8010000
        mov ecx, dword ptr [eax + 01d8h]
        //0069b730 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0069b733 034d0c
        add ecx, dword ptr [ebp + 0ch]
        //0069b736 8b5dd8
        mov ebx, dword ptr [ebp - 028h]
        //0069b739 52
        push edx
        //0069b73a 51
        push ecx
        //0069b73b 53
        push ebx
        //0069b73c e81f271200
        call meshCopyBytes
        //0069b741 83c40c
        add esp, 0ch
        //0069b744 33d2
        xor edx, edx
        //0069b746 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b749 85c0
        test eax, eax
        //0069b74b 0f8e95feffff
        jle mesh_69b5e6
        mesh_69b751:
        //0069b751 8b4508
        mov eax, dword ptr [ebp + 8]
        //0069b754 8b0490
        mov eax, dword ptr [eax + edx*4]
        //0069b757 3bc2
        cmp eax, edx
        //0069b759 7419
        je mesh_69b774
        //0069b75b 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //0069b75e 0fb60408
        movzx eax, byte ptr [eax + ecx]
        //0069b762 8b5d0c
        mov ebx, dword ptr [ebp + 0ch]
        //0069b765 8d3c1a
        lea edi, [edx + ebx]
        //0069b768 8b75e4
        mov esi, dword ptr [ebp - 01ch]
        //0069b76b 8b8ed8010000
        mov ecx, dword ptr [esi + 01d8h]
        //0069b771 88040f
        mov byte ptr [edi + ecx], al
        mesh_69b774:
        //0069b774 42
        inc edx
        //0069b775 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b778 3bd0
        cmp edx, eax
        //0069b77a 7cd5
        jl mesh_69b751
        //0069b77c e965feffff
        jmp mesh_69b5e6
        mesh_69b781:
        //0069b781 33db
        xor ebx, ebx
        //0069b783 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b786 8bb8e4010000
        mov edi, dword ptr [eax + 01e4h]
        //0069b78c 85ff
        test edi, edi
        //0069b78e 0f8eb3000000
        jle mesh_69b847
        mesh_69b794:
        //0069b794 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b797 8bb0e8010000
        mov esi, dword ptr [eax + 01e8h]
        //0069b79d 8d141b
        lea edx, [ebx + ebx]
        //0069b7a0 03d2
        add edx, edx
        //0069b7a2 8d0cd2
        lea ecx, [edx + edx*8]
        //0069b7a5 837c310400
        cmp dword ptr [ecx + esi + 4], 0
        //0069b7aa 894de0
        mov dword ptr [ebp - 020h], ecx
        //0069b7ad 750a
        jne mesh_69b7b9
        mesh_69b7af:
        //0069b7af 43
        inc ebx
        //0069b7b0 3bdf
        cmp ebx, edi
        //0069b7b2 7ce0
        jl mesh_69b794
        //0069b7b4 e98e000000
        jmp mesh_69b847
        mesh_69b7b9:
        //0069b7b9 8bc1
        mov eax, ecx
        //0069b7bb 8b4c3008
        mov ecx, dword ptr [eax + esi + 8]
        //0069b7bf 8b55dc
        mov edx, dword ptr [ebp - 024h]
        //0069b7c2 034dd4
        add ecx, dword ptr [ebp - 02ch]
        //0069b7c5 8b75d8
        mov esi, dword ptr [ebp - 028h]
        //0069b7c8 52
        push edx
        //0069b7c9 51
        push ecx
        //0069b7ca 56
        push esi
        //0069b7cb e890261200
        call meshCopyBytes
        //0069b7d0 83c40c
        add esp, 0ch
        //0069b7d3 33d2
        xor edx, edx
        //0069b7d5 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b7d8 85c0
        test eax, eax
        //0069b7da 0f8e01030000
        jle mesh_69bae1
        mesh_69b7e0:
        //0069b7e0 8b4508
        mov eax, dword ptr [ebp + 8]
        //0069b7e3 8b0490
        mov eax, dword ptr [eax + edx*4]
        //0069b7e6 3bc2
        cmp eax, edx
        //0069b7e8 7447
        je mesh_69b831
        //0069b7ea 8955ec
        mov dword ptr [ebp - 014h], edx
        //0069b7ed 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        //0069b7f0 8bb9e8010000
        mov edi, dword ptr [ecx + 01e8h]
        //0069b7f6 8b4d0c
        mov ecx, dword ptr [ebp + 0ch]
        //0069b7f9 8d0c0a
        lea ecx, [edx + ecx]
        //0069b7fc 03c9
        add ecx, ecx
        //0069b7fe 03c9
        add ecx, ecx
        //0069b800 8d1409
        lea edx, [ecx + ecx]
        //0069b803 03d1
        add edx, ecx
        //0069b805 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        //0069b808 8b743908
        mov esi, dword ptr [ecx + edi + 8]
        //0069b80c 03c0
        add eax, eax
        //0069b80e 03c0
        add eax, eax
        //0069b810 8d0c00
        lea ecx, [eax + eax]
        //0069b813 03c8
        add ecx, eax
        //0069b815 8b45d8
        mov eax, dword ptr [ebp - 028h]
        //0069b818 8b3c01
        mov edi, dword ptr [ecx + eax]
        //0069b81b 893c32
        mov dword ptr [edx + esi], edi
        //0069b81e 8b7c0104
        mov edi, dword ptr [ecx + eax + 4]
        //0069b822 897c3204
        mov dword ptr [edx + esi + 4], edi
        //0069b826 8b440108
        mov eax, dword ptr [ecx + eax + 8]
        //0069b82a 89443208
        mov dword ptr [edx + esi + 8], eax
        //0069b82e 8b55ec
        mov edx, dword ptr [ebp - 014h]
        mesh_69b831:
        //0069b831 42
        inc edx
        //0069b832 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b835 3bd0
        cmp edx, eax
        //0069b837 7ca7
        jl mesh_69b7e0
        //0069b839 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b83c 8bb8e4010000
        mov edi, dword ptr [eax + 01e4h]
        //0069b842 e968ffffff
        jmp mesh_69b7af
        mesh_69b847:
        //0069b847 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //0069b84a e8ddc01000
        call meshDeleteMemory
        //0069b84f 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b852 8b5014
        mov edx, dword ptr [eax + 014h]
        //0069b855 3b90a4010000
        cmp edx, dword ptr [eax + 01a4h]
        //0069b85b 0f8595000000
        jne mesh_69b8f6
        //0069b861 8b0d386a9b00
        mov ecx, dword ptr [temporaryAllocator]
        //0069b867 8b11
        mov edx, dword ptr [ecx]
        //0069b869 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //0069b86c 50
        push eax
        //0069b86d ff5210
        call dword ptr [edx + 010h]
        //0069b870 8945d8
        mov dword ptr [ebp - 028h], eax
        //0069b873 85c0
        test eax, eax
        //0069b875 0f844b020000
        je mesh_69bac6
        //0069b87b 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b87e 8b90a8010000
        mov edx, dword ptr [eax + 01a8h]
        //0069b884 8b4dd4
        mov ecx, dword ptr [ebp - 02ch]
        //0069b887 8d340a
        lea esi, [edx + ecx]
        //0069b88a 8b5ddc
        mov ebx, dword ptr [ebp - 024h]
        //0069b88d 8b7dd8
        mov edi, dword ptr [ebp - 028h]
        //0069b890 53
        push ebx
        //0069b891 56
        push esi
        //0069b892 57
        push edi
        //0069b893 e8c8251200
        call meshCopyBytes
        //0069b898 83c40c
        add esp, 0ch
        //0069b89b 33c9
        xor ecx, ecx
        //0069b89d 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b8a0 85c0
        test eax, eax
        //0069b8a2 0f8e60010000
        jle mesh_69ba08
        mesh_69b8a8:
        //0069b8a8 8b4508
        mov eax, dword ptr [ebp + 8]
        //0069b8ab 8b1488
        mov edx, dword ptr [eax + ecx*4]
        //0069b8ae 3bd1
        cmp edx, ecx
        //0069b8b0 7437
        je mesh_69b8e9
        //0069b8b2 8b5d0c
        mov ebx, dword ptr [ebp + 0ch]
        //0069b8b5 8d3419
        lea esi, [ecx + ebx]
        //0069b8b8 03f6
        add esi, esi
        //0069b8ba 03f6
        add esi, esi
        //0069b8bc 8d1c36
        lea ebx, [esi + esi]
        //0069b8bf 03de
        add ebx, esi
        //0069b8c1 8b7de4
        mov edi, dword ptr [ebp - 01ch]
        //0069b8c4 8b87a8010000
        mov eax, dword ptr [edi + 01a8h]
        //0069b8ca 8d0418
        lea eax, [eax + ebx]
        //0069b8cd 03d2
        add edx, edx
        //0069b8cf 03d2
        add edx, edx
        //0069b8d1 8d1c12
        lea ebx, [edx + edx]
        //0069b8d4 03da
        add ebx, edx
        //0069b8d6 035dd8
        add ebx, dword ptr [ebp - 028h]
        //0069b8d9 8b13
        mov edx, dword ptr [ebx]
        //0069b8db 8910
        mov dword ptr [eax], edx
        //0069b8dd 8b5304
        mov edx, dword ptr [ebx + 4]
        //0069b8e0 895004
        mov dword ptr [eax + 4], edx
        //0069b8e3 8b5308
        mov edx, dword ptr [ebx + 8]
        //0069b8e6 895008
        mov dword ptr [eax + 8], edx
        mesh_69b8e9:
        //0069b8e9 41
        inc ecx
        //0069b8ea 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b8ed 3bc8
        cmp ecx, eax
        //0069b8ef 7cb7
        jl mesh_69b8a8
        //0069b8f1 e912010000
        jmp mesh_69ba08
        mesh_69b8f6:
        //0069b8f6 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b8f9 3bc2
        cmp eax, edx
        //0069b8fb 0f85e9000000
        jne mesh_69b9ea
        //0069b901 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069b904 83b89401000000
        cmp dword ptr [eax + 0194h], 0
        //0069b90b 0f84d9000000
        je mesh_69b9ea
        //0069b911 8b15286a9b00
        mov edx, dword ptr [defaultAllocator]
        //0069b917 33c0
        xor eax, eax
        //0069b919 8945c0
        mov dword ptr [ebp - 040h], eax
        //0069b91c 8945bc
        mov dword ptr [ebp - 044h], eax
        //0069b91f 8945b8
        mov dword ptr [ebp - 048h], eax
        //0069b922 8955c4
        mov dword ptr [ebp - 03ch], edx
        //0069b925 c745b401000000
        mov dword ptr [ebp - 04ch], 1
        //0069b92c c745fc00000000
        mov dword ptr [ebp - 4], 0
        //0069b933 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069b936 3b45b8
        cmp eax, dword ptr [ebp - 048h]
        //0069b939 7f08
        jg mesh_69b943
        //0069b93b 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069b93e 8945bc
        mov dword ptr [ebp - 044h], eax
        //0069b941 eb34
        jmp mesh_69b977
        mesh_69b943:
        //0069b943 8b75c4
        mov esi, dword ptr [ebp - 03ch]
        //0069b946 8d1400
        lea edx, [eax + eax]
        //0069b949 03d2
        add edx, edx
        //0069b94b 8b1e
        mov ebx, dword ptr [esi]
        //0069b94d 8bce
        mov ecx, esi
        //0069b94f 52
        push edx
        //0069b950 ff75c0
        push dword ptr [ebp - 040h]
        //0069b953 ff5320
        call dword ptr [ebx + 020h]
        //0069b956 8bd8
        mov ebx, eax
        //0069b958 8b16
        mov edx, dword ptr [esi]
        //0069b95a 8bce
        mov ecx, esi
        //0069b95c 53
        push ebx
        //0069b95d ff5208
        call dword ptr [edx + 8]
        //0069b960 85db
        test ebx, ebx
        //0069b962 0f8447010000
        je mesh_69baaf
        //0069b968 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0069b96b c1e802
        shr eax, 2
        //0069b96e 8955bc
        mov dword ptr [ebp - 044h], edx
        //0069b971 8945b8
        mov dword ptr [ebp - 048h], eax
        //0069b974 895dc0
        mov dword ptr [ebp - 040h], ebx
        mesh_69b977:
        //0069b977 33d2
        xor edx, edx
        //0069b979 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //0069b97c 85c9
        test ecx, ecx
        //0069b97e 8955dc
        mov dword ptr [ebp - 024h], edx
        //0069b981 0f8eb6000000
        jle mesh_69ba3d
        //0069b987 8bd1
        mov edx, ecx
        //0069b989 83fa06
        cmp edx, 6
        //0069b98c 0f8c8c000000
        jl mesh_69ba1e
        //0069b992 8d4afa
        lea ecx, [edx - 6]
        //0069b995 894dd4
        mov dword ptr [ebp - 02ch], ecx
        mesh_69b998:
        //0069b998 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //0069b99b 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069b99e 8b348a
        mov esi, dword ptr [edx + ecx*4]
        //0069b9a1 890cb3
        mov dword ptr [ebx + esi*4], ecx
        //0069b9a4 8d4101
        lea eax, [ecx + 1]
        //0069b9a7 8b7c8a04
        mov edi, dword ptr [edx + ecx*4 + 4]
        //0069b9ab 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069b9ae 8904bb
        mov dword ptr [ebx + edi*4], eax
        //0069b9b1 8d4102
        lea eax, [ecx + 2]
        //0069b9b4 8b748a08
        mov esi, dword ptr [edx + ecx*4 + 8]
        //0069b9b8 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069b9bb 8904b3
        mov dword ptr [ebx + esi*4], eax
        //0069b9be 8d4103
        lea eax, [ecx + 3]
        //0069b9c1 8b748a0c
        mov esi, dword ptr [edx + ecx*4 + 0ch]
        //0069b9c5 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069b9c8 8904b3
        mov dword ptr [ebx + esi*4], eax
        //0069b9cb 8d4104
        lea eax, [ecx + 4]
        //0069b9ce 8b5c8a10
        mov ebx, dword ptr [edx + ecx*4 + 010h]
        //0069b9d2 8b55c0
        mov edx, dword ptr [ebp - 040h]
        //0069b9d5 89049a
        mov dword ptr [edx + ebx*4], eax
        //0069b9d8 83c105
        add ecx, 5
        //0069b9db 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //0069b9de 894ddc
        mov dword ptr [ebp - 024h], ecx
        //0069b9e1 3bc8
        cmp ecx, eax
        //0069b9e3 7f36
        jg mesh_69ba1b
        //0069b9e5 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069b9e8 ebae
        jmp mesh_69b998
        mesh_69b9ea:
        //0069b9ea b801000000
        mov eax, 1
        //0069b9ef 8b7dc8
        mov edi, dword ptr [ebp - 038h]
        //0069b9f2 8b75cc
        mov esi, dword ptr [ebp - 034h]
        //0069b9f5 8b5dd0
        mov ebx, dword ptr [ebp - 030h]
        //0069b9f8 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0069b9fb 64890d00000000
        mov dword ptr fs:[0], ecx
        //0069ba02 8be5
        mov esp, ebp
        //0069ba04 5d
        pop ebp
        //0069ba05 c20c00
        ret 0ch
        mesh_69ba08:
        //0069ba08 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //0069ba0b e81cbf1000
        call meshDeleteMemory
        //0069ba10 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069ba13 8b5014
        mov edx, dword ptr [eax + 014h]
        //0069ba16 e9dbfeffff
        jmp mesh_69b8f6
        mesh_69ba1b:
        //0069ba1b 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        mesh_69ba1e:
        //0069ba1e 8b75dc
        mov esi, dword ptr [ebp - 024h]
        //0069ba21 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069ba24 8b0cb2
        mov ecx, dword ptr [edx + esi*4]
        //0069ba27 89348b
        mov dword ptr [ebx + ecx*4], esi
        //0069ba2a 46
        inc esi
        //0069ba2b 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069ba2e 8975dc
        mov dword ptr [ebp - 024h], esi
        //0069ba31 3bf0
        cmp esi, eax
        //0069ba33 7d05
        jge mesh_69ba3a
        //0069ba35 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069ba38 ebe4
        jmp mesh_69ba1e
        mesh_69ba3a:
        //0069ba3a 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        mesh_69ba3d:
        //0069ba3d 33c0
        xor eax, eax
        //0069ba3f 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069ba42 8bba94010000
        mov edi, dword ptr [edx + 0194h]
        //0069ba48 85ff
        test edi, edi
        //0069ba4a 7e46
        jle mesh_69ba92
        mesh_69ba4c:
        //0069ba4c 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069ba4f 8bb298010000
        mov esi, dword ptr [edx + 0198h]
        //0069ba55 8b3486
        mov esi, dword ptr [esi + eax*4]
        //0069ba58 8b9288010000
        mov edx, dword ptr [edx + 0188h]
        //0069ba5e 8b0cb2
        mov ecx, dword ptr [edx + esi*4]
        //0069ba61 46
        inc esi
        //0069ba62 85c9
        test ecx, ecx
        //0069ba64 7427
        je mesh_69ba8d
        mesh_69ba66:
        //0069ba66 8b3cb2
        mov edi, dword ptr [edx + esi*4]
        //0069ba69 8b1cbb
        mov ebx, dword ptr [ebx + edi*4]
        //0069ba6c 891cb2
        mov dword ptr [edx + esi*4], ebx
        //0069ba6f 46
        inc esi
        //0069ba70 49
        dec ecx
        //0069ba71 740e
        je mesh_69ba81
        //0069ba73 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        //0069ba76 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069ba79 8b9288010000
        mov edx, dword ptr [edx + 0188h]
        //0069ba7f ebe5
        jmp mesh_69ba66
        mesh_69ba81:
        //0069ba81 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069ba84 8bba94010000
        mov edi, dword ptr [edx + 0194h]
        //0069ba8a 8b5dc0
        mov ebx, dword ptr [ebp - 040h]
        mesh_69ba8d:
        //0069ba8d 40
        inc eax
        //0069ba8e 3bc7
        cmp eax, edi
        //0069ba90 7cba
        jl mesh_69ba4c
        mesh_69ba92:
        //0069ba92 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0069ba99 85db
        test ebx, ebx
        //0069ba9b 0f8449ffffff
        je mesh_69b9ea
        //0069baa1 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        //0069baa4 8b11
        mov edx, dword ptr [ecx]
        //0069baa6 53
        push ebx
        //0069baa7 ff5224
        call dword ptr [edx + 024h]
        //0069baaa e93bffffff
        jmp mesh_69b9ea
        mesh_69baaf:
        //0069baaf c745b400000000
        mov dword ptr [ebp - 04ch], 0
        //0069bab6 8b45c0
        mov eax, dword ptr [ebp - 040h]
        //0069bab9 85c0
        test eax, eax
        //0069babb 7409
        je mesh_69bac6
        //0069babd 8b4dc4
        mov ecx, dword ptr [ebp - 03ch]
        //0069bac0 8b11
        mov edx, dword ptr [ecx]
        //0069bac2 50
        push eax
        //0069bac3 ff5224
        call dword ptr [edx + 024h]
        mesh_69bac6:
        //0069bac6 33c0
        xor eax, eax
        //0069bac8 8b7dc8
        mov edi, dword ptr [ebp - 038h]
        //0069bacb 8b75cc
        mov esi, dword ptr [ebp - 034h]
        //0069bace 8b5dd0
        mov ebx, dword ptr [ebp - 030h]
        //0069bad1 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0069bad4 64890d00000000
        mov dword ptr fs:[0], ecx
        //0069badb 8be5
        mov esp, ebp
        //0069badd 5d
        pop ebp
        //0069bade c20c00
        ret 0ch
        mesh_69bae1:
        //0069bae1 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069bae4 8bb8e4010000
        mov edi, dword ptr [eax + 01e4h]
        //0069baea e9c0fcffff
        jmp mesh_69b7af
        mesh_69baef:
        //0069baef 8bc1
        mov eax, ecx
        //0069baf1 8b5014
        mov edx, dword ptr [eax + 014h]
        //0069baf4 2b550c
        sub edx, dword ptr [ebp + 0ch]
        //0069baf7 8955e8
        mov dword ptr [ebp - 018h], edx
        //0069bafa e905faffff
        jmp mesh_69b504
    }
}
__declspec(naked) void meshNative0069e060() {
    __asm {
        //0069e060 57
        push edi
        //0069e061 56
        push esi
        //0069e062 55
        push ebp
        //0069e063 83ec18
        sub esp, 018h
        //0069e066 8bc2
        mov eax, edx
        //0069e068 8b742428
        mov esi, dword ptr [esp + 028h]
        //0069e06c 8b7c242c
        mov edi, dword ptr [esp + 02ch]
        //0069e070 8b542434
        mov edx, dword ptr [esp + 034h]
        //0069e074 8b6c2440
        mov ebp, dword ptr [esp + 040h]
        //0069e078 d906
        fld dword ptr [esi]
        //0069e07a d820
        fsub dword ptr [eax]
        //0069e07c d91424
        fst dword ptr [esp]
        //0069e07f d94604
        fld dword ptr [esi + 4]
        //0069e082 d86004
        fsub dword ptr [eax + 4]
        //0069e085 d9542404
        fst dword ptr [esp + 4]
        //0069e089 d94608
        fld dword ptr [esi + 8]
        //0069e08c 8b742430
        mov esi, dword ptr [esp + 030h]
        //0069e090 d86008
        fsub dword ptr [eax + 8]
        //0069e093 d9542408
        fst dword ptr [esp + 8]
        //0069e097 d907
        fld dword ptr [edi]
        //0069e099 d820
        fsub dword ptr [eax]
        //0069e09b d94704
        fld dword ptr [edi + 4]
        //0069e09e d86004
        fsub dword ptr [eax + 4]
        //0069e0a1 d954240c
        fst dword ptr [esp + 0ch]
        //0069e0a5 d94708
        fld dword ptr [edi + 8]
        //0069e0a8 d86008
        fsub dword ptr [eax + 8]
        //0069e0ab d902
        fld dword ptr [edx]
        //0069e0ad 8b442438
        mov eax, dword ptr [esp + 038h]
        //0069e0b1 d826
        fsub dword ptr [esi]
        //0069e0b3 d95c2410
        fstp dword ptr [esp + 010h]
        //0069e0b7 d94204
        fld dword ptr [edx + 4]
        //0069e0ba 8b54243c
        mov edx, dword ptr [esp + 03ch]
        //0069e0be d86604
        fsub dword ptr [esi + 4]
        //0069e0c1 dcca
        fmul st(2), st(0)
        //0069e0c3 d900
        fld dword ptr [eax]
        //0069e0c5 d826
        fsub dword ptr [esi]
        //0069e0c7 d95c2414
        fstp dword ptr [esp + 014h]
        //0069e0cb d94004
        fld dword ptr [eax + 4]
        //0069e0ce d86604
        fsub dword ptr [esi + 4]
        //0069e0d1 dccf
        fmul st(7), st(0)
        //0069e0d3 dcce
        fmul st(6), st(0)
        //0069e0d5 decd
        fmulp st(5), st(0)
        //0069e0d7 d9c3
        fld st(3)
        //0069e0d9 d8c9
        fmul st(0), st(1)
        //0069e0db d9c9
        fxch st(1)
        //0069e0dd d8ca
        fmul st(0), st(2)
        //0069e0df d9c9
        fxch st(1)
        //0069e0e1 deef
        fsubp st(7), st(0)
        //0069e0e3 d9ca
        fxch st(2)
        //0069e0e5 deed
        fsubp st(5), st(0)
        //0069e0e7 d9c9
        fxch st(1)
        //0069e0e9 deeb
        fsubp st(3), st(0)
        //0069e0eb d9cc
        fxch st(4)
        //0069e0ed d91a
        fstp dword ptr [edx]
        //0069e0ef d9ca
        fxch st(2)
        //0069e0f1 d95a04
        fstp dword ptr [edx + 4]
        //0069e0f4 d95a08
        fstp dword ptr [edx + 8]
        //0069e0f7 d9442410
        fld dword ptr [esp + 010h]
        //0069e0fb dcc9
        fmul st(1), st(0)
        //0069e0fd dcca
        fmul st(2), st(0)
        //0069e0ff d944240c
        fld dword ptr [esp + 0ch]
        //0069e103 dec9
        fmulp st(1), st(0)
        //0069e105 d90424
        fld dword ptr [esp]
        //0069e108 d9442414
        fld dword ptr [esp + 014h]
        //0069e10c dcc9
        fmul st(1), st(0)
        //0069e10e d9c9
        fxch st(1)
        //0069e110 deeb
        fsubp st(3), st(0)
        //0069e112 d9442404
        fld dword ptr [esp + 4]
        //0069e116 d8c9
        fmul st(0), st(1)
        //0069e118 deea
        fsubp st(2), st(0)
        //0069e11a d9442408
        fld dword ptr [esp + 8]
        //0069e11e dec9
        fmulp st(1), st(0)
        //0069e120 deeb
        fsubp st(3), st(0)
        //0069e122 d9c9
        fxch st(1)
        //0069e124 d95d00
        fstp dword ptr [ebp]
        //0069e127 d95d04
        fstp dword ptr [ebp + 4]
        //0069e12a d95d08
        fstp dword ptr [ebp + 8]
        //0069e12d d902
        fld dword ptr [edx]
        //0069e12f d94204
        fld dword ptr [edx + 4]
        //0069e132 d9c1
        fld st(1)
        //0069e134 d8c8
        fmul st(0), st(0)
        //0069e136 d94208
        fld dword ptr [edx + 8]
        //0069e139 d9c2
        fld st(2)
        //0069e13b d8c8
        fmul st(0), st(0)
        //0069e13d dec2
        faddp st(2), st(0)
        //0069e13f d9c0
        fld st(0)
        //0069e141 d8c8
        fmul st(0), st(0)
        //0069e143 dec2
        faddp st(2), st(0)
        //0069e145 d9c9
        fxch st(1)
        //0069e147 d9fa
        fsqrt
        //0069e149 d815f0439000
        fcom dword ptr [offset meshData009043f0]
        //0069e14f dfe0
        fnstsw ax
        //0069e151 9e
        sahf
        //0069e152 0f8415010000
        je mesh_69e26d
        //0069e158 dcfb
        fdiv st(3), st(0)
        //0069e15a dcfa
        fdiv st(2), st(0)
        //0069e15c def9
        fdivp st(1), st(0)
        //0069e15e d9ca
        fxch st(2)
        //0069e160 d91a
        fstp dword ptr [edx]
        //0069e162 d95a04
        fstp dword ptr [edx + 4]
        //0069e165 d95a08
        fstp dword ptr [edx + 8]
        mesh_69e168:
        //0069e168 d94500
        fld dword ptr [ebp]
        //0069e16b d9c0
        fld st(0)
        //0069e16d d8c8
        fmul st(0), st(0)
        //0069e16f d94504
        fld dword ptr [ebp + 4]
        //0069e172 d9c0
        fld st(0)
        //0069e174 d8c8
        fmul st(0), st(0)
        //0069e176 d94508
        fld dword ptr [ebp + 8]
        //0069e179 d9c9
        fxch st(1)
        //0069e17b dec3
        faddp st(3), st(0)
        //0069e17d d9c0
        fld st(0)
        //0069e17f d8c8
        fmul st(0), st(0)
        //0069e181 dec3
        faddp st(3), st(0)
        //0069e183 d9ca
        fxch st(2)
        //0069e185 d9fa
        fsqrt
        //0069e187 d815f0439000
        fcom dword ptr [offset meshData009043f0]
        //0069e18d dfe0
        fnstsw ax
        //0069e18f 9e
        sahf
        //0069e190 0f84a7000000
        je mesh_69e23d
        //0069e196 dcfb
        fdiv st(3), st(0)
        //0069e198 dcf9
        fdiv st(1), st(0)
        //0069e19a defa
        fdivp st(2), st(0)
        //0069e19c d9ca
        fxch st(2)
        //0069e19e d95500
        fst dword ptr [ebp]
        //0069e1a1 d9ca
        fxch st(2)
        //0069e1a3 d95504
        fst dword ptr [ebp + 4]
        //0069e1a6 d9c9
        fxch st(1)
        //0069e1a8 d95508
        fst dword ptr [ebp + 8]
        mesh_69e1ab:
        //0069e1ab d94204
        fld dword ptr [edx + 4]
        //0069e1ae d9c1
        fld st(1)
        //0069e1b0 d8c9
        fmul st(0), st(1)
        //0069e1b2 d94208
        fld dword ptr [edx + 8]
        //0069e1b5 d9c4
        fld st(4)
        //0069e1b7 d9e0
        fchs
        //0069e1b9 d8c9
        fmul st(0), st(1)
        //0069e1bb dec2
        faddp st(2), st(0)
        //0069e1bd d9c5
        fld st(5)
        //0069e1bf d902
        fld dword ptr [edx]
        //0069e1c1 d9c9
        fxch st(1)
        //0069e1c3 d8ca
        fmul st(0), st(2)
        //0069e1c5 d9cd
        fxch st(5)
        //0069e1c7 d9e0
        fchs
        //0069e1c9 d8c9
        fmul st(0), st(1)
        //0069e1cb dec5
        faddp st(5), st(0)
        //0069e1cd dccd
        fmul st(5), st(0)
        //0069e1cf d9ce
        fxch st(6)
        //0069e1d1 d9e0
        fchs
        //0069e1d3 d8cb
        fmul st(0), st(3)
        //0069e1d5 dec5
        faddp st(5), st(0)
        //0069e1d7 d9c9
        fxch st(1)
        //0069e1d9 d809
        fmul dword ptr [ecx]
        //0069e1db d9cb
        fxch st(3)
        //0069e1dd d84904
        fmul dword ptr [ecx + 4]
        //0069e1e0 dec3
        faddp st(3), st(0)
        //0069e1e2 d9cb
        fxch st(3)
        //0069e1e4 d84908
        fmul dword ptr [ecx + 8]
        //0069e1e7 dec2
        faddp st(2), st(0)
        //0069e1e9 d9c9
        fxch st(1)
        //0069e1eb d81df0439000
        fcomp dword ptr [offset meshData009043f0]
        //0069e1f1 dfe0
        fnstsw ax
        //0069e1f3 9e
        sahf
        //0069e1f4 7338
        jae mesh_69e22e
        //0069e1f6 d9ca
        fxch st(2)
        //0069e1f8 d9e0
        fchs
        //0069e1fa d9ca
        fxch st(2)
        //0069e1fc d9e0
        fchs
        //0069e1fe d9c9
        fxch st(1)
        //0069e200 d9e0
        fchs
        //0069e202 d9ca
        fxch st(2)
        //0069e204 d912
        fst dword ptr [edx]
        //0069e206 d9c9
        fxch st(1)
        //0069e208 d95a04
        fstp dword ptr [edx + 4]
        //0069e20b d9c9
        fxch st(1)
        //0069e20d d95a08
        fstp dword ptr [edx + 8]
        //0069e210 d94500
        fld dword ptr [ebp]
        //0069e213 d9e0
        fchs
        //0069e215 d94504
        fld dword ptr [ebp + 4]
        //0069e218 d9e0
        fchs
        //0069e21a d94508
        fld dword ptr [ebp + 8]
        //0069e21d d9e0
        fchs
        //0069e21f d9ca
        fxch st(2)
        //0069e221 d95d00
        fstp dword ptr [ebp]
        //0069e224 d95504
        fst dword ptr [ebp + 4]
        //0069e227 d9c9
        fxch st(1)
        //0069e229 d95508
        fst dword ptr [ebp + 8]
        //0069e22c d9c9
        fxch st(1)
        mesh_69e22e:
        //0069e22e ddda
        fstp st(2)
        //0069e230 ddd8
        fstp st(0)
        //0069e232 ddd8
        fstp st(0)
        //0069e234 83c418
        add esp, 018h
        //0069e237 5d
        pop ebp
        //0069e238 5e
        pop esi
        //0069e239 5f
        pop edi
        //0069e23a c21c00
        ret 01ch
        mesh_69e23d:
        //0069e23d ddd8
        fstp st(0)
        //0069e23f ddd9
        fstp st(1)
        //0069e241 ddd9
        fstp st(1)
        //0069e243 ddd8
        fstp st(0)
        //0069e245 d905f0439000
        fld dword ptr [offset meshData009043f0]
        //0069e24b 33c0
        xor eax, eax
        //0069e24d 33f6
        xor esi, esi
        //0069e24f 894508
        mov dword ptr [ebp + 8], eax
        //0069e252 33ff
        xor edi, edi
        //0069e254 d905f0439000
        fld dword ptr [offset meshData009043f0]
        //0069e25a 897504
        mov dword ptr [ebp + 4], esi
        //0069e25d d905f0439000
        fld dword ptr [offset meshData009043f0]
        //0069e263 897d00
        mov dword ptr [ebp], edi
        //0069e266 d9ca
        fxch st(2)
        //0069e268 e93effffff
        jmp mesh_69e1ab
        mesh_69e26d:
        //0069e26d dddb
        fstp st(3)
        //0069e26f ddd9
        fstp st(1)
        //0069e271 ddd9
        fstp st(1)
        //0069e273 ddd8
        fstp st(0)
        //0069e275 33c0
        xor eax, eax
        //0069e277 33f6
        xor esi, esi
        //0069e279 33ff
        xor edi, edi
        //0069e27b 894208
        mov dword ptr [edx + 8], eax
        //0069e27e 897204
        mov dword ptr [edx + 4], esi
        //0069e281 893a
        mov dword ptr [edx], edi
        //0069e283 e9e0feffff
        jmp mesh_69e168
    }
}
__declspec(naked) void meshNative0069e288() {
    __asm {
        //0069e288 55
        push ebp
        //0069e289 8bec
        mov ebp, esp
        //0069e28b 6aff
        push -1
        //0069e28d 68724f8d00
        push offset lrcShaderMeshHandler0069e288
        //0069e292 64a100000000
        mov eax, dword ptr fs:[0]
        //0069e298 50
        push eax
        //0069e299 64892500000000
        mov dword ptr fs:[0], esp
        //0069e2a0 83ec28
        sub esp, 028h
        //0069e2a3 8965f0
        mov dword ptr [ebp - 010h], esp
        //0069e2a6 897dd0
        mov dword ptr [ebp - 030h], edi
        //0069e2a9 8975d4
        mov dword ptr [ebp - 02ch], esi
        //0069e2ac 895dd8
        mov dword ptr [ebp - 028h], ebx
        //0069e2af 8bd1
        mov edx, ecx
        //0069e2b1 8b5d0c
        mov ebx, dword ptr [ebp + 0ch]
        //0069e2b4 8955e8
        mov dword ptr [ebp - 018h], edx
        //0069e2b7 33c9
        xor ecx, ecx
        //0069e2b9 8d82e0010000
        lea eax, [edx + 01e0h]
        //0069e2bf 8945e4
        mov dword ptr [ebp - 01ch], eax
        //0069e2c2 8b82e4010000
        mov eax, dword ptr [edx + 01e4h]
        //0069e2c8 85c0
        test eax, eax
        //0069e2ca 8945ec
        mov dword ptr [ebp - 014h], eax
        //0069e2cd 7e2d
        jle mesh_69e2fc
        //0069e2cf 8bc2
        mov eax, edx
        //0069e2d1 8b90e8010000
        mov edx, dword ptr [eax + 01e8h]
        mesh_69e2d7:
        //0069e2d7 8d0409
        lea eax, [ecx + ecx]
        //0069e2da 03c0
        add eax, eax
        //0069e2dc 8d04c0
        lea eax, [eax + eax*8]
        //0069e2df 0fb6741022
        movzx esi, byte ptr [eax + edx + 022h]
        //0069e2e4 3bf3
        cmp esi, ebx
        //0069e2e6 750c
        jne mesh_69e2f4
        //0069e2e8 0fb6741023
        movzx esi, byte ptr [eax + edx + 023h]
        //0069e2ed 8b4510
        mov eax, dword ptr [ebp + 010h]
        //0069e2f0 3bf0
        cmp esi, eax
        //0069e2f2 740d
        je mesh_69e301
        mesh_69e2f4:
        //0069e2f4 41
        inc ecx
        //0069e2f5 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0069e2f8 3bc8
        cmp ecx, eax
        //0069e2fa 7cdb
        jl mesh_69e2d7
        mesh_69e2fc:
        //0069e2fc b9ffffffff
        mov ecx, 0ffffffffh
        mesh_69e301:
        //0069e301 85c9
        test ecx, ecx
        //0069e303 7c1e
        jl mesh_69e323
        //0069e305 b8ffffffff
        mov eax, 0ffffffffh
        //0069e30a 8b7dd0
        mov edi, dword ptr [ebp - 030h]
        //0069e30d 8b75d4
        mov esi, dword ptr [ebp - 02ch]
        //0069e310 8b5dd8
        mov ebx, dword ptr [ebp - 028h]
        //0069e313 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0069e316 64890d00000000
        mov dword ptr fs:[0], ecx
        //0069e31d 8be5
        mov esp, ebp
        //0069e31f 5d
        pop ebp
        //0069e320 c20c00
        ret 0ch
        mesh_69e323:
        //0069e323 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0069e326 8d4001
        lea eax, [eax + 1]
        //0069e329 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0069e32c 8b92e0010000
        mov edx, dword ptr [edx + 01e0h]
        //0069e332 3bc2
        cmp eax, edx
        //0069e334 7f0b
        jg mesh_69e341
        //0069e336 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0069e339 8982e4010000
        mov dword ptr [edx + 01e4h], eax
        //0069e33f eb73
        jmp mesh_69e3b4
        mesh_69e341:
        //0069e341 83c208
        add edx, 8
        //0069e344 3bc2
        cmp eax, edx
        //0069e346 7f02
        jg mesh_69e34a
        //0069e348 8bc2
        mov eax, edx
        mesh_69e34a:
        //0069e34a 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0069e34d 8bb2ec010000
        mov esi, dword ptr [edx + 01ech]
        //0069e353 8bbae8010000
        mov edi, dword ptr [edx + 01e8h]
        //0069e359 03c0
        add eax, eax
        //0069e35b 03c0
        add eax, eax
        //0069e35d 897de0
        mov dword ptr [ebp - 020h], edi
        //0069e360 8d04c0
        lea eax, [eax + eax*8]
        //0069e363 8b16
        mov edx, dword ptr [esi]
        //0069e365 50
        push eax
        //0069e366 8bce
        mov ecx, esi
        //0069e368 57
        push edi
        //0069e369 ff521c
        call dword ptr [edx + 01ch]
        //0069e36c 8945dc
        mov dword ptr [ebp - 024h], eax
        //0069e36f 8b16
        mov edx, dword ptr [esi]
        //0069e371 8bc7
        mov eax, edi
        //0069e373 8bce
        mov ecx, esi
        //0069e375 50
        push eax
        //0069e376 ff5208
        call dword ptr [edx + 8]
        //0069e379 8bd0
        mov edx, eax
        //0069e37b 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //0069e37e 0fb6c9
        movzx ecx, cl
        //0069e381 85c9
        test ecx, ecx
        //0069e383 0f844c030000
        je mesh_69e6d5
        //0069e389 8b75e8
        mov esi, dword ptr [ebp - 018h]
        //0069e38c 8bbee4010000
        mov edi, dword ptr [esi + 01e4h]
        //0069e392 b8398ee338
        mov eax, 038e38e39h
        //0069e397 f7e2
        mul edx
        //0069e399 c1ea03
        shr edx, 3
        //0069e39c 897dec
        mov dword ptr [ebp - 014h], edi
        //0069e39f 8996e0010000
        mov dword ptr [esi + 01e0h], edx
        //0069e3a5 898ee8010000
        mov dword ptr [esi + 01e8h], ecx
        //0069e3ab 8d4f01
        lea ecx, [edi + 1]
        //0069e3ae 898ee4010000
        mov dword ptr [esi + 01e4h], ecx
        mesh_69e3b4:
        //0069e3b4 8b75ec
        mov esi, dword ptr [ebp - 014h]
        //0069e3b7 8d4601
        lea eax, [esi + 1]
        //0069e3ba 8945e0
        mov dword ptr [ebp - 020h], eax
        //0069e3bd 3bf0
        cmp esi, eax
        //0069e3bf 7d60
        jge mesh_69e421
        mesh_69e3c1:
        //0069e3c1 8d0c36
        lea ecx, [esi + esi]
        //0069e3c4 03c9
        add ecx, ecx
        //0069e3c6 8d0cc9
        lea ecx, [ecx + ecx*8]
        //0069e3c9 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069e3cc 8b90e8010000
        mov edx, dword ptr [eax + 01e8h]
        //0069e3d2 8955e4
        mov dword ptr [ebp - 01ch], edx
        //0069e3d5 03d1
        add edx, ecx
        //0069e3d7 7440
        je mesh_69e419
        //0069e3d9 8b3d286a9b00
        mov edi, dword ptr [defaultAllocator]
        //0069e3df 33c0
        xor eax, eax
        //0069e3e1 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069e3e4 89440a08
        mov dword ptr [edx + ecx + 8], eax
        //0069e3e8 89440a04
        mov dword ptr [edx + ecx + 4], eax
        //0069e3ec 89040a
        mov dword ptr [edx + ecx], eax
        //0069e3ef 897c0a0c
        mov dword ptr [edx + ecx + 0ch], edi
        //0069e3f3 8b3d286a9b00
        mov edi, dword ptr [defaultAllocator]
        //0069e3f9 89440a18
        mov dword ptr [edx + ecx + 018h], eax
        //0069e3fd 89440a14
        mov dword ptr [edx + ecx + 014h], eax
        //0069e401 89440a10
        mov dword ptr [edx + ecx + 010h], eax
        //0069e405 897c0a1c
        mov dword ptr [edx + ecx + 01ch], edi
        //0069e409 88440a20
        mov byte ptr [edx + ecx + 020h], al
        //0069e40d 88440a21
        mov byte ptr [edx + ecx + 021h], al
        //0069e411 88440a23
        mov byte ptr [edx + ecx + 023h], al
        //0069e415 88440a22
        mov byte ptr [edx + ecx + 022h], al
        mesh_69e419:
        //0069e419 46
        inc esi
        //0069e41a 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //0069e41d 3bf0
        cmp esi, eax
        //0069e41f 7ca0
        jl mesh_69e3c1
        mesh_69e421:
        //0069e421 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0069e424 85c0
        test eax, eax
        //0069e426 0f8c5e010000
        jl mesh_69e58a
        //0069e42c 8bf0
        mov esi, eax
        //0069e42e 8d3c36
        lea edi, [esi + esi]
        //0069e431 03ff
        add edi, edi
        //0069e433 8d0cff
        lea ecx, [edi + edi*8]
        //0069e436 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069e439 8b80e8010000
        mov eax, dword ptr [eax + 01e8h]
        //0069e43f 894de4
        mov dword ptr [ebp - 01ch], ecx
        //0069e442 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069e445 8945e0
        mov dword ptr [ebp - 020h], eax
        //0069e448 88540120
        mov byte ptr [ecx + eax + 020h], dl
        //0069e44c 8b4508
        mov eax, dword ptr [ebp + 8]
        //0069e44f 83f801
        cmp eax, 1
        //0069e452 0f8469020000
        je mesh_69e6c1
        //0069e458 8b4508
        mov eax, dword ptr [ebp + 8]
        //0069e45b 83f802
        cmp eax, 2
        //0069e45e 0f8449020000
        je mesh_69e6ad
        //0069e464 8b4508
        mov eax, dword ptr [ebp + 8]
        //0069e467 83f803
        cmp eax, 3
        //0069e46a 0f8429020000
        je mesh_69e699
        //0069e470 8b4508
        mov eax, dword ptr [ebp + 8]
        //0069e473 83f804
        cmp eax, 4
        //0069e476 743a
        je mesh_69e4b2
        //0069e478 8b4508
        mov eax, dword ptr [ebp + 8]
        //0069e47b 83f805
        cmp eax, 5
        //0069e47e 7511
        jne mesh_69e491
        //0069e480 b804000000
        mov eax, 4
        //0069e485 8bd1
        mov edx, ecx
        //0069e487 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        //0069e48a c6440a2104
        mov byte ptr [edx + ecx + 021h], 4
        //0069e48f eb30
        jmp mesh_69e4c1
        mesh_69e491:
        //0069e491 33c0
        xor eax, eax
        //0069e493 8b5508
        mov edx, dword ptr [ebp + 8]
        //0069e496 85d2
        test edx, edx
        //0069e498 750c
        jne mesh_69e4a6
        //0069e49a 8bd1
        mov edx, ecx
        //0069e49c 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        //0069e49f c6440a2100
        mov byte ptr [edx + ecx + 021h], 0
        //0069e4a4 eb1b
        jmp mesh_69e4c1
        mesh_69e4a6:
        //0069e4a6 8bd1
        mov edx, ecx
        //0069e4a8 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        //0069e4ab c6440a2100
        mov byte ptr [edx + ecx + 021h], 0
        //0069e4b0 eb0f
        jmp mesh_69e4c1
        mesh_69e4b2:
        //0069e4b2 b810000000
        mov eax, 010h
        //0069e4b7 8bd1
        mov edx, ecx
        //0069e4b9 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        //0069e4bc c6440a2110
        mov byte ptr [edx + ecx + 021h], 010h
        mesh_69e4c1:
        //0069e4c1 85c0
        test eax, eax
        //0069e4c3 744e
        je mesh_69e513
        //0069e4c5 8bc2
        mov eax, edx
        //0069e4c7 8bd1
        mov edx, ecx
        //0069e4c9 837c101000
        cmp dword ptr [eax + edx + 010h], 0
        //0069e4ce 7c0b
        jl mesh_69e4db
        //0069e4d0 33c0
        xor eax, eax
        //0069e4d2 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069e4d5 89440a14
        mov dword ptr [edx + ecx + 014h], eax
        //0069e4d9 eb38
        jmp mesh_69e513
        mesh_69e4db:
        //0069e4db 8b4c101c
        mov ecx, dword ptr [eax + edx + 01ch]
        //0069e4df 894ddc
        mov dword ptr [ebp - 024h], ecx
        //0069e4e2 8b31
        mov esi, dword ptr [ecx]
        //0069e4e4 6a00
        push 0
        //0069e4e6 ff741018
        push dword ptr [eax + edx + 018h]
        //0069e4ea ff5620
        call dword ptr [esi + 020h]
        //0069e4ed 8bf0
        mov esi, eax
        //0069e4ef 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //0069e4f2 8b11
        mov edx, dword ptr [ecx]
        //0069e4f4 56
        push esi
        //0069e4f5 ff5208
        call dword ptr [edx + 8]
        //0069e4f8 85f6
        test esi, esi
        //0069e4fa 7417
        je mesh_69e513
        //0069e4fc 33d2
        xor edx, edx
        //0069e4fe 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        //0069e501 8b7de0
        mov edi, dword ptr [ebp - 020h]
        //0069e504 89543914
        mov dword ptr [ecx + edi + 014h], edx
        //0069e508 c1e800
        shr eax, 0
        //0069e50b 89443910
        mov dword ptr [ecx + edi + 010h], eax
        //0069e50f 89743918
        mov dword ptr [ecx + edi + 018h], esi
        mesh_69e513:
        //0069e513 8b7de8
        mov edi, dword ptr [ebp - 018h]
        //0069e516 8bb7e8010000
        mov esi, dword ptr [edi + 01e8h]
        //0069e51c 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //0069e51f 885c3022
        mov byte ptr [eax + esi + 022h], bl
        //0069e523 8b8fe8010000
        mov ecx, dword ptr [edi + 01e8h]
        //0069e529 8b5510
        mov edx, dword ptr [ebp + 010h]
        //0069e52c 88540823
        mov byte ptr [eax + ecx + 023h], dl
        //0069e530 8bb7e8010000
        mov esi, dword ptr [edi + 01e8h]
        //0069e536 8b5f14
        mov ebx, dword ptr [edi + 014h]
        //0069e539 3b1c30
        cmp ebx, dword ptr [eax + esi]
        //0069e53c 7f06
        jg mesh_69e544
        //0069e53e 895c3004
        mov dword ptr [eax + esi + 4], ebx
        //0069e542 eb46
        jmp mesh_69e58a
        mesh_69e544:
        //0069e544 8bd0
        mov edx, eax
        //0069e546 8b4c320c
        mov ecx, dword ptr [edx + esi + 0ch]
        //0069e54a 8d041b
        lea eax, [ebx + ebx]
        //0069e54d 894de0
        mov dword ptr [ebp - 020h], ecx
        //0069e550 03c0
        add eax, eax
        //0069e552 8d3c00
        lea edi, [eax + eax]
        //0069e555 03f8
        add edi, eax
        //0069e557 8b01
        mov eax, dword ptr [ecx]
        //0069e559 57
        push edi
        //0069e55a ff743208
        push dword ptr [edx + esi + 8]
        //0069e55e ff5020
        call dword ptr [eax + 020h]
        //0069e561 8bf8
        mov edi, eax
        //0069e563 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        //0069e566 8b11
        mov edx, dword ptr [ecx]
        //0069e568 57
        push edi
        //0069e569 ff5208
        call dword ptr [edx + 8]
        //0069e56c 8bd0
        mov edx, eax
        //0069e56e 85ff
        test edi, edi
        //0069e570 7434
        je mesh_69e5a6
        //0069e572 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        //0069e575 b8abaaaaaa
        mov eax, 0aaaaaaabh
        //0069e57a 895c3104
        mov dword ptr [ecx + esi + 4], ebx
        //0069e57e f7e2
        mul edx
        //0069e580 c1ea03
        shr edx, 3
        //0069e583 891431
        mov dword ptr [ecx + esi], edx
        //0069e586 897c3108
        mov dword ptr [ecx + esi + 8], edi
        mesh_69e58a:
        //0069e58a 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0069e58d 8b7dd0
        mov edi, dword ptr [ebp - 030h]
        //0069e590 8b75d4
        mov esi, dword ptr [ebp - 02ch]
        //0069e593 8b5dd8
        mov ebx, dword ptr [ebp - 028h]
        //0069e596 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0069e599 64890d00000000
        mov dword ptr fs:[0], ecx
        //0069e5a0 8be5
        mov esp, ebp
        //0069e5a2 5d
        pop ebp
        //0069e5a3 c20c00
        ret 0ch
        mesh_69e5a6:
        //0069e5a6 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //0069e5a9 8d5001
        lea edx, [eax + 1]
        //0069e5ac 3bc2
        cmp eax, edx
        //0069e5ae 8945dc
        mov dword ptr [ebp - 024h], eax
        //0069e5b1 8955e0
        mov dword ptr [ebp - 020h], edx
        //0069e5b4 7d6a
        jge mesh_69e620
        mesh_69e5b6:
        //0069e5b6 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //0069e5b9 8d1400
        lea edx, [eax + eax]
        //0069e5bc 03d2
        add edx, edx
        //0069e5be 8d34d2
        lea esi, [edx + edx*8]
        //0069e5c1 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //0069e5c4 03b1e8010000
        add esi, dword ptr [ecx + 01e8h]
        //0069e5ca 8975cc
        mov dword ptr [ebp - 034h], esi
        //0069e5cd c745fc02000000
        mov dword ptr [ebp - 4], 2
        //0069e5d4 c745fc03000000
        mov dword ptr [ebp - 4], 3
        //0069e5db c745fc02000000
        mov dword ptr [ebp - 4], 2
        //0069e5e2 8b4dcc
        mov ecx, dword ptr [ebp - 034h]
        //0069e5e5 8d4110
        lea eax, [ecx + 010h]
        //0069e5e8 8b5118
        mov edx, dword ptr [ecx + 018h]
        //0069e5eb 85d2
        test edx, edx
        //0069e5ed 740c
        je mesh_69e5fb
        //0069e5ef 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //0069e5f2 8b01
        mov eax, dword ptr [ecx]
        //0069e5f4 52
        push edx
        //0069e5f5 ff5024
        call dword ptr [eax + 024h]
        //0069e5f8 8b4dcc
        mov ecx, dword ptr [ebp - 034h]
        mesh_69e5fb:
        //0069e5fb c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //0069e602 8b4108
        mov eax, dword ptr [ecx + 8]
        //0069e605 85c0
        test eax, eax
        //0069e607 7409
        je mesh_69e612
        //0069e609 8b490c
        mov ecx, dword ptr [ecx + 0ch]
        //0069e60c 8b11
        mov edx, dword ptr [ecx]
        //0069e60e 50
        push eax
        //0069e60f ff5224
        call dword ptr [edx + 024h]
        mesh_69e612:
        //0069e612 8b45dc
        mov eax, dword ptr [ebp - 024h]
        //0069e615 40
        inc eax
        //0069e616 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //0069e619 8945dc
        mov dword ptr [ebp - 024h], eax
        //0069e61c 3bc2
        cmp eax, edx
        //0069e61e 7c96
        jl mesh_69e5b6
        mesh_69e620:
        //0069e620 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //0069e623 8b89e4010000
        mov ecx, dword ptr [ecx + 01e4h]
        //0069e629 8bc1
        mov eax, ecx
        //0069e62b 2b45ec
        sub eax, dword ptr [ebp - 014h]
        //0069e62e 48
        dec eax
        //0069e62f 85c0
        test eax, eax
        //0069e631 7e3e
        jle mesh_69e671
        //0069e633 8b5de8
        mov ebx, dword ptr [ebp - 018h]
        //0069e636 8bbbe8010000
        mov edi, dword ptr [ebx + 01e8h]
        //0069e63c 8b75e4
        mov esi, dword ptr [ebp - 01ch]
        //0069e63f 8d143e
        lea edx, [esi + edi]
        //0069e642 8d443e24
        lea eax, [esi + edi + 024h]
        //0069e646 8b5dec
        mov ebx, dword ptr [ebp - 014h]
        //0069e649 f7db
        neg ebx
        //0069e64b 03db
        add ebx, ebx
        //0069e64d 03db
        add ebx, ebx
        //0069e64f 8d1cdb
        lea ebx, [ebx + ebx*8]
        //0069e652 03c9
        add ecx, ecx
        //0069e654 03c9
        add ecx, ecx
        //0069e656 8d0cc9
        lea ecx, [ecx + ecx*8]
        //0069e659 8d4c0bdc
        lea ecx, [ebx + ecx - 024h]
        //0069e65d 51
        push ecx
        //0069e65e 50
        push eax
        //0069e65f 52
        push edx
        //0069e660 e8fbf71100
        call meshCopyBytes
        //0069e665 83c40c
        add esp, 0ch
        //0069e668 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069e66b 8b88e4010000
        mov ecx, dword ptr [eax + 01e4h]
        mesh_69e671:
        //0069e671 49
        dec ecx
        //0069e672 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //0069e675 b8ffffffff
        mov eax, 0ffffffffh
        //0069e67a 898ae4010000
        mov dword ptr [edx + 01e4h], ecx
        //0069e680 8b7dd0
        mov edi, dword ptr [ebp - 030h]
        //0069e683 8b75d4
        mov esi, dword ptr [ebp - 02ch]
        //0069e686 8b5dd8
        mov ebx, dword ptr [ebp - 028h]
        //0069e689 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //0069e68c 64890d00000000
        mov dword ptr fs:[0], ecx
        //0069e693 8be5
        mov esp, ebp
        //0069e695 5d
        pop ebp
        //0069e696 c20c00
        ret 0ch
        mesh_69e699:
        //0069e699 b80c000000
        mov eax, 0ch
        //0069e69e 8bd1
        mov edx, ecx
        //0069e6a0 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        //0069e6a3 c6440a210c
        mov byte ptr [edx + ecx + 021h], 0ch
        //0069e6a8 e914feffff
        jmp mesh_69e4c1
        mesh_69e6ad:
        //0069e6ad b808000000
        mov eax, 8
        //0069e6b2 8bd1
        mov edx, ecx
        //0069e6b4 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        //0069e6b7 c6440a2108
        mov byte ptr [edx + ecx + 021h], 8
        //0069e6bc e900feffff
        jmp mesh_69e4c1
        mesh_69e6c1:
        //0069e6c1 b804000000
        mov eax, 4
        //0069e6c6 8bd1
        mov edx, ecx
        //0069e6c8 8b4de0
        mov ecx, dword ptr [ebp - 020h]
        //0069e6cb c6440a2104
        mov byte ptr [edx + ecx + 021h], 4
        //0069e6d0 e9ecfdffff
        jmp mesh_69e4c1
        mesh_69e6d5:
        //0069e6d5 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //0069e6d8 8d88e8010000
        lea ecx, [eax + 01e8h]
        //0069e6de 8db0e4010000
        lea esi, [eax + 01e4h]
        //0069e6e4 6a08
        push 8
        //0069e6e6 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //0069e6e9 6a00
        push 0
        //0069e6eb 6a24
        push 024h
        //0069e6ed 6a01
        push 1
        //0069e6ef ffb0e4010000
        push dword ptr [eax + 01e4h]
        //0069e6f5 ffb0ec010000
        push dword ptr [eax + 01ech]
        //0069e6fb 56
        push esi
        //0069e6fc e86f860f00
        call lrc_score_host::insertArray
        //0069e701 8945ec
        mov dword ptr [ebp - 014h], eax
        //0069e704 85c0
        test eax, eax
        //0069e706 0f8c15fdffff
        jl mesh_69e421
        //0069e70c e9a3fcffff
        jmp mesh_69e3b4
    }
}
__declspec(naked) void meshNative0069e714() {
    __asm {
        //0069e714 57
        push edi
        //0069e715 56
        push esi
        //0069e716 55
        push ebp
        //0069e717 53
        push ebx
        //0069e718 8bf1
        mov esi, ecx
        //0069e71a 8b442418
        mov eax, dword ptr [esp + 018h]
        //0069e71e 83f801
        cmp eax, 1
        //0069e721 884620
        mov byte ptr [esi + 020h], al
        //0069e724 0f84bd000000
        je mesh_69e7e7
        //0069e72a 83f802
        cmp eax, 2
        //0069e72d 0f84a9000000
        je mesh_69e7dc
        //0069e733 83f803
        cmp eax, 3
        //0069e736 0f8495000000
        je mesh_69e7d1
        //0069e73c 83f804
        cmp eax, 4
        //0069e73f 7422
        je mesh_69e763
        //0069e741 83f805
        cmp eax, 5
        //0069e744 750b
        jne mesh_69e751
        //0069e746 bf04000000
        mov edi, 4
        //0069e74b c6462104
        mov byte ptr [esi + 021h], 4
        //0069e74f eb1b
        jmp mesh_69e76c
        mesh_69e751:
        //0069e751 33ff
        xor edi, edi
        //0069e753 85c0
        test eax, eax
        //0069e755 7506
        jne mesh_69e75d
        //0069e757 c6462100
        mov byte ptr [esi + 021h], 0
        //0069e75b eb0f
        jmp mesh_69e76c
        mesh_69e75d:
        //0069e75d c6462100
        mov byte ptr [esi + 021h], 0
        //0069e761 eb09
        jmp mesh_69e76c
        mesh_69e763:
        //0069e763 bf10000000
        mov edi, 010h
        //0069e768 c6462110
        mov byte ptr [esi + 021h], 010h
        mesh_69e76c:
        //0069e76c 85ff
        test edi, edi
        //0069e76e 7509
        jne mesh_69e779
        //0069e770 33c0
        xor eax, eax
        //0069e772 5b
        pop ebx
        //0069e773 5d
        pop ebp
        //0069e774 5e
        pop esi
        //0069e775 5f
        pop edi
        //0069e776 c20800
        ret 8
        mesh_69e779:
        //0069e779 0faf7c2414
        imul edi, dword ptr [esp + 014h]
        //0069e77e 3b7e10
        cmp edi, dword ptr [esi + 010h]
        //0069e781 7f0a
        jg mesh_69e78d
        //0069e783 897e14
        mov dword ptr [esi + 014h], edi
        //0069e786 b801000000
        mov eax, 1
        //0069e78b eb2f
        jmp mesh_69e7bc
        mesh_69e78d:
        //0069e78d 8b6e1c
        mov ebp, dword ptr [esi + 01ch]
        //0069e790 8b4500
        mov eax, dword ptr [ebp]
        //0069e793 8bcd
        mov ecx, ebp
        //0069e795 57
        push edi
        //0069e796 ff7618
        push dword ptr [esi + 018h]
        //0069e799 ff5020
        call dword ptr [eax + 020h]
        //0069e79c 8bd8
        mov ebx, eax
        //0069e79e 8b5500
        mov edx, dword ptr [ebp]
        //0069e7a1 8bcd
        mov ecx, ebp
        //0069e7a3 53
        push ebx
        //0069e7a4 ff5208
        call dword ptr [edx + 8]
        //0069e7a7 85db
        test ebx, ebx
        //0069e7a9 7422
        je mesh_69e7cd
        //0069e7ab 897e14
        mov dword ptr [esi + 014h], edi
        //0069e7ae c1e800
        shr eax, 0
        //0069e7b1 894610
        mov dword ptr [esi + 010h], eax
        //0069e7b4 b801000000
        mov eax, 1
        //0069e7b9 895e18
        mov dword ptr [esi + 018h], ebx
        mesh_69e7bc:
        //0069e7bc 85c0
        test eax, eax
        //0069e7be b800000000
        mov eax, 0
        //0069e7c3 0f95c0
        setne al
        //0069e7c6 5b
        pop ebx
        //0069e7c7 5d
        pop ebp
        //0069e7c8 5e
        pop esi
        //0069e7c9 5f
        pop edi
        //0069e7ca c20800
        ret 8
        mesh_69e7cd:
        //0069e7cd 33c0
        xor eax, eax
        //0069e7cf ebeb
        jmp mesh_69e7bc
        mesh_69e7d1:
        //0069e7d1 bf0c000000
        mov edi, 0ch
        //0069e7d6 c646210c
        mov byte ptr [esi + 021h], 0ch
        //0069e7da eb90
        jmp mesh_69e76c
        mesh_69e7dc:
        //0069e7dc bf08000000
        mov edi, 8
        //0069e7e1 c6462108
        mov byte ptr [esi + 021h], 8
        //0069e7e5 eb85
        jmp mesh_69e76c
        mesh_69e7e7:
        //0069e7e7 bf04000000
        mov edi, 4
        //0069e7ec c6462104
        mov byte ptr [esi + 021h], 4
        //0069e7f0 e977ffffff
        jmp mesh_69e76c
    }
}
__declspec(naked) void meshNative006471fc() {
    __asm {
        //006471fc 8b442404
        mov eax, dword ptr [esp + 4]
        //00647200 8b542408
        mov edx, dword ptr [esp + 8]
        //00647204 8910
        mov dword ptr [eax], edx
        //00647206 8b54240c
        mov edx, dword ptr [esp + 0ch]
        //0064720a 895004
        mov dword ptr [eax + 4], edx
        //0064720d 8b542410
        mov edx, dword ptr [esp + 010h]
        //00647211 895008
        mov dword ptr [eax + 8], edx
        //00647214 8b542414
        mov edx, dword ptr [esp + 014h]
        //00647218 89500c
        mov dword ptr [eax + 0ch], edx
        //0064721b c21400
        ret 014h
    }
}
__declspec(naked) void meshNative0064dc38() {
    __asm {
        //0064dc38 c7058047930000000000
        push edx
        mov edx,dword ptr [meshGlobal00934780]
        mov dword ptr [edx], 0
        pop edx
        //0064dc42 c7058447930001000000
        push edx
        mov edx,dword ptr [meshGlobal00934784]
        mov dword ptr [edx], 1
        pop edx
        //0064dc4c c70588479300f0279f00
        push edx
        mov edx,dword ptr [meshGlobal00934788]
        mov dword ptr [edx], 09f27f0h
        pop edx
        //0064dc56 c3
        ret
    }
}
