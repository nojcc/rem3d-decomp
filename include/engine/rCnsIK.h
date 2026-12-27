#ifndef ENGINE_R_CNS_IK_H
#define ENGINE_R_CNS_IK_H

#include "engine/MtMatrix.h"
#include "engine/MtVector.h"
#include "engine/rConstraint.h"

class rCnsIK : public rConstraint {
    MT_CLASS(rCnsIK)

    // How one joint of the chain may turn.
    class JointInfo : public MtObject {
        MT_CLASS(JointInfo)

        JointInfo() {
            mJntNo = -1;
            mRotMin = 0.0f;
            mRotMax = 0.0f;
            mReverse = false;
            mOffset = 0.0f;
            mScaleOffset = 1.0f;
        }
        virtual void vf10(MtPropertyList* list);

        s32 mJntNo;
        f32 mRotMin;
        f32 mRotMax;
        f32 mOffset;
        f32 mScaleOffset;
        bool mReverse;
    };

    rCnsIK();
    virtual void vf10(MtPropertyList* list);
    virtual const char* getExt() const {
        return "ik";
    }
    virtual bool vf2C(MtStream& stream);

    JointInfo mJoint[16];
    s32 mJointNum;
    s32 mDir;
    s32 mUp;
    s32 mFitDir;
    s32 mFitUp;
    bool mEffectorLimitEnable;
    f32 mEffPitchMin;
    f32 mEffPitchMax;
    f32 mEffRotMin;
    f32 mEffRotMax;
    f32 mEffDistMin;
    f32 mEffDistMax;
    bool mJointLimitEnable;
    bool mCollisionEnable;
    f32 mHeelOffset;
    f32 mHeelHeight;
    bool mFit;
    f32 mCheckGroundLengthUpper;
    f32 mCheckGroundLengthLower;
    f32 mGroundLevel;
    s32 mCollisionMode;
    bool mGroundDistAdapt;
    s32 mEffLimitMode;
    s32 mJointLimitMode;
    s32 mEffectorBehavior;
    f32 unk288;
    bool unk28C;
    s32 mLimitCoord;
    MtVector3 mLimitCoordOffset;
    bool mEffectorTargetModel;
    u32 mEffectorTargetJointNo;
    bool mEffectorTargetModelEnable;
    bool mUpVectorTargetModel;
    u32 mUpVectorTargetJointNo;
    bool mUpVectorTargetModelEnable;
    u32 mEffectorControl;
    MtMatrix mOffsetMat;
    MtFloat3 mTransScale;
    MtFloat3 mCenterPosOffset;
    s32 mCenterRefJntNo;
    bool mUseScale;
};

#endif
