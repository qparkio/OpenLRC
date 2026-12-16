#pragma once
#include "GameApplicationSceneLoading.h"
#include "GameFoundationBridge.h"
#include "GameShaderMaterialSource.h"
#include "GameShaderMeshPackingBindings.h"
#include "recovery/foundation_lifecycle.h"

namespace lrc::game {
struct GameSceneFileNativeDependencies;
struct NativeGameSceneName {char* text;std::int32_t references;};
struct NativeGameSceneAnimationKeys {
    ScoreNativeTable<std::uint8_t> samples;
    void* rawKeys; //+10,owned by the score allocator
};
struct NativeGameSceneAnimationChannel {
    std::int32_t nameId;
    NativeGameSceneAnimationKeys* keys;
};
struct NativeGameSceneBuilder {
    const std::uintptr_t* methods; //41 native callback slots at009ffc40
    ScoreNativeTable<std::uint16_t> textures; //+04
    ScoreNativeTable<NativeGameMaterialSource*> materials; //+14
    ScoreNativeTable<std::int32_t> stack; //+24
    NativeGameSectorNode* root; //+34
    NativeGameSectorNode* current; //+38
    NativeGameSectorTree* destination; //+3c
    std::int32_t itemCount; //+40,the current callback family sets this count
    const char* itemName; //+44
    std::int32_t keyCount; //+48
    void* rawKeys; //+4c
    const char* filename; //+50
    std::uint32_t flags; //+54
    std::uint8_t fatal; //+58
    std::uint8_t untouched59[3];
};
struct NativeGameSceneBlock {std::int32_t length;std::uint32_t tag;std::int32_t start;};
struct NativeGameSceneFileReader {
    const std::uintptr_t* methods; //5 slots,base00a0bfec/scene00a09f38
    ScoreNativeTable<NativeGameSceneBlock> blocks; //+04
    foundation::FileHandle* file; //+14,opaque VFS descriptor
    char* errorFilename; //+18
    std::uint8_t fatal; //+1c,only the low byte is used
    std::uint8_t untouched1d[3];
    NativeGameSceneBuilder* builder; //+20,native009b2bdc is this field
};
struct GameSceneFileState {
    ScoreNativeTable<NativeGameSceneName>& names; //009b2b9c
    ScoreNativeTable<std::uintptr_t>& auxiliary; //009b2bac,second CRT captured Tab
    NativeGameSceneFileReader& reader; //009b2bbc..009b2bdf
    char*& text; //009b2be0,one0x300-byte allocation
    char*& filename; //009b2be4
    char*& scratch; //009b2be8,borrowed text+100
    std::uint8_t& relativePaths; //009b2bec
};
// This is the shared original DAG/SceneFile owner. It borrows the process
// globals, allocator/VFS/diagnostics bridge and lifecycle registry.
class GameSceneFileServices {
public:
    GameSceneFileServices(GameSceneFileState state,GameFoundationBridge& foundation,
        foundation::LifecycleExitRegistration exits,GameSceneFileNativeDependencies& native) noexcept
        :state(state),foundation(foundation),exits(exits),native(native) {}
    ~GameSceneFileServices();
    void Activate();
    void Deactivate() noexcept;
    static GameSceneFileServices& Required();
    void InitializeStorage(); //00754bb0 then0075a808;register native exit bodies
    GameSceneFileState state;
    GameFoundationBridge& foundation;
    foundation::LifecycleExitRegistration exits;
    GameSceneFileNativeDependencies& native;
};
NativeGameSectorTree* __fastcall InitializeGameSectorTree(NativeGameSectorTree*); //006d72d4
const NativeGameSectorTreeMethods& GameSectorTreeMethods() noexcept; //shared source table009ffc20
NativeGameSceneRows* __fastcall GameSectorNodeSceneRows(NativeGameSectorTree*,void* unusedEDX,
    NativeGameSectorNode*); //006d740c,RET04
void __fastcall SortGameSceneRows(NativeGameSceneRows*); //007549bc;SUB32 comparator00754470
void __fastcall GameSectorTreeDeletingDestructor(NativeGameSectorTree*,void* unusedEDX,
    std::uint32_t flags); //Tree methods+00,RET04;shared lifetime bridge
std::int32_t __fastcall LoadGameSectorTree(const char*,NativeGameSectorTree*,
    std::uint32_t flags,std::uint32_t fatal); //006d6634,RET08
void __fastcall UpdateGameSectorTree(NativeGameSectorNode*); //006d6f88
NativeGameSectorNode* __fastcall FindGameSectorNode(NativeGameSectorNode*,void*,const char*); //006d71e8,RET04
void __fastcall DestroyGameSectorTree(NativeGameSectorTree*); //006d7308
NativeGameSectorNode* __fastcall ConstructGameSectorNode(NativeGameSectorNode*); //006d76e0
void __fastcall DestroyGameSectorNode(NativeGameSectorNode*); //006d6e80
std::uint8_t __fastcall VisitGameSectorNodes(NativeGameSectorNode*,void*,
    NativeGameSceneNodeVisitor* visitor,NativeGameSectorNode** result); //006d7240,RET08
}
static_assert(sizeof(lrc::game::NativeGameSceneName)==8);
static_assert(sizeof(lrc::game::NativeGameSceneAnimationKeys)==0x14);
static_assert(sizeof(lrc::game::NativeGameSceneAnimationChannel)==8);
static_assert(sizeof(lrc::game::NativeGameSceneBuilder)==0x5c);
static_assert(offsetof(lrc::game::NativeGameSceneBuilder,destination)==0x3c);
static_assert(offsetof(lrc::game::NativeGameSceneBuilder,fatal)==0x58);
static_assert(sizeof(lrc::game::NativeGameSceneBlock)==12);
static_assert(sizeof(lrc::game::NativeGameSceneFileReader)==0x24);
static_assert(offsetof(lrc::game::NativeGameSceneFileReader,builder)==0x20);
