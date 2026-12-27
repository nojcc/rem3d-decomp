#include "engine/sLtSound.h"

sLtSound::CategoryFilter::~CategoryFilter() {
}

MT_NEW_INSTANCE(sLtSound::Reverb)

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
