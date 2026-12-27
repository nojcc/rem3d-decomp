#ifndef GAME_C_PCS_CAMERA_H
#define GAME_C_PCS_CAMERA_H

#include "game/cCameraBase.h"

namespace mercs {

class cPcsCamera : public cCameraBase {
    MT_CLASS(cPcsCamera)

    // Probably what one of the camera's views is set up with. The names are the property labels.
    class cCameraBaseParam : public MtObject {
        MT_CLASS(cCameraBaseParam)

        cCameraBaseParam();
        virtual ~cCameraBaseParam();
        virtual void vf10(MtPropertyList* list);

        f32 mFarPlane;
        f32 mNearPlane;
        f32 mFov;
        MtVector3 mCameraPos;
        MtVector3 mCameraUp;
        MtVector3 mTargetPos;
    };

    // Probably how the camera rolls to each side.
    class cPcsCameraParam : public MtObject {
        MT_CLASS(cPcsCameraParam)

        cPcsCameraParam();
        virtual ~cPcsCameraParam();
        virtual void vf10(MtPropertyList* list);

        u32 mFuncFlag;
        u32 mRollR_AcNum;
        f32 mRollAngleR;
        u32 mRollL_AcNum;
        f32 mRollAngleL;
        u32 mRollU_AcNum;
        f32 mRollAngleU;
        u32 mRollD_AcNum;
        f32 mRollAngleD;
    };

    cPcsCamera()
        : mpInterp(0), unk198(0), unk19C(false), unk1A0(0.0f), unk1A4(0.0f), unk1A8(0.0f), unk1AC(0.0f), unk1B0(0.0f) {
    }
    cPcsCamera(uCameraManage* manage);
    virtual ~cPcsCamera();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // goes back to the default view
    virtual void vf1C();
    virtual bool vf2C(f32 time);
    virtual rCameraBase* vf38();
    virtual MtObject* vf44();

    // Whether vf18 found bit 4 of the camera manager's mFlag clear. Where it was set, vf18 clears it and vf1C sets it
    // again.
    bool unkA4;
    // The type is not known: it is registered as a class reference, and from its label it is probably an
    // rCameraBase::cInterp.
    MtObject* mpInterp;
    cPcsCameraParam unkAC;
    cCameraBaseParam mCurrentCamera;
    cCameraBaseParam mDefaultCamera;
    cCameraBaseParam mTargetCamera;
    s32 unk198;
    bool unk19C;
    f32 unk1A0;
    f32 unk1A4;
    f32 unk1A8;
    f32 unk1AC;
    f32 unk1B0;
};

} // namespace mercs

#endif
