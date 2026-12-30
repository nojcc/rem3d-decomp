#ifndef ENGINE_R_SOUND_MOTION_SE_H
#define ENGINE_R_SOUND_MOTION_SE_H

#include "engine/MtArray.h"
#include "engine/MtString.h"
#include "engine/cResource.h"

// The sounds that go with motions.
class rSoundMotionSe : public cResource {
    MT_CLASS(rSoundMotionSe)

    // One of the sounds. The names of the members are the property names.
    class cSoundMotionSeData : public MtObject {
        MT_CLASS(cSoundMotionSeData)

        cSoundMotionSeData();
        virtual ~cSoundMotionSeData() {
            releaseResource(mpSoundRequest);
        }
        virtual void vf10(MtPropertyList* list);

        // The accessors of the property SoundRequest.
        cResource* FUN_00232a88();
        void FUN_00232a90(cResource* request);

        // The settings that playing a sound reads. The name of the structure and of the member are ours.
        struct Param {
            bool mSeJointAttachFlag;
            s16 mUniqueID;
            u32 mSeReqID;
            s32 mSeJointID;
            f32 mUpOfsetY;
            f32 mDownOfsetY;
            u32 mFreeWork;
        };

        // The name is ours.
        Param* getParam() {
            return &mParam;
        }

        Param mParam;
        char mPath[0x40];          // the path of the sound request; the name is ours
        cResource* mpSoundRequest; // probably; the name is ours
        MtString mComment;
    };

    // What the file starts with, and the version of it. The names are ours.
    static const u32 MAGIC = 0x0045534d;
    static const u8 VERSION = 6;

    rSoundMotionSe() : mData(false) {
        mAttr = 18;
        mMagic = MAGIC;
        mVersion = VERSION;
        mpIdTable = 0;
        mIdNum = 0;
        mData.mAutoDelete = true;
    }
    virtual ~rSoundMotionSe();
    virtual void vf10(MtPropertyList* list);
    virtual const char* vf1C() const {
        return "mse";
    }
    virtual bool vf2C(MtStream& stream);
    // vf30 to vf3C are removed from the image's vtable.
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();

    cSoundMotionSeData* FUN_00232c44(u16 id); // the sound with the number, or 0

    // The same as getData below, for other files to call: the original has both.
    cSoundMotionSeData* FUN_00232700(u32 index);

    // The sound at the place in the list, or 0. The name is ours.
    cSoundMotionSeData* getData(u32 index) const {
        cSoundMotionSeData* data = 0;
        u32 length = mData.mLength;
        if (length != 0 && index < length) {
            data = static_cast<cSoundMotionSeData*>(mData.mpArray[index]);
        }
        return data;
    }

    // Frees the table of the places of the sounds. The name is ours.
    void releaseIdTable() {
        if (mpIdTable) {
            delete[] mpIdTable;
            mpIdTable = 0;
        }
    }

    // Builds the table of places. The name is ours.
    void createIdTable();

    u32 mMagic;
    u8 mVersion;
    MtArray mData;  // the sounds; the property is mMotionSe
    u16* mpIdTable; // their places by their numbers
    u16 mIdNum;
    u32 unk84;
};

#endif
