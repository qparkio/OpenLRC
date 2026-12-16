#include "GameProcessShaderMaterials.h"
#include "GameProcessFoundation.h"
#include "GameProcessShaderLibrary.h"
#include "GameNativeInverseMath.h"
#include "UserPrefs.h"
#include "include/native_shader_state.h"
#include "include/native_shader_globals.h"
#include "memory/MathCpuDispatch.h"
#include "memory/MathFloatSineCosine.h"
#include <cstring>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace sh = dagor_native::shaders;
namespace dx = dagor_native::dx9;
namespace {
dx::BufferAllocator buffer(foundation::ContainerAllocator& allocator) noexcept {
    return {allocator.context, allocator.allocate, allocator.getSize,
        allocator.reallocate, allocator.release};
}
}

struct GameProcessShaderMaterials::State {
    GameProcessFoundation& foundation;
    GameProcessShaderLibrary& library;
    ScoreNativeTable<NativeGameMaterialSource*> sourcePool{}; //009a14c0..cc
    GameMaterialSourceServices sources;
    GameMaterialDescriptionServices descriptions;
    GameShaderMaterialServices materials;
    sh::ShaderFunctionRuntime functions{}; //00934fa0/4, sole shader clock
    bool initialized = false, shuttingDown = false;
    bool poolExited = false, registryExited = false, offsetsExited = false;

    State(GameProcessFoundation& process, GameProcessShaderLibrary& shaderLibrary,
        resources::ManagedTextureManager& textures, sh::ShaderStateRuntime& states,
        sh::ShaderScriptRuntime& script, sh::ShaderMatrixRuntime& matrices,
        sh::RenderElementCache& cache, dx::InitializingDriver*& driver,
        NativeGameShaderElementProfiling profiling)
        : foundation(process), library(shaderLibrary),
          sources(process.Bridge(), sourcePool),
          descriptions(process.Bridge(), textures, shaderLibrary.Classes()),
          materials(process.Bridge(), shaderLibrary.VariantValues(),
              shaderLibrary.Names(), textures, states, shaderLibrary.Globals(),
              script, matrices, cache, driver, profiling) {}

    ~State() {
        //Borrowed ShaderScriptRuntime can outlive this process owner. Releases
        //and native process exits have already completed at this boundary.
        if (materials.script.functions == &functions)
            materials.script.functions = nullptr;
    }

    static float sineCosine(void* context, float value, bool cosine) {
        auto& state = *static_cast<State*>(context);
        auto& classification = state.foundation.MathCpuClassification();
        auto backend = math::SelectMathBackend(classification);
        if (backend == math::MathBackend::Initialize) {
            math::InitializeMathCpu(classification); //007d00f0, same009b7508
            backend = math::SelectMathBackend(classification);
        }
        std::uint32_t bits;
        std::memcpy(&bits, &value, sizeof(bits));
        const bool simd = backend == math::MathBackend::Simd;
        if (cosine) //007abc50 ->007ac6d8 or007ac85c
            bits = simd ? math::CosFloatSimd(bits) : math::CosFloatBaseline(bits);
        else //007abc78 ->007acaf4 or007acc70
            bits = simd ? math::SinFloatSimd(bits) : math::SinFloatBaseline(bits);
        std::memcpy(&value, &bits, sizeof(value));
        return value;
    }
    static float sine(void* context, float value) { return sineCosine(context, value, false); }
    static float cosine(void* context, float value) { return sineCosine(context, value, true); }
    static float power(void* context, float base, float exponent) {
        auto& state = *static_cast<State*>(context);
        //The existing original powf adapter reaches009b7508 through the
        //native preference service. Reject its independent fallback cell;
        //MenuGame must have published the genuine shared Foundation state.
        if (&UserPreferenceServices::Required().mathCpuClassification !=
            &state.foundation.MathCpuClassification())
            throw std::logic_error("Native shader powf requires UserPrefs bound to the canonical Foundation CPU classification");
        return NativeGamePowFloat007abf20(base, exponent);
    }

    static void exitSourcePool(void* context) {
        auto& state = *static_cast<State*>(context);
        if (state.poolExited) return;
        state.poolExited = true;
        //0069890c frees only the captured array. It does not manufacture
        //additional references or destroy sources still held by callers.
        auto& table = state.sourcePool;
        if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
    }
    static dx::BufferAllocator stateAllocator(void* context) {
        auto& state = *static_cast<State*>(context);
        auto& bridge = state.foundation.Bridge();
        return buffer(bridge.CapturedAllocator(bridge.RequiredScoreAllocator()));
    }
    static void exitStateRegistry(void* context) {
        auto& state = *static_cast<State*>(context);
        if (state.registryExited) return;
        state.registryExited = true;
        sh::FinalizeShaderStateRegistry(state.materials.stateBlocks); //00678198
    }
    static void registerStateFinalizer(void* context, sh::ShaderStateRuntime*) {
        auto& state = *static_cast<State*>(context);
        const auto exits = state.foundation.Exits();
        exits.add(exits.context, &State::exitStateRegistry, &state);
    }
    static void exitFunctionOffsets(void* context) {
        auto& state = *static_cast<State*>(context);
        if (state.offsetsExited) return;
        state.offsetsExited = true;
        sh::FinalizeShaderFunctionOffsets(state.materials.script); //00666180
    }
    static void registerOffsetFinalizer(void* context, sh::ShaderScriptRuntime*) {
        auto& state = *static_cast<State*>(context);
        const auto exits = state.foundation.Exits();
        exits.add(exits.context, &State::exitFunctionOffsets, &state);
    }
    void requireConstruction() const {
        if (!initialized || shuttingDown || poolExited || registryExited)
            throw std::logic_error("Native ShaderMaterial construction is unavailable before activation or after shutdown");
        if (!library.Loaded())
            throw std::logic_error("Native ShaderMaterial requires the genuine loaded shader-class library");
    }
};

GameProcessShaderMaterials::GameProcessShaderMaterials(GameProcessFoundation& foundation,
    GameProcessShaderLibrary& library, resources::ManagedTextureManager& textures,
    sh::ShaderStateRuntime& states, sh::ShaderScriptRuntime& script,
    sh::ShaderMatrixRuntime& matrices, sh::RenderElementCache& cache,
    dx::InitializingDriver*& driver, NativeGameShaderElementProfiling profiling)
    : state_(std::make_unique<State>(foundation, library, textures, states,
          script, matrices, cache, driver, profiling)) {}
GameProcessShaderMaterials::~GameProcessShaderMaterials() = default;
void GameProcessShaderMaterials::Activate() {
    auto& state = *state_;
    if (state.poolExited || state.registryExited || state.offsetsExited)
        throw std::logic_error("Cannot reactivate native shader materials after process exits");
    if (state.materials.script.functions && state.materials.script.functions != &state.functions)
        throw std::logic_error("Native shader script already has a different ShaderFunctionRuntime owner");
    state.sources.Activate();
    state.descriptions.Activate();
    state.materials.Activate();
    if (state.initialized) return;
    //0069888c..b4: the single source cache captures Score007a7e44 and
    //registers its original array-only cleanup0069890c.
    state.sourcePool.initialize(state.foundation.Bridge().RequiredScoreAllocator());
    const auto exits = state.foundation.Exits();
    exits.add(exits.context, &State::exitSourcePool, &state);

    //Main/Video and ShaderLibrary already share this exact runtime. Initialize
    //its block table only when the CRT slice00678158 has not been composed.
    //Do not reset or own a second registry when another host initialized it.
    auto& blocks = state.materials.stateBlocks.blocks;
    if (!blocks.allocator.allocate && !blocks.allocator.release) {
        if (blocks.entries || blocks.count || blocks.capacity)
            throw std::logic_error("Native shader-state registry has storage without its captured allocator");
        sh::InitializeShaderStateRegistry(state.materials.stateBlocks,
            {&state, &State::stateAllocator, &State::registerStateFinalizer});
    } else if (!blocks.allocator.allocate || !blocks.allocator.release ||
               !blocks.allocator.reallocate || !blocks.allocator.getSize) {
        throw std::logic_error("Native shader-state registry allocator is incomplete");
    }
    auto& script = state.materials.script;
    if (!script.generalAllocator.allocate)
        script.generalAllocator = buffer(state.foundation.ScoreBackend());
    if (!script.argumentAllocator.allocate)
        script.argumentAllocator = buffer(state.foundation.DefaultBackend());
    if (!script.registerOffsetFinalizer) {
        script.finalizerContext = &state;
        script.registerOffsetFinalizer = &State::registerOffsetFinalizer;
    }
    state.functions.math = {&state, &State::sine, &State::cosine, &State::power};
    script.functions = &state.functions;
    //The optional custom texture resolver00934fc4 retains its original null
    //default. It is distinct from the managed textures acquired by elements.
    sh::ConnectShaderGlobalValues(state.materials.globals, script);
    InitializeGameShaderElementProfiling(); //0066a544, genuine relocated cells
    state.initialized = true;
}
void GameProcessShaderMaterials::Shutdown() noexcept { state_->shuttingDown = true; }
GameShaderMaterialServices& GameProcessShaderMaterials::Materials() noexcept { return state_->materials; }
GameMaterialDescriptionServices& GameProcessShaderMaterials::Descriptions() noexcept { return state_->descriptions; }
GameMaterialSourceServices& GameProcessShaderMaterials::Sources() noexcept { return state_->sources; }
sh::ShaderFunctionRuntime& GameProcessShaderMaterials::Functions() noexcept { return state_->functions; }
ScoreNativeTable<NativeGameMaterialSource*>& GameProcessShaderMaterials::SourcePool() {
    if (!state_->initialized || state_->poolExited)
        throw std::logic_error("Native material source pool is unavailable before activation or after process exits");
    return state_->sourcePool;
}
NativeGameShaderMaterial* GameProcessShaderMaterials::Construct(const sh::MaterialDescription& description) {
    state_->requireConstruction();
    if (!description.shader)
        throw std::logic_error("Native ShaderMaterial requires a genuine shader-class descriptor");
    auto* allocator = state_->foundation.Bridge().ScoreAllocator();
    void* memory = allocator->methods->allocate(allocator, sizeof(NativeGameShaderMaterial));
    if (!memory) throw std::bad_alloc();
    try {
        return ConstructGameShaderMaterialAt(memory, nullptr, &description); //00650ef4
    } catch (...) {
        //The constructor's genuine FH3 actions release its already-constructed
        //members. The external new-expression owner releases the reservation.
        state_->foundation.Bridge().ReleaseAnyMemory(memory);
        throw;
    }
}
NativeGameShaderElement* GameProcessShaderMaterials::AcquireElement(NativeGameShaderMaterial* material,
    const NativeGameMaterialOverrides* overrides, const void* unused,
    NativeGameMaterialElementProgress* progress) {
    state_->requireConstruction();
    if (!material) throw std::invalid_argument("Cannot acquire a native element from a null material");
    return AcquireGameShaderMaterialElement(material, nullptr, overrides, unused, progress);
}
}
