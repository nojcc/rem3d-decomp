#ifndef ENGINE_R_CNS_JOINT_OFFSET_H
#define ENGINE_R_CNS_JOINT_OFFSET_H

#include "engine/MtVector.h"
#include "engine/rConstraint.h"

class rCnsJointOffset : public rConstraint {
    MT_CLASS(rCnsJointOffset)

    rCnsJointOffset();
    virtual ~rCnsJointOffset();

    u32 unk68;
    MtVector3 unk70;
    MtVector3 unk80;
    MtVector3 unk90;
    u32 unkA0;
};

#endif
