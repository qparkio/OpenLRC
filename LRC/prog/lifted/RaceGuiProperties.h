#pragma once
#include "RaceCutsceneLifetime.h"
#include "RaceLua.h"

extern "C" void __fastcall lrcGlobalNameAddRef(lrc::foundation::GlobalNameStorage*, void*, int);

namespace {
auto* guiClassNames() {
    return raceFrame.get<lrc::foundation::GlobalNameStorage*, 0x18>();
}

template<auto& Storage, std::size_t Offset>
int* __fastcall copyGuiClass(void*, void*, int* result) {
    *result = Storage.template get<int, Offset>();
    lrcGlobalNameAddRef(guiClassNames(), nullptr, *result);
    return result;
}

// The class argument arrives by value with an owned reference. Compare the
// interned names by identity, retaining each temporary until the comparison ends.
struct GuiClassHandle {
    int id;
    explicit GuiClassHandle(int value, bool retain = true) : id(value) {
        if (retain) lrcGlobalNameAddRef(guiClassNames(), nullptr, id);
    }
    GuiClassHandle(const GuiClassHandle&) = delete;
    GuiClassHandle& operator=(const GuiClassHandle&) = delete;
    ~GuiClassHandle() { if (id != -1) lrcGlobalNameRelease(guiClassNames(), nullptr, id); }
    const char* name() const { return lrcGlobalNameText(guiClassNames(), nullptr, id); }
};

template<auto& Derived, std::size_t ClassId, auto& Base, std::size_t ParentId>
unsigned __fastcall matchesGuiClass(void*, void*, int id) {
    GuiClassHandle argument(id, false);
    const auto* name = argument.name();
    GuiClassHandle type(Derived.template get<int, ClassId>());
    if (name == type.name()) return 1;
    GuiClassHandle copy(id);
    name = copy.name();
    GuiClassHandle parent(Base.template get<int, ParentId>());
    return name == parent.name();
}

// The 0x0c word belongs to the property interface and is untouched by
// these constructors. Derived views keep a second owner after two children.
template<void** Methods, std::size_t Size, bool Derived = false>
void* __fastcall initGuiView(void* view, void*, void* owner) {
    static_assert(Size >= (Derived ? 0x20 : 0x14));
    registerObject(view);
    writeMember(view, 0, Methods);
    writeMember(view, 0x10, owner);
    std::memset(static_cast<Byte*>(view) + 0x14, 0, Size - 0x14);
    if constexpr (Derived) writeMember(view, 0x1c, owner);
    return view;
}

template<std::size_t Size, std::size_t Allocator, class Initialize>
void* cachedGuiView(void* owner, std::size_t offset, Initialize initialize) {
    if (auto* cached = readMember<void*>(owner, offset)) return cached;
    auto* allocator = raceEditor.get<NativeScoreAllocator*, Allocator>();
    auto* view = allocator->methods->allocate(allocator, Size);
    if (view) {
        initialize(view);
        retainObject(view);
    }
    auto* previous = readMember<void*>(owner, offset);
    writeMember(owner, offset, view);
    if (view) retainObject(view);
    if (previous) releaseObject(previous);
    auto* result = readMember<void*>(owner, offset);
    if (view) releaseObject(view);
    return result;
}

template<std::size_t Offset, void** Methods, std::size_t Size>
void* __fastcall guiProperties(void* owner) {
    return cachedGuiView<Size, 0x4438>(owner, Offset, [owner](void* view) {
        initGuiView<Methods, Size, (Size > 0x1c)>(view, nullptr, owner);
    });
}

template<std::size_t... Children>
void __fastcall destroyGuiView(void* self, void*, unsigned flags) {
    const auto clear = [self](std::size_t offset) {
        auto* child = readMember<void*>(self, offset);
        writeMember<void*>(self, offset, nullptr);
        if (child) releaseObject(child);
    };
    (clear(Children), ...);
    film::destroyProperties(self, nullptr, flags);
}

template<std::size_t Owner, std::size_t Slot>
void __fastcall pushGuiProperty(void* view, void*, lua_State* state) {
    auto* owner = readMember<void*>(view, Owner);
    if (!owner) {
        lua_pushnil(state);
        return;
    }
    using Push = void (__thiscall*)(void*, lua_State*);
    auto* methods = readMember<const void*>(owner, 0);
    readMember<Push>(methods, Slot * sizeof(void*))(owner, state);
}

template<std::size_t Offset>
void __fastcall copyGuiStyle(void* self, void*, const void* style) {
    auto* previous = readMember<void*>(self, Offset + 0x1c);
    for (std::size_t i = 0; i < 0x20; i += 4)
        writeMember(self, Offset + i, readMember<Word>(style, 4 + i));
    if (auto* resource = readMember<void*>(self, Offset + 0x1c)) retainObject(resource);
    if (previous) releaseObject(previous);
    writeMember(self, Offset + 0x20, readMember<Byte>(style, 0x24));
}
void* __fastcall initGuiOwner(void* view, void*, void* owner) {
    return initGuiView<lrcVt_009e7ba0, 0x14>(view, nullptr, owner);
}
void* __fastcall initGuiAction(void* view, void*, void* owner) {
    return initGuiView<lrcVt_009e7de0, 0x14>(view, nullptr, owner);
}
void* __fastcall initGuiValue(void* view, void*, void* owner) {
    return initGuiView<lrcVt_009e7ee0, 0x14>(view, nullptr, owner);
}
void* __fastcall initGuiBinding(void* view, void*, void* owner) {
    return initGuiView<lrcVt_009e7e60, 0x14>(view, nullptr, owner);
}
void* __fastcall initGuiGroup(void* view, void*, void* owner) {
    return initGuiView<lrcVt_009e7d60, 0x24>(view, nullptr, owner);
}
} // namespace