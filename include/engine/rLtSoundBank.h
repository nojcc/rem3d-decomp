#ifndef ENGINE_R_LT_SOUND_BANK_H
#define ENGINE_R_LT_SOUND_BANK_H

#include "engine/cResource.h"

class rLtSoundSource;

// Probably the sounds that the programs of a sequence play.
class rLtSoundBank : public cResource {
    MT_CLASS(rLtSoundBank)

    // A sound of a program, as the file has it behind its samples' path. The names are ours, as are those of the
    // types and members below.
    struct Region {
        rLtSoundSource* mpSource; // the samples, once loaded
        char unk04[0x4C];
    };

    struct Program {
        u32 mNo; // the low half is the program's number
        union {
            u32 mFirstRegion; // in the file
            Region* mpRegion; // once loaded
        };
        u32 mRegionNum;
    };

    // Probably what is kept of each of the keys that have something of their own.
    struct Entry {
        u32 unk00;
        u8 mKey;
        char unk05[0x3];
    };

    // The start of the file.
    struct Header {
        u32 mMagic;
        u32 mVersion;
        u32 mProgramNum;
        u32 mRegionNum;
        u32 mEntryNum;
    };

    rLtSoundBank() {
        mAttr = 16;
        mProgramNum = 0;
        mpProgram = 0;
        mRegionNum = 0;
        mpRegion = 0;
        mEntryNum = 0;
        mpEntry = 0;
    }
    virtual ~rLtSoundBank() {
        FUN_001f4c9c();
    }
    virtual const char* vf1C() const {
        return "sbk";
    }
    virtual bool vf2C(MtStream& stream);
    // vf30 to vf3C are removed from the image's vtable.
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();

    void FUN_001f4c9c();               // frees what was loaded
    Entry* FUN_006c0c24(u8 key) const; // the entry of a key, or 0

    u32 FUN_006c0900(const Region* region) const; // not written; the region's index
    // Not written. Calls func for every region of the program that the note and the velocity fall in, and says
    // whether it played one. context is handed on: each caller has a structure of its own.
    bool FUN_006c0920(bool (*func)(const Region*, void*), void* context, u32 program, u32 note, u32 velocity) const;

    u32 mProgramNum;
    Program* mpProgram;
    u32 mRegionNum;
    Region* mpRegion;
    u32 mEntryNum;
    Entry* mpEntry;
};

#endif
