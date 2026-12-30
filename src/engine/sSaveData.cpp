#include "engine/sSaveData.h"
#include "engine/MtFile.h"
#include "engine/MtPropertyList.h"

#include <stdio.h>
#include <string.h>

s8 FUN_008049ec(); // probably says whether a card is in

// The parts of a result of the SDK. The names are ours.
static inline bool isFailure(s32 result) {
    return (result & 0x80000000) != 0;
}

static inline u32 getModule(s32 result) {
    return (result & 0x3fc00) >> 10;
}

static inline s32 getDescription(s32 result) {
    return result & 0x3ff;
}

// What a file of a size takes in its archive: whole blocks of 4096 bytes in extra save data and of 512 in save data.
static inline u32 getSpace(u32 size, u32 archive) {
    return archive == 0 ? (size + 0x1ff) / 0x200 * 0x200 : (size + 0xfff) / 0x1000 * 0x1000;
}

// Whether it is one of the file system's.
static inline bool isFsError(s32 result) {
    s32 module = getModule(result);
    return module == 17;
}

void sSaveData::WorkerThread::vf18() {
    while (unk84) {
        if (unk78) {
            unk78(unk7C);
            unk7C = 0;
            unk78 = 0;
        } else {
            mWake.FUN_0080d4d8();
        }
    }
}

#ifdef NON_MATCHING
// The original ends with a call to MtThread's operator delete and holds the product of the sleep's time in other
// registers.
sSaveData::WorkerThread::~WorkerThread() {
    waitIdle();
    unk84 = false;
    mWake.FUN_008083fc();
}
#endif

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
    releaseFiles();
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

#ifdef NON_MATCHING
// The original calls FUN_006a7400, which is compiled in place here. It also loads the instance after each of its calls
// for a file and does nothing with it, and keeps the object in r5 and the rounded size in r4.
s32 sSaveData::FUN_006a71ec(u32 archive) {
    u32 total = 0;
    for (u32 i = 0; i < mNumFiles; i++) {
        u32 size = getSpace(mpFiles[i].mSize, archive);
        char path[253];
        FUN_006a7400(mpFiles[i].mName, archive, unk11, unk20, path, sizeof(path));
        bool exists = false;
        s32 result = MtFile::FUN_0060f5e4(path, &exists);
        if (result != 0) {
            return result;
        }
        if (exists) {
            MtFile file;
            result = file.FUN_00610ad8(path, 1);
            if (result != 0) {
                return result;
            }
            s32 length = file.FUN_0060f2f8();
            if (length < 0) {
                file.vf1C();
                return length;
            }
            u32 used = getSpace(length, archive);
            file.vf1C();
            total += size > used ? size - used : 0;
        } else {
            total += size;
        }
    }
    return total;
}
#endif

void sSaveData::FUN_006a7378(sSaveData* saveData) {
    bool unk = false;
    u8 state = 0;
    s32 result = saveData->FUN_006a74f4(&unk);
    if (result == 0 && unk) {
        state = 2;
    }
    saveData->releaseFiles();
    saveData->FUN_006a832c();
    saveData->FUN_006a9244(state);
    saveData->FUN_006a711c(result);
}

#ifdef NON_MATCHING
// The original reads the four strings where they lie in the code.
void sSaveData::FUN_006a7400(const char* name, u32 archive, const char* magic, s64 id, char* path, u32 size) {
    if (!name) {
        return;
    }
    if (!strlen(name) || !path || !size) {
        return;
    }
    char file[253];
    char root[253];
    strncpy(file, name, sizeof(file));
    switch (archive) {
        case 0:
            strncpy(root, "data:", sizeof(root));
            break;
        case 1:
            strncpy(root, "extdata:", sizeof(root));
            break;
    }
    if (name[0] == '\\' || name[0] == '/') {
        snprintf(path, size, "%s%s", root, file);
    } else {
        snprintf(path, size, "%s\\%s", root, file);
    }
}
#endif

s32 sSaveData::FUN_006a7ea8() {
    FUN_006a6984();
    FUN_006a7fcc();
    return FUN_006a7ec8();
}

#ifdef NON_MATCHING
// The original reads the two strings where they lie in the code.
s32 sSaveData::FUN_006a7ec8() {
    if (unk165) {
        return 0;
    }
    s32 result = nn::fs::FUN_00320a3c("data:");
    if (!isFailure(result)) {
        unk165 = true;
        return 0;
    }
    if (isFsError(result) && getDescription(result) >= 340 && getDescription(result) < 360) {
        return -17;
    }
    if (isFsError(result) && getDescription(result) >= 360 && getDescription(result) <= 389) {
        return -18;
    }
    if (isFsError(result) && getDescription(result) >= 390 && getDescription(result) < 400) {
        return -16;
    }
    // The original reads the description once more here and does what follows whatever it is, so the range asked for
    // cannot be seen.
    if (isFsError(result) && getDescription(result) >= 400) {
        FUN_008066c8(result, "nn::fs::MountSaveData");
        return -13;
    }
    FUN_008066c8(result, "nn::fs::MountSaveData");
    return -13;
}
#endif

#ifdef NON_MATCHING
// The original puts the block that returns -14 after the one that returns -17, and compares with 130 and with 280
// as signed values.
s32 sSaveData::FUN_006a8070(s64 id) {
    if (id == -1) {
        return -12;
    }
    FUN_006a832c();
    s32 result = nn::fs::FUN_00320c08("extdata:", id);
    if (!isFailure(result)) {
        unk166 = true;
        return 0;
    }
    if (isFsError(result) && getDescription(result) >= 100 && getDescription(result) <= 179) {
        if (getDescription(result) >= 130) {
            if (FUN_008049ec()) {
                return -7;
            }
            return -6;
        }
        return -14;
    }
    if (isFsError(result) && getDescription(result) >= 340 && getDescription(result) < 360) {
        return -17;
    }
    if (isFsError(result) && getDescription(result) >= 360 && getDescription(result) <= 389) {
        return -18;
    }
    if (isFsError(result) && getDescription(result) >= 390 && getDescription(result) < 400) {
        return -16;
    }
    if (isFsError(result) && getDescription(result) >= 220 && getDescription(result) <= 229) {
        return -6;
    }
    if (isFsError(result) && getDescription(result) >= 230 && getDescription(result) < 340) {
        if (getDescription(result) >= 260 && getDescription(result) < 280) {
            return -8;
        }
    } else {
        FUN_008066c8(result, "nn::fs::MountExtSaveData");
        return -13;
    }
    if (getDescription(result) >= 280) {
        return -7;
    }
    FUN_008066c8(result, "nn::fs::MountExtSaveData");
    return -9;
}
#endif

void sSaveData::vf10(MtPropertyList* list) {
}

void sSaveData::vf1C() {
}

#ifdef NON_MATCHING
// The original has two calls to empty functions after the first mount and lays out the choice of the mount in
// another way. It also loads the instance after the call for the file and does nothing with it.
s32 sSaveData::FUN_006a8984(File file, u32 archive, bool* exists) {
    if (!exists || !FUN_006a6ef4(file.mName, archive)) {
        return -12;
    }
    FUN_006a6984();
    *exists = false;
    s32 result = -12;
    switch (archive) {
        case 0:
            result = FUN_006a7ec8();
            break;
        case 1:
            result = FUN_006a8070(unk20);
            break;
    }
    if (result != 0) {
        return result;
    }
    char path[253];
    FUN_006a7400(file.mName, archive, unk11, unk20, path, sizeof(path));
    result = MtFile::FUN_0060f5e4(path, exists);
    FUN_006a832c();
    return result;
}
#endif

void sSaveData::FUN_006a8258(sSaveData* saveData) {
    saveData->releaseFiles();
    saveData->FUN_006a832c();
    saveData->FUN_006a9244(0);
    saveData->FUN_006a711c(0);
}

#ifdef NON_MATCHING
// The original calls FUN_006a7400, which is compiled in place here, and loads the instance after the call for the
// file and does nothing with it. It keeps the name in r9, the path in r8 and the zero in r7.
s32 sSaveData::FUN_006a83ac(const char* name, u32 archive) {
    s32 count = 0;
    if (name && strlen(name)) {
        const char* path;
        if (name[0] == '\\' || name[0] == '/') {
            if (strlen(name) == 1) {
                return count;
            }
            path = &name[1];
        } else {
            path = name;
        }
        for (s32 i = strlen(path) - 1; i >= 0; i--) {
            if (path[i] == '\\' || path[i] == '/') {
                char directory[253];
                strncpy(directory, name, i);
                directory[i] = '\0';
                FUN_006a7400(directory, archive, unk11, unk20, directory, sizeof(directory));
                bool exists = false;
                s32 result = MtFile::FUN_0060f5e4(directory, &exists);
                if (result != 0) {
                    return result;
                }
                if (exists) {
                    break;
                }
                count++;
            }
        }
    }
    return count;
}
#endif

#ifdef NON_MATCHING
// The original compares with 130 and with 280 as signed values, branches to the block that returns -6 where this one
// falls into it, puts that block and the one that returns -7 after the check for 229, and passes the zero in r6 to
// FUN_006a9244 where this one loads it.
void sSaveData::FUN_006a87c0(sSaveData* saveData) {
    s32 error = 0;
    s32 result = nn::fs::FUN_00320cc0(saveData->unk38);
    if (isFailure(result)) {
        if (isFsError(result) && getDescription(result) >= 100 && getDescription(result) <= 179) {
            if (getDescription(result) < 130) {
                error = -14;
            } else if (FUN_008049ec()) {
                error = -7;
            } else {
                error = -6;
            }
        } else if (isFsError(result) && getDescription(result) >= 220 && getDescription(result) <= 229) {
            error = -6;
        } else if (isFsError(result) && getDescription(result) >= 360 && getDescription(result) <= 389) {
            error = -18;
        } else if (isFsError(result) && getDescription(result) >= 230 && getDescription(result) < 340) {
            if (getDescription(result) >= 260 && getDescription(result) < 280) {
                error = -8;
            } else if (getDescription(result) >= 280) {
                error = -7;
            } else {
                error = -11;
                FUN_008066c8(result, "nn::fs::DeleteExtSaveData");
            }
        } else {
            FUN_008066c8(result, "nn::fs::DeleteExtSaveData");
            error = -13;
        }
    } else if (saveData->unk38 == saveData->unk20) {
        saveData->unk20 = -1;
    }
    saveData->releaseFiles();
    saveData->FUN_006a832c();
    saveData->FUN_006a9244(0);
    saveData->FUN_006a711c(error);
}
#endif

#ifdef NON_MATCHING
// The code is the original's, but the constant that it reads shares a section here with strings that the original
// reads elsewhere.
bool sSaveData::FUN_006a8a74() {
    if (getCurrentThreadId() != getThreadId(DAT_008bebf4.mThread)) {
        if (unk160) {
            return false;
        }
        sleepFor(milliSeconds(3));
    }
    return true;
}
#endif

#ifdef NON_MATCHING
// The original calls FUN_006a7400 and FUN_006a8a74, which are compiled in place here. It also loads the instance
// after each of the two calls that open and read a file and does nothing with it.
void sSaveData::FUN_006a8bf4(sSaveData* saveData) {
    s32 result = 0;
    u8 state = 1;
    for (u32 i = 0; i < saveData->mNumFiles; i++) {
        char path[253];
        saveData->FUN_006a7400(saveData->mpFiles[i].mName, saveData->mArchive, saveData->unk11, saveData->unk20, path,
                               sizeof(path));
        MtFile file;
        result = file.FUN_00610ad8(path, 1);
        if (result == 0) {
            result = file.FUN_00610cdc(saveData->mpFiles[i].mpBuffer, saveData->mpFiles[i].mSize);
            if (result > 0) {
                result = 0;
            }
            file.vf1C();
        }
        if (result != 0) {
            break;
        }
        if (!saveData->FUN_006a8a74()) {
            state = 2;
            break;
        }
    }
    if (state != 2) {
        state = 0;
    }
    saveData->releaseFiles();
    saveData->FUN_006a832c();
    saveData->FUN_006a9244(state);
    saveData->FUN_006a711c(result);
}
#endif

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
