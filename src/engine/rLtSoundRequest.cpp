#include "engine/rLtSoundRequest.h"

#include "engine/MtStream.h"
#include "engine/Unk001de250.h"
#include "engine/sResource.h"
#include <string.h>

rLtSoundRequest::MyDTI rLtSoundRequest::DTI("rLtSoundRequest", dtiOf<cResource>(), sizeof(rLtSoundRequest));

MT_NEW_INSTANCE(rLtSoundRequest)

// What the file starts with. The names are ours.
static const u32 REQUEST_MAGIC = 0x51455253; // "SREQ"
static const u32 REQUEST_VERSION = 6;

rLtSoundRequest::~rLtSoundRequest() {
    operator delete(mpIdTable);
    FUN_0024ef08();
}

void rLtSoundRequest::FUN_0024ef08() {
    if (mpData) {
        releaseBanks();
        operator delete(mpData);
    } else {
        for (u32 i = 0; i < mBanks.mLength; i++) {
            if (mBanks.mpArray[i]) {
                static_cast<cResource*>(mBanks.mpArray[i])->FUN_00697960();
            }
        }
        mBanks.release();
        releaseBanks();
        operator delete(mpRequest);
    }
    mpData = nullptr;
    mpRequest = nullptr;
    mRequestNum = 0;
}

#ifdef NON_MATCHING
// 11 words off of 97: in the second half of the unrolled loop that fills the table, the addresses of the sounds and
// the offset into them are in each other's registers.
void rLtSoundRequest::FUN_0024f064() {
    u32 max = 0;
    for (u32 i = 0; i < mRequestNum; i++) {
        if (mpRequest[i].mId > max) {
            max = mpRequest[i].mId;
        }
    }
    mIdNum = max + 1;
    operator delete(mpIdTable);
    u32 size = mIdNum * sizeof(u16);
    mpIdTable = static_cast<u16*>(DTI.FUN_008048e0()->memAlloc(size, 16));
    memset(mpIdTable, -1, mIdNum * sizeof(u16));
    for (u32 i = 0; i < mRequestNum; i++) {
        if (mpRequest[i].mId != LT_SOUND_NO_ID) {
            mpIdTable[mpRequest[i].mId] = i;
        }
    }
}
#endif

bool rLtSoundRequest::vf2C(MtStream& stream) {
    FUN_0024ef08();
    Unk001de250 reader(&stream, 0x1000);
    u32 size = reader.mpStream->vf48();
    mpData = static_cast<char*>(DTI.FUN_008048e0()->memAlloc(size, 16));
    reader.FUN_001ddd30(mpData, size);
    Header* header = reinterpret_cast<Header*>(mpData);
    if (header->mMagic != REQUEST_MAGIC || header->mVersion != REQUEST_VERSION) {
        FUN_0024ef08();
        return false;
    }
    mRequestNum = header->mRequestNum;
    mpRequest = header->mRequests;
    for (u32 i = 0; i < mRequestNum; i++) {
        if (mpRequest[i].mBankNo != -1) {
            const u32* paths = reinterpret_cast<const u32*>(mpData + header->mPathTable);
            const char* path = mpData + paths[mpRequest[i].mBankNo];
            mpRequest[i].mpBank = static_cast<rLtSoundBank*>(sResource::mpInstance->vf30(rLtSoundBank::DTI, path, 1));
        }
    }
    FUN_0024f064();
    return true;
}
