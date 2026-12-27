#include "engine/MtAllocators.h"

#include "engine/MtPropertyList.h"
#include "sdk/svc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

MtAllocator::Dti MtAllocator::DTI("MtAllocator", dtiOf<MtObject>(), sizeof(MtAllocator), 0, 1);
MtDefaultAllocator::Dti MtDefaultAllocator::DTI("MtDefaultAllocator", dtiOf<MtAllocator>(), sizeof(MtDefaultAllocator));
MtHeapAllocator::Dti MtHeapAllocator::DTI("MtHeapAllocator", dtiOf<MtAllocator>(), sizeof(MtHeapAllocator));
MtBlockAllocator::Dti MtBlockAllocator::DTI("MtBlockAllocator", dtiOf<MtAllocator>(), sizeof(MtBlockAllocator));
MtVirtualAllocator::Dti MtVirtualAllocator::DTI("MtVirtualAllocator", dtiOf<MtAllocator>(), sizeof(MtVirtualAllocator));

MtObject* MtAllocator::Dti::newInstance() const {
    return 0;
}

#ifdef NON_MATCHING
// The originals have the critical section's constructor in place.
MT_NEW_INSTANCE(MtDefaultAllocator)
MT_NEW_INSTANCE(MtHeapAllocator)
MT_NEW_INSTANCE(MtBlockAllocator)
MT_NEW_INSTANCE(MtVirtualAllocator)
#endif

void MtAllocator::FUN_0018cf34(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mTotalSize", &mTotalSize, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mUsedSize", &mUsedSize, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mMaxUsedSize", &mMaxUsedSize, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Total", MtProperty::TYPE_U32, &MtAllocator::FUN_0018cd80,
                                  &MtAllocator::FUN_0018d1d8, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Used", MtProperty::TYPE_U32, &MtAllocator::FUN_0018cd68,
                                  &MtAllocator::FUN_0018d1d8, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Avail", MtProperty::TYPE_U32, &MtAllocator::FUN_0018cd70,
                                  &MtAllocator::FUN_0018d1d8, MtProperty::ATTR_READ_ONLY));
}

void MtAllocator::FUN_0018d1d8(u32) {
}

#ifdef NON_MATCHING
// The original has the temporary property at the bottom of its frame; here it lies four bytes higher.
void MtAllocator::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mName", &mName, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mType", &mType, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mAttr", &mAttr));
    FUN_0018cf34(list);
    list->FUN_002234b8(
        MtProperty(this, "Map", MtProperty::TYPE_U32, &MtAllocator::FUN_0018cd68, &MtAllocator::FUN_0018d1d8));
}
#endif

#ifdef NON_MATCHING
// The original loads the attribute two instructions later.
void MtAllocator::vf18(const char* name, u16 type, u32, u16 attr) {
    FUN_0080c8d0();
    snprintf(mNameBuffer, sizeof(mNameBuffer), "%s", name);
    mNameBuffer[sizeof(mNameBuffer) - 1] = '\0';
    mName = mNameBuffer;
    mType = type;
    mAttr = attr;
    mTotalSize = 0;
    mUsedSize = 0;
    mMaxUsedSize = 0;
    mThreadId = getCurrentThreadId();
}
#endif

void MtAllocator::vf1C(const char* name, u16 type, u32, u16 attr) {
    snprintf(mNameBuffer, sizeof(mNameBuffer), "%s", name);
    mNameBuffer[sizeof(mNameBuffer) - 1] = '\0';
    mName = mNameBuffer;
    mType = type;
    mAttr = attr;
    mTotalSize = 0;
    mUsedSize = 0;
    mMaxUsedSize = 0;
    mThreadId = getCurrentThreadId();
}

u32 MtAllocator::FUN_0018cd68() {
    return mUsedSize;
}

u32 MtAllocator::FUN_0018cd70() {
    return mTotalSize - mUsedSize;
}

u32 MtAllocator::FUN_0018cd80() {
    return mTotalSize;
}

MtAllocator::~MtAllocator() {
    FUN_0066d354();
}

void* MtDefaultAllocator::alloc(u32 size, u32 align) {
    return vf28(size, align, 0, 0);
}

void* MtDefaultAllocator::alloc(u32 size, u32 align, u32 id) {
    return vf28(size, align, id, 0);
}

void* MtDefaultAllocator::vf28(u32 size, u32 align, u32, u32) {
    FUN_0018d13c();
    u8* raw = static_cast<u8*>(::malloc(size + align + 12));
    if (!raw) {
        FUN_0018d1dc();
        return 0;
    }
    u32* p = reinterpret_cast<u32*>(reinterpret_cast<u32>(raw + align + 8) & ~(align - 1));
    p[-2] = reinterpret_cast<u32>(raw);
    p[-1] = size;
    mUsedSize += size;
    mTotalSize += size;
    FUN_0018d1dc();
    return p;
}

#ifdef NON_MATCHING
// The original calls the last function and returns; here the call is a tail call.
void MtDefaultAllocator::free(void* p) {
    if (!p) {
        return;
    }
    u32* header = static_cast<u32*>(p);
    u32 size = *--header;
    void* raw = reinterpret_cast<void*>(header[-1]);
    FUN_0018d13c();
    mUsedSize -= size;
    mTotalSize -= size;
    ::free(raw);
    FUN_0018d1dc();
}
#endif

u32 MtDefaultAllocator::vf30(void* p) {
    return p ? static_cast<u32*>(p)[-1] : 0;
}

void* MtHeapAllocator::alloc(u32 size, u32 align, u32) {
    return alloc(size, align);
}

u32 MtHeapAllocator::vf30(void* p) {
    if (!p) {
        return 0;
    }
    FUN_0018d13c();
    const Block* block = static_cast<Block*>(p) - 1;
    u32 size = (block->mUnits << 4) - block->mSlack;
    FUN_0018d1dc();
    return size;
}

void MtHeapAllocator::vf10(MtPropertyList* list) {
    MtAllocator::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mRealSize", &mRealSize, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mBreakNo", &mBreakNo));
    list->FUN_002234b8(MtProperty(this, "CalledNo", &mpArea->mCalledNo, MtProperty::ATTR_READ_ONLY));
}

MtHeapAllocator::~MtHeapAllocator() {
    u32 type = mType;
    FUN_0066d3b4(type, mpArea);
}

void MtVirtualAllocator::vf10(MtPropertyList* list) {
    MtAllocator::vf10(list);
}

void* MtBlockAllocator::alloc(u32 size, u32 align, u32) {
    return alloc(size, align);
}

void* MtBlockAllocator::alloc(u32 size, u32) {
    FUN_0018d13c();
    void* p = 0;
    if (mBlockSize >= size && mEmptyPt) {
        p = mpEmpty[--mEmptyPt];
        mUsedSize += mBlockSize;
    }
    FUN_0018d1dc();
    if ((mAttr & 0x80) && p) {
        memset(p, 0, size);
    }
    return p;
}

#ifdef NON_MATCHING
// The original calls the last function and returns; here the call is a tail call.
void MtBlockAllocator::free(void* p) {
    if (!p) {
        return;
    }
    FUN_0018d13c();
    mpEmpty[mEmptyPt++] = p;
    mUsedSize -= mBlockSize;
    FUN_0018d1dc();
}
#endif

u32 MtBlockAllocator::vf30(void*) {
    return mBlockSize;
}

void MtBlockAllocator::vf10(MtPropertyList* list) {
    MtAllocator::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mBlockNum", &mBlockNum, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mBlockSize", &mBlockSize, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mEmptyPt", &mEmptyPt, MtProperty::ATTR_READ_ONLY));
}

MtBlockAllocator::~MtBlockAllocator() {
    u32 type = mType;
    FUN_0066d3b4(type, mpArea);
}

void* MtVirtualAllocator::alloc(u32 size, u32 align, u32) {
    return alloc(size, align);
}

u32 MtVirtualAllocator::vf30(void* p) {
    if (!p) {
        return 0;
    }
    FUN_0018d13c();
    u32 size = (static_cast<u32*>(p)[-4] << 4) - 32;
    FUN_0018d1dc();
    return size;
}

MtVirtualAllocator::~MtVirtualAllocator() {
    FUN_0066d3b4(0, mpArea);
}
