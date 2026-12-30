#include "engine/uBaseEffect.h"

#include "engine/MtSphere.h"
#include "engine/rEffectList.h"
#include "engine/sCamera.h"
#include "engine/sEffect.h"
#include "engine/sMain.h"
#include "engine/uCamera.h"

MtObject* uBaseEffect::MyDTI::newInstance() const {
    return 0;
}

#ifdef NON_MATCHING
// 35 of 143 words differ: parts of the turn, the place and the scale are in other registers, and the scale is read
// later.
void uBaseEffect::FUN_001d0e08(const MtQuaternion& quat, const MtVector3& pos, u32 order) {
    mQuat = quat;
    vf50(0);
    mParentNo = -1;
    mOfs = DAT_008edab0;
    mPos = pos;
    quatToMatrix(mQuat, unk120);
    unk120.v[3] = MtVector4(mPos.x, mPos.y, mPos.z, 1.0f);
    unkB0.v[0] = MtVector4(unk120.v[0].x * mScale.x, unk120.v[0].y * mScale.x, unk120.v[0].z * mScale.x,
                           unk120.v[0].w * mScale.x);
    unkB0.v[1] = MtVector4(unk120.v[1].x * mScale.y, unk120.v[1].y * mScale.y, unk120.v[1].z * mScale.y,
                           unk120.v[1].w * mScale.y);
    unkB0.v[2] = MtVector4(unk120.v[2].x * mScale.z, unk120.v[2].y * mScale.z, unk120.v[2].z * mScale.z,
                           unk120.v[2].w * mScale.z);
    unkB0.v[3] = unk120.v[3];
    mOrder = order;
}
#endif

#ifdef NON_MATCHING
// 46 words are off, all in the last step: mOfs is moved by the same products and sums as the image's, taken in
// another order.
void uBaseEffect::FUN_001d1044(const MtMatrix& mat, const MtVector3& ofs, u32 order) {
    unkB0 = unk120 = mat;
    mOfs = ofs;
    matrixToQuat(mQuat, unkB0);
    mPos = transform(unkB0, mOfs);
    mOrder = order;
}
#endif

void uBaseEffect::setEndType(u32 type) {
    mEndType = type;
}

void uBaseEffect::setAxisType(u32 type) {
    mAxisType = type;
    if (mAxisType != 6) {
        setDir(mDir);
    }
}

void uBaseEffect::FUN_001d13c8(u32 value) {
}

u32 uBaseEffect::FUN_001d13cc(u32 flags, u32* no) {
    u32 result = flags;
    if (flags & 0x800) {
        if (DAT_008b6588[++*no & 0xfff] & 1) {
            result |= 0x200;
        }
    }
    if (result & 0x400) {
        if (DAT_008b6588[++*no & 0xfff] & 1) {
            result |= 0x100;
        }
    }
    return result;
}

void uBaseEffect::setEventMode(bool mode) {
    if (mode) {
        mFlag |= 8;
    } else {
        mFlag &= ~8;
    }
}

void uBaseEffect::setLoopFrame(u32 frame) {
    if (frame - 1 < 600) {
        mLoopFrame = frame;
    }
}

void uBaseEffect::setNoFogMode(bool mode) {
    if (mode) {
        mFlag |= 0x200;
    } else {
        mFlag &= ~0x200;
    }
}

void uBaseEffect::setSleepMode(bool mode) {
    if (mode) {
        mFlag |= 2;
    } else {
        mFlag &= ~2;
    }
}

bool uBaseEffect::vf80() {
    return true;
}

void uBaseEffect::vf74() {
}

rEffectList* uBaseEffect::getEffectList() {
    return mpEffectList;
}

#ifdef NON_MATCHING
// Not matching: the compiler here reads the unit's word before the header's for the draw view, and loads the
// address of sMain's pointer before it stores the flags (9 words).
void uBaseEffect::setEffectList(rEffectList* list) {
    releaseResource(mpEffectList);
    mpEffectList = list;
    unk118_27 = 0;
    if (mpEffectList) {
        const rEffectList::Header* header = mpEffectList->getHeader();
        if (header) {
            if (header->unk00_0) {
                mDrawView = header->mDrawView;
            }
            if (header->unk00_1) {
                setBoundaryType(header->mBoundaryType);
            }
            if (header->unk04_20) {
                unk118_27 = 1;
            }
        }
        mpEffectList->FUN_00697924();
        mBaseFps = mpEffectList->mBaseFps;
        mDrawMode = 0;
    } else {
        mFlag |= 0x4000000;
        mBaseFps = sMain::mpInstance->mFps;
    }
}
#endif

void uBaseEffect::setRestartFlag(bool flag) {
    if (flag) {
        mFlag |= 0x10;
    } else {
        mFlag &= ~0x10;
    }
}

void uBaseEffect::setBoundaryType(u32 type) {
    mBoundaryType = type;
}

void uBaseEffect::setCullingGroup(u32 group) {
    mCullingGroup = group;
}

void uBaseEffect::FUN_001d1800(const MtVector3& dir, uCoord* parent, s32 parentNo, const MtVector3& ofs, u32 order,
                               u32 axisType) {
    FUN_001d18d8(DAT_008edca0, parent, parentNo, ofs, order);
    mAxisType = axisType;
    setDir(dir);
}

void uBaseEffect::vf50(uCoord* parent) {
    mpParent = parent;
    unk118_25 = 0;
}

void uBaseEffect::setFilterVolume(u32 volume) {
    mFilterVolume = volume;
}

void uBaseEffect::setRelationType(u32 type) {
    mRelationType = type;
}

void uBaseEffect::setTransparency(f32 transparency) {
    mTransparency.fill(transparency);
}

void uBaseEffect::setDeltaTimeCoef(f32 coef) {
    mDeltaTimeCoef = coef;
}

void uBaseEffect::setSchedulerMode(bool mode) {
    if (mode) {
        mFlag |= 4;
    } else {
        mFlag &= ~4;
    }
}

void uBaseEffect::setVBInvalidMode(bool mode) {
    if (mode) {
        mFlag |= 0x100;
    } else {
        mFlag &= ~0x100;
    }
}

void uBaseEffect::setExclusionTrait(u32 trait) {
    mExclusionTrait = trait;
}

#ifdef NON_MATCHING
// Not matching: the compiler here keeps the word and the limit in each other's registers (10 words).
void uBaseEffect::setParticleVolume(u32 volume) {
    if (volume == 3) {
        mParticleVolume = 3;
    } else {
        u32 max = sEffect::mpInstance->mEffectVolume;
        if (max < volume) {
            volume = max;
        }
        mParticleVolume = volume;
    }
}
#endif

void uBaseEffect::setLifeFrameVolume(u32 volume) {
    mLifeFrameVolume = volume;
}

void uBaseEffect::setTextureOmitMode(bool mode) {
    if (mode) {
        mFlag |= 0x80;
    } else {
        mFlag &= ~0x80;
    }
}

void uBaseEffect::setTimerControlMode(bool mode) {
    if (mode) {
        mFlag |= 0x40;
    } else {
        mFlag &= ~0x40;
    }
}

void uBaseEffect::vf7C() {
    f32 time = mDeltaTime;
    f32 rate = mBaseFps / sEffect::mpInstance->FUN_0065f954();
    mDeltaTimeRate = time * rate;
    mDeltaTimeRate *= mDeltaTimeCoef;
}

void uBaseEffect::setOfs(const MtVector3& ofs) {
    mOfs = ofs;
}

void uBaseEffect::vf70() {
    releaseResource(mpEffectList);
    mTimer = 0;
    unk110_0 = 0;
    unk118_25 = 0;
    unk118_27 = 0;
}

const char* uBaseEffect::getName() {
    if (mpEffectList) {
        const char* path = mpEffectList->mPath;
        u32 i, start;
        for (start = i = 0; path[i]; i++) {
            if (path[i] == '\\') {
                start = i + 1;
            }
        }
        return path + start;
    }
    return cUnit::getName();
}

void uBaseEffect::vf78() {
    mFlag = (mFlag & ~0x1f000032) | 1;
    mTimeInterpolationRate = 1.0f;
    unk108 = 0x100;
    mTimer = 0;
    unk110_0 = 0;
    unk118_25 = 0;
}

bool uBaseEffect::FUN_001d3dbc() {
    switch (mEndType) {
        case 0:
            vf68();
            break;
        case 1:
            return true;
        case 2:
            vf74();
            break;
    }
    return false;
}

void uBaseEffect::vf68() {
}

void uBaseEffect::setTimer(u32 timer) {
    if (mFlag & 0x40) {
        mTimer = timer;
    }
}

void uBaseEffect::FUN_001d3e14(const MtVector3& dir, const MtVector3& pos, u32 order, u32 axisType) {
    FUN_001d0e08(DAT_008edca0, pos, order);
    mAxisType = axisType;
    setDir(dir);
}

void uBaseEffect::setKillNo(u32 no) {
    mKillNo = no;
}

void uBaseEffect::vf40(uCoord* parent, s32 no) {
    vf50(parent);
    mParentNo = no;
}

#ifdef NON_MATCHING
// Not matching: the compiler here makes the zero and the copies of 1.0 in another order.
uBaseEffect::uBaseEffect() {
    mDrawMode = 0;
    mpEffectList = 0;
    mFlag = 1;
    mBaseFps = sMain::mpInstance->mFps;
    mTimeInterpolationRate = mDeltaTimeCoef = mDeltaTimeRate = 1.0f;
    unk108 = 0x100;
    mTimer = 0;
    unk110_0 = 0;
    mLoopFrame = 1;
    mExclusionTrait = 0;
    mKillNo = 0;
    mAxisType = 6;
    mRelationType = 0;
    mEndType = 0;
    mCullingGroup = 8;
    unk118_24 = 0;
    unk118_25 = 0;
    setParticleVolume(2);
    mBoundaryType = 0;
    unk118_26 = 0;
    unk118_27 = 0;
    mFilterVolume = 2;
    mLifeFrameVolume = 2;
    unk118_28 = 4;
    unk11C = 0;
    unkB0 = unk120 = MtMatrix::identity();
    mOfs = DAT_008edab0;
    mDir = DAT_008edab0;
    setTransparency(1.0f);
}
#endif

uBaseEffect::~uBaseEffect() {
    releaseResource(mpEffectList);
}

bool uBaseEffect::getSleepMode() const {
    return (mFlag & 2) != 0;
}

bool uBaseEffect::getRestartFlag() const {
    return (mFlag & 0x10) != 0;
}

u32 uBaseEffect::getEndType() const {
    return mEndType;
}

u32 uBaseEffect::getAxisType() const {
    return mAxisType;
}

bool uBaseEffect::getEventMode() const {
    return (mFlag & 8) != 0;
}

u32 uBaseEffect::getLoopFrame() const {
    return mLoopFrame;
}

bool uBaseEffect::getNoFogMode() const {
    return (mFlag & 0x200) != 0;
}

u32 uBaseEffect::getBoundaryType() const {
    return mBoundaryType;
}

u32 uBaseEffect::getCullingGroup() const {
    return mCullingGroup;
}

u32 uBaseEffect::getFilterVolume() const {
    return mFilterVolume;
}

u32 uBaseEffect::getRelationType() const {
    return mRelationType;
}

f32 uBaseEffect::getTransparency() const {
    return mTransparency.unk00[0];
}

f32 uBaseEffect::getDeltaTimeCoef() const {
    return mDeltaTimeCoef;
}

u32 uBaseEffect::FUN_006be484(const rEffectList::ParticleParam* param) const {
    u32 type = param->unk04;
    u32 flags = 0;
    if (type & 0xc00000) {
        flags = 0x20000;
    }
    if ((type & 0x1000) | getNoFogMode()) {
        flags |= 0x1000;
    }
    if (type & 0x4000000) {
        flags |= 0x10;
    }
    if (type & 4) {
        flags |= 0x100;
    }
    if (type & 0x20) {
        flags |= 2;
    }
    if (type & 0x80) {
        flags |= 8;
    }
    if (type & 0x2000) {
        flags |= 0x40000;
    }
    if (type & 0x8000000) {
        flags |= 0x4000000;
    }
    if (type & 0x8000) {
        flags |= 0x40000;
    }
    if (param->unk00_17) {
        return flags | 0x20;
    }
    if (type & 0x60000010) {
        flags |= 1;
        if (type & 0x20000000) {
            flags |= 0x1000000;
        } else if (type & 0x40000000) {
            flags |= 0x2000000;
        }
        if (param->hasUnk14() && !(mFlag & 0x100)) {
            flags |= 0x200;
        }
    } else if (type & 0x4000) {
        flags |= 0x200000;
        if (param->hasUnk14() && !(mFlag & 0x100)) {
            flags |= 0x200;
        }
    } else if (type & 0x1000000) {
        if (param->hasUnk14() && !(mFlag & 0x100)) {
            flags |= 0x200;
        }
    } else if (type & 0x2000000) {
        if (param->hasUnk14() && !(mFlag & 0x100)) {
            flags |= 0x200;
        }
    } else if (type & 0x10000000) {
        return flags | 0x200000 | 1;
    } else if (param->hasUnk14() && !(mFlag & 0x100)) {
        if (type & 0x400) {
            flags |= 0x800;
        } else if (type & 0x800) {
            flags |= 0x400;
        } else if (type & 8) {
            flags |= 0x100000;
        } else {
            flags |= 0x200;
        }
    }
    return flags;
}

#ifdef NON_MATCHING
// Not matching (46 of 133 words): the sphere's address and the view are set up in the other order, and the corners
// of the box are scaled one after the other where the original mixes the two.
bool uBaseEffect::FUN_006be688(u32 view) {
    const rEffectList::Header* header = mpEffectList->getHeader();
    const rEffectList::Bounds* bounds = header->getBounds();
    if (!bounds) {
        return false;
    }
    f32 scale = mScale.x > mScale.y ? mScale.x : mScale.y;
    if (mScale.z > scale) {
        scale = mScale.z;
    }
    u32 type = header->unk04_20;
    if (type & 4) {
        const uCamera* camera = DAT_008be7a8->getViewport(static_cast<u8>(view)).mpCamera;
        if (camera && (mPos - camera->getCameraPos()).lengthSq() > bounds->mDistanceSq) {
            return true;
        }
    }
    if (type & 1) {
        MtSphere sphere;
        sphere.set(mPos, bounds->mRadius * scale);
        if (DAT_008be7a8->FUN_00659b64(view, sphere)) {
            return false;
        }
    }
    if (type & 2) {
        MtAABB box;
        box.min = bounds->mBox.min * scale;
        box.max = bounds->mBox.max * scale;
        box.min += mPos;
        box.max += mPos;
        if (DAT_008be7a8->FUN_00659a70(view, box)) {
            return false;
        }
    }
    if (type & 3) {
        return true;
    }
    return false;
}
#endif

bool uBaseEffect::getSchedulerMode() const {
    return (mFlag & 4) != 0;
}

bool uBaseEffect::getVBInvalidMode() const {
    return (mFlag & 0x100) != 0;
}

u32 uBaseEffect::getExclusionTrait() const {
    return mExclusionTrait;
}

u32 uBaseEffect::getParticleVolume() const {
    return mParticleVolume;
}

u32 uBaseEffect::getLifeFrameVolume() const {
    return mLifeFrameVolume;
}

bool uBaseEffect::getTextureOmitMode() const {
    return (mFlag & 0x80) != 0;
}

bool uBaseEffect::getTimerControlMode() const {
    return (mFlag & 0x40) != 0;
}

MtVector3 uBaseEffect::getDir() const {
    return mDir;
}

MtVector3 uBaseEffect::getOfs() const {
    return mOfs;
}

u32 uBaseEffect::getTimer() const {
    return mTimer;
}

u32 uBaseEffect::getKillNo() const {
    return mKillNo;
}
