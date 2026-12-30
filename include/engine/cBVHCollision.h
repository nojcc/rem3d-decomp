#ifndef ENGINE_C_BVH_COLLISION_H
#define ENGINE_C_BVH_COLLISION_H

#include "engine/MtAllocator.h"
#include "engine/MtObject.h"
#include "engine/MtVector.h"

class MtPropertyList;
class Unk001de250;

// An element of the memory that cBVHCollision takes for the two threads. Only the size is known, and where its
// constructor is.
struct Unk00201f50 {
    Unk00201f50();
    static void* operator new[](size_t size) throw() {
        return DAT_008ee120[12]->memAlloc(size, 16);
    }
    static void operator delete[](void* p) {
        DAT_008ee120[12]->memFree(p);
    }

    char unk00[0x20];
};

// A tree of boxes over the triangles of a collision mesh.
class cBVHCollision : public MtObject {
    MT_CLASS(cBVHCollision)

    // The values of Header::mNodeType; the names are ours.
    enum { NODE_NONE = 0, NODE_FOUR = 1, NODE_72 = 2 };

    // What the file starts with. The names are ours.
    struct Header {
        u32 mMagic;
        u32 mVersion;
        u32 mNodeType; // one of the NODE_ values
        char unk0C[0x4];
        MtAABB mBox;
        u32 mNodeNum; // of the nodes that the file gives
        u32 mPrimNum;
        bool mArrayNodes; // whether the nodes of mpRoot are one array
        char unk39[0x7];
    };

    // A node of the tree that is built here: a box, and two nodes or leaves below it. The names are ours.
    struct Node {
        Node();
        ~Node() {
            if (!mLeaf[0] && mpChild[0]) {
                delete mpChild[0];
                mpChild[0] = 0;
            }
            if (!mLeaf[1] && mpChild[1]) {
                delete mpChild[1];
                mpChild[1] = 0;
            }
        }
        static void* operator new(size_t size) throw() {
            return DAT_008ee120[11]->memAlloc(size, 16);
        }
        static void* operator new[](size_t size) throw() {
            return Node::operator new(size);
        }
        static void operator delete(void* p) {
            DAT_008ee120[11]->memFree(p);
        }
        static void operator delete[](void* p) {
            Node::operator delete(p);
        }
        void setLeaf(u32 i) { // the name is ours
            mLeaf[i] = true;
        }

        MtAABB unk00;
        u16 unk20;
        u16 unk22;
        u8 unk24;
        char unk25;
        bool mLeaf[2]; // whether mpChild holds no node
        Node* mpChild[2];
    };

    // A node with four boxes, each bound in an array of its own.
    struct Node4 {
        void FUN_0020543c(const MtAABB& box); // sets all four boxes to box, and clears the rest

        u32 unk00;
        u16 unk04[4];
        char unk0C[0x4];
        f32 mMinX[4];
        f32 mMinY[4];
        f32 mMinZ[4];
        f32 mMaxX[4];
        f32 mMaxY[4];
        f32 mMaxZ[4];
    };

    // Probably what a walk through a tree of nodes with four boxes works with. The name is the game's, spelled so.
    class cNodeOuadWork : public MtObject {
        MT_CLASS(cNodeOuadWork)

        cNodeOuadWork();
        virtual ~cNodeOuadWork();

        u32 unk04;
        Node4 mNode;
        u32 unk78[4];
        u32 unk88[4];
        u32 unk98;
        char unk9C[0x4];
    };

    // The other kind of node that a file gives. Only the size is known.
    struct Node72 {
        char unk00[0x48];
    };

    typedef void (cBVHCollision::*Func)(u32 index);

    cBVHCollision();
    virtual ~cBVHCollision();
    virtual void vf10(MtPropertyList* list);

    bool FUN_002054d8(Unk001de250& reader);            // loads it
    bool FUN_002054e0(Unk001de250& reader, bool fill); // the same; fill is not read
    void FUN_002052b4();                               // frees what it holds
    void FUN_00202b8c();                               // frees the nodes of mpRoot
    void FUN_00202cdc(Node* node);                     // takes the nodes below node apart
    void FUN_00202d9c();                               // makes the array of nodes for mHeader.mPrimNum primitives
    // Builds the tree over boxes, which lie in box.
    void FUN_00202118(const MtAABB& box, MtAABB* boxes, u32 num);
    // Probably makes room for num primitives of what source says.
    void FUN_00202190(u32 source, u32 num, bool boxes, bool keep);
    void FUN_002023f4(u32 num);
    static void FUN_00202c9c(); // frees the work memory
    static void FUN_00202d1c(); // takes it

    // Frees what p points to with the allocator of this class; the name is ours.
    template <class T> static void freeBuffer(T*& p) {
        T* old = p;
        if (old) {
            DTI.FUN_008048e0()->memFree(old);
            p = 0;
        }
    }

    Header mHeader;
    Node* mpRoot;
    Node72* mpNodes72;
    Node4* mpNodes4;
    u32 mSource; // the first argument of FUN_00202190
    Func unk58[3];
    u16* mpIndices; // of the primitives
    bool mOwnBoxes; // whether mpBoxes is memory that this took
    MtAABB* mpBoxes;
    MtVector3* unk7C; // one for each primitive
    MtVector3* unk80; // the same
    MtVector3* unk84; // the same
    MtVector3 unk88;
    MtVector3 unk98;
    MtVector3 unkA8;
    u32 unkB8;
    char unkBC[0x20];
    u8* unkDC;
    char unkE0[0x4];
    u32 unkE4;
    u32 unkE8; // how many nodes mpRoot holds
    char unkEC[0x304];
    u32 unk3F0;
    u32 unk3F4;
    u8* unk3F8;
    char unk3FC[0x300];
    bool unk6FC;
    char unk6FD[0x6b];
};

#endif
