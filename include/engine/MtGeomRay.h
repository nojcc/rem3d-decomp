#ifndef ENGINE_MT_GEOM_RAY_H
#define ENGINE_MT_GEOM_RAY_H

#include "engine/MtGeometry.h"
#include "engine/MtIntersect.h"
#include "engine/MtRay.h"
#include "engine/MtRayY.h"
#include "engine/MtIntersect.h"

class MtGeomRay : public MtGeometry {
    MT_CLASS(MtGeomRay)

    MtGeomRay() : MtGeometry(3) {
    }
    virtual ~MtGeomRay();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20(MtAABB* out) const;
    virtual void vf24(MtSphere* out) const;
    virtual void vf2C(const MtGeometry& other, const MtMatrix& matrix);
    virtual void vf30(const MtGeometry& other);
    // See MtGeometry for the tests; the functions of some are only declared.
    virtual bool vf34(const MtVector3& point) const;
    virtual bool vf38(const MtLine& line) const;
    virtual bool vf3C(const MtRay& ray) const;
    virtual bool vf40(const MtLineSegment& segment) const;
    virtual bool vf44(const MtSphere& sphere) const;
    virtual bool vf48(const MtCapsule& capsule) const;
    virtual bool vf4C(const MtAABB& box) const; // probably whether the ray meets the box
    virtual bool vf50(const MtOBB& box) const;
    virtual bool vf54(const MtPlane& plane) const; // whether the ray meets the plane
    virtual bool vf58(const MtPlaneXZ& plane) const;
    virtual bool vf5C(const MtTriangle& triangle) const; // probably whether the ray meets the triangle
    virtual bool vf64(const MtLine& line, MtRayHit* hit) const;
    virtual bool vf68(const MtRay& ray, MtRayHit* hit) const;
    virtual bool vf6C(const MtLineSegment& segment, MtRayHit* hit) const;
    virtual bool vf70(const MtSphere& sphere, MtRayHit* hit) const;
    virtual bool vf74(const MtCapsule& capsule, MtRayHit* hit) const;
    virtual bool vf78(const MtAABB& box, MtRayHit* hit) const;
    virtual bool vf7C(const MtOBB& box, MtRayHit* hit) const;
    virtual bool vf80(const MtPlane& plane, MtRayHit* hit) const;
    virtual bool vf84(const MtPlaneXZ& plane, MtRayHit* hit) const;
    virtual bool vf88(const MtTriangle& triangle, MtRayHit* hit) const;
    virtual bool vf9C(const MtSphere& sphere, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA0(const MtCapsule& capsule, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA4(const MtAABB& box, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA8(const MtOBB& box, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfAC(const MtPlane& plane, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfB0(const MtPlaneXZ& plane, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfB4(const MtTriangle& triangle, const MtVector3& move, MtRayHit* hit) const;

    MtRay mRay;
};

#endif
