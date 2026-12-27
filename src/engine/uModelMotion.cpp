#include "engine/uModel.h"

// In a file of its own: in uModel.cpp these constants would sit close enough to uModel::Joint::vf10's to be read
// through the same pointer, and the original's are read through another.
void uModel::Motion::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty("Param", MtProperty::TYPE_GROUP, this, 4));
    list->FUN_002234b8(MtProperty("mMotionNo", MtProperty::TYPE_U32, this, &Motion::getMotionNo, &Motion::setMotionNo));
    list->FUN_002234b8(MtProperty("mMotionNoHex", MtProperty::TYPE_U32, this, &Motion::getMotionNo,
                                  &Motion::setMotionNo, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty("mFrame", MtProperty::TYPE_F32, this, &Motion::getFrame, &Motion::setFrame));
    list->FUN_002234b8(MtProperty("mFrameMax", &mFrameMax, this, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty("mSpeed", &mSpeed, this));
    list->FUN_002234b8(MtProperty("mBlend", &mBlend, this));
    list->FUN_002234b8(MtProperty("mInterCount", &mInterCount, this, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty("mInterFrame", &mInterFrame, this));
    list->FUN_002234b8(MtProperty("mLoopFrame", &mLoopFrame, this));
    list->FUN_002234b8(MtProperty("mState", &mState, this, MtProperty::ATTR_GROUP | MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty("mAttr", &mAttr, this, 0x800));
    list->FUN_002234b8(MtProperty("", MtProperty::TYPE_GROUP_END, this));
    list->FUN_002234b8(MtProperty("mInterCurve", &mInterCurve, this));
    list->FUN_002234b8(MtProperty("Sequence", MtProperty::TYPE_GROUP, this, 4));
    list->FUN_002234b8(MtProperty("mSequence", mSequence, this, 0x820, 4));
    list->FUN_002234b8(MtProperty("mPrevSequence", mPrevSequence, this, 0x820, 4));
    list->FUN_002234b8(MtProperty("Null", MtProperty::TYPE_GROUP, this));
    list->FUN_002234b8(MtProperty("mPrevTrans", &mPrevTrans, this, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty("mPrevQuat", &mPrevQuat, this, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty("mBaseTrans", &mBaseTrans, this, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty("mBaseQuat", &mBaseQuat, this, MtProperty::ATTR_READ_ONLY));
}
