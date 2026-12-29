#include "engine/MtCapsule.h"
#include "engine/MtGeomCapsule.h"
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

// Take the same amount from every component, and add it. Ours: MtVector3 itself is not known to have these.
static inline MtVector3& operator-=(MtVector3& v, f32 amount) {
    v.x -= amount;
    v.y -= amount;
    v.z -= amount;
    return v;
}
static inline MtVector3& operator+=(MtVector3& v, f32 amount) {
    v.x += amount;
    v.y += amount;
    v.z += amount;
    return v;
}

MT_NEW_INSTANCE(MtGeomCapsule)

void MtGeomCapsule::vf10(MtPropertyList* list) {
    MtGeomConvex::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Single Param", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "mCapsule.p0", &mCapsule.p0, MtProperty::ATTR_2000));
    list->FUN_002234b8(MtProperty(this, "mCapsule.p1", &mCapsule.p1, MtProperty::ATTR_2000));
    list->FUN_002234b8(MtProperty(this, "mCapsule.r", &mCapsule.r, MtProperty::ATTR_2000));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "mCapsule", &mCapsule));
}

void MtGeomCapsule::vf18(Unk002223f4& source) {
    for (u32 i = 0; i < 4; i++) {
        mCapsule.p0[i] = source.vf20();
        mCapsule.p1[i] = source.vf20();
    }
    mCapsule.r = source.vf20();
}

void MtGeomCapsule::vf20(MtAABB* box) const {
    box->min = minOf(mCapsule.p0, mCapsule.p1);
    box->max = maxOf(mCapsule.p0, mCapsule.p1);
    box->min -= mCapsule.r;
    box->max += mCapsule.r;
}

void MtGeomCapsule::vf24(MtSphere* sphere) const {
    MtVector3 d = mCapsule.p1 - mCapsule.p0;
    set(sphere->pos, sum(mCapsule.p0, scaled(d, 0.5f)));
    sphere->r = mCapsule.r + d.length() * 0.5f;
}

// The radius grows with the longest of the matrix's first three rows.
#ifdef NON_MATCHING
void MtGeomCapsule::vf2C(const MtGeometry& other, const MtMatrix& m) {
    const MtCapsule& c = static_cast<const MtGeomCapsule&>(other).mCapsule;
    MtVector3 p0 = transform(m, c.p0);
    MtVector3 p1 = transform(m, c.p1);
    f32 a = lengthSq(m.v[0]), b = lengthSq(m.v[1]), d = lengthSq(m.v[2]);
    f32 scale = sqrtf(a > b ? maxOf(a, d) : maxOf(b, d));
    mCapsule = MtCapsule(p0, p1, c.r * scale);
}
#endif

void MtGeomCapsule::vf30(const MtGeometry& other) {
    mCapsule = static_cast<const MtGeomCapsule&>(other).mCapsule;
}

bool MtGeomCapsule::vf34(const MtVector3& point) const {
    return MtCapsule::FUN_001c62f4(mCapsule, point);
}

bool MtGeomCapsule::vf38(const MtLine& line) const {
    return Unk001a0bcc::FUN_001c5f20(mCapsule, line);
}

bool MtGeomCapsule::vf3C(const MtRay& ray) const {
    return Unk001a0bcc::FUN_001c5d54(mCapsule, ray);
}

bool MtGeomCapsule::vf40(const MtLineSegment& segment) const {
    return Unk001a0bcc::FUN_001c5410(mCapsule, segment);
}

bool MtGeomCapsule::vf44(const MtSphere& sphere) const {
    return Unk001a0bcc::FUN_001c6204(mCapsule, sphere);
}

bool MtGeomCapsule::vf48(const MtCapsule& capsule) const {
    return Unk001a0bcc::FUN_001c63b4(mCapsule, capsule);
}

bool MtGeomCapsule::vf4C(const MtAABB& box) const {
    return Unk001a0bcc::FUN_001c5e34(mCapsule, box);
}

bool MtGeomCapsule::vf50(const MtOBB& box) const {
    return Unk001a0bcc::FUN_001c54f8(mCapsule, box);
}

bool MtGeomCapsule::vf54(const MtPlane& plane) const {
    return Unk001a0bcc::FUN_001c5ffc(mCapsule, plane);
}

bool MtGeomCapsule::vf58(const MtPlaneXZ& plane) const {
    return false;
}

bool MtGeomCapsule::vf5C(const MtTriangle& triangle) const {
    return Unk001a0bcc::FUN_001bfcf0(triangle, mCapsule);
}

bool MtGeomCapsule::vf64(const MtLine& line, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b6248(mCapsule, line, hit, 0);
}

bool MtGeomCapsule::vf68(const MtRay& ray, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b5f20(mCapsule, ray, hit, 0);
}

bool MtGeomCapsule::vf6C(const MtLineSegment& segment, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b5ba8(mCapsule, segment, hit, 0);
}

bool MtGeomCapsule::vf70(const MtSphere& sphere, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b67e0(mCapsule, sphere, hit, 0);
}

bool MtGeomCapsule::vf74(const MtCapsule& capsule, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b6e74(mCapsule, capsule, hit, 0);
}

bool MtGeomCapsule::vf78(const MtAABB& box, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b1a14(box, mCapsule, 0, hit);
}

bool MtGeomCapsule::vf7C(const MtOBB& box, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001ae2d0(box, mCapsule, 0, hit);
}

bool MtGeomCapsule::vf80(const MtPlane& plane, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b6580(mCapsule, plane, hit, 0);
}

bool MtGeomCapsule::vf84(const MtPlaneXZ& plane, MtRayHit* hit) const {
    return false;
}

bool MtGeomCapsule::vf88(const MtTriangle& triangle, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001aa0d4(triangle, mCapsule, 0, hit);
}

bool MtGeomCapsule::vf8C(const MtSphere& sphere, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001bb658(mCapsule, sphere, hit, 0);
}

bool MtGeomCapsule::vf90(const MtCapsule& capsule, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001bba94(mCapsule, capsule, hit, 0);
}

bool MtGeomCapsule::vf94(const MtAABB& box, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001bb190(mCapsule, box, hit, 0);
}

bool MtGeomCapsule::vf98(const MtOBB& box, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001bad0c(mCapsule, box, hit, 0);
}

bool MtGeomCapsule::vf9C(const MtSphere& sphere, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a4664(mCapsule, sphere, move, 0, hit, 0);
}

bool MtGeomCapsule::vfA0(const MtCapsule& capsule, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a49c4(mCapsule, capsule, move, 0, hit, 0);
}

bool MtGeomCapsule::vfA4(const MtAABB& box, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a42fc(mCapsule, box, move, 0, hit, 0);
}

bool MtGeomCapsule::vfA8(const MtOBB& box, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a3f94(mCapsule, box, move, 0, hit, 0);
}

bool MtGeomCapsule::vfAC(const MtPlane& plane, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomCapsule::vfB0(const MtPlaneXZ& plane, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomCapsule::vfB4(const MtTriangle& triangle, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a3c0c(mCapsule, triangle, move, 0, hit, 0);
}

bool MtGeomCapsule::vfB8(const MtSphere& sphere, const MtVector3& move, const MtVector3& sphereMove, MtRayHit* hit,
                         MtRayHit* sphereHit) const {
    return Unk001a0bcc::FUN_001b7a2c(mCapsule, sphere, move, sphereMove, 0, hit, sphereHit);
}

bool MtGeomCapsule::vfBC(const MtCapsule& capsule, const MtVector3& move, const MtVector3& capsuleMove, MtRayHit* hit,
                         MtRayHit* capsuleHit) const {
    return Unk001a0bcc::FUN_001b7c80(mCapsule, capsule, move, capsuleMove, 0, hit, capsuleHit);
}

// The point of the capsule furthest along dir, which is probably of length 1.
// Differs from the original in how the end is picked, and is shorter.
#ifdef NON_MATCHING
MtSphere MtGeomCapsule::vfC8(const MtVector3& dir) const {
    MtVector3 end = MtDot(dir, mCapsule.p0) > MtDot(dir, mCapsule.p1) ? mCapsule.p0 : mCapsule.p1;
    MtSphere point;
    set(point.pos, sum(end, scaled(dir, mCapsule.r)));
    point.r = 0.0f;
    return point;
}
#endif
