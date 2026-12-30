#include "engine/uScrollCollisionSbc.h"

#include "engine/sCollision.h"

uScrollCollisionSbc::MyDTI uScrollCollisionSbc::DTI("uScrollCollisionSbc", dtiOf<uScrollCollision>(),
                                                    sizeof(uScrollCollisionSbc));

MT_NEW_INSTANCE(uScrollCollisionSbc)

uScrollCollisionSbc::uScrollCollisionSbc() {
    mpOwner = 0;
    unkB1 = false;
    mMove = false;
    mPos = DAT_008edab0;
    mQt = DAT_008edca0;
    mWMat = DAT_008edb80;
    unkB3 = true;
    unkB4 = true;
    unkB5 = true;
    mSbcHandle = -1;
    mpResource = 0;
    unkB0 = false;
    disconnect();
    mOffsetMode = 0;
    mOffset = DAT_008edab0;
    mLimitMode = 0;
    mTargetPartsIndex = 0;
    mTargetPartsID = 0;
    mUseJointWorldMatrix = false;
    mEraseWorldMatrixScale = false;
}

inline void uScrollCollisionSbc::release() {
    sCollision* collision = sCollision::getInstance();
    if (collision && !unkB0) {
        collision->FUN_00165a34(mSbcHandle);
    }
    mSbcHandle = -1;
    if (mpResource) {
        mpResource->FUN_00697960();
        mpResource = 0;
    }
}

uScrollCollisionSbc::~uScrollCollisionSbc() {
    release();
}

u32 uScrollCollisionSbc::FUN_002fb1d4() {
    return sCollision::getInstance()->FUN_0017bab0(mSbcHandle);
}

void uScrollCollisionSbc::FUN_002fb1ec(u32 type) {
    sCollision::getInstance()->FUN_0017bad8(mSbcHandle, type);
}

void uScrollCollisionSbc::FUN_002fb324(bool enable) {
}

void uScrollCollisionSbc::FUN_002fb558() {
    mpOwner = 0;
}

uModel* uScrollCollisionSbc::FUN_002fc1c4() {
    return mpOwner;
}

// Only an index past the model's joints gives a joint where mConnectModelJointIndex is set.
uModel::Joint* uScrollCollisionSbc::FUN_002fc1cc() {
    if (!mpOwner || !mConnectModelJoint) {
        return 0;
    }
    if (mConnectModelJointIndex) {
        if (mJointIndex == 255 || mJointIndex < mpOwner->FUN_00719bb0()) {
            return 0;
        }
        return &mpOwner->jointAt(mJointIndex);
    }
    if (!mUseJointNoFlag) {
        return 0;
    }
    return mpOwner->getJoint(mUseJointNo);
}

u32 uScrollCollisionSbc::FUN_002fc244() {
    return sCollision::getInstance()->FUN_0016d784(mSbcHandle);
}

void uScrollCollisionSbc::FUN_002fc25c(u32 group) {
    sCollision::getInstance()->FUN_0016d8cc(group, mSbcHandle);
}

rCollision* uScrollCollisionSbc::FUN_002fc274() {
    return mpResource;
}

void uScrollCollisionSbc::FUN_002fc27c(bool use) {
    mUseJointWorldMatrix = use;
}

bool uScrollCollisionSbc::FUN_002fc830() {
    return mConnectModelJoint;
}

void uScrollCollisionSbc::FUN_002fc838() {
    disconnect();
}

void uScrollCollisionSbc::FUN_002fd324(u32 no) {
    mConnectModelJoint = true;
    mConnectModelJointIndex = false;
    mJointIndex = 0;
    mUseJointNoFlag = true;
    mUseJointNo = no;
}

void uScrollCollisionSbc::FUN_002fd344(u32 handle) {
    release();
    mSbcHandle = handle;
    unkB0 = true;
}

void uScrollCollisionSbc::FUN_002fd3a4() {
    FUN_002fd324(0);
}

bool uScrollCollisionSbc::FUN_002fd3c4() {
    return mUseJointNoFlag;
}

bool uScrollCollisionSbc::FUN_002fd3cc() {
    return mConnectModelJointIndex;
}

void uScrollCollisionSbc::FUN_002fd3d4(bool use) {
    if (use) {
        mConnectModelJoint = true;
        mConnectModelJointIndex = false;
        mJointIndex = 0;
        mUseJointNoFlag = true;
    } else {
        disconnect();
    }
}

void uScrollCollisionSbc::FUN_002fd410(bool use) {
    if (use) {
        mConnectModelJoint = true;
        mConnectModelJointIndex = true;
        mUseJointNoFlag = false;
        mUseJointNo = 0;
    } else {
        disconnect();
    }
}

void uScrollCollisionSbc::vf2C(cDraw* context) {
}

void uScrollCollisionSbc::vf20() {
    if (unkB1) {
        if (!mpOwner || mpOwner->getBeFlag() == 3 || mpOwner->getBeFlag() == 4) {
            if (!isFix() && (mBeFlag == 2 || mBeFlag == 1)) {
                mBeFlag = 3;
            }
            return;
        }
    } else if (!mpOwner) {
        return;
    }
    if (mSbcHandle == -1) {
        mMove = false;
        return;
    }
    bool move = mpOwner->isMove();
    if (!unkB0) {
        u32 mode = mLimitMode;
        sCollision* collision = sCollision::getInstance();
        switch (mode) {
            case 0:
                if (!move) {
                    collision->FUN_00180880(mSbcHandle, false);
                    mMove = false;
                    return;
                }
                collision->FUN_00180880(mSbcHandle, true);
                break;
            case 1:
                if (!move) {
                    collision->FUN_00161ad4(mSbcHandle, mTargetPartsIndex, false);
                    mMove = false;
                    return;
                }
                collision->FUN_00161ad4(mSbcHandle, mTargetPartsIndex, true);
                break;
            case 2:
                if (!move) {
                    collision->FUN_001523e8(mSbcHandle, mTargetPartsID, false);
                    mMove = false;
                    return;
                }
                collision->FUN_001523e8(mSbcHandle, mTargetPartsIndex, true);
                break;
        }
    }
    if (mUseJointWorldMatrix) {
        FUN_002fcd14();
    } else {
        FUN_002fc284();
    }
}

void uScrollCollisionSbc::vf28() {
}

void uScrollCollisionSbc::vf18() {
    cUnit::vf18();
}

void uScrollCollisionSbc::vf24() {
}

bool uScrollCollisionSbc::FUN_006d34c8() const {
    return mUseJointWorldMatrix;
}

void uScrollCollisionSbc::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Owner", MtProperty::TYPE_CLASS_REF, &uScrollCollisionSbc::FUN_002fc1c4,
                                  &uScrollCollisionSbc::FUN_002fb208, MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "Resource(rCollision)", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uScrollCollisionSbc::FUN_002fc274),
                                  reinterpret_cast<MtProperty::SetResource>(&uScrollCollisionSbc::FUN_002fc708)));
    list->FUN_002234b8(MtProperty(this, "SbcHandle", &mSbcHandle, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "SbcType", MtProperty::TYPE_U32, &uScrollCollisionSbc::FUN_002fb1d4,
                                  &uScrollCollisionSbc::FUN_002fb1ec));
    list->FUN_002234b8(MtProperty(this, "SbcGroup", MtProperty::TYPE_U32, &uScrollCollisionSbc::FUN_002fc244,
                                  &uScrollCollisionSbc::FUN_002fc25c));
    list->FUN_002234b8(MtProperty(this, "JointConnect", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "ConnectEnable", MtProperty::TYPE_BOOL, &uScrollCollisionSbc::FUN_002fc830,
                                  &uScrollCollisionSbc::FUN_002fb324,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "JointConnectSwitch", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Connect ON", static_cast<MtProperty::Func>(&uScrollCollisionSbc::FUN_002fd3a4),
                                  MtProperty::ATTR_BUTTON | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Connect OFF",
                                  static_cast<MtProperty::Func>(&uScrollCollisionSbc::FUN_002fc838),
                                  MtProperty::ATTR_BUTTON | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "JointConnectGroup", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "UseJointNo(Flag)", MtProperty::TYPE_BOOL, &uScrollCollisionSbc::FUN_002fd3c4,
                                  &uScrollCollisionSbc::FUN_002fd3d4, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "UseJointIndex(Flag)", MtProperty::TYPE_BOOL,
                                  &uScrollCollisionSbc::FUN_002fd3cc, &uScrollCollisionSbc::FUN_002fd410,
                                  MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "UseJointNo", &mUseJointNo, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "JointIndex", &mJointIndex, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "UseJointWorldMatrix", MtProperty::TYPE_BOOL,
                                  &uScrollCollisionSbc::FUN_006d34c8, &uScrollCollisionSbc::FUN_002fc27c,
                                  MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "EraseWorldMatrixScale", &mEraseWorldMatrixScale));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "OffsetMode", &mOffsetMode));
    list->FUN_002234b8(MtProperty(this, "Offset", &mOffset));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "TargetLimitSetting", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "LimitMode", &mLimitMode));
    list->FUN_002234b8(MtProperty(this, "TargetPartsIndex", &mTargetPartsIndex));
    list->FUN_002234b8(MtProperty(this, "TargetPartsID", &mTargetPartsID));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "BeforeFrameOwnerInfo", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "Move", &mMove, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Pos", &mPos, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Qt", &mQt, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "WMat", &mWMat, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "For Serialize UI", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "JointConnectGroup(IO)", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "ConnectModelJoint(IO)", &mConnectModelJoint, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty(this, "ConnectModelJointIndex(IO)", &mConnectModelJointIndex, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "UseJointIndex(IO)", &mJointIndex, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "ConnectJointNo(IO)", &mConnectModelJoint, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "UseJointNo(IO)", &mUseJointNo, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}
