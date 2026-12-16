#pragma once
#include "scoreholder_native.h"
#include "ScoreNativeStorage.h"
#include "recovery/foundation.h"

namespace lrc::game {
struct NativeGeneralSaveWriter;
struct NativeGeneralSaveMethods {
    void (__thiscall* destroy)(NativeGeneralSaveWriter*,std::uint32_t);
    void (__thiscall* write)(NativeGeneralSaveWriter*,const void*,std::int32_t);
    std::int32_t (__thiscall* tell)(NativeGeneralSaveWriter*);
    void (__thiscall* seekTo)(NativeGeneralSaveWriter*,std::int32_t);
    void (__thiscall* seekFromEnd)(NativeGeneralSaveWriter*,std::int32_t);
    void (__thiscall* beginBlock)(NativeGeneralSaveWriter*);
    void (__thiscall* beginTaggedBlock)(NativeGeneralSaveWriter*,std::uint32_t);
    void (__thiscall* endBlock)(NativeGeneralSaveWriter*);
    std::int32_t (__thiscall* blockDepth)(NativeGeneralSaveWriter*);
};
// MemGeneralSaveCB 007a2550, sizeof0x30. The caller captures the buffer
// allocator; base construction obtains the separate default block allocator.
struct NativeGeneralSaveWriter {
    const NativeGeneralSaveMethods* methods;
    ScoreNativeTable<std::int32_t> blocks; //+04
    std::uint8_t* data; //+14
    std::int32_t length,capacity,growth,position; //+18/+1c/+20/+24
    NativeScoreAllocator* storageAllocator; //+28
    std::uint32_t unknown2c; //not written by the original constructor
};
NativeGeneralSaveWriter* __fastcall ConstructGeneralSaveWriter(NativeGeneralSaveWriter*,
    void*,NativeScoreAllocator*,std::int32_t initialSize,std::int32_t growth); //007a2550,RET0c
void __fastcall DestroyGeneralSaveWriter(NativeGeneralSaveWriter*); //007a19bc,RET0
std::int32_t __fastcall GeneralSaveWriterLength(NativeGeneralSaveWriter*); //007a2754,RET0
const NativeGeneralSaveMethods& GeneralSaveWriterMethods() noexcept;

// Borrow the real raw owner from semantic Engine/network routines. This
// adapter owns no buffer and forwards to the same observed native write slot.
class GameGeneralSaveOutput final : public foundation::ByteOutput {
public:
    explicit GameGeneralSaveOutput(NativeGeneralSaveWriter& writer) noexcept : writer_(writer) {}
    void Write(const void* source,std::int32_t bytes) override {
        writer_.methods->write(&writer_,source,bytes);
    }
    NativeGeneralSaveWriter& Native() noexcept { return writer_; }
private:
    NativeGeneralSaveWriter& writer_;
};
}
static_assert(sizeof(lrc::game::NativeGeneralSaveMethods)==0x24);
static_assert(sizeof(lrc::game::NativeGeneralSaveWriter)==0x30);
static_assert(offsetof(lrc::game::NativeGeneralSaveWriter,data)==0x14);
static_assert(offsetof(lrc::game::NativeGeneralSaveWriter,length)==0x18);
static_assert(offsetof(lrc::game::NativeGeneralSaveWriter,position)==0x24);
static_assert(offsetof(lrc::game::NativeGeneralSaveWriter,storageAllocator)==0x28);
