#include "engine/cParticleGenerator.h"
#include "engine/cDraw.h"
#include "engine/cPrim.h"
#include "engine/sCamera.h"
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

void cParticleGenerator::vf24() {
    cParticleManager::vf24();
    updateUnk3C_28();
    unkE4_14 = 0;
}

void cParticleGenerator::vf28() {
    cParticleManager::vf28();
    updateUnk3C_28();
    unkE4_14 = 0;
    freeParticles();
}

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
        eye -= MtVector3(unk14->unk00.v[3]);
        return sEffect::mpInstance->FUN_0071a9e4(unkE0_8, eye.length());
    }
    return 0;
}
#endif

Unk0029262c* cParticleGenerator::FUN_00277d18(Unk0029262c* particle) {
    FUN_0069743c(particle);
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
    particle->unk20[particle->unk0C_24] = source->unk60;
    if (!FUN_0028b260(particle, source, 0)) {
        return false;
    }
    return FUN_002b4990(particle, source, 1);
}

bool cParticleGenerator::FUN_002aaf44(Unk0029262c* particle, const Unk0028b260* source) {
    particle->unk20[particle->unk0C_24] = source->unk60;
    if (!FUN_002a4000(particle, source)) {
        return false;
    }
    return FUN_002b4990(particle, source, 0);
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

u32 cParticleGenerator::FUN_00288fb8(u32 type) {
    switch (type) {
        case 0:
            return 0x40;
        case 1:
            return 0x70;
        case 2:
            return 0x60;
        case 3:
            return 0x90;
        case 4:
            return 0x70;
        case 5:
            return 0x90;
        case 6:
            return 0x80;
        case 7:
            return 0x40;
        case 8:
            return 0xa0;
        default:
            return 0;
    }
}

void cParticleGenerator::vf4C() {
    vf40();
    if (unkF0) {
        if (!unkE4_14) {
            switch (unk3C_16) {
                case 3:
                    FUN_00286490(true);
                    break;
                case 4:
                    FUN_00277dac();
                    break;
            }
            unkE4_14 = 1;
        } else {
            switch (unk3C_16) {
                case 3:
                    FUN_00286490(false);
                    break;
            }
        }
    }
    Unk0029262c* particle = unkA8;
    if (particle && (unk0C & 4)) {
        switch (unk3C_0) {
            case 2:
            case 5:
            case 6:
            case 21:
            case 23:
                FUN_002c5a44();
                break;
            case 1:
                FUN_002c9ff8(&static_cast<const rEffectList::ParticleParam1*>(unk30)->unk1B0);
                break;
            case 3:
                FUN_002c9ff8(&static_cast<const rEffectList::ParticleParam3*>(unk30)->unk180);
                break;
            case 4:
                FUN_002c9ff8(&static_cast<const rEffectList::ParticleParam4*>(unk30)->unk60);
                break;
            case 10:
                FUN_002dbcb0();
                break;
            case 15:
                do {
                    if (!(particle->unk10 & 1)) {
                        FUN_002a4340(particle);
                        FUN_0029815c(particle);
                        FUN_00297f28(particle);
                    }
                    particle = particle->unk04;
                } while (particle);
                break;
            case 19:
                FUN_002c9ff8(&static_cast<const rEffectList::ParticleParam19*>(unk30)->unk1C0);
                break;
            default:
                do {
                    FUN_002a4340(particle);
                    particle = particle->unk04;
                } while (particle);
                break;
        }
    }
}

#ifdef NON_MATCHING
// The original calls FUN_002779c4; the compiler puts its body in, as the file has no other call to it.
bool cParticleGenerator::vf48() {
    unkE4_8 ^= 1;
    unkE4_9 ^= 1;
    vf40();
    const bool start = FUN_00297a40();
    if (unkF0) {
        if (!unkE4_14) {
            switch (unk3C_16) {
                case 3:
                    FUN_00286490(true);
                    break;
                case 4:
                    FUN_00277dac();
                    break;
            }
            unkE4_14 = 1;
        } else {
            switch (unk3C_16) {
                case 3:
                    FUN_00286490(false);
                    break;
                case 4:
                    FUN_00277f88();
                    break;
            }
        }
    }
    if (start) {
        Unk0029262c* particle = FUN_002779c4(0);
        if (particle && !FUN_00275bdc(particle, 0.0f)) {
            FUN_00277d18(particle);
        }
    }
    if (unkEC) {
        unkEC->unk10[unkE4_8] = rotate(unkEC->unk00, unk14->unk00);
    }
    FUN_00276444();
    unk0C &= ~0x60000000;
    if (unkC8_16 == 0 && (unk0C & 0x80000000) && (unk0C & 4)) {
        emptyHook();
        unk0C &= ~7;
        return false;
    }
    return true;
}
#endif

#ifdef NON_MATCHING
// The original has other registers in a few of the loops, finds where the brightness is before where the colours are
// for the kinds with two, reads the keys through the register that holds their offset, and limits the size without a
// branch.
void cParticleGenerator::FUN_00276444() {
    unkC8_16 = 0;
    if (!(unk0C & 4) || !unkA8) {
        return;
    }
    Unk0029262c* particle;
    switch (unk3C_20) {
        case 0:
            particle = unkA8;
            do {
                particle->beginStep(unkD4_16);
                if (FUN_002922f0(particle, moveRecord(particle), 0)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
            } while (particle);
            break;
        case 1:
            particle = unkA8;
            do {
                particle->beginStep(unkD4_16);
                if (FUN_0028ace4(particle, moveRecord(particle))) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
            } while (particle);
            break;
        case 2:
            particle = unkA8;
            do {
                particle->beginStep(unkD4_16);
                if (FUN_0028b260(particle, moveRecord(particle), 1)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
            } while (particle);
            break;
        case 3:
            particle = unkA8;
            do {
                particle->beginStep(unkD4_16);
                if (FUN_002b0294(particle, moveRecord(particle), 0)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
            } while (particle);
            break;
        case 4:
            particle = unkA8;
            do {
                particle->beginStep(unkD4_16);
                if (FUN_002afca8(particle, moveRecord(particle), 0)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
            } while (particle);
            break;
        case 5:
            particle = unkA8;
            do {
                particle->beginStep(unkD4_16);
                if (FUN_002bf858(particle, moveRecord(particle), 0)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
            } while (particle);
            break;
        case 6:
            particle = unkA8;
            do {
                particle->beginStep(unkD4_16);
                if (FUN_002aa984(particle, moveRecord(particle), 0)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
            } while (particle);
            break;
        case 9:
            FUN_002b93ec();
            break;
        case 10:
            particle = unkA8;
            do {
                particle->beginStep(unkD4_16);
                if (FUN_002a4000(particle, moveRecord(particle))) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
            } while (particle);
            break;
        case 7:
            particle = unkA8;
            do {
                particle->beginStep(unkD4_16);
                if (FUN_0029cb04(particle, moveRecord(particle), 0)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
            } while (particle);
            break;
        case 8:
            particle = unkA8;
            do {
                particle->beginStep(unkD4_16);
                if (FUN_0029262c(particle, moveRecord(particle))) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
            } while (particle);
            break;
        case 11:
            particle = unkA8;
            do {
                particle->beginStep(unkD4_16);
                if (FUN_002aaf44(particle, moveRecord(particle))) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
            } while (particle);
            break;
    }

    if (!unkA8) {
        return;
    }
    switch (unk3C_12) {
        case 1:
        case 2:
            if (unk3C_30) {
                particle = unkA8;
                do {
                    if (FUN_0025d53c(particle, animState(particle))) {
                        squareAlpha(particle);
                        particle = particle->unk04;
                    } else {
                        particle = FUN_00277d18(particle);
                    }
                } while (particle);
            } else {
                particle = unkA8;
                do {
                    if (FUN_0025d53c(particle, animState(particle))) {
                        particle = particle->unk04;
                    } else {
                        particle = FUN_00277d18(particle);
                    }
                } while (particle);
            }
            break;
        case 3:
        case 4:
            if (unk3C_30) {
                particle = unkA8;
                do {
                    if (FUN_0025d964(particle, animState(particle))) {
                        squareAlpha(particle);
                        particle = particle->unk04;
                    } else {
                        particle = FUN_00277d18(particle);
                    }
                } while (particle);
            } else {
                particle = unkA8;
                do {
                    if (FUN_0025d964(particle, animState(particle))) {
                        particle = particle->unk04;
                    } else {
                        particle = FUN_00277d18(particle);
                    }
                } while (particle);
            }
            break;
        case 5:
        case 6:
            if (unk3C_30) {
                particle = unkA8;
                do {
                    if (FUN_0025dd84(particle, animState(particle))) {
                        squareAlpha(particle);
                        particle = particle->unk04;
                    } else {
                        particle = FUN_00277d18(particle);
                    }
                } while (particle);
            } else {
                particle = unkA8;
                do {
                    if (FUN_0025dd84(particle, animState(particle))) {
                        particle = particle->unk04;
                    } else {
                        particle = FUN_00277d18(particle);
                    }
                } while (particle);
            }
            break;
    }

    if (!unkA8) {
        return;
    }
    switch (unk3C_0) {
        case 0:
            particle = unkA8;
            do {
                if (FUN_002968e0(particle)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
                ++unkC8_16;
            } while (particle);
            tellColors<Unk002968e0>();
            break;
        case 1:
            particle = unkA8;
            do {
                if (FUN_002926a8(particle)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
                ++unkC8_16;
            } while (particle);
            tellColors<Unk0028bbf0>();
            break;
        case 2:
            particle = unkA8;
            do {
                if (FUN_0028b7e8(particle)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
                ++unkC8_16;
            } while (particle);
            tellColors<Unk0028b7e8>();
            break;
        case 3:
            particle = unkA8;
            do {
                if (FUN_0028bbf0(particle)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
                ++unkC8_16;
            } while (particle);
            tellColors<Unk0028bbf0>();
            break;
        case 4:
            FUN_00292058();
            break;
        case 5:
            particle = unkA8;
            do {
                if (FUN_00283180(particle)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
                ++unkC8_16;
            } while (particle);
            if (unk3C_24) {
                for (particle = unkA8; particle; particle = particle->unk04) {
                    Unk00283180* drawn = static_cast<Unk00283180*>(particle);
                    mpEffect->vfB0(this, stepColors(drawn), 1, &drawn->unk50[drawn->unk0C_24]);
                    drawn->unk10 |= 2;
                }
            }
            break;
        case 6:
            particle = unkA8;
            do {
                if (FUN_00296bc8(particle)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
                ++unkC8_16;
            } while (particle);
            tellColors<Unk00296bc8>();
            break;
        case 7:
            FUN_002af1fc();
            break;
        case 9:
            particle = unkA8;
            do {
                if (particle->unk10 & 0x20000) {
                    Unk0024b0f4* sprite = static_cast<Unk0024b0f4*>(particle);
                    const Unk0065197c* keys = unk30->getKeys(unk30->unk48[0].rgba & 0xffff);
                    const u16 seed = sprite->unkAC_0;
                    const MtColor color = keys->FUN_0065202c(mpEffect->FUN_0071ac28(keys, this, particle), seed);
                    sprite->unkA8 = color;
                }
                if (particle->unk10 & 0x100100 && !FUN_0028353c(particle, 0.01f)) {
                    particle = FUN_00277d18(particle);
                } else {
                    if (!unk30->unk40_0) {
                        FUN_0024b0f4(particle, unk30, animState(particle)->unk00);
                    }
                    particle = particle->unk04;
                }
                ++unkC8_16;
            } while (particle);
            break;
        case 10:
            particle = unkA8;
            do {
                if (FUN_00282c9c(particle)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
                ++unkC8_16;
            } while (particle);
            break;
        case 11:
            particle = unkA8;
            do {
                Unk00276200* sized = static_cast<Unk00276200*>(particle);
                const f32 scale = unk108[2];
                f32 size;
                if (sized->grow(size)) {
                    sized->unk60[sized->unk0C_24] = size * scale;
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
                ++unkC8_16;
            } while (particle);
            break;
        case 15:
            particle = unkA8;
            do {
                if (FUN_002aafbc(particle)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
                ++unkC8_16;
            } while (particle);
            tellColors<Unk0028bbf0>();
            break;
        case 16:
            particle = unkA8;
            do {
                if (mpEffect->vfD8(this, particle)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
                ++unkC8_16;
            } while (particle);
            tellColors<Unk00664cc8>();
            break;
        case 20:
            particle = unkA8;
            do {
                if (FUN_002b0868(particle)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
                ++unkC8_16;
            } while (particle);
            tellColors<Unk002b0868>();
            break;
        case 21:
            particle = unkA8;
            do {
                if (FUN_0029c6e8(particle)) {
                    particle = particle->unk04;
                } else {
                    particle = FUN_00277d18(particle);
                }
                ++unkC8_16;
            } while (particle);
            tellColors<Unk0029c6e8>();
            break;
        case 23:
            FUN_002b90f8();
            break;
    }
    if (unkC4 && unkA8) {
        FUN_002a3744();
    }
}
#endif

#ifdef NON_MATCHING
// The original stores the size read from the keys where it is worked out; the compiler shares the other way's store.
bool cParticleGenerator::FUN_0028353c(Unk0029262c* particle, f32 limit) {
    Unk002779c4* sized = static_cast<Unk002779c4*>(particle);
    bool alive = true;
    if (particle->unk10 & 0x100000) {
        const Unk0065197c* keys = unk30->getKeys(unk30->unk38_16);
        const f32 value = sized->unk48;
        f32 size = keys->FUN_0065197c(mpEffect->FUN_0071ac28(keys, this, particle), value);
        if (size < limit) {
            size = limit;
        }
        sized->unk40[particle->unk0C_24] = size;
    } else if (particle->unk10 & 0x100) {
        f32 size = sized->unk40[particle->unk0C_25] + sized->unk48;
        if (size < limit) {
            size = limit;
            alive = false;
        }
        sized->unk48 = unk30->unk1C * sized->unk48;
        sized->unk40[particle->unk0C_24] = size;
    }
    return alive;
}
#endif

#ifdef NON_MATCHING
// The original calls FUN_001c8fb8 and returns after it where the compiler jumps to it, and compares the frame with
// the number of frames the other way round.
bool cParticleGenerator::FUN_0027d09c(Unk0029262c* particle, Unk001c8fb8* animation, f32 speed) {
    if (particle->unk0C_0 & 4) {
        particle->unk10 &= ~0x80000;
        animation->unk00_0 &= ~1;
    }
    if (particle->unk10 & 0x80000) {
        const rEffectList::ParticleParam* param = unk30;
        const Unk0065197c* keys = param->getKeys(param->unk44_0);
        if (param->unk40_8 & 1) {
            f32 step = keys->FUN_0065197c(mpEffect->FUN_0071ac28(keys, this, particle), speed);
            if (step < 0.0f) {
                step = 0.0f;
            }
            animation->unk0C = step;
            return animation->FUN_001c8fb8();
        }
        f32 frame = keys->FUN_0065197c(mpEffect->FUN_0071ac28(keys, this, particle), speed);
        if (frame < 0.0f) {
            frame = 0.0f;
        } else if (param->unk5C < frame) {
            frame = param->unk5C;
        }
        return animation->setFrame(frame);
    }
    return animation->FUN_001c8fb8();
}
#endif

#ifdef NON_MATCHING
// The original keeps the two colour temporaries the other way round on the stack and has other registers in a few
// places.
bool cParticleGenerator::FUN_002968e0(Unk0029262c* particle) {
    Unk002968e0* drawn = static_cast<Unk002968e0*>(particle);
    const u32 flags = particle->unk0C_0;
    if (!FUN_0027d09c(particle, &drawn->unk60, drawn->unkA0)) {
        return false;
    }
    drawn->unk70[particle->unk0C_24].frame = drawn->unk60.unk08;
    if (particle->unk10 & 0x20000) {
        const Unk0065197c* keys = unk30->getKeys(unk30->unk40_16);
        const MtColor color = keyColor(particle, keys, drawn->unk9C_0);
        drawn->unk98 = color;
    }
    fadeColor(drawn, flags, drawn->unk98);
    if (particle->unk10 & 0x100100 && !FUN_0028353c(particle, 0.0f)) {
        return false;
    }
    drawn->unk70[particle->unk0C_24].size = drawn->unk40[particle->unk0C_24] * unk108[2];
    if (flags & 8) {
        particle->unk10 &= ~0x01000001;
        drawn->unk70[particle->unk0C_24].angle = drawn->unk70[particle->unk0C_25].angle;
    }
    if (particle->unk10 & 0x1000000) {
        const rEffectList::ParticleParam0* param = static_cast<const rEffectList::ParticleParam0*>(unk30);
        const Unk0065197c* keys = param->getKeys(param->unk198);
        const f32 value = drawn->unkA4;
        f32 angle = keys->FUN_0065197c(mpEffect->FUN_0071ac28(keys, this, particle), value);
        if (unkB8 & 0x4000) {
            angle = -angle;
        }
        drawn->unk70[particle->unk0C_24].angle = angle;
    } else if (particle->unk10 & 1) {
        f32 speed = drawn->unkA4;
        drawn->unk70[particle->unk0C_24].angle = drawn->unk70[particle->unk0C_25].angle + speed;
        speed = static_cast<const rEffectList::ParticleParam0*>(unk30)->unk190 * speed;
        if (flags & 0x2000) {
            speed = moveRecord(particle)->unk1C * speed;
        }
        drawn->unkA4 = speed;
    }
    if (particle->unk10 & 8) {
        f32 level = drawn->unk70[particle->unk0C_25].level + drawn->unkA8;
        if (level < 0.0f) {
            return false;
        }
        if (level > 15.9375f) {
            level = 15.9375f;
        }
        drawn->unk70[particle->unk0C_24].level = level;
    }
    return true;
}
#endif

#ifdef NON_MATCHING
// The original keeps the rate in a saved register across the two calls that fade the colours and merges the stores
// of the second colour.
bool cParticleGenerator::FUN_0028bbf0(Unk0029262c* particle) {
    Unk0028bbf0* drawn = static_cast<Unk0028bbf0*>(particle);
    const u32 flags = particle->unk0C_0;
    if (particle->unk0C_27) {
        if (!FUN_0027d09c(particle, &drawn->unk80, drawn->unk98)) {
            return false;
        }
        drawn->unk90[particle->unk0C_24] = drawn->unk80.unk08;
    }
    if (particle->unk10 & 0x20000) {
        const Unk0065197c* keys = unk30->getKeys(unk30->unk40_16);
        const MtColor color = keyColor(particle, keys, drawn->unk78_0);
        drawn->unk70 = color;
    }
    if (particle->unk10 & 0x40000) {
        const rEffectList::ParticleParam3* param = static_cast<const rEffectList::ParticleParam3*>(unk30);
        const Unk0065197c* keys = param->getKeys(param->unk174_16);
        const MtColor color = keyColor(particle, keys, drawn->unk78_16);
        drawn->unk74 = color;
    }
    fadeColors(drawn, flags);
    if (particle->unk10 & 0x100100 && !FUN_0028353c(particle, 0.0f)) {
        return false;
    }
    return FUN_0028ab90(particle, &static_cast<const rEffectList::ParticleParam3*>(unk30)->unk180);
}
#endif

#ifdef NON_MATCHING
// As FUN_0028bbf0, and the original has other registers where it reads the keys.
bool cParticleGenerator::FUN_002926a8(Unk0029262c* particle) {
    Unk002926a8* drawn = static_cast<Unk002926a8*>(particle);
    const u32 flags = particle->unk0C_0;
    if (particle->unk0C_27) {
        if (!FUN_0027d09c(particle, &drawn->unk80, drawn->unk98)) {
            return false;
        }
        drawn->unk90[particle->unk0C_24] = drawn->unk80.unk08;
    } else if (drawn->unkA0_0) {
        const u16 arg = drawn->unkA0_0;
        const rEffectList::ParticleParam1* param = static_cast<const rEffectList::ParticleParam1*>(unk30);
        FUN_00297368(particle, param->getKeys(param->unk1AC_16), arg);
    }
    if (particle->unk10 & 0x20000) {
        const Unk0065197c* keys = unk30->getKeys(unk30->unk40_16);
        const MtColor color = keyColor(particle, keys, drawn->unk78_0);
        drawn->unk70 = color;
    }
    if (particle->unk10 & 0x40000) {
        const rEffectList::ParticleParam1* param = static_cast<const rEffectList::ParticleParam1*>(unk30);
        const Unk0065197c* keys = param->getKeys(param->unk1A8_0);
        const MtColor color = keyColor(particle, keys, drawn->unk78_16);
        drawn->unk74 = color;
    }
    fadeColors(drawn, flags);
    if (particle->unk10 & 0x100100 && !FUN_0028353c(particle, 0.0f)) {
        return false;
    }
    const f32 scale = drawn->unk40[particle->unk0C_24] * unk108[2];
    const rEffectList::ParticleParam1* param = static_cast<const rEffectList::ParticleParam1*>(unk30);
    f32 width;
    if (!stepWidth(particle, drawn->unkB4, drawn->unkB8, param->getKeys(param->unk1A8_16), 0x1000000, 1, width)) {
        return false;
    }
    width = width * scale;
    drawn->unkA4[particle->unk0C_24] = width;
    if (drawn->unk9C_8) {
        if (!stepWidth(particle, drawn->unkBC, drawn->unkC0, param->getKeys(param->unk1AC_0), 0x2000000, 2, width)) {
            return false;
        }
        width = width * scale;
    }
    drawn->unkAC[particle->unk0C_24] = width;
    return FUN_0028ab90(particle, &static_cast<const rEffectList::ParticleParam1*>(unk30)->unk1B0);
}
#endif

#ifdef NON_MATCHING
// The original has other registers.
bool cParticleGenerator::FUN_0029c6e8(Unk0029262c* particle) {
    Unk0029c6e8* drawn = static_cast<Unk0029c6e8*>(particle);
    const u32 flags = particle->unk0C_0;
    if (!FUN_0027d09c(particle, &drawn->unkB0, drawn->unkD8)) {
        return false;
    }
    drawn->unkC0[particle->unk0C_24] = drawn->unkB0.unk08;
    if (particle->unk10 & 0x20000) {
        const Unk0065197c* keys = unk30->getKeys(unk30->unk40_16);
        const MtColor color = keyColor(particle, keys, drawn->unkD4_0);
        drawn->unkD0 = color;
    }
    fadeColor(drawn, flags, drawn->unkD0);
    if (particle->unk10 & 0x100100 && !FUN_0028353c(particle, 0.0f)) {
        return false;
    }
    if (particle->unk10 & 0x200400) {
        const rEffectList::Unk0029c6e8* param = static_cast<const rEffectList::Unk0029c6e8*>(unk30);
        FUN_0027a5e8(particle, param->unk1A4, param->unk1A8);
    }
    drawn->unk80[particle->unk0C_24] = moveRecord(particle)->unk00.getNormalized();
    if (unk14->unk110_7 || unk3C_29) {
        drawn->unk80[particle->unk0C_25] = drawn->unk80[particle->unk0C_24];
        particle->unk0C_0 |= 0x1000;
    }
    return true;
}
#endif

bool cParticleGenerator::FUN_0027d638(const Unk0027d638* point, MtVector3* position, MtVector3* normal) {
    switch (static_cast<const Unk0025d194*>(unk2C)->unk7C_0) {
        case 0:
            return FUN_0029f9bc(point, position, normal);
        case 1:
            return FUN_002b4e8c(point, position, normal);
        case 2:
            return FUN_002bacd0(point, position, normal);
        case 3:
            return FUN_002b4f74(point, position, normal);
        case 4:
            return FUN_00298390(point, position, normal);
    }
    return false;
}

bool cParticleGenerator::FUN_0029f9bc(const Unk0027d638* point, MtVector3* position, MtVector3* normal) {
    Unk001f08b8* shape = unk24->unk1C;
    if (point->unk10_26 && mpEffect->mpParent) {
        return shape->FUN_001f08b8(point->unk10_0, point->unk14_0, position, normal, point, mpEffect->mpParent, unkD8_0,
                                   &unk178);
    }
    shape->FUN_001f442c(point->unk10_0, point->unk14_0, position, normal, &unk178);
    *position += point->unk00;
    return false;
}

#ifdef NON_MATCHING
// The original keeps the remainder in its register one instruction earlier, and reads the parent into another register.
bool cParticleGenerator::FUN_002b4e8c(const Unk0027d638* point, MtVector3* position, MtVector3* normal) {
    Unk001f08b8* shape = unk24->unk1C;
    const u32 next = (point->unk14_0 + 1) % point->unk14_16;
    const f32 weight = point->unk18;
    if (point->unk10_26 && mpEffect->mpParent) {
        return shape->FUN_001f2348(point->unk10_0, point->unk14_0, next, weight, position, normal, point,
                                   mpEffect->mpParent, unkD8_0, &unk178);
    }
    shape->FUN_001f1f8c(point->unk10_0, point->unk14_0, next, weight, position, normal, &unk178);
    *position += point->unk00;
    return false;
}
#endif

#ifdef NON_MATCHING
// The original gives the shape and the second point each other's register, and reads the parent into another register.
bool cParticleGenerator::FUN_002bacd0(const Unk0027d638* point, MtVector3* position, MtVector3* normal) {
    Unk001f08b8* shape = unk24->unk1C;
    const u32 next = (point->unk14_0 + 1) % point->unk14_16;
    const u32 last = (point->unk14_0 + 2) % point->unk14_16;
    const f32 weight = point->unk18;
    if (point->unk10_27 || next < last) {
        if (point->unk10_26 && mpEffect->mpParent) {
            return shape->FUN_001f2c80(point->unk10_0, point->unk14_0, next, last, weight, position, normal, point,
                                       mpEffect->mpParent, unkD8_0, &unk178);
        }
        shape->FUN_001f2750(point->unk10_0, point->unk14_0, next, last, weight, position, normal, &unk178);
        *position += point->unk00;
        return false;
    }
    if (point->unk10_26 && mpEffect->mpParent) {
        return shape->FUN_001f2348(point->unk10_0, point->unk14_0, next, weight, position, normal, point,
                                   mpEffect->mpParent, unkD8_0, &unk178);
    }
    shape->FUN_001f1f8c(point->unk10_0, point->unk14_0, next, weight, position, normal, &unk178);
    *position += point->unk00;
    return false;
}
#endif

#ifdef NON_MATCHING
// The original makes the first loads in another order.
bool cParticleGenerator::FUN_002b4f74(const Unk0027d638* point, MtVector3* position, MtVector3* normal) {
    const u32 end = point->unk14_16 - 1;
    Unk001f08b8* shape = unk24->unk1C;
    u32 p0, p1, p2, p3, segment;
    if (point->unk10_27) {
        if (point->unk14_0 == 0) {
            p0 = end;
            p1 = 0;
            p2 = 1;
            p3 = 2;
        } else if (point->unk14_0 == point->unk14_16 - 2) {
            p0 = point->unk14_16 - 3;
            p1 = point->unk14_16 - 2;
            p2 = end;
            p3 = 0;
        } else if (point->unk14_0 == end) {
            p0 = point->unk14_16 - 2;
            p1 = end;
            p2 = 0;
            p3 = 1;
        } else {
            p0 = point->unk14_0 - 1;
            p1 = point->unk14_0;
            p2 = point->unk14_0 + 1;
            p3 = point->unk14_0 + 2;
        }
        segment = 1;
    } else {
        if (point->unk14_0 == 0) {
            segment = 0;
        } else if (point->unk14_0 == end - 1) {
            segment = 2;
        } else {
            segment = 1;
        }
        p0 = point->unk14_0 - segment;
        p1 = p0 + 1;
        p2 = p0 + 2;
        p3 = p0 + 3;
    }
    const f32 weight = point->unk18;
    if (point->unk10_26 && mpEffect->mpParent) {
        return shape->FUN_001f25ac(point->unk10_0, p0, p1, p2, p3, segment, weight, position, normal, point,
                                   mpEffect->mpParent, unkD8_0, &unk178);
    }
    shape->FUN_001f20fc(point->unk10_0, p0, p1, p2, p3, segment, weight, position, normal, &unk178);
    *position += point->unk00;
    return false;
}
#endif

bool cParticleGenerator::FUN_00298390(const Unk0027d638* point, MtVector3* position, MtVector3* normal) {
    Unk001f08b8* shape = unk24->unk1C;
    const f32 a = point->unk18;
    const f32 b = point->unk1C;
    const f32 c = 1.0f - (a + b);
    if (point->unk10_26 && mpEffect->mpParent) {
        return shape->FUN_001f1d80(point->unk10_0, point->unk14_0, a, b, c, position, normal, point, mpEffect->mpParent,
                                   unkD8_0, &unk178);
    }
    shape->FUN_001f1b90(point->unk10_0, point->unk14_0, a, b, c, position, normal, &unk178);
    *position += point->unk00;
    return false;
}

bool cParticleGenerator::FUN_002a3628(Unk0027d638* point, MtVector3* position, MtVector3* normal, u32 no) {
    const Unk0025d194* values = static_cast<const Unk0025d194*>(unk2C);
    const Unk001f08b8* shape = unk24->unk1C;
    u32 part = values->unk7C_16;
    u32 count = shape->getPart(part)->unk00;
    if (values->unk7C_8 & 0x20) {
        part = randomBelow(shape->unk68);
        count = shape->getPart(part)->unk00;
    }
    u32 vertex;
    if (values->unk7C_8 & 1) {
        vertex = no % count;
    } else if (values->unk7C_8 & 2) {
        vertex = count - no % count - 1;
    } else {
        vertex = randomBelow(count);
    }
    point->unk10_0 = part;
    point->unk14_0 = vertex;
    point->unk14_16 = count;
    point->unk10_26 = static_cast<const Unk0025d194*>(unk2C)->unk7C_8 & 0x40 && mpEffect->unk118_26;
    return FUN_0029f9bc(point, position, normal);
}

bool cParticleGenerator::FUN_0029c540(Unk0027d638* point, MtVector3* position, MtVector3* normal, u32 no) {
    const Unk0025d194* values = static_cast<const Unk0025d194*>(unk2C);
    const Unk001f08b8* shape = unk24->unk1C;
    const u32 how = values->unk7C_8;
    u32 part = values->unk7C_16;
    u32 count = shape->getPart(part)->unk04;
    if (how & 0x20) {
        part = randomBelow(shape->unk68);
        count = shape->getPart(part)->unk04;
        if (count == 0) {
            part = values->unk7C_16;
            count = shape->getPart(part)->unk04;
        }
    }
    u32 vertex;
    if (how & 1) {
        vertex = no % count;
    } else if (how & 2) {
        vertex = count - no % count - 1;
    } else {
        vertex = randomBelow(count);
    }
    f32 a, b;
    if (how & 0x10) {
        a = b = 1.0f / 3.0f;
    } else {
        a = randomRate();
        b = randomRate() * (1.0f - a);
    }
    point->unk10_0 = part;
    point->unk14_0 = vertex;
    point->unk14_16 = count;
    point->unk18 = a;
    point->unk1C = b;
    point->unk10_26 = static_cast<const Unk0025d194*>(unk2C)->unk7C_8 & 0x40 && mpEffect->unk118_26;
    return FUN_00298390(point, position, normal);
}

#ifdef NON_MATCHING
// The original keeps the results of the two transforms in other registers and saves one register pair fewer, and it
// sets up the call to FUN_00278ed8 in another order.
bool cParticleGenerator::FUN_002798bc(Unk0029262c* particle, Unk0028b260* record, Unk002798bc* info, f32 rate,
                                      u32 arg) {
    bool found = false;
    MtVector3 start(DAT_008edab0);
    bool moved = false;
    MtVector3 way(DAT_008edab0);
    bool turned = false;
    if (unkDC_16) {
        if (unk0C & 0x400) {
            start = FUN_0029ee20(particle->unk08_16);
        } else {
            start = FUN_00278ed8(particle->unk08_16, unkDC_16, unkDC_0, &static_cast<const Unk0025d194*>(unk2C)->unk60,
                                 arg);
        }
        moved = true;
    }
    if (unkE0_0) {
        const MtVector3& scale = unk14->unkE0;
        const MtVector3 inverse(1.0f / scale.x, 1.0f / scale.y, 1.0f / scale.z);
        MtVector3 target;
        if (unkE0_0 == 1) {
            target = unk14->unkC0;
        } else {
            target = unk14->unk70;
        }
        target -= MtVector3(unk14->unk00.v[3]);
        const MtVector3 between = target * rate;
        start.x += between.x * inverse.x;
        start.y += between.y * inverse.y;
        start.z += between.z * inverse.z;
        moved = true;
    }
    if (unkDC_24) {
        way = FUN_00278d94(start);
        turned = true;
    }
    MtVector3 world;
    if (unk24->unk1C) {
        info->unk00 = start;
        MtVector3 position;
        MtVector3 normal;
        found = findShapePoint(info, &position, &normal, particle->unk08_16);
        if (found) {
            world = position;
            if (static_cast<const Unk0025d194*>(unk2C)->unk7C_8 & 4) {
                if (turned) {
                    way = rotate(way, unk14->unk00);
                }
            } else {
                way = normal;
                turned = true;
            }
        } else {
            world = fromJoint(position);
            if (static_cast<const Unk0025d194*>(unk2C)->unk7C_8 & 4) {
                if (unkDC_24) {
                    way = FUN_00278d94(position);
                    turned = true;
                }
            } else {
                way = normal;
                turned = true;
            }
        }
    } else {
        if (!moved) {
            world = MtVector3(unk14->unk00.v[3]);
        } else {
            world = fromJoint(start);
        }
        info->unk00 = start;
    }
    particle->unk20[1] = world;
    particle->unk20[0] = particle->unk20[1];
    record->unk00 = way;
    particle->unk0C_0 = unkD4_16;
    if (turned) {
        particle->unk0C_0 |= 0x80;
        if (found) {
            particle->unk0C_0 |= 0x100;
        }
    }
    return true;
}
#endif

#ifdef NON_MATCHING
// The loop does the same work in another order and two values have each other's register.
void cParticleGenerator::FUN_00277a58(const Unk002c9ff8* particle, MtVector3* points) {
    blendLine(particle, points);
}
#endif

#ifdef NON_MATCHING
// The same loop as FUN_00277a58's, for the points as they are drawn.
void cParticleGenerator::FUN_00277b58(const Unk002c9ff8* particle, Unk00277b58* points) {
    blendLine(particle, points);
}
#endif

#ifdef NON_MATCHING
// The original has FUN_00277a58 built into it.
void cParticleGenerator::FUN_0027aa78(const Unk002c9ff8* particle, MtVector3* points) {
    FUN_00277a58(particle, points);
    u32 range[2];
    if (FUN_00278b1c(points, particle->unk7C_8 - 1, range)) {
        dropStart(points, range);
    }
}
#endif

#ifdef NON_MATCHING
// The original has FUN_00277b58 built into it.
void cParticleGenerator::FUN_0027ac4c(const Unk002c9ff8* particle, Unk00277b58* points) {
    FUN_00277b58(particle, points);
    u32 range[2];
    if (FUN_00278c10(points, particle->unk7C_8 - 1, range)) {
        dropStart(points, range);
    }
}
#endif

bool cParticleGenerator::FUN_00278b1c(const MtVector3* points, u32 count, u32* range) {
    return findApart(points, count, range);
}

#ifdef NON_MATCHING
// In the second loop two loaded values have each other's register.
bool cParticleGenerator::FUN_00278c10(const Unk00277b58* points, u32 count, u32* range) {
    return findApart(points, count, range);
}
#endif

void cParticleGenerator::FUN_002aa584(Unk00277b58* vertices, const MtVector3* corners, s32 no, f32 step) {
    const f32 a = no * step;
    vertices[0].unk00 = (corners[2] - corners[0]) * a + corners[0];
    vertices[1].unk00 = (corners[3] - corners[1]) * a + corners[1];
    const f32 b = (no + 1) * step;
    vertices[2].unk00 = (corners[2] - corners[0]) * b + corners[0];
    vertices[3].unk00 = (corners[3] - corners[1]) * b + corners[1];
}

u32 cParticleGenerator::FUN_002b9614(Unk0028b260* record, const MtVector3& position, const MtVector3& direction,
                                     f32 length, bool kept, MtVector3* end) {
    u32 mask = 0;
    switch (unk100->unk00 & 0xff) {
        case 0:
            if (!kept) {
                *end = position + direction * length;
            }
            record->unk10_0 = 3;
            break;
        case 1:
            if (!kept) {
                *end = position + direction * length;
            }
            record->unk10_0 = 0;
            break;
        case 2:
            record->unk10_0 = 2;
            break;
    }
    if (unk100->unk00 & 0xff00) {
        if (unk100->unk00 & 0x100) {
            mask = 4;
        }
        if (unk100->unk00 & 0x200) {
            mask |= 8;
        }
        if (unk100->unk00 & 0x400) {
            mask |= 2;
        }
    }
    return mask;
}

#ifdef NON_MATCHING
// The original runs the middle points in one of two copies of the loop and writes each of them as a whole.
void cParticleGenerator::FUN_002a41b0(const Unk002c0260* particle, Unk00277b58* vertices, u32 count) {
    const rEffectAnim* animation = unk24->unk14;
    const u32 sequence = particle->unk80.unk00_16;
    const rEffectAnim::Frame* frame =
        animation->getFrame(sequence, particle->unk80.FUN_006bd5ec(particle->unk90[particle->unk0C_25],
                                                                   particle->unk90[particle->unk0C_24], unk90));
    const u32 flags = particle->unk80.unk00_0;
    f32 left = frame->unk08[0];
    f32 top;
    f32 right;
    f32 bottom;
    MtVector2 start;
    MtVector2 end;
    if (flags & 0x1000) {
        right = frame->unk08[2];
        bottom = frame->unk08[3];
        if (flags & 0x100) {
            const f32 t = left;
            left = right;
            right = t;
        }
        start = MtVector2(left, bottom);
        end = MtVector2(right, bottom);
    } else {
        top = frame->unk08[1];
        bottom = frame->unk08[3];
        if (flags & 0x200) {
            const f32 t = top;
            top = bottom;
            bottom = t;
        }
        start = MtVector2(left, top);
        end = MtVector2(left, bottom);
    }
    const f32 step = 1.0f / count;
    f32 t = step;
    for (u32 i = 1; i < count - 1; i++) {
        vertices[i].unk18 = MtVector2(start.x + (end.x - start.x) * t, start.y + (end.y - start.y) * t);
        t += step;
    }
    vertices[0].unk18 = start;
    vertices[count - 1].unk18 = end;
}
#endif

bool cParticleGenerator::FUN_002c0260(const Unk002c0260* particle, MtVector2* corners) {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    if (particle->unk0C_27) {
        const rEffectAnim::Frame* frame = currentFrame(unk24->unk14, particle, unk90);
        left = frame->unk08[0];
        top = frame->unk08[1];
        right = frame->unk08[2];
        bottom = frame->unk08[3];
    } else {
        left = top = 0.0f;
        right = bottom = 1.0f;
    }
    const u32 flags = particle->unk80.unk00_0;
    if (flags & 0x100) {
        const f32 t = left;
        left = right;
        right = t;
    }
    if (flags & 0x200) {
        const f32 t = top;
        top = bottom;
        bottom = t;
    }
    if (flags & 0x1000) {
        corners[2].x = corners[3].x = left;
        corners[0].y = corners[2].y = top;
        corners[0].x = corners[1].x = right;
        corners[1].y = corners[3].y = bottom;
        return true;
    }
    corners[0].x = corners[2].x = left;
    corners[0].y = corners[1].y = top;
    corners[1].x = corners[3].x = right;
    corners[2].y = corners[3].y = bottom;
    return false;
}

void cParticleGenerator::FUN_002c5968(Unk00277b58* vertices, const MtVector2* corners, s32 no, f32 step, bool turned) {
    const f32 a = no * step;
    if (turned) {
        vertices[0].unk18.x = corners[0].x + (corners[2].x - corners[0].x) * a;
        vertices[1].unk18.x = corners[1].x + (corners[3].x - corners[1].x) * a;
        const f32 b = (no + 1) * step;
        vertices[2].unk18.x = corners[0].x + (corners[2].x - corners[0].x) * b;
        vertices[3].unk18.x = corners[1].x + (corners[3].x - corners[1].x) * b;
    } else {
        vertices[0].unk18.y = corners[0].y + (corners[2].y - corners[0].y) * a;
        vertices[1].unk18.y = corners[1].y + (corners[3].y - corners[1].y) * a;
        const f32 b = (no + 1) * step;
        vertices[2].unk18.y = corners[0].y + (corners[2].y - corners[0].y) * b;
        vertices[3].unk18.y = corners[1].y + (corners[3].y - corners[1].y) * b;
    }
}

bool cParticleGenerator::FUN_002ab388(Unk0028b260* record, MtVector3* start, MtVector3* move, MtVector3* position,
                                      MtVector3* unk) {
    if (record->unk10_4) {
        f32 growth = record->unk18 + unk100->unk04;
        if (growth < 0.0f) {
            return true;
        }
        const MtRange& range = unk100->unk08;
        const f32 most = range.low + range.width;
        if (most < growth) {
            growth = most;
            record->unk10_4 = 0;
        }
        record->unk18 = growth;
    }
    if (record->unk10_16) {
        --record->unk10_16;
        return false;
    }
    return FUN_002bfeb8(record, start, move, position, unk);
}

#ifdef NON_MATCHING
// The original keeps the parts of the vector in other registers, and loads y and z again where the length is too small.
void cParticleGenerator::FUN_002c5a44() {
    for (Unk0029262c* particle = unkA8; particle; particle = particle->unk04) {
        FUN_002a4340(particle);
        Unk002c5a44* facing = static_cast<Unk002c5a44*>(particle);
        const MtVector3 way = moveRecord(particle)->unk00.getNormalized();
        facing->unk80[0] = facing->unk80[1] = way;
    }
}
#endif

void cParticleGenerator::FUN_00277f08(bool held) {
    if (!unkE4_14) {
        switch (unk3C_16) {
            case 3:
                FUN_00286490(true);
                break;
            case 4:
                FUN_00277dac();
                break;
        }
        unkE4_14 = 1;
    } else {
        switch (unk3C_16) {
            case 3:
                FUN_00286490(false);
                break;
            case 4:
                if (!held) {
                    FUN_00277f88();
                }
                break;
        }
    }
}

void cParticleGenerator::FUN_002b44e8(Unk0029262c* particle, Unk0028b260* record, u32 arg) {
    FUN_002899b0(particle, record, arg);
    FUN_002b4518(particle, record, arg);
}

void cParticleGenerator::vf50() {
    if (unkA8 && (unk0C & 4)) {
        switch (unk3C_0) {
            case 5:
                FUN_002a4dac();
                break;
            case 9:
                if (!unk30->unk40_0) {
                    FUN_002dbdbc();
                }
                break;
            case 10:
                FUN_002a44e0();
                break;
            case 15:
                FUN_002ca104();
                break;
            case 16:
                mpEffect->vfEC(this);
                break;
        }
    }
}

bool cParticleGenerator::FUN_00297a40() {
    bool start = false;
    switch (unk40_24) {
        case 0:
            unk80 = 0;
            unkD8_16 = unk14->unk11C;
            unk40_24 = 1;
        case 1:
            if (unkD8_16) {
                --unkD8_16;
                break;
            }
            emptyHook();
            unk40_24 = 3;
        case 3:
            start = true;
            vf2C(0);
        case 5:
            ++unk80;
            break;
        case 6:
            unkD8_16 = randomIn(static_cast<const Unk0025d194*>(unk2C)->unkAC);
            unk40_24 = 1;
            ++unk80;
            break;
    }
    return start;
}

Unk0029262c* cParticleGenerator::FUN_002779c4(u32 value) {
    Unk0029262c* particle = unkB0;
    if (particle) {
        unkB0 = particle->unk04;
        // The original clears the link of the last free one, probably in place of the first one's.
        if (!unkB0) {
            unkB4 = 0;
        } else {
            unkB4->unk00 = 0;
        }
        if (!unkA8) {
            particle->unk00 = 0;
            unkA8 = unkAC = particle;
        } else {
            particle->unk00 = unkAC;
            unkAC->unk04 = particle;
            unkAC = particle;
        }
        particle->unk04 = 0;
        static_cast<Unk002779c4*>(particle)->setUp(value, unkB8);
    }
    return particle;
}

void cParticleGenerator::FUN_002a4340(Unk0029262c* particle) {
    particle->unk0C_0 = unkD4_16;
    Unk0028b260* record = moveRecord(particle);
    if (record->unk10_0 && record->unk10_0 != 3) {
        switch (unk3C_16) {
            case 0:
                FUN_002922f0(particle, record, 1);
                break;
            case 1:
                FUN_00298474(particle, record);
                break;
            case 2:
                FUN_0029855c(particle, record);
                break;
            case 3:
                FUN_002b0294(particle, record, 1);
                break;
            case 4:
                FUN_002afca8(particle, record, 1);
                break;
            case 5:
                FUN_002bf858(particle, record, 1);
                break;
            case 6:
                FUN_002aa984(particle, record, 1);
                break;
            case 7:
                mpEffect->vfE8(this, particle, record, 1);
                break;
            case 8:
                FUN_0029855c(particle, record);
                if (!(record->unk44_0 & 0x100) && (record->unk44_0 & 0x200)) {
                    MtFloat3& pos = record->unk60;
                    const MtVector3& step = unk14->unkD0;
                    pos.x += step.x;
                    pos.y += step.y;
                    pos.z += step.z;
                }
                break;
        }
    }
}

bool cParticleGenerator::FUN_0029cb04(Unk0029262c* particle, Unk0028b260* record, u32 arg) {
    if (!record->unk10_0) {
        return true;
    }
    if (record->unk10_0 == 3) {
        return false;
    }
    return mpEffect->vfE8(this, particle, record, arg);
}

void cParticleGenerator::FUN_0029c510(Unk0029262c* particle, Unk0028b260* record, Unk002798bc* info, u32) {
    mpEffect->vfE4(this, particle, record, info, info->unk20);
}

void cParticleGenerator::FUN_002aa04c(Unk0029262c* particle, Unk0028b260* record, u32 arg) {
    FUN_002a3360(particle, record, arg);
    FUN_002b4518(particle, record, arg);
}

void cParticleGenerator::FUN_002c9ff8(const rEffectList::Unk00297b40* line) {
    Unk0029262c* particle = unkA8;
    if (particle) {
        switch (static_cast<Unk002c9ff8*>(particle)->unk7C_0) {
            case 1:
                do {
                    FUN_002a4340(particle);
                    if (particle->unk0C_0 & 0x800) {
                        FUN_00297b40(particle, line, 1);
                    }
                    particle = particle->unk04;
                } while (particle);
                break;
            case 4:
                do {
                    FUN_002a4340(particle);
                    if (particle->unk0C_0 & 0x800) {
                        FUN_002ab6b8(particle, line, 1);
                    }
                    particle = particle->unk04;
                } while (particle);
                break;
            case 6:
                do {
                    FUN_002a4340(particle);
                    if (particle->unk0C_0 & 0x800) {
                        FUN_002abaa0(particle, line, 1);
                    }
                    particle = particle->unk04;
                } while (particle);
                break;
            default:
                do {
                    FUN_002a4340(particle);
                    particle = particle->unk04;
                } while (particle);
                break;
        }
    }
}

#ifdef NON_MATCHING
// The stores that set up the start info come in another order, and so do the loads of the sizes of movement 11. In the
// last case of the animation switch two registers have each other's part.
bool cParticleGenerator::FUN_00275bdc(Unk0029262c* particle, f32 rate) {
    Unk0028b260* record = moveRecord(particle);
    Unk002798bc info;
    if (!FUN_002798bc(particle, record, &info, rate, 0)) {
        return false;
    }
    FUN_0029c298(record, 0);
    switch (unk3C_20) {
        case 0:
            FUN_0029183c(particle, pointRecord(particle), &info, 0);
            break;
        case 1:
            FUN_002891d4(particle, record, 0);
            break;
        case 2:
            FUN_002899b0(particle, record, 0);
            break;
        case 3:
            FUN_002ae278(particle, record, &info, 0);
            break;
        case 4:
            FUN_002adacc(particle, record, &info, 0);
            break;
        case 5:
            FUN_002bf0ec(particle, record, &info, 0);
            break;
        case 6:
            FUN_002a980c(particle, record, &info, 0);
            break;
        case 9:
            FUN_002a3060(particle, record, 0);
            break;
        case 10:
            FUN_002a3360(particle, record, 0);
            break;
        case 7:
            mpEffect->vfE4(this, particle, record, &info, info.unk20);
            break;
        case 8:
            FUN_002899b0(particle, record, 0);
            FUN_002b4518(particle, record, 0);
            break;
        case 11:
            FUN_002aa04c(particle, record, 0);
            break;
    }
    switch (unk3C_12) {
        case 1:
        case 2:
            FUN_0025d224(particle, animState(particle));
            break;
        case 3:
        case 4:
            FUN_0025d874(particle, animState(particle));
            break;
        case 5:
        case 6:
            FUN_0025da84(particle, animState(particle));
            break;
        default:
            animState(particle)->unk00 = 1.0f;
            break;
    }
    if (unk3C_30) {
        animState(particle)->unk00 *= animState(particle)->unk00;
    }
    info.unk20 = animState(particle)->unk00;
    switch (unk3C_0) {
        case 0:
            FUN_0029487c(particle, &info);
            break;
        case 1:
            FUN_00291990(particle, &info);
            break;
        case 2:
            FUN_0028a16c(particle, &info);
            break;
        case 3:
            FUN_0028a6bc(particle, &info);
            break;
        case 4:
            FUN_0027c8a0(particle, &info);
            break;
        case 5:
            FUN_00282748(particle, &info);
            break;
        case 6:
            FUN_00295a00(particle, &info);
            break;
        case 7:
            FUN_00295588(particle, &info);
            break;
        case 9:
            FUN_00285edc(particle, &info);
            break;
        case 10:
            FUN_002822c4(particle, &info);
            break;
        case 11: {
            Unk00276200* sized = static_cast<Unk00276200*>(particle);
            if (unk100) {
                sized->setSize(unk100->unk08.low, unk100->unk08.width, unk100->unk04);
            } else {
                const Unk00276240* param = reinterpret_cast<const Unk00276240*>(unk30);
                sized->setSize(param->unk40.low, param->unk40.width, param->unk48);
            }
            sized->unk60[0] = sized->unk60[1] = unk108[2] * sized->unk68;
            break;
        }
        case 15:
            FUN_002aa07c(particle, &info);
            break;
        case 16:
            mpEffect->vfD4(this, particle, info.unk20);
            break;
        case 20:
            FUN_002aec10(particle, &info);
            break;
        case 21:
            FUN_0029b9d0(particle, &info);
            break;
        case 23: {
            FUN_0028a16c(particle, &info);
            const rEffectList::ParticleParam23* param = static_cast<const rEffectList::ParticleParam23*>(unk30);
            MtVector3 first;
            MtVector3 second;
            FUN_0029c018(particle, &first, &second, param->unk1F0, param->unk208, param->unk1BC);
            Unk00276304* turned = static_cast<Unk00276304*>(particle);
            turned->unk110 = first;
            turned->unk100 = turned->unk110;
            turned->unk120 = second;
            if (particle->unk10 & 0x4000) {
                turned->unk100.x = turned->unk110.x = -first.x;
                if (!(particle->unk10 & 0x800000)) {
                    turned->unk120.x = -second.x;
                }
            }
            break;
        }
    }
    if (unk40_16 < 49) {
        particle->unk0C_16 = randomLife();
    }
    return particle->unk0C_26;
}
#endif

#ifdef NON_MATCHING
// Writes the vertices of a strip and adds it. Inline, as the depth and the transform are read by the same steps in the
// other draws.
static inline void drawStrip(cPrim* prim, Unk00277b58* out, u32 n, const cPrimTagList::Tag::Head& head, u32 flags,
                             s32 depth) {
    u32 num = 4 + n * 2;
    cPrimTagList::Tag::Head tagHead = head;
    tagHead.bits.mTexture = prim->unk68;
    if (depth == DAT_0083997c) {
        depth = prim->FUN_006f0f28(MtVector3(out[0].unk00));
    }
    if (depth < 0) {
        return;
    }
    depth = MtMin(depth, DAT_00839978);
    u32 base = 0;
    u32 index = 0;
    cPrimBuffer::Element* elements = prim->mpBuffer->lock(num, &base, &index);
    if (!elements) {
        return;
    }
    for (u32 i = 0; i < num; i++) {
        const MtVector3& world = sCamera::getInstance()->FUN_0065a144(MtVector3(out[i].unk00));
        cPrimBuffer::Element::Rect& vertex = elements[i].rect; // the start of any vertex
        vertex.x = world.x;
        vertex.y = world.y;
        vertex.z = world.z;
        vertex.mColor = out[i].unk0C.rgba;
        vertex.mU = static_cast<s32>(out[i].unk18.x * 4096.0f);
        vertex.mV = static_cast<s32>(out[i].unk18.y * 4096.0f);
        vertex.unk14 = flags;
    }
    if (prim->mpBuffer->FUN_001ca3a0(1) != cPrimBuffer::RESULT_OK) {
        return;
    }
    prim->add(tagHead, 3, depth, base, index, num, ((num + 1) & ~1) + 2);
}

// The original calls FUN_001f04cc to add the tag where ours puts its body in place, which makes ours 363 instructions
// to its 322. It also reads depth at the start and flags just before the vertices are written, where ours does the
// reverse, and that moves most registers.
void cParticleGenerator::FUN_002b19f8(cPrim* prim, Unk00277b58* points, const cPrimTagList::Tag::Head& head, u32 flags,
                                      s32 depth, u32 unused0, u32 unused1, u32 n) {
    if (n > 3) {
        return;
    }
    u32 num = 4 + n * 2;
    Unk00277b58* out = points + 4;
    MtVector3 pos[4];
    pos[0] = MtVector3(points[0].unk00);
    pos[1] = MtVector3(points[1].unk00);
    pos[2] = MtVector3(points[2].unk00);
    pos[3] = MtVector3(points[3].unk00);
    MtVector2 uv[4];
    uv[0] = points[0].unk18;
    uv[1] = points[1].unk18;
    uv[2] = points[2].unk18;
    uv[3] = points[3].unk18;
    out[0].unk00 = points[0].unk00;
    out[1].unk00 = points[1].unk00;
    out[num - 2].unk00 = points[2].unk00;
    out[num - 1].unk00 = points[3].unk00;
    out[0].unk18 = points[0].unk18;
    out[1].unk18 = points[1].unk18;
    out[num - 2].unk18 = points[2].unk18;
    out[num - 1].unk18 = points[3].unk18;
    f32 step = 1.0f / (n + 1);
    for (u32 i = 0; i < n; i++) {
        f32 t = (i + 1) * step;
        u32 left = i * 2 + 2;
        u32 right = i * 2 + 3;
        out[left].unk00 = MtFloat3(pos[0].x * (1.0f - t) + pos[2].x * t, pos[0].y * (1.0f - t) + pos[2].y * t,
                                   pos[0].z * (1.0f - t) + pos[2].z * t);
        out[right].unk00 = MtFloat3(pos[1].x * (1.0f - t) + pos[3].x * t, pos[1].y * (1.0f - t) + pos[3].y * t,
                                    pos[1].z * (1.0f - t) + pos[3].z * t);
        out[left].unk18.x = uv[0].x + (uv[2].x - uv[0].x) * t;
        out[left].unk18.y = uv[0].y + (uv[2].y - uv[0].y) * t;
        out[right].unk18.x = uv[1].x + (uv[3].x - uv[1].x) * t;
        out[right].unk18.y = uv[1].y + (uv[3].y - uv[1].y) * t;
    }
    drawStrip(prim, out, n, head, flags, depth);
}
#endif

#ifdef NON_MATCHING
// The original loads the zero sooner and has the four values in other registers.
void cParticleGenerator::FUN_002eb2f4() {
    const Unk002eb2f4* values = static_cast<const Unk002eb2f4*>(unk38);
    unkF0->unk10[0] = values->unk50[0].at(randomRate());
    unkF0->unk10[1] = values->unk50[1].at(randomRate());
    unkF0->unk10[2] = values->unk50[2].at(randomRate());
    unkF0->unk10[3] = values->unk50[3].at(randomRate());
    unkF0->unk00 = MtVector4(MtVector3(unkF0->unk10[0], unkF0->unk10[1], unkF0->unk10[2]) * unkF0->unk10[3], 0.0f);
}
#endif

#ifdef NON_MATCHING
// The original takes the first offset out of its word in another register, and adds the two parts of each address in
// the other order.
void cParticleGenerator::FUN_00277dac() {
    Unk00277dac* record = &unkF0->unk20;
    const Unk002eb2f4* values = static_cast<const Unk002eb2f4*>(unk38);
    const Unk002eb3fc* params = &values->unk80;
    record->unk1C_12 = 1;
    record->unk1C_16 = values->unk78_0;
    record->unk1C_24 = params->unk04_16;
    record->unk1C_0 = 0;
    if (params->unk84_0) {
        record->unk20 = mpEffect->FUN_0071abcc(values->getKeys(params->unk84_0), this);
        record->unk1C_0 |= 4;
    }
    if (params->unk88) {
        record->unk22 = mpEffect->FUN_0071abcc(values->getKeys(params->unk88), this);
        record->unk1C_0 |= 8;
    }
    if (params->unk8C) {
        record->unk24 = mpEffect->FUN_0071abcc(values->getKeys(params->unk8C), this);
        record->unk1C_0 |= 0x10;
    }
    if (params->unk84_16) {
        record->unk26 = mpEffect->FUN_0071abcc(values->getKeys(params->unk84_16), this);
        record->unk1C_0 |= 0x20;
    }
    MtVector4 position;
    const uEffect::Unk1F4* joint = unk14;
    position.x = joint->unk00.v[3].x;
    position.y = joint->unk00.v[3].y;
    position.z = joint->unk00.v[3].z;
    position.w = 0.0f;
    FUN_002eb3fc(record, params, position, DAT_008edb00, 0);
}
#endif

#ifdef NON_MATCHING
// The same two differences as in FUN_00277dac.
void cParticleGenerator::FUN_00277f88() {
    Unk00277dac* record = &unkF0->unk20;
    const Unk002eb2f4* values = static_cast<const Unk002eb2f4*>(unk38);
    const Unk002eb3fc* params = &values->unk80;
    if ((record->unk1C_0 & 4) && params->unk84_0) {
        record->unk20 = mpEffect->FUN_0071abcc(values->getKeys(params->unk84_0), this);
    }
    if ((record->unk1C_0 & 8) && params->unk88) {
        record->unk22 = mpEffect->FUN_0071abcc(values->getKeys(params->unk88), this);
    }
    if ((record->unk1C_0 & 0x10) && params->unk8C) {
        record->unk24 = mpEffect->FUN_0071abcc(values->getKeys(params->unk8C), this);
    }
    if ((record->unk1C_0 & 0x20) && params->unk84_16) {
        record->unk26 = mpEffect->FUN_0071abcc(values->getKeys(params->unk84_16), this);
    }
    MtVector4 position;
    const uEffect::Unk1F4* joint = unk14;
    position.x = joint->unk00.v[3].x;
    position.y = joint->unk00.v[3].y;
    position.z = joint->unk00.v[3].z;
    position.w = 0.0f;
    FUN_002ec798(record, params, position, DAT_008edb00, 0);
}
#endif

void cParticleGenerator::FUN_002dbcb0() {
    Unk0029262c* particle = unkA8;
    if (static_cast<Unk002dbcb0*>(particle)->unk94_16 == 1) {
        while (particle) {
            FUN_002a4340(particle);
            MtVector3 way;
            way = moveRecord(particle)->unk00.getNormalized();
            MtVector3* ends = linePoints(particle);
            ends[0] = ends[1] = way;
            particle = particle->unk04;
        }
    } else {
        while (particle) {
            FUN_002a4340(particle);
            particle = particle->unk04;
        }
    }
}

#ifdef NON_MATCHING
// The original shifts the count down and then clears its top bits, where this masks it with a constant.
void cParticleGenerator::FUN_0029183c(Unk0029262c* particle, Unk0029183c* record, Unk002798bc* info, uEffect* effect) {
    memcpy(&record->unk20, static_cast<const Unk0027d638*>(info), sizeof(Unk0027d638));
    const u32 flags = particle->unk0C_0;
    if (flags & 0x180) {
        if (effect) {
            const MtRange& range = static_cast<const Unk0025d194*>(unk2C)->unk80;
            record->unk00 *= range.at(DAT_008ba588[(effect->unk20E += 1) & 0xfff]);
        } else {
            record->unk00 *= static_cast<const Unk0025d194*>(unk2C)->unk80.at(randomRate());
        }
        record->unk20.unk10_24 = (flags & 0x80) != 0;
        record->unk20.unk10_25 = (flags & 0x100) != 0;
    } else {
        record->unk20.unk10_24 = record->unk20.unk10_25 = 0;
    }
}
#endif

#ifdef NON_MATCHING
// Several values have other registers, and the original sets the null address of the keys with an instruction of its
// own.
void cParticleGenerator::FUN_00282b38(Unk002779c4* particle, f32 limit) {
    const Unk0065197c* keys = unk30->getKeys(unk30->unk38_16);
    f32 size;
    f32 change;
    if (keys) {
        change = otherRandomRate();
        size = keys->FUN_0065197c(mpEffect->FUN_0071ac28(keys, this, particle), change);
        if (size < limit) {
            size = limit;
        }
        if (static_cast<s32>(keys->unk00) >= 0) {
            particle->unk10 |= 0x100000;
        } else {
            change = unk30->unk30.at(otherRandomRate());
            if (change != 0.0f) {
                particle->unk10 |= 0x100;
            }
        }
    } else {
        size = unk30->unk28.at(otherRandomRate());
        if (size < limit) {
            size = limit;
        }
        change = unk30->unk30.at(otherRandomRate());
        if (change != 0.0f) {
            particle->unk10 |= 0x100;
        }
    }
    particle->unk40[0] = particle->unk40[1] = size;
    particle->unk48 = change;
}
#endif

#ifdef NON_MATCHING
// The original loads the address of the table of numbers later.
void cParticleGenerator::FUN_002ad5b8(Unk002c9ff8* particle, const MtRange& speed, const Unk0027d638& point) {
    MtVector3* points = linePoints(particle);
    const u32 count = particle->unk7C_8;
    MtVector3* history = points + count * 2;
    Unk002798bc* start =
        reinterpret_cast<Unk002798bc*>(reinterpret_cast<u8*>(points) + ((count * 3 * sizeof(MtVector3) + 15) & ~15));
    start->unk20 = speed.at(otherRandomRate());
    const MtVector3 head = particle->unk20[particle->unk0C_24];
    for (u32 i = 0; i < count; i++) {
        points[i] = points[count + i] = DAT_008edab0;
        history[i] = head;
    }
    memcpy(static_cast<Unk0027d638*>(start), &point, sizeof(Unk0027d638));
    start->unk10_16 = start->unk20 > 0.0f;
}
#endif

void cParticleGenerator::FUN_002af978(Unk002c9ff8* particle) {
    const u32 count = particle->unk7C_8;
    MtVector3* points = linePoints(particle);
    MtVector3* history = points + count * 2;
    const MtVector3 head = particle->unk20[particle->unk0C_24];
    u32 i = count - 1;
    while (i > 0) {
        history[i] = history[i - 1];
        --i;
    }
    history[0] = head;
    if (particle->unk0C_24) {
        points += count;
    }
    for (u32 i = 0; i < count; i++) {
        points[i] = history[i] - head;
    }
}

#ifdef NON_MATCHING
// The original sets aside the zeros and the one that the last lines use at the start, and has the two ends in
// other registers.
void cParticleGenerator::FUN_0028aa28(Unk0028aa28* particle) {
    FUN_00297f28(particle);
    particle->unkA0[particle->unk0C_25][0] = particle->unkA0[particle->unk0C_24][0];
    particle->unkA0[particle->unk0C_25][1] = particle->unkA0[particle->unk0C_24][1];
    const u32 count = particle->unk7C_8;
    MtVector3* points = linePoints(particle);
    const MtVector3 first = particle->unkA0[particle->unk0C_24][0];
    const MtVector3 second = particle->unkA0[particle->unk0C_24][1];
    for (u32 i = 0; i < count; i++) {
        points[i] = first;
        points[count + i] = second;
    }
    const u32 wait = otherRandomIn(static_cast<const rEffectList::ParticleParam15*>(unk30)->unk18C);
    particle->unk10C = 0;
    particle->unk10E = wait;
}
#endif
