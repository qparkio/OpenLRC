#pragma once

#include "GameProcessCityShaderScene.h"
#include "GameSceneFlareServices.h"
#include "Shaders/MaterialDescription.h"
#include "recovery/managed_textures.h"
#include <memory>

namespace lrc::game {
//The real006BC240/006BCEBC result is this four-Tab0x44 storage, without
//DObject/reference/vtable prefixes. Full scenes and the12-byte registered
//pack are NOT supplied by the finite envelope/reference DATA owner below.
struct NativeBinaryDumpRegisteredPack;
struct NativeBinaryDumpMemberData {
    ScoreNativeTable<dagor_native::dx9::TextureResourceRecord*> rawTextures; //+00
    ScoreNativeTable<std::int32_t> textureIds; //+10, managed IDs, not pack indices
    ScoreNativeTable<NativeGameShaderScene*> skies; //+20
    ScoreNativeTable<NativeGameShaderScene*> scenes; //+30
    NativeBinaryDumpRegisteredPack* registeredPack; //+40, null in DATA mode
};

enum class BinaryDumpTextureSource : std::uint32_t {
    None=0,
    RegisteredPack=0x50584554u, //TEXP, filename then serialized pack indices
    BorrowedPack=0x50585473u //sTXP, serialized indices into the caller's pack IDs
};

//Finite original DBLD1113 envelope plus genuine native managed-ID tables.
//It borrows the existing CityTextures.TextureIds() as a two-word context and
//the SAME managed manager. It owns no alias, texture, ShaderScene or World.
//This is not006BC240 success or006BC0D0's complete resource destructor.
class GameProcessBinaryDumpData final {
public:
    GameProcessBinaryDumpData(GameProcessFoundation&,resources::ManagedTextureManager&);
    ~GameProcessBinaryDumpData();
    GameProcessBinaryDumpData(const GameProcessBinaryDumpData&)=delete;
    GameProcessBinaryDumpData& operator=(const GameProcessBinaryDumpData&)=delete;

    //Input is already positioned at an actual entry/master DBLD envelope.
    //Uses the existing bounded parser. TEXP preserves its original serialized
    //filename/alignment/list; sTXP uses the caller's SAME pack-context IDs.
    //No AddRef/Unregister is added. The ID mapping is copied, so the caller's
    //array may move afterward; its canonical managed aliases must stay alive.
    //Success leaves entry end. Failure restores entry start and the old DATA.
    void ReadEnvelopeData(resources::ResourcePackInput&,std::int32_t entryBytes,
        const NativeSceneFlareTextureMap& packIds);
    void ClearData(); //owned captured Tabs/string only; NEVER unregister aliases

    bool Prepared()const noexcept;
    const NativeCityDbldEnvelope& Envelope()const;
    const NativeBinaryDumpMemberData& Data()const; //inspection,not native dump publication
    BinaryDumpTextureSource TextureSource()const;
    const char* SerializedTexturePackPath()const; //TEXP only; not a VFS-resolved path
    NativeSceneFlareTextureMap LocalTextureContextData()const; //two words,borrowed
    std::int32_t ResolveLocalTexture(std::int32_t)const; //-1 remains absent
    dagor_native::shaders::MaterialTextureResolver& TextureResolver();
    //Original HDR selector chooses SCNH OR leading-NUL SCN. All ranges,
    //including ENVI/FRT/PVIS/STRM/ENVP/L2D, remain in Envelope().blocks.
    std::vector<NativeCityDbldBlock> SelectedSceneBlocks(bool hdr)const;

    //Clear before the borrowed manager/Foundation. No Native(), Provider(),
    //BackendReady(), full release flags or World-ready API is offered.
private:
    struct State;
    std::unique_ptr<State> state_;
};

static_assert(sizeof(NativeBinaryDumpMemberData)==0x44);
static_assert(offsetof(NativeBinaryDumpMemberData,textureIds)==0x10);
static_assert(offsetof(NativeBinaryDumpMemberData,skies)==0x20);
static_assert(offsetof(NativeBinaryDumpMemberData,scenes)==0x30);
static_assert(offsetof(NativeBinaryDumpMemberData,registeredPack)==0x40);
}
