#ifndef ENGINE_C_GEOM_CONVEX_HULL_H
#define ENGINE_C_GEOM_CONVEX_HULL_H

#include "engine/MtGeometry.h"
#include "engine/MtMatrix.h"

class cResource;
class rConvexHull;

// The shape of a loaded hull, placed by a transform. Where a property's label lacks the m, the member's name adds it;
// the names that no property gives are ours.
class cGeomConvexHull : public MtGeomConvex {
    MT_CLASS(cGeomConvexHull)

    cGeomConvexHull();
    virtual ~cGeomConvexHull();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20(MtAABB* box) const;
    virtual void vf24(MtSphere* sphere) const;
    virtual void vf2C(const MtGeometry& other, const MtMatrix& matrix);
    virtual void vf30(const MtGeometry& other);
    virtual MtVector4 vfC8(const MtVector3& dir) const;

    // The "Resource" and "Transform" properties; the names of three are ours, and
    // the link order rules out ours for the fourth.
    cResource* getResource();
    void setResource(cResource* res);
    MtMatrix getTransform();
    void FUN_0024d830(const MtMatrix& transform);

    MtVector3 unk10; // added to the resource's sphere before the transform
    MtMatrix mTransform;
    MtMatrix unk60; // probably the transform's inverse
    rConvexHull* mpResource;
};

#endif
