#include "GameNativeMemoryWriter.h"
#include "GameVehicleNativeException.h"
#include "GameVehiclePhysicalStorage.h"
#include "integration/GameFoundationBridge.h"
#include <cstring>

extern "C" int __cdecl _purecall();

namespace lrc::game {
namespace {
#include "GameNativeMemoryWriterDeclarations.inc"
extern const NativeGeneralSaveMethods generalSaveBaseMethods,generalSaveMethods;
static const std::uint8_t generalSaveStreamErrorMarker=0;
void __fastcall generalSaveReleaseTable(NativePhysicalRawTable* table) {
    if(table->entries) table->allocator->methods->release(table->allocator,table->entries);
}
NativeScoreAllocator* __cdecl generalSaveDefaultAllocator() {
    return GameFoundationBridge::Required().RequiredDefaultAllocator(); //007a7e2c
}
void __fastcall generalSaveReleaseMemory(void* storage) { lrc_score_host::releaseAnyMemory(storage); }
void* __cdecl generalSaveCopyBytes(void* to,const void* from,std::uint32_t count) {
    return std::memmove(to,from,count);
}
__declspec(naked) void __cdecl generalSaveInsertArray() {
    __asm JMP lrc_score_host::insertArray
}
__declspec(noreturn) void __stdcall generalSaveThrow(void*,const void*) {
    throw foundation::StreamError("MemGeneralSaveCB cursor/block operation");
}
__declspec(naked) void __cdecl generalSavePure() { __asm JMP _purecall }
#include "GameNativeMemoryWriterUnwindActions.inc"
#include "GameNativeMemoryWriterUnwindInfo.inc"
#include "GameNativeMemoryWriterBodies.inc"
template<class Function> Function slot(void (__cdecl* body)()) noexcept {
    return reinterpret_cast<Function>(body);
}
const NativeGeneralSaveMethods generalSaveMethods={
    slot<decltype(NativeGeneralSaveMethods::destroy)>(generalSaveNative007a199c),
    slot<decltype(NativeGeneralSaveMethods::write)>(generalSaveNative007a2674),
    slot<decltype(NativeGeneralSaveMethods::tell)>(generalSaveNative007a26d0),
    slot<decltype(NativeGeneralSaveMethods::seekTo)>(generalSaveNative007a26f4),
    slot<decltype(NativeGeneralSaveMethods::seekFromEnd)>(generalSaveNative007a2720),
    slot<decltype(NativeGeneralSaveMethods::beginBlock)>(generalSaveNative007a1b8c),
    slot<decltype(NativeGeneralSaveMethods::beginTaggedBlock)>(generalSaveNative007a1c4c),
    slot<decltype(NativeGeneralSaveMethods::endBlock)>(generalSaveNative007a1d28),
    slot<decltype(NativeGeneralSaveMethods::blockDepth)>(generalSaveNative00401db0)};
const NativeGeneralSaveMethods generalSaveBaseMethods={
    slot<decltype(NativeGeneralSaveMethods::destroy)>(generalSaveNative007a17f0),
    slot<decltype(NativeGeneralSaveMethods::write)>(generalSavePure),
    slot<decltype(NativeGeneralSaveMethods::tell)>(generalSavePure),
    slot<decltype(NativeGeneralSaveMethods::seekTo)>(generalSavePure),
    slot<decltype(NativeGeneralSaveMethods::seekFromEnd)>(generalSavePure),
    slot<decltype(NativeGeneralSaveMethods::beginBlock)>(generalSaveNative007a1b8c),
    slot<decltype(NativeGeneralSaveMethods::beginTaggedBlock)>(generalSaveNative007a1c4c),
    slot<decltype(NativeGeneralSaveMethods::endBlock)>(generalSaveNative007a1d28),
    slot<decltype(NativeGeneralSaveMethods::blockDepth)>(generalSaveNative00401db0)};
}
__declspec(naked) NativeGeneralSaveWriter* __fastcall ConstructGeneralSaveWriter(
    NativeGeneralSaveWriter*,void*,NativeScoreAllocator*,std::int32_t,std::int32_t) {
    __asm JMP generalSaveNative007a2550
}
__declspec(naked) void __fastcall DestroyGeneralSaveWriter(NativeGeneralSaveWriter*) {
    __asm JMP generalSaveNative007a19bc
}
__declspec(naked) std::int32_t __fastcall GeneralSaveWriterLength(NativeGeneralSaveWriter*) {
    __asm JMP generalSaveNative007a2754
}
const NativeGeneralSaveMethods& GeneralSaveWriterMethods() noexcept { return generalSaveMethods; }
}
#include "GameNativeMemoryWriter.lifted_thunks.inc"
