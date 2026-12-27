#ifndef ENGINE_U_COORD_H
#define ENGINE_U_COORD_H

#include "engine/MtMatrix.h"
#include "engine/MtQuaternion.h"
#include "engine/cUnit.h"

// Probably a unit with a place in the world.
class uCoord : public cUnit {
    MT_CLASS(uCoord)

    uCoord();
    virtual ~uCoord();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf30(MtSphere* sphere);
    // Stores the parent and the number of its joint, as the constructor does with no parent.
    virtual void vf40(uCoord* parent, s32 no);
    // Slots the vtable has; nothing is known of these functions' arguments.
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C() const; // const by the link order

    uCoord* FUN_0063a028() {
        return mpParent;
    }

    uCoord* mpParent;
    s32 mParentNo;
    char unk38[8];
    MtVector3 mPos;
    MtQuaternion mQuat;
    MtVector3 mScale;
    MtMatrix unk70;
    MtMatrix unkB0; // Probably the world matrix
};

#endif
