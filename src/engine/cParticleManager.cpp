#include "engine/cParticleManager.h"

MT_NEW_INSTANCE_ARGS(cParticleNode, (2))

cParticleManager::MyDTI cParticleManager::DTI("cParticleManager", dtiOf<MtObject>(), sizeof(cParticleManager), 0, 1, 0,
                                              0);
