#include "engine/cParticleNode.h"
#include "engine/uEffect.h"

cParticleNode::MyDTI cParticleNode::DTI("cParticleNode", dtiOf<cParticleManager>(), sizeof(cParticleNode));

cParticleNode::cParticleNode(u32 type) {
    unk1E8 = 0;
    unk1EC = 0;
    unk3C_29 |= 1;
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
