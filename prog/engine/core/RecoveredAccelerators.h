#pragma once
#include "GuiInputModules.h"
#include "../recovery/foundation_containers.h"
#include <array>

namespace lrc::input {
using AcceleratorEventId = std::uint32_t;
struct AcceleratorBinding {
    AcceleratorEventId event;
    std::array<std::uint8_t, 3> keys;
    std::uint8_t count;
};
static_assert(sizeof(AcceleratorBinding) == 8);
struct EventIdList {
    foundation::RawStorage storage;
    foundation::ContainerAllocator* allocator;
};
static_assert(sizeof(EventIdList) == 16);
struct AcceleratorGroupRecord {
    std::uint32_t virtualTable;
    std::uint8_t dirty, padding[3];
};
static_assert(sizeof(AcceleratorGroupRecord) == 8);

// Host adapters for the caller-supplied EventGroup virtual methods. They do
// not reinterpret a native vtable as a host C++ vtable.
struct AcceleratorGroupBindings {
    void* context;
    AcceleratorEventId (*baseId)(void*, AcceleratorGroupRecord&); // +00, original returns through caller storage
    const char* (*name)(void*, AcceleratorGroupRecord&); // +14
    const char* (*eventName)(void*, AcceleratorGroupRecord&, std::uint16_t command); // +18
    void (*enumerate)(void*, AcceleratorGroupRecord&, EventIdList&, AcceleratorEventId base); // +1C
    void (*dispatch)(void*, AcceleratorGroupRecord&, std::uint16_t command); // +20
};
enum class AcceleratorDiagnostic {DuplicateGroup, EventListAllocationFailed, ConfigSectionFailed};
struct AcceleratorRuntime {
    EventIdList groups; // native 009B2848..54; stores AcceleratorGroupRecord* elements
    foundation::RawStorage bindings; // native 009B2858..60; eight-byte records
    foundation::ContainerAllocator* bindingAllocator; // 009B2864
    std::array<std::uint8_t, 256>& pressedKeys; // 009B28A0, separate from the GUI driver's bitset
    AcceleratorGroupBindings group;
    void* diagnosticContext;
    void (*diagnostic)(void*, AcceleratorDiagnostic, std::uint32_t value, const char* first, const char* second);
};

const char* FormatAcceleratorKeys(std::array<char, 80>& sharedBuffer,
    GuiInputClassDriver* keyboard, const std::uint8_t* keys, std::int32_t count); // 0073EA10
int HexadecimalDigit(std::uint32_t value); // 0073F0C8, low-byte conversion
int CompareAcceleratorKeys(const void* left, const void* right); // 0073F5F0
void RemoveAccelerator(AcceleratorRuntime&, std::uint8_t* keysOrNull, AcceleratorEventId); // 0073F104, mutates supplied keys
void AddAccelerator(AcceleratorRuntime&, std::uint8_t* keys, AcceleratorEventId); // 0073F5FC, mutates supplied keys
AcceleratorEventId FindAccelerator(const AcceleratorRuntime&, std::int32_t incomingKey); // 0073F780
void CollectActiveAccelerators(AcceleratorRuntime&, EventIdList& output); // 0073F850
void DispatchAccelerator(AcceleratorRuntime&, AcceleratorEventId); // 0073FADC
bool ContainsEventId(const EventIdList&, AcceleratorEventId); // 0073FF30

// Semantic owning-list helpers composed from the recovered Tab operations;
// these are not attributed to additional invented native entries.
void ReleaseEventIdList(EventIdList&);
std::int32_t AppendEventId(EventIdList&, AcceleratorEventId);
} // namespace lrc::input
