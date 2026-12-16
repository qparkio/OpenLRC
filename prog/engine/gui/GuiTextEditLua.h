#pragma once
#include "GuiNodeLua.h"
#include "GuiTextEdit.h"

namespace lrc::gui {
// All services outlive the VM, graph, borrowed property wrappers and callbacks.
struct GuiTextEditLuaContext {
    GuiNodeLuaContext& node;
    GuiTextEditContext& editor;
    std::int32_t& textEditClass; // 00933B54, CLSID_GuiTextEdit in handlerNames
};
// One actual allocator-backed 0x250 editor. GuiNode holds an aliasing owner
// of Storage; its destruction callback deletes the editor exactly once.
class GuiTextEditNode final : public GuiNode {
public:
    explicit GuiTextEditNode(GuiTextEditLuaContext&);
    ~GuiTextEditNode() noexcept(false) override;
    const char* ClassName() const override {return "GuiTextEdit";}
    GuiTextEdit& editor() noexcept;
    GuiTextEditLuaContext& textEditContext() noexcept;
    dagor::script::PropertyAccess& properties() override;
    std::int32_t dispatch(events::EventRecord&) override;
    void initControlHandlers() override; // 006073A0: six genuine callbacks
    void setLuaWrapperOwned(bool) override; // derived byte +204
    std::int32_t acquireHandlerClass() override; // 00605538
    bool isHandlerClass(std::int32_t consumed) override; // 00605288
private:
    struct Storage;
    GuiTextEditNode(GuiTextEditLuaContext&,std::shared_ptr<Storage>);
    Storage* storage_; // borrowed; base alias retains it through cleanup
};
void bindGuiTextEditLuaContext(lua_State*,GuiTextEditLuaContext&);
GuiTextEditLuaContext& guiTextEditLuaContext(lua_State*);
GuiTextEditNode* readGuiTextEditLua(lua_State*,int);
void pushGuiTextEditLua(lua_State*,GuiTextEditNode*);
int registerGuiTextEditLuaBindings(lua_State*); // 0086A324; inherits 27 Node methods
int registerGuiTextEditLuaBindings(lua_State*,GuiTextEditLuaContext&);
}
