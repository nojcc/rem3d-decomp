#ifndef ENGINE_R_SOUND_CURVE_SET_H
#define ENGINE_R_SOUND_CURVE_SET_H

#include "engine/cResource.h"

// A set of curves, probably of how a sound changes. The names in it are ours.
class rSoundCurveSet : public cResource {
    MT_CLASS(rSoundCurveSet)

    // The head of the file.
    struct Header {
        u32 mMagic;
        u32 mVersion;
        u32 mCurveNum;
        u32 mOffsetNum;
    };

    // What follows it, one for each curve; nothing is known of the two.
    struct Curve {
        u32 unk0;
        u32 unk4;
    };

    rSoundCurveSet() {
        mAttr = 18;
        mpBuffer = 0;
        mCurveNum = 0;
        mOffsetNum = 0;
        mpCurve = 0;
        unk6C = 0;
        mpOffset = 0;
    }
    virtual ~rSoundCurveSet();
    virtual const char* vf1C() const {
        return "scs";
    }
    virtual bool vf2C(MtStream& stream);
    // vf30 to vf3C are removed from the image's vtable.
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();

    u32 mCurveNum;
    u32 mOffsetNum;
    Curve* mpCurve;
    u8** unk6C;    // what follows the offsets
    u8** mpOffset; // places in the file, made into addresses when it is loaded
    u8* mpBuffer;
    u32 unk78; // nothing is known of the two
    u32 unk7C;
};

#endif
