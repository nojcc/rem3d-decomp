#ifndef ENGINE_R_EFFECT_LIST_H
#define ENGINE_R_EFFECT_LIST_H

#include "engine/MtColor.h"
#include "engine/MtMatrix.h"
#include "engine/MtVector.h"
#include "engine/cResource.h"

class rEffectAnim;
class rTexture;

struct Unk001f08b8;
struct Unk0065197c;

// A list of effects, declared as far as its users need. The names of the members and of the structures are ours.
class rEffectList : public cResource {
    MT_CLASS(rEffectList)

    // One of the records at 0x6c, one for each effect of the list.
    struct Unk6C {
        u32 unk00;
        u32 unk04;
        rTexture* unk08;
        u32 unk0C;
        u32 unk10;
        rEffectAnim* unk14;
        u32 unk18;
        Unk001f08b8* unk1C; // probably the shapes its particles start on
        char unk20[0xC];
        MtFloat3 unk2C;

        bool FUN_001ced28() const; // whether the low 20 bits of unk00 are clear
    };

    // The first words of the records that start the data.
    struct Unk64 {
        u32 unk00_0 : 8;
        u32 unk00Offset : 24; // of the words of flags or of an Unk00 in the data, or 0
        u32 unk04_0 : 8;      // the type of the effect
        u32 unk04Offset : 24; // of a ParticleParam in the data, or 0
        u32 unk08_0 : 4;
        u32 unk08_4 : 4;
        u32 unk08Offset : 24; // of an Unk08 in the data, or 0
        char unk0C[4];
    };

    // What Unk64::unk08Offset leads to.
    struct Unk08 {
        u32 unk00;
        u32 unk04;
        u32 unk08;
        u32 unk0C_0 : 1;
        u32 unk0C_1 : 31;
    };

    // What Unk64::unk00Offset leads to.
    struct Unk00 {
        u32 unk00;
        u32 unk04;
        u32 unk08; // flags
        u32 unk0C_0 : 24;
        u32 unk0C_24 : 8; // the number of values
        u32 unk10[1];
    };

    // How what is near a camera or far from it fades out. The names are ours.
    struct DistanceFade {
        u32 unk00_0 : 16;
        // 0x2000: the alpha fades with the distance (tested at 0x6518ac); 0x4000: nothing is drawn nearer than
        // mNearEnd; 0x8000: nothing farther than mFarStart
        u32 mFlags : 16;
        char unk04[0xc];
        f32 mNearStart;    // nothing is drawn this near
        f32 mNearEnd;      // from here on the alpha is whole
        f32 mFarStart;     // from here on it fades again
        f32 mFarEnd;       // nothing is drawn this far
        f32 mAngleFade[2]; // probably the angles that the fade with the direction of view runs between
        f32 mAlphaFloor;   // the alpha does not fade below this
        f32 unk2C;
    };

    // What the particles of an effect are made from. Each type of effect adds its own members.
    struct ParticleParam {
        u32 unk00_0 : 8;  // added to the unit's draw mode
        u32 unk00_8 : 8;  // probably how the particles are blended
        u32 unk00_16 : 1; // whether it has a DistanceFade; only uSimpleEffect shows this
        u32 unk00_17 : 1;
        u32 unk00_18 : 6;
        u32 unk00_24 : 8;
        u32 unk04; // flags
        u32 unk08;
        u32 unk0C;
        f32 unk10;
        u32 unk14_0 : 16;
        u32 unk14_16 : 8; // a number and the range above it
        u32 unk14_24 : 8;
        u32 unk18_0 : 12;
        u32 unk18_12 : 4;
        u32 unk18_16 : 16;
        f32 unk1C; // probably what the speed of the size is multiplied by in every step
        MtRange unk20;
        MtRange unk28; // probably the size
        MtRange unk30; // probably what the size changes by in every step
        u32 unk38_0 : 16;
        u32 unk38_16 : 16; // where the keys of the size are
        u32 unk3C_0 : 16;
        u32 unk3C_16 : 16;
        u32 unk40_0 : 8;
        u32 unk40_8 : 8;
        u32 unk40_16 : 16; // where the keys of the colour are
        u32 unk44_0 : 16;  // where the keys of the animation's frame are
        u32 unk44_16 : 16;
        MtColor unk48[2];
        u32 unk50_0 : 16;
        u32 unk50_16 : 8; // a number and the range above it
        u32 unk50_24 : 8;
        u32 unk54_0 : 16; // a number and the range above it
        u32 unk54_16 : 16;
        f32 unk58; // probably the animation's speed
        f32 unk5C;

        // The most that the number at unk14_16 can come to is above nothing.
        bool hasUnk14() const {
            return unk14_16 + unk14_24 != 0;
        }

        // Keys lie behind the values, at the offset one of them gives from the start; 0 is none. The name is ours.
        const Unk0065197c* getKeys(u32 offset) const {
            return offset ? reinterpret_cast<const Unk0065197c*>(reinterpret_cast<const u8*>(this) + offset) : 0;
        }
        const DistanceFade* getDistanceFade() const {
            return unk3C_16 ? reinterpret_cast<const DistanceFade*>(reinterpret_cast<const u8*>(this) + unk3C_16) : 0;
        }
    };

    // The values of the movement that FUN_0029c6e8 steps. The name is ours.
    struct Unk0029c6e8 : public ParticleParam {
        char unk60[0x144];
        f32 unk1A4;
        u32 unk1A8;
    };

    struct ParticleParam0 : public ParticleParam {
        char unk60[0x110];
        MtRange unk170;
        char unk178[8];
        MtRange unk180;
        char unk188[8];
        f32 unk190; // what the speed they turn at is multiplied by in every step
        char unk194[4];
        u32 unk198; // where the keys of their angle are
    };

    // What the lines of some particles are made from. It stands at another place in each type that has one.
    struct Unk00297b40 {
        char unk00[0x70];
        MtVector4 unk70[1]; // the points of the line, as many as a particle has
    };

    struct ParticleParam1 : public ParticleParam {
        char unk60[0x148];
        u32 unk1A8_0 : 16;  // where the keys of the second colour are
        u32 unk1A8_16 : 16; // where the keys of the first width are
        u32 unk1AC_0 : 16;  // where the keys of the second width are
        u32 unk1AC_16 : 16;
        Unk00297b40 unk1B0;
    };

    struct ParticleParam2 : public ParticleParam {
        char unk60[0x110];
        MtRange unk170[3];
        char unk188[0x18];
        u32 unk1A0; // flags
        char unk1A4[0x1c];
        MtRange unk1C0;
        MtRange unk1C8;
    };

    struct ParticleParam3 : public ParticleParam {
        char unk60[0x114];
        u32 unk174_0 : 16;
        u32 unk174_16 : 16; // where the keys of the second colour are
        char unk178[8];
        Unk00297b40 unk180;
    };

    struct ParticleParam4 : public ParticleParam {
        Unk00297b40 unk60;
    };

    struct ParticleParam15 : public ParticleParam {
        char unk60[0x12c];
        u32 unk18C; // probably the frames a particle's line waits, and the range above them
    };

    struct ParticleParam19 : public ParticleParam {
        char unk60[0x160];
        Unk00297b40 unk1C0;
    };

    struct ParticleParam20 : public ParticleParam {
        char unk60[0x110];
        MtRange unk170;
        char unk178[8];
        MtRange unk180;
        char unk188[8];
        MtRange unk190;
        char unk198[8];
        MtVector2 unk1A0; // what the two sizes are multiplied by
    };

    struct ParticleParam23 : public ParticleParam {
        char unk60[0x15c];
        u32 unk1BC; // where in this record another one is, or 0
        char unk1C0[0x30];
        MtRange unk1F0[3];
        MtRange unk208[3];
    };

    // What a trail is made from.
    struct TrailParam : public ParticleParam {
        char unk60[0x80];
        MtMatrix unkE0[4];
        u32 unk1E0[4];
        u32 unk1F0; // flags
        u32 unk1F4_0 : 16;
        u32 unk1F4_16 : 16; // probably the frames its alpha takes to reach the whole
        u32 unk1F8_0 : 8;
        u32 unk1F8_8 : 24;
    };

    // What the table of offsets at unk74_16 points at.
    struct Unk74 {
        char unk00[0x20];
        MtFloat3 unk20; // probably where the effect is placed
    };

    struct Unk48 {
        char unk00[0x48];
        u32 unk48_0 : 8;
        u32 unk48_8 : 4;
        u32 unk48_12 : 4;
        u32 unk48_16 : 16;
    };

    // What an effect is left out of a drawing by; probably.
    struct Bounds {
        MtAABB mBox;     // around the effect, at a scale of 1
        f32 mRadius;     // of a sphere around it, at a scale of 1
        f32 mDistanceSq; // how far, squared, a camera sees it from
    };

    // The start of the file's data.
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
        u32 unk08_0 : 16;  // the offset of a Bounds from the header, or 0
        u32 unk08_16 : 16; // the offset of an Unk48 from the header, or 0

        const Bounds* getBounds() const {
            return unk08_0 ? reinterpret_cast<const Bounds*>(reinterpret_cast<const u8*>(this) + unk08_0) : 0;
        }
        const Unk48* getUnk48() const {
            return unk08_16 ? reinterpret_cast<const Unk48*>(reinterpret_cast<const u8*>(this) + unk08_16) : 0;
        }
    };

    const Header* getHeader() const {
        u32 offset = mDataOffset;
        return offset ? reinterpret_cast<const Header*>(mpBuffer + offset) : 0;
    }

    // The records that start the data, one for each effect.
    const Unk64* getEntries() const {
        return reinterpret_cast<const Unk64*>(mpBuffer);
    }

    // The words of flags named by record number no of those that start the data, or null.
    const u32* getFlags(u32 no) const {
        const Unk64& entry = getEntries()[no];
        return entry.unk00Offset ? reinterpret_cast<const u32*>(mpBuffer + entry.unk00Offset) : 0;
    }

    // The records that one of those names, or null. The names are ours.
    const Unk00* getUnk00(const Unk64& entry) const {
        return entry.unk00Offset ? reinterpret_cast<const Unk00*>(mpBuffer + entry.unk00Offset) : 0;
    }

    const ParticleParam* getParticleParam(const Unk64& entry) const {
        return entry.unk04Offset ? reinterpret_cast<const ParticleParam*>(mpBuffer + entry.unk04Offset) : 0;
    }

    const Unk08* getUnk08(const Unk64& entry) const {
        return entry.unk08Offset ? reinterpret_cast<const Unk08*>(mpBuffer + entry.unk08Offset) : 0;
    }

    // The record that entry no of the table of offsets at unk74_16 leads to. The name is ours.
    const Unk74* getUnk74(u32 no) const {
        return reinterpret_cast<const Unk74*>(mpBuffer + reinterpret_cast<const u32*>(mpBuffer + unk74_16)[no]);
    }

    f32 mBaseFps; // probably
    u8* mpBuffer;
    u32 unk68;
    Unk6C* unk6C;
    u32 unk70_0 : 16; // the number of effects
    u32 unk70_16 : 16;
    u32 unk74_0 : 16;
    u32 unk74_16 : 16;
    u32 unk78_0 : 4;
    u32 unk78_4 : 4; // probably the type of a drawing's parameters
    u32 unk78_8 : 24;
    u32 unk7C;
    char unk80[0xc];
    u32 mDataOffset;
};

#endif
