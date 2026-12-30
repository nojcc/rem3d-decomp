#include "engine/MtIntersect.h"
#include "engine/MtGeomTriangle.h"
#include "engine/MtMatrix.h"
#include "engine/MtPropertyList.h"
#include "engine/MtTriangle.h"

MtGeomTriangle::MyDTI MtGeomTriangle::DTI("MtGeomTriangle", dtiOf<MtGeomConvex>(), sizeof(MtGeomTriangle));

MT_NEW_INSTANCE(MtGeomTriangle)

MtGeomTriangle::MtGeomTriangle() : MtGeomConvex(11) {
}

MtGeomTriangle::~MtGeomTriangle() {
}

void MtGeomTriangle::vf10(MtPropertyList* list) {
    MtGeomConvex::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Single Param", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "mTriangle.p0", &mTriangle.p0, MtProperty::ATTR_2000));
    list->FUN_002234b8(MtProperty(this, "mTriangle.p1", &mTriangle.p1, MtProperty::ATTR_2000));
    list->FUN_002234b8(MtProperty(this, "mTriangle.p2", &mTriangle.p2, MtProperty::ATTR_2000));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "mTriangle", &mTriangle));
}

void MtGeomTriangle::vf18(Unk002223f4& source) {
    for (u32 i = 0; i < 4; i++) {
        mTriangle.p0[i] = source.vf20();
        mTriangle.p1[i] = source.vf20();
        mTriangle.p2[i] = source.vf20();
    }
}

void MtGeomTriangle::vf20(MtAABB* box) const {
    box->min = minOf(mTriangle.p0, mTriangle.p1);
    box->max = maxOf(mTriangle.p0, mTriangle.p1);
    box->min = minOf(box->min, mTriangle.p2);
    box->max = maxOf(box->max, mTriangle.p2);
}

void MtGeomTriangle::vf24(MtSphere* sphere) const {
    mTriangle.FUN_006b5a1c(sphere);
}

// Differs from the original in register use and in the order of the loads.
#ifdef NON_MATCHING
void MtGeomTriangle::vf2C(const MtGeometry& other, const MtMatrix& matrix) {
    const MtTriangle& triangle = static_cast<const MtGeomTriangle&>(other).mTriangle;
    mTriangle =
        MtTriangle(transform(matrix, triangle.p0), transform(matrix, triangle.p1), transform(matrix, triangle.p2));
}
#endif

void MtGeomTriangle::vf30(const MtGeometry& other) {
    mTriangle = static_cast<const MtGeomTriangle&>(other).mTriangle;
}

bool MtGeomTriangle::vf34(const MtVector3& point) const {
    return MtTriangle::FUN_001bfdc0(mTriangle, point, true, 0.001f);
}

bool MtGeomTriangle::vf38(const MtLine& line) const {
    return Unk001a0bcc::FUN_001bf984(mTriangle, line);
}

bool MtGeomTriangle::vf3C(const MtRay& ray) const {
    return Unk001a0bcc::FUN_001befac(mTriangle, ray);
}

bool MtGeomTriangle::vf40(const MtLineSegment& segment) const {
    return Unk001a0bcc::FUN_001bdf5c(mTriangle, segment);
}

bool MtGeomTriangle::vf44(const MtSphere& sphere) const {
    return Unk001a0bcc::FUN_001bfc80(mTriangle, sphere);
}

bool MtGeomTriangle::vf48(const MtCapsule& capsule) const {
    return Unk001a0bcc::FUN_001bfcf0(mTriangle, capsule);
}

bool MtGeomTriangle::vf4C(const MtAABB& box) const {
    return Unk001a0bcc::FUN_001bf2ac(mTriangle, box);
}

bool MtGeomTriangle::vf50(const MtOBB& box) const {
    return Unk001a0bcc::FUN_001be7fc(mTriangle, box);
}

bool MtGeomTriangle::vf54(const MtPlane& plane) const {
    return false;
}

bool MtGeomTriangle::vf58(const MtPlaneXZ& plane) const {
    return false;
}

bool MtGeomTriangle::vf5C(const MtTriangle& other) const {
    return Unk001a0bcc::FUN_001c0048(mTriangle, other);
}

bool MtGeomTriangle::vf64(const MtLine& line, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a990c(mTriangle, line, hit, 0);
}

bool MtGeomTriangle::vf68(const MtRay& ray, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a86f4(mTriangle, ray, hit, 0);
}

bool MtGeomTriangle::vf6C(const MtLineSegment& segment, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a7d00(mTriangle, segment, hit, 0);
}

bool MtGeomTriangle::vf70(const MtSphere& sphere, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a9f90(mTriangle, sphere, hit, 0);
}

bool MtGeomTriangle::vf74(const MtCapsule& capsule, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001aa0d4(mTriangle, capsule, hit, 0);
}

bool MtGeomTriangle::vf78(const MtAABB& box, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a8db0(mTriangle, box, hit, 0);
}

bool MtGeomTriangle::vf7C(const MtOBB& box, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a7d58(mTriangle, box, hit, 0);
}

bool MtGeomTriangle::vf80(const MtPlane& plane, MtRayHit* hit) const {
    return false;
}

bool MtGeomTriangle::vf84(const MtPlaneXZ& plane, MtRayHit* hit) const {
    return false;
}

bool MtGeomTriangle::vf88(const MtTriangle& triangle, MtRayHit* hit) const {
    return false;
}

// The corner furthest along dir, taking (1, 1, 1) for no direction.
// Differs from the original only in which registers hold the values, and in where one move of them is.
#ifdef NON_MATCHING
MtVector4 MtGeomTriangle::vfC8(const MtVector3& dir) const {
    MtFloat3 d;
    d = dir;
    if (d.x * d.x + d.y * d.y + d.z * d.z == 0.0f) {
        d.x = d.y = d.z = 1.0f;
    }
    f32 best = d.x * mTriangle.p0.x + d.y * mTriangle.p0.y + d.z * mTriangle.p0.z;
    f32 dot1 = d.x * mTriangle.p1.x + d.y * mTriangle.p1.y + d.z * mTriangle.p1.z;
    f32 dot2 = d.x * mTriangle.p2.x + d.y * mTriangle.p2.y + d.z * mTriangle.p2.z;
    MtVector4 point;
    point.w = 0.0f;
    if (best > dot1) {
        point.x = mTriangle.p0.x;
        point.y = mTriangle.p0.y;
        point.z = mTriangle.p0.z;
    } else {
        point.x = mTriangle.p1.x;
        point.y = mTriangle.p1.y;
        point.z = mTriangle.p1.z;
        best = dot1;
    }
    if (dot2 > best) {
        point.x = mTriangle.p2.x;
        point.y = mTriangle.p2.y;
        point.z = mTriangle.p2.z;
    }
    return point;
}
#endif
