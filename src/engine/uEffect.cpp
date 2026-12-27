#include "engine/uEffect.h"

#include "engine/rEffectList.h"
#include "engine/sEffect.h"

MtObject* uEffect::MyDTI::newInstance() const {
    return new uEffect;
}

uEffect::uEffect() {
    mFlag = 0x100001;
    mParticle3DScale = DAT_008edac0;
    mParticleScale = 1.0f;
    unk1B4 = 0;
    mLifeFrame = 0;
    mWaitFrame = 0;
    mLightPriority = 0;
    unk1BB = 0;
    mGravityCoef = 1.0f;
    unk1C4 = -1;
    unk1C0 = 0;
    mMaterialFlag = 0xffffffff;
    mGroupFlag = 0xffffffff;
    unk1D0 = 0;
    unk1D4 = 0;
    unk1D8 = 0;
    mChildLoopFrame = 1;
    mChildLifeFrame = 0;
    mChildWaitFrame = 0;
    mGeneratorNum = 0;
    mGeneratorMoveNum = 0;
    mJointNum = 0;
    mJointMoveNum = 0;
    mGeneratorBuffSize = 0;
    unk1F0 = 0;
    unk1F4 = 0;
    unk1F8 = 0;
    unk1FC = 0.0f;
    unk1E8 = sEffect::mpInstance->FUN_0065f97c();
    unk200 = 50.0f;
    unk204_0 = 0;
    mDrawDepthBias = 0;
    unk20C = 0;
    unk20E = 0;
}

uEffect::~uEffect() {
    if (unk1F0) {
        Unk1F0* p = unk1F0;
        do {
            Unk1F0* next = p->mpNext;
            delete p;
            p = next;
        } while (p);
        unk1F0 = 0;
    }
    if (unk1F4) {
        for (u32 i = 0; i < mJointNum; i++) {
            unk1F4[i].~Unk1F4();
        }
        DTI.getAllocator()->memFree(unk1F4);
        unk1F4 = 0;
        unk1F8 = 0;
    }
    mGeneratorNum = mGeneratorMoveNum = mJointNum = mJointMoveNum = 0;
    unk1C0 = 0;
    unk118_24 = 0;
    mKillNo = 0;
}

uEffect* uEffect::vf84() {
    return new uEffect;
}

void uEffect::setLifeFrame(u32 frame) {
    if (mLifeFrame != frame) {
        mLifeFrame = unk1B4 = frame;
    }
}

void uEffect::setWaitFrame(u32 frame) {
    mWaitFrame = frame;
}

#ifdef NON_MATCHING
// Not matching: the second flag word of each link is read into r2 and not r1 (3 words).
void uEffect::vf74() {
    if (unk204_0 == 2) {
        FUN_006641c8(true);
    }
    for (Unk1F0* p = unk1F0; p; p = p->mpNext) {
        p->unk3C &= ~0x10000000;
        p->unk0C |= 0x40000000;
    }
}
#endif

void uEffect::setSeStopMode(bool mode) {
    if (mode) {
        mFlag |= 0x400000;
    } else {
        mFlag &= ~0x400000;
    }
}

void uEffect::vfAC() {
}

void uEffect::FUN_0066418c(bool on, u32 no) {
    if (on) {
        mGroupFlag |= 1 << (no & 31);
    } else {
        mGroupFlag &= ~(1 << (no & 31));
    }
}

void uEffect::setJointFixMode(bool mode) {
    if (mode) {
        mFlag |= 0x4000;
    } else {
        mFlag &= ~0x4000;
    }
}

void uEffect::setLightPriority(u32 priority) {
    mLightPriority = priority;
}

void uEffect::setParticleScale(f32 scale) {
    mParticleScale = scale;
}

void uEffect::FUN_006647c4(rEffectList* list, u32 group, u32 material) {
    mGroupFlag = group;
    mMaterialFlag = material;
    unk1D0 = 0;
    unk1C4 = -1;
    unk1BB = 0;
    setEffectList(list);
}

void uEffect::FUN_006647ec(rEffectList* list, u32 group, u32 material, cUnit* a, s32 b, f32 c) {
    mGroupFlag = group;
    mMaterialFlag = material;
    unk1D0 = a;
    unk1C4 = b;
    unk1FC = c;
    unk1BB = 0;
    setEffectList(list);
}

void uEffect::setUGInvalidMode(bool mode) {
    if (mode) {
        mFlag |= 0x20000;
    } else {
        mFlag &= ~0x20000;
    }
}

void uEffect::setChainResetFlag(bool flag) {
    if (flag) {
        mFlag |= 0x10000;
    } else {
        mFlag &= ~0x10000;
    }
}

void uEffect::setChildLifeFrame(u32 frame) {
    mChildLifeFrame = frame;
}

void uEffect::setChildLoopFrame(u32 frame) {
    mChildLoopFrame = frame;
}

void uEffect::setChildWaitFrame(u32 frame) {
    mChildWaitFrame = frame;
}

MtVector4 uEffect::vfB8(u32 a, u32 b, const MtVector4& value) {
    return value;
}

MtVector3 uEffect::vfBC(u32 a, u32 b, const MtVector3& value) {
    return value;
}

void uEffect::vfD4() {
}

bool uEffect::vfD8() {
    return false;
}

void uEffect::setJointUpdateFlag(bool flag) {
    if (flag) {
        mFlag |= 0x8000;
    } else {
        mFlag &= ~0x8000;
    }
}

void uEffect::FUN_00664ce8(bool on, u32 no) {
    if (on) {
        mMaterialFlag |= 1 << (no & 31);
    } else {
        mMaterialFlag &= ~(1 << (no & 31));
    }
}

void uEffect::setParticle3DScale(const MtVector3& scale) {
    mParticle3DScale = scale;
}

bool uEffect::vf90() {
    bool result = true;
    if (mpParent && mpParent->getBeFlag() != 2 && mpParent->getBeFlag() != 1) {
        result = false;
        mpParent = 0;
    }
    cUnit* unit = static_cast<cUnit*>(unk11C);
    if (unit && unit->getBeFlag() != 2 && unit->getBeFlag() != 1) {
        result = false;
        unk11C = 0;
    }
    if (unk1D0 && unk1D0->getBeFlag() != 2 && unk1D0->getBeFlag() != 1) {
        result = false;
        unk1D0 = 0;
    }
    return result;
}

void uEffect::vfB0() {
}

void uEffect::setParentSymmetryMode(bool mode) {
    if (mode) {
        mFlag |= 0x800000;
    } else {
        mFlag &= ~0x800000;
    }
}

void uEffect::vfF0() {
}

void uEffect::vfE4() {
}

bool uEffect::vfE8() {
    return true;
}

bool uEffect::vfD0(u32 mode, const MtVector3& step, MtVector3& pos, f32 scale) {
    if (mode == 1) {
        pos = pos + step * scale;
    }
    return false;
}

void uEffect::vfB4() {
}

void uEffect::vfEC() {
}

void uEffect::vfDC() {
}

void uEffect::vfE0() {
}

void uEffect::vf70() {
    vf8C();
    uBaseEffect::vf70();
    unk1C4 = -1;
    mMaterialFlag = 0xffffffff;
    mGroupFlag = 0xffffffff;
    unk1BB = 0;
}

void uEffect::vf78() {
    uBaseEffect::vf78();
    mFlag |= 0x100000;
    unk1B4 = mLifeFrame;
}

void uEffect::vf68() {
    if (unk204_0 == 1) {
        FUN_006641c8(true);
    }
    for (Unk1F0* p = unk1F0; p; p = p->mpNext) {
        p->vf2C(1);
    }
}

u32 uEffect::getJointNum() const {
    return mJointNum;
}

u32 uEffect::getLifeFrame() const {
    return mLifeFrame;
}

u32 uEffect::getWaitFrame() const {
    return mWaitFrame;
}

u32 uEffect::FUN_0071ab28() const {
    return 32;
}

bool uEffect::getSeStopMode() const {
    return (mFlag & 0x400000) != 0;
}

u32 uEffect::getGeneratorNum() const {
    return mGeneratorNum;
}

bool uEffect::FUN_0071ab98(u32 no) const {
    return (mGroupFlag & (1 << (no & 31))) != 0;
}

bool uEffect::getJointFixMode() const {
    return (mFlag & 0x4000) != 0;
}

u32 uEffect::getJointMoveNum() const {
    return mJointMoveNum;
}

u32 uEffect::getLightPriority() const {
    return mLightPriority;
}

f32 uEffect::getParticleScale() const {
    return mParticleScale;
}

bool uEffect::getUGInvalidMode() const {
    return (mFlag & 0x20000) != 0;
}

bool uEffect::getChainResetFlag() const {
    return (mFlag & 0x10000) != 0;
}

u32 uEffect::getChildLifeFrame() const {
    return mChildLifeFrame;
}

u32 uEffect::getChildLoopFrame() const {
    return mChildLoopFrame;
}

u32 uEffect::getChildWaitFrame() const {
    return mChildWaitFrame;
}

bool uEffect::getConstUpdateMode() const {
    return (mFlag & 0x40000) != 0;
}

bool uEffect::getJointUpdateFlag() const {
    return (mFlag & 0x8000) != 0;
}

bool uEffect::FUN_0071ad34(u32 no) const {
    return (mMaterialFlag & (1 << (no & 31))) != 0;
}

MtVector3 uEffect::getParticle3DScale() const {
    return mParticle3DScale;
}

u32 uEffect::getGeneratorMoveNum() const {
    return mGeneratorMoveNum;
}

u32 uEffect::getGeneratorBuffSize() const {
    return mGeneratorBuffSize;
}

bool uEffect::getParentSymmetryMode() const {
    return (mFlag & 0x800000) != 0;
}

u32 uEffect::vfC4() const {
    return getDrawView();
}

bool uEffect::vfC8() const {
    return false;
}

u32 uEffect::vfC0() const {
    return getDrawView();
}

bool uEffect::vfCC() const {
    return false;
}
