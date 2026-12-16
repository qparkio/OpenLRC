const std::uint32_t guiVideoConstant_00904354 = 0x3f800000u;
const std::uint32_t guiVideoConstant_00904358 = 0x00000000u;
__declspec(naked) void __fastcall guiVideoTextureKernel(dagor_native::dx9::Texture2DRecord*,void*,float,float,float,float,float,float,float,float,float,float) { //00694ca0
    __asm {
    guiVideoTextureKernel_00694ca0:
        PUSH edi
    guiVideoTextureKernel_00694ca1:
        PUSH esi
    guiVideoTextureKernel_00694ca2:
        PUSH ebp
    guiVideoTextureKernel_00694ca3:
        SUB esp, 0x44
    guiVideoTextureKernel_00694ca6:
        MOV esi, ecx
    guiVideoTextureKernel_00694ca8:
        FLD dword ptr [esp + 0x5c]
    guiVideoTextureKernel_00694cac:
        FSTP dword ptr [esp + 0x1c]
    guiVideoTextureKernel_00694cb0:
        FLD dword ptr [esp + 0x60]
    guiVideoTextureKernel_00694cb4:
        FSTP dword ptr [esp + 0x18]
    guiVideoTextureKernel_00694cb8:
        PUSH eax
        MOV eax, dword ptr [guiVideoClipLeft]
        FLD dword ptr [eax]
        POP eax
    guiVideoTextureKernel_00694cbe:
        PUSH eax
        MOV eax, dword ptr [guiVideoClipRight]
        FLD dword ptr [eax]
        POP eax
    guiVideoTextureKernel_00694cc4:
        FCOM st(1)
    guiVideoTextureKernel_00694cc6:
        FNSTSW ax
    guiVideoTextureKernel_00694cc8:
        SAHF 
    guiVideoTextureKernel_00694cc9:
        JAE guiVideoTextureKernel_00694cd8
    guiVideoTextureKernel_00694ccb:
        FSTP st(0)
    guiVideoTextureKernel_00694ccd:
        FSTP st(0)
    guiVideoTextureKernel_00694ccf:
        ADD esp, 0x44
    guiVideoTextureKernel_00694cd2:
        POP ebp
    guiVideoTextureKernel_00694cd3:
        POP esi
    guiVideoTextureKernel_00694cd4:
        POP edi
    guiVideoTextureKernel_00694cd5:
        RET 0x28
    guiVideoTextureKernel_00694cd8:
        PUSH eax
        MOV eax, dword ptr [guiVideoClipTop]
        FLD dword ptr [eax]
        POP eax
    guiVideoTextureKernel_00694cde:
        PUSH eax
        MOV eax, dword ptr [guiVideoClipBottom]
        FLD dword ptr [eax]
        POP eax
    guiVideoTextureKernel_00694ce4:
        FCOM st(1)
    guiVideoTextureKernel_00694ce6:
        FNSTSW ax
    guiVideoTextureKernel_00694ce8:
        SAHF 
    guiVideoTextureKernel_00694ce9:
        JB guiVideoTextureKernel_006951e1
    guiVideoTextureKernel_00694cef:
        FLD dword ptr [guiVideoConstant_00904354]
    guiVideoTextureKernel_00694cf5:
        FSTP dword ptr [esp + 0xc]
    guiVideoTextureKernel_00694cf9:
        FLD dword ptr [esp + 0x54]
    guiVideoTextureKernel_00694cfd:
        FCOMP dword ptr [esp + 0x1c]
    guiVideoTextureKernel_00694d01:
        FNSTSW ax
    guiVideoTextureKernel_00694d03:
        SAHF 
    guiVideoTextureKernel_00694d04:
        JA guiVideoTextureKernel_00694d24
    guiVideoTextureKernel_00694d06:
        FLD dword ptr [esp + 0x54]
    guiVideoTextureKernel_00694d0a:
        FSTP dword ptr [esp + 0x14]
    guiVideoTextureKernel_00694d0e:
        FLD dword ptr [guiVideoConstant_00904358]
    guiVideoTextureKernel_00694d14:
        FSTP dword ptr [esp + 8]
    guiVideoTextureKernel_00694d18:
        FLD dword ptr [guiVideoConstant_00904354]
    guiVideoTextureKernel_00694d1e:
        FSTP dword ptr [esp + 4]
    guiVideoTextureKernel_00694d22:
        JMP guiVideoTextureKernel_00694d48
    guiVideoTextureKernel_00694d24:
        FLD dword ptr [esp + 0x1c]
    guiVideoTextureKernel_00694d28:
        FSTP dword ptr [esp + 0x14]
    guiVideoTextureKernel_00694d2c:
        FLD dword ptr [esp + 0x54]
    guiVideoTextureKernel_00694d30:
        FSTP dword ptr [esp + 0x1c]
    guiVideoTextureKernel_00694d34:
        FLD dword ptr [guiVideoConstant_00904354]
    guiVideoTextureKernel_00694d3a:
        FSTP dword ptr [esp + 8]
    guiVideoTextureKernel_00694d3e:
        FLD dword ptr [guiVideoConstant_00904358]
    guiVideoTextureKernel_00694d44:
        FSTP dword ptr [esp + 4]
    guiVideoTextureKernel_00694d48:
        FLD dword ptr [esp + 0x58]
    guiVideoTextureKernel_00694d4c:
        FCOMP dword ptr [esp + 0x18]
    guiVideoTextureKernel_00694d50:
        FNSTSW ax
    guiVideoTextureKernel_00694d52:
        SAHF 
    guiVideoTextureKernel_00694d53:
        JA guiVideoTextureKernel_00694d68
    guiVideoTextureKernel_00694d55:
        FLD dword ptr [esp + 0x58]
    guiVideoTextureKernel_00694d59:
        FSTP dword ptr [esp + 0x10]
    guiVideoTextureKernel_00694d5d:
        FLD dword ptr [guiVideoConstant_00904358]
    guiVideoTextureKernel_00694d63:
        FSTP dword ptr [esp]
    guiVideoTextureKernel_00694d66:
        JMP guiVideoTextureKernel_00694d8b
    guiVideoTextureKernel_00694d68:
        FLD dword ptr [esp + 0x18]
    guiVideoTextureKernel_00694d6c:
        FSTP dword ptr [esp + 0x10]
    guiVideoTextureKernel_00694d70:
        FLD dword ptr [esp + 0x58]
    guiVideoTextureKernel_00694d74:
        FSTP dword ptr [esp + 0x18]
    guiVideoTextureKernel_00694d78:
        FLD dword ptr [guiVideoConstant_00904354]
    guiVideoTextureKernel_00694d7e:
        FSTP dword ptr [esp]
    guiVideoTextureKernel_00694d81:
        FLD dword ptr [guiVideoConstant_00904358]
    guiVideoTextureKernel_00694d87:
        FSTP dword ptr [esp + 0xc]
    guiVideoTextureKernel_00694d8b:
        FLD dword ptr [esp + 0x14]
    guiVideoTextureKernel_00694d8f:
        FCOMP st(3)
    guiVideoTextureKernel_00694d91:
        FNSTSW ax
    guiVideoTextureKernel_00694d93:
        SAHF 
    guiVideoTextureKernel_00694d94:
        JA guiVideoTextureKernel_006951f2
    guiVideoTextureKernel_00694d9a:
        FLD dword ptr [esp + 0x1c]
    guiVideoTextureKernel_00694d9e:
        FCOMP st(4)
    guiVideoTextureKernel_00694da0:
        FNSTSW ax
    guiVideoTextureKernel_00694da2:
        SAHF 
    guiVideoTextureKernel_00694da3:
        JB guiVideoTextureKernel_00695203
    guiVideoTextureKernel_00694da9:
        FLD dword ptr [esp + 0x10]
    guiVideoTextureKernel_00694dad:
        FCOMP st(1)
    guiVideoTextureKernel_00694daf:
        FNSTSW ax
    guiVideoTextureKernel_00694db1:
        SAHF 
    guiVideoTextureKernel_00694db2:
        JA guiVideoTextureKernel_00695214
    guiVideoTextureKernel_00694db8:
        FLD dword ptr [esp + 0x18]
    guiVideoTextureKernel_00694dbc:
        FCOMP st(2)
    guiVideoTextureKernel_00694dbe:
        FNSTSW ax
    guiVideoTextureKernel_00694dc0:
        SAHF 
    guiVideoTextureKernel_00694dc1:
        JB guiVideoTextureKernel_00695225
    guiVideoTextureKernel_00694dc7:
        FLD dword ptr [esp + 0x14]
    guiVideoTextureKernel_00694dcb:
        FCOMP st(4)
    guiVideoTextureKernel_00694dcd:
        FNSTSW ax
    guiVideoTextureKernel_00694dcf:
        SAHF 
    guiVideoTextureKernel_00694dd0:
        JAE guiVideoTextureKernel_00694dfe
    guiVideoTextureKernel_00694dd2:
        FLD dword ptr [esp + 4]
    guiVideoTextureKernel_00694dd6:
        FLD st(4)
    guiVideoTextureKernel_00694dd8:
        FLD dword ptr [esp + 8]
    guiVideoTextureKernel_00694ddc:
        FSUB st(2), st(0)
    guiVideoTextureKernel_00694dde:
        FLD dword ptr [esp + 0x14]
    guiVideoTextureKernel_00694de2:
        FSUB st(2), st(0)
    guiVideoTextureKernel_00694de4:
        FXCH st(2)
    guiVideoTextureKernel_00694de6:
        FMULP st(3), st(0)
    guiVideoTextureKernel_00694de8:
        FXCH st(1)
    guiVideoTextureKernel_00694dea:
        FSUBR dword ptr [esp + 0x1c]
    guiVideoTextureKernel_00694dee:
        FDIVP st(2), st(0)
    guiVideoTextureKernel_00694df0:
        FADDP st(1), st(0)
    guiVideoTextureKernel_00694df2:
        FSTP dword ptr [esp + 8]
    guiVideoTextureKernel_00694df6:
        FXCH st(3)
    guiVideoTextureKernel_00694df8:
        FST dword ptr [esp + 0x14]
    guiVideoTextureKernel_00694dfc:
        FXCH st(3)
    guiVideoTextureKernel_00694dfe:
        FSTP st(3)
    guiVideoTextureKernel_00694e00:
        FLD dword ptr [esp + 0x1c]
    guiVideoTextureKernel_00694e04:
        FCOMP st(2)
    guiVideoTextureKernel_00694e06:
        FNSTSW ax
    guiVideoTextureKernel_00694e08:
        SAHF 
    guiVideoTextureKernel_00694e09:
        JBE guiVideoTextureKernel_00694e33
    guiVideoTextureKernel_00694e0b:
        FLD dword ptr [esp + 8]
    guiVideoTextureKernel_00694e0f:
        FLD dword ptr [esp + 4]
    guiVideoTextureKernel_00694e13:
        FSUB st(1), st(0)
    guiVideoTextureKernel_00694e15:
        FLD dword ptr [esp + 0x1c]
    guiVideoTextureKernel_00694e19:
        FLD st(0)
    guiVideoTextureKernel_00694e1b:
        FSUB st(0), st(5)
    guiVideoTextureKernel_00694e1d:
        FMULP st(3), st(0)
    guiVideoTextureKernel_00694e1f:
        FSUB dword ptr [esp + 0x14]
    guiVideoTextureKernel_00694e23:
        FDIVP st(2), st(0)
    guiVideoTextureKernel_00694e25:
        FADDP st(1), st(0)
    guiVideoTextureKernel_00694e27:
        FSTP dword ptr [esp + 4]
    guiVideoTextureKernel_00694e2b:
        FXCH st(1)
    guiVideoTextureKernel_00694e2d:
        FST dword ptr [esp + 0x1c]
    guiVideoTextureKernel_00694e31:
        FXCH st(1)
    guiVideoTextureKernel_00694e33:
        FSTP st(1)
    guiVideoTextureKernel_00694e35:
        FLD dword ptr [esp + 0x10]
    guiVideoTextureKernel_00694e39:
        FCOMP st(1)
    guiVideoTextureKernel_00694e3b:
        FNSTSW ax
    guiVideoTextureKernel_00694e3d:
        SAHF 
    guiVideoTextureKernel_00694e3e:
        JAE guiVideoTextureKernel_00694e66
    guiVideoTextureKernel_00694e40:
        FLD dword ptr [esp + 0xc]
    guiVideoTextureKernel_00694e44:
        FLD st(1)
    guiVideoTextureKernel_00694e46:
        FLD dword ptr [esp]
    guiVideoTextureKernel_00694e49:
        FSUB st(2), st(0)
    guiVideoTextureKernel_00694e4b:
        FLD dword ptr [esp + 0x10]
    guiVideoTextureKernel_00694e4f:
        FSUB st(2), st(0)
    guiVideoTextureKernel_00694e51:
        FXCH st(2)
    guiVideoTextureKernel_00694e53:
        FMULP st(3), st(0)
    guiVideoTextureKernel_00694e55:
        FXCH st(1)
    guiVideoTextureKernel_00694e57:
        FSUBR dword ptr [esp + 0x18]
    guiVideoTextureKernel_00694e5b:
        FDIVP st(2), st(0)
    guiVideoTextureKernel_00694e5d:
        FADDP st(1), st(0)
    guiVideoTextureKernel_00694e5f:
        FSTP dword ptr [esp]
    guiVideoTextureKernel_00694e62:
        FST dword ptr [esp + 0x10]
    guiVideoTextureKernel_00694e66:
        FSTP st(0)
    guiVideoTextureKernel_00694e68:
        FLD dword ptr [esp + 0x18]
    guiVideoTextureKernel_00694e6c:
        FCOMP st(1)
    guiVideoTextureKernel_00694e6e:
        FNSTSW ax
    guiVideoTextureKernel_00694e70:
        SAHF 
    guiVideoTextureKernel_00694e71:
        JBE guiVideoTextureKernel_00694e96
    guiVideoTextureKernel_00694e73:
        FLD dword ptr [esp]
    guiVideoTextureKernel_00694e76:
        FLD dword ptr [esp + 0xc]
    guiVideoTextureKernel_00694e7a:
        FSUB st(1), st(0)
    guiVideoTextureKernel_00694e7c:
        FLD dword ptr [esp + 0x18]
    guiVideoTextureKernel_00694e80:
        FLD st(0)
    guiVideoTextureKernel_00694e82:
        FSUB st(0), st(4)
    guiVideoTextureKernel_00694e84:
        FMULP st(3), st(0)
    guiVideoTextureKernel_00694e86:
        FSUB dword ptr [esp + 0x10]
    guiVideoTextureKernel_00694e8a:
        FDIVP st(2), st(0)
    guiVideoTextureKernel_00694e8c:
        FADDP st(1), st(0)
    guiVideoTextureKernel_00694e8e:
        FSTP dword ptr [esp + 0xc]
    guiVideoTextureKernel_00694e92:
        FST dword ptr [esp + 0x18]
    guiVideoTextureKernel_00694e96:
        FSTP st(0)
    guiVideoTextureKernel_00694e98:
        PUSH eax
        MOV eax, dword ptr [guiVideoScaleX]
        FLD dword ptr [eax]
        POP eax
    guiVideoTextureKernel_00694e9e:
        PUSH ecx
        MOV ecx, dword ptr [guiVideoProfileStopped]
        MOVZX eax, byte ptr [ecx]
        POP ecx
    guiVideoTextureKernel_00694ea5:
        TEST eax, eax
    guiVideoTextureKernel_00694ea7:
        FLD dword ptr [esp + 0x14]
    guiVideoTextureKernel_00694eab:
        FMUL st(0), st(1)
    guiVideoTextureKernel_00694ead:
        FSTP dword ptr [esp + 0x14]
    guiVideoTextureKernel_00694eb1:
        FLD dword ptr [esp + 0x1c]
    guiVideoTextureKernel_00694eb5:
        FMULP st(1), st(0)
    guiVideoTextureKernel_00694eb7:
        FSTP dword ptr [esp + 0x1c]
    guiVideoTextureKernel_00694ebb:
        PUSH eax
        MOV eax, dword ptr [guiVideoScaleY]
        FLD dword ptr [eax]
        POP eax
    guiVideoTextureKernel_00694ec1:
        FLD dword ptr [esp + 0x10]
    guiVideoTextureKernel_00694ec5:
        FMUL st(0), st(1)
    guiVideoTextureKernel_00694ec7:
        FSTP dword ptr [esp + 0x10]
    guiVideoTextureKernel_00694ecb:
        FLD dword ptr [esp + 0x18]
    guiVideoTextureKernel_00694ecf:
        FMULP st(1), st(0)
    guiVideoTextureKernel_00694ed1:
        FSTP dword ptr [esp + 0x18]
    guiVideoTextureKernel_00694ed5:
        JNE guiVideoTextureKernel_00694f17
    guiVideoTextureKernel_00694ed7:
        RDTSC 
    guiVideoTextureKernel_00694ed9:
        MOV dword ptr [esp + 0x20], eax
    guiVideoTextureKernel_00694edd:
        MOV dword ptr [esp + 0x24], edx
    guiVideoTextureKernel_00694ee1:
        MOV eax, dword ptr [esp + 0x20]
    guiVideoTextureKernel_00694ee5:
        MOV edx, dword ptr [esp + 0x24]
    guiVideoTextureKernel_00694ee9:
        PUSH eax
        MOV eax, dword ptr [guiVideoLockCounter]
        MOVZX ebp, byte ptr [eax + 28]
        POP eax
    guiVideoTextureKernel_00694ef0:
        PUSH ecx
        MOV ecx, dword ptr [guiVideoLockCounter]
        MOV dword ptr [ecx], eax
        POP ecx
    guiVideoTextureKernel_00694ef5:
        TEST ebp, ebp
    guiVideoTextureKernel_00694ef7:
        PUSH eax
        MOV eax, dword ptr [guiVideoLockCounter]
        MOV dword ptr [eax + 4], edx
        POP eax
    guiVideoTextureKernel_00694efd:
        JE guiVideoTextureKernel_00694f10
    guiVideoTextureKernel_00694eff:
        XOR eax, eax
    guiVideoTextureKernel_00694f01:
        PUSH ecx
        MOV ecx, dword ptr [guiVideoLockCounter]
        MOV dword ptr [ecx + 16], eax
        POP ecx
    guiVideoTextureKernel_00694f06:
        PUSH ecx
        MOV ecx, dword ptr [guiVideoLockCounter]
        MOV dword ptr [ecx + 20], eax
        POP ecx
    guiVideoTextureKernel_00694f0b:
        PUSH eax
        MOV eax, dword ptr [guiVideoLockCounter]
        MOV byte ptr [eax + 28], al
        POP eax
    guiVideoTextureKernel_00694f10:
        PUSH eax
        MOV eax, dword ptr [guiVideoLockCounter]
        MOV byte ptr [eax + 29], 0
        POP eax
    guiVideoTextureKernel_00694f17:
        MOV dword ptr [esp + 0x40], 0
    guiVideoTextureKernel_00694f1f:
        PUSH eax
        MOV eax, dword ptr [guiVideoVertexCursor]
        MOV edi, dword ptr [eax]
        POP eax
    guiVideoTextureKernel_00694f25:
        LEA eax, [edi + 4]
    guiVideoTextureKernel_00694f28:
        CMP eax, 0x2000
    guiVideoTextureKernel_00694f2d:
        JLE guiVideoTextureKernel_00694f46
    guiVideoTextureKernel_00694f2f:
        PUSH eax
        MOV eax, dword ptr [guiVideoVertexBuffer]
        MOV ecx, dword ptr [eax]
        POP eax
    guiVideoTextureKernel_00694f35:
        MOV eax, dword ptr [ecx]
    guiVideoTextureKernel_00694f37:
        CALL dword ptr [eax + 0x1c]
    guiVideoTextureKernel_00694f3a:
        XOR edi, edi
    guiVideoTextureKernel_00694f3c:
        PUSH eax
        MOV eax, dword ptr [guiVideoVertexCursor]
        MOV dword ptr [eax], 0
        POP eax
    guiVideoTextureKernel_00694f46:
        PUSH eax
        MOV eax, dword ptr [guiVideoVertexBuffer]
        MOV ecx, dword ptr [eax]
        POP eax
    guiVideoTextureKernel_00694f4c:
        TEST edi, edi
    guiVideoTextureKernel_00694f4e:
        JE guiVideoTextureKernel_00694f57
    guiVideoTextureKernel_00694f50:
        MOV ebp, 0x20
    guiVideoTextureKernel_00694f55:
        JMP guiVideoTextureKernel_00694f5c
    guiVideoTextureKernel_00694f57:
        MOV ebp, 0x10
    guiVideoTextureKernel_00694f5c:
        MOV eax, dword ptr [ecx]
    guiVideoTextureKernel_00694f5e:
        ADD edi, edi
    guiVideoTextureKernel_00694f60:
        ADD edi, edi
    guiVideoTextureKernel_00694f62:
        LEA edx, [edi + edi]
    guiVideoTextureKernel_00694f65:
        ADD edx, edx
    guiVideoTextureKernel_00694f67:
        ADD edx, edx
    guiVideoTextureKernel_00694f69:
        SUB edx, edi
    guiVideoTextureKernel_00694f6b:
        LEA edi, [esp + 0x40]
    guiVideoTextureKernel_00694f6f:
        OR ebp, 0xc
    guiVideoTextureKernel_00694f72:
        PUSH ebp
    guiVideoTextureKernel_00694f73:
        PUSH edi
    guiVideoTextureKernel_00694f74:
        PUSH 0x70
    guiVideoTextureKernel_00694f76:
        PUSH edx
    guiVideoTextureKernel_00694f77:
        CALL dword ptr [eax + 0x14]
    guiVideoTextureKernel_00694f7a:
        TEST eax, eax
    guiVideoTextureKernel_00694f7c:
        JE guiVideoTextureKernel_006951b4
    guiVideoTextureKernel_00694f82:
        PUSH eax
        MOV eax, dword ptr [guiVideoVertexCursor]
        MOV ebp, dword ptr [eax]
        POP eax
    guiVideoTextureKernel_00694f88:
        LEA eax, [ebp + 4]
    guiVideoTextureKernel_00694f8b:
        PUSH eax
        MOV eax, dword ptr [guiVideoLockCounter]
        MOVZX edx, byte ptr [eax + 29]
        POP eax
    guiVideoTextureKernel_00694f92:
        PUSH ecx
        MOV ecx, dword ptr [guiVideoVertexCursor]
        MOV dword ptr [ecx], eax
        POP ecx
    guiVideoTextureKernel_00694f97:
        TEST edx, edx
    guiVideoTextureKernel_00694f99:
        JNE guiVideoTextureKernel_00694fea
    guiVideoTextureKernel_00694f9b:
        RDTSC 
    guiVideoTextureKernel_00694f9d:
        MOV dword ptr [esp + 0x38], eax
    guiVideoTextureKernel_00694fa1:
        MOV dword ptr [esp + 0x3c], edx
    guiVideoTextureKernel_00694fa5:
        MOV ecx, dword ptr [esp + 0x38]
    guiVideoTextureKernel_00694fa9:
        MOV edi, dword ptr [esp + 0x3c]
    guiVideoTextureKernel_00694fad:
        PUSH ecx
        MOV ecx, dword ptr [guiVideoLockCounter]
        MOV eax, dword ptr [ecx]
        POP ecx
    guiVideoTextureKernel_00694fb2:
        PUSH eax
        MOV eax, dword ptr [guiVideoLockCounter]
        MOV dword ptr [eax + 8], ecx
        POP eax
    guiVideoTextureKernel_00694fb8:
        PUSH eax
        MOV eax, dword ptr [guiVideoLockCounter]
        MOV edx, dword ptr [eax + 4]
        POP eax
    guiVideoTextureKernel_00694fbe:
        SUB ecx, eax
    guiVideoTextureKernel_00694fc0:
        PUSH eax
        MOV eax, dword ptr [guiVideoLockCounter]
        MOV dword ptr [eax + 12], edi
        POP eax
    guiVideoTextureKernel_00694fc6:
        PUSH ecx
        MOV ecx, dword ptr [guiVideoLockCounter]
        MOV eax, dword ptr [ecx + 24]
        POP ecx
    guiVideoTextureKernel_00694fcb:
        SBB edi, edx
    guiVideoTextureKernel_00694fcd:
        CDQ 
    guiVideoTextureKernel_00694fce:
        PUSH edx
    guiVideoTextureKernel_00694fcf:
        PUSH eax
    guiVideoTextureKernel_00694fd0:
        PUSH edi
    guiVideoTextureKernel_00694fd1:
        PUSH ecx
    guiVideoTextureKernel_00694fd2:
        CALL guiVideoSignedDivide
    guiVideoTextureKernel_00694fd7:
        PUSH ecx
        MOV ecx, dword ptr [guiVideoLockCounter]
        ADD dword ptr [ecx + 16], eax
        POP ecx
    guiVideoTextureKernel_00694fdd:
        PUSH eax
        MOV eax, dword ptr [guiVideoLockCounter]
        ADC dword ptr [eax + 20], edx
        POP eax
    guiVideoTextureKernel_00694fe3:
        PUSH eax
        MOV eax, dword ptr [guiVideoLockCounter]
        MOV byte ptr [eax + 29], 1
        POP eax
    guiVideoTextureKernel_00694fea:
        MOV edi, dword ptr [esp + 0x40]
    guiVideoTextureKernel_00694fee:
        XOR eax, eax
    guiVideoTextureKernel_00694ff0:
        MOV edx, 0x7149f2ca
    guiVideoTextureKernel_00694ff5:
        FLD dword ptr [esp + 0x14]
    guiVideoTextureKernel_00694ff9:
        FST dword ptr [edi]
    guiVideoTextureKernel_00694ffb:
        FLD dword ptr [esp + 0x18]
    guiVideoTextureKernel_00694fff:
        PUSH eax
        MOV eax, dword ptr [guiVideoVertexColor]
        MOV ecx, dword ptr [eax]
        POP eax
    guiVideoTextureKernel_00695005:
        FST dword ptr [edi + 4]
    guiVideoTextureKernel_00695008:
        MOV dword ptr [edi + 8], eax
    guiVideoTextureKernel_0069500b:
        MOV dword ptr [edi + 0xc], edx
    guiVideoTextureKernel_0069500e:
        MOV dword ptr [edi + 0x10], ecx
    guiVideoTextureKernel_00695011:
        FLD dword ptr [esp + 8]
    guiVideoTextureKernel_00695015:
        FLD st(0)
    guiVideoTextureKernel_00695017:
        FMUL dword ptr [esp + 0x6c]
    guiVideoTextureKernel_0069501b:
        FADD dword ptr [esp + 0x64]
    guiVideoTextureKernel_0069501f:
        FLD dword ptr [esp + 0xc]
    guiVideoTextureKernel_00695023:
        FLD st(0)
    guiVideoTextureKernel_00695025:
        FLD st(2)
    guiVideoTextureKernel_00695027:
        FXCH st(1)
    guiVideoTextureKernel_00695029:
        FMUL dword ptr [esp + 0x74]
    guiVideoTextureKernel_0069502d:
        FADD st(1), st(0)
    guiVideoTextureKernel_0069502f:
        FXCH st(1)
    guiVideoTextureKernel_00695031:
        FSTP dword ptr [edi + 0x14]
    guiVideoTextureKernel_00695034:
        FXCH st(3)
    guiVideoTextureKernel_00695036:
        FMUL dword ptr [esp + 0x70]
    guiVideoTextureKernel_0069503a:
        FADD dword ptr [esp + 0x68]
    guiVideoTextureKernel_0069503e:
        FLD st(0)
    guiVideoTextureKernel_00695040:
        FXCH st(2)
    guiVideoTextureKernel_00695042:
        FMUL dword ptr [esp + 0x78]
    guiVideoTextureKernel_00695046:
        FADD st(2), st(0)
    guiVideoTextureKernel_00695048:
        FXCH st(2)
    guiVideoTextureKernel_0069504a:
        FSTP dword ptr [edi + 0x18]
    guiVideoTextureKernel_0069504d:
        FXCH st(5)
    guiVideoTextureKernel_0069504f:
        FSTP dword ptr [edi + 0x1c]
    guiVideoTextureKernel_00695052:
        FLD dword ptr [esp + 0x10]
    guiVideoTextureKernel_00695056:
        PUSH eax
        MOV eax, dword ptr [guiVideoVertexColor]
        MOV ecx, dword ptr [eax]
        POP eax
    guiVideoTextureKernel_0069505c:
        FST dword ptr [edi + 0x20]
    guiVideoTextureKernel_0069505f:
        MOV dword ptr [edi + 0x24], eax
    guiVideoTextureKernel_00695062:
        MOV dword ptr [edi + 0x28], edx
    guiVideoTextureKernel_00695065:
        MOV dword ptr [edi + 0x2c], ecx
    guiVideoTextureKernel_00695068:
        FLD dword ptr [esp + 0x74]
    guiVideoTextureKernel_0069506c:
        FLD dword ptr [esp]
    guiVideoTextureKernel_0069506f:
        FMUL st(1), st(0)
    guiVideoTextureKernel_00695071:
        FXCH st(1)
    guiVideoTextureKernel_00695073:
        FADD st(4), st(0)
    guiVideoTextureKernel_00695075:
        FXCH st(4)
    guiVideoTextureKernel_00695077:
        FSTP dword ptr [edi + 0x30]
    guiVideoTextureKernel_0069507a:
        FMUL dword ptr [esp + 0x78]
    guiVideoTextureKernel_0069507e:
        FADD st(6), st(0)
    guiVideoTextureKernel_00695080:
        FXCH st(6)
    guiVideoTextureKernel_00695082:
        FSTP dword ptr [edi + 0x34]
    guiVideoTextureKernel_00695085:
        FLD dword ptr [esp + 0x1c]
    guiVideoTextureKernel_00695089:
        FST dword ptr [edi + 0x38]
    guiVideoTextureKernel_0069508c:
        FXCH st(5)
    guiVideoTextureKernel_0069508e:
        FSTP dword ptr [edi + 0x3c]
    guiVideoTextureKernel_00695091:
        PUSH eax
        MOV eax, dword ptr [guiVideoVertexColor]
        MOV ecx, dword ptr [eax]
        POP eax
    guiVideoTextureKernel_00695097:
        MOV dword ptr [edi + 0x40], eax
    guiVideoTextureKernel_0069509a:
        MOV dword ptr [edi + 0x44], edx
    guiVideoTextureKernel_0069509d:
        MOV dword ptr [edi + 0x48], ecx
    guiVideoTextureKernel_006950a0:
        FLD dword ptr [esp + 0x6c]
    guiVideoTextureKernel_006950a4:
        FLD dword ptr [esp + 4]
    guiVideoTextureKernel_006950a8:
        FMUL st(1), st(0)
    guiVideoTextureKernel_006950aa:
        FXCH st(1)
    guiVideoTextureKernel_006950ac:
        FADD dword ptr [esp + 0x64]
    guiVideoTextureKernel_006950b0:
        FADD st(5), st(0)
    guiVideoTextureKernel_006950b2:
        FADDP st(4), st(0)
    guiVideoTextureKernel_006950b4:
        FXCH st(4)
    guiVideoTextureKernel_006950b6:
        FSTP dword ptr [edi + 0x4c]
    guiVideoTextureKernel_006950b9:
        FXCH st(3)
    guiVideoTextureKernel_006950bb:
        FMUL dword ptr [esp + 0x70]
    guiVideoTextureKernel_006950bf:
        FADD dword ptr [esp + 0x68]
    guiVideoTextureKernel_006950c3:
        FADD st(1), st(0)
    guiVideoTextureKernel_006950c5:
        FADDP st(5), st(0)
    guiVideoTextureKernel_006950c7:
        FSTP dword ptr [edi + 0x50]
    guiVideoTextureKernel_006950ca:
        FXCH st(2)
    guiVideoTextureKernel_006950cc:
        FSTP dword ptr [edi + 0x54]
    guiVideoTextureKernel_006950cf:
        FSTP dword ptr [edi + 0x58]
    guiVideoTextureKernel_006950d2:
        MOV dword ptr [edi + 0x5c], eax
    guiVideoTextureKernel_006950d5:
        MOV dword ptr [edi + 0x60], edx
    guiVideoTextureKernel_006950d8:
        PUSH ecx
        MOV ecx, dword ptr [guiVideoVertexColor]
        MOV eax, dword ptr [ecx]
        POP ecx
    guiVideoTextureKernel_006950dd:
        MOV dword ptr [edi + 0x64], eax
    guiVideoTextureKernel_006950e0:
        FSTP dword ptr [edi + 0x68]
    guiVideoTextureKernel_006950e3:
        FSTP dword ptr [edi + 0x6c]
    guiVideoTextureKernel_006950e6:
        CALL guiVideoUnlock
    guiVideoTextureKernel_006950eb:
        MOV ecx, esi
    guiVideoTextureKernel_006950ed:
        CALL guiVideoBindTexture
    guiVideoTextureKernel_006950f2:
        PUSH ecx
        MOV ecx, dword ptr [guiVideoProfileStopped]
        MOVZX eax, byte ptr [ecx]
        POP ecx
    guiVideoTextureKernel_006950f9:
        TEST eax, eax
    guiVideoTextureKernel_006950fb:
        JNE guiVideoTextureKernel_0069513d
    guiVideoTextureKernel_006950fd:
        RDTSC 
    guiVideoTextureKernel_006950ff:
        MOV dword ptr [esp + 0x28], eax
    guiVideoTextureKernel_00695103:
        MOV dword ptr [esp + 0x2c], edx
    guiVideoTextureKernel_00695107:
        MOV eax, dword ptr [esp + 0x28]
    guiVideoTextureKernel_0069510b:
        MOV edx, dword ptr [esp + 0x2c]
    guiVideoTextureKernel_0069510f:
        PUSH eax
        MOV eax, dword ptr [guiVideoDrawCounter]
        MOVZX ecx, byte ptr [eax + 28]
        POP eax
    guiVideoTextureKernel_00695116:
        PUSH ecx
        MOV ecx, dword ptr [guiVideoDrawCounter]
        MOV dword ptr [ecx], eax
        POP ecx
    guiVideoTextureKernel_0069511b:
        TEST ecx, ecx
    guiVideoTextureKernel_0069511d:
        PUSH eax
        MOV eax, dword ptr [guiVideoDrawCounter]
        MOV dword ptr [eax + 4], edx
        POP eax
    guiVideoTextureKernel_00695123:
        JE guiVideoTextureKernel_00695136
    guiVideoTextureKernel_00695125:
        XOR eax, eax
    guiVideoTextureKernel_00695127:
        PUSH ecx
        MOV ecx, dword ptr [guiVideoDrawCounter]
        MOV dword ptr [ecx + 16], eax
        POP ecx
    guiVideoTextureKernel_0069512c:
        PUSH ecx
        MOV ecx, dword ptr [guiVideoDrawCounter]
        MOV dword ptr [ecx + 20], eax
        POP ecx
    guiVideoTextureKernel_00695131:
        PUSH eax
        MOV eax, dword ptr [guiVideoDrawCounter]
        MOV byte ptr [eax + 28], al
        POP eax
    guiVideoTextureKernel_00695136:
        PUSH eax
        MOV eax, dword ptr [guiVideoDrawCounter]
        MOV byte ptr [eax + 29], 0
        POP eax
    guiVideoTextureKernel_0069513d:
        PUSH eax
        MOV eax, dword ptr [guiVideoDriver]
        MOV ecx, dword ptr [eax]
        POP eax
    guiVideoTextureKernel_00695143:
        MOV eax, dword ptr [ecx]
    guiVideoTextureKernel_00695145:
        PUSH 2
    guiVideoTextureKernel_00695147:
        PUSH ebp
    guiVideoTextureKernel_00695148:
        PUSH 5
    guiVideoTextureKernel_0069514a:
        CALL dword ptr [eax + 0x150]
    guiVideoTextureKernel_00695150:
        PUSH ecx
        MOV ecx, dword ptr [guiVideoDrawCounter]
        MOVZX eax, byte ptr [ecx + 29]
        POP ecx
    guiVideoTextureKernel_00695157:
        TEST eax, eax
    guiVideoTextureKernel_00695159:
        JNE guiVideoTextureKernel_006951ab
    guiVideoTextureKernel_0069515b:
        RDTSC 
    guiVideoTextureKernel_0069515d:
        MOV dword ptr [esp + 0x30], eax
    guiVideoTextureKernel_00695161:
        MOV dword ptr [esp + 0x34], edx
    guiVideoTextureKernel_00695165:
        MOV ebp, dword ptr [esp + 0x30]
    guiVideoTextureKernel_00695169:
        MOV ecx, dword ptr [esp + 0x34]
    guiVideoTextureKernel_0069516d:
        PUSH eax
        MOV eax, dword ptr [guiVideoDrawCounter]
        MOV esi, dword ptr [eax]
        POP eax
    guiVideoTextureKernel_00695173:
        PUSH eax
        MOV eax, dword ptr [guiVideoDrawCounter]
        MOV dword ptr [eax + 8], ebp
        POP eax
    guiVideoTextureKernel_00695179:
        PUSH eax
        MOV eax, dword ptr [guiVideoDrawCounter]
        MOV edi, dword ptr [eax + 4]
        POP eax
    guiVideoTextureKernel_0069517f:
        SUB ebp, esi
    guiVideoTextureKernel_00695181:
        PUSH eax
        MOV eax, dword ptr [guiVideoDrawCounter]
        MOV dword ptr [eax + 12], ecx
        POP eax
    guiVideoTextureKernel_00695187:
        PUSH ecx
        MOV ecx, dword ptr [guiVideoDrawCounter]
        MOV eax, dword ptr [ecx + 24]
        POP ecx
    guiVideoTextureKernel_0069518c:
        SBB ecx, edi
    guiVideoTextureKernel_0069518e:
        CDQ 
    guiVideoTextureKernel_0069518f:
        PUSH edx
    guiVideoTextureKernel_00695190:
        PUSH eax
    guiVideoTextureKernel_00695191:
        PUSH ecx
    guiVideoTextureKernel_00695192:
        PUSH ebp
    guiVideoTextureKernel_00695193:
        CALL guiVideoSignedDivide
    guiVideoTextureKernel_00695198:
        PUSH ecx
        MOV ecx, dword ptr [guiVideoDrawCounter]
        ADD dword ptr [ecx + 16], eax
        POP ecx
    guiVideoTextureKernel_0069519e:
        PUSH eax
        MOV eax, dword ptr [guiVideoDrawCounter]
        ADC dword ptr [eax + 20], edx
        POP eax
    guiVideoTextureKernel_006951a4:
        PUSH eax
        MOV eax, dword ptr [guiVideoDrawCounter]
        MOV byte ptr [eax + 29], 1
        POP eax
    guiVideoTextureKernel_006951ab:
        ADD esp, 0x44
    guiVideoTextureKernel_006951ae:
        POP ebp
    guiVideoTextureKernel_006951af:
        POP esi
    guiVideoTextureKernel_006951b0:
        POP edi
    guiVideoTextureKernel_006951b1:
        RET 0x28
    guiVideoTextureKernel_006951b4:
        MOV ecx, offset guiVideoFontSource
    guiVideoTextureKernel_006951b9:
        MOV edx, 0xad
    guiVideoTextureKernel_006951be:
        CALL guiVideoDiagnosticContext
    guiVideoTextureKernel_006951c3:
        PUSH eax
        MOV eax, dword ptr [guiVideoDriver]
        MOV ecx, dword ptr [eax]
        POP eax
    guiVideoTextureKernel_006951c9:
        MOV eax, dword ptr [ecx]
    guiVideoTextureKernel_006951cb:
        CALL dword ptr [eax + 0x10]
    guiVideoTextureKernel_006951ce:
        PUSH eax
    guiVideoTextureKernel_006951cf:
        PUSH offset guiVideoDriverError
    guiVideoTextureKernel_006951d4:
        CALL guiVideoFatal
    guiVideoTextureKernel_006951d9:
        ADD esp, 8
    guiVideoTextureKernel_006951dc:
        JMP guiVideoTextureKernel_00694f82
    guiVideoTextureKernel_006951e1:
        FSTP st(0)
    guiVideoTextureKernel_006951e3:
        FSTP st(0)
    guiVideoTextureKernel_006951e5:
        FSTP st(0)
    guiVideoTextureKernel_006951e7:
        FSTP st(0)
    guiVideoTextureKernel_006951e9:
        ADD esp, 0x44
    guiVideoTextureKernel_006951ec:
        POP ebp
    guiVideoTextureKernel_006951ed:
        POP esi
    guiVideoTextureKernel_006951ee:
        POP edi
    guiVideoTextureKernel_006951ef:
        RET 0x28
    guiVideoTextureKernel_006951f2:
        FSTP st(0)
    guiVideoTextureKernel_006951f4:
        FSTP st(0)
    guiVideoTextureKernel_006951f6:
        FSTP st(0)
    guiVideoTextureKernel_006951f8:
        FSTP st(0)
    guiVideoTextureKernel_006951fa:
        ADD esp, 0x44
    guiVideoTextureKernel_006951fd:
        POP ebp
    guiVideoTextureKernel_006951fe:
        POP esi
    guiVideoTextureKernel_006951ff:
        POP edi
    guiVideoTextureKernel_00695200:
        RET 0x28
    guiVideoTextureKernel_00695203:
        FSTP st(0)
    guiVideoTextureKernel_00695205:
        FSTP st(0)
    guiVideoTextureKernel_00695207:
        FSTP st(0)
    guiVideoTextureKernel_00695209:
        FSTP st(0)
    guiVideoTextureKernel_0069520b:
        ADD esp, 0x44
    guiVideoTextureKernel_0069520e:
        POP ebp
    guiVideoTextureKernel_0069520f:
        POP esi
    guiVideoTextureKernel_00695210:
        POP edi
    guiVideoTextureKernel_00695211:
        RET 0x28
    guiVideoTextureKernel_00695214:
        FSTP st(0)
    guiVideoTextureKernel_00695216:
        FSTP st(0)
    guiVideoTextureKernel_00695218:
        FSTP st(0)
    guiVideoTextureKernel_0069521a:
        FSTP st(0)
    guiVideoTextureKernel_0069521c:
        ADD esp, 0x44
    guiVideoTextureKernel_0069521f:
        POP ebp
    guiVideoTextureKernel_00695220:
        POP esi
    guiVideoTextureKernel_00695221:
        POP edi
    guiVideoTextureKernel_00695222:
        RET 0x28
    guiVideoTextureKernel_00695225:
        FSTP st(0)
    guiVideoTextureKernel_00695227:
        FSTP st(0)
    guiVideoTextureKernel_00695229:
        FSTP st(0)
    guiVideoTextureKernel_0069522b:
        FSTP st(0)
    guiVideoTextureKernel_0069522d:
        ADD esp, 0x44
    guiVideoTextureKernel_00695230:
        POP ebp
    guiVideoTextureKernel_00695231:
        POP esi
    guiVideoTextureKernel_00695232:
        POP edi
    guiVideoTextureKernel_00695233:
        RET 0x28
    }
}
