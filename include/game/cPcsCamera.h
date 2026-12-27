#ifndef GAME_C_PCS_CAMERA_H
#define GAME_C_PCS_CAMERA_H

#include "game/cCameraBase.h"

namespace mercs {

class cPcsCamera : public cCameraBase {
    MT_CLASS(cPcsCamera)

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

    char unkA8[0x110];
};

} // namespace mercs

#endif
