#include "GameShaderElement.h"
#include "GameShaderStorage.h"
#include "GameRenderCache.h"
#include "include/native_dx9_driver_dispatch.h"
#include <algorithm>
#include <intrin.h>
#include <stdexcept>

namespace lrc::game {
void InitializeGameShaderElementProfiling() {
    auto& p = GameShaderMaterialServices::Required().profiling;
    p.count = 0;
    p.mode = 1;
    p.elapsed = 0;
    p.reset = 1;
    p.started = 0;
    p.divisor = 1;
}

namespace material {
namespace {
namespace dx9 = dagor_native::dx9;
using Op = sh::ShaderScriptOpcode;
using Texture = sh::ShaderScriptTexture;
using DrawCommands = sh::ShaderValueTable<std::uint32_t>;
constexpr auto elementSource = "../..\\prog/engine/Shaders\\ScriptSElem.cpp";

void driverError(GameShaderMaterialServices& owner, int line) {
    auto& diagnostics = owner.foundation.Diagnostics();
    diagnostics.SetContext(elementSource, line);
    auto* driver = owner.driver;
    diagnostics.FatalWithShutdown("Driver3d error:\n%s", dx9::Methods(*driver).GetDriverDiagnostic(driver));
}
void invalidInstruction(GameShaderMaterialServices& owner, bool capturing, int opcode, int cursor) {
    auto& diagnostics = owner.foundation.Diagnostics();
    diagnostics.SetContext(elementSource, capturing ? 0x2af : 0x65b);
    diagnostics.FatalWithShutdown(capturing ? "exec_dynvarcode: illegal instruction %d %s (index=%d)"
                                            : "exec_stcode: illegal instruction %d %s (index=%d)",
                                  opcode, sh::ShaderScriptOpcodeName(opcode), cursor);
}

const sh::ShaderGlobalVariable& global(GameShaderMaterialServices& owner, int index) {
    sh::ConnectShaderGlobalValues(owner.globals, owner.script);
    auto& registry = owner.globals.variables;
    if (index < 0 || index >= registry.count) throw sh::MaterialAllocationFailure();
    return registry.entries[index];
}

bool intervalValue(GameShaderMaterialServices& owner, Element& e, const sh::MaterialDynamicBinding& binding,
                   sh::ShaderVariantParameterSource source, float& value) {
    using Source = sh::ShaderVariantParameterSource;
    const bool local = source == Source::LocalInterval;
    Type type;
    const std::uint8_t* data;
    const char* name = nullptr;
    if (local) {
        type = Type(binding.type);
        data = field(e.staticValues, binding.sourceIndex, type == Type::Texture ? 8 : 4);
    } else if (source == Source::GlobalInterval || source == Source::SecondaryLocalInterval) {
        const auto& entry = global(owner, binding.sourceIndex);
        type = entry.type;
        data = reinterpret_cast<const std::uint8_t*>(entry.value);
        name = text(entry.name);
    } else {
        value = 0;
        return true;
    }
    switch (type) {
    case Type::Integer:
        value = float(load<int>(data));
        return true;
    case Type::Real:
        value = load<float>(data);
        return true;
    case Type::Texture:
        value = load<int>(data) != -1 && load<std::uint32_t>(data + 4) != 0 ? 1.0f : 0.0f;
        return true;
    default: {
        auto& d = owner.foundation.Diagnostics();
        d.SetContext(elementSource, local ? 0x1c7 : 0x1e3);
        if (local)
            d.FatalWithShutdown("[ERROR] illegal variable type! (type=%d name=?]", int(type));
        else
            d.FatalWithShutdown("[ERROR] illegal variable type! (type=%d name=%s)", int(type), name);
        return false;
    }
    }
}

int selectGroup(GameShaderMaterialServices& owner, Element& e) {
    auto& program = e.code->variants;
    if (!program.codes.storage.count) return 0;
    if (!e.variantState) throw sh::MaterialAllocationFailure();
    auto& p = owner.profiling;
    p.beginTicks = __rdtsc();
    if (p.reset) {
        p.elapsed = 0;
        p.reset = 0;
    }
    p.started = 0;
    for (int i = 0; i < e.dynamicBindings.count; ++i) {
        const auto& binding = e.dynamicBindings.entries[i];
        const int index = binding.parameterIndex;
        auto& state = *e.variantState;
        if (index < 0 || index >= state.bytes.count || i >= program.parameters.storage.count)
            throw sh::MaterialAllocationFailure();
        float value;
        if (!intervalValue(owner, e, binding, program.parameters[i].source, value)) continue;
        state.bytes.data[index] =
            std::uint8_t(sh::NormalizeShaderVariantValue(owner.variants, *state.owner, index, value));
    }
    if (!p.started) {
        p.endTicks = __rdtsc();
        if (p.divisor) p.elapsed += std::int64_t(p.endTicks - p.beginTicks) / p.divisor;
        p.started = 1;
    }
    const auto* variant = sh::FindShaderVariantCode(program, e.variantState->bytes);
    ++p.selections;
    const auto id = variant ? variant->codeId : -1;
    e.cachedGroupIndex = id;
    e.selectedBlocks = id >= 0 && id < e.stateBlocks.count ? e.stateBlocks.entries[id] : nullptr;
    const auto& passes = e.code->passGroups;
    e.selectedPasses = id >= 0 && id < passes.storage.count ? passes[id] : nullptr;
    return id;
}

struct CaptureBuffer {
    ScoreNativeTable<std::uint8_t>& values;

    std::uint8_t* reserve(int bytes) {
        const auto start = values.count;
        if (start < 0 || bytes < 0 || start > INT32_MAX - 63 - bytes) throw sh::MaterialAllocationFailure();
        const int size = start + bytes;
        if (size > values.capacity) ResizeGameShaderTable(values, (size + 63) & ~63);
        values.count = size;
        return values.entries + start;
    }
    void append(const void* input, int size) { std::memcpy(reserve(size), input, size); }
    void vertexParameters(GameShaderMaterialServices& owner, Element& e, int first) {
        auto* driver = owner.driver;
        const auto* caps = dx9::Methods(*driver).GetDriverCapabilities(driver);
        const int maximum = (std::min)(int(caps->maxVertexShaderConstants), 256);
        if (first < 0 || first > maximum) {
            auto& d = owner.foundation.Diagnostics();
            d.SetContext(elementSource, 0x24a);
            d.FatalWithShutdown("shader '%s' arrayStartIndex is %d, but only %d VPR constants is supported",
                                e.shaderName.characters ? e.shaderName.characters : "", first, maximum);
            return;
        }
        const int available = maximum - first;
        const auto* parameters = e.vertexParameters;
        const int count = parameters ? (std::min)(parameters->count, available) : 0;
        if (count < 0) throw sh::MaterialAllocationFailure();
        // Override offsets include the entire register bank even if only
        // part of it is uploaded. The count excludes the unused tail.
        auto* output = reserve(4 + 16 * available);
        store(output, count);
        if (count) std::memcpy(output + 4, parameters->entries, 16 * count);
        if (available > count) std::memset(output + 4 + 16 * count, 0, 16 * (available - count));
    }
};

void captureValues(GameShaderMaterialServices& owner, Element& e, Capture& captured) {
    const auto& commands = e.selectedPasses->captureCommands;
    captured.values.count = 0;
    CaptureBuffer buffer{captured.values};
    for (int i = 0; i < commands.storage.count;) {
        const auto opcode = Op(commands[i++]);
        if (i == commands.storage.count) throw sh::MaterialAllocationFailure();
        const auto operand = commands[i++];
        switch (opcode) {
        case Op::GetInteger:
        case Op::GetReal:
        case Op::GetTexture:
        case Op::GetLocalReal:
            buffer.append(field(e.staticValues, operand, 4), 4);
            break;
        case Op::GetVector:
        case Op::GetLocalVector:
            buffer.append(field(e.staticValues, operand, 16), 16);
            break;
        case Op::GetGlobalInteger:
        case Op::GetGlobalReal:
            buffer.append(global(owner, operand).value, 4);
            break;
        case Op::GetGlobalTexture:
            buffer.append(global(owner, operand).value + 1, 4);
            break;
        case Op::GetGlobalVector:
            buffer.append(global(owner, operand).value, 16);
            break;
        case Op::VertexArray:
            buffer.vertexParameters(owner, e, operand);
            break;
        default:
            invalidInstruction(owner, true, int(opcode), i - 1);
            break;
        }
    }
}

void sampleConstants(GameShaderMaterialServices& owner, Element& e, int destination, Texture* texture) {
    if (!texture || texture->methods->Kind(texture) != 0) return;
    dx9::TextureLevelInfo info{};
    if (!texture->methods->GetInformation(texture, &info, 0)) driverError(owner, 0x60e);
    const auto w = std::int16_t(info.width), h = std::int16_t(info.height);
    const float x = float(1.0 / w), y = float(1.0 / h);
    const float parameters[] = {x, 0, 0, 0, 0, y, 0, 0, x, y, 0, 0, float(w), float(h), 255, -128};
    std::memcpy(field(e.dynamicValues, destination, sizeof(parameters)), parameters, sizeof(parameters));
}

// When the pass and its captured values are unchanged only resolver-backed
// textures need updating. The other instructions keep their previous results.
void refreshTextures(GameShaderMaterialServices& owner, Element& e, const DrawCommands& commands) {
    int cursor = 0;
    const auto operand = [&]() {
        if (cursor >= commands.storage.count) throw sh::MaterialAllocationFailure();
        return int(commands[cursor++]);
    };
    const auto skip = [&](int count) {
        if (count < 0 || count > commands.storage.count - cursor) throw sh::MaterialAllocationFailure();
        cursor += count;
    };
    while (cursor < commands.storage.count) {
        const auto opcode = Op(operand());
        switch (opcode) {
        case Op::GetTexture: {
            const int to = operand(), from = operand();
            Texture* resolved = nullptr;
            if (from == e.code->flagsByteOffset) {
                const auto token = load<std::int16_t>(field(e.staticValues, from, 2));
                resolved = sh::ResolveShaderTextureParameter(owner.script, token);
            }
            store(field(e.dynamicValues, to, 4), resolved);
            break;
        }
        case Op::GetGlobalTexture: {
            const int to = operand();
            skip(1);
            store(field(e.dynamicValues, to, 4), std::uint32_t(0));
            break;
        }
        case Op::Texture:
        case Op::SampleConstants: {
            const int target = operand(), offset = operand();
            auto* texture = load<Texture*>(field(e.dynamicValues, offset, 4));
            if (opcode == Op::SampleConstants)
                sampleConstants(owner, e, target, texture);
            else if (texture) {
                refreshDriver(owner);
                auto* driver = owner.script.driver;
                driver->methods->SetTexture(driver, target, texture);
            }
            break;
        }
        case Op::DisableSeparateAlphaBlend:
        case Op::DisableAlphaBlend:
            break;
        case Op::AlphaTest:
        case Op::Cull:
        case Op::FogColor:
        case Op::FogMode:
        case Op::FogDensity:
        case Op::NegateReal:
        case Op::NegateVector:
        case Op::WorldViewProjection:
        case Op::LocalViewX:
        case Op::LocalViewY:
        case Op::LocalViewZ:
        case Op::LocalViewPosition:
        case Op::WorldX:
        case Op::WorldY:
        case Op::WorldZ:
        case Op::WorldPosition:
        case Op::SlopeDepthBias:
        case Op::DepthBias:
        case Op::DepthWrite:
        case Op::AlphaFunction:
        case Op::ColorWrite:
        case Op::DepthTest:
        case Op::TextureFactor:
            skip(1);
            break;
        case Op::SeparateAlphaBlend:
        case Op::AlphaBlend:
        case Op::PixelConstant:
        case Op::GetInteger:
        case Op::GetReal:
        case Op::GetVector:
        case Op::GetGlobalInteger:
        case Op::GetGlobalReal:
        case Op::GetGlobalVector:
        case Op::SetLocalReal:
        case Op::SetLocalVector:
        case Op::GetLocalReal:
        case Op::GetLocalVector:
        case Op::HalfInverseTextureSize:
        case Op::ImmediateInteger:
        case Op::ImmediateReal:
        case Op::TextureProjection:
        case Op::VertexConstant:
        case Op::VertexArray:
        case Op::TextureColorOperation:
        case Op::TextureColorArgument1:
        case Op::TextureColorArgument2:
        case Op::TextureAlphaOperation:
        case Op::TextureAlphaArgument1:
        case Op::TextureAlphaArgument2:
            skip(2);
            break;
        case Op::AddReal:
        case Op::SubtractReal:
        case Op::MultiplyReal:
        case Op::DivideReal:
        case Op::AddVector:
        case Op::SubtractVector:
        case Op::MultiplyVector:
        case Op::DivideVector:
        case Op::GetChannel:
            skip(3);
            break;
        case Op::CallFunction:
            skip(2);
            skip(operand());
            break;
        case Op::ImmediateVector:
        case Op::MakeVector:
            skip(5);
            break;
        case Op::Stencil:
            skip(6);
            break;
        default:
            invalidInstruction(owner, false, int(opcode), cursor);
            break;
        }
    }
}

void execute(GameShaderMaterialServices& owner, Element& e, DrawCommands& commands, Capture* captured) {
    refreshDriver(owner);
    sh::ConnectShaderGlobalValues(owner.globals, owner.script);
    sh::CountRenderElementCaptured(owner.renderCache);
    sh::ShaderScriptWords words{commands.storage.capacity, commands.storage.count,
                                reinterpret_cast<std::uint32_t*>(commands.storage.data), commands.allocator};
    sh::ShaderScriptBytes bytes{};
    if (captured) {
        const auto& v = captured->values;
        bytes = {v.capacity, v.count, v.entries, v.allocator};
    }
    // The interpreter uses borrowed views of exactly the same fields as the
    // state-block executor. Writes to its upload flag are visible on later passes.
    static_assert(sizeof(sh::ShaderScriptElement) == sizeof(Element));
    static_assert(offsetof(sh::ShaderScriptElement, overrides) == offsetof(Element, selectedPasses));
    static_assert(offsetof(sh::ShaderScriptElement, staticValues) == offsetof(Element, staticValues) + 8);
    sh::ExecuteShaderScript(owner.script, reinterpret_cast<sh::ShaderScriptElement&>(e), words, 1,
                            captured ? &bytes : nullptr);
}

void render(Element& e, int firstVertex, int vertexCount, int firstFace, int faceCount, bool changed,
            bool dynamicChanged, Capture* captured) {
    if (!e.selectedBlocks || !e.selectedPasses) return;
    auto& owner = services();
    e.vertexParametersUploaded = 0;
    owner.script.inverseWorldViewValid = owner.script.worldValid = 0;
    if (!captured && GameRenderCacheEnabled()) {
        refreshDriver(owner);
        sh::SetShaderBindingsActive(owner.matrices, 1);
    }
    for (int i = 0; i < e.selectedBlocks->count; ++i) {
        refreshDriver(owner);
        const auto block = sh::GetShaderStateBlock(owner.stateBlocks, e.selectedBlocks->entries[i]);
        if (captured) {
            refreshDriver(owner);
            if (sh::ApplyCachedShaderStateBlock(owner.matrices, block)) changed = true;
        } else {
            auto* d = owner.driver;
            dx9::Methods(*d).ApplyStateBlock(d, block);
        }
        auto& passes = e.selectedPasses->passes;
        if (i >= passes.storage.count) throw sh::MaterialAllocationFailure();
        auto& commands = passes[i].state.drawCommands;
        if (changed)
            execute(owner, e, commands, captured);
        else if (dynamicChanged)
            refreshTextures(owner, e, commands);

        auto* d = owner.driver;
        const auto& methods = dx9::Methods(*d);
        if (firstFace == -1) {
            if (!methods.Draw(d, 4, firstVertex, faceCount)) driverError(owner, captured ? 0x6e1 : 0x705);
        } else if (!methods.DrawIndexed(d, 4, firstVertex, vertexCount, firstFace, faceCount)) {
            if (captured)
                methods.GetDriverDiagnostic(d);
            else
                driverError(owner, 0x709);
        }
    }
}
} // namespace

std::uint32_t __fastcall capture(Element* element, void*, Capture* out) {
    auto& owner = services();
    out->groupIndex = selectGroup(owner, *element);
    out->selectedBlocks = element->selectedBlocks;
    out->selectedPasses = element->selectedPasses;
    out->forceState = element->vertexParameters != nullptr;
    if (!out->selectedBlocks || !out->selectedPasses) return 0;
    element->vertexParametersUploaded = 0;
    captureValues(owner, *element, *out);
    return 1;
}
void __fastcall drawCaptured(Element* element, void*, int firstVertex, int vertexCount, int firstFace,
                             int faceCount, std::uint8_t changed, std::uint32_t dynamicChanged,
                             Capture* captured) {
    element->selectedBlocks = captured->selectedBlocks;
    element->selectedPasses = captured->selectedPasses;
    render(*element, firstVertex, vertexCount, firstFace, faceCount, changed != 0,
           std::uint8_t(dynamicChanged) != 0, captured);
}
void __fastcall drawImmediate(Element* element, void*, int firstVertex, int vertexCount, int firstFace,
                              int faceCount) {
    selectGroup(services(), *element);
    render(*element, firstVertex, vertexCount, firstFace, faceCount, true, false, nullptr);
}
} // namespace material
} // namespace lrc::game
