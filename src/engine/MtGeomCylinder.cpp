#include "engine/MtCylinder.h"
#include "engine/MtGeomCylinder.h"
#include "engine/MtIntersect.h"
#include "engine/MtMatrix.h"
#include "engine/MtPropertyList.h"

#include <math.h>

// The names of these three are ours.
static inline MtVector3 scaled(const MtVector3& v, f32 s) {
    return MtVector3(v.x * s, v.y * s, v.z * s);
}
static inline MtVector3 sum(const MtVector3& a, const MtVector3& b) {
    return MtVector3(a.x + b.x, a.y + b.y, a.z + b.z);
}
static inline void set(MtFloat3& out, const MtVector3& v) {
    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
}

MT_NEW_INSTANCE(MtGeomCylinder)

MtGeomCylinder::~MtGeomCylinder() {
}

void MtGeomCylinder::vf10(MtPropertyList* list) {
    MtGeomConvex::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mCylinder", &mCylinder));
}

void MtGeomCylinder::vf18(Unk002223f4& source) {
    for (u32 i = 0; i < 4; i++) {
        mCylinder.p0[i] = source.vf20();
        mCylinder.p1[i] = source.vf20();
    }
    mCylinder.r = source.vf20();
}

void MtGeomCylinder::vf20(MtAABB* box) const {
    mCylinder.FUN_006b0844(box);
}

void MtGeomCylinder::vf24(MtSphere* sphere) const {
    MtVector3 p0 = mCylinder.p0;
    MtVector3 p1 = mCylinder.p1;
    MtVector3 d = p1 - p0;
    set(sphere->pos, sum(p0, scaled(d, 0.5f)));
    sphere->r = mCylinder.r + d.length() * 0.5f;
}

// The radius grows with the longest of the matrix's first three rows.
#ifdef NON_MATCHING
void MtGeomCylinder::vf2C(const MtGeometry& other, const MtMatrix& m) {
    const MtCylinder& c = static_cast<const MtGeomCylinder&>(other).mCylinder;
    MtVector3 p0 = transform(m, c.p0);
    MtVector3 p1 = transform(m, c.p1);
    f32 a = lengthSq(m.v[0]), b = lengthSq(m.v[1]), d = lengthSq(m.v[2]);
    f32 scale = sqrtf(a > b ? maxOf(a, d) : maxOf(b, d));
    mCylinder = MtCylinder(p0, p1, c.r * scale);
}
#endif

void MtGeomCylinder::vf30(const MtGeometry& other) {
    mCylinder = static_cast<const MtGeomCylinder&>(other).mCylinder;
}

bool MtGeomCylinder::vf34(const MtVector3& point) const {
    return MtCylinder::FUN_001bddc0(mCylinder, point);
}

bool MtGeomCylinder::vf38(const MtLine& line) const {
    return Unk001a0bcc::FUN_001bd6a0(mCylinder, line);
}

bool MtGeomCylinder::vf3C(const MtRay& ray) const {
    return Unk001a0bcc::FUN_001bd024(mCylinder, ray);
}

bool MtGeomCylinder::vf40(const MtLineSegment& segment) const {
    return Unk001a0bcc::FUN_001bc590(mCylinder, segment);
}

bool MtGeomCylinder::vf44(const MtSphere& sphere) const {
    return Unk001a0bcc::FUN_001bdbf8(mCylinder, sphere);
}

bool MtGeomCylinder::vf48(const MtCapsule& capsule) const {
    return Unk001a0bcc::FUN_001bdcf4(mCylinder, capsule);
}

bool MtGeomCylinder::vf4C(const MtAABB& box) const {
    return Unk001a0bcc::FUN_001bd298(mCylinder, box);
}

bool MtGeomCylinder::vf50(const MtOBB& box) const {
    return Unk001a0bcc::FUN_001bc8c8(mCylinder, box);
}

bool MtGeomCylinder::vf54(const MtPlane& plane) const {
    return Unk001a0bcc::FUN_001bd914(mCylinder, plane);
}

bool MtGeomCylinder::vf58(const MtPlaneXZ& plane) const {
    return false;
}

bool MtGeomCylinder::vf5C(const MtTriangle& triangle) const {
    return Unk001a0bcc::FUN_001bbfe8(mCylinder, triangle);
}

bool MtGeomCylinder::vf64(const MtLine& line, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a72a0(mCylinder, line, hit, 0);
}

bool MtGeomCylinder::vf68(const MtRay& ray, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a6a80(mCylinder, ray, hit, 0);
}

bool MtGeomCylinder::vf6C(const MtLineSegment& segment, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a5c94(mCylinder, segment, hit, 0);
}

bool MtGeomCylinder::vf70(const MtSphere& sphere, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a75f4(mCylinder, sphere, hit, 0);
}

bool MtGeomCylinder::vf74(const MtCapsule& capsule, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a7740(mCylinder, capsule, hit, 0);
}

bool MtGeomCylinder::vf78(const MtAABB& box, MtRayHit* hit) const {
    return false;
}

bool MtGeomCylinder::vf7C(const MtOBB& box, MtRayHit* hit) const {
    return false;
}

bool MtGeomCylinder::vf80(const MtPlane& plane, MtRayHit* hit) const {
    return false;
}

bool MtGeomCylinder::vf84(const MtPlaneXZ& plane, MtRayHit* hit) const {
    return false;
}

bool MtGeomCylinder::vf88(const MtTriangle& triangle, MtRayHit* hit) const {
    return false;
}

bool MtGeomCylinder::vf8C(const MtSphere& sphere, MtRayHit* hit) const {
    return false;
}

bool MtGeomCylinder::vf90(const MtCapsule& capsule, MtRayHit* hit) const {
    return false;
}

bool MtGeomCylinder::vf94(const MtAABB& box, MtRayHit* hit) const {
    return false;
}

bool MtGeomCylinder::vf98(const MtOBB& box, MtRayHit* hit) const {
    return false;
}

bool MtGeomCylinder::vf9C(const MtSphere& sphere, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomCylinder::vfA0(const MtCapsule& capsule, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomCylinder::vfA4(const MtAABB& box, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomCylinder::vfA8(const MtOBB& box, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomCylinder::vfAC(const MtPlane& plane, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomCylinder::vfB0(const MtPlaneXZ& plane, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomCylinder::vfB4(const MtTriangle& triangle, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomCylinder::vfB8(const MtSphere& sphere, const MtVector3& move, const MtVector3& sphereMove, MtRayHit* hit,
                          MtRayHit* sphereHit) const {
    return false;
}

bool MtGeomCylinder::vfBC(const MtCapsule& capsule, const MtVector3& move, const MtVector3& capsuleMove, MtRayHit* hit,
                          MtRayHit* capsuleHit) const {
    return false;
}
