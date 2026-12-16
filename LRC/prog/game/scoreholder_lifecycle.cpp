#include "scoreholder_native.h"
#include "GamePlayerCar.h"

#include <cstdio>
#include <cstring>

namespace {
// Three original spellings at pointer table 008fbe20. The double-g alias is
// separate in 004df710; correcting the spelling would change prefix matching.
constexpr const char* channelNames[] = {"sport", "agressive", "extreme"};

class ProfileKey {
public:
    ProfileKey(const char* format, std::int32_t channel)
        : string_{0, 0, nullptr, lrc_score_host::stringAllocator} {
        auto* allocator = string_.allocator;
        auto* storage = static_cast<char*>(
            allocator->methods->reallocate(allocator, string_.characters, 1));
        const auto capacity = allocator->methods->blockSize(allocator, storage);
        if (storage) {
            string_.capacity = static_cast<std::int32_t>(capacity);
            string_.count = 1;
            string_.characters = storage;
            storage[0] = '\0';
            try {
                lrc_score_host::formatString(&string_, 16, format, &channel);
            } catch (...) {
                if (string_.characters)
                    allocator->methods->release(allocator, string_.characters);
                throw;
            }
        }
    }

    ~ProfileKey() {
        if (string_.characters)
            string_.allocator->methods->release(string_.allocator, string_.characters);
    }

    ProfileKey(const ProfileKey&) = delete;
    ProfileKey& operator=(const ProfileKey&) = delete;

    const char* c_str() const {
        return string_.characters && string_.count > 0 ? string_.characters : "";
    }

private:
    NativeScoreString string_;
};

// Native profile levels are real-valued parameters. FILD/FSTP preserves the
// x87 rounding mode on save; loading forces truncation for FISTP and restores
// the caller's control word. In particular this avoids an undefined C++ cast
// for NaN or an out-of-range float.
float levelToReal(std::int32_t level) {
    float value;
    __asm {
        fild dword ptr level
        fstp dword ptr value
    }
    return value;
}

std::int32_t realToLevel(float value) {
    std::uint16_t savedControl;
    std::uint16_t truncateControl;
    std::int32_t level;
    __asm fnstcw savedControl
    truncateControl = static_cast<std::uint16_t>(savedControl | 0x0c00);
    __asm {
        fld dword ptr value
        fldcw truncateControl
        fistp dword ptr level
        fldcw savedControl
    }
    return level;
}

void appendLevel(ScoreLevelTable& table, const ScoreLevel& entry) {
    if (table.count + 1 <= table.capacity) {
        table.entries[table.count++] = entry;
        return;
    }

    // Original Tab<ScoreLevel> grows in multiples of 32 records; its real
    // capacity is then obtained from the allocator's reported block size.
    const auto requestedCapacity = ((table.count + 32) / 32) * 32;
    auto* allocator = static_cast<NativeScoreAllocator*>(table.allocator);
    auto* storage = static_cast<ScoreLevel*>(allocator->methods->reallocate(
        allocator, table.entries, static_cast<std::uint32_t>(requestedCapacity) * 8));
    const auto bytes = allocator->methods->blockSize(allocator, storage);
    if (storage) {
        table.capacity = static_cast<std::int32_t>(bytes >> 3);
        table.entries = storage;
        table.entries[table.count++] = entry;
    } else {
        lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
            &table.capacity, &table.count, allocator, table.count, 1, 8, &entry, 32);
    }
}

void installDefaultLevel(ScoreLevelTable& table) {
    if (table.capacity < 1) {
        auto* allocator = static_cast<NativeScoreAllocator*>(table.allocator);
        auto* storage = static_cast<ScoreLevel*>(
            allocator->methods->reallocate(allocator, table.entries, 8));
        const auto bytes = allocator->methods->blockSize(allocator, storage);
        if (storage) {
            table.capacity = static_cast<std::int32_t>(bytes >> 3);
            table.count = 1;
            table.entries = storage;
        }
    } else {
        table.count = 1;
    }
    // The original has no further allocation-failure guard on this path.
    table.entries[0].threshold = 0.0f;
    table.entries[0].coefficient = 10.0f;
}
}

ScoreHolder* ScoreHolder::initialize() {
    levels.entries = nullptr;
    levels.count = 0;
    levels.capacity = 0;
    levels.allocator = lrc_score_host::scoreAllocator;
    try {
        reset();
        loadScaleTable();
    } catch (...) {
        if (levels.entries) {
            auto* allocator = static_cast<NativeScoreAllocator*>(levels.allocator);
            allocator->methods->release(allocator, levels.entries);
        }
        throw;
    }
    active = 0;
    suspended = 0;
    return this;
}

void ScoreHolder::loadScaleTable() {
    auto* file = lrc_score_host::openFile(lrc_score_players::scoreTablePath, 1);
    if (!file) {
        installDefaultLevel(levels);
        return;
    }

    const auto length = lrc_score_host::fileSize(file);
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* text = static_cast<char*>(allocator->methods->allocate(
        allocator, static_cast<std::uint32_t>(length) + 1));
    lrc_score_host::readFile(file, text, length);
    text[length] = '\0';

    std::int32_t offset = 0;
    if (text[0] == ';') {
        offset = 1;
        while (text[offset] != '\n' && offset < length)
            ++offset;
    }
    ++offset; // also skips byte zero when the file has no leading comment

    // These temporaries intentionally match the original scanf destinations:
    // only result > 0 is required. A malformed partial row is not replaced by
    // a new validation rule or a default table; valid input is two floats.
    ScoreLevel entry;
    std::int32_t consumed;
    while (offset < length) {
        if (std::sscanf(text + offset, "%f,%f%n", &entry.threshold,
                        &entry.coefficient, &consumed) <= 0)
            break;
        offset += consumed;
        appendLevel(levels, entry);
    }

    lrc_score_host::releaseAnyMemory(text);
    lrc_score_host::closeFile(file);
}

void ScoreHolder::importEquipmentLevels(const NativeScorePlayer* player) {
    auto* car = player->getSelectedCar();
    equipmentLevels[0] = 0;
    equipmentLevels[1] = 0;
    equipmentLevels[2] = 0;
    equipmentLevels[0] += car->equipment->levels[0];
    equipmentLevels[1] += car->equipment->levels[1];
    equipmentLevels[2] += car->equipment->levels[2];
}

void ScoreHolder::saveProfile(NativeScoreProfileBlock* profile) const {
    const auto& api = lrc_score_host::profileApi;
    auto* scoreRoot = api.getOrAddBlock(profile, "Score");
    auto* values = api.getOrAddBlock(scoreRoot, "Score");
    for (std::int32_t channel = 0; channel < 3; ++channel) {
        const ProfileKey key("value%d", channel);
        api.setReal(values, key.c_str(), saved[channel]);
    }

    auto* xp = api.getOrAddBlock(scoreRoot, "XP");
    for (std::int32_t channel = 0; channel < 3; ++channel) {
        {
            const ProfileKey key("base%d", channel);
            api.setReal(xp, key.c_str(), levelToReal(baseLevels[channel]));
        }
        {
            const ProfileKey key("extra%d", channel);
            api.setReal(xp, key.c_str(), levelToReal(equipmentLevels[channel]));
        }
    }
}

void ScoreHolder::loadProfile(const NativeScoreProfileBlock* profile) {
    const auto& api = lrc_score_host::profileApi;
    auto id = api.getNameId(profile, "Score");
    const auto* scoreRoot = api.findBlock(profile, id, -1);
    reset();
    // Native code requires the outer Score block; only its two children are
    // optional. Its precondition is retained instead of silently accepting a
    // missing outer profile block as a different save format.
    id = api.getNameId(scoreRoot, "Score");
    const auto* values = api.findBlock(scoreRoot, id, -1);
    if (values) {
        for (std::int32_t channel = 0; channel < 3; ++channel) {
            const ProfileKey key("value%d", channel);
            saved[channel] = api.getReal(values, key.c_str(), 0.0f);
        }
    }

    id = api.getNameId(scoreRoot, "XP");
    const auto* xp = api.findBlock(scoreRoot, id, -1);
    if (xp) {
        for (std::int32_t channel = 0; channel < 3; ++channel) {
            {
                const ProfileKey key("base%d", channel);
                baseLevels[channel] = realToLevel(api.getReal(xp, key.c_str(), 0.0f));
            }
            {
                const ProfileKey key("extra%d", channel);
                equipmentLevels[channel] = realToLevel(api.getReal(xp, key.c_str(), 0.0f));
            }
        }
    }
}

std::int32_t __fastcall ScoreHolder::channelFromName(const char* name) {
    for (std::int32_t channel = 0; channel < 3; ++channel) {
        const char* pattern = channelNames[channel];
        const auto length = std::strlen(pattern);
        if (_strnicmp(name, pattern, length) == 0)
            return channel;
        const auto nameLength = std::strlen(name);
        if (length < nameLength &&
            _strnicmp(name + nameLength - length, pattern, length) == 0)
            return channel;
    }
    return _stricmp(name, "aggressive") == 0 ? 1 : -1;
}

void ScoreHolder::cancelSession() {
    pending[0] = 0.0f;
    pendingLevels[0] = 0;
    pending[1] = 0.0f;
    pendingLevels[1] = 0;
    pending[2] = 0.0f;
    pendingLevels[2] = 0;
    sessionScore = 0.0f;
    active = 0;
}

void ScoreHolder::beginSession() {
    pending[0] = 0.0f;
    pendingLevels[0] = 0;
    pending[1] = 0.0f;
    pendingLevels[1] = 0;
    pending[2] = 0.0f;
    pendingLevels[2] = 0;
    sessionScore = 0.0f;
    active = 1;
}

float ScoreHolder::getPendingScore(std::int32_t channel) const {
    return pending[channel];
}
