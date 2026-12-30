#ifndef GAME_R_CAMERA_BASE_H
#define GAME_R_CAMERA_BASE_H

#include "engine/MtArray.h"
#include "engine/MtHermiteCurve.h"
#include "engine/Unk001de250.h"
#include "engine/cResource.h"

namespace mercs {

class rCameraBase : public cResource {
    MT_CLASS(rCameraBase)

    // Probably how a camera moves from one setting to the next.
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

    // Probably the part of a model a camera is tied to.
    class cPartsSetting : public MtObject {
        MT_CLASS(cPartsSetting)

        cPartsSetting();
        virtual ~cPartsSetting();
        virtual void vf10(MtPropertyList* list);
        virtual bool vf18(Unk001de250& reader); // loads the member
        // A slot the vtable has; nothing is known of the function.
        virtual void vf1C();

        u32 unk04; // bit 4: mNameCrc is shown read only
        u32 mNameCrc;
    };

    rCameraBase();
    virtual ~rCameraBase();
    virtual void vf10(MtPropertyList* list);
    virtual void vf40();                      // a slot the vtable has; nothing is known of the function
    virtual void vf44(MtPropertyList* list) { // the properties of a camera's file
    }
    virtual u32 vf48() { // Probably the number of cameras
        return mArray.mLength;
    }
    virtual MtObject* vf4C(s32 no); // Probably the settings of one camera

    MtArray mArray; // of the derived class's cElement
    u32 mMagic;
};

} // namespace mercs

#endif
