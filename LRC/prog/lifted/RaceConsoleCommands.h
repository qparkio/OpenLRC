#pragma once
#include "core/CommandDispatcher.h"
#include "game/GameAIPlayer.h"
#include "game/NativeNameString.h"
#include "game/ScoreNativeString.h"
#include <cstdlib>

namespace {
struct RaceDebugCommand {
    const char* name;
    const char* feedback;
    std::uint8_t& flag;
    bool allowExtraArguments;
};

const auto& raceDebugCommands() {
    static const RaceDebugCommand commands[] = {
        {raceText_ai_show_helpers, raceText_ai_show_helpers_d, raceFactories.get<std::uint8_t, 0x15c>(), false},
        {raceText_ai_show_pathfinding, raceText_ai_show_pathfinding_d, raceFactories.get<std::uint8_t, 0x164>(), false},
        {raceText_ai_show_markup, raceText_ai_show_markup_d, raceFactories.get<std::uint8_t, 0x160>(), true},
        {raceText_ai_show_new_road, raceText_ai_show_new_road_d, raceVinyls.get<std::uint8_t, 0x118>(), true}
    };
    return commands;
}

void __fastcall listRoadCommands(void*, void*, ScoreNativeTable<NativeScoreString>* output) {
    for (const auto& command : raceDebugCommands()) {
        ScoreLocalString name;
        lrc::game::AssignNativeName(name.value, command.name);
        if (!name.value.characters || output->append(name.value) < 0) throw std::bad_alloc();
        name.value.characters = nullptr; // The command list owns this string.
    }
}
int __fastcall runRoadCommand(void*, void*, const char* const* args, int count) {
    if (count < 1 || !args || !args[0]) return 0;
    for (const auto& command : raceDebugCommands()) {
        if (_stricmp(args[0], command.name)) continue;
        const bool supplied = command.allowExtraArguments ? count > 1 : count == 2;
        command.flag = supplied ? std::atoi(args[1]) != 0 : !command.flag;
        printRaceConsole(command.feedback, int(command.flag));
        return 1;
    }
    return 0;
}
int __fastcall raceBodyName(void*, void*, int, NativeScoreString* output) {
    lrc::game::AssignNativeName(*output, "Body");
    return 1;
}
} // namespace
