#include "engine/MtSphere.h"
#include "engine/MtGeomSphere.h"
#include "engine/MtIntersect.h"
#include "engine/MtMatrix.h"
#include "engine/MtPlane.h"
#include "engine/MtPropertyList.h"

#include <math.h>

// The greater of two numbers. The name is ours.
static inline f32 maxOf(f32 a, f32 b) {
    return a > b ? a : b;
}

// The squared length of a row, all four numbers of it. The name is ours.
static inline f32 lengthSq(const MtVector4& v) {
    return v.x * v.x + v.y * v.y + v.z * v.z + v.w * v.w;
}

static inline f32 dot(const MtFloat3& a, const MtFloat3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

MT_NEW_INSTANCE(MtGeomSphere)

MtGeomSphere::~MtGeomSphere() {
}

void MtGeomSphere::vf10(MtPropertyList* list) {
    MtGeomConvex::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Single Param", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "mSphere.pos", &mSphere.pos, 0x2000));
    list->FUN_002234b8(MtProperty(this, "mSphere.r", &mSphere.r, 0x2000));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "mSphere", &mSphere));
}

void MtGeomSphere::vf18(Unk002223f4& source) {
    mSphere.pos.x = source.vf20();
    mSphere.pos.y = source.vf20();
    mSphere.pos.z = source.vf20();
    mSphere.r = source.vf20();
}

// Differs from the original in the order of the loads, and is 4 bytes shorter.
#ifdef NON_MATCHING
void MtGeomSphere::vf20(MtAABB* box) const {
    f32 r = mSphere.r;
    box->min = MtVector3(mSphere.pos.x - r, mSphere.pos.y - r, mSphere.pos.z - r);
    r = mSphere.r;
    box->max = MtVector3(mSphere.pos.x + r, mSphere.pos.y + r, mSphere.pos.z + r);
}
#endif

void MtGeomSphere::vf24(MtSphere* sphere) const {
    *sphere = mSphere;
}

// The radius grows with the longest of the matrix's first three rows. Differs from the original in register use and
// in the order of some instructions, and is 4 bytes shorter.
#ifdef NON_MATCHING
void MtGeomSphere::vf2C(const MtGeometry& other, const MtMatrix& m) {
    MtSphere& out = mSphere;
    const MtSphere& s = static_cast<const MtGeomSphere&>(other).mSphere;
    f32 a = lengthSq(m.v[0]), b = lengthSq(m.v[1]), c = lengthSq(m.v[2]);
    f32 scale = sqrtf(a > b ? maxOf(a, c) : maxOf(b, c));
    MtSphere moved;
    moved.pos = MtFloat3(m.v[0].x * s.pos.x + m.v[3].x + (m.v[1].x * s.pos.y + m.v[2].x * s.pos.z),
                         m.v[0].y * s.pos.x + m.v[3].y + (m.v[1].y * s.pos.y + m.v[2].y * s.pos.z),
                         m.v[0].z * s.pos.x + m.v[3].z + (m.v[1].z * s.pos.y + m.v[2].z * s.pos.z));
    moved.r = s.r * scale;
    out = moved;
}
#endif

void MtGeomSphere::vf30(const MtGeometry& other) {
    mSphere = static_cast<const MtGeomSphere&>(other).mSphere;
}

bool MtGeomSphere::vf34(const MtVector3& point) const {
    return MtSphere::FUN_001c5360(mSphere, point);
}

bool MtGeomSphere::vf38(const MtLine& line) const {
    return Unk001a0bcc::FUN_001c5324(mSphere, line);
}

bool MtGeomSphere::vf3C(const MtRay& ray) const {
    return Unk001a0bcc::FUN_001c52e0(mSphere, ray);
}

bool MtGeomSphere::vf40(const MtLineSegment& segment) const {
    return Unk001a0bcc::FUN_001c4aec(mSphere, segment);
}

bool MtGeomSphere::vf44(const MtSphere& sphere) const {
    return Unk001a0bcc::FUN_001c53b4(mSphere, sphere);
}

bool MtGeomSphere::vf48(const MtCapsule& capsule) const {
    return Unk001a0bcc::FUN_001c6204(capsule, mSphere);
}

bool MtGeomSphere::vf4C(const MtAABB& box) const {
    return Unk001a0bcc::FUN_001c46d0(box, mSphere);
}

bool MtGeomSphere::vf50(const MtOBB& box) const {
    return Unk001a0bcc::FUN_001c4b34(mSphere, box);
}

bool MtGeomSphere::vf54(const MtPlane& plane) const {
    const MtSphere& s = mSphere;
    f32 d = dot(s.pos, plane.normal);
    d += plane.dist;
    d = fabsf(d);
    return !(s.r < d);
}

bool MtGeomSphere::vf58(const MtPlaneXZ& plane) const {
    const MtSphere& s = mSphere;
    f32 d = s.pos.y;
    d += plane.dist;
    d = fabsf(d);
    return !(s.r < d);
}

bool MtGeomSphere::vf5C(const MtTriangle& triangle) const {
    return Unk001a0bcc::FUN_001bfc80(triangle, mSphere);
}

bool MtGeomSphere::vf64(const MtLine& line, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b5358(mSphere, line, hit, 0);
}

bool MtGeomSphere::vf68(const MtRay& ray, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b50dc(mSphere, ray, hit, 0);
}

bool MtGeomSphere::vf6C(const MtLineSegment& segment, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b4f64(mSphere, segment, hit, 0);
}

bool MtGeomSphere::vf70(const MtSphere& sphere, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b5a20(mSphere, sphere, hit, 0);
}

bool MtGeomSphere::vf74(const MtCapsule& capsule, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b67e0(capsule, mSphere, 0, hit);
}

bool MtGeomSphere::vf78(const MtAABB& box, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b5224(mSphere, box, hit, 0);
}

bool MtGeomSphere::vf7C(const MtOBB& box, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001ad978(box, mSphere, 0, hit);
}

bool MtGeomSphere::vf80(const MtPlane& plane, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b5498(mSphere, plane, hit, 0);
}

bool MtGeomSphere::vf84(const MtPlaneXZ& plane, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b5704(mSphere, plane, hit, 0);
}

bool MtGeomSphere::vf88(const MtTriangle& triangle, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a9f90(triangle, mSphere, 0, hit);
}

bool MtGeomSphere::vf8C(const MtSphere& sphere, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001ba9ac(mSphere, sphere, hit, 0);
}

bool MtGeomSphere::vf90(const MtCapsule& capsule, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001bb658(capsule, mSphere, 0, hit);
}

bool MtGeomSphere::vf94(const MtAABB& box, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001ba1a8(box, mSphere, 0, hit);
}

bool MtGeomSphere::vf98(const MtOBB& box, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b9d8c(box, mSphere, 0, hit);
}

bool MtGeomSphere::vf9C(const MtSphere& sphere, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a395c(mSphere, sphere, move, 0, hit, 0);
}

bool MtGeomSphere::vfA0(const MtCapsule& capsule, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a33f0(mSphere, capsule, move, 0, hit, 0);
}

bool MtGeomSphere::vfA4(const MtAABB& box, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a201c(mSphere, box, move, 0, hit, 0);
}

bool MtGeomSphere::vfA8(const MtOBB& box, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a15b4(mSphere, box, move, 0, hit, 0);
}

bool MtGeomSphere::vfAC(const MtPlane& plane, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a30a4(mSphere, plane, move, 0, hit, 0);
}

bool MtGeomSphere::vfB0(const MtPlaneXZ& plane, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a3704(mSphere, plane, move, 0, hit, 0);
}

bool MtGeomSphere::vfB4(const MtTriangle& triangle, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a0d50(mSphere, triangle, move, 0, hit, 0);
}

bool MtGeomSphere::vfB8(const MtSphere& sphere, const MtVector3& move, const MtVector3& sphereMove, MtRayHit* hit,
                        MtRayHit* sphereHit) const {
    return Unk001a0bcc::FUN_001b7690(mSphere, sphere, move, sphereMove, 0, hit, sphereHit);
}

bool MtGeomSphere::vfBC(const MtCapsule& capsule, const MtVector3& move, const MtVector3& capsuleMove, MtRayHit* hit,
                        MtRayHit* capsuleHit) const {
    return Unk001a0bcc::FUN_001b743c(mSphere, capsule, move, capsuleMove, 0, hit, capsuleHit);
}

// The point of the sphere furthest along dir, which is probably of length 1.
// Differs from the original in the order of the loads.
#ifdef NON_MATCHING
MtSphere MtGeomSphere::vfC8(const MtVector3& dir) const {
    const MtSphere& s = mSphere;
    f32 x = s.pos.x + dir.x * s.r;
    f32 y = s.pos.y + dir.y * s.r;
    f32 z = s.pos.z + dir.z * s.r;
    MtSphere point;
    point.pos.x = x;
    point.pos.y = y;
    point.pos.z = z;
    point.r = 0.0f;
    return point;
}
#endif
