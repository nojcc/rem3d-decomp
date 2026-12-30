#include "engine/rSoundMotionSe.h"

#include "engine/LtSoundFile.h"
#include "engine/MtNew.h"
#include "engine/MtPropertyList.h"
#include "engine/Unk001e6d3c.h"
#include "engine/sResource.h"

rSoundMotionSe::MyDTI rSoundMotionSe::DTI("rSoundMotionSe", dtiOf<cResource>(), sizeof(rSoundMotionSe));
rSoundMotionSe::cSoundMotionSeData::MyDTI
    rSoundMotionSe::cSoundMotionSeData::DTI("rSoundMotionSe::cSoundMotionSeData", dtiOf<MtObject>(),
                                            sizeof(rSoundMotionSe::cSoundMotionSeData));

MT_NEW_INSTANCE(rSoundMotionSe::cSoundMotionSeData)

#ifdef NON_MATCHING
// Three words differ: the original loads the 1 of mAutoDelete after it has cleared mIdNum, into the register that
// held the zero.
MT_NEW_INSTANCE(rSoundMotionSe)
#endif

void rSoundMotionSe::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mMotionSe", mData));
    cResource::vf10(list);
}

void rSoundMotionSe::cSoundMotionSeData::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Comment", &mComment));
    list->FUN_002234b8(MtProperty(this, "SoundRequest", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&cSoundMotionSeData::FUN_00232a88),
                                  static_cast<MtProperty::SetResource>(&cSoundMotionSeData::FUN_00232a90)));
    list->FUN_002234b8(MtProperty(this, "UniqueID", &mParam.mUniqueID));
    list->FUN_002234b8(MtProperty(this, "SeReqID", &mParam.mSeReqID));
    list->FUN_002234b8(MtProperty(this, "SeJointID", &mParam.mSeJointID));
    list->FUN_002234b8(MtProperty(this, "SeJointAttachFlag", &mParam.mSeJointAttachFlag));
    list->FUN_002234b8(MtProperty(this, "UpOfsetY", &mParam.mUpOfsetY));
    list->FUN_002234b8(MtProperty(this, "DownOfsetY", &mParam.mDownOfsetY));
    list->FUN_002234b8(MtProperty(this, "FreeWork", &mParam.mFreeWork));
}

cResource* rSoundMotionSe::cSoundMotionSeData::FUN_00232a88() {
    return mpSoundRequest;
}

void rSoundMotionSe::cSoundMotionSeData::FUN_00232a90(cResource* request) {
    releaseResource(mpSoundRequest);
    if (request) {
        request->FUN_00697924();
        mpSoundRequest = request;
        strcpy(mPath, request->mPath);
    }
}

rSoundMotionSe::cSoundMotionSeData::cSoundMotionSeData() {
    mParam.mFreeWork = 0;
    mParam.mUniqueID = -1;
    mParam.mSeJointID = -1;
    mParam.mSeReqID = 0;
    mParam.mSeJointAttachFlag = true;
    mParam.mUpOfsetY = 10.0f;
    mParam.mDownOfsetY = -10.0f;
    strcpy(mPath, "NONE\n");
    mpSoundRequest = 0;
    mComment = "NONE";
}

rSoundMotionSe::cSoundMotionSeData* rSoundMotionSe::FUN_00232700(u32 index) {
    u32 length = mData.mLength;
    if (length == 0 || index >= length) {
        return 0;
    }
    return static_cast<cSoundMotionSeData*>(mData.mpArray[index]);
}

// The flag of the attribute bits, moved down to 0 or 1. The name is ours.
static inline u32 getAttrBit(const cResource* resource, u32 no) {
    u32 bit = resource->mAttr & (1 << no);
    return bit >> no;
}

inline void rSoundMotionSe::createIdTable() {
    u32 count = mData.mLength;
    u32 max = 0;
    for (u32 i = 0; i < count; i++) {
        cSoundMotionSeData* data = static_cast<cSoundMotionSeData*>(mData.mpArray[i]);
        if (data && static_cast<u16>(data->mParam.mUniqueID) > max) {
            max = static_cast<u16>(data->mParam.mUniqueID);
        }
    }
    releaseIdTable();
    mIdNum = max + 1;
    mpIdTable = new ((Unk00722300())) u16[mIdNum];
    memset(mpIdTable, LT_SOUND_NO_ID, mIdNum * sizeof(u16));
    for (u32 i = 0; i < count; i++) {
        cSoundMotionSeData* data = static_cast<cSoundMotionSeData*>(mData.mpArray[i]);
        if (data) {
            mpIdTable[data->mParam.mUniqueID] = i;
        }
    }
}

#ifdef NON_MATCHING
// Five words differ, where the first loop takes a sound from the list: the original compares before it gives the
// pointer its 0, which it copies from a register that holds one (movcs r4, r9). This clears the pointer first.
bool rSoundMotionSe::vf2C(MtStream& stream) {
    Unk001e6d3c reader;
    if (!reader.FUN_001e6d3c(stream, VERSION, &mData, 0)) {
        return false;
    }
    s32 num = mData.mLength;
    for (s32 i = 0; i < num; i++) {
        cSoundMotionSeData* data = getData(i);
        if (data && data->mpSoundRequest && getAttrBit(data->mpSoundRequest, 3)) {
            cResource* request = FUN_006a3634(sResource::mpInstance, data->mpSoundRequest, 1);
            data->FUN_00232a90(request);
            if (request) {
                request->FUN_00697960();
            }
        }
    }
    createIdTable();
    return true;
}
#endif

rSoundMotionSe::cSoundMotionSeData* rSoundMotionSe::FUN_00232c44(u16 id) {
    if (id >= mIdNum) {
        return 0;
    }
    u32 index = mpIdTable[id];
    if (index == LT_SOUND_NO_ID) {
        return 0;
    }
    return getData(index);
}

rSoundMotionSe::~rSoundMotionSe() {
    releaseIdTable();
    mData.deleteAll();
}
