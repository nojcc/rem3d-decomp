#ifndef ENGINE_C_PARTICLE_NODE_H
#define ENGINE_C_PARTICLE_NODE_H

#include "engine/cParticleManager.h"

class cParticleNode : public cParticleManager {
    MT_CLASS(cParticleNode)

    cParticleNode(u32 unk);
    virtual void vf40();
    // The original has zero in the slot of vf44: nothing is known of its body.
    virtual void vf44();
    virtual bool vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(cDraw* context, u32 a, u32 b);

    char unkA8[0x190];
};

#endif
