#ifndef ENGINE_C_GRID_COLLISION_H
#define ENGINE_C_GRID_COLLISION_H

#include "engine/MtObject.h"
#include "engine/MtVector.h"
#include "engine/ValueList.h"

class MtGeometry;
class MtPropertyList;
class sCollision;
class Unk0014c964;
class Unk001de250;
struct TriangleStamp; // the marks that let a query take a triangle of several cells once; not read yet

// What a query over a mesh calls for each triangle it meets.
typedef bool (sCollision::*TriangleFunc)(Unk0014c964& work, u32 index, const TriangleStamp* stamp);

// Whom a query tells of each triangle. The name is ours.
struct TriangleCall {
    sCollision* unk00;
    TriangleFunc unk04;
    Unk0014c964* unk0C;
};

// Writes values out. Only the function that cGridCollision calls is known.
class Unk0022b9d8 {
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28(const u32* src, u32 size); // probably writes
};

// The list of the triangles of one cell of a grid. The names of the template's members are ours.
template <class T> class Unk007ce528 : public ValueList<T> {
  public:
    static void* operator new[](size_t size, u32 align) throw() {
        return DAT_008ee120[4]->memAlloc(size, align);
    }
    static void operator delete[](void* p) {
        freeMemory(p);
    }

    virtual ~Unk007ce528() {
    }
    // Probably empties the list.
    virtual void vf08() {
        this->clear();
    }

    // Makes room for num elements, keeping those there are.
    void reserve(u32 num) {
        T* array = static_cast<T*>(DAT_008ee120[4]->memAlloc(num * sizeof(T), 16));
        T* old = this->mpArray;
        for (s32 i = 0, keep = this->mNum > num ? num : this->mNum; i < keep; i++) {
            array[i] = old[i];
        }
        if (old) {
            freeMemory(old);
            this->mpArray = 0;
        }
        this->mCapacity = num;
        this->mpArray = array;
    }
    void push(const T& element) {
        if (this->mNum >= this->mCapacity) {
            reserve(this->mCapacity * 2 + 2);
        }
        this->mpArray[this->mNum++] = element;
    }
    // Takes out the first element that is value.
    void remove(u32 value) {
        for (u32 i = 0; i < this->mNum;) {
            if (this->mpArray[i++] == value) {
                for (; i < this->mNum; i++) {
                    this->mpArray[i - 1] = this->mpArray[i];
                }
                this->mNum--;
                break;
            }
        }
    }
};

typedef Unk007ce528<u32> CellList32;
typedef Unk007ce528<u16> CellList16;

// A pointer to one of two arrays, the one that mCellMode says; the names are ours.
template <class Word, class Halfword> union CellModePointer {
    Word* mp32;
    Halfword* mp16;
};

// A grid over the triangles of a collision mesh, in the plane of x and z. The names of the members that start with m
// and a capital are those of the property labels, but for mCells, mpRanges, mIndices and mIndexNum.
class cGridCollision : public MtObject {
    MT_CLASS(cGridCollision)

    // The values of mCellMode; the names are ours.
    enum { CELL_U32 = 0, CELL_U16 = 1, CELL_ALL = 2 };

    // The part of the index list that is one cell's, when the lists come from the file.
    struct Range {
        u16 mNum;
        u32 mStart;
    };

    // What a query calls for each triangle of a cell; index is -1 for CELL_ALL.
    typedef u32 (cGridCollision::*IndexFunc)(s32 x, s32 z, u32 index, const TriangleCall* call,
                                             const TriangleStamp* stamp);

    // What a query hands to the functions of the cells.
    struct Query {
        cGridCollision* unk00;
        IndexFunc unk04;
        const TriangleCall* unk0C;
        u32 unk10;
        const TriangleStamp* unk14;
    };

    cGridCollision();
    virtual ~cGridCollision();
    virtual void vf10(MtPropertyList* list);

    // The functions that a walk over cells calls. The names of the types are ours.
    u32 FUN_0022b378(s32 x, s32 z, u32* num);  // adds up the triangles
    u32 FUN_0022b400(s32 x, s32 z, u32 index); // takes a triangle out of a list of words
    u32 FUN_0022b494(s32 x, s32 z, u32 index); // the same for a list of halfwords
    u32 FUN_0022b52c(s32 x, s32 z, Unk001de250& reader);
    u32 FUN_0022b680(s32 x, s32 z, Unk001de250& reader);
    u32 FUN_0022b7d8(s32 x, s32 z, u32 index); // adds a triangle to a list of words
    u32 FUN_0022b8d8(s32 x, s32 z, u32 index); // the same for a list of halfwords
    u32 FUN_0022b9d8(s32 x, s32 z, Unk0022b9d8* writer);
    u32 FUN_0022ba78(s32 x, s32 z, Unk0022b9d8* writer);
    u32 FUN_0022c700(s32 x, s32 z, u32* indices); // puts the cell's list into one array of all
    u32 FUN_0022c7a8(s32 x, s32 z, u16* indices);
    u32 FUN_0022c858(s32 x, s32 z, Unk001de250& reader); // as FUN_0022b52c
    u32 FUN_0022c9ac(s32 x, s32 z, Unk001de250& reader); // as FUN_0022b680
    u32 FUN_0022cd58(s32 x, s32 z, u32 index, const TriangleCall* call, const TriangleStamp* stamp);
    // These call for the triangles of a cell; the second group stops at the first call that returns true.
    u32 FUN_0022cd8c(s32 x, s32 z, const Query* query);
    u32 FUN_0022cfec(s32 x, s32 z, const Query* query);
    u32 FUN_0022d0c0(s32 x, s32 z, const Query* query);
    u32 FUN_0022d130(s32 x, s32 z, const Query* query);
    u32 FUN_0022d2b4(s32 x, s32 z, const Query* query);
    u32 FUN_0022d438(s32 x, s32 z, const Query* query);
    u32 FUN_0022d5bc(s32 x, s32 z, const Query* query);
    u32 FUN_0022d82c(s32 x, s32 z, const Query* query);
    u32 FUN_0022d908(s32 x, s32 z, const Query* query);
    u32 FUN_0022d978(s32 x, s32 z, const Query* query);
    u32 FUN_0022db08(s32 x, s32 z, const Query* query);
    u32 FUN_0022dc98(s32 x, s32 z, const Query* query);

    u32 FUN_0022ad94(const MtGeometry* shape, sCollision* owner, TriangleFunc func, Unk0014c964* work, u32 thread);
    u32 FUN_0022eb98(const MtGeometry* shape, sCollision* owner, TriangleFunc func, Unk0014c964* work, u32 thread);
    u32 FUN_0022a270(const MtGeometry* shape, cGridCollision* object, IndexFunc func, const TriangleCall* call,
                     u32 thread, bool first);
    u32 FUN_0022b3bc(const MtGeometry* shape, cGridCollision* object, IndexFunc func, const TriangleCall* call,
                     u32 thread);

    // The two walks below are written as templates for the types of arg. The link order shows that the original has
    // one ordinary function for each.
    // Calls func for the cells from x0, z0 to x1, z1. With stop, the first that returns nonzero is the last.
    template <class A>
    u32 FUN_0022a1dc(s32 x0, s32 z0, s32 x1, s32 z1, u32 (cGridCollision::*func)(s32 x, s32 z, A arg), A arg,
                     bool stop) {
        u32 result = 0;
        for (s32 x = x0; x <= x1; x++) {
            for (s32 z = z0; z <= z1; z++) {
                result |= (this->*func)(x, z, arg);
                if (stop && result) {
                    return result;
                }
            }
        }
        return result;
    }
    // Calls func for the cell that pos is in, if any.
    template <class A> u32 FUN_0022adf0(const MtVector3& pos, u32 (cGridCollision::*func)(s32 x, s32 z, A arg), A arg) {
        if (pos.x < mBoundingAABB.min.x || pos.x > mBoundingAABB.max.x || pos.z < mBoundingAABB.min.z ||
            pos.z > mBoundingAABB.max.z) {
            return 0;
        }
        return (this->*func)(static_cast<s16>((pos.x - mBoundingAABB.min.x) * mGridSizeInv.x),
                             static_cast<s16>((pos.z - mBoundingAABB.min.z) * mGridSizeInv.z), arg);
    }

    // The triangle that is i-th in range.
    u32 FUN_0022cd10(const Range* range, u32 i);
    bool FUN_0022e738(Unk001de250& reader);            // loads it
    bool FUN_0022e82c(Unk001de250& reader, bool fill); // the same, fill probably for making the lists from the file
    void FUN_0022e74c();                               // frees what it holds
    // Lays num by numZ cells over box.
    void FUN_00229ddc(const MtAABB& box, u32 numX, u32 numZ, u32 mode);

    // The cell at x and z, else null. The names are ours.
    Unk007ce528<u32>* getCell32(s32 x, s32 z) {
        return x < mGridNumX && z < mGridNumZ ? &mCells.mp32[z * mGridNumX + x] : 0;
    }
    Unk007ce528<u16>* getCell16(s32 x, s32 z) {
        return x < mGridNumX && z < mGridNumZ ? &mCells.mp16[z * mGridNumX + x] : 0;
    }
    Range* getRange(s32 x, s32 z) {
        return x < mGridNumX && z < mGridNumZ ? &mpRanges[z * mGridNumX + x] : 0;
    }

    u32 mMagic;
    u32 mVersion;
    MtAABB mBoundingAABB;
    CellModePointer<CellList32, CellList16> mCells;
    MtVector3 mGridSize;
    MtVector3 mGridSizeInv;
    MtVector3 mOffset;
    u16 mGridNumX;
    char unk6A[0x2];
    u16 mGridNumZ;
    char unk6E[0x2];
    u32 unk70[1][2]; // probably the number of the last query, for each depth of each thread
    u8 unk78[1];     // probably how deep each thread is in queries
    char unk79[0x3];
    u32 unk7C;    // the number of entries put into mIndices so far
    u8 mCellMode; // one of the CELL_ values
    bool unk81;   // whether the file gives the lists
    char unk82[0x2];
    Range* mpRanges;
    u32 mIndexNum;
    CellModePointer<u32, u16> mIndices;

  private:
    // What the query functions have in common; the names are ours. With stop, the first call that returns nonzero is
    // the last. queryList goes over the cell's own list, the two others over what the file gives the cell.
    u32 queryList(s32 x, s32 z, const Query* query, bool stop);
    u32 queryFileWords(s32 x, s32 z, const Query* query, bool stop); // the file's words, then the cell's list
    u32 queryFileHalfwords(s32 x, s32 z, const Query* query, bool stop);
};

#endif
