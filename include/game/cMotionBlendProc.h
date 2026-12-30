#ifndef GAME_C_MOTION_BLEND_PROC_H
#define GAME_C_MOTION_BLEND_PROC_H

#include "game/cCameraProc.h"

namespace mercs {

// A camera procedure. Only the virtual function used is declared of its own.
class cMotionBlendProc : public cCameraProc {
    MT_CLASS(cMotionBlendProc)

    // Probably starts a motion of the camera, by a number, for something at a place: a shake.
    virtual void vf54(u32 no, const MtVector3& pos);

    char unkF0[0x148];
};

} // namespace mercs

#endif
