#pragma once
#include "RecoveredTracks.h"
#include "../ScriptSys/PropertyAccess.h"

namespace lrc::cutscene {

// Typed descriptor bodies from native vtables A13CE0, A13E40/A13EC0,
// A14900, A14980, A14A00. They borrow the same underlying actor/action.
// Lazy descriptor construction/reference counting is a separate lifetime layer.
class ActorProperties : public dagor::script::PropertyAccess {
public:
    explicit ActorProperties(SceneActor& actor) : actor_(actor) {}
    int count() const override { return 2; } // 00803F64
    dagor::script::PropertyType type(int) const override; // 00806D84
    const char* name(int) const override;                 // 00806DA8
    const char* getString(int) const override;            // 00806DCC
private:
    SceneActor& actor_;
};

class ActionProperties : public dagor::script::PropertyAccess {
public:
    explicit ActionProperties(SceneAction& action) : action_(action) {}
    int count() const override;
    dagor::script::PropertyType type(int) const override;
    const char* name(int) const override;
    int getInteger(int) const override;                  // 00808F48
    float getReal(int) const override;
    const char* getString(int) const override;
    bool setInteger(int,int) override;                   // 00808F64
    bool setReal(int,float) override;
    bool setString(int,const char*) override;
private:
    SceneAction& action_;
    float baseReal(int) const;                           // 00806BC4
};

} // namespace lrc::cutscene
