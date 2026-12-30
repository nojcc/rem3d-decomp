#include "engine/sScene.h"
#include "engine/uModel.h"

#include <string.h>

// uModel::vf50 is here too: the table it reads lies at the end of this file's constants.

#ifdef NON_MATCHING
// In the loop over the joints the original keeps more of the rows' addresses of the matrix in the stack, where the
// copy and the conversion to a quaternion read them, in a frame 6 words larger; it also stores the zeros of the first
// branch in another order and gives several values other registers. Ours is 20 words shorter.
void uModel::vf50(rModel* model) {
    if (mpModel == model) {
        return;
    }
    mModelStatus = 0;
    mMotionCalcFlag = 0;
    bool init = true;
    if (unkC04) {
        for (u32 i = 0; i < unkC08; i++) {
            sScene::getInstance()->FUN_00620258(unkC04[i]);
        }
        DTI.FUN_008048e0()->memFree(unkC04);
        unkC04 = 0;
        unkC08 = 0;
    }
    if (!model || model->unk64 != unk258) {
        for (u32 i = 0; i < mBlendNum; i++) {
            DTI.FUN_008048e0()->memFree(mMotion[i].unk128);
            mMotion[i].unk128 = 0;
        }
        if (unk25C) {
            delete[] unk25C;
            unk25C = 0;
        }
        DTI.FUN_008048e0()->memFree(unk264);
        unk264 = 0;
        unkBF8 = 2;
        unk258 = 0;
        DTI.FUN_008048e0()->memFree(unkC40);
        unkC40 = 0;
    } else if (mpModel && memcmp(mpModel->unk60, model->unk60, unk258 * sizeof(rModel::JointInfo)) == 0) {
        init = false;
    }
    uBaseModel::vf50(model);
    if (!mpModel) {
        unk260 = DAT_0083e2d4;
        return;
    }
    u32 jointNum = mpModel->unk64;
    const rModel::JointInfo* info = mpModel->unk60;
    const MtMatrix* mats = mpModel->unk68;
    unk260 = mpModel->unk100;
    if (!unk25C && jointNum) {
        unk25C = new (16) Joint[jointNum];
        unk264 = static_cast<u8*>(DTI.FUN_008048e0()->memAlloc(jointNum, 16));
        if (!unk25C) {
            if (mpModel) {
                mpModel->FUN_00697960();
                mpModel = 0;
            }
            return;
        }
        for (u32 i = 0; i < mBlendNum; i++) {
            u32 size = jointNum * sizeof(Motion::Unk128);
            Motion::Unk128* work = static_cast<Motion::Unk128*>(DTI.FUN_008048e0()->memAlloc(size, 16));
            mMotion[i].unk128 = work;
            if (work) {
                memset(work, 0, size);
            }
            mMotion[i].mState |= 2;
        }
        unk258 = static_cast<u8>(jointNum);
        unkC40 = static_cast<Unk0063d290*>(DTI.FUN_008048e0()->memAlloc(jointNum * sizeof(Unk0063d290), 16));
        memset(unkC40, 0, jointNum * sizeof(Unk0063d290));
        for (u32 i = 0; i < jointNum; i++) {
            unkC40[i].unk00 = -1;
        }
    }
    unkC08 = mpModel->unk80;
    unkC04 = static_cast<u32*>(DTI.FUN_008048e0()->memAlloc(unkC08 * sizeof(u32), 16));
    for (u32 i = 0; i < unkC08; i++) {
        unkC04[i] = sScene::getInstance()->FUN_0061f0b0(mpModel->unk78[i].unk00);
    }
    if (!init) {
        return;
    }
    for (u32 i = 0; i < jointNum; i++) {
        Joint& joint = unk25C[i];
        const rModel::JointInfo& data = info[i];
        joint.mParent = data.mParent;
        joint.mType = 0;
        joint.mNo = data.mNo;
        joint.mAttr = 0;
        joint.mSymmetry = data.mSymmetry;
        joint.mOffset = data.mOffset;
        joint.mLength = data.mLength;
        joint.unk08 = mats[i];
        joint.mpConstraint = 0;
        joint.mTrans = joint.mOffset;
        matrixToQuat(joint.mQuat, mats[i]);
        joint.mScale = DAT_008edac0;
        joint.mDepth = 0;
        joint.unk9C = this;
        joint.unk98_16 = 0;
    }
    countChildren();
    FUN_0063d7a0();
}
#endif

void uModel::vf10(MtPropertyList* list) {
    uBaseModel::vf10(list);
    list->FUN_002234b8(MtProperty(this, "ModelStatus", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "mModelStatus", &mModelStatus, MtProperty::ATTR_GROUP | MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    if (MtProperty* debug = list->FUN_006c344c(MtProperty::TYPE_GROUP, "Debug")) {
        MtPropertyList entries;
        entries.FUN_002234b8(MtProperty(this, "mMotionBlurDist", &mMotionBlurDist));
        entries.FUN_002234b8(MtProperty(this, "mMotionBlurLimite", &mMotionBlurLimite));
        entries.FUN_002234b8(MtProperty(this, "mUpdateNormal", &mUpdateNormal));
        entries.FUN_002234b8(MtProperty(this, "mParentJoint", &mParentJoint));
        list->FUN_002231ec(entries, debug->mpPrev);
    }
    if (MtProperty* parts = list->FUN_006c344c(MtProperty::TYPE_GROUP, "Parts")) {
        MtPropertyList entries;
        entries.FUN_002234b8(MtProperty(this, "MotionData", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
        entries.FUN_002234b8(MtProperty(
            this, "mpMotionList", "resource", reinterpret_cast<MtProperty::GetResource>(&uModel::FUN_0063ff84),
            reinterpret_cast<MtProperty::SetResource>(&uModel::FUN_0063ceb4), MtProperty::ATTR_ARRAY,
            reinterpret_cast<MtProperty::Func>(&uModel::FUN_0063f6cc),
            reinterpret_cast<MtProperty::Func>(&uModel::FUN_0063f6d4)));
        list->FUN_002231ec(entries, parts->mpPrev);
    }
    list->FUN_002234b8(MtProperty(this, "Motion", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mMotion", mMotion[0], MtProperty::ATTR_ARRAY, 8));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Motion Speed", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mNullTransScale", &mNullTransScale));
    list->FUN_002234b8(MtProperty(this, "mDeltaPos", &mDeltaPos));
    list->FUN_002234b8(MtProperty(this, "mDeltaQuat", &mDeltaQuat));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Motion Desc", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(
        MtProperty(this, "mBlendNum", MtProperty::TYPE_U32, &uModel::FUN_00719ba8, &uModel::FUN_0063b1fc));
    list->FUN_002234b8(MtProperty(this, "mMotionCalcFlag", MtProperty::TYPE_U32, &uModel::FUN_00719ca4,
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_READ_ONLY, MtProperty::Func()));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Morph", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mMorphWeight", mMorphWeight, MtProperty::ATTR_ARRAY, 4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Debug Selected Joint", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Update Joint Dependency", static_cast<MtProperty::Func>(&uModel::FUN_00640f40),
                                  MtProperty::ATTR_BUTTON | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mShowJointNo", &mShowJointNo));
    list->FUN_002234b8(MtProperty(this, "Joint", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mJoint", MtProperty::TYPE_CLASS, &uModel::FUN_006428b8, &uModel::FUN_006447ac,
                                  MtProperty::ATTR_GROUP, &uModel::FUN_00719bb0, &uModel::FUN_0063b2f4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
