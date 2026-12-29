#include "engine/MtOBB.h"
#include "engine/MtGeomOBB.h"
#include "engine/MtIntersect.h"
#include "engine/MtPropertyList.h"

#include <math.h>

// The product of two matrices, a row at a time. The names are ours.
static inline MtVector4 rowTimes(const MtVector4& a, const MtMatrix& b) {
    return MtVector4(a.x * b.v[0].x + a.y * b.v[1].x + a.z * b.v[2].x + a.w * b.v[3].x,
                     a.x * b.v[0].y + a.y * b.v[1].y + a.z * b.v[2].y + a.w * b.v[3].y,
                     a.x * b.v[0].z + a.y * b.v[1].z + a.z * b.v[2].z + a.w * b.v[3].z,
                     a.x * b.v[0].w + a.y * b.v[1].w + a.z * b.v[2].w + a.w * b.v[3].w);
}
static inline MtMatrix product(const MtMatrix& a, const MtMatrix& b) {
    MtMatrix out;
    out.v[0] = rowTimes(a.v[0], b);
    out.v[1] = rowTimes(a.v[1], b);
    out.v[2] = rowTimes(a.v[2], b);
    out.v[3] = rowTimes(a.v[3], b);
    return out;
}

// The i-th of x, y, z, w. The name is ours.
static inline f32& element(MtVector4& v, u32 i) {
    return (&v.x)[i];
}

MT_NEW_INSTANCE(MtGeomOBB)

MtGeomOBB::~MtGeomOBB() {
}

void MtGeomOBB::vf10(MtPropertyList* list) {
    MtGeomConvex::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Single Param", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "mOBB.extent", &mOBB.extent, MtProperty::ATTR_2000));
    list->FUN_002234b8(MtProperty(this, "mOBB.coord", &mOBB.coord, MtProperty::ATTR_2000));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "mOBB", &mOBB));
}

void MtGeomOBB::vf18(Unk002223f4& source) {
    for (u32 i = 0; i < 4; i++) {
        for (u32 j = 0; j < 4; j++) {
            element(mOBB.coord.v[i], j) = source.vf20();
        }
        mOBB.extent[i] = source.vf20();
    }
}

// The radius grows with the longest of the matrix's first three rows.
// Differs from the original in the order of the loads and stores, and is 4 bytes longer.
#ifdef NON_MATCHING
void MtGeomOBB::vf24(MtSphere* sphere) const {
    f32 a = lengthSq(mOBB.coord.v[0]);
    f32 b = lengthSq(mOBB.coord.v[1]);
    f32 c = lengthSq(mOBB.coord.v[2]);
    f32 scale = sqrtf(maxOf(maxOf(a, b), c));
    sphere->pos.x = mOBB.coord.v[3].x;
    sphere->pos.y = mOBB.coord.v[3].y;
    sphere->pos.z = mOBB.coord.v[3].z;
    sphere->r = mOBB.extent.length() * scale;
}
#endif

// Differs from the original in register use and in the order of the work.
#ifdef NON_MATCHING
void MtGeomOBB::vf2C(const MtGeometry& other, const MtMatrix& matrix) {
    const MtOBB& box = static_cast<const MtGeomOBB&>(other).mOBB;
    mOBB = MtOBB(product(box.coord, matrix), box.extent);
}
#endif

void MtGeomOBB::vf30(const MtGeometry& other) {
    mOBB = static_cast<const MtGeomOBB&>(other).mOBB;
}

bool MtGeomOBB::vf34(const MtVector3& point) const {
    return MtOBB::FUN_001c32cc(mOBB, point);
}

bool MtGeomOBB::vf38(const MtLine& line) const {
    return Unk001a0bcc::FUN_001c1b38(mOBB, line);
}

bool MtGeomOBB::vf3C(const MtRay& ray) const {
    return Unk001a0bcc::FUN_001c13cc(mOBB, ray);
}

bool MtGeomOBB::vf40(const MtLineSegment& segment) const {
    return Unk001a0bcc::FUN_001c0c70(mOBB, segment);
}

bool MtGeomOBB::vf44(const MtSphere& sphere) const {
    return Unk001a0bcc::FUN_001c2354(mOBB, sphere);
}

bool MtGeomOBB::vf48(const MtCapsule& capsule) const {
    return Unk001a0bcc::FUN_001c2af0(mOBB, capsule);
}

bool MtGeomOBB::vf4C(const MtAABB& box) const {
    return Unk001a0bcc::FUN_001c3fa8(mOBB, box);
}

bool MtGeomOBB::vf50(const MtOBB& box) const {
    return Unk001a0bcc::FUN_001c3a00(mOBB, box);
}

bool MtGeomOBB::vf54(const MtPlane& plane) const {
    return Unk001a0bcc::FUN_001c229c(mOBB, plane);
}

bool MtGeomOBB::vf58(const MtPlaneXZ& plane) const {
    return false;
}

bool MtGeomOBB::vf5C(const MtTriangle& triangle) const {
    return Unk001a0bcc::FUN_001be7fc(triangle, mOBB);
}

bool MtGeomOBB::vf64(const MtLine& line, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001abef0(mOBB, line, hit, 0);
}

bool MtGeomOBB::vf68(const MtRay& ray, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001ab688(mOBB, ray, hit, 0);
}

bool MtGeomOBB::vf6C(const MtLineSegment& segment, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001aae08(mOBB, segment, hit, 0);
}

bool MtGeomOBB::vf70(const MtSphere& sphere, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001ad978(mOBB, sphere, hit, 0);
}

bool MtGeomOBB::vf74(const MtCapsule& capsule, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001ae2d0(mOBB, capsule, hit, 0);
}

bool MtGeomOBB::vf78(const MtAABB& box, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b12c8(box, mOBB, 0, hit);
}

bool MtGeomOBB::vf7C(const MtOBB& box, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b0640(mOBB, box, hit, 0);
}

bool MtGeomOBB::vf80(const MtPlane& plane, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001ac784(mOBB, plane, hit, 0);
}

bool MtGeomOBB::vf84(const MtPlaneXZ& plane, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001aec6c(mOBB, plane, hit, 0);
}

bool MtGeomOBB::vf88(const MtTriangle& triangle, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a7d58(triangle, mOBB, 0, hit);
}

bool MtGeomOBB::vf8C(const MtSphere& sphere, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001b9d8c(mOBB, sphere, hit, 0);
}

bool MtGeomOBB::vf90(const MtCapsule& capsule, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001bad0c(capsule, mOBB, 0, hit);
}

bool MtGeomOBB::vf94(const MtAABB& box, MtRayHit* hit) const {
    return false;
}

bool MtGeomOBB::vf98(const MtOBB& box, MtRayHit* hit) const {
    return false;
}

bool MtGeomOBB::vf9C(const MtSphere& sphere, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomOBB::vfA0(const MtCapsule& capsule, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomOBB::vfA4(const MtAABB& box, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomOBB::vfA8(const MtOBB& box, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomOBB::vfAC(const MtPlane& plane, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomOBB::vfB0(const MtPlaneXZ& plane, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomOBB::vfB4(const MtTriangle& triangle, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomOBB::vfB8(const MtSphere& sphere, const MtVector3& move, const MtVector3& sphereMove, MtRayHit* hit,
                     MtRayHit* sphereHit) const {
    return false;
}

bool MtGeomOBB::vfBC(const MtCapsule& capsule, const MtVector3& move, const MtVector3& capsuleMove, MtRayHit* hit,
                     MtRayHit* capsuleHit) const {
    return false;
}
