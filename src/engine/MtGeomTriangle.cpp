#include "engine/MtIntersect.h"
#include "engine/MtGeomTriangle.h"
#include "engine/MtMatrix.h"
#include "engine/MtPropertyList.h"

// The lesser and the greater of two vectors, component by component. The names are ours.
static inline MtVector3 minOf(const MtVector3& a, const MtVector3& b) {
    return MtVector3(a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y, a.z < b.z ? a.z : b.z);
}
static inline MtVector3 maxOf(const MtVector3& a, const MtVector3& b) {
    return MtVector3(a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y, a.z > b.z ? a.z : b.z);
}

static inline void setPoint(MtFloat3& out, const MtVector3& v) {
    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
}

// The point moved by the matrix. The name is ours.
static inline MtVector3 transform(const MtMatrix& m, const MtVector3& p) {
    f32 x = p.x, y = p.y, z = p.z;
    return MtVector3(m.v[0].x * x + m.v[1].x * y + m.v[2].x * z + m.v[3].x,
                     m.v[0].y * x + m.v[1].y * y + m.v[2].y * z + m.v[3].y,
                     m.v[0].z * x + m.v[1].z * y + m.v[2].z * z + m.v[3].z);
}

MT_NEW_INSTANCE(MtGeomTriangle)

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

bool MtGeomTriangle::vf3C(const MtRay& ray) const {
    return Unk001a0bcc::FUN_001befac(mTriangle, ray);
}

bool MtGeomTriangle::vf4C(const MtAABB& box) const {
    return Unk001a0bcc::FUN_001bf2ac(mTriangle, box);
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
MtSphere MtGeomTriangle::vfC8(const MtVector3& dir) const {
    MtFloat3 d;
    setPoint(d, dir);
    if (d.x * d.x + d.y * d.y + d.z * d.z == 0.0f) {
        d.x = d.y = d.z = 1.0f;
    }
    f32 best = d.x * mTriangle.p0.x + d.y * mTriangle.p0.y + d.z * mTriangle.p0.z;
    f32 dot1 = d.x * mTriangle.p1.x + d.y * mTriangle.p1.y + d.z * mTriangle.p1.z;
    f32 dot2 = d.x * mTriangle.p2.x + d.y * mTriangle.p2.y + d.z * mTriangle.p2.z;
    MtSphere sphere;
    sphere.r = 0.0f;
    if (best > dot1) {
        setPoint(sphere.pos, mTriangle.p0);
    } else {
        setPoint(sphere.pos, mTriangle.p1);
        best = dot1;
    }
    if (dot2 > best) {
        setPoint(sphere.pos, mTriangle.p2);
    }
    return sphere;
}
#endif
