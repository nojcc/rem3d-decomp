#ifndef GAME_U_CAMERA_MANAGE_H
#define GAME_U_CAMERA_MANAGE_H

#include "engine/MtArray.h"
#include "engine/uCamera.h"
#include "engine/uCoord.h"

class cDraw;

namespace mercs {

class cCameraBase;
class cCameraProc;
class cMotionCamera;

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
    void FUN_005bdbf4();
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
    // Changes the current camera, as FUN_005bdb40 does.
    void FUN_005bd1e8(u32 arg);
    // Changes to another camera, and to one of the settings of its resource.
    void FUN_005bd228(s32 cameraIdx, s32 cameraNo);
    s32 FUN_005bdbb0(); // the low byte of the current camera's mCameraID, or -1 when mCameraIdx is -1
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
    // The cameras unk150 and unk154 name, and the entries of mProc unk184 and unk188 name, or null.
    cCameraBase* FUN_005bdae0();
    cMotionCamera* FUN_005bdb10();
    cCameraProc* FUN_005bdb80();
    cCameraProc* FUN_005bd318();
    // The camera at an index of mCamera, or null, and the one mCameraIdx names. They have no address: the names
    // are ours.
    cCameraBase* findCamera(u32 no);
    cCameraBase* getCamera();

    // The entry of mProc at an index, or null. It has no address: the name is ours.
    cCameraProc* getProc(u32 no);

    s32 unkD0; // the argument of the constructor that takes one
    uCoord* mpParent;
    s32 mParentNo;
    uCoord* mpTarget;
    s32 mTargetNo;
    s32 mPadNo;
    // unkE8 to unk128 keep the last results of the current camera, which the unit takes its own from.
    f32 unkE8;        // the field of view
    MtVector3 unkF0;  // the position
    MtVector3 unk100; // the up direction
    MtVector3 unk110; // the target
    f32 unk120;       // unk120 to unk128: the depth range, level and bias
    f32 unk124;
    f32 unk128;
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
