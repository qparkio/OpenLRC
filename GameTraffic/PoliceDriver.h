#pragma once
#include "TrafficConfig.h"
#include "TrafficPerception.h"

// Police behaviour uses the XZ plane. The game still owns all rigid bodies.
struct PoliceFrame {
    Vector2D position, forward, velocity;
    Vector2D player, playerForward, playerVelocity;
    float radius, height;
    const void* self;
    const void* target;
    const std::vector<TrafficObstacle>* neighbours;
    const TrafficWallMap* walls;
};

struct PoliceCommand {
    Vector2D target{};
    float throttle = 0, brake = 0;
    bool handbrake = false;
};

class PoliceDriver {
public:
    // The numbers are shared with collision-control dispatch and tpolice.
    enum Mode { Rear = 1, Front, Intercept, Left, Right, Stop, Path };
    void Reset(int mode);
    PoliceCommand Step(const TrafficPoliceModelConfig&, const PoliceFrame&, bool pursuing, float dt);
    int CurrentMode() const { return mode_; }
private:
    void SetMode(Mode mode);
    Mode mode_ = Front, previous_ = Front;
    float elapsed_ = 0, predictedSpeed_ = 0;
    bool sensorInitialized_ = false;
};
