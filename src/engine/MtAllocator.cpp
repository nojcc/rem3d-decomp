#include "engine/MtAllocators.h"

#include "engine/MtPropertyList.h"
#include "sdk/svc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

MtAllocator::MyDTI MtAllocator::DTI("MtAllocator", dtiOf<MtObject>(), sizeof(MtAllocator), 0, 1);
MtDefaultAllocator::MyDTI MtDefaultAllocator::DTI("MtDefaultAllocator", dtiOf<MtAllocator>(),
                                                  sizeof(MtDefaultAllocator));
MtHeapAllocator::MyDTI MtHeapAllocator::DTI("MtHeapAllocator", dtiOf<MtAllocator>(), sizeof(MtHeapAllocator));
MtBlockAllocator::MyDTI MtBlockAllocator::DTI("MtBlockAllocator", dtiOf<MtAllocator>(), sizeof(MtBlockAllocator));
MtVirtualAllocator::MyDTI MtVirtualAllocator::DTI("MtVirtualAllocator", dtiOf<MtAllocator>(),
                                                  sizeof(MtVirtualAllocator));

MtObject* MtAllocator::MyDTI::newInstance() const {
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

void* MtDefaultAllocator::memAlloc(u32 size, u32 align) {
    return vf28(size, align, 0, 0);
}

void* MtDefaultAllocator::memAlloc(u32 size, u32 align, u32 id) {
    return vf28(size, align, id, 0);
}

void* MtDefaultAllocator::vf28(u32 size, u32 align, u32, u32) {
    FUN_0018d13c();
    u8* raw = static_cast<u8*>(::malloc(size + align + 12));
    if (!raw) {
        FUN_0018d1dc();
        return 0;
    }
    u8* p = reinterpret_cast<u8*>(reinterpret_cast<u32>(raw + align + sizeof(Header)) & ~(align - 1));
    Header* header = Header::of(p);
    header->mpRaw = raw;
    header->mSize = size;
    mUsedSize += size;
    mTotalSize += size;
    FUN_0018d1dc();
    return p;
}

#ifdef NON_MATCHING
// The original calls the last function and returns; here the call is a tail call.
void MtDefaultAllocator::memFree(void* p) {
    if (!p) {
        return;
    }
    Header* header = Header::of(p);
    u32 size = header->mSize;
    u8* raw = header->mpRaw;
    FUN_0018d13c();
    mUsedSize -= size;
    mTotalSize -= size;
    ::free(raw);
    FUN_0018d1dc();
}
#endif

u32 MtDefaultAllocator::vf30(void* p) {
    return p ? Header::of(p)->mSize : 0;
}

// Which list of free blocks holds those of this size. The names of these helpers are ours.
static inline u32 listIndex(u32 units) {
    u32 index = 16;
    if (units < 0x10000) {
        union {
            f32 value;
            u32 bits;
        } size;
        size.value = static_cast<f32>(units);
        index = (size.bits >> 23) - 127;
    }
    return index;
}

// Puts a block into the list of its free size, which is in the order of the addresses from the fifth list on.
static inline void insertFree(MtHeapAllocator::Block* lists, MtHeapAllocator::Block* block) {
    u32 index = listIndex(block->mFreeUnits);
    MtHeapAllocator::Block* head = &lists[index];
    MtHeapAllocator::Block* at = &lists[index + 1];
    if (index > 4) {
        for (MtHeapAllocator::Block* n = at->mpPrevFree; n != head && block <= n; n = n->mpPrevFree) {
            at = n;
        }
    }
    block->mpNextFree = at;
    block->mpPrevFree = at->mpPrevFree;
    at->mpPrevFree->mpNextFree = block;
    at->mpPrevFree = block;
}

#ifdef NON_MATCHING
// The original keeps two additions of constants apart that are joined here (the size asked for, and the number of the
// list), computes both list numbers in one stack slot and rounds the block's address with other registers.
void* MtHeapAllocator::memAlloc(u32 size, u32 align) {
    FUN_0018d13c();
    u32 units = (align + sizeof(Block) + size + 15) >> 4;
    Block* prevFree = &mFreeList[listIndex(units)];
    for (Block* block = prevFree->mpNextFree; block; prevFree = block, block = block->mpNextFree) {
        if (block->mFreeUnits >= units) {
            u32 offset = block->mOffset;
            u8* end = reinterpret_cast<u8*>(block) + (block->mUnits << 4);
            u32 data = (reinterpret_cast<u32>(end - offset) + align - 1 + sizeof(Block)) & (0 - align);
            Block* fresh = reinterpret_cast<Block*>(data) - 1;
            offset += reinterpret_cast<u8*>(fresh) - end;
            Block* next = block->mpNext;
            fresh->mpNext = next;
            if (next) {
                next->mpPrev = fresh;
            }
            fresh->mpPrev = block;
            fresh->mUnits = units;
            fresh->mOffset = offset;
            fresh->mFreeUnits = block->mFreeUnits - units;
            fresh->mSlack = (units << 4) - size;
            block->mpNext = fresh;
            block->mFreeUnits = 0;
            block->mpPrevFree = 0;
            prevFree->mpNextFree = block->mpNextFree;
            block->mpNextFree->mpPrevFree = prevFree;
            if (!fresh->mFreeUnits) {
                fresh->mpPrevFree = 0;
            } else {
                insertFree(mFreeList, fresh);
            }
            mUsedSize += units << 4;
            void* p = fresh + 1;
            FUN_0018d1dc();
            if (mAttr & 0x80) {
                memset(p, 0, size);
            }
            return p;
        }
    }
    FUN_0018d1dc();
    return 0;
}

// The original calls the last function and returns, at both ends; here the calls are tail calls.
void MtHeapAllocator::memFree(void* p) {
    if (!p) {
        return;
    }
    FUN_0018d13c();
    Block* block = static_cast<Block*>(p) - 1;
    Block* prev = block->mpPrev;
    mUsedSize -= block->mUnits << 4;
    if (prev) {
        prev->mFreeUnits += block->mUnits + block->mFreeUnits;
        block->mpPrev = 0;
        if (block->mpNext) {
            prev->mpNext = block->mpNext;
            block->mpNext->mpPrev = prev;
        } else {
            prev->mpNext = 0;
        }
        if (block->mpPrevFree) {
            block->mpPrevFree->mpNextFree = block->mpNextFree;
            block->mpNextFree->mpPrevFree = block->mpPrevFree;
        }
        if (prev->mpPrevFree) {
            prev->mpPrevFree->mpNextFree = prev->mpNextFree;
            prev->mpNextFree->mpPrevFree = prev->mpPrevFree;
        }
        insertFree(mFreeList, prev);
    }
    FUN_0018d1dc();
}
#endif

void* MtHeapAllocator::memAlloc(u32 size, u32 align, u32) {
    return memAlloc(size, align);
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

void* MtBlockAllocator::memAlloc(u32 size, u32 align, u32) {
    return memAlloc(size, align);
}

void* MtBlockAllocator::memAlloc(u32 size, u32) {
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
void MtBlockAllocator::memFree(void* p) {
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

void* MtVirtualAllocator::memAlloc(u32 size, u32 align, u32) {
    return memAlloc(size, align);
}

u32 MtVirtualAllocator::vf30(void* p) {
    if (!p) {
        return 0;
    }
    FUN_0018d13c();
    u32 size = (Block::of(p)->mUnits << 4) - sizeof(Block);
    FUN_0018d1dc();
    return size;
}

MtVirtualAllocator::~MtVirtualAllocator() {
    FUN_0066d3b4(0, mpArea);
}
