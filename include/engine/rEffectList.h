#ifndef ENGINE_R_EFFECT_LIST_H
#define ENGINE_R_EFFECT_LIST_H

#include "engine/MtColor.h"
#include "engine/MtVector.h"
#include "engine/cResource.h"

// A list of effects, declared as far as its users need. The names of the members and of the structure are ours.
class rEffectList : public cResource {
    MT_CLASS(rEffectList)

    // The start of the file's data.
    // One of the records at 0x6c; what it describes is not known.
    struct Unk6C {
        u32 unk00;
        u32 unk04;
        char unk08[0x30];
    };

    // What the rest of the data holds, declared by the users that read it.
    struct Unk00;
    struct Unk74;

    // What the particles of an effect are made from. Each type of effect adds its own members.
    struct ParticleParam {
        u32 unk00_0 : 8;  // added to the unit's draw mode
        u32 unk00_8 : 8;  // probably how the particles are blended
        u32 unk00_16 : 1; // whether it has an Unk3C
        u32 unk00_17 : 7;
        u32 unk00_24 : 8;
        u32 unk04; // flags
        u32 unk08;
        char unk0C[8];
        u32 unk14_0 : 16;
        u32 unk14_16 : 8; // a number and the range above it
        u32 unk14_24 : 8;
        u32 unk18_0 : 12;
        u32 unk18_12 : 4;
        u32 unk18_16 : 16;
        char unk1C[0xc];
        MtRange unk28; // probably the size
        char unk30[0xc];
        u32 unk3C_0 : 16;
        u32 unk3C_16 : 16;
        u32 unk40_0 : 8;
        u32 unk40_8 : 24;
        char unk44[4];
        MtColor unk48[2];
        u32 unk50_0 : 16;
        u32 unk50_16 : 8; // a number and the range above it
        u32 unk50_24 : 8;
        u32 unk54_0 : 16; // a number and the range above it
        u32 unk54_16 : 16;
        f32 unk58; // probably the animation's speed
        char unk5C[0x114];
    };

    struct ParticleParam2 : public ParticleParam {
        MtRange unk170[3];
        char unk188[0x18];
        u32 unk1A0; // flags
        char unk1A4[0x1c];
        MtRange unk1C0;
        MtRange unk1C8;
    };

    struct ParticleParam20 : public ParticleParam {
        MtRange unk170;
        char unk178[8];
        MtRange unk180;
        char unk188[8];
        MtRange unk190;
        char unk198[8];
        MtVector2 unk1A0; // what the two sizes are multiplied by
    };

    // The first words of the records that start the data.
    struct Unk64 {
        u32 unk00_0 : 8;
        u32 unk00_8 : 24; // an offset into the data, or 0
        char unk04[0xc];
    };

    struct Unk48 {
        char unk00[0x48];
        u32 unk48_0 : 8;
        u32 unk48_8 : 4;
        u32 unk48_12 : 4;
        u32 unk48_16 : 16;
    };

    struct Header {
        u32 unk00_0 : 1;
        u32 unk00_1 : 1;
        u32 unk00_2 : 1;
        u32 unk00_3 : 1;
        u32 unk00_4 : 28;
        u32 mDrawView : 10;
        u32 unk04_10 : 6;
        u32 mBoundaryType : 4;
        u32 unk04_20 : 4;
        u32 unk04_24 : 8;
        u32 unk08_0 : 16;
        u32 unk08_16 : 16; // the offset of an Unk48 from the header, or 0

        const Unk48* getUnk48() const {
            return unk08_16 ? reinterpret_cast<const Unk48*>(reinterpret_cast<const u8*>(this) + unk08_16) : 0;
        }
    };

    const Header* getHeader() const {
        u32 offset = mDataOffset;
        return offset ? reinterpret_cast<const Header*>(mpBuffer + offset) : 0;
    }

    // The words of flags named by record number no of those that start the data, or null.
    const u32* getFlags(u32 no) const {
        const Unk64& entry = reinterpret_cast<const Unk64*>(mpBuffer)[no];
        return entry.unk00_8 ? reinterpret_cast<const u32*>(mpBuffer + entry.unk00_8) : 0;
    }

    f32 mBaseFps; // probably
    u8* mpBuffer;
    u32 unk68;
    Unk6C* unk6C;
    u32 unk70_0 : 16; // the number of effects
    u32 unk70_16 : 16;
    char unk74[8];
    u32 unk7C;
    char unk80[0xc];
    u32 mDataOffset;
};

#endif
