#include "engine/uCnsIK.h"

#include "engine/MtPropertyList.h"
#include "engine/cResource.h"

MT_NEW_INSTANCE(uCnsIK::uCnsJoint)
MT_NEW_INSTANCE(uCnsIK::JointInfo)
MT_NEW_INSTANCE(uCnsIK)

uCnsIK::uCnsJoint::MyDTI uCnsIK::uCnsJoint::DTI("uCnsIK::uCnsJoint", dtiOf<uConstraint>(), sizeof(uCnsJoint), 0, 2);
uCnsIK::JointInfo::MyDTI uCnsIK::JointInfo::DTI("uCnsIK::JointInfo", dtiOf<MtObject>(), sizeof(JointInfo));
uCnsIK::MyDTI uCnsIK::DTI("uCnsIK", dtiOf<uConstraint>(), sizeof(uCnsIK));

// Its constant table starts after that of the constructor, which is not written yet.
#ifdef NON_MATCHING
void uCnsIK::JointInfo::vf10(MtPropertyList* list) {
    list->FUN_002234b8(
        MtProperty(this, "mJtNo", MtProperty::TYPE_S32, &JointInfo::FUN_0071990c, &JointInfo::FUN_00634dbc));
    list->FUN_002234b8(MtProperty(this, "mRotMin", &mRotMin));
    list->FUN_002234b8(MtProperty(this, "mRotMax", &mRotMax));
    list->FUN_002234b8(MtProperty(this, "mRreverse", &mRreverse));
    list->FUN_002234b8(MtProperty(this, "mOffset", &mOffset));
    list->FUN_002234b8(MtProperty(this, "mScaleOffset", &mScaleOffset));
    list->FUN_002234b8(MtProperty(this, "mLen", &mLen, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mCnsJoint", mCnsJoint, MtProperty::ATTR_GROUP));
    if (mpJoint) {
        list->FUN_002234b8(MtProperty(this, "mpJoint", &mpJoint, 0x12));
    }
}
#endif

// The count of joints in use is compiled with conditional code instead of branches.
#ifdef NON_MATCHING
bool uCnsIK::JointInfo::FUN_00634dbc(s32 no) {
    if (no < 0) {
        no = -1;
    }
    mJtNo = no;
    uModel* model = mpOwner->vf68();
    if (model) {
        if (unk238 == 0) {
            mpOwner->FUN_001d442c(model, no);
        } else {
            mCnsJoint.FUN_001d442c(model, no);
        }
    }
    uCnsIK* owner = mpOwner;
    u32 num = owner->count();
    owner->mJointNum = num;
    if (num) {
        owner->mEffNo = num - 1;
    }
    return true;
}
#endif

// The image copies the matrices inline; here MtMatrix::operator= is called.
#ifdef NON_MATCHING
uCnsIK::JointInfo::JointInfo() : unk194(0.0f) {
    unk234 = 0.0f;
    unk240 = false;
    mJtNo = -1;
    mpJoint = 0;
    mRotMin = -90.0f;
    mRotMax = 90.0f;
    unk08 = MtMatrix::identity();
    unk108 = MtMatrix::identity();
    unk48 = MtMatrix::identity();
    unk148 = MtMatrix::identity();
    unk88 = MtMatrix::identity();
    unkC8 = MtMatrix::identity();
    unk241 = false;
    unk228 = MtFloat3(DAT_008edab0.x, DAT_008edab0.y, DAT_008edab0.z);
    mLen = 0.0f;
    mOffset = 0.0f;
    mScaleOffset = 1.0f;
    unk198 = 1.0f;
    mCnsJoint.mpJointInfo = this;
    unk238 = 0;
    mRreverse = false;
}
#endif

uCnsIK::JointInfo* uCnsIK::FUN_0062ea28(u32 index) {
    return &mJointInfo[index];
}

u32 uCnsIK::FUN_006324bc() {
    return 4;
}

void uCnsIK::vf50(u32 value) {
    uConstraint::vf50(value);
    for (s32 i = 0; i < 4; i++) {
        if (mJointInfo[i].mJtNo == -1) {
            break;
        }
        if (i >= 1) {
            mJointInfo[i].mCnsJoint.vf50(unk50);
        }
    }
}

// The count of joints in use is compiled with conditional code instead of branches.
#ifdef NON_MATCHING
void uCnsIK::vf58() {
    vf5C();
    u32 num = count();
    mJointNum = num;
    if (num) {
        mEffNo = num - 1;
    }
    for (s32 i = 0; i < mJointNum; i++) {
        mJointInfo[i].FUN_00634dbc(mJointInfo[i].mJtNo);
    }
    for (s32 i = mJointNum; i < 4; i++) {
        mJointInfo[i].FUN_00634dbc(-1);
    }
}
#endif

void uCnsIK::vf5C() {
    for (s32 i = 0; i < 4; i++) {
        if (i == 0) {
            FUN_001d4bb4();
        } else {
            mJointInfo[i].mCnsJoint.FUN_001d4bb4();
        }
    }
    unkCC4 = false;
}

void uCnsIK::vf6C(uModel* model) {
    uConstraint::vf6C(model);
    unkCB0 = model;
    unkCB8 = model;
}

const char* uCnsIK::getName() {
    if (mpCnsIKRes) {
        return mpCnsIKRes->mPath;
    }
    return cUnit::getName();
}

void uCnsIK::FUN_006324c4(u32 num) {
}

u32 uCnsIK::FUN_006352f4() {
    return unkBC;
}

// The image loads the constant 1 before it stores y.
#ifdef NON_MATCHING
MtMatrix uCnsIK::FUN_00630184() {
    MtMatrix m;
    m.v[0] = unk68.v[0];
    m.v[1] = unk68.v[1];
    m.v[2] = unk68.v[2];
    m.v[3] = unk68.v[3];
    const MtVector3& pos = mEffectorPos;
    m.v[3] = MtVector4(pos.x, pos.y, pos.z, 1.0f);
    return m;
}
#endif

void uCnsIK::FUN_00630234(const MtMatrix& m) {
    MtMatrix& d = unk68;
    d.v[0] = m.v[0];
    d.v[1] = m.v[1];
    d.v[2] = m.v[2];
    d.v[3] = m.v[3];
}

uModel* uCnsIK::FUN_006327d8() {
    return unkCB0;
}

// The image sets the flag's register before the first store.
#ifdef NON_MATCHING
void uCnsIK::FUN_006327e0(uModel* model) {
    unkCC4 = false;
    unkCB0 = model;
}
#endif

uModel* uCnsIK::FUN_0071985c() const {
    return unkCB8;
}

// The image sets the flag's register before the first store.
#ifdef NON_MATCHING
void uCnsIK::FUN_006327f0(uModel* model) {
    unkCB8 = model;
    unkCC6 = false;
}
#endif

u32 uCnsIK::FUN_00719864() const {
    return unkCB4;
}

void uCnsIK::FUN_00632800(u32 no) {
    unkCB4 = no;
}

u32 uCnsIK::FUN_0071986c() const {
    return unkCBC;
}

void uCnsIK::FUN_00632808(u32 no) {
    unkCBC = no;
}

cResource* uCnsIK::vf64() {
    return mpCnsIKRes;
}

void uCnsIK::vf2C(void* context) {
}

// Its constant table starts after that of the constructor, which is not written yet.
#ifdef NON_MATCHING
void uCnsIK::vf10(MtPropertyList* list) {
    uConstraint::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mpCnsIKRes", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uCnsIK::vf64),
                                  static_cast<MtProperty::SetResource>(&uCnsIK::vf60)));
    list->FUN_002234b8(MtProperty(this, "UpVector", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "Dir", &unk16C));
    list->FUN_002234b8(MtProperty(this, "Up", &unk170));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "IK Option", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "mUseScale", &mUseScale));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "mJointNum", &mJointNum, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mEffNo", &mEffNo, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Joint List", MtProperty::TYPE_GROUP, 4));
    list->FUN_002234b8(MtProperty(this, "mJointInfo", MtProperty::TYPE_CLASS_REF, &uCnsIK::FUN_0062ea28,
                                  &uCnsIK::FUN_00634da4, 0, &uCnsIK::FUN_006324bc, &uCnsIK::FUN_006324c4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "IK Status", MtProperty::TYPE_U32, &uCnsIK::FUN_006352f4, MtProperty::Func(),
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Effector Control", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mEffectorControl", &mEffectorControl));
    list->FUN_002234b8(MtProperty(this, "mOffsetMat", &mOffsetMat));
    list->FUN_002234b8(MtProperty(this, "mCenterRefJntNo", &mCenterRefJntNo));
    list->FUN_002234b8(MtProperty(this, "mCenterPosOffset", &mCenterPosOffset));
    list->FUN_002234b8(MtProperty(this, "mTransScale", &mTransScale));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Effector Pos", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "Manipulate EffectorPos", &unkCC4));
    list->FUN_002234b8(MtProperty(this, "Manipulate Up Vector", &unkCC6));
    list->FUN_002234b8(MtProperty(this, "mEffectorPos", &mEffectorPos));
    list->FUN_002234b8(MtProperty(this, "mUpVectorPos", &mUpVectorPos));
    list->FUN_002234b8(MtProperty(this, "Manipulate EffectorRot", &unkCC5));
    list->FUN_002234b8(
        MtProperty(this, "mEffectorRot", MtProperty::TYPE_MATRIX, &uCnsIK::FUN_00630184, &uCnsIK::FUN_00630234, 0x800));
    list->FUN_002234b8(MtProperty(this, "mEffectorTargetModelEnable", &mEffectorTargetModelEnable));
    list->FUN_002234b8(MtProperty(this, "mUpVectorTargetModelEnable", &mUpVectorTargetModelEnable));
    list->FUN_002234b8(MtProperty(this, "mpEffectorTargetModel", MtProperty::TYPE_CLASS_REF, &uCnsIK::FUN_006327d8,
                                  &uCnsIK::FUN_006327e0, 0x10));
    list->FUN_002234b8(MtProperty(this, "mpUpVectorTargetModel", MtProperty::TYPE_CLASS_REF, &uCnsIK::FUN_0071985c,
                                  &uCnsIK::FUN_006327f0, 0x10));
    list->FUN_002234b8(
        MtProperty(this, "mEffectorTargetJointNo", MtProperty::TYPE_U32, &uCnsIK::FUN_00719864, &uCnsIK::FUN_00632800));
    list->FUN_002234b8(
        MtProperty(this, "mUpVectorTargetJointNo", MtProperty::TYPE_U32, &uCnsIK::FUN_0071986c, &uCnsIK::FUN_00632808));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Limit Option", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mEffectorLimitEnable", &mEffectorLimitEnable, 0x800));
    list->FUN_002234b8(MtProperty(this, "mJointLimitEnable", &mJointLimitEnable, 0x800));
    list->FUN_002234b8(MtProperty(this, "mEffPitchMin", &mEffPitchMin));
    list->FUN_002234b8(MtProperty(this, "mEffPitchMax", &mEffPitchMax));
    list->FUN_002234b8(MtProperty(this, "mEffRotMin", &mEffRotMin));
    list->FUN_002234b8(MtProperty(this, "mEffRotMax", &mEffRotMax));
    list->FUN_002234b8(MtProperty(this, "mEffDistMin", &mEffDistMin));
    list->FUN_002234b8(MtProperty(this, "mEffDistMax", &mEffDistMax));
    list->FUN_002234b8(MtProperty(this, "Effector Limit Mode", &unkB18, 0x800));
    list->FUN_002234b8(MtProperty(this, "Joint Limit Mode", &unkB1C, 0x800));
    list->FUN_002234b8(MtProperty(this, "Limit Coordinate", &unkB28));
    list->FUN_002234b8(MtProperty(this, "Limit Coordinate Offset", &unkB30));
    list->FUN_002234b8(MtProperty(this, "Effector Behavior", &unkB24, 0x800));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Collision Option", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mCollisionEnable", &mCollisionEnable, 0x800));
    list->FUN_002234b8(MtProperty(this, "Collision Mode", &unkB20, 0x800));
    list->FUN_002234b8(MtProperty(this, "mHeelOffset", &mHeelOffset, 0x800));
    list->FUN_002234b8(MtProperty(this, "mHeelHeight", &mHeelHeight, 0x800));
    list->FUN_002234b8(MtProperty(this, "Fit Heel", &unkAE8));
    list->FUN_002234b8(MtProperty(this, "Ground Distance Adapt", &unkAE9));
    list->FUN_002234b8(MtProperty(this, "mFitDir", &mFitDir));
    list->FUN_002234b8(MtProperty(this, "mFitUp", &mFitUp));
    list->FUN_002234b8(MtProperty(this, "Check Upper", &unkAEC, 0x800));
    list->FUN_002234b8(MtProperty(this, "Check Lower", &unkAF0, 0x800));
    list->FUN_002234b8(MtProperty(this, "Ground Level", &unkB0C, 0x800));
    list->FUN_002234b8(MtProperty(this, "Ground Normal", &unkAF8, 0x800));
    list->FUN_002234b8(MtProperty(this, "mGroundDistance", &mGroundDistance, 0x3));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "SCollision Param", MtProperty::TYPE_GROUP));
    vf88(list);
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

void uCnsIK::FUN_00634da4(JointInfo* info, u32 index) {
    mJointInfo[index].FUN_00634dbc(info->mJtNo);
}

void uCnsIK::uCnsJoint::vf10(MtPropertyList* list) {
    uConstraint::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mIsEffector", &mIsEffector));
}
