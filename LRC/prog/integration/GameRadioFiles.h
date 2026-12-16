#pragma once
#include "game/ScoreNativeStorage.h"

namespace lrc::game {
struct NativeRadioFileNode {
    NativeScoreString value;
    NativeRadioFileNode* next; //+10, append leaves this word untouched
};
struct NativeRadioFileList;
struct NativeRadioFileListMethods {
    void (__thiscall* destroy)(NativeRadioFileList*, std::uint8_t); //004111c8
    void (__thiscall* clear)(NativeRadioFileList*); //004112a0
    std::uint32_t (__thiscall* remove)(NativeRadioFileList*, const NativeScoreString*); //004112ec
    NativeRadioFileNode* (__thiscall* append)(NativeRadioFileList*, const NativeScoreString*); //004113d0
    void (__thiscall* prepend)(NativeRadioFileList*, const NativeScoreString*); //004115f0
    NativeRadioFileNode* (__thiscall* insertAscending)(NativeRadioFileList*, const NativeScoreString*); //004117f4
    NativeRadioFileNode* (__thiscall* insertDescending)(NativeRadioFileList*, const NativeScoreString*); //00411bc8
    std::int32_t (__thiscall* count)(NativeRadioFileList*); //00411f10
};
struct NativeRadioFileList {
    const NativeRadioFileListMethods* methods;
    NativeScoreString sentinel; //+04, inline String
    NativeRadioFileNode* first; //+14, also sentinel-node.next
    NativeRadioFileNode* current; //+18
    NativeRadioFileNode* last; //+1c
    NativeScoreAllocator* nodeAllocator; //+20
    NativeRadioFileNode* Sentinel() noexcept {
        return reinterpret_cast<NativeRadioFileNode*>(&sentinel);
    }
};
extern const NativeRadioFileListMethods gameRadioFileListMethods; //009bdd00
void InitializeGameRadioFileList(NativeRadioFileList&, NativeScoreAllocator*);
void ReleaseGameRadioFileList(NativeRadioFileList&); //00413238, non-deleting
void __fastcall DestroyGameRadioFileNode(NativeRadioFileNode*, void*, std::uint8_t); //00411f28
void __fastcall ScanGameRadioFolder(const char* folder, const char* extension,
    std::uint8_t recursive, NativeRadioFileList*); //004132fc,RET8
// LRC storage adapter around the existing Engine's path normalization helpers.
// The returned String retains the allocator captured by its native constructor.
NativeScoreString* __fastcall JoinGameRadioFilePath(NativeScoreString*, const char*, const char*);
static_assert(sizeof(NativeRadioFileNode) == 0x14);
static_assert(sizeof(NativeRadioFileList) == 0x24);
static_assert(sizeof(NativeRadioFileListMethods) == 0x20);
static_assert(offsetof(NativeRadioFileList, first) == 0x14);
static_assert(offsetof(NativeRadioFileList, nodeAllocator) == 0x20);
}
