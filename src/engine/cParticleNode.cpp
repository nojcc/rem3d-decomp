#include "engine/cParticleNode.h"
#include "engine/cPrim.h"
#include "engine/rEffectAnim.h"
#include "engine/rTexture.h"
#include "engine/sLtPrimitive.h"
#include "engine/uEffect.h"

cParticleNode::MyDTI cParticleNode::DTI("cParticleNode", dtiOf<cParticleManager>(), sizeof(cParticleNode));

cParticleNode::cParticleNode(u32 type) {
    unk1E8.unk0 = 0;
    unk1E8.unk4 = 0;
    unk3C_29 = 1;
    for (u32 i = 0; i < 4; ++i) {
        unkA8[i] = DAT_008edb40;
    }
    unk1F0_0 = unk1F0_16 = 0;
    unk1F4 = 1.0f;
    unk1FC = 1.0f;
    unk1F8 = 1.0f;
    unk218 = -1.0f;
    unk21C_0 = unk21C_16 = 0;
    unk220 = DAT_008bfd00;
    unk228_0 = 0;
    unk228_16 = unk22C_0 = 0;
    unk230_0 = 0;
    unk230_8 = 0;
    unk230_16 = type;
    unk230_22 = 0;
    unk230_20 = 1;
    unk230_21 = unk230_22;
}

cParticleNode::~cParticleNode() {
}

bool cParticleNode::vf18(uEffect* effect, u32 no, u32 joint) {
    if (!cParticleManager::vf18(effect, no, joint)) {
        return false;
    }
    const rEffectList* list = mpEffect->mpEffectList;
    const rEffectList::Unk64& entry = list->getEntries()[no];
    unk30 = list->getParticleParam(entry);
    unk34 = list->getUnk08(entry);
    unk3C_0 = entry.unk04_0;
    unk3C_12 = entry.unk08_4;
    unk1F0_0 = unk2C->unk0C_0;
    if (!(unk2C->unk08 & 4)) {
        switch (unk230_16) {
            case 0:
                unk1F0_0 = (unk1F0_0 * 5) >> 4;
                break;
            case 1:
                unk1F0_0 = (unk1F0_0 * 9) >> 4;
                break;
        }
    }
    if (!unk1F0_0) {
        unk1F0_0 = 1;
    }
    unk1F0_16 = unk1F0_0;
    unk1C = ((FUN_006c9750() + 15) & ~15) + 0x60;
    return true;
}

#ifdef NON_MATCHING
// Not matching: the original does not call FUN_001d1788 here but has its body in place. With it in place, the
// original still holds a zero in a register from before the animation is looked at, so the arm of countDown that
// stores it is made of conditional instructions, and some other registers differ.
void cParticleNode::vf20() {
    cParticleManager::vf20();
    unk1F8 = static_cast<const Unk0025d194*>(unk2C)->unk40.at(randomRate());
    const rEffectList::TrailParam* param = static_cast<const rEffectList::TrailParam*>(unk30);
    unk22C_16 = static_cast<u32>(param->unk20.at(randomRate()) * 256.0f);
    unk1FC = 1.0f;
    for (u32 i = 0; i < 4; ++i) {
        unkA8[i] = param->unkE0[i];
    }
    for (u32 i = 0; i < 4; ++i) {
        unk208[i] = param->unk1E0[i];
    }
    unk1E8.set(uBaseEffect::FUN_001d1788(param->unk00_24, param->unk50_0, 0));
    unk1E8.bits.unk0_26 = param->unk18_12;
    unk200 = param->unk1F4_16 ? 2.0f / param->unk1F4_16 : 1.0f;
    if (unk24->unk14) {
        unk230_22 = (param->unk1F0 & 2) != 0;
        if (unk230_22) {
            const rEffectAnim::Sequence* sequence = unk24->unk14->getSequence(param->unk50_16);
            unk220 = sequence->unk10;
            unk228_0 = sequence->unk1C_0;
            unk228_16 = sequence->unk18_0;
            unk22C_0 = sequence->unk18_16;
        } else {
            const rEffectAnim::Frame* frame = unk24->unk14->getFrame(param->unk50_16, param->unk54_0);
            unk220.x = frame->unk00;
            unk220.y = frame->unk02;
            unk228_0 = frame->unk04;
            unk228_16 = 1;
            unk22C_0 = 1;
        }
    } else {
        unk220 = DAT_008bfd00;
        unk228_0 = unk24->unk08->unkD8;
        unk228_16 = 1;
        unk22C_0 = 1;
        unk230_22 = 0;
    }
    unk21C_0 = param->unk1F4_0;
    unk230_0 = !param->unk1F8_0 ? (unk230_22 ? 2 : 0) : (unk230_22 ? 3 : 1);
    unk230_21 = param->unk1F0 & 1;
    unk230_8 = static_cast<u32>(param->unk5C);
    countDown();
}
#endif

void cParticleNode::vf24() {
    cParticleManager::vf24();
    countDown();
}

void cParticleNode::vf28() {
    cParticleManager::vf28();
    countDown();
}

void cParticleNode::vf2C(u32 value) {
    cParticleManager::vf2C(value);
    if (unk84 & 1) {
        unk0C |= 0x20000000;
    }
    if ((unk84 & 2) && value == 0) {
        unk40_24 = 6;
    } else {
        unk0C |= 0x80000004;
        unk40_24 = 5;
        if (unk230_20) {
            unk230_20 = 0;
            unk21C_0 = 2;
            unk21C_16 = 1;
        }
    }
}

void cParticleNode::vf30() {
    cParticleManager::vf30();
}

bool cParticleNode::vf3C() {
    return true;
}

void cParticleNode::vf40() {
    unk1FC = mpEffect->getParticleScale() * unk1F8;
    unk1A8 = unk14->unk00;
    if (!unk14->unk10C_20) {
        unk1FC = unk14->getUnkFC() * unk1FC;
        const MtVector3 scale = unk14->unkE0;
        unk1A8.v[0] *= scale.x;
        unk1A8.v[1] *= scale.y;
        unk1A8.v[2] *= scale.z;
    }
    switch (FUN_0025d744()) {
        case 2:
            vf2C(1);
            break;
        case 3:
            vf2C(1);
            unk40_24 = 7;
            unk1F0_16 = 0;
            break;
    }
    if (unk0C & 0x10000) {
        unk0C &= ~0x10000;
    }
}

#ifdef NON_MATCHING
// 7 words differ. In the case that starts the animation, the original holds the flags that choose its way in r2 and
// the particle memory in r0, and here they are the other way round (5 words). The original also calls an empty member
// function, which it does not keep, before the wait ends and before it says it is done (2 words).
bool cParticleNode::vf48() {
    vf40();
    switch (unk40_24) {
        case 0:
            unk204_0 = unk14->unk11C;
            unk40_24 = 1;
        case 1:
            if (unk204_0) {
                --unk204_0;
                break;
            }
            unk40_24 = 2;
        case 2: {
            countDown();
            Unk00208c44* trail = getTrail();
            trail->unk08_16 = 0;
            trail->unk0C_24 = 0;
            trail->unk0C_25 = 1;
            trail->unk0C_26 = 1;
            trail->unk14 = 0;
            trail->unk10 = 0;
            trail->unk4C = 0;
            trail->unk0C_16 = 0;
            trail->unk0C_27 = 0;
            Unk0025d224* state = &getTrail()->unk60;
            switch (unk3C_12) {
                case 1:
                case 2:
                    FUN_0025d224(trail, state);
                    break;
                case 3:
                case 4:
                    FUN_0025d874(trail, state);
                    break;
                case 5:
                case 6:
                    FUN_0025da84(trail, state);
                    break;
                default:
                    state->unk00 = 1.0f;
                    break;
            }
            if (unk3C_30) {
                state->unk00 *= state->unk00;
            }
            unk40_24 = 3;
        }
        case 3:
        case 5: {
            Unk00208c44* trail = getTrail();
            trail->unk0C_24 ^= 1;
            trail->unk0C_25 ^= 1;
            trail->unk20[trail->unk0C_24] = trail->unk20[trail->unk0C_25];
            trail->unk0C_0 = 0;
            ++trail->unk14;
            Unk0025d224* state = &getTrail()->unk60;
            bool alive = true;
            switch (unk3C_12) {
                case 1:
                case 2:
                    alive = FUN_0025d53c(trail, state);
                    break;
                case 3:
                case 4:
                    alive = FUN_0025d964(trail, state);
                    break;
                case 5:
                case 6:
                    alive = FUN_0025dd84(trail, state);
                    break;
            }
            if (unk3C_30) {
                state->unk00 *= state->unk00;
            }
            unk1F4 = state->unk00;
            if (alive) {
                if (unk230_20 || unk21C_16) {
                    u32 count = unk0C & 4;
                    if (count) {
                        count = unk1F0_0;
                    }
                    unk1F0_16 = count;
                    break;
                }
                if (unk218 < 1.0f) {
                    u32 count = unk0C & 4;
                    if (count) {
                        count = unk1F0_0;
                    }
                    unk1F0_16 = count;
                    break;
                }
            }
            unk1F0_16 = 0;
            vf2C(0);
            break;
        }
        case 6:
            unk204_0 = randomIn(static_cast<const Unk0025d194*>(unk2C)->unkAC);
            unk40_24 = 1;
            break;
    }
    unk0C &= ~0x60000000;
    if (!unk1F0_16 && (unk0C & 0x80000000) && (unk0C & 4)) {
        unk0C &= ~7;
        return false;
    }
    return true;
}
#endif

void cParticleNode::vf4C() {
    vf40();
}

#ifdef NON_MATCHING
// The original leaves the step in the register that held the effect's rate, not in the one that held unk200, and clamps
// the steps that are left in the other order.
void cParticleNode::vf50() {
    if (isRunning()) {
        f32 step = mpEffect->mDeltaTimeRate;
        step *= unk200;
        if (unk230_20) {
            unk218 = MtFmod(unk218 + step, 1.0f);
        } else {
            unk218 += step;
            if (unk21C_16) {
                const s32 count = static_cast<s32>(unk218);
                if (count > 0) {
                    unk218 -= static_cast<f32>(count);
                    unk21C_16 = static_cast<u32>(count) <= unk21C_16 ? unk21C_16 - count : 0;
                }
            }
        }
    }
}
#endif

void cParticleNode::vf54(cDraw* context, s32 alpha, void* buffer) {
    if (unk1F0_16 && isRunning() && unk1FC != 0.0f && unk1F4 != 0.0f && !FUN_006c9868(context)) {
        FUN_002057cc(context, rateOf256ths(alpha));
    }
}

// Not matching: the original reads the first word of the key again while it looks through the keys, where this
// keeps the 1 it has just stored in a register, and the registers after it differ.
#ifdef NON_MATCHING
void cParticleNode::FUN_002057cc(cDraw* context, f32 alpha) {
    cPrim* primitive = sLtPrimitive::getInstance()->FUN_001f7714(context, unk40_8, mpEffect);
    const s32 key = FUN_0025ce5c(context, primitive);
    primitive->setTexture(unk24->unk08);
    const u32 way = unk230_20 || (unk21C_16 && unk21C_0 > unk21C_16) ? unk230_0 + 4 : unk230_0;
    switch (way) {
        case 0:
            FUN_00205d54(primitive, key, alpha);
            break;
        case 1:
            FUN_00206284(primitive, key, alpha);
            break;
        case 2:
            FUN_002067b4(primitive, key, alpha);
            break;
        case 3:
            FUN_002076e8(primitive, key, alpha);
            break;
        case 4:
            FUN_00206d00(primitive, key, alpha);
            break;
        case 5:
            FUN_002071f4(primitive, key, alpha);
            break;
        case 6:
            FUN_00207c34(primitive, key, alpha);
            break;
        case 7:
            FUN_00208144(primitive, key, alpha);
            break;
    }
}
#endif
