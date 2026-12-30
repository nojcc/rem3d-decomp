#include "engine/cParticleGenerator.h"
#include "engine/cDraw.h"
#include "engine/sEffect.h"

MT_NEW_INSTANCE(cParticleGenerator)

cParticleGenerator::cParticleGenerator() {
    unkA8 = unkAC = unkB0 = unkB4 = 0;
    unkB8 = 0;
    unkBC = unkC0 = unkC4 = 0;
    unkC8_0 = unkC8_16 = 0;
    unkCC_0 = unkD0_0 = unkD0_16 = unkCC_16 = unkD4_0 = 0;
    unkD4_16 = 0;
    unkE0_28 = 2;
    unkE4_8 = 0;
    unkE4_9 = 1;
    unkE8 = 0;
    unkEC = 0;
    unkF0 = 0;
    unkFC = 0;
    unk100 = 0;
    unk104 = 0;
    unk80 = 0;
    unk168 = DAT_008edab0;
    unk178 = DAT_008edac0;
}

#ifdef NON_MATCHING
// The original calls FUN_00277d18 here; the compiler puts its body in while the file has so few calls to it.
cParticleGenerator::~cParticleGenerator() {
    if (unkA8 && unkE4_10) {
        freeParticles();
    }
    if (unkE8) {
        DTI.FUN_008048e0()->memFree(unkE8);
        unkE8 = 0;
        unkEC = 0;
        unkF0 = 0;
    }
}
#endif

void cParticleGenerator::vf24() {
    cParticleManager::vf24();
    updateUnk3C_28();
    unkE4_14 = 0;
}

#ifdef NON_MATCHING
// As in the destructor, the original calls FUN_00277d18.
void cParticleGenerator::vf28() {
    cParticleManager::vf28();
    updateUnk3C_28();
    unkE4_14 = 0;
    freeParticles();
}
#endif

void cParticleGenerator::vf2C(u32 value) {
    cParticleManager::vf2C(value);
    if (unk84 & 1) {
        unk0C |= 0x20000000;
    }
    if ((unk84 & 2) && value == 0) {
        unk40_24 = 6;
    } else {
        unk0C |= 0x80000004;
        unk40_24 = 5;
    }
}

#ifdef NON_MATCHING
// The original loads the three parts of the force straight from the system before it stores them.
void cParticleGenerator::vf30() {
    cParticleManager::vf30();
    unk168 = sEffect::mpInstance->mForceVec;
    if (unk40_16 < 49 && unk30 && !(mpEffect->mFlag & 0x100)) {
        unkE4_16 = unk30->unk14_16;
        unkE4_24 = unk30->unk14_24;
    } else {
        unkE4_16 = 0;
        unkE4_24 = 0;
    }
}
#endif

#ifdef NON_MATCHING
// The original has the same steps with the values in other registers and the level of detail number read earlier.
u32 cParticleGenerator::FUN_00278d0c(cDraw* context) {
    if (unkE0_8 != 6) {
        MtVector3 eye(context->FUN_00489930()->v[3]);
        return sEffect::mpInstance->FUN_0071a9e4(unkE0_8, (eye - MtVector3(unk14->unk00.v[3])).length());
    }
    return 0;
}
#endif

cParticleGenerator::Unk0029262c* cParticleGenerator::FUN_00277d18(Unk0029262c* particle) {
    particle->FUN_0069743c();
    if (!particle->unk00) {
        Unk0029262c* first = particle->unk04;
        unkA8 = first;
        if (!first) {
            unkAC = 0;
        } else {
            first->unk00 = 0;
        }
    } else {
        particle->unk00->unk04 = particle->unk04;
        if (!particle->unk04) {
            unkAC = particle->unk00;
        } else {
            particle->unk04->unk00 = particle->unk00;
        }
    }
    if (!unkB0) {
        particle->unk00 = 0;
        unkB0 = unkB4 = particle;
    } else {
        particle->unk00 = unkB4;
        unkB4->unk04 = particle;
        unkB4 = particle;
    }
    Unk0029262c* next = particle->unk04;
    particle->unk04 = 0;
    return next;
}

void cParticleGenerator::FUN_00298474(Unk0029262c* particle, Unk0028b260* record) {
    turnAndCarry(particle, record);
}

void cParticleGenerator::FUN_0029855c(Unk0029262c* particle, Unk0028b260* record) {
    turnAndCarry(particle, record);
}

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

MtColor cParticleGenerator::FUN_00277c64(MtColor color, f32 rate) {
    if (unk3C_12) {
        const s32 fade = static_cast<s32>(rate * 256.0f);
        switch (unk3C_12) {
            case 1:
            case 3:
            case 5:
                color.c.a = (static_cast<u8>(color.rgba >> 24) * fade) >> 8;
                break;
            case 2:
            case 4:
            case 6:
                color.c.r = (static_cast<u8>(color.rgba) * fade) >> 8;
                color.c.g = (static_cast<u8>(color.rgba >> 8) * fade) >> 8;
                color.c.b = (static_cast<u8>(color.rgba >> 16) * fade) >> 8;
                break;
        }
    }
    return color;
}
