#include "engine/uCnsIK.h"

#include "engine/MtPropertyList.h"

MT_NEW_INSTANCE(uCnsIK::uCnsJoint)
MT_NEW_INSTANCE(uCnsIK::JointInfo)
MT_NEW_INSTANCE(uCnsIK)

uCnsIK::uCnsJoint::MyDTI uCnsIK::uCnsJoint::DTI("uCnsIK::uCnsJoint", dtiOf<uConstraint>(), sizeof(uCnsJoint), 0, 2);
uCnsIK::JointInfo::MyDTI uCnsIK::JointInfo::DTI("uCnsIK::JointInfo", dtiOf<MtObject>(), sizeof(JointInfo));
uCnsIK::MyDTI uCnsIK::DTI("uCnsIK", dtiOf<uConstraint>(), sizeof(uCnsIK));

// The image calls the property constructors, which are still inline here.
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
    owner->unkC0 = num;
    if (num) {
        owner->unkC4 = num - 1;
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

// The image calls the property constructor, which is still inline here.
#ifdef NON_MATCHING
void uCnsIK::uCnsJoint::vf10(MtPropertyList* list) {
    uConstraint::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mIsEffector", &mIsEffector));
}
#endif
