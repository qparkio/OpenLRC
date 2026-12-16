//Native 0071d800 from output/garage_legacy_bparser_virtual_methods; complete source body and original ownership.
script_0071d800:
    PUSH EDI
script_0071d801:
    PUSH ESI
script_0071d802:
    PUSH EBP
script_0071d803:
    PUSH EBX
script_0071d804:
    SUB ESP,0x2c
script_0071d807:
    MOV EBP,ECX
script_0071d809:
    MOVZX EAX,byte ptr [EBP + 0xa3]
script_0071d810:
    TEST EAX,EAX
script_0071d812:
    JZ script_0071d81f
script_0071d814:
    MOV EDX,dword ptr [EBP + 0x84]
script_0071d81a:
    LEA EBX,[EBP + 0x58]
script_0071d81d:
    JMP script_0071d851
script_0071d81f:
    CMP dword ptr [EBP + 0x94],0x0
script_0071d826:
    JZ script_0071d833
script_0071d828:
    MOV EDX,dword ptr [EBP + 0x84]
script_0071d82e:
    LEA EBX,[EBP + 0x58]
script_0071d831:
    JMP script_0071d851
script_0071d833:
    LEA EBX,[EBP + 0x58]
script_0071d836:
    MOV EDX,dword ptr [EBP + 0x84]
script_0071d83c:
    CMP EDX,dword ptr [EBX + 0x4]
script_0071d83f:
    JL script_0071d851
script_0071d841:
    XOR EAX,EAX
script_0071d843:
    XOR EDX,EDX
script_0071d845:
    MOV dword ptr [EBP + 0x4c],EAX
script_0071d848:
    MOV dword ptr [EBX + 0x4],EAX
script_0071d84b:
    MOV dword ptr [EBP + 0x84],EAX
script_0071d851:
    MOV dword ptr [EBP + 0x88],EDX
script_0071d857:
    CMP EDX,dword ptr [EBX + 0x4]
script_0071d85a:
    JGE script_0071d8fd
script_0071d860:
    MOV EAX,dword ptr [EBX + 0x8]
script_0071d863:
    LEA EDX,[EDX + EDX*0x4]
script_0071d866:
    MOV EAX,dword ptr [EAX + EDX*0x4 + 0x10]
script_0071d86a:
    TEST EAX,EAX
script_0071d86c:
    JL script_0071db47
script_0071d872:
    MOV EDX,dword ptr [EBP + 0x50]
script_0071d875:
    ADD EDX,EAX
script_0071d877:
    MOV dword ptr [ESP + 0x20],EDX
script_0071d87b:
    JZ script_0071dafc
script_0071d881:
    MOV EDI,EDX
script_0071d883:
    XOR EAX,EAX
script_0071d885:
    MOV DH,byte ptr [EDI]
script_0071d887:
    MOV ECX,EDI
script_0071d889:
    TEST DH,DH
script_0071d88b:
    JZ script_0071d895
script_0071d88d:
    INC ECX
script_0071d88e:
    INC EAX
script_0071d88f:
    MOV DL,byte ptr [ECX]
script_0071d891:
    TEST DL,DL
script_0071d893:
    JNZ script_0071d88d
script_0071d895:
    MOV EDI,EAX
script_0071d897:
    INC EDI
script_0071d898:
    CMP EDI,dword ptr [EBP + 0x68]
script_0071d89b:
    JG script_0071d8a5
script_0071d89d:
    MOV dword ptr [EBP + 0x6c],EDI
script_0071d8a0:
    MOV ESI,dword ptr [EBP + 0x70]
script_0071d8a3:
    JMP script_0071d8d1
script_0071d8a5:
    MOV ECX,dword ptr [EBP + 0x74]
script_0071d8a8:
    MOV EDX,dword ptr [ECX]
script_0071d8aa:
    MOV dword ptr [ESP + 0x24],ECX
script_0071d8ae:
    PUSH EDI
script_0071d8af:
    PUSH dword ptr [EBP + 0x70]
script_0071d8b2:
    CALL dword ptr [EDX + 0x20]
script_0071d8b5:
    MOV ESI,EAX
script_0071d8b7:
    MOV ECX,dword ptr [ESP + 0x24]
script_0071d8bb:
    MOV EDX,dword ptr [ECX]
script_0071d8bd:
    PUSH ESI
script_0071d8be:
    CALL dword ptr [EDX + 0x8]
script_0071d8c1:
    TEST ESI,ESI
script_0071d8c3:
    JZ script_0071d8e0
script_0071d8c5:
    MOV dword ptr [EBP + 0x6c],EDI
script_0071d8c8:
    SHR EAX,0x0
script_0071d8cb:
    MOV dword ptr [EBP + 0x68],EAX
script_0071d8ce:
    MOV dword ptr [EBP + 0x70],ESI
script_0071d8d1:
    PUSH EDI
script_0071d8d2:
    MOV EDX,dword ptr [ESP + 0x24]
script_0071d8d6:
    PUSH EDX
script_0071d8d7:
    PUSH ESI
script_0071d8d8:
    CALL scriptCopyBytes
script_0071d8dd:
    ADD ESP,0xc
script_0071d8e0:
    MOV EAX,dword ptr [EBP + 0x84]
script_0071d8e6:
    LEA EDX,[EAX + 0x1]
script_0071d8e9:
    LEA EDI,[EAX + EAX*0x4]
script_0071d8ec:
    MOV dword ptr [EBP + 0x84],EDX
script_0071d8f2:
    MOV ESI,dword ptr [EBX + 0x8]
script_0071d8f5:
    MOV ESI,dword ptr [ESI + EDI*0x4]
script_0071d8f8:
    JMP script_0071da9a
script_0071d8fd:
    MOV EAX,dword ptr [EBP]
script_0071d900:
    MOV ECX,EBP
script_0071d902:
    CALL dword ptr [EAX + 0x1c]
script_0071d905:
    MOV ESI,EAX
script_0071d907:
    MOV EDX,dword ptr [EBP]
script_0071d90a:
    MOV ECX,EBP
script_0071d90c:
    CALL dword ptr [EDX + 0x20]
script_0071d90f:
    MOV EDI,EAX
script_0071d911:
    TEST EDI,EDI
script_0071d913:
    JZ script_0071dfae
script_0071d919:
    XOR EAX,EAX
script_0071d91b:
    MOV DH,byte ptr [EDI]
script_0071d91d:
    MOV ECX,EDI
script_0071d91f:
    TEST DH,DH
script_0071d921:
    JZ script_0071d92b
script_0071d923:
    INC ECX
script_0071d924:
    INC EAX
script_0071d925:
    MOV DL,byte ptr [ECX]
script_0071d927:
    TEST DL,DL
script_0071d929:
    JNZ script_0071d923
script_0071d92b:
    INC EAX
script_0071d92c:
    CMP EAX,dword ptr [EBP + 0x68]
script_0071d92f:
    MOV dword ptr [ESP + 0x28],EAX
script_0071d933:
    JG script_0071d943
script_0071d935:
    MOV EDX,EAX
script_0071d937:
    MOV dword ptr [EBP + 0x6c],EDX
script_0071d93a:
    MOV EDX,dword ptr [EBP + 0x70]
script_0071d93d:
    MOV dword ptr [ESP + 0x18],EDX
script_0071d941:
    JMP script_0071d97d
script_0071d943:
    MOV ECX,dword ptr [EBP + 0x74]
script_0071d946:
    MOV EDX,dword ptr [ECX]
script_0071d948:
    MOV dword ptr [ESP + 0x24],ECX
script_0071d94c:
    PUSH EAX
script_0071d94d:
    PUSH dword ptr [EBP + 0x70]
script_0071d950:
    CALL dword ptr [EDX + 0x20]
script_0071d953:
    MOV dword ptr [ESP + 0x18],EAX
script_0071d957:
    MOV ECX,dword ptr [ESP + 0x24]
script_0071d95b:
    MOV EDX,dword ptr [ECX]
script_0071d95d:
    PUSH EAX
script_0071d95e:
    CALL dword ptr [EDX + 0x8]
script_0071d961:
    MOV EDX,dword ptr [ESP + 0x18]
script_0071d965:
    TEST EDX,EDX
script_0071d967:
    JZ script_0071d990
script_0071d969:
    MOV EDX,dword ptr [ESP + 0x28]
script_0071d96d:
    SHR EAX,0x0
script_0071d970:
    MOV dword ptr [EBP + 0x6c],EDX
script_0071d973:
    MOV EDX,dword ptr [ESP + 0x18]
script_0071d977:
    MOV dword ptr [EBP + 0x68],EAX
script_0071d97a:
    MOV dword ptr [EBP + 0x70],EDX
script_0071d97d:
    MOV EDX,dword ptr [ESP + 0x28]
script_0071d981:
    PUSH EDX
script_0071d982:
    PUSH EDI
script_0071d983:
    MOV EDI,dword ptr [ESP + 0x20]
script_0071d987:
    PUSH EDI
script_0071d988:
    CALL scriptCopyBytes
script_0071d98d:
    ADD ESP,0xc
script_0071d990:
    TEST ESI,ESI
script_0071d992:
    JNZ script_0071da2a
script_0071d998:
    MOV ECX,dword ptr [EBP + 0xc]
script_0071d99b:
    MOV EDX,dword ptr [ECX]
script_0071d99d:
    CALL dword ptr [EDX + 0xc]
script_0071d9a0:
    MOVZX EAX,AL
script_0071d9a3:
    TEST EAX,EAX
script_0071d9a5:
    JNZ script_0071da2a
script_0071d9ab:
    MOV ESI,0x2
script_0071d9b0:
    MOV EDX,offset scriptText009f8c44
script_0071d9b5:
    TEST EDX,EDX
script_0071d9b7:
    JZ script_0071df5f
script_0071d9bd:
    MOV EDX,dword ptr [EBP + 0x68]
script_0071d9c0:
    CMP EDX,0x3
script_0071d9c3:
    JL script_0071d9d5
script_0071d9c5:
    MOV dword ptr [EBP + 0x6c],0x3
script_0071d9cc:
    MOV EDX,dword ptr [EBP + 0x70]
script_0071d9cf:
    MOV dword ptr [ESP + 0x24],EDX
script_0071d9d3:
    JMP script_0071da0c
script_0071d9d5:
    MOV EDI,dword ptr [EBP + 0x74]
script_0071d9d8:
    MOV EDX,dword ptr [EDI]
script_0071d9da:
    MOV ECX,EDI
script_0071d9dc:
    PUSH 0x3
script_0071d9de:
    PUSH dword ptr [EBP + 0x70]
script_0071d9e1:
    CALL dword ptr [EDX + 0x20]
script_0071d9e4:
    MOV dword ptr [ESP + 0x24],EAX
script_0071d9e8:
    MOV EAX,dword ptr [EDI]
script_0071d9ea:
    MOV EDX,dword ptr [ESP + 0x24]
script_0071d9ee:
    MOV ECX,EDI
script_0071d9f0:
    PUSH EDX
script_0071d9f1:
    CALL dword ptr [EAX + 0x8]
script_0071d9f4:
    MOV EDX,dword ptr [ESP + 0x24]
script_0071d9f8:
    TEST EDX,EDX
script_0071d9fa:
    JZ script_0071da22
script_0071d9fc:
    MOV dword ptr [EBP + 0x6c],0x3
script_0071da03:
    SHR EAX,0x0
script_0071da06:
    MOV dword ptr [EBP + 0x68],EAX
script_0071da09:
    MOV dword ptr [EBP + 0x70],EDX
script_0071da0c:
    MOV EDX,offset scriptText009f8c44
script_0071da11:
    MOVZX EDI,word ptr [EDX]
script_0071da14:
    MOV EAX,dword ptr [ESP + 0x24]
script_0071da18:
    MOV word ptr [EAX],DI
script_0071da1b:
    MOVZX EDX,byte ptr [EDX + 0x2]
script_0071da1f:
    MOV byte ptr [EAX + 0x2],DL
script_0071da22:
    MOV EDX,dword ptr [EBP]
script_0071da25:
    MOV ECX,EBP
script_0071da27:
    CALL dword ptr [EDX + 0x58]
script_0071da2a:
    MOV EDI,dword ptr [EBX + 0x4]
script_0071da2d:
    MOV EDX,dword ptr [EBP + 0x70]
script_0071da30:
    TEST EDX,EDX
script_0071da32:
    JZ script_0071df55
script_0071da38:
    CMP dword ptr [EBP + 0x6c],0x0
script_0071da3c:
    JLE script_0071df55
script_0071da42:
    MOV EAX,dword ptr [EBP]
script_0071da45:
    MOV ECX,EBP
script_0071da47:
    PUSH EDX
script_0071da48:
    PUSH ESI
script_0071da49:
    PUSH EDI
script_0071da4a:
    CALL dword ptr [EAX + 0x84]
script_0071da50:
    MOV EDI,EAX
script_0071da52:
    TEST EDI,EDI
script_0071da54:
    JL script_0071df41
script_0071da5a:
    MOV EDX,dword ptr [EBP]
script_0071da5d:
    MOV ECX,EBP
script_0071da5f:
    CALL dword ptr [EDX + 0x4c]
script_0071da62:
    LEA EDI,[EDI + EDI*0x4]
script_0071da65:
    MOV EDX,dword ptr [EBX + 0x8]
script_0071da68:
    MOV ECX,EBP
script_0071da6a:
    MOV dword ptr [EDX + EDI*0x4 + 0x4],EAX
script_0071da6e:
    MOV EDX,dword ptr [EBP]
script_0071da71:
    CALL dword ptr [EDX + 0x40]
script_0071da74:
    MOV EDX,dword ptr [EBX + 0x8]
script_0071da77:
    MOV ECX,EBP
script_0071da79:
    MOV dword ptr [EDX + EDI*0x4 + 0x8],EAX
script_0071da7d:
    MOV EDX,dword ptr [EBP]
script_0071da80:
    CALL dword ptr [EDX + 0x44]
script_0071da83:
    MOV EDX,dword ptr [EBX + 0x8]
script_0071da86:
    MOV ECX,EBP
script_0071da88:
    MOV dword ptr [EDX + EDI*0x4 + 0xc],EAX
script_0071da8c:
    CALL scriptNative0071ed8c
script_0071da91:
    MOV EDX,dword ptr [EBX + 0x4]
script_0071da94:
    MOV dword ptr [EBP + 0x84],EDX
script_0071da9a:
    CMP ESI,0x2
script_0071da9d:
    JZ script_0071df28
script_0071daa3:
    CMP ESI,0x3
script_0071daa6:
    JZ script_0071df14
script_0071daac:
    CMP ESI,0x4
script_0071daaf:
    JNZ script_0071dac2
script_0071dab1:
    MOVZX EDI,byte ptr [EBP + 0xa2]
script_0071dab8:
    TEST EDI,EDI
script_0071daba:
    JNZ script_0071d857
script_0071dac0:
    JMP script_0071daef
script_0071dac2:
    CMP ESI,0x7
script_0071dac5:
    JZ script_0071de49
script_0071dacb:
    CMP ESI,0x6
script_0071dace:
    JZ script_0071de49
script_0071dad4:
    CMP ESI,0x8
script_0071dad7:
    JZ script_0071dc11
script_0071dadd:
    CMP ESI,0x9
script_0071dae0:
    JZ script_0071dc11
script_0071dae6:
    CMP ESI,0x5
script_0071dae9:
    JZ script_0071dbed
script_0071daef:
    MOV dword ptr [EBP + 0x78],ESI
script_0071daf2:
    MOV EAX,ESI
script_0071daf4:
    ADD ESP,0x2c
script_0071daf7:
    POP EBX
script_0071daf8:
    POP EBP
script_0071daf9:
    POP ESI
script_0071dafa:
    POP EDI
script_0071dafb:
    RET
script_0071dafc:
    CMP dword ptr [EBP + 0x68],0x0
script_0071db00:
    JLE script_0071db0e
script_0071db02:
    MOV dword ptr [EBP + 0x6c],0x1
script_0071db09:
    MOV ESI,dword ptr [EBP + 0x70]
script_0071db0c:
    JMP script_0071db3f
script_0071db0e:
    MOV EDI,dword ptr [EBP + 0x74]
script_0071db11:
    MOV EAX,dword ptr [EDI]
script_0071db13:
    MOV ECX,EDI
script_0071db15:
    PUSH 0x1
script_0071db17:
    PUSH dword ptr [EBP + 0x70]
script_0071db1a:
    CALL dword ptr [EAX + 0x20]
script_0071db1d:
    MOV ESI,EAX
script_0071db1f:
    MOV EDX,dword ptr [EDI]
script_0071db21:
    MOV ECX,EDI
script_0071db23:
    PUSH ESI
script_0071db24:
    CALL dword ptr [EDX + 0x8]
script_0071db27:
    TEST ESI,ESI
script_0071db29:
    JZ script_0071d8e0
script_0071db2f:
    MOV dword ptr [EBP + 0x6c],0x1
script_0071db36:
    SHR EAX,0x0
script_0071db39:
    MOV dword ptr [EBP + 0x68],EAX
script_0071db3c:
    MOV dword ptr [EBP + 0x70],ESI
script_0071db3f:
    MOV byte ptr [ESI],0x0
script_0071db42:
    JMP script_0071d8e0
script_0071db47:
    MOV EAX,offset scriptText009bc520
script_0071db4c:
    TEST EAX,EAX
script_0071db4e:
    JZ script_0071dba2
script_0071db50:
    CMP dword ptr [EBP + 0x68],0x0
script_0071db54:
    JLE script_0071db62
script_0071db56:
    MOV dword ptr [EBP + 0x6c],0x1
script_0071db5d:
    MOV ESI,dword ptr [EBP + 0x70]
script_0071db60:
    JMP script_0071db93
script_0071db62:
    MOV EDI,dword ptr [EBP + 0x74]
script_0071db65:
    MOV EAX,dword ptr [EDI]
script_0071db67:
    MOV ECX,EDI
script_0071db69:
    PUSH 0x1
script_0071db6b:
    PUSH dword ptr [EBP + 0x70]
script_0071db6e:
    CALL dword ptr [EAX + 0x20]
script_0071db71:
    MOV ESI,EAX
script_0071db73:
    MOV EDX,dword ptr [EDI]
script_0071db75:
    MOV ECX,EDI
script_0071db77:
    PUSH ESI
script_0071db78:
    CALL dword ptr [EDX + 0x8]
script_0071db7b:
    TEST ESI,ESI
script_0071db7d:
    JZ script_0071d8e0
script_0071db83:
    MOV dword ptr [EBP + 0x6c],0x1
script_0071db8a:
    SHR EAX,0x0
script_0071db8d:
    MOV dword ptr [EBP + 0x68],EAX
script_0071db90:
    MOV dword ptr [EBP + 0x70],ESI
script_0071db93:
    MOV EDI,offset scriptText009bc520
script_0071db98:
    MOVZX EDX,byte ptr [EDI]
script_0071db9b:
    MOV byte ptr [ESI],DL
script_0071db9d:
    JMP script_0071d8e0
script_0071dba2:
    CMP dword ptr [EBP + 0x68],0x0
script_0071dba6:
    JLE script_0071dbb4
script_0071dba8:
    MOV dword ptr [EBP + 0x6c],0x1
script_0071dbaf:
    MOV ESI,dword ptr [EBP + 0x70]
script_0071dbb2:
    JMP script_0071dbe5
script_0071dbb4:
    MOV EDI,dword ptr [EBP + 0x74]
script_0071dbb7:
    MOV EAX,dword ptr [EDI]
script_0071dbb9:
    MOV ECX,EDI
script_0071dbbb:
    PUSH 0x1
script_0071dbbd:
    PUSH dword ptr [EBP + 0x70]
script_0071dbc0:
    CALL dword ptr [EAX + 0x20]
script_0071dbc3:
    MOV ESI,EAX
script_0071dbc5:
    MOV EDX,dword ptr [EDI]
script_0071dbc7:
    MOV ECX,EDI
script_0071dbc9:
    PUSH ESI
script_0071dbca:
    CALL dword ptr [EDX + 0x8]
script_0071dbcd:
    TEST ESI,ESI
script_0071dbcf:
    JZ script_0071d8e0
script_0071dbd5:
    MOV dword ptr [EBP + 0x6c],0x1
script_0071dbdc:
    SHR EAX,0x0
script_0071dbdf:
    MOV dword ptr [EBP + 0x68],EAX
script_0071dbe2:
    MOV dword ptr [EBP + 0x70],ESI
script_0071dbe5:
    MOV byte ptr [ESI],0x0
script_0071dbe8:
    JMP script_0071d8e0
script_0071dbed:
    MOV EDX,dword ptr [EBP + 0x70]
script_0071dbf0:
    TEST EDX,EDX
script_0071dbf2:
    JZ script_0071dc0a
script_0071dbf4:
    CMP dword ptr [EBP + 0x6c],0x0
script_0071dbf8:
    JLE script_0071dc0a
script_0071dbfa:
    MOV EAX,dword ptr [EBP]
script_0071dbfd:
    MOV ECX,EBP
script_0071dbff:
    PUSH EDX
script_0071dc00:
    CALL dword ptr [EAX + 0x6c]
script_0071dc03:
    MOV ESI,EAX
script_0071dc05:
    JMP script_0071daef
script_0071dc0a:
    MOV EDX,offset scriptText009bc520
script_0071dc0f:
    JMP script_0071dbfa
script_0071dc11:
    MOVZX EDX,byte ptr [EBP + 0xa5]
script_0071dc18:
    TEST EDX,EDX
script_0071dc1a:
    JZ script_0071dca3
script_0071dc20:
    MOV EDX,dword ptr [EBP + 0x6c]
script_0071dc23:
    LEA ECX,[EDX + -0x1]
script_0071dc26:
    TEST ECX,ECX
script_0071dc28:
    JLE script_0071dc40
script_0071dc2a:
    MOV EAX,dword ptr [EBP + 0x70]
script_0071dc2d:
    LEA EBX,[EAX + 0x1]
script_0071dc30:
    DEC EDX
script_0071dc31:
    PUSH EDX
script_0071dc32:
    PUSH EBX
script_0071dc33:
    PUSH EAX
script_0071dc34:
    CALL scriptCopyBytes
script_0071dc39:
    ADD ESP,0xc
script_0071dc3c:
    MOV ECX,dword ptr [EBP + 0x6c]
script_0071dc3f:
    DEC ECX
script_0071dc40:
    TEST ECX,ECX
script_0071dc42:
    JLE script_0071de42
script_0071dc48:
    LEA EAX,[ECX + -0x1]
script_0071dc4b:
    DEC EAX
script_0071dc4c:
    MOV EDX,ECX
script_0071dc4e:
    SUB EDX,EAX
script_0071dc50:
    DEC EDX
script_0071dc51:
    TEST EDX,EDX
script_0071dc53:
    JLE script_0071dc76
script_0071dc55:
    MOV dword ptr [EBP + 0x6c],ECX
script_0071dc58:
    MOV EDX,dword ptr [EBP + 0x70]
script_0071dc5b:
    LEA EBX,[EAX + EDX*0x1]
script_0071dc5e:
    LEA EDX,[EDX + EAX*0x1 + 0x1]
script_0071dc62:
    NEG EAX
script_0071dc64:
    LEA EAX,[EAX + ECX*0x1 + -0x1]
script_0071dc68:
    PUSH EAX
script_0071dc69:
    PUSH EDX
script_0071dc6a:
    PUSH EBX
script_0071dc6b:
    CALL scriptCopyBytes
script_0071dc70:
    ADD ESP,0xc
script_0071dc73:
    MOV ECX,dword ptr [EBP + 0x6c]
script_0071dc76:
    DEC ECX
script_0071dc77:
    XOR EBX,EBX
script_0071dc79:
    MOV dword ptr [EBP + 0x6c],ECX
script_0071dc7c:
    MOV ECX,dword ptr [EBP + 0x70]
script_0071dc7f:
    MOVZX EDX,byte ptr [ECX]
script_0071dc82:
    TEST EDX,EDX
script_0071dc84:
    JZ script_0071dca3
script_0071dc86:
    MOV EDX,ECX
script_0071dc88:
    MOVZX EAX,byte ptr [EDX]
script_0071dc8b:
    MOV dword ptr [ESP + 0x20],ESI
script_0071dc8f:
    CMP EAX,0x7e
script_0071dc92:
    JZ script_0071dcc5
script_0071dc94:
    INC EBX
script_0071dc95:
    LEA EDX,[EBX + ECX*0x1]
script_0071dc98:
    MOVZX EAX,byte ptr [EDX]
script_0071dc9b:
    TEST EAX,EAX
script_0071dc9d:
    JNZ script_0071dc8f
script_0071dc9f:
    MOV ESI,dword ptr [ESP + 0x20]
script_0071dca3:
    CMP ESI,0x9
script_0071dca6:
    JNZ script_0071dae6
script_0071dcac:
    MOVZX EDX,byte ptr [EBP + 0xa6]
script_0071dcb3:
    TEST EDX,EDX
script_0071dcb5:
    JZ script_0071daef
script_0071dcbb:
    MOV ESI,0x8
script_0071dcc0:
    JMP script_0071daef
script_0071dcc5:
    MOV ESI,dword ptr [EBP + 0x6c]
script_0071dcc8:
    MOV EAX,ESI
script_0071dcca:
    SUB EAX,EBX
script_0071dccc:
    DEC EAX
script_0071dccd:
    TEST EAX,EAX
script_0071dccf:
    JLE script_0071dcea
script_0071dcd1:
    LEA EDI,[EDX + 0x1]
script_0071dcd4:
    MOV EAX,EBX
script_0071dcd6:
    NEG EAX
script_0071dcd8:
    LEA ESI,[EAX + ESI*0x1 + -0x1]
script_0071dcdc:
    PUSH ESI
script_0071dcdd:
    PUSH EDI
script_0071dcde:
    PUSH EDX
script_0071dcdf:
    CALL scriptCopyBytes
script_0071dce4:
    ADD ESP,0xc
script_0071dce7:
    MOV ESI,dword ptr [EBP + 0x6c]
script_0071dcea:
    DEC ESI
script_0071dceb:
    MOV ECX,dword ptr [EBP + 0x70]
script_0071dcee:
    LEA EAX,[EBX + ECX*0x1]
script_0071dcf1:
    MOV dword ptr [EBP + 0x6c],ESI
script_0071dcf4:
    MOVZX EDX,byte ptr [EAX]
script_0071dcf7:
    CMP EDX,0x6e
script_0071dcfa:
    JZ script_0071de36
script_0071dd00:
    CMP EDX,0x72
script_0071dd03:
    JZ script_0071de2a
script_0071dd09:
    CMP EDX,0x74
script_0071dd0c:
    JZ script_0071de1e
script_0071dd12:
    CMP EDX,0x78
script_0071dd15:
    JZ script_0071dd22
script_0071dd17:
    CMP EDX,0x58
script_0071dd1a:
    JZ script_0071dd22
script_0071dd1c:
    INC EBX
script_0071dd1d:
    JMP script_0071dc95
script_0071dd22:
    XOR EDX,EDX
script_0071dd24:
    MOV EDI,0x1
script_0071dd29:
    MOV dword ptr [ESP + 0x24],EDX
script_0071dd2d:
    LEA EDX,[EBX + 0x1]
script_0071dd30:
    MOV dword ptr [ESP + 0x18],EBX
script_0071dd34:
    MOV EBX,EDX
script_0071dd36:
    MOV EDX,dword ptr [ESP + 0x24]
script_0071dd3a:
    MOV dword ptr [ESP + 0x1c],EBP
script_0071dd3e:
    MOVZX EBP,byte ptr [EBX + ECX*0x1]
script_0071dd42:
    CMP EBP,0x30
script_0071dd45:
    JL script_0071dd52
script_0071dd47:
    CMP EBP,0x39
script_0071dd4a:
    JG script_0071dd52
script_0071dd4c:
    LEA EDX,[EDX + EBP*0x1 + -0x30]
script_0071dd50:
    JMP script_0071dd78
script_0071dd52:
    CMP EBP,0x61
script_0071dd55:
    JL script_0071dd62
script_0071dd57:
    CMP EBP,0x66
script_0071dd5a:
    JG script_0071dd62
script_0071dd5c:
    LEA EDX,[EDX + EBP*0x1 + -0x57]
script_0071dd60:
    JMP script_0071dd78
script_0071dd62:
    CMP EBP,0x41
script_0071dd65:
    JL script_0071de0d
script_0071dd6b:
    CMP EBP,0x46
script_0071dd6e:
    JG script_0071dffd
script_0071dd74:
    LEA EDX,[EDX + EBP*0x1 + -0x37]
script_0071dd78:
    INC EBX
script_0071dd79:
    INC EDI
script_0071dd7a:
    SHL EDX,0x4
script_0071dd7d:
    CMP EDI,0x2
script_0071dd80:
    JLE script_0071dd3e
script_0071dd82:
    MOV dword ptr [ESP + 0x24],EDX
script_0071dd86:
    MOV EBX,dword ptr [ESP + 0x18]
script_0071dd8a:
    MOV EBP,dword ptr [ESP + 0x1c]
script_0071dd8e:
    TEST EDX,EDX
script_0071dd90:
    JZ script_0071dddf
script_0071dd92:
    INC EBX
script_0071dd93:
    LEA ESI,[EDI + -0x1]
script_0071dd96:
    MOV byte ptr [EAX],DL
script_0071dd98:
    MOV EAX,dword ptr [EBP + 0x6c]
script_0071dd9b:
    LEA EDI,[EBX + EDI*0x1 + -0x1]
script_0071dd9f:
    NEG EDI
script_0071dda1:
    ADD EDI,EAX
script_0071dda3:
    TEST EDI,EDI
script_0071dda5:
    JLE script_0071ddd2
script_0071dda7:
    MOV dword ptr [ESP + 0x28],ESI
script_0071ddab:
    MOV EDX,dword ptr [EBP + 0x70]
script_0071ddae:
    LEA EDI,[EBX + EDX*0x1]
script_0071ddb1:
    LEA ECX,[EBX + ESI*0x1]
script_0071ddb4:
    ADD ECX,EDX
script_0071ddb6:
    MOV EDX,EBX
script_0071ddb8:
    NEG EDX
script_0071ddba:
    NEG ESI
script_0071ddbc:
    ADD EDX,ESI
script_0071ddbe:
    ADD EDX,EAX
script_0071ddc0:
    PUSH EDX
script_0071ddc1:
    PUSH ECX
script_0071ddc2:
    PUSH EDI
script_0071ddc3:
    MOV ESI,dword ptr [ESP + 0x34]
script_0071ddc7:
    CALL scriptCopyBytes
script_0071ddcc:
    ADD ESP,0xc
script_0071ddcf:
    MOV EAX,dword ptr [EBP + 0x6c]
script_0071ddd2:
    SUB EAX,ESI
script_0071ddd4:
    MOV ECX,dword ptr [EBP + 0x70]
script_0071ddd7:
    MOV dword ptr [EBP + 0x6c],EAX
script_0071ddda:
    JMP script_0071dc95
script_0071dddf:
    MOV EDX,ESI
script_0071dde1:
    SUB EDX,EBX
script_0071dde3:
    DEC EDX
script_0071dde4:
    TEST EDX,EDX
script_0071dde6:
    JLE script_0071de01
script_0071dde8:
    LEA EDI,[EAX + 0x1]
script_0071ddeb:
    MOV EDX,EBX
script_0071dded:
    NEG EDX
script_0071ddef:
    LEA ESI,[EDX + ESI*0x1 + -0x1]
script_0071ddf3:
    PUSH ESI
script_0071ddf4:
    PUSH EDI
script_0071ddf5:
    PUSH EAX
script_0071ddf6:
    CALL scriptCopyBytes
script_0071ddfb:
    ADD ESP,0xc
script_0071ddfe:
    MOV ESI,dword ptr [EBP + 0x6c]
script_0071de01:
    DEC ESI
script_0071de02:
    MOV ECX,dword ptr [EBP + 0x70]
script_0071de05:
    MOV dword ptr [EBP + 0x6c],ESI
script_0071de08:
    JMP script_0071dc95
script_0071de0d:
    MOV dword ptr [ESP + 0x24],EDX
script_0071de11:
    MOV EBX,dword ptr [ESP + 0x18]
script_0071de15:
    MOV EBP,dword ptr [ESP + 0x1c]
script_0071de19:
    JMP script_0071dd8e
script_0071de1e:
    MOV byte ptr [EAX],0x9
script_0071de21:
    MOV ECX,dword ptr [EBP + 0x70]
script_0071de24:
    INC EBX
script_0071de25:
    JMP script_0071dc95
script_0071de2a:
    MOV byte ptr [EAX],0xd
script_0071de2d:
    MOV ECX,dword ptr [EBP + 0x70]
script_0071de30:
    INC EBX
script_0071de31:
    JMP script_0071dc95
script_0071de36:
    MOV byte ptr [EAX],0xa
script_0071de39:
    MOV ECX,dword ptr [EBP + 0x70]
script_0071de3c:
    INC EBX
script_0071de3d:
    JMP script_0071dc95
script_0071de42:
    XOR EAX,EAX
script_0071de44:
    JMP script_0071dc4b
script_0071de49:
    MOVZX EDX,byte ptr [EBP + 0xa4]
script_0071de50:
    TEST EDX,EDX
script_0071de52:
    JZ script_0071daef
script_0071de58:
    CMP ESI,0x7
script_0071de5b:
    JZ script_0071dea1
script_0071de5d:
    MOV EDX,dword ptr [EBP + 0x70]
script_0071de60:
    TEST EDX,EDX
script_0071de62:
    JZ script_0071de9a
script_0071de64:
    CMP dword ptr [EBP + 0x6c],0x0
script_0071de68:
    JLE script_0071de9a
script_0071de6a:
    PUSH 0x0
script_0071de6c:
    PUSH EDX
script_0071de6d:
    CALL scriptParseDouble
script_0071de72:
    ADD ESP,0x8
script_0071de75:
    FST dword ptr [EBP + 0x80]
script_0071de7b:
    FNSTCW word ptr [ESP]
script_0071de7e:
    MOVZX EAX,word ptr [ESP]
script_0071de82:
    OR EAX,0xc00
script_0071de87:
    MOV dword ptr [ESP + 0x8],EAX
script_0071de8b:
    FLDCW word ptr [ESP + 0x8]
script_0071de8f:
    FISTP dword ptr [EBP + 0x7c]
script_0071de92:
    FLDCW word ptr [ESP]
script_0071de95:
    JMP script_0071daef
script_0071de9a:
    MOV EDX,offset scriptText009bc520
script_0071de9f:
    JMP script_0071de6a
script_0071dea1:
    MOV EBX,dword ptr [EBP + 0x70]
script_0071dea4:
    MOVZX EDX,byte ptr [EBX]
script_0071dea7:
    CMP EDX,0x30
script_0071deaa:
    JZ script_0071dee0
script_0071deac:
    TEST EBX,EBX
script_0071deae:
    JZ script_0071ded9
script_0071deb0:
    CMP dword ptr [EBP + 0x6c],0x0
script_0071deb4:
    JLE script_0071ded9
script_0071deb6:
    PUSH 0xa
script_0071deb8:
    PUSH 0x0
script_0071deba:
    PUSH EBX
script_0071debb:
    CALL scriptParseInteger
script_0071dec0:
    ADD ESP,0xc
script_0071dec3:
    MOV dword ptr [EBP + 0x7c],EAX
script_0071dec6:
    MOV dword ptr [ESP + 0x10],EAX
script_0071deca:
    FILD dword ptr [ESP + 0x10]
script_0071dece:
    FSTP dword ptr [EBP + 0x80]
script_0071ded4:
    JMP script_0071daef
script_0071ded9:
    MOV EBX,offset scriptText009bc520
script_0071dede:
    JMP script_0071deb6
script_0071dee0:
    MOVZX EDX,byte ptr [EBX + 0x1]
script_0071dee4:
    CMP EDX,0x78
script_0071dee7:
    JZ script_0071deee
script_0071dee9:
    CMP EDX,0x58
script_0071deec:
    JNZ script_0071deac
script_0071deee:
    TEST EBX,EBX
script_0071def0:
    JZ script_0071df0d
script_0071def2:
    CMP dword ptr [EBP + 0x6c],0x0
script_0071def6:
    JLE script_0071df0d
script_0071def8:
    ADD EBX,0x2
script_0071defb:
    PUSH 0x10
script_0071defd:
    PUSH 0x0
script_0071deff:
    PUSH EBX
script_0071df00:
    CALL scriptParseInteger
script_0071df05:
    ADD ESP,0xc
script_0071df08:
    MOV dword ptr [EBP + 0x7c],EAX
script_0071df0b:
    JMP script_0071dec6
script_0071df0d:
    MOV EBX,offset scriptText009bc520
script_0071df12:
    JMP script_0071def8
script_0071df14:
    MOVZX EDI,byte ptr [EBP + 0xa1]
script_0071df1b:
    TEST EDI,EDI
script_0071df1d:
    JNZ script_0071d857
script_0071df23:
    JMP script_0071daef
script_0071df28:
    MOVZX EDI,byte ptr [EBP + 0xa0]
script_0071df2f:
    TEST EDI,EDI
script_0071df31:
    JNZ script_0071d857
script_0071df37:
    CMP ESI,0x3
script_0071df3a:
    JZ script_0071df14
script_0071df3c:
    JMP script_0071daef
script_0071df41:
    MOV ECX,EBP
script_0071df43:
    CALL scriptNative0071ed8c
script_0071df48:
    MOV EAX,0x1
script_0071df4d:
    ADD ESP,0x2c
script_0071df50:
    POP EBX
script_0071df51:
    POP EBP
script_0071df52:
    POP ESI
script_0071df53:
    POP EDI
script_0071df54:
    RET
script_0071df55:
    MOV EDX,offset scriptText009bc520
script_0071df5a:
    JMP script_0071da42
script_0071df5f:
    CMP dword ptr [EBP + 0x68],0x0
script_0071df63:
    JLE script_0071df71
script_0071df65:
    MOV dword ptr [EBP + 0x6c],0x1
script_0071df6c:
    MOV EDI,dword ptr [EBP + 0x70]
script_0071df6f:
    JMP script_0071dfa6
script_0071df71:
    MOV ECX,dword ptr [EBP + 0x74]
script_0071df74:
    MOV EDX,dword ptr [ECX]
script_0071df76:
    MOV dword ptr [ESP + 0x24],ECX
script_0071df7a:
    PUSH 0x1
script_0071df7c:
    PUSH dword ptr [EBP + 0x70]
script_0071df7f:
    CALL dword ptr [EDX + 0x20]
script_0071df82:
    MOV EDI,EAX
script_0071df84:
    MOV ECX,dword ptr [ESP + 0x24]
script_0071df88:
    MOV EDX,dword ptr [ECX]
script_0071df8a:
    PUSH EDI
script_0071df8b:
    CALL dword ptr [EDX + 0x8]
script_0071df8e:
    TEST EDI,EDI
script_0071df90:
    JZ script_0071da22
script_0071df96:
    MOV dword ptr [EBP + 0x6c],0x1
script_0071df9d:
    SHR EAX,0x0
script_0071dfa0:
    MOV dword ptr [EBP + 0x68],EAX
script_0071dfa3:
    MOV dword ptr [EBP + 0x70],EDI
script_0071dfa6:
    MOV byte ptr [EDI],0x0
script_0071dfa9:
    JMP script_0071da22
script_0071dfae:
    CMP dword ptr [EBP + 0x68],0x0
script_0071dfb2:
    JLE script_0071dfc0
script_0071dfb4:
    MOV dword ptr [EBP + 0x6c],0x1
script_0071dfbb:
    MOV EDI,dword ptr [EBP + 0x70]
script_0071dfbe:
    JMP script_0071dff5
script_0071dfc0:
    MOV ECX,dword ptr [EBP + 0x74]
script_0071dfc3:
    MOV EDX,dword ptr [ECX]
script_0071dfc5:
    MOV dword ptr [ESP + 0x24],ECX
script_0071dfc9:
    PUSH 0x1
script_0071dfcb:
    PUSH dword ptr [EBP + 0x70]
script_0071dfce:
    CALL dword ptr [EDX + 0x20]
script_0071dfd1:
    MOV EDI,EAX
script_0071dfd3:
    MOV ECX,dword ptr [ESP + 0x24]
script_0071dfd7:
    MOV EDX,dword ptr [ECX]
script_0071dfd9:
    PUSH EDI
script_0071dfda:
    CALL dword ptr [EDX + 0x8]
script_0071dfdd:
    TEST EDI,EDI
script_0071dfdf:
    JZ script_0071d990
script_0071dfe5:
    MOV dword ptr [EBP + 0x6c],0x1
script_0071dfec:
    SHR EAX,0x0
script_0071dfef:
    MOV dword ptr [EBP + 0x68],EAX
script_0071dff2:
    MOV dword ptr [EBP + 0x70],EDI
script_0071dff5:
    MOV byte ptr [EDI],0x0
script_0071dff8:
    JMP script_0071d990
script_0071dffd:
    MOV dword ptr [ESP + 0x24],EDX
script_0071e001:
    MOV EBX,dword ptr [ESP + 0x18]
script_0071e005:
    MOV EBP,dword ptr [ESP + 0x1c]
script_0071e009:
    JMP script_0071dd8e
