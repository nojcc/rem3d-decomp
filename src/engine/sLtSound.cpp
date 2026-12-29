#include "engine/sLtSound.h"
#include "engine/uModel.h"

sLtSound::CategoryFilter::~CategoryFilter() {
}

#ifdef NON_MATCHING
void sLtSound::CategoryFilter::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mEnable", &mEnable));
    list->FUN_002234b8(MtProperty(this, "mType", &mType));
    list->FUN_002234b8(MtProperty(this, "mFreq", &mFreq));
    list->FUN_002234b8(MtProperty(this, "mGain", &mGain));
    list->FUN_002234b8(MtProperty(this, "mQ", &mQ));
}

void sLtSound::vf10(MtPropertyList* list) {
    cSystem::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Listener0", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "ListeningMatrix[0]", MtProperty::TYPE_MATRIX, &sLtSound::FUN_0068a610,
                                  &sLtSound::FUN_006894b4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "Listener1", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "ListeningMatrix[1]", MtProperty::TYPE_MATRIX, &sLtSound::FUN_0068a620,
                                  &sLtSound::FUN_0068a6f4));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "Listener2", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "ListeningMatrix[2]", MtProperty::TYPE_MATRIX, &sLtSound::FUN_0068a630,
                                  &sLtSound::FUN_0068a6fc));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "Listener3", MtProperty::TYPE_PAGE_BEGIN));
    list->FUN_002234b8(MtProperty(this, "ListeningMatrix[3]", MtProperty::TYPE_MATRIX, &sLtSound::FUN_0068a640,
                                  &sLtSound::FUN_0068a704));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "Volume", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "TotalMasterVol", MtProperty::TYPE_F32, &sLtSound::FUN_0068ccec, &sLtSound::FUN_0068cdf4));
    list->FUN_002234b8(
        MtProperty(this, "SeMasterVol", MtProperty::TYPE_F32, &sLtSound::FUN_0068c6f4, &sLtSound::FUN_0068c748));
    list->FUN_002234b8(
        MtProperty(this, "BgmMasterVol", MtProperty::TYPE_F32, &sLtSound::FUN_0068c7c8, &sLtSound::FUN_0068ca90));
    list->FUN_002234b8(
        MtProperty(this, "EnvMasterVol", MtProperty::TYPE_F32, &sLtSound::FUN_0068c818, &sLtSound::FUN_0068cb50));
    list->FUN_002234b8(
        MtProperty(this, "VoiceMasterVol", MtProperty::TYPE_F32, &sLtSound::FUN_0068cd30, &sLtSound::FUN_0068ce74));
    list->FUN_002234b8(
        MtProperty(this, "SystemMasterVol", MtProperty::TYPE_F32, &sLtSound::FUN_0068cef4, &sLtSound::FUN_0068cf8c));
    list->FUN_002234b8(
        MtProperty(this, "EventMasterVol", MtProperty::TYPE_F32, &sLtSound::FUN_0068cca8, &sLtSound::FUN_0068cd74));
    list->FUN_002234b8(
        MtProperty(this, "CorrectVolume", MtProperty::TYPE_BOOL, &sLtSound::FUN_00687de4, &sLtSound::FUN_0068803c));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "mpCurveSet", "resource",
                                  reinterpret_cast<MtProperty::Func>(&sLtSound::FUN_0071d5fc),
                                  reinterpret_cast<MtProperty::Func>(&sLtSound::FUN_00688108)));
    list->FUN_002234b8(MtProperty(this, "mpDirectionalSet", "resource",
                                  reinterpret_cast<MtProperty::Func>(&sLtSound::FUN_0071d71c),
                                  reinterpret_cast<MtProperty::Func>(&sLtSound::FUN_0068c664)));
    list->FUN_002234b8(MtProperty(this, "Reverb", "resource",
                                  reinterpret_cast<MtProperty::Func>(&sLtSound::FUN_006891f0),
                                  reinterpret_cast<MtProperty::Func>(&sLtSound::FUN_0068923c)));
    list->FUN_002234b8(MtProperty(this, "CategoryFilter", "resource",
                                  reinterpret_cast<MtProperty::Func>(&sLtSound::FUN_0068c80c),
                                  reinterpret_cast<MtProperty::Func>(&sLtSound::FUN_0068cb10)));
    list->FUN_002234b8(MtProperty(this, "Request", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "SeRequestKill", MtProperty::TYPE_BOOL, &sLtSound::FUN_00687df0, &sLtSound::FUN_006880a4));
    list->FUN_002234b8(
        MtProperty(this, "StreamRequestKill", MtProperty::TYPE_BOOL, &sLtSound::FUN_0068bc00, &sLtSound::FUN_0068bc90));
    list->FUN_002234b8(MtProperty(this, "SE All Stop", reinterpret_cast<MtProperty::Func>(&sLtSound::FUN_00691ac8),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "Stream All Stop", reinterpret_cast<MtProperty::Func>(&sLtSound::FUN_0068651c),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Mute Dry/Wet", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "Dry", MtProperty::TYPE_BOOL, &sLtSound::FUN_00683544, &sLtSound::FUN_00683554));
    list->FUN_002234b8(
        MtProperty(this, "Wet", MtProperty::TYPE_BOOL, &sLtSound::FUN_0068354c, &sLtSound::FUN_0068364c));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Flanging", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "FlangingTimer", MtProperty::TYPE_U32, &sLtSound::FUN_0071d5f0, &sLtSound::FUN_00688048));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

static const f32 MASTER_MAX_GAIN = 1.9953f; // +6 dB

// Keeps a master volume, given in decibels, as a gain within its limits. The name is ours.
template <f32 sLtSound::* volume> static inline void setMasterVolume(sLtSound* sound, f32 value) {
    sound->*volume = sLtSound::toMasterGain(value);
    if (sound->*volume < 0.0f) {
        sound->*volume = 0.0f;
    } else {
        sound->*volume = sound->*volume > MASTER_MAX_GAIN ? MASTER_MAX_GAIN : sound->*volume;
    }
}

MT_NEW_INSTANCE(sLtSound::CategoryFilter)
MT_NEW_INSTANCE(sLtSound::Reverb)

sLtSound::CategoryFilter::MyDTI sLtSound::CategoryFilter::DTI("sLtSound::CategoryFilter", dtiOf<MtObject>(),
                                                              sizeof(sLtSound::CategoryFilter));
sLtSound::MyDTI sLtSound::DTI("sLtSound", dtiOf<cSystem>(), sizeof(sLtSound));
sLtSound::Reverb::MyDTI sLtSound::Reverb::DTI("sLtSound::Reverb", dtiOf<MtObject>(), sizeof(sLtSound::Reverb));

void sLtSound::Reverb::setDensity(f32 density) {
    if (mParam.mDensity != density) {
        mParam.mDensity = density;
        applyParam();
    }
}

void sLtSound::Reverb::setERLevel(f32 level) {
    f32 gain = toGain(level);
    if (mParam.mERLevel != gain) {
        mParam.mERLevel = gain;
        applyParam();
    }
}

void sLtSound::Reverb::setFRLevel(f32 level) {
    f32 gain = toGain(level);
    if (mParam.mFRLevel != gain) {
        mParam.mFRLevel = gain;
        applyParam();
    }
}

void sLtSound::Reverb::setRoomSize(f32 size) {
    if (mParam.mRoomSize != size) {
        mParam.mRoomSize = size;
        applyParam();
    }
}

#ifdef NON_MATCHING
void sLtSound::Reverb::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mEnable", MtProperty::TYPE_BOOL, &Reverb::isEnable, &Reverb::setEnable));
    list->FUN_002234b8(
        MtProperty(this, "mInitialDelay", MtProperty::TYPE_U32, &Reverb::getInitialDelay, &Reverb::setInitialDelay));
    list->FUN_002234b8(
        MtProperty(this, "mReverbDelay", MtProperty::TYPE_U32, &Reverb::getReverbDelay, &Reverb::setReverbDelay));
    list->FUN_002234b8(MtProperty(this, "mRoomSize", MtProperty::TYPE_F32, &Reverb::getRoomSize, &Reverb::setRoomSize));
    list->FUN_002234b8(
        MtProperty(this, "mReverbTime", MtProperty::TYPE_U32, &Reverb::getReverbTime, &Reverb::setReverbTime));
    list->FUN_002234b8(
        MtProperty(this, "mHighDamping", MtProperty::TYPE_F32, &Reverb::getHighDamping, &Reverb::setHighDamping));
    list->FUN_002234b8(MtProperty(this, "mDensity", MtProperty::TYPE_F32, &Reverb::getDensity, &Reverb::setDensity));
    list->FUN_002234b8(MtProperty(this, "mERLevel", MtProperty::TYPE_F32, &Reverb::getERLevel, &Reverb::setERLevel));
    list->FUN_002234b8(MtProperty(this, "mFRLevel", MtProperty::TYPE_F32, &Reverb::getFRLevel, &Reverb::setFRLevel));
    list->FUN_002234b8(
        MtProperty(this, "mOutputLevel", MtProperty::TYPE_F32, &Reverb::getOutputLevel, &Reverb::FUN_0068f20c));
}
#endif

void sLtSound::Reverb::FUN_0068f20c(f32 level) {
    f32 gain = toGain(level);
    if (mOutputLevel != gain) {
        mOutputLevel = gain;
        if (mEnable) {
            FUN_003a2e44(mAuxBus, gain);
            FUN_003a2db4(mAuxBus, true);
        }
    }
}

void sLtSound::Reverb::setReverbTime(u32 time) {
    if (mParam.mReverbTime != time) {
        mParam.mReverbTime = time;
        applyParam();
    }
}

void sLtSound::Reverb::setHighDamping(f32 damping) {
    if (mParam.mHighDamping != damping) {
        mParam.mHighDamping = damping;
        applyParam();
    }
}

void sLtSound::Reverb::setReverbDelay(u32 delay) {
    if (mParam.mReverbDelay != delay) {
        mParam.mReverbDelay = delay;
        applyParam();
    }
}

void sLtSound::Reverb::setInitialDelay(u32 delay) {
    if (mParam.mInitialDelay != delay) {
        mParam.mInitialDelay = delay;
        applyParam();
    }
}

void sLtSound::FUN_0068f400(u32 no, bool enable) {
    mReverb[no].setEnable(enable);
}

void sLtSound::Reverb::setEnable(bool enable) {
    if (mEnable != enable) {
        mEnable = enable;
        if (enable) {
            mEffect.clearBuffers();
            mEffect.attach(mAuxBus);
            FUN_003a2e44(mAuxBus, mOutputLevel);
            FUN_003a2db4(mAuxBus, true);
            applyParam();
        } else {
            mEffect.detach();
            FUN_003a2e44(mAuxBus, 0.0f);
            FUN_003a2db4(mAuxBus, false);
        }
    }
}

sLtSound::Reverb::Reverb() {
    mAuxBus = 0;
}

sLtSound::Reverb::~Reverb() {
}

f32 sLtSound::Reverb::getDensity() const {
    return mParam.mDensity;
}

f32 sLtSound::Reverb::getERLevel() const {
    return toDecibels(mParam.mERLevel);
}

f32 sLtSound::Reverb::getFRLevel() const {
    return toDecibels(mParam.mFRLevel);
}

f32 sLtSound::Reverb::getRoomSize() const {
    return mParam.mRoomSize;
}

u32 sLtSound::Reverb::getReverbTime() const {
    return mParam.mReverbTime;
}

f32 sLtSound::Reverb::getHighDamping() const {
    return mParam.mHighDamping;
}

f32 sLtSound::Reverb::getOutputLevel() const {
    return toDecibels(mOutputLevel);
}

u32 sLtSound::Reverb::getReverbDelay() const {
    return mParam.mReverbDelay;
}

u32 sLtSound::Reverb::getInitialDelay() const {
    return mParam.mInitialDelay;
}

s8 sLtSound::Reverb::isEnable() const {
    return mEnable;
}

bool sLtSound::FUN_00683544() {
    return false;
}

bool sLtSound::FUN_0068354c() {
    return false;
}

bool sLtSound::FUN_00687df0() {
    return false;
}

bool sLtSound::FUN_0068bc00() {
    return false;
}

void sLtSound::FUN_00683554(bool value) {
}

void sLtSound::FUN_0068364c(bool value) {
}

void sLtSound::FUN_006880a4(bool value) {
}

void sLtSound::FUN_0068bc90(bool value) {
}

s8 sLtSound::FUN_00687de4() {
    return mCorrectVolume;
}

void sLtSound::FUN_0068803c(bool value) {
    mCorrectVolume = value;
}

u32 sLtSound::FUN_0071d5f0() const {
    return mFlangingTimer;
}

void sLtSound::FUN_00688048(u32 value) {
    mFlangingTimer = value;
}

cResource* sLtSound::FUN_0071d5fc() const {
    return mpCurveSet;
}

cResource* sLtSound::FUN_0071d71c() const {
    return mpDirectionalSet;
}

cResource* sLtSound::FUN_006891f0() {
    return mpReverb;
}

cResource* sLtSound::FUN_0068c80c() {
    return mpCategoryFilter;
}

// These two are written out: through setResource the member's address is formed once, and here it is not.
void sLtSound::FUN_00688108(cResource* value) {
    if (mpCurveSet) {
        mpCurveSet->FUN_00697960();
        mpCurveSet = 0;
    }
    mpCurveSet = value;
    if (mpCurveSet) {
        mpCurveSet->FUN_00697924();
    }
}

void sLtSound::FUN_0068c664(cResource* value) {
    if (mpDirectionalSet) {
        mpDirectionalSet->FUN_00697960();
        mpDirectionalSet = 0;
    }
    mpDirectionalSet = value;
    if (mpDirectionalSet) {
        mpDirectionalSet->FUN_00697924();
    }
}

void sLtSound::FUN_0068923c(cResource* value) {
    setResource(mpReverb, value);
}

void sLtSound::FUN_0068cb10(cResource* value) {
    setResource(mpCategoryFilter, value);
}

void sLtSound::FUN_006891fc(cResource* value) {
    setResource(mpCategoryFilter, value);
}

f32 sLtSound::FUN_0068ccec() {
    return toMasterDecibels(mTotalMasterVol);
}

void sLtSound::FUN_0068cdf4(f32 value) {
    setMasterVolume<&sLtSound::mTotalMasterVol>(this, value);
}

f32 sLtSound::FUN_0068c6f4() {
    return toMasterDecibels(mSeMasterVol);
}

void sLtSound::FUN_0068c748(f32 value) {
    setMasterVolume<&sLtSound::mSeMasterVol>(this, value);
}

f32 sLtSound::FUN_0068c7c8() {
    return toMasterDecibels(mBgmMasterVol);
}

void sLtSound::FUN_0068ca90(f32 value) {
    setMasterVolume<&sLtSound::mBgmMasterVol>(this, value);
}

f32 sLtSound::FUN_0068c818() {
    return toMasterDecibels(mEnvMasterVol);
}

void sLtSound::FUN_0068cb50(f32 value) {
    setMasterVolume<&sLtSound::mEnvMasterVol>(this, value);
}

f32 sLtSound::FUN_0068cd30() {
    return toMasterDecibels(mVoiceMasterVol);
}

void sLtSound::FUN_0068ce74(f32 value) {
    setMasterVolume<&sLtSound::mVoiceMasterVol>(this, value);
}

f32 sLtSound::FUN_0068cef4() {
    return toMasterDecibels(mSystemMasterVol);
}

void sLtSound::FUN_0068cf8c(f32 value) {
    setMasterVolume<&sLtSound::mSystemMasterVol>(this, value);
}

f32 sLtSound::FUN_0068cca8() {
    return toMasterDecibels(mEventMasterVol);
}

void sLtSound::FUN_0068cd74(f32 value) {
    setMasterVolume<&sLtSound::mEventMasterVol>(this, value);
}

MtMatrix sLtSound::FUN_0071d684(u32 no) const {
    return mListener[no].mMatrix;
}

#ifdef NON_MATCHING
// The original calls FUN_0071d684 and returns; here it is a tail call.
MtMatrix sLtSound::FUN_0068a610() {
    return FUN_0071d684(0);
}
#endif

#ifdef NON_MATCHING
// The original runs on into FUN_006894bc, which follows it; here it branches there.
void sLtSound::FUN_006894b4(const MtMatrix& value) {
    FUN_006894bc(value, 0);
}
#endif

#ifdef NON_MATCHING
// The original calls FUN_0071d684 and returns; here it is a tail call.
MtMatrix sLtSound::FUN_0068a620() {
    return FUN_0071d684(1);
}
#endif

void sLtSound::FUN_0068a6f4(const MtMatrix& value) {
    FUN_006894bc(value, 1);
}

#ifdef NON_MATCHING
// The original calls FUN_0071d684 and returns; here it is a tail call.
MtMatrix sLtSound::FUN_0068a630() {
    return FUN_0071d684(2);
}
#endif

void sLtSound::FUN_0068a6fc(const MtMatrix& value) {
    FUN_006894bc(value, 2);
}

#ifdef NON_MATCHING
// The original calls FUN_0071d684 and returns; here it is a tail call.
MtMatrix sLtSound::FUN_0068a640() {
    return FUN_0071d684(3);
}
#endif

void sLtSound::FUN_0068a704(const MtMatrix& value) {
    FUN_006894bc(value, 3);
}

void sLtSound::FUN_0068c738(const MtMatrix& value) {
    FUN_006894bc(value, mListenerNo);
}
