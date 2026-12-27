#include "engine/MtPropertyList.h"
#include "engine/uMotionCamera.h"

MT_NEW_INSTANCE(uMotionCamera)

uMotionCamera::uMotionCamera() {
    mpCameraList = 0;
    mCut = 0;
    mFrame = 0.0f;
    mSpeed = 1.0f;
    mRepeat = false;
    mCutRepeat = false;
    mShowPath = false;
    mTrackLink = false;
    mFovType = 0;
    mOffsetPos = DAT_008edab0;
    mTrackPos = DAT_008edab0;
    mTrackTarget = DAT_008edab0;
    mRoll = 0.0f;
    mZoom = 0.0f;
    mParentNo = -1;
    mpParent = 0;
    unk11C = 0;
    unk120[0] = 1.0f;
    unk120[1] = 0.0f;
    unk120[2] = 0.0f;
    unk12C[0] = 1.0f;
    unk12C[1] = 0.0f;
    unk12C[2] = 0.0f;
}

uMotionCamera::~uMotionCamera() {
    if (mpCameraList) {
        FUN_00697960(mpCameraList);
        mpCameraList = 0;
    }
}

#ifdef NON_MATCHING
// 00218350. The original reads mCut before the header and keeps the branches where ours are conditional instructions.
f32 uMotionCamera::FUN_00218350() {
    if (mpCameraList) {
        rCameraList::Header* header = mpCameraList->mpHeader;
        rCameraList::Motion* motion = header && header->mMotionNum > mCut ? header->mpMotion[mCut] : 0;
        if (motion) {
            return static_cast<f32>(motion->mFrameNum);
        }
    }
    return 0.0f;
}
#endif

void uMotionCamera::FUN_002183a8(rCameraList* list) {
    if (mpCameraList) {
        FUN_00697960(mpCameraList);
        mpCameraList = 0;
    }
    mpCameraList = list;
    if (mpCameraList) {
        FUN_00697924(mpCameraList);
    }
}

void uMotionCamera::vf10(MtPropertyList* list) {
    uCamera::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mFovType", &mFovType));
    list->FUN_002234b8(MtProperty(this, "Coord", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | 4));
    list->FUN_002234b8(MtProperty(this, "mpParent", &mpParent, 0x10));
    list->FUN_002234b8(MtProperty(this, "mParentNo", &mParentNo));
    list->FUN_002234b8(MtProperty(this, "Offset", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | 4));
    list->FUN_002234b8(MtProperty(this, "mOffsetPos", &mOffsetPos));
    list->FUN_002234b8(MtProperty(this, "mTrackPos", &mTrackPos));
    list->FUN_002234b8(MtProperty(this, "mTrackTarget", &mTrackTarget));
    list->FUN_002234b8(MtProperty(this, "mTrackLink", &mTrackLink));
    list->FUN_002234b8(MtProperty(this, "mZoom", &mZoom));
    list->FUN_002234b8(MtProperty(this, "mRoll", &mRoll));
    list->FUN_002234b8(MtProperty(this, "Resource", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | 4));
    list->FUN_002234b8(MtProperty(this, "mpCameraList", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uMotionCamera::FUN_002183a0),
                                  reinterpret_cast<MtProperty::SetResource>(&uMotionCamera::FUN_002183a8)));
    list->FUN_002234b8(MtProperty(this, "Motion", MtProperty::TYPE_GROUP, MtProperty::ATTR_GROUP | 4));
    list->FUN_002234b8(MtProperty(this, "mCut", &mCut));
    list->FUN_002234b8(MtProperty(this, "mFrame", &mFrame));
    list->FUN_002234b8(MtProperty(this, "mSpeed", &mSpeed));
    list->FUN_002234b8(MtProperty(this, "mRepeat", &mRepeat));
    list->FUN_002234b8(MtProperty(this, "mCutRepeat", &mCutRepeat));
    list->FUN_002234b8(MtProperty(this, "mShowPath", &mShowPath));
}
