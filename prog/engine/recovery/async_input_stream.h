#pragma once
#include "async_buffered_input.h"

namespace lrc::foundation {

// Owning host composition of the recovered asynchronous callback and its
// IGenLoad block stack. No new original entry points are claimed by this adapter.
class AsyncInput final : public ByteInput {
public:
    AsyncInput(AsyncInputRuntime&, AsyncFileApi&, const char* filename, resources::ResourceLoadingRuntime&);
    ~AsyncInput();
    AsyncInput(const AsyncInput&) = delete;
    AsyncInput& operator=(const AsyncInput&) = delete;
    void Read(void*, std::int32_t bytes) override;
    std::int32_t TryRead(void*, std::int32_t bytes);
    void SeekTo(std::int32_t position);
    void SeekRelative(std::int32_t delta);
    std::int32_t Tell() const noexcept;
    std::int32_t Length() const noexcept {return state_.length;}
    bool IsOpen() const noexcept {return state_.file != 0;}
    std::int32_t BeginBlock();
    std::uint32_t BeginTaggedBlock();
    void EndBlock();
    std::int32_t BlockLength() const;
    std::int32_t BlockRemaining() const;
    std::int32_t BlockDepth() const noexcept {return state_.blocks.count;}
    const AsyncInputState& State() const noexcept {return state_;}
private:
    struct Block {std::int32_t start, length;};
    void PushBlock(std::int32_t length);
    Block TopBlock(std::int32_t errorLine) const;
    std::uint32_t ReadWord();
    AsyncInputState state_;
    AsyncInputRuntime& runtime_;
    AsyncFileApi& files_;
};

} // namespace lrc::foundation
