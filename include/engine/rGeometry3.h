#ifndef ENGINE_R_GEOMETRY3_H
#define ENGINE_R_GEOMETRY3_H

#include "engine/MtArray.h"
#include "engine/cResource.h"

namespace nCollision {
class cGeometryJointGroup;
}

// A file of groups of collision shapes that follow joints.
class rGeometry3 : public cResource {
    MT_CLASS(rGeometry3)

    rGeometry3() {
        mAttr = 22;
        mUniqueIDNum = 0;
        mpUniqueID = 0;
        mFlgEnableMotionSequence = false;
    }
    virtual ~rGeometry3();
    // Frees the table and forgets it; the name is ours.
    void releaseUniqueIDTable() {
        u32* table = mpUniqueID;
        if (table) {
            DTI.FUN_008048e0()->memFree(table);
            mpUniqueID = 0;
        }
    }
    virtual void vf10(MtPropertyList* list);
    virtual const char* vf1C() const {
        return "geo3";
    }
    virtual bool vf2C(MtStream& stream);

    // "UniqueIDTable": for each ID the index of its group.
    u32 FUN_0014ae80(u32 index);
    void FUN_0014ae8c(u32 value, u32 index);
    u32 FUN_0014aec8();
    void FUN_0014aed0(u32 number);

    // The group with the ID, else null.
    nCollision::cGeometryJointGroup* FUN_0014ae98(u32 id);
    // The group at index, else null.
    nCollision::cGeometryJointGroup* FUN_0014af38(u32 index);

    MtArray mGroupArray; // of nCollision::cGeometryJointGroup
    u32* mpUniqueID;
    u32 mUniqueIDNum;
    bool mFlgEnableMotionSequence;
};

#endif
