#include "engine/MtFile.h"

#include "engine/MtAllocator.h"
#include "engine/MtNew.h"
#include "engine/MtThread.h"
#include "engine/Unk00126320.h"
#include <stdio.h>
#include <string.h>

// The thread that reads for MtFile.
class MtFile::ReaderThread : public MtThread {
  public:
    ReaderThread(MtFile* file) : MtThread(8192, file, "MtFile::ReaderThread") {
        FUN_00806910(10);
    }

    static void* operator new(size_t size) throw() {
        return DAT_008ee120[6]->memAlloc(size, 16);
    }
    static void operator delete(void* p) {
        DAT_008ee120[6]->memFree(p);
    }

    virtual void vf18(MtFile* file);
};

// Probably the two events of the SD card going in and out, and what the thread that watches them records. The names
// are ours.
extern s32 DAT_008b657c;
extern s32 DAT_008b6580;
struct Unk008b6570 {
    bool unk0; // probably whether the card is in
};
extern Unk008b6570 DAT_008b6570;

extern char DAT_008e57a4[264]; // the path that FUN_0060f6c0 gives

class MtFile::SdmcEventThread : public MtThread {
  public:
    virtual ~SdmcEventThread() {
        mRunning = false;
    }
    static void operator delete(void* p) { // MtObject's: MtThread has its own
        MtObject::operator delete(p);
    }
    virtual void vf18(MtObject* arg);

    bool mRunning;
};

inline void MtFileHandle::close() {
    if (unk08 & ~1) {
        FUN_00808008(unk08 & ~1);
        unk08 = 0;
    }
}

// The SDK's calls with the session fetched first. The names are ours.
static inline s32 createFile(const wchar_t* path, const s64& size) {
    FUN_0080b4fc();
    return FUN_00807f88(path, size);
}

static inline s32 createDirectory(const wchar_t* path) {
    FUN_0080b4fc();
    return nn::fs::FUN_00321ae8(path);
}

static inline s32 removeFile(const wchar_t* path) {
    FUN_0080b4fc();
    return FUN_0080af58(path);
}

// Turns a result of the SDK into an error. The name is ours.
static inline s32 getError(s32 result, u32 device) {
    return device < 4 ? MtFile::translateNativeError(result, device) : -12;
}

MT_NEW_INSTANCE(MtFile)
MT_NEW_INSTANCE(MtFile::FileInfo)

#ifdef NON_MATCHING
// The original's initialiser of this file also sets up what is not written yet: the registration of a class
// MtFile::FileInfo of 72 bytes, a lock and what the two threads wait on.
MtFile::MyDTI MtFile::DTI("MtFile", dtiOf<MtObject>(), sizeof(MtFile));
#endif

bool MtFile::vf40() {
    if (mMode & 1) {
        return true;
    }
    return false;
}

bool MtFile::vf44() {
    if (mMode & 2) {
        return true;
    }
    return false;
}

u32 MtFile::vf34() {
    return mPosition;
}

u32 MtFile::FUN_0060f124(const char* path) {
    u32 device = 0;
    if (path) {
        if (strlen(path) >= 5 && strncmp(path, "sdmc:", 5) == 0) {
            device = 1;
        }
        if (strlen(path) >= 5 && strncmp(path, "data:", 5) == 0) {
            device = 2;
        } else if (strlen(path) >= 8 && strncmp(path, "extdata:", 8) == 0) {
            device = 3;
        }
    }
    return device;
}

u32 MtFile::FUN_0060f1dc(u8* dst, u32 size) {
    if (!(mMode & 4)) {
        return FUN_006106ac(dst, size);
    }
    if (!mpHandle) {
        return 0;
    }
    vf28();
    if (mSeekDue) {
        mpHandle->vf0C(mPosition, 0);
        mSeekDue = false;
    }
    if (mPosition + size > mSize) {
        size = mSize - mPosition;
    }
    mReadPosition = mPosition;
    mReadSize = size;
    mpReadBuffer = dst;
    mReadWhole = true;
    mpReadThread = new ReaderThread(this);
    mReading = true;
    mpReadThread->FUN_00806958();
    mPosition += size;
    return size;
}

s32 MtFile::FUN_0060f2f8() {
    if (!mpHandle) {
        return -12;
    }
    s64 size = 0;
    s32 error = getError(mpHandle->vf20(&size), mDevice);
    if (error == 0) {
        return mSize = size;
    }
    return error;
}

s32 MtFile::FUN_0060f368(u8* dst, u32 size) {
    if (!(mMode & 4)) {
        return FUN_00610cdc(dst, size);
    }
    if (!mpHandle) {
        return -12;
    }
    vf28();
    if (mSeekDue) {
        s32 error = getError(mpHandle->vf08(mPosition, 0), mDevice);
        if (error != 0) {
            return error;
        }
        mSeekDue = false;
    }
    if (mPosition + size > mSize) {
        size = mSize - mPosition;
    }
    mReadPosition = mPosition;
    mReadSize = size;
    mpReadBuffer = dst;
    mReadWhole = false;
    mpReadThread = new ReaderThread(this);
    mReading = true;
    mpReadThread->FUN_00806958();
    mPosition += size;
    return size;
}

s32 MtFile::FUN_0060f4b0(u32 size) {
    if (mpHandle) {
        s32 result = mpHandle->vf3C(size);
        if (mDevice < 4) {
            return translateNativeError(result, mDevice);
        }
    }
    return -12;
}

void MtFile::ReaderThread::vf18(MtFile* file) {
    file->FUN_0060f4f8();
}

#ifdef NON_MATCHING
// Not the original's: it keeps the -12 of the two tests in a register of its own, and compares the number read from
// device 0 the other way round.
void MtFile::FUN_0060f4f8() {
    if (mReadWhole) {
        mpHandle->vf0C(mReadPosition, 0);
        if (mReadSize != mpHandle->vf2C(mpReadBuffer, mReadSize)) {
            mSeekDue = true;
        }
    } else {
        s32 error = getError(mpHandle->vf08(mReadPosition, 0), mDevice);
        if (error == 0) {
            s32 done = 0;
            error = getError(mpHandle->vf28(&done, mpReadBuffer, mReadSize), mDevice);
            if (error == 0 && mReadSize != done) {
                mSeekDue = true;
            }
        }
    }
    mReading = false;
}
#endif

s32 MtFile::FUN_0060f5e4(const char* path, bool* exists) {
    if (!exists) {
        return -12;
    }
    FileInfo info;
    s32 error = info.FUN_0060ec64(path);
    if (error == 0) {
        *exists = true;
    } else if (error == -1) {
        *exists = false;
        error = 0;
    }
    return error;
}

#ifdef NON_MATCHING
// Not the original's: five words, in which registers hold the path, the converted path and the zero of the size's
// upper half, and in the order the two halves are moved.
s32 MtFile::FUN_0060f64c(const char* path, u32 size) {
    s32 result = createFile(Unk00611490(path, 0).unk106, size);
    u32 device = FUN_0060f124(path);
    if (device >= 4) {
        return -12;
    }
    return translateNativeError(result, device);
}
#endif

char* MtFile::FUN_0060f6c0() {
    return DAT_008e57a4;
}

void MtFile::FUN_0060f6cc(const char* path) {
    strcpy(DAT_008e57a4, path);
}

bool MtFile::FUN_0060f6dc(const char* path) {
    if (FUN_0060f124(path) == 0) {
        return false;
    }
    s32 result = createDirectory(Unk00611490(path, 0).unk106);
    s32 error = getError(result, FUN_0060f124(path));
    if (error == 0) {
        return true;
    }
    return false;
}

bool MtFile::vf48() {
    if (mMode & 4) {
        return true;
    }
    return false;
}

void MtFile::SdmcEventThread::vf18(MtObject*) {
    while (mRunning) {
        if (FUN_00808490(&DAT_008b657c)) {
            DAT_008b6570.unk0 = true;
        }
        if (FUN_00808490(&DAT_008b6580)) {
            DAT_008b6570.unk0 = false;
        }
        sleepFor(milliSeconds(100));
    }
}

s32 MtFile::FUN_0060fc58(const char* path) {
    char directory[512];
    Unk00126320 parts(path);
    strcpy(directory, parts.unk105);
    char* top = directory;
    if (top[0] == '\\' || top[0] == '/') {
        if (strlen(top) == 1) {
            return -12;
        }
        top++;
    }
    u32 device = FUN_0060f124(top);
    u32 i;
    if (device == 1 || device == 2) {
        i = 6;
    } else if (device == 3) {
        i = 9;
    } else {
        return -12;
    }
    for (; i < strlen(top); i++) {
        if (top[i] == '\\' || top[i] == '/' || strlen(top) - 1 == i) {
            char part[512];
            u32 length = strlen(top) - 1 == i ? i + 1 : i;
            strncpy(part, top, length);
            part[length] = '\0';
            bool exists = false;
            s32 error = FUN_0060f5e4(part, &exists);
            if (error == 0) {
                if (!exists) {
                    s32 result = createDirectory(Unk00611490(part, 0).unk106);
                    result = getError(result, FUN_0060f124(part));
                    if (result != 0) {
                        return result;
                    }
                }
            } else {
                return error;
            }
        }
    }
    return 0;
}

#ifdef NON_MATCHING
// Not the original's: it keeps the -12 in a register of its own, and its frame is 20 bytes smaller than ours. The
// first turn of the loop is written out, because the original runs it apart.
s32 MtFile::FUN_0060fe7c(const char* path) {
    bool exists = false;
    s32 error = FUN_0060f5e4(path, &exists);
    if (error != 0) {
        return error;
    }
    if (!exists) {
        return -1;
    }
    char name[268];
    FileInfo info;
    sprintf(name, "%s\\*", path);
    s32 result = info.FUN_0060ec64(name);
    if (result == 0) {
        const char* entry = info.mName.c_str();
        if (entry[0] != '.') {
            sprintf(name, "%s\\%s", path, entry);
            if (info.mAttr & 1) {
                s32 removed = FUN_0060fe7c(name);
                if (removed != 0 && removed != -1) {
                    return removed;
                }
            } else {
                FUN_006118ec(name);
            }
            result = 0;
        }
        while (info.FUN_006116e4(0)) {
            const char* entry = info.mName.c_str();
            if (entry[0] != '.') {
                sprintf(name, "%s\\%s", path, entry);
                if (info.mAttr & 1) {
                    s32 removed = FUN_0060fe7c(name);
                    if (removed != 0 && removed != -1) {
                        return removed;
                    }
                } else {
                    FUN_006118ec(name);
                }
                result = 0;
            }
        }
    }
    if (result != 0 && result != -1) {
        return result;
    }
    s32 last = 0;
    if (exists) {
        s32 removed = nn::fs::FUN_00321b58(Unk00611490(path, 0).unk106);
        last = getError(removed, FUN_0060f124(path));
    }
    return last;
}
#endif

bool MtFile::FUN_0061019c(const char* from, const char* to) {
    u32 device = FUN_0060f124(from);
    u32 toDevice = FUN_0060f124(to);
    if (device == toDevice && device != 0 && FUN_00610848(from, to) == 0) {
        return true;
    }
    return false;
}

bool MtFile::vf18(const char* path, u32 mode) {
    vf1C();
    u32 device = FUN_0060f124(path);
    bool opened = false;
    if (device == 0) {
        opened = FUN_00610520(path, mode);
    } else if (FUN_00610ad8(path, mode) == 0) {
        opened = true;
    }
    return opened;
}

u32 MtFile::vf20(void* dst, u32 size) {
    u32 done = 0;
    if (mDevice == 0) {
        done = FUN_006106ac(static_cast<u8*>(dst), size);
    } else {
        s32 result = FUN_00610cdc(static_cast<u8*>(dst), size);
        if (result >= 0) {
            done = result;
        }
    }
    return done;
}

#ifdef NON_MATCHING
// Not the original's: the two functions that move are put in place here. The original calls them, as do the functions
// that open a file, which are not written.
u32 MtFile::vf30(s32 offset, u32 origin) {
    u32 position = 0;
    if (mDevice == 0) {
        position = FUN_0061077c(offset, origin);
    } else {
        s32 result = FUN_00610e04(offset, origin);
        if (result >= 0) {
            position = result;
        }
    }
    return position;
}
#endif

void MtFile::vf1C() {
    if (mpHandle) {
        vf28();
        mpHandle->close();
        if (mpHandle) {
            delete mpHandle;
            mpHandle = 0;
        }
    }
    mDevice = 4;
    mPath[0] = '\0';
    mMode = 0;
    mPosition = 0;
    mSize = 0;
}

u32 MtFile::vf2C(const void* src, u32 size) {
    if (mDevice != 0) {
        s32 result = FUN_0061177c(static_cast<const u8*>(src), size);
        if (result >= 0) {
            return result;
        }
    }
    return 0;
}

#ifdef NON_MATCHING
// Not the original's: the original makes the -12 before it looks for the handle, and tests the length that it gets
// even where there is none.
u32 MtFile::vf38() {
    if (mMode & 4) {
        return mSize;
    }
    u32 length = 0;
    if (mDevice == 0) {
        if (mpHandle) {
            mSize = mpHandle->vf24();
            length = mSize;
        }
    } else {
        s32 result = -12;
        if (mpHandle) {
            s64 size = 0;
            result = getError(mpHandle->vf20(&size), mDevice);
            if (result == 0) {
                result = static_cast<u32>(size);
                mSize = result;
            }
        }
        if (result >= 0) {
            length = result;
        }
    }
    return length;
}
#endif

bool MtFile::FUN_00610424(const char* path) {
    if (FUN_0060f124(path) == 0) {
        return false;
    }
    s32 result = removeFile(Unk00611490(path, 0).unk106);
    getError(result, FUN_0060f124(path));
    return true;
}

bool MtFile::FUN_00610488(const char* path) {
    FileInfo info;
    if (info.FUN_006116e4(path)) {
        return true;
    }
    return false;
}

#ifdef NON_MATCHING
// Not the original's: the position and the two sizes are in other registers around the limit of the size.
u32 MtFile::FUN_006106ac(u8* dst, u32 size) {
    if (!mpHandle) {
        return 0;
    }
    waitForRead();
    if (mSeekDue) {
        mpHandle->vf0C(mPosition, 0);
        mSeekDue = false;
    }
    if (mPosition + size > mSize) {
        size = mSize - mPosition;
    }
    u32 done = 0;
    if (size && vf40()) {
        done = mpHandle->vf2C(dst, size);
        mPosition += done;
    }
    return done;
}
#endif

u32 MtFile::FUN_0061077c(s32 offset, u32 origin) {
    if (mpHandle) {
        u32 current = mPosition;
        u32 position;
        switch (origin) {
            case 1:
                if (offset < 0) {
                    position = 0;
                } else if (mSize < static_cast<u32>(offset)) {
                    position = mSize;
                } else {
                    position = offset;
                }
                break;
            case 2:
                position = current + offset;
                if (mSize < position) {
                    position = mSize;
                }
                break;
            case 3:
                position = mSize > static_cast<u32>(offset) ? mSize - offset : 0;
                break;
            default:
                return 0;
        }
        if (current != position) {
            if (mReading) {
                mSeekDue = true;
            } else {
                mpHandle->vf0C(position, 0);
            }
            current = position;
            mPosition = current;
        }
        return current;
    }
    return 0;
}

#ifdef NON_MATCHING
// Not the original's: it keeps the -12 of the two tests in a register of its own.
s32 MtFile::FUN_00610cdc(u8* dst, u32 size) {
    if (!mpHandle) {
        return -12;
    }
    waitForRead();
    s32 done = 0;
    if (mSeekDue) {
        s32 error = getError(mpHandle->vf08(mPosition, 0), mDevice);
        if (error != 0) {
            return error;
        }
        mSeekDue = false;
    }
    if (mPosition + size > mSize) {
        size = mSize - mPosition;
    }
    if (size && vf40()) {
        s32 read = 0;
        s32 error = getError(mpHandle->vf28(&read, dst, size), mDevice);
        if (error != 0) {
            return error;
        }
        done = read;
        mPosition += done;
    }
    return done;
}
#endif

s32 MtFile::FUN_00610e04(s32 offset, u32 origin) {
    if (mpHandle) {
        u32 current = mPosition;
        u32 position;
        switch (origin) {
            case 1:
                if (offset < 0) {
                    position = 0;
                } else if (mSize < static_cast<u32>(offset)) {
                    position = mSize;
                } else {
                    position = offset;
                }
                break;
            case 2:
                position = current + offset;
                if (mSize < position) {
                    position = mSize;
                }
                break;
            case 3:
                position = mSize > static_cast<u32>(offset) ? mSize - offset : 0;
                break;
            default:
                return -12;
        }
        if (current != position) {
            if (mReading) {
                mSeekDue = true;
            } else {
                s32 error = getError(mpHandle->vf08(position, 0), mDevice);
                if (error != 0) {
                    return error;
                }
            }
            current = position;
            mPosition = current;
        }
        return current;
    }
    return -12;
}

// The name is ours.
static inline s32 compareName(const MtString& a, const char* b) {
    return strcmp(a.c_str(), b);
}

#ifdef NON_MATCHING
// Not the original's: after each read of a directory, ours goes past the test of the error where a result was not
// translated, and the original runs that test; and the two strings that a name can give are chosen in the other order.
s32 MtFile::FileInfo::FUN_0060ec64(const char* path) {
    Unk00321a50* file;
    s32 error = -12;
    if (path) {
        if (unk40) {
            FUN_0061131c();
        }
        char directory[261];
        strncpy(directory, path, sizeof(directory));
        if (strchr(path, '*') || strchr(path, '?')) {
            char* slash = strrchr(directory, '/');
            char* backslash = strrchr(directory, '\\');
            if (slash) {
                *slash = '\0';
            } else if (backslash) {
                *backslash = '\0';
            } else {
                directory[0] = '\0';
            }
            unk40 = new ((Unk00722300())) Unk00863430;
            if (!unk40) {
                return -3;
            }
            unk3C = MtFile::FUN_0060f124(directory);
            s32 result = unk40->open(Unk00611490(directory, 0).unk106);
            s32 failure = unk3C < 4 ? MtFile::translateNativeError(result, unk3C) : error;
            if (failure != 0) {
                FUN_0061131c();
                return failure;
            }
            file = static_cast<Unk00321a50*>(DAT_008ee120[6]->memAlloc(sizeof(Unk00321a50), 16));
            if (!file) {
                FUN_0061131c();
                return -3;
            }
            s32 count = 0;
            s32 read = unk40->read(&count, file, 1);
            if (unk3C < 4) {
                error = MtFile::translateNativeError(read, unk3C);
            }
            if (error != 0 || count == 0) {
                if (count == 0 && error == 0) {
                    error = -1;
                }
                DAT_008ee120[6]->memFree(file);
                FUN_0061131c();
                return error;
            }
            unk38.FUN_0066e958(directory);
        } else {
            char* slash = strrchr(directory, '\\');
            if (!slash) {
                slash = strrchr(directory, '/');
            }
            char name[261];
            if (slash) {
                strncpy(name, &slash[1], sizeof(name));
                slash[1] = '*';
                slash[2] = '\0';
            } else {
                strncpy(name, directory, sizeof(name));
                directory[0] = '*';
                directory[1] = '\0';
            }
            s32 found;
            for (found = FUN_0060ec64(directory); found == 0; found = FUN_0060ec64(0)) {
                if (compareName(mName, name) == 0) {
                    break;
                }
            }
            return found;
        }
    } else {
        if (!unk40 || unk3C == 4) {
            return -12;
        }
        file = static_cast<Unk00321a50*>(DAT_008ee120[6]->memAlloc(sizeof(Unk00321a50), 16));
        if (!file) {
            FUN_0061131c();
            return -3;
        }
        s32 count = 0;
        s32 read = unk40->read(&count, file, 1);
        if (unk3C < 4) {
            error = MtFile::translateNativeError(read, unk3C);
        }
        if (error != 0 || count == 0) {
            if (count == 0 && error == 0) {
                error = -1;
            }
            DAT_008ee120[6]->memFree(file);
            FUN_0061131c();
            return error;
        }
        Unk00126320 parts(unk38.c_str());
        unk38.FUN_0066e958(parts.unk105);
    }
    char name[261];
    if (!FUN_0010165c(name, file->mName, sizeof(name))) {
        FUN_0061131c();
        return -12;
    }
    mName.FUN_0066e958(name);
    unk38.FUN_0066ea0c("\\");
    unk38.FUN_0066ea0c(name);
    mAttr = 0;
    if (file->mIsDirectory) {
        mSize = 0;
        mAttr = 1;
    } else {
        mSize = file->mSize;
    }
    if (file->mIsReadOnly) {
        mAttr |= 16;
    }
    mCreation = 0;
    mLastAccess = 0;
    mLastWrite = 0;
    DAT_008ee120[6]->memFree(file);
    return 0;
}
#endif

void MtFile::FileInfo::FUN_0061131c() {
    if (unk40) {
        unk40->close();
        if (unk40) {
            delete unk40;
            unk40 = 0;
        }
    }
    unk3C = 4;
}

MtFile::FileInfo::FileInfo() : mCreation(0), mLastAccess(0), mLastWrite(0), unk40(0) {
    unk3C = 4;
}

MtFile::FileInfo::~FileInfo() {
    FUN_0061131c();
}

Unk00611490::Unk00611490(const char* path, u32) {
    u32 device = MtFile::FUN_0060f124(path);
    if (device == 0) {
        const char* root = "rom:";
        if (strlen(path) != 0 && (path[0] == '\\' || path[0] == '/')) {
            snprintf(unk00, sizeof(unk00) - 1, "%s%s", root, path);
        } else {
            snprintf(unk00, sizeof(unk00) - 1, "%s/%s", root, path);
        }
    } else {
        u32 length;
        if (device == 1 || device == 2) {
            length = 5;
        } else if (device == 3) {
            length = 8;
        }
        if (strlen(path) == length) {
            snprintf(unk00, sizeof(unk00) - 1, "%s/", path);
        } else {
            strncpy(unk00, path, sizeof(unk00) - 1);
        }
    }
    for (u32 i = 0; i < strlen(unk00); i++) {
        if (unk00[i] == '\\') {
            unk00[i] = '/';
        }
    }
    if (FUN_001015d0(unk106, unk00, sizeof(unk106) / sizeof(unk106[0])) == 0) {
        unk106[0] = 0;
    }
}

bool MtFile::FileInfo::FUN_006116e4(const char* path) {
    bool found = false;
    if ((path && MtFile::FUN_0060f124(path) == 0) || unk3C == 0) {
        found = FUN_0060e7fc(path);
    } else if (FUN_0060ec64(path) == 0) {
        found = true;
    }
    return found;
}

void MtFile::vf28() {
    if ((mMode & 4) && mpReadThread) {
        delete mpReadThread;
        mpReadThread = 0;
    }
}

#ifdef NON_MATCHING
// Not the original's: it keeps the -12 of the two tests in a register of its own.
s32 MtFile::FUN_0061177c(const u8* src, u32 size) {
    if (!mpHandle) {
        return -12;
    }
    waitForRead();
    s32 done = 0;
    if (mSeekDue) {
        s32 error = getError(mpHandle->vf08(mPosition, 0), mDevice);
        if (error != 0) {
            return error;
        }
        mSeekDue = false;
    }
    if (size && vf44()) {
        s32 written = 0;
        s32 error = getError(mpHandle->vf34(&written, src, size, true), mDevice);
        if (error != 0) {
            return error;
        }
        done = written;
        mPosition += done;
        mSize = mPosition > mSize ? mPosition : mSize;
    }
    return done;
}
#endif

u32 MtFile::vf24(void* dst, u32 size) {
    u32 done = 0;
    if (mDevice == 0) {
        done = FUN_0060f1dc(static_cast<u8*>(dst), size);
    } else {
        s32 result = FUN_0060f368(static_cast<u8*>(dst), size);
        if (result >= 0) {
            done = result;
        }
    }
    return done;
}

s32 MtFile::FUN_006118ec(const char* path) {
    s32 result = removeFile(Unk00611490(path, 0).unk106);
    getError(result, FUN_0060f124(path));
    return 0;
}

MtFile::MtFile(const char* path, u32 mode) : mpHandle(0), mMode(0) {
    mPath[0] = '\0';
    mPosition = 0;
    mSize = 0;
    mpReadThread = 0;
    mSeekDue = false;
    mReading = false;
    mDevice = 4;
    if (path) {
        vf18(path, mode);
    }
}

MtFile::~MtFile() {
    vf1C();
}

#ifdef NON_MATCHING
// Not the original's: two registers are swapped, two tests of the device write -12 as a number where the original takes
// it from a register, and it is one instruction longer.
s32 MtFile::FUN_00610848(const char* from, const char* to) {
    MtFile source;
    s32 result = source.FUN_00610ad8(from, 1);
    if (result != 0) {
        return result;
    }
    MtFile target;
    result = target.FUN_00610ad8(to, 2);
    if (result != 0) {
        return result;
    }
    result = source.FUN_0060f2f8();
    if (result >= 0) {
        s32 rest = result;
        u8* buffer = static_cast<u8*>(DAT_008ee120[6]->memAlloc(0x10000, 16));
        if (buffer) {
            while (rest > 0) {
                result = source.FUN_00610cdc(buffer, 0x10000);
                if (result < 0) {
                    break;
                }
                s32 read = result;
                if (read != 0) {
                    result = target.FUN_0061177c(buffer, read);
                    if (result < 0) {
                        break;
                    }
                }
                if (read == 0 || read != result) {
                    result = -13;
                    break;
                }
                rest -= read;
            }
            DAT_008ee120[6]->memFree(buffer);
            if (result > 0) {
                result = 0;
            }
        } else {
            result = -3;
        }
    }
    return result;
}
#endif
