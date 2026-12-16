#include "GameVehicleFlareRenderer.h"
#include "GameLegacyMaterialTextures.h"
#include "GameCubemap.h"
#include "GameTrackStorage.h"
#include "UserPrefs.h"
#include "include/native_dx9_driver_dispatch.h"
#include "include/native_dx9_texture_dispatch.h"
#include "memory/MathCpuDispatch.h"
#include "memory/MathFloatSineCosine.h"
#include <cstring>
#include <stdexcept>

namespace {
using namespace lrc;
using namespace lrc::game;
GameVehicleFlareServices* activeFlares;
#include "GameVehicleFlareConstants.inc"

void bindFlareReferences() {
    auto& service = GameVehicleFlareServices::Required();
    auto& render = GameCubemapServices::Required().state;
    flareVertices = service.state.vertices;
    flareReference0092a6e0 = &service.state.vertices[0].x;
    flareReference0092a6e4 = &service.state.vertices[0].y;
    flareReference0092a6e8 = &service.state.vertices[0].z;
    flareReference0092a6f4 = &service.state.vertices[1].x;
    flareReference0092a6f8 = &service.state.vertices[1].y;
    flareReference0092a6fc = &service.state.vertices[1].z;
    flareReference0092a708 = &service.state.vertices[2].x;
    flareReference0092a70c = &service.state.vertices[2].y;
    flareReference0092a710 = &service.state.vertices[2].z;
    flareReference0092a71c = &service.state.vertices[3].x;
    flareReference0092a720 = &service.state.vertices[3].y;
    flareReference0092a724 = &service.state.vertices[3].z;
    flareReference009799c0 = &render.camera.position.x;
    flareReference009799c4 = &render.camera.position.y;
    flareReference009799c8 = &render.camera.position.z;
    auto* inverse = reinterpret_cast<std::uint8_t*>(&render.camera.inverse);
    flareReference009799fc = inverse;
    flareReference00979a00 = inverse + 4;
    flareReference00979a04 = inverse + 8;
    flareReference00979a08 = inverse + 12;
    flareReference00979a0c = inverse + 16;
    flareReference00979a10 = inverse + 20;
    flareReference009b560c = &render.driver;
}
foundation::Vector2* __fastcall flareBlockPoint2(const foundation::DataBlock* self, void*,
    foundation::Vector2* out, const char* name, const foundation::Vector2* fallback) {
    *out = self->GetPoint2(name, *fallback);
    return out;
}
float __fastcall flareBlockReal(const foundation::DataBlock* self, void*, const char* name,
    float fallback) { return self->GetReal(name, fallback); }
foundation::Color32* __fastcall flareBlockColor(const foundation::DataBlock* self, void*,
    foundation::Color32* out, const char* name, std::uint32_t fallback) {
    foundation::Color32 color;
    std::memcpy(&color, &fallback, 4);
    *out = self->GetColor(name, color);
    return out;
}
float __cdecl flareCosine(float value) {
    auto& classification = UserPreferenceServices::Required().mathCpuClassification;
    auto backend = math::SelectMathBackend(classification);
    if (backend == math::MathBackend::Initialize) {
        math::InitializeMathCpu(classification);
        backend = math::SelectMathBackend(classification);
    }
    std::uint32_t bits;
    std::memcpy(&bits, &value, 4);
    bits = backend == math::MathBackend::Simd ? math::CosFloatSimd(bits) : math::CosFloatBaseline(bits);
    std::memcpy(&value, &bits, 4);
    return value; //the caller immediately FSTPfloat32 at00570de3/00570e21
}
__declspec(naked) void __fastcall flareNumeric(NativePhysicalFactoryFlare*, void*,
    NativeDriverTransformOwner*, const foundation::DataBlock*) {
    __asm {
#include "GameVehicleFlareNumeric.inc"
    }
}
__declspec(naked) void __fastcall flareDraw(NativePhysicalFactoryFlare*, void*,
    float, float, float, float, float, float) {
    __asm {
#include "GameVehicleFlareDraw.inc"
    }
}
void __fastcall flareDelete(NativePhysicalFactoryFlare* self, void*, std::uint32_t flags) {
    DestroyPhysicalFactoryFlare(self, flags);
}
const NativePhysicalFactoryFlareMethods flareBaseMethods{
    reinterpret_cast<decltype(NativePhysicalFactoryFlareMethods::destroy)>(&flareDelete)};
const NativePhysicalFactoryFlareMethods flareDerivedMethods{
    reinterpret_cast<decltype(NativePhysicalFactoryFlareMethods::destroy)>(&flareDelete)};
void destroyFlareBase(NativePhysicalFactoryFlare* self) {
    self->methods = &flareBaseMethods; //00461010 reinstalls009c6b98 before the two releases
    ReleaseLegacyMaterialTexture(static_cast<std::uint16_t>(self->textureId), 0);
    ReleaseLegacyMaterialTexture(static_cast<std::uint16_t>(self->reflectionTextureId), 0);
}
struct FlareName {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator}; //captured009b6a34
    ~FlareName() { track_storage::Release(value); }
    void assign(const char* source, bool nullMeansEmpty) {
        if (!source && !nullMeansEmpty) return;
        if (!source) source = "";
        const auto count = static_cast<std::int32_t>(std::strlen(source)) + 1;
        auto* storage = value.characters;
        if (count > value.capacity) {
            auto* allocator = value.allocator;
            storage = static_cast<char*>(allocator->methods->reallocate(allocator, storage, count));
            const auto bytes = allocator->methods->blockSize(allocator, storage); //also called forNULL
            if (!storage) return;
            value.capacity = bytes;
            value.characters = storage;
        }
        value.count = count;
        std::memmove(storage, source, count);
    }
};
void configureFlareTexture(dagor_native::dx9::TextureResourceRecord* texture,
    NativePhysicalFactoryFlare* primaryOwner = nullptr) {
    auto* driver = GameCubemapServices::Required().state.driver;
    const auto* capabilities = dagor_native::dx9::Methods(*driver).GetDriverCapabilities(driver);
    const auto flags = *reinterpret_cast<const std::uint32_t*>(capabilities);
    if (primaryOwner) texture = primaryOwner->textureOwner;
    const auto& methods = *reinterpret_cast<const dagor_native::dx9::TextureCommonMethods*>(texture->methods);
    if (flags & 0x400u) {
        methods.SetAddress(texture, 4);
        if (primaryOwner) texture = primaryOwner->textureOwner;
        reinterpret_cast<const dagor_native::dx9::TextureCommonMethods*>(texture->methods)
            ->SetBorderColor(texture, 0);
    } else {
        methods.SetAddress(texture, 3);
        if (primaryOwner) texture = primaryOwner->textureOwner;
        reinterpret_cast<const dagor_native::dx9::TextureCommonMethods*>(texture->methods)
            ->SetMipFilter(texture, 1);
    }
}
}

namespace lrc::game {
GameVehicleFlareServices::GameVehicleFlareServices(NativePhysicalFlareState value) noexcept : state(value) {}
GameVehicleFlareServices::~GameVehicleFlareServices() { Deactivate(); }
void GameVehicleFlareServices::Activate() {
    if (activeFlares && activeFlares != this) throw std::logic_error("Flare services already active");
    activeFlares = this;
}
void GameVehicleFlareServices::Deactivate() noexcept { if (activeFlares == this) activeFlares = nullptr; }
GameVehicleFlareServices& GameVehicleFlareServices::Required() {
    if (!activeFlares) throw std::logic_error("Flare services are not active");
    return *activeFlares;
}
NativePhysicalFactoryFlare* ConstructPhysicalFactoryFlare(NativePhysicalFactoryFlare* self,
    NativeDriverTransformOwner* helper, const foundation::DataBlock& block) {
    self->methods = &flareBaseMethods;
    self->helper = nullptr;
    self->fadeWeight = 1;
    self->inverseFadeTime = 0;
    self->textureOwner = nullptr;
    self->textureId = -1;
    self->field6c = -1;
    //00570cdc does not initialize+6a or the position/direction words+20..34.
    try {
        self->methods = &flareDerivedMethods;
        for (std::int32_t at = 0; at != 6; ++at) self->words08[at] = 0;
        self->helper = helper;
        flareNumeric(self, nullptr, helper, &block);
        FlareName name;
        name.assign(block.GetStr("mtex", ""), false);
        if (std::strcmp(track_storage::Text(name.value), "") != 0) {
            self->textureId = static_cast<std::int16_t>(LegacyMaterialTextureId(track_storage::Text(name.value)));
            self->textureOwner = AcquireLegacyMaterialTexture2D(static_cast<std::uint16_t>(self->textureId), 0, 1);
            if (self->textureOwner) configureFlareTexture(self->textureOwner, self);
        }
        name.assign(block.GetStr("rmtex", ""), true);
        if (std::strcmp(track_storage::Text(name.value), "") != 0) {
            self->reflectionTextureId = static_cast<std::int16_t>(LegacyMaterialTextureId(track_storage::Text(name.value)));
            auto* reflection = AcquireLegacyMaterialTexture2D(
                static_cast<std::uint16_t>(self->reflectionTextureId), 0, 1);
            if (reflection) configureFlareTexture(reflection);
        }
    } catch (...) {
        destroyFlareBase(self); //the native base remains active through constructor scope0
        throw;
    }
    return self;
}
void DestroyPhysicalFactoryFlare(NativePhysicalFactoryFlare* self, std::uint32_t flags) {
    destroyFlareBase(self);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(self);
}
const NativePhysicalFactoryFlareMethods& PhysicalFactoryFlareBaseMethods() {
    return flareBaseMethods;
}
void __fastcall DestroyPhysicalFactoryFlareMembers(NativePhysicalFactoryFlare* self) {
    destroyFlareBase(self);
}
void DrawPhysicalFactoryFlare(NativePhysicalFactoryFlare* self, float a, float b, float c,
    float d, float e, float f) {
    bindFlareReferences();
    flareDraw(self, nullptr, a, b, c, d, e, f); //the originalRET18 body ignores the six words
}
__declspec(naked) void __fastcall DrawPhysicalFactoryFlareNative(
    NativePhysicalFactoryFlare*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        PUSH ECX
        PUSH EDX
        CALL bindFlareReferences
        POP EDX
        POP ECX
        JMP flareDraw
    }
}
void BeginPhysicalFactoryFlares() {
    //Reload the canonical driver and its methods before each virtual call.
#define FLARE_DRIVER(method, ...) do { \
    auto* driver = GameCubemapServices::Required().state.driver; \
    dagor_native::dx9::Methods(*driver).method(driver, __VA_ARGS__); \
} while (false)
    FLARE_DRIVER(SetFixedVertexFormat, 0x102);
    FLARE_DRIVER(SetCullMode, 1);
    FLARE_DRIVER(EnableDepth, 1);
    FLARE_DRIVER(SetDepthFunction, 4);
    FLARE_DRIVER(EnableDepthWrite, 0);
    FLARE_DRIVER(SetTextureTransformFlags, 0, 0);
    FLARE_DRIVER(SetTextureCoordinateIndex, 0, 0);
    FLARE_DRIVER(SetTextureColorOperation, 0, 4);
    FLARE_DRIVER(SetTextureColorArgument1, 0, 2);
    FLARE_DRIVER(SetTextureColorArgument2, 0, 3);
    FLARE_DRIVER(SetTextureAlphaOperation, 0, 3);
    FLARE_DRIVER(SetTextureAlphaArgument2, 0, 3);
    FLARE_DRIVER(SetTextureColorOperation, 1, 4);
    FLARE_DRIVER(SetTextureColorArgument1, 1, 1);
    FLARE_DRIVER(SetTextureColorArgument2, 1, 0x23);
    FLARE_DRIVER(SetTextureAlphaOperation, 1, 3);
    FLARE_DRIVER(SetTextureAlphaArgument2, 1, 1);
    FLARE_DRIVER(SetTextureColorOperation, 2, 1);
    FLARE_DRIVER(SetAlphaBlend, 2, 2);
    FLARE_DRIVER(EnableAlphaTest, 0);
    FLARE_DRIVER(SetFogColor, 0);
}
void EndPhysicalFactoryFlares() {
    FLARE_DRIVER(SetFogColor, GameVehicleFlareServices::Required().state.fogColor);
    FLARE_DRIVER(EnableDepthWrite, 1);
#undef FLARE_DRIVER
}
}
