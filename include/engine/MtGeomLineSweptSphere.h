#ifndef ENGINE_MT_GEOM_LINE_SWEPT_SPHERE_H
#define ENGINE_MT_GEOM_LINE_SWEPT_SPHERE_H

#include "engine/MtGeomCapsule.h"

// A capsule whose tests against a moving shape take it for a sphere at p0 that moves to p1.
class MtGeomLineSweptSphere : public MtGeomCapsule {
    MT_CLASS(MtGeomLineSweptSphere)

    MtGeomLineSweptSphere() {
        mType = 19;
    }
    virtual ~MtGeomLineSweptSphere();
    virtual bool vf9C(const MtSphere& sphere, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA0(const MtCapsule& capsule, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA4(const MtAABB& box, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA8(const MtOBB& box, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfAC(const MtPlane& plane, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfB0(const MtPlaneXZ& plane, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfB4(const MtTriangle& triangle, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfB8(const MtSphere& sphere, const MtVector3& move, const MtVector3& sphereMove, MtRayHit* hit,
                      MtRayHit* sphereHit) const;
    virtual bool vfBC(const MtCapsule& capsule, const MtVector3& move, const MtVector3& capsuleMove, MtRayHit* hit,
                      MtRayHit* capsuleHit) const;
    virtual void vfE0(); // one more slot than the capsule's table, empty in the image

    // The sphere at p0, and the way to p1. The names are ours.
    MtSphere getSphere() const {
        f32 r = mCapsule.r;
        f32 x = mCapsule.p0.x;
        f32 y = mCapsule.p0.y;
        f32 z = mCapsule.p0.z;
        MtSphere sphere;
        sphere.pos.x = x;
        sphere.pos.y = y;
        sphere.pos.z = z;
        sphere.r = r;
        return sphere;
    }
    MtVector3 getSweep() const {
        return mCapsule.p1 - mCapsule.p0;
    }
};

#endif
