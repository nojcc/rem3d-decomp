#include "engine/sSaveData.h"
#include "engine/MtPropertyList.h"

#include <string.h>

s32 sSaveData::FUN_006a6910(File file, u32 archive, bool unk163_) {
    FUN_006a6984();
    mArchive = archive;
    unk163 = unk163_;
    return FUN_006a957c(2, &file, 1, 0);
}

s32 sSaveData::FUN_006a6954() {
    FUN_006a6984();
    mArchive = 0;
    return FUN_006a957c(4, 0, 0, 0);
}

void sSaveData::FUN_006a6984() {
    mpThread->waitIdle();
    if (mpFiles) {
        DTI.FUN_008048e0()->memFree(mpFiles);
        mpFiles = 0;
    }
    mNumFiles = 0;
    FUN_006a832c();
    mArchive = 2;
    unk162 = false;
    unk163 = false;
    unk160 = 0;
    unk38 = -1;
    unk140 = 0;
    memset(unk40, 0, sizeof(unk40));
    FUN_006a9244(0);
}

void sSaveData::vf10(MtPropertyList* list) {
}

void sSaveData::vf1C() {
}

s32 sSaveData::FUN_006a9314(File file, u32 archive) {
    FUN_006a6984();
    mArchive = archive;
    return FUN_006a957c(1, &file, 1, 0);
}

#ifdef NON_MATCHING
// The original loads the three arguments that follow the file in another order, and so holds them in other registers.
s32 sSaveData::FUN_006a9350(File file, u32 archive, bool unk162_, bool unk163_) {
    FUN_006a6984();
    mArchive = archive;
    unk162 = unk162_;
    unk163 = unk163_;
    return FUN_006a957c(0, &file, 1, 0);
}
#endif

s32 sSaveData::FUN_006a957c(u32 type, const File* files, u32 count, u32 unk) {
    switch (type) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (!files || !count) {
                FUN_006a711c(-12);
                return -12;
            }
            mNumFiles = count;
            mpFiles = static_cast<File*>(DTI.FUN_008048e0()->memAlloc(mNumFiles * sizeof(File), 16));
            if (!mpFiles) {
                FUN_006a711c(-3);
                return -3;
            }
            for (u32 i = 0; i < mNumFiles; i++) {
                mpFiles[i] = files[i];
            }
            break;
        case 7:
            unk140 = unk;
            break;
    }
    return FUN_006a939c(type);
}

#ifdef NON_MATCHING
// The original has the lock's constructor in place, holds the lock's address in r3 and makes the -1 later, and reads
// the two strings where they lie in the code.
inline sSaveData::WorkerThread::WorkerThread() : MtThread(0x4000, 0, "sSaveData::WorkerThread") {
    mWake.unk00 = 0;
    FUN_00806910(10);
    mWake.initialize();
    unk78 = 0;
    unk7C = 0;
    unk84 = true;
}

sSaveData::sSaveData(u32 kind, u32 size) {
    mpInstance = this;
    FUN_00807058(unk11, "MTFL200");
    unk20 = -1;
    mpFiles = 0;
    unk30 = 1024;
    mNumFiles = 0;
    unk38 = -1;
    unk140 = 0;
    mState = 0;
    unk14C = 0;
    mArchive = 2;
    unk160 = 0;
    unk161 = true;
    unk162 = false;
    unk163 = false;
    unk164 = true;
    unk165 = false;
    unk166 = false;
    mSize = 0;
    unk158 = 0;
    memset(unk40, 0, sizeof(unk40));
    unk15C = 0;
    switch (kind) {
        case 0:
            mSize = 48128;
            break;
        case 1:
            mSize = 241664;
            break;
        case 2:
            mSize = size >> 15 << 15;
            break;
        case 3:
            mSize = 0x1000000;
            break;
    }
    mpThread = new (16) WorkerThread;
    mpThread->FUN_00806958();
}
#endif

sSaveData::~sSaveData() {
    FUN_006a6984();
    FUN_006a7fcc();
    if (mpThread) {
        delete mpThread;
        mpThread = 0;
    }
    mpInstance = 0;
}

MT_NEW_INSTANCE_ARGS(sSaveData, (0, 0))
