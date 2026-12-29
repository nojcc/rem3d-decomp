#ifndef ENGINE_C_GEOMETRY_JOINT_H
#define ENGINE_C_GEOMETRY_JOINT_H

#include "engine/cGeometry.h"

#include <string.h>

namespace nCollision {

// Only what is read of the object at 0x68: three numbers, probably its scale. The name is ours.
struct Unk68 {
    char unk00[0x60];
    f32 unk60, unk64, unk68;
};

// A collision shape that follows joints. Where a property's label lacks the m, the member's name adds it; the names
// that no property gives are ours.
class cGeometryJoint : public cGeometry {
    MT_CLASS(cGeometryJoint)

    // The four words registered as "Free0" to "Free3". The members' names put m in front of them.
    struct Free {
        u32 mFree0, mFree1, mFree2, mFree3;
    };

    cGeometryJoint() {
        mpAttachGeometry = 0;
        mAttachMode = 0;
        mJointNo[0] = 0xffffffff;
        mJointNo[1] = 0xffffffff;
        unk40 = true;
        unk68 = 0;
        mBeforeAttachPos0 = DAT_008edab0;
        mpFreeObject = 0;
        memset(&mFree, 0, sizeof(mFree));
        mID = 0xffffffff;
    }
    virtual ~cGeometryJoint() {
        if (mpAttachGeometry) {
            delete mpAttachGeometry;
            mpAttachGeometry = 0;
        }
        if (mpFreeObject) {
            delete mpFreeObject;
            mpFreeObject = 0;
        }
    }
    virtual void vf20();
    virtual void vf10(MtPropertyList* list);
    virtual void vf2C(const MtObject* source);
    virtual bool vf30() const;
    virtual void vf34(bool active);
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40(u32 type);
    // Copies what a copy of the source does not: the "Free" words and object.
    virtual void vf44(const cGeometryJoint* source, bool copyFree, bool copyFreeObject);

    f32 FUN_00134e14();  // Probably the factor the shapes' sizes are scaled by
    void FUN_001339c8(); // Probably moves the shape to its joints
    u8 getAttachMode() const;
    void setAttachMode(u8 mode);

    MtGeometry* mpAttachGeometry;
    u8 mAttachMode;
    u32 mJointNo[2];
    bool unk40;
    Free mFree;
    MtObject* mpFreeObject;
    MtVector3 mBeforeAttachPos0;
    Unk68* unk68;
    u32 mID;
};

} // namespace nCollision

// A copy of source and of what its properties hold, else null.
MtObject* FUN_00138aac(MtObject* source, u32 exact); // not written
// Copies what source's properties hold to dest, an object of the same class, and returns dest, else null. exact:
// takes for an array only an object whose class is MtArray itself.
MtObject* FUN_00130d9c(MtObject* source, MtObject* dest, u32 exact);

#endif
