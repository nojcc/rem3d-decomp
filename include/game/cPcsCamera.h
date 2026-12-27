#ifndef GAME_C_PCS_CAMERA_H
#define GAME_C_PCS_CAMERA_H

#include "game/cCameraBase.h"

namespace mercs {

class cPcsCamera : public cCameraBase {
    MT_CLASS(cPcsCamera)

    // Probably what one of the camera's views is set up with. The names are the property labels.
    class cCameraBaseParam : public MtObject {
        MT_CLASS(cCameraBaseParam)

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

    virtual ~cPcsCamera();
    virtual void vf10(MtPropertyList* list);

    bool unkA4;
    // The type is not known: it is registered as a class reference, and from its label it is probably an
    // rCameraBase::cInterp.
    MtObject* mpInterp;
    char unkAC[0x2c];
    cCameraBaseParam mCurrentCamera;
    cCameraBaseParam mDefaultCamera;
    cCameraBaseParam mTargetCamera;
    char unk198[0x20];
};

} // namespace mercs

#endif
