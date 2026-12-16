#pragma once
#include "GuiRendererFactory.h"
#include <vector>
struct lua_State;
namespace lrc::foundation { class GlobalNameMap; }
namespace lrc::gui {
class GuiVisual;
// Visual bridge uses the actual semantic visual, never a DObject or x86 overlay.
// read is borrowed; push must follow the visual family's Lua wrapper ownership.
// Both callbacks must be installed before registration and outlive lua_close.
struct GuiRendererVisualBridge {
    GuiVisual* (*read)(lua_State*, int);
    void (*push)(lua_State*, GuiVisual*);
};
class GuiRendererLuaObject final : public GuiRendererFactory {
public:
    // Native 005DE240 calls 00687ED4: renderer IS a DObject, visual IS NOT.
    GuiRendererLuaObject(foundation::DObjectRegistry&, bool slider);
    ~GuiRendererLuaObject() noexcept(false) override;
    const char* ClassName() const override;
    bool IsSlider() const noexcept { return slider_; }
    GuiVisual* KnobVisual() const noexcept { return knob_; }
    // Native pointer overwrite, no refcount, no deletion of displaced visual,
    // no ownership-byte write. Destructor deletes current knob/back/front.
    void SetKnobVisual(GuiVisual*);
    void Draw(WidgetEventFallbackRecord&, events::EventRecord&,
        WidgetEventFallbackContext&) override;
private:
    bool slider_;
    GuiVisual* knob_ = nullptr;
};
// Registry owns one renderer ref per name; replacement retains before release.
// Clear before destroying the DObject registry. Context must survive lua_close.
// Entries contain native name IDs; vector allocation is an explicit host boundary.
class GuiRendererLuaRegistry {
public:
    explicit GuiRendererLuaRegistry(foundation::GlobalNameMap& names) : names_(names) {}
    ~GuiRendererLuaRegistry() noexcept(false);
    void Add(const char*, GuiRendererFactory*);
    void Remove(const char*);
    void Clear();
    GuiRendererLuaObject* Find(const char*) const;
    void AddId(std::int32_t, GuiRendererFactory*);
    void RemoveId(std::int32_t);
    GuiRendererLuaObject* FindId(std::int32_t) const;
    GuiRendererFactory* FindFactory(const char*) const;
    GuiRendererFactory* FindFactoryId(std::int32_t) const;
    // Borrowed descriptor over the SINGLE canonical entry vector. Do not mutate
    // it externally; its address survives vector reallocation. No refs acquired.
    foundation::RawStorage& HookFactories() noexcept { return view_; }
    static foundation::DObject* CreateHook(void* registry, WidgetHookFactoryRecord&,
        WidgetEventFallbackRecord&);
    foundation::GlobalNameMap& Names() const noexcept { return names_; }
    std::size_t Count() const noexcept { return entries_.size(); }
private:
    static GuiRendererFactory* Owner(const WidgetHookFactoryEntry&);
    void RefreshView() noexcept;
    std::vector<WidgetHookFactoryEntry> entries_;
    foundation::RawStorage view_;
    bool mutating_ = false; // recursive mutations are an explicit host boundary
    foundation::GlobalNameMap& names_;
};
struct GuiSliderRendererLuaContext {
    foundation::DObjectRegistry& objects;
    GuiRendererLuaRegistry& renderers;
    GuiRendererVisualBridge visuals;
};
void bindGuiSliderRendererLuaContext(lua_State*, GuiSliderRendererLuaContext&);
int registerGuiSliderRendererLuaBindings(lua_State*);
int registerGuiSliderRendererLuaBindings(lua_State*, GuiSliderRendererLuaContext&);
int registerGuiRendererLuaBindings(lua_State*); // 00865990
int registerStdGuiSliderRendererLuaBindings(lua_State*); // 00880F1C
int guiAddRendererLua(lua_State*); // 0085A7E0, (name, renderer), returns 0
int guiRemoveRendererLua(lua_State*); // 0085AEDC
GuiRendererLuaObject* readGuiRendererLua(lua_State*, int);
void pushGuiRendererLua(lua_State*, GuiRendererLuaObject*);
// Future derived bindings store this base-pointer payload, after verified actual
// GuiRenderer ancestry. Legacy read rejects incompatible semantic subtypes.
GuiRendererFactory* readGuiRendererFactoryLua(lua_State*, int);
void pushGuiRendererFactoryLua(lua_State*, GuiRendererFactory*);
// Lua wrappers retain one HOST DObject ref and release it during host GC/delete.
// Native delete +04 is a no-op; this host lifetime adapter is documented separately.
// Drawing is an explicit host boundary, outside this startup binding slice.
}
