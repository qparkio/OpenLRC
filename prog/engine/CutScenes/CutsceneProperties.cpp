#include "CutsceneProperties.h"
#include "../recovery/foundation_dobject.h"
#include <cmath>

namespace lrc::cutscene {
using dagor::script::PropertyType;
namespace {
class CachedActorProperties final : public foundation::DObject, public ActorProperties {
public:
    CachedActorProperties(SceneActor& actor, foundation::DObjectRegistry& registry)
        : DObject(registry), ActorProperties(actor) {}
    const char* ClassName() const override { return "PropertiesAccess"; } // 005D3598
};
class CachedActionProperties final : public foundation::DObject, public ActionProperties {
public:
    CachedActionProperties(SceneAction& action, foundation::DObjectRegistry& registry)
        : DObject(registry), ActionProperties(action) {}
    const char* ClassName() const override { return "PropertiesAccess"; } // 005D3598
};
}
dagor::script::PropertyAccess& SceneActor::properties(foundation::DObjectRegistry& registry) {
    // 00806C44 / 0080B1AC: original temporary-reference and cache assignment.
    if (!properties_.get()) {
        auto* descriptor = new CachedActorProperties(*this, registry);
        descriptor->AddRef();
        properties_.reset(descriptor, descriptor);
        descriptor->Release();
    }
    return *properties_.get();
}
dagor::script::PropertyAccess& SceneAction::properties(foundation::DObjectRegistry& registry) {
    // 0080419C / 0080B2AC / 0080B8E0 / 0080BBD0 share this lazy pattern.
    if (!properties_.get()) {
        auto* descriptor = new CachedActionProperties(*this, registry);
        descriptor->AddRef();
        properties_.reset(descriptor, descriptor);
        descriptor->Release();
    }
    return *properties_.get();
}

PropertyType ActorProperties::type(int index) const {
    return index==0 || index==1 ? PropertyType::String : PropertyType::Missing;
}
const char* ActorProperties::name(int index) const {
    return index==0 ? "name" : index==1 ? "className" : nullptr;
}
const char* ActorProperties::getString(int index) const {
    if(index==0) return actor_.name.c_str();
    if(index==1) return actor_.kind()==ActorKind::MovingPoint ? "CutSceneMovingPointActor" : "CutSceneCameraActor";
    return nullptr;
}

int ActionProperties::count() const {
    switch(action_.kind()) {
    case ActionKind::MovingPoint:return 5; // 00808E9C
    case ActionKind::CameraMove:
    case ActionKind::CameraOrientation:return 4; // 0080A784
    case ActionKind::CameraPointing:
    case ActionKind::CameraFov:return 6; // 0080A8CC
    }
    return 0;
}
PropertyType ActionProperties::type(int index) const {
    // 00808ECC base, 00808EA4 mover, 0080A78C camera, 0080A8D4 extended.
    if(index==0) return PropertyType::String;
    if(index==1 || index==2) return PropertyType::Real;
    if(action_.kind()==ActionKind::MovingPoint) {
        if(index==3)return PropertyType::Integer;
        if(index==4)return PropertyType::String;
    } else {
        if(index==3)return PropertyType::String;
        if(index>=4 && index<=5 && (action_.kind()==ActionKind::CameraPointing || action_.kind()==ActionKind::CameraFov))
            return PropertyType::Real;
    }
    return PropertyType::Missing;
}
const char* ActionProperties::name(int index) const {
    if(index==0)return "name";
    if(index==1)return "startTime";
    if(index==2)return "duration";
    switch(action_.kind()) {
    case ActionKind::MovingPoint:
        return index==3?"movingType":index==4?"targetPointName":nullptr;
    case ActionKind::CameraPointing:
        if(index==4)return "start_wheeling";
        if(index==5)return "end_wheeling";
        break;
    case ActionKind::CameraFov:
        if(index==4)return "start_changing_fov";
        if(index==5)return "end_changing_fov";
        break;
    default:break;
    }
    return index==3?"name_of_moving_point":nullptr;
}
int ActionProperties::getInteger(int index) const {
    return action_.kind()==ActionKind::MovingPoint && index==3 ? action_.movingPoint()->movingType : 0;
}
float ActionProperties::baseReal(int index) const {
    return index==1?action_.timing().startTime:index==2?action_.timing().duration:0;
}
float ActionProperties::getReal(int index) const {
    if(action_.kind()==ActionKind::CameraPointing) {
        const auto& camera=static_cast<const CameraPointing&>(*action_.camera());
        if(index==4)return camera.rollStart;
        if(index==5)return camera.rollEnd;
    } else if(action_.kind()==ActionKind::CameraFov) {
        const auto& camera=static_cast<const CameraChangeFov&>(*action_.camera());
        if(index==4)return projectionToFov(camera.projectionStart);
        if(index==5)return projectionToFov(camera.projectionEnd);
    }
    return baseReal(index);
}
const char* ActionProperties::getString(int index) const {
    if(index==0)return action_.classId();
    if(action_.kind()==ActionKind::MovingPoint)
        return index==4?action_.movingPoint()->targetPointName.c_str():nullptr;
    return index==3?action_.camera()->movingPointName.c_str():nullptr;
}
bool ActionProperties::setInteger(int index,int value) {
    if(action_.kind()!=ActionKind::MovingPoint || index!=3)return false;
    action_.movingPoint()->movingType=value;return true;
}
bool ActionProperties::setReal(int index,float value) {
    const auto kind=action_.kind();
    if(kind==ActionKind::CameraPointing || kind==ActionKind::CameraFov) {
        if(index==4 || index==5) {
            if(kind==ActionKind::CameraPointing) {
                auto& camera=static_cast<CameraPointing&>(*action_.camera());
                const float radians=static_cast<float>(double(value)*0.01745329238474369f);
                (index==4?camera.rollStart:camera.rollEnd)=radians;
            } else {
                auto& camera=static_cast<CameraChangeFov&>(*action_.camera());
                (index==4?camera.projectionStart:camera.projectionEnd)=fovToProjection(value);
            }
            return true;
        }
        // Native 0080A960 / 0080AA54 accidentally call the BASE GETTER and
        // convert its previous value to bool; they do NOT update start/duration.
        // FCOMP unordered sets ZF, so NaN also returns false.
        const float previous=baseReal(index);
        return !std::isnan(previous) && previous!=0;
    }
    if(index==1) {action_.timing().startTime=value;return true;}
    if(index==2) {action_.timing().duration=value;return true;}
    return false;
}
bool ActionProperties::setString(int index,const char* value) {
    if(action_.kind()==ActionKind::MovingPoint) {
        if(index!=4)return false; // 00808FD8 does not delegate to 00806C30.
        action_.movingPoint()->setTargetPointName(value?value:"");return true;
    }
    if(action_.kind()!=ActionKind::MovingPoint && index==3) {
        action_.camera()->movingPointName=value?value:"";return true;
    }
    return index==0; // 00806C30 reports success, deliberately changes nothing.
}
} // namespace lrc::cutscene
