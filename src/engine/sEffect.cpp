#include "engine/Unk008be7a0.h"
#include "engine/sEffect.h"
#include "engine/sMain.h"

// The level of detail to use below, inside and beyond each range.
extern const u32 DAT_0083ae20[][3];
// The choices of the effect volume.
extern const Unk008be7a0Item DAT_0083ae00[];

MT_NEW_INSTANCE(sEffect)

// The names of these two are ours.
static inline MtVector3 scaled(const MtVector3& v, f32 s) {
    return MtVector3(v.x * s, v.y * s, v.z * s);
}

// MtNormalize() for a caller that has the length already.
static inline MtVector3 normalized(const MtVector3& v, f32 length) {
    if (length < FLT_EPSILON) {
        return v;
    }
    f32 s = 1.0f / length;
    return MtVector3(v.x * s, v.y * s, v.z * s);
}

sEffect::~sEffect() {
    mpInstance = 0;
    if (mpTempBuff) {
        DTI.getAllocator()->memFree(mpTempBuff);
        mpTempBuff = 0;
        mTempBuffSize = 0;
    }
}

void* sEffect::FUN_0065e38c(u32 no, u32 size) {
    if (mpTempBuff && size && mTempBuffSize >= size) {
        return static_cast<u8*>(mpTempBuff) + mTempBuffSize * no;
    }
    return 0;
}

void sEffect::FUN_0065e3b8(u32 num) {
}

void sEffect::setForceDir(const MtVector3& dir) {
    mForceDir = dir;
    mForceVec = scaled(dir, mForcePower);
}

void sEffect::setForceVec(const MtVector3& vec) {
    mForceVec = vec;
    f32 length = mForceVec.length();
    mForcePower = length;
    mForceDir = normalized(mForceVec, length);
}

u32 sEffect::FUN_0065e494(bool own) {
    if (!own) {
        return DAT_0090dc70.FUN_0066dd6c();
    }
    FUN_0064eee4();
    u32 value = mRandom.FUN_0066dd6c();
    FUN_0064ef7c();
    return value;
}

void sEffect::setKillNoMax(u32 no) {
    if (no >= 1 && no <= 0xffff) {
        mKillNoMax = no;
        if (mKillNoMin > mKillNoMax) {
            mKillNoMin = mKillNoMax;
        }
    }
}

void sEffect::setKillNoMin(u32 no) {
    if (no >= 1 && no <= 0xffff) {
        mKillNoMin = no;
        if (mKillNoMin > mKillNoMax) {
            mKillNoMax = mKillNoMin;
        }
    }
}

void sEffect::setForcePower(f32 power) {
    mForceVec = scaled(mForceDir, power);
    mForcePower = power;
}

void sEffect::FUN_0065e56c(const MtRange& range) {
    mLodDist[LOD_HHM].low = range.low;
    mLodDist[LOD_HHM].high = range.low + range.width;
}

void sEffect::FUN_0065e588(const MtRange& range) {
    mLodDist[LOD_HML].low = range.low;
    mLodDist[LOD_HML].high = range.low + range.width;
}

void sEffect::FUN_0065e5a4(const MtRange& range) {
    mLodDist[LOD_HMM].low = range.low;
    mLodDist[LOD_HMM].high = range.low + range.width;
}

void sEffect::FUN_0065e5c0(const MtRange& range) {
    mLodDist[LOD_LMH].low = range.low;
    mLodDist[LOD_LMH].high = range.low + range.width;
}

void sEffect::FUN_0065e5dc(const MtRange& range) {
    mLodDist[LOD_MHH].low = range.low;
    mLodDist[LOD_MHH].high = range.low + range.width;
}

void sEffect::FUN_0065e5f8(const MtRange& range) {
    mLodDist[LOD_MMH].low = range.low;
    mLodDist[LOD_MMH].high = range.low + range.width;
}

void sEffect::FUN_0065f640(u32 no, f32 dist) {
    mCullDist[no].dist = dist;
    mCullDist[no].distSq = dist * dist;
}

void sEffect::setEffectVolume(u32 volume) {
    mEffectVolume = volume;
}

void sEffect::FUN_0065f6e4(u32 num) {
    mMBF.mNum = num;
}

void sEffect::FUN_0065f6ec(u32 pass) {
    mMBF.mPass = pass;
}

void sEffect::FUN_0065f6f4(bool draw) {
    mOcclusionParticleDraw = draw;
}

void sEffect::FUN_0065f6fc(u32 max) {
    mMBF.mDrawMax = max;
}

void sEffect::FUN_0065f704(u32 priority) {
    mMBF.mDrawPriority = priority;
}

void sEffect::vf1C() {
    mFrameCount++;
    if (mWindMove) {
        sMain* main = sMain::getInstance();
        if (main->unk50 == 0 && main->mPause) {
            return;
        }
        if (mWindDeltaTimeActive) {
            setForceVec(mWind.FUN_00493ff0(mWindDeltaTime));
        } else {
            setForceVec(mWind.FUN_00493ff0(main->mDeltaTime));
        }
    }
}

void sEffect::vf28() {
    sMain* main = sMain::getInstance();
    if (main->unk50 == 0 && main->mPause) {
        return;
    }
    mMBF.move();
}

f32 sEffect::FUN_0065f954() {
    if (mEffectFpsEnable) {
        return mEffectFps;
    }
    return sMain::mpInstance->mFps;
}

u32 sEffect::FUN_0065f97c() {
    FUN_0064eee4();
    u32 no = unk134++;
    FUN_0064ef7c();
    return no;
}

void sEffect::FUN_0066dcb4(u32 seed) {
    mRandomSeed = seed;
    mRandom.FUN_0066dcc0(seed);
}

MtVector3 sEffect::getForceDir() const {
    return mForceDir;
}

MtVector3 sEffect::getForceVec() const {
    return mForceVec;
}

u32 sEffect::getKillNoMax() const {
    return mKillNoMax;
}

u32 sEffect::getKillNoMin() const {
    return mKillNoMin;
}

f32 sEffect::getForcePower() const {
    return mForcePower;
}

// A distance's two ends as a least value and a range, whichever end is the smaller. The name is ours.
static inline MtRange makeRange(f32 low, f32 high) {
    MtRange range;
    if (low < high) {
        range.low = low;
        range.width = high - low;
    } else {
        range.low = high;
        range.width = low - high;
    }
    return range;
}

MtRange sEffect::FUN_0071a8e8() const {
    return makeRange(mLodDist[LOD_HHM].low, mLodDist[LOD_HHM].high);
}

MtRange sEffect::FUN_0071a910() const {
    return makeRange(mLodDist[LOD_HML].low, mLodDist[LOD_HML].high);
}

MtRange sEffect::FUN_0071a938() const {
    return makeRange(mLodDist[LOD_HMM].low, mLodDist[LOD_HMM].high);
}

MtRange sEffect::FUN_0071a960() const {
    return makeRange(mLodDist[LOD_LMH].low, mLodDist[LOD_LMH].high);
}

MtRange sEffect::FUN_0071a988() const {
    return makeRange(mLodDist[LOD_MHH].low, mLodDist[LOD_MHH].high);
}

MtRange sEffect::FUN_0071a9b0() const {
    return makeRange(mLodDist[LOD_MMH].low, mLodDist[LOD_MMH].high);
}

f32 sEffect::FUN_0071a9d8(u32 no) const {
    return mCullDist[no].dist;
}

u32 sEffect::FUN_0071a9e4(u32 no, f32 dist) const {
    if (mLodDist[no].high <= dist) {
        return DAT_0083ae20[no][2];
    } else if (mLodDist[no].low <= dist) {
        return DAT_0083ae20[no][1];
    } else {
        return DAT_0083ae20[no][0];
    }
}

u32 sEffect::getEffectVolume() const {
    return mEffectVolume;
}

u32 sEffect::FUN_0071aa38() const {
    return mRandomSeed;
}

u32 sEffect::FUN_0071aa40() const {
    return 8;
}

u32 sEffect::FUN_0071aa48() const {
    return mMBF.mNum;
}

u32 sEffect::FUN_0071aa68() const {
    return mMBF.mPass;
}

s8 sEffect::FUN_0071aa78() const {
    return mOcclusionParticleDraw;
}

u32 sEffect::FUN_0071aa80() const {
    return mMBF.mDrawMax;
}

u32 sEffect::FUN_0071aa9c() const {
    return mMBF.mDrawPriority;
}

#ifdef NON_MATCHING
// 0065f65c. The original calls the unlock and returns; here it is a tail call.
void sEffect::FUN_0065f65c(const u32* mask, u32 arg) {
    FUN_0064eee4();
    mMBF.draw(mask, arg);
    FUN_0064ef7c();
}

// 0065f9c8. The original ends with what are probably six removed calls, does not unroll the loop over the ranges and
// loads the culling distances in another order.
sEffect::sEffect() {
    mpInstance = this;
    mRandomSeed = 0x19700709;
    mRandom.FUN_0066dcc0(mRandomSeed);
    mTempBuffSize = 0x8000;
    mpTempBuff = 0;
    mpTempBuff = DTI.getAllocator()->memAlloc(mTempBuffSize, 16);
    mEffectFps = sMain::mpInstance ? sMain::mpInstance->mFps : 60.0f;
    mEffectFpsEnable = false;
    mDefaultScreenSize.w = 420;
    mDefaultSizeAdjustType = 3;
    mDefaultScreenSize.h = 240;
    mWindMove = false;
    mWindDeltaTimeActive = false;
    mWindDeltaTime = 1.0f;
    for (u32 i = 0; i < LOD_NUM; i++) {
        mLodDist[i].low = 2000.0f;
        mLodDist[i].high = 5000.0f;
    }
    mEffectVolume = 2;
    mExclusionTrait = 0;
    mDefaultLODType = LOD_NUM;
    mLifeRateCurveFlag = false;
    mChildUnitLevel = 2;
    FUN_0065f640(0, 20000.0f);
    FUN_0065f640(1, 15000.0f);
    FUN_0065f640(2, 10000.0f);
    FUN_0065f640(3, 5000.0f);
    FUN_0065f640(4, 4000.0f);
    FUN_0065f640(5, 3000.0f);
    FUN_0065f640(6, 2000.0f);
    FUN_0065f640(7, 1000.0f);
    if (DAT_008be7a0) {
        DAT_008be7a0->FUN_00470b34(2,
                                   MtProperty(this, "EffectVolume", MtProperty::TYPE_U32, &sEffect::getEffectVolume,
                                              &sEffect::setEffectVolume),
                                   DAT_0083ae00, 0, 0, 1);
    }
    vf18();
}

// 0065e614. It matches with the constructor compiled before it, whose accessor comes first in the constant table of
// the file.
void sEffect::vf10(MtPropertyList* list) {
    cSystem::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Effect Control", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "mKillNoMin", MtProperty::TYPE_U32, &sEffect::getKillNoMin, &sEffect::setKillNoMin));
    list->FUN_002234b8(
        MtProperty(this, "mKillNoMax", MtProperty::TYPE_U32, &sEffect::getKillNoMax, &sEffect::setKillNoMax));
    list->FUN_002234b8(
        MtProperty(this, "mMBFPass", MtProperty::TYPE_U32, &sEffect::FUN_0071aa68, &sEffect::FUN_0065f6ec));
    list->FUN_002234b8(
        MtProperty(this, "mMBFNum", MtProperty::TYPE_U32, &sEffect::FUN_0071aa48, &sEffect::FUN_0065f6e4));
    list->FUN_002234b8(
        MtProperty(this, "mMBFDrawMax", MtProperty::TYPE_U32, &sEffect::FUN_0071aa80, &sEffect::FUN_0065f6fc));
    list->FUN_002234b8(
        MtProperty(this, "mMBFDrawPriority", MtProperty::TYPE_U32, &sEffect::FUN_0071aa9c, &sEffect::FUN_0065f704));
    list->FUN_002234b8(MtProperty(this, "mExclusionTrait", &mExclusionTrait));
    list->FUN_002234b8(MtProperty(this, "mLifeRateCurveFlag", &mLifeRateCurveFlag));
    list->FUN_002234b8(MtProperty(this, "mChildUnitLevel", &mChildUnitLevel));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Effect LOD", MtProperty::TYPE_GROUP, 0));
    list->FUN_002234b8(
        MtProperty(this, "mHMLDist", MtProperty::TYPE_RANGEF, &sEffect::FUN_0071a910, &sEffect::FUN_0065e588));
    list->FUN_002234b8(
        MtProperty(this, "mHMMDist", MtProperty::TYPE_RANGEF, &sEffect::FUN_0071a938, &sEffect::FUN_0065e5a4));
    list->FUN_002234b8(
        MtProperty(this, "mHHMDist", MtProperty::TYPE_RANGEF, &sEffect::FUN_0071a8e8, &sEffect::FUN_0065e56c));
    list->FUN_002234b8(
        MtProperty(this, "mLMHDist", MtProperty::TYPE_RANGEF, &sEffect::FUN_0071a960, &sEffect::FUN_0065e5c0));
    list->FUN_002234b8(
        MtProperty(this, "mMMHDist", MtProperty::TYPE_RANGEF, &sEffect::FUN_0071a9b0, &sEffect::FUN_0065e5f8));
    list->FUN_002234b8(
        MtProperty(this, "mMHHDist", MtProperty::TYPE_RANGEF, &sEffect::FUN_0071a988, &sEffect::FUN_0065e5dc));
    list->FUN_002234b8(MtProperty(this, "mDefaultLODType", &mDefaultLODType));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Effect Culling", MtProperty::TYPE_GROUP, 0));
    list->FUN_002234b8(MtProperty(this, "mCullDist", MtProperty::TYPE_F32, &sEffect::FUN_0071a9d8,
                                  &sEffect::FUN_0065f640, 0, &sEffect::FUN_0071aa40, &sEffect::FUN_0065e3b8));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Effect Draw", MtProperty::TYPE_GROUP, 0));
    list->FUN_002234b8(MtProperty(this, "mLensFlareScale", mLensFlareScale, MtProperty::ATTR_ARRAY, 8));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "System Parameter", MtProperty::TYPE_GROUP, 0));
    list->FUN_002234b8(MtProperty(this, "mEffectFps", &mEffectFps));
    list->FUN_002234b8(MtProperty(this, "mEffectFpsEnable", &mEffectFpsEnable));
    list->FUN_002234b8(
        MtProperty(this, "EventRandomSeed", MtProperty::TYPE_U32, &sEffect::FUN_0071aa38, &sEffect::FUN_0066dcb4));
    list->FUN_002234b8(
        MtProperty(this, "mTempBuffSize", &mTempBuffSize, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mDefaultSizeAdjustType", &mDefaultSizeAdjustType));
    list->FUN_002234b8(MtProperty(this, "mDefaultScreenSize", &mDefaultScreenSize,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mOcclusionParticleDraw", MtProperty::TYPE_BOOL, &sEffect::FUN_0071aa78,
                                  &sEffect::FUN_0065f6f4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "Force Parameter", MtProperty::TYPE_GROUP, 0));
    list->FUN_002234b8(
        MtProperty(this, "mForceVec", MtProperty::TYPE_VECTOR3, &sEffect::getForceVec, &sEffect::setForceVec));
    list->FUN_002234b8(
        MtProperty(this, "mForceDir", MtProperty::TYPE_VECTOR3, &sEffect::getForceDir, &sEffect::setForceDir));
    list->FUN_002234b8(
        MtProperty(this, "mForcePower", MtProperty::TYPE_F32, &sEffect::getForcePower, &sEffect::setForcePower));
    list->FUN_002234b8(MtProperty(this, "mWindMove", &mWindMove));
    list->FUN_002234b8(MtProperty(this, "mWindDeltaTimeActive", &mWindDeltaTimeActive));
    list->FUN_002234b8(MtProperty(this, "mWindDeltaTime", &mWindDeltaTime));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END, 0));
    list->FUN_002234b8(MtProperty(this, "mWind", mWind));
}

// 0065f7ac. Ours is one instruction short: the registers of the loop over the filters' units differ.
void sEffect::vf18() {
    mOcclusionParticleDraw = true;
    mForceVec = DAT_008edab0;
    mForceDir = DAT_008edb00;
    mForcePower = 0.0f;
    mFrameCount = 0;
    mKillNoMax = 1;
    mKillNoMin = mKillNoMax;
    unk134 = 0;
    mMBF.reset();
    for (u32 i = 0; i < 8; i++) {
        mLensFlareScale[i] = 1.0f;
    }
}
#endif
