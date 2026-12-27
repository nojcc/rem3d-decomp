#ifndef ENGINE_MT_GEOM_PLANE_H
#define ENGINE_MT_GEOM_PLANE_H

#include "engine/MtGeometry.h"
#include "engine/MtPlane.h"

class MtGeomPlane : public MtGeometry {
    MT_CLASS(MtGeomPlane)

    MtGeomPlane() : MtGeometry(4) {
    }
    virtual ~MtGeomPlane();
    virtual void vf10(MtPropertyList* list);
    virtual void vf30(const MtGeometry& other);

    MtPlane mPlane;
};

#endif
