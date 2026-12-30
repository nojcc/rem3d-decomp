#include "engine/rLtSoundCategoryFilter.h"

#include "engine/MtPropertyList.h"

rLtSoundCategoryFilter::MyDTI rLtSoundCategoryFilter::DTI("rLtSoundCategoryFilter", dtiOf<cResource>(),
                                                          sizeof(rLtSoundCategoryFilter));
rLtSoundCategoryFilter::cCategoryFilterData::MyDTI
    rLtSoundCategoryFilter::cCategoryFilterData::DTI("rLtSoundCategoryFilter::cCategoryFilterData", dtiOf<MtObject>(),
                                                     sizeof(rLtSoundCategoryFilter::cCategoryFilterData));

#ifdef NON_MATCHING
// The constructor is put inline here; the original calls it.
MT_NEW_INSTANCE(rLtSoundCategoryFilter::cCategoryFilterData)

// Four words differ: the original loads the 1 that the version and mAutoDelete take before it stores the magic number,
// and into another register.
MT_NEW_INSTANCE(rLtSoundCategoryFilter)
#endif

// What a new setting starts with.
extern const bool DAT_0083c180;
extern const u32 DAT_0083c184;
extern const u32 DAT_0083c188;
extern const f32 DAT_0083c18c;
extern const f32 DAT_0083c190;

rLtSoundCategoryFilter::cCategoryFilterData::cCategoryFilterData() : mNo(-1), mCategory(0), mParam(), mName("NONE") {
    mParam.mEnable = DAT_0083c180;
    mParam.mType = DAT_0083c184;
    mParam.mFreq = DAT_0083c188;
    mParam.mGain = DAT_0083c18c;
    mParam.mQ = DAT_0083c190;
}

void rLtSoundCategoryFilter::cCategoryFilterData::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mId", &mNo));
    list->FUN_002234b8(MtProperty(this, "mCategory", &mCategory));
    list->FUN_002234b8(MtProperty(this, "mEnable", &mParam.mEnable));
    list->FUN_002234b8(MtProperty(this, "mType", &mParam.mType));
    list->FUN_002234b8(MtProperty(this, "mFreq", &mParam.mFreq));
    list->FUN_002234b8(MtProperty(this, "mGain", &mParam.mGain));
    list->FUN_002234b8(MtProperty(this, "mQ", &mParam.mQ));
}

void rLtSoundCategoryFilter::cCategoryFilterData::vf18(const Param* param, u32 no, u32 category, const MtString& name) {
    if (!param) {
        return;
    }
    mNo = no;
    mParam = *param;
    mName = name;
    mCategory = category;
}

void rLtSoundCategoryFilter::vf10(MtPropertyList* list) {
    cResource::vf10(list);
}

rLtSoundCategoryFilter::~rLtSoundCategoryFilter() {
    mData.deleteAll();
    operator delete(mpIdTable);
}

#ifdef NON_MATCHING
// The original is 152 bytes and this is 180: it reads the length of the list once, for the end of the loop and for
// the range check of each element, and it returns what the table leads to without testing it for null.
rLtSoundCategoryFilter::cCategoryFilterData* rLtSoundCategoryFilter::FUN_00317480(s32 no) {
    if (mpIdTable) {
        if (no < mIdNum) {
            u16 index = mpIdTable[no];
            if (index != LT_SOUND_NO_ID) {
                return static_cast<cCategoryFilterData*>(mData.get(index));
            }
        }
    } else {
        for (u32 i = 0; i < mData.mLength; i++) {
            cCategoryFilterData* data = static_cast<cCategoryFilterData*>(mData.get(i));
            if (data && data->mNo == no) {
                return data;
            }
        }
    }
    return 0;
}
#endif
