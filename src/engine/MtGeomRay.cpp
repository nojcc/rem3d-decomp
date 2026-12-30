#include "engine/MtIntersect.h"
#include "engine/MtGeomRay.h"
#include "engine/MtGeomRayY.h"
#include "engine/MtPropertyList.h"

MtGeomRay::MyDTI MtGeomRay::DTI("MtGeomRay", dtiOf<MtGeometry>(), sizeof(MtGeomRay));
MtGeomRayY::MyDTI MtGeomRayY::DTI("MtGeomRayY", dtiOf<MtGeometry>(), sizeof(MtGeomRayY));

// MtGeomRay is here too: its property list and MtGeomRayY's read one constant table.

MT_NEW_INSTANCE(MtGeomRayY)

MtGeomRayY::~MtGeomRayY() {
}

void MtGeomRayY::vf10(MtPropertyList* list) {
    MtGeometry::vf10(list);
    list->FUN_002234b8(MtProperty(this, "from", &mRay.from));
    list->FUN_002234b8(MtProperty(this, "dir", &mRay.dir));
}

void MtGeomRayY::vf30(const MtGeometry& other) {
    mRay = static_cast<const MtGeomRayY&>(other).mRay;
}

bool MtGeomRayY::vf34(const MtVector3& point) const {
    return false;
}

bool MtGeomRayY::vf38(const MtLine& line) const {
    return false;
}

bool MtGeomRayY::vf3C(const MtRay& ray) const {
    return false;
}

bool MtGeomRayY::vf40(const MtLineSegment& segment) const {
    return false;
}

bool MtGeomRayY::vf44(const MtSphere& sphere) const {
    return false;
}

bool MtGeomRayY::vf48(const MtCapsule& capsule) const {
    return false;
}

// Differs from the original in register use and in where the branches of the failing tests go.
#ifdef NON_MATCHING
bool MtGeomRayY::vf4C(const MtAABB& box) const {
    if (mRay.from.x < box.min.x || mRay.from.z < box.min.z || mRay.from.x > box.max.x || mRay.from.z > box.max.z) {
        return false;
    }
    if (mRay.dir < 0.0f) {
        return mRay.from.y >= box.min.y;
    }
    return mRay.from.y <= box.max.y;
}
#endif

bool MtGeomRayY::vf50(const MtOBB& box) const {
    return false;
}

bool MtGeomRayY::vf54(const MtPlane& plane) const {
    return MtRayY::FUN_001c4acc(mRay, plane);
}

bool MtGeomRayY::vf58(const MtPlaneXZ& plane) const {
    return false;
}

bool MtGeomRayY::vf5C(const MtTriangle& triangle) const {
    return MtRayY::FUN_001c490c(mRay, triangle);
}

bool MtGeomRayY::vf9C(const MtSphere& sphere, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomRayY::vfA0(const MtCapsule& capsule, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomRayY::vfA4(const MtAABB& box, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomRayY::vfA8(const MtOBB& box, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

bool MtGeomRayY::vfAC(const MtPlane& plane, const MtVector3& move, MtRayHit* hit) const {
    return Unk001a0bcc::FUN_001a0bcc(mRay, plane, false, hit, false);
}

bool MtGeomRayY::vfB0(const MtPlaneXZ& plane, const MtVector3& move, MtRayHit* hit) const {
    return false;
}

// The plane and the tests are the original's; the registers and the order of the loads differ.
#ifdef NON_MATCHING
bool MtGeomRayY::vfB4(const MtTriangle& triangle, const MtVector3& move, MtRayHit* out) const {
    MtPlane plane = triangle.getPlane();
    MtRayHit hit;
    if (Unk001a0bcc::FUN_001a0bcc(mRay, plane, false, &hit, false) && triangle.isUnder(hit.pos)) {
        if (out) {
            out->FUN_00694e00(hit.pos, hit.normal, true, hit.unk20, hit.unk24);
        }
        return true;
    }
    return false;
}
#endif

MT_NEW_INSTANCE(MtGeomRay)

MtGeomRay::~MtGeomRay() {
}

void MtGeomRay::vf10(MtPropertyList* list) {
    MtGeometry::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Single param", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "mRay.from", &mRay.from, MtProperty::ATTR_2000));
    list->FUN_002234b8(MtProperty(this, "mRay.dir", &mRay.dir, MtProperty::ATTR_2000));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "mRay", &mRay));
}

void MtGeomRay::vf30(const MtGeometry& other) {
    mRay = static_cast<const MtGeomRay&>(other).mRay;
}

bool MtGeomRay::vf4C(const MtAABB& box) const {
    return Unk001a0bcc::FUN_001c4104(box, mRay);
}

bool MtGeomRay::vf54(const MtPlane& plane) const {
    return MtRay::FUN_001c3ac4(mRay, plane);
}

bool MtGeomRay::vf58(const MtPlaneXZ& plane) const {
    return false;
}

bool MtGeomRay::vf5C(const MtTriangle& triangle) const {
    return Unk001a0bcc::FUN_001befac(triangle, mRay);
}

bool MtGeomRay::vf84(const MtPlaneXZ& plane, MtRayHit* hit) const {
    return false;
}
