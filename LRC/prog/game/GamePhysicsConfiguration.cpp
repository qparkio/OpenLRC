#include "GamePhysicsConfiguration.h"
#include "integration/GameIniFiles.h"
#include <cstring>
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace {
std::int32_t appendRestClass(NativePhysicalClasses& table) {
    const auto at = table.count;
    const auto required = at + 1;
    if (required > table.capacity) {
        const auto requested = table.capacity + 8 > required ? table.capacity + 8 : required;
        auto* allocator = table.allocator;
        auto* previous = table.entries;
        const bool sufficient = allocator->methods->hasCapacity(allocator, previous,
            static_cast<std::uint32_t>(requested) * 0x14u); //0048dc41/0048de34,+1c
        const auto bytes = allocator->methods->blockSize(allocator, previous); //+08, both branches
        if (sufficient) {
            //+1c is a bool, not an allocation pointer. Preserve the actual
            //previous block; the source's AL->entries branch would write1.
            if (!previous || bytes / 0x14u < static_cast<std::uint32_t>(required))
                throw std::bad_alloc();
            table.entries = previous;
            table.capacity = static_cast<std::int32_t>(bytes / 0x14u);
            table.count = required;
        } else {
            const auto inserted = lrc_score_host::insertArray(
                reinterpret_cast<void**>(&table.entries), &table.capacity, &table.count,
                allocator, at, 1, 0x14, nullptr, 8); //0048df78/0048dfaf->00796d70
            //The original negative return continues into an invalid record.
            //Keep the real allocator failure visible at the host boundary.
            if (inserted < 0) throw std::bad_alloc();
        }
    } else {
        table.count = required;
    }
    table.entries[at].name = nullptr; //the remaining four words are filled below
    return at;
}

float storeNegatedReal(double value) {
    float result;
    __asm {
        fld value
        fchs
        fstp result
    }
    return result;
}
float derivedFallEpsilon(float gravityY, std::int32_t configured) {
    float result;
    __asm {
        fld gravityY
        fabs
        fild configured
        fmulp st(1), st(0)
        fsqrt
        fstp result
    }
    return result;
}
const char* cloneName(const char* name, NativeScoreAllocator& allocator) {
    const auto bytes = std::strlen(name) + 1;
    auto* result = static_cast<char*>(allocator.methods->allocate(&allocator,
        static_cast<std::uint32_t>(bytes))); //007a7e74, ECXname/EDX009b6a2c
    if (result) std::memcpy(result, name, bytes);
    return result;
}
void loadRestClass(foundation::IniReader& reader, NativePhysicalClassRecord& record,
    const char* name, float gravityY, NativeScoreAllocator& nameAllocator) {
    record.linearSpeedSquaredThreshold = static_cast<float>(ScoreIniReal(reader, "rest_vel_lin", 0.1f));
    record.angularSpeedSquaredThreshold = static_cast<float>(ScoreIniReal(reader, "rest_vel_ang", 0.9f));
    record.settlingSteps = reader.GetInt("rest_min_dt_cnt", 1000);
    const float fallEpsilon = derivedFallEpsilon(gravityY, reader.GetInt("falleps", 0));
    std::memcpy(&record.unknown0c, &fallEpsilon, 4); //+0c is the stored float result
    record.name = cloneName(name, nameAllocator);
}
}

void ReleasePhysicalWorldClasses(NativePhysicalClasses& classes, NativeScoreAllocator& names) {
    for (std::int32_t index = 0; index < classes.count; ++index) {
        if (const auto* name = classes.entries[index].name)
            names.methods->release(&names, const_cast<char*>(name)); //0048dbf3/0048a4fa
        classes.entries[index].name = nullptr;
    }
    classes.release(); //0048dc16, captured Tab allocator; header made idempotent
}
void LoadPhysicalWorldConfiguration(foundation::IniReader& reader,
    NativePhysicsConfigurationState state, NativeScoreAllocator& names) {
    if (!state.classes.allocator)
        throw std::logic_error("Physical class Tab requires its original score allocator before0048dbbc");
    ReleasePhysicalWorldClasses(state.classes, names);
    const auto first = appendRestClass(state.classes);
    reader.SelectSection("common");
    state.physicalMode = reader.GetInt("iter", 4);
    state.substepCount = reader.GetInt("dtdiv", 1);
    state.gravity.y = storeNegatedReal(ScoreIniReal(reader, "gravity", 9.8f));
    state.cellSize = static_cast<float>(ScoreIniReal(reader, "ipo_grid_leaf_sz", 10.0f));
    reader.SelectSection("rest");
    loadRestClass(reader, state.classes.entries[first], "common", state.gravity.y, names);
    //The prefix comparison is the original case-sensitive strncmp(...,5),
    //even though the existing INI section lookup folds ASCII case.
    for (const auto& section : reader.Sections()) {
        if (std::strncmp(section.name.c_str(), "rest_", 5)) continue;
        reader.SelectSection(section.name.c_str());
        const auto index = appendRestClass(state.classes);
        loadRestClass(reader, state.classes.entries[index], section.name.c_str() + 5,
            state.gravity.y, names);
    }
}
}
