#include "ScoreGameplayContext.h"
#include "scoremods.h"
#include "integration/GameFoundationBridge.h"
#include <stdexcept>
#include <cstring>
#include <cstdarg>

namespace lrc::game {
namespace {
ScoreGameplayContext* active = nullptr;
struct TemporaryNativeString {
    NativeScoreString string{0, 0, nullptr, lrc_score_host::stringAllocator};
    ~TemporaryNativeString() {
        if (string.characters)
            string.allocator->methods->release(string.allocator, string.characters);
    }
};
}

ScoreGameplayContext::ScoreGameplayContext(ScoreParameters& p, GamePlayerParameters& pp,
    std::uint8_t& playerParametersInitialized,
    NativeScoreRaceRegistry& r, ScoreScriptBridge& s, ScoreHudTable& h,
    ScoreTelemetryServices& t, ScoreCollisionServices& c, ScoreRoadGeometry& road, gui::ScreenLog& log,
    GameLocalizationBridge& strings, ScoreAwardScratch& scratch) noexcept
    : parameters(p), playerParameters(pp), playerParametersInitialized(playerParametersInitialized),
      races(r), scripts(s), hud(h), telemetry(t), collisions(c),
      roads(road), screenLog(log), localization(strings), awardScratch(scratch) {}

ScoreGameplayContext::~ScoreGameplayContext() { Deactivate(); }

void ScoreGameplayContext::Activate() {
    if (active && active != this) throw std::logic_error("LRC score context already active");
    active = this;
}

void ScoreGameplayContext::Deactivate() noexcept { if (active == this) active = nullptr; }

ScoreGameplayContext& ScoreGameplayContext::Required() {
    if (!active) throw std::logic_error("LRC score owner services have not been connected");
    return *active;
}

bool ScoreGameplayContext::Suppressed(const ScoreModifier& modifier) const {
    return ModifierScoreSuppressed(modifier, races, parameters, playerParameters);
}

void ScoreGameplayContext::RecordTrick(const ScoreModifier& modifier, std::int32_t trick) {
    const std::int32_t payload[2]{trick, telemetry.VehicleIndex(modifier.owner->vehicle)};
    telemetry.Emit(0x6b697274u, payload, sizeof(payload)); // 'trik'
}

void ScoreGameplayContext::ShowTrick(const ScoreModifier& modifier, std::int32_t channel,
    float raw, std::int32_t count, ScoreHudCallback callback, void* context) {
    const float displayed = ModifierDisplayScore(modifier, channel, raw, races, parameters);
    hud.append(scripts, modifier.hudTrickId, displayed, count, callback, context);
}

void ScoreGameplayContext::InitializePresentation(ScoreModifier& modifier, const char* name,
                                                 bool selectSpecialRace) {
    modifier.hudTrickId = scripts.ResolveHudTrickId(name);
    if (selectSpecialRace) SelectSpecialRace(modifier);
    InitializeToken(modifier, name);
}

void ScoreGameplayContext::InitializeToken(ScoreModifier& modifier, const char* name) {
    TemporaryNativeString text;
    const auto argument = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(name));
    lrc_score_host::formatString(&text.string, 64, "trick@%s", &argument);
    modifier.trickToken = reinterpret_cast<std::uintptr_t>(
        text.string.characters && text.string.count > 0 ? text.string.characters : "");
    // Native constructors release this local String after storing +40. The
    // resulting token is not an owning string and must not be dereferenced.
}

void ScoreGameplayContext::SelectSpecialRace(ScoreModifier& modifier) {
    const auto* race = races.getCurrentRace();
    if (!race || race->modifierName.count <= 1) return;
    const auto* name = race->modifierName.characters && race->modifierName.count > 0
        ? race->modifierName.characters : "";
    if (_stricmp(modifier.methods->name(&modifier), name) == 0) modifier.specialRace = 1;
}

void ScoreGameplayContext::AddDebugText(const char* text, ScoreDebugCallback callback,
                                      void* context, std::uint32_t color) {
    screenLog.Append(text, static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(callback)),
                     static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(context)), color);
}

void __cdecl ScoreGameplayContext::FormatDebugText(gui::ScreenLogEntry& entry, const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    try {
        GameFoundationBridge::Required().FormatScreenLogText(entry, format,
            {reinterpret_cast<const unsigned char*>(arguments)});
    } catch (...) {
        va_end(arguments);
        throw;
    }
    va_end(arguments);
}

void __cdecl ScoreGameplayContext::AddFormattedDebug(std::int32_t maximum, const char* format, ...) {
    TemporaryNativeString text;
    va_list arguments;
    va_start(arguments, format);
    try {
        lrc_score_host::formatString(&text.string, maximum, format,
                                    reinterpret_cast<const std::int32_t*>(arguments));
        AddDebugText(text.string.characters && text.string.count > 0 ? text.string.characters : "",
                     nullptr, nullptr);
    } catch (...) {
        va_end(arguments);
        throw;
    }
    va_end(arguments);
}
}
