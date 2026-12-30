// The grid over a collision mesh. One static initialiser registers the class; it is not here yet.
#include <string.h>

#include "engine/cGridCollision.h"
#include "engine/MtPropertyList.h"
#include "engine/Unk001de250.h"

#define GRID_MAGIC 0x6f637267 // "grco"
#define GRID_VERSION 0x77c09c94

MT_NEW_INSTANCE(cGridCollision)
MT_ALIGNED_NEW(cGridCollision)

#ifdef NON_MATCHING
// 00229ddc. The same steps; the two divisions and their stores are ordered differently.
void cGridCollision::FUN_00229ddc(const MtAABB& box, u32 numX, u32 numZ, u32 mode) {
    FUN_0022e74c();
    f32 width = box.max.x - box.min.x;
    f32 depth = box.max.z - box.min.z;
    mMagic = GRID_MAGIC;
    mVersion = GRID_VERSION;
    mGridSize = MtVector3(width / numX, 0.0f, depth / numZ);
    mGridSizeInv = MtVector3(1.0f / mGridSize.x, 0.0f, 1.0f / mGridSize.z);
    mOffset = box.min;
    mGridNumX = numX;
    mGridNumZ = numZ;
    mBoundingAABB = box;
    memset(unk70, 0, sizeof(unk70));
    memset(unk78, 0, sizeof(unk78));
    mCellMode = mode;
    if (!unk81) {
        switch (mCellMode) {
            case CELL_U32:
                mCells.mp32 = new (16) Unk007ce528<u32>[mGridNumX * mGridNumZ];
                break;
            case CELL_U16:
                mCells.mp16 = new (16) Unk007ce528<u16>[mGridNumX * mGridNumZ];
                break;
            case CELL_ALL:
                mCells.mp32 = 0;
                break;
        }
    }
}
#endif

cGridCollision::cGridCollision() {
    mMagic = 0;
    mVersion = 0;
    mCells.mp32 = 0;
    mGridSize = DAT_008edac0;
    mGridSizeInv = DAT_008edac0;
    mOffset = DAT_008edac0;
    mGridNumX = 0;
    mGridNumZ = 0;
    mCellMode = CELL_U32;
    unk7C = 0;
    unk81 = false;
    mpRanges = 0;
    mIndexNum = 0;
    mIndices.mp32 = 0;
    memset(unk70, 0, sizeof(unk70));
    memset(unk78, 0, sizeof(unk78));
}

cGridCollision::~cGridCollision() {
    FUN_0022e74c();
}

#ifdef NON_MATCHING
// 0022aeb0. The same calls. The offsets into the constant table of this file differ, because the original's table
// has entries before these that this one does not have.
void cGridCollision::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "VersionInfo", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mMagic", &mMagic));
    list->FUN_002234b8(MtProperty(this, "mVersion", &mVersion));
    list->FUN_002234b8(MtProperty(this, "GridInfo", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mBoundingAABB", &mBoundingAABB));
    list->FUN_002234b8(MtProperty(this, "mGridSize", &mGridSize));
    list->FUN_002234b8(MtProperty(this, "mGridSizeInv", &mGridSizeInv));
    list->FUN_002234b8(MtProperty(this, "mOffset", &mOffset));
    list->FUN_002234b8(MtProperty(this, "mGridNumX", &mGridNumX));
    list->FUN_002234b8(MtProperty(this, "mGridNumZ", &mGridNumZ));
    list->FUN_002234b8(MtProperty(this, "GridElementInfo", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mCellMode", &mCellMode));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

#ifdef NON_MATCHING
// 0022b378. Four words off: the original reads the number of a cell that is there before it tests for one that
// is not.
u32 cGridCollision::FUN_0022b378(s32 x, s32 z, u32* num) {
    *num += x < mGridNumX && z < mGridNumZ ? mCells.mp32[z * mGridNumX + x].mNum : 0;
    return 0;
}
#endif

u32 cGridCollision::FUN_0022b3bc(const MtGeometry* shape, cGridCollision* object, IndexFunc func,
                                 const TriangleCall* call, u32 thread) {
    return FUN_0022a270(shape, object, func, call, thread, false);
}

#ifdef NON_MATCHING
// 0022ad94. Right but for the offset into the constant table of this file, for the same reason.
u32 cGridCollision::FUN_0022ad94(const MtGeometry* shape, sCollision* owner, TriangleFunc func, Unk0014c964* work,
                                 u32 thread) {
    TriangleCall call = { owner, func, work };
    return FUN_0022a270(shape, this, &cGridCollision::FUN_0022cd58, &call, thread, true);
}
#endif

#ifdef NON_MATCHING
// 0022b400. The same steps, in other registers; the original reads the list's array once.
u32 cGridCollision::FUN_0022b400(s32 x, s32 z, u32 index) {
    getCell32(x, z)->remove(index);
    return 0;
}
#endif

#ifdef NON_MATCHING
// 0022b494, as FUN_0022b400.
u32 cGridCollision::FUN_0022b494(s32 x, s32 z, u32 index) {
    getCell16(x, z)->remove(index);
    return 0;
}
#endif

#ifdef NON_MATCHING
// 0022b52c. The read number is reused for the values of the list, as here. The original keeps the reader in memory
// and copies the list's pointer for each push.
u32 cGridCollision::FUN_0022b52c(s32 x, s32 z, Unk001de250& reader) {
    Unk007ce528<u32>* cell = getCell32(x, z);
    u32 num;
    reader.FUN_001ddd30(&num, 4);
    for (u32 i = 0; i < num; i++) {
        reader.FUN_001ddd30(&num, 4);
        cell->push(num);
    }
    return 1;
}
#endif

#ifdef NON_MATCHING
// 0022b680. What differs from the original is as in FUN_0022b52c.
u32 cGridCollision::FUN_0022b680(s32 x, s32 z, Unk001de250& reader) {
    Unk007ce528<u16>* cell = getCell16(x, z);
    u32 num;
    reader.FUN_001ddd30(&num, 4);
    for (u32 i = 0; i < num; i++) {
        u16 index;
        reader.FUN_001ddd30(&index, 2);
        cell->push(index);
    }
    return 1;
}
#endif

#ifdef NON_MATCHING
// 0022b7d8. The growth of the list is compiled in another order.
u32 cGridCollision::FUN_0022b7d8(s32 x, s32 z, u32 index) {
    getCell32(x, z)->push(index);
    return 0;
}
#endif

#ifdef NON_MATCHING
// 0022b8d8, as FUN_0022b7d8.
u32 cGridCollision::FUN_0022b8d8(s32 x, s32 z, u32 index) {
    getCell16(x, z)->push(index);
    return 0;
}
#endif

#ifdef NON_MATCHING
// 0022b9d8. One stack word less than the original.
u32 cGridCollision::FUN_0022b9d8(s32 x, s32 z, Unk0022b9d8* writer) {
    const Unk007ce528<u32>* cell = getCell32(x, z);
    u32 num = cell->mNum;
    writer->vf28(&num, 4);
    for (u32 i = 0; i < num; i++) {
        num = cell->mpArray[i];
        writer->vf28(&num, 4);
    }
    return 1;
}
#endif

#ifdef NON_MATCHING
// 0022ba78. One register differs.
u32 cGridCollision::FUN_0022ba78(s32 x, s32 z, Unk0022b9d8* writer) {
    const Unk007ce528<u16>* cell = getCell16(x, z);
    u32 num = cell->mNum;
    writer->vf28(&num, 4);
    for (u32 i = 0; i < num; i++) {
        u32 index = cell->mpArray[i];
        writer->vf28(&index, 2);
    }
    return 1;
}
#endif

u32 cGridCollision::FUN_0022c700(s32 x, s32 z, u32* indices) {
    Range* range = getRange(x, z);
    const Unk007ce528<u32>* cell = getCell32(x, z);
    range->mStart = unk7C;
    for (u32 i = 0; i < cell->mNum; i++) {
        u32 value = cell->mpArray[i];
        indices[unk7C] = value;
        unk7C++;
    }
    range->mNum = unk7C - range->mStart;
    return 0;
}

u32 cGridCollision::FUN_0022c7a8(s32 x, s32 z, u16* indices) {
    Range* range = getRange(x, z);
    const Unk007ce528<u16>* cell = getCell16(x, z);
    range->mStart = unk7C;
    for (u32 i = 0; i < cell->mNum; i++) {
        u16 value = cell->mpArray[i];
        indices[unk7C] = value;
        unk7C++;
    }
    range->mNum = unk7C - range->mStart;
    return 0;
}

#ifdef NON_MATCHING
// 0022c858. Alike to the byte with FUN_0022b52c; the original has the body in both.
u32 cGridCollision::FUN_0022c858(s32 x, s32 z, Unk001de250& reader) {
    return FUN_0022b52c(x, z, reader);
}
#endif

#ifdef NON_MATCHING
// 0022c9ac. Alike to the byte with FUN_0022b680.
u32 cGridCollision::FUN_0022c9ac(s32 x, s32 z, Unk001de250& reader) {
    return FUN_0022b680(x, z, reader);
}
#endif

u32 cGridCollision::FUN_0022cd10(const Range* range, u32 i) {
    switch (mCellMode) {
        case CELL_U32:
            return mIndices.mp32[range->mStart + i];
        case CELL_U16:
            return mIndices.mp16[range->mStart + i];
        default:
            return 0;
    }
}

u32 cGridCollision::FUN_0022cd58(s32, s32, u32 index, const TriangleCall* call, const TriangleStamp* stamp) {
    return (call->unk00->*call->unk04)(*call->unk0C, index, stamp);
}

#ifdef NON_MATCHING
// The calls for the cell's own list. The original has them in place in each function that makes them.
inline u32 cGridCollision::queryList(s32 x, s32 z, const Query* query, bool stop) {
    u32 result = 0;
    cGridCollision* object = query->unk00;
    IndexFunc func = query->unk04;
    const TriangleCall* call = query->unk0C;
    const TriangleStamp* stamp = query->unk14;
    switch (mCellMode) {
        case CELL_ALL:
            result |= (object->*func)(x, z, 0xffffffff, call, stamp);
            break;
        case CELL_U32: {
            const Unk007ce528<u32>* cell = getCell32(x, z);
            for (u32 i = 0; i < cell->mNum; i++) {
                result |= (object->*func)(x, z, cell->mpArray[i], call, stamp);
                if (stop && result) {
                    break;
                }
            }
            break;
        }
        case CELL_U16: {
            const Unk007ce528<u16>* cell = getCell16(x, z);
            for (u32 i = 0; i < cell->mNum; i++) {
                result |= (object->*func)(x, z, cell->mpArray[i], call, stamp);
                if (stop && result) {
                    break;
                }
            }
            break;
        }
    }
    return result;
}
#endif

#ifdef NON_MATCHING
// The calls for the words that the file gives the cell, then for its list.
inline u32 cGridCollision::queryFileWords(s32 x, s32 z, const Query* query, bool stop) {
    u32 result = 0;
    cGridCollision* object = query->unk00;
    IndexFunc func = query->unk04;
    const TriangleCall* call = query->unk0C;
    const TriangleStamp* stamp = query->unk14;
    const Range* range = getRange(x, z);
    if (!range) {
        return 0;
    }
    const u32* indices = mIndices.mp32 + range->mStart;
    for (u32 i = 0; i < range->mNum; i++) {
        result |= (object->*func)(x, z, indices[i], call, stamp);
        if (stop && result) {
            return result;
        }
    }
    result |= queryList(x, z, query, stop);
    return result;
}
#endif

#ifdef NON_MATCHING
// The calls for the halfwords that the file gives the cell; the cell's list is not looked at.
inline u32 cGridCollision::queryFileHalfwords(s32 x, s32 z, const Query* query, bool stop) {
    u32 result = 0;
    cGridCollision* object = query->unk00;
    IndexFunc func = query->unk04;
    const TriangleCall* call = query->unk0C;
    const TriangleStamp* stamp = query->unk14;
    const Range* range = getRange(x, z);
    if (!range) {
        return 0;
    }
    const u16* indices = mIndices.mp16 + range->mStart;
    for (u32 i = 0; i < range->mNum; i++) {
        result |= (object->*func)(x, z, indices[i], call, stamp);
        if (stop && result) {
            return result;
        }
    }
    return result;
}
#endif

#ifdef NON_MATCHING
// 0022cd8c. The original has the walk of the cell's list in place; here queryList is not inlined.
u32 cGridCollision::FUN_0022cd8c(s32 x, s32 z, const Query* query) {
    return queryFileWords(x, z, query, false);
}
#endif

#ifdef NON_MATCHING
// 0022cfec. The query's four words are loaded in another order.
u32 cGridCollision::FUN_0022cfec(s32 x, s32 z, const Query* query) {
    return queryFileHalfwords(x, z, query, false);
}
#endif

u32 cGridCollision::FUN_0022d0c0(s32 x, s32 z, const Query* query) {
    cGridCollision* object = query->unk00;
    IndexFunc func = query->unk04;
    const TriangleCall* call = query->unk0C;
    const TriangleStamp* stamp = query->unk14;
    const Range* range = getRange(x, z);
    if (!range) {
        return 0;
    }
    return (object->*func)(x, z, 0xffffffff, call, stamp);
}

#ifdef NON_MATCHING
// 0022d130. The original has the walk of the list in place; here queryList is not inlined.
u32 cGridCollision::FUN_0022d130(s32 x, s32 z, const Query* query) {
    return queryList(x, z, query, false);
}
#endif

#ifdef NON_MATCHING
// 0022d2b4. Alike to the byte with FUN_0022d130.
u32 cGridCollision::FUN_0022d2b4(s32 x, s32 z, const Query* query) {
    return FUN_0022d130(x, z, query);
}
#endif

#ifdef NON_MATCHING
// 0022d438. Alike to the byte with FUN_0022d130.
u32 cGridCollision::FUN_0022d438(s32 x, s32 z, const Query* query) {
    return FUN_0022d130(x, z, query);
}
#endif

#ifdef NON_MATCHING
// 0022d5bc. FUN_0022cd8c that stops.
u32 cGridCollision::FUN_0022d5bc(s32 x, s32 z, const Query* query) {
    return queryFileWords(x, z, query, true);
}
#endif

#ifdef NON_MATCHING
// 0022d82c. FUN_0022cfec that stops.
u32 cGridCollision::FUN_0022d82c(s32 x, s32 z, const Query* query) {
    return queryFileHalfwords(x, z, query, true);
}
#endif

// Alike to the byte with FUN_0022d0c0, which is inlined here.
u32 cGridCollision::FUN_0022d908(s32 x, s32 z, const Query* query) {
    return FUN_0022d0c0(x, z, query);
}

#ifdef NON_MATCHING
// 0022d978. FUN_0022d130 that stops.
u32 cGridCollision::FUN_0022d978(s32 x, s32 z, const Query* query) {
    return queryList(x, z, query, true);
}
#endif

#ifdef NON_MATCHING
// 0022db08. Alike to the byte with FUN_0022d978.
u32 cGridCollision::FUN_0022db08(s32 x, s32 z, const Query* query) {
    return FUN_0022d978(x, z, query);
}
#endif

#ifdef NON_MATCHING
// 0022dc98. Alike to the byte with FUN_0022d978.
u32 cGridCollision::FUN_0022dc98(s32 x, s32 z, const Query* query) {
    return FUN_0022d978(x, z, query);
}
#endif

#ifdef NON_MATCHING
// 0022e738. The original calls and returns where this branches.
bool cGridCollision::FUN_0022e738(Unk001de250& reader) {
    return FUN_0022e82c(reader, false);
}
#endif

void cGridCollision::FUN_0022e74c() {
    if (mCells.mp32) {
        for (u32 i = 0; i < mGridNumX * mGridNumZ; i++) {
            mCells.mp32[i].vf08();
        }
        delete[] mCells.mp32;
        mCells.mp32 = 0;
    }
    if (mpRanges) {
        operator delete(mpRanges);
        mpRanges = 0;
    }
    if (mIndices.mp32) {
        operator delete(mIndices.mp32);
        mIndices.mp32 = 0;
    }
}

#ifdef NON_MATCHING
// 0022e82c. The same steps. The original calls FUN_0022a1dc, which here is inlined: most of its callers are not
// written yet. The offsets into the constant table differ as well.
bool cGridCollision::FUN_0022e82c(Unk001de250& reader, bool fill) {
    FUN_0022e74c();
    reader.FUN_001ddd30(&mMagic, 4);
    if (mMagic != GRID_MAGIC) {
        return false;
    }
    reader.FUN_001ddd30(&mVersion, 4);
    if (mVersion != GRID_VERSION) {
        return false;
    }
    reader.FUN_001ddd30(&mBoundingAABB, 32);
    reader.FUN_001ddd30(&mGridNumX, 2);
    reader.FUN_001ddd30(&mGridNumZ, 2);
    reader.FUN_001ddd30(&mCellMode, 1);
    reader.FUN_001ddd30(&unk81, 1);
    FUN_00229ddc(mBoundingAABB, mGridNumX, mGridNumZ, mCellMode);
    if (unk81) {
        mpRanges = allocArray<Range>(DTI, mGridNumX * mGridNumZ);
        reader.FUN_001ddd30(mpRanges, mGridNumX * mGridNumZ * sizeof(Range));
        reader.FUN_001ddd30(&mIndexNum, 4);
        switch (mCellMode) {
            case CELL_U32:
                mIndices.mp32 = allocArray<u32>(DTI, mIndexNum);
                reader.FUN_001ddd30(mIndices.mp32, mIndexNum * sizeof(u32));
                break;
            case CELL_U16:
                mIndices.mp16 = allocArray<u16>(DTI, mIndexNum);
                reader.FUN_001ddd30(mIndices.mp16, mIndexNum * sizeof(u16));
                break;
        }
    } else if (fill) {
        switch (mCellMode) {
            case CELL_U32:
                FUN_0022a1dc<Unk001de250&>(0, 0, mGridNumX - 1, mGridNumZ - 1, &cGridCollision::FUN_0022c858, reader,
                                           false);
                break;
            case CELL_U16:
                FUN_0022a1dc<Unk001de250&>(0, 0, mGridNumX - 1, mGridNumZ - 1, &cGridCollision::FUN_0022c9ac, reader,
                                           false);
                break;
            case CELL_ALL:
                mCells.mp32 = 0;
                break;
        }
    } else {
        switch (mCellMode) {
            case CELL_U32:
                FUN_0022a1dc<Unk001de250&>(0, 0, mGridNumX - 1, mGridNumZ - 1, &cGridCollision::FUN_0022b52c, reader,
                                           false);
                break;
            case CELL_U16:
                FUN_0022a1dc<Unk001de250&>(0, 0, mGridNumX - 1, mGridNumZ - 1, &cGridCollision::FUN_0022b680, reader,
                                           false);
                break;
            case CELL_ALL:
                mCells.mp32 = 0;
                break;
        }
    }
    return true;
}
#endif

#ifdef NON_MATCHING
// 0022eb98, as FUN_0022ad94.
u32 cGridCollision::FUN_0022eb98(const MtGeometry* shape, sCollision* owner, TriangleFunc func, Unk0014c964* work,
                                 u32 thread) {
    TriangleCall call = { owner, func, work };
    return FUN_0022a270(shape, this, &cGridCollision::FUN_0022cd58, &call, thread, false);
}
#endif
