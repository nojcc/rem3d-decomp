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

sCollision::cSbcMoveResetReserveInfo::cSbcMoveResetReserveInfo() {
}

sCollision::cSbcMoveResetReserveInfo::~cSbcMoveResetReserveInfo() {
}

bool sCollision::cSbcMoveResetReserveInfo::FUN_0016802c(Sbc* sbc, Sbc::Parts* parts) {
    if (!parts->unk18.mFlgMoveEnable) {
        return false;
    }
    unk04 = sbc;
    unk08 = parts;
    return true;
}

sCollision::cSbcRegistReserveInfo::~cSbcRegistReserveInfo() {
    releaseResource(unk04);
}

sCollision::cSbcMoveReserveInfoAll::~cSbcMoveReserveInfoAll() {
}

sCollision::cSbcMoveResetReserveInfoAll::~cSbcMoveResetReserveInfoAll() {
}

MT_ARRAY_DELETE_OUT_OF_LINE(sCollision::cSbcMoveReserveInfo)
MT_ALIGNED_ARRAY_NEW(sCollision::cSbcMoveReserveInfo)
MT_ARRAY_DELETE_OUT_OF_LINE(sCollision::cSbcRegistReserveInfo)
MT_ARRAY_DELETE_OUT_OF_LINE(sCollision::cSbcMoveReserveInfoAll)
