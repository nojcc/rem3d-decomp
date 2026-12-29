#ifndef GAME_C_CAMERA_PROC_H
#define GAME_C_CAMERA_PROC_H

#include "game/cCameraBase.h"

namespace mercs {

// A camera that uCameraManage runs after its current one, and whose results replace that camera's.
class cCameraProc : public cCameraBase {
    MT_CLASS(cCameraProc)

    bool unkA4; // whether vf2C is to be called
    // The results. uCameraManage::vf24 copies them over what it took from the current camera's mFov, mCameraPos,
    // mCameraUp, mTargetPos, mDepthRange, mDepthLevel and mDepthBias.
    f32 unkA8;
    MtVector3 unkB0;
    MtVector3 unkC0;
    MtVector3 unkD0;
    f32 unkE0;
    f32 unkE4;
    f32 unkE8;
};

} // namespace mercs

#endif
