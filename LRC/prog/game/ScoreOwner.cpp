#include "ScoreOwner.h"
#include "scoreholder_native.h"

ScoreOwner::ScoreOwner() { holder_.initialize(); }

ScoreOwner::~ScoreOwner() {
    if (holder_.levels.entries) {
        auto* allocator = static_cast<NativeScoreAllocator*>(holder_.levels.allocator);
        allocator->methods->release(allocator, holder_.levels.entries);
    }
}
