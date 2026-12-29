#ifndef GAME_R_SCOPE_CAMERA_H
#define GAME_R_SCOPE_CAMERA_H

#include "engine/MtVector.h"
#include "game/rCameraBase.h"

namespace mercs {

// Registered under cResource; its code is that of an rCameraBase.
class rScopeCamera : public rCameraBase {
    MT_CLASS(rScopeCamera)

    // Probably one setting of the view through a scope.
    class cElement : public rCameraBase::cInterp {
        MT_CLASS(cElement)

        cElement()
            : mLookLength(10.0f), mLookMargin(5.0f), mOffset(DAT_008edab0), mPeekSec(0.0f), mPeekLength(0.0f),
              mZoomMin(33.0f), mZoomMax(3.0f) {
        }
        virtual void vf10(MtPropertyList* list);
        virtual bool vf18(Unk001de250& reader);

        f32 mLookLength;
        f32 mLookMargin;
        MtVector3 mOffset;
        f32 mPeekSec;
        f32 mPeekLength;
        f32 mZoomMin;
        f32 mZoomMax;
    };

    rScopeCamera() {
        mAttr = 0x12;
    }
    virtual ~rScopeCamera();
    virtual const char* getExt() const;
    virtual bool vf2C(MtStream& stream);
    virtual void vf44(MtPropertyList* list);

    f32 mZoomSpeed;
};

} // namespace mercs

#endif
