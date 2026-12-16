#pragma once
#include "GameProcessVehicleEffectPBlocks.h"
#include "game/GameGarageVisualServices.h"
#include "include/native_dx9_buffer_dispatch.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessVideo;
class GameProcessVehicleEffectClasses;
class GameProcessVehicleEffectPrototypes;
struct NativeVehicleEffectRuntimeInterface;
struct NativeVehicleEffectParticleRendererMethods {std::uintptr_t slots[14];};
struct NativeVehicleEffectParticleRenderer {
    const NativeVehicleEffectParticleRendererMethods* methods;
    const void* observerMethods; //secondary00A070E0, no backpointer word
    float defaultSize,lifeStart,lifeEnd,defaultLifeStart,defaultLifeEnd;
    NativeVehicleEffectPropertyBlockData* parameters;
    void* data; //borrowed from the actual entity's live particle array
    std::int32_t count,stride;
    std::uint32_t mask;
};
//Exact0x30 group used by native73CB5C/73DD30. The vertex buffer belongs to
//this captured array; the material pointer is borrowed for the render pass.
struct NativeVehicleEffectParticleBufferGroup {
    NativeVehicleEffectEntity* material;
    dagor_native::dx9::VertexBufferRecord* vertices;
    std::uint32_t vertexFlags;
    std::int32_t stride,vertexCapacity,field14,field18,field1c,field20,field24;
    std::uint8_t locked,untouched29[3];
    void* mappedVertices;
};

//Original renderer, scratch arrays, Bitarray, vertex/index buffers and complete
//fourteen-slot entity/five-slot prototype. Draw uses the true original
//73A500/73CB5C/73DD30 path and the SAME native Driver3d, never a substitute
//dynamic shader buffer or a second texture/cache/material state.
class GameProcessVehicleEffectParticleRenderer final {
public:
    GameProcessVehicleEffectParticleRenderer(GameProcessFoundation&,
        GameProcessVehicleEffectPBlocks&,GameProcessVehicleEffectClasses&,
        GameProcessVehicleEffectPrototypes&,GameProcessVideo&,
        std::uint32_t& appliedFogPipeline00979A30);
    ~GameProcessVehicleEffectParticleRenderer();
    GameProcessVehicleEffectParticleRenderer(const GameProcessVehicleEffectParticleRenderer&)=delete;
    GameProcessVehicleEffectParticleRenderer& operator=(const GameProcessVehicleEffectParticleRenderer&)=delete;
    void Activate(); //0073E6BC CRT arrays+prototype/class registration
    void Shutdown(); //world entities first; buffers before Video/Foundation
    bool Active() const noexcept;
    static GameProcessVehicleEffectParticleRenderer& Required();
    void BindRuntimeInterface(NativeVehicleEffectRuntimeInterface*);
    NativeVehicleEffectPrototype& Prototype() noexcept;
    const NativeVehicleEffectParticleRendererMethods& Methods()const noexcept;
    NativeVehicleEffectParticleRenderer* Create(const NativeVehicleEffectParticleRenderer* copy=nullptr);
    void Destroy(NativeVehicleEffectParticleRenderer*,std::uint32_t flags=1);
    void Validate(const NativeVehicleEffectParticleRenderer&)const;
    std::uint32_t LiveRenderers()const noexcept;
    std::int32_t Read(NativeVehicleEffectParticleRenderer&,foundation::FileHandle&);
    std::int32_t Write(const NativeVehicleEffectParticleRenderer&,foundation::FileHandle&);
    void EnsureEditor(NativeVehicleEffectParticleRenderer&);
    void Begin(); //0073DC4C
    void Flush(); //0073DD30
    void End(); //0073DC9C
    void Draw(NativeVehicleEffectParticleRenderer&,std::uint32_t flags,
        NativeVehicleEffectEntity* material,std::uint32_t sorted,
        std::int32_t framesWidth,std::int32_t framesHeight); //0073A500 actual RET14
    GameProcessFoundation& Foundation()noexcept;
    void* CanonicalCellAddress(std::uint32_t originalAddress);
private:
    struct State;
    std::unique_ptr<State> state_;
};
static_assert(sizeof(NativeVehicleEffectParticleRenderer)==0x30);
static_assert(offsetof(NativeVehicleEffectParticleRenderer,parameters)==0x1c);
static_assert(offsetof(NativeVehicleEffectParticleRenderer,stride)==0x28);
static_assert(sizeof(NativeVehicleEffectParticleRendererMethods)==0x38);
static_assert(sizeof(NativeVehicleEffectParticleBufferGroup)==0x30);
static_assert(offsetof(NativeVehicleEffectParticleBufferGroup,mappedVertices)==0x2c);
}
