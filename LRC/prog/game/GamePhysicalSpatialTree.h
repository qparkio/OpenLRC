#pragma once

#include "GameVehiclePhysicsControls.h"

namespace lrc::game::vehicle_math {

inline int childIndex(int x, int y, int z, int bit) {
    return ((x & bit) ? 1 : 0) | ((y & bit) ? 2 : 0) | ((z & bit) ? 4 : 0);
}

// Root coordinates are multiples of span. Masking also rounds negative
// coordinates down, so a cell just left of zero belongs to the previous root.
inline NativePhysicalSpatialRoot* findRoot(const NativePhysicalSpatialState& state,
                                           int x, int y, int z) {
    const int mask = ~(state.span - 1);
    for (int i = 0; i < state.cells.count; ++i) {
        auto* root = state.cells.entries[i];
        if (root && root->coordinates[0] == (x & mask) &&
                    root->coordinates[1] == (y & mask) &&
                    root->coordinates[2] == (z & mask)) return root;
    }
    return nullptr;
}

inline ScoreNativeTable<NativeScoreVehicle*>* findVehicles(const NativePhysicalSpatialState& state, int x, int y, int z) {
    auto* root = findRoot(state, x, y, z);
    if (!root) return nullptr;
    const int mask = state.span - 1;
    return FindPhysicalSpatialLeaf(&root->branch, nullptr, x & mask, y & mask, z & mask,
        1 << state.depth);
}

} // namespace lrc::game::vehicle_math
