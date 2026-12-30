#ifndef ENGINE_R_LT_SOUND_REVERB_H
#define ENGINE_R_LT_SOUND_REVERB_H

#include "engine/MtArray.h"
#include "engine/MtString.h"
#include "engine/LtSoundFile.h"
#include "engine/cResource.h"

// The settings of the reverbs. The names of the members are ours.
class rLtSoundReverb : public cResource {
    MT_CLASS(rLtSoundReverb)

    // A setting of the file.
    class cSoundReverbData : public MtObject {
        MT_CLASS(cSoundReverbData)

        // What the reverb itself is set to, apart from its level. The names of the members are the property names;
        // that of the structure is ours.
        struct Param {
            u32 mInitialDelay;
            u32 mReverbDelay;
            u32 mRoomSize;
            u32 mReverbTime;
            f32 mHighDamping;
            f32 mDensity;
            f32 mERLevel;
            f32 mFRLevel;
        };

        cSoundReverbData();
        virtual ~cSoundReverbData() {
        }
        virtual void vf10(MtPropertyList* list);
        // Probably sets all of it; with no parameters it does nothing.
        virtual void vf18(const Param* param, u32 no, const MtString& name, f32 outputLevel);

        u32 mNo; // the property is mId
        Param mParam;
        f32 mOutputLevel;
        MtString mName; // the name of this member is ours
    };

    // What the file starts with. The name is ours.
    static const u32 MAGIC = 0x00564552;

    rLtSoundReverb() : mData(false) {
        mpIdTable = 0;
        mIdNum = 0;
        mAttr = 22;
        mHeader.mMagic = MAGIC;
        mHeader.mVersion = 1;
        mData.mAutoDelete = true;
    }
    virtual ~rLtSoundReverb();
    virtual void vf10(MtPropertyList* list);
    virtual const char* vf1C() const {
        return "rev_ctr";
    }
    virtual bool vf2C(MtStream& stream);
    // vf30 to vf3C are removed from the image's vtable.
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();

    cSoundReverbData* FUN_00230e5c(s32 no); // the setting with the number, or 0

    SoundSettingHeader mHeader;
    MtArray mData;  // the settings
    u16* mpIdTable; // their places by their numbers
    u16 mIdNum;
};

#endif
