#ifndef GAME_R_FPS_CAMERA_H
#define GAME_R_FPS_CAMERA_H

#include "engine/MtVector.h"
#include "game/rCameraBase.h"

namespace mercs {

class rFPSCamera : public rCameraBase {
    MT_CLASS(rFPSCamera)

    // Probably one setting of the camera.
    class cElement : public rCameraBase::cInterp {
        MT_CLASS(cElement)

        cElement() {
            mPartsSetting.unk04 = 16;
        }
        virtual void vf10(MtPropertyList* list);
        virtual bool vf18(Unk001de250& reader);

        f32 mFov;
        MtVector3 mPos;
        MtVector3 mRotate;
        rCameraBase::cPartsSetting mPartsSetting;
    };

    rFPSCamera() {
        mAttr = 0x12;
    }
    virtual ~rFPSCamera();
    virtual const char* getExt() const;
    virtual bool vf2C(MtStream& stream);
    virtual void vf44(MtPropertyList* list);
};

} // namespace mercs

#endif
