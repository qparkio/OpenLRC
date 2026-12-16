#include "CutsceneLua.h"
#include "../ScriptSys/LuaObjectBinding.h"
#include "../ScriptSys/LuaUserdata.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>
#include <stdexcept>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::cutscene {
namespace {
struct ScriptObject { void* pointer; };
enum class Method { Count, Get, Index, New, Delete, Swap, Clear, Action,
    SelectActor, CloseEditor, SelectAction, Actor, LoadDialog, SaveDialog, Start, PointExists };
struct Closure { CutsceneLuaContext* context; Method method; };
enum class TrackMethod { StartEvent, EndEvent, SetStart, SetEnd, ActorName, Actor,
    SetActor, AddAction, DeleteAction, ClearActions };
struct TrackClosure { CutsceneLuaContext* context; TrackMethod method; };
void ensureType(lua_State* state, const char* typeName, const char* parent = nullptr) {
    if (luaL_newmetatable(state, typeName)) {
        lua_pushstring(state, "__name"); lua_pushstring(state, typeName); lua_settable(state, -3);
        if (parent) { lua_pushstring(state, "__parent"); lua_pushstring(state, parent); lua_settable(state, -3); }
    }
    lua_pop(state, 1);
}
void pushObject(lua_State* state, void* pointer, const char* typeName) {
    if (!pointer) { lua_pushnil(state); return; }
    auto* object = static_cast<ScriptObject*>(lua_newuserdata(state, sizeof(ScriptObject)));
    object->pointer = pointer;
    luaL_getmetatable(state, typeName); lua_setmetatable(state, -2);
}
void* objectArgument(lua_State* state, int index, const char* expected) {
    return dagor::script::objectUserdata(state, index, expected);
}
CutsceneEditorHost& editor(CutsceneLuaContext& context) {
    if (!context.editor) throw std::logic_error("cutscene editor host is required");
    return *context.editor;
}
std::string eventArgument(lua_State* state, CutsceneLuaContext& context) {
    if (lua_type(state, 1) == LUA_TSTRING) return lua_tostring(state, 1);
    if (lua_type(state, 1) != LUA_TNUMBER) return {};
    const double value = std::trunc(lua_tonumber(state, 1));
    const int handle = std::isfinite(value) && value >= -2147483648.0 && value <= 2147483647.0
        ? static_cast<int>(value) : std::numeric_limits<int>::min();
    if (!context.scriptNames) throw std::logic_error("numeric event handle requires the native script-name pool");
    const char* text = context.scriptNames->lookup(handle);
    return text ? text : "";
}
int trackDispatch(lua_State* state) {
    auto& closure = *static_cast<TrackClosure*>(lua_touserdata(state, lua_upvalueindex(1)));
    auto* object = static_cast<ScriptObject*>(objectArgument(state, 1, "CutSceneTrack"));
    if (!object) return luaL_typerror(state, 1, "CutSceneTrack");
    auto* track = static_cast<Track*>(object->pointer);
    if (!track) return luaL_error(state, "null CutSceneTrack"); // native invalid dereference
    lua_remove(state, 1); // 0084F4DC removes self before invoking the member.
    // Perform generated type checks before C++ locals that Lua's error longjmp
    // would otherwise bypass. Native nil is a valid actor/action argument.
    ScriptObject* argument = nullptr;
    const bool actorArgument = closure.method == TrackMethod::SetActor && !lua_isstring(state, 1);
    const bool actionArgument = closure.method == TrackMethod::AddAction ||
        (closure.method == TrackMethod::DeleteAction && !lua_isnumber(state, 1));
    if ((actorArgument || actionArgument) && !lua_isnil(state, 1)) {
        const char* expected = actorArgument ? "CutSceneActor" : "CutSceneAction";
        argument = static_cast<ScriptObject*>(objectArgument(state, 1, expected));
        if (!argument) return luaL_typerror(state, 1, expected);
    }
    char failure[512]{};
    try {
        auto& context = *closure.context;
        switch (closure.method) {
        case TrackMethod::StartEvent: lua_pushstring(state, track->startEvent.c_str()); return 1;
        case TrackMethod::EndEvent: lua_pushstring(state, track->endEvent.c_str()); return 1;
        case TrackMethod::SetStart:
        case TrackMethod::SetEnd:
            // Both native 00804C10 AND 00804CB8 write track+1C. This surprising
            // setEndEvent behavior is preserved, not silently corrected.
            track->startEvent = eventArgument(state, context); return 0;
        case TrackMethod::ActorName:
            lua_pushstring(state, track->actor ? track->actor->name.c_str() : nullptr); return 1;
        case TrackMethod::Actor: pushCutsceneActor(state, track->actor); return 1;
        case TrackMethod::SetActor:
            track->actor = lua_isstring(state, 1) ? context.document.actors.find(lua_tostring(state, 1))
                : argument ? static_cast<SceneActor*>(argument->pointer) : nullptr;
            return 0; // Original neither clears actions nor checks compatibility.
        case TrackMethod::AddAction: {
            auto* action = argument ? static_cast<SceneAction*>(argument->pointer) : nullptr;
            if (!action) { track->actions.emplace_back(); return 0; }
            for (auto it = context.pendingActions.begin(); it != context.pendingActions.end(); ++it)
                if (it->get() == action) {
                    track->actions.push_back(std::move(*it)); context.pendingActions.erase(it); return 0;
                }
            // Native raw-pointer append permits duplicate ownership and later
            // double-deletes it. The portable owner rejects that invalid domain.
            throw std::invalid_argument("action is already owned or was not selected in this context");
        }
        case TrackMethod::DeleteAction: {
            SceneAction* action = argument ? static_cast<SceneAction*>(argument->pointer) : nullptr;
            if (lua_isnumber(state, 1)) {
                const int index = cutsceneLuaIndex(lua_tonumber(state, 1));
                action = index >= 0 && static_cast<std::size_t>(index) < track->actions.size()
                    ? track->actions[index].get() : nullptr;
            }
            // 00806198 obtains an indexed pointer, then removes its FIRST
            // occurrence. An invalid index can therefore remove a null entry.
            for (auto it = track->actions.begin(); it != track->actions.end(); ++it)
                if (it->get() == action) { track->actions.erase(it); break; }
            return 0;
        }
        case TrackMethod::ClearActions:
            std::vector<std::unique_ptr<SceneAction>>{}.swap(track->actions); return 0;
        }
    } catch (const std::exception& exception) { std::snprintf(failure, sizeof(failure), "cutscenes: %s", exception.what()); }
    catch (...) { std::snprintf(failure, sizeof(failure), "cutscenes: track operation failed"); }
    lua_pushstring(state, failure); return lua_error(state);
}
int equalObjects(lua_State* state) { // 00615ABC, shared by all three metatables
    const auto* first = static_cast<ScriptObject*>(lua_touserdata(state, 1));
    const auto* second = static_cast<ScriptObject*>(lua_touserdata(state, 2));
    lua_pushboolean(state, first == second || (first && second && first->pointer == second->pointer));
    return 1;
}
int objectToString(lua_State* state) { // 0084FBCC / 00851428 / 00852CC0
    const auto* object = static_cast<ScriptObject*>(lua_touserdata(state, 1));
    // These three CutScene bodies deliberately differ from PropertiesAccess:
    // 0084FC35..0084FCA6 pushes the empty native literal for a live object.
    if (object && object->pointer) lua_pushliteral(state, "");
    else lua_pushfstring(state, "<%s (NULL)>", lua_tostring(state, lua_upvalueindex(1)));
    return 1;
}
int propertyDispatch(lua_State* state) { // Actor/Action generated index/newindex bodies.
    auto& context = *static_cast<CutsceneLuaContext*>(lua_touserdata(state, lua_upvalueindex(1)));
    const char* type = lua_tostring(state, lua_upvalueindex(2));
    const bool assigning = lua_toboolean(state, lua_upvalueindex(3)) != 0;
    auto* object = static_cast<ScriptObject*>(objectArgument(state, 1, type));
    if (!object) return luaL_typerror(state, 1, type);
    if (!object->pointer) return luaL_error(state, "null %s", type); // native invalid dereference
    lua_remove(state, 1);
    char failure[512]{};
    try {
        if (!context.propertyRegistry) throw std::logic_error("cutscene property DObject registry is required");
        auto& properties = std::strcmp(type, "CutSceneActor") == 0
            ? static_cast<SceneActor*>(object->pointer)->properties(*context.propertyRegistry)
            : static_cast<SceneAction*>(object->pointer)->properties(*context.propertyRegistry);
        return dagor::script::LuaObjectBinding(type, true)
            .dispatch(state, properties, context.propertyCodec, assigning);
    } catch (const std::exception& exception) { std::snprintf(failure, sizeof(failure), "%s", exception.what()); }
    lua_pushstring(state, failure); return lua_error(state);
}
void registerClass(lua_State* state, const char* name) {
    ensureType(state, name);
    dagor::script::ensureGlobalTable(state, name, false);
    luaL_getmetatable(state, name);
    lua_pushliteral(state, "__parent"); lua_pushliteral(state, ""); lua_settable(state, -3);
    lua_pushliteral(state, "__metatable"); lua_getglobal(state, name); lua_settable(state, -3);
    lua_pushliteral(state, "__eq"); lua_pushcfunction(state, equalObjects); lua_settable(state, -3);
    lua_pushliteral(state, "__tostring"); lua_pushstring(state, name); lua_pushcclosure(state, objectToString, 1); lua_settable(state, -3);
    // No __gc exists in original 0087720C/00877BBC/00878538. Only Actor and
    // Action receive property dispatch: Track's native index calls a destructor
    // via slot 0 (see the instruction-level repro).
    lua_pop(state, 1);
}
int dispatch(lua_State* state) {
    auto& closure = *static_cast<Closure*>(lua_touserdata(state, lua_upvalueindex(1)));
    auto& context = *closure.context;
    auto& document = context.document;
    // These two generated wrappers validate userdata before constructing any
    // C++ owners, so a Lua type-error longjmp cannot skip their destructors.
    ScriptObject* trackObject = nullptr;
    if (closure.method == Method::Index || closure.method == Method::SelectAction) {
        trackObject = static_cast<ScriptObject*>(objectArgument(state, 1, "CutSceneTrack"));
        if (!lua_isnil(state, 1) && !trackObject) return luaL_typerror(state, 1, "CutSceneTrack");
    }
    char failure[512]{};
    try {
        switch (closure.method) {
        case Method::Count: lua_pushnumber(state, static_cast<double>(document.tracks.size())); return 1;
        case Method::Get: pushCutsceneTrack(state, document.tracks.at(cutsceneLuaIndex(lua_tonumber(state, 1)))); return 1;
        case Method::Index:
            lua_pushnumber(state, lua_isnil(state, 1) ? -1 : document.tracks.indexOf(static_cast<Track*>(trackObject->pointer)) + 1);
            return 1;
        case Method::New: pushCutsceneTrack(state, &document.tracks.append()); return 1;
        case Method::Delete: document.tracks.remove(cutsceneLuaIndex(lua_tonumber(state, 1))); return 0;
        case Method::Swap:
            document.tracks.swap(cutsceneLuaIndex(lua_tonumber(state, 1)), cutsceneLuaIndex(lua_tonumber(state, 2))); return 0;
        case Method::Clear: document.tracks.clear(); return 0;
        case Method::Action: {
            const auto* track = document.tracks.at(cutsceneLuaIndex(lua_tonumber(state, 1)));
            const int action = cutsceneLuaIndex(lua_tonumber(state, 2));
            pushCutsceneAction(state, track && action >= 0 && static_cast<std::size_t>(action) < track->actions.size()
                ? track->actions[action].get() : nullptr);
            return 1;
        }
        case Method::SelectActor: {
            const auto selected = editor(context).chooseActor(state, document.actors);
            const auto* actor = selected.accepted ? document.actors.at(selected.index) : nullptr;
            lua_pushstring(state, actor ? actor->name.c_str() : nullptr); return 1;
        }
        case Method::CloseEditor:
            editor(context).closeSystem();
            if (!context.editorState) throw std::logic_error("native editor Lua state is required");
            dagor::script::callTableFunctionIfPresent(context.editorState, "csedit", "Hide"); return 0;
        case Method::SelectAction: {
            auto* track = trackObject ? static_cast<Track*>(trackObject->pointer) : nullptr;
            if (!track || !track->actor) { lua_pushnil(state); return 1; }
            std::vector<std::string> choices;
            for (int i = 0; i < track->actor->listedActionCount(); ++i) choices.emplace_back(track->actor->listedAction(i));
            const int selected = editor(context).chooseAction(state, choices);
            if (selected < 0 || static_cast<std::size_t>(selected) >= choices.size()) lua_pushnil(state);
            else {
                if (!track->actor) throw std::logic_error("native action chooser lost its actor");
                auto action = track->actor->createAction(track->actor->listedAction(selected));
                pushPendingCutsceneAction(state, context, std::move(action));
            }
            return 1; // Native does not append this new action to the track.
        }
        case Method::Actor: {
            const char* name = lua_tostring(state, 1);
            pushCutsceneActor(state, document.actors.find(name ? name : "")); return 1;
        }
        case Method::LoadDialog:
        case Method::SaveDialog: {
            const char* text = lua_tostring(state, 1);
            const std::string previous = text ? text : "";
            std::string path = previous;
            if (editor(context).chooseFile(state, path, lua_tostring(state, 2))) {
                if (!context.files) throw std::logic_error("cutscene document file host is required");
                if (closure.method == Method::LoadDialog) document.loadFile(path.c_str(), *context.files);
                else document.saveFile(path.c_str(), *context.files);
                lua_pushstring(state, path.c_str());
            } else lua_pushstring(state, previous.c_str());
            return 1;
        }
        case Method::Start: {
            const char* event = lua_tostring(state, 1);
            document.tracks.trigger(event ? event : ""); return 0;
        }
        case Method::PointExists:
            if (!document.points) throw std::logic_error("native pointExists requires the external point list");
            lua_pushboolean(state, document.points->indexOfName(lua_tostring(state, 1)) >= 0); return 1;
        }
    } catch (const std::exception& exception) { std::snprintf(failure, sizeof(failure), "cutscenes: %s", exception.what()); }
    catch (...) { std::snprintf(failure, sizeof(failure), "cutscenes: host operation failed"); }
    lua_pushstring(state, failure); return lua_error(state);
}
} // namespace

int cutsceneLuaIndex(double value) noexcept {
    const double rounded = std::trunc(value - 1.0);
    if (!std::isfinite(rounded) || rounded < -2147483648.0 || rounded > 2147483647.0)
        return std::numeric_limits<int>::min();
    return static_cast<int>(rounded);
}
void* findCutsceneUserdata(lua_State* state, int index, const char* typeName) {
    return dagor::script::findUserdata(state, index, typeName);
}
void pushCutsceneTrack(lua_State* state, Track* track) { pushObject(state, track, "CutSceneTrack"); }
void pushCutsceneActor(lua_State* state, SceneActor* actor) {
    // 008008C8 uses the base binding even when the native actor is derived.
    pushObject(state, actor, "CutSceneActor");
}
void pushCutsceneAction(lua_State* state, SceneAction* action) {
    // All proven action vtables dispatch +30 to 0080076C's base binding.
    pushObject(state, action, "CutSceneAction");
}
void pushPendingCutsceneAction(lua_State* state, CutsceneLuaContext& context, std::unique_ptr<SceneAction> action) {
    if (!action) { lua_pushnil(state); return; }
    auto* pointer = action.get();
    context.pendingActions.push_back(std::move(action));
    pushObject(state, pointer, "CutSceneAction");
}
void registerCutsceneBindings(lua_State* state, CutsceneLuaContext& context) {
    dagor::script::registerPropertyBindings(state, context.propertyCodec);
    registerClass(state, "CutSceneTrack"); registerClass(state, "CutSceneActor");
    ensureType(state, "CutSceneMovingPointActor", "CutSceneActor");
    ensureType(state, "CutSceneCameraActor", "CutSceneActor");
    registerClass(state, "CutSceneAction"); ensureType(state, "CutSceneCameraAction", "CutSceneAction");
    ensureType(state, "CutSceneMovingPointAction", "CutSceneAction");
    for (const char* type : {"CutSceneCameraActionMove", "CutSceneCameraActionOrientation", "CutSceneCameraActionPointing", "CutSceneCameraActionChangeFov"})
        ensureType(state, type, "CutSceneCameraAction");
    for (const char* type : {"CutSceneActor", "CutSceneAction"}) {
        luaL_getmetatable(state, type);
        for (bool assigning : {false, true}) {
            lua_pushstring(state, assigning ? "__newindex" : "__index");
            lua_pushlightuserdata(state, &context); lua_pushstring(state, type);
            lua_pushboolean(state, assigning); lua_pushcclosure(state, propertyDispatch, 3);
            lua_settable(state, -3);
        }
        lua_pop(state, 1);
    }
    const struct { const char* name; TrackMethod method; } trackMethods[] = {
        {"getStartEvent",TrackMethod::StartEvent},{"getEndEvent",TrackMethod::EndEvent},
        {"setStartEvent",TrackMethod::SetStart},{"setEndEvent",TrackMethod::SetEnd},
        {"getActorName",TrackMethod::ActorName},{"getActor",TrackMethod::Actor},
        {"setActor",TrackMethod::SetActor},{"addAction",TrackMethod::AddAction},
        {"deleteAction",TrackMethod::DeleteAction},{"clearActions",TrackMethod::ClearActions}
    };
    for (const auto& method : trackMethods) {
        lua_getglobal(state, "CutSceneTrack"); lua_pushstring(state, method.name);
        auto* closure = static_cast<TrackClosure*>(lua_newuserdata(state, sizeof(TrackClosure)));
        closure->context = &context; closure->method = method.method;
        lua_pushcclosure(state, trackDispatch, 1); lua_settable(state, -3); lua_pop(state, 1);
    }
    dagor::script::ensureGlobalTable(state, "cutscenes", false);
    const struct { const char* name; Method method; } methods[] = {
        {"getTrackCount",Method::Count},{"getTrack",Method::Get},{"getTrackIndex",Method::Index},
        {"newTrack",Method::New},{"deleteTrack",Method::Delete},{"swapTracks",Method::Swap},
        {"clearTracks",Method::Clear},{"getAction",Method::Action},{"selectActor",Method::SelectActor},
        {"closeEditorSystem",Method::CloseEditor},{"selectAction",Method::SelectAction},{"getActor",Method::Actor},
        {"loadTracksDialog",Method::LoadDialog},{"saveTracksDialog",Method::SaveDialog},
        {"startTracks",Method::Start},{"pointExists",Method::PointExists}
    };
    for (const auto& method : methods) {
        lua_getglobal(state, "cutscenes"); lua_pushstring(state, method.name);
        auto* closure = static_cast<Closure*>(lua_newuserdata(state, sizeof(Closure)));
        closure->context = &context; closure->method = method.method;
        lua_pushcclosure(state, dispatch, 1); lua_settable(state, -3); lua_pop(state, 1);
    }
}
} // namespace lrc::cutscene
