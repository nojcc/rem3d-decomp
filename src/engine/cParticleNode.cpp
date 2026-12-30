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

void cParticleNode::vf54(cDraw* context, u32 a, u32 b) {
    if (unk1F0_16 && isRunning() && unk1FC != 0.0f && unk1F4 != 0.0f && !FUN_006c9868(context)) {
        FUN_002057cc(context, rateOf256ths(a));
    }
}
