#ifndef ENGINE_C_PARTICLE_MANAGER_H
#define ENGINE_C_PARTICLE_MANAGER_H

#include "engine/MtObject.h"
#include "engine/MtVector.h"
#include "engine/rEffectList.h"
#include "engine/uEffect.h"

class cDraw;
class cPrim;

// The start of what is kept of a particle or of a trail, in the memory at unk20. The name is ours.
struct Unk0029262c {
    Unk0029262c* unk00; // the one before it in its list
    Unk0029262c* unk04; // the next
    u32 unk08_0 : 16;   // its number
    u32 unk08_16 : 16;
    u32 unk0C_0 : 16; // flags
    u32 unk0C_16 : 8;
    u32 unk0C_24 : 1; // which of the two positions is written
    u32 unk0C_25 : 1;
    u32 unk0C_26 : 1;
    u32 unk0C_27 : 1;
    u32 unk0C_28 : 4;
    u32 unk10;
    u32 unk14; // the steps it has taken
    char unk18[8];
    MtVector3 unk20[2];

    // Turns to the other of the two positions, which starts where the last one is, and counts the step. The name is
    // ours.
    void beginStep(u32 flags) {
        unk0C_24 ^= 1;
        unk0C_25 ^= 1;
        unk20[unk0C_24] = unk20[unk0C_25];
        unk0C_0 = flags;
        ++unk14;
    }
};

// A rate in 256ths as a float. The name is ours.
inline f32 rateOf256ths(s32 value) {
    return value * (1.0f / 256.0f);
}

// What a generator's particles are set up from. Which kind it is depends on how they move. The name is ours.
struct Unk00278244 {};

// The base of what runs the particles or the trail of one generator of an effect; an effect keeps them in a chain.
// The names of the members are ours, and the virtual functions that nothing names are named after their slots.
class cParticleManager : public MtObject {
    MT_CLASS(cParticleManager)

    // Where the animation of a particle has got to. The name is ours.
    struct Unk0025d224 {
        f32 unk00; // probably its alpha
        char unk04[0xc];
    };

    // The record at unk2C as the particles have it. The name is ours.
    struct Unk0025d194 : public rEffectList::Unk00 {
        char unk14[0x2c];
        MtRange unk40;
        char unk48[0x18];
        struct Unk60 {
            u32 unk00;
        } unk60; // what FUN_00278ed8 spreads the starts by
        char unk64[0x18];
        u32 unk7C_0 : 8; // probably the shape that particles start in
        // How points are taken: 1 in order, 2 from the last one back, 4 without turning the particle to the way the
        // shape faces, 0x10 at the middle of each triangle, 0x20 from any part and not the one below, 0x40 on the
        // parent's model where it has one.
        u32 unk7C_8 : 8;
        u32 unk7C_16 : 16; // which part
        MtRange unk80;     // probably what the speed of a particle that keeps its start is multiplied by
        char unk88[0x24];
        u32 unkAC; // the frames a trail waits before it starts again, and the range above them
    };

    cParticleManager();
    virtual ~cParticleManager();
    virtual bool vf18(uEffect* effect, u32 no, u32 joint); // probably sets it up
    virtual bool vf1C(u8* buffer);                         // takes the memory for the particles
    virtual void vf20();                                   // probably starts it
    virtual void vf24();
    virtual void vf28(); // probably clears it
    virtual void vf2C(u32 value);
    virtual void vf30(); // copies what the effect has worked out for the frame
    // The original has zero in the slots of vf34 and vf38: nothing is known of their bodies.
    virtual void vf34();
    virtual void vf38();
    virtual bool vf3C();
    virtual void vf40() = 0; // arguments not known
    virtual void vf44() = 0; // arguments not known
    virtual bool vf48() = 0; // arguments not known
    virtual void vf4C() = 0; // arguments not known
    virtual void vf50() = 0;
    virtual void vf54(cDraw* context, s32 alpha, void* buffer) = 0; // draws

    void FUN_0025d100();
    // An empty function: it is called where a wait for a particle ends and where a manager is done, and only the nops
    // of the calls are left of it. The name is ours.
    void emptyHook();
    static void FUN_0069743c(Unk0029262c* particle); // probably lets go of what the particle holds
    void setJointNo(u32 no) {                        // the name is ours
        unk18_0 = no;
    }
    void setJoint(uEffect::Unk1F4* joint) { // the name is ours
        unk14 = joint;
    }
    u32 FUN_0025d744();                                 // probably what becomes of it when its effect ends
    s32 FUN_0025ce5c(cDraw* context, cPrim* primitive); // probably the sort key it is drawn with
    u32 FUN_006c9750() const;                           // probably the bytes of an animation's state
    bool FUN_006c9868(cDraw* context) const;            // probably whether it is left out of a drawing

    // These start the animation of a particle, and the ones after them step it; a pair for each way of animating.
    void FUN_0025d224(Unk0029262c* particle, Unk0025d224* state);
    void FUN_0025d874(Unk0029262c* particle, Unk0025d224* state);
    void FUN_0025da84(Unk0029262c* particle, Unk0025d224* state);
    bool FUN_0025d53c(Unk0029262c* particle, Unk0025d224* state);
    bool FUN_0025d964(Unk0029262c* particle, Unk0025d224* state);
    bool FUN_0025dd84(Unk0029262c* particle, Unk0025d224* state);

    // The next of the numbers from 0 to 1. The name is ours.
    f32 randomRate() {
        return DAT_008ba588[++unk44 & 0xfff];
    }

    // The same from a second count, which other parts of a particle's start are drawn with. The name is ours.
    f32 otherRandomRate() {
        return DAT_008ba588[++unk48 & 0xfff];
    }

    // The next of the whole numbers. The name is ours.
    u32 randomNumber() {
        return DAT_008b6588[++unk44 & 0xfff];
    }

    // One of the whole numbers from 0 below the count. The name is ours.
    u32 randomBelow(u32 count) {
        return randomNumber() % count;
    }

    // The same from the second count. The name is ours.
    u32 otherRandomNumber() {
        return DAT_008b6588[++unk48 & 0xfff];
    }

    // A number out of the range in two halves: the low one, and up to the high one above it. The name is ours.
    static u32 inRange(const u32& range, u32 value) {
        return range >> 16 ? (range & 0xffff) + value % ((range >> 16) + 1) : range & 0xffff;
    }

    u32 randomIn(const u32& range) { // the name is ours
        return inRange(range, randomNumber());
    }

    u32 otherRandomIn(const u32& range) { // the name is ours
        return inRange(range, otherRandomNumber());
    }

    // Whether it is in one of the states in which its particles run. The name is ours.
    bool isRunning() const {
        return unk40_24 == 3 || unk40_24 == 5;
    }

    uEffect* mpEffect;
    cParticleManager* mpNext;
    u32 unk0C;              // flags
    u32 unk10_0 : 16;       // the number of the joint it is at
    u32 unk10_16 : 16;      // the number of its record in the effect list
    uEffect::Unk1F4* unk14; // probably that joint
    u32 unk18_0 : 16;       // probably where its joint is in the effect's joints
    u32 unk18_16 : 16;      // probably the number of its joint in the effect list
    u32 unk1C;              // probably the bytes of buffer it starts with
    u8* unk20;              // the memory for the particles
    const rEffectList::Unk6C* unk24;
    u32 unk28;
    const rEffectList::Unk00* unk2C;
    const rEffectList::ParticleParam* unk30;
    const rEffectList::Unk08* unk34;
    const Unk00278244* unk38; // its values
    u32 unk3C_0 : 8;          // how its particles move
    u32 unk3C_8 : 4;
    u32 unk3C_12 : 4; // probably how it is tied to its parent
    u32 unk3C_16 : 4;
    u32 unk3C_20 : 4;
    u32 unk3C_24 : 4;
    u32 unk3C_28 : 1;
    u32 unk3C_29 : 1;
    u32 unk3C_30 : 1; // whether the alpha is squared
    u32 unk3C_31 : 1;
    u32 unk40_0 : 8;  // probably the views it is drawn in
    u32 unk40_8 : 8;  // probably how it is blended
    u32 unk40_16 : 8; // which function draws it
    u32 unk40_24 : 8;
    u32 unk44;
    u32 unk48;
    u32 unk4C_0 : 16;
    u32 unk4C_16 : 8;
    u32 unk4C_24 : 4;
    u32 unk4C_28 : 4;
    u32 unk50;
    u32 unk54;
    MtAABB unk58; // probably what the particles take up
    f32 unk78;
    f32 unk7C;
    u32 unk80;
    u32 unk84; // flags
    u32 unk88;
    u32 unk8C; // probably the bytes of buffer it needs
    f32 unk90; // the effect's mTimeInterpolationRate
    u32 unk94; // how far the frame is from the step before to the one after, of 256
    u32 unk98;
    s32 unk9C;
    u16 unkA0;
    u16 unkA2;
    u32 unkA4;
};

#endif
