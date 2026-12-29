#include "engine/MtFileStream.h"

#include "engine/MtFile.h"

MT_NEW_INSTANCE(MtFileStream)

MtFileStream::~MtFileStream() {
}

bool MtFileStream::vf18() {
    if (mpFile) {
        return mpFile->vf40();
    }
    return false;
}

bool MtFileStream::vf1C() {
    if (mpFile) {
        return mpFile->vf44();
    }
    return false;
}

u32 MtFileStream::vf28() {
    if (mpFile) {
        return mpFile->vf34();
    }
    return 0;
}

void MtFileStream::vf24() {
    if (mpFile) {
        mpFile->vf48();
    }
}

u32 MtFileStream::vf34(void* dst, u32 size) {
    if (mpFile && vf18()) {
        return mpFile->vf20(dst, size);
    }
    return 0;
}

u32 MtFileStream::vf4C(s32 offset, u32 origin) {
    if (mpFile) {
        switch (origin) {
            case 0:
                return mpFile->vf30(offset, 1);
            case 1:
                return mpFile->vf30(offset, 2);
            case 2:
                return mpFile->vf30(offset, 3);
        }
    }
    return 0;
}

void MtFileStream::vf2C() {
    if (mpFile) {
        mpFile->vf1C();
        mpFile = 0;
    }
}

void MtFileStream::vf30() {
}

u32 MtFileStream::vf40(const void* src, u32 size) {
    if (mpFile && vf1C()) {
        return mpFile->vf2C(src, size);
    }
    return 0;
}

void MtFileStream::vf3C() {
    if (mpFile) {
        mpFile->vf28();
    }
}

u32 MtFileStream::vf48() {
    if (mpFile) {
        return mpFile->vf38();
    }
    return 0;
}

u32 MtFileStream::vf38(void* dst, u32 size) {
    if (mpFile) {
        return mpFile->vf24(dst, size);
    }
    return 0;
}

MtFileStream::MtFileStream(MtFile* file) : mpFile(file) {
}

MtFileStream::MtFileStream() : mpFile(0) {
}
