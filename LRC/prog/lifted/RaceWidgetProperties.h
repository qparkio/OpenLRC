#pragma once
#include "RaceWidgetControls.h"
#include "integration/GameGuiPictureCatalog.h"
#include "game/NativeNameString.h"
#include <algorithm>

namespace {
namespace widget_control {
const char* propertyText(const NativeScoreString& value) {
    return value.count > 0 && value.characters ? value.characters : "";
}
ResourceEvent* __fastcall cloneResourceEvent(const ResourceEvent* source) {
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4428>();
    auto* storage = heap->methods->allocate(heap, sizeof(ResourceEvent));
    if (!storage) return nullptr;
    auto* copy = new (storage) ResourceEvent;
    copy->event.virtualTable = reinterpret_cast<Word>(lrcVt_00a20290);
    copy->event.handler = source->event.handler;
    copy->event.propagation = 1;
    copy->event.eventClass = source->event.eventClass;
    lrcGlobalNameAddRef(guiEventNames(), nullptr, copy->event.eventClass);
    copy->properties = source->properties;
    if (copy->properties) retainObject(copy->properties);
    copy->name = {0, 0, nullptr, raceEditor.get<NativeScoreAllocator*, 0x4434>()};
    lrc::game::AssignNativeName(copy->name, propertyText(source->name));
    return copy;
}
int __fastcall resourceEventField(ResourceEvent* self, void*, lua_State* state) {
    const char* key = luaStringAt(state, 1);
    if (key && !std::strcmp(key, raceText_properties_2)) {
        auto* properties = self->properties;
        if (properties) guiMethod<void (__thiscall*)(void*, lua_State*)>(properties, 0x70)(properties, state);
        else lua_pushnil(state);
    } else if (key && !std::strcmp(key, raceText_propName)) {
        lua_pushstring(state, propertyText(self->name));
    } else return widgetEventField(&self->event, nullptr, state);
    return 1;
}
void __fastcall appendListChild(ExtendedList* list, void*, void* child) {
    attachWidget(reinterpret_cast<Byte*>(list), nullptr, child);
    list->positions.append({});
}
void __fastcall removeListChild(ExtendedList* list, void*, void* child) {
    auto& children = list->list.base.children;
    for (int i = 0; i < children.count; ++i) {
        if (children.entries[i] != child) continue;
        children.erase(i);
        list->positions.erase(i);
        break;
    }
}

using PicturePoint = lrc::gui::GuiPicturePoint;
struct Image {
    Byte base[0xe4];
    NativeScoreString filename;
    int texture, picture;
    PicturePoint uv[4], extent;
    float angle;
    Word reserved;
    Byte dirty, padding[0x23], swapAxes, padding2[3];
    lua_State* state;
};
static_assert(offsetof(Image, uv) == 0xfc && offsetof(Image, extent) == 0x11c);
static_assert(offsetof(Image, dirty) == 0x12c && offsetof(Image, state) == 0x154);

Image& imageOf(void* view) { return *reinterpret_cast<Image*>(guiDerivedOwner(view)); }
void updateImageExtent(Image& image) {
    PicturePoint pixels, scale;
    auto* state = image.state;
    if (!state || image.picture == -1 ||
        !lrc::game::GetGameGuiPictureDimensions(image.picture, &pixels, &scale)) {
        image.extent = {};
        image.picture = -1;
        return;
    }
    // The registry holds the size conversion callback keyed by the image node.
    lua_pushlightuserdata(state, &image);
    lua_gettable(state, LUA_REGISTRYINDEX);
    lua_pushnumber(state, static_cast<float>(pixels.x * scale.x));
    lua_pushnumber(state, static_cast<float>(pixels.y * scale.y));
    lua_call(state, 2, 2);
    image.extent = {static_cast<float>(luaNumberAt(state, -2)), static_cast<float>(luaNumberAt(state, -1))};
    lua_pop(state, 2);
}
int __fastcall setImageName(void* view, void*, unsigned field, const char* name) {
    if (field != 5) return setNodeName(view, nullptr, field, name);
    auto& image = imageOf(view);
    if (!name || !*name || !std::strcmp(name, propertyText(image.filename))) return 1;
    lrc::game::AssignNativeName(image.filename, name);
    if (image.picture != -1) lrc::game::ReleaseGameGuiPicture(image.picture);
    image.picture = lrc::game::AcquireGameGuiPicture(name, &image.texture, image.uv);
    updateImageExtent(image);
    image.dirty = 1;
    return 1;
}
int __fastcall setImageAngle(void* view, void*, unsigned field, int degrees) {
    if (field != 6) return 0;
    auto& before = imageOf(view);
    if (before.angle == degrees) return 1;
    using SetName = int (__thiscall*)(void*, unsigned, const char*);
    guiMethod<SetName>(view, 0x64)(view, 5, propertyText(before.filename));
    auto& image = imageOf(view);
    const int angle = (degrees % 360 + 360) % 360;
    image.angle = static_cast<float>(angle);
    image.dirty = 1;
    const int turns = angle / 90;
    std::rotate(image.uv, image.uv + 4 - turns, image.uv + 4);
    image.swapAxes = turns & 1;
    if (image.swapAxes) std::swap(image.extent.x, image.extent.y);
    return 1;
}
} // namespace widget_control
}
