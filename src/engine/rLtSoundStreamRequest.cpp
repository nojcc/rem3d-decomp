#include "engine/rLtSoundStreamRequest.h"

rLtSoundStreamRequest::MyDTI rLtSoundStreamRequest::DTI("rLtSoundStreamRequest", dtiOf<cResource>(),
                                                        sizeof(rLtSoundStreamRequest));

MT_NEW_INSTANCE(rLtSoundStreamRequest)

#ifdef NON_MATCHING
// The releasing is put inline here; the original calls it.
rLtSoundStreamRequest::~rLtSoundStreamRequest() {
    DTI.FUN_008048e0()->memFree(mpIdTable);
    FUN_003142f0();
}
#endif

void rLtSoundStreamRequest::FUN_003142f0() {
    if (mpData) {
        DTI.FUN_008048e0()->memFree(mpData);
    } else {
        mBanks.release();
        DTI.FUN_008048e0()->memFree(mpRequest);
        DTI.FUN_008048e0()->memFree(unk80);
    }
    delete[] mpStreams;
    mpStreams = 0;
    unk80 = 0;
    mpData = 0;
    mpRequest = 0;
    mRequestNum = 0;
    unk8C = 0;
}

void rLtSoundStreamRequest::FUN_003145fc() {
    u32 max = 0;
    for (u32 i = 0; i < mRequestNum; i++) {
        if (mpRequest[i].mId > max) {
            max = mpRequest[i].mId;
        }
    }
    mIdNum = max + 1;
    DTI.FUN_008048e0()->memFree(mpIdTable);
    mpIdTable = static_cast<u16*>(DTI.FUN_008048e0()->memAlloc(mIdNum * sizeof(u16), 16));
    memset(mpIdTable, -1, mIdNum * sizeof(u16));
    for (u32 i = 0; i < mRequestNum; i++) {
        if (mpRequest[i].mId != LT_SOUND_NO_ID) {
            mpIdTable[mpRequest[i].mId] = i;
        }
    }
}
