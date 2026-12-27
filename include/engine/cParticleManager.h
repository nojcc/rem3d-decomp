#ifndef ENGINE_C_PARTICLE_MANAGER_H
#define ENGINE_C_PARTICLE_MANAGER_H

#include "engine/MtObject.h"

class cParticleManager : public MtObject {
    MT_CLASS(cParticleManager)

    char unk04[0xa4];
};

class cParticleNode : public cParticleManager {
    MT_CLASS(cParticleNode)

    cParticleNode(u32 unk);

    char unkA8[0x190];
};

#endif
