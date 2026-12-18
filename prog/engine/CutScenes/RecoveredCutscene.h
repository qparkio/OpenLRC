#pragma once

#include <string>

namespace lrc::foundation { class DataBlock; }

// Typed recovery of LRC's CutScenes camera actions and moving-point segments.
// These owning C++ objects are not overlays for the original x86 object layout.
namespace lrc::cutscene {

struct Vec3 { float x = 0, y = 0, z = 0; };
struct Quaternion { float x = 0, y = 0, z = 0, w = 1; };

// The original stores cot(horizontalFovRadians / 2), not an angle, at +2C.
struct CameraState {
    Vec3 position;
    Quaternion orientation;
    float projectionScale = 1;
};

// Required DataBlock boundary. Implementations must preserve native defaults,
// names and float values; this interface does not pretend to parse BLK files.
class Parameters {
public:
    virtual ~Parameters() = default;
    virtual float getReal(const char* name, float fallback) const = 0;
    virtual int getInt(const char* name, int fallback) const = 0;
    virtual bool getBool(const char* name, bool fallback) const = 0;
    virtual Vec3 getVec3(const char* name, Vec3 fallback) const = 0;
    virtual std::string getString(const char* name, const char* fallback) const = 0;
    virtual void setReal(const char* name, float value) = 0;
    virtual void setInt(const char* name, int value) = 0;
    virtual void setBool(const char* name, bool value) = 0;
    virtual void setVec3(const char* name, Vec3 value) = 0;
    virtual void setString(const char* name, const std::string& value) = 0;
};

// Production connection to the recovered original DataBlock implementation.
// The read-only constructor permits load without granting mutation permission.
class DataBlockParameters final : public Parameters {
public:
    explicit DataBlockParameters(foundation::DataBlock& block);
    explicit DataBlockParameters(const foundation::DataBlock& block);
    float getReal(const char*, float) const override;
    int getInt(const char*, int) const override;
    bool getBool(const char*, bool) const override;
    Vec3 getVec3(const char*, Vec3) const override;
    std::string getString(const char*, const char*) const override;
    void setReal(const char*, float) override;
    void setInt(const char*, int) override;
    void setBool(const char*, bool) override;
    void setVec3(const char*, Vec3) override;
    void setString(const char*, const std::string&) override;
private:
    const foundation::DataBlock& input_;
    foundation::DataBlock* output_;
    foundation::DataBlock& output();
};

struct ActionTiming {
    float startTime = 0;
    float duration = 0;
    void load(const Parameters& parameters);             // 00809218
    void save(Parameters& parameters) const;             // 00809104
};

class MovingPointSource {
public:
    virtual ~MovingPointSource() = default;
    virtual Vec3 position() const = 0;
    virtual Quaternion orientation() const = 0;
};

class ActorResolver {
public:
    virtual ~ActorResolver() = default;
    virtual MovingPointSource* findMovingPoint(const std::string& name) = 0;
};

Quaternion cameraEuler(float pitch, float yaw, float roll); // 0080B660: Y * X * Z
Quaternion lookAtDirection(Vec3 direction, float roll);      // 0080B600
Quaternion pointEuler(Vec3 headingAttitudeBank);             // 008A1D48: Y * Z * X
Vec3 pointEulerAngles(Quaternion orientation);               // 008A1DD4
float fovToProjection(float degrees);
float projectionToFov(float projection);

class CameraAction : public ActionTiming {
public:
    virtual ~CameraAction() = default;
    std::string movingPointName;
    // Native action +24..+3F. Supplied by the track/caller, not captured by begin.
    CameraState entryState;
    virtual void load(const Parameters& parameters);     // 0080A590
    virtual void save(Parameters& parameters) const;      // 0080A558
    virtual bool begin(CameraState& camera, ActorResolver& actors) = 0;
    virtual bool update(CameraState& camera, float elapsed, float deltaTime) = 0;
    virtual bool finish(CameraState& camera) = 0;
protected:
    MovingPointSource* source_ = nullptr;
    void resolve(ActorResolver& actors);
    MovingPointSource& source() const;
};

class CameraMove final : public CameraAction {
public:
    bool begin(CameraState&, ActorResolver&) override;    // 0080B3A8
    bool update(CameraState&, float, float) override;     // 0080B434
    bool finish(CameraState&) override;                  // 0080B468
};

class CameraOrientation final : public CameraAction {
public:
    bool begin(CameraState&, ActorResolver&) override;    // 0080B49C
    bool update(CameraState&, float, float) override;     // 0080B4F4
    bool finish(CameraState&) override;                  // 0080B530
};

class CameraPointing final : public CameraAction {
public:
    float rollStart = 0;
    float rollEnd = 0;
    float currentRoll = 0;
    void load(const Parameters&) override;               // 0080BA58
    void save(Parameters&) const override;               // 0080B9E4
    bool begin(CameraState&, ActorResolver&) override;    // 0080B56C
    bool update(CameraState&, float, float) override;     // 0080B7E4
    bool finish(CameraState&) override;                  // 0080B86C
};

class CameraChangeFov final : public CameraAction {
public:
    float projectionStart = 1;
    float projectionEnd = 1;
    void load(const Parameters&) override;               // 0080BD68
    void save(Parameters&) const override;               // 0080BCD4
    bool begin(CameraState&, ActorResolver&) override;    // 0080BB60
    bool update(CameraState&, float, float) override;     // 0080BB9C
    bool finish(CameraState&) override;                  // 0080BBBC
};

class CameraActor {
public:
    CameraState state;
    // Native dispatchers return true regardless of the action return value.
    bool begin(CameraAction&, ActorResolver&);            // 0080B168
    bool update(CameraAction&, float elapsed, float dt);  // 0080B17C
    bool finish(CameraAction&);                          // 0080B198
};

// Shared by the owning editor model and the Win32 cutscene callbacks.
Vec3 offsetAlongLocalZ(Vec3 position, Quaternion orientation, float distance);
void setTangentLength(float& current, float& opposite, bool independent, float value);
void linkTangentOrientations(Quaternion& incoming, Quaternion& outgoing);

struct CubicSegment {
    Vec3 cubic, quadratic, linear, constant;
    static CubicSegment fromBezier(Vec3 a, Vec3 b, Vec3 c, Vec3 d); // 00808410
    Vec3 evaluate(float phase) const;                    // 00808D58
};

// Native point data, setters and key serialization. Cached Euler values correspond
// to the values in the native lazily-created property wrapper, not a GUI widget.
struct PointKey {
    std::string name;
    Vec3 position;
    Quaternion incomingOrientation, outgoingOrientation;
    float incomingTangentLength = 0;
    float outgoingTangentLength = 0;
    bool independentTangents = false;
    bool selected = false;
    Vec3 incomingEuler, outgoingEuler;
    void refreshEuler();                                  // 00806DF4
    void setIncomingOrientation(Quaternion, bool deferEuler = false); // 00806F3C
    void setOutgoingOrientation(Quaternion, bool deferEuler = false); // 00806F88
    void setIncomingLength(float value);                   // 00806FD4
    void setOutgoingLength(float value);                   // 00807008
    void setIndependentTangents(bool value);               // 0080703C
    void load(const Parameters&);                          // 00807588
    void save(Parameters&) const;                          // 00807468
};

class PointResolver {
public:
    virtual ~PointResolver() = default;
    virtual const PointKey* findPoint(const std::string& name) = 0;
};

class MovingPointAction : public ActionTiming {
public:
    int movingType = 0;
    std::string targetPointName;
    void load(const Parameters& parameters);              // 00809130
    void setTargetPointName(std::string name);            // 00808FFC
    const PointKey& target(PointResolver& points);         // 00808500, cached
private:
    const PointKey* target_ = nullptr;
};

class MovingPointActor final : public MovingPointSource {
public:
    Vec3 currentPosition;
    Quaternion currentOrientation;
    float outgoingTangentLength = 0;
    CubicSegment segment;
    Vec3 position() const override { return currentPosition; }
    Quaternion orientation() const override { return currentOrientation; }
    bool begin(MovingPointAction&, PointResolver&);        // 00808914 / 0080893C
    bool update(const MovingPointAction&, float elapsed, float dt); // 00808D08
    bool finish(const MovingPointAction&, PointResolver&); // 00808DD8
};

} // namespace lrc::cutscene
