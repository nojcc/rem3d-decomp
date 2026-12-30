#include "engine/uModel.h"

uModel::Motion::MyDTI uModel::Motion::DTI("uModel::Motion", dtiOf<MtObject>(), sizeof(uModel::Motion));

// In a file of its own: in uModel.cpp these constants would sit close enough to uModel::Joint::vf10's to be read
// through the same pointer, and the original's are read through another.
void uModel::Motion::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Param", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mMotionNo", MtProperty::TYPE_U32, &Motion::getMotionNo, &Motion::setMotionNo));
    list->FUN_002234b8(MtProperty(this, "mMotionNoHex", MtProperty::TYPE_U32, &Motion::getMotionNo,
                                  &Motion::setMotionNo, MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mFrame", MtProperty::TYPE_F32, &Motion::FUN_00719eb0, &Motion::FUN_00644304));
    list->FUN_002234b8(MtProperty(this, "mFrameMax", &mFrameMax, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mSpeed", &mSpeed));
    list->FUN_002234b8(MtProperty(this, "mBlend", &mBlend));
    list->FUN_002234b8(MtProperty(this, "mInterCount", &mInterCount, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mInterFrame", &mInterFrame));
    list->FUN_002234b8(MtProperty(this, "mLoopFrame", &mLoopFrame));
    list->FUN_002234b8(MtProperty(this, "mState", &mState, MtProperty::ATTR_GROUP | MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mAttr", &mAttr, MtProperty::ATTR_800));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "mInterCurve", &mInterCurve));
    list->FUN_002234b8(MtProperty(this, "Sequence", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mSequence", mSequence, MtProperty::ATTR_ARRAY | MtProperty::ATTR_800, 4));
    list->FUN_002234b8(
        MtProperty(this, "mPrevSequence", mPrevSequence, MtProperty::ATTR_ARRAY | MtProperty::ATTR_800, 4));
    list->FUN_002234b8(MtProperty(this, "Null", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "mPrevTrans", &mPrevTrans, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mPrevQuat", &mPrevQuat, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mBaseTrans", &mBaseTrans, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mBaseQuat", &mBaseQuat, MtProperty::ATTR_READ_ONLY));
}

// Here and not in uModel.cpp, where its caller is: the original calls it, and there it would be inlined.
void uModel::FUN_0063febc() {
    u32 num = unk258;
    if (num == 0) {
        return;
    }
    for (u32 i = 0; i < num; i++) {
        unk264[i] = i;
    }
    if (num >= 2) {
        for (u32 i = 0; i < num - 1; i++) {
            for (u32 j = i + 1; j < num; j++) {
                const Joint& first = unk25C[unk264[i]];
                const Joint& second = unk25C[unk264[j]];
                if (first.mDepth > second.mDepth) {
                    u8 index = unk264[j];
                    unk264[j] = unk264[i];
                    unk264[i] = index;
                }
            }
        }
    }
}

// Here and not in uModel.cpp, where its caller is, for the same reason.
MT_ARRAY_DELETE_OUT_OF_LINE(uModel::Joint)
MT_ALIGNED_ARRAY_NEW(uModel::Joint)
