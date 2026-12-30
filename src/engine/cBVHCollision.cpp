// The tree of boxes over a collision mesh.
#include <string.h>

#include "engine/cBVHCollision.h"
#include "engine/Unk001de250.h"

#define BVH_MAGIC 0x43485642 // "BVHC"
#define BVH_VERSION 0x77b17b24

extern u32 DAT_008bfd20;             // probably how much of the work memory is in use
extern Unk00201f50* DAT_008bfd24[2]; // the work memory of each thread

// A box that holds everything; the name is ours.
static inline MtAABB wholeBox() {
    MtAABB box;
    box.min = DAT_008edb10;
    box.max = DAT_008edb20;
    return box;
}

MT_NEW_INSTANCE(cBVHCollision::cNodeOuadWork)

#ifdef NON_MATCHING
// 00201f58. The original calls FUN_0020543c; here it is inlined.
cBVHCollision::cNodeOuadWork::cNodeOuadWork() {
    mNode.FUN_0020543c(wholeBox());
    memset(unk78, 0, sizeof(unk78));
    memset(unk88, 0, sizeof(unk88));
    unk98 = 0;
}
#endif

cBVHCollision::cNodeOuadWork::~cNodeOuadWork() {
}

MT_NEW_INSTANCE(cBVHCollision)
MT_ALIGNED_NEW(cBVHCollision)

cBVHCollision::Node::Node() : unk20(0), unk22(0), unk24(0) {
    unk00 = DAT_00916628;
    mpChild[0] = 0;
    mpChild[1] = 0;
    mLeaf[0] = false;
    mLeaf[1] = false;
}

void cBVHCollision::vf10(MtPropertyList*) {
}

void cBVHCollision::FUN_00202118(const MtAABB& box, MtAABB* boxes, u32 num) {
    FUN_00202d9c();
    unkE4 = 0;
    mOwnBoxes = false;
    mpBoxes = boxes;
    mHeader.mBox = box;
    FUN_002023f4(num);
}

void cBVHCollision::FUN_00202190(u32 source, u32 num, bool boxes, bool keep) {
    if (boxes) {
        if (mHeader.mPrimNum > num || !mpBoxes) {
            if (mOwnBoxes) {
                freeBuffer(mpBoxes);
            }
            freeBuffer(unk7C);
            freeBuffer(unk80);
            freeBuffer(unk84);
            if (!keep) {
                mpBoxes = allocArray<MtAABB>(DTI, num);
                unk7C = allocArray<MtVector3>(DTI, num);
                unk80 = allocArray<MtVector3>(DTI, num);
                unk84 = allocArray<MtVector3>(DTI, num);
            }
        }
    }
    if (mSource != source || mHeader.mPrimNum != num) {
        unk6FC = false;
        mSource = source;
        if (keep && mHeader.mPrimNum > num) {
            mHeader.mPrimNum = num;
            return;
        }
        mHeader.mPrimNum = num;
        freeBuffer(mpIndices);
        mpIndices = allocArray<u16>(DTI, num);
        for (u32 i = 0; i < num; i++) {
            mpIndices[i] = i;
        }
    }
}

void cBVHCollision::FUN_00202b8c() {
    if (mHeader.mArrayNodes) {
        FUN_00202cdc(mpRoot);
        if (mpRoot) {
            delete[] mpRoot;
            mpRoot = 0;
        }
    } else if (mpRoot) {
        delete mpRoot;
        mpRoot = 0;
    }
}

void cBVHCollision::FUN_00202c9c() {
    if (DAT_008bfd24[0]) {
        delete[] DAT_008bfd24[0];
        memset(DAT_008bfd24, 0, sizeof(DAT_008bfd24));
    }
}

void cBVHCollision::FUN_00202cdc(Node* node) {
    if (!node) {
        return;
    }
    for (u32 i = 0; i < 2; i++) {
        Node* child = node->mpChild[i];
        node->mpChild[i] = 0;
        FUN_00202cdc(child);
    }
}

#ifdef NON_MATCHING
// 00202d1c. Two instructions before the loop differ: the original zeroes the offset and copies it to the count, and
// here the count is zeroed and copied to the offset.
void cBVHCollision::FUN_00202d1c() {
    Unk00201f50* work = new Unk00201f50[510];
    for (u32 i = 0, first = 0; i < 2; i++, first += 255) {
        DAT_008bfd24[i] = &work[first];
    }
    memset(&DAT_008bfd20, 0, sizeof(DAT_008bfd20));
}
#endif

void cBVHCollision::FUN_00202d9c() {
    if (mHeader.mArrayNodes) {
        return;
    }
    FUN_00202b8c();
    freeBuffer(mpNodes4);
    mHeader.mArrayNodes = true;
    unkE8 = 0;
    for (u32 num = mHeader.mPrimNum; num > 1;) {
        u32 half = num / 2;
        if (num != half * 2) {
            unkE8 += half + 1;
            num = half + 1;
        } else {
            unkE8 += half;
            num = half;
        }
    }
    unkE8++;
    mpRoot = new Node[unkE8];
    for (u32 i = 0; i < unkE8; i++) {
        mpRoot[i].setLeaf(0);
        mpRoot[i].setLeaf(1);
    }
}

void cBVHCollision::FUN_002052b4() {
    FUN_00202b8c();
    freeBuffer(mpNodes72);
    freeBuffer(mpNodes4);
    freeBuffer(mpIndices);
    if (mOwnBoxes) {
        freeBuffer(mpBoxes);
    }
    freeBuffer(unk7C);
    freeBuffer(unk80);
    freeBuffer(unk84);
    freeBuffer(unk3F8);
    freeBuffer(unkDC);
}

// The four bounds that a Node4 holds for one side; the name is ours.
static inline void set4(f32* bounds, f32 value) {
    bounds[0] = value;
    bounds[1] = value;
    bounds[2] = value;
    bounds[3] = value;
}

void cBVHCollision::Node4::FUN_0020543c(const MtAABB& box) {
    set4(mMinX, box.min.x);
    set4(mMinY, box.min.y);
    set4(mMinZ, box.min.z);
    set4(mMaxX, box.max.x);
    set4(mMaxY, box.max.y);
    set4(mMaxZ, box.max.z);
    for (u32 i = 0; i < 4; i++) {
        unk04[i] = 0;
    }
    unk00 = 0;
}

#ifdef NON_MATCHING
// 002054d8. The original runs on into FUN_002054e0 instead of having its body.
bool cBVHCollision::FUN_002054d8(Unk001de250& reader) {
    return FUN_002054e0(reader, false);
}
#endif

#ifdef NON_MATCHING
// 002054e0. The two registers of the first compare are swapped, and the address of the header is taken after it.
bool cBVHCollision::FUN_002054e0(Unk001de250& reader, bool) {
    FUN_002052b4();
    reader.FUN_001ddd30(&mHeader, sizeof(Header));
    if (mHeader.mMagic != BVH_MAGIC || mHeader.mVersion != BVH_VERSION) {
        memset(&mHeader, 0, sizeof(Header));
        return false;
    }
    switch (mHeader.mNodeType) {
        case NODE_NONE:
            break;
        case NODE_FOUR:
            mpNodes4 = allocArray<Node4>(DTI, mHeader.mNodeNum);
            reader.FUN_001ddd30(mpNodes4, mHeader.mNodeNum * sizeof(Node4));
            break;
        case NODE_72:
            mpNodes72 = allocArray<Node72>(DTI, mHeader.mNodeNum);
            reader.FUN_001ddd30(mpNodes72, mHeader.mNodeNum * sizeof(Node72));
            break;
    }
    return true;
}
#endif

#ifdef NON_MATCHING
// 00205614. The same stores. The original takes the three null pointers to members from the file's table of
// constants, whose entries are functions that are not in the image any more.
cBVHCollision::cBVHCollision() {
    memset(&mHeader, 0, sizeof(Header));
    mpRoot = 0;
    mpNodes72 = 0;
    mpNodes4 = 0;
    mpIndices = 0;
    mSource = 0;
    unk58[0] = 0;
    unk58[1] = 0;
    unk58[2] = 0;
    mOwnBoxes = true;
    mpBoxes = 0;
    unk7C = 0;
    unk80 = 0;
    unk84 = 0;
    unkB8 = 32;
    unk3F0 = 0;
    unk3F4 = 0;
    unk3F8 = 0;
    unkDC = 0;
    unk6FC = false;
}
#endif

cBVHCollision::~cBVHCollision() {
    FUN_002052b4();
}
