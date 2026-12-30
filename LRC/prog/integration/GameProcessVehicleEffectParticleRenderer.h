#pragma once
#include "GameProcessVehicleEffectPBlocks.h"
#include "include/native_dx9_buffer_dispatch.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessVideo;
class GameProcessVehicleEffectClasses;
class GameProcessVehicleEffectPrototypes;
struct NativeVehicleEffectRuntimeInterface;
struct NativeVehicleEffectParticleRenderer;
struct NativeVehicleEffectParticleRendererMethods {
    using Renderer = NativeVehicleEffectParticleRenderer;
    std::uintptr_t entity[10];
    void (__thiscall* bind)(Renderer*, void*, int, int, std::uint32_t);
    void (__thiscall* draw)(Renderer*, std::uint32_t, NativeVehicleEffectEntity*, std::uint32_t, int, int);
    void (__thiscall* setLife)(Renderer*, float, float);
    void (__thiscall* resetLife)(Renderer*);
};
struct NativeVehicleEffectParticleRenderer {
    const NativeVehicleEffectParticleRendererMethods* methods;
    const void* observerMethods; //secondary00A070E0, no backpointer word
    float defaultSize,lifeStart,lifeEnd,defaultLifeStart,defaultLifeEnd;
    NativeVehicleEffectPropertyBlockData* parameters;
    void* data; //borrowed from the actual entity's live particle array
    std::int32_t count,stride;
    std::uint32_t mask;
};
// Groups own the vertex buffers and borrow their material during a pass.
// The index buffer is shared by all groups, even with different formats.
struct NativeVehicleEffectParticleMaterial;
struct NativeVehicleEffectParticleBufferGroup {
    NativeVehicleEffectParticleMaterial* material;
    dagor_native::dx9::VertexBufferRecord* vertices;
    std::uint32_t vertexFlags;
    int stride, quadCapacity, sequence, peak, queued;
    bool locked;
    void* mappedVertices;
};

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
private:
    struct State;
    std::unique_ptr<State> state_;
};
static_assert(sizeof(NativeVehicleEffectParticleRenderer)==0x30);
static_assert(offsetof(NativeVehicleEffectParticleRenderer,parameters)==0x1c);
static_assert(offsetof(NativeVehicleEffectParticleRenderer,stride)==0x28);
static_assert(sizeof(NativeVehicleEffectParticleRendererMethods)==0x38);
}
