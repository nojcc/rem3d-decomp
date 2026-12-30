#ifndef ENGINE_U_JOINT_ANIMATOR_H
#define ENGINE_U_JOINT_ANIMATOR_H

#include "engine/MtMatrix.h"
#include "engine/MtVector.h"
#include "engine/cUnit.h"

class uModel;

// The base of the units that work out joints of a model and put them on it. The members that are declared as
// properties have the engine's names; the others are named after their offsets.
class uJointAnimator : public cUnit {
    MT_CLASS(uJointAnimator)

    // What is kept for each joint of the model that is worked out. The name is ours.
    struct JointData {
        MtMatrix unk00; // the joint's matrix
        MtVector3 unk40;
        MtVector3 unk50;
        MtVector3 unk60;
    };

    uJointAnimator();
    virtual ~uJointAnimator();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf24();
    virtual void vf28();

    void FUN_00239490(); // probably reads the model's joints

    uModel* mpTargetModel;
    uModel* unk34; // probably the model the joint data was made for
    f32 mBlendRatio;
    JointData* unk3C;
    JointData* unk40;
    u32 unk44; // probably how many joints there are
    u8* unk48; // the index in unk40 of each joint number
    u32 unk4C;
    u32 unk50;
    u8 unk54; // probably set when the joint data is ready
    bool mForcedInvalid;
};

#endif
