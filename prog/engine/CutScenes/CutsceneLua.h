#pragma once
#include "RecoveredDocument.h"
#include "../ScriptSys/ScriptRuntime.h"
#include "../ScriptSys/LuaProperties.h"

namespace lrc::cutscene {

struct EditorSelection { bool accepted; int index; };
class CutsceneEditorHost {
public:
    virtual ~CutsceneEditorHost() = default;
    // Boundaries for original dialog runner 0089D178 and file selector 00859CF0.
    virtual EditorSelection chooseActor(lua_State*, const ActorRegistry&) = 0;
    virtual int chooseAction(lua_State*, const std::vector<std::string>& classIds) = 0;
    virtual bool chooseFile(lua_State*, std::string& path, const char* request) = 0;
    virtual void closeSystem() = 0; // 006DB9E0; csedit.Hide is called separately.
};
class CutsceneScriptNames {
public:
    virtual ~CutsceneScriptNames() = default;
    // Native 009A1E28 pool: return null for an unreferenced/invalid handle.
    // Numeric arguments to the event setters are pool handles, not strings.
    virtual const char* lookup(int handle) const = 0;
};
struct CutsceneLuaContext {
    SceneDocument& document;
    CutsceneEditorHost* editor = nullptr;
    DocumentFiles* files = nullptr;
    lua_State* editorState = nullptr; // Original global 009B88F0; may differ from caller.
    CutsceneScriptNames* scriptNames = nullptr;
    // The original class registrations have NO __gc. Selected actions must
    // survive collection of any/all Lua wrappers until a track adopts them.
    // Teardown cleanup is an explicit portable boundary for native orphan leaks.
    std::vector<std::unique_ptr<SceneAction>> pendingActions;
    // Required on the first actor/action property access. Registry lifetime
    // exceeds the document and pending actions; Lua wrappers add no reference.
    foundation::DObjectRegistry* propertyRegistry = nullptr;
    dagor::script::LuaPropertyCodec* propertyCodec = nullptr;
};

// Registers all sixteen functions observed in 00803184/0080D2EC. Context and
// document outlive Lua closures. Borrowed userdata retain native identity;
// their object must outlive any operation that dereferences it.
void registerCutsceneBindings(lua_State*, CutsceneLuaContext&);
void pushCutsceneTrack(lua_State*, Track*); // 00803E0C, pointer-sized portable userdata
void pushCutsceneActor(lua_State*, SceneActor*); // actor +3C boundary
void pushCutsceneAction(lua_State*, SceneAction*); // action +30 boundary, borrowed
void pushPendingCutsceneAction(lua_State*, CutsceneLuaContext&, std::unique_ptr<SceneAction>);

// Generated native casting helper 008028C0: exact metatable then __parent chain.
void* findCutsceneUserdata(lua_State*, int index, const char* typeName);
// FISTP after subtracting 1.0; unordered/overflow yield native integer-indefinite.
int cutsceneLuaIndex(double value) noexcept;

} // namespace lrc::cutscene
