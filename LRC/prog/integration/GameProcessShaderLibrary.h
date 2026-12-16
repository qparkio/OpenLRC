#pragma once
#include "GameProcessFoundation.h"
#include "Shaders/MaterialElement.h"
#include "native_shader_variant_values.h"
#include <memory>

namespace dagor_native::dx9 {struct InitializingDriver;}

namespace lrc::game {
struct GameShaderLibraryCounts {
    std::int32_t sourceFiles=0, serializedNames=0, names=0, globals=0;
    std::int32_t pixelPrograms=0, vertexPrograms=0, classes=0;
    std::int32_t elementCodes=0, passGroups=0, passes=0, staticVariables=0;
    std::int32_t bytes=0;
};

// Loads the original cache into the existing typed shader/material readers.
// The registry is a CPU description owner. It is not a native ShaderMaterial
// DObject, and loading it does not claim that any GPU mesh has been built.
class GameProcessShaderLibrary final {
public:
    GameProcessShaderLibrary(GameProcessFoundation&,
        resources::ManagedTextureManager&, dagor_native::shaders::ShaderStateRuntime&);
    ~GameProcessShaderLibrary();
    GameProcessShaderLibrary(const GameProcessShaderLibrary&)=delete;
    GameProcessShaderLibrary& operator=(const GameProcessShaderLibrary&)=delete;
    //00664D30 queues the cache module (mask0x21, priority100). Loading occurs
    //after the real video module has initialized the shared driver/caps.
    void Configure(const char* name,std::uint8_t gi,std::uint32_t maximumProfile,
        std::uint32_t flags,dagor_native::dx9::InitializingDriver*& driver);
    void LoadCache(const char* filename, std::int32_t vertexConstants);
    void Shutdown();
    bool Loaded() const noexcept;
    const GameShaderLibraryCounts& Counts() const noexcept;
    dagor_native::shaders::MaterialLoadRuntime& MaterialReader() noexcept;
    dagor_native::shaders::MaterialClassRegistry& Classes() noexcept;
    dagor_native::shaders::ShaderNameRegistry& Names() noexcept;
    dagor_native::shaders::ShaderGlobalRuntime& Globals() noexcept;
    dagor_native::shaders::ShaderVariantValueRuntime& VariantValues() noexcept;
    dagor_native::shaders::ShaderVariantProgramRuntime& Programs() noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
