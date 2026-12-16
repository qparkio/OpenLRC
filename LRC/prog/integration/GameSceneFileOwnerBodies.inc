//Agreed original SceneFile bodies, relocated to compiled source.
void sceneNative004adf9c();
void sceneNative006d6280();
void sceneNative006d62a0();
void sceneNative006d6634();
void sceneNative006d6ad0();
void sceneNative006d6b20();
void sceneNative006d6cac();
void sceneNative006d6d18();
void sceneNative006d6e80();
void sceneNative006d7308();
void sceneNative006d7600();
void sceneNative006d7764();
void sceneNative006d8458();
void sceneNative006d85b8();
void sceneNative006d81d8();
void sceneNative006d8150();
void sceneNative006d8610();
const unsigned char sceneSourceFileText[36] = {0x2e,0x2e,0x2f,0x2e,0x2e,0x5c,0x70,0x72,0x6f,0x67,0x2f,0x65,0x6e,0x67,0x69,0x6e,0x65,0x2f,0x63,0x6f,0x72,0x65,0x5c,0x6c,0x6f,0x61,0x64,0x6e,0x6f,0x64,0x65,0x2e,0x63,0x70,0x70,0x0};
const unsigned char sceneEmptyRootText[33] = {0x69,0x6e,0x76,0x61,0x6c,0x69,0x64,0x20,0x73,0x63,0x65,0x6e,0x65,0x20,0x3c,0x25,0x73,0x3e,0x3a,0x20,0x6e,0x6f,0x20,0x72,0x6f,0x6f,0x74,0x20,0x6e,0x6f,0x64,0x65,0x0};
#include "GameSceneFileOwnerUnwindActions.inc"
#include "GameSceneFileOwnerUnwindInfo.inc"
__declspec(naked) void sceneNative004adf9c() {
    __asm {
        //004adf9c 53
        push ebx
        //004adf9d 8bd9
        mov ebx, ecx
        //004adf9f 8bcb
        mov ecx, ebx
        //004adfa1 e8da8e2200
        call sceneNative006d6e80
        //004adfa6 f644240801
        test byte ptr [esp + 8], 1
        //004adfab 7504
        jne scene_4adfb1
        //004adfad 5b
        pop ebx
        //004adfae c20400
        ret 4
        scene_4adfb1:
        //004adfb1 8bcb
        mov ecx, ebx
        //004adfb3 e874992f00
        call sceneReleaseMemory
        //004adfb8 5b
        pop ebx
        //004adfb9 c20400
        ret 4
    }
}
__declspec(naked) void sceneNative006d6280() {
    __asm {
        //006d6280 53
        push ebx
        //006d6281 8bd9
        mov ebx, ecx
        //006d6283 8bcb
        mov ecx, ebx
        //006d6285 e84ae70700
        call DestroyAnimationLinks
        //006d628a f644240801
        test byte ptr [esp + 8], 1
        //006d628f 7504
        jne scene_6d6295
        //006d6291 5b
        pop ebx
        //006d6292 c20400
        ret 4
        scene_6d6295:
        //006d6295 8bcb
        mov ecx, ebx
        //006d6297 e890160d00
        call sceneReleaseMemory
        //006d629c 5b
        pop ebx
        //006d629d c20400
        ret 4
    }
}
__declspec(naked) void sceneNative006d62a0() {
    __asm {
        //006d62a0 55
        push ebp
        //006d62a1 8bec
        mov ebp, esp
        //006d62a3 6aff
        push -1
        //006d62a5 6800918d00
        push offset lrcSceneFileOwnerHandler006d62a0
        //006d62aa 64a100000000
        mov eax, dword ptr fs:[0]
        //006d62b0 50
        push eax
        //006d62b1 64892500000000
        mov dword ptr fs:[0], esp
        //006d62b8 83ec18
        sub esp, 018h
        //006d62bb 8965f0
        mov dword ptr [ebp - 010h], esp
        //006d62be 897de0
        mov dword ptr [ebp - 020h], edi
        //006d62c1 8975e4
        mov dword ptr [ebp - 01ch], esi
        //006d62c4 895de8
        mov dword ptr [ebp - 018h], ebx
        //006d62c7 894dec
        mov dword ptr [ebp - 014h], ecx
        //006d62ca 894ddc
        mov dword ptr [ebp - 024h], ecx
        //006d62cd c745fc00000000
        mov dword ptr [ebp - 4], 0
        //006d62d4 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //006d62db 8bc1
        mov eax, ecx
        //006d62dd 8b5008
        mov edx, dword ptr [eax + 8]
        //006d62e0 85d2
        test edx, edx
        //006d62e2 7409
        je scene_6d62ed
        //006d62e4 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //006d62e7 8b19
        mov ebx, dword ptr [ecx]
        //006d62e9 52
        push edx
        //006d62ea ff5324
        call dword ptr [ebx + 024h]
        scene_6d62ed:
        //006d62ed f6450801
        test byte ptr [ebp + 8], 1
        //006d62f1 7513
        jne scene_6d6306
        scene_6d62f3:
        //006d62f3 8b5de8
        mov ebx, dword ptr [ebp - 018h]
        //006d62f6 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //006d62f9 64890d00000000
        mov dword ptr fs:[0], ecx
        //006d6300 8be5
        mov esp, ebp
        //006d6302 5d
        pop ebp
        //006d6303 c20400
        ret 4
        scene_6d6306:
        //006d6306 8b4dec
        mov ecx, dword ptr [ebp - 014h]
        //006d6309 e81e160d00
        call sceneReleaseMemory
        //006d630e ebe3
        jmp scene_6d62f3
    }
}
__declspec(naked) void sceneNative006d6634() {
    __asm {
        //006d6634 55
        push ebp
        //006d6635 8bec
        mov ebp, esp
        //006d6637 6aff
        push -1
        //006d6639 6898928d00
        push offset lrcSceneFileOwnerHandler006d6634
        //006d663e 64a100000000
        mov eax, dword ptr fs:[0]
        //006d6644 50
        push eax
        //006d6645 64892500000000
        mov dword ptr fs:[0], esp
        //006d664c 81ec98000000
        sub esp, 098h
        //006d6652 8965f0
        mov dword ptr [ebp - 010h], esp
        //006d6655 897dc8
        mov dword ptr [ebp - 038h], edi
        //006d6658 8975cc
        mov dword ptr [ebp - 034h], esi
        //006d665b 895dd0
        mov dword ptr [ebp - 030h], ebx
        //006d665e 8955e0
        mov dword ptr [ebp - 020h], edx
        //006d6661 0fb6450c
        movzx eax, byte ptr [ebp + 0ch]
        //006d6665 894dd4
        mov dword ptr [ebp - 02ch], ecx
        //006d6668 50
        push eax
        //006d6669 ff7508
        push dword ptr [ebp + 8]
        //006d666c 52
        push edx
        //006d666d 51
        push ecx
        //006d666e 8d8d60ffffff
        lea ecx, [ebp - 0a0h]
        //006d6674 e833060000
        call sceneNative006d6cac
        //006d6679 c745c001000000
        mov dword ptr [ebp - 040h], 1
        //006d6680 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //006d6687 8b4dd4
        mov ecx, dword ptr [ebp - 02ch]
        //006d668a 8d9560ffffff
        lea edx, [ebp - 0a0h]
        //006d6690 e8eb080800
        call ParseSceneFile
        //006d6695 85c0
        test eax, eax
        //006d6697 0f8458010000
        je scene_6d67f5
        //006d669d 8b5d94
        mov ebx, dword ptr [ebp - 06ch]
        //006d66a0 85db
        test ebx, ebx
        //006d66a2 0f84d4000000
        je scene_6d677c
        //006d66a8 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //006d66ab 895804
        mov dword ptr [eax + 4], ebx
        //006d66ae c7459400000000
        mov dword ptr [ebp - 06ch], 0
        //006d66b5 8b4b7c
        mov ecx, dword ptr [ebx + 07ch]
        //006d66b8 85c9
        test ecx, ecx
        //006d66ba 0f8498000000
        je scene_6d6758
        //006d66c0 8b01
        mov eax, dword ptr [ecx]
        //006d66c2 6a02
        push 2
        //006d66c4 ff5008
        call dword ptr [eax + 8]
        //006d66c7 0fb6c0
        movzx eax, al
        //006d66ca 85c0
        test eax, eax
        //006d66cc 0f8486000000
        je scene_6d6758
        //006d66d2 8b4b7c
        mov ecx, dword ptr [ebx + 07ch]
        //006d66d5 33c0
        xor eax, eax
        //006d66d7 83791000
        cmp dword ptr [ecx + 010h], 0
        //006d66db 894dd4
        mov dword ptr [ebp - 02ch], ecx
        //006d66de 8945e4
        mov dword ptr [ebp - 01ch], eax
        //006d66e1 0f8edf010000
        jle scene_6d68c6
        scene_6d66e7:
        //006d66e7 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //006d66ea 8b7014
        mov esi, dword ptr [eax + 014h]
        //006d66ed 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        //006d66f0 8975d8
        mov dword ptr [ebp - 028h], esi
        //006d66f3 8d3c89
        lea edi, [ecx + ecx*4]
        //006d66f6 8b44be10
        mov eax, dword ptr [esi + edi*4 + 010h]
        //006d66fa 897ddc
        mov dword ptr [ebp - 024h], edi
        //006d66fd 3b8390000000
        cmp eax, dword ptr [ebx + 090h]
        //006d6703 8945ec
        mov dword ptr [ebp - 014h], eax
        //006d6706 7430
        je scene_6d6738
        //006d6708 33ff
        xor edi, edi
        //006d670a 8b4304
        mov eax, dword ptr [ebx + 4]
        //006d670d 85c0
        test eax, eax
        //006d670f 8945e8
        mov dword ptr [ebp - 018h], eax
        //006d6712 0f8ea7010000
        jle scene_6d68bf
        //006d6718 8b7308
        mov esi, dword ptr [ebx + 8]
        scene_6d671b:
        //006d671b 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //006d671e 8b0cbe
        mov ecx, dword ptr [esi + edi*4]
        //006d6721 50
        push eax
        //006d6722 e8a9030000
        call sceneNative006d6ad0
        //006d6727 85c0
        test eax, eax
        //006d6729 750f
        jne scene_6d673a
        //006d672b 47
        inc edi
        //006d672c 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //006d672f 3bf8
        cmp edi, eax
        //006d6731 7ce8
        jl scene_6d671b
        //006d6733 e987010000
        jmp scene_6d68bf
        scene_6d6738:
        //006d6738 8bc3
        mov eax, ebx
        scene_6d673a:
        //006d673a 8b75dc
        mov esi, dword ptr [ebp - 024h]
        //006d673d 8b4dd8
        mov ecx, dword ptr [ebp - 028h]
        //006d6740 8b7dd4
        mov edi, dword ptr [ebp - 02ch]
        //006d6743 8944b110
        mov dword ptr [ecx + esi*4 + 010h], eax
        //006d6747 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //006d674a 40
        inc eax
        //006d674b 8945e4
        mov dword ptr [ebp - 01ch], eax
        //006d674e 3b4710
        cmp eax, dword ptr [edi + 010h]
        //006d6751 7c94
        jl scene_6d66e7
        //006d6753 e96e010000
        jmp scene_6d68c6
        scene_6d6758:
        //006d6758 33f6
        xor esi, esi
        //006d675a 837b0400
        cmp dword ptr [ebx + 4], 0
        //006d675e 0f8eee010000
        jle scene_6d6952
        scene_6d6764:
        //006d6764 8b4308
        mov eax, dword ptr [ebx + 8]
        //006d6767 8b0cb0
        mov ecx, dword ptr [eax + esi*4]
        //006d676a 8bd3
        mov edx, ebx
        //006d676c e8af030000
        call sceneNative006d6b20
        //006d6771 46
        inc esi
        //006d6772 3b7304
        cmp esi, dword ptr [ebx + 4]
        //006d6775 7ced
        jl scene_6d6764
        //006d6777 e9d6010000
        jmp scene_6d6952
        scene_6d677c:
        //006d677c 0fb6450c
        movzx eax, byte ptr [ebp + 0ch]
        //006d6780 85c0
        test eax, eax
        //006d6782 0f8522030000
        jne scene_6d6aaa
        scene_6d6788:
        //006d6788 c745c000000000
        mov dword ptr [ebp - 040h], 0
        //006d678f 8d8560ffffff
        lea eax, [ebp - 0a0h]
        //006d6795 89855cffffff
        mov dword ptr [ebp - 0a4h], eax
        //006d679b c78560ffffff40fc9f00
        push edx
        mov edx,dword ptr [builderMethodsCell]
        mov dword ptr [ebp - 0a0h],edx
        pop edx
        //006d67a5 c745fc04000000
        mov dword ptr [ebp - 4], 4
        //006d67ac c745fc05000000
        mov dword ptr [ebp - 4], 5
        //006d67b3 c745fc06000000
        mov dword ptr [ebp - 4], 6
        //006d67ba 8b4d94
        mov ecx, dword ptr [ebp - 06ch]
        //006d67bd 85c9
        test ecx, ecx
        //006d67bf 7409
        je scene_6d67ca
        //006d67c1 7407
        je scene_6d67ca
        //006d67c3 6a01
        push 1
        //006d67c5 e8d277ddff
        call sceneNative004adf9c
        scene_6d67ca:
        //006d67ca 33db
        xor ebx, ebx
        //006d67cc 83bd78ffffff00
        cmp dword ptr [ebp - 088h], 0
        //006d67d3 0f8e68020000
        jle scene_6d6a41
        scene_6d67d9:
        //006d67d9 8b857cffffff
        mov eax, dword ptr [ebp - 084h]
        //006d67df 8b0c98
        mov ecx, dword ptr [eax + ebx*4]
        //006d67e2 e8e515fcff
        call ReleaseGameMaterialSource
        //006d67e7 43
        inc ebx
        //006d67e8 3b9d78ffffff
        cmp ebx, dword ptr [ebp - 088h]
        //006d67ee 7ce9
        jl scene_6d67d9
        //006d67f0 e94c020000
        jmp scene_6d6a41
        scene_6d67f5:
        //006d67f5 c745c000000000
        mov dword ptr [ebp - 040h], 0
        //006d67fc 8d8560ffffff
        lea eax, [ebp - 0a0h]
        //006d6802 8945bc
        mov dword ptr [ebp - 044h], eax
        //006d6805 c78560ffffff40fc9f00
        push edx
        mov edx,dword ptr [builderMethodsCell]
        mov dword ptr [ebp - 0a0h],edx
        pop edx
        //006d680f c745fc01000000
        mov dword ptr [ebp - 4], 1
        //006d6816 c745fc02000000
        mov dword ptr [ebp - 4], 2
        //006d681d c745fc03000000
        mov dword ptr [ebp - 4], 3
        //006d6824 8b4d94
        mov ecx, dword ptr [ebp - 06ch]
        //006d6827 85c9
        test ecx, ecx
        //006d6829 7409
        je scene_6d6834
        //006d682b 7407
        je scene_6d6834
        //006d682d 6a01
        push 1
        //006d682f e86877ddff
        call sceneNative004adf9c
        scene_6d6834:
        //006d6834 33db
        xor ebx, ebx
        //006d6836 83bd78ffffff00
        cmp dword ptr [ebp - 088h], 0
        //006d683d 7e17
        jle scene_6d6856
        scene_6d683f:
        //006d683f 8b857cffffff
        mov eax, dword ptr [ebp - 084h]
        //006d6845 8b0c98
        mov ecx, dword ptr [eax + ebx*4]
        //006d6848 e87f15fcff
        call ReleaseGameMaterialSource
        //006d684d 43
        inc ebx
        //006d684e 3b9d78ffffff
        cmp ebx, dword ptr [ebp - 088h]
        //006d6854 7ce9
        jl scene_6d683f
        scene_6d6856:
        //006d6856 c745fc02000000
        mov dword ptr [ebp - 4], 2
        //006d685d 8b458c
        mov eax, dword ptr [ebp - 074h]
        //006d6860 85c0
        test eax, eax
        //006d6862 7409
        je scene_6d686d
        //006d6864 8b4d90
        mov ecx, dword ptr [ebp - 070h]
        //006d6867 8b11
        mov edx, dword ptr [ecx]
        //006d6869 50
        push eax
        //006d686a ff5224
        call dword ptr [edx + 024h]
        scene_6d686d:
        //006d686d c745fc01000000
        mov dword ptr [ebp - 4], 1
        //006d6874 8b857cffffff
        mov eax, dword ptr [ebp - 084h]
        //006d687a 85c0
        test eax, eax
        //006d687c 7409
        je scene_6d6887
        //006d687e 8b4d80
        mov ecx, dword ptr [ebp - 080h]
        //006d6881 8b11
        mov edx, dword ptr [ecx]
        //006d6883 50
        push eax
        //006d6884 ff5224
        call dword ptr [edx + 024h]
        scene_6d6887:
        //006d6887 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //006d688e 8b856cffffff
        mov eax, dword ptr [ebp - 094h]
        //006d6894 85c0
        test eax, eax
        //006d6896 740c
        je scene_6d68a4
        //006d6898 8b8d70ffffff
        mov ecx, dword ptr [ebp - 090h]
        //006d689e 8b11
        mov edx, dword ptr [ecx]
        //006d68a0 50
        push eax
        //006d68a1 ff5224
        call dword ptr [edx + 024h]
        scene_6d68a4:
        //006d68a4 33c0
        xor eax, eax
        //006d68a6 8b7dc8
        mov edi, dword ptr [ebp - 038h]
        //006d68a9 8b75cc
        mov esi, dword ptr [ebp - 034h]
        //006d68ac 8b5dd0
        mov ebx, dword ptr [ebp - 030h]
        //006d68af 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //006d68b2 64890d00000000
        mov dword ptr fs:[0], ecx
        //006d68b9 8be5
        mov esp, ebp
        //006d68bb 5d
        pop ebp
        //006d68bc c20800
        ret 8
        scene_6d68bf:
        //006d68bf 33c0
        xor eax, eax
        //006d68c1 e974feffff
        jmp scene_6d673a
        scene_6d68c6:
        //006d68c6 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //006d68c9 8b4808
        mov ecx, dword ptr [eax + 8]
        //006d68cc 85c9
        test ecx, ecx
        //006d68ce 894dd4
        mov dword ptr [ebp - 02ch], ecx
        //006d68d1 0f8481feffff
        je scene_6d6758
        //006d68d7 33c0
        xor eax, eax
        //006d68d9 83790400
        cmp dword ptr [ecx + 4], 0
        //006d68dd 8945e4
        mov dword ptr [ebp - 01ch], eax
        //006d68e0 0f8e72feffff
        jle scene_6d6758
        scene_6d68e6:
        //006d68e6 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //006d68e9 8b7008
        mov esi, dword ptr [eax + 8]
        //006d68ec 8b7de4
        mov edi, dword ptr [ebp - 01ch]
        //006d68ef 8975dc
        mov dword ptr [ebp - 024h], esi
        //006d68f2 8d0c3f
        lea ecx, [edi + edi]
        //006d68f5 8b04be
        mov eax, dword ptr [esi + edi*4]
        //006d68f8 894dd8
        mov dword ptr [ebp - 028h], ecx
        //006d68fb 3b8390000000
        cmp eax, dword ptr [ebx + 090h]
        //006d6901 8945ec
        mov dword ptr [ebp - 014h], eax
        //006d6904 7429
        je scene_6d692f
        //006d6906 33ff
        xor edi, edi
        //006d6908 8b4304
        mov eax, dword ptr [ebx + 4]
        //006d690b 85c0
        test eax, eax
        //006d690d 8945e8
        mov dword ptr [ebp - 018h], eax
        //006d6910 7e3c
        jle scene_6d694e
        //006d6912 8b7308
        mov esi, dword ptr [ebx + 8]
        scene_6d6915:
        //006d6915 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //006d6918 8b0cbe
        mov ecx, dword ptr [esi + edi*4]
        //006d691b 50
        push eax
        //006d691c e8af010000
        call sceneNative006d6ad0
        //006d6921 85c0
        test eax, eax
        //006d6923 750c
        jne scene_6d6931
        //006d6925 47
        inc edi
        //006d6926 8b45e8
        mov eax, dword ptr [ebp - 018h]
        //006d6929 3bf8
        cmp edi, eax
        //006d692b 7ce8
        jl scene_6d6915
        //006d692d eb1f
        jmp scene_6d694e
        scene_6d692f:
        //006d692f 8bc3
        mov eax, ebx
        scene_6d6931:
        //006d6931 8b75d8
        mov esi, dword ptr [ebp - 028h]
        //006d6934 8b4ddc
        mov ecx, dword ptr [ebp - 024h]
        //006d6937 8b7dd4
        mov edi, dword ptr [ebp - 02ch]
        //006d693a 890471
        mov dword ptr [ecx + esi*2], eax
        //006d693d 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //006d6940 40
        inc eax
        //006d6941 8945e4
        mov dword ptr [ebp - 01ch], eax
        //006d6944 3b4704
        cmp eax, dword ptr [edi + 4]
        //006d6947 7c9d
        jl scene_6d68e6
        //006d6949 e90afeffff
        jmp scene_6d6758
        scene_6d694e:
        //006d694e 33c0
        xor eax, eax
        //006d6950 ebdf
        jmp scene_6d6931
        scene_6d6952:
        //006d6952 33db
        xor ebx, ebx
        //006d6954 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //006d6957 8b701c
        mov esi, dword ptr [eax + 01ch]
        //006d695a 85f6
        test esi, esi
        //006d695c 7e1d
        jle scene_6d697b
        scene_6d695e:
        //006d695e 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //006d6961 8b5020
        mov edx, dword ptr [eax + 020h]
        //006d6964 8b0c9a
        mov ecx, dword ptr [edx + ebx*4]
        //006d6967 85c9
        test ecx, ecx
        //006d6969 740b
        je scene_6d6976
        //006d696b e84ce00700
        call SortGameSceneRows
        //006d6970 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //006d6973 8b701c
        mov esi, dword ptr [eax + 01ch]
        scene_6d6976:
        //006d6976 43
        inc ebx
        //006d6977 3bde
        cmp ebx, esi
        //006d6979 7ce3
        jl scene_6d695e
        scene_6d697b:
        //006d697b 8d8560ffffff
        lea eax, [ebp - 0a0h]
        //006d6981 8945c4
        mov dword ptr [ebp - 03ch], eax
        //006d6984 c78560ffffff40fc9f00
        push edx
        mov edx,dword ptr [builderMethodsCell]
        mov dword ptr [ebp - 0a0h],edx
        pop edx
        //006d698e c745fc07000000
        mov dword ptr [ebp - 4], 7
        //006d6995 c745fc08000000
        mov dword ptr [ebp - 4], 8
        //006d699c c745fc09000000
        mov dword ptr [ebp - 4], 9
        //006d69a3 8b4d94
        mov ecx, dword ptr [ebp - 06ch]
        //006d69a6 85c9
        test ecx, ecx
        //006d69a8 7409
        je scene_6d69b3
        //006d69aa 7407
        je scene_6d69b3
        //006d69ac 6a01
        push 1
        //006d69ae e8e975ddff
        call sceneNative004adf9c
        scene_6d69b3:
        //006d69b3 33db
        xor ebx, ebx
        //006d69b5 83bd78ffffff00
        cmp dword ptr [ebp - 088h], 0
        //006d69bc 7e17
        jle scene_6d69d5
        scene_6d69be:
        //006d69be 8b857cffffff
        mov eax, dword ptr [ebp - 084h]
        //006d69c4 8b0c98
        mov ecx, dword ptr [eax + ebx*4]
        //006d69c7 e80014fcff
        call ReleaseGameMaterialSource
        //006d69cc 43
        inc ebx
        //006d69cd 3b9d78ffffff
        cmp ebx, dword ptr [ebp - 088h]
        //006d69d3 7ce9
        jl scene_6d69be
        scene_6d69d5:
        //006d69d5 c745fc08000000
        mov dword ptr [ebp - 4], 8
        //006d69dc 8b458c
        mov eax, dword ptr [ebp - 074h]
        //006d69df 85c0
        test eax, eax
        //006d69e1 7409
        je scene_6d69ec
        //006d69e3 8b4d90
        mov ecx, dword ptr [ebp - 070h]
        //006d69e6 8b11
        mov edx, dword ptr [ecx]
        //006d69e8 50
        push eax
        //006d69e9 ff5224
        call dword ptr [edx + 024h]
        scene_6d69ec:
        //006d69ec c745fc07000000
        mov dword ptr [ebp - 4], 7
        //006d69f3 8b857cffffff
        mov eax, dword ptr [ebp - 084h]
        //006d69f9 85c0
        test eax, eax
        //006d69fb 7409
        je scene_6d6a06
        //006d69fd 8b4d80
        mov ecx, dword ptr [ebp - 080h]
        //006d6a00 8b11
        mov edx, dword ptr [ecx]
        //006d6a02 50
        push eax
        //006d6a03 ff5224
        call dword ptr [edx + 024h]
        scene_6d6a06:
        //006d6a06 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //006d6a0d 8b856cffffff
        mov eax, dword ptr [ebp - 094h]
        //006d6a13 85c0
        test eax, eax
        //006d6a15 740c
        je scene_6d6a23
        //006d6a17 8b8d70ffffff
        mov ecx, dword ptr [ebp - 090h]
        //006d6a1d 8b11
        mov edx, dword ptr [ecx]
        //006d6a1f 50
        push eax
        //006d6a20 ff5224
        call dword ptr [edx + 024h]
        scene_6d6a23:
        //006d6a23 b801000000
        mov eax, 1
        //006d6a28 8b7dc8
        mov edi, dword ptr [ebp - 038h]
        //006d6a2b 8b75cc
        mov esi, dword ptr [ebp - 034h]
        //006d6a2e 8b5dd0
        mov ebx, dword ptr [ebp - 030h]
        //006d6a31 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //006d6a34 64890d00000000
        mov dword ptr fs:[0], ecx
        //006d6a3b 8be5
        mov esp, ebp
        //006d6a3d 5d
        pop ebp
        //006d6a3e c20800
        ret 8
        scene_6d6a41:
        //006d6a41 c745fc05000000
        mov dword ptr [ebp - 4], 5
        //006d6a48 8b458c
        mov eax, dword ptr [ebp - 074h]
        //006d6a4b 85c0
        test eax, eax
        //006d6a4d 7409
        je scene_6d6a58
        //006d6a4f 8b4d90
        mov ecx, dword ptr [ebp - 070h]
        //006d6a52 8b11
        mov edx, dword ptr [ecx]
        //006d6a54 50
        push eax
        //006d6a55 ff5224
        call dword ptr [edx + 024h]
        scene_6d6a58:
        //006d6a58 c745fc04000000
        mov dword ptr [ebp - 4], 4
        //006d6a5f 8b857cffffff
        mov eax, dword ptr [ebp - 084h]
        //006d6a65 85c0
        test eax, eax
        //006d6a67 7409
        je scene_6d6a72
        //006d6a69 8b4d80
        mov ecx, dword ptr [ebp - 080h]
        //006d6a6c 8b11
        mov edx, dword ptr [ecx]
        //006d6a6e 50
        push eax
        //006d6a6f ff5224
        call dword ptr [edx + 024h]
        scene_6d6a72:
        //006d6a72 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //006d6a79 8b856cffffff
        mov eax, dword ptr [ebp - 094h]
        //006d6a7f 85c0
        test eax, eax
        //006d6a81 740c
        je scene_6d6a8f
        //006d6a83 8b8d70ffffff
        mov ecx, dword ptr [ebp - 090h]
        //006d6a89 8b11
        mov edx, dword ptr [ecx]
        //006d6a8b 50
        push eax
        //006d6a8c ff5224
        call dword ptr [edx + 024h]
        scene_6d6a8f:
        //006d6a8f 33c0
        xor eax, eax
        //006d6a91 8b7dc8
        mov edi, dword ptr [ebp - 038h]
        //006d6a94 8b75cc
        mov esi, dword ptr [ebp - 034h]
        //006d6a97 8b5dd0
        mov ebx, dword ptr [ebp - 030h]
        //006d6a9a 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //006d6a9d 64890d00000000
        mov dword ptr fs:[0], ecx
        //006d6aa4 8be5
        mov esp, ebp
        //006d6aa6 5d
        pop ebp
        //006d6aa7 c20800
        ret 8
        scene_6d6aaa:
        //006d6aaa b96cfd9f00
        mov ecx, offset sceneSourceFileText
        //006d6aaf ba4f020000
        mov edx, 024fh
        //006d6ab4 e8a3da0b00
        call sceneDiagnosticContext
        //006d6ab9 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //006d6abc 50
        push eax
        //006d6abd 6890fd9f00
        push offset sceneEmptyRootText
        //006d6ac2 e8d5d70b00
        call sceneDiagnosticFatal
        //006d6ac7 83c408
        add esp, 8
        //006d6aca e9b9fcffff
        jmp scene_6d6788
    }
}
__declspec(naked) void sceneNative006d6ad0() {
    __asm {
        //006d6ad0 57
        push edi
        //006d6ad1 56
        push esi
        //006d6ad2 55
        push ebp
        //006d6ad3 53
        push ebx
        //006d6ad4 8bd9
        mov ebx, ecx
        //006d6ad6 8b4c2414
        mov ecx, dword ptr [esp + 014h]
        //006d6ada 3b8b90000000
        cmp ecx, dword ptr [ebx + 090h]
        //006d6ae0 7434
        je scene_6d6b16
        //006d6ae2 33d2
        xor edx, edx
        //006d6ae4 8b4304
        mov eax, dword ptr [ebx + 4]
        //006d6ae7 85c0
        test eax, eax
        //006d6ae9 7e22
        jle scene_6d6b0d
        //006d6aeb 8b5b08
        mov ebx, dword ptr [ebx + 8]
        //006d6aee 8be8
        mov ebp, eax
        //006d6af0 8bf2
        mov esi, edx
        //006d6af2 8bf9
        mov edi, ecx
        scene_6d6af4:
        //006d6af4 57
        push edi
        //006d6af5 8b0cb3
        mov ecx, dword ptr [ebx + esi*4]
        //006d6af8 e8d3ffffff
        call sceneNative006d6ad0
        //006d6afd 46
        inc esi
        //006d6afe 85c0
        test eax, eax
        //006d6b00 7407
        je scene_6d6b09
        //006d6b02 5b
        pop ebx
        //006d6b03 5d
        pop ebp
        //006d6b04 5e
        pop esi
        //006d6b05 5f
        pop edi
        //006d6b06 c20400
        ret 4
        scene_6d6b09:
        //006d6b09 3bf5
        cmp esi, ebp
        //006d6b0b 7ce7
        jl scene_6d6af4
        scene_6d6b0d:
        //006d6b0d 33c0
        xor eax, eax
        //006d6b0f 5b
        pop ebx
        //006d6b10 5d
        pop ebp
        //006d6b11 5e
        pop esi
        //006d6b12 5f
        pop edi
        //006d6b13 c20400
        ret 4
        scene_6d6b16:
        //006d6b16 8bc3
        mov eax, ebx
        //006d6b18 5b
        pop ebx
        //006d6b19 5d
        pop ebp
        //006d6b1a 5e
        pop esi
        //006d6b1b 5f
        pop edi
        //006d6b1c c20400
        ret 4
    }
}
__declspec(naked) void sceneNative006d6b20() {
    __asm {
        //006d6b20 57
        push edi
        //006d6b21 56
        push esi
        //006d6b22 55
        push ebp
        //006d6b23 83ec1c
        sub esp, 01ch
        //006d6b26 8bfa
        mov edi, edx
        //006d6b28 8be9
        mov ebp, ecx
        //006d6b2a 8b4d7c
        mov ecx, dword ptr [ebp + 07ch]
        //006d6b2d 85c9
        test ecx, ecx
        //006d6b2f 0f8450010000
        je scene_6d6c85
        //006d6b35 8b01
        mov eax, dword ptr [ecx]
        //006d6b37 6a02
        push 2
        //006d6b39 ff5008
        call dword ptr [eax + 8]
        //006d6b3c 0fb6c0
        movzx eax, al
        //006d6b3f 85c0
        test eax, eax
        //006d6b41 0f843e010000
        je scene_6d6c85
        //006d6b47 8b557c
        mov edx, dword ptr [ebp + 07ch]
        //006d6b4a 33c0
        xor eax, eax
        //006d6b4c 837a1000
        cmp dword ptr [edx + 010h], 0
        //006d6b50 0f8e97000000
        jle scene_6d6bed
        //006d6b56 8d0c80
        lea ecx, [eax + eax*4]
        //006d6b59 03c9
        add ecx, ecx
        //006d6b5b 03c9
        add ecx, ecx
        //006d6b5d 89542414
        mov dword ptr [esp + 014h], edx
        //006d6b61 8bd7
        mov edx, edi
        //006d6b63 892c24
        mov dword ptr [esp], ebp
        //006d6b66 895c2404
        mov dword ptr [esp + 4], ebx
        scene_6d6b6a:
        //006d6b6a 8b5c2414
        mov ebx, dword ptr [esp + 014h]
        //006d6b6e 8b6b14
        mov ebp, dword ptr [ebx + 014h]
        //006d6b71 8b7c2910
        mov edi, dword ptr [ecx + ebp + 010h]
        //006d6b75 896c2410
        mov dword ptr [esp + 010h], ebp
        //006d6b79 3bba90000000
        cmp edi, dword ptr [edx + 090h]
        //006d6b7f 744a
        je scene_6d6bcb
        //006d6b81 33f6
        xor esi, esi
        //006d6b83 8b6a04
        mov ebp, dword ptr [edx + 4]
        //006d6b86 85ed
        test ebp, ebp
        //006d6b88 7e3d
        jle scene_6d6bc7
        //006d6b8a 8b5a08
        mov ebx, dword ptr [edx + 8]
        //006d6b8d 894c2418
        mov dword ptr [esp + 018h], ecx
        //006d6b91 89442408
        mov dword ptr [esp + 8], eax
        //006d6b95 8954240c
        mov dword ptr [esp + 0ch], edx
        scene_6d6b99:
        //006d6b99 57
        push edi
        //006d6b9a 8b0cb3
        mov ecx, dword ptr [ebx + esi*4]
        //006d6b9d e82effffff
        call sceneNative006d6ad0
        //006d6ba2 46
        inc esi
        //006d6ba3 85c0
        test eax, eax
        //006d6ba5 7410
        je scene_6d6bb7
        //006d6ba7 8bd8
        mov ebx, eax
        //006d6ba9 8b4c2418
        mov ecx, dword ptr [esp + 018h]
        //006d6bad 8b442408
        mov eax, dword ptr [esp + 8]
        //006d6bb1 8b54240c
        mov edx, dword ptr [esp + 0ch]
        //006d6bb5 eb16
        jmp scene_6d6bcd
        scene_6d6bb7:
        //006d6bb7 3bf5
        cmp esi, ebp
        //006d6bb9 7cde
        jl scene_6d6b99
        //006d6bbb 8b4c2418
        mov ecx, dword ptr [esp + 018h]
        //006d6bbf 8b442408
        mov eax, dword ptr [esp + 8]
        //006d6bc3 8b54240c
        mov edx, dword ptr [esp + 0ch]
        scene_6d6bc7:
        //006d6bc7 33db
        xor ebx, ebx
        //006d6bc9 eb02
        jmp scene_6d6bcd
        scene_6d6bcb:
        //006d6bcb 8bda
        mov ebx, edx
        scene_6d6bcd:
        //006d6bcd 8b6c2410
        mov ebp, dword ptr [esp + 010h]
        //006d6bd1 40
        inc eax
        //006d6bd2 895c2910
        mov dword ptr [ecx + ebp + 010h], ebx
        //006d6bd6 83c114
        add ecx, 014h
        //006d6bd9 8b5c2414
        mov ebx, dword ptr [esp + 014h]
        //006d6bdd 3b4310
        cmp eax, dword ptr [ebx + 010h]
        //006d6be0 7c88
        jl scene_6d6b6a
        //006d6be2 8bfa
        mov edi, edx
        //006d6be4 8bd3
        mov edx, ebx
        //006d6be6 8b2c24
        mov ebp, dword ptr [esp]
        //006d6be9 8b5c2404
        mov ebx, dword ptr [esp + 4]
        scene_6d6bed:
        //006d6bed 8b4208
        mov eax, dword ptr [edx + 8]
        //006d6bf0 85c0
        test eax, eax
        //006d6bf2 0f848d000000
        je scene_6d6c85
        //006d6bf8 33c9
        xor ecx, ecx
        //006d6bfa 83780400
        cmp dword ptr [eax + 4], 0
        //006d6bfe 0f8e81000000
        jle scene_6d6c85
        //006d6c04 89442408
        mov dword ptr [esp + 8], eax
        //006d6c08 8bd7
        mov edx, edi
        //006d6c0a 892c24
        mov dword ptr [esp], ebp
        //006d6c0d 895c2404
        mov dword ptr [esp + 4], ebx
        scene_6d6c11:
        //006d6c11 8b442408
        mov eax, dword ptr [esp + 8]
        //006d6c15 8b4008
        mov eax, dword ptr [eax + 8]
        //006d6c18 8b3c88
        mov edi, dword ptr [eax + ecx*4]
        //006d6c1b 3bba90000000
        cmp edi, dword ptr [edx + 090h]
        //006d6c21 744a
        je scene_6d6c6d
        //006d6c23 33f6
        xor esi, esi
        //006d6c25 8b6a04
        mov ebp, dword ptr [edx + 4]
        //006d6c28 85ed
        test ebp, ebp
        //006d6c2a 7e3d
        jle scene_6d6c69
        //006d6c2c 8b5a08
        mov ebx, dword ptr [edx + 8]
        //006d6c2f 89442414
        mov dword ptr [esp + 014h], eax
        //006d6c33 894c2410
        mov dword ptr [esp + 010h], ecx
        //006d6c37 8954240c
        mov dword ptr [esp + 0ch], edx
        scene_6d6c3b:
        //006d6c3b 57
        push edi
        //006d6c3c 8b0cb3
        mov ecx, dword ptr [ebx + esi*4]
        //006d6c3f e88cfeffff
        call sceneNative006d6ad0
        //006d6c44 46
        inc esi
        //006d6c45 85c0
        test eax, eax
        //006d6c47 7410
        je scene_6d6c59
        //006d6c49 8bd8
        mov ebx, eax
        //006d6c4b 8b442414
        mov eax, dword ptr [esp + 014h]
        //006d6c4f 8b4c2410
        mov ecx, dword ptr [esp + 010h]
        //006d6c53 8b54240c
        mov edx, dword ptr [esp + 0ch]
        //006d6c57 eb16
        jmp scene_6d6c6f
        scene_6d6c59:
        //006d6c59 3bf5
        cmp esi, ebp
        //006d6c5b 7cde
        jl scene_6d6c3b
        //006d6c5d 8b442414
        mov eax, dword ptr [esp + 014h]
        //006d6c61 8b4c2410
        mov ecx, dword ptr [esp + 010h]
        //006d6c65 8b54240c
        mov edx, dword ptr [esp + 0ch]
        scene_6d6c69:
        //006d6c69 33db
        xor ebx, ebx
        //006d6c6b eb02
        jmp scene_6d6c6f
        scene_6d6c6d:
        //006d6c6d 8bda
        mov ebx, edx
        scene_6d6c6f:
        //006d6c6f 891c88
        mov dword ptr [eax + ecx*4], ebx
        //006d6c72 41
        inc ecx
        //006d6c73 8b442408
        mov eax, dword ptr [esp + 8]
        //006d6c77 3b4804
        cmp ecx, dword ptr [eax + 4]
        //006d6c7a 7c95
        jl scene_6d6c11
        //006d6c7c 8bfa
        mov edi, edx
        //006d6c7e 8b2c24
        mov ebp, dword ptr [esp]
        //006d6c81 8b5c2404
        mov ebx, dword ptr [esp + 4]
        scene_6d6c85:
        //006d6c85 33c0
        xor eax, eax
        //006d6c87 837d0400
        cmp dword ptr [ebp + 4], 0
        //006d6c8b 7e17
        jle scene_6d6ca4
        //006d6c8d 8bf5
        mov esi, ebp
        //006d6c8f 8be8
        mov ebp, eax
        scene_6d6c91:
        //006d6c91 8b4608
        mov eax, dword ptr [esi + 8]
        //006d6c94 8b0ca8
        mov ecx, dword ptr [eax + ebp*4]
        //006d6c97 8bd7
        mov edx, edi
        //006d6c99 e882feffff
        call sceneNative006d6b20
        //006d6c9e 45
        inc ebp
        //006d6c9f 3b6e04
        cmp ebp, dword ptr [esi + 4]
        //006d6ca2 7ced
        jl scene_6d6c91
        scene_6d6ca4:
        //006d6ca4 83c41c
        add esp, 01ch
        //006d6ca7 5d
        pop ebp
        //006d6ca8 5e
        pop esi
        //006d6ca9 5f
        pop edi
        //006d6caa c3
        ret
    }
}
__declspec(naked) void sceneNative006d6cac() {
    __asm {
        //006d6cac 8bc1
        mov eax, ecx
        //006d6cae c70040fc9f00
        push edx
        mov edx,dword ptr [builderMethodsCell]
        mov dword ptr [eax],edx
        pop edx
        //006d6cb4 8b0d286a9b00
        mov ecx, dword ptr [defaultAllocator]
        //006d6cba 33d2
        xor edx, edx
        //006d6cbc 89500c
        mov dword ptr [eax + 0ch], edx
        //006d6cbf 895008
        mov dword ptr [eax + 8], edx
        //006d6cc2 895004
        mov dword ptr [eax + 4], edx
        //006d6cc5 894810
        mov dword ptr [eax + 010h], ecx
        //006d6cc8 8b0d286a9b00
        mov ecx, dword ptr [defaultAllocator]
        //006d6cce 89501c
        mov dword ptr [eax + 01ch], edx
        //006d6cd1 895018
        mov dword ptr [eax + 018h], edx
        //006d6cd4 895014
        mov dword ptr [eax + 014h], edx
        //006d6cd7 894820
        mov dword ptr [eax + 020h], ecx
        //006d6cda 8b0d286a9b00
        mov ecx, dword ptr [defaultAllocator]
        //006d6ce0 89502c
        mov dword ptr [eax + 02ch], edx
        //006d6ce3 895028
        mov dword ptr [eax + 028h], edx
        //006d6ce6 895024
        mov dword ptr [eax + 024h], edx
        //006d6ce9 894830
        mov dword ptr [eax + 030h], ecx
        //006d6cec 0fb64c2410
        movzx ecx, byte ptr [esp + 010h]
        //006d6cf1 884858
        mov byte ptr [eax + 058h], cl
        //006d6cf4 8b4c2404
        mov ecx, dword ptr [esp + 4]
        //006d6cf8 894850
        mov dword ptr [eax + 050h], ecx
        //006d6cfb 895034
        mov dword ptr [eax + 034h], edx
        //006d6cfe 8b4c2408
        mov ecx, dword ptr [esp + 8]
        //006d6d02 89483c
        mov dword ptr [eax + 03ch], ecx
        //006d6d05 8b4c240c
        mov ecx, dword ptr [esp + 0ch]
        //006d6d09 894854
        mov dword ptr [eax + 054h], ecx
        //006d6d0c 895048
        mov dword ptr [eax + 048h], edx
        //006d6d0f 89504c
        mov dword ptr [eax + 04ch], edx
        //006d6d12 c21000
        ret 010h
    }
}
__declspec(naked) void sceneNative006d6d18() {
    __asm {
        //006d6d18 55
        push ebp
        //006d6d19 8bec
        mov ebp, esp
        //006d6d1b 6aff
        push -1
        //006d6d1d 68da928d00
        push offset lrcSceneFileOwnerHandler006d6d18
        //006d6d22 64a100000000
        mov eax, dword ptr fs:[0]
        //006d6d28 50
        push eax
        //006d6d29 64892500000000
        mov dword ptr fs:[0], esp
        //006d6d30 83ec14
        sub esp, 014h
        //006d6d33 8965f0
        mov dword ptr [ebp - 010h], esp
        //006d6d36 897de4
        mov dword ptr [ebp - 01ch], edi
        //006d6d39 8975e8
        mov dword ptr [ebp - 018h], esi
        //006d6d3c 895dec
        mov dword ptr [ebp - 014h], ebx
        //006d6d3f 894de0
        mov dword ptr [ebp - 020h], ecx
        //006d6d42 c70140fc9f00
        push edx
        mov edx,dword ptr [builderMethodsCell]
        mov dword ptr [ecx],edx
        pop edx
        //006d6d48 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //006d6d4f c745fc01000000
        mov dword ptr [ebp - 4], 1
        //006d6d56 c745fc02000000
        mov dword ptr [ebp - 4], 2
        //006d6d5d 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //006d6d60 8b4834
        mov ecx, dword ptr [eax + 034h]
        //006d6d63 85c9
        test ecx, ecx
        //006d6d65 740c
        je scene_6d6d73
        //006d6d67 740a
        je scene_6d6d73
        //006d6d69 6a01
        push 1
        //006d6d6b e82c72ddff
        call sceneNative004adf9c
        //006d6d70 8b45e0
        mov eax, dword ptr [ebp - 020h]
        scene_6d6d73:
        //006d6d73 33db
        xor ebx, ebx
        //006d6d75 8d4814
        lea ecx, [eax + 014h]
        //006d6d78 83790400
        cmp dword ptr [ecx + 4], 0
        //006d6d7c 7e17
        jle scene_6d6d95
        scene_6d6d7e:
        //006d6d7e 8b4108
        mov eax, dword ptr [ecx + 8]
        //006d6d81 8b0c98
        mov ecx, dword ptr [eax + ebx*4]
        //006d6d84 e84310fcff
        call ReleaseGameMaterialSource
        //006d6d89 43
        inc ebx
        //006d6d8a 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //006d6d8d 8d4814
        lea ecx, [eax + 014h]
        //006d6d90 3b5904
        cmp ebx, dword ptr [ecx + 4]
        //006d6d93 7ce9
        jl scene_6d6d7e
        scene_6d6d95:
        //006d6d95 c745fc01000000
        mov dword ptr [ebp - 4], 1
        //006d6d9c 8d5024
        lea edx, [eax + 024h]
        //006d6d9f 8b582c
        mov ebx, dword ptr [eax + 02ch]
        //006d6da2 85db
        test ebx, ebx
        //006d6da4 740f
        je scene_6d6db5
        //006d6da6 8b4a0c
        mov ecx, dword ptr [edx + 0ch]
        //006d6da9 8b01
        mov eax, dword ptr [ecx]
        //006d6dab 53
        push ebx
        //006d6dac ff5024
        call dword ptr [eax + 024h]
        //006d6daf 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //006d6db2 8d4814
        lea ecx, [eax + 014h]
        scene_6d6db5:
        //006d6db5 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //006d6dbc 8b5108
        mov edx, dword ptr [ecx + 8]
        //006d6dbf 85d2
        test edx, edx
        //006d6dc1 740c
        je scene_6d6dcf
        //006d6dc3 8b490c
        mov ecx, dword ptr [ecx + 0ch]
        //006d6dc6 8b01
        mov eax, dword ptr [ecx]
        //006d6dc8 52
        push edx
        //006d6dc9 ff5024
        call dword ptr [eax + 024h]
        //006d6dcc 8b45e0
        mov eax, dword ptr [ebp - 020h]
        scene_6d6dcf:
        //006d6dcf c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //006d6dd6 8d5004
        lea edx, [eax + 4]
        //006d6dd9 8b400c
        mov eax, dword ptr [eax + 0ch]
        //006d6ddc 85c0
        test eax, eax
        //006d6dde 7409
        je scene_6d6de9
        //006d6de0 8b4a0c
        mov ecx, dword ptr [edx + 0ch]
        //006d6de3 8b11
        mov edx, dword ptr [ecx]
        //006d6de5 50
        push eax
        //006d6de6 ff5224
        call dword ptr [edx + 024h]
        scene_6d6de9:
        //006d6de9 8b7de4
        mov edi, dword ptr [ebp - 01ch]
        //006d6dec 8b75e8
        mov esi, dword ptr [ebp - 018h]
        //006d6def 8b5dec
        mov ebx, dword ptr [ebp - 014h]
        //006d6df2 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //006d6df5 64890d00000000
        mov dword ptr fs:[0], ecx
        //006d6dfc 8be5
        mov esp, ebp
        //006d6dfe 5d
        pop ebp
        //006d6dff c3
        ret
    }
}
__declspec(naked) void sceneNative006d6e80() {
    __asm {
        //006d6e80 55
        push ebp
        //006d6e81 8bec
        mov ebp, esp
        //006d6e83 6aff
        push -1
        //006d6e85 68f4928d00
        push offset lrcSceneFileOwnerHandler006d6e80
        //006d6e8a 64a100000000
        mov eax, dword ptr fs:[0]
        //006d6e90 50
        push eax
        //006d6e91 64892500000000
        mov dword ptr fs:[0], esp
        //006d6e98 83ec14
        sub esp, 014h
        //006d6e9b 8965f0
        mov dword ptr [ebp - 010h], esp
        //006d6e9e 897de4
        mov dword ptr [ebp - 01ch], edi
        //006d6ea1 8975e8
        mov dword ptr [ebp - 018h], esi
        //006d6ea4 895dec
        mov dword ptr [ebp - 014h], ebx
        //006d6ea7 894de0
        mov dword ptr [ebp - 020h], ecx
        //006d6eaa c745fc00000000
        mov dword ptr [ebp - 4], 0
        //006d6eb1 33db
        xor ebx, ebx
        //006d6eb3 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //006d6eb6 8b7004
        mov esi, dword ptr [eax + 4]
        //006d6eb9 85f6
        test esi, esi
        //006d6ebb 7e25
        jle scene_6d6ee2
        scene_6d6ebd:
        //006d6ebd 8d0c1b
        lea ecx, [ebx + ebx]
        //006d6ec0 8b5008
        mov edx, dword ptr [eax + 8]
        //006d6ec3 833c9a00
        cmp dword ptr [edx + ebx*4], 0
        //006d6ec7 7414
        je scene_6d6edd
        //006d6ec9 8b0c4a
        mov ecx, dword ptr [edx + ecx*2]
        //006d6ecc 85c9
        test ecx, ecx
        //006d6ece 740d
        je scene_6d6edd
        //006d6ed0 6a01
        push 1
        //006d6ed2 e8c570ddff
        call sceneNative004adf9c
        //006d6ed7 8b45e0
        mov eax, dword ptr [ebp - 020h]
        //006d6eda 8b7004
        mov esi, dword ptr [eax + 4]
        scene_6d6edd:
        //006d6edd 43
        inc ebx
        //006d6ede 3bde
        cmp ebx, esi
        //006d6ee0 7cdb
        jl scene_6d6ebd
        scene_6d6ee2:
        //006d6ee2 8b487c
        mov ecx, dword ptr [eax + 07ch]
        //006d6ee5 85c9
        test ecx, ecx
        //006d6ee7 740b
        je scene_6d6ef4
        //006d6ee9 7409
        je scene_6d6ef4
        //006d6eeb 8b01
        mov eax, dword ptr [ecx]
        //006d6eed 6a01
        push 1
        //006d6eef ff10
        call dword ptr [eax]
        //006d6ef1 8b45e0
        mov eax, dword ptr [ebp - 020h]
        scene_6d6ef4:
        //006d6ef4 8b8880000000
        mov ecx, dword ptr [eax + 080h]
        //006d6efa e8cd0efcff
        call ReleaseGameMaterialSource
        //006d6eff 8b55e0
        mov edx, dword ptr [ebp - 020h]
        //006d6f02 8b8288000000
        mov eax, dword ptr [edx + 088h]
        //006d6f08 85c0
        test eax, eax
        //006d6f0a 740f
        je scene_6d6f1b
        //006d6f0c 8b0d346a9b00
        mov ecx, dword ptr [stringAllocator]
        //006d6f12 8b11
        mov edx, dword ptr [ecx]
        //006d6f14 50
        push eax
        //006d6f15 ff5224
        call dword ptr [edx + 024h]
        //006d6f18 8b55e0
        mov edx, dword ptr [ebp - 020h]
        scene_6d6f1b:
        //006d6f1b 8b828c000000
        mov eax, dword ptr [edx + 08ch]
        //006d6f21 85c0
        test eax, eax
        //006d6f23 740f
        je scene_6d6f34
        //006d6f25 8b0d346a9b00
        mov ecx, dword ptr [stringAllocator]
        //006d6f2b 8b11
        mov edx, dword ptr [ecx]
        //006d6f2d 50
        push eax
        //006d6f2e ff5224
        call dword ptr [edx + 024h]
        //006d6f31 8b55e0
        mov edx, dword ptr [ebp - 020h]
        scene_6d6f34:
        //006d6f34 8b4a74
        mov ecx, dword ptr [edx + 074h]
        //006d6f37 85c9
        test ecx, ecx
        //006d6f39 740c
        je scene_6d6f47
        //006d6f3b 740a
        je scene_6d6f47
        //006d6f3d 6a01
        push 1
        //006d6f3f e83cf3ffff
        call sceneNative006d6280
        //006d6f44 8b55e0
        mov edx, dword ptr [ebp - 020h]
        scene_6d6f47:
        //006d6f47 8b4a78
        mov ecx, dword ptr [edx + 078h]
        //006d6f4a 85c9
        test ecx, ecx
        //006d6f4c 740b
        je scene_6d6f59
        //006d6f4e 7409
        je scene_6d6f59
        //006d6f50 8b01
        mov eax, dword ptr [ecx]
        //006d6f52 6a01
        push 1
        //006d6f54 ff10
        call dword ptr [eax]
        //006d6f56 8b55e0
        mov edx, dword ptr [ebp - 020h]
        scene_6d6f59:
        //006d6f59 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //006d6f60 8b4208
        mov eax, dword ptr [edx + 8]
        //006d6f63 85c0
        test eax, eax
        //006d6f65 7409
        je scene_6d6f70
        //006d6f67 8b4a0c
        mov ecx, dword ptr [edx + 0ch]
        //006d6f6a 8b11
        mov edx, dword ptr [ecx]
        //006d6f6c 50
        push eax
        //006d6f6d ff5224
        call dword ptr [edx + 024h]
        scene_6d6f70:
        //006d6f70 8b7de4
        mov edi, dword ptr [ebp - 01ch]
        //006d6f73 8b75e8
        mov esi, dword ptr [ebp - 018h]
        //006d6f76 8b5dec
        mov ebx, dword ptr [ebp - 014h]
        //006d6f79 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //006d6f7c 64890d00000000
        mov dword ptr fs:[0], ecx
        //006d6f83 8be5
        mov esp, ebp
        //006d6f85 5d
        pop ebp
        //006d6f86 c3
        ret
    }
}
__declspec(naked) void sceneNative006d7308() {
    __asm {
        //006d7308 55
        push ebp
        //006d7309 8bec
        mov ebp, esp
        //006d730b 6aff
        push -1
        //006d730d 6824938d00
        push offset lrcSceneFileOwnerHandler006d7308
        //006d7312 64a100000000
        mov eax, dword ptr fs:[0]
        //006d7318 50
        push eax
        //006d7319 64892500000000
        mov dword ptr fs:[0], esp
        //006d7320 83ec14
        sub esp, 014h
        //006d7323 8965f0
        mov dword ptr [ebp - 010h], esp
        //006d7326 897de4
        mov dword ptr [ebp - 01ch], edi
        //006d7329 8975e8
        mov dword ptr [ebp - 018h], esi
        //006d732c 895dec
        mov dword ptr [ebp - 014h], ebx
        //006d732f 894de0
        mov dword ptr [ebp - 020h], ecx
        //006d7332 c70120fc9f00
        push edx
        mov edx,dword ptr [treeMethodsCell]
        mov dword ptr [ecx],edx
        pop edx
        //006d7338 c745fc00000000
        mov dword ptr [ebp - 4], 0
        //006d733f c745fc01000000
        mov dword ptr [ebp - 4], 1
        //006d7346 8b7de0
        mov edi, dword ptr [ebp - 020h]
        //006d7349 8b4f04
        mov ecx, dword ptr [edi + 4]
        //006d734c 85c9
        test ecx, ecx
        //006d734e 7413
        je scene_6d7363
        //006d7350 740a
        je scene_6d735c
        //006d7352 6a01
        push 1
        //006d7354 e8436cddff
        call sceneNative004adf9c
        //006d7359 8b7de0
        mov edi, dword ptr [ebp - 020h]
        scene_6d735c:
        //006d735c c7470400000000
        mov dword ptr [edi + 4], 0
        scene_6d7363:
        //006d7363 33db
        xor ebx, ebx
        //006d7365 8d4708
        lea eax, [edi + 8]
        //006d7368 83780400
        cmp dword ptr [eax + 4], 0
        //006d736c 7e17
        jle scene_6d7385
        scene_6d736e:
        //006d736e 8b4008
        mov eax, dword ptr [eax + 8]
        //006d7371 8b0c98
        mov ecx, dword ptr [eax + ebx*4]
        //006d7374 e82fd00700
        call ReleaseKeyLabel
        //006d7379 43
        inc ebx
        //006d737a 8b7de0
        mov edi, dword ptr [ebp - 020h]
        //006d737d 8d4708
        lea eax, [edi + 8]
        //006d7380 3b5804
        cmp ebx, dword ptr [eax + 4]
        //006d7383 7ce9
        jl scene_6d736e
        scene_6d7385:
        //006d7385 33db
        xor ebx, ebx
        //006d7387 8d7718
        lea esi, [edi + 018h]
        //006d738a 8b5604
        mov edx, dword ptr [esi + 4]
        //006d738d 85d2
        test edx, edx
        //006d738f 7e75
        jle scene_6d7406
        //006d7391 8b4608
        mov eax, dword ptr [esi + 8]
        scene_6d7394:
        //006d7394 8d0c1b
        lea ecx, [ebx + ebx]
        //006d7397 03c9
        add ecx, ecx
        //006d7399 03c8
        add ecx, eax
        //006d739b 833900
        cmp dword ptr [ecx], 0
        //006d739e 7419
        je scene_6d73b9
        //006d73a0 8b09
        mov ecx, dword ptr [ecx]
        //006d73a2 85c9
        test ecx, ecx
        //006d73a4 7413
        je scene_6d73b9
        //006d73a6 6a01
        push 1
        //006d73a8 e8f3eeffff
        call sceneNative006d62a0
        //006d73ad 8b7de0
        mov edi, dword ptr [ebp - 020h]
        //006d73b0 8d7718
        lea esi, [edi + 018h]
        //006d73b3 8b5604
        mov edx, dword ptr [esi + 4]
        //006d73b6 8b4608
        mov eax, dword ptr [esi + 8]
        scene_6d73b9:
        //006d73b9 43
        inc ebx
        //006d73ba 3bda
        cmp ebx, edx
        //006d73bc 7cd6
        jl scene_6d7394
        scene_6d73be:
        //006d73be c745fc00000000
        mov dword ptr [ebp - 4], 0
        //006d73c5 85c0
        test eax, eax
        //006d73c7 740c
        je scene_6d73d5
        //006d73c9 8b4e0c
        mov ecx, dword ptr [esi + 0ch]
        //006d73cc 8b11
        mov edx, dword ptr [ecx]
        //006d73ce 50
        push eax
        //006d73cf ff5224
        call dword ptr [edx + 024h]
        //006d73d2 8b7de0
        mov edi, dword ptr [ebp - 020h]
        scene_6d73d5:
        //006d73d5 c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //006d73dc 8d4708
        lea eax, [edi + 8]
        //006d73df 8b5710
        mov edx, dword ptr [edi + 010h]
        //006d73e2 85d2
        test edx, edx
        //006d73e4 7409
        je scene_6d73ef
        //006d73e6 8b480c
        mov ecx, dword ptr [eax + 0ch]
        //006d73e9 8b01
        mov eax, dword ptr [ecx]
        //006d73eb 52
        push edx
        //006d73ec ff5024
        call dword ptr [eax + 024h]
        scene_6d73ef:
        //006d73ef 8b7de4
        mov edi, dword ptr [ebp - 01ch]
        //006d73f2 8b75e8
        mov esi, dword ptr [ebp - 018h]
        //006d73f5 8b5dec
        mov ebx, dword ptr [ebp - 014h]
        //006d73f8 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //006d73fb 64890d00000000
        mov dword ptr fs:[0], ecx
        //006d7402 8be5
        mov esp, ebp
        //006d7404 5d
        pop ebp
        //006d7405 c3
        ret
        scene_6d7406:
        //006d7406 8b4608
        mov eax, dword ptr [esi + 8]
        //006d7409 ebb3
        jmp scene_6d73be
    }
}
__declspec(naked) void sceneNative006d7600() {
    __asm {
        //006d7600 57
        push edi
        //006d7601 55
        push ebp
        //006d7602 56
        push esi
        //006d7603 8be9
        mov ebp, ecx
        //006d7605 837d3400
        cmp dword ptr [ebp + 034h], 0
        //006d7609 0f84a5000000
        je scene_6d76b4
        //006d760f 8b7d28
        mov edi, dword ptr [ebp + 028h]
        //006d7612 85ff
        test edi, edi
        //006d7614 0f8483000000
        je scene_6d769d
        //006d761a 8b552c
        mov edx, dword ptr [ebp + 02ch]
        //006d761d 8b44bafc
        mov eax, dword ptr [edx + edi*4 - 4]
        //006d7621 40
        inc eax
        //006d7622 8944bafc
        mov dword ptr [edx + edi*4 - 4], eax
        //006d7626 7465
        je scene_6d768d
        //006d7628 891c24
        mov dword ptr [esp], ebx
        scene_6d762b:
        //006d762b 8b5538
        mov edx, dword ptr [ebp + 038h]
        //006d762e 8b5210
        mov edx, dword ptr [edx + 010h]
        //006d7631 3b4204
        cmp eax, dword ptr [edx + 4]
        //006d7634 7c70
        jl scene_6d76a6
        //006d7636 895538
        mov dword ptr [ebp + 038h], edx
        //006d7639 8b5528
        mov edx, dword ptr [ebp + 028h]
        //006d763c 8d4aff
        lea ecx, [edx - 1]
        //006d763f 8bc2
        mov eax, edx
        //006d7641 2bc1
        sub eax, ecx
        //006d7643 48
        dec eax
        //006d7644 85c0
        test eax, eax
        //006d7646 7e2d
        jle scene_6d7675
        //006d7648 8b7d2c
        mov edi, dword ptr [ebp + 02ch]
        //006d764b 8d5c12fe
        lea ebx, [edx + edx - 2]
        //006d764f 03db
        add ebx, ebx
        //006d7651 8d043b
        lea eax, [ebx + edi]
        //006d7654 8d5c3b04
        lea ebx, [ebx + edi + 4]
        //006d7658 f7d9
        neg ecx
        //006d765a 03c9
        add ecx, ecx
        //006d765c 03c9
        add ecx, ecx
        //006d765e 03d2
        add edx, edx
        //006d7660 03d2
        add edx, edx
        //006d7662 8d5411fc
        lea edx, [ecx + edx - 4]
        //006d7666 52
        push edx
        //006d7667 53
        push ebx
        //006d7668 50
        push eax
        //006d7669 e8f2670e00
        call sceneCopyBytes
        //006d766e 83c40c
        add esp, 0ch
        //006d7671 8b4d28
        mov ecx, dword ptr [ebp + 028h]
        //006d7674 49
        dec ecx
        scene_6d7675:
        //006d7675 894d28
        mov dword ptr [ebp + 028h], ecx
        //006d7678 85c9
        test ecx, ecx
        //006d767a 741e
        je scene_6d769a
        //006d767c 8b552c
        mov edx, dword ptr [ebp + 02ch]
        //006d767f 8b448afc
        mov eax, dword ptr [edx + ecx*4 - 4]
        //006d7683 40
        inc eax
        //006d7684 89448afc
        mov dword ptr [edx + ecx*4 - 4], eax
        //006d7688 75a1
        jne scene_6d762b
        //006d768a 8b1c24
        mov ebx, dword ptr [esp]
        scene_6d768d:
        //006d768d 8b4538
        mov eax, dword ptr [ebp + 038h]
        //006d7690 8b5008
        mov edx, dword ptr [eax + 8]
        //006d7693 8b3a
        mov edi, dword ptr [edx]
        //006d7695 897d38
        mov dword ptr [ebp + 038h], edi
        //006d7698 eb03
        jmp scene_6d769d
        scene_6d769a:
        //006d769a 8b1c24
        mov ebx, dword ptr [esp]
        scene_6d769d:
        //006d769d b801000000
        mov eax, 1
        //006d76a2 59
        pop ecx
        //006d76a3 5d
        pop ebp
        //006d76a4 5f
        pop edi
        //006d76a5 c3
        ret
        scene_6d76a6:
        //006d76a6 8b1c24
        mov ebx, dword ptr [esp]
        //006d76a9 8b5208
        mov edx, dword ptr [edx + 8]
        //006d76ac 8b0482
        mov eax, dword ptr [edx + eax*4]
        //006d76af 894538
        mov dword ptr [ebp + 038h], eax
        //006d76b2 ebe9
        jmp scene_6d769d
        scene_6d76b4:
        //006d76b4 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //006d76ba 8b01
        mov eax, dword ptr [ecx]
        //006d76bc 6898000000
        push 098h
        //006d76c1 ff5010
        call dword ptr [eax + 010h]
        //006d76c4 8bf8
        mov edi, eax
        //006d76c6 85ff
        test edi, edi
        //006d76c8 7409
        je scene_6d76d3
        //006d76ca 8bcf
        mov ecx, edi
        //006d76cc e80f000000
        call ConstructGameSectorNode
        //006d76d1 eb02
        jmp scene_6d76d5
        scene_6d76d3:
        //006d76d3 33ff
        xor edi, edi
        scene_6d76d5:
        //006d76d5 897d34
        mov dword ptr [ebp + 034h], edi
        //006d76d8 897d38
        mov dword ptr [ebp + 038h], edi
        //006d76db ebc0
        jmp scene_6d769d
    }
}
__declspec(naked) void sceneNative006d7764() {
    __asm {
        //006d7764 57
        push edi
        //006d7765 56
        push esi
        //006d7766 55
        push ebp
        //006d7767 53
        push ebx
        //006d7768 56
        push esi
        //006d7769 8bd9
        mov ebx, ecx
        //006d776b c70424ffffffff
        mov dword ptr [esp], 0ffffffffh
        //006d7772 8d6b24
        lea ebp, [ebx + 024h]
        //006d7775 8b4b28
        mov ecx, dword ptr [ebx + 028h]
        //006d7778 8d5101
        lea edx, [ecx + 1]
        //006d777b 8b4324
        mov eax, dword ptr [ebx + 024h]
        //006d777e 3bd0
        cmp edx, eax
        //006d7780 7f15
        jg scene_6d7797
        //006d7782 03c9
        add ecx, ecx
        //006d7784 03c9
        add ecx, ecx
        //006d7786 034b2c
        add ecx, dword ptr [ebx + 02ch]
        //006d7789 8b0424
        mov eax, dword ptr [esp]
        //006d778c 8901
        mov dword ptr [ecx], eax
        //006d778e 8b5328
        mov edx, dword ptr [ebx + 028h]
        //006d7791 42
        inc edx
        //006d7792 895328
        mov dword ptr [ebx + 028h], edx
        //006d7795 eb5e
        jmp scene_6d77f5
        scene_6d7797:
        //006d7797 7e1a
        jle scene_6d77b3
        //006d7799 83c108
        add ecx, 8
        //006d779c b801000080
        mov eax, 080000001h
        //006d77a1 f7e9
        imul ecx
        //006d77a3 03d1
        add edx, ecx
        //006d77a5 c1fa02
        sar edx, 2
        //006d77a8 c1f91f
        sar ecx, 01fh
        //006d77ab 2bd1
        sub edx, ecx
        //006d77ad 03d2
        add edx, edx
        //006d77af 03d2
        add edx, edx
        //006d77b1 03d2
        add edx, edx
        scene_6d77b3:
        //006d77b3 8b7b30
        mov edi, dword ptr [ebx + 030h]
        //006d77b6 03d2
        add edx, edx
        //006d77b8 03d2
        add edx, edx
        //006d77ba 8b07
        mov eax, dword ptr [edi]
        //006d77bc 8bcf
        mov ecx, edi
        //006d77be 52
        push edx
        //006d77bf ff732c
        push dword ptr [ebx + 02ch]
        //006d77c2 ff5020
        call dword ptr [eax + 020h]
        //006d77c5 8bf0
        mov esi, eax
        //006d77c7 8b07
        mov eax, dword ptr [edi]
        //006d77c9 8bcf
        mov ecx, edi
        //006d77cb 56
        push esi
        //006d77cc ff5008
        call dword ptr [eax + 8]
        //006d77cf 85f6
        test esi, esi
        //006d77d1 0f84f4000000
        je scene_6d78cb
        //006d77d7 c1e802
        shr eax, 2
        //006d77da 8b5328
        mov edx, dword ptr [ebx + 028h]
        //006d77dd 894324
        mov dword ptr [ebx + 024h], eax
        //006d77e0 89732c
        mov dword ptr [ebx + 02ch], esi
        //006d77e3 03d2
        add edx, edx
        //006d77e5 03d2
        add edx, edx
        //006d77e7 03d6
        add edx, esi
        //006d77e9 8b0424
        mov eax, dword ptr [esp]
        //006d77ec 8902
        mov dword ptr [edx], eax
        //006d77ee 8b5328
        mov edx, dword ptr [ebx + 028h]
        //006d77f1 42
        inc edx
        //006d77f2 895328
        mov dword ptr [ebx + 028h], edx
        scene_6d77f5:
        //006d77f5 33ed
        xor ebp, ebp
        //006d77f7 8b4338
        mov eax, dword ptr [ebx + 038h]
        //006d77fa 83780400
        cmp dword ptr [eax + 4], 0
        //006d77fe 0f8ebc000000
        jle scene_6d78c0
        scene_6d7804:
        //006d7804 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //006d780a 8b01
        mov eax, dword ptr [ecx]
        //006d780c 6898000000
        push 098h
        //006d7811 ff5010
        call dword ptr [eax + 010h]
        //006d7814 85c0
        test eax, eax
        //006d7816 0f8480000000
        je scene_6d789c
        //006d781c 8b15306a9b00
        mov edx, dword ptr [scoreAllocator]
        //006d7822 33c9
        xor ecx, ecx
        //006d7824 8d7014
        lea esi, [eax + 014h]
        //006d7827 894808
        mov dword ptr [eax + 8], ecx
        //006d782a 894804
        mov dword ptr [eax + 4], ecx
        //006d782d 8908
        mov dword ptr [eax], ecx
        //006d782f 89500c
        mov dword ptr [eax + 0ch], edx
        //006d7832 894810
        mov dword ptr [eax + 010h], ecx
        //006d7835 89487c
        mov dword ptr [eax + 07ch], ecx
        //006d7838 898880000000
        mov dword ptr [eax + 080h], ecx
        //006d783e 898888000000
        mov dword ptr [eax + 088h], ecx
        //006d7844 89888c000000
        mov dword ptr [eax + 08ch], ecx
        //006d784a 894874
        mov dword ptr [eax + 074h], ecx
        //006d784d 894878
        mov dword ptr [eax + 078h], ecx
        //006d7850 898884000000
        mov dword ptr [eax + 084h], ecx
        //006d7856 c78090000000ffffffff
        mov dword ptr [eax + 090h], 0ffffffffh
        //006d7860 890e
        mov dword ptr [esi], ecx
        //006d7862 894e04
        mov dword ptr [esi + 4], ecx
        //006d7865 894e08
        mov dword ptr [esi + 8], ecx
        //006d7868 894e0c
        mov dword ptr [esi + 0ch], ecx
        //006d786b 894e10
        mov dword ptr [esi + 010h], ecx
        //006d786e 894e14
        mov dword ptr [esi + 014h], ecx
        //006d7871 894e18
        mov dword ptr [esi + 018h], ecx
        //006d7874 894e1c
        mov dword ptr [esi + 01ch], ecx
        //006d7877 894e20
        mov dword ptr [esi + 020h], ecx
        //006d787a 894e24
        mov dword ptr [esi + 024h], ecx
        //006d787d 894e28
        mov dword ptr [esi + 028h], ecx
        //006d7880 894e2c
        mov dword ptr [esi + 02ch], ecx
        //006d7883 ba0000803f
        mov edx, 03f800000h
        //006d7888 895620
        mov dword ptr [esi + 020h], edx
        //006d788b 895610
        mov dword ptr [esi + 010h], edx
        //006d788e 8916
        mov dword ptr [esi], edx
        //006d7890 c78094000000ffffffff
        mov dword ptr [eax + 094h], 0ffffffffh
        //006d789a eb02
        jmp scene_6d789e
        scene_6d789c:
        //006d789c 33c0
        xor eax, eax
        scene_6d789e:
        //006d789e 8b5338
        mov edx, dword ptr [ebx + 038h]
        //006d78a1 8b4a08
        mov ecx, dword ptr [edx + 8]
        //006d78a4 8904a9
        mov dword ptr [ecx + ebp*4], eax
        //006d78a7 8b7338
        mov esi, dword ptr [ebx + 038h]
        //006d78aa 8b4608
        mov eax, dword ptr [esi + 8]
        //006d78ad 8b3ca8
        mov edi, dword ptr [eax + ebp*4]
        //006d78b0 45
        inc ebp
        //006d78b1 897710
        mov dword ptr [edi + 010h], esi
        //006d78b4 8b4338
        mov eax, dword ptr [ebx + 038h]
        //006d78b7 3b6804
        cmp ebp, dword ptr [eax + 4]
        //006d78ba 0f8c44ffffff
        jl scene_6d7804
        scene_6d78c0:
        //006d78c0 b801000000
        mov eax, 1
        //006d78c5 59
        pop ecx
        //006d78c6 5b
        pop ebx
        //006d78c7 5d
        pop ebp
        //006d78c8 5e
        pop esi
        //006d78c9 5f
        pop edi
        //006d78ca c3
        ret
        scene_6d78cb:
        //006d78cb 8d4b2c
        lea ecx, [ebx + 02ch]
        //006d78ce 8d7328
        lea esi, [ebx + 028h]
        //006d78d1 8d0424
        lea eax, [esp]
        //006d78d4 6a08
        push 8
        //006d78d6 8bd5
        mov edx, ebp
        //006d78d8 50
        push eax
        //006d78d9 6a04
        push 4
        //006d78db 6a01
        push 1
        //006d78dd ff7328
        push dword ptr [ebx + 028h]
        //006d78e0 ff7330
        push dword ptr [ebx + 030h]
        //006d78e3 56
        push esi
        //006d78e4 e887f40b00
        call insertArray
        //006d78e9 e907ffffff
        jmp scene_6d77f5
    }
}
__declspec(naked) void sceneNative006d8458() {
    __asm {
        //006d8458 57
        push edi
        //006d8459 56
        push esi
        //006d845a 55
        push ebp
        //006d845b 53
        push ebx
        //006d845c 83ec0c
        sub esp, 0ch
        //006d845f 8bf9
        mov edi, ecx
        //006d8461 8b742420
        mov esi, dword ptr [esp + 020h]
        //006d8465 8b442428
        mov eax, dword ptr [esp + 028h]
        //006d8469 8b6c242c
        mov ebp, dword ptr [esp + 02ch]
        //006d846d 85c0
        test eax, eax
        //006d846f 0f847e000000
        je scene_6d84f3
        //006d8475 8b5f38
        mov ebx, dword ptr [edi + 038h]
        //006d8478 8b442428
        mov eax, dword ptr [esp + 028h]
        //006d847c 3b03
        cmp eax, dword ptr [ebx]
        //006d847e 7f12
        jg scene_6d8492
        //006d8480 8b442428
        mov eax, dword ptr [esp + 028h]
        //006d8484 8d1400
        lea edx, [eax + eax]
        //006d8487 03d2
        add edx, edx
        //006d8489 894304
        mov dword ptr [ebx + 4], eax
        //006d848c 89542408
        mov dword ptr [esp + 8], edx
        //006d8490 eb4c
        jmp scene_6d84de
        scene_6d8492:
        //006d8492 8b4b0c
        mov ecx, dword ptr [ebx + 0ch]
        //006d8495 8b542428
        mov edx, dword ptr [esp + 028h]
        //006d8499 8d1412
        lea edx, [edx + edx]
        //006d849c 890c24
        mov dword ptr [esp], ecx
        //006d849f 03d2
        add edx, edx
        //006d84a1 8b01
        mov eax, dword ptr [ecx]
        //006d84a3 89542408
        mov dword ptr [esp + 8], edx
        //006d84a7 52
        push edx
        //006d84a8 ff7308
        push dword ptr [ebx + 8]
        //006d84ab ff5020
        call dword ptr [eax + 020h]
        //006d84ae 89442404
        mov dword ptr [esp + 4], eax
        //006d84b2 8b0c24
        mov ecx, dword ptr [esp]
        //006d84b5 8b01
        mov eax, dword ptr [ecx]
        //006d84b7 8b542404
        mov edx, dword ptr [esp + 4]
        //006d84bb 52
        push edx
        //006d84bc ff5008
        call dword ptr [eax + 8]
        //006d84bf 8b542404
        mov edx, dword ptr [esp + 4]
        //006d84c3 85d2
        test edx, edx
        //006d84c5 0f84d5000000
        je scene_6d85a0
        //006d84cb 8b542428
        mov edx, dword ptr [esp + 028h]
        //006d84cf c1e802
        shr eax, 2
        //006d84d2 895304
        mov dword ptr [ebx + 4], edx
        //006d84d5 8903
        mov dword ptr [ebx], eax
        //006d84d7 8b442404
        mov eax, dword ptr [esp + 4]
        //006d84db 894308
        mov dword ptr [ebx + 8], eax
        scene_6d84de:
        //006d84de 8b5738
        mov edx, dword ptr [edi + 038h]
        //006d84e1 8b442408
        mov eax, dword ptr [esp + 8]
        //006d84e5 50
        push eax
        //006d84e6 6a00
        push 0
        //006d84e8 ff7208
        push dword ptr [edx + 8]
        //006d84eb e8305b0e00
        call sceneSetBytes
        //006d84f0 83c40c
        add esp, 0ch
        scene_6d84f3:
        //006d84f3 8b5738
        mov edx, dword ptr [edi + 038h]
        //006d84f6 0fb7442424
        movzx eax, word ptr [esp + 024h]
        //006d84fb 85f6
        test esi, esi
        //006d84fd 898290000000
        mov dword ptr [edx + 090h], eax
        //006d8503 7429
        je scene_6d852e
        //006d8505 0fb606
        movzx eax, byte ptr [esi]
        //006d8508 85c0
        test eax, eax
        //006d850a 7422
        je scene_6d852e
        //006d850c 8bce
        mov ecx, esi
        //006d850e 8b15346a9b00
        mov edx, dword ptr [stringAllocator]
        //006d8514 e85bf90c00
        call sceneDuplicateString
        //006d8519 8b5738
        mov edx, dword ptr [edi + 038h]
        //006d851c 898288000000
        mov dword ptr [edx + 088h], eax
        //006d8522 8b4738
        mov eax, dword ptr [edi + 038h]
        //006d8525 83b88800000000
        cmp dword ptr [eax + 088h], 0
        //006d852c 745d
        je scene_6d858b
        scene_6d852e:
        //006d852e f7c501000000
        test ebp, 1
        //006d8534 7412
        je scene_6d8548
        //006d8536 8b5738
        mov edx, dword ptr [edi + 038h]
        //006d8539 8b8284000000
        mov eax, dword ptr [edx + 084h]
        //006d853f 83c802
        or eax, 2
        //006d8542 898284000000
        mov dword ptr [edx + 084h], eax
        scene_6d8548:
        //006d8548 f7c502000000
        test ebp, 2
        //006d854e 7412
        je scene_6d8562
        //006d8550 8b5738
        mov edx, dword ptr [edi + 038h]
        //006d8553 8b8284000000
        mov eax, dword ptr [edx + 084h]
        //006d8559 83c804
        or eax, 4
        //006d855c 898284000000
        mov dword ptr [edx + 084h], eax
        scene_6d8562:
        //006d8562 f7c504000000
        test ebp, 4
        //006d8568 7412
        je scene_6d857c
        //006d856a 8b5738
        mov edx, dword ptr [edi + 038h]
        //006d856d 8b8284000000
        mov eax, dword ptr [edx + 084h]
        //006d8573 83c808
        or eax, 8
        //006d8576 898284000000
        mov dword ptr [edx + 084h], eax
        scene_6d857c:
        //006d857c b801000000
        mov eax, 1
        //006d8581 83c40c
        add esp, 0ch
        //006d8584 5b
        pop ebx
        //006d8585 5d
        pop ebp
        //006d8586 5e
        pop esi
        //006d8587 5f
        pop edi
        //006d8588 c21000
        ret 010h
        scene_6d858b:
        //006d858b 8b07
        mov eax, dword ptr [edi]
        //006d858d 8bcf
        mov ecx, edi
        //006d858f ff7750
        push dword ptr [edi + 050h]
        //006d8592 ff10
        call dword ptr [eax]
        //006d8594 33c0
        xor eax, eax
        //006d8596 83c40c
        add esp, 0ch
        //006d8599 5b
        pop ebx
        //006d859a 5d
        pop ebp
        //006d859b 5e
        pop esi
        //006d859c 5f
        pop edi
        //006d859d c21000
        ret 010h
        scene_6d85a0:
        //006d85a0 8b07
        mov eax, dword ptr [edi]
        //006d85a2 8bcf
        mov ecx, edi
        //006d85a4 ff7750
        push dword ptr [edi + 050h]
        //006d85a7 ff10
        call dword ptr [eax]
        //006d85a9 33c0
        xor eax, eax
        //006d85ab 83c40c
        add esp, 0ch
        //006d85ae 5b
        pop ebx
        //006d85af 5d
        pop ebp
        //006d85b0 5e
        pop esi
        //006d85b1 5f
        pop edi
        //006d85b2 c21000
        ret 010h
    }
}
__declspec(naked) void sceneNative006d85b8() {
    __asm {
        //006d85b8 8bc1
        mov eax, ecx
        //006d85ba 8b4c2404
        mov ecx, dword ptr [esp + 4]
        //006d85be 8b5038
        mov edx, dword ptr [eax + 038h]
        //006d85c1 8b01
        mov eax, dword ptr [ecx]
        //006d85c3 894214
        mov dword ptr [edx + 014h], eax
        //006d85c6 8b4104
        mov eax, dword ptr [ecx + 4]
        //006d85c9 894218
        mov dword ptr [edx + 018h], eax
        //006d85cc 8b4108
        mov eax, dword ptr [ecx + 8]
        //006d85cf 89421c
        mov dword ptr [edx + 01ch], eax
        //006d85d2 8b410c
        mov eax, dword ptr [ecx + 0ch]
        //006d85d5 894220
        mov dword ptr [edx + 020h], eax
        //006d85d8 8b4110
        mov eax, dword ptr [ecx + 010h]
        //006d85db 894224
        mov dword ptr [edx + 024h], eax
        //006d85de 8b4114
        mov eax, dword ptr [ecx + 014h]
        //006d85e1 894228
        mov dword ptr [edx + 028h], eax
        //006d85e4 8b4118
        mov eax, dword ptr [ecx + 018h]
        //006d85e7 89422c
        mov dword ptr [edx + 02ch], eax
        //006d85ea 8b411c
        mov eax, dword ptr [ecx + 01ch]
        //006d85ed 894230
        mov dword ptr [edx + 030h], eax
        //006d85f0 8b4120
        mov eax, dword ptr [ecx + 020h]
        //006d85f3 894234
        mov dword ptr [edx + 034h], eax
        //006d85f6 8b4124
        mov eax, dword ptr [ecx + 024h]
        //006d85f9 894238
        mov dword ptr [edx + 038h], eax
        //006d85fc 8b4128
        mov eax, dword ptr [ecx + 028h]
        //006d85ff 89423c
        mov dword ptr [edx + 03ch], eax
        //006d8602 8b412c
        mov eax, dword ptr [ecx + 02ch]
        //006d8605 894240
        mov dword ptr [edx + 040h], eax
        //006d8608 b801000000
        mov eax, 1
        //006d860d c20400
        ret 4
    }
}
__declspec(naked) void sceneNative006d81d8() {
    __asm {
        //006d81d8 55
        push ebp
        //006d81d9 8bec
        mov ebp, esp
        //006d81db 6aff
        push -1
        //006d81dd 6870948d00
        push offset lrcSceneFileOwnerHandler006d81d8
        //006d81e2 64a100000000
        mov eax, dword ptr fs:[0]
        //006d81e8 50
        push eax
        //006d81e9 64892500000000
        mov dword ptr fs:[0], esp
        //006d81f0 83ec2c
        sub esp, 02ch
        //006d81f3 8965f0
        mov dword ptr [ebp - 010h], esp
        //006d81f6 897dd8
        mov dword ptr [ebp - 028h], edi
        //006d81f9 8975dc
        mov dword ptr [ebp - 024h], esi
        //006d81fc 895de0
        mov dword ptr [ebp - 020h], ebx
        //006d81ff 894dec
        mov dword ptr [ebp - 014h], ecx
        //006d8202 8b4508
        mov eax, dword ptr [ebp + 8]
        //006d8205 85c0
        test eax, eax
        //006d8207 0f8575010000
        jne scene_6d8382
        //006d820d c745d000000000
        mov dword ptr [ebp - 030h], 0
        //006d8214 8b0d306a9b00
        mov ecx, dword ptr [scoreAllocator]
        //006d821a 8b01
        mov eax, dword ptr [ecx]
        //006d821c 6a10
        push 010h
        //006d821e ff5010
        call dword ptr [eax + 010h]
        //006d8221 8945e4
        mov dword ptr [ebp - 01ch], eax
        //006d8224 8945c8
        mov dword ptr [ebp - 038h], eax
        //006d8227 c745cc00000000
        mov dword ptr [ebp - 034h], 0
        //006d822e c745fc00000000
        mov dword ptr [ebp - 4], 0
        //006d8235 85c0
        test eax, eax
        //006d8237 7421
        je scene_6d825a
        //006d8239 c745cc01000000
        mov dword ptr [ebp - 034h], 1
        //006d8240 a1306a9b00
        mov eax, dword ptr [scoreAllocator]
        //006d8245 33c9
        xor ecx, ecx
        //006d8247 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //006d824a 894a08
        mov dword ptr [edx + 8], ecx
        //006d824d 894a04
        mov dword ptr [edx + 4], ecx
        //006d8250 890a
        mov dword ptr [edx], ecx
        //006d8252 89420c
        mov dword ptr [edx + 0ch], eax
        //006d8255 894dd0
        mov dword ptr [ebp - 030h], ecx
        //006d8258 eb05
        jmp scene_6d825f
        scene_6d825a:
        //006d825a 33c0
        xor eax, eax
        //006d825c 8945e4
        mov dword ptr [ebp - 01ch], eax
        scene_6d825f:
        //006d825f 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //006d8262 85c0
        test eax, eax
        //006d8264 8945d4
        mov dword ptr [ebp - 02ch], eax
        //006d8267 b800000000
        mov eax, 0
        //006d826c 0f94c0
        sete al
        //006d826f c745fcffffffff
        mov dword ptr [ebp - 4], 0ffffffffh
        //006d8276 85c0
        test eax, eax
        //006d8278 741c
        je scene_6d8296
        //006d827a 8b4dec
        mov ecx, dword ptr [ebp - 014h]
        //006d827d 8b01
        mov eax, dword ptr [ecx]
        //006d827f ff7150
        push dword ptr [ecx + 050h]
        //006d8282 ff10
        call dword ptr [eax]
        //006d8284 33c0
        xor eax, eax
        //006d8286 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //006d8289 64890d00000000
        mov dword ptr fs:[0], ecx
        //006d8290 8be5
        mov esp, ebp
        //006d8292 5d
        pop ebp
        //006d8293 c20c00
        ret 0ch
        scene_6d8296:
        //006d8296 8b75ec
        mov esi, dword ptr [ebp - 014h]
        //006d8299 8b7640
        mov esi, dword ptr [esi + 040h]
        //006d829c 8b45e4
        mov eax, dword ptr [ebp - 01ch]
        //006d829f 3b30
        cmp esi, dword ptr [eax]
        //006d82a1 7f05
        jg scene_6d82a8
        //006d82a3 897004
        mov dword ptr [eax + 4], esi
        //006d82a6 eb39
        jmp scene_6d82e1
        scene_6d82a8:
        //006d82a8 8bd0
        mov edx, eax
        //006d82aa 8b4a0c
        mov ecx, dword ptr [edx + 0ch]
        //006d82ad 8d0436
        lea eax, [esi + esi]
        //006d82b0 894de8
        mov dword ptr [ebp - 018h], ecx
        //006d82b3 03c0
        add eax, eax
        //006d82b5 03c0
        add eax, eax
        //006d82b7 8b19
        mov ebx, dword ptr [ecx]
        //006d82b9 50
        push eax
        //006d82ba ff7208
        push dword ptr [edx + 8]
        //006d82bd ff5320
        call dword ptr [ebx + 020h]
        //006d82c0 8bd8
        mov ebx, eax
        //006d82c2 8b4de8
        mov ecx, dword ptr [ebp - 018h]
        //006d82c5 8b11
        mov edx, dword ptr [ecx]
        //006d82c7 53
        push ebx
        //006d82c8 ff5208
        call dword ptr [edx + 8]
        //006d82cb 85db
        test ebx, ebx
        //006d82cd 0f8463010000
        je scene_6d8436
        //006d82d3 8b55e4
        mov edx, dword ptr [ebp - 01ch]
        //006d82d6 c1e803
        shr eax, 3
        //006d82d9 897204
        mov dword ptr [edx + 4], esi
        //006d82dc 8902
        mov dword ptr [edx], eax
        //006d82de 895a08
        mov dword ptr [edx + 8], ebx
        scene_6d82e1:
        //006d82e1 8b5dec
        mov ebx, dword ptr [ebp - 014h]
        //006d82e4 8b5b3c
        mov ebx, dword ptr [ebx + 03ch]
        //006d82e7 8d4318
        lea eax, [ebx + 018h]
        //006d82ea 8945e8
        mov dword ptr [ebp - 018h], eax
        //006d82ed 8b431c
        mov eax, dword ptr [ebx + 01ch]
        //006d82f0 8d7001
        lea esi, [eax + 1]
        //006d82f3 8b5318
        mov edx, dword ptr [ebx + 018h]
        //006d82f6 3bf2
        cmp esi, edx
        //006d82f8 7f16
        jg scene_6d8310
        //006d82fa 8d0c00
        lea ecx, [eax + eax]
        //006d82fd 03c9
        add ecx, ecx
        //006d82ff 034b20
        add ecx, dword ptr [ebx + 020h]
        //006d8302 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //006d8305 8911
        mov dword ptr [ecx], edx
        //006d8307 8b731c
        mov esi, dword ptr [ebx + 01ch]
        //006d830a 46
        inc esi
        //006d830b 89731c
        mov dword ptr [ebx + 01ch], esi
        //006d830e eb63
        jmp scene_6d8373
        scene_6d8310:
        //006d8310 7e1b
        jle scene_6d832d
        //006d8312 83c607
        add esi, 7
        //006d8315 b801000080
        mov eax, 080000001h
        //006d831a f7ee
        imul esi
        //006d831c 03d6
        add edx, esi
        //006d831e c1fa02
        sar edx, 2
        //006d8321 c1fe1f
        sar esi, 01fh
        //006d8324 2bd6
        sub edx, esi
        //006d8326 03d2
        add edx, edx
        //006d8328 03d2
        add edx, edx
        //006d832a 8d3412
        lea esi, [edx + edx]
        scene_6d832d:
        //006d832d 8b4b24
        mov ecx, dword ptr [ebx + 024h]
        //006d8330 03f6
        add esi, esi
        //006d8332 03f6
        add esi, esi
        //006d8334 894de4
        mov dword ptr [ebp - 01ch], ecx
        //006d8337 8b01
        mov eax, dword ptr [ecx]
        //006d8339 56
        push esi
        //006d833a ff7320
        push dword ptr [ebx + 020h]
        //006d833d ff5020
        call dword ptr [eax + 020h]
        //006d8340 8bf0
        mov esi, eax
        //006d8342 8b4de4
        mov ecx, dword ptr [ebp - 01ch]
        //006d8345 8b11
        mov edx, dword ptr [ecx]
        //006d8347 56
        push esi
        //006d8348 ff5208
        call dword ptr [edx + 8]
        //006d834b 85f6
        test esi, esi
        //006d834d 0f84bf000000
        je scene_6d8412
        //006d8353 c1e802
        shr eax, 2
        //006d8356 8b4b1c
        mov ecx, dword ptr [ebx + 01ch]
        //006d8359 894318
        mov dword ptr [ebx + 018h], eax
        //006d835c 8bc1
        mov eax, ecx
        //006d835e 897320
        mov dword ptr [ebx + 020h], esi
        //006d8361 03c9
        add ecx, ecx
        //006d8363 03c9
        add ecx, ecx
        //006d8365 03ce
        add ecx, esi
        //006d8367 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //006d836a 8911
        mov dword ptr [ecx], edx
        //006d836c 8b4b1c
        mov ecx, dword ptr [ebx + 01ch]
        //006d836f 41
        inc ecx
        //006d8370 894b1c
        mov dword ptr [ebx + 01ch], ecx
        scene_6d8373:
        //006d8373 85c0
        test eax, eax
        //006d8375 7c79
        jl scene_6d83f0
        //006d8377 8b45ec
        mov eax, dword ptr [ebp - 014h]
        //006d837a 8b583c
        mov ebx, dword ptr [eax + 03ch]
        //006d837d 8b45d4
        mov eax, dword ptr [ebp - 02ch]
        //006d8380 eb12
        jmp scene_6d8394
        scene_6d8382:
        //006d8382 8bc1
        mov eax, ecx
        //006d8384 8b583c
        mov ebx, dword ptr [eax + 03ch]
        //006d8387 8b4b1c
        mov ecx, dword ptr [ebx + 01ch]
        //006d838a 8b5320
        mov edx, dword ptr [ebx + 020h]
        //006d838d 8b448afc
        mov eax, dword ptr [edx + ecx*4 - 4]
        //006d8391 8945d4
        mov dword ptr [ebp - 02ch], eax
        scene_6d8394:
        //006d8394 8d4b08
        lea ecx, [ebx + 8]
        //006d8397 0fb7550c
        movzx edx, word ptr [ebp + 0ch]
        //006d839b 3b530c
        cmp edx, dword ptr [ebx + 0ch]
        //006d839e 7c0f
        jl scene_6d83af
        //006d83a0 8b4008
        mov eax, dword ptr [eax + 8]
        //006d83a3 8b5508
        mov edx, dword ptr [ebp + 8]
        //006d83a6 c704d000000000
        mov dword ptr [eax + edx*8], 0
        //006d83ad eb13
        jmp scene_6d83c2
        scene_6d83af:
        //006d83af 8b5108
        mov edx, dword ptr [ecx + 8]
        //006d83b2 0fb74d0c
        movzx ecx, word ptr [ebp + 0ch]
        //006d83b6 8b1c8a
        mov ebx, dword ptr [edx + ecx*4]
        //006d83b9 8b4008
        mov eax, dword ptr [eax + 8]
        //006d83bc 8b7508
        mov esi, dword ptr [ebp + 8]
        //006d83bf 891cf0
        mov dword ptr [eax + esi*8], ebx
        scene_6d83c2:
        //006d83c2 8b55d4
        mov edx, dword ptr [ebp - 02ch]
        //006d83c5 8b4208
        mov eax, dword ptr [edx + 8]
        //006d83c8 8b4d10
        mov ecx, dword ptr [ebp + 010h]
        //006d83cb 8b7d08
        mov edi, dword ptr [ebp + 8]
        //006d83ce 8b75dc
        mov esi, dword ptr [ebp - 024h]
        //006d83d1 8b5de0
        mov ebx, dword ptr [ebp - 020h]
        //006d83d4 894cf804
        mov dword ptr [eax + edi*8 + 4], ecx
        //006d83d8 b801000000
        mov eax, 1
        //006d83dd 8b7dd8
        mov edi, dword ptr [ebp - 028h]
        //006d83e0 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //006d83e3 64890d00000000
        mov dword ptr fs:[0], ecx
        //006d83ea 8be5
        mov esp, ebp
        //006d83ec 5d
        pop ebp
        //006d83ed c20c00
        ret 0ch
        scene_6d83f0:
        //006d83f0 8b4dec
        mov ecx, dword ptr [ebp - 014h]
        //006d83f3 8b01
        mov eax, dword ptr [ecx]
        //006d83f5 ff7150
        push dword ptr [ecx + 050h]
        //006d83f8 ff10
        call dword ptr [eax]
        //006d83fa 33c0
        xor eax, eax
        //006d83fc 8b75dc
        mov esi, dword ptr [ebp - 024h]
        //006d83ff 8b5de0
        mov ebx, dword ptr [ebp - 020h]
        //006d8402 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //006d8405 64890d00000000
        mov dword ptr fs:[0], ecx
        //006d840c 8be5
        mov esp, ebp
        //006d840e 5d
        pop ebp
        //006d840f c20c00
        ret 0ch
        scene_6d8412:
        //006d8412 8d4b20
        lea ecx, [ebx + 020h]
        //006d8415 8d731c
        lea esi, [ebx + 01ch]
        //006d8418 8d45d4
        lea eax, [ebp - 02ch]
        //006d841b 6a08
        push 8
        //006d841d 8b55e8
        mov edx, dword ptr [ebp - 018h]
        //006d8420 50
        push eax
        //006d8421 6a04
        push 4
        //006d8423 6a01
        push 1
        //006d8425 ff731c
        push dword ptr [ebx + 01ch]
        //006d8428 ff7324
        push dword ptr [ebx + 024h]
        //006d842b 56
        push esi
        //006d842c e83fe90b00
        call insertArray
        //006d8431 e93dffffff
        jmp scene_6d8373
        scene_6d8436:
        //006d8436 8b4dec
        mov ecx, dword ptr [ebp - 014h]
        //006d8439 8b01
        mov eax, dword ptr [ecx]
        //006d843b ff7150
        push dword ptr [ecx + 050h]
        //006d843e ff10
        call dword ptr [eax]
        //006d8440 33c0
        xor eax, eax
        //006d8442 8b75dc
        mov esi, dword ptr [ebp - 024h]
        //006d8445 8b5de0
        mov ebx, dword ptr [ebp - 020h]
        //006d8448 8b4df4
        mov ecx, dword ptr [ebp - 0ch]
        //006d844b 64890d00000000
        mov dword ptr fs:[0], ecx
        //006d8452 8be5
        mov esp, ebp
        //006d8454 5d
        pop ebp
        //006d8455 c20c00
        ret 0ch
    }
}
__declspec(naked) void sceneNative006d8150() {
    __asm {
        //006d8150 57
        push edi
        //006d8151 56
        push esi
        //006d8152 55
        push ebp
        //006d8153 53
        push ebx
        //006d8154 56
        push esi
        //006d8155 8bf9
        mov edi, ecx
        //006d8157 8b442418
        mov eax, dword ptr [esp + 018h]
        //006d815b 85c0
        test eax, eax
        //006d815d 7540
        jne scene_6d819f
        //006d815f 8b773c
        mov esi, dword ptr [edi + 03ch]
        //006d8162 8b6f40
        mov ebp, dword ptr [edi + 040h]
        //006d8165 3b6e08
        cmp ebp, dword ptr [esi + 8]
        //006d8168 7f05
        jg scene_6d816f
        //006d816a 896e0c
        mov dword ptr [esi + 0ch], ebp
        //006d816d eb30
        jmp scene_6d819f
        scene_6d816f:
        //006d816f 8b4e14
        mov ecx, dword ptr [esi + 014h]
        //006d8172 8d442d00
        lea eax, [ebp + ebp]
        //006d8176 03c0
        add eax, eax
        //006d8178 890c24
        mov dword ptr [esp], ecx
        //006d817b 8b11
        mov edx, dword ptr [ecx]
        //006d817d 50
        push eax
        //006d817e ff7610
        push dword ptr [esi + 010h]
        //006d8181 ff5220
        call dword ptr [edx + 020h]
        //006d8184 8bd8
        mov ebx, eax
        //006d8186 8b0c24
        mov ecx, dword ptr [esp]
        //006d8189 8b11
        mov edx, dword ptr [ecx]
        //006d818b 53
        push ebx
        //006d818c ff5208
        call dword ptr [edx + 8]
        //006d818f 85db
        test ebx, ebx
        //006d8191 742f
        je scene_6d81c2
        //006d8193 896e0c
        mov dword ptr [esi + 0ch], ebp
        //006d8196 c1e802
        shr eax, 2
        //006d8199 894608
        mov dword ptr [esi + 8], eax
        //006d819c 895e10
        mov dword ptr [esi + 010h], ebx
        scene_6d819f:
        //006d819f 8b4c241c
        mov ecx, dword ptr [esp + 01ch]
        //006d81a3 e87cbe0700
        call RegisterKeyLabel
        //006d81a8 8b573c
        mov edx, dword ptr [edi + 03ch]
        //006d81ab 8b4a10
        mov ecx, dword ptr [edx + 010h]
        //006d81ae 8b5c2418
        mov ebx, dword ptr [esp + 018h]
        //006d81b2 890499
        mov dword ptr [ecx + ebx*4], eax
        //006d81b5 b801000000
        mov eax, 1
        //006d81ba 59
        pop ecx
        //006d81bb 5b
        pop ebx
        //006d81bc 5d
        pop ebp
        //006d81bd 5e
        pop esi
        //006d81be 5f
        pop edi
        //006d81bf c20800
        ret 8
        scene_6d81c2:
        //006d81c2 8b07
        mov eax, dword ptr [edi]
        //006d81c4 8bcf
        mov ecx, edi
        //006d81c6 ff7750
        push dword ptr [edi + 050h]
        //006d81c9 ff10
        call dword ptr [eax]
        //006d81cb 33c0
        xor eax, eax
        //006d81cd 59
        pop ecx
        //006d81ce 5b
        pop ebx
        //006d81cf 5d
        pop ebp
        //006d81d0 5e
        pop esi
        //006d81d1 5f
        pop edi
        //006d81d2 c20800
        ret 8
    }
}
__declspec(naked) void sceneNative006d8610() {
    __asm {
        //006d8610 0fb7542404
        movzx edx, word ptr [esp + 4]
        //006d8615 8b4138
        mov eax, dword ptr [ecx + 038h]
        //006d8618 899094000000
        mov dword ptr [eax + 094h], edx
        //006d861e b801000000
        mov eax, 1
        //006d8623 c20400
        ret 4
    }
}
