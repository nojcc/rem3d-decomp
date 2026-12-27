#include "engine/rCnsIK.h"
#include "engine/MtPropertyList.h"
#include "engine/Unk001e6d3c.h"

// Three floats in the zeroed data that both of the resource's scales start from.
extern const MtFloat3 DAT_008ed9b0;

rCnsIK::JointInfo::MyDTI rCnsIK::JointInfo::DTI("rCnsIK::JointInfo", dtiOf<MtObject>(), sizeof(JointInfo), 0, 0);
rCnsIK::MyDTI rCnsIK::DTI("rCnsIK", dtiOf<rConstraint>(), sizeof(rCnsIK), 0, 0);

MtObject* rCnsIK::MyDTI::newInstance() const {
    return new rCnsIK;
}

MtObject* rCnsIK::JointInfo::MyDTI::newInstance() const {
    return new rCnsIK::JointInfo;
}

rCnsIK::rCnsIK() {
    mAttr = 16;
    mUseScale = true;
    mDir = 4;
    mUp = 2;
    mFitDir = 1;
    mFitUp = 2;
    mEffectorLimitEnable = false;
    mEffPitchMin = -90.0f;
    mEffPitchMax = 90.0f;
    mEffRotMin = -180.0f;
    mEffRotMax = 180.0f;
    mEffDistMin = 0.0f;
    mEffDistMax = 100.0f;
    mJointLimitEnable = false;
    mCollisionEnable = false;
    mHeelOffset = 10.0f;
    mHeelHeight = 0.0f;
    mFit = true;
    mGroundDistAdapt = false;
    mCheckGroundLengthUpper = 100.0f;
    mCheckGroundLengthLower = 30.0f;
    mGroundLevel = -1.0e8f;
    mEffLimitMode = 0;
    mJointLimitMode = 0;
    mCollisionMode = 0;
    mEffectorBehavior = 0;
    unk288 = 100.0f;
    unk28C = false;
    mLimitCoord = 0;
    mJointNum = 3;
    mLimitCoordOffset = DAT_008edab0;
    mEffectorTargetModel = false;
    mEffectorTargetJointNo = 0;
    mEffectorTargetModelEnable = false;
    mUpVectorTargetModel = false;
    mUpVectorTargetJointNo = 0;
    mUpVectorTargetModelEnable = false;
    mEffectorControl = 0;
    mOffsetMat = DAT_008edb80;
    mTransScale = DAT_008ed9b0;
    mCenterRefJntNo = -1;
    mCenterPosOffset = DAT_008ed9b0;
}

void rCnsIK::vf10(MtPropertyList* list) {
    rConstraint::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mUseScale", &mUseScale));
    list->FUN_002234b8(MtProperty(this, "mJointNum", &mJointNum));
    list->FUN_002234b8(MtProperty(this, "mJoint", mJoint[0], MtProperty::ATTR_ARRAY, 16));
    list->FUN_002234b8(MtProperty(this, "mDir", &mDir));
    list->FUN_002234b8(MtProperty(this, "mUp", &mUp));
    list->FUN_002234b8(MtProperty(this, "mFitDir", &mFitDir));
    list->FUN_002234b8(MtProperty(this, "mFitUp", &mFitUp));
    list->FUN_002234b8(MtProperty(this, "mEffectorLimitEnable", &mEffectorLimitEnable));
    list->FUN_002234b8(MtProperty(this, "mEffPitchMin", &mEffPitchMin));
    list->FUN_002234b8(MtProperty(this, "mEffPitchMax", &mEffPitchMax));
    list->FUN_002234b8(MtProperty(this, "mEffRotMin", &mEffRotMin));
    list->FUN_002234b8(MtProperty(this, "mEffRotMax", &mEffRotMax));
    list->FUN_002234b8(MtProperty(this, "mEffDistMin", &mEffDistMin));
    list->FUN_002234b8(MtProperty(this, "mEffDistMax", &mEffDistMax));
    list->FUN_002234b8(MtProperty(this, "mJointLimitEnable", &mJointLimitEnable));
    list->FUN_002234b8(MtProperty(this, "mCollisionEnable", &mCollisionEnable));
    list->FUN_002234b8(MtProperty(this, "mHeelOffset", &mHeelOffset));
    list->FUN_002234b8(MtProperty(this, "mHeelHeight", &mHeelHeight));
    list->FUN_002234b8(MtProperty(this, "mFit", &mFit));
    list->FUN_002234b8(MtProperty(this, "mCheckGroundLengthUpper", &mCheckGroundLengthUpper));
    list->FUN_002234b8(MtProperty(this, "mCheckGroundLengthLower", &mCheckGroundLengthLower));
    list->FUN_002234b8(MtProperty(this, "mGroundLevel", &mGroundLevel));
    list->FUN_002234b8(MtProperty(this, "mGroundDistAdapt", &mGroundDistAdapt));
    list->FUN_002234b8(MtProperty(this, "mEffLimitMode", &mEffLimitMode));
    list->FUN_002234b8(MtProperty(this, "mJointLimitMode", &mJointLimitMode));
    list->FUN_002234b8(MtProperty(this, "mCollisionMode", &mCollisionMode));
    list->FUN_002234b8(MtProperty(this, "mEffectorBehavior", &mEffectorBehavior));
    list->FUN_002234b8(MtProperty(this, "mLimitCoord", &mLimitCoord));
    list->FUN_002234b8(MtProperty(this, "mLimitCoordOffset", &mLimitCoordOffset));
    list->FUN_002234b8(MtProperty(this, "mEffectorTargetModel", &mEffectorTargetModel));
    list->FUN_002234b8(MtProperty(this, "mEffectorTargetJointNo", &mEffectorTargetJointNo));
    list->FUN_002234b8(MtProperty(this, "mEffectorTargetModelEnable", &mEffectorTargetModelEnable));
    list->FUN_002234b8(MtProperty(this, "mUpVectorTargetModel", &mUpVectorTargetModel));
    list->FUN_002234b8(MtProperty(this, "mUpVectorTargetJointNo", &mUpVectorTargetJointNo));
    list->FUN_002234b8(MtProperty(this, "mUpVectorTargetModelEnable", &mUpVectorTargetModelEnable));
    list->FUN_002234b8(MtProperty(this, "mEffectorControl", &mEffectorControl));
    list->FUN_002234b8(MtProperty(this, "mOffsetMat", &mOffsetMat));
    list->FUN_002234b8(MtProperty(this, "mCenterRefJntNo", &mCenterRefJntNo));
    list->FUN_002234b8(MtProperty(this, "mCenterPosOffset", &mCenterPosOffset));
    list->FUN_002234b8(MtProperty(this, "mTransScale", &mTransScale));
}

bool rCnsIK::vf2C(MtStream& stream) {
    Unk001e6d3c reader;
    if (!reader.FUN_001e6d3c(stream, 4, this, 0)) {
        return false;
    }
    return true;
}

void rCnsIK::JointInfo::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mJntNo", &mJntNo));
    list->FUN_002234b8(MtProperty(this, "mRotMin", &mRotMin));
    list->FUN_002234b8(MtProperty(this, "mRotMax", &mRotMax));
    list->FUN_002234b8(MtProperty(this, "mReverse", &mReverse));
    list->FUN_002234b8(MtProperty(this, "mOffset", &mOffset));
    list->FUN_002234b8(MtProperty(this, "mScaleOffset", &mScaleOffset));
}
