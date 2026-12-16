#pragma once

#include "GameShaderMaterialBridge.h"
#include "GameMaterialDescriptionBindings.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessShaderLibrary;

// Native material/element composition for the original DYNP scene reader.
// Descriptors and shader classes borrow the existing CPU shader-library owner;
// material0xc4 and element0x9c retain their genuine native DObject prefixes.
class GameProcessShaderMaterials final {
public:
    GameProcessShaderMaterials(GameProcessFoundation&, GameProcessShaderLibrary&,
        resources::ManagedTextureManager&,
        dagor_native::shaders::ShaderStateRuntime&,
        dagor_native::shaders::ShaderScriptRuntime&,
        dagor_native::shaders::ShaderMatrixRuntime&,
        dagor_native::shaders::RenderElementCache&,
        dagor_native::dx9::InitializingDriver*&, NativeGameShaderElementProfiling);
    ~GameProcessShaderMaterials();
    GameProcessShaderMaterials(const GameProcessShaderMaterials&) = delete;
    GameProcessShaderMaterials& operator=(const GameProcessShaderMaterials&) = delete;

    void Activate();
    // Stops new construction, but keeps native release services active. All
    // scene/model/material holders must be released BEFORE ShaderLibrary's
    // classes and the driver are destroyed. This owner, Foundation and all
    // borrowed runtimes remain alive through Foundation.RunProcessExits().
    void Shutdown() noexcept;
    GameShaderMaterialServices& Materials() noexcept;
    GameMaterialDescriptionServices& Descriptions() noexcept;
    GameMaterialSourceServices& Sources() noexcept;
    // Canonical00934fa0/4 and native BF math. The genuine scene owner can
    // pass this same runtime to00664c34/00664c4c; no second shader clock.
    dagor_native::shaders::ShaderFunctionRuntime& Functions() noexcept;
    ScoreNativeTable<NativeGameMaterialSource*>& SourcePool();

    // Same ownership as00650ef4: refs0 on return. The caller must retain it
    // with AddGameShaderMaterialReference and eventually release it.
    NativeGameShaderMaterial* Construct(const dagor_native::shaders::MaterialDescription&);
    // Same ownership as0065286c: borrowed cached element. Retain explicitly
    // before keeping it after its material's destruction. Requires actual
    // texture factories; no geometry/GPU submission is synthesized here.
    NativeGameShaderElement* AcquireElement(NativeGameShaderMaterial*,
        const NativeGameMaterialOverrides* = nullptr, const void* unused = nullptr,
        NativeGameMaterialElementProgress* = nullptr);

private:
    struct State;
    std::unique_ptr<State> state_;
};
}
