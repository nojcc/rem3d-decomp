#include "engine/MtFile.h"

#include "engine/MtAllocator.h"
#include "engine/MtThread.h"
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

inline void MtFileHandle::close() {
    if (unk08 & ~1) {
        FUN_00808008(unk08 & ~1);
        unk08 = 0;
    }
}

// Turns a result of the SDK into an error. The name is ours.
static inline s32 getError(s32 result, u32 device) {
    return device < 4 ? MtFile::translateNativeError(result, device) : -12;
}

MT_NEW_INSTANCE(MtFile)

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

bool MtFile::vf48() {
    if (mMode & 4) {
        return true;
    }
    return false;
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

MtFile::~MtFile() {
    vf1C();
}
