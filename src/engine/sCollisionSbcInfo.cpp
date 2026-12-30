// What a test against the sbcs finds. One static initialiser registers these four classes; it is not here yet.
#include "engine/sCollision.h"

MT_NEW_INSTANCE(sCollision::SbcInfoBase)
MT_NEW_INSTANCE(sCollision::SbcInfo)
MT_NEW_INSTANCE(sCollision::TriangleInfo)
MT_NEW_INSTANCE(sCollision::SbcLockInfo)

void sCollision::SbcInfoBase::vf10(MtPropertyList*) {
}

#ifdef NON_MATCHING
// For the index -1 the original makes a null pointer and then tests it; ours goes straight to the end there,
// and the registers differ from then on.
void sCollision::SbcInfoBase::FUN_0014d0e4(SbcInfo& info) {
    info.unk18 = unk18;
    Sbc* sbc = mpInstance->findSbc(unk04);
    if (sbc) {
        Sbc::Parts* parts = sbc->getParts(unk0C);
        rCollision* mesh = sbc->unk54;
        info.unk04 = unk04;
        info.unk08 = unk08;
        info.unk0C = unk0C;
        info.unk10 = unk10;
        info.unk14 = unk14;
        info.unk1C = unk1C;
        if (mesh) {
            info.unk34 = &mesh->unkB4[unk0C];
            info.unk38 = mesh->unkC0 + mesh->unkB4[unk0C].unk34 + unk14;
            info.unk3C = mesh->unkC4 + mesh->unkB4[unk0C].unk3C;
            info.unk40 = mesh->unkB8 + (mesh->unkC0 + mesh->unkB4[unk0C].unk34 + unk14)->unk12;
            if (parts->mMatrixInfo.mFlgMoveEnable) {
                info.unk48 = parts->mMatrixInfo.mFlgMoveEnable;
                info.unk49 = parts->mMatrixInfo.mFlgMatResetSet;
                info.unk4C[0] = parts->mMatrixInfo.unk0C[0];
                info.unk4C[1] = parts->mMatrixInfo.unk18[0];
                info.unk4C[2] = parts->mMatrixInfo.unk0C[2];
                info.unk4C[3] = parts->mMatrixInfo.unk18[2];
            } else if (sbc->unk2C.mFlgMoveEnable) {
                info.unk48 = sbc->unk2C.mFlgMoveEnable;
                info.unk49 = sbc->unk2C.mFlgMatResetSet;
                info.unk4C[0] = sbc->unk2C.unk0C[0];
                info.unk4C[1] = sbc->unk2C.unk18[0];
                info.unk4C[2] = sbc->unk2C.unk0C[2];
                info.unk4C[3] = sbc->unk2C.unk18[2];
            } else {
                info.unk48 = false;
                info.unk49 = true;
                info.unk4C[0] = &MtMatrix::identity();
                info.unk4C[1] = &MtMatrix::identity();
                info.unk4C[2] = &MtMatrix::identity();
                info.unk4C[3] = &MtMatrix::identity();
            }
        }
        info.unk1C = unk1C;
        info.unk28 = unk28;
        info.unk20 = unk20;
        info.unk24 = unk24;
    }
}
#endif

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
