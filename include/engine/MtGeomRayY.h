#ifndef ENGINE_MT_GEOM_RAY_Y_H
#define ENGINE_MT_GEOM_RAY_Y_H

#include "engine/MtGeometry.h"
#include "engine/MtRayY.h"

class MtGeomRayY : public MtGeometry {
    MT_CLASS(MtGeomRayY)

    MtGeomRayY() : MtGeometry(21) {
    }
    virtual ~MtGeomRayY();
    virtual void vf10(MtPropertyList* list);
    virtual void vf30(const MtGeometry& other);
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
    virtual bool vf5C(const MtTriangle& triangle) const; // whether the ray meets the triangle
    virtual bool vf9C(const MtSphere& sphere, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA0(const MtCapsule& capsule, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA4(const MtAABB& box, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA8(const MtOBB& box, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfAC(const MtPlane& plane, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfB0(const MtPlaneXZ& plane, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfB4(const MtTriangle& triangle, const MtVector3& move, MtRayHit* hit) const;

    MtRayY mRay;
};

#endif
