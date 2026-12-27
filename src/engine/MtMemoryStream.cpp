#include "engine/MtMemoryStream.h"

#include <string.h>

#ifdef NON_MATCHING
MT_NEW_INSTANCE(MtMemoryStream)
#endif

bool MtMemoryStream::vf18() {
    if ((mMode & MODE_READ) && mpBuffer && mSize) {
        return true;
    }
    return false;
}

bool MtMemoryStream::vf1C() {
    return (mMode & (MODE_WRITE | MODE_GROW)) && mpBuffer;
}

u32 MtMemoryStream::vf28() {
    return mPos;
}

u32 MtMemoryStream::vf34(void* dst, u32 size) {
    if (!vf18()) {
        return 0;
    }
    if (mPos + size > mSize) {
        size = mSize - mPos;
    }
    memcpy(dst, mpBuffer + mPos, size);
    mPos += size;
    return size;
}

u32 MtMemoryStream::vf4C(s32 offset, u32 origin) {
    switch (origin) {
        case 0:
            mPos = offset;
            if (mPos > mSize) {
                mPos = mSize;
            }
            return mPos;
        case 1:
            mPos += offset;
            if (mPos > mSize) {
                mPos = mSize;
            }
            return mPos;
        case 2:
            if (static_cast<s32>(mSize) < offset) {
                mPos = 0;
            } else {
                mPos = mSize - offset;
            }
            break;
        default:
            return 0;
    }
    return mPos;
}

void MtMemoryStream::vf30() {
}

u32 MtMemoryStream::vf40(const void* src, u32 size) {
    if (!vf1C()) {
        return 0;
    }
    if (mMode & MODE_GROW) {
        while (mPos + size >= mSize) {
            u32 newSize = mSize * 2;
            u8* buffer = static_cast<u8*>(mpAllocator->memAlloc(newSize, 16));
            memcpy(buffer, mpBuffer, mPos);
            mSize = newSize;
            mpAllocator->memFree(mpBuffer);
            mpBuffer = buffer;
        }
    }
    memcpy(mpBuffer + mPos, src, size);
    mPos += size;
    return size;
}

void* MtMemoryStream::vf54() {
    return mpBuffer;
}

u32 MtMemoryStream::vf48() {
    return mSize;
}

u32 MtMemoryStream::vf38(void* dst, u32 size) {
    if (!vf18()) {
        return 0;
    }
    if (mPos + size > mSize) {
        size = mSize - mPos;
    }
    memcpy(dst, mpBuffer + mPos, size);
    mPos += size;
    return size;
}

MtMemoryStream::MtMemoryStream(void* buffer, u32 size, u32 mode) {
    mMode = mode;
    mPos = 0;
    mpBuffer = static_cast<u8*>(buffer);
    mSize = size;
}

MtMemoryStream::MtMemoryStream(u32 size, u32 mode, MtAllocator* allocator) : mpAllocator(allocator) {
    if (!mpAllocator) {
        mpAllocator = DAT_008ee120[6];
    }
    mPos = 0;
    mSize = size;
    mMode = mode;
    mpBuffer = static_cast<u8*>(mpAllocator->memAlloc(size, 16));
}

MtMemoryStream::~MtMemoryStream() {
    if (mMode & MODE_GROW) {
        mpAllocator->memFree(mpBuffer);
    }
    mpBuffer = 0;
    mPos = 0;
    mSize = 0;
}
