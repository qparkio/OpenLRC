#pragma once
#include "GameShaderMaterialBridge.h"
#include <cstring>

namespace lrc::game::material {
namespace sh = dagor_native::shaders;
using Material = NativeGameShaderMaterial;
using Element = NativeGameShaderElement;
using Code = sh::MaterialElementCode;
using Capture = NativeGameShaderCapture;
using Progress = NativeGameMaterialElementProgress;
using Value = sh::MaterialStaticValue;
using Type = sh::ShaderGlobalType;
using Blocks = NativeGameMaterialStateBlocks;

struct ChannelReceiver {
    struct Methods {
        void(__thiscall* add)(ChannelReceiver*, int, int, int, int, int, int);
    };
    const Methods* methods;
};

inline GameShaderMaterialServices& services() {
    return GameShaderMaterialServices::Required();
}
inline const char* text(const sh::ShaderGlobalText& str) {
    return str.storage.data && str.storage.count > 0 ? reinterpret_cast<const char*>(str.storage.data) : "";
}

inline sh::ShaderVariantState* makeVariantState(sh::ShaderVariantProgram& program, bool initialize) {
    auto& owner = services();
    auto& arrays = owner.foundation.CapturedAllocator(lrc_score_host::scoreAllocator);
    owner.variants.program.arrays = &arrays;
    auto* state = sh::CreateShaderVariantState(owner.variants.program, program, initialize, &arrays);
    if (!state) throw sh::ShaderVariantProgramAllocationFailure();
    return state;
}
inline void deleteVariantState(sh::ShaderVariantState*& state) {
    if (state) state->methods->Delete(state, 1);
    state = nullptr;
}

template <class T> std::uintptr_t method(T fn) {
    return reinterpret_cast<std::uintptr_t>(fn);
}
template <class Function, class Object> Function dispatch(Object* object, int slot) {
    const auto* methods = reinterpret_cast<const std::uintptr_t*>(object->reference.methods);
    return reinterpret_cast<Function>(methods[slot]);
}
inline void refreshDriver(GameShaderMaterialServices& owner) {
    owner.stateBlocks.driver = reinterpret_cast<sh::Driver3d*>(owner.driver);
    owner.script.driver = reinterpret_cast<sh::ShaderScriptDriver*>(owner.driver);
}

inline std::uint8_t* field(ScoreNativeTable<std::uint8_t>& table, int offset, int size) {
    if (offset < 0 || size < 0 || offset > table.count || size > table.count - offset)
        throw sh::MaterialAllocationFailure();
    return table.entries + offset;
}
template <class T> T load(const std::uint8_t* data) {
    T value;
    std::memcpy(&value, data, sizeof(value));
    return value;
}
template <class T> void store(std::uint8_t* data, T value) {
    std::memcpy(data, &value, sizeof(value));
}
Element* createElement(Material&, Code&, Progress*);
void updateStaticValue(Element&, const Material&, int index);
std::uint32_t __fastcall capture(Element*, void*, Capture*);
void __fastcall drawCaptured(Element*, void*, int firstVertex, int vertexCount, int firstFace, int faceCount,
                             std::uint8_t stateChanged, std::uint32_t dynamicChanged, Capture*);
void __fastcall drawImmediate(Element*, void*, int firstVertex, int vertexCount, int firstFace,
                              int faceCount);
} // namespace lrc::game::material
