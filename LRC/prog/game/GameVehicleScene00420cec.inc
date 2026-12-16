// Complete source00420cec from output/garage_vehicle_scene_and_fx_owners; garage_scene_source.py.
// Compiled calls/required mutable owners replace all absolute EXE dependencies.
    scene_00420cec:
        PUSH EDI
    scene_00420ced:
        PUSH EBP
    scene_00420cee:
        PUSH EBX
    scene_00420cef:
        SUB ESP,0x1b0
    scene_00420cf5:
        MOV EBX,ECX
    scene_00420cf7:
        MOV ECX,dword ptr [ESP + 0x1c0]
    scene_00420cfe:
        FLD dword ptr [ESP + 0x1c0]
    scene_00420d05:
        MOV EDX,dword ptr [ESP + 0x1c4]
    scene_00420d0c:
        MOV EAX,dword ptr [ESP + 0x1c8]
    scene_00420d13:
        FSTP dword ptr [ESP + 0x4]
    scene_00420d17:
        MOV EBP,dword ptr [ESP + 0x1d0]
    scene_00420d1e:
        FLD dword ptr [ESP + 0x1c4]
    scene_00420d25:
        FSTP dword ptr [ESP]
    scene_00420d28:
        FLD dword ptr [ESP + 0x1c8]
    scene_00420d2f:
        FSTP dword ptr [ESP + 0x10]
    scene_00420d33:
        FLD dword ptr [ESP + 0x1d0]
    scene_00420d3a:
        FSTP dword ptr [ESP + 0xc]
    scene_00420d3e:
        FLD dword ptr [sceneConstant008f97f4]
    scene_00420d44:
        FDIV dword ptr [ESP + 0x1cc]
    scene_00420d4b:
        FSTP dword ptr [ESP + 0x8]
    scene_00420d4f:
        FLD dword ptr [EBX + 0x10]
    scene_00420d52:
        FLD dword ptr [EBX]
    scene_00420d54:
        FMUL st(0), ST(1)
    scene_00420d56:
        FST dword ptr [ESP + 0x14]
    scene_00420d5a:
        FLD dword ptr [EBX + 0x4]
    scene_00420d5d:
        FLD ST(0)
    scene_00420d5f:
        FMUL dword ptr [EBX + 0x14]
    scene_00420d62:
        FST dword ptr [ESP + 0x18]
    scene_00420d66:
        FLD dword ptr [EBX + 0xc]
    scene_00420d69:
        FLD ST(0)
    scene_00420d6b:
        FMUL dword ptr [EBX + 0x1c]
    scene_00420d6e:
        FST dword ptr [ESP + 0x1c]
    scene_00420d72:
        FLD dword ptr [EBX + 0x20]
    scene_00420d75:
        FMULP ST(5), ST(0)
    scene_00420d77:
        FLD dword ptr [EBX + 0x18]
    scene_00420d7a:
        FLD ST(0)
    scene_00420d7c:
        FMULP ST(4), ST(0)
    scene_00420d7e:
        FXCH ST(3)
    scene_00420d80:
        FADDP ST(5), ST(0)
    scene_00420d82:
        FLD dword ptr [EBX + 0x8]
    scene_00420d85:
        FLD ST(0)
    scene_00420d87:
        FMULP ST(2), ST(0)
    scene_00420d89:
        FXCH ST(1)
    scene_00420d8b:
        FADDP ST(5), ST(0)
    scene_00420d8d:
        FMUL st(0), ST(5)
    scene_00420d8f:
        FMULP ST(2), ST(0)
    scene_00420d91:
        FXCH ST(1)
    scene_00420d93:
        FSUBP ST(3), ST(0)
    scene_00420d95:
        FLD ST(1)
    scene_00420d97:
        FMULP ST(1), ST(0)
    scene_00420d99:
        FLD ST(3)
    scene_00420d9b:
        FLD dword ptr [EBX + 0x20]
    scene_00420d9e:
        FMUL ST(2), ST(0)
    scene_00420da0:
        FXCH ST(2)
    scene_00420da2:
        FSUBP ST(4), ST(0)
    scene_00420da4:
        FLD dword ptr [EBX + 0x14]
    scene_00420da7:
        FLD ST(0)
    scene_00420da9:
        FXCH ST(2)
    scene_00420dab:
        FMUL st(0), ST(3)
    scene_00420dad:
        FLD dword ptr [EBX + 0x1c]
    scene_00420db0:
        FMUL ST(3), ST(0)
    scene_00420db2:
        FXCH ST(5)
    scene_00420db4:
        FCHS
    scene_00420db6:
        FXCH ST(3)
    scene_00420db8:
        FMUL dword ptr [EBX]
    scene_00420dba:
        FSUBP ST(6), ST(0)
    scene_00420dbc:
        FLD ST(4)
    scene_00420dbe:
        FMUL st(0), ST(2)
    scene_00420dc0:
        FSUBP ST(1), ST(0)
    scene_00420dc2:
        FDIV st(0), ST(5)
    scene_00420dc4:
        FST dword ptr [ESP + 0x20]
    scene_00420dc8:
        FXCH ST(2)
    scene_00420dca:
        FMUL st(0), ST(3)
    scene_00420dcc:
        FXCH ST(2)
    scene_00420dce:
        FSTP dword ptr [ESP + 0xf0]
    scene_00420dd5:
        FLD dword ptr [EBX + 0x8]
    scene_00420dd8:
        FMUL ST(4), ST(0)
    scene_00420dda:
        FXCH ST(4)
    scene_00420ddc:
        FADDP ST(2), ST(0)
    scene_00420dde:
        FXCH ST(1)
    scene_00420de0:
        FDIV st(0), ST(4)
    scene_00420de2:
        FXCH ST(3)
    scene_00420de4:
        FMUL ST(5), ST(0)
    scene_00420de6:
        FXCH ST(3)
    scene_00420de8:
        FST dword ptr [ESP + 0x24]
    scene_00420dec:
        FSTP dword ptr [ESP + 0xf4]
    scene_00420df3:
        FLD dword ptr [ESP + 0x18]
    scene_00420df7:
        FSUBRP ST(5), ST(0)
    scene_00420df9:
        FXCH ST(3)
    scene_00420dfb:
        FDIV ST(4), ST(0)
    scene_00420dfd:
        FXCH ST(4)
    scene_00420dff:
        FST dword ptr [ESP + 0x18]
    scene_00420e03:
        FSTP dword ptr [ESP + 0xf8]
    scene_00420e0a:
        FLD dword ptr [EBX + 0xc]
    scene_00420e0d:
        FLD ST(0)
    scene_00420e0f:
        FCHS
    scene_00420e11:
        FMUL st(0), ST(2)
    scene_00420e13:
        FLD dword ptr [EBX + 0x18]
    scene_00420e16:
        FLD ST(0)
    scene_00420e18:
        FMUL st(0), ST(6)
    scene_00420e1a:
        FADDP ST(2), ST(0)
    scene_00420e1c:
        FXCH ST(1)
    scene_00420e1e:
        FDIV st(0), ST(6)
    scene_00420e20:
        FLD ST(1)
    scene_00420e22:
        FMUL st(0), ST(5)
    scene_00420e24:
        FXCH ST(1)
    scene_00420e26:
        FST dword ptr [ESP + 0x28]
    scene_00420e2a:
        FXCH ST(3)
    scene_00420e2c:
        FMUL ST(5), ST(0)
    scene_00420e2e:
        FXCH ST(3)
    scene_00420e30:
        FSTP dword ptr [ESP + 0xfc]
    scene_00420e37:
        FLD dword ptr [EBX]
    scene_00420e39:
        FMUL ST(4), ST(0)
    scene_00420e3b:
        FXCH ST(1)
    scene_00420e3d:
        FSUBP ST(4), ST(0)
    scene_00420e3f:
        FXCH ST(3)
    scene_00420e41:
        FDIV st(0), ST(6)
    scene_00420e43:
        FST dword ptr [ESP + 0x100]
    scene_00420e4a:
        FXCH ST(3)
    scene_00420e4c:
        FCHS
    scene_00420e4e:
        FMUL ST(5), ST(0)
    scene_00420e50:
        FXCH ST(4)
    scene_00420e52:
        FADDP ST(5), ST(0)
    scene_00420e54:
        FXCH ST(4)
    scene_00420e56:
        FDIV st(0), ST(5)
    scene_00420e58:
        FXCH ST(2)
    scene_00420e5a:
        FCHS
    scene_00420e5c:
        FXCH ST(2)
    scene_00420e5e:
        FST dword ptr [ESP + 0x104]
    scene_00420e65:
        FCHS
    scene_00420e67:
        FLD dword ptr [EBX + 0x10]
    scene_00420e6a:
        FMUL st(0), ST(5)
    scene_00420e6c:
        FLD dword ptr [ESP + 0x1c]
    scene_00420e70:
        FSUBRP ST(1), ST(0)
    scene_00420e72:
        FDIV st(0), ST(6)
    scene_00420e74:
        FST dword ptr [ESP + 0x108]
    scene_00420e7b:
        FCHS
    scene_00420e7d:
        FXCH ST(4)
    scene_00420e7f:
        FMUL dword ptr [EBX + 0x1c]
    scene_00420e82:
        FLD dword ptr [EBX + 0x4]
    scene_00420e85:
        FMUL ST(6), ST(0)
    scene_00420e87:
        FXCH ST(6)
    scene_00420e89:
        FADDP ST(1), ST(0)
    scene_00420e8b:
        FDIV st(0), ST(6)
    scene_00420e8d:
        FST dword ptr [ESP + 0x10c]
    scene_00420e94:
        FXCH ST(5)
    scene_00420e96:
        FMULP ST(2), ST(0)
    scene_00420e98:
        FXCH ST(4)
    scene_00420e9a:
        FCHS
    scene_00420e9c:
        FLD dword ptr [ESP + 0x14]
    scene_00420ea0:
        FSUBRP ST(2), ST(0)
    scene_00420ea2:
        FXCH ST(5)
    scene_00420ea4:
        FDIVP ST(1), ST(0)
    scene_00420ea6:
        FST dword ptr [ESP + 0x110]
    scene_00420ead:
        FCHS
    scene_00420eaf:
        FLD dword ptr [ESP + 0x20]
    scene_00420eb3:
        FCHS
    scene_00420eb5:
        FMUL dword ptr [EBX + 0x24]
    scene_00420eb8:
        FLD dword ptr [ESP + 0x28]
    scene_00420ebc:
        FCHS
    scene_00420ebe:
        FMUL dword ptr [EBX + 0x28]
    scene_00420ec1:
        FADDP ST(1), ST(0)
    scene_00420ec3:
        FXCH ST(3)
    scene_00420ec5:
        FMUL dword ptr [EBX + 0x2c]
    scene_00420ec8:
        FADDP ST(3), ST(0)
    scene_00420eca:
        FXCH ST(2)
    scene_00420ecc:
        FSTP dword ptr [ESP + 0x114]
    scene_00420ed3:
        FLD dword ptr [ESP + 0x24]
    scene_00420ed7:
        FCHS
    scene_00420ed9:
        FMUL dword ptr [EBX + 0x24]
    scene_00420edc:
        FXCH ST(1)
    scene_00420ede:
        FMUL dword ptr [EBX + 0x28]
    scene_00420ee1:
        FADDP ST(1), ST(0)
    scene_00420ee3:
        FXCH ST(3)
    scene_00420ee5:
        FMUL dword ptr [EBX + 0x2c]
    scene_00420ee8:
        FADDP ST(3), ST(0)
    scene_00420eea:
        FXCH ST(2)
    scene_00420eec:
        FSTP dword ptr [ESP + 0x118]
    scene_00420ef3:
        FLD dword ptr [ESP + 0x18]
    scene_00420ef7:
        FCHS
    scene_00420ef9:
        FMUL dword ptr [EBX + 0x24]
    scene_00420efc:
        FXCH ST(1)
    scene_00420efe:
        FMUL dword ptr [EBX + 0x28]
    scene_00420f01:
        FADDP ST(1), ST(0)
    scene_00420f03:
        FXCH ST(1)
    scene_00420f05:
        FMUL dword ptr [EBX + 0x2c]
    scene_00420f08:
        FADDP ST(1), ST(0)
    scene_00420f0a:
        FSTP dword ptr [ESP + 0x11c]
    scene_00420f11:
        MOV EDI,dword ptr [ESP + 0xf0]
    scene_00420f18:
        MOV dword ptr [ESP + 0x50],EDI
    scene_00420f1c:
        MOV EDI,dword ptr [ESP + 0xf4]
    scene_00420f23:
        MOV dword ptr [ESP + 0x54],EDI
    scene_00420f27:
        MOV EDI,dword ptr [ESP + 0xf8]
    scene_00420f2e:
        MOV dword ptr [ESP + 0x58],EDI
    scene_00420f32:
        MOV dword ptr [ESP + 0x5c],0x0
    scene_00420f3a:
        MOV EDI,dword ptr [ESP + 0xfc]
    scene_00420f41:
        MOV dword ptr [ESP + 0x60],EDI
    scene_00420f45:
        MOV EDI,dword ptr [ESP + 0x100]
    scene_00420f4c:
        MOV dword ptr [ESP + 0x64],EDI
    scene_00420f50:
        MOV EDI,dword ptr [ESP + 0x104]
    scene_00420f57:
        MOV dword ptr [ESP + 0x68],EDI
    scene_00420f5b:
        MOV dword ptr [ESP + 0x6c],0x0
    scene_00420f63:
        MOV EDI,dword ptr [ESP + 0x108]
    scene_00420f6a:
        MOV dword ptr [ESP + 0x70],EDI
    scene_00420f6e:
        MOV EDI,dword ptr [ESP + 0x10c]
    scene_00420f75:
        MOV dword ptr [ESP + 0x74],EDI
    scene_00420f79:
        MOV EDI,dword ptr [ESP + 0x110]
    scene_00420f80:
        MOV dword ptr [ESP + 0x78],EDI
    scene_00420f84:
        MOV dword ptr [ESP + 0x7c],0x0
    scene_00420f8c:
        MOV EDI,dword ptr [ESP + 0x114]
    scene_00420f93:
        MOV dword ptr [ESP + 0x80],EDI
    scene_00420f9a:
        MOV EDI,dword ptr [ESP + 0x118]
    scene_00420fa1:
        MOV dword ptr [ESP + 0x84],EDI
    scene_00420fa8:
        MOV EDI,dword ptr [ESP + 0x11c]
    scene_00420faf:
        MOV dword ptr [ESP + 0x88],EDI
    scene_00420fb6:
        MOV dword ptr [ESP + 0x8c],0x3f800000
    scene_00420fc1:
        MOV EDI,dword ptr [ESP + 0x50]
    scene_00420fc5:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX],EDI
        POP EAX
    scene_00420fcb:
        MOV EDI,dword ptr [ESP + 0x54]
    scene_00420fcf:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0x4],EDI
        POP EAX
    scene_00420fd5:
        MOV EDI,dword ptr [ESP + 0x58]
    scene_00420fd9:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0x8],EDI
        POP EAX
    scene_00420fdf:
        MOV EDI,dword ptr [ESP + 0x5c]
    scene_00420fe3:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0xc],EDI
        POP EAX
    scene_00420fe9:
        MOV EDI,dword ptr [ESP + 0x60]
    scene_00420fed:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0x10],EDI
        POP EAX
    scene_00420ff3:
        MOV EDI,dword ptr [ESP + 0x64]
    scene_00420ff7:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0x14],EDI
        POP EAX
    scene_00420ffd:
        MOV EDI,dword ptr [ESP + 0x68]
    scene_00421001:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0x18],EDI
        POP EAX
    scene_00421007:
        MOV EDI,dword ptr [ESP + 0x6c]
    scene_0042100b:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0x1c],EDI
        POP EAX
    scene_00421011:
        MOV EDI,dword ptr [ESP + 0x70]
    scene_00421015:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0x20],EDI
        POP EAX
    scene_0042101b:
        MOV EDI,dword ptr [ESP + 0x74]
    scene_0042101f:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0x24],EDI
        POP EAX
    scene_00421025:
        MOV EDI,dword ptr [ESP + 0x78]
    scene_00421029:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0x28],EDI
        POP EAX
    scene_0042102f:
        MOV EDI,dword ptr [ESP + 0x7c]
    scene_00421033:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0x2c],EDI
        POP EAX
    scene_00421039:
        MOV EDI,dword ptr [ESP + 0x80]
    scene_00421040:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0x30],EDI
        POP EAX
    scene_00421046:
        MOV EDI,dword ptr [ESP + 0x84]
    scene_0042104d:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0x34],EDI
        POP EAX
    scene_00421053:
        MOV EDI,dword ptr [ESP + 0x88]
    scene_0042105a:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0x38],EDI
        POP EAX
    scene_00421060:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0x3c],0x3f800000
        POP EAX
    scene_0042106a:
        PUSH EBP
    scene_0042106b:
        PUSH EAX
    scene_0042106c:
        PUSH EDX
    scene_0042106d:
        PUSH ECX
    scene_0042106e:
        MOV ECX,sceneProjectorState
        ADD ECX,0x3c //original absolute 0x930600 = projector state + 0x3c
    scene_00421073:
        CALL sceneProjectorPerspective
    scene_00421078:
        PUSH EAX
        MOV EAX,sceneProjectorState
        FLD dword ptr [EAX]
        POP EAX
    scene_0042107e:
        FABS
    scene_00421080:
        PUSH EAX
        MOV EAX,sceneProjectorState
        FLD dword ptr [EAX + 0x10]
        POP EAX
    scene_00421086:
        FABS
    scene_00421088:
        FADDP ST(1), ST(0)
    scene_0042108a:
        PUSH EAX
        MOV EAX,sceneProjectorState
        FLD dword ptr [EAX + 0x20]
        POP EAX
    scene_00421090:
        FABS
    scene_00421092:
        FADDP ST(1), ST(0)
    scene_00421094:
        PUSH EAX
        MOV EAX,sceneProjectorState
        FSTP dword ptr [EAX + 0x54]
        POP EAX
    scene_0042109a:
        PUSH EAX
        MOV EAX,sceneProjectorState
        FLD dword ptr [EAX + 0x4]
        POP EAX
    scene_004210a0:
        FABS
    scene_004210a2:
        PUSH EAX
        MOV EAX,sceneProjectorState
        FLD dword ptr [EAX + 0x14]
        POP EAX
    scene_004210a8:
        FABS
    scene_004210aa:
        FADDP ST(1), ST(0)
    scene_004210ac:
        PUSH EAX
        MOV EAX,sceneProjectorState
        FLD dword ptr [EAX + 0x24]
        POP EAX
    scene_004210b2:
        FABS
    scene_004210b4:
        FADDP ST(1), ST(0)
    scene_004210b6:
        PUSH EAX
        MOV EAX,sceneProjectorState
        FSTP dword ptr [EAX + 0x58]
        POP EAX
    scene_004210bc:
        PUSH EAX
        MOV EAX,sceneProjectorState
        FLD dword ptr [EAX + 0x8]
        POP EAX
    scene_004210c2:
        FABS
    scene_004210c4:
        PUSH EAX
        MOV EAX,sceneProjectorState
        FLD dword ptr [EAX + 0x18]
        POP EAX
    scene_004210ca:
        FABS
    scene_004210cc:
        FADDP ST(1), ST(0)
    scene_004210ce:
        PUSH EAX
        MOV EAX,sceneProjectorState
        FLD dword ptr [EAX + 0x28]
        POP EAX
    scene_004210d4:
        FABS
    scene_004210d6:
        FADDP ST(1), ST(0)
    scene_004210d8:
        PUSH EAX
        MOV EAX,sceneProjectorState
        FSTP dword ptr [EAX + 0x5c]
        POP EAX
    scene_004210de:
        PUSH EAX
        MOV EAX,sceneProjectorState
        FLD dword ptr [EAX + 0xc]
        POP EAX
    scene_004210e4:
        FABS
    scene_004210e6:
        PUSH EAX
        MOV EAX,sceneProjectorState
        FLD dword ptr [EAX + 0x1c]
        POP EAX
    scene_004210ec:
        FABS
    scene_004210ee:
        FADDP ST(1), ST(0)
    scene_004210f0:
        PUSH EAX
        MOV EAX,sceneProjectorState
        FLD dword ptr [EAX + 0x2c]
        POP EAX
    scene_004210f6:
        FABS
    scene_004210f8:
        FADDP ST(1), ST(0)
    scene_004210fa:
        PUSH EAX
        MOV EAX,sceneProjectorState
        FSTP dword ptr [EAX + 0x60]
        POP EAX
    scene_00421100:
        MOV EAX,dword ptr [EBX + 0x24]
    scene_00421103:
        MOV EDX,dword ptr [EBX + 0x28]
    scene_00421106:
        MOV EDI,dword ptr [EBX + 0x2c]
    scene_00421109:
        PUSH EDX
        MOV EDX,sceneProjectorState
        MOV [EDX + 0x44],EAX
        POP EDX
    scene_0042110e:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0x48],EDX
        POP EAX
    scene_00421114:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0x4c],EDI
        POP EAX
    scene_0042111a:
        PUSH EAX
        MOV EAX,sceneProjectorState
        MOV dword ptr [EAX + 0x50],EBP
        POP EAX
    scene_00421120:
        XOR EBP,EBP
    scene_00421122:
        FLD dword ptr [sceneConstant008f97fc]
    scene_00421128:
        FLD dword ptr [ESP + 0x4]
    scene_0042112c:
        FMUL st(0), ST(1)
    scene_0042112e:
        FLD dword ptr [ESP + 0x8]
    scene_00421132:
        FMUL ST(1), ST(0)
    scene_00421134:
        FXCH ST(1)
    scene_00421136:
        FST dword ptr [ESP + 0x28]
    scene_0042113a:
        FSTP dword ptr [ESP + 0x180]
    scene_00421141:
        MOV dword ptr [ESP + 0x184],EBP
    scene_00421148:
        MOV dword ptr [ESP + 0x188],EBP
    scene_0042114f:
        FLD dword ptr [ESP]
    scene_00421152:
        FMUL st(0), ST(2)
    scene_00421154:
        FMUL st(0), ST(1)
    scene_00421156:
        FXCH ST(1)
    scene_00421158:
        FMUL ST(2), ST(0)
    scene_0042115a:
        FXCH ST(1)
    scene_0042115c:
        FST dword ptr [ESP + 0x24]
    scene_00421160:
        MOV dword ptr [ESP + 0x18c],EBP
    scene_00421167:
        FSTP dword ptr [ESP + 0x190]
    scene_0042116e:
        MOV dword ptr [ESP + 0x194],EBP
    scene_00421175:
        FXCH ST(1)
    scene_00421177:
        FST dword ptr [ESP + 0x20]
    scene_0042117b:
        FST dword ptr [ESP + 0x198]
    scene_00421182:
        FSTP dword ptr [ESP + 0x19c]
    scene_00421189:
        FSTP dword ptr [ESP + 0x1a0]
    scene_00421190:
        MOV dword ptr [ESP + 0x1a4],EBP
    scene_00421197:
        MOV dword ptr [ESP + 0x1a8],EBP
    scene_0042119e:
        MOV dword ptr [ESP + 0x1ac],EBP
    scene_004211a5:
        FLD dword ptr [EBX + 0x10]
    scene_004211a8:
        FLD dword ptr [EBX]
    scene_004211aa:
        FMUL st(0), ST(1)
    scene_004211ac:
        FST dword ptr [ESP + 0x1c]
    scene_004211b0:
        FLD dword ptr [EBX + 0x4]
    scene_004211b3:
        FLD ST(0)
    scene_004211b5:
        FMUL dword ptr [EBX + 0x14]
    scene_004211b8:
        FST dword ptr [ESP + 0x18]
    scene_004211bc:
        FLD dword ptr [EBX + 0xc]
    scene_004211bf:
        FLD ST(0)
    scene_004211c1:
        FMUL dword ptr [EBX + 0x1c]
    scene_004211c4:
        FST dword ptr [ESP + 0x14]
    scene_004211c8:
        FLD dword ptr [EBX + 0x20]
    scene_004211cb:
        FMULP ST(5), ST(0)
    scene_004211cd:
        FLD dword ptr [EBX + 0x18]
    scene_004211d0:
        FLD ST(0)
    scene_004211d2:
        FMULP ST(4), ST(0)
    scene_004211d4:
        FXCH ST(3)
    scene_004211d6:
        FADDP ST(5), ST(0)
    scene_004211d8:
        FLD dword ptr [EBX + 0x8]
    scene_004211db:
        FLD ST(0)
    scene_004211dd:
        FMULP ST(2), ST(0)
    scene_004211df:
        FXCH ST(1)
    scene_004211e1:
        FADDP ST(5), ST(0)
    scene_004211e3:
        FMUL st(0), ST(5)
    scene_004211e5:
        FMULP ST(2), ST(0)
    scene_004211e7:
        FXCH ST(1)
    scene_004211e9:
        FSUBP ST(3), ST(0)
    scene_004211eb:
        FLD ST(1)
    scene_004211ed:
        FMULP ST(1), ST(0)
    scene_004211ef:
        FLD ST(3)
    scene_004211f1:
        FLD dword ptr [EBX + 0x20]
    scene_004211f4:
        FMUL ST(2), ST(0)
    scene_004211f6:
        FXCH ST(2)
    scene_004211f8:
        FSUBP ST(4), ST(0)
    scene_004211fa:
        FLD dword ptr [EBX + 0x14]
    scene_004211fd:
        FLD ST(0)
    scene_004211ff:
        FXCH ST(2)
    scene_00421201:
        FMUL st(0), ST(3)
    scene_00421203:
        FLD dword ptr [EBX + 0x1c]
    scene_00421206:
        FMUL ST(3), ST(0)
    scene_00421208:
        FXCH ST(5)
    scene_0042120a:
        FCHS
    scene_0042120c:
        FXCH ST(3)
    scene_0042120e:
        FMUL dword ptr [EBX]
    scene_00421210:
        FSUBP ST(6), ST(0)
    scene_00421212:
        FLD ST(4)
    scene_00421214:
        FMUL st(0), ST(2)
    scene_00421216:
        FSUBP ST(1), ST(0)
    scene_00421218:
        FDIV st(0), ST(5)
    scene_0042121a:
        FSTP dword ptr [ESP + 0x2c]
    scene_0042121e:
        FXCH ST(1)
    scene_00421220:
        FMUL st(0), ST(2)
    scene_00421222:
        FLD dword ptr [EBX + 0x8]
    scene_00421225:
        FMUL ST(4), ST(0)
    scene_00421227:
        FXCH ST(4)
    scene_00421229:
        FADDP ST(1), ST(0)
    scene_0042122b:
        FDIV st(0), ST(4)
    scene_0042122d:
        FXCH ST(3)
    scene_0042122f:
        FMUL ST(5), ST(0)
    scene_00421231:
        FXCH ST(3)
    scene_00421233:
        FSTP dword ptr [ESP + 0x30]
    scene_00421237:
        FLD dword ptr [ESP + 0x18]
    scene_0042123b:
        FSUBRP ST(5), ST(0)
    scene_0042123d:
        FXCH ST(3)
    scene_0042123f:
        FDIV ST(4), ST(0)
    scene_00421241:
        FXCH ST(4)
    scene_00421243:
        FSTP dword ptr [ESP + 0x18]
    scene_00421247:
        FLD dword ptr [EBX + 0xc]
    scene_0042124a:
        FLD ST(0)
    scene_0042124c:
        FCHS
    scene_0042124e:
        FMUL st(0), ST(2)
    scene_00421250:
        FLD dword ptr [EBX + 0x18]
    scene_00421253:
        FLD ST(0)
    scene_00421255:
        FMUL st(0), ST(6)
    scene_00421257:
        FADDP ST(2), ST(0)
    scene_00421259:
        FXCH ST(1)
    scene_0042125b:
        FDIV st(0), ST(6)
    scene_0042125d:
        FSTP dword ptr [ESP + 0x34]
    scene_00421261:
        FLD ST(0)
    scene_00421263:
        FMUL st(0), ST(4)
    scene_00421265:
        FLD dword ptr [EBX]
    scene_00421267:
        FMUL ST(4), ST(0)
    scene_00421269:
        FXCH ST(1)
    scene_0042126b:
        FSUBP ST(4), ST(0)
    scene_0042126d:
        FXCH ST(3)
    scene_0042126f:
        FDIV st(0), ST(6)
    scene_00421271:
        FXCH ST(3)
    scene_00421273:
        FCHS
    scene_00421275:
        FMUL ST(5), ST(0)
    scene_00421277:
        FXCH ST(3)
    scene_00421279:
        FST dword ptr [ESP + 0x38]
    scene_0042127d:
        FXCH ST(2)
    scene_0042127f:
        FMUL ST(4), ST(0)
    scene_00421281:
        FXCH ST(4)
    scene_00421283:
        FADDP ST(5), ST(0)
    scene_00421285:
        FXCH ST(4)
    scene_00421287:
        FDIV st(0), ST(5)
    scene_00421289:
        FSTP dword ptr [ESP + 0x3c]
    scene_0042128d:
        FLD dword ptr [EBX + 0x10]
    scene_00421290:
        FMUL st(0), ST(4)
    scene_00421292:
        FLD dword ptr [ESP + 0x14]
    scene_00421296:
        FSUBRP ST(1), ST(0)
    scene_00421298:
        FDIV st(0), ST(5)
    scene_0042129a:
        FST dword ptr [ESP + 0x14]
    scene_0042129e:
        FXCH ST(2)
    scene_004212a0:
        FMUL dword ptr [EBX + 0x1c]
    scene_004212a3:
        FLD dword ptr [EBX + 0x4]
    scene_004212a6:
        FMUL ST(5), ST(0)
    scene_004212a8:
        FXCH ST(5)
    scene_004212aa:
        FADDP ST(1), ST(0)
    scene_004212ac:
        FDIV st(0), ST(5)
    scene_004212ae:
        FXCH ST(4)
    scene_004212b0:
        FMULP ST(3), ST(0)
    scene_004212b2:
        FXCH ST(3)
    scene_004212b4:
        FST dword ptr [ESP + 0x40]
    scene_004212b8:
        FLD dword ptr [ESP + 0x1c]
    scene_004212bc:
        FSUBRP ST(3), ST(0)
    scene_004212be:
        FXCH ST(4)
    scene_004212c0:
        FDIVP ST(2), ST(0)
    scene_004212c2:
        FXCH ST(1)
    scene_004212c4:
        FST dword ptr [ESP + 0x1c]
    scene_004212c8:
        FLD dword ptr [EBX + 0x28]
    scene_004212cb:
        FCHS
    scene_004212cd:
        FLD ST(0)
    scene_004212cf:
        FLD dword ptr [EBX + 0x2c]
    scene_004212d2:
        FCHS
    scene_004212d4:
        FLD ST(0)
    scene_004212d6:
        FMULP ST(5), ST(0)
    scene_004212d8:
        FXCH ST(1)
    scene_004212da:
        FMUL dword ptr [ESP + 0x34]
    scene_004212de:
        FADDP ST(4), ST(0)
    scene_004212e0:
        FLD dword ptr [ESP + 0x2c]
    scene_004212e4:
        FLD ST(0)
    scene_004212e6:
        FCHS
    scene_004212e8:
        FMUL dword ptr [EBX + 0x24]
    scene_004212eb:
        FADDP ST(5), ST(0)
    scene_004212ed:
        FLD ST(1)
    scene_004212ef:
        FXCH ST(5)
    scene_004212f1:
        FSTP dword ptr [ESP + 0x44]
    scene_004212f5:
        FXCH ST(6)
    scene_004212f7:
        FMULP ST(4), ST(0)
    scene_004212f9:
        FLD ST(1)
    scene_004212fb:
        FMUL st(0), ST(5)
    scene_004212fd:
        FADDP ST(4), ST(0)
    scene_004212ff:
        FMULP ST(2), ST(0)
    scene_00421301:
        FLD dword ptr [ESP + 0x30]
    scene_00421305:
        FLD ST(0)
    scene_00421307:
        FCHS
    scene_00421309:
        FMUL dword ptr [EBX + 0x24]
    scene_0042130c:
        FADDP ST(4), ST(0)
    scene_0042130e:
        FXCH ST(3)
    scene_00421310:
        FSTP dword ptr [ESP + 0x48]
    scene_00421314:
        FLD dword ptr [ESP + 0x3c]
    scene_00421318:
        FMUL ST(1), ST(0)
    scene_0042131a:
        FXCH ST(1)
    scene_0042131c:
        FADDP ST(2), ST(0)
    scene_0042131e:
        FLD dword ptr [ESP + 0x18]
    scene_00421322:
        FLD ST(0)
    scene_00421324:
        FCHS
    scene_00421326:
        FMUL dword ptr [EBX + 0x24]
    scene_00421329:
        FADDP ST(3), ST(0)
    scene_0042132b:
        FXCH ST(2)
    scene_0042132d:
        FSTP dword ptr [ESP + 0x4c]
    scene_00421331:
        FLD dword ptr [ESP + 0x20]
    scene_00421335:
        FLD ST(0)
    scene_00421337:
        FMULP ST(3), ST(0)
    scene_00421339:
        FLD dword ptr [sceneConstant008f97f8]
    scene_0042133f:
        FLD ST(0)
    scene_00421341:
        FMULP ST(5), ST(0)
    scene_00421343:
        FXCH ST(4)
    scene_00421345:
        FADDP ST(3), ST(0)
    scene_00421347:
        FLD dword ptr [ESP + 0x28]
    scene_0042134b:
        FLD ST(0)
    scene_0042134d:
        FMUL st(0), ST(7)
    scene_0042134f:
        FADDP ST(4), ST(0)
    scene_00421351:
        FXCH ST(3)
    scene_00421353:
        FSTP dword ptr [ESP + 0xc0]
    scene_0042135a:
        FLD ST(0)
    scene_0042135c:
        FMUL st(0), ST(2)
    scene_0042135e:
        FLD ST(4)
    scene_00421360:
        FMULP ST(6), ST(0)
    scene_00421362:
        FADDP ST(5), ST(0)
    scene_00421364:
        FLD ST(2)
    scene_00421366:
        FMUL dword ptr [ESP + 0x34]
    scene_0042136a:
        FADDP ST(5), ST(0)
    scene_0042136c:
        FLD ST(0)
    scene_0042136e:
        FXCH ST(5)
    scene_00421370:
        FSTP dword ptr [ESP + 0xcc]
    scene_00421377:
        FLD ST(3)
    scene_00421379:
        FXCH ST(5)
    scene_0042137b:
        FMUL dword ptr [ESP + 0x1c]
    scene_0042137f:
        FXCH ST(5)
    scene_00421381:
        FMUL dword ptr [ESP + 0x40]
    scene_00421385:
        FADDP ST(5), ST(0)
    scene_00421387:
        FLD ST(2)
    scene_00421389:
        FMUL dword ptr [ESP + 0x14]
    scene_0042138d:
        FADDP ST(5), ST(0)
    scene_0042138f:
        FLD ST(3)
    scene_00421391:
        FXCH ST(5)
    scene_00421393:
        FSTP dword ptr [ESP + 0xd8]
    scene_0042139a:
        FLD dword ptr [ESP + 0x4c]
    scene_0042139e:
        FMUL st(0), ST(1)
    scene_004213a0:
        FADD st(0), ST(4)
    scene_004213a2:
        FXCH ST(5)
    scene_004213a4:
        FMUL dword ptr [ESP + 0x48]
    scene_004213a8:
        FADDP ST(5), ST(0)
    scene_004213aa:
        FXCH ST(2)
    scene_004213ac:
        FMUL dword ptr [ESP + 0x44]
    scene_004213b0:
        FADDP ST(4), ST(0)
    scene_004213b2:
        FXCH ST(3)
    scene_004213b4:
        FSTP dword ptr [ESP + 0xe4]
    scene_004213bb:
        FLD ST(0)
    scene_004213bd:
        FMUL dword ptr [ESP + 0x18]
    scene_004213c1:
        FLD dword ptr [ESP + 0x24]
    scene_004213c5:
        FLD ST(0)
    scene_004213c7:
        FLD dword ptr [ESP + 0x30]
    scene_004213cb:
        FMUL ST(1), ST(0)
    scene_004213cd:
        FXCH ST(1)
    scene_004213cf:
        FADDP ST(3), ST(0)
    scene_004213d1:
        FLD ST(4)
    scene_004213d3:
        FMUL st(0), ST(7)
    scene_004213d5:
        FADDP ST(3), ST(0)
    scene_004213d7:
        FLD ST(4)
    scene_004213d9:
        FXCH ST(3)
    scene_004213db:
        FSTP dword ptr [ESP + 0xc4]
    scene_004213e2:
        FLD ST(3)
    scene_004213e4:
        FMULP ST(6), ST(0)
    scene_004213e6:
        FLD ST(1)
    scene_004213e8:
        FXCH ST(1)
    scene_004213ea:
        FMUL st(0), ST(5)
    scene_004213ec:
        FXCH ST(5)
    scene_004213ee:
        FMUL ST(7), ST(0)
    scene_004213f0:
        FXCH ST(1)
    scene_004213f2:
        FMUL dword ptr [ESP + 0x38]
    scene_004213f6:
        FADDP ST(6), ST(0)
    scene_004213f8:
        FLD ST(0)
    scene_004213fa:
        FMUL dword ptr [ESP + 0x34]
    scene_004213fe:
        FADDP ST(6), ST(0)
    scene_00421400:
        FLD ST(3)
    scene_00421402:
        FXCH ST(6)
    scene_00421404:
        FSTP dword ptr [ESP + 0xd0]
    scene_0042140b:
        FLD ST(1)
    scene_0042140d:
        FXCH ST(6)
    scene_0042140f:
        FMUL dword ptr [ESP + 0x1c]
    scene_00421413:
        FXCH ST(6)
    scene_00421415:
        FMUL dword ptr [ESP + 0x40]
    scene_00421419:
        FADDP ST(6), ST(0)
    scene_0042141b:
        FLD dword ptr [ESP + 0x14]
    scene_0042141f:
        FMUL ST(3), ST(0)
    scene_00421421:
        FXCH ST(3)
    scene_00421423:
        FADDP ST(6), ST(0)
    scene_00421425:
        FMUL ST(2), ST(0)
    scene_00421427:
        FXCH ST(5)
    scene_00421429:
        FSTP dword ptr [ESP + 0xdc]
    scene_00421430:
        FLD dword ptr [ESP + 0x4c]
    scene_00421434:
        FMUL ST(3), ST(0)
    scene_00421436:
        FXCH ST(3)
    scene_00421438:
        FADD st(0), ST(5)
    scene_0042143a:
        FXCH ST(1)
    scene_0042143c:
        FMUL dword ptr [ESP + 0x48]
    scene_00421440:
        FADDP ST(1), ST(0)
    scene_00421442:
        FLD ST(4)
    scene_00421444:
        FLD dword ptr [ESP + 0x44]
    scene_00421448:
        FMUL ST(1), ST(0)
    scene_0042144a:
        FXCH ST(1)
    scene_0042144c:
        FADDP ST(2), ST(0)
    scene_0042144e:
        FXCH ST(1)
    scene_00421450:
        FSTP dword ptr [ESP + 0xe8]
    scene_00421457:
        FLD dword ptr [ESP + 0x18]
    scene_0042145b:
        FLD dword ptr [ESP + 0x8]
    scene_0042145f:
        FMUL ST(1), ST(0)
    scene_00421461:
        FXCH ST(5)
    scene_00421463:
        FADDP ST(1), ST(0)
    scene_00421465:
        FADDP ST(6), ST(0)
    scene_00421467:
        FXCH ST(2)
    scene_00421469:
        FMUL st(0), ST(3)
    scene_0042146b:
        FADD st(0), ST(4)
    scene_0042146d:
        FXCH ST(5)
    scene_0042146f:
        FSTP dword ptr [ESP + 0xc8]
    scene_00421476:
        FLD dword ptr [ESP + 0x3c]
    scene_0042147a:
        FMUL st(0), ST(3)
    scene_0042147c:
        FLD dword ptr [ESP + 0x38]
    scene_00421480:
        FMUL st(0), ST(5)
    scene_00421482:
        FADDP ST(1), ST(0)
    scene_00421484:
        FLD dword ptr [ESP + 0x34]
    scene_00421488:
        FMUL st(0), ST(5)
    scene_0042148a:
        FADDP ST(1), ST(0)
    scene_0042148c:
        FSTP dword ptr [ESP + 0xd4]
    scene_00421493:
        FLD dword ptr [ESP + 0x1c]
    scene_00421497:
        FMULP ST(3), ST(0)
    scene_00421499:
        FLD dword ptr [ESP + 0x40]
    scene_0042149d:
        FMUL st(0), ST(4)
    scene_0042149f:
        FADDP ST(3), ST(0)
    scene_004214a1:
        FADDP ST(2), ST(0)
    scene_004214a3:
        FXCH ST(1)
    scene_004214a5:
        FSTP dword ptr [ESP + 0xe0]
    scene_004214ac:
        FLD dword ptr [ESP + 0x48]
    scene_004214b0:
        FMUL st(0), ST(2)
    scene_004214b2:
        FADDP ST(3), ST(0)
    scene_004214b4:
        FMULP ST(1), ST(0)
    scene_004214b6:
        FADDP ST(1), ST(0)
    scene_004214b8:
        FSTP dword ptr [ESP + 0xec]
    scene_004214bf:
        MOV EAX,dword ptr [ESP + 0xc0]
    scene_004214c6:
        MOV dword ptr [ESP + 0x180],EAX
    scene_004214cd:
        MOV EAX,dword ptr [ESP + 0xc4]
    scene_004214d4:
        MOV dword ptr [ESP + 0x184],EAX
    scene_004214db:
        MOV EAX,dword ptr [ESP + 0xc8]
    scene_004214e2:
        MOV dword ptr [ESP + 0x188],EAX
    scene_004214e9:
        MOV EAX,dword ptr [ESP + 0xcc]
    scene_004214f0:
        MOV dword ptr [ESP + 0x18c],EAX
    scene_004214f7:
        MOV EAX,dword ptr [ESP + 0xd0]
    scene_004214fe:
        MOV dword ptr [ESP + 0x190],EAX
    scene_00421505:
        MOV EAX,dword ptr [ESP + 0xd4]
    scene_0042150c:
        MOV dword ptr [ESP + 0x194],EAX
    scene_00421513:
        MOV EAX,dword ptr [ESP + 0xd8]
    scene_0042151a:
        MOV dword ptr [ESP + 0x198],EAX
    scene_00421521:
        MOV EAX,dword ptr [ESP + 0xdc]
    scene_00421528:
        MOV dword ptr [ESP + 0x19c],EAX
    scene_0042152f:
        MOV EAX,dword ptr [ESP + 0xe0]
    scene_00421536:
        MOV dword ptr [ESP + 0x1a0],EAX
    scene_0042153d:
        MOV EAX,dword ptr [ESP + 0xe4]
    scene_00421544:
        MOV dword ptr [ESP + 0x1a4],EAX
    scene_0042154b:
        MOV EAX,dword ptr [ESP + 0xe8]
    scene_00421552:
        MOV dword ptr [ESP + 0x1a8],EAX
    scene_00421559:
        MOV EAX,dword ptr [ESP + 0xec]
    scene_00421560:
        MOV dword ptr [ESP + 0x1ac],EAX
    scene_00421567:
        MOV EAX,dword ptr [ESP + 0x180]
    scene_0042156e:
        MOV EBP,dword ptr [ESP + 0x18c]
    scene_00421575:
        MOV EDI,dword ptr [ESP + 0x198]
    scene_0042157c:
        MOV EDX,dword ptr [ESP + 0x1a4]
    scene_00421583:
        MOV ECX,sceneProjectorShaderIds
        MOV ECX,dword ptr [ECX]
    scene_00421589:
        MOV dword ptr [ESP + 0x170],EAX
    scene_00421590:
        MOV dword ptr [ESP + 0x174],EBP
    scene_00421597:
        MOV dword ptr [ESP + 0x178],EDI
    scene_0042159e:
        MOV dword ptr [ESP + 0x17c],EDX
    scene_004215a5:
        LEA EDX,[ESP + 0x170]
    scene_004215ac:
        CALL sceneShaderVector
    scene_004215b1:
        MOV EAX,dword ptr [ESP + 0x184]
    scene_004215b8:
        MOV EBP,dword ptr [ESP + 0x190]
    scene_004215bf:
        MOV EDI,dword ptr [ESP + 0x19c]
    scene_004215c6:
        MOV EDX,dword ptr [ESP + 0x1a8]
    scene_004215cd:
        MOV ECX,sceneProjectorShaderIds
        MOV ECX,dword ptr [ECX + 0x4]
    scene_004215d3:
        MOV dword ptr [ESP + 0x160],EAX
    scene_004215da:
        MOV dword ptr [ESP + 0x164],EBP
    scene_004215e1:
        MOV dword ptr [ESP + 0x168],EDI
    scene_004215e8:
        MOV dword ptr [ESP + 0x16c],EDX
    scene_004215ef:
        LEA EDX,[ESP + 0x160]
    scene_004215f6:
        CALL sceneShaderVector
    scene_004215fb:
        MOV EAX,dword ptr [ESP + 0x188]
    scene_00421602:
        MOV EBP,dword ptr [ESP + 0x194]
    scene_00421609:
        MOV EDI,dword ptr [ESP + 0x1a0]
    scene_00421610:
        MOV EDX,dword ptr [ESP + 0x1ac]
    scene_00421617:
        MOV ECX,sceneProjectorShaderIds
        MOV ECX,dword ptr [ECX + 0x8]
    scene_0042161d:
        MOV dword ptr [ESP + 0x150],EAX
    scene_00421624:
        MOV dword ptr [ESP + 0x154],EBP
    scene_0042162b:
        MOV dword ptr [ESP + 0x158],EDI
    scene_00421632:
        MOV dword ptr [ESP + 0x15c],EDX
    scene_00421639:
        LEA EDX,[ESP + 0x150]
    scene_00421640:
        CALL sceneShaderVector
    scene_00421645:
        FLD dword ptr [sceneConstant008f97fc]
    scene_0042164b:
        XOR EAX,EAX
    scene_0042164d:
        FLD dword ptr [ESP + 0x4]
    scene_00421651:
        FMUL st(0), ST(1)
    scene_00421653:
        FSTP dword ptr [ESP + 0x180]
    scene_0042165a:
        FMUL dword ptr [ESP]
    scene_0042165d:
        FSTP dword ptr [ESP + 0x190]
    scene_00421664:
        MOV dword ptr [ESP + 0x180],EAX
    scene_0042166b:
        MOV dword ptr [ESP + 0x184],EAX
    scene_00421672:
        MOV dword ptr [ESP + 0x188],EAX
    scene_00421679:
        MOV dword ptr [ESP + 0x18c],EAX
    scene_00421680:
        MOV dword ptr [ESP + 0x190],EAX
    scene_00421687:
        MOV dword ptr [ESP + 0x194],EAX
    scene_0042168e:
        MOV dword ptr [ESP + 0x198],EAX
    scene_00421695:
        MOV dword ptr [ESP + 0x19c],EAX
    scene_0042169c:
        MOV dword ptr [ESP + 0x1a0],EAX
    scene_004216a3:
        MOV dword ptr [ESP + 0x1a4],EAX
    scene_004216aa:
        MOV dword ptr [ESP + 0x1a8],EAX
    scene_004216b1:
        MOV dword ptr [ESP + 0x1ac],EAX
    scene_004216b8:
        MOV EAX,0x3f800000
    scene_004216bd:
        MOV dword ptr [ESP + 0x1a0],EAX
    scene_004216c4:
        MOV dword ptr [ESP + 0x190],EAX
    scene_004216cb:
        MOV dword ptr [ESP + 0x180],EAX
    scene_004216d2:
        FLD dword ptr [EBX + 0x10]
    scene_004216d5:
        FLD dword ptr [EBX]
    scene_004216d7:
        FMUL st(0), ST(1)
    scene_004216d9:
        FST dword ptr [ESP + 0x4c]
    scene_004216dd:
        FLD dword ptr [EBX + 0x4]
    scene_004216e0:
        FLD ST(0)
    scene_004216e2:
        FMUL dword ptr [EBX + 0x14]
    scene_004216e5:
        FST dword ptr [ESP + 0x48]
    scene_004216e9:
        FLD dword ptr [EBX + 0xc]
    scene_004216ec:
        FLD ST(0)
    scene_004216ee:
        FMUL dword ptr [EBX + 0x1c]
    scene_004216f1:
        FST dword ptr [ESP + 0x44]
    scene_004216f5:
        FLD dword ptr [EBX + 0x20]
    scene_004216f8:
        FMULP ST(5), ST(0)
    scene_004216fa:
        FLD dword ptr [EBX + 0x18]
    scene_004216fd:
        FLD ST(0)
    scene_004216ff:
        FMULP ST(4), ST(0)
    scene_00421701:
        FXCH ST(3)
    scene_00421703:
        FADDP ST(5), ST(0)
    scene_00421705:
        FLD dword ptr [EBX + 0x8]
    scene_00421708:
        FLD ST(0)
    scene_0042170a:
        FMULP ST(2), ST(0)
    scene_0042170c:
        FXCH ST(1)
    scene_0042170e:
        FADDP ST(5), ST(0)
    scene_00421710:
        FMUL st(0), ST(5)
    scene_00421712:
        FMULP ST(2), ST(0)
    scene_00421714:
        FXCH ST(1)
    scene_00421716:
        FSUBP ST(3), ST(0)
    scene_00421718:
        FLD ST(1)
    scene_0042171a:
        FMULP ST(1), ST(0)
    scene_0042171c:
        FLD dword ptr [EBX + 0x20]
    scene_0042171f:
        FMUL ST(1), ST(0)
    scene_00421721:
        FXCH ST(1)
    scene_00421723:
        FSUBP ST(3), ST(0)
    scene_00421725:
        FLD dword ptr [EBX + 0x14]
    scene_00421728:
        FLD ST(0)
    scene_0042172a:
        FLD ST(5)
    scene_0042172c:
        FLD dword ptr [EBX + 0x1c]
    scene_0042172f:
        FMUL ST(2), ST(0)
    scene_00421731:
        FXCH ST(1)
    scene_00421733:
        FMUL st(0), ST(4)
    scene_00421735:
        FXCH ST(2)
    scene_00421737:
        FMUL dword ptr [EBX]
    scene_00421739:
        FSUBP ST(6), ST(0)
    scene_0042173b:
        FLD ST(0)
    scene_0042173d:
        FMUL st(0), ST(3)
    scene_0042173f:
        FSUBP ST(2), ST(0)
    scene_00421741:
        FXCH ST(1)
    scene_00421743:
        FDIV st(0), ST(5)
    scene_00421745:
        FSTP dword ptr [ESP + 0x40]
    scene_00421749:
        FXCH ST(3)
    scene_0042174b:
        FCHS
    scene_0042174d:
        FMUL st(0), ST(2)
    scene_0042174f:
        FLD dword ptr [EBX + 0x8]
    scene_00421752:
        FMUL ST(4), ST(0)
    scene_00421754:
        FXCH ST(4)
    scene_00421756:
        FADDP ST(1), ST(0)
    scene_00421758:
        FDIV st(0), ST(4)
    scene_0042175a:
        FXCH ST(3)
    scene_0042175c:
        FMUL ST(5), ST(0)
    scene_0042175e:
        FXCH ST(3)
    scene_00421760:
        FSTP dword ptr [ESP + 0x3c]
    scene_00421764:
        FLD dword ptr [ESP + 0x48]
    scene_00421768:
        FSUBRP ST(5), ST(0)
    scene_0042176a:
        FXCH ST(3)
    scene_0042176c:
        FDIV ST(4), ST(0)
    scene_0042176e:
        FXCH ST(4)
    scene_00421770:
        FSTP dword ptr [ESP + 0x48]
    scene_00421774:
        FLD dword ptr [EBX + 0xc]
    scene_00421777:
        FLD ST(0)
    scene_00421779:
        FCHS
    scene_0042177b:
        FMUL st(0), ST(2)
    scene_0042177d:
        FLD dword ptr [EBX + 0x18]
    scene_00421780:
        FLD ST(0)
    scene_00421782:
        FMUL st(0), ST(6)
    scene_00421784:
        FADDP ST(2), ST(0)
    scene_00421786:
        FXCH ST(1)
    scene_00421788:
        FDIV st(0), ST(6)
    scene_0042178a:
        FSTP dword ptr [ESP + 0x38]
    scene_0042178e:
        FLD ST(0)
    scene_00421790:
        FMUL st(0), ST(4)
    scene_00421792:
        FLD dword ptr [EBX]
    scene_00421794:
        FMUL ST(4), ST(0)
    scene_00421796:
        FXCH ST(1)
    scene_00421798:
        FSUBP ST(4), ST(0)
    scene_0042179a:
        FXCH ST(3)
    scene_0042179c:
        FDIV st(0), ST(6)
    scene_0042179e:
        FXCH ST(3)
    scene_004217a0:
        FCHS
    scene_004217a2:
        FMUL ST(5), ST(0)
    scene_004217a4:
        FXCH ST(3)
    scene_004217a6:
        FST dword ptr [ESP + 0x34]
    scene_004217aa:
        FXCH ST(2)
    scene_004217ac:
        FMUL ST(4), ST(0)
    scene_004217ae:
        FXCH ST(4)
    scene_004217b0:
        FADDP ST(5), ST(0)
    scene_004217b2:
        FXCH ST(4)
    scene_004217b4:
        FDIV st(0), ST(5)
    scene_004217b6:
        FSTP dword ptr [ESP + 0x30]
    scene_004217ba:
        FLD dword ptr [EBX + 0x10]
    scene_004217bd:
        FMUL st(0), ST(4)
    scene_004217bf:
        FLD dword ptr [ESP + 0x44]
    scene_004217c3:
        FSUBRP ST(1), ST(0)
    scene_004217c5:
        FDIV st(0), ST(5)
    scene_004217c7:
        FST dword ptr [ESP + 0x44]
    scene_004217cb:
        FXCH ST(2)
    scene_004217cd:
        FMUL dword ptr [EBX + 0x1c]
    scene_004217d0:
        FLD dword ptr [EBX + 0x4]
    scene_004217d3:
        FMUL ST(5), ST(0)
    scene_004217d5:
        FXCH ST(5)
    scene_004217d7:
        FADDP ST(1), ST(0)
    scene_004217d9:
        FDIV st(0), ST(5)
    scene_004217db:
        FXCH ST(4)
    scene_004217dd:
        FMULP ST(3), ST(0)
    scene_004217df:
        FXCH ST(3)
    scene_004217e1:
        FST dword ptr [ESP + 0x2c]
    scene_004217e5:
        FLD dword ptr [ESP + 0x4c]
    scene_004217e9:
        FSUBRP ST(3), ST(0)
    scene_004217eb:
        FXCH ST(4)
    scene_004217ed:
        FDIVP ST(2), ST(0)
    scene_004217ef:
        FXCH ST(1)
    scene_004217f1:
        FST dword ptr [ESP + 0x4c]
    scene_004217f5:
        FLD dword ptr [EBX + 0x28]
    scene_004217f8:
        FCHS
    scene_004217fa:
        FLD dword ptr [EBX + 0x2c]
    scene_004217fd:
        FCHS
    scene_004217ff:
        FLD ST(0)
    scene_00421801:
        FMULP ST(4), ST(0)
    scene_00421803:
        FLD ST(1)
    scene_00421805:
        FMUL dword ptr [ESP + 0x38]
    scene_00421809:
        FADDP ST(4), ST(0)
    scene_0042180b:
        FLD dword ptr [ESP + 0x40]
    scene_0042180f:
        FLD ST(0)
    scene_00421811:
        FCHS
    scene_00421813:
        FMUL dword ptr [EBX + 0x24]
    scene_00421816:
        FADDP ST(5), ST(0)
    scene_00421818:
        FLD ST(1)
    scene_0042181a:
        FXCH ST(5)
    scene_0042181c:
        FSTP dword ptr [ESP + 0x28]
    scene_00421820:
        FXCH ST(6)
    scene_00421822:
        FMULP ST(4), ST(0)
    scene_00421824:
        FLD ST(1)
    scene_00421826:
        FMUL st(0), ST(5)
    scene_00421828:
        FADDP ST(4), ST(0)
    scene_0042182a:
        FMULP ST(2), ST(0)
    scene_0042182c:
        FLD dword ptr [ESP + 0x3c]
    scene_00421830:
        FLD ST(0)
    scene_00421832:
        FCHS
    scene_00421834:
        FMUL dword ptr [EBX + 0x24]
    scene_00421837:
        FADDP ST(4), ST(0)
    scene_00421839:
        FXCH ST(3)
    scene_0042183b:
        FSTP dword ptr [ESP + 0x24]
    scene_0042183f:
        FLD dword ptr [ESP + 0x30]
    scene_00421843:
        FMUL ST(1), ST(0)
    scene_00421845:
        FXCH ST(1)
    scene_00421847:
        FADDP ST(2), ST(0)
    scene_00421849:
        FLD dword ptr [ESP + 0x48]
    scene_0042184d:
        FLD ST(0)
    scene_0042184f:
        FCHS
    scene_00421851:
        FMUL dword ptr [EBX + 0x24]
    scene_00421854:
        FADDP ST(3), ST(0)
    scene_00421856:
        FXCH ST(2)
    scene_00421858:
        FSTP dword ptr [ESP + 0x20]
    scene_0042185c:
        FLD dword ptr [ESP + 0x198]
    scene_00421863:
        FLD ST(0)
    scene_00421865:
        FMULP ST(3), ST(0)
    scene_00421867:
        FLD dword ptr [ESP + 0x18c]
    scene_0042186e:
        FLD ST(0)
    scene_00421870:
        FMULP ST(5), ST(0)
    scene_00421872:
        FXCH ST(4)
    scene_00421874:
        FADDP ST(3), ST(0)
    scene_00421876:
        FLD dword ptr [sceneConstant008f97f4]
    scene_0042187c:
        FLD ST(0)
    scene_0042187e:
        FMUL st(0), ST(7)
    scene_00421880:
        FADDP ST(4), ST(0)
    scene_00421882:
        FXCH ST(3)
    scene_00421884:
        FSTP dword ptr [ESP + 0x90]
    scene_0042188b:
        FLD ST(0)
    scene_0042188d:
        FMUL st(0), ST(2)
    scene_0042188f:
        FLD ST(4)
    scene_00421891:
        FMULP ST(6), ST(0)
    scene_00421893:
        FADDP ST(5), ST(0)
    scene_00421895:
        FLD ST(2)
    scene_00421897:
        FMUL dword ptr [ESP + 0x38]
    scene_0042189b:
        FADDP ST(5), ST(0)
    scene_0042189d:
        FLD ST(3)
    scene_0042189f:
        FXCH ST(5)
    scene_004218a1:
        FSTP dword ptr [ESP + 0x9c]
    scene_004218a8:
        FLD ST(0)
    scene_004218aa:
        FMUL dword ptr [ESP + 0x4c]
    scene_004218ae:
        FXCH ST(5)
    scene_004218b0:
        FMUL dword ptr [ESP + 0x2c]
    scene_004218b4:
        FADDP ST(5), ST(0)
    scene_004218b6:
        FLD ST(2)
    scene_004218b8:
        FLD dword ptr [ESP + 0x44]
    scene_004218bc:
        FMUL ST(1), ST(0)
    scene_004218be:
        FXCH ST(1)
    scene_004218c0:
        FADDP ST(6), ST(0)
    scene_004218c2:
        FXCH ST(5)
    scene_004218c4:
        FSTP dword ptr [ESP + 0xa8]
    scene_004218cb:
        FLD ST(2)
    scene_004218cd:
        FLD ST(3)
    scene_004218cf:
        FXCH ST(2)
    scene_004218d1:
        FMUL dword ptr [ESP + 0x20]
    scene_004218d5:
        FADD dword ptr [ESP + 0x1a4]
    scene_004218dc:
        FXCH ST(5)
    scene_004218de:
        FMUL dword ptr [ESP + 0x24]
    scene_004218e2:
        FADDP ST(5), ST(0)
    scene_004218e4:
        FMUL dword ptr [ESP + 0x28]
    scene_004218e8:
        FADDP ST(4), ST(0)
    scene_004218ea:
        FXCH ST(3)
    scene_004218ec:
        FSTP dword ptr [ESP + 0xb4]
    scene_004218f3:
        FLD dword ptr [ESP + 0x19c]
    scene_004218fa:
        FLD ST(0)
    scene_004218fc:
        FMUL dword ptr [ESP + 0x48]
    scene_00421900:
        FXCH ST(4)
    scene_00421902:
        FMUL dword ptr [ESP + 0x3c]
    scene_00421906:
        FADDP ST(4), ST(0)
    scene_00421908:
        FLD dword ptr [ESP + 0x184]
    scene_0042190f:
        FLD ST(0)
    scene_00421911:
        FMUL st(0), ST(7)
    scene_00421913:
        FADDP ST(5), ST(0)
    scene_00421915:
        FXCH ST(4)
    scene_00421917:
        FSTP dword ptr [ESP + 0x94]
    scene_0042191e:
        FLD ST(0)
    scene_00421920:
        FMULP ST(2), ST(0)
    scene_00421922:
        FLD ST(2)
    scene_00421924:
        FMUL dword ptr [ESP + 0x34]
    scene_00421928:
        FADDP ST(2), ST(0)
    scene_0042192a:
        FLD ST(3)
    scene_0042192c:
        FMUL dword ptr [ESP + 0x38]
    scene_00421930:
        FADDP ST(2), ST(0)
    scene_00421932:
        FLD ST(0)
    scene_00421934:
        FXCH ST(2)
    scene_00421936:
        FSTP dword ptr [ESP + 0xa0]
    scene_0042193d:
        FLD ST(2)
    scene_0042193f:
        FXCH ST(2)
    scene_00421941:
        FMUL dword ptr [ESP + 0x4c]
    scene_00421945:
        FLD dword ptr [ESP + 0x2c]
    scene_00421949:
        FMUL ST(3), ST(0)
    scene_0042194b:
        FXCH ST(3)
    scene_0042194d:
        FADDP ST(1), ST(0)
    scene_0042194f:
        FLD ST(4)
    scene_00421951:
        FMUL st(0), ST(6)
    scene_00421953:
        FADDP ST(1), ST(0)
    scene_00421955:
        FSTP dword ptr [ESP + 0xac]
    scene_0042195c:
        FLD ST(2)
    scene_0042195e:
        FXCH ST(1)
    scene_00421960:
        FMUL dword ptr [ESP + 0x20]
    scene_00421964:
        FADD dword ptr [ESP + 0x1a8]
    scene_0042196b:
        FLD dword ptr [ESP + 0x24]
    scene_0042196f:
        FMUL ST(2), ST(0)
    scene_00421971:
        FXCH ST(2)
    scene_00421973:
        FADDP ST(1), ST(0)
    scene_00421975:
        FXCH ST(4)
    scene_00421977:
        FMUL dword ptr [ESP + 0x28]
    scene_0042197b:
        FADDP ST(4), ST(0)
    scene_0042197d:
        FXCH ST(3)
    scene_0042197f:
        FSTP dword ptr [ESP + 0xb8]
    scene_00421986:
        FLD dword ptr [ESP + 0x194]
    scene_0042198d:
        FLD dword ptr [ESP + 0x48]
    scene_00421991:
        FMUL st(0), ST(3)
    scene_00421993:
        FXCH ST(1)
    scene_00421995:
        FMUL ST(2), ST(0)
    scene_00421997:
        FLD dword ptr [ESP + 0x3c]
    scene_0042199b:
        FMUL st(0), ST(1)
    scene_0042199d:
        FADDP ST(2), ST(0)
    scene_0042199f:
        FLD dword ptr [ESP + 0x188]
    scene_004219a6:
        FMUL ST(7), ST(0)
    scene_004219a8:
        FXCH ST(7)
    scene_004219aa:
        FADDP ST(2), ST(0)
    scene_004219ac:
        FXCH ST(1)
    scene_004219ae:
        FSTP dword ptr [ESP + 0x98]
    scene_004219b5:
        FXCH ST(4)
    scene_004219b7:
        FMUL st(0), ST(5)
    scene_004219b9:
        FLD dword ptr [ESP + 0x30]
    scene_004219bd:
        FMUL st(0), ST(3)
    scene_004219bf:
        FLD dword ptr [ESP + 0x34]
    scene_004219c3:
        FMUL st(0), ST(6)
    scene_004219c5:
        FADDP ST(1), ST(0)
    scene_004219c7:
        FLD dword ptr [ESP + 0x38]
    scene_004219cb:
        FMUL st(0), ST(7)
    scene_004219cd:
        FADDP ST(1), ST(0)
    scene_004219cf:
        FSTP dword ptr [ESP + 0xa4]
    scene_004219d6:
        FXCH ST(3)
    scene_004219d8:
        FMULP ST(4), ST(0)
    scene_004219da:
        FLD dword ptr [ESP + 0x4c]
    scene_004219de:
        FMUL st(0), ST(2)
    scene_004219e0:
        FADDP ST(1), ST(0)
    scene_004219e2:
        FADDP ST(2), ST(0)
    scene_004219e4:
        FXCH ST(1)
    scene_004219e6:
        FSTP dword ptr [ESP + 0xb0]
    scene_004219ed:
        FMUL dword ptr [ESP + 0x20]
    scene_004219f1:
        FADD dword ptr [ESP + 0x1ac]
    scene_004219f8:
        FADDP ST(1), ST(0)
    scene_004219fa:
        FXCH ST(1)
    scene_004219fc:
        FMUL dword ptr [ESP + 0x28]
    scene_00421a00:
        FADDP ST(1), ST(0)
    scene_00421a02:
        FSTP dword ptr [ESP + 0xbc]
    scene_00421a09:
        MOV EDX,dword ptr [ESP + 0x90]
    scene_00421a10:
        MOV EBP,dword ptr [ESP + 0x94]
    scene_00421a17:
        MOV EDI,dword ptr [ESP + 0x98]
    scene_00421a1e:
        MOV dword ptr [ESP + 0x180],EDX
    scene_00421a25:
        MOV EAX,dword ptr [ESP + 0x9c]
    scene_00421a2c:
        MOV dword ptr [ESP + 0x184],EBP
    scene_00421a33:
        MOV dword ptr [ESP + 0x188],EDI
    scene_00421a3a:
        MOV dword ptr [ESP + 0x18c],EAX
    scene_00421a41:
        MOV EAX,dword ptr [ESP + 0xa0]
    scene_00421a48:
        MOV dword ptr [ESP + 0x190],EAX
    scene_00421a4f:
        MOV EAX,dword ptr [ESP + 0xa4]
    scene_00421a56:
        MOV dword ptr [ESP + 0x194],EAX
    scene_00421a5d:
        MOV EAX,dword ptr [ESP + 0xa8]
    scene_00421a64:
        MOV dword ptr [ESP + 0x198],EAX
    scene_00421a6b:
        MOV EAX,dword ptr [ESP + 0xac]
    scene_00421a72:
        MOV dword ptr [ESP + 0x19c],EAX
    scene_00421a79:
        MOV EAX,dword ptr [ESP + 0xb0]
    scene_00421a80:
        MOV dword ptr [ESP + 0x1a0],EAX
    scene_00421a87:
        MOV EAX,dword ptr [ESP + 0xb4]
    scene_00421a8e:
        MOV dword ptr [ESP + 0x1a4],EAX
    scene_00421a95:
        MOV EAX,dword ptr [ESP + 0xb8]
    scene_00421a9c:
        MOV dword ptr [ESP + 0x1a8],EAX
    scene_00421aa3:
        MOV EAX,dword ptr [ESP + 0xbc]
    scene_00421aaa:
        MOV dword ptr [ESP + 0x1ac],EAX
    scene_00421ab1:
        FLD dword ptr [ESP + 0x188]
    scene_00421ab8:
        MOV ECX,sceneProjectorShaderIds
        MOV ECX,dword ptr [ECX + 0xc]
    scene_00421abe:
        LEA EDX,[ESP + 0x140]
    scene_00421ac5:
        FLD dword ptr [ESP + 0x194]
    scene_00421acc:
        FLD dword ptr [ESP + 0x1a0]
    scene_00421ad3:
        FLD dword ptr [ESP + 0x1ac]
    scene_00421ada:
        FLD dword ptr [ESP + 0xc]
    scene_00421ade:
        FSUB dword ptr [ESP + 0x10]
    scene_00421ae2:
        FDIV ST(4), ST(0)
    scene_00421ae4:
        FDIV ST(3), ST(0)
    scene_00421ae6:
        FDIV ST(2), ST(0)
    scene_00421ae8:
        FDIVP ST(1), ST(0)
    scene_00421aea:
        FXCH ST(3)
    scene_00421aec:
        FSTP dword ptr [ESP + 0x140]
    scene_00421af3:
        FXCH ST(1)
    scene_00421af5:
        FSTP dword ptr [ESP + 0x144]
    scene_00421afc:
        FSTP dword ptr [ESP + 0x148]
    scene_00421b03:
        FSTP dword ptr [ESP + 0x14c]
    scene_00421b0a:
        CALL sceneShaderVector
    scene_00421b0f:
        MOV EAX,dword ptr [EBX + 0x24]
    scene_00421b12:
        MOV EBP,dword ptr [EBX + 0x28]
    scene_00421b15:
        MOV EBX,dword ptr [EBX + 0x2c]
    scene_00421b18:
        MOV dword ptr [ESP + 0x130],EAX
    scene_00421b1f:
        MOV ECX,sceneProjectorShaderIds
        MOV ECX,dword ptr [ECX + 0x10]
    scene_00421b25:
        LEA EDX,[ESP + 0x130]
    scene_00421b2c:
        MOV dword ptr [ESP + 0x134],EBP
    scene_00421b33:
        MOV dword ptr [ESP + 0x138],EBX
    scene_00421b3a:
        MOV dword ptr [ESP + 0x13c],0x3f800000
    scene_00421b45:
        CALL sceneShaderVector
    scene_00421b4a:
        FLD dword ptr [ESP + 0x8]
    scene_00421b4e:
        MOV ECX,sceneProjectorShaderIds
        MOV ECX,dword ptr [ECX + 0x14]
    scene_00421b54:
        LEA EDX,[ESP + 0x120]
    scene_00421b5b:
        FLD dword ptr [ESP + 0x10]
    scene_00421b5f:
        FMUL st(0), ST(1)
    scene_00421b61:
        FLD dword ptr [ESP + 0xc]
    scene_00421b65:
        FMULP ST(2), ST(0)
    scene_00421b67:
        FLD dword ptr [sceneConstant008f97f4]
    scene_00421b6d:
        FLD ST(0)
    scene_00421b6f:
        FSUB st(0), ST(3)
    scene_00421b71:
        FDIVR st(0), ST(1)
    scene_00421b73:
        FXCH ST(3)
    scene_00421b75:
        FCHS
    scene_00421b77:
        FMUL st(0), ST(3)
    scene_00421b79:
        FLD ST(1)
    scene_00421b7b:
        FSUB st(0), ST(3)
    scene_00421b7d:
        FDIVP ST(2), ST(0)
    scene_00421b7f:
        FXCH ST(2)
    scene_00421b81:
        FCHS
    scene_00421b83:
        FMUL st(0), ST(1)
    scene_00421b85:
        FXCH ST(2)
    scene_00421b87:
        FSTP dword ptr [ESP + 0x120]
    scene_00421b8e:
        FXCH ST(2)
    scene_00421b90:
        FSTP dword ptr [ESP + 0x124]
    scene_00421b97:
        FXCH ST(1)
    scene_00421b99:
        FSTP dword ptr [ESP + 0x128]
    scene_00421ba0:
        FSTP dword ptr [ESP + 0x12c]
    scene_00421ba7:
        CALL sceneShaderVector
    scene_00421bac:
        ADD ESP,0x1b0
    scene_00421bb2:
        POP EBX
    scene_00421bb3:
        POP EBP
    scene_00421bb4:
        POP EDI
    scene_00421bb5:
        RET 0x14
