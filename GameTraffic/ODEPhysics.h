// ============================================================================
// Lada Racing Club - GameTraffic.dll (Open Dynamics Engine ODE v0.5 Interface)
// Physics Subsystem Header
// ============================================================================

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <windows.h>

typedef float dReal;
typedef dReal dVector3[4];
typedef dReal dMatrix3[4 * 3];
typedef dReal dQuaternion[4];

struct dxWorld;
struct dxSpace;
struct dxBody;
struct dxGeom;
struct dxJoint;

typedef struct dxWorld* dWorldID;
typedef struct dxSpace* dSpaceID;
typedef struct dxBody* dBodyID;
typedef struct dxGeom* dGeomID;
typedef struct dxJoint* dJointID;

struct dContactGeom {
    dVector3 pos;
    dVector3 normal;
    dReal depth;
    dGeomID g1, g2;
    int side1, side2;
};

struct dSurfaceParameters {
    int mode;
    dReal mu;
    dReal mu2;
    dReal bounce;
    dReal bounce_vel;
    dReal soft_erp;
    dReal soft_cfm;
    dReal motion1, motion2;
    dReal slip1, slip2;
};

struct dContact {
    dSurfaceParameters surface;
    dContactGeom geom;
    dVector3 fdir1;
};

class CODEPhysics {
public:
    CODEPhysics();
    ~CODEPhysics();

    bool Initialize();
    void Shutdown();

    void Step(float dt);
    void QuickStep(float dt);

    dWorldID GetWorld() const { return m_world; }
    dSpaceID GetSpace() const { return m_space; }

    void SetGravity(float gx, float gy, float gz);

private:
    dWorldID m_world;
    dSpaceID m_space;
    bool m_initialized;
};
