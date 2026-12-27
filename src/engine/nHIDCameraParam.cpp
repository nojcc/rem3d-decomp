#include "engine/nHIDCameraParam.h"

#include "engine/MtPropertyList.h"

namespace nHID {

MT_NEW_INSTANCE(CameraParam)
MT_NEW_INSTANCE(StereoCameraParam)

// The base's members are registered here too: it has no vf10 of its own.
void StereoCameraParam::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mSize", &mSize));
    list->FUN_002234b8(MtProperty(this, "mFlip", &mFlip));
    list->FUN_002234b8(MtProperty(this, "mEffect", &mEffect));
    list->FUN_002234b8(MtProperty(this, "mFrameRate", &mFrameRate));
    list->FUN_002234b8(MtProperty(this, "mWhiteBalance", &mWhiteBalance));
    list->FUN_002234b8(MtProperty(this, "mPhotoMode", &mPhotoMode));
    list->FUN_002234b8(MtProperty(this, "mContrast", &mContrast));
    list->FUN_002234b8(MtProperty(this, "mLensCorrection", &mLensCorrection));
    list->FUN_002234b8(MtProperty(this, "mExposure", &mExposure));
    list->FUN_002234b8(MtProperty(this, "mSharpness", &mSharpness));
    list->FUN_002234b8(MtProperty(this, "mAutoExposure", &mAutoExposure));
    list->FUN_002234b8(MtProperty(this, "mNoizeFilter", &mNoizeFilter));
    list->FUN_002234b8(MtProperty(this, "mContext", &mContext, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mTrimming", &mTrimming, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mTrimmingPos", &mTrimmingPos, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mTrimmingSize", &mTrimmingSize, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mAutoExposureWindow", &mAutoExposureWindow, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty(this, "mAutoWhiteBalanceWindow", &mAutoWhiteBalanceWindow, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mAutoExposureWindowR", &mAutoExposureWindowR, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(
        MtProperty(this, "mAutoWhiteBalanceWindowR", &mAutoWhiteBalanceWindowR, MtProperty::ATTR_READ_ONLY));
}

} // namespace nHID
