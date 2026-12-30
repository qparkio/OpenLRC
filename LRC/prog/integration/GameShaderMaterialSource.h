#pragma once
#include "GameFoundationBridge.h"
#include "game/ScoreNativeStorage.h"

namespace lrc::game {
struct NativeGameMaterialSource;
struct NativeGameMaterialSourceMethods {
    void (__thiscall* destroy)(NativeGameMaterialSource*,std::uint32_t);
    std::int32_t (__thiscall* textureCount)(NativeGameMaterialSource*);
    std::uint32_t (__thiscall* textureToken)(NativeGameMaterialSource*,std::int32_t);
    void (__thiscall* setTextureToken)(NativeGameMaterialSource*,std::int32_t,std::uint16_t);
    float (__thiscall* textureOption)(NativeGameMaterialSource*,std::int32_t);
    std::uint32_t (__thiscall* flags)(NativeGameMaterialSource*,std::uint32_t);
    std::int32_t (__thiscall* sourceType)(NativeGameMaterialSource*);
    std::uintptr_t (__thiscall* childCount)(NativeGameMaterialSource*);
    NativeGameMaterialSource* (__thiscall* identity)(NativeGameMaterialSource*,std::uint32_t);
    const char* (__thiscall* shaderClass)(NativeGameMaterialSource*);
    void (__thiscall* setShaderClass)(NativeGameMaterialSource*,const char*);
};
// This source block is not a DObject or a DataBlock. Refcount is at+08.
// Its raw fields retain the original 0x8c reservation and untouched colors.
struct NativeGameMaterialSource {
    const NativeGameMaterialSourceMethods* methods;
    std::uint32_t sourceFlags;
    std::int32_t references;
    char* name;
    char* script;
    std::uint16_t textureTokens[8];
    float textureOptions[8];
    std::uint32_t parameterWords[17];
    char* shaderClass;
};
// The DAG loader's composite source has the same reference prefix, followed
// by a captured Tab at+14. It is not a native0x8c single material source.
struct NativeGameMaterialGroup {
    const NativeGameMaterialSourceMethods* methods;
    std::uint32_t sourceFlags;
    std::int32_t references;
    char* name;
    char* script;
    ScoreNativeTable<NativeGameMaterialSource*> sources;
};
class GameMaterialSourceServices {
public:
    GameMaterialSourceServices(GameFoundationBridge& foundation,
        ScoreNativeTable<NativeGameMaterialSource*>& pool) noexcept
        :foundation(foundation),pool(pool) {}
    ~GameMaterialSourceServices();
    void Activate();
    void Deactivate() noexcept;
    static GameMaterialSourceServices& Required();
    GameFoundationBridge& foundation;
    ScoreNativeTable<NativeGameMaterialSource*>& pool; //009a14c0, same native source cache
};
NativeGameMaterialSource* __fastcall ConstructGameMaterialSource(NativeGameMaterialSource*); //00698448
NativeGameMaterialGroup* __fastcall ConstructGameMaterialGroup(NativeGameMaterialGroup*); //00698578
void __fastcall ReleaseGameMaterialSource(NativeGameMaterialSource*); //00697dcc
void __fastcall SetGameMaterialShaderClass(NativeGameMaterialSource*,void*,const char*); //00698510,RET04
}
static_assert(sizeof(lrc::game::NativeGameMaterialSource)==0x8c);
static_assert(sizeof(lrc::game::NativeGameMaterialGroup)==0x24);
static_assert(offsetof(lrc::game::NativeGameMaterialGroup,sources)==0x14);
static_assert(offsetof(lrc::game::NativeGameMaterialSource,references)==8);
static_assert(offsetof(lrc::game::NativeGameMaterialSource,textureTokens)==0x14);
static_assert(offsetof(lrc::game::NativeGameMaterialSource,parameterWords)==0x44);
static_assert(offsetof(lrc::game::NativeGameMaterialSource,shaderClass)==0x88);
//9fa208 starts the separate five-slot bump texture factory; it is not a
//twelfth source method. The source's final method is the shader-class setter.
static_assert(sizeof(lrc::game::NativeGameMaterialSourceMethods)==0x2c);
