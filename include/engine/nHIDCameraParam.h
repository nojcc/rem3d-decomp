#ifndef ENGINE_N_HID_CAMERA_PARAM_H
#define ENGINE_N_HID_CAMERA_PARAM_H

#include "engine/MtObject.h"
#include "engine/MtRect.h"

namespace nHID {

// Probably what a camera of the console is set up with. The member names are the property names.
class CameraParam : public MtObject {
    MT_CLASS(CameraParam)

    CameraParam() {
    }
    virtual ~CameraParam() {
    }

    MtPoint mTrimmingPos;
    MtSize mTrimmingSize;
    MtRect mAutoExposureWindow;
    MtRect mAutoWhiteBalanceWindow;
    u32 mSize;
    u32 mFlip;
    u32 mEffect;
    u32 mFrameRate;
    u32 mWhiteBalance;
    u32 mPhotoMode;
    u32 mContrast;
    u32 mLensCorrection;
    u32 mContext;
    u32 mTrimming;
    s8 mExposure;
    s8 mSharpness;
    bool mAutoExposure;
    bool mNoizeFilter;
};

// The second windows are probably those of the right camera.
class StereoCameraParam : public CameraParam {
    MT_CLASS(StereoCameraParam)

    StereoCameraParam() {
    }
    virtual ~StereoCameraParam() {
    }
    virtual void vf10(MtPropertyList* list);

    MtRect mAutoExposureWindowR;
    MtRect mAutoWhiteBalanceWindowR;
};

} // namespace nHID

#endif
