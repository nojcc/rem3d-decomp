#ifndef ENGINE_S_COLLISION_H
#define ENGINE_S_COLLISION_H

#include "engine/MtAllocator.h"
#include "engine/MtArrayCustom.h"
#include "engine/MtGeomCapsule.h"
#include "engine/MtGeomLineSegment.h"
#include "engine/MtGeomOBB.h"
#include "engine/MtGeomSphere.h"
#include "engine/MtGeomTriangle.h"
#include "engine/MtMatrix.h"
#include "engine/MtSingleton.h"
#include "engine/MtVector.h"
#include "engine/Unk00267658.h"
#include "engine/cResource.h"
#include "engine/rCollision.h"
#include "engine/cScrCommonFilter.h"
#include "engine/cCollisionNode.h"
#include "engine/cDynamicBVHCollision.h"
#include "engine/cScrCollisionMoveMatrix.h"
#include "engine/cSystem.h"
#include <float.h>
#include <string.h>

struct Unk00152a88;
struct Unk0017b300;
class Unk0014c964;
struct MtRayHit;

void FUN_00202c9c(); // frees the memory at a global pointer, if there is any

extern const u32 DAT_0083f974;
extern const u32 DAT_0083fc30;
extern const u32 DAT_00839eec; // the version of a collision file
extern const u32 DAT_00840c18;

// An element of SbcObject's list. Only one function is known.
class Unk0031c738 : public MtObject {
  public:
    void FUN_0031c738();
};

// The two kinds of list that sCollision queues changes in. This one holds objects that it makes and deletes as an
// array. The names of the templates' members are ours.
template <class T> class Unk007ce190 {
  public:
    virtual ~Unk007ce190() {
        vf08();
    }
    // Probably empties the list.
    virtual void vf08() {
        if (mpArray) {
            delete[] mpArray;
            mpArray = 0;
        }
        mNum = 0;
        mCapacity = 0;
    }

    T* get(u32 index) {
        return &mpArray[index];
    }
    void setNum(u32 num) {
        mNum = num;
    }
    // Makes room for num elements, keeping those there are.
    void reserve(u32 num) {
        T* array = new (16) T[num];
        T* old = mpArray;
        for (u32 i = 0, keep = mNum > num ? num : mNum; i < keep; i++) {
            array[i] = old[i];
        }
        if (old) {
            delete[] old;
            mpArray = 0;
        }
        mpArray = array;
        mCapacity = num;
    }
    void push(const T& element) {
        if (mNum >= mCapacity) {
            reserve(mCapacity + 1);
        }
        mpArray[mNum++] = element;
    }

    u32 mNum;
    u32 mCapacity;
    T* mpArray;
};

// This one holds values, in memory that it takes and frees itself.
template <class T> class Unk007ce378 {
  public:
    virtual ~Unk007ce378() {
        vf08();
    }
    // Probably empties the list.
    virtual void vf08() {
        if (mpArray) {
            DAT_008ee120[4]->memFree(mpArray);
            mpArray = 0;
        }
        mNum = 0;
        mCapacity = 0;
    }

    T* get(u32 index) {
        return &mpArray[index];
    }
    void setNum(u32 num) {
        mNum = num;
    }

    u32 mNum;
    u32 mCapacity;
    T* mpArray;
};

// Collision between the objects of the game. The translated names of members are those of the property labels.
class sCollision : public cSystem {
    MT_CLASS(sCollision)
    MT_SINGLETON(sCollision)

    // The parts of the attribute word that vf2C tests. The names are ours.
    enum { ATTRIBUTE_BITS = 0x3fffffff, ATTRIBUTE_INVERT = 0x40000000 };

    // An array of the things the system tests.
    class cColArray : public MtCollisionUtil::MtArrayCustom {
        MT_CLASS(cColArray)

        cColArray();
        virtual ~cColArray();
    };

    class Sbc;
    class cSbcRegistReserveInfo;
    class cSbcMoveReserveInfo;
    class cSbcMoveReserveInfoAll;
    class cSbcMoveResetReserveInfo;
    class cSbcMoveResetReserveInfoAll;

    // The registered static and moving meshes, with a tree of boxes over them for each thread.
    class cSbcArrayBP : public cColArray {
        MT_CLASS(cSbcArrayBP)

        // Layout from the factory.
        class cDBVTMaster : public MtObject {
            MT_CLASS(cDBVTMaster)

            cDBVTMaster() {
            }
            virtual ~cDBVTMaster();
            virtual void vf10(MtPropertyList* list);

            nCollision::cScrCommonFilter unk04;
            char unk14[0x4];
            cDynamicBVHCollision mDBVTStopSbc;
            cDynamicBVHCollision mDBVTMoveAllSbc;
            cDynamicBVHCollision mDBVTStopAllSbc;
            cDynamicBVHCollision mDBVTStopSbcParts;
            cDynamicBVHCollision mDBVTMoveSbcParts;
        };

        cSbcArrayBP();
        virtual ~cSbcArrayBP();
        virtual void vf10(MtPropertyList* list);
        virtual void vf18(MtObject* element, u32 index);

        // These queue one change each.
        void FUN_0014ded8(const cSbcMoveReserveInfo* info);
        void FUN_0014e07c(const cSbcMoveReserveInfoAll* info);
        void FUN_0014e33c(const cSbcMoveResetReserveInfo* info);
        void FUN_0014e434(cSbcRegistReserveInfo* info); // makes the sbc and lets the mesh go
        // Probably makes an sbc for the mesh and returns its index.
        u32 FUN_0014d98c(rCollision* mesh, u32 type, u8 group, u32 a, u32 b);
        void FUN_0014e4a0(const cSbcMoveResetReserveInfoAll* info);
        void FUN_0014de94(); // empties the trees of the stopped sbcs, their parts and the moving parts
        // Puts sbc in a tree of the array that kind picks, unless it is in one.
        void FUN_0014d5f4(Sbc* sbc, s32 kind);
        // Counts the moving parts of sbc as one of them goes from the kind before to kind, -1 being at rest, and
        // moves sbc between the trees when all of them move or one stops.
        void FUN_0014dd80(Sbc* sbc, s32 kind, s32 before);
        // Moves sbc to the trees of group from those of the group before.
        void FUN_0014dc3c(Sbc* sbc, u32 before, u32 group);
        // Puts element at index, moving those from there on up unless the place is empty. The name is ours.
        void insert(u32 index, MtObject* element) {
            u32 num = mLength;
            MtObject** array = mpArray;
            if (index < num && !array[index]) {
                array[index] = element;
            } else {
                u32 above = num - index;
                FUN_0064d7a4(0);
                array = mpArray;
                for (u32 i = 0; i < above; i++) {
                    u32 from = num - i - 1;
                    array[from + 1] = array[from];
                }
                array[index] = element;
            }
        }
        // Takes sbc out of its tree, where leaf is its leaf there, or 0 if it is in none. The name is ours.
        void remove(Sbc* sbc, cDynamicBVHCollision::Node* leaf) {
            if (leaf) {
                u32 no = sbc->unk0C.unk0C;
                cDynamicBVHCollision* tree;
                if (sbc->unk24 == -1) {
                    tree = &mDBVTStopSbc[no];
                } else if (sbc->unk24 == 0) {
                    tree = &unk1420[no];
                } else if (sbc->unk24 == 1) {
                    tree = &unkA20[no];
                } else {
                    return;
                }
                tree->FUN_00300e80(leaf);
                sbc->unk28 = 0;
                sbc->unk24 = -1;
            }
        }

        u32 unk1C;
        cDynamicBVHCollision mDBVTStopSbc[32];
        cDynamicBVHCollision unkA20[32];
        cDynamicBVHCollision unk1420[32];
        cDynamicBVHCollision mDBVTStopSbcParts[32];
        cDynamicBVHCollision mDBVTMoveSbcParts[32];
    };

    class cSbcMoveMatrix : public nCollision::cScrCollisionMoveMatrix {
        MT_CLASS(cSbcMoveMatrix)

        cSbcMoveMatrix();
        virtual ~cSbcMoveMatrix();
    };

    // A registered mesh.
    class Sbc : public MtObject {
        MT_CLASS(Sbc)

        // A part of a mesh that moves by itself. Layout from the factory.
        class Parts : public MtObject {
            MT_CLASS(Parts)

            Parts() {
                unk10 = 0;
                unk14 = 0xffffffff;
                mFlgActive = true;
                mPartsIndex = 0;
                mpOwnerSbc = 0;
            }
            Parts(Sbc* owner, u32 index) {
                unk10 = 0;
                unk14 = 0xffffffff;
                mFlgActive = true;
                mpOwnerSbc = owner;
                mPartsIndex = index;
            }
            virtual ~Parts();
            virtual void vf10(MtPropertyList* list);

            // The box around the part in its sbc's mesh; false without a mesh.
            bool FUN_006b97c0(MtAABB& box) const;

            // The functions of the properties.
            u32 FUN_00178a7c();
            void FUN_00178ab0(u32 id);
            bool FUN_006baa68() const;
            void FUN_00178f08(bool enable);
            bool FUN_006baa70() const;
            void FUN_00178f10(bool active);
            bool FUN_006b9838() const;
            void FUN_00178efc(bool set);

            u32 mPartsIndex;
            Sbc* mpOwnerSbc;
            bool mFlgActive;                   // whether the part takes part in tests
            cDynamicBVHCollision::Node* unk10; // its leaf in the tree of parts
            u32 unk14;
            cSbcMoveMatrix mMatrixInfo;
        };

        // The part at index, else null. The name is ours.
        Parts* getParts(u32 index) {
            return index < unk58.mLength ? static_cast<Parts*>(unk58.mpArray[index]) : 0;
        }

        Sbc();
        virtual ~Sbc();
        virtual void vf10(MtPropertyList* list);

        // The functions of the properties.
        bool FUN_006baa84() const;
        void FUN_00178f68(bool active);
        void FUN_00178900(u32 active); // sets the flag of every part
        cResource* FUN_0017878c();
        void FUN_001789d8(cResource* resource);
        u32 FUN_006b856c() const;
        void FUN_00177c84(u32 num);
        Parts* FUN_00178f50(u32 index);
        void FUN_001780d0(Parts* parts, u32 index);
        void FUN_0017810c(Parts* parts, u32 index);
        void FUN_00178794(u32 num);

        void releaseMesh(); // lets its mesh go; the name is ours
        void leaveTree();   // gives it no parts and takes it out of its tree; the name is ours
        // Lets the mesh it has go and takes this one. The name is ours.
        void setMesh(rCollision* mesh);
        // Changes the number of the filter's group and moves it to that group's trees. The name is ours.
        void setGroup(u32 group) {
            u8 before = unk0C.unk0C;
            unk0C.FUN_00138324(group);
            mpInstance->mSbcArray.FUN_0014dc3c(this, before, group);
        }
        void FUN_00177c88(u32 num);   // gives it num parts
        void FUN_001780d4(u32 group); // puts it in the group of the mask's lowest bit
        void FUN_00178930();          // lets its mesh go and takes it out of its tree
        // Takes one from the number of its users; true when none is left. The name is ours.
        bool removeUser() {
            bool none;
            if (mRefCount && --mRefCount) {
                none = false;
            } else {
                none = true;
            }
            return none;
        }

        bool unk04;
        bool unk05;
        char unk06[0x2];
        u32 mSbcArrayIndex;                 // its index in the list of sbcs
        nCollision::cScrCommonFilter unk0C; // which queries meet it; the number of its group picks its tree
        u32 unk1C;
        u32 mRefCount;                     // the number of its users
        s32 unk24;                         // which array of trees it is in
        cDynamicBVHCollision::Node* unk28; // its leaf there, else 0
        cSbcMoveMatrix unk2C;
        rCollision* unk54;                    // its mesh
        MtCollisionUtil::MtArrayCustom unk58; // the parts
        u8 unk74;
        char unk75[0x3];
        u32 mMovePartsNum; // the parts that move
        MtObject* mpUserPtr;
        bool mFlgUserPtrAutoDelete;
        char unk81[0x3];
    };

    // Only the size is known.
    class SbcObject : public MtObject {
        MT_CLASS(SbcObject)

        SbcObject();
        virtual ~SbcObject();
        virtual void vf10(MtPropertyList* list);

        void FUN_0017ffcc(); // empties the trees
        void setUnk142C() {
            unk142C = true;
        }
        void FUN_00180004();

        bool unk04;
        MtArray unk08;
        u32 unk1C;
        cDynamicBVHCollision unk20[32];
        cDynamicBVHCollision unkA20[32];
        Unk00267658 unk1420;
        bool unk142C;
    };

    // Layout from the factory.
    class cSbcSkinMesh : public MtObject {
        MT_CLASS(cSbcSkinMesh)

        cSbcSkinMesh() : unk58(false) {
            unk04 = true;
            unk6C = false;
        }
        virtual ~cSbcSkinMesh();
        virtual void vf10(MtPropertyList* list);

        void FUN_0014f534();
        void FUN_003013dc(); // empties its tree
        // These take a uDynamicSbc into the list and out again; nothing happens for another object.
        void FUN_0014f0c8(MtObject* object);
        void FUN_0014f1c0(MtObject* object);
        void setUnk6C() {
            unk6C = true;
        }

        bool unk04;
        cDynamicBVHCollision unk08;
        MtArray unk58;
        bool unk6C;
    };

    class cSbcHeightField : public MtObject {
        MT_CLASS(cSbcHeightField)

        // Layout from the factory and the destructor.
        class cHeightField : public MtObject {
            MT_CLASS(cHeightField)

            cHeightField() {
                unk04 = true;
                mpHeightField = 0;
            }
            virtual ~cHeightField();
            virtual void vf10(MtPropertyList* list);

            // The accessors behind the property "mpHeightField".
            cResource* FUN_0015334c();
            void FUN_00153354(cResource* resource);

            bool unk04; // "Active"
            nCollision::cScrCommonFilter unk08;
            cResource* mpHeightField; // released when this is deleted
        };

        cSbcHeightField() {
        }
        virtual ~cSbcHeightField();
        virtual void vf10(MtPropertyList* list);

        void FUN_00153600(); // deletes the height fields

        MtArray mHeightFieldArray; // owns its elements
    };

    // What is reserved for the next update: probably sbcs to register, move and reset. Layout from the factory and
    // the destructor for the first, only the sizes for the other four.
    class cSbcRegistReserveInfo : public MtObject {
        MT_CLASS(cSbcRegistReserveInfo)
        static void operator delete[](void* p);

        cSbcRegistReserveInfo() : unk04(0), unk08(0), unk0C(0xffffffff), unk10(false) {
        }
        virtual ~cSbcRegistReserveInfo();

        cResource* unk04; // the mesh; released when this is deleted
        u32* unk08;       // told the index of the sbc, if not null
        u32 unk0C;
        u8 unk10;
    };

    class cSbcMoveReserveInfo : public MtObject {
        MT_CLASS(cSbcMoveReserveInfo)
        static void* operator new[](size_t size, u32 align) throw();
        static void operator delete[](void* p);

        cSbcMoveReserveInfo();
        virtual ~cSbcMoveReserveInfo();
        cSbcMoveReserveInfo& operator=(const cSbcMoveReserveInfo& other);

        // Fills this in to move a part by matrix; false, leaving it alone, for a part that takes no part in tests
        // or has no box.
        bool FUN_0015bba0(Sbc* sbc, Sbc::Parts* parts, const MtMatrix& matrix, bool flag);

        Sbc* unk04;
        Sbc::Parts* unk08;
        bool unk0C;
        MtMatrix unk10;
    };

    class cSbcMoveReserveInfoAll : public MtObject {
        MT_CLASS(cSbcMoveReserveInfoAll)
        static void* operator new[](size_t size, u32 align) throw();
        static void operator delete[](void* p);

        cSbcMoveReserveInfoAll();
        virtual ~cSbcMoveReserveInfoAll();
        cSbcMoveReserveInfoAll& operator=(const cSbcMoveReserveInfoAll& other);

        // Fills this in to move every part of an sbc by matrix; false, leaving it alone, without a mesh.
        bool FUN_00163950(Sbc* sbc, const MtMatrix& matrix, bool flag);

        Sbc* unk04;
        bool unk08;
        MtMatrix unk10;
    };

    class cSbcMoveResetReserveInfo : public MtObject {
        MT_CLASS(cSbcMoveResetReserveInfo)

        cSbcMoveResetReserveInfo();
        virtual ~cSbcMoveResetReserveInfo();

        // Fills this in; false, leaving it alone, for a part that does not move.
        bool FUN_0016802c(Sbc* sbc, Sbc::Parts* parts);

        Sbc* unk04;
        Sbc::Parts* unk08;
    };

    class cSbcMoveResetReserveInfoAll : public MtObject {
        MT_CLASS(cSbcMoveResetReserveInfoAll)

        virtual ~cSbcMoveResetReserveInfoAll();

        char unk04[0x4];
    };

    // What a node that takes part in tests carries. Layout from the factory.
    class ActiveNodeInfo : public MtObject {
        MT_CLASS(ActiveNodeInfo)

        typedef void (MtObject::*Callback)();
        // What unk14 and unk1C are called with: the two nodes and unk24, with two more numbers for unk1C.
        typedef void (MtObject::*PairFunc)(nCollision::cCollisionNodeObject* node,
                                           nCollision::cCollisionNodeObject* other, u32 unk24);
        typedef void (MtObject::*PairFuncB)(nCollision::cCollisionNodeObject* node,
                                            nCollision::cCollisionNodeObject* other, u32 a, u32 b, u32 unk24);

        ActiveNodeInfo() : unk04(0), unk08(0), unk0C(0), unk14(0), unk1C(0), unk24(0), unk28(1) {
        }
        virtual ~ActiveNodeInfo();
        virtual void vf10(MtPropertyList* list);

        nCollision::cCollisionNodeObject* unk04; // the node
        MtObject* unk08;                         // whose functions the next three are
        Callback unk0C;                          // probably the functions the tests call, as the two below
        PairFunc unk14;
        PairFuncB unk1C;
        u32 unk24;
        u32 unk28;
    };

    class ColliderActiveNodeInfo;
    class ColliderPassiveNodeInfo;

    // Probably collides the nodes of one user with the others. Layout from the factory.
    class Collider : public MtObject {
        MT_CLASS(Collider)

        class cNodeListArray : public MtArray {
            MT_CLASS(cNodeListArray)

            cNodeListArray() : MtArray(false) {
                mAutoDelete = true;
            }

            virtual ~cNodeListArray();
            virtual void vf10(MtPropertyList* list);

            // Sets the first byte of every node list.
            void FUN_0017bf0c(bool value);
        };

        Collider() : unk18(0), unk1C(2), unk24(0), unk28(0), unk2F(0) {
        }
        virtual ~Collider();
        virtual void vf10(MtPropertyList* list);

        void FUN_0017c568();
        // Adds a node to the list at index among those of the user at list, and returns what it carries, or null.
        ColliderActiveNodeInfo* FUN_0017cdfc(nCollision::cCollisionNodeObject* node, u32 list, u32 index, u32 type,
                                             ActiveNodeInfo::Callback func, u32 a, u32 b);
        ColliderPassiveNodeInfo* FUN_0017c9c0(nCollision::cCollisionNodeObject* node, u32 i, u32 index);
        void setUnk2F() {
            unk2F = 1;
        }
        void FUN_0017c674(u32 a, u32 b, u32 c);
        void FUN_0017d118(ColliderPassiveNodeInfo* info); // probably asks for info to be taken out
        void FUN_0017d1cc(ColliderActiveNodeInfo* info);  // the same
        void FUN_0017d4d4();
        void FUN_0017d54c();
        void FUN_0017d578();

        MtArray unk04; // the node lists
        u32 unk18;     // counts the calls of FUN_0017d54c
        u32 unk1C;
        char unk20[0x4];
        u32 unk24;
        u32 unk28;
        char unk2C[0x3];
        u8 unk2F;
    };

    // Two buffers from one allocator, behind a lock. Only the destructor says so.
    class Unk500C {
      public:
        ~Unk500C() {
            if (unk0C) {
                unk14->memFree(unk0C);
                unk0C = 0;
            }
            if (unk10) {
                unk14->memFree(unk10);
                unk10 = 0;
            }
        }

        Unk00267658 unk00;
        u8* unk0C;
        u8* unk10;
        MtAllocator* unk14;
        char unk18[0xc];
    };

    // The nodes that one user has in the tests. The arrays of one list have probably one for each thread.
    class NodeList : public MtObject {
        MT_CLASS(NodeList)

        // What FUN_0017f0b8 hands to the test of two nodes for its functions. Only the first member is known.
        struct PairWork {
            ActiveNodeInfo* info;
        };

        NodeList();
        virtual ~NodeList();
        virtual void vf10(MtPropertyList* list);

        // The tests call these for what they meet. The types of the numbers are a guess.
        void FUN_0017e98c(u32 a, nCollision::cCollisionNodeObject* other, PairWork* work);
        void FUN_0017f058(u32 a, nCollision::cCollisionNodeObject* other, u32 b, u32 c, PairWork* work);
        bool FUN_0017f0ac(u32 a, nCollision::cCollisionNodeObject* node, ActiveNodeInfo* info);
        // Tests info's node against node.
        bool FUN_0017f0b8(ActiveNodeInfo* info, nCollision::cCollisionNodeObject* node, u32 b);

        bool unk04; // "Active"
        char unk05[0x3];
        u32 mNodeListIndex;
        bool unk0C; // "BVH"
        bool unk0D; // "BVH(Force Update)"
        MtArray unk10[1];
        MtArray unk24[1];
        MtArray unk38[1];
        MtArray unk4C;
        MtArray unk60;
        u32 mTotalNodeNum;
        u32 mTotalRequestNum;
        char unk7C[0x4];
        cDynamicBVHCollision mPassiveNodeBVH;
        MtArray unkD0[1];
        MtArray unkE4[1];
        MtArray unkF8[1];
        MtArray unk10C[1];
        MtArray unk120;
        MtArray unk134;
        cDynamicBVHCollision unk148;
    };

    // Layout from the factory.
    class ColliderActiveNodeInfo : public ActiveNodeInfo {
        MT_CLASS(ColliderActiveNodeInfo)

        ColliderActiveNodeInfo() : unk30(0xffffffff), unk34(true) {
        }
        virtual ~ColliderActiveNodeInfo();
        virtual void vf10(MtPropertyList* list);

        char unk2C[0x4];
        u32 unk30;
        bool unk34;
    };

    // Layout from the factory.
    class ColliderPassiveNodeInfo : public MtObject {
        MT_CLASS(ColliderPassiveNodeInfo)

        ColliderPassiveNodeInfo() : unk08(0xffffffff), unk0C(0), unk10(true), unk14(0) {
        }
        virtual ~ColliderPassiveNodeInfo();
        virtual void vf10(MtPropertyList* list);

        char unk04[0x4];
        u32 unk08;
        u32 unk0C;
        bool unk10;
        u32 unk14;
    };

    class SbcInfo;
    class SbcInfoBase : public MtObject {
        MT_CLASS(SbcInfoBase)

        virtual void vf10(MtPropertyList* list);
        // The original has zero in the slot of vf18: nothing is known of its body.
        virtual void vf18();

        // Fills info from this, with what it points to in the mesh and the matrices of the part.
        void FUN_0014d0e4(SbcInfo& info);

        u32 unk04; // the index of the sbc met
        u32 unk08; // the same again
        u32 unk0C; // the index of its part
        u32 unk10;
        u32 unk14; // the index of the polygon in the part
        u32 unk18;
        u32 unk1C;
        u32 unk20;
        u32 unk24;
        u32 unk28;
        char unk2C[0x6];
        bool unk32;
    };

    class SbcInfo : public SbcInfoBase {
        MT_CLASS(SbcInfo)

        SbcInfo();
        virtual ~SbcInfo();
        virtual void vf18(); // back to the values of a new one

        // These fill it for a part of an sbc and for a whole sbc. The matrices of matrix come first, then those of
        // other.
        void FUN_0017b664(u32 sbcIndex, u32 partsIndex, u32 matrix, u32 other);
        void FUN_0017b838(u32 sbcIndex, u32 matrix, u32 other);

        const rCollision::PartsInfo* unk34;
        const rCollision::Polygon* unk38;
        const rCollision::Vertex* unk3C; // the first of the part
        const rCollision::Material* unk40;
        char unk44[0x4];
        bool unk48; // mFlgMoveEnable of the matrices
        bool unk49; // mFlgMatResetSet of the matrices
        const MtMatrix* unk4C[4];
    };

    // What a test against a triangle mesh found.
    class TriangleInfo : public SbcInfo {
        MT_CLASS(TriangleInfo)

        TriangleInfo();
        virtual ~TriangleInfo();

        char unk5C[0x4];
        MtFloat3 unk60; // probably the normal of what was met
        char unk6C[0x4];
        MtVector3 unk70;
        MtVector3 unk80;
        char unk90[0x8];
    };

    // Layout from the factory.
    class SbcLockInfo : public SbcInfo {
        MT_CLASS(SbcLockInfo)

        char unk5C[0xc];
        MtVector3 unk68;
        MtVector3 unk78;
        MtVector3 unk88;
        char unk98[0x30];
    };

    // What a query on the sbcs carries: the kinds of query derive from it. The layouts of these
    // classes come from their factories.
    class ScrColInfoBasicBase : public MtObject {
        MT_CLASS(ScrColInfoBasicBase)

        virtual ~ScrColInfoBasicBase();

        MtVector3 unk08;
        MtVector3 unk18;
        MtVector3 unk28;
        char unk38[0x8];
        MtVector3 unk40;
        MtVector3 unk50;
        MtVector3 unk60;
        char unk70[0x4];
        SbcInfo unk74;
        char unkD0[0x10];
    };

    class ScrColInfoBasic : public ScrColInfoBasicBase {
        MT_CLASS(ScrColInfoBasic)

        ScrColInfoBasic();
        virtual ~ScrColInfoBasic();

        char unkE0[0x10];
        MtVector3 unkF0[6];
        char unk150[0x18];
    };

    class ScrColInfoFind : public ScrColInfoBasic {
        MT_CLASS(ScrColInfoFind)

        ScrColInfoFind() {
        }
        virtual ~ScrColInfoFind();

        MtVector3 unk168;
        MtVector3 unk178;
        char unk188[0x28];
    };

    class ScrColInfoCastConvex : public ScrColInfoFind {
        MT_CLASS(ScrColInfoCastConvex)

        // Probably what the cast has found so far. The name is ours.
        struct Result {
            Result() : unk00(FLT_MAX), unk04(0.0f), unk08(false) {
            }

            f32 unk00;
            f32 unk04;
            bool unk08;
        };

        ScrColInfoCastConvex() {
        }
        virtual ~ScrColInfoCastConvex();

        MtVector3 unk1B0;
        MtVector3 unk1C0;
        Result unk1D0;
        char unk1DC[0xc];
    };

    class ScrColInfoAdjustPosition : public ScrColInfoCastConvex {
        MT_CLASS(ScrColInfoAdjustPosition)

        ScrColInfoAdjustPosition() {
        }
        virtual ~ScrColInfoAdjustPosition();

        char unk1E8[0x8];
        MtVector3 unk1F0;
        MtVector3 unk200;
        char unk210[0x18];
        MtVector3 unk228;
        char unk238[0x40];
        MtVector3 unk278;
    };

    class ScrColInfoGetAreaPoly : public ScrColInfoBasic {
        MT_CLASS(ScrColInfoGetAreaPoly)

        ScrColInfoGetAreaPoly() {
        }
        virtual ~ScrColInfoGetAreaPoly();

        char unk168[0x18];
        MtVector3 unk180;
        char unk190[0x8];
        MtGeomOBB unk198;
    };

    class ScrColInfoOriginal : public ScrColInfoBasic {
        MT_CLASS(ScrColInfoOriginal)

        ScrColInfoOriginal() {
        }
        virtual ~ScrColInfoOriginal();

        char unk168[0x18];
    };

    class ScrColInfoPreTraverse : public ScrColInfoBasic {
        MT_CLASS(ScrColInfoPreTraverse)

        ScrColInfoPreTraverse() {
        }
        virtual ~ScrColInfoPreTraverse();

        char unk168[0x8];
    };

    class ScrColInfoFind4 : public ScrColInfoBasicBase {
        MT_CLASS(ScrColInfoFind4)

        virtual ~ScrColInfoFind4();

        char unkE0[0x110];
    };

    // What is called for each thing a node meets. The call at 0x17ae50 passes nine arguments: the second is the node
    // whose function it is, the third what it met. Functions that take it read the fourth as where they met.
    typedef void (MtObject::*NodeFunc)(u32, nCollision::cCollisionNodeObject*, nCollision::cCollisionNode*,
                                       const MtRayHit*, u32, u32, u32, u32, u32);

    // What sCollision holds for one of the things that take part in its tests. Only what is used is declared.
    class Node : public nCollision::cCollisionNodeObject {
        MT_CLASS(Node)

        Node(MtGeometry* geometry, s32 a, s32 b, u32 c);
        virtual ~Node();

        NodeFunc unk84; // probably the function for what it meets
    };

    sCollision();
    virtual ~sCollision();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C();
    virtual void vf28();
    // Probably whether an attribute passes a mask; with bit 30 of attr the bits of mask are inverted.
    virtual bool vf2C(u32 mask, const u32& attr);
    // The original has zero in the slots of vf30 and vf34: nothing is known of their bodies.
    virtual void vf30();
    virtual void vf34();

    u32 FUN_0014cdc8();  // the number of sbcs
    void FUN_0014cdd0(); // probably enters the critical section
    u32 FUN_0014fddc();
    f32 FUN_0014fdec(); // the wall angle
    void FUN_0014fdf4(const MtRange& range);
    void FUN_0014fdfc(f32 angle); // sets the wall angle
    u32 FUN_00152230();
    f32 FUN_00152240();                                                  // the slope angle
    bool FUN_00152248(const MtLineEnds& line, const Unk0017b300& param); // probably whether the line hits anything
    // The same, giving what was met.
    bool FUN_00156058(const MtLineEnds& line, Unk00152a88* filter, TriangleInfo* hit, const Unk0017b300& param);
    bool FUN_007f8288(const MtLineEnds& line, u32 type, u32 filter) const; // the same for a type and a filter
    void FUN_001523a4();
    void FUN_001523e8(u32 index, u32 parts, bool value);
    void FUN_0015242c();
    void FUN_0014ce5c(u32 num);
    // Call FUN_0014f0c8 and FUN_0014f1c0 of the skinned meshes.
    void FUN_0014f0bc(MtObject* object);
    void FUN_0014f1b4(MtObject* object);
    void FUN_00152430(f32 angle); // sets the slope angle
    // Probably moves a sphere or a capsule from prev to pos against the sbcs; hit says what was met and pos where
    // it ends.
    bool FUN_00154c18(MtVector3& pos, const MtVector3& prev, const MtSphere& sphere, Unk00152a88* filter,
                      TriangleInfo* hit, const Unk0017b300& param);
    bool FUN_00154d94(MtVector3& pos, const MtVector3& prev, const MtCapsule& capsule, Unk00152a88* filter,
                      TriangleInfo* hit, const Unk0017b300& param);
    // Without a filter, and the same with a second set of tests; the last without what was met.
    bool FUN_0014ca7c(MtVector3& pos, const MtVector3& prev, const MtSphere& sphere, TriangleInfo* hit,
                      const Unk0017b300& param);
    bool FUN_0014cb1c(MtVector3& pos, const MtVector3& prev, const MtCapsule& capsule, TriangleInfo* hit,
                      const Unk0017b300& param);
    bool FUN_0014fa30(MtVector3& pos, const MtVector3& prev, const MtSphere& sphere, TriangleInfo* hit,
                      const Unk0017b300& param);
    bool FUN_0014fad0(MtVector3& pos, const MtVector3& prev, const MtSphere& sphere, const Unk0017b300& param);
    bool FUN_0014fb70(MtVector3& pos, const MtVector3& prev, const MtCapsule& capsule, TriangleInfo* hit,
                      const Unk0017b300& param);
    // Set the tests of work for a sphere and for a capsule; second takes the other test for one of them.
    void FUN_0016e194(Unk0014c964& work, const Unk0017b300& param, bool second);
    void FUN_0016fafc(Unk0014c964& work, const Unk0017b300& param, bool second);
    bool FUN_0015082c(MtVector3& pos, const MtVector3& prev, const MtSphere& sphere, TriangleInfo* hit,
                      const Unk0017b300& param, Unk0014c964& work);
    bool FUN_00150954(MtVector3& pos, const MtVector3& prev, const MtCapsule& capsule, TriangleInfo* hit,
                      const Unk0017b300& param, Unk0014c964& work);
    bool FUN_0015f248(MtVector3& pos, const MtVector3& prev, const MtCapsule& capsule, TriangleInfo* hit,
                      const Unk0017b300& param, Unk0014c964& work);
    // Test against the sbcs with work: a box, or any shape.
    bool FUN_001599d4(const MtAABB& box, Unk0014c964& work);
    bool FUN_00169e98(MtGeometry* shape, Unk0014c964& work);
    // Tests shape against the part at index of sbc.
    bool FUN_001747e0(MtGeometry* shape, Sbc* sbc, u32 index, Unk0014c964& work, u32 thread);
    // What FUN_001747e0 does for one class of shape. The name is ours.
    template <class T> bool testPart(T* shape, Sbc* sbc, u32 index, Unk0014c964& work, u32 thread);
    // Probably tests the triangle at index of the part that work is at.
    bool FUN_00163c04(Unk0014c964& work, u32 index, u32 flag);
    void FUN_001540c0();
    f32 FUN_00156104(); // the ceiling angle
    // What a surface is, from the y of its normal and how it is asked for: probably 1 for ground, 2 for slope, 4 for
    // wall and 8 for ceiling, going by the angles.
    u32 FUN_00160c3c(u32 type, f32 normalY);
    void FUN_00156634();
    void FUN_00158f20();
    void FUN_00156678(f32 angle); // sets the ceiling angle
    void FUN_0015a01c();
    u32 FUN_0015c554();
    void FUN_0015e7f4();
    // The ranges of the angles taken for ground, slope, wall (from either side) and ceiling, and their setters.
    MtRange FUN_0016404c();
    void FUN_00164074(const MtRange& range);
    MtRange FUN_00165884();
    void FUN_00165b54(const MtRange& range);
    MtRange FUN_0016a850();
    void FUN_0016a87c(const MtRange& range);
    MtRange FUN_0016b948();
    u32 FUN_0016d784(u32 index);
    // These find the sbc at an index and get or set one thing of it, doing nothing where there is none.
    u32 FUN_0017bab0(u32 index);
    void FUN_0017bad8(u32 index, u32 value); // sets what FUN_0017bab0 returns
    u32 FUN_00160d68(u32 index);             // the same value as FUN_0017bab0
    u32 FUN_0016fd84(u32 index);             // the number of its filter's group
    rCollision* FUN_001617d8(u32 index);     // its mesh
    void FUN_00161b18(cUnit* owner, u32 index);
    void FUN_00180880(u32 index, bool flag);
    void FUN_00161ad4(u32 index, u32 parts, bool active);
    void FUN_00165a34(u32 index); // releases the sbc
    MtRange FUN_0016d7ac();
    void FUN_0016d8cc(u32 value, u32 index);
    void FUN_0016d8f8(const MtRange& range);
    void FUN_001617f8();
    // These queue a part's move by matrix for the next update, the second a reset of its matrices when matrix is
    // null.
    void FUN_001730fc(u32 index, u32 parts, const MtMatrix& matrix, bool flag);
    void FUN_001658b0(u32 index, const MtMatrix& matrix, bool flag); // the same as FUN_001658b4
    void FUN_001658b4(u32 index, const MtMatrix& matrix, bool flag); // the same for the whole sbc
    void FUN_0015669c(u32 index, u32 parts, const MtMatrix* matrix, bool flag);
    void FUN_0016bd58(u32 index, u32 parts, const MtMatrix* matrix, bool flag); // the same
    // Queues the same move for every part of an sbc whose entry in the mesh has this value at 0x44.
    void FUN_00158e94(u32 index, u32 value, const MtMatrix& matrix, bool flag);
    // Probably whether a moving part is to be tested against geometry.
    bool FUN_001732a4(MtGeometry* geometry, Sbc::Parts* parts, const Unk0017b300& param);
    f32 FUN_001730ec(); // the length
    void FUN_00173294(f32 length);
    u32 FUN_00160d58();
    u32 FUN_00174298();
    // Takes a user from sbc and, when none is left, has it free what it holds. The name is ours.
    void releaseSbc(Sbc* sbc) {
        if (sbc && sbc->removeUser()) {
            sbc->FUN_00178930();
        }
    }
    u32 FUN_00152374(rCollision* mesh, u32 value, u8 flag, u32 a, u32 b); // FUN_0014d98c of the sbc array
    void FUN_00157a74(u32 index);                                         // releases the sbc at index
    // Queues the move of a whole sbc to position, turned by rotation.
    void FUN_0016d7d8(u32 index, const MtVector3& position, const MtQuaternion& rotation, bool flag);
    Sbc* FUN_0017b5f4(u32 index);
    void FUN_0017b60c(Sbc* sbc, u32 index);
    void FUN_0017c65c();
    // Pass the call on to the collider.
    ColliderPassiveNodeInfo* FUN_0017c9b4(nCollision::cCollisionNodeObject* node, u32 i, u32 index);
    ColliderActiveNodeInfo* FUN_001743ec(nCollision::cCollisionNodeObject* node, u32 list, u32 index, u32 type,
                                         ActiveNodeInfo::Callback func, u32 a, u32 b);
    void FUN_0017d10c(ColliderPassiveNodeInfo* info);
    void FUN_0017d1c0(ColliderActiveNodeInfo* info);
    // These take a node into a step's tests; func is called on owner for what it meets.
    void FUN_0017d70c(nCollision::cCollisionNodeObject* node, u32 type);
    void FUN_0015c184(nCollision::cCollisionNodeObject* node, u32 type, MtObject* owner, NodeFunc func, u32 a, u32 b);
    void FUN_001537e0(const MtGeometry* geometry, Unk00152a88* result, const Unk0017b300& param);

    // The sbc at index, else null. The name is ours.
    Sbc* getSbc(u32 index) {
        return index < mSbcArray.mLength ? static_cast<Sbc*>(mSbcArray.mpArray[index]) : 0;
    }
    // The same, null for the index -1. The name is ours.
    Sbc* findSbc(u32 index) {
        return index != 0xffffffff ? getSbc(index) : 0;
    }
    rCollision* FUN_0014ecc0(u32 index); // the mesh of the sbc at index, else null

    u32 unk14;
    u32 mDefaultMaterial;
    bool unk1C;
    bool unk1D;
    bool unk1E;
    bool mUpdateLock;
    f32 mSlopeAngle; // degrees, as the two below
    f32 mWallAngle;
    f32 mCeilingAngle;
    f32 unk2C; // the sine of 90 degrees less the slope angle
    f32 unk30; // the same of the wall angle
    f32 unk34; // the sine of the ceiling angle
    u32 mForceAttrGround;
    u32 mForceAttrSlope;
    u32 mForceAttrWall;
    f32 unk44;
    f32 unk48;
    f32 mAdjPosMvSkipEpsilon;
    u32 unk50;
    // Which of the matrices of a part a test takes: probably those of thread t are at [t + 1] and [t].
    u32 unk54[2];
    f32 unk5C;
    f32 unk60;
    f32 unk64;
    f32 unk68;
    u32 mAdjPosSinkIn2AdjConvexNum;
    cSbcArrayBP mSbcArray;
    SbcObject unk3290;
    cSbcSkinMesh unk46C0;
    cSbcHeightField unk4730;
    Collider mCollider;
    bool mFlgRunColliderInSystem;
    // Work shapes, probably one for each thread.
    MtGeomOBB unk4780[6];
    MtGeomSphere unk49C0[6];
    MtGeomCapsule unk4A80[6];
    MtGeomTriangle unk4BD0[6];
    MtGeomLineSegment unk4D50[6];
    MtGeomAABB unk4E70[6];
    // What waits for the next update: six queues, each one list (the arrays have probably one for each thread) and
    // the number of entries in all of them.
    Unk007ce190<cSbcMoveReserveInfo> unk4F90[1]; // moves
    s32 unk4FA0;
    Unk007ce378<cSbcMoveResetReserveInfo> unk4FA4[1];
    s32 unk4FB4;
    Unk007ce190<cSbcRegistReserveInfo> unk4FB8[1]; // registrations
    s32 unk4FC8;
    Unk007ce378<u32> unk4FCC[1]; // the indices of sbcs to release
    s32 unk4FDC;
    Unk007ce190<cSbcMoveReserveInfoAll> unk4FE0[1];
    s32 unk4FF0;
    Unk007ce378<cSbcMoveResetReserveInfoAll> unk4FF4[1];
    s32 unk5004;
    f32 unk5008; // a length, kept squared
    Unk500C unk500C;
    MtVector3 unk5030;
};

// What a test against the sbcs carries. The name is the address of the first function that makes one.
class Unk0014c964 {
  public:
    // Calls of the system: what the third of a set is known to be.
    typedef void (sCollision::*PartFunc)(MtGeometry* shape, sCollision::SbcInfo& info,
                                         sCollision::ScrColInfoBasic* query);
    typedef void (sCollision::*Func)();

    // The tests of one kind of query. Only what the third takes is known.
    struct Funcs {
        Func unk00;
        Func unk08;
        PartFunc unk10;
        Func unk18;
        Func unk20;
        Func unk28;
    };

    Unk0014c964() {
        unkE0 = 0;
        unkE4 = 0;
        unk94 = 0;
        unk98 = 0;
        unkD4 = 0;
        unkD8 = 0;
        unkF4 = false;
        unkE8 = 0;
        memset(unk04, 0, sizeof(unk04));
    }

    sCollision* unk00;
    Funcs unk04[3];
    u32 unk94; // the set being filled
    u32 unk98; // the set in use
    char unk9C[4];
    MtGeomAABB unkA0;        // probably the box around the shape
    const MtGeometry* unkD0; // the shape
    sCollision::ScrColInfoBasic* unkD4;
    const Unk0017b300* unkD8;
    bool unkDC;
    char unkDD[3];
    sCollision::Sbc* unkE0;
    u32 unkE4;
    sCollision::SbcInfo* unkE8;
    char unkEC[8];
    bool unkF4; // probably set when the shape given is replaced by unk100
    char unkF5[0xb];
    MtGeometry* unk100;
    Unk00152a88* unk104;
    char unk108[0x20];
    u32 unk128; // probably the thread
};

#endif
