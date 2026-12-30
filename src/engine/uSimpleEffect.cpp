#include "engine/uSimpleEffect.h"

#include "engine/rVertices.h"
#include "engine/sEffect.h"

MT_NEW_INSTANCE(uSimpleEffect)

uSimpleEffect::~uSimpleEffect() {
    deleteParticles();
    releaseResource(mpVertices);
}

void uSimpleEffect::vf68() {
}

void uSimpleEffect::vf74() {
}

u32 uSimpleEffect::getListNo() const {
    return mListNo;
}

bool uSimpleEffect::getOfsInvalidMode() const {
    return mOfsInvalidMode;
}

void uSimpleEffect::setOfsInvalidMode(bool mode) {
    if (mode) {
        mOfsInvalidMode = 1;
    } else {
        mOfsInvalidMode = 0;
    }
}

rVertices* uSimpleEffect::getVertices() {
    return mpVertices;
}

void uSimpleEffect::setEffectList(rEffectList* list) {
    reset();
    uBaseEffect::setEffectList(list);
    if (mpEffectList) {
        FUN_00219548();
    }
    if (mParticleNum) {
        unk1C4_28 = 1;
    }
}

void uSimpleEffect::FUN_0021bae4(Particle* particle) {
    const rEffectList::ParticleParam2* param = static_cast<const rEffectList::ParticleParam2*>(unk1B8);
    random3(particle, param, 0);
    f32 size = random(param->unk28);
    particle->unk60 = random(param->unk1C0) * size;
    particle->unk64 = random(param->unk1C8) * size;
}

void uSimpleEffect::FUN_0021d400(Particle* particle) {
    const rEffectList::ParticleParam20* param = static_cast<const rEffectList::ParticleParam20*>(unk1B8);
    MtVector2 scale = param->unk1A0;
    particle->unk50[2] = random(param->unk170);
    f32 size = random(param->unk28);
    particle->unk60 = random(param->unk180) * size;
    particle->unk64 = random(param->unk190) * size;
    particle->unk50[0] = particle->unk60 * scale.x;
    particle->unk50[1] = particle->unk64 * scale.y;
}

void uSimpleEffect::vf20() {
    if (unk118_24) {
        if (mKillNo) {
            u32 no = mKillNo;
            if (sEffect::mpInstance->mKillNoMin <= no && no <= sEffect::mpInstance->mKillNoMax) {
                FUN_001d3424();
                return;
            }
        }
        if (unk1C4_28) {
            mParticleNum = 0;
            for (Particle* particle = mpParticle; particle; particle = particle->mpNext, mParticleNum++) {
                FUN_00219678(particle);
            }
            mParticleBuffSize = mParticleNum * sizeof(Particle);
            unk1C4_28 = 0;
        }
        if (!getSleepMode()) {
            vf7C();
            if (mFlag & 1) {
                mFlag &= ~1;
                unk110_0 = static_cast<u32>(mTimeInterpolationRate) + mLoopFrame - 1;
            } else {
                mTimeInterpolationRate += mDeltaTimeRate;
                unk110_0 = static_cast<u32>(mTimeInterpolationRate);
            }
            mTimeInterpolationRate = MtFmod(mTimeInterpolationRate, 1.0f);
            unk108 = static_cast<s32>(mTimeInterpolationRate * 256.0f);
            unk1C8 = getDeltaTime() * (mBaseFps / sEffect::mpInstance->FUN_0065f954()) * mDeltaTimeCoef;
            for (Particle* particle = mpParticle; particle; particle = particle->mpNext) {
                if (particle->isAlive()) {
                    vf84(particle);
                }
            }
            if (!(mFlag & 0x40)) {
                mTimer += unk110_0;
            }
        }
    }
}

void uSimpleEffect::setListNo(u32 no) {
    if (mListNo != no) {
        u32 max = 0;
        if (mpEffectList && mpEffectList->unk70_0) {
            max = mpEffectList->unk70_0 - 1;
        }
        if (no <= max) {
            mListNo = no;
        } else {
            mListNo = mListNo ? 0 : max;
        }
        if (mpEffectList) {
            FUN_00219548();
        }
        if (mParticleNum) {
            unk1C4_28 = 1;
        }
    }
}
