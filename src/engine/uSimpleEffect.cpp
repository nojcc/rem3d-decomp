#include "engine/uSimpleEffect.h"

#include "engine/rVertices.h"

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
