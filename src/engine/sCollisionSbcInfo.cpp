// What a test against the sbcs finds. One static initialiser registers these four classes; it is not here yet.
#include "engine/sCollision.h"

MT_NEW_INSTANCE(sCollision::SbcInfoBase)
MT_NEW_INSTANCE(sCollision::SbcInfo)
MT_NEW_INSTANCE(sCollision::TriangleInfo)
MT_NEW_INSTANCE(sCollision::SbcLockInfo)

void sCollision::SbcInfoBase::vf10(MtPropertyList*) {
}

void sCollision::SbcInfo::vf18() {
    unk04 = 0xffffffff;
    unk1C = 0xffffffff;
    unk18 = 0;
    unk32 = false;
    unk34 = 0;
    unk40 = 0;
    unk48 = false;
    unk49 = true;
    for (u32 i = 0; i < 4; i++) {
        unk4C[i] = &MtMatrix::identity();
    }
}

sCollision::SbcInfo::SbcInfo() {
    vf18();
}

sCollision::SbcInfo::~SbcInfo() {
    vf18();
}

sCollision::TriangleInfo::TriangleInfo() {
}

sCollision::TriangleInfo::~TriangleInfo() {
}

void sCollision::SbcInfo::FUN_0017b664(u32 sbcIndex, u32 partsIndex, u32 matrix, u32 other) {
    vf18();
    sCollision* collision = mpInstance;
    Sbc* sbc = static_cast<Sbc*>(collision->mSbcArray.mpArray[sbcIndex]);
    Sbc::Parts* parts = sbc->getParts(partsIndex);
    rCollision* mesh = collision->FUN_0014ecc0(sbcIndex);
    const rCollision::PartsInfo* info = mesh->FUN_0016b938(partsIndex);
    unk04 = sbcIndex;
    unk08 = sbcIndex;
    unk0C = partsIndex;
    unk34 = info;
    unk38 = 0;
    unk3C = mesh->FUN_0016d768(partsIndex);
    unk40 = 0;
    unk48 = parts->mMatrixInfo.mFlgMoveEnable;
    unk49 = parts->mMatrixInfo.mFlgMatResetSet;
    unk4C[0] = parts->mMatrixInfo.unk0C[matrix];
    unk4C[1] = parts->mMatrixInfo.unk18[matrix];
    unk4C[2] = parts->mMatrixInfo.unk0C[other];
    unk4C[3] = parts->mMatrixInfo.unk18[other];
}

void sCollision::SbcInfo::FUN_0017b838(u32 sbcIndex, u32 matrix, u32 other) {
    vf18();
    sCollision* collision = mpInstance;
    Sbc* sbc = static_cast<Sbc*>(collision->mSbcArray.mpArray[sbcIndex]);
    collision->FUN_0014ecc0(sbcIndex); // the mesh is not used here
    unk04 = sbcIndex;
    unk08 = sbcIndex;
    unk48 = sbc->unk2C.mFlgMoveEnable;
    unk49 = sbc->unk2C.mFlgMatResetSet;
    unk4C[0] = sbc->unk2C.unk0C[matrix];
    unk4C[1] = sbc->unk2C.unk18[matrix];
    unk4C[2] = sbc->unk2C.unk0C[other];
    unk4C[3] = sbc->unk2C.unk18[other];
}
