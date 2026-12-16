// Exact original 007e07d4. Source: original_ground_endpoint_blocks.asm.
// Relocated native CALL/global references; no original EXE code is executed.
ground_007e07d4:
    PUSH edi
ground_007e07d5:
    PUSH esi
ground_007e07d6:
    PUSH ebp
ground_007e07d7:
    PUSH ebx
ground_007e07d8:
    SUB esp, 0x14
ground_007e07db:
    MOV ebp, ecx
ground_007e07dd:
    MOV eax, dword ptr [esp + 0x28]
ground_007e07e1:
    MOV ecx, dword ptr [eax + 0x6c]
ground_007e07e4:
    LEA esi, [eax + ecx]
ground_007e07e7:
    MOV dword ptr [groundRelocationBase], eax
ground_007e07ec:
    XOR edx, edx
ground_007e07ee:
    ADD dword ptr [eax + 0x50], eax
ground_007e07f1:
    ADD dword ptr [eax + 0x58], eax
ground_007e07f4:
    ADD dword ptr [eax + 0x60], eax
ground_007e07f7:
    ADD dword ptr [eax + 0x64], eax
ground_007e07fa:
    MOV dword ptr [eax + 0x6c], esi
ground_007e07fd:
    ADD dword ptr [esi], esi
ground_007e07ff:
    CMP dword ptr [esi + 4], 0
ground_007e0803:
    JLE ground_007e089f
ground_007e0809:
    LEA ebx, [edx + edx]
ground_007e080c:
    ADD ebx, ebx
ground_007e080e:
    SUB ebx, edx
ground_007e0810:
    ADD ebx, ebx
ground_007e0812:
    ADD ebx, ebx
ground_007e0814:
    SUB ebx, edx
ground_007e0816:
    ADD ebx, ebx
ground_007e0818:
    ADD ebx, ebx
ground_007e081a:
    MOV dword ptr [esp + 0x10], esi
ground_007e081e:
    MOV dword ptr [esp + 8], ebp
ground_007e0822:
    MOV ebp, ebx
ground_007e0824:
    MOV edi, dword ptr [ecx + eax + 0xc]
ground_007e0828:
    SAR edi, 1
ground_007e082a:
    ADD ebp, dword ptr [ecx + eax]
ground_007e082d:
    XOR esi, esi
ground_007e082f:
    MOV eax, dword ptr [esp + 0x10]
ground_007e0833:
    MOV dword ptr [esp + 4], ecx
ground_007e0837:
    MOV ecx, dword ptr [ebp + esi*4]
ground_007e083b:
    INC esi
ground_007e083c:
    TEST ecx, ecx
ground_007e083e:
    JE ground_007e0846
ground_007e0840:
    ADD ecx, eax
ground_007e0842:
    MOV dword ptr [ebp + esi*4 - 4], ecx
ground_007e0846:
    CMP esi, 8
ground_007e0849:
    JL ground_007e0837
ground_007e084b:
    MOV ecx, dword ptr [esp + 4]
ground_007e084f:
    MOV eax, dword ptr [esp + 0x28]
ground_007e0853:
    CMP edi, 1
ground_007e0856:
    JE ground_007e0c6f
ground_007e085c:
    XOR esi, esi
ground_007e085e:
    MOV dword ptr [esp + 0xc], ebx
ground_007e0862:
    MOV dword ptr [esp], edx
ground_007e0865:
    MOV ebx, dword ptr [esp + 0x10]
ground_007e0869:
    MOV dword ptr [esp + 4], ecx
ground_007e086d:
    MOV ecx, dword ptr [ebp + esi*4]
ground_007e0871:
    INC esi
ground_007e0872:
    TEST ecx, ecx
ground_007e0874:
    JE ground_007e087d
ground_007e0876:
    PUSH ebx
ground_007e0877:
    PUSH edi
ground_007e0878:
    CALL groundRelocateOctree
ground_007e087d:
    CMP esi, 8
ground_007e0880:
    JL ground_007e086d
ground_007e0882:
    MOV ebx, dword ptr [esp + 0xc]
ground_007e0886:
    MOV edx, dword ptr [esp]
ground_007e0889:
    MOV ecx, dword ptr [esp + 4]
ground_007e088d:
    MOV eax, dword ptr [esp + 0x28]
ground_007e0891:
    ADD ebx, 0x2c
ground_007e0894:
    INC edx
ground_007e0895:
    CMP edx, dword ptr [ecx + eax + 4]
ground_007e0899:
    JL ground_007e0822
ground_007e089b:
    MOV ebp, dword ptr [esp + 8]
ground_007e089f:
    LEA edx, [ebp + 0x2c]
ground_007e08a2:
    MOV ebx, dword ptr [eax]
ground_007e08a4:
    MOV esi, dword ptr [eax + 4]
ground_007e08a7:
    MOV dword ptr [edx], ebx
ground_007e08a9:
    MOV edi, dword ptr [eax + 8]
ground_007e08ac:
    MOV ebx, dword ptr [eax + 0xc]
ground_007e08af:
    MOV dword ptr [edx + 4], esi
ground_007e08b2:
    MOV dword ptr [edx + 8], edi
ground_007e08b5:
    MOV dword ptr [edx + 0xc], ebx
ground_007e08b8:
    MOV ebx, dword ptr [eax + 0x10]
ground_007e08bb:
    MOV dword ptr [edx + 0x10], ebx
ground_007e08be:
    MOV ebx, dword ptr [eax + 0x14]
ground_007e08c1:
    MOV dword ptr [edx + 0x14], ebx
ground_007e08c4:
    MOV ebx, dword ptr [eax + 0x18]
ground_007e08c7:
    MOV dword ptr [edx + 0x18], ebx
ground_007e08ca:
    MOV ebx, dword ptr [eax + 0x1c]
ground_007e08cd:
    MOV dword ptr [edx + 0x1c], ebx
ground_007e08d0:
    MOV ebx, dword ptr [eax + 0x20]
ground_007e08d3:
    MOV dword ptr [edx + 0x20], ebx
ground_007e08d6:
    MOV ebx, dword ptr [eax + 0x24]
ground_007e08d9:
    MOV dword ptr [edx + 0x24], ebx
ground_007e08dc:
    MOV ebx, dword ptr [eax + 0x28]
ground_007e08df:
    MOV dword ptr [edx + 0x28], ebx
ground_007e08e2:
    MOV ebx, dword ptr [eax + 0x2c]
ground_007e08e5:
    MOV dword ptr [edx + 0x2c], ebx
ground_007e08e8:
    MOV ebx, dword ptr [eax + 0x30]
ground_007e08eb:
    MOV dword ptr [edx + 0x30], ebx
ground_007e08ee:
    MOV ebx, dword ptr [eax + 0x34]
ground_007e08f1:
    MOV dword ptr [edx + 0x34], ebx
ground_007e08f4:
    MOV ebx, dword ptr [eax + 0x38]
ground_007e08f7:
    MOV dword ptr [edx + 0x38], ebx
ground_007e08fa:
    MOV ebx, dword ptr [eax + 0x3c]
ground_007e08fd:
    MOV dword ptr [edx + 0x3c], ebx
ground_007e0900:
    MOV ebx, dword ptr [eax + 0x40]
ground_007e0903:
    MOV dword ptr [edx + 0x40], ebx
ground_007e0906:
    MOV ebx, dword ptr [eax + 0x44]
ground_007e0909:
    MOV dword ptr [edx + 0x44], ebx
ground_007e090c:
    MOV ebx, dword ptr [eax + 0x48]
ground_007e090f:
    MOV dword ptr [edx + 0x48], ebx
ground_007e0912:
    MOV ebx, dword ptr [eax + 0x4c]
ground_007e0915:
    MOV dword ptr [edx + 0x4c], ebx
ground_007e0918:
    MOV ebx, dword ptr [eax + 0x50]
ground_007e091b:
    MOV dword ptr [edx + 0x50], ebx
ground_007e091e:
    MOV ebx, dword ptr [eax + 0x54]
ground_007e0921:
    MOV dword ptr [edx + 0x54], ebx
ground_007e0924:
    MOV ebx, dword ptr [eax + 0x58]
ground_007e0927:
    MOV dword ptr [edx + 0x58], ebx
ground_007e092a:
    MOV ebx, dword ptr [eax + 0x5c]
ground_007e092d:
    MOV dword ptr [edx + 0x5c], ebx
ground_007e0930:
    MOV ebx, dword ptr [eax + 0x60]
ground_007e0933:
    MOV dword ptr [edx + 0x60], ebx
ground_007e0936:
    MOV ebx, dword ptr [eax + 0x64]
ground_007e0939:
    MOV dword ptr [edx + 0x64], ebx
ground_007e093c:
    MOV ebx, dword ptr [eax + 0x68]
ground_007e093f:
    MOV eax, dword ptr [eax + 0x6c]
ground_007e0942:
    MOV dword ptr [edx + 0x68], ebx
ground_007e0945:
    MOV dword ptr [edx + 0x6c], eax
ground_007e0948:
    MOV esi, dword ptr [ebp + 0x88]
ground_007e094e:
    MOV eax, dword ptr [ebp + 0x14]
ground_007e0951:
    SHL eax, 5
ground_007e0954:
    CMP eax, esi
ground_007e0956:
    JL ground_007e0afe
ground_007e095c:
    MOV edx, dword ptr [ebp + 0x18]
ground_007e095f:
    CMP edx, esi
ground_007e0961:
    JL ground_007e0a38
ground_007e0967:
    JLE ground_007e0a30
ground_007e096d:
    MOV dword ptr [ebp + 0x18], esi
ground_007e0970:
    MOV eax, esi
ground_007e0972:
    DEC edx
ground_007e0973:
    CMP esi, edx
ground_007e0975:
    JLE ground_007e097b
ground_007e0977:
    MOV eax, edx
ground_007e0979:
    MOV edx, esi
ground_007e097b:
    INC edx
ground_007e097c:
    CMP eax, edx
ground_007e097e:
    JE ground_007e09ae
ground_007e0980:
    MOV ecx, eax
ground_007e0982:
    AND ecx, 0x1f
ground_007e0985:
    JE ground_007e09ae
ground_007e0987:
    MOV edi, eax
ground_007e0989:
    SAR edi, 5
ground_007e098c:
    XOR esi, esi
ground_007e098e:
    MOV ebx, 1
ground_007e0993:
    SHL ebx, cl
ground_007e0995:
    TEST ecx, ecx
ground_007e0997:
    JE ground_007e09a6
ground_007e0999:
    CMP eax, edx
ground_007e099b:
    JGE ground_007e09a6
ground_007e099d:
    OR esi, ebx
ground_007e099f:
    ADD ebx, ebx
ground_007e09a1:
    INC eax
ground_007e09a2:
    TEST al, 0x1f
ground_007e09a4:
    JNE ground_007e0999
ground_007e09a6:
    MOV ebx, dword ptr [ebp + 0x1c]
ground_007e09a9:
    NOT esi
ground_007e09ab:
    AND dword ptr [ebx + edi*4], esi
ground_007e09ae:
    MOV esi, edx
ground_007e09b0:
    AND esi, 0x1f
ground_007e09b3:
    JE ground_007e09fa
ground_007e09b5:
    MOV ebx, edx
ground_007e09b7:
    SAR ebx, 5
ground_007e09ba:
    XOR edi, edi
ground_007e09bc:
    MOV dword ptr [esp + 0xc], edi
ground_007e09c0:
    LEA ecx, [edx - 1]
ground_007e09c3:
    MOV edi, 1
ground_007e09c8:
    SHL edi, cl
ground_007e09ca:
    MOV dword ptr [esp + 0x10], edi
ground_007e09ce:
    TEST esi, esi
ground_007e09d0:
    JE ground_007e09ee
ground_007e09d2:
    MOV esi, edi
ground_007e09d4:
    MOV edi, dword ptr [esp + 0xc]
ground_007e09d8:
    CMP edx, eax
ground_007e09da:
    JLE ground_007e0c46
ground_007e09e0:
    OR edi, esi
ground_007e09e2:
    SAR esi, 1
ground_007e09e4:
    DEC edx
ground_007e09e5:
    TEST dl, 0x1f
ground_007e09e8:
    JNE ground_007e09d8
ground_007e09ea:
    MOV dword ptr [esp + 0xc], edi
ground_007e09ee:
    MOV edi, dword ptr [ebp + 0x1c]
ground_007e09f1:
    MOV esi, dword ptr [esp + 0xc]
ground_007e09f5:
    NOT esi
ground_007e09f7:
    AND dword ptr [edi + ebx*4], esi
ground_007e09fa:
    CMP edx, eax
ground_007e09fc:
    JNE ground_007e0a09
ground_007e09fe:
    MOV ebx, dword ptr [ebp + 0x1c]
ground_007e0a01:
    MOV edx, dword ptr [ebp + 0x18]
ground_007e0a04:
    JMP ground_007e0c29
ground_007e0a09:
    SUB edx, eax
ground_007e0a0b:
    INC edx
ground_007e0a0c:
    SAR edx, 3
ground_007e0a0f:
    SAR eax, 5
ground_007e0a12:
    ADD eax, eax
ground_007e0a14:
    ADD eax, eax
ground_007e0a16:
    ADD eax, dword ptr [ebp + 0x1c]
ground_007e0a19:
    PUSH edx
ground_007e0a1a:
    PUSH 0
ground_007e0a1c:
    PUSH eax
ground_007e0a1d:
    CALL groundMemset
ground_007e0a22:
    ADD esp, 0xc
ground_007e0a25:
    MOV ebx, dword ptr [ebp + 0x1c]
ground_007e0a28:
    MOV edx, dword ptr [ebp + 0x18]
ground_007e0a2b:
    JMP ground_007e0c29
ground_007e0a30:
    MOV ebx, dword ptr [ebp + 0x1c]
ground_007e0a33:
    JMP ground_007e0c29
ground_007e0a38:
    MOV dword ptr [ebp + 0x18], esi
ground_007e0a3b:
    MOV eax, edx
ground_007e0a3d:
    DEC esi
ground_007e0a3e:
    CMP edx, esi
ground_007e0a40:
    JLE ground_007e0a46
ground_007e0a42:
    MOV eax, esi
ground_007e0a44:
    MOV esi, edx
ground_007e0a46:
    INC esi
ground_007e0a47:
    CMP eax, esi
ground_007e0a49:
    JE ground_007e0a79
ground_007e0a4b:
    MOV ecx, eax
ground_007e0a4d:
    AND ecx, 0x1f
ground_007e0a50:
    JE ground_007e0a79
ground_007e0a52:
    MOV edi, eax
ground_007e0a54:
    SAR edi, 5
ground_007e0a57:
    XOR ebx, ebx
ground_007e0a59:
    MOV edx, 1
ground_007e0a5e:
    SHL edx, cl
ground_007e0a60:
    TEST ecx, ecx
ground_007e0a62:
    JE ground_007e0a71
ground_007e0a64:
    CMP eax, esi
ground_007e0a66:
    JGE ground_007e0a71
ground_007e0a68:
    OR ebx, edx
ground_007e0a6a:
    ADD edx, edx
ground_007e0a6c:
    INC eax
ground_007e0a6d:
    TEST al, 0x1f
ground_007e0a6f:
    JNE ground_007e0a64
ground_007e0a71:
    MOV edx, dword ptr [ebp + 0x1c]
ground_007e0a74:
    NOT ebx
ground_007e0a76:
    AND dword ptr [edx + edi*4], ebx
ground_007e0a79:
    MOV ebx, esi
ground_007e0a7b:
    AND ebx, 0x1f
ground_007e0a7e:
    JE ground_007e0ac8
ground_007e0a80:
    MOV edx, esi
ground_007e0a82:
    SAR edx, 5
ground_007e0a85:
    XOR edi, edi
ground_007e0a87:
    MOV dword ptr [esp + 0xc], edi
ground_007e0a8b:
    LEA ecx, [esi - 1]
ground_007e0a8e:
    MOV edi, 1
ground_007e0a93:
    SHL edi, cl
ground_007e0a95:
    MOV dword ptr [esp + 0x10], edi
ground_007e0a99:
    TEST ebx, ebx
ground_007e0a9b:
    JE ground_007e0abc
ground_007e0a9d:
    MOV ebx, edi
ground_007e0a9f:
    MOV edi, dword ptr [esp + 0xc]
ground_007e0aa3:
    CMP esi, eax
ground_007e0aa5:
    JLE ground_007e0c4f
ground_007e0aab:
    OR edi, ebx
ground_007e0aad:
    SAR ebx, 1
ground_007e0aaf:
    DEC esi
ground_007e0ab0:
    TEST esi, 0x1f
ground_007e0ab6:
    JNE ground_007e0aa3
ground_007e0ab8:
    MOV dword ptr [esp + 0xc], edi
ground_007e0abc:
    MOV edi, dword ptr [ebp + 0x1c]
ground_007e0abf:
    MOV ebx, dword ptr [esp + 0xc]
ground_007e0ac3:
    NOT ebx
ground_007e0ac5:
    AND dword ptr [edi + edx*4], ebx
ground_007e0ac8:
    CMP esi, eax
ground_007e0aca:
    JNE ground_007e0ad7
ground_007e0acc:
    MOV ebx, dword ptr [ebp + 0x1c]
ground_007e0acf:
    MOV edx, dword ptr [ebp + 0x18]
ground_007e0ad2:
    JMP ground_007e0c29
ground_007e0ad7:
    SUB esi, eax
ground_007e0ad9:
    INC esi
ground_007e0ada:
    SAR esi, 3
ground_007e0add:
    SAR eax, 5
ground_007e0ae0:
    ADD eax, eax
ground_007e0ae2:
    ADD eax, eax
ground_007e0ae4:
    ADD eax, dword ptr [ebp + 0x1c]
ground_007e0ae7:
    PUSH esi
ground_007e0ae8:
    PUSH 0
ground_007e0aea:
    PUSH eax
ground_007e0aeb:
    CALL groundMemset
ground_007e0af0:
    ADD esp, 0xc
ground_007e0af3:
    MOV ebx, dword ptr [ebp + 0x1c]
ground_007e0af6:
    MOV edx, dword ptr [ebp + 0x18]
ground_007e0af9:
    JMP ground_007e0c29
ground_007e0afe:
    MOV edi, dword ptr [ebp + 0x20]
ground_007e0b01:
    MOV edx, dword ptr [edi]
ground_007e0b03:
    LEA eax, [esi + 0x1f]
ground_007e0b06:
    SAR eax, 5
ground_007e0b09:
    ADD eax, eax
ground_007e0b0b:
    ADD eax, eax
ground_007e0b0d:
    PUSH eax
ground_007e0b0e:
    MOV ecx, edi
ground_007e0b10:
    PUSH dword ptr [ebp + 0x1c]
ground_007e0b13:
    CALL dword ptr [edx + 0x20]
ground_007e0b16:
    MOV ebx, eax
ground_007e0b18:
    MOV edx, dword ptr [edi]
ground_007e0b1a:
    MOV ecx, edi
ground_007e0b1c:
    PUSH ebx
ground_007e0b1d:
    CALL dword ptr [edx + 8]
ground_007e0b20:
    TEST ebx, ebx
ground_007e0b22:
    JE ground_007e0c67
ground_007e0b28:
    MOV ecx, 0xffffffff
ground_007e0b2d:
    MOV edx, dword ptr [ebp + 0x18]
ground_007e0b30:
    CMP edx, esi
ground_007e0b32:
    JGE ground_007e0b36
ground_007e0b34:
    MOV ecx, edx
ground_007e0b36:
    MOV dword ptr [ebp + 0x18], esi
ground_007e0b39:
    SHR eax, 2
ground_007e0b3c:
    TEST ecx, ecx
ground_007e0b3e:
    MOV dword ptr [ebp + 0x14], eax
ground_007e0b41:
    MOV dword ptr [ebp + 0x1c], ebx
ground_007e0b44:
    JL ground_007e0c26
ground_007e0b4a:
    MOV edi, ecx
ground_007e0b4c:
    SHL eax, 5
ground_007e0b4f:
    DEC eax
ground_007e0b50:
    CMP ecx, eax
ground_007e0b52:
    JLE ground_007e0b58
ground_007e0b54:
    MOV edi, eax
ground_007e0b56:
    MOV eax, ecx
ground_007e0b58:
    INC eax
ground_007e0b59:
    CMP edi, eax
ground_007e0b5b:
    JE ground_007e0ba7
ground_007e0b5d:
    MOV ecx, edi
ground_007e0b5f:
    AND ecx, 0x1f
ground_007e0b62:
    JE ground_007e0ba7
ground_007e0b64:
    MOV edx, edi
ground_007e0b66:
    SAR edx, 5
ground_007e0b69:
    XOR esi, esi
ground_007e0b6b:
    MOV dword ptr [esp + 0xc], esi
ground_007e0b6f:
    MOV esi, 1
ground_007e0b74:
    SHL esi, cl
ground_007e0b76:
    TEST ecx, ecx
ground_007e0b78:
    MOV dword ptr [esp + 0x10], esi
ground_007e0b7c:
    JE ground_007e0b9b
ground_007e0b7e:
    MOV ecx, dword ptr [esp + 0xc]
ground_007e0b82:
    CMP edi, eax
ground_007e0b84:
    JGE ground_007e0c58
ground_007e0b8a:
    OR ecx, esi
ground_007e0b8c:
    ADD esi, esi
ground_007e0b8e:
    INC edi
ground_007e0b8f:
    TEST edi, 0x1f
ground_007e0b95:
    JNE ground_007e0b82
ground_007e0b97:
    MOV dword ptr [esp + 0xc], ecx
ground_007e0b9b:
    MOV esi, dword ptr [esp + 0xc]
ground_007e0b9f:
    NOT esi
ground_007e0ba1:
    AND dword ptr [ebx + edx*4], esi
ground_007e0ba4:
    MOV ebx, dword ptr [ebp + 0x1c]
ground_007e0ba7:
    MOV edx, eax
ground_007e0ba9:
    AND edx, 0x1f
ground_007e0bac:
    JE ground_007e0bfa
ground_007e0bae:
    MOV esi, eax
ground_007e0bb0:
    SAR esi, 5
ground_007e0bb3:
    LEA ecx, [eax - 1]
ground_007e0bb6:
    MOV dword ptr [esp + 4], esi
ground_007e0bba:
    XOR esi, esi
ground_007e0bbc:
    MOV dword ptr [esp + 0xc], esi
ground_007e0bc0:
    MOV esi, 1
ground_007e0bc5:
    SHL esi, cl
ground_007e0bc7:
    TEST edx, edx
ground_007e0bc9:
    MOV dword ptr [esp + 0x10], esi
ground_007e0bcd:
    JE ground_007e0bea
ground_007e0bcf:
    MOV edx, esi
ground_007e0bd1:
    MOV esi, dword ptr [esp + 0xc]
ground_007e0bd5:
    CMP eax, edi
ground_007e0bd7:
    JLE ground_007e0c61
ground_007e0bdd:
    OR esi, edx
ground_007e0bdf:
    SAR edx, 1
ground_007e0be1:
    DEC eax
ground_007e0be2:
    TEST al, 0x1f
ground_007e0be4:
    JNE ground_007e0bd5
ground_007e0be6:
    MOV dword ptr [esp + 0xc], esi
ground_007e0bea:
    MOV edx, dword ptr [esp + 0xc]
ground_007e0bee:
    NOT edx
ground_007e0bf0:
    MOV esi, dword ptr [esp + 4]
ground_007e0bf4:
    AND dword ptr [ebx + esi*4], edx
ground_007e0bf7:
    MOV ebx, dword ptr [ebp + 0x1c]
ground_007e0bfa:
    CMP eax, edi
ground_007e0bfc:
    JNE ground_007e0c03
ground_007e0bfe:
    MOV edx, dword ptr [ebp + 0x18]
ground_007e0c01:
    JMP ground_007e0c29
ground_007e0c03:
    SUB eax, edi
ground_007e0c05:
    INC eax
ground_007e0c06:
    SAR eax, 3
ground_007e0c09:
    SAR edi, 5
ground_007e0c0c:
    ADD edi, edi
ground_007e0c0e:
    ADD edi, edi
ground_007e0c10:
    ADD ebx, edi
ground_007e0c12:
    PUSH eax
ground_007e0c13:
    PUSH 0
ground_007e0c15:
    PUSH ebx
ground_007e0c16:
    CALL groundMemset
ground_007e0c1b:
    ADD esp, 0xc
ground_007e0c1e:
    MOV ebx, dword ptr [ebp + 0x1c]
ground_007e0c21:
    MOV edx, dword ptr [ebp + 0x18]
ground_007e0c24:
    JMP ground_007e0c29
ground_007e0c26:
    MOV edx, dword ptr [ebp + 0x18]
ground_007e0c29:
    ADD edx, 0x1f
ground_007e0c2c:
    SAR edx, 5
ground_007e0c2f:
    ADD edx, edx
ground_007e0c31:
    ADD edx, edx
ground_007e0c33:
    PUSH edx
ground_007e0c34:
    PUSH 0
ground_007e0c36:
    PUSH ebx
ground_007e0c37:
    CALL groundMemset
ground_007e0c3c:
    ADD esp, 0x20
ground_007e0c3f:
    POP ebx
ground_007e0c40:
    POP ebp
ground_007e0c41:
    POP esi
ground_007e0c42:
    POP edi
ground_007e0c43:
    RET 4
ground_007e0c46:
    MOV dword ptr [esp + 0xc], edi
ground_007e0c4a:
    JMP ground_007e09ee
ground_007e0c4f:
    MOV dword ptr [esp + 0xc], edi
ground_007e0c53:
    JMP ground_007e0abc
ground_007e0c58:
    MOV dword ptr [esp + 0xc], ecx
ground_007e0c5c:
    JMP ground_007e0b9b
ground_007e0c61:
    MOV dword ptr [esp + 0xc], esi
ground_007e0c65:
    JMP ground_007e0bea
ground_007e0c67:
    MOV ebx, dword ptr [ebp + 0x1c]
ground_007e0c6a:
    MOV edx, dword ptr [ebp + 0x18]
ground_007e0c6d:
    JMP ground_007e0c29
ground_007e0c6f:
    XOR esi, esi
ground_007e0c71:
    MOV edi, dword ptr [esp + 0x10]
ground_007e0c75:
    MOV dword ptr [esp], edx
ground_007e0c78:
    MOV dword ptr [esp + 4], ecx
ground_007e0c7c:
    MOV ecx, dword ptr [ebp + esi*4]
ground_007e0c80:
    INC esi
ground_007e0c81:
    TEST ecx, ecx
ground_007e0c83:
    JE ground_007e0c8b
ground_007e0c85:
    PUSH edi
ground_007e0c86:
    CALL groundRelocateHierarchy
ground_007e0c8b:
    CMP esi, 8
ground_007e0c8e:
    JL ground_007e0c7c
ground_007e0c90:
    MOV edx, dword ptr [esp]
ground_007e0c93:
    MOV ecx, dword ptr [esp + 4]
ground_007e0c97:
    MOV eax, dword ptr [esp + 0x28]
ground_007e0c9b:
    JMP ground_007e0891
