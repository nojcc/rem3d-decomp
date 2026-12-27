#ifndef ENGINE_MT_GEOM_PLANE_XZ_H
#define ENGINE_MT_GEOM_PLANE_XZ_H

#include "engine/MtGeometry.h"
#include "engine/MtPlane.h"

class MtGeomPlaneXZ : public MtGeometry {
    MT_CLASS(MtGeomPlaneXZ)

    MtGeomPlaneXZ() : MtGeometry(20) {
    }
    virtual ~MtGeomPlaneXZ();
    virtual void vf10(MtPropertyList* list);
    virtual void vf30(const MtGeometry& other);

    MtPlaneXZ mPlaneXZ;
    char unk0C[4]; // the registered size is 16
};

#endif
