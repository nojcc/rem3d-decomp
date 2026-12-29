#include "engine/MtGeometry.h"

// What a shape that does not override these is given. MtGeometry::vf10 is in MtGeomConvex.cpp.

bool MtGeometry::vf8C(const MtSphere& sphere, MtRayHit* hit) const {
    return false;
}

bool MtGeometry::vf90(const MtCapsule& capsule, MtRayHit* hit) const {
    return false;
}

bool MtGeometry::vf94(const MtAABB& box, MtRayHit* hit) const {
    return false;
}

bool MtGeometry::vf98(const MtOBB& box, MtRayHit* hit) const {
    return false;
}

bool MtGeometry::vf9C(const MtSphere& sphere, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeometry::vfA0(const MtCapsule& capsule, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeometry::vfA4(const MtAABB& box, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeometry::vfA8(const MtOBB& box, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeometry::vfAC(const MtPlane& plane, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeometry::vfB0(const MtPlaneXZ& plane, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeometry::vfB4(const MtTriangle& triangle, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeometry::vfB8(const MtSphere& sphere, const MtVector3& move, const MtVector3& sphereMove, MtRayHit* hit,
                      MtRayHit* sphereHit) const {
    return false;
}

bool MtGeometry::vfBC(const MtCapsule& capsule, const MtVector3& move, const MtVector3& capsuleMove, MtRayHit* hit,
                      MtRayHit* capsuleHit) const {
    return false;
}
