#include "engine/MtGeomLineSweptSphere.h"
#include "engine/MtIntersect.h"

MtGeomLineSweptSphere::MyDTI MtGeomLineSweptSphere::DTI("MtGeomLineSweptSphere", dtiOf<MtGeomCapsule>(),
                                                        sizeof(MtGeomLineSweptSphere));

MT_NEW_INSTANCE(MtGeomLineSweptSphere)

MtGeomLineSweptSphere::~MtGeomLineSweptSphere() {
}

bool MtGeomLineSweptSphere::vf9C(const MtSphere& sphere, const MtVector3& move, MtRayHit* hit) const {
    MtSphere own = getSphere();
    MtVector3 sweep = getSweep();
    return Unk001a0bcc::FUN_001a395c(own, sphere, sweep, 0, hit, 0);
}

bool MtGeomLineSweptSphere::vfA0(const MtCapsule& capsule, const MtVector3& move, MtRayHit* hit) const {
    MtSphere own = getSphere();
    MtVector3 sweep = getSweep();
    return Unk001a0bcc::FUN_001a33f0(own, capsule, sweep, 0, hit, 0);
}

bool MtGeomLineSweptSphere::vfA4(const MtAABB& box, const MtVector3& move, MtRayHit* hit) const {
    MtSphere own = getSphere();
    MtVector3 sweep = getSweep();
    return Unk001a0bcc::FUN_001a201c(own, box, sweep, 0, hit, 0);
}

bool MtGeomLineSweptSphere::vfA8(const MtOBB& box, const MtVector3& move, MtRayHit* hit) const {
    MtSphere own = getSphere();
    MtVector3 sweep = getSweep();
    return Unk001a0bcc::FUN_001a15b4(own, box, sweep, 0, hit, 0);
}

bool MtGeomLineSweptSphere::vfAC(const MtPlane& plane, const MtVector3& move, MtRayHit* hit) const {
    MtSphere own = getSphere();
    MtVector3 sweep = getSweep();
    return Unk001a0bcc::FUN_001a30a4(own, plane, sweep, 0, hit, 0);
}

bool MtGeomLineSweptSphere::vfB0(const MtPlaneXZ& plane, const MtVector3& move, MtRayHit* hit) const {
    MtSphere own = getSphere();
    MtVector3 sweep = getSweep();
    return Unk001a0bcc::FUN_001a3704(own, plane, sweep, 0, hit, 0);
}

bool MtGeomLineSweptSphere::vfB4(const MtTriangle& triangle, const MtVector3& move, MtRayHit* hit) const {
    MtSphere own = getSphere();
    MtVector3 sweep = getSweep();
    return Unk001a0bcc::FUN_001a0d50(own, triangle, sweep, 0, hit, 0);
}

bool MtGeomLineSweptSphere::vfB8(const MtSphere& sphere, const MtVector3& move, const MtVector3& sphereMove,
                                 MtRayHit* hit, MtRayHit* sphereHit) const {
    MtSphere own = getSphere();
    MtVector3 sweep = getSweep();
    return Unk001a0bcc::FUN_001b7690(own, sphere, sweep, sphereMove, 0, hit, sphereHit);
}

bool MtGeomLineSweptSphere::vfBC(const MtCapsule& capsule, const MtVector3& move, const MtVector3& capsuleMove,
                                 MtRayHit* hit, MtRayHit* capsuleHit) const {
    MtSphere own = getSphere();
    MtVector3 sweep = getSweep();
    return Unk001a0bcc::FUN_001b743c(own, capsule, sweep, capsuleMove, 0, hit, capsuleHit);
}
