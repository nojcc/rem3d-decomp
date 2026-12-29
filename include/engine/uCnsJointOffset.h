#ifndef ENGINE_U_CNS_JOINT_OFFSET_H
#define ENGINE_U_CNS_JOINT_OFFSET_H

#include "engine/MtVector.h"
#include "engine/rCnsJointOffset.h"
#include "engine/uConstraint.h"

class cDraw;

class uCnsJointOffset : public uConstraint {
    MT_CLASS(uCnsJointOffset)

    uCnsJointOffset();
    virtual ~uCnsJointOffset() {
        if (mpCnsJointOffsetRes) {
            mpCnsJointOffsetRes->FUN_00697960();
            mpCnsJointOffsetRes = 0;
        }
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf2C(cDraw* context);
    virtual void vf54(uModel::Joint* joint, uModel* model); // not written yet
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60(cResource* res);
    virtual cResource* vf64();

    // The accessors of the property "Joint".
    u32 FUN_00254010();
    bool FUN_00254018(u32 no);

    MtVector3 mRot;
    MtVector3 mScl;
    MtVector3 mTrans;
    union {
        u32 mOrder;
        u8 unk98; // the constructor and vf54 use only the first byte
    };
    rCnsJointOffset* mpCnsJointOffsetRes;
    u32 mJointNo;
};

#endif
