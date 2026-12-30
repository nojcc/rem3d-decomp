#ifndef ENGINE_U_COORD_H
#define ENGINE_U_COORD_H

#include "engine/MtMatrix.h"
#include "engine/MtQuaternion.h"
#include "engine/MtVector.h"
#include "engine/cUnit.h"

// Probably a unit with a place in the world. The members that are declared as properties have the engine's names; the
// others are named after their offsets.
class uCoord : public cUnit {
    MT_CLASS(uCoord)

    uCoord();
    virtual ~uCoord();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf30(MtSphere* sphere);
    // Stores the parent and the number of its joint, as the constructor does with no parent.
    virtual void vf40(uCoord* parent, s32 no);
    // Slots the vtable has; nothing is known of these functions' arguments.
    virtual void vf44(); // probably works out the matrix at 0x70 from the place
    virtual void vf48();
    // The matrix of the joint with a number; here the unit's world matrix, whatever the number.
    virtual const MtMatrix& vf4C(s32 no) const;

    void setPos(const MtVector3& pos) { // the name is ours
        mPos = pos;
    }
    const MtVector3& getPos() const { // the name is ours
        return mPos;
    }
    uCoord* getParent();
    u32 getOrder();
    void setOrder(u32 order);
    u32 getParentFlags();
    void setParentFlags(u32 flags);
    MtVector3 getAngle() const;                // the angles of mQuat, in the order of mOrder
    void FUN_00638ac4(const MtVector3& angle); // the setter of "mAngle"
    void FUN_00639878(const MtVector3& angle); // sets mQuat from angles
    void FUN_00639fe4(f32 angle);              // sets the angle about the y axis

    uCoord* mpParent;
    s32 mParentNo;
    u32 mOrder : 16;
    u32 mParentFlags : 16;
    char unk3C[4];
    MtVector3 mPos;
    MtQuaternion mQuat;
    MtVector3 mScale;
    MtMatrix unk70;
    MtMatrix unkB0; // Probably the world matrix
};

#endif
