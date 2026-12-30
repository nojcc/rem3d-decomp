#ifndef ENGINE_R_LT_SOUND_REQUEST_H
#define ENGINE_R_LT_SOUND_REQUEST_H

#include "engine/LtSoundFile.h"
#include "engine/MtArray.h"
#include "engine/MtNullptr.h"
#include "engine/cResource.h"
#include "engine/rLtSoundBank.h"

// The sounds that can be asked for, each with the bank it plays from. The names of the members are ours.
class rLtSoundRequest : public cResource {
    MT_CLASS(rLtSoundRequest)

    // A sound, as the file has it. Most of it is unknown. The name is ours, as are those of the members.
    struct Request {
        u16 mId; // LT_SOUND_NO_ID if it cannot be asked for by a number
        char unk02[0x52];
        s32 mBankNo;          // which of the file's paths is the bank's, -1 for none
        rLtSoundBank* mpBank; // the bank, once loaded
    };

    // The start of the file, and the sounds behind it. The names are ours.
    struct Header {
        u32 mMagic;
        u32 mVersion;
        u32 mRequestNum;
        u32 mPathTable; // where the offsets of the banks' paths are in the file
        Request mRequests[1];
    };

    rLtSoundRequest() : mBanks(false) {
        mAttr = 18;
        mpData = nullptr;
        mRequestNum = 0;
        mpRequest = nullptr;
        mpIdTable = nullptr;
        mIdNum = 0;
    }
    virtual ~rLtSoundRequest();
    virtual const char* vf1C() const {
        return "srq";
    }
    virtual bool vf2C(MtStream& stream);
    // vf30 to vf3C are removed from the image's vtable.
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();

    void FUN_0024ef08(); // frees what was loaded or built
    void FUN_0024f064(); // makes the table from the sounds' numbers to their places
    // Lets go of the bank of every sound; the name is ours.
    void releaseBanks() {
        for (u32 i = 0; i < mRequestNum; i++) {
            if (mpRequest[i].mpBank) {
                mpRequest[i].mpBank->FUN_00697960();
                mpRequest[i].mpBank = 0;
            }
        }
    }

    char* mpData; // the file's bytes, or 0 if the sounds were not loaded from a file
    u32 mRequestNum;
    Request* mpRequest;
    MtArray mBanks; // probably the banks of sounds that were not loaded from a file
    u16* mpIdTable;
    u16 mIdNum;
};

#endif
