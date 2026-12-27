#ifndef GAME_C_FREE_CAMERA_H
#define GAME_C_FREE_CAMERA_H

#include "game/cCameraBase.h"

namespace mercs {

// Probably a camera flown with a controller.
class cFreeCamera : public cCameraBase {
    MT_CLASS(cFreeCamera)

    cFreeCamera() {
    }
    cFreeCamera(uCameraManage* manage);
    virtual ~cFreeCamera();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C();
    virtual bool vf2C(f32 time);
    virtual rCameraBase* vf38();

    MtVector3 mCtrlSpeed;
    MtVector3 mRotateSpeed;
};

} // namespace mercs

#endif
