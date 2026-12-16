#include "GameVehiclePhysicalMethods.h"
#include "GameVehiclePhysicalNativeEntries.h"
#include "GameVehiclePhysicsControls.h"
#include "GameVehicleFactoryGeometry.h"
#include "GameVehicleSceneServices.h"

namespace lrc::game::physical_native {
//Native004010c0; recovery/native/output/actor_ai_player_core/function_004010c0.asm.txt
__declspec(naked) void __cdecl Native004010c0() {
    __asm {
    physicalTiny_004010c0:
        RET 0xc
    }
}
//Native004010c4; recovery/native/output/actor_ai_player_core/function_004010c4.asm.txt
__declspec(naked) void __cdecl Native004010c4() {
    __asm {
    physicalTiny_004010c4:
        RET 0x4
    }
}
//Native00453994; recovery/native/output/actor_ai_strategy_and_base_lifecycle/function_00453994.asm.txt
__declspec(naked) void __cdecl Native00453994() {
    __asm {
    physicalTiny_00453994:
        RET
    }
}
//Native00472060; recovery/native/output/garage_physical_lifecycle_tables/function_00472060.asm.txt
__declspec(naked) void __cdecl Native00472060() {
    __asm {
    physicalTiny_00472060:
        MOV EAX,dword ptr [ESP + 0x4]
    physicalTiny_00472064:
        MOV EDX,dword ptr [ECX + 0x168]
    physicalTiny_0047206a:
        MOV dword ptr [EAX],EDX
    physicalTiny_0047206c:
        MOV EDX,dword ptr [ECX + 0x16c]
    physicalTiny_00472072:
        MOV dword ptr [EAX + 0x4],EDX
    physicalTiny_00472075:
        MOV EDX,dword ptr [ECX + 0x170]
    physicalTiny_0047207b:
        MOV dword ptr [EAX + 0x8],EDX
    physicalTiny_0047207e:
        RET 0x4
    }
}
//Native00472084; recovery/native/output/garage_physical_lifecycle_tables/function_00472084.asm.txt
__declspec(naked) void __cdecl Native00472084() {
    __asm {
    physicalTiny_00472084:
        MOV EAX,dword ptr [ESP + 0x4]
    physicalTiny_00472088:
        MOV EDX,dword ptr [ECX + 0x174]
    physicalTiny_0047208e:
        MOV dword ptr [EAX],EDX
    physicalTiny_00472090:
        MOV EDX,dword ptr [ECX + 0x178]
    physicalTiny_00472096:
        MOV dword ptr [EAX + 0x4],EDX
    physicalTiny_00472099:
        MOV EDX,dword ptr [ECX + 0x17c]
    physicalTiny_0047209f:
        MOV dword ptr [EAX + 0x8],EDX
    physicalTiny_004720a2:
        RET 0x4
    }
}
//Native004720a8; recovery/native/output/garage_physical_lifecycle_tables/function_004720a8.asm.txt
__declspec(naked) void __cdecl Native004720a8() {
    __asm {
    physicalTiny_004720a8:
        MOV EAX,dword ptr [ESP + 0x4]
    physicalTiny_004720ac:
        MOV dword ptr [ECX + 0x11c],EAX
    physicalTiny_004720b2:
        RET 0x4
    }
}
//Native00483e0c; recovery/native/output/garage_physical_lifecycle_tables/function_00483e0c.asm.txt
__declspec(naked) void __cdecl Native00483e0c() {
    __asm {
    physicalTiny_00483e0c:
        MOV EAX,dword ptr [ESP + 0xc]
    physicalTiny_00483e10:
        MOV dword ptr [EAX],0xffffffff
    physicalTiny_00483e16:
        RET 0xc
    }
}
//Native00487bc4; recovery/native/output/garage_physical_lifecycle_tables/function_00487bc4.asm.txt
__declspec(naked) void __cdecl Native00487bc4() {
    __asm {
    physicalTiny_00487bc4:
        MOVZX EAX,byte ptr [ECX + 0x4]
    physicalTiny_00487bc8:
        TEST EAX,EAX
    physicalTiny_00487bca:
        JZ physicalTiny_00487bdb
    physicalTiny_00487bcc:
        CMP dword ptr [ECX + 0x230],0x0
    physicalTiny_00487bd3:
        JZ physicalTiny_00487bdb
    physicalTiny_00487bd5:
        MOV EAX,0x1
    physicalTiny_00487bda:
        RET
    physicalTiny_00487bdb:
        XOR EAX,EAX
    physicalTiny_00487bdd:
        RET
    }
}
//Native0048f1f8; recovery/native/output/garage_physical_lifecycle_tables/function_0048f1f8.asm.txt
__declspec(naked) void __cdecl Native0048f1f8() {
    __asm {
    physicalTiny_0048f1f8:
        MOV EDX,dword ptr [ESP + 0x4]
    physicalTiny_0048f1fc:
        CMP EDX,0x10000000
    physicalTiny_0048f202:
        MOV EAX,0x0
    physicalTiny_0048f207:
        SETZ AL
    physicalTiny_0048f20a:
        RET 0x4
    }
}
//Native0048fd6c; recovery/native/output/garage_physical_lifecycle_tables/function_0048fd6c.asm.txt
__declspec(naked) void __cdecl Native0048fd6c() {
    __asm {
    physicalTiny_0048fd6c:
        MOV EAX,dword ptr [ECX + 0x790]
    physicalTiny_0048fd72:
        RET
    }
}
//Native0048fd74; recovery/native/output/garage_physical_lifecycle_tables/function_0048fd74.asm.txt
__declspec(naked) void __cdecl Native0048fd74() {
    __asm {
    physicalTiny_0048fd74:
        MOV EAX,dword ptr [ESP + 0x4]
    physicalTiny_0048fd78:
        CMP EAX,0x10000001
    physicalTiny_0048fd7d:
        JZ physicalTiny_0048fd8b
    physicalTiny_0048fd7f:
        CMP EAX,0x10000000
    physicalTiny_0048fd84:
        JZ physicalTiny_0048fd8b
    physicalTiny_0048fd86:
        XOR EAX,EAX
    physicalTiny_0048fd88:
        RET 0x4
    physicalTiny_0048fd8b:
        MOV EAX,0x1
    physicalTiny_0048fd90:
        RET 0x4
    }
}
//Native0048fda8; recovery/native/output/actor_engine_character_tail/function_0048fda8.asm.txt
__declspec(naked) void __cdecl Native0048fda8() {
    __asm {
    physicalTiny_0048fda8:
        XOR EAX,EAX
    physicalTiny_0048fdaa:
        RET 0x4
    }
}
//Native00492ed0; recovery/native/output/garage_physical_lifecycle_tables/function_00492ed0.asm.txt
__declspec(naked) void __cdecl Native00492ed0() {
    __asm {
    physicalTiny_00492ed0:
        XOR EAX,EAX
    physicalTiny_00492ed2:
        RET 0xc
    }
}
//Native0049627c; recovery/native/output/game_shop_native_dynamics_owners/function_0049627c.asm.txt
__declspec(naked) void __cdecl Native0049627c() {
    __asm {
    physicalTiny_0049627c:
        XOR EAX,EAX
    physicalTiny_0049627e:
        RET 0x8
    }
}
//Native00525288; recovery/native/output/scoremod_methods/function_00525288.asm.txt
__declspec(naked) void __cdecl Native00525288() {
    __asm {
    physicalTiny_00525288:
        MOV EAX,0x1
    physicalTiny_0052528d:
        RET
    }
}
//Native007ef7e8; recovery/native/output/actor_ai_player_core/function_007ef7e8.asm.txt
__declspec(naked) void __cdecl Native007ef7e8() {
    __asm {
    physicalTiny_007ef7e8:
        XOR EAX,EAX
    physicalTiny_007ef7ea:
        RET
    }
}
}

namespace {
using namespace lrc::game;
using NativePhysicalMethodEntry = void (__cdecl*)();
//Native table009c7d60, exactly45 words.
const NativePhysicalMethodEntry physicalTable009c7d60[45] = {
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00476a7c), //+00,native00476a7c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00472060), //+04,native00472060
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00472084), //+08,native00472084
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004720a8), //+0c,native004720a8
    reinterpret_cast<NativePhysicalMethodEntry>(&DestroyPhysicalObject), //+10,native00471aa8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004773ec), //+14,native004773ec
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00477460), //+18,native00477460
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00453994), //+1c,native00453994
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004782f0), //+20,native004782f0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0047876c), //+24,native0047876c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0047927c), //+28,native0047927c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00453994), //+2c,native00453994
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00483118), //+30,native00483118
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00483710), //+34,native00483710
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00492ed0), //+38,native00492ed0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00483bc0), //+3c,native00483bc0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004010c0), //+40,native004010c0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004010c0), //+44,native004010c0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00483e0c), //+48,native00483e0c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00483e1c), //+4c,native00483e1c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00453994), //+50,native00453994
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalObjectTransforms), //+54,native004844fc
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004010c4), //+58,native004010c4
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048511c), //+5c,native0048511c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00485150), //+60,native00485150
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004010c4), //+64,native004010c4
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048635c), //+68,native0048635c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004863a8), //+6c,native004863a8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native007ef7e8), //+70,native007ef7e8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native007ef7e8), //+74,native007ef7e8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048fda8), //+78,native0048fda8
    reinterpret_cast<NativePhysicalMethodEntry>(&ActivatePhysicalVehicle), //+7c,native00487390
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00487bc4), //+80,native00487bc4
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00453994), //+84,native00453994
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalVehicleSpeed), //+88,native00487be0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalVehicleSegmentBounds), //+8c,native004720b8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00525288), //+90,native00525288
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00487c6c), //+94,native00487c6c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004881f0), //+98,native004881f0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004884b8), //+9c,native004884b8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00489850), //+a0,native00489850
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049627c), //+a4,native0049627c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048d318), //+a8,native0048d318
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048ace0), //+ac,native0048ace0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00489d3c), //+b0,native00489d3c
};
static_assert(sizeof(physicalTable009c7d60) == 0xb4);
//Native table009c9460, exactly48 words.
const NativePhysicalMethodEntry physicalTable009c9460[48] = {
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00476a7c), //+00,native00476a7c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00472060), //+04,native00472060
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00472084), //+08,native00472084
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004720a8), //+0c,native004720a8
    reinterpret_cast<NativePhysicalMethodEntry>(&DestroyPhysicalVehicle), //+10,native0048e0c4
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048f218), //+14,native0048f218
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00477460), //+18,native00477460
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a3b34), //+1c,native004a3b34
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004782f0), //+20,native004782f0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049dc94), //+24,native0049dc94
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0047927c), //+28,native0047927c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049f710), //+2c,native0049f710
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049dd58), //+30,native0049dd58
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049ea98), //+34,native0049ea98
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049f564), //+38,native0049f564
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00483bc0), //+3c,native00483bc0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004010c0), //+40,native004010c0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004010c0), //+44,native004010c0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00483e0c), //+48,native00483e0c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00483e1c), //+4c,native00483e1c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a0c2c), //+50,native004a0c2c
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalVehicleTransforms), //+54,native004a7868
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a0efc), //+58,native004a0efc
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048511c), //+5c,native0048511c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00485150), //+60,native00485150
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004010c4), //+64,native004010c4
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048635c), //+68,native0048635c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004863a8), //+6c,native004863a8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native007ef7e8), //+70,native007ef7e8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native007ef7e8), //+74,native007ef7e8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048f1f8), //+78,native0048f1f8
    reinterpret_cast<NativePhysicalMethodEntry>(&ActivatePhysicalVehicle), //+7c,native00487390
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00487bc4), //+80,native00487bc4
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00453994), //+84,native00453994
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalVehicleSpeed), //+88,native00487be0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalVehicleSegmentBounds), //+8c,native004720b8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native007ef7e8), //+90,native007ef7e8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00487c6c), //+94,native00487c6c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004881f0), //+98,native004881f0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004884b8), //+9c,native004884b8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00489850), //+a0,native00489850
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049627c), //+a4,native0049627c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048d318), //+a8,native0048d318
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048ace0), //+ac,native0048ace0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalSegmentMaterial), //+b0,native004a210c
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalWheelIndexByName), //+b4,native0049dc14
    reinterpret_cast<NativePhysicalMethodEntry>(&RefreshPhysicalVehicleWheelState), //+b8,native0049feb0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00467284), //+bc,native00467284
};
static_assert(sizeof(physicalTable009c9460) == 0xc0);
//Native table009c9520, exactly51 words.
const NativePhysicalMethodEntry physicalTable009c9520[51] = {
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00476a7c), //+00,native00476a7c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00472060), //+04,native00472060
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00472084), //+08,native00472084
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a3970), //+0c,native004a3970
    reinterpret_cast<NativePhysicalMethodEntry>(&DestroyPhysicalCar), //+10,native0048e0e4
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048f210), //+14,native0048f210
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00477460), //+18,native00477460
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a39f8), //+1c,native004a39f8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a65a8), //+20,native004a65a8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049dc94), //+24,native0049dc94
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0047927c), //+28,native0047927c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049f710), //+2c,native0049f710
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049dd58), //+30,native0049dd58
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049ea98), //+34,native0049ea98
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049f564), //+38,native0049f564
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00483bc0), //+3c,native00483bc0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a8214), //+40,native004a8214
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a828c), //+44,native004a828c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00483e0c), //+48,native00483e0c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00483e1c), //+4c,native00483e1c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a0c2c), //+50,native004a0c2c
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalVehicleScene), //+54,native004a73f0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a0efc), //+58,native004a0efc
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049dae4), //+5c,native0049dae4
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a81bc), //+60,native004a81bc
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a39ac), //+64,native004a39ac
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a82ac), //+68,native004a82ac
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a82b8), //+6c,native004a82b8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a8ba4), //+70,native004a8ba4
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048fd6c), //+74,native0048fd6c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048fd74), //+78,native0048fd74
    reinterpret_cast<NativePhysicalMethodEntry>(&ActivatePhysicalVehicle), //+7c,native00487390
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a8c88), //+80,native004a8c88
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a24e0), //+84,native004a24e0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalVehicleSpeed), //+88,native00487be0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalVehicleSegmentBounds), //+8c,native004720b8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native007ef7e8), //+90,native007ef7e8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00487c6c), //+94,native00487c6c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004881f0), //+98,native004881f0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004884b8), //+9c,native004884b8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00489850), //+a0,native00489850
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049627c), //+a4,native0049627c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048d318), //+a8,native0048d318
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048ace0), //+ac,native0048ace0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalSegmentMaterial), //+b0,native004a210c
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalWheelIndexByName), //+b4,native0049dc14
    reinterpret_cast<NativePhysicalMethodEntry>(&RefreshPhysicalVehicleWheelState), //+b8,native0049feb0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00467284), //+bc,native00467284
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a240c), //+c0,native004a240c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a244c), //+c4,native004a244c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a6e44), //+c8,native004a6e44
};
static_assert(sizeof(physicalTable009c9520) == 0xcc);
//Native table009dc400, exactly51 words.
const NativePhysicalMethodEntry physicalTable009dc400[51] = {
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00476a7c), //+00,native00476a7c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00472060), //+04,native00472060
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00472084), //+08,native00472084
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a3970), //+0c,native004a3970
    reinterpret_cast<NativePhysicalMethodEntry>(&DestroyPhysicalFactoryCar), //+10,native0054b9bc
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048f210), //+14,native0048f210
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00477460), //+18,native00477460
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a39f8), //+1c,native004a39f8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a65a8), //+20,native004a65a8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049dc94), //+24,native0049dc94
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0047927c), //+28,native0047927c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049f710), //+2c,native0049f710
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049dd58), //+30,native0049dd58
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049ea98), //+34,native0049ea98
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049f564), //+38,native0049f564
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00483bc0), //+3c,native00483bc0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a8214), //+40,native004a8214
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a828c), //+44,native004a828c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00483e0c), //+48,native00483e0c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00483e1c), //+4c,native00483e1c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a0c2c), //+50,native004a0c2c
    reinterpret_cast<NativePhysicalMethodEntry>(&UpdatePhysicalVehicleScene), //+54,native004a73f0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a0efc), //+58,native004a0efc
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049dae4), //+5c,native0049dae4
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a81bc), //+60,native004a81bc
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a39ac), //+64,native004a39ac
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a82ac), //+68,native004a82ac
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a82b8), //+6c,native004a82b8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a8ba4), //+70,native004a8ba4
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048fd6c), //+74,native0048fd6c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048fd74), //+78,native0048fd74
    reinterpret_cast<NativePhysicalMethodEntry>(&ActivatePhysicalVehicle), //+7c,native00487390
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a8c88), //+80,native004a8c88
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a24e0), //+84,native004a24e0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalVehicleSpeed), //+88,native00487be0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalVehicleSegmentBounds), //+8c,native004720b8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native007ef7e8), //+90,native007ef7e8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00487c6c), //+94,native00487c6c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004881f0), //+98,native004881f0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004884b8), //+9c,native004884b8
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00489850), //+a0,native00489850
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0049627c), //+a4,native0049627c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048d318), //+a8,native0048d318
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native0048ace0), //+ac,native0048ace0
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalSegmentMaterial), //+b0,native004a210c
    reinterpret_cast<NativePhysicalMethodEntry>(&PhysicalWheelIndexByName), //+b4,native0049dc14
    reinterpret_cast<NativePhysicalMethodEntry>(&RefreshPhysicalVehicleWheelState), //+b8,native0049feb0
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00467284), //+bc,native00467284
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a240c), //+c0,native004a240c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a244c), //+c4,native004a244c
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004a6e44), //+c8,native004a6e44
};
static_assert(sizeof(physicalTable009dc400) == 0xcc);
//Native table009c6b88, exactly4 words.
const NativePhysicalMethodEntry physicalTable009c6b88[4] = {
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00461034), //+00,native00461034
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00462b44), //+04,native00462b44
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004010c4), //+08,native004010c4
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00465fdc), //+0c,native00465fdc
};
static_assert(sizeof(physicalTable009c6b88) == 0x10);
//Native table009dc6a0, exactly4 words.
const NativePhysicalMethodEntry physicalTable009dc6a0[4] = {
    reinterpret_cast<NativePhysicalMethodEntry>(&DestroyFactoryVehicleEffects), //+00,native0054badc
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00462b44), //+04,native00462b44
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native004010c4), //+08,native004010c4
    reinterpret_cast<NativePhysicalMethodEntry>(&physical_native::Native00465fdc), //+0c,native00465fdc
};
static_assert(sizeof(physicalTable009dc6a0) == 0x10);
}

namespace lrc::game {
const NativeScoreVehicleMethods& PhysicalObjectMethods() {
    return *reinterpret_cast<const NativeScoreVehicleMethods*>(physicalTable009c7d60);
}
const NativeScoreVehicleMethods& PhysicalVehicleBaseMethods() {
    return *reinterpret_cast<const NativeScoreVehicleMethods*>(physicalTable009c9460);
}
const NativeScoreVehicleMethods& PhysicalCarMethods() {
    return *reinterpret_cast<const NativeScoreVehicleMethods*>(physicalTable009c9520);
}
const NativeScoreVehicleMethods& PhysicalFactoryCarMethods() {
    return *reinterpret_cast<const NativeScoreVehicleMethods*>(physicalTable009dc400);
}
const NativeVehicleImpactEffectsMethods& PhysicalAttachedEffectMethods() {
    return *reinterpret_cast<const NativeVehicleImpactEffectsMethods*>(physicalTable009c6b88);
}
const NativeVehicleImpactEffectsMethods& PhysicalFactoryEffectMethods() {
    return *reinterpret_cast<const NativeVehicleImpactEffectsMethods*>(physicalTable009dc6a0);
}
const NativePhysicalCompleteCarMethods& CompletePhysicalCarMethods() {
    return *reinterpret_cast<const NativePhysicalCompleteCarMethods*>(physicalTable009c9520);
}
const NativePhysicalCompleteCarMethods& CompletePhysicalFactoryCarMethods() {
    return *reinterpret_cast<const NativePhysicalCompleteCarMethods*>(physicalTable009dc400);
}
const NativePhysicalCarDispatch& PhysicalCarConstructionDispatch() {
    static const NativePhysicalCarDispatch dispatch = {
        PhysicalObjectMethods(), PhysicalVehicleBaseMethods(), PhysicalCarMethods(),
        reinterpret_cast<const NativeScoreVehicleControllerMethods&>(PhysicalPrimaryBaseMethods()),
        reinterpret_cast<const NativeScoreVehicleControllerMethods&>(PhysicalSecondaryBaseMethods()),
        reinterpret_cast<const NativeScoreVehicleControllerMethods&>(PhysicalPrimaryCarMethods()),
        reinterpret_cast<const NativeScoreVehicleControllerMethods&>(PhysicalSecondaryCarMethods()),
        PhysicalAttachedEffectMethods(),
    };
    return dispatch;
}
using physical_native::Native0049dae4;
using physical_native::Native0048f210;
using physical_native::Native004a6e44;
__declspec(naked) void __fastcall SubmitPhysicalVehicle(NativeScoreVehicle*, void*, std::uint32_t) {
    __asm { JMP Native0049dae4 }
}
__declspec(naked) void __fastcall UpdatePhysicalVehicleSounds(NativeScoreVehicle*) {
    __asm { JMP Native0048f210 }
}
__declspec(naked) void __fastcall UpdatePhysicalCarAdrenalin(NativeScoreVehicle*, void*, float) {
    __asm { JMP Native004a6e44 }
}
}
#include "GameVehiclePhysicalMethods.lifted_thunks.inc"
