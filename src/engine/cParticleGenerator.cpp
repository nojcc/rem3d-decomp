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
    if ((record->unk10 & 3) && (record->unk10 & 3) != 3) {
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
    if (!(record->unk10 & 3)) {
        return true;
    }
    if ((record->unk10 & 3) == 3) {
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
bool cParticleGenerator::FUN_00275bdc(Unk0029262c* particle, f32) {
    Unk0028b260* record = moveRecord(particle);
    Unk002798bc info;
    if (!FUN_002798bc(particle, record, &info, 0)) {
        return false;
    }
    FUN_0029c298(record, 0);
    switch (unk3C_20) {
        case 0:
            FUN_0029183c(particle, record, &info, 0);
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
            sized->unk60 = sized->unk64 = unk108[2] * sized->unk68;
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
