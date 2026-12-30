#include "engine/MtGeometry.h"
#include "engine/MtIntersect.h"
#include "engine/MtPropertyList.h"

MtGeomAABB::MyDTI MtGeomAABB::DTI("MtGeomAABB", dtiOf<MtGeomConvex>(), sizeof(MtGeomAABB));

MT_NEW_INSTANCE(MtGeomAABB)

void MtGeomAABB::vf10(MtPropertyList* list) {
    MtGeomConvex::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Single Param", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "mAABB.minpos", &mAABB.min, MtProperty::ATTR_2000));
    list->FUN_002234b8(MtProperty(this, "mAABB.maxpos", &mAABB.max, MtProperty::ATTR_2000));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "mAABB", &mAABB));
}

void MtGeomAABB::vf18(Unk002223f4& source) {
    for (u32 i = 0; i < 4; i++) {
        mAABB.min[i] = source.vf20();
        mAABB.max[i] = source.vf20();
    }
}

void MtGeomAABB::vf20(MtAABB* box) const {
    *box = mAABB;
}

// The middle of the box. The name is ours.
static inline MtVector3 center(const MtAABB& box) {
    return (box.min + box.max) * 0.5f;
}

void MtGeomAABB::vf24(MtSphere* sphere) const {
    sphere->pos = center(mAABB);
    sphere->r = (mAABB.max - center(mAABB)).length();
}

void MtGeomAABB::vf30(const MtGeometry& other) {
    mAABB = static_cast<const MtGeomAABB&>(other).mAABB;
}

// Whether the point is in the box or on its faces. The name is ours.
static inline bool contains(const MtAABB& box, const MtVector3& point) {
    if (point.x < box.min.x || point.z < box.min.z) {
        return false;
    }
    if (point.x > box.max.x || point.z > box.max.z) {
        return false;
    }
    if (point.y < box.min.y || point.y > box.max.y) {
        return false;
    }
    return true;
}

bool MtGeomAABB::vf34(const MtVector3& point) const {
    return contains(mAABB, point);
}

bool MtGeomAABB::vf38(const MtLine& line) const {
    return Unk001a0bcc::FUN_001c43b0(mAABB, line);
}

bool MtGeomAABB::vf3C(const MtRay& ray) const {
    return Unk001a0bcc::FUN_001c4104(mAABB, ray);
}

bool MtGeomAABB::vf40(const MtLineSegment& segment) const {
    return Unk001a0bcc::FUN_001c3bd0(mAABB, segment);
}

bool MtGeomAABB::vf44(const MtSphere& sphere) const {
    return Unk001a0bcc::FUN_001c46d0(mAABB, sphere);
}

bool MtGeomAABB::vf48(const MtCapsule& capsule) const {
    return Unk001a0bcc::FUN_001c5e34(capsule, mAABB);
}

bool MtGeomAABB::vf4C(const MtAABB& box) const {
    if (mAABB.min.x > box.max.x || mAABB.max.x < box.min.x || mAABB.min.z > box.max.z || mAABB.max.z < box.min.z ||
        mAABB.min.y > box.max.y || mAABB.max.y < box.min.y) {
        return false;
    }
    return true;
}

bool MtGeomAABB::vf50(const MtOBB& box) const {
    return Unk001a0bcc::FUN_001c3fb8(mAABB, box);
}

bool MtGeomAABB::vf54(const MtPlane& plane) const {
    return Unk001a0bcc::FUN_001c461c(mAABB, plane);
}

bool MtGeomAABB::vf58(const MtPlaneXZ&) const {
    return false;
}

bool MtGeomAABB::vf5C(const MtTriangle& triangle) const {
    return Unk001a0bcc::FUN_001bf2ac(triangle, mAABB);
}

bool MtGeomAABB::vf64(const MtLine& line, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b1518(mAABB, line, hit, 0);
}

bool MtGeomAABB::vf68(const MtRay& ray, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b144c(mAABB, ray, hit, 0);
}

bool MtGeomAABB::vf6C(const MtLineSegment& segment, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b08d4(mAABB, segment, hit, 0);
}

bool MtGeomAABB::vf70(const MtSphere& sphere, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b5224(sphere, mAABB, 0, hit);
}

bool MtGeomAABB::vf74(const MtCapsule& capsule, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b1a14(mAABB, capsule, hit, 0);
}

bool MtGeomAABB::vf78(const MtAABB& box, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b21b0(mAABB, box, hit, 0, true, true);
}

bool MtGeomAABB::vf7C(const MtOBB& box, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b12c8(mAABB, box, hit, 0);
}

bool MtGeomAABB::vf80(const MtPlane& plane, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b15d8(mAABB, plane, hit, 0, false);
}

bool MtGeomAABB::vf84(const MtPlaneXZ& plane, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b1b58(mAABB, plane, hit, 0);
}

bool MtGeomAABB::vf88(const MtTriangle& triangle, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a8db0(triangle, mAABB, 0, hit);
}

bool MtGeomAABB::vf8C(const MtSphere& sphere, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001ba1a8(mAABB, sphere, hit, 0);
}

bool MtGeomAABB::vf90(const MtCapsule& capsule, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001bb190(capsule, mAABB, 0, hit);
}

bool MtGeomAABB::vf94(const MtAABB&, MtRayHit*) const {
    return false;
}

bool MtGeomAABB::vf98(const MtOBB&, MtRayHit*) const {
    return false;
}

bool MtGeomAABB::vf9C(const MtSphere& sphere, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_0019ea58(mAABB, sphere, move, 0, hit, 0);
}

bool MtGeomAABB::vfA0(const MtCapsule& capsule, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_0019ebf4(mAABB, capsule, move, 0, hit, 0);
}

bool MtGeomAABB::vfA4(const MtAABB& box, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_0019ede0(mAABB, box, move, 0, hit, 0);
}

bool MtGeomAABB::vfA8(const MtOBB& box, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_0019e61c(mAABB, box, move, 0, hit, 0);
}

bool MtGeomAABB::vfAC(const MtPlane& plane, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_0019e7b0(mAABB, plane, move, 0, hit, 0);
}

bool MtGeomAABB::vfB0(const MtPlaneXZ& plane, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_0019ed88(mAABB, plane, move, 0, hit, 0);
}

bool MtGeomAABB::vfB4(const MtTriangle& triangle, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_0019e178(mAABB, triangle, move, 0, hit, 0, 0.0001f);
}

// The corner of the box furthest along dir.
// Differs from the original in the stores' order: it writes w after x, y and z, from the register it then compares
// dir with.
#ifdef NON_MATCHING
MtVector4 MtGeomAABB::vfC8(const MtVector3& dir) const {
    MtVector4 point(mAABB.min, 0.0f);
    if (dir.x > 0.0f) {
        point.x = mAABB.max.x;
    }
    if (dir.y > 0.0f) {
        point.y = mAABB.max.y;
    }
    if (dir.z > 0.0f) {
        point.z = mAABB.max.z;
    }
    return point;
}
#endif
