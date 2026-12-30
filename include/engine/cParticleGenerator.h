#ifndef ENGINE_C_PARTICLE_GENERATOR_H
#define ENGINE_C_PARTICLE_GENERATOR_H

#include "engine/MtVector.h"
#include "engine/cParticleManager.h"

class cParticleGenerator : public cParticleManager {
    MT_CLASS(cParticleGenerator)

    struct Unk0029262c {
        char unk00[0xc];
        u32 unk0C_0 : 24;
        u32 unk0C_24 : 1; // which of the two positions is written
        u32 unk0C_25 : 7;
        char unk10[0x10];
        MtVector4 unk20[2];
    };

    struct Unk0028b260 {
        char unk00[0x60];
        MtFloat3 unk60;
    };

    // Probably the bytes of a drawing's parameters of a type. That it is of this class rests on its place in the code.
    static u32 FUN_00288fb8(u32 type);
    bool FUN_0029262c(Unk0029262c* particle, const Unk0028b260* source);
    bool FUN_0028b260(Unk0029262c* particle, const Unk0028b260* source, u32 arg);
    bool FUN_002b4990(Unk0029262c* particle, const Unk0028b260* source, u32 arg);

    char unkA8[0x100];
};

#endif
