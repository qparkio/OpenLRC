#include "projector.h"
#include "recovery/foundation_file_streams.h"
#include "game/GameVehicleNativeException.h"
#include "integration/GameDebugDrawing.h"
#include "Shaders/DynamicShaderOwner.h"
#include <cstdlib>
#include <cstring>
#include <memory>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
GameProjectorServices* activeProjector;
NativeVehicleSceneLightmap** lightingOwnerCell;
std::uint8_t* lightingEnabledCell;
NativeScoreVector* lightingCameraCell;
std::int32_t* lightingTextureCells;
std::int32_t* lightingFlagShaderCell;
std::int32_t* lightingShaderCells;
NativeVehicleProjectorState* lightingProjectorCell;
using lrc_score_host::scoreAllocator;
using lrc_score_host::stringAllocator;
using lrc_score_host::temporaryAllocator;
using lrc_score_host::insertArray;

// Separate ABI records adapt the two observed stream slots and the native
// stack INI token. Neither record overlays the semantic Engine C++ objects.
struct NativeLightingInput;
struct NativeLightingInputMethods {
    std::uintptr_t unused00;
    void (__thiscall* read)(NativeLightingInput*, void*, std::int32_t);
};
struct NativeLightingInput {
    const NativeLightingInputMethods* methods;
    foundation::ByteInput* owner;
};
void __fastcall lightingInputRead(NativeLightingInput* input, void*, void* destination,
    std::int32_t bytes) { input->owner->Read(destination, bytes); }
const NativeLightingInputMethods lightingInputMethods{0,
    reinterpret_cast<decltype(NativeLightingInputMethods::read)>(&lightingInputRead)};

// The file loader uses the original0x18-byte stack prefix. Its descriptor is
// the same semantic FileHandle returned by the canonical VFS, and the block
// Tab retains the native captured allocator. No FileInput object is overlaid.
struct NativeLightingFileInput;
struct NativeLightingFileInputMethods {
    std::uintptr_t unused00;
    void (__thiscall* read)(NativeLightingFileInput*,void*,std::int32_t);
};
struct NativeLightingFileInput {
    const NativeLightingFileInputMethods* methods;
    ScoreNativeTable<std::uint64_t> blocks; //+04,007a2778
    foundation::FileHandle* handle; //+14,borrowed; dtor never closes it
};
static_assert(sizeof(NativeLightingFileInput)==0x18);
static_assert(offsetof(NativeLightingFileInput,handle)==0x14);
void __fastcall lightingFileInputRead(NativeLightingFileInput* self,void*,void* target,
    std::int32_t bytes) {
    //00423fd0 invokes only Read, never the block-stack operations. The
    //existing Engine Read implementation preserves short reads and errors.
    foundation::FileInput source(self->handle);
    source.Read(target,bytes);
}
void __fastcall lightingPureInputRead(NativeLightingFileInput*,void*,void*,std::int32_t) {
    ::_purecall();
}
const NativeLightingFileInputMethods lightingFileInputMethods{0,
    reinterpret_cast<decltype(NativeLightingFileInputMethods::read)>(&lightingFileInputRead)};
const NativeLightingFileInputMethods lightingBaseInputMethods{0,
    reinterpret_cast<decltype(NativeLightingFileInputMethods::read)>(&lightingPureInputRead)};
NativeLightingFileInput* __fastcall lightingFileInputConstruct(NativeLightingFileInput* self,
    void*,foundation::FileHandle* handle) {
    ::new(self) NativeLightingFileInput;
    self->methods=&lightingBaseInputMethods;
    auto* allocator=GameProjectorServices::Required().foundation.RequiredDefaultAllocator();
    self->blocks.initialize(allocator);
    self->methods=&lightingFileInputMethods;
    self->handle=handle;
    return self;
}
void __fastcall lightingFileInputDestroy(NativeLightingFileInput* self) {
    self->methods=&lightingBaseInputMethods; //007a1a90 before captured release
    if(self->blocks.entries)
        self->blocks.allocator->methods->release(self->blocks.allocator,self->blocks.entries);
}
foundation::FileHandle* __fastcall lightingOpenFile(const char* name,std::uint32_t flags) {
    return GameProjectorServices::Required().foundation.Files().Open(name,flags);
}
std::uint32_t __fastcall lightingCloseFile(foundation::FileHandle* handle) {
    return GameProjectorServices::Required().foundation.Files().Close(handle);
}
std::int32_t __fastcall lightingAppendString(NativeScoreString* text,void*,const char* suffix) {
    return lrc_score_host::appendString(text,suffix);
}
void __fastcall lightingAppendDirectorySeparator(NativeScoreString* text) {
    //007a09b8 tests count-1>0 and the final byte before appending "/".
    auto length=text->count;
    if(length>0 && --length>0) {
        const auto last=static_cast<std::uint8_t>(text->characters[length-1]);
        if(last!='\\' && last!='/') lrc_score_host::appendString(text,"/");
    }
}
void* __cdecl lightingCopyMemory(void* target,const void* source,std::uint32_t bytes) {
    return std::memcpy(target,source,bytes);
}
struct NativeProjectorIniToken {
    foundation::IniReader* owner;
    std::uint8_t unused04[0x24];
};
static_assert(sizeof(NativeProjectorIniToken) == 0x28);
void* __fastcall lightingIniConstruct(NativeProjectorIniToken* token, void*,
    const char* filename, const char* section) {
    auto reader = std::make_unique<foundation::IniReader>();
    reader->LoadFileAndSelect(filename, section, GameProjectorServices::Required().files);
    ::new(token) NativeProjectorIniToken;
    token->owner = reader.release();
    return token;
}
const char* __fastcall lightingIniString(const NativeProjectorIniToken* token, void*,
    const char* name, const char* fallback) { return token->owner->GetString(name, fallback); }
void __fastcall lightingIniRelease(NativeProjectorIniToken* token) { delete token->owner; }

void __fastcall lightingFreeAny(void* block) {
    GameProjectorServices::Required().foundation.ReleaseAnyMemory(block);
}
void __cdecl lightingDeleteTemporary(void* block) { lightingFreeAny(block); } //00401000
NativeScoreAllocator* __cdecl lightingRequiredScoreAllocator() {
    return GameProjectorServices::Required().foundation.RequiredScoreAllocator();
}
void __fastcall lightingRawTabDestructor(ScoreNativeTable<std::uint8_t>* table) {
    //0044301C releases data through the captured allocator without clearing
    //the header. The enclosing native dtor owns the reset/repeated cleanup.
    if (table->entries) table->allocator->methods->release(table->allocator, table->entries);
}
void* __fastcall lightingAllocateOwner(NativeScoreAllocator* allocator, void*, std::uint32_t bytes) {
    auto* result = allocator->methods->allocate(allocator, bytes);
    if (result) ::new(result) NativeVehicleSceneLightmap;
    return result;
}
void* __fastcall lightingAllocateRoot(NativeScoreAllocator* allocator, void*, std::uint32_t bytes) {
    auto* result = allocator->methods->allocate(allocator, bytes);
    if (result) ::new(result) NativeVehicleSceneLightRoot;
    return result;
}
void* __fastcall lightingAllocateNode(NativeScoreAllocator* allocator, void*, std::uint32_t bytes) {
    auto* result = allocator->methods->allocate(allocator, bytes);
    if (result) ::new(result) NativeVehicleSceneLightTreeNode;
    return result;
}
std::int32_t __fastcall lightingShaderName(const char* name) {
    return dagor_native::shaders::FindMaterialShaderName(GameProjectorServices::Required().names, name);
}
std::int32_t __fastcall lightingRegisterTexture(const char*, std::int32_t, const char* name) {
    //0068DF9C consumes the stack name; its incoming ECX/EDX source/line are unread.
    return resources::RegisterManagedTextureName(GameProjectorServices::Required().textures, name);
}
bool __fastcall lightingSetShaderTexture(std::int32_t name, std::int32_t texture) {
    return dagor_native::shaders::SetShaderGlobalTexture(GameProjectorServices::Required().shaders,
        name, texture);
}
bool __fastcall lightingSetShaderInteger(std::int32_t name, std::int32_t value) {
    return GameProjectorServices::Required().scene.SetShaderInteger(name, value);
}

extern "C" {
void __cdecl lrcLightingHandler00421d80();
void __cdecl lrcLightingHandler004221b0();
void __cdecl lrcLightingHandler004235a0();
void __cdecl lrcLightingHandler00423708();
void __cdecl lrcLightingHandler00421f5c();
void __cdecl lrcLightingHandler004220bc();
void __cdecl lrcLightingHandler00421bb8();
void __cdecl lrcLightingHandler00423fd0();
}
#include "GameLighting2DBodies.inc"
#include "GameLighting2DUnwindActions.inc"
#include "GameLighting2DUnwindInfo.inc"

void __fastcall lightingLoadNative(NativeLightingInput* input) {
    __asm {
        mov ecx, input
        call lightingNative00423708
    }
}
}

GameProjectorServices::GameProjectorServices(GameVehicleSceneServices& scene,
    NativeGameCamera& camera, GameFoundationBridge& foundation, GameIniFiles& files,
    resources::ManagedTextureManager& textures, dagor_native::shaders::ShaderNameRegistry& names,
    dagor_native::shaders::ShaderGlobalRuntime& shaders) noexcept
    :scene(scene),camera(camera),foundation(foundation),files(files),textures(textures),
     names(names),shaders(shaders) {}
GameProjectorServices::~GameProjectorServices() { Deactivate(); }
void GameProjectorServices::Activate() {
    if (activeProjector && activeProjector != this)
        throw std::logic_error("Another native projector/Lighting2D adapter is active");
    activeProjector=this;
    lightingOwnerCell=&scene.state.lightmap;
    lightingEnabledCell=&scene.state.interpolateLighting;
    lightingCameraCell=&camera.position;
    lightingTextureCells=scene.state.projectorTextureIds;
    lightingFlagShaderCell=&scene.state.projectorFlagShaderId;
    lightingShaderCells=scene.state.projectorShaderIds;
    lightingProjectorCell=&scene.state.projector;
}
void GameProjectorServices::Deactivate() noexcept {
    if (activeProjector == this) {
        activeProjector=nullptr;
        lightingOwnerCell=nullptr;lightingEnabledCell=nullptr;lightingCameraCell=nullptr;
        lightingTextureCells=nullptr;lightingFlagShaderCell=nullptr;lightingShaderCells=nullptr;
        lightingProjectorCell=nullptr;
    }
}
GameProjectorServices& GameProjectorServices::Required() {
    if (!activeProjector) throw std::logic_error("Canonical vehicle scene/projector adapter required");
    return *activeProjector;
}
void InitializeGameVehicleProjector() { lightingNative00421bb8(); }
void ReleaseGameVehicleProjector() { lightingNative00420b08(); }
__declspec(naked) void __fastcall LoadSceneLighting00423fd0(const char*) {
    __asm { jmp lightingNative00423fd0 }
}
void LoadGameLighting2DBlock(foundation::ByteInput& source) {
    NativeLightingInput input{&lightingInputMethods,&source};
    lightingLoadNative(&input);
}
void ClearGameLighting2D() { lightingNative004231ec(); }
void DrawGameLighting2D() { lightingNative0042320c(); }
__declspec(naked) void __fastcall DestroyGameLighting2D(NativeVehicleSceneLightmap*, void*, std::uint32_t) {
    __asm { jmp lightingNative00421d80 }
}
__declspec(naked) ScoreNativeTable<std::int32_t>* __fastcall GetOrCreateGameLighting2DLeaf(
    NativeVehicleSceneLightTreeNode*, void*, std::uint32_t, std::uint32_t, std::int32_t) {
    __asm { jmp lightingNative004235a0 }
}
__declspec(naked) void __fastcall SetGameVehicleProjectorEnabled(std::uint8_t) {
    __asm {
        push edx
        mov edx,lightingProjectorCell
        mov byte ptr [edx+40h],cl
        pop edx
        ret
    }
}
__declspec(naked) std::uint8_t GameVehicleProjectorEnabled() {
    __asm {
        push edx
        mov edx,lightingProjectorCell
        mov al,byte ptr [edx+40h]
        pop edx
        ret
    }
}
__declspec(naked) void __fastcall SelectGameVehicleProjector(NativeScoreVehicle*) {
    __asm {
        push edx
        mov edx,lightingProjectorCell
        mov dword ptr [edx+64h],ecx
        pop edx
        ret
    }
}
__declspec(naked) std::uint32_t __fastcall IsSelectedGameVehicleProjector(NativeScoreVehicle*) {
    __asm {
        push edx
        mov edx,lightingProjectorCell
        cmp ecx,dword ptr [edx+64h]
        mov eax,0
        setz al
        pop edx
        ret
    }
}
}
#include "projector.lifted_thunks.inc"
