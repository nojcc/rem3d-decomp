#ifndef GAME_U_CAMERA_MANAGE_H
#define GAME_U_CAMERA_MANAGE_H

#include "engine/MtArray.h"
#include "engine/uCamera.h"
#include "engine/uCoord.h"

class cDraw;

namespace mercs {

class cCameraBase;

extern MtVector2 DAT_008be5b0; // probably the survey angles a camera starts with

class uCameraManage : public uCamera {
    MT_CLASS(uCameraManage)

    uCameraManage() : mCamera(false), mProc(false) {
        mFlag[0] = 0;
        FUN_005be48c();
    }
    uCameraManage(s32 arg);
    virtual ~uCameraManage();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf24();
    virtual void vf2C(cDraw* context) {
    }
    virtual MtMatrix vf40(); // probably the view matrix
    virtual MtMatrix vf44(); // the projection matrix, probably
    virtual void vf48();

    s32 FUN_005bd1e0(); // the accessors of the property mCameraIdx
    void FUN_005bdb40(s32 cameraIdx);
    void FUN_005bd1e8(u32 arg);
    // Makes another camera of mCamera the current one, or none when there is no such camera. It has no
    // address: the name is ours.
    void changeCamera(s32 cameraIdx) {
        if (mCameraIdx == cameraIdx) {
            return;
        }
        if (unk130 == -1 || unk130 == mCameraIdx) {
            unk130 = mCameraIdx;
        }
        mCameraIdx = cameraIdx;
        u32 num = mCamera.mLength;
        if (static_cast<u32>(cameraIdx) >= num) {
            mCameraIdx = -1;
        }
        FUN_005be9a4(13, true);
    }
    // Changes to another camera, and to one of the settings of its resource.
    void FUN_005bd228(s32 cameraIdx, s32 cameraNo);
    s32 FUN_005bdbb0(); // probably its state
    // Probably reset the members to their first values.
    void FUN_005be48c();

    // Sets or clears a bit of mFlag.
    void FUN_005be9a4(u32 no, bool on);
    // These two have no address: the names are ours.
    bool isFlag(u32 no) const {
        return (mFlag[no >> 5] & (1 << (no & 31))) != 0;
    }
    void setFlag(u32 no, bool on) {
        FUN_005be9a4(no, on);
    }
    // The camera at an index of mCamera, or null.
    cCameraBase* FUN_005becf0(u32 no);
    // The camera mCameraIdx names, or null. It has no address: the name is ours.
    cCameraBase* getCamera() {
        cCameraBase* camera = 0;
        if (mCameraIdx != -1) {
            camera = FUN_005becf0(mCameraIdx);
        }
        return camera;
    }

    s32 unkD0; // the argument of the constructor that takes one
    uCoord* mpParent;
    s32 mParentNo;
    uCoord* mpTarget;
    s32 mTargetNo;
    s32 mPadNo;
    f32 unkE8;
    MtVector3 unkF0;
    MtVector3 unk100;
    MtVector3 unk110;
    char unk120[0xc];
    s32 mCameraIdx;
    s32 unk130;      // the index before mCameraIdx, probably
    MtArray mCamera; // of cCameraBase
    s32 unk148;      // unk148 to unk15C are indices into mCamera, or -1
    s32 unk14C;
    s32 unk150;
    s32 unk154;
    s32 unk158;
    s32 unk15C;
    MtArray mProc;
    s32 unk174; // unk174 to unk188 are indices into mProc, or -1
    s32 unk178;
    s32 unk17C;
    s32 unk180;
    s32 unk184;
    s32 unk188;
    u32 mFlag[1];
    s32 mCruelType; // a count that stops at 3
    f32 mCameraPitch;
    f32 mSlopePitch;
    f32 mSlopePitchBak;
    f32 mLerpSec;
    f32 unk1A4;
    MtVector2 mSurveyAngle;
    f32 unk1B0;
    f32 unk1B4;
    f32 unk1B8;
    bool mbInterpDepthEnable;
    bool unk1BD;
};

} // namespace mercs

#endif
