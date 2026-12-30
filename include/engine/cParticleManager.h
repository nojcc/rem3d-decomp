#ifndef ENGINE_C_PARTICLE_MANAGER_H
#define ENGINE_C_PARTICLE_MANAGER_H

#include "engine/MtObject.h"
#include "engine/MtVector.h"
#include "engine/rEffectList.h"
#include "engine/uEffect.h"

class cDraw;

// A rate in 256ths as a float. The name is ours.
inline f32 rateOf256ths(s32 value) {
    return value * (1.0f / 256.0f);
}

// The base of what runs the particles or the trail of one generator of an effect; an effect keeps them in a chain.
// The names of the members are ours, and the virtual functions that nothing names are named after their slots.
class cParticleManager : public MtObject {
    MT_CLASS(cParticleManager)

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
    void setJointNo(u32 no) { // the name is ours
        unk18_0 = no;
    }
    void setJoint(uEffect::Unk1F4* joint) { // the name is ours
        unk14 = joint;
    }
    u32 FUN_0025d744();                      // probably what becomes of it when its effect ends
    u32 FUN_006c9750() const;                // probably the bytes of an animation's state
    bool FUN_006c9868(cDraw* context) const; // probably whether it is left out of a drawing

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
    u32 unk38;
    u32 unk3C_0 : 8; // how its particles move
    u32 unk3C_8 : 4;
    u32 unk3C_12 : 4; // probably how it is tied to its parent
    u32 unk3C_16 : 4;
    u32 unk3C_20 : 4;
    u32 unk3C_24 : 4;
    u32 unk3C_28 : 1;
    u32 unk3C_29 : 3;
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
