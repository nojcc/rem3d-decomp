// What is reserved for the next update. One static initialiser registers these classes; it is not here yet.
#include "engine/sCollision.h"

MT_NEW_INSTANCE(sCollision::cSbcRegistReserveInfo)
MT_NEW_INSTANCE(sCollision::cSbcMoveReserveInfo)
MT_NEW_INSTANCE(sCollision::cSbcMoveReserveInfoAll)
MT_NEW_INSTANCE(sCollision::cSbcMoveResetReserveInfo)
MT_NEW_INSTANCE(sCollision::cSbcMoveResetReserveInfoAll)

sCollision::cSbcMoveReserveInfo::cSbcMoveReserveInfo() {
}

sCollision::cSbcMoveReserveInfo::~cSbcMoveReserveInfo() {
}

bool sCollision::cSbcMoveReserveInfo::FUN_0015bba0(Sbc* sbc, Sbc::Parts* parts, const MtMatrix& matrix, bool flag) {
    if (!sbc->unk54 || !sbc->unk05 || !parts->mFlgActive) {
        return false;
    }
    MtAABB box;
    if (!parts->FUN_006b97c0(box)) {
        return false;
    }
    unk04 = sbc;
    unk08 = parts;
    unk10 = matrix;
    unk0C = flag;
    return true;
}

sCollision::cSbcMoveReserveInfo& sCollision::cSbcMoveReserveInfo::operator=(const cSbcMoveReserveInfo& other) {
    unk04 = other.unk04;
    unk08 = other.unk08;
    unk0C = other.unk0C;
    unk10 = other.unk10;
    return *this;
}

sCollision::cSbcMoveReserveInfoAll::cSbcMoveReserveInfoAll() {
}

bool sCollision::cSbcMoveReserveInfoAll::FUN_00163950(Sbc* sbc, const MtMatrix& matrix, bool flag) {
    if (!sbc->unk54 || !sbc->unk05) {
        return false;
    }
    unk04 = sbc;
    unk10 = matrix;
    unk08 = flag;
    return true;
}

sCollision::cSbcMoveReserveInfoAll& sCollision::cSbcMoveReserveInfoAll::operator=(const cSbcMoveReserveInfoAll& other) {
    unk04 = other.unk04;
    unk08 = other.unk08;
    unk10 = other.unk10;
    return *this;
}

sCollision::cSbcMoveResetReserveInfo::cSbcMoveResetReserveInfo() {
}

sCollision::cSbcMoveResetReserveInfo::~cSbcMoveResetReserveInfo() {
}

bool sCollision::cSbcMoveResetReserveInfo::FUN_0016802c(Sbc* sbc, Sbc::Parts* parts) {
    if (!parts->mMatrixInfo.mFlgMoveEnable) {
        return false;
    }
    unk04 = sbc;
    unk08 = parts;
    return true;
}

sCollision::cSbcRegistReserveInfo::~cSbcRegistReserveInfo() {
    releaseResource(unk04);
}

#ifdef NON_MATCHING
// 0014cdd0. The same code as cSystem::FUN_0064eee4, and the same difference.
void sCollision::FUN_0014cdd0() {
    if (isShared()) {
        mCriticalSection.enter();
    }
}
#endif

void sCollision::FUN_001658b0(u32 index, const MtMatrix& matrix, bool flag) {
    FUN_001658b4(index, matrix, flag);
}

void sCollision::FUN_0016bd58(u32 index, u32 parts, const MtMatrix* matrix, bool flag) {
    FUN_0015669c(index, parts, matrix, flag);
}

sCollision::cSbcMoveReserveInfoAll::~cSbcMoveReserveInfoAll() {
}

sCollision::cSbcMoveResetReserveInfoAll::~cSbcMoveResetReserveInfoAll() {
}

MT_ARRAY_DELETE_OUT_OF_LINE(sCollision::cSbcMoveReserveInfo)
MT_ALIGNED_ARRAY_NEW(sCollision::cSbcMoveReserveInfo)
MT_ALIGNED_ARRAY_NEW(sCollision::cSbcMoveReserveInfoAll)
MT_ARRAY_DELETE_OUT_OF_LINE(sCollision::cSbcRegistReserveInfo)
MT_ARRAY_DELETE_OUT_OF_LINE(sCollision::cSbcMoveReserveInfoAll)
