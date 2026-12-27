#ifndef GAME_R_TPS_CAMERA_H
#define GAME_R_TPS_CAMERA_H

#include "engine/MtVector.h"
#include "game/rCameraBase.h"

namespace mercs {

class rTPSCamera : public rCameraBase {
    MT_CLASS(rTPSCamera)

    // One setting of the camera. Elv, Ntrl and Dip are the labels of three groups of its properties.
    class cElement : public rCameraBase::cInterp {
        MT_CLASS(cElement)

        cElement()
            : mFovElv(0.0f), mPitchMin(0.0f), mDistanceElv(0.0f), mFovNtrl(0.0f), unk98(0.0f), mDistanceNtrl(0.0f),
              mFovDip(0.0f), mPitchMax(0.0f), mDistanceDip(0.0f) {
        }
        virtual void vf10(MtPropertyList* list);
        virtual bool vf18(Unk001ddd30& reader);

        MtVector3 mRotatePos;
        MtVector3 mTransPos;
        MtVector3 mFront;
        f32 mFovElv;
        f32 mPitchMin;
        f32 mDistanceElv;
        f32 mFovNtrl;
        f32 unk98;
        f32 mDistanceNtrl;
        f32 mFovDip;
        f32 mPitchMax;
        f32 mDistanceDip;
        f32 mSurveyAngleLeft;
        f32 mSurveyAngleRight;
        f32 mSurveyAngleUp;
        f32 mSurveyAngleDown;
    };
};

} // namespace mercs

#endif
