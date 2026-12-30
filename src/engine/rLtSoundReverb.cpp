#include "engine/rLtSoundReverb.h"

#include "engine/MtPropertyList.h"

rLtSoundReverb::MyDTI rLtSoundReverb::DTI("rLtSoundReverb", dtiOf<cResource>(), sizeof(rLtSoundReverb));
rLtSoundReverb::cSoundReverbData::MyDTI rLtSoundReverb::cSoundReverbData::DTI("rLtSoundReverb::cSoundReverbData",
                                                                              dtiOf<MtObject>(),
                                                                              sizeof(rLtSoundReverb::cSoundReverbData));

MT_NEW_INSTANCE(rLtSoundReverb::cSoundReverbData)

#ifdef NON_MATCHING
// Four words differ: the original loads the 1 that the version and mAutoDelete take before it stores the magic number,
// and into another register.
MT_NEW_INSTANCE(rLtSoundReverb)
#endif

// What a new setting starts with.
extern const f32 DAT_0083c194;
extern const u32 DAT_0083c198;
extern const u32 DAT_0083c19c;
extern const u32 DAT_0083c1a0;
extern const u32 DAT_0083c1a4;
extern const f32 DAT_0083c1a8;
extern const f32 DAT_0083c1ac;
extern const f32 DAT_0083c1b0;
extern const f32 DAT_0083c1b4;

rLtSoundReverb::cSoundReverbData::cSoundReverbData() : mNo(-1), mParam(), mName("NONE") {
    mOutputLevel = DAT_0083c194;
    mParam.mInitialDelay = DAT_0083c198;
    mParam.mReverbDelay = DAT_0083c19c;
    mParam.mRoomSize = DAT_0083c1a0;
    mParam.mReverbTime = DAT_0083c1a4;
    mParam.mHighDamping = DAT_0083c1a8;
    mParam.mDensity = DAT_0083c1ac;
    mParam.mERLevel = DAT_0083c1b0;
    mParam.mFRLevel = DAT_0083c1b4;
}

void rLtSoundReverb::cSoundReverbData::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mId", &mNo));
    list->FUN_002234b8(MtProperty(this, "mOutputLevel", &mOutputLevel));
    list->FUN_002234b8(MtProperty(this, "mInitialDelay", &mParam.mInitialDelay));
    list->FUN_002234b8(MtProperty(this, "mReverbDelay", &mParam.mReverbDelay));
    list->FUN_002234b8(MtProperty(this, "mRoomSize", &mParam.mRoomSize));
    list->FUN_002234b8(MtProperty(this, "mReverbTime", &mParam.mReverbTime));
    list->FUN_002234b8(MtProperty(this, "mHighDamping", &mParam.mHighDamping));
    list->FUN_002234b8(MtProperty(this, "mDensity", &mParam.mDensity));
    list->FUN_002234b8(MtProperty(this, "mERLevel", &mParam.mERLevel));
    list->FUN_002234b8(MtProperty(this, "mFRLevel", &mParam.mFRLevel));
}

void rLtSoundReverb::cSoundReverbData::vf18(const Param* param, u32 no, const MtString& name, f32 outputLevel) {
    if (!param) {
        return;
    }
    mNo = no;
    mOutputLevel = outputLevel;
    mParam = *param;
    mName = name;
}

void rLtSoundReverb::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mReverb", mData));
    cResource::vf10(list);
}

rLtSoundReverb::~rLtSoundReverb() {
    mData.deleteAll();
    operator delete(mpIdTable);
}

#ifdef NON_MATCHING
// The original is 152 bytes and this is 180: it reads the length of the list once, for the end of the loop and for
// the range check of each element, and it returns what the table leads to without testing it for null.
rLtSoundReverb::cSoundReverbData* rLtSoundReverb::FUN_00230e5c(s32 no) {
    if (mpIdTable) {
        if (no < mIdNum) {
            u16 index = mpIdTable[no];
            if (index != LT_SOUND_NO_ID) {
                return static_cast<cSoundReverbData*>(mData.get(index));
            }
        }
    } else {
        for (u32 i = 0; i < mData.mLength; i++) {
            cSoundReverbData* data = static_cast<cSoundReverbData*>(mData.get(i));
            if (data && data->mNo == no) {
                return data;
            }
        }
    }
    return 0;
}
#endif
