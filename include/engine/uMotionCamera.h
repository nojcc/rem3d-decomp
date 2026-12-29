#ifndef ENGINE_U_MOTION_CAMERA_H
#define ENGINE_U_MOTION_CAMERA_H

#include "engine/rCameraList.h"
#include "engine/uCamera.h"

// A camera that plays the motions of an rCameraList.
class uMotionCamera : public uCamera {
    MT_CLASS(uMotionCamera)

    uMotionCamera();
    virtual ~uMotionCamera();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf28() {
    }
    virtual MtMatrix vf40();
    virtual MtMatrix vf44(); // probably the projection matrix

    rCameraList* FUN_002183a0() {
        return mpCameraList;
    }
    void FUN_002183a8(rCameraList* list);
    f32 FUN_00218350(); // Probably the number of frames of the motion being played

    MtVector3 mOffsetPos;
    MtVector3 mTrackPos;
    MtVector3 mTrackTarget;
    f32 mZoom;
    f32 mRoll;
    u32 mCut;
    f32 mFrame;
    f32 mSpeed;
    u32 mFovType;
    bool mTrackLink;
    bool mRepeat;
    bool mCutRepeat;
    bool mShowPath;
    u8 unk11C;
    f32 unk120[3];
    f32 unk12C[3];
    rCameraList* mpCameraList;
    MtObject* mpParent;
    s32 mParentNo;
    char unk144[4];
};

#endif
