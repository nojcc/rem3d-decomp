#ifndef ENGINE_S_LT_GPU_PARTICLE_H
#define ENGINE_S_LT_GPU_PARTICLE_H

#include "engine/MtSingleton.h"
#include "engine/cSystem.h"

class Unk0023505c;

class sLtGpuParticle : public cSystem {
    MT_CLASS(sLtGpuParticle)
  public:
    // Unlike the other singletons, the pointer is not volatile.
    static sLtGpuParticle* mpInstance;
    static sLtGpuParticle* getInstance() {
        return mpInstance;
    }

    Unk0023505c* FUN_002352b4(u32 type);      // makes a particle system and adds it
    void FUN_00233620(Unk0023505c* particle); // removes and deletes one

    char unk14[0x9c];
};

#endif
