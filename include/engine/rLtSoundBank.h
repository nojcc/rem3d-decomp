#ifndef ENGINE_R_LT_SOUND_BANK_H
#define ENGINE_R_LT_SOUND_BANK_H

#include "engine/cResource.h"

// Probably the sounds that the programs of a sequence play. Its members are unknown.
class rLtSoundBank : public cResource {
    MT_CLASS(rLtSoundBank)

    // A sound of a program. Its members are unknown; the name is ours.
    struct Region {
        char unk00[0x28];
    };

    u32 FUN_006c0900(const Region* region) const; // not written; the region's index
    // Not written. Calls func for every region of the program that the note and the velocity fall in, and says
    // whether it played one. context is handed on: each caller has a structure of its own.
    bool FUN_006c0920(bool (*func)(const Region*, void*), void* context, u32 program, u32 note, u32 velocity) const;

    char unk60[0x18];
};

#endif
