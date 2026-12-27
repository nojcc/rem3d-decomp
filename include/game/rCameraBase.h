#ifndef GAME_R_CAMERA_BASE_H
#define GAME_R_CAMERA_BASE_H

#include "engine/MtHermiteCurve.h"
#include "engine/Unk001de250.h"
#include "engine/cResource.h"

namespace mercs {

class rCameraBase : public cResource {
    MT_CLASS(rCameraBase)

    // How a camera moves from one setting to the next.
    class cInterp : public MtObject {
        MT_CLASS(cInterp)

        cInterp();
        virtual ~cInterp();
        virtual void vf10(MtPropertyList* list);
        virtual bool vf18(Unk001de250& reader); // loads the members
        // A slot the vtable has; nothing is known of the function.
        virtual void vf1C();

        f32 mLagInterpGamma;
        f32 mLagMainGamma;
        f32 mLagWaitEpsilon;
        f32 mLagMoveEpsilon;
        f32 mInterpSec;
        MtHermiteCurve mHermiteCurve;
    };

    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual u32 vf48() const;       // Probably the number of cameras
    virtual MtObject* vf4C(s32 no); // Probably the settings of one camera

    char unk60[0x18];
};

} // namespace mercs

#endif
