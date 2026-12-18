#pragma once
#include "game/ScoreNativeStorage.h"
#include "integration/GameState.h"
#include "recovery/foundation_file_streams.h"
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>

namespace {
[[noreturn]] void __cdecl raceVectorTooLong() {
    throw std::length_error("vector<T> too long");
}

struct RaceBlock { int start, length; };
struct RaceInput;
struct RaceInputMethods {
    void (__thiscall* destroy)(RaceInput*, unsigned);
    void (__thiscall* read)(RaceInput*, void*, int);
    int (__thiscall* tryRead)(RaceInput*, void*, int);
    int (__thiscall* tell)(RaceInput*);
    void (__thiscall* seek)(RaceInput*, int);
};
struct RaceInput {
    const RaceInputMethods* methods;
    ScoreNativeTable<RaceBlock> blocks;
};
struct RaceMemoryInput {
    RaceInput input;
    unsigned char* data;
    int length, position;
};
struct RaceFileInput {
    RaceInput input;
    lrc::foundation::FileHandle* file;
};
struct RaceFileOutput {
    void** methods;
    ScoreNativeTable<int> blocks;
    lrc::foundation::FileHandle* file;
};
static_assert(sizeof(RaceInput) == 0x14 && sizeof(RaceMemoryInput) == 0x20);
static_assert(sizeof(RaceFileInput) == 0x18 && sizeof(RaceFileOutput) == 0x18);

[[noreturn]] void failRaceRead() {
    throw lrc::foundation::StreamError("Failed to read the input stream");
}

void initRaceInput(RaceInput& input, void** methods) {
    input.methods = reinterpret_cast<const RaceInputMethods*>(methods);
    input.blocks.initialize(raceEditor.get<NativeScoreAllocator*, 0x4428>());
}
void __fastcall closeRaceInput(RaceInput* input) {
    input->methods = reinterpret_cast<const RaceInputMethods*>(lrcVt_00a0fabc);
    input->blocks.release();
}
void __fastcall deleteRaceInput(RaceInput* input, void*, unsigned flags) {
    closeRaceInput(input);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(input);
}

// A block starts just after its length. For a tagged block the tag is
// included in the saved length, even though the caller never reads it.
int __fastcall beginRaceBlock(RaceInput* input) {
    int length = 0;
    input->methods->read(input, &length, 4);
    if (length < 0) failRaceRead();
    const int start = input->methods->tell(input);
    const auto index = input->blocks.appendUninitialized(1);
    if (index < 0) throw std::bad_alloc();
    input->blocks.entries[index] = {start, length};
    return length;
}
unsigned __fastcall beginTaggedRaceBlock(RaceInput* input) {
    beginRaceBlock(input);
    unsigned tag;
    input->methods->read(input, &tag, 4);
    return tag;
}
RaceBlock currentRaceBlock(RaceInput* input) {
    if (input->blocks.count <= 0) failRaceRead();
    return input->blocks.entries[input->blocks.count - 1];
}
void __fastcall endRaceBlock(RaceInput* input) {
    const auto block = currentRaceBlock(input);
    if (block.start > (std::numeric_limits<int>::max)() - block.length) failRaceRead();
    input->methods->seek(input, block.start + block.length);
    --input->blocks.count;
}
int __fastcall raceBlockLength(RaceInput* input) {
    return currentRaceBlock(input).length;
}
int __fastcall raceBlockRemaining(RaceInput* input) {
    const auto block = currentRaceBlock(input);
    return static_cast<int>(static_cast<unsigned>(block.start) + block.length - input->methods->tell(input));
}

// The file belongs to the caller. Only the block stack is owned here.
RaceFileInput* __fastcall initRaceFileInput(RaceFileInput* input, void*, lrc::foundation::FileHandle* file) {
    initRaceInput(input->input, lrcVt_00a0fb1c);
    input->file = file;
    return input;
}
// Low-level readers also inspect EAX after a short read.
int __fastcall readRaceFileCount(lrc::foundation::FileHandle* file, void* data, int count) {
    return lrc::foundation::ReadFile(*file, data, count);
}
int __fastcall tryReadRaceFile(RaceFileInput* input, void*, void* data, int count) {
    return input->file ? readRaceFileCount(input->file, data, count) : 0;
}
void __fastcall readRaceFile(RaceFileInput* input, void*, void* data, int count) {
    if (!input->file || tryReadRaceFile(input, nullptr, data, count) != count) failRaceRead();
}
int __fastcall tellRaceFile(RaceFileInput* input) {
    if (!input->file) failRaceRead();
    const int position = lrc::foundation::TellFile(*input->file);
    if (position == -1) failRaceRead();
    return position;
}
template<int Origin>
void __fastcall seekRaceFile(RaceFileInput* input, void*, int offset) {
    if (!input->file || lrc::foundation::SeekFile(*input->file, offset, Origin) == -1) failRaceRead();
}
RaceFileOutput* __fastcall initRaceFileOutput(RaceFileOutput* output, void*, lrc::foundation::FileHandle* file) {
    output->methods = lrcVt_00a0fb4c;
    output->blocks.initialize(raceEditor.get<NativeScoreAllocator*, 0x4428>());
    output->file = file;
    return output;
}
void __fastcall writeRaceFile(RaceFileOutput* output, void*, const void* data, int count) {
    lrc::foundation::FileOutput(output->file).Write(data, count);
}
int __fastcall tellRaceOutput(RaceFileOutput* output) {
    return lrc::foundation::FileOutput(output->file).Tell();
}
void __fastcall seekRaceOutput(RaceFileOutput* output, void*, int position) {
    lrc::foundation::FileOutput(output->file).SeekTo(position);
}
void __fastcall seekRaceOutputFromEnd(RaceFileOutput* output, void*, int offset) {
    lrc::foundation::FileOutput(output->file).SeekFromEnd(offset);
}

RaceMemoryInput* __fastcall initRaceMemoryInput(RaceMemoryInput* input, void*, const void* data, int length) {
    initRaceInput(input->input, lrcVt_00a0faec);
    input->position = input->length = 0;
    input->data = nullptr;
    if (length < 0 || (length && !data)) failRaceRead();
    if (length) {
        auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4444>();
        input->data = static_cast<unsigned char*>(heap->methods->allocate(heap, length));
        if (!input->data) throw std::bad_alloc();
        std::memcpy(input->data, data, length);
        input->length = length;
    }
    return input;
}
void __fastcall closeRaceMemoryInput(RaceMemoryInput* input) {
    input->input.methods = reinterpret_cast<const RaceInputMethods*>(lrcVt_00a0faec);
    if (input->data) {
        auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4444>();
        heap->methods->release(heap, input->data);
        input->data = nullptr;
    }
    input->length = input->position = 0;
    closeRaceInput(&input->input);
}
void __fastcall deleteRaceMemoryInput(RaceMemoryInput* input, void*, unsigned flags) {
    closeRaceMemoryInput(input);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(input);
}

int __fastcall tellRaceMemory(const RaceMemoryInput* input) {
    if (input->position < 0 || input->position > input->length) failRaceRead();
    return input->position;
}
void __fastcall seekRaceMemory(RaceMemoryInput* input, void*, int position) {
    if (position < 0 || position > input->length) failRaceRead();
    input->position = position;
}
void __fastcall moveRaceMemory(RaceMemoryInput* input, void*, int delta) {
    const auto next = static_cast<long long>(input->position) + delta;
    if (next < 0 || next > input->length) failRaceRead();
    input->position = static_cast<int>(next);
}
int __fastcall tryReadRaceMemory(RaceMemoryInput* input, void*, void* data, int count) {
    if (!data || !count) return 0;
    if (count < 0) failRaceRead();
    const int left = input->length - tellRaceMemory(input);
    if (count > left) count = left;
    if (count) std::memmove(data, input->data + input->position, count);
    input->position += count;
    return count;
}
void __fastcall readRaceMemory(RaceMemoryInput* input, void*, void* data, int count) {
    if (!data || !count) return;
    if (count < 0 || count > input->length - tellRaceMemory(input)) failRaceRead();
    std::memmove(data, input->data + input->position, count);
    input->position += count;
}
} // namespace