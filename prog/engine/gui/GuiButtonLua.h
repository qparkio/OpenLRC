#pragma once
#include "GuiNodeLua.h"
#include "GuiButtonControl.h"
#include "GuiButtonLifecycle.h"

namespace lrc::gui {
// Providers must outlive the VM, the Button graph and attached callbacks.
// Input/capture/sound use the real control composition; missing services fail.
struct GuiButtonLuaContext {
    GuiNodeLuaContext& node;
    GuiButtonLifecycleContext& lifecycle;
    GuiButtonControlContext& control;
    std::int32_t& buttonClass; // acquired CLSID_GuiButton, handler-name map
};

// Semantic facade over one complete 0x1D4 allocation. The base owns an aliasing
// shared_ptr to its node prefix, retaining the full record AND control endpoint
// until full Button destruction and base hub teardown have finished.
class GuiButton final : public GuiNode {
public:
    explicit GuiButton(GuiButtonLuaContext&);
    ~GuiButton() noexcept(false) override;
    const char* ClassName() const override { return "GuiButton"; }
    GuiButtonControlRecord& buttonRecord() noexcept;
    GuiButtonLuaContext& buttonContext() noexcept;
    dagor::script::PropertyAccess& properties() override;
    void initControlHandlers() override; // +20 = 00604F6C
    void setLuaWrapperOwned(bool) override; // +1D0; never base +1A0
    std::int32_t acquireHandlerClass() override;
    bool isHandlerClass(std::int32_t consumed) override;
    GuiVisual* findVisual(std::int32_t&, bool required = false) override;
    GuiVisual* visual(std::size_t slot);
    void setVisual(std::size_t slot, GuiVisual*); // raw overwrite, no D8 clear
    void setClickSound(const char*); // acquire new, store, release old
private:
    struct Storage;
    GuiButton(GuiButtonLuaContext&, std::shared_ptr<Storage>);
    Storage* storage_; // borrowed from base aliasing owner; not a second owner
};
void bindGuiButtonLuaContext(lua_State*, GuiButtonLuaContext&);
GuiButtonLuaContext& guiButtonLuaContext(lua_State*);
GuiButton* readGuiButtonLua(lua_State*, int);
void pushGuiButtonLua(lua_State*, GuiButton*); // borrowed marker clearing
int registerGuiButtonLuaBindings(lua_State*); // 008698D4, 27 inherited + nine
int registerGuiButtonLuaBindings(lua_State*, GuiButtonLuaContext&);
}
