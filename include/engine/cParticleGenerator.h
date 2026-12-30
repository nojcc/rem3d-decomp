#ifndef ENGINE_C_PARTICLE_GENERATOR_H
#define ENGINE_C_PARTICLE_GENERATOR_H

#include "engine/MtColor.h"
#include "engine/MtVector.h"
#include "engine/cParticleManager.h"

class cParticleGenerator : public cParticleManager {
    MT_CLASS(cParticleGenerator)

    // One particle: what is drawn of it. The particles lie in the memory at unk20, unkCC_16 bytes each. The name is
    // ours.
    struct Unk0029262c {
        void FUN_0069743c(); // probably lets go of what the particle holds

        Unk0029262c* unk00; // the one before it in its list
        Unk0029262c* unk04; // the next
        u32 unk08_0 : 16;   // its number
        u32 unk08_16 : 16;
        u32 unk0C_0 : 16; // flags
        u32 unk0C_16 : 8;
        u32 unk0C_24 : 1; // which of the two positions is written
        u32 unk0C_25 : 1;
        u32 unk0C_26 : 1;
        u32 unk0C_27 : 5;
        char unk10[0x10];
        MtVector4 unk20[2];
    };

    // The record that moves one particle, unkD0_16 bytes each. The name is ours.
    struct Unk0028b260 {
        MtVector3 unk00; // probably which way it is going
        u32 unk10;       // flags
        char unk14[0x18];
        f32 unk2C; // probably how fast it is falling
        char unk30[0x14];
        u32 unk44_0 : 16; // flags
        u32 unk44_16 : 16;
        char unk48[8];
        MtVector3 unk50; // probably its speed
        MtFloat3 unk60;  // probably where it is
    };

    // Probably the bytes of a drawing's parameters of a type. That it is of this class rests on its place in the code.
    static u32 FUN_00288fb8(u32 type);

    cParticleGenerator();
    virtual ~cParticleGenerator();
    virtual bool vf18(uEffect* effect, u32 no, u32 joint);
    virtual bool vf1C(u8* buffer);
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(u32 value);
    virtual void vf30();
    virtual bool vf3C();
    virtual void vf40();
    // The original has zero in the slot of vf44: nothing is known of its body.
    virtual void vf44();
    virtual bool vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(cDraw* context, s32 alpha, void* buffer);

    u32 FUN_00278d0c(cDraw* context); // probably the level of detail it is drawn at

    // Takes the particle out of the live ones, puts it with the free ones and hands back the one after it.
    Unk0029262c* FUN_00277d18(Unk0029262c* particle);

    // Gives back every live particle. The name is ours.
    void freeParticles() {
        Unk0029262c* particle = unkA8;
        while (particle) {
            particle = FUN_00277d18(particle);
        }
    }

    // Whether the parent constraint's own setting is in force. The name is ours.
    void updateUnk3C_28() {
        switch (unk3C_12) {
            case 1:
            case 2:
            case 5:
            case 6:
                unk3C_28 = unk34->unk0C_0;
                break;
            default:
                unk3C_28 = 0;
                break;
        }
    }

    // Whether the particle is held to its joint, taking it as far as the joint has gone. The name is ours.
    bool carry(Unk0029262c* particle, Unk0028b260* record) {
        if (record->unk44_0 & 0x100) {
            record->unk44_0 &= ~0x100;
            return true;
        }
        if (record->unk44_0 & 0x200) {
            const MtVector3& step = unk14->unkD0;
            particle->unk20[0].x += step.x;
            particle->unk20[0].y += step.y;
            particle->unk20[0].z += step.z;
            particle->unk20[1].x += step.x;
            particle->unk20[1].y += step.y;
            particle->unk20[1].z += step.z;
            return true;
        }
        return false;
    }

    // Turns the particle the way it goes, carries it and marks what has changed. The name is ours.
    void turnAndCarry(Unk0029262c* particle, Unk0028b260* record) {
        u32 flags = 0x180;
        MtVector3 speed = record->unk50;
        speed.y -= record->unk2C;
        if (speed.lengthSq() > FLT_EPSILON) {
            record->unk00 = speed;
        }
        if (carry(particle, record)) {
            flags = 0x980;
        }
        particle->unk0C_0 |= flags;
    }

    // Two functions of the same code.
    void FUN_00298474(Unk0029262c* particle, Unk0028b260* record);
    void FUN_0029855c(Unk0029262c* particle, Unk0028b260* record);

    MtColor FUN_00277c64(MtColor color, f32 rate); // the colour, faded by the rate
    bool FUN_0029262c(Unk0029262c* particle, const Unk0028b260* source);
    bool FUN_0028b260(Unk0029262c* particle, const Unk0028b260* source, u32 arg);
    bool FUN_002b4990(Unk0029262c* particle, const Unk0028b260* source, u32 arg);

    Unk0029262c* unkA8; // the first live particle
    Unk0029262c* unkAC; // the last live one
    Unk0029262c* unkB0; // the first free one
    Unk0029262c* unkB4; // the last free one
    u32 unkB8;
    u32 unkBC;
    u32 unkC0; // where in the memory the records that move the particles start
    u32 unkC4;
    u32 unkC8_0 : 16;  // how many particles there is room for
    u32 unkC8_16 : 16; // how many are live
    u32 unkCC_0 : 16;
    u32 unkCC_16 : 16; // the size of a particle
    u32 unkD0_0 : 16;
    u32 unkD0_16 : 16; // the size of a record that moves one
    u32 unkD4_0 : 16;
    u32 unkD4_16 : 16; // the flags a particle starts with
    char unkD8[8];
    u32 unkE0_0 : 8;
    u32 unkE0_8 : 4; // probably the kind of the level of detail
    u32 unkE0_12 : 16;
    u32 unkE0_28 : 4;
    u32 unkE4_0 : 8;
    u32 unkE4_8 : 1;
    u32 unkE4_9 : 1;
    u32 unkE4_10 : 1; // whether the live particles hold something to let go of
    u32 unkE4_11 : 3;
    u32 unkE4_14 : 1;
    u32 unkE4_15 : 1;
    u32 unkE4_16 : 8; // a particle's life
    u32 unkE4_24 : 8; // and the range above it
    u8* unkE8;        // memory of its own
    u8* unkEC;        // probably parts of it, as is unkF0
    u8* unkF0;
    u32 unkF4;
    u32 unkF8;
    u32 unkFC;
    u32 unk100;
    u32 unk104;
    f32 unk108[20];
    MtVector3 unk158;
    MtVector3 unk168; // the effects' force
    MtVector3 unk178;
    char unk188[0x20];
};

#endif
