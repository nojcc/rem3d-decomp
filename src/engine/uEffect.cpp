#include "engine/uEffect.h"

#include <string.h>

#include "engine/MtAllocator.h"
#include "engine/MtPropertyList.h"
#include "engine/cDraw.h"
#include "engine/cParticleGenerator.h"
#include "engine/rEffectList.h"
#include "engine/sEffect.h"
#include "engine/sMain.h"
#include "engine/uModel.h"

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

void uEffect::vf8C() {
    if (unk1F0) {
        cParticleManager* p = unk1F0;
        do {
            cParticleManager* next = p->mpNext;
            delete p;
            p = next;
        } while (p);
        unk1F0 = 0;
    }
    if (unk1F4) {
        for (u32 i = 0; i < mJointNum; i++) {
            unk1F4[i].~Unk1F4();
        }
        DTI.FUN_008048e0()->memFree(unk1F4);
        unk1F4 = 0;
        unk1F8 = 0;
    }
    mGeneratorNum = mGeneratorMoveNum = mJointNum = mJointMoveNum = 0;
    unk1C0 = 0;
    unk118_24 = 0;
    mKillNo = 0;
}

uEffect::~uEffect() {
    vf8C();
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
    for (cParticleManager* p = unk1F0; p; p = p->mpNext) {
        p->unk3C_28 = 0;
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

void uEffect::FUN_006647ec(rEffectList* list, u32 group, u32 material, uEffect* a, s32 b, f32 c) {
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

void uEffect::vfD4(cParticleGenerator*, Unk0029262c*, f32) {
}

bool uEffect::vfD8(cParticleGenerator*, Unk0029262c*) {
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
    if (unk11C && unk11C->getBeFlag() != 2 && unk11C->getBeFlag() != 1) {
        result = false;
        unk11C = 0;
    }
    if (unk1D0 && unk1D0->getBeFlag() != 2 && unk1D0->getBeFlag() != 1) {
        result = false;
        unk1D0 = 0;
    }
    return result;
}

void uEffect::vfB0(cParticleGenerator*, MtColor*, u32, f32*) {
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

void uEffect::vfE4(cParticleGenerator*, Unk0029262c*, Unk0028b260*, Unk002798bc*, f32) {
}

bool uEffect::vfE8(cParticleGenerator*, Unk0029262c*, Unk0028b260*, u32) {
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

void uEffect::vfEC(cParticleGenerator*) {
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
    for (cParticleManager* p = unk1F0; p; p = p->mpNext) {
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

#ifdef NON_MATCHING
// Not matching: the image calls FUN_00661d9c, which the compiler here inlines.
void uEffect::setEffectList(rEffectList* list) {
    vf8C();
    mFlag &= ~0x4000;
    uBaseEffect::setEffectList(list);
    FUN_00661d9c();
    if (!(mFlag & 4)) {
        vf88();
    }
}
#endif

void uEffect::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Coord", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mPos", &mPos, MtProperty::ATTR_200 | MtProperty::ATTR_400));
    list->FUN_002234b8(MtProperty(this, "mAngle", MtProperty::TYPE_VECTOR3, &uEffect::getAngle, &uEffect::FUN_00638ac4,
                                  MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mScale", &mScale, MtProperty::ATTR_200 | MtProperty::ATTR_400));
    list->FUN_002234b8(MtProperty(this, "mQuat", &mQuat, MtProperty::ATTR_200 | MtProperty::ATTR_400));
    list->FUN_002234b8(MtProperty(this, "mOrder", MtProperty::TYPE_U32, &uEffect::getOrder, &uEffect::setOrder));
    list->FUN_002234b8(MtProperty(this, "mParentNo", &mParentNo));
    list->FUN_002234b8(MtProperty(this, "mpParent", MtProperty::TYPE_CLASS_REF, &uEffect::getParent, &uEffect::vf50,
                                  MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Mode", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "SleepMode", MtProperty::TYPE_BOOL, &uEffect::getSleepMode, &uEffect::setSleepMode));
    list->FUN_002234b8(MtProperty(this, "SchedulerMode", MtProperty::TYPE_BOOL, &uEffect::getSchedulerMode,
                                  &uEffect::setSchedulerMode));
    list->FUN_002234b8(
        MtProperty(this, "EventMode", MtProperty::TYPE_BOOL, &uEffect::getEventMode, &uEffect::setEventMode));
    list->FUN_002234b8(MtProperty(this, "TimerControlMode", MtProperty::TYPE_BOOL, &uEffect::getTimerControlMode,
                                  &uEffect::setTimerControlMode));
    list->FUN_002234b8(MtProperty(this, "UGInvalidMode", MtProperty::TYPE_BOOL, &uEffect::getUGInvalidMode,
                                  &uEffect::setUGInvalidMode));
    list->FUN_002234b8(MtProperty(this, "ConstUpdateMode", MtProperty::TYPE_BOOL, &uEffect::getConstUpdateMode,
                                  &uEffect::FUN_00665b04));
    list->FUN_002234b8(
        MtProperty(this, "SeStopMode", MtProperty::TYPE_BOOL, &uEffect::getSeStopMode, &uEffect::setSeStopMode));
    list->FUN_002234b8(MtProperty(this, "TextureOmitMode", MtProperty::TYPE_BOOL, &uEffect::getTextureOmitMode,
                                  &uEffect::setTextureOmitMode));
    list->FUN_002234b8(MtProperty(this, "VBInvalidMode", MtProperty::TYPE_BOOL, &uEffect::getVBInvalidMode,
                                  &uEffect::setVBInvalidMode));
    list->FUN_002234b8(
        MtProperty(this, "NoFogMode", MtProperty::TYPE_BOOL, &uEffect::getNoFogMode, &uEffect::setNoFogMode));
    list->FUN_002234b8(MtProperty(this, "ParentSymmetryMode", MtProperty::TYPE_BOOL, &uEffect::getParentSymmetryMode,
                                  &uEffect::setParentSymmetryMode));
    list->FUN_002234b8(
        MtProperty(this, "JointFixMode", MtProperty::TYPE_BOOL, &uEffect::getJointFixMode, &uEffect::setJointFixMode));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Flag", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "RestartFlag", MtProperty::TYPE_BOOL, &uEffect::getRestartFlag, &uEffect::setRestartFlag));
    list->FUN_002234b8(MtProperty(this, "ChainResetFlag", MtProperty::TYPE_BOOL, &uEffect::getChainResetFlag,
                                  &uEffect::setChainResetFlag));
    list->FUN_002234b8(MtProperty(this, "JointUpdateFlag", MtProperty::TYPE_BOOL, &uEffect::getJointUpdateFlag,
                                  &uEffect::setJointUpdateFlag));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "VFR", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mDeltaTimeCoef", MtProperty::TYPE_F32, &uEffect::getDeltaTimeCoef,
                                  &uEffect::setDeltaTimeCoef));
    list->FUN_002234b8(MtProperty(this, "mDeltaTimeRate", &mDeltaTimeRate, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mTimeInterpolationRate", &mTimeInterpolationRate, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mBaseFps", &mBaseFps, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Control", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "mAxisType", MtProperty::TYPE_U32, &uEffect::getAxisType, &uEffect::setAxisType));
    list->FUN_002234b8(
        MtProperty(this, "mRelationType", MtProperty::TYPE_U32, &uEffect::getRelationType, &uEffect::setRelationType));
    list->FUN_002234b8(MtProperty(this, "mEndType", MtProperty::TYPE_U32, &uEffect::getEndType, &uEffect::setEndType));
    list->FUN_002234b8(MtProperty(this, "mTimer", MtProperty::TYPE_U32, &uEffect::getTimer, &uEffect::setTimer));
    list->FUN_002234b8(MtProperty(this, "mParticleScale", MtProperty::TYPE_F32, &uEffect::getParticleScale,
                                  &uEffect::setParticleScale));
    list->FUN_002234b8(MtProperty(this, "mParticle3DScale", MtProperty::TYPE_VECTOR3, &uEffect::getParticle3DScale,
                                  &uEffect::setParticle3DScale));
    list->FUN_002234b8(
        MtProperty(this, "mLoopFrame", MtProperty::TYPE_U32, &uEffect::getLoopFrame, &uEffect::setLoopFrame));
    list->FUN_002234b8(
        MtProperty(this, "mLifeFrame", MtProperty::TYPE_U32, &uEffect::getLifeFrame, &uEffect::setLifeFrame));
    list->FUN_002234b8(
        MtProperty(this, "mWaitFrame", MtProperty::TYPE_U32, &uEffect::getWaitFrame, &uEffect::setWaitFrame));
    list->FUN_002234b8(MtProperty(this, "mChildLoopFrame", MtProperty::TYPE_U32, &uEffect::getChildLoopFrame,
                                  &uEffect::setChildLoopFrame));
    list->FUN_002234b8(MtProperty(this, "mChildLifeFrame", MtProperty::TYPE_U32, &uEffect::getChildLifeFrame,
                                  &uEffect::setChildLifeFrame));
    list->FUN_002234b8(MtProperty(this, "mChildWaitFrame", MtProperty::TYPE_U32, &uEffect::getChildWaitFrame,
                                  &uEffect::setChildWaitFrame));
    list->FUN_002234b8(MtProperty(this, "mOfs", MtProperty::TYPE_VECTOR3, &uEffect::getOfs, &uEffect::setOfs));
    list->FUN_002234b8(MtProperty(this, "mDir", MtProperty::TYPE_VECTOR3, &uEffect::getDir, &uEffect::setDir));
    list->FUN_002234b8(MtProperty(this, "mKillNo", MtProperty::TYPE_U32, &uEffect::getKillNo, &uEffect::setKillNo));
    list->FUN_002234b8(MtProperty(this, "mExclusionTrait", MtProperty::TYPE_U32, &uEffect::getExclusionTrait,
                                  &uEffect::setExclusionTrait));
    list->FUN_002234b8(MtProperty(this, "mParticleVolume", MtProperty::TYPE_U32, &uEffect::getParticleVolume,
                                  &uEffect::setParticleVolume));
    list->FUN_002234b8(
        MtProperty(this, "mFilterVolume", MtProperty::TYPE_U32, &uEffect::getFilterVolume, &uEffect::setFilterVolume));
    list->FUN_002234b8(MtProperty(this, "mLifeFrameVolume", MtProperty::TYPE_U32, &uEffect::getLifeFrameVolume,
                                  &uEffect::setLifeFrameVolume));
    list->FUN_002234b8(
        MtProperty(this, "mCullingGroup", MtProperty::TYPE_U32, &uEffect::getCullingGroup, &uEffect::setCullingGroup));
    list->FUN_002234b8(MtProperty(this, "mLightPriority", MtProperty::TYPE_U32, &uEffect::getLightPriority,
                                  &uEffect::setLightPriority));
    list->FUN_002234b8(MtProperty(this, "mGravityCoef", &mGravityCoef));
    list->FUN_002234b8(
        MtProperty(this, "mBoundaryType", MtProperty::TYPE_U32, &uEffect::getBoundaryType, &uEffect::setBoundaryType));
    list->FUN_002234b8(
        MtProperty(this, "mTransparency", MtProperty::TYPE_F32, &uEffect::getTransparency, &uEffect::setTransparency));
    list->FUN_002234b8(MtProperty(this, "mDrawDepthBias", &mDrawDepthBias));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "ResourceFlag", MtProperty::TYPE_GROUP, 0));
    list->FUN_002234b8(MtProperty(this, "Group", MtProperty::TYPE_BOOL, &uEffect::FUN_0071ab98, &uEffect::FUN_0066418c,
                                  &uEffect::FUN_0071ab28, &uEffect::FUN_001d13c8));
    list->FUN_002234b8(MtProperty(this, "Material", MtProperty::TYPE_BOOL, &uEffect::FUN_0071ad34,
                                  &uEffect::FUN_00664ce8, &uEffect::FUN_0071ab28, &uEffect::FUN_001d13c8));
    list->FUN_002234b8(MtProperty(this, "mGroupFlag", &mGroupFlag));
    list->FUN_002234b8(MtProperty(this, "mMaterialFlag", &mMaterialFlag));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Resource", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpEffectList", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uEffect::getEffectList),
                                  reinterpret_cast<MtProperty::SetResource>(&uEffect::setEffectList)));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Command", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Finish", reinterpret_cast<MtProperty::Func>(&uEffect::vf68),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "Restart", reinterpret_cast<MtProperty::Func>(&uEffect::vf6C),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "Clear", reinterpret_cast<MtProperty::Func>(&uEffect::vf70),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "KeepHoldOff", reinterpret_cast<MtProperty::Func>(&uEffect::vf74),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Generator", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mGeneratorNum", MtProperty::TYPE_U32, &uEffect::getGeneratorNum,
                                  &uEffect::FUN_001d13c8, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mGeneratorMoveNum", MtProperty::TYPE_U32, &uEffect::getGeneratorMoveNum,
                                  &uEffect::FUN_001d13c8, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mJointNum", MtProperty::TYPE_U32, &uEffect::getJointNum,
                                  &uEffect::FUN_001d13c8, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mJointMoveNum", MtProperty::TYPE_U32, &uEffect::getJointMoveNum,
                                  &uEffect::FUN_001d13c8, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mGeneratorBuffSize", MtProperty::TYPE_U32, &uEffect::getGeneratorBuffSize,
                                  &uEffect::FUN_001d13c8, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
}

#ifdef NON_MATCHING
// Not matching: the exclusion trait is loaded before the record of the list, in other registers (13 words).
bool uEffect::vf94(u32 no) {
    const rEffectList::Unk6C& record = mpEffectList->unk6C[no];
    if ((sEffect::mpInstance->mExclusionTrait | mExclusionTrait) & record.unk04) {
        return false;
    }
    const u32* flags = mpEffectList->getFlags(no);
    if (flags && (mGroupFlag & flags[0]) && (mMaterialFlag & flags[1])) {
        return true;
    }
    return false;
}
#endif

#ifdef NON_MATCHING
// 109 of 135 words differ: the effect and the joint or generator are in each other's registers, and the address of
// DAT_008edab0 and the zero stored after the joints are not kept in registers over the loop.
bool uEffect::vf88() {
    vf78();
    if (!mpEffectList) {
        mFlag |= 0x4000000;
        return false;
    }
    if (!mpEffectList->unk70_0) {
        mFlag |= 0x4000000;
        return false;
    }
    if (!FUN_00665858() || !FUN_006649a0()) {
        vf8C();
        return false;
    }
    for (u32 i = 0; i < mJointNum; i++) {
        Unk1F4* joint = &unk1F4[i];
        if (!joint->FUN_001eb460()) {
            vf8C();
            return false;
        }
        mGeneratorBuffSize += joint->unk120;
        joint->FUN_001eb538();
        joint->FUN_001ec1f4();
        vfA0(joint);
        joint->unkC0 = MtVector3(joint->unk00.v[3]);
        joint->unkD0 = DAT_008edab0;
        joint->unk114 = joint->unk110_16;
    }
    unk1C0 = 0;
    for (cParticleManager* generator = unk1F0; generator; generator = generator->mpNext) {
        generator->FUN_0025d100();
        generator->vf20();
        generator->vf24();
        if (!generator->vf3C()) {
            vf8C();
            return false;
        }
        mGeneratorBuffSize += generator->unk8C;
        mDrawMode |= generator->unk40_0;
    }
    FUN_00665b1c();
    unk118_24 = 1;
    return true;
}
#endif

bool uEffect::FUN_006649a0() {
    if (mFlag & 0x80000) {
        u32 size = sizeof(Unk1F4);
        unk1F4 = static_cast<Unk1F4*>(DTI.FUN_008048e0()->memAlloc(size, 16));
        if (!unk1F4) {
            mJointNum = mJointMoveNum = 0;
            mGeneratorBuffSize = 0;
            mFlag |= 0x2000000;
            return false;
        }
        memset(unk1F4, 0, size);
        mGeneratorBuffSize = size;
        mJointNum = mJointMoveNum = 1;
        unk1F4->FUN_001eb608(this);
        unk1F0->setJointNo(0);
        unk1F0->setJoint(unk1F4);
    } else {
        u32 num = mpEffectList->unk70_16;
        u32 mapSize = num * sizeof(s32);
        s32* map =
            static_cast<s32*>(sEffect::getInstance()->FUN_0065e38c(sMain::getInstance()->FUN_00608c80(), mapSize));
        if (!map) {
            mFlag |= 0x4000000;
            return false;
        }
        u32 drawSize = 0;
        if (unk1D0) {
            drawSize = cParticleGenerator::FUN_00288fb8(mpEffectList->unk78_4) + 0x60;
        }
        u32 filled = 0;
        while (filled < num) {
            map[filled++] = -1;
        }
        u32 startSize = 0;
        u32 jointNum = 0;
        for (cParticleManager* generator = unk1F0; generator; generator = generator->mpNext) {
            u32 no = generator->unk18_16;
            if (map[no] == -1) {
                map[no] = jointNum++;
            }
            generator->unk18_0 = map[no];
            startSize += generator->unk1C;
        }
        u32 jointSize = jointNum * sizeof(Unk1F4);
        u32 size = jointSize + startSize;
        u32 total = size + drawSize;
        u8* buffer = static_cast<u8*>(DTI.FUN_008048e0()->memAlloc(total, 16));
        if (!buffer) {
            mJointNum = mJointMoveNum = 0;
            mGeneratorBuffSize = 0;
            mFlag |= 0x2000000;
            return false;
        }
        memset(buffer, 0, total);
        mGeneratorBuffSize = total;
        unk1F4 = reinterpret_cast<Unk1F4*>(buffer);
        mJointNum = mJointMoveNum = jointNum;
        for (u32 i = 0; i < num; i++) {
            s32 no = map[i];
            if (no != -1) {
                unk1F4[no].FUN_001eb660(this, i, no);
            }
        }
        u8* start = buffer + jointSize;
        for (cParticleManager* generator = unk1F0; generator; generator = generator->mpNext) {
            generator->unk14 = &unk1F4[generator->unk18_0];
            u32 bytes = generator->unk1C;
            if (bytes) {
                generator->vf1C(start);
                start += bytes;
            }
        }
        unk1F8 = drawSize ? buffer + size : 0;
    }
    return true;
}

void uEffect::vf98() {
    unk1F4->unkD0 = DAT_008edab0;
    unk1F0->vf30();
}

void uEffect::vf9C() {
    for (u32 i = 0; i < mJointNum; i++) {
        unk1F4[i].setUnkD0(DAT_008edab0);
    }
    for (cParticleManager* p = unk1F0; p; p = p->mpNext) {
        p->vf30();
    }
}

void uEffect::FUN_006674cc(rEffectList* list, u32 group, u32 material, const MtQuaternion& quat, uCoord* parent,
                           s32 parentNo, const MtVector3& ofs, u32 order) {
    FUN_001d18d8(quat, parent, parentNo, ofs, order);
    FUN_006647c4(list, group, material);
    mAxisType = 6;
}

void uEffect::FUN_00667550(rEffectList* list, u32 group, u32 material, const MtQuaternion& quat, const MtVector3& pos,
                           u32 order) {
    FUN_001d0e08(quat, pos, order);
    FUN_006647c4(list, group, material);
    mAxisType = 6;
}

void uEffect::FUN_006675b8(rEffectList* list, u32 group, u32 material, const MtMatrix& mat, const MtVector3& ofs,
                           u32 order) {
    FUN_001d1044(mat, ofs, order);
    FUN_006647c4(list, group, material);
    mAxisType = 6;
}

void uEffect::FUN_00667620(rEffectList* list, u32 group, u32 material, const MtVector3& dir, uCoord* parent,
                           s32 parentNo, const MtVector3& ofs, u32 order, u32 axisType) {
    FUN_001d1800(dir, parent, parentNo, ofs, order, axisType);
    FUN_006647c4(list, group, material);
}

void uEffect::FUN_006676a0(rEffectList* list, u32 group, u32 material, const MtVector3& dir, const MtVector3& pos,
                           u32 order, u32 axisType) {
    FUN_001d3e14(dir, pos, order, axisType);
    FUN_006647c4(list, group, material);
}

#ifdef NON_MATCHING
// Not matching: the image calls FUN_00661d9c, which the compiler here inlines.
void uEffect::vf6C() {
    for (u32 i = 0; i < mJointNum; i++) {
        Unk1F4& joint = unk1F4[i];
        joint.unk10C_0 = 1;
        joint.unk110_0 = 0;
        joint.unk114 = joint.unk110_16;
    }
    mJointMoveNum = mJointNum;
    for (cParticleManager* p = unk1F0; p; p = p->mpNext) {
        p->vf28();
    }
    mGeneratorMoveNum = mGeneratorNum;
    FUN_00661d9c();
    vf78();
}
#endif

void uEffect::vf40(uCoord* parent, s32 no) {
    vf50(parent);
    mParentNo = no;
}

void uEffect::vf50(uCoord* parent) {
    if (parent) {
        mpParent = parent;
        bool model = parent->getDTI()->isKindOf(uModel::DTI);
        if (model) {
            unk118_26 = 1;
        } else {
            unk118_26 = 0;
        }
    } else {
        mpParent = 0;
        unk118_26 = 0;
    }
    FUN_00665b1c();
    unk118_25 = 0;
}

void uEffect::vf20() {
    if (!unk118_24) {
        if (!vf90()) {
            FUN_001d3424();
            return;
        }
        if (!mpEffectList) {
            return;
        }
        if (!vf88()) {
            FUN_001d3424();
            return;
        }
    }
    if (mKillNo) {
        u32 no = mKillNo;
        if (sEffect::mpInstance->mKillNoMin <= no && no <= sEffect::mpInstance->mKillNoMax) {
            FUN_001d3424();
        }
    }
}

void uEffect::vf28() {
    if (!unk118_24 && !vf90()) {
        FUN_001d3424();
        return;
    }
    if (mFlag & 0x80000) {
        unk1D8 = 0;
    } else if (unk1D0) {
        if (unk1D0->getBeFlag() != 2 && unk1D0->getBeFlag() != 1) {
            vf3C();
        } else if (unk1D0->unk1D4 == unk1D4 && unk1D0->mGeneratorNum) {
            unk1D0->unk1D8++;
        } else {
            vf3C();
        }
    }
}

void uEffect::FUN_00665b04(bool mode) {
    if (mode) {
        mFlag |= 0x40000;
    } else {
        mFlag &= ~0x40000;
    }
    FUN_00665b1c();
}

// Sets the mode bit of each joint.
void uEffect::FUN_00665b1c() {
    if (!mJointNum) {
        return;
    }
    if (mFlag & 0x40000) {
        for (u32 i = 0; i < mJointNum; i++) {
            Unk1F4* joint = &unk1F4[i];
            joint->unk110_7 = 1;
        }
    } else {
        for (u32 i = 0; i < mJointNum; i++) {
            Unk1F4* joint = &unk1F4[i];
            if (!joint->unk10C_1 && !joint->unk10C_4) {
                if (!(joint->unk104->unk04 & 8) || (!mpParent && !unk1D0)) {
                    joint->unk110_7 = 0;
                    continue;
                }
            }
            joint->unk110_7 = 1;
        }
    }
}

void uEffect::FUN_00661d9c() {
    mFlag |= 0x8000;
    unk204_0 = 0;
    if (mpEffectList) {
        const rEffectList::Header* header = mpEffectList->getHeader();
        if (header) {
            if (header->unk00_3) {
                mFlag |= 0x4000;
            }
            const rEffectList::Unk48* data = header->getUnk48();
            if (data && mpEffectList->unk7C) {
                unk204_0 = data->unk48_8;
                unk204_16 = data->unk48_16;
            }
        }
    }
}

void uEffect::FUN_00664980(const uEffect* source) {
    u32 level = source->unk1BB;
    unk1BB = level + 1;
}

const MtMatrix& uEffect::vf4C(s32 no) const {
    if (no >= 0 && no < mGeneratorNum) {
        for (const cParticleManager* p = unk1F0; p; p = p->mpNext) {
            s32 number = p->unk10_0;
            if (no == number) {
                return p->unk14->unk00;
            }
        }
    }
    return unkB0;
}

bool uEffect::FUN_0071acf0() const {
    return unk1BB < sEffect::mpInstance->mChildUnitLevel;
}

inline const MtMatrix& uEffect::getParentMatrix(s32 no, bool mirror) const {
    uCoord* coord = mpParent;
    if (!coord || no < 0) {
        return unk120;
    }
    if (unk118_26 && getParentSymmetryMode() && mirror) {
        const uModel* model = static_cast<const uModel*>(coord);
        const uModel::Joint* joint = model->getJoint(no);
        if (joint) {
            u32 symmetry = joint->getSymmetry();
            if (symmetry != 255) {
                const uModel::Joint& other = model->unk25C[symmetry];
                return other.unk08;
            }
        }
    }
    return coord->vf4C(no);
}

const MtMatrix& uEffect::vfA4(s32 no, bool mirror) const {
    return getParentMatrix(no, mirror);
}

const MtMatrix& uEffect::vfA8(s32 no, bool mirror) const {
    return getParentMatrix(no, mirror);
}

bool uEffect::vf30(MtSphere* sphere) {
    sphere->set(mPos, unk200);
    return true;
}

void uEffect::FUN_0066483c() {
    for (u32 i = 0; i < mJointNum; i++) {
        Unk1F4* joint = &unk1F4[i];
        if (joint->unk10C_0 && joint->unk110_7) {
            MtVector3 offset = MtVector3(joint->unk00.v[3]) - joint->unkD0;
            if (!unk118_25 && ((mFlag & 0x8000) || !(mFlag & 0x4000))) {
                vfA0(joint);
            }
            joint->unkD0 = MtVector3(joint->unk00.v[3]) - offset;
        }
    }
}

#ifdef NON_MATCHING
// 3 of 89 words differ: the generator's views are cut out of their word before the drawing's are loaded, and here
// after.
void uEffect::vf2C(cDraw* context) {
    if (!mpEffectList || getSleepMode() || (mFlag & 0x80000)) {
        return;
    }
    uEffect* parent = unk1D0;
    if (parent && (parent->getBeFlag() == 2 || parent->getBeFlag() == 1) && parent->unk1D4 == unk1D4 &&
        parent->mGeneratorNum && !parent->isDrawOn()) {
        return;
    }
    if (FUN_006be944(context)) {
        return;
    }
    s32 alpha = static_cast<s32>(mTransparency.get(context->mState.unkB4_1) * 256.0f);
    if (!alpha) {
        return;
    }
    void* buffer = 0;
    if (unk1C0) {
        buffer = sEffect::getInstance()->FUN_0065e38c(context->unk48, unk1C0);
    }
    for (cParticleManager* generator = unk1F0; generator; generator = generator->mpNext) {
        if (generator->unk0C & 2) {
            u32 views = generator->unk40_0;
            if (views & context->mState.unkB4_16) {
                generator->vf54(context, alpha, buffer);
            }
        }
    }
}
#endif

#ifdef NON_MATCHING
static inline MtVector3 axisDirection(u32 axis) {
    switch (axis) {
        case 0:
            return DAT_008edae0;
        case 1:
            return MtVector3(-1.0f, 0.0f, 0.0f);
        case 2:
            return DAT_008edaf0;
        case 3:
            return MtVector3(0.0f, -1.0f, 0.0f);
        case 4:
        case 6:
            return DAT_008edb00;
        case 5:
            return MtVector3(0.0f, 0.0f, -1.0f);
        default:
            return DAT_008edab0;
    }
}

// 11 of 82 words differ. The choice of the axis is the original's; in the turn that follows it, the loads are
// ordered differently and one more register is used.
MtVector3 uEffect::FUN_006672cc(const MtVector3& angles, u32 order, u32 axis) {
    MtMatrix matrix;
    matrix.FUN_001248d0(angles, order);
    MtVector3 direction = axisDirection(axis);
    return rotate(direction, matrix);
}
#endif
