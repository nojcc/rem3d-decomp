#ifndef ENGINE_R_LT_SOUND_STREAM_REQUEST_H
#define ENGINE_R_LT_SOUND_STREAM_REQUEST_H

#include "engine/LtSoundFile.h"
#include "engine/MtArray.h"
#include "engine/Unk00267658.h"
#include "engine/cResource.h"

// Probably the sounds that can be asked for and are read while they play. The names of the members are ours.
class rLtSoundStreamRequest : public cResource {
    MT_CLASS(rLtSoundStreamRequest)

    // A sound, as the file has it. Most of it is unknown. The name is ours, as are those of the members.
    struct Request {
        u16 mId; // LT_SOUND_NO_ID if it cannot be asked for by a number
        char unk02[0x62];
    };

    // Probably what one of the sounds is streamed with. Named after its vtable.
    struct Unk00862e24 : public MtObject {
        // Released as the resource itself is.
        static void operator delete(void* p) {
            rLtSoundStreamRequest::operator delete(p);
        }
        static void operator delete[](void* p) {
            Unk00862e24::operator delete(p);
        }

        virtual ~Unk00862e24() {
            if (mpSource) {
                mpSource->FUN_00697960();
                mpSource = 0;
            }
        }

        char unk004[0x234];
        cResource* mpSource; // probably its sound source
        Unk00267658 unk23C;
    };

    rLtSoundStreamRequest() : mBanks(false) {
        mAttr = 18;
        mpStreams = 0;
        unk80 = 0;
        mpData = 0;
        mRequestNum = 0;
        mpRequest = 0;
        mpIdTable = 0;
        mIdNum = 0;
    }
    virtual ~rLtSoundStreamRequest();
    virtual const char* vf1C() const {
        return "stq";
    }
    virtual bool vf2C(MtStream& stream);
    // vf30 to vf3C are removed from the image's vtable.
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();

    void FUN_003142f0(); // releases what was loaded
    void FUN_003145fc(); // builds the table of the sounds' places by their numbers

    char* mpData; // the file, when it is kept as one block
    u32 mRequestNum;
    Request* mpRequest; // memory of its own when the file is not kept
    MtArray mBanks;     // probably the banks
    char* unk80;        // as mpRequest
    Unk00862e24* mpStreams;
    u32 mStreamNum; // probably
    u32 unk8C;
    u16* mpIdTable;
    u16 mIdNum;
};

#endif
