#ifndef ENGINE_R_LT_SOUND_CATEGORY_FILTER_H
#define ENGINE_R_LT_SOUND_CATEGORY_FILTER_H

#include "engine/MtArray.h"
#include "engine/MtString.h"
#include "engine/LtSoundFile.h"
#include "engine/cResource.h"

// The settings of the filters of the categories of sounds. The names of the members are ours.
class rLtSoundCategoryFilter : public cResource {
    MT_CLASS(rLtSoundCategoryFilter)

    // A setting of the file.
    class cCategoryFilterData : public MtObject {
        MT_CLASS(cCategoryFilterData)

        // What the filter itself is set to. The names of the members are the property names; that of the structure is
        // ours.
        struct Param {
            bool mEnable;
            u32 mType;
            u32 mFreq;
            f32 mGain;
            f32 mQ;
        };

        cCategoryFilterData();
        virtual ~cCategoryFilterData() {
        }
        virtual void vf10(MtPropertyList* list);
        // Probably sets all of it; with no parameters it does nothing.
        virtual void vf18(const Param* param, u32 no, u32 category, const MtString& name);

        u32 mNo; // the property is mId
        u32 mCategory;
        Param mParam;
        MtString mName; // the name of this member is ours
    };

    // What the file starts with. The name is ours.
    static const u32 MAGIC = 0x004c4643;

    rLtSoundCategoryFilter() : mData(false) {
        mpIdTable = 0;
        mIdNum = 0;
        mAttr = 22;
        mHeader.mMagic = MAGIC;
        mHeader.mVersion = 1;
        mData.mAutoDelete = true;
    }
    virtual ~rLtSoundCategoryFilter();
    virtual void vf10(MtPropertyList* list);
    virtual const char* vf1C() const {
        return "cfl";
    }
    virtual bool vf2C(MtStream& stream);
    // vf30 to vf3C are removed from the image's vtable.
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();

    cCategoryFilterData* FUN_00317480(s32 no); // the setting with the number, or 0

    SoundSettingHeader mHeader;
    MtArray mData;  // the settings
    u16* mpIdTable; // their places by their numbers
    u16 mIdNum;
};

#endif
