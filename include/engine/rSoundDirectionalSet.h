#ifndef ENGINE_R_SOUND_DIRECTIONAL_SET_H
#define ENGINE_R_SOUND_DIRECTIONAL_SET_H

#include "engine/cResource.h"

// A set of how sounds differ by direction, probably. The names in it are ours.
class rSoundDirectionalSet : public cResource {
    MT_CLASS(rSoundDirectionalSet)

    // The head of the file.
    struct Header {
        u32 mMagic;
        u32 mVersion;
        u32 mDirectionalNum;
        u32 mDataNum;
    };

    // What follows it, one for each.
    struct Directional {
        u32 mId;    // 0xffff for none
        u32 mPlace; // a place in the file, made into an address when it is loaded; -1 for none
    };

    // And what follows those; nothing is known of the first three.
    struct Data {
        u32 unk0;
        u32 unk4;
        u32 unk8;
        u32 mPlace; // as Directional's
    };

    rSoundDirectionalSet() {
        mDirectionalNum = 0;
        mDataNum = 0;
        mpDirectional = 0;
        mpData = 0;
        mpBuffer = 0;
        mpIndex = 0;
        mIdNum = 0;
        mAttr = 18;
    }
    virtual ~rSoundDirectionalSet();
    virtual const char* vf1C() const {
        return "sds";
    }
    virtual bool vf2C(MtStream& stream);
    // vf30 to vf3C are removed from the image's vtable.
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();

    void FUN_003126b0(); // makes the table from the numbers to where they are

    u32 mDirectionalNum;
    u32 mDataNum;
    Directional* mpDirectional;
    Data* mpData;
    u8* mpBuffer;
    u16* mpIndex; // which of mpDirectional has each number, or 0xffff
    u16 mIdNum;   // one more than the highest number
};

#endif
