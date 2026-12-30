#ifndef ENGINE_UNK_007F535C_H
#define ENGINE_UNK_007F535C_H

#include "engine/MtAllocator.h"
#include "engine/MtArray.h"
#include "engine/MtPropertyList.h"
#include "engine/MtVector.h"

extern MtAllocator* DAT_008d5664; // probably the allocator of the tree's leaves
extern MtAllocator* DAT_008d5798; // probably the allocator of its nodes

// A leaf of the tree below: a box and what is in it. Its vtable is at 0x8587fc; mAABB and mpData are property names.
class Unk008587fc : public MtObject {
  public:
    static void* operator new(size_t size) throw() {
        return DAT_008d5664->memAlloc(size, 16);
    }
    static void operator delete(void* p) {
        DAT_008d5664->memFree(p);
    }

    Unk008587fc(const MtAABB& box, MtObject* data) : mAABB(box), mOwnership(0) {
        mpData = data;
    }
    virtual ~Unk008587fc() {
        if (mOwnership == 1) {
            if (mpData) {
                delete mpData;
                mpData = 0;
            }
        } else if (mOwnership == 2) {
            DAT_008d5664->memFree(mpData);
            mpData = 0;
        }
    }
    virtual void vf10(MtPropertyList* list) {
        list->FUN_002234b8(MtProperty(this, "mAABB", &mAABB));
        list->FUN_002234b8(MtProperty(this, "mpData", &mpData));
    }

    MtObject* mpData;
    MtAABB mAABB;
    u8 mOwnership; // the name is ours; probably how mpData goes with the leaf: 1 deletes it, 2 frees its memory
};

// Probably a node of a tree of boxes. The names of its members are ours.
class Unk007f4be8 {
  public:
    static void* operator new(size_t size) throw() {
        return DAT_008d5798->memAlloc(size, 16);
    }
    static void operator delete(void* p);

    Unk007f4be8(MtObject** leaves, u32 count, u32 unk0, u32 unk1);
    virtual ~Unk007f4be8();

    Unk008587fc* mpLeaf;        // the leaf of a node made over only one
    Unk007f4be8* mpChildren[2]; // probably the two halves of a node made over more
};

// Probably a tree over the boxes of its leaves. The names of its members and functions are ours.
class Unk007f535c {
  public:
    Unk007f535c() : mLeaves(false) {
        mpRoot = 0;
    }
    virtual ~Unk007f535c();

    // Deletes the tree and the leaves. The name is ours.
    void clear() {
        if (mpRoot) {
            delete mpRoot;
            mpRoot = 0;
        }
        mLeaves.deleteAll();
    }

    // Makes the tree from the leaves, which it then holds instead of the list. The name is ours.
    void build() {
        if (mpRoot) {
            delete mpRoot;
            mpRoot = 0;
        }
        if (mLeaves.mLength) {
            mpRoot = new Unk007f4be8(mLeaves.mpArray, mLeaves.mLength, 0, 128);
        }
        unk04 = mLeaves.mLength;
        mLeaves.release();
    }

    u32 unk04; // probably the number of leaves the tree was made from
    Unk007f4be8* mpRoot;
    MtArray mLeaves;
};

#endif
