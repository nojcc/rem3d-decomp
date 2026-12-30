#ifndef GAME_C_MOTION_CAMERA_H
#define GAME_C_MOTION_CAMERA_H

#include "engine/uMotionCamera.h"
#include "game/cCameraBase.h"

namespace mercs {

// The camera of the fourth kind that uCameraManage makes (constructor at 0x5bcfec). It holds a uMotionCamera.
class cMotionCamera : public cCameraBase {
    MT_CLASS(cMotionCamera)

    // Probably plays entry no of the list from a place; false when it cannot.
    virtual bool vf54(rCameraList* list, u32 no, bool arg, f32 x, f32 y, f32 z);

    // Whether unkA8's camera list has an entry for the cut it is at, probably.
    bool FUN_0071259c() const;

    uMotionCamera unkA8;
    char unk1F0[0x60];
};

} // namespace mercs

#endif
