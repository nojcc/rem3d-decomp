#include "engine/MtLineSegment.h"
#include "engine/MtGeomLineSegment.h"
#include "engine/MtIntersect.h"
#include "engine/MtMatrix.h"
#include "engine/MtPropertyList.h"
#include "engine/MtRayY.h"

#include <float.h>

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

// Records in hit, if there is one, whether the shapes met and where along the segment; the position and normal are
// left zero. The name is ours.
static inline void fill(MtRayHit* hit, bool met, const f32& t) {
    if (hit) {
        hit->FUN_00694e00(DAT_008edab0, DAT_008edab0, met, 0.0f, t);
    }
}

MT_NEW_INSTANCE(MtGeomLineSegment)

MtGeomLineSegment::~MtGeomLineSegment() {
}

void MtGeomLineSegment::vf10(MtPropertyList* list) {
    MtGeomConvex::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Single Param", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "mLineSegment.p0", &mLineSegment.p0, MtProperty::ATTR_2000));
    list->FUN_002234b8(MtProperty(this, "mLineSegment.p1", &mLineSegment.p1, MtProperty::ATTR_2000));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "mLineSegment", &mLineSegment));
}

void MtGeomLineSegment::vf18(Unk002223f4& source) {
    for (u32 i = 0; i < 4; i++) {
        mLineSegment.p0[i] = source.vf20();
        mLineSegment.p1[i] = source.vf20();
    }
}

void MtGeomLineSegment::vf20(MtAABB* box) const {
    box->min = minOf(mLineSegment.p0, mLineSegment.p1);
    box->max = maxOf(mLineSegment.p0, mLineSegment.p1);
}

void MtGeomLineSegment::vf24(MtSphere* sphere) const {
    MtVector3 d = mLineSegment.p1 - mLineSegment.p0;
    set(sphere->pos, sum(mLineSegment.p0, scaled(d, 0.5f)));
    sphere->r = d.length() * 0.5f;
}

#ifdef NON_MATCHING
void MtGeomLineSegment::vf2C(const MtGeometry& other, const MtMatrix& m) {
    const MtLineSegment& s = static_cast<const MtGeomLineSegment&>(other).mLineSegment;
    mLineSegment = MtLineSegment(transform(m, s.p0), transform(m, s.p1));
}
#endif

void MtGeomLineSegment::vf30(const MtGeometry& other) {
    mLineSegment = static_cast<const MtGeomLineSegment&>(other).mLineSegment;
}

bool MtGeomLineSegment::vf34(const MtVector3& point) const {
    return MtLineSegment::FUN_001c0c08(mLineSegment, point);
}

bool MtGeomLineSegment::vf38(const MtLine& line) const {
    return Unk001a0bcc::FUN_001c0acc(mLineSegment, line);
}

bool MtGeomLineSegment::vf3C(const MtRay& ray) const {
    return Unk001a0bcc::FUN_001c0a94(mLineSegment, ray);
}

bool MtGeomLineSegment::vf40(const MtLineSegment& segment) const {
    return Unk001a0bcc::FUN_001c0c3c(mLineSegment, segment);
}

bool MtGeomLineSegment::vf44(const MtSphere& sphere) const {
    return Unk001a0bcc::FUN_001c4aec(sphere, mLineSegment);
}

bool MtGeomLineSegment::vf48(const MtCapsule& capsule) const {
    return Unk001a0bcc::FUN_001c5410(capsule, mLineSegment);
}

bool MtGeomLineSegment::vf4C(const MtAABB& box) const {
    return Unk001a0bcc::FUN_001c3bd0(box, mLineSegment);
}

bool MtGeomLineSegment::vf50(const MtOBB& box) const {
    return Unk001a0bcc::FUN_001c0c70(box, mLineSegment);
}

bool MtGeomLineSegment::vf54(const MtPlane& plane) const {
    return Unk001a0bcc::FUN_001c0af8(mLineSegment, plane);
}

bool MtGeomLineSegment::vf58(const MtPlaneXZ& plane) const {
    return false;
}

bool MtGeomLineSegment::vf5C(const MtTriangle& triangle) const {
    return Unk001a0bcc::FUN_001bdf5c(triangle, mLineSegment);
}

// The tests that tell where a shape was met differ from the original in the order in which the flag and the distance
// are moved into place; vf80 differs in where one register is moved.
#ifdef NON_MATCHING
bool MtGeomLineSegment::vf64(const MtLine& line, MtRayHit* hit) const {
    f32 t;
    bool met = Unk001a0bcc::FUN_00192814(mLineSegment, line, &t, 0) < FLT_EPSILON;
    fill(hit, met, t);
    return met;
}

bool MtGeomLineSegment::vf68(const MtRay& ray, MtRayHit* hit) const {
    f32 t;
    bool met = Unk001a0bcc::FUN_00193998(ray, mLineSegment, 0, &t) < FLT_EPSILON;
    fill(hit, met, t);
    return met;
}

bool MtGeomLineSegment::vf6C(const MtLineSegment& segment, MtRayHit* hit) const {
    f32 t;
    bool met = Unk001a0bcc::FUN_00192c88(mLineSegment, segment, &t, 0) < FLT_EPSILON;
    fill(hit, met, t);
    return met;
}

bool MtGeomLineSegment::vf70(const MtSphere& sphere, MtRayHit* hit) const {
    f32 t;
    bool met = Unk001a0bcc::FUN_001b4f64(sphere, mLineSegment, 0, &t);
    fill(hit, met, t);
    return met;
}

bool MtGeomLineSegment::vf74(const MtCapsule& capsule, MtRayHit* hit) const {
    f32 t;
    bool met = Unk001a0bcc::FUN_001b5ba8(capsule, mLineSegment, 0, &t);
    fill(hit, met, t);
    return met;
}

bool MtGeomLineSegment::vf78(const MtAABB& box, MtRayHit* hit) const {
    f32 t;
    bool met = Unk001a0bcc::FUN_001b08d4(box, mLineSegment, 0, &t);
    fill(hit, met, t);
    return met;
}

bool MtGeomLineSegment::vf7C(const MtOBB& box, MtRayHit* hit) const {
    f32 t;
    bool met = Unk001a0bcc::FUN_001aae08(box, mLineSegment, 0, &t);
    fill(hit, met, t);
    return met;
}

bool MtGeomLineSegment::vf80(const MtPlane& plane, MtRayHit* hit) const {
    f32 t;
    f32 unk0;
    f32 unk1;
    const MtLineSegment& segment = mLineSegment;
    bool met = Unk001a0bcc::FUN_00196944(plane, segment, &unk0, &unk1, 0, &t, 1);
    fill(hit, met, t);
    return met;
}

bool MtGeomLineSegment::vf84(const MtPlaneXZ& plane, MtRayHit* hit) const {
    f32 t;
    bool met = Unk001a0bcc::FUN_001aa9ac(mLineSegment, plane, &t, 0);
    fill(hit, met, t);
    return met;
}

bool MtGeomLineSegment::vf88(const MtTriangle& triangle, MtRayHit* hit) const {
    f32 t;
    bool met = Unk001a0bcc::FUN_001a7d00(triangle, mLineSegment, 0, &t);
    fill(hit, met, t);
    return met;
}
#endif

bool MtGeomLineSegment::vf8C(const MtSphere& sphere, MtRayHit* hit) const {
    return false;
}

bool MtGeomLineSegment::vf90(const MtCapsule& capsule, MtRayHit* hit) const {
    return false;
}

bool MtGeomLineSegment::vf94(const MtAABB& box, MtRayHit* hit) const {
    return false;
}

bool MtGeomLineSegment::vf98(const MtOBB& box, MtRayHit* hit) const {
    return false;
}

bool MtGeomLineSegment::vf9C(const MtSphere& sphere, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_0019b244(mLineSegment, sphere, 0, hit, 0);
}

bool MtGeomLineSegment::vfA0(const MtCapsule& capsule, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_0019b6c0(mLineSegment, capsule, 0, hit, 0);
}

bool MtGeomLineSegment::vfA4(const MtAABB& box, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_0019aacc(mLineSegment, box, 0, hit, 0);
}

bool MtGeomLineSegment::vfA8(const MtOBB& box, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_00199f10(mLineSegment, box, 0, hit, 0);
}

bool MtGeomLineSegment::vfB0(const MtPlaneXZ& plane, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_0019be24(mLineSegment, plane, 0, hit, 0);
}

bool MtGeomLineSegment::vfB4(const MtTriangle& triangle, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001998b8(mLineSegment, triangle, 0, hit, 0);
}

bool MtGeomLineSegment::vfB8(const MtSphere& sphere, const MtVector3& move, const MtVector3& sphereMove, MtRayHit* hit,
                             MtRayHit* sphereHit) const {
    return false;
}

bool MtGeomLineSegment::vfBC(const MtCapsule& capsule, const MtVector3& move, const MtVector3& capsuleMove,
                             MtRayHit* hit, MtRayHit* capsuleHit) const {
    return false;
}

// The end of the segment furthest along dir.
// Differs from the original in which registers hold two of the values.
#ifdef NON_MATCHING
MtSphere MtGeomLineSegment::vfC8(const MtVector3& dir) const {
    const MtLineSegment& s = mLineSegment;
    const MtVector3& end = MtDot(dir, s.p0) > MtDot(dir, s.p1) ? s.p0 : s.p1;
    MtSphere point;
    point.r = 0.0f;
    set(point.pos, end);
    return point;
}
#endif
