#pragma once
#include "RaceEventHub.h"
#include "RacePropertyDispatch.h"

extern "C" void __fastcall lrcGuiBegin(int, int);
extern "C" void __cdecl lrcGuiEnd();
extern "C" int __fastcall lrcGlobalNameReferences(lrc::foundation::GlobalNameStorage*, void*, int);
namespace lrc::game {
void CalculateGameGuiNodeBounds(void* record, float y, float x);
}

namespace {
namespace widget_control {
using Hub = widget_hub::Hub;
using Input = widget_list::Input;
using Names = lrc::foundation::GlobalNameStorage;
struct Direction {
    Hub hub;
    Word reserved;
    void* widget;
    int dispatch(WidgetEvent* event) { return guiMethod<SendToWidget>(this, 4)(this, event, nullptr); }
};
struct Node {
    Hub hub;
    Word reserved;
    void* drawer;
    void* tester;
    Geometry geometry;
    Word flags;
    Node* parent;
    WidgetArray children;
    Direction upward, downward;
    int name;
    void* background;
    void* foreground;
    void* resource;
    Word unknown;
    Metrics* metrics;
    Byte ownsMetrics, padding[3];

    void compute() {
        computeGeometry(&geometry, nullptr, metrics, parent ? &parent->geometry.rectangle : nullptr);
    }
    void updateVisuals() {
        using Update = void (__thiscall*)(void*, const Metrics*, const Rectangle*);
        if (background) guiMethod<Update>(background, 0x10)(background, metrics, &geometry.rectangle);
        if (foreground) guiMethod<Update>(foreground, 0x10)(foreground, metrics, &geometry.rectangle);
    }
    void draw(WidgetEvent* event) {
        if (drawer) {
            using Draw = void (__thiscall*)(void*, Node*, WidgetEvent*);
            guiMethod<Draw>(drawer, 0x1c)(drawer, this, event);
            return;
        }
        using Paint = void (__thiscall*)(void*, WidgetEvent*);
        if (background) guiMethod<Paint>(background, 0x14)(background, event);
        for (int i = 0; i < children.count; ++i) {
            auto* child = children.entries[i];
            if (child) guiMethod<SendToWidget>(child, 4)(child, event, nullptr);
        }
        if (foreground) guiMethod<Paint>(foreground, 0x14)(foreground, event);
    }
};
static_assert(sizeof(Node) == 0x1ac && offsetof(Node, geometry) == 0x44);
static_assert(offsetof(Node, children) == 0x100 && offsetof(Node, metrics) == 0x1a4);

struct Button {
    Node base;
    void* visuals[4];
    int left, right, doubleClick;
    Byte luaOwned, padding[3];
    int sound;
};
static_assert(offsetof(Button, sound) == 0x1cc);
struct NodeList {
    Node base;
    Word luaOwned;
    float baseY, maximumY, minimumY, offsetY;
    float baseX, maximumX, minimumX, offsetX;
    Byte ready, padding[3];
    Measure spacing, border;
    void coordinates() { dispatchWidgetEvent(this, raceDecals.get<int, 0x6c>(), false); }
    void computeBounds() {
        const float y = offsetY, x = offsetX;
        baseY = baseX = offsetY = offsetX = 0;
        coordinates();
        if (base.children.count <= 0) return;
        lrc::game::CalculateGameGuiNodeBounds(this, y, x);
        coordinates();
    }
    float scroll() {
        if (!ready) computeBounds();
        return offsetY;
    }
    void setScroll(float next) {
        if (!ready) computeBounds();
        offsetY = (std::min)(maximumY, (std::max)(minimumY, next));
        coordinates();
    }
};
static_assert(sizeof(NodeList) == 0x224 && offsetof(NodeList, offsetY) == 0x1bc);

struct HeldName {
    Names* names;
    int id;
    HeldName(Names* map, int value) : names(map), id(value) { lrcGlobalNameAddRef(map, nullptr, id); }
    HeldName(Names* map, const char* text) : names(map), id(lrcGlobalNameAcquire(map, nullptr, text)) {}
    HeldName(const HeldName&) = delete;
    ~HeldName() { if (id != -1) lrcGlobalNameRelease(names, nullptr, id); }
    bool matches(int other) const {
        return lrcGlobalNameText(names, nullptr, id) == lrcGlobalNameText(names, nullptr, other);
    }
};
Names* soundNames() { return raceDialogs.get<Names*, 0x324>(); }
void dispose(void* value) {
    if (value) guiMethod<void (__thiscall*)(void*, unsigned)>(value, 0)(value, 1);
}
void release(void*& value) {
    auto* old = value;
    value = nullptr;
    if (old) releaseObject(old);
}
void releaseCache(Measure& term) {
    auto* old = readMember<void*>(&term, 0x20);
    writeMember(&term, 0x20, Word{0});
    if (old) releaseObject(old);
}

void initNode(Node& node) {
    initEventHub(&node.hub);
    node.hub.methods = lrcVt_009e7b00;
    node.drawer = node.tester = nullptr;
    constructGeometry(&node.geometry, nullptr, 0, 0, 5);
    node.flags = 0;
    node.parent = nullptr;
    node.children.initialize(raceEditor.get<NativeScoreAllocator*, 0x4428>());
    initEventHub(&node.upward.hub);
    node.upward.hub.methods = lrcVt_009e7c20;
    node.upward.widget = &node;
    initEventHub(&node.downward.hub);
    node.downward.hub.methods = lrcVt_009e7c40;
    node.downward.widget = &node;
    node.name = -1;
    node.background = node.foreground = node.resource = nullptr;
    node.metrics = nullptr;
    node.ownsMetrics = 0;
}
void initButton(Button& button) {
    initNode(button.base);
    button.base.hub.methods = lrcVt_009ec4a0;
    for (auto& visual : button.visuals) visual = nullptr;
    button.left = button.right = raceDialogs.get<int, 0xb00>();
    button.doubleClick = raceDialogs.get<int, 0xb04>();
    for (int id : {button.left, button.right, button.doubleClick})
        lrcGlobalNameAddRef(guiEventNames(), nullptr, id);
    button.luaOwned = 0;
    button.sound = lrcGlobalNameAcquire(soundNames(), nullptr, raceText_ButtonClick);
}
void destroyBase(void* self) {
    auto& node = *static_cast<Node*>(self);
    node.hub.methods = lrcVt_009e7b00;
    if (node.ownsMetrics && node.metrics) {
        lrc_score_host::releaseAnyMemory(node.metrics);
        node.metrics = nullptr;
    }
    removeWidgetParent(self);
    if (capturedWidget() == self) captureWidget(nullptr);
    if (focusedWidget() == self) focusWidget(nullptr);
    for (int i = 0; i < node.children.count; ++i) {
        void* child = node.children.entries[i];
        node.children.entries[i] = nullptr;
        dispose(child);
    }
    dispose(node.background);
    node.background = nullptr;
    dispose(node.foreground);
    node.foreground = nullptr;
    release(node.resource);
    if (node.name != -1) lrcGlobalNameRelease(guiObjectNames(), nullptr, node.name);
    widget_hub::destroy(&node.downward.hub, nullptr, 0);
    widget_hub::destroy(&node.upward.hub, nullptr, 0);
    node.children.release();
    for (auto* term : {&node.geometry.height, &node.geometry.width, &node.geometry.y, &node.geometry.x})
        releaseCache(*term);
    release(node.tester);
    release(node.drawer);
    widget_hub::destroy(&node.hub, nullptr, 0);
}
void __fastcall deleteNode(void* self, void*, unsigned flags) {
    destroyBase(self);
    if (flags & 1) lrc_score_host::releaseAnyMemory(self);
}
void __fastcall deleteButton(Button* button, void*, unsigned flags) {
    button->base.hub.methods = lrcVt_009ec4a0;
    for (auto& visual : button->visuals) {
        dispose(visual);
        visual = nullptr;
    }
    if (button->sound != -1) lrcGlobalNameRelease(soundNames(), nullptr, button->sound);
    for (auto* id : {&button->doubleClick, &button->right, &button->left}) releaseEventName(id);
    deleteNode(button, nullptr, flags);
}
void __fastcall deleteNodeList(NodeList* list, void*, unsigned flags) {
    list->base.hub.methods = lrcVt_009ed9c0;
    releaseCache(list->border);
    releaseCache(list->spacing);
    deleteNode(list, nullptr, flags);
}
struct ExtendedList {
    NodeList list;
    Word reserved;
    struct Position { float x, y; };
    ScoreNativeTable<Position> positions;
};
static_assert(offsetof(ExtendedList, positions) == 0x228);
void __fastcall deleteExtendedList(ExtendedList* self, void*, unsigned flags) {
    self->positions.release();
    deleteNodeList(&self->list, nullptr, flags);
}
struct ResourceEvent {
    WidgetEvent event;
    void* properties;
    NativeScoreString name;
    Word scriptLifetime;
};
static_assert(sizeof(ResourceEvent) == 0x2c && offsetof(ResourceEvent, name) == 0x18);
void __fastcall deleteResourceEvent(ResourceEvent* self, void*, unsigned flags) {
    self->event.virtualTable = reinterpret_cast<Word>(lrcVt_00a20290);
    if (self->name.characters)
        self->name.allocator->methods->release(self->name.allocator, self->name.characters);
    release(self->properties);
    widget_route::destroyEvent(&self->event, nullptr, flags);
}
void __fastcall deleteInput(Input* input, void*, unsigned flags) {
    input->event.virtualTable = reinterpret_cast<Word>(lrcVt_009e5500);
    if (input->ownsStates) {
        dispose(input->mouse);
        dispose(input->keyboard);
    }
    releaseEventName(&input->action);
    widget_route::destroyEvent(&input->event, nullptr, flags);
}

template<unsigned Kind, bool Extended = false>
int __fastcall isClass(void*, void*, int id) {
    auto* names = raceFrame.get<Names*, 0x18>();
    const char* name = lrcGlobalNameText(names, nullptr, id);
    bool match = false;
    if constexpr (Extended) match = name == lrcGlobalNameText(names, nullptr, raceEditor.get<int, 0x6408>());
    if constexpr (Kind != 0xa4c) match = match || name == lrcGlobalNameText(names, nullptr, raceDialogs.get<int, Kind>());
    match = match ||
        name == lrcGlobalNameText(names, nullptr, raceDialogs.get<int, 0xa4c>()) ||
        name == lrcGlobalNameText(names, nullptr, raceProjection.get<int, 0x2d8>()) ||
        name == lrcGlobalNameText(names, nullptr, raceProjection.get<int, 0x2d0>());
    if (id != -1) lrcGlobalNameRelease(names, nullptr, id);
    return match;
}
struct Factory { void* provider; int name; };
template<unsigned Table>
void assignStyle(Node& node, void*& slot, const char* text) {
    HeldName id(guiObjectNames(), text);
    const auto& factories = raceDialogs.get<ScoreNativeTable<Factory>, Table>();
    void* next = nullptr;
    for (int i = 0; i < factories.count; ++i) {
        const auto& entry = factories.entries[i];
        if (entry.name != id.id || !entry.provider) continue;
        using Create = void* (__thiscall*)(void*, Node*);
        next = guiMethod<Create>(entry.provider, 0x20)(entry.provider, &node);
        break;
    }
    if (next) retainObject(next);
    auto* old = slot;
    slot = next;
    if (old) releaseObject(old);
}
int __fastcall loadChild(RaceProperties* view, void*, const PropertyBlock* block) {
    if (loadRacePropertyChild(view, nullptr, block)) return 1;
    auto* parent = readMember<void*>(view, 0x10);
    if (!parent) return 0;
    auto* name = block->BlockName();
    if (!name) return 0;
    const bool button = !std::strcmp(name, raceText_Button);
    if (!button && std::strcmp(name, raceText_Node)) return 0;
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4428>();
    auto* memory = heap->methods->allocate(heap, button ? 0x1d4 : sizeof(Node));
    if (!memory) throw std::bad_alloc();
    if (button) initButton(*new (memory) Button);
    else initNode(*new (memory) Node);
    auto& node = *static_cast<Node*>(memory);
    guiMethod<void (__thiscall*)(Node*)>(&node, 0x20)(&node);
    guiMethod<void (__thiscall*)(void*, Node*)>(parent, 0x28)(parent, &node);
    assignStyle<0xa20>(node, node.drawer, button ? raceText_StdButton : raceText_StdBox);
    assignStyle<0xa30>(node, node.tester, raceText_SolidBox);
    auto* props = guiMethod<RaceProperties* (__thiscall*)(Node*)>(&node, 0x54)(&node);
    props->methods->load(props, block);
    return 1;
}

void playSound(int id) {
    struct Sound { int name; float volume; void* sample; };
    const auto& sounds = raceDialogs.get<ScoreNativeTable<Sound*>, 0x30c>();
    HeldName click(soundNames(), id);
    for (int i = 0; i < sounds.count; ++i) {
        const auto* entry = sounds.entries[i];
        if (!entry || !click.matches(entry->name)) continue;
        void* channel = nullptr;
        if (!audioPlay(raceAudioSystem.get<void*, 0xc>(), -1, entry->sample, false, &channel)) {
            audioChannelVolume(channel, sounds.entries[i]->volume);
            audioPriority(channel, 0);
        }
        break;
    }
}
int __fastcall onButton(void* self, void*, Input* event, void*) {
    if (event->is<0x114>() || event->is<0x110>() || !event->mouse) return 0;
    auto& button = *static_cast<Button*>(self);
    const auto down = guiMethod<Word (__thiscall*)(void*)>(event->mouse, 8)(event->mouse) & 3;
    const bool inside = self == event->event.handler || !button.base.tester || event->hit(self);
    using Set = void (__thiscall*)(void*, int, int);
    guiMethod<Set>(self, 0x3c)(self, inside, 1);
    guiMethod<Set>(self, 0x60)(self, down && inside, 1);
    void* next = inside ? self : nullptr;
    if (capturedWidget() != next) captureWidget(next);
    if (inside && event->is<0x124>()) {
        dispatchWidgetEvent(self, button.doubleClick, true);
        return 0;
    }
    if (inside && !down && (event->is<0x104>() || event->is<0x108>())) {
        playSound(button.sound);
        dispatchWidgetEvent(self, event->is<0x108>() ? button.right : button.left, true);
        return 1;
    }
    return self == event->event.handler ? 1 : (inside ? 2 : 0);
}
void* __fastcall findButtonVisual(Button* self, void*, int* name) {
    if (auto* item = findWidgetVisual(self, nullptr, name)) return item;
    for (auto* visual : self->visuals)
        if (visual) if (auto* item = guiMethod<GuiLookup>(visual, 0x18)(visual, name)) return item;
    return nullptr;
}
void __fastcall press(Node* node, void*, Byte down, Byte notify) {
    const bool changed = down != ((node->flags >> 1) & 1);
    node->flags = down ? node->flags | 2u : node->flags & ~2u;
    if (changed && notify)
        dispatchWidgetEvent(node, down ? raceDialogs.get<int, 0xaf8>() : raceDialogs.get<int, 0xafc>(), true);
}
int __fastcall onWheel(void* self, void*, Input* event, void*) {
    auto& list = *static_cast<NodeList*>(self);
    const bool up = event->is<0x110>();
    if (!up && !event->is<0x114>()) return 0;
    list.setScroll(list.scroll() + (up ? 10.f : -10.f));
    return 1;
}
int __fastcall fallback(Node* node, void*, WidgetEvent* event) {
    HeldName type(guiEventNames(), event->eventClass);
    if (type.matches(raceDecals.get<int, 0x6c>())) {
        node->compute();
        node->updateVisuals();
        return node->downward.dispatch(event);
    }
    if (type.matches(raceDecals.get<int, 0x74>())) {
        if (focusedWidget() == node) focusWidget(nullptr);
        if (capturedWidget() == node) captureWidget(nullptr);
    } else if (type.matches(raceDecals.get<int, 0x70>())) {
        node->draw(event);
        return 0;
    } else {
        if (node->flags & 8) return 0;
        auto* input = reinterpret_cast<Input*>(event);
        if (type.matches(raceDecals.get<int, 0x7c>())) {
            if (const int result = node->downward.dispatch(event)) return result;
            if (!node->tester || !input->mouse || !input->hit(node)) return 0;
            Input pc{};
            pc.event.virtualTable = reinterpret_cast<Word>(lrcVt_009e5500);
            pc.event.handler = node;
            pc.event.eventClass = raceDecals.get<int, 0x80>();
            pc.mouse = input->mouse;
            pc.keyboard = input->keyboard;
            pc.unused = input->unused;
            pc.button = input->button;
            pc.action = input->action;
            lrcGlobalNameAddRef(guiEventNames(), nullptr, pc.event.eventClass);
            lrcGlobalNameAddRef(guiEventNames(), nullptr, pc.action);
            struct Cleanup {
                Input& input;
                ~Cleanup() { deleteInput(&input, nullptr, 0); }
            } cleanup{pc};
            return guiMethod<SendToWidget>(node, 4)(node, &pc.event, nullptr);
        }
        if (type.matches(raceDecals.get<int, 0x80>()) && !input->is<0x114>() && !input->is<0x110>()) return 1;
    }
    return (event->propagation ? node->upward : node->downward).dispatch(event);
}
int __fastcall listFallback(NodeList* list, void*, WidgetEvent* event) {
    HeldName type(guiEventNames(), event->eventClass);
    auto& node = list->base;
    if (type.matches(raceDecals.get<int, 0x7c>())) {
        auto* input = reinterpret_cast<Input*>(event);
        if (!node.tester || !input->mouse || !input->hit(list)) return 0;
    } else if (type.matches(raceDecals.get<int, 0x6c>())) {
        auto& rect = node.geometry.rectangle;
        rect.y -= list->offsetY;
        rect.x -= list->offsetX;
        const int result = node.downward.dispatch(event);
        rect.x += list->offsetX;
        rect.y += list->offsetY;
        node.updateVisuals();
        node.compute();
        return result;
    }
    return fallback(&node, nullptr, event);
}
void fontSize(Metrics& metrics, int index) {
    const auto& fonts = raceDialogs.get<ScoreNativeTable<std::array<Byte, 88>>, 0x900>();
    const void* face = index < 0 ? raceDialogs.get<void*, 0x994>() :
        &fonts.entries[index < fonts.count ? index : 0];
    const void* font = readMember<void*>(face, 0x18);
    metrics.values[2] = readMember<short>(font, 0x398);
    metrics.values[3] = int(float(readMember<int>(face, 0x28)));
}
void __fastcall resize(Node* node, void*, int width, int height) {
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4430>();
    auto* value = static_cast<Metrics*>(heap->methods->allocate(heap, sizeof(Metrics)));
    if (!value) throw std::bad_alloc();
    if (node->metrics) {
        *value = *node->metrics;
        if (width > 0) value->values[0] = width;
        if (height > 0) value->values[1] = height;
        if (node->ownsMetrics) lrc_score_host::releaseAnyMemory(node->metrics);
    } else {
        fontSize(*value, 0);
        value->values[0] = width;
        value->values[1] = height;
    }
    node->metrics = value;
    node->ownsMetrics = 1;
    for (int i = 0; i < node->children.count; ++i) {
        if (auto* child = node->children.entries[i])
            guiMethod<void (__thiscall*)(void*, Metrics*)>(child, 0x30)(child, node->metrics);
    }
    dispatchWidgetEvent(node, raceDecals.get<int, 0x6c>(), false);
}
template<bool Required = false>
int __fastcall findByNameImpl(void* node, void*, lua_State* state) {
    auto* names = guiObjectNames();
    int id = -1;
    switch (luaValueType(state, 1)) {
    case LUA_TNUMBER: {
        const int index = int(luaNumberAt(state, 1));
        if (lrcGlobalNameReferences(names, nullptr, index) > 0) {
            id = index;
            lrcGlobalNameAddRef(names, nullptr, id);
        }
        break;
    }
    case LUA_TSTRING: id = lrcGlobalNameAcquire(names, nullptr, luaStringAt(state, 1)); break;
    }
    if (auto* item = guiMethod<GuiLookup>(node, 0x48)(node, &id))
        guiMethod<void (__thiscall*)(void*, lua_State*)>(item, 0x18)(item, state);
    else if (Required) {
        const auto* key = lrcGlobalNameText(names, nullptr, id);
        const auto* parent = lrcGlobalNameText(names, nullptr, readMember<int>(node, 0x190));
        luaL_where(state, 1);
        lua_pushfstring(state, "Can't find GuiNode '%s' in sub-tree of '%s'", key, parent);
        lua_concat(state, 2);
        if (id != -1) lrcGlobalNameRelease(names, nullptr, id);
        return lua_error(state);
    } else lua_pushnil(state);
    if (id != -1) lrcGlobalNameRelease(names, nullptr, id);
    return 1;
}
int __fastcall setTextValue(void* self, void*, unsigned property, Word value) {
    if (property != 7) return 0;
    writeMember(readMember<void*>(self, 0x1c), 0x128, value);
    return 1;
}
} // namespace widget_control
namespace widget_control {
int __fastcall inputField(Input* input, void*, lua_State* state) {
    const auto* key = luaStringAt(state, 1);
    if (!key) return 0;
    if (!std::strcmp(key, "inputEventId")) lua_pushnumber(state, input->action);
    else if (!std::strcmp(key, "inputEventName"))
        lua_pushstring(state, lrcGlobalNameText(guiEventNames(), nullptr, input->action));
    else if (!std::strcmp(key, "buttonId")) lua_pushnumber(state, static_cast<int>(input->button));
    else if (!std::strcmp(key, "x") || !std::strcmp(key, "y")) {
        float position[2]{};
        if (!input->mouse) return 0;
        input->position(position);
        lua_pushnumber(state, position[*key == 'y']);
    } else if (!std::strcmp(key, "leftMB") || !std::strcmp(key, "rightMB") || !std::strcmp(key, "middleMB")) {
        if (!input->mouse) return 0;
        const int button = *key == 'l' ? 0 : *key == 'r' ? 1 : 2;
        using Pressed = Byte (__thiscall*)(void*, int);
        lua_pushboolean(state, guiMethod<Pressed>(input->mouse, 0xc)(input->mouse, button));
    } else return widgetEventField(&input->event, nullptr, state);
    return 1;
}
// Input and resource event fields are read-only to Lua.
int __fastcall assignEvent(WidgetEvent*, void*, lua_State*) { return 0; }

void* fontByName(const char* name) {
    if (!name || !*name) return nullptr;
    auto& fonts = raceEditor.get<WidgetArray, 0x641c>();
    for (int i = 0; i < fonts.count; ++i) {
        auto* font = fonts.entries[i];
        if (font && !_stricmp(name, guiText(font, 0x7c))) return font;
    }
    return nullptr;
}
int __fastcall setLabelText(void* view, void*, unsigned property, const char* text) {
    if (property == 7) {
        auto* label = guiDerivedOwner(view);
        guiMethod<void (__thiscall*)(void*, const char*)>(label, 0x38)(label, text);
    } else if (property == 8) {
        auto* font = fontByName(text);
        writeMember(guiDerivedOwner(view), 0x130, font ? font : fontByName("default"));
    } else return setNodeName(view, nullptr, property, text);
    return 1;
}

struct CompositeVisual {
    Byte base[0xb8];
    Word flags;
    Byte reservedBC[8];
    WidgetArray children;
    Byte reservedD4[5];
    Byte customSize, padding[2];
    float width, height;
};
static_assert(offsetof(CompositeVisual, width) == 0xdc);
void __fastcall drawChildren(CompositeVisual* self, void*, void* context) {
    if (self->flags & 1) return;
    auto draw = [&] {
        for (int i = 0; i < self->children.count; ++i) {
            auto* child = self->children.entries[i];
            using Draw = void (__thiscall*)(void*, void*);
            if (child) guiMethod<Draw>(child, 0x14)(child, context);
        }
    };
    if (!self->customSize) return draw();
    auto& settings = raceDialogs.get<float[2], 0x980>();
    const int width = int(settings[0]), height = int(settings[1]);
    lrcGuiEnd();
    lrcGuiBegin(int(self->width), int(self->height));
    try { draw(); }
    catch (...) {
        lrcGuiEnd();
        lrcGuiBegin(width, height);
        throw;
    }
    lrcGuiEnd();
    lrcGuiBegin(width, height);
}
} // namespace widget_control
using widget_control::drawChildren;
} // namespace
