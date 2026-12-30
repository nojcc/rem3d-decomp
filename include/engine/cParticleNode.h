#ifndef ENGINE_C_PARTICLE_NODE_H
#define ENGINE_C_PARTICLE_NODE_H

#include "engine/MtMatrix.h"
#include "engine/MtRect.h"
#include "engine/cParticleManager.h"

class cPrim;

// The trail of a node, probably. The names of the members are ours.
class cParticleNode : public cParticleManager {
    MT_CLASS(cParticleNode)

    // What is kept of a trail, at unk20. The name is ours.
    struct Unk00208c44 : public Unk0029262c {
        char unk40[0xc];
        u32 unk4C;
        char unk50[0x10];
        Unk0025d224 unk60;
    };

    cParticleNode(u32 type);
    virtual ~cParticleNode();
    virtual bool vf18(uEffect* effect, u32 no, u32 joint);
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

    Unk00208c44* getTrail() { // the name is ours
        return reinterpret_cast<Unk00208c44*>(unk20);
    }
    void FUN_002057cc(cDraw* context, f32 alpha); // draws the trail
    // The ways of drawing it that FUN_002057cc picks from.
    void FUN_00205d54(cPrim* primitive, s32 key, f32 alpha);
    void FUN_00206284(cPrim* primitive, s32 key, f32 alpha);
    void FUN_002067b4(cPrim* primitive, s32 key, f32 alpha);
    void FUN_002076e8(cPrim* primitive, s32 key, f32 alpha);
    void FUN_00206d00(cPrim* primitive, s32 key, f32 alpha);
    void FUN_002071f4(cPrim* primitive, s32 key, f32 alpha);
    void FUN_00207c34(cPrim* primitive, s32 key, f32 alpha);
    void FUN_00208144(cPrim* primitive, s32 key, f32 alpha);

    // Counts down the steps that are left, and puts the place along the trail back. The name is ours.
    void countDown() {
        if (unk21C_0) {
            unk21C_16 = unk21C_0 - 1;
            unk230_20 = 0;
        } else {
            unk21C_16 = 0;
            unk230_20 = 1;
        }
        unk218 = unk230_21 ? 0.0f : -1.0f;
    }

    MtMatrix unkA8[4];
    MtMatrix unk1A8;                // probably its joint's matrix, scaled
    cPrimTagList::Tag::Head unk1E8; // the first words of its primitive
    u32 unk1F0_0 : 16;              // probably how many points the trail has
    u32 unk1F0_16 : 16;
    f32 unk1F4;
    f32 unk1F8;
    f32 unk1FC;
    f32 unk200;
    u32 unk204_0 : 16; // the frames it still waits
    u32 unk204_16 : 16;
    u32 unk208[4];
    f32 unk218; // where along a step the trail is
    u32 unk21C_0 : 16;
    u32 unk21C_16 : 16; // the steps that are left
    MtPoint unk220;
    u32 unk228_0 : 16;
    u32 unk228_16 : 16;
    u32 unk22C_0 : 16;
    u32 unk22C_16 : 16;
    u32 unk230_0 : 8;
    u32 unk230_8 : 8;
    u32 unk230_16 : 4; // the kind of the trail
    u32 unk230_20 : 1; // whether the place along a step wraps round
    u32 unk230_21 : 1;
    u32 unk230_22 : 1;
    u32 unk230_23 : 9;
};

extern const MtMatrix DAT_008edb40; // what the matrices of a trail start as

#endif
