#include "engine/cParticleGenerator.h"

bool cParticleGenerator::FUN_0029262c(Unk0029262c* particle, const Unk0028b260* source) {
    MtVector4& pos = particle->unk20[particle->unk0C_24];
    pos.x = source->unk60.x;
    pos.y = source->unk60.y;
    pos.z = source->unk60.z;
    pos.w = 0.0f;
    if (!FUN_0028b260(particle, source, 0)) {
        return false;
    }
    return FUN_002b4990(particle, source, 1);
}
