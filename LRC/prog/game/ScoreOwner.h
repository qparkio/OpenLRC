#pragma once

#include "scoreholder.h"

// Owning LRC composition around the exact scoring layout. The native table's
// captured allocator releases the records; arithmetic still accepts borrowed
// ScoreHolder objects directly. Construct only after foundation activation.
class ScoreOwner {
public:
    ScoreOwner();
    ~ScoreOwner();
    ScoreOwner(const ScoreOwner&) = delete;
    ScoreOwner& operator=(const ScoreOwner&) = delete;
    ScoreHolder& State() noexcept { return holder_; }
    const ScoreHolder& State() const noexcept { return holder_; }

private:
    ScoreHolder holder_;
};
