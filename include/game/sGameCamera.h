#ifndef GAME_S_GAME_CAMERA_H
#define GAME_S_GAME_CAMERA_H

#include "engine/sCamera.h"

namespace mercs {

class uCameraManage;

class sGameCamera : public sCamera {
    MT_CLASS(sGameCamera)

    void FUN_005b9a1c();
    void FUN_005ba050();
    uCamera* FUN_005b989c();       // probably the camera of the screen that is being handled
    uCameraManage* FUN_005b9d40(); // probably that camera, if it is a uCameraManage

    // The two cameras: uPlayer::FUN_005861c4 picks one by the player.
    uCameraManage* unkD8C;
    uCameraManage* unkD90;
};

} // namespace mercs

#endif
