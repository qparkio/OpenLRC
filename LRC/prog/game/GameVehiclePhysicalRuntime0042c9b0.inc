//Complete original0042c9b0; recovery\native\output\garage_physical_runtime_helper_owners\function_0042c9b0.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0042c9b0:
    PUSH EDI
physicalRuntime_0042c9b1:
    PUSH ESI
physicalRuntime_0042c9b2:
    SUB ESP,0x90
physicalRuntime_0042c9b8:
    MOV EDI,dword ptr [ESP + 0x9c]
physicalRuntime_0042c9bf:
    MOV ESI,dword ptr [ESP + 0xa0]
physicalRuntime_0042c9c6:
    FLD dword ptr [EDI]
physicalRuntime_0042c9c8:
    MOV EAX,dword ptr [EDI]
physicalRuntime_0042c9ca:
    FST dword ptr [ESP + 0x14]
physicalRuntime_0042c9ce:
    FMUL st(0), ST(0)
physicalRuntime_0042c9d0:
    MOV dword ptr [ESP + 0x84],EAX
physicalRuntime_0042c9d7:
    MOV EAX,dword ptr [EDI + 0x4]
physicalRuntime_0042c9da:
    FLD dword ptr [EDI + 0x4]
physicalRuntime_0042c9dd:
    FST dword ptr [ESP + 0x10]
physicalRuntime_0042c9e1:
    MOV dword ptr [ESP + 0x88],EAX
physicalRuntime_0042c9e8:
    MOV EAX,dword ptr [EDI + 0x8]
physicalRuntime_0042c9eb:
    FLD dword ptr [EDI + 0x8]
physicalRuntime_0042c9ee:
    FXCH ST(1)
physicalRuntime_0042c9f0:
    FMUL st(0), ST(0)
physicalRuntime_0042c9f2:
    FADDP ST(2), ST(0)
physicalRuntime_0042c9f4:
    FST dword ptr [ESP + 0x18]
physicalRuntime_0042c9f8:
    FMUL st(0), ST(0)
physicalRuntime_0042c9fa:
    MOV dword ptr [ESP + 0x8c],EAX
physicalRuntime_0042ca01:
    MOV EAX,dword ptr [EDI + 0xc]
physicalRuntime_0042ca04:
    FADDP ST(1), ST(0)
physicalRuntime_0042ca06:
    FLD dword ptr [EDI + 0xc]
physicalRuntime_0042ca09:
    FXCH ST(1)
physicalRuntime_0042ca0b:
    FSQRT
physicalRuntime_0042ca0d:
    FXCH ST(1)
physicalRuntime_0042ca0f:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_0042ca13:
    MOV dword ptr [ESP + 0x78],EAX
physicalRuntime_0042ca17:
    FLD dword ptr [EDI + 0x10]
physicalRuntime_0042ca1a:
    MOV EAX,dword ptr [EDI + 0x10]
physicalRuntime_0042ca1d:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0042ca21:
    MOV dword ptr [ESP + 0x7c],EAX
physicalRuntime_0042ca25:
    FLD dword ptr [EDI + 0x14]
physicalRuntime_0042ca28:
    MOV EAX,dword ptr [EDI + 0x14]
physicalRuntime_0042ca2b:
    FSTP dword ptr [ESP]
physicalRuntime_0042ca2e:
    MOV dword ptr [ESP + 0x80],EAX
physicalRuntime_0042ca35:
    FLD dword ptr [EDI + 0x18]
physicalRuntime_0042ca38:
    MOV EAX,dword ptr [EDI + 0x24]
physicalRuntime_0042ca3b:
    FLD dword ptr [EDI + 0x1c]
physicalRuntime_0042ca3e:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_0042ca42:
    FLD dword ptr [EDI + 0x20]
physicalRuntime_0042ca45:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_0042ca49:
    FLD dword ptr [EDI + 0x24]
physicalRuntime_0042ca4c:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_0042ca50:
    MOV dword ptr [ESP + 0x6c],EAX
physicalRuntime_0042ca54:
    MOV EAX,dword ptr [EDI + 0x28]
physicalRuntime_0042ca57:
    FLD dword ptr [EDI + 0x28]
physicalRuntime_0042ca5a:
    MOV dword ptr [ESP + 0x70],EAX
physicalRuntime_0042ca5e:
    FLD dword ptr [EDI + 0x2c]
physicalRuntime_0042ca61:
    XOR EDI,EDI
physicalRuntime_0042ca63:
    FXCH ST(3)
physicalRuntime_0042ca65:
    FCOM dword ptr [physicalRuntimeConstant008f99dc]
physicalRuntime_0042ca6b:
    FNSTSW AX
physicalRuntime_0042ca6d:
    SAHF
physicalRuntime_0042ca6e:
    JZ physicalRuntime_0042ce57
physicalRuntime_0042ca74:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_0042ca78:
    FDIV st(0), ST(1)
physicalRuntime_0042ca7a:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0042ca7e:
    FDIV st(0), ST(2)
physicalRuntime_0042ca80:
    FXCH ST(2)
physicalRuntime_0042ca82:
    FDIVR dword ptr [ESP + 0x18]
physicalRuntime_0042ca86:
    FLD ST(4)
physicalRuntime_0042ca88:
    FMUL st(0), ST(2)
physicalRuntime_0042ca8a:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0042ca8e:
    FMUL st(0), ST(4)
physicalRuntime_0042ca90:
    FADDP ST(1), ST(0)
physicalRuntime_0042ca92:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_0042ca96:
    FMUL st(0), ST(2)
physicalRuntime_0042ca98:
    FADDP ST(1), ST(0)
physicalRuntime_0042ca9a:
    FMUL ST(2), ST(0)
physicalRuntime_0042ca9c:
    FMUL ST(3), ST(0)
physicalRuntime_0042ca9e:
    FMUL ST(1), ST(0)
physicalRuntime_0042caa0:
    FCOMP dword ptr [physicalRuntimeConstant008f99dc]
physicalRuntime_0042caa6:
    FNSTSW AX
physicalRuntime_0042caa8:
    SAHF
physicalRuntime_0042caa9:
    JBE physicalRuntime_0042cad8
physicalRuntime_0042caab:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_0042caaf:
    FADDP ST(2), ST(0)
physicalRuntime_0042cab1:
    FXCH ST(1)
physicalRuntime_0042cab3:
    FSTP dword ptr [ESP + 0x84]
physicalRuntime_0042caba:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0042cabe:
    FADDP ST(2), ST(0)
physicalRuntime_0042cac0:
    FXCH ST(1)
physicalRuntime_0042cac2:
    FSTP dword ptr [ESP + 0x88]
physicalRuntime_0042cac9:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_0042cacd:
    FADDP ST(1), ST(0)
physicalRuntime_0042cacf:
    FSTP dword ptr [ESP + 0x8c]
physicalRuntime_0042cad6:
    JMP physicalRuntime_0042caf2
physicalRuntime_0042cad8:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_0042cadc:
    FADDP ST(2), ST(0)
physicalRuntime_0042cade:
    FXCH ST(2)
physicalRuntime_0042cae0:
    FADDP ST(3), ST(0)
physicalRuntime_0042cae2:
    FST dword ptr [ESP + 0x20]
physicalRuntime_0042cae6:
    FXCH ST(1)
physicalRuntime_0042cae8:
    FADDP ST(4), ST(0)
physicalRuntime_0042caea:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_0042caee:
    FST dword ptr [ESP + 0x70]
physicalRuntime_0042caf2:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_0042caf6:
    FMUL st(0), ST(0)
physicalRuntime_0042caf8:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_0042cafc:
    FMUL st(0), ST(0)
physicalRuntime_0042cafe:
    FADDP ST(1), ST(0)
physicalRuntime_0042cb00:
    FLD dword ptr [ESP]
physicalRuntime_0042cb03:
    FMUL st(0), ST(0)
physicalRuntime_0042cb05:
    FADDP ST(1), ST(0)
physicalRuntime_0042cb07:
    FSQRT
physicalRuntime_0042cb09:
    FCOM dword ptr [physicalRuntimeConstant008f99dc]
physicalRuntime_0042cb0f:
    FNSTSW AX
physicalRuntime_0042cb11:
    SAHF
physicalRuntime_0042cb12:
    JZ physicalRuntime_0042ce38
physicalRuntime_0042cb18:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_0042cb1c:
    FDIV st(0), ST(1)
physicalRuntime_0042cb1e:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_0042cb22:
    FDIV st(0), ST(2)
physicalRuntime_0042cb24:
    FXCH ST(2)
physicalRuntime_0042cb26:
    FDIVR dword ptr [ESP]
physicalRuntime_0042cb29:
    FXCH ST(1)
physicalRuntime_0042cb2b:
    FMUL ST(4), ST(0)
physicalRuntime_0042cb2d:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0042cb31:
    FMUL st(0), ST(3)
physicalRuntime_0042cb33:
    FADDP ST(5), ST(0)
physicalRuntime_0042cb35:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_0042cb39:
    FMUL st(0), ST(2)
physicalRuntime_0042cb3b:
    FADDP ST(5), ST(0)
physicalRuntime_0042cb3d:
    FXCH ST(4)
physicalRuntime_0042cb3f:
    FCOM dword ptr [physicalRuntimeConstant008f99dc]
physicalRuntime_0042cb45:
    FNSTSW AX
physicalRuntime_0042cb47:
    SAHF
physicalRuntime_0042cb48:
    JBE physicalRuntime_0042cb7e
physicalRuntime_0042cb4a:
    FSTP ST(3)
physicalRuntime_0042cb4c:
    FXCH ST(4)
physicalRuntime_0042cb4e:
    FSTP dword ptr [ESP + 0x74]
physicalRuntime_0042cb52:
    FXCH ST(1)
physicalRuntime_0042cb54:
    FMUL ST(2), ST(0)
physicalRuntime_0042cb56:
    FMUL ST(1), ST(0)
physicalRuntime_0042cb58:
    FMULP ST(3), ST(0)
physicalRuntime_0042cb5a:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_0042cb5e:
    FADDP ST(2), ST(0)
physicalRuntime_0042cb60:
    FXCH ST(1)
physicalRuntime_0042cb62:
    FSTP dword ptr [ESP + 0x78]
physicalRuntime_0042cb66:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_0042cb6a:
    FADDP ST(1), ST(0)
physicalRuntime_0042cb6c:
    FSTP dword ptr [ESP + 0x7c]
physicalRuntime_0042cb70:
    FLD dword ptr [ESP]
physicalRuntime_0042cb73:
    FADDP ST(1), ST(0)
physicalRuntime_0042cb75:
    FSTP dword ptr [ESP + 0x80]
physicalRuntime_0042cb7c:
    JMP physicalRuntime_0042cba0
physicalRuntime_0042cb7e:
    FMUL ST(4), ST(0)
physicalRuntime_0042cb80:
    FMUL ST(2), ST(0)
physicalRuntime_0042cb82:
    FMULP ST(1), ST(0)
physicalRuntime_0042cb84:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_0042cb88:
    FADDP ST(4), ST(0)
physicalRuntime_0042cb8a:
    FXCH ST(1)
physicalRuntime_0042cb8c:
    FADDP ST(2), ST(0)
physicalRuntime_0042cb8e:
    FXCH ST(2)
physicalRuntime_0042cb90:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_0042cb94:
    FXCH ST(1)
physicalRuntime_0042cb96:
    FADDP ST(2), ST(0)
physicalRuntime_0042cb98:
    FSTP dword ptr [ESP + 0x70]
physicalRuntime_0042cb9c:
    FSTP dword ptr [ESP + 0x74]
physicalRuntime_0042cba0:
    FLD dword ptr [ESP + 0x84]
physicalRuntime_0042cba7:
    FST dword ptr [ESP + 0x20]
physicalRuntime_0042cbab:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_0042cbb2:
    FLD ST(0)
physicalRuntime_0042cbb4:
    FXCH ST(1)
physicalRuntime_0042cbb6:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_0042cbba:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_0042cbc1:
    FST dword ptr [ESP + 0x18]
physicalRuntime_0042cbc5:
    FLD dword ptr [ESP + 0x78]
physicalRuntime_0042cbc9:
    FST dword ptr [ESP + 0x14]
physicalRuntime_0042cbcd:
    FLD ST(0)
physicalRuntime_0042cbcf:
    FLD dword ptr [ESP + 0x7c]
physicalRuntime_0042cbd3:
    FMUL ST(6), ST(0)
physicalRuntime_0042cbd5:
    FST dword ptr [ESP + 0x10]
physicalRuntime_0042cbd9:
    FLD dword ptr [ESP + 0x80]
physicalRuntime_0042cbe0:
    FST dword ptr [ESP + 0xc]
physicalRuntime_0042cbe4:
    FMULP ST(6), ST(0)
physicalRuntime_0042cbe6:
    FLD ST(3)
physicalRuntime_0042cbe8:
    MOV dword ptr [ESP + 0x60],EDI
physicalRuntime_0042cbec:
    FXCH ST(1)
physicalRuntime_0042cbee:
    FMUL ST(4), ST(0)
physicalRuntime_0042cbf0:
    MOV dword ptr [ESP + 0x64],0x3f800000
physicalRuntime_0042cbf8:
    MOV dword ptr [ESP + 0x68],EDI
physicalRuntime_0042cbfc:
    FXCH ST(2)
physicalRuntime_0042cbfe:
    FMUL dword ptr [ESP + 0x64]
physicalRuntime_0042cc02:
    FMUL ST(1), ST(0)
physicalRuntime_0042cc04:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_0042cc08:
    FXCH ST(5)
physicalRuntime_0042cc0a:
    FST dword ptr [ESP + 0x4]
physicalRuntime_0042cc0e:
    FXCH ST(6)
physicalRuntime_0042cc10:
    FST dword ptr [ESP]
physicalRuntime_0042cc13:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_0042cc17:
    FMUL ST(4), ST(0)
physicalRuntime_0042cc19:
    FXCH ST(4)
physicalRuntime_0042cc1b:
    FSUBP ST(6), ST(0)
physicalRuntime_0042cc1d:
    FXCH ST(6)
physicalRuntime_0042cc1f:
    FMULP ST(3), ST(0)
physicalRuntime_0042cc21:
    FXCH ST(2)
physicalRuntime_0042cc23:
    FADDP ST(4), ST(0)
physicalRuntime_0042cc25:
    FLD ST(2)
physicalRuntime_0042cc27:
    FMULP ST(1), ST(0)
physicalRuntime_0042cc29:
    FLD ST(1)
physicalRuntime_0042cc2b:
    FLD dword ptr [ESP + 0x68]
physicalRuntime_0042cc2f:
    FMUL ST(2), ST(0)
physicalRuntime_0042cc31:
    FXCH ST(2)
physicalRuntime_0042cc33:
    FSUBP ST(5), ST(0)
physicalRuntime_0042cc35:
    FLD ST(1)
physicalRuntime_0042cc37:
    FMULP ST(6), ST(0)
physicalRuntime_0042cc39:
    FXCH ST(5)
physicalRuntime_0042cc3b:
    FADDP ST(4), ST(0)
physicalRuntime_0042cc3d:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_0042cc41:
    FLD ST(0)
physicalRuntime_0042cc43:
    FXCH ST(2)
physicalRuntime_0042cc45:
    FMUL ST(6), ST(0)
physicalRuntime_0042cc47:
    FLD dword ptr [ESP + 0x64]
physicalRuntime_0042cc4b:
    FMUL ST(3), ST(0)
physicalRuntime_0042cc4d:
    FXCH ST(5)
physicalRuntime_0042cc4f:
    FCHS
physicalRuntime_0042cc51:
    FXCH ST(3)
physicalRuntime_0042cc53:
    FMUL dword ptr [ESP + 0x20]
physicalRuntime_0042cc57:
    FSUBP ST(6), ST(0)
physicalRuntime_0042cc59:
    FLD ST(4)
physicalRuntime_0042cc5b:
    FMUL st(0), ST(2)
physicalRuntime_0042cc5d:
    FSUBP ST(7), ST(0)
physicalRuntime_0042cc5f:
    FXCH ST(5)
physicalRuntime_0042cc61:
    FDIV ST(6), ST(0)
physicalRuntime_0042cc63:
    FXCH ST(6)
physicalRuntime_0042cc65:
    FST dword ptr [ESP + 0x24]
physicalRuntime_0042cc69:
    FXCH ST(2)
physicalRuntime_0042cc6b:
    FMUL st(0), ST(5)
physicalRuntime_0042cc6d:
    FXCH ST(2)
physicalRuntime_0042cc6f:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_0042cc73:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_0042cc77:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_0042cc7b:
    FMUL ST(4), ST(0)
physicalRuntime_0042cc7d:
    FXCH ST(2)
physicalRuntime_0042cc7f:
    FADDP ST(4), ST(0)
physicalRuntime_0042cc81:
    FXCH ST(3)
physicalRuntime_0042cc83:
    FDIV st(0), ST(5)
physicalRuntime_0042cc85:
    FXCH ST(1)
physicalRuntime_0042cc87:
    FMUL ST(2), ST(0)
physicalRuntime_0042cc89:
    FXCH ST(1)
physicalRuntime_0042cc8b:
    FST dword ptr [ESP + 0x28]
physicalRuntime_0042cc8f:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_0042cc93:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_0042cc97:
    FSUBRP ST(2), ST(0)
physicalRuntime_0042cc99:
    FXCH ST(1)
physicalRuntime_0042cc9b:
    FDIV st(0), ST(4)
physicalRuntime_0042cc9d:
    FST dword ptr [ESP + 0x4]
physicalRuntime_0042cca1:
    MOV EDI,dword ptr [ESP + 0x34]
physicalRuntime_0042cca5:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_0042cca9:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_0042ccad:
    FLD ST(0)
physicalRuntime_0042ccaf:
    FMUL st(0), ST(3)
physicalRuntime_0042ccb1:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_0042ccb5:
    FLD ST(0)
physicalRuntime_0042ccb7:
    FCHS
physicalRuntime_0042ccb9:
    FMUL st(0), ST(6)
physicalRuntime_0042ccbb:
    FADDP ST(2), ST(0)
physicalRuntime_0042ccbd:
    FXCH ST(1)
physicalRuntime_0042ccbf:
    FDIV st(0), ST(6)
physicalRuntime_0042ccc1:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_0042ccc5:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_0042ccc9:
    FLD ST(1)
physicalRuntime_0042cccb:
    FMUL st(0), ST(3)
physicalRuntime_0042cccd:
    FXCH ST(1)
physicalRuntime_0042cccf:
    FMUL ST(3), ST(0)
physicalRuntime_0042ccd1:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_0042ccd5:
    FMUL ST(6), ST(0)
physicalRuntime_0042ccd7:
    FXCH ST(2)
physicalRuntime_0042ccd9:
    FSUBP ST(6), ST(0)
physicalRuntime_0042ccdb:
    FXCH ST(5)
physicalRuntime_0042ccdd:
    FDIV st(0), ST(6)
physicalRuntime_0042ccdf:
    FXCH ST(1)
physicalRuntime_0042cce1:
    FCHS
physicalRuntime_0042cce3:
    FMUL ST(4), ST(0)
physicalRuntime_0042cce5:
    FXCH ST(1)
physicalRuntime_0042cce7:
    FST dword ptr [ESP + 0x40]
physicalRuntime_0042cceb:
    FXCH ST(4)
physicalRuntime_0042cced:
    FADDP ST(3), ST(0)
physicalRuntime_0042ccef:
    FXCH ST(2)
physicalRuntime_0042ccf1:
    FDIV st(0), ST(5)
physicalRuntime_0042ccf3:
    FST dword ptr [ESP + 0x44]
physicalRuntime_0042ccf7:
    FXCH ST(3)
physicalRuntime_0042ccf9:
    FCHS
physicalRuntime_0042ccfb:
    FXCH ST(3)
physicalRuntime_0042ccfd:
    FCHS
physicalRuntime_0042ccff:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0042cd03:
    FMUL st(0), ST(2)
physicalRuntime_0042cd05:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_0042cd09:
    FSUBRP ST(1), ST(0)
physicalRuntime_0042cd0b:
    FDIV st(0), ST(6)
physicalRuntime_0042cd0d:
    FST dword ptr [ESP + 0x48]
physicalRuntime_0042cd11:
    FCHS
physicalRuntime_0042cd13:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0042cd17:
    FMUL ST(3), ST(0)
physicalRuntime_0042cd19:
    FMULP ST(6), ST(0)
physicalRuntime_0042cd1b:
    FXCH ST(3)
physicalRuntime_0042cd1d:
    FMUL dword ptr [ESP + 0x64]
physicalRuntime_0042cd21:
    FADDP ST(2), ST(0)
physicalRuntime_0042cd23:
    FXCH ST(1)
physicalRuntime_0042cd25:
    FDIV st(0), ST(5)
physicalRuntime_0042cd27:
    FST dword ptr [ESP + 0x4c]
physicalRuntime_0042cd2b:
    FCHS
physicalRuntime_0042cd2d:
    FLD dword ptr [ESP]
physicalRuntime_0042cd30:
    FSUBRP ST(5), ST(0)
physicalRuntime_0042cd32:
    FXCH ST(5)
physicalRuntime_0042cd34:
    FDIVP ST(4), ST(0)
physicalRuntime_0042cd36:
    FXCH ST(3)
physicalRuntime_0042cd38:
    FST dword ptr [ESP + 0x50]
physicalRuntime_0042cd3c:
    FCHS
physicalRuntime_0042cd3e:
    FXCH ST(1)
physicalRuntime_0042cd40:
    FMUL dword ptr [ESP + 0x74]
physicalRuntime_0042cd44:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0042cd48:
    FCHS
physicalRuntime_0042cd4a:
    FMUL dword ptr [ESP + 0x70]
physicalRuntime_0042cd4e:
    FADDP ST(1), ST(0)
physicalRuntime_0042cd50:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_0042cd54:
    FCHS
physicalRuntime_0042cd56:
    FMUL dword ptr [ESP + 0x6c]
physicalRuntime_0042cd5a:
    FADDP ST(1), ST(0)
physicalRuntime_0042cd5c:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_0042cd60:
    FXCH ST(3)
physicalRuntime_0042cd62:
    FMUL dword ptr [ESP + 0x74]
physicalRuntime_0042cd66:
    FXCH ST(1)
physicalRuntime_0042cd68:
    FMUL dword ptr [ESP + 0x70]
physicalRuntime_0042cd6c:
    FADDP ST(1), ST(0)
physicalRuntime_0042cd6e:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0042cd72:
    FCHS
physicalRuntime_0042cd74:
    FMUL dword ptr [ESP + 0x6c]
physicalRuntime_0042cd78:
    FADDP ST(1), ST(0)
physicalRuntime_0042cd7a:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_0042cd7e:
    FXCH ST(1)
physicalRuntime_0042cd80:
    FMUL dword ptr [ESP + 0x74]
physicalRuntime_0042cd84:
    FXCH ST(1)
physicalRuntime_0042cd86:
    FMUL dword ptr [ESP + 0x70]
physicalRuntime_0042cd8a:
    FADDP ST(1), ST(0)
physicalRuntime_0042cd8c:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_0042cd90:
    FCHS
physicalRuntime_0042cd92:
    FMUL dword ptr [ESP + 0x6c]
physicalRuntime_0042cd96:
    FADDP ST(1), ST(0)
physicalRuntime_0042cd98:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_0042cd9c:
    MOV dword ptr [ECX],EAX
physicalRuntime_0042cd9e:
    MOV EAX,dword ptr [ESP + 0x38]
physicalRuntime_0042cda2:
    MOV dword ptr [ECX + 0x4],EDI
physicalRuntime_0042cda5:
    MOV dword ptr [ECX + 0x8],EAX
physicalRuntime_0042cda8:
    MOV EAX,dword ptr [ESP + 0x3c]
physicalRuntime_0042cdac:
    MOV dword ptr [ECX + 0xc],EAX
physicalRuntime_0042cdaf:
    MOV EAX,dword ptr [ESP + 0x40]
physicalRuntime_0042cdb3:
    MOV dword ptr [ECX + 0x10],EAX
physicalRuntime_0042cdb6:
    MOV EAX,dword ptr [ESP + 0x44]
physicalRuntime_0042cdba:
    MOV dword ptr [ECX + 0x14],EAX
physicalRuntime_0042cdbd:
    MOV EAX,dword ptr [ESP + 0x48]
physicalRuntime_0042cdc1:
    MOV dword ptr [ECX + 0x18],EAX
physicalRuntime_0042cdc4:
    MOV EAX,dword ptr [ESP + 0x4c]
physicalRuntime_0042cdc8:
    MOV dword ptr [ECX + 0x1c],EAX
physicalRuntime_0042cdcb:
    MOV EAX,dword ptr [ESP + 0x50]
physicalRuntime_0042cdcf:
    MOV dword ptr [ECX + 0x20],EAX
physicalRuntime_0042cdd2:
    MOV EAX,dword ptr [ESP + 0x54]
physicalRuntime_0042cdd6:
    MOV dword ptr [ECX + 0x24],EAX
physicalRuntime_0042cdd9:
    MOV EAX,dword ptr [ESP + 0x58]
physicalRuntime_0042cddd:
    MOV dword ptr [ECX + 0x28],EAX
physicalRuntime_0042cde0:
    MOV EAX,dword ptr [ESP + 0x5c]
physicalRuntime_0042cde4:
    MOV dword ptr [ECX + 0x2c],EAX
physicalRuntime_0042cde7:
    MOV ECX,dword ptr [ESI]
physicalRuntime_0042cde9:
    MOV dword ptr [EDX],ECX
physicalRuntime_0042cdeb:
    MOV EAX,dword ptr [ESI + 0x4]
physicalRuntime_0042cdee:
    MOV dword ptr [EDX + 0x4],EAX
physicalRuntime_0042cdf1:
    MOV EAX,dword ptr [ESI + 0x8]
physicalRuntime_0042cdf4:
    MOV dword ptr [EDX + 0x8],EAX
physicalRuntime_0042cdf7:
    MOV EAX,dword ptr [ESI + 0xc]
physicalRuntime_0042cdfa:
    MOV dword ptr [EDX + 0xc],EAX
physicalRuntime_0042cdfd:
    MOV EAX,dword ptr [ESI + 0x10]
physicalRuntime_0042ce00:
    MOV dword ptr [EDX + 0x10],EAX
physicalRuntime_0042ce03:
    MOV EAX,dword ptr [ESI + 0x14]
physicalRuntime_0042ce06:
    MOV dword ptr [EDX + 0x14],EAX
physicalRuntime_0042ce09:
    MOV EAX,dword ptr [ESI + 0x18]
physicalRuntime_0042ce0c:
    MOV dword ptr [EDX + 0x18],EAX
physicalRuntime_0042ce0f:
    MOV EAX,dword ptr [ESI + 0x1c]
physicalRuntime_0042ce12:
    MOV dword ptr [EDX + 0x1c],EAX
physicalRuntime_0042ce15:
    MOV EAX,dword ptr [ESI + 0x20]
physicalRuntime_0042ce18:
    MOV dword ptr [EDX + 0x20],EAX
physicalRuntime_0042ce1b:
    MOV EAX,dword ptr [ESI + 0x24]
physicalRuntime_0042ce1e:
    MOV dword ptr [EDX + 0x24],EAX
physicalRuntime_0042ce21:
    MOV EAX,dword ptr [ESI + 0x28]
physicalRuntime_0042ce24:
    MOV dword ptr [EDX + 0x28],EAX
physicalRuntime_0042ce27:
    MOV ESI,dword ptr [ESI + 0x2c]
physicalRuntime_0042ce2a:
    MOV dword ptr [EDX + 0x2c],ESI
physicalRuntime_0042ce2d:
    ADD ESP,0x90
physicalRuntime_0042ce33:
    POP ESI
physicalRuntime_0042ce34:
    POP EDI
physicalRuntime_0042ce35:
    RET 0x8
physicalRuntime_0042ce38:
    FSTP ST(0)
physicalRuntime_0042ce3a:
    FLD dword ptr [physicalRuntimeConstant008f99dc]
physicalRuntime_0042ce40:
    FLD dword ptr [physicalRuntimeConstant008f99dc]
physicalRuntime_0042ce46:
    FLD dword ptr [physicalRuntimeConstant008f99dc]
physicalRuntime_0042ce4c:
    FXCH ST(2)
physicalRuntime_0042ce4e:
    FXCH ST(1)
physicalRuntime_0042ce50:
    FXCH ST(2)
physicalRuntime_0042ce52:
    JMP physicalRuntime_0042cb29
physicalRuntime_0042ce57:
    FSTP ST(0)
physicalRuntime_0042ce59:
    FLD dword ptr [physicalRuntimeConstant008f99dc]
physicalRuntime_0042ce5f:
    FLD dword ptr [physicalRuntimeConstant008f99dc]
physicalRuntime_0042ce65:
    FLD dword ptr [physicalRuntimeConstant008f99dc]
physicalRuntime_0042ce6b:
    FXCH ST(2)
physicalRuntime_0042ce6d:
    FXCH ST(1)
physicalRuntime_0042ce6f:
    FXCH ST(2)
physicalRuntime_0042ce71:
    JMP physicalRuntime_0042ca86
