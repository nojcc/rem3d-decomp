#ifndef ENGINE_C_PARTICLE_GENERATOR_H
#define ENGINE_C_PARTICLE_GENERATOR_H

#include "engine/MtColor.h"
#include "engine/MtVector.h"
#include "engine/cParticleManager.h"

// The record that moves one particle, unkD0_16 bytes each. The name is ours.
struct Unk0028b260 {
    MtVector3 unk00; // probably which way it is going
    u32 unk10_0 : 2; // probably how it follows its parent
    u32 unk10_2 : 2;
    u32 unk10_4 : 1; // it still grows
    u32 unk10_5 : 11;
    u32 unk10_16 : 8; // the steps it stays where it is
    u32 unk10_24 : 8;
    char unk14[4];
    f32 unk18; // probably how far its growth has got
    f32 unk1C; // probably what the speed it turns at is multiplied by in every step
    char unk20[0xC];
    f32 unk2C; // probably how fast it is falling
    char unk30[0x14];
    u32 unk44_0 : 16; // flags
    u32 unk44_16 : 16;
    char unk48[8];
    MtVector3 unk50; // probably its speed
    MtFloat3 unk60;  // probably where it is
};

// What a particle's start is told, and what it says back. The name is ours.
struct Unk002798bc {
    MtVector3 unk00;  // probably where it starts from
    u32 unk10_0 : 16; // the same bits as unk0C of the particle
    u32 unk10_16 : 8;
    u32 unk10_24 : 1;
    u32 unk10_25 : 1;
    u32 unk10_26 : 1;
    u32 unk10_27 : 1;
    u32 unk10_28 : 4;
    u32 unk14_0 : 16;
    u32 unk14_16 : 16;
    f32 unk18;
    f32 unk1C;
    f32 unk20; // the particle's alpha as its animation starts it

    Unk002798bc() : unk00(DAT_008edab0) {
        unk10_0 = 0;
        unk10_16 = 0;
        unk14_0 = unk14_16 = 0;
        unk10_24 = unk10_25 = unk10_26 = unk10_27 = 0;
        unk10_28 = 0;
        unk18 = unk1C = 0.0f;
        unk20 = 1.0f;
    }
};

// An animation as far as it has got. The names are ours.
struct Unk001c8fb8 {
    u32 unk00_0 : 16; // 1: it goes on, 2: it starts again, 4: it goes backwards, 8: it ends with its last frame
    u32 unk00_16 : 16;
    u32 unk04_0 : 16;  // how many frames there are
    u32 unk04_16 : 16; // the last one
    f32 unk08;         // the frame it is at
    f32 unk0C;         // how far a step goes

    // Goes a step on; false once it has ended.
    bool FUN_001c8fb8();

    // Goes to a frame, which may be past either end; false once it has ended. The name is ours.
    bool setFrame(f32 frame) {
        unk08 = frame;
        if (unk00_0 & 2) {
            if (frame < 0.0f) {
                unk08 = frame + unk04_0;
            } else if (frame >= unk04_0) {
                unk08 = frame - unk04_0;
            }
        } else if (unk00_0 & 8) {
            if (frame < 0.0f) {
                unk08 = 0.0f;
                return false;
            }
            if (frame >= unk04_0) {
                unk08 = unk04_16 + 0.999999f;
                return false;
            }
        } else {
            if (frame < 0.0f) {
                unk08 = 0.0f;
                return true;
            }
            if (frame >= unk04_0) {
                unk08 = unk04_16 + 0.999999f;
            }
        }
        return true;
    }
};

// What every particle of a generator has after the start that all have. The name is ours.
struct Unk002779c4 : public Unk0029262c {
    f32 unk40[2]; // probably its size, in this step and the one before
    f32 unk48;    // probably how much the size changes
    u32 unk4C;

    // As it is taken from the free ones. The name is ours.
    void setUp(u32 number, u32 step) {
        unk08_16 = number;
        unk0C_24 = 0;
        unk0C_25 = 1;
        unk0C_26 = 1;
        unk10 = step;
        unk14 = 0;
        unk4C = 0;
        unk0C_16 = 0;
        unk0C_27 = 0;
    }
};

// A particle that has a line. The name is ours.
struct Unk002c9ff8 : public Unk002779c4 {
    char unk50[0x2c];
    u32 unk7C_0 : 8; // how the line is drawn
    u32 unk7C_8 : 8; // how many points it has
    u32 unk7C_16 : 16;
};

// A particle of the movement numbered 11. The name is ours.
struct Unk00276200 : public Unk002779c4 {
    char unk50[0x10];
    f32 unk60[2]; // probably the size it has, in this step and the one before
    f32 unk68;    // probably the size it starts with
    f32 unk6C;    // probably how much that changes
    f32 unk70;    // probably the largest

    void setSize(f32 low, f32 width, f32 step) { // the name is ours
        unk68 = low;
        unk6C = step;
        unk70 = low + width;
        if (step != 0.0f) {
            unk10 |= 1;
        }
    }

    // Changes the size by a step, up to the largest; false once there is none left. The name is ours.
    bool grow(f32& size) {
        size = unk68;
        if (unk10 & 1) {
            size += unk6C;
            if (size < 0.0f) {
                return false;
            }
            if (unk70 < size) {
                size = unk70;
                unk10 &= ~1;
            }
            unk68 = size;
        }
        return true;
    }
};

// The particles whose colours the effect object is told of, each kind with them in its own place. The names of the
// records and of their colours are ours.
struct Unk00276444 : public Unk002779c4 {
    f32 unk50[2]; // probably how bright the colours are, for this step and the one before
};

struct Unk002968e0 : public Unk00276444 {
    // What it has for this step and the one before.
    struct State {
        f32 size;
        f32 angle;
        f32 level; // probably a level of 16, as it is held below that
        f32 frame;
    };

    char unk58[8];
    Unk001c8fb8 unk60; // its animation
    State unk70[2];
    MtColor colors[2][1];
    MtColor unk98;    // colour before fading
    u32 unk9C_0 : 16; // what its colour is read with
    u32 unk9C_16 : 16;
    f32 unkA0; // animation speed
    f32 unkA4; // how fast it turns
    f32 unkA8; // what the level goes up by
};

// The particles that are drawn as lines and have two colours.
struct Unk0028bbf0 : public Unk00276444 {
    char unk58[8];
    MtColor colors[2][2];
    MtColor unk70; // the two colours before fading
    MtColor unk74;
    u32 unk78_0 : 16; // what each of them is read with
    u32 unk78_16 : 16;
    u32 unk7C_0 : 8; // the kind of line it has
    u32 unk7C_8 : 16;
    u32 unk7C_24 : 4; // nonzero where the second colour is its own
    u32 unk7C_28 : 4;
    Unk001c8fb8 unk80; // its animation
    f32 unk90[2];      // the frame it is at
    f32 unk98;         // animation speed
};

// Those with a width at each end.
struct Unk002926a8 : public Unk0028bbf0 {
    u32 unk9C_0 : 8;
    u32 unk9C_8 : 4; // nonzero where the second width is its own
    u32 unk9C_12 : 20;
    u32 unkA0_0 : 16; // nonzero where FUN_00297368 is to be run, which it is given
    u32 unkA0_16 : 16;
    f32 unkA4[2]; // the two widths, as they are drawn
    f32 unkAC[2];
    f32 unkB4; // the first width, and what it goes up by
    f32 unkB8;
    f32 unkBC; // the second one
    f32 unkC0;
};

struct Unk0028b7e8 : public Unk00276444 {
    char unk58[0x78];
    MtColor colors[2][1];
};

struct Unk00283180 : public Unk00276444 {
    char unk58[0x98];
    MtColor colors[2][1];
};

struct Unk00296bc8 : public Unk00276444 {
    char unk58[0xa8];
    MtColor colors[2][2];
};

struct Unk00664cc8 : public Unk00276444 {
    char unk58[0x20];
    MtColor colors[2][1];
};

struct Unk002b0868 : public Unk00276444 {
    char unk58[0x40];
    MtColor colors[2][1];
};

// The particles that face the way they go.
struct Unk002c5a44 : public Unk00276444 {
    char unk58[0x28];
    MtVector3 unk80[2]; // which way it faces, in this step and the one before
};

struct Unk0029c6e8 : public Unk002c5a44 {
    char unkA0[0x10];
    Unk001c8fb8 unkB0;
    f32 unkC0[2]; // the frame it is at, in this step and the one before
    MtColor colors[2][1];
    MtColor unkD0;    // the colour before it is faded
    u32 unkD4_0 : 16; // what its colour is read with
    u32 unkD4_16 : 16;
    f32 unkD8; // probably the speed of its animation
};

// A particle of the movement numbered 9. The name is ours.
struct Unk0024b0f4 : public Unk002779c4 {
    char unk50[0x58];
    MtColor unkA8;
    u32 unkAC_0 : 16; // what its colour is read with
    u32 unkAC_16 : 16;
};

// Moves the two ends of a particle of the movement numbered 9 and takes its alpha.
void FUN_0024b0f4(Unk0029262c* particle, const rEffectList::ParticleParam* param, f32 alpha);

// A particle of the movement numbered 23. The name is ours.
struct Unk00276304 : public Unk002779c4 {
    char unk50[0xb0];
    MtVector3 unk100;
    MtVector3 unk110;
    MtVector3 unk120;
};

// What a particle of the movement numbered 11 takes its size from: the generator's own, or the one in the resource.
// The names are ours.
struct Unk0027620c {
    u32 unk00;
    f32 unk04;
    MtRange unk08;
};

struct Unk00276240 {
    char unk00[0x40];
    MtRange unk40;
    f32 unk48;
};

// The keys of a value or of a colour that changes over a particle's life. The name is ours.
struct Unk0065197c {
    u32 unk00; // how many keys there are and how they are read
    f32 FUN_0065197c(u32 frame, f32 value) const;
    MtColor FUN_0065202c(u32 frame, u16 seed) const;
};

// What the generator keeps for one joint that it follows. The name is ours.
struct Unk00296888 {
    MtVector3 unk00;    // probably a point beside the joint
    MtVector3 unk10[2]; // the same turned by the joint, for this step and the one before
};

class cParticleGenerator : public cParticleManager {
    MT_CLASS(cParticleGenerator)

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

    bool FUN_00275bdc(Unk0029262c* particle, f32 arg); // starts a new particle; false if there is to be none
    void FUN_00276444();                               // steps the live particles
    Unk0029262c* FUN_002779c4(u32 value);              // takes a free particle
    void FUN_00277dac();
    void FUN_00277f88();
    bool FUN_002798bc(Unk0029262c* particle, Unk0028b260* record, Unk002798bc* info, u32 arg);
    void FUN_00286490(bool first);
    bool FUN_00297a40(); // whether a particle is to be started in this step
    void FUN_00297b40(Unk0029262c* particle, const rEffectList::Unk00297b40* line, u32 arg);
    void FUN_00297f28(Unk0029262c* particle);
    void FUN_0029815c(Unk0029262c* particle);
    void FUN_0029c018(Unk0029262c* particle, MtVector3* first, MtVector3* second, const MtRange* firstRange,
                      const MtRange* secondRange, u32 offset);
    void FUN_0029c298(Unk0028b260* record, u32 arg);
    void FUN_002a4340(Unk0029262c* particle); // steps one particle
    void FUN_002a44e0();
    void FUN_002a4dac();
    void FUN_002ab6b8(Unk0029262c* particle, const rEffectList::Unk00297b40* line, u32 arg);
    void FUN_002abaa0(Unk0029262c* particle, const rEffectList::Unk00297b40* line, u32 arg);
    void FUN_002c5a44();
    void FUN_002c9ff8(const rEffectList::Unk00297b40* line); // steps particles that have lines
    void FUN_002ca104();
    void FUN_002dbcb0();
    void FUN_002dbdbc();

    // Steps every live particle of one of the movements; false takes the particle out.
    bool FUN_002968e0(Unk0029262c* particle);
    bool FUN_002926a8(Unk0029262c* particle);
    bool FUN_0028b7e8(Unk0029262c* particle);
    bool FUN_0028bbf0(Unk0029262c* particle);
    bool FUN_00283180(Unk0029262c* particle);
    bool FUN_00296bc8(Unk0029262c* particle);
    bool FUN_00282c9c(Unk0029262c* particle);
    bool FUN_002aafbc(Unk0029262c* particle);
    bool FUN_002b0868(Unk0029262c* particle);
    bool FUN_0029c6e8(Unk0029262c* particle);
    void FUN_00292058();
    void FUN_002af1fc();
    void FUN_002b90f8();
    void FUN_002b93ec(); // one of the ways of stepping takes all of them at once
    void FUN_002a3744();
    // Starts or goes on with what the generator does at its parent; the argument is true while it is held back.
    void FUN_00277f08(bool held);
    void FUN_002b44e8(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    // Keeps a record from moving while it grows or waits; true once its particle is done for.
    bool FUN_002ab388(Unk0028b260* record, MtVector3* start, MtVector3* move, MtVector3* position, MtVector3* unk);
    bool FUN_002bfeb8(Unk0028b260* record, MtVector3* start, MtVector3* move, MtVector3* position, MtVector3* unk);
    // Gives a particle its size for this step; false once it has none left.
    bool FUN_0028353c(Unk0029262c* particle, f32 limit);
    // Goes a step on in the animation of a particle; false once the particle has to go.
    bool FUN_0027d09c(Unk0029262c* particle, Unk001c8fb8* animation, f32 speed);
    void FUN_0027a5e8(Unk0029262c* particle, f32 arg1, u32 arg2);
    bool FUN_0028ab90(Unk0029262c* particle, const rEffectList::Unk00297b40* line); // goes on with its line
    void FUN_00297368(Unk0029262c* particle, const Unk0065197c* keys, u16 arg);

    // The starts of a particle, one for each way of starting.
    void FUN_002891d4(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    void FUN_002899b0(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    void FUN_0029183c(Unk0029262c* particle, Unk0028b260* record, Unk002798bc* info, u32 arg);
    void FUN_002a3060(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    void FUN_002a3360(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    void FUN_002a980c(Unk0029262c* particle, Unk0028b260* record, Unk002798bc* info, u32 arg);
    void FUN_002aa04c(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    void FUN_002adacc(Unk0029262c* particle, Unk0028b260* record, Unk002798bc* info, u32 arg);
    void FUN_002ae278(Unk0029262c* particle, Unk0028b260* record, Unk002798bc* info, u32 arg);
    void FUN_002b4518(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    void FUN_002bf0ec(Unk0029262c* particle, Unk0028b260* record, Unk002798bc* info, u32 arg);
    void FUN_0029c510(Unk0029262c* particle, Unk0028b260* record, Unk002798bc* info, u32 arg);

    // The starts of a particle's movement, one for each way of moving.
    void FUN_0027c8a0(Unk0029262c* particle, Unk002798bc* info);
    void FUN_002822c4(Unk0029262c* particle, Unk002798bc* info);
    void FUN_00282748(Unk0029262c* particle, Unk002798bc* info);
    void FUN_00285edc(Unk0029262c* particle, Unk002798bc* info);
    void FUN_0028a16c(Unk0029262c* particle, Unk002798bc* info);
    void FUN_0028a6bc(Unk0029262c* particle, Unk002798bc* info);
    void FUN_00291990(Unk0029262c* particle, Unk002798bc* info);
    void FUN_0029487c(Unk0029262c* particle, Unk002798bc* info);
    void FUN_00295588(Unk0029262c* particle, Unk002798bc* info);
    void FUN_00295a00(Unk0029262c* particle, Unk002798bc* info);
    void FUN_0029b9d0(Unk0029262c* particle, Unk002798bc* info);
    void FUN_002aa07c(Unk0029262c* particle, Unk002798bc* info);
    void FUN_002aec10(Unk0029262c* particle, Unk002798bc* info);

    // The steps of a particle, one for each way of stepping.
    bool FUN_002922f0(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    bool FUN_002aa984(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    bool FUN_002afca8(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    bool FUN_002b0294(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    bool FUN_002bf858(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    bool FUN_0029cb04(Unk0029262c* particle, Unk0028b260* record, u32 arg);
    bool FUN_0028ace4(Unk0029262c* particle, Unk0028b260* record);
    bool FUN_002a4000(Unk0029262c* particle, const Unk0028b260* record);

    // The record that moves a particle, in the memory at unk20. The name is ours.
    Unk0028b260* moveRecord(const Unk0029262c* particle) const {
        return reinterpret_cast<Unk0028b260*>(unk20 + (unkC0 + unkD0_16 * particle->unk08_0));
    }

    // Where the animation of a particle has got to, in the same memory. The name is ours.
    Unk0025d224* animState(const Unk0029262c* particle) const {
        return reinterpret_cast<Unk0025d224*>(unk20 + (unkBC + unkD0_0 * particle->unk08_0));
    }

    // A particle's life, out of the number and the range above it. The name is ours.
    u32 randomLife() {
        if (unkE4_24) {
            const u32 value = DAT_008b6588[++unk48 & 0xfff];
            return unkE4_16 + value % unkE4_24;
        }
        return unkE4_16;
    }

    // Takes the particle out of the live ones, puts it with the free ones and hands back the one after it.
    Unk0029262c* FUN_00277d18(Unk0029262c* particle);

    // Squares the alpha of a particle. The name is ours.
    void squareAlpha(const Unk0029262c* particle) {
        Unk0025d224* state = animState(particle);
        state->unk00 *= state->unk00;
    }

    // The colour that the keys give a particle in this frame. The name is ours.
    MtColor keyColor(Unk0029262c* particle, const Unk0065197c* keys, u16 seed) {
        return keys->FUN_0065202c(mpEffect->FUN_0071ac28(keys, this, particle), seed);
    }

    // Writes the colour of a particle for this step, faded with the particle where it fades. The name is ours.
    template <class T> void fadeColor(T* particle, u32 flags, const MtColor& base) {
        if (flags & 0x40) {
            const MtColor color = FUN_00277c64(base, animState(particle)->unk00);
            particle->colors[particle->unk0C_24][0] = color;
        } else {
            particle->colors[particle->unk0C_24][0] = base;
        }
    }

    // The same for the two colours of a line. The name is ours.
    void fadeColors(Unk0028bbf0* particle, u32 flags) {
        if (flags & 0x40) {
            const f32 alpha = animState(particle)->unk00;
            const MtColor color = FUN_00277c64(particle->unk70, alpha);
            particle->colors[particle->unk0C_24][0] = color;
            if (particle->unk7C_24) {
                const MtColor second = FUN_00277c64(particle->unk74, alpha);
                particle->colors[particle->unk0C_24][1] = second;
            } else {
                particle->colors[particle->unk0C_24][1] = particle->colors[particle->unk0C_24][0];
            }
        } else {
            particle->colors[particle->unk0C_24][0] = particle->unk70;
            particle->colors[particle->unk0C_24][1] = particle->unk74;
        }
    }

    // Takes a width from the keys or lets it go up, and gives it back; false once the particle has none left. The name
    // is ours.
    bool stepWidth(Unk0029262c* particle, f32& kept, f32 speed, const Unk0065197c* keys, u32 byKeys, u32 bySpeed,
                   f32& width) {
        width = kept;
        if (particle->unk10 & byKeys) {
            width = keys->FUN_0065197c(mpEffect->FUN_0071ac28(keys, this, particle), speed);
            if (width < 0.0f) {
                width = 0.0f;
            }
            kept = width;
        } else if (particle->unk10 & bySpeed) {
            width += speed;
            if (width <= 0.0f) {
                return false;
            }
            kept = width;
        }
        return true;
    }

    // The colours of a particle for this step. The name is ours.
    template <class T> static MtColor* stepColors(T* particle) {
        return particle->colors[particle->unk0C_24];
    }

    // Tells the effect object of the colours that each live particle has for this step. The name is ours.
    template <class T> void tellColors() {
        if (unk3C_24) {
            for (T* particle = static_cast<T*>(unkA8); particle; particle = static_cast<T*>(particle->unk04)) {
                mpEffect->vfB0(this, stepColors(particle), sizeof(particle->colors[0]) / sizeof(MtColor),
                               &particle->unk50[particle->unk0C_24]);
            }
        }
    }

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
    bool FUN_002aaf44(Unk0029262c* particle, const Unk0028b260* source);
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
    u32 unkD8_0 : 16;
    u32 unkD8_16 : 16; // the steps still to wait
    char unkDC[4];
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
    u32 unkE4_16 : 8;   // a particle's life
    u32 unkE4_24 : 8;   // and the range above it
    u8* unkE8;          // memory of its own
    Unk00296888* unkEC; // probably parts of it, as is unkF0
    u8* unkF0;
    u32 unkF4;
    u32 unkF8;
    u32 unkFC;
    const Unk0027620c* unk100;
    u32 unk104;
    f32 unk108[20];
    MtVector3 unk158;
    MtVector3 unk168; // the effects' force
    MtVector3 unk178;
    char unk188[0x20];
};

#endif
