#ifndef ENGINE_MT_GEOM_LINE_SEGMENT_H
#define ENGINE_MT_GEOM_LINE_SEGMENT_H

#include "engine/MtLineSegment.h"
#include "engine/MtGeometry.h"

class MtGeomLineSegment : public MtGeomConvex {
    MT_CLASS(MtGeomLineSegment)

    MtGeomLineSegment() : MtGeomConvex(0) {
        mType = 2;
    }
    virtual ~MtGeomLineSegment();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(Unk002223f4& source);
    virtual void vf20(MtAABB* box) const;
    virtual void vf24(MtSphere* sphere) const;
    virtual void vf2C(const MtGeometry& other, const MtMatrix& matrix);
    virtual void vf30(const MtGeometry& other);
    // See MtGeometry for the tests; vfAC is only declared.
    virtual bool vf34(const MtVector3& point) const;
    virtual bool vf38(const MtLine& line) const;
    virtual bool vf3C(const MtRay& ray) const;
    virtual bool vf40(const MtLineSegment& segment) const;
    virtual bool vf44(const MtSphere& sphere) const;
    virtual bool vf48(const MtCapsule& capsule) const;
    virtual bool vf4C(const MtAABB& box) const;
    virtual bool vf50(const MtOBB& box) const;
    virtual bool vf54(const MtPlane& plane) const;
    virtual bool vf58(const MtPlaneXZ& plane) const;
    virtual bool vf5C(const MtTriangle& triangle) const;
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
    virtual bool vf8C(const MtSphere& sphere, MtRayHit* hit) const;
    virtual bool vf90(const MtCapsule& capsule, MtRayHit* hit) const;
    virtual bool vf94(const MtAABB& box, MtRayHit* hit) const;
    virtual bool vf98(const MtOBB& box, MtRayHit* hit) const;
    virtual bool vf9C(const MtSphere& sphere, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA0(const MtCapsule& capsule, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA4(const MtAABB& box, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfA8(const MtOBB& box, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfAC(const MtPlane& plane, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfB0(const MtPlaneXZ& plane, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfB4(const MtTriangle& triangle, const MtVector3& move, MtRayHit* hit) const;
    virtual bool vfB8(const MtSphere& sphere, const MtVector3& move, const MtVector3& sphereMove, MtRayHit* hit,
                      MtRayHit* sphereHit) const;
    virtual bool vfBC(const MtCapsule& capsule, const MtVector3& move, const MtVector3& capsuleMove, MtRayHit* hit,
                      MtRayHit* capsuleHit) const;
    virtual MtSphere vfC8(const MtVector3& dir) const;

    MtLineSegment mLineSegment;
};

#endif
