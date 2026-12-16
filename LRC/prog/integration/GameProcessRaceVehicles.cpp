#include "GameProcessRaceVehicles.h"
#include <cstring>
#include <new>

namespace lrc::game {
void LoadNativeRacePlacements(NativeVehiclePlacementRegistry& registry,
    const foundation::DataBlock& block) {
    //00504123..0050412f: an entirely empty document leaves previous placement
    //records intact. A nonempty document first clears every existing record.
    if (!block.ParamCount()) return;
    auto& table = registry.placements;
    for (std::int32_t at = 0; at < table.count; ++at) {
        std::memset(&table.entries[at], 0, 0x48);
        table.entries[at].enabled = 0; //native padding+49..4b is untouched
    }

    std::int32_t used = 0;
    for (std::int32_t at = 0; at < block.ParamCount(); ++at) {
        if (block.GetParamType(at) != foundation::ParamType::Matrix) continue;
        //00681fd8+00680a04 and nativeCRT007bee4d(strnicmp), length3.
        if (::_strnicmp(block.ParamName(at), "car", 3) != 0) continue;

        const auto oldCount = table.count;
        if (used >= oldCount) {
            const auto required = used + 1;
            if (table.capacity < required) {
                auto* allocator = table.allocator;
                auto* replacement = static_cast<NativeVehiclePlacement*>(
                    allocator->methods->reallocate(allocator, table.entries,
                        required * sizeof(NativeVehiclePlacement)));
                const auto bytes = allocator->methods->blockSize(allocator, replacement);
                //The original's failed-reallocation branch retains the old
                //header then writes beyond it. Preserve the header and report
                //allocation failure in the host instead of corrupting it.
                if (!replacement) throw std::bad_alloc();
                table.capacity = bytes / sizeof(NativeVehiclePlacement);
                table.count = required;
                table.entries = replacement;
            } else table.count = required;
            for (auto added = oldCount; added < table.count; ++added)
                table.entries[added].enabled = 0; //005043ad, no other initialization
        }

        auto& placement = table.entries[used];
        placement.enabled = 1; //0050424c precedes matrix retrieval
        const auto transform = block.GetMatrix(at); //00687278
        std::memcpy(placement.transform.columns, transform.m, sizeof(transform.m));
        //These are bit copies of matrix column2 and column3, not a derived
        //orientation or a sorted interpretation of names such as car_01.
        std::memcpy(&placement.direction, placement.transform.columns + 6, sizeof(placement.direction));
        std::memcpy(&placement.position, placement.transform.columns + 9, sizeof(placement.position));
        ++used;
    }
}
}
