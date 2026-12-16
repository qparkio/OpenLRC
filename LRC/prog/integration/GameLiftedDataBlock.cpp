// Native-ABI entry points of the original DataBlock (0068xxxx) and physical Ini (007979xx..) for lifted original
// code (tools/lift). Blocks created or passed by restored code are foundation::DataBlock host objects, never the
// original 0x30-byte layout, so every lifted DataBlock call is forwarded to the restored class.
#include "recovery/foundation_datablock.h"
#include "recovery/foundation_ini.h"
#include "game/GamePhysicalIniBindings.h"
#include "GameLuaDataBlock.h"
#include <cstdint>
#include <new>

static_assert(sizeof(lrc::foundation::DataBlock) <= 0x30, "storage reserved by the original callers");

extern "C" {
void* __fastcall lrcHost_006806e4(void* storage) { return new (storage) lrc::foundation::DataBlock(); } //ctor, no stack args
void __fastcall lrcHost_00680464(lrc::foundation::DataBlock* storage) { storage->~DataBlock(); }
//00614B30 reads native parameter counts directly. Use the complete typed
//table converter for the semantic DataBlock used by all0068xxxx shims.
bool __fastcall lrcHost_00614b30(lua_State* state, const lrc::foundation::DataBlock* block) {
    return lrc::game::PushDataBlockTable(state,*block);
}
}
#include "GameLiftedDataBlock.generated.inc"

extern "C" {
// Ini natives on the identity-keyed physical parsers (lifted code builds the Ini on its own stack).
void __fastcall lrcHost_007984dc(void* ini) { lrc::game::ClearPhysicalIni(ini); }
std::uint8_t __fastcall lrcHost_00798168(void* ini, void*, const char* name, std::uint8_t clear) { return lrc::game::LoadPhysicalIniFile(ini, nullptr, name, clear); }
void __fastcall lrcHost_00797f8c(void* ini) { lrc::game::LoadPhysicalIniIncludes(ini); }
const void* __fastcall lrcHost_007991cc(const void* ini) { return lrc::game::PhysicalIniSelectedSection(ini); }
lrc::foundation::Vector3* __fastcall lrcHost_00797328(const lrc::foundation::IniSection* section,void*,
    lrc::foundation::Vector3* output,const char* key,const lrc::foundation::Vector3* fallback) {
    return lrc::game::PhysicalIniSectionPoint3(section,nullptr,output,key,fallback);
}
lrc::foundation::Vector4* __fastcall lrcHost_00797620(const lrc::foundation::IniSection* section,void*,
    lrc::foundation::Vector4* output,const char* key,const lrc::foundation::Vector4* fallback) {
    return lrc::game::PhysicalIniSectionPoint4(section,nullptr,output,key,fallback);
}
}

extern "C" void __fastcall raceCopyParams(lrc::foundation::DataBlock* destination,
                                          void*, const lrc::foundation::DataBlock* source) {
    destination->CopyParametersFrom(source);
}
