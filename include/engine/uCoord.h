#ifndef ENGINE_U_COORD_H
#define ENGINE_U_COORD_H

#include "engine/MtMatrix.h"
#include "engine/MtQuaternion.h"
#include "engine/cUnit.h"

// Probably a unit with a place in the world.
class uCoord : public cUnit {
    MT_CLASS(uCoord)

    virtual void vf10(MtPropertyList* list);
    virtual bool vf30(MtSphere* sphere);
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();

    char unk30[0x10];
    MtVector3 mPos;
    MtQuaternion mQuat;
    MtVector3 mScale;
    char unk70[0x40];
    MtMatrix unkB0; // Probably the world matrix
};

#endif
