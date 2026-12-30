#include "engine/sLtSound.h"
#include "engine/rLtSoundBank.h"
#include "engine/uModel.h"
#include "sdk/svc.h"

sLtSound::CategoryFilter::~CategoryFilter() {
}

#ifdef NON_MATCHING
// A frequency ratio as a pitch. The name is ours.
static inline f32 ratioToCents(f64 ratio) {
    return static_cast<f32>(log(ratio)) / logf(2.0f) * 1200.0f;
}

// 00691ae8. Not matched: the original calls FUN_0068402c in the second loop; with only two calls of it in the file the
// compiler puts it in place here.
sLtSound::sLtSound() {
    for (u32 i = 0; i < SE_VOICE_COUNT; ++i) {
        mSeVoice[i].FUN_00690634();
    }
    for (u32 i = 0; i < STREAM_VOICE_COUNT; ++i) {
        mStreamVoice[i].FUN_0068402c();
    }
    unk990C = static_cast<u8*>(DTI.FUN_008048e0()->memAlloc(0x4000, 16));
    unk97E0 = static_cast<u8*>(DAT_008ee120[21]->memAlloc(0xc800, 16));
    unk97E4 = ratioToCents(0.8604253238816916);
    unk97E8 = ratioToCents(0.0033610364214128577);
    mpInstance = this;
    unk97C8 = 1.0f;
    unk97D0 = -1;
    unk97CC = 0;
    unk97D4 = FUN_00271744();
    unk97D8 = 0;
    unk97DC = false;
    unk97DD = false;
    mSeVoiceNum = SE_VOICE_COUNT;
    mStreamVoiceNum = STREAM_VOICE_COUNT;
    mCorrectVolume = 0;
    unk97EC = 0;
    unk97F4 = -1;
    unk97F0 = 0;
    mpRequestRead = mpRequestWrite = unk9330 = mRequest;
    mpStreamRequestRead = mpStreamRequestWrite = unk933C = mStreamRequest;
    mPauseRequest = false;
    mPaused = false;
    FUN_0068d0c0();
    FUN_0069155c();
    mUpdateThread.FUN_00806958();
    mThread.FUN_00806958();
}
#endif

// 00691ec0. Not matched: the original releases mpCurveSet and mpDirectionalSet through offsets from the register that
// still holds the address of this part of the object, where each one's address is computed first here. It also has
// the sleep's constant, the second loop's counter and the zero it stores in other registers.
#ifdef NON_MATCHING
sLtSound::~sLtSound() {
    mUpdateThread.FUN_0066ebb0();
    mThread.FUN_0066ebb0();
    FUN_00684928();
    FUN_00687b90();
    for (u32 i = 0; i < SE_VOICE_COUNT; ++i) {
        mSeVoice[i].shutDown();
    }
    for (u32 i = 0; i < STREAM_VOICE_COUNT; ++i) {
        mStreamVoice[i].shutDown();
    }
    DTI.FUN_008048e0()->memFree(unk990C);
    DAT_008ee120[21]->memFree(unk97E0);
    releaseResource(mpCurveSet);
    releaseResource(mpDirectionalSet);
    for (u32 i = 0; i < REVERB_COUNT; ++i) {
        mReverb[i].shutDown();
    }
    FUN_003a4d30();
    FUN_00326398();
    FUN_00326a74();
    mpInstance = 0;
}
#endif

void sLtSound::Voice::vf0C() {
    if (mState == 1 || mState == 2 || mState == 3) {
        mState = 4;
        setSndState(1);
    }
}

void sLtSound::Voice::vf14() {
    for (u32 i = 0; i < 2; ++i) {
        if (mpSndVoice[i]) {
            mpSndVoice[i]->FUN_003a5e74(1);
            Unk0091bd2c::FUN_003a502c(mpSndVoice[i]);
            mpSndVoice[i] = 0;
        }
    }
    mSndVoiceNum = 0;
}

void sLtSound::Voice::FUN_0068e318() {
    if (mState == 2) {
        FUN_0068dbb8();
        setSndPitch();
        FUN_0068da8c();
        mState = 1;
        setSndState(0);
        unkF0 += FUN_00271744() - unkF4;
    }
}

void sLtSound::StreamVoice::vf08() {
    if (mState == 0) {
        FUN_0068dbb8();
        setSndPitch();
        mState = 1;
        unkF0 = mpInstance->unk97D4;
    } else if (mState != 1) {
        return;
    }
    unk234 = 0;
}

void sLtSound::StreamVoice::vf0C() {
    Voice::vf0C();
}

void sLtSound::StreamVoice::vf14() {
    Voice::vf14();
    DAT_008ee120[21]->memFree(unk31C);
    unk31C = 0;
    unk320 = 0;
    unk324 = 0;
    unk328 = 0;
}

void sLtSound::StreamVoice::vf18() {
    FUN_0068e318();
    if (mState == 1) {
        unk234 = 0;
    }
}

void sLtSound::SeVoice::vf08() {
    if (mState == 0) {
        FUN_0068dbb8();
        setSndPitch();
        mState = 1;
        unkF0 = mpInstance->unk97D4;
    }
}

// 0068f6f4. Not matched: the original calls FUN_0068f774 at the end; here the compiler puts it in place, as in the
// destructor below.
#ifdef NON_MATCHING
void sLtSound::SeVoice::vf0C() {
    Voice::vf0C();
    mState = 0;
    vf14();
    FUN_0068f774();
}
#endif

void sLtSound::SeVoice::vf14() {
    Voice::vf14();
}

// 0068402c. Not matched: the original keeps the word of the bit fields in another register, forms the zero before
// the last two steps on it, and stores unk248 before that word.
#ifdef NON_MATCHING
void sLtSound::StreamVoice::FUN_0068402c() {
    FUN_0068e100();
    unk24C_0 = -1;
    unk24C_4 = -1;
    unk24C_8 = -1;
    unk24C_12 = 0;
    unk24C_16 = 0;
    unk248 = 0;
    unk240 = 0;
    mFlags &= ~(FLAG_UNK1 | FLAG_HAS_ADPCM_STATE);
    unk1FD = 0;
    unk208 = 0.0f;
    unk20C = 0.0f;
    unk200 = 0.0f;
    unk204 = 0.0f;
    unk210 = 0.0f;
    unk214 = 0.0f;
    unk218 = 0;
    unk21C = 0;
    unk220 = 0;
    unk224 = 0;
    unk228 = 0;
    unk22C = 0;
    unk34 = 1;
    unk230 = 0;
    unk231 = 0;
    unk232 = 0;
    unk234 = 0;
    unk238 = 0;
    unk233 = 0;
}
#endif

void sLtSound::SeVoice::FUN_00690634() {
    FUN_0068e100();
    unkF0 = 0;
    unk20C = 1.0f;
    unk210 = 0.0f;
    unkFC_0 = 0;
    unk260 &= ~3;
    unkF8 = 0;
    unk26C = 0;
    unk204 = 0;
    unk206 = 0;
    unk270 = 1.0f;
    unk274 = 0.0f;
    unk278 = 0.0f;
    unk27C = 1.0f;
}

// 00686c60. Not matched: the original calls FUN_006867a4 here; with only this call of it in the file the compiler
// puts it in place.
#ifdef NON_MATCHING
sLtSound::Unk00686c60::Unk00686c60() {
    FUN_006867a4();
    mChange = Change();
}
#endif

sLtSound::Unk00686c60::~Unk00686c60() {
}

void sLtSound::Unk00686c60::FUN_006867a4() {
    unk18 = 0;
    unkBC = 0.0f;
    unkC0 = 0.0f;
    unk1C.reset();
    unk4C.reset();
    unk7C.reset();
    unk9C = 25.0f;
    unkA0 = 20.0f;
    unkA4 = 30.0f;
    unkA8 = 2000.0f;
    unkAC = 0.2f;
    unkB0 = 0.7f;
    unkB4 = -6.0f;
    unkB8 = -6.0f;
}

// 0068c2f0. Not matched: the original calls FUN_0068c268 here; with only this call of it in the file the compiler
// puts it in place.
#ifdef NON_MATCHING
sLtSound::Unk0068c2f0::Unk0068c2f0() {
    FUN_0068c268();
    mChange = Change();
}
#endif

sLtSound::Unk0068c2f0::~Unk0068c2f0() {
}

void sLtSound::Unk0068c2f0::FUN_0068c268() {
    unk18.reset();
    unk34.reset();
    unk50.reset();
    unk64 = false;
    unk68 = 0;
    unk6C = 2000.0f;
    unk70 = 0.0f;
    unk74 = 0.7f;
}

void sLtSound::StreamVoice::FUN_006841b0() {
    if (!mpSource->vf5C(&mAdpcmState, sizeof(mAdpcmState))) {
        mFlags |= FLAG_UNK1;
        return;
    }
    mFlags |= FLAG_HAS_ADPCM_STATE;
    u32 size = mpSource->vf68();
    MtAllocator* allocator = DAT_008ee120[21];
    unk31C = static_cast<u8*>(allocator->memAlloc(size * 4, 0x20));
    unk320 = unk31C + size;
    unk324 = unk31C + size * 2;
    unk328 = unk31C + size * 3;
    if (!unk31C) {
        mFlags |= FLAG_UNK1;
        return;
    }
    if (mCategory >= 0) {
        const CategoryFilter& filter = mpInstance->mFilter[mCategory];
        if (filter.mEnable) {
            mFilterOn = 1;
            mFilterType = filter.mType;
            unk100 = filter.mFreq;
            mFilterGain = filter.mGain;
            mFilterQ = filter.mQ;
        }
    }
    mpSource->FUN_00231eac();
    mpSource->vf48(&unk240);
    unk233 = 1;
}

sLtSound::StreamVoice::StreamVoice() {
    unk31C = 0;
    unk320 = 0;
    unk324 = 0;
    unk328 = 0;
    unk1F0 = STREAM_PRIORITY;
    unk23C = 0;
    unkE4 = 1;
    FUN_0068402c();
}

// 00690d94. Not matched: the original calls FUN_00690634 here; with only this call and the one in the system's
// constructor the compiler puts it in place.
#ifdef NON_MATCHING
sLtSound::SeVoice::SeVoice() {
    unk200 = 0;
    unk1F0 = PRIORITY;
    unk280 = 0;
    unkE4 = 0;
    FUN_00690634();
}
#endif

sLtSound::StreamVoice::~StreamVoice() {
    releaseResource(unk23C);
    releaseResource(mpSource);
}

// 00690e64. Not matched: the original calls FUN_0068f774 here, and with only this call of it in the file the compiler
// puts it in place. The others are in functions that are not written.
#ifdef NON_MATCHING
sLtSound::SeVoice::~SeVoice() {
    FUN_0068f774();
}
#endif

void sLtSound::SeVoice::FUN_0068f774() {
    releaseResource(unk280);
    releaseResource(unk200);
    releaseResource(mpSource);
}

void sLtSound::StreamVoice::FUN_006845bc() {
    mState = 0;
    if (mpSource) {
        mpSource->FUN_002320bc();
        releaseAdpcmState();
    }
    vf14();
    releaseResource(unk23C);
    releaseResource(mpSource);
    unk24C_16 = 0;
    mFlags &= ~FLAG_UNK1;
    unk233 = 0;
}

void sLtSound::CategoryFilter::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mEnable", &mEnable));
    list->FUN_002234b8(MtProperty(this, "mType", &mType));
    list->FUN_002234b8(MtProperty(this, "mFreq", &mFreq));
    list->FUN_002234b8(MtProperty(this, "mGain", &mGain));
    list->FUN_002234b8(MtProperty(this, "mQ", &mQ));
}

// The file's table of constants starts with the null member pointer that this stores, so it comes first.
void sLtSound::FUN_0068d00c(MtObject* object, void (MtObject::*task)()) {
    mTaskLock.FUN_0080a9f0();
    for (u32 i = 0; i < TASK_COUNT; ++i) {
        if (mTask[i].mpObject == object && mTask[i].mpFunc == task) {
            mTask[i].mpObject = 0;
            mTask[i].mpFunc = 0;
            break;
        }
    }
    mTaskLock.FUN_0080aa64();
}

// 0068cbd0. Not matched: the original has the object and the lock in each other's registers, and copies the lock's
// address before the leave that it has in place.
#ifdef NON_MATCHING
bool sLtSound::FUN_0068cbd0(MtObject* object, void (MtObject::*task)()) {
    mTaskLock.FUN_0080a9f0();
    for (u32 i = 0; i < TASK_COUNT; ++i) {
        if (!mTask[i].mpObject) {
            mTask[i].mpObject = object;
            mTask[i].mpFunc = task;
            mTaskLock.leave();
            return true;
        }
    }
    mTaskLock.FUN_0080aa64();
    return false;
}
#endif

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
                                  reinterpret_cast<MtProperty::GetResource>(&sLtSound::FUN_0071d5fc),
                                  reinterpret_cast<MtProperty::SetResource>(&sLtSound::FUN_00688108)));
    list->FUN_002234b8(MtProperty(this, "mpDirectionalSet", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&sLtSound::FUN_0071d71c),
                                  reinterpret_cast<MtProperty::SetResource>(&sLtSound::FUN_0068c664)));
    list->FUN_002234b8(MtProperty(this, "Reverb", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&sLtSound::FUN_006891f0),
                                  reinterpret_cast<MtProperty::SetResource>(&sLtSound::FUN_0068923c)));
    list->FUN_002234b8(MtProperty(this, "CategoryFilter", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&sLtSound::FUN_0068c80c),
                                  reinterpret_cast<MtProperty::SetResource>(&sLtSound::FUN_0068cb10)));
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

static const f32 MASTER_MAX_GAIN = 1.9953f; // +6 dB

// Keeps a master volume's gain within its limits. The name is ours.
template <f32 sLtSound::* volume> static inline void setMasterGain(sLtSound* sound, f32 gain) {
    sound->*volume = gain;
    if (sound->*volume < 0.0f) {
        sound->*volume = 0.0f;
    } else {
        sound->*volume = sound->*volume > MASTER_MAX_GAIN ? MASTER_MAX_GAIN : sound->*volume;
    }
}

// A master volume that is given as a gain or, with decibels set, in decibels. The name is ours.
static inline f32 masterGain(f32 value, bool decibels) {
    if (decibels) {
        value = sLtSound::toMasterGain(value);
    }
    return value;
}

MT_NEW_INSTANCE(sLtSound)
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

void sLtSound::FUN_0068e730(SettingTarget* setting) {
    if (!setting) {
        return;
    }
    switch (setting->mKind) {
        case SettingTarget::KIND_FILTER:
            if (setting->mIndex < CATEGORY_FILTER_COUNT) {
                FilterSlot* slot = static_cast<FilterSlot*>(setting);
                const CategoryFilter& filter = mFilter[setting->mIndex];
                slot->mSetting.mOn = filter.mEnable;
                slot->mSetting.mType = filter.mType;
                slot->mSetting.mFrequency = filter.getFreq();
                slot->mSetting.mGain = filter.mGain;
                slot->mSetting.mQ = filter.mQ;
            }
            break;
        case SettingTarget::KIND_REVERB: {
            ReverbSetting* state = static_cast<ReverbSetting*>(setting);
            if (state->mIndex < REVERB_COUNT) {
                const Reverb& reverb = mReverb[state->mIndex];
                state->mEnable = reverb.isEnable();
                state->mParam.mInitialDelay = reverb.getInitialDelay();
                state->mParam.mReverbDelay = reverb.getReverbDelay();
                state->mParam.mReverbTime = reverb.getReverbTime();
                state->mParam.mRoomSize = reverb.getRoomSize();
                state->mParam.mHighDamping = reverb.getHighDamping();
                state->mParam.mDensity = reverb.getDensity();
                state->mParam.mERLevel = reverb.getERLevel();
                state->mParam.mFRLevel = reverb.getFRLevel();
                state->mOutputLevel = reverb.getOutputLevel();
            }
            break;
        }
    }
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
    return mReverbControl.mpReverb;
}

cResource* sLtSound::FUN_0068c80c() {
    return mFilterControl.mpCategoryFilter;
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
    setResource(mReverbControl.mpReverb, value);
}

void sLtSound::FUN_0068cb10(cResource* value) {
    setResource(mFilterControl.mpCategoryFilter, value);
}

void sLtSound::FUN_006891fc(cResource* value) {
    setResource(mFilterControl.mpCategoryFilter, value);
}

f32 sLtSound::FUN_0068ccec() {
    return toMasterDecibels(mTotalMasterVol);
}

void sLtSound::FUN_0068cdf4(f32 value) {
    setMasterGain<&sLtSound::mTotalMasterVol>(this, toMasterGain(value));
}

f32 sLtSound::FUN_0068c6f4() {
    return toMasterDecibels(mSeMasterVol);
}

void sLtSound::FUN_0068c748(f32 value) {
    setMasterGain<&sLtSound::mSeMasterVol>(this, toMasterGain(value));
}

f32 sLtSound::FUN_0068c7c8() {
    return toMasterDecibels(mBgmMasterVol);
}

void sLtSound::FUN_0068ca90(f32 value) {
    setMasterGain<&sLtSound::mBgmMasterVol>(this, toMasterGain(value));
}

f32 sLtSound::FUN_0068c818() {
    return toMasterDecibels(mEnvMasterVol);
}

void sLtSound::FUN_0068cb50(f32 value) {
    setMasterGain<&sLtSound::mEnvMasterVol>(this, toMasterGain(value));
}

f32 sLtSound::FUN_0068cd30() {
    return toMasterDecibels(mVoiceMasterVol);
}

void sLtSound::FUN_0068ce74(f32 value) {
    setMasterGain<&sLtSound::mVoiceMasterVol>(this, toMasterGain(value));
}

f32 sLtSound::FUN_0068cef4() {
    return toMasterDecibels(mSystemMasterVol);
}

void sLtSound::FUN_0068cf8c(f32 value) {
    setMasterGain<&sLtSound::mSystemMasterVol>(this, toMasterGain(value));
}

f32 sLtSound::FUN_0068cca8() {
    return toMasterDecibels(mEventMasterVol);
}

void sLtSound::FUN_0068cd74(f32 value) {
    setMasterGain<&sLtSound::mEventMasterVol>(this, toMasterGain(value));
}

void sLtSound::FUN_0068bc08(f32 value, bool decibels) {
    setMasterGain<&sLtSound::mEventMasterVol>(this, masterGain(value, decibels));
}

void sLtSound::FUN_0068bcf4(f32 value, bool decibels) {
    setMasterGain<&sLtSound::mTotalMasterVol>(this, masterGain(value, decibels));
}

void sLtSound::FUN_0068927c(f32 value, bool decibels) {
    setMasterGain<&sLtSound::mSeMasterVol>(this, masterGain(value, decibels));
}

void sLtSound::FUN_006893a4(f32 value, bool decibels) {
    setMasterGain<&sLtSound::mBgmMasterVol>(this, masterGain(value, decibels));
}

void sLtSound::FUN_0068942c(f32 value, bool decibels) {
    setMasterGain<&sLtSound::mEnvMasterVol>(this, masterGain(value, decibels));
}

#ifdef NON_MATCHING
// The determinant of the three by three matrix of these rows; a macro, because armcc does not put a function in place
// here as the original has it. The name is ours.
#define DETERMINANT(a, b, c, d, e, f, g, h, i) \
    ((a) * (e) * (i) + (b) * (f) * (g) + (c) * (d) * (h) - (c) * (e) * (g) - (a) * (f) * (h) - (b) * (d) * (i))

static const s32 THOUSANDTHS = 1000; // in one; the name is ours

// Whether the number is within a thousandth of the one given in thousandths. The name is ours.
static inline bool isAbout(f32 value, s32 thousandths) {
    s32 n = static_cast<s32>(value * THOUSANDTHS);
    return n >= thousandths - 1 && n <= thousandths + 1;
}

// Differs from the original in which registers hold the numbers and in the order of the instructions, most of it in the
// inverse's arithmetic, and comes out ten words longer.
bool sLtSound::FUN_006894bc(const MtMatrix& value, u32 no) {
    if (no >= LISTENER_COUNT) {
        return false;
    }
    // The second and third rows must each be of length 1.
    f32 second = lengthSq(value.v[1]);
    f32 third = lengthSq(value.v[2]);
    if (!isAbout(second, THOUSANDTHS) || !isAbout(third, THOUSANDTHS) || !isAbout(third + second, 2 * THOUSANDTHS)) {
        return false;
    }
    mListener[no].mMatrix = value;
    // The inverse of the matrix, or the identity where it has none.
    const MtVector4& r0 = value.v[0];
    const MtVector4& r1 = value.v[1];
    const MtVector4& r2 = value.v[2];
    const MtVector4& r3 = value.v[3];
    f32 c00 = DETERMINANT(r1.y, r1.z, r1.w, r2.y, r2.z, r2.w, r3.y, r3.z, r3.w);
    f32 c01 = -DETERMINANT(r0.y, r0.z, r0.w, r2.y, r2.z, r2.w, r3.y, r3.z, r3.w);
    f32 c02 = DETERMINANT(r0.y, r0.z, r0.w, r1.y, r1.z, r1.w, r3.y, r3.z, r3.w);
    f32 c03 = -DETERMINANT(r0.y, r0.z, r0.w, r1.y, r1.z, r1.w, r2.y, r2.z, r2.w);
    f32 det = r0.x * c00 + r1.x * c01 + r2.x * c02 + r3.x * c03;
    MtMatrix out;
    if (det == 0.0f) {
        out = MtMatrix::identity();
    } else {
        f32 scale = 1.0f / det;
        out.v[0].x = c00 * scale;
        out.v[0].y = c01 * scale;
        out.v[0].z = c02 * scale;
        out.v[0].w = c03 * scale;
        out.v[1].x = -DETERMINANT(r1.x, r1.z, r1.w, r2.x, r2.z, r2.w, r3.x, r3.z, r3.w) * scale;
        out.v[1].y = DETERMINANT(r0.x, r0.z, r0.w, r2.x, r2.z, r2.w, r3.x, r3.z, r3.w) * scale;
        out.v[1].z = -DETERMINANT(r0.x, r0.z, r0.w, r1.x, r1.z, r1.w, r3.x, r3.z, r3.w) * scale;
        out.v[1].w = DETERMINANT(r0.x, r0.z, r0.w, r1.x, r1.z, r1.w, r2.x, r2.z, r2.w) * scale;
        out.v[2].x = DETERMINANT(r1.x, r1.y, r1.w, r2.x, r2.y, r2.w, r3.x, r3.y, r3.w) * scale;
        out.v[2].y = -DETERMINANT(r0.x, r0.y, r0.w, r2.x, r2.y, r2.w, r3.x, r3.y, r3.w) * scale;
        out.v[2].z = DETERMINANT(r0.x, r0.y, r0.w, r1.x, r1.y, r1.w, r3.x, r3.y, r3.w) * scale;
        out.v[2].w = -DETERMINANT(r0.x, r0.y, r0.w, r1.x, r1.y, r1.w, r2.x, r2.y, r2.w) * scale;
        out.v[3].x = -DETERMINANT(r1.x, r1.y, r1.z, r2.x, r2.y, r2.z, r3.x, r3.y, r3.z) * scale;
        out.v[3].y = DETERMINANT(r0.x, r0.y, r0.z, r2.x, r2.y, r2.z, r3.x, r3.y, r3.z) * scale;
        out.v[3].z = -DETERMINANT(r0.x, r0.y, r0.z, r1.x, r1.y, r1.z, r3.x, r3.y, r3.z) * scale;
        out.v[3].w = DETERMINANT(r0.x, r0.y, r0.z, r1.x, r1.y, r1.z, r2.x, r2.y, r2.z) * scale;
    }
    mListener[no].mInverse = out;
    return true;
}
#endif

void sLtSound::FUN_0068bd7c(f32 value, bool decibels) {
    setMasterGain<&sLtSound::mVoiceMasterVol>(this, masterGain(value, decibels));
}

void sLtSound::FUN_0068c1e0(f32 value, bool decibels) {
    setMasterGain<&sLtSound::mSystemMasterVol>(this, masterGain(value, decibels));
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

inline void sLtSound::advance(Request*& request) {
    if (++request - mRequest == REQUEST_COUNT) {
        request = mRequest;
    }
}

void sLtSound::FUN_00683558(cResource* se, u32 id, const void* owner, const void* param, u32 unk0, u32 type,
                            u32 command, u32 unk1, u32 unk2) {
    mRequestLock.FUN_0080a9f0();
    Request* request = mpRequestWrite;
    Request* next = request;
    advance(next);
    if (mpRequestRead == next) {
        mRequestLock.FUN_0080aa64();
        return;
    }
    mpRequestWrite = next;
    mRequestLock.FUN_0080aa64();
    request->FUN_0068f62c();
    setResource(request->mpSeRef, se);
    request->mpSe = se;
    request->mId = id;
    request->mpOwner = owner;
    request->mType = type;
    request->mCommand = command;
    request->mParam = *static_cast<const RequestParam*>(param);
    request->unk28 = unk1;
    request->unk2C = unk2;
    request->unk30 = unk0;
}

inline void sLtSound::RequestParam::setJoint(uModel* model, s32 joint) {
    if (model) {
        const MtMatrix& matrix = model->vf4C(joint);
        const MtVector4& position = matrix.v[3];
        mPos = MtFloat3(position.x, position.y, position.z);
        mpModel = model;
    }
    mJoint = joint;
}

// A caller with a single value passes only its address, while the queue always copies the 0x14 bytes of a
// RequestParam, as the original does.
void sLtSound::FUN_0068617c(cResource* se, u32 id, MtObject* owner, s32 pitch, u32 unk) {
    FUN_00683558(se, id, owner, &pitch, unk, 6, 10, 0, 0);
}

void sLtSound::FUN_006880a8(cResource* se, u32 id, MtObject* owner, u32 unk, f32 volume) {
    FUN_00683558(se, id, owner, &volume, unk, 6, 3, 0, 0);
}

void sLtSound::FUN_0068f5c0(cResource* se, u32 id, MtObject* owner, u32 unk) {
    RequestParam param = RequestParam();
    FUN_00683558(se, id, owner, &param, unk, 3, 0, 0, 0);
}

void sLtSound::FUN_006917b8(cResource* se, u32 id, MtObject* owner, u32 unk0, u32 unk1) {
    RequestParam param = RequestParam();
    FUN_00683558(se, id, owner, &param, 0, 1, 0, unk0, unk1);
}

void sLtSound::FUN_00691824(cResource* se, u32 id, MtObject* owner, uModel* model, s32 joint, u32 unk0, u32 unk1) {
    RequestParam param = RequestParam();
    param.setJoint(model, joint);
    FUN_00683558(se, id, owner, &param, 0, 1, 2, unk0, unk1);
}

void sLtSound::FUN_006918d8(cResource* se, u32 id, MtObject* owner, const MtVector3* pos, u32 unk0, u32 unk1) {
    FUN_00683558(se, id, owner, pos, 0, 1, 1, unk0, unk1);
}

void sLtSound::FUN_00683650(cResource* se, u32 id, MtObject* owner, u32 unk) {
    RequestParam param = RequestParam();
    FUN_00687978(se, id, owner, &param, unk, 3, 0, 0, 0);
}

void sLtSound::FUN_00684818(cResource* se, u32 id, MtObject* owner, u32 unk) {
    RequestParam param = RequestParam();
    FUN_00687978(se, id, owner, &param, unk, 4, -1, 0, 0);
}

void sLtSound::FUN_00686000(cResource* se, u32 id, MtObject* owner, u32 unk0, u32 unk1) {
    RequestParam param = RequestParam();
    FUN_00687978(se, id, owner, &param, 0, 1, 0, unk0, unk1);
}

void sLtSound::FUN_0068606c(cResource* se, u32 id, MtObject* owner, uModel* model, s32 joint, u32 unk0, u32 unk1) {
    RequestParam param = RequestParam();
    param.setJoint(model, joint);
    FUN_00687978(se, id, owner, &param, 0, 1, 2, unk0, unk1);
}

void sLtSound::FUN_00686120(cResource* se, u32 id, MtObject* owner, const MtVector3* pos, u32 unk0, u32 unk1) {
    FUN_00687978(se, id, owner, pos, 0, 1, 1, unk0, unk1);
}

void sLtSound::FUN_00685a24(cResource* se, u32 id, MtObject* owner, u32 unk) {
    RequestParam param = RequestParam();
    FUN_00687978(se, id, owner, &param, unk, 5, -1, 0, 0);
}

void sLtSound::FUN_0068c16c(cResource* se, u32 id, MtObject* owner, s32 value, u32 unk) {
    ValueParam param;
    memset(&param, 0, sizeof(param));
    param.mValue = value;
    FUN_00687978(se, id, owner, &param, unk, 6, 20, 0, 0);
}

void sLtSound::FUN_0068651c() {
    FUN_00688144(0, -1, -1, false);
}

void sLtSound::FUN_00691ac8() {
    FUN_00685a90(0, -1, -1, false);
}

void sLtSound::FUN_00689304(cResource* se, u32 id, MtObject* owner, s32 pitch, u32 unk) {
    FUN_00687978(se, id, owner, &pitch, unk, 6, 10, 0, 0);
}

void sLtSound::FUN_0068bc94(cResource* se, u32 id, MtObject* owner, u32 unk, f32 volume) {
    FUN_00687978(se, id, owner, &volume, unk, 6, 3, 0, 0);
}

void sLtSound::FUN_0068aedc(uSoundSequence::Channel* channel, f32 volume) {
    FUN_00683558(0, -1, channel, &volume, 0, 6, 1, 0, 0);
}

void sLtSound::FUN_0068c6a0(uSoundSequence::Channel* channel, f32 brightness) {
    FUN_00683558(0, -1, channel, &brightness, 0, 6, 22, 0, 0);
}

void sLtSound::FUN_0068cf38(uSoundSequence::Channel* channel, f32 reverb) {
    FUN_00683558(0, -1, channel, &reverb, 0, 6, 21, 0, 0);
}

// 00687a9c. Not matched: the original reads the voice's owner only after it has compared the resource and the number,
// and saves one register more.
#ifdef NON_MATCHING
u8 sLtSound::FUN_00687a9c(const cResource* resource, s32 id, s32 owner) {
    if (!resource && id == -1 && owner == -1) {
        return 0;
    }
    for (u32 i = 0; i < mStreamVoiceNum; ++i) {
        StreamVoice& voice = mStreamVoice[i];
        if (voice.isInUse() && voice.matches(resource, id, owner)) {
            return mStreamVoice[i].mState;
        }
    }
    return 0;
}
#endif

void sLtSound::FUN_00688054(uSoundSequence::Channel* channel, s32 value) {
    FUN_00683558(0, -1, channel, &value, 0, 6, 7, 0, 0);
}

void sLtSound::FUN_00689cc8(uSoundSequence::Channel* channel, s32 value) {
    FUN_00683558(0, -1, channel, &value, 0, 6, 9, 0, 0);
}

void sLtSound::FUN_00684884(u32 value, u32 bus, u32 time) {
    mReverbControl.change(value, bus, time);
}

void sLtSound::FUN_0068ae94() {
    if (!unk97DC && !unk97DD) {
        publishRequests();
    }
}

// 00688320. Not matched: the original keeps the word with the number of voices and the voice it compares in each
// other's registers.
#ifdef NON_MATCHING
void sLtSound::FUN_00688320(SndVoice* sndVoice, Voice* voice) {
    mpInstance->unk9870.FUN_0080a9f0();
    for (u32 i = 0; i < voice->mSndVoiceNum; ++i) {
        if (voice->mpSndVoice[i] && voice->mpSndVoice[i] == sndVoice) {
            voice->mpSndVoice[i] = 0;
            voice->vf0C();
            break;
        }
    }
    mpInstance->unk9870.FUN_0080aa64();
}
#endif

void sLtSound::FUN_00689360() {
    mPauseRequest = true;
    while (!mPaused) {
        sleepFor(milliSeconds(1));
    }
}

void sLtSound::FUN_0068a650() {
    mPauseRequest = false;
    while (mPaused) {
        sleepFor(milliSeconds(1));
    }
}

void sLtSound::vf18() {
    if (isShared()) {
        mCriticalSection.FUN_0080a9f0();
    }
    FUN_00687c80();
    FUN_0068d0c0();
    if (isShared()) {
        mCriticalSection.FUN_0080aa64();
    }
}

void sLtSound::FUN_00690f18(s32 note, uSoundSequence::Channel* channel) {
    RequestParam param = RequestParam();
    FUN_00683558(0, note, channel, &param, 0, 3, 1, 0, 0);
}

sLtSound::Request::Request() {
    mpSe = 0;
    mId = 0;
    mpOwner = 0;
    mType = 0;
    mCommand = 0;
    unk30 = 0;
    mParam.reset();
    mpSeRef = 0;
    mpBankRef = 0;
    FUN_0068f62c();
}

// 006836bc. Not matched: the original sets the second reset's arguments before it clears the members and keeps
// mParam's address from the first; here the address is formed again, one instruction more.
#ifdef NON_MATCHING
sLtSound::StreamRequest::StreamRequest() : mpSe(0), mId(0), mpOwner(0), mType(0), mCommand(0), unk30(0) {
    mParam.reset();
    mpSeRef = 0;
    clear();
}
#endif

void sLtSound::FUN_00684928() {
    mRequestLock.FUN_0080a9f0();
    unk92F0.FUN_0080a9f0();
    Request* request = mpRequestRead;
    while (request != mpRequestWrite) {
        request->FUN_0068f62c();
        advance(request);
    }
    mpRequestRead = mpRequestWrite = unk9330 = request;
    unk92F0.FUN_0080aa64();
    mRequestLock.FUN_0080aa64();
}

// 00687b90. Not matched: the original keeps both locks' addresses in registers and releases
// mpSeRef through its offset; here the first address is kept on the stack and mpSeRef's is formed first.
#ifdef NON_MATCHING
void sLtSound::FUN_00687b90() {
    unk92E4.FUN_0080a9f0();
    unk92FC.FUN_0080a9f0();
    StreamRequest* request = mpStreamRequestRead;
    while (request != mpStreamRequestWrite) {
        request->clear();
        if (++request - mStreamRequest == STREAM_REQUEST_COUNT) {
            request = mStreamRequest;
        }
    }
    mpStreamRequestRead = mpStreamRequestWrite = unk933C = request;
    unk92FC.FUN_0080aa64();
    unk92E4.FUN_0080aa64();
}
#endif

void sLtSound::Request::FUN_0068f62c() {
    mpSe = 0;
    mId = 0;
    mpOwner = 0;
    mType = 0;
    mCommand = 0;
    unk30 = 0;
    mParam.reset();
    releaseResource(mpSeRef);
    releaseResource(mpBankRef);
    unk3C = 0;
}

void sLtSound::FUN_00691690(rLtSoundBank* bank, u32 program, u32 region, s32 pan, u32 priority,
                            uSoundSequence::Channel* channel, u32 velocity, u32 note, u32 category, f32 volume,
                            f32 pitch) {
    NoteParam param;
    memset(&param, 0, sizeof(param));
    if (!bank) {
        return;
    }
    param.mVolume = volume;
    param.mPitch = pitch;
    param.mProgram = program | (region << 16);
    param.mVelocity = velocity | (pan << 16) | (category << 24);
    mRequestLock.FUN_0080a9f0();
    Request* request = mpRequestWrite;
    Request* next = request;
    advance(next);
    if (mpRequestRead == next) {
        mRequestLock.FUN_0080aa64();
        return;
    }
    mpRequestWrite = next;
    mRequestLock.FUN_0080aa64();
    request->FUN_0068f62c();
    setResource(request->mpBankRef, bank);
    request->mPriority = priority;
    request->mId = note;
    request->mpOwner = channel;
    memcpy(&request->mParam, &param, sizeof(param));
    request->mType = 2;
    request->mCommand = 0;
}

// Ask a voice's filter for a value of its setting, and mark it if that changes anything. The names are ours.
static inline void askOn(sLtSound::Unk0068a1dc& filter) {
    if (filter.mAsked.mOn != true) {
        filter.mAsked.mOn = true;
        filter.mChanged = true;
    }
}
static inline void askOff(sLtSound::Unk0068a1dc& filter) {
    if (filter.mAsked.mOn == true) {
        filter.mAsked.mOn = false;
        filter.mChanged = true;
    }
}
template <class T>
static inline void askValue(sLtSound::Unk0068a1dc& filter, T sLtSound::Unk0068a1dc::Setting::* member, T value) {
    if (filter.mAsked.*member != value) {
        filter.mAsked.*member = value;
        filter.mChanged = true;
    }
}
static inline void askShape(sLtSound::Unk0068a1dc& filter, u32 type, f32 frequency, f32 gain, f32 q) {
    askValue(filter, &sLtSound::Unk0068a1dc::Setting::mType, type);
    askValue(filter, &sLtSound::Unk0068a1dc::Setting::mFrequency, static_cast<u32>(frequency));
    askValue(filter, &sLtSound::Unk0068a1dc::Setting::mGain, gain);
    askValue(filter, &sLtSound::Unk0068a1dc::Setting::mQ, q);
}

void sLtSound::Voice::FUN_0068da8c() {
    for (u32 i = 0; i < mSndVoiceNum; ++i) {
        if (mpSndVoice[i]) {
            if (mFilterOn) {
                askOn(mVoiceFilter[i]);
                askShape(mVoiceFilter[i], mFilterType, mFilterFreq, mFilterGain, mFilterQ);
            } else {
                askOff(mVoiceFilter[i]);
            }
            mVoiceFilter[i].update();
        }
    }
}

sLtSound::Unk0068a1dc::Unk0068a1dc() : mpVoice(0) {
}

// The sample rate of the sound library's output. The names of these constants are ours.
static const f32 SAMPLE_RATE = 32728.0f;
static const f32 HIGHEST_FREQUENCY = SAMPLE_RATE / 2 - 100.0f; // that a filter is set to
// One, as the two filters of a voice take it.
static const f32 ONE_POLE_FIXED_ONE = 32768.0f;
static const f32 BIQUAD_FIXED_ONE = 16384.0f;
static const f32 SQRT_HALF = 0.70710677f;

// The amplitude that a shelving or peaking filter is worked out from. The name is ours.
static inline f32 filterAmplitude(f32 decibels) {
    return powf(10.0f, decibels / 40.0f);
}

// 00689d18. Not matched: the original keeps the angle in s0 until the type is known and divides by the sample rate
// there; ours keeps it in a saved register, and several cases use other registers.
#ifdef NON_MATCHING
void sLtSound::Unk0068a1dc::FUN_00689d18(const Setting& setting) {
    mSetting = setting;
    if (!mSetting.mOn) {
        mpVoice->FUN_003a56ac(0);
        return;
    }
    f32 frequency = mSetting.mFrequency;
    frequency = frequency > HIGHEST_FREQUENCY ? HIGHEST_FREQUENCY : frequency;
    f32 omega = frequency * (MT_PI * 2.0f) / SAMPLE_RATE;
    switch (mSetting.mType) {
        case TYPE_ONE_POLE: {
            f32 pole = 2.0f - cosf(omega);
            s16 coefficients[2];
            coefficients[0] = (pole + 1.0f) * ONE_POLE_FIXED_ONE;
            coefficients[1] = pole * -ONE_POLE_FIXED_ONE;
            mpVoice->FUN_003a5d9c(coefficients);
            mpVoice->FUN_003a56ac(1);
            break;
        }
        case TYPE_PEAKING: {
            f32 sn = sinf(omega);
            f32 cs = cosf(omega);
            f32 alpha = sn / (mSetting.mQ * 2.0f);
            f32 a = filterAmplitude(mSetting.mGain);
            FUN_00689f98(alpha / a + 1.0f, cs * -2.0f, 1.0f - alpha / a, alpha * a + 1.0f, cs * -2.0f,
                         1.0f - alpha * a);
            break;
        }
        case TYPE_LOW_SHELF:
            FUN_0068a110(omega);
            break;
        case TYPE_HIGH_PASS: {
            f32 sn = sinf(omega);
            f32 cs = cosf(omega);
            f32 alpha = sn * SQRT_HALF;
            f32 half = (cs + 1.0f) * 0.5f;
            FUN_00689f98(alpha + 1.0f, cs * -2.0f, 1.0f - alpha, half, -1.0f - cs, half);
            break;
        }
        case TYPE_HIGH_SHELF:
            FUN_0068a044(omega);
            break;
        case TYPE_LOW_PASS: {
            f32 sn = sinf(omega);
            f32 cs = cosf(omega);
            f32 alpha = sn * SQRT_HALF;
            f32 rest = 1.0f - cs;
            f32 half = rest * 0.5f;
            FUN_00689f98(alpha + 1.0f, cs * -2.0f, 1.0f - alpha, half, rest, half);
            break;
        }
    }
}
#endif

void sLtSound::Unk0068a1dc::FUN_00689f98(f32 a0, f32 a1, f32 a2, f32 b0, f32 b1, f32 b2) {
    f32 scale = 1.0f / a0;
    s16 coefficients[5];
    coefficients[0] = b0 * scale * BIQUAD_FIXED_ONE;
    coefficients[1] = b1 * scale * BIQUAD_FIXED_ONE;
    coefficients[2] = b2 * scale * BIQUAD_FIXED_ONE;
    coefficients[3] = a1 * scale * -BIQUAD_FIXED_ONE;
    coefficients[4] = a2 * scale * -BIQUAD_FIXED_ONE;
    mpVoice->FUN_003a5ddc(coefficients);
    mpVoice->FUN_003a56ac(2);
}

void sLtSound::Unk0068a1dc::FUN_0068a044(f32 omega) {
    f32 sn = sinf(omega);
    f32 cs = cosf(omega);
    f32 alpha = sn * SQRT_HALF;
    f32 a = filterAmplitude(mSetting.mGain);
    f32 root = 2.0f * sqrtf(a);
    f32 beta = root * alpha;
    f32 b0 = ((a + 1.0f) + (a - 1.0f) * cs + beta) * a;
    f32 b1 = ((a - 1.0f) + (a + 1.0f) * cs) * (a * -2.0f);
    f32 b2 = ((a + 1.0f) + (a - 1.0f) * cs - beta) * a;
    f32 a0 = (a + 1.0f) - (a - 1.0f) * cs + beta;
    f32 a1 = ((a - 1.0f) - (a + 1.0f) * cs) * 2.0f;
    f32 a2 = (a + 1.0f) - (a - 1.0f) * cs - beta;
    FUN_00689f98(a0, a1, a2, b0, b1, b2);
}

void sLtSound::Unk0068a1dc::FUN_0068a110(f32 omega) {
    f32 sn = sinf(omega);
    f32 cs = cosf(omega);
    f32 alpha = sn * SQRT_HALF;
    f32 a = filterAmplitude(mSetting.mGain);
    f32 root = 2.0f * sqrtf(a);
    f32 beta = root * alpha;
    f32 b0 = ((a + 1.0f) - (a - 1.0f) * cs + beta) * a;
    f32 b1 = ((a - 1.0f) - (a + 1.0f) * cs) * (a * 2.0f);
    f32 b2 = ((a + 1.0f) - (a - 1.0f) * cs - beta) * a;
    f32 a0 = (a + 1.0f) + (a - 1.0f) * cs + beta;
    f32 a1 = ((a - 1.0f) + (a + 1.0f) * cs) * -2.0f;
    f32 a2 = (a + 1.0f) + (a - 1.0f) * cs - beta;
    FUN_00689f98(a0, a1, a2, b0, b1, b2);
}

// Keeps a gain that a fade moves within its limits. The name is ours.
static inline void limitFadeGain(f32& gain) {
    if (gain > MASTER_MAX_GAIN) {
        gain = MASTER_MAX_GAIN;
    } else {
        gain = MtMax(gain, 0.0f);
    }
}

// 0068374c. Not matched: the original has the second test and the silencing of the third state after the return and
// writes the two volumes once, at the end of the other states' code; ours writes them after the third state's.
#ifdef NON_MATCHING
void sLtSound::StreamVoice::FUN_0068374c() {
    switch (unk1FD) {
        case 1:
        case 2:
            unk208 += unk210 * unk220;
            unk20C += unk214 * unk220;
            if ((unk210 > 0.0f && unk208 >= unk200) || (unk214 > 0.0f && unk20C >= unk204) ||
                (unk210 < 0.0f && unk208 <= unk200) || (unk214 < 0.0f && unk20C <= unk204)) {
                unk208 = unk200;
                unk20C = unk204;
                unk1FD = 0;
            }
            limitFadeGain(unk208);
            limitFadeGain(unk20C);
            break;
        case 3:
            unk208 += unk210 * unk220;
            unk20C += unk214 * unk220;
            if ((unk210 < 0.0f && unk208 <= 0.0f) || (unk214 < 0.0f && unk20C <= 0.0f)) {
                unk208 = 0.0f;
                unk20C = 0.0f;
                unk1FD = 0;
                mRequested = 2;
            }
            break;
        default:
            return;
    }
    unk70 = unk208;
    unk84 = unk20C;
}
#endif

// 00687c80. Not matched: the original calls FUN_00684928 and FUN_0068f774 here; with only these calls of them in the
// file the compiler puts them in place.
#ifdef NON_MATCHING
void sLtSound::FUN_00687c80() {
    unk9870.FUN_0080a9f0();
    FUN_00684928();
    FUN_00687b90();
    for (u32 i = 0; i < SE_VOICE_COUNT; ++i) {
        mSeVoice[i].vf0C();
    }
    for (u32 i = 0; i < STREAM_VOICE_COUNT; ++i) {
        mStreamVoice[i].stopAndWait();
    }
    releaseResource(mpCurveSet);
    releaseResource(mpDirectionalSet);
    unk9870.FUN_0080aa64();
}
#endif

#ifdef NON_MATCHING
// 006883e0, 548 bytes. Not matched: the original sets the result of taking the lock to 1 before the loop and clears it
// after the loop, where the compiler here sets it after the loop and clears it inside, and it has the pointer to the
// lock in ip, which here is in r3.
void sLtSound::FUN_006883e0() {
    mTaskLock.FUN_0080a9f0();
    for (u32 i = 0; i < TASK_COUNT; ++i) {
        if (mTask[i].mpObject) {
            (mTask[i].mpObject->*mTask[i].mpFunc)();
        }
    }
    mTaskLock.FUN_0080aa64();
    if (!unk9870.tryEnter()) {
        return;
    }
    unk97D4 = FUN_00271744();
    FUN_00684a1c();
    for (u32 i = 0; i < mSeVoiceNum; ++i) {
        mSeVoice[i].applyRequest();
        mSeVoice[i].FUN_006908e8();
    }
    FUN_00685c64();
    for (u32 i = 0; i < STREAM_VOICE_COUNT; ++i) {
        mStreamVoice[i].FUN_00683d38();
    }
    unk97D0 = unk97CC;
    unk9870.FUN_0080aa64();
}
#endif

void sLtSound::FUN_00685c64() {
    for (u32 i = 0; i < mStreamVoiceNum; ++i) {
        StreamVoice& voice = mStreamVoice[i];
        u32 request = voice.mRequested;
        voice.mRequested = 0;
        switch (request) {
            case 5:
                if (!voice.mState) {
                    voice.mState = 3;
                }
                break;
            case 1:
                voice.vf08();
                break;
            case 3:
                if (voice.mState == 1) {
                    voice.pause();
                    break;
                }
                // a sound that does not play is stopped instead
            case 2:
                voice.vf0C();
                break;
            case 4:
                voice.vf18();
                break;
        }
        mStreamVoice[i].vf10();
    }
}

void sLtSound::FUN_00691934() {
    unk9870.FUN_0080a9f0();
    for (u32 i = 0; i < mSeVoiceNum; ++i) {
        if (!unk97DC) {
            mSeVoice[i].unkA4 &= ~Voice::PAUSE_UNK4;
        }
        if (!unk97DD) {
            mSeVoice[i].unkA4 &= ~Voice::PAUSE_UNK8;
        }
        if (mSeVoice[i].unkA4 == 0) {
            mSeVoice[i].FUN_0068e318();
        }
    }
    for (u32 i = 0; i < mStreamVoiceNum; ++i) {
        if (!unk97DC) {
            mStreamVoice[i].unkA4 &= ~Voice::PAUSE_UNK4;
        }
        if (!unk97DD) {
            mStreamVoice[i].unkA4 &= ~Voice::PAUSE_UNK8;
        }
        if (mStreamVoice[i].unkA4 == 0) {
            mStreamVoice[i].vf18();
        }
    }
    unk9870.FUN_0080aa64();
}
