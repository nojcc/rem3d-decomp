#include "engine/rLtSoundBank.h"

#include "engine/MtStream.h"
#include "engine/Unk001de250.h"
#include "engine/rLtSoundSource.h"
#include "engine/sResource.h"
#include <string.h>

rLtSoundBank::MyDTI rLtSoundBank::DTI("rLtSoundBank", dtiOf<cResource>(), sizeof(rLtSoundBank));

MT_NEW_INSTANCE(rLtSoundBank)

// What the file starts with. The names are ours.
static const u32 BANK_MAGIC = 0x42444e53; // "SNDB"
static const u32 BANK_VERSION = 9;

rLtSoundBank::~rLtSoundBank() {
    FUN_001f4c9c();
}

#ifdef NON_MATCHING
// 4 words off of 153: the address of sResource::mpInstance and the zero stored for a sound without samples are in
// each other's registers.
bool rLtSoundBank::vf2C(MtStream& stream) {
    Unk001de250 reader(&stream, 0x1000);
    Header header;
    reader.FUN_001ddd30(&header, sizeof(header));
    if (header.mMagic != BANK_MAGIC || header.mVersion != BANK_VERSION) {
        return false;
    }
    FUN_001f4c9c();
    mProgramNum = header.mProgramNum;
    mRegionNum = header.mRegionNum;
    mEntryNum = header.mEntryNum;
    mpProgram = static_cast<Program*>(DTI.FUN_008048e0()->memAlloc(mProgramNum * sizeof(Program), 16));
    mpRegion = static_cast<Region*>(DTI.FUN_008048e0()->memAlloc(mRegionNum * sizeof(Region), 16));
    mpEntry = static_cast<Entry*>(DTI.FUN_008048e0()->memAlloc(mEntryNum * sizeof(Entry), 16));
    for (u32 i = 0; i < mProgramNum; i++) {
        reader.FUN_001ddd30(&mpProgram[i], sizeof(Program));
        mpProgram[i].mpRegion = &mpRegion[mpProgram[i].mFirstRegion];
    }
    for (u32 i = 0; i < mRegionNum; i++) {
        char path[64];
        reader.FUN_001dd668(path, sizeof(path));
        reader.FUN_001ddd30(mpRegion[i].unk04, sizeof(mpRegion[i].unk04));
        if (strlen(path) == 0) {
            mpRegion[i].mpSource = 0;
        } else {
            mpRegion[i].mpSource =
                static_cast<rLtSoundSource*>(sResource::mpInstance->vf30(rLtSoundSourceADPCM::DTI, path, 1));
            if (mpRegion[i].mpSource) {
                mpRegion[i].mpSource->FUN_00231e38();
                bool ok = mpRegion[i].mpSource->vf44();
                mpRegion[i].mpSource->FUN_002321ac();
                if (!ok) {
                    FUN_001f4c9c();
                    return false;
                }
            }
        }
    }
    if (mEntryNum) {
        reader.FUN_001ddd30(mpEntry, mEntryNum * sizeof(Entry));
    }
    return true;
}
#endif

void rLtSoundBank::FUN_001f4c9c() {
    if (mpRegion) {
        for (u32 i = 0; i < mRegionNum; i++) {
            if (mpRegion[i].mpSource) {
                mpRegion[i].mpSource->FUN_00697960();
                mpRegion[i].mpSource = 0;
            }
        }
    }
    DTI.FUN_008048e0()->memFree(mpProgram);
    DTI.FUN_008048e0()->memFree(mpRegion);
    DTI.FUN_008048e0()->memFree(mpEntry);
    mProgramNum = 0;
    mpProgram = 0;
    mRegionNum = 0;
    mpRegion = 0;
    mEntryNum = 0;
    mpEntry = 0;
}

rLtSoundBank::Entry* rLtSoundBank::FUN_006c0c24(u8 key) const {
    for (u32 i = 0; i < mEntryNum; i++) {
        if (mpEntry[i].mKey == key) {
            return &mpEntry[i];
        }
    }
    return 0;
}
