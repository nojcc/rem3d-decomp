#include "engine/uModel.h"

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
