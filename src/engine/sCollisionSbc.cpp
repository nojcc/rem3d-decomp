// The registered meshes and their array. One static initialiser registers these classes; it is not here yet.
#include "engine/rCollision.h"
#include "engine/sCollision.h"

sCollision::cSbcArrayBP::cSbcArrayBP() {
    mAutoDelete = true;
}

MT_NEW_INSTANCE(sCollision::cSbcArrayBP::cDBVTMaster)
MT_NEW_INSTANCE(sCollision::cSbcArrayBP)
MT_NEW_INSTANCE(sCollision::Sbc::Parts)
MT_NEW_INSTANCE(sCollision::Sbc)

sCollision::cSbcArrayBP::cDBVTMaster::~cDBVTMaster() {
}

sCollision::cSbcArrayBP::~cSbcArrayBP() {
}

sCollision::Sbc::Parts::~Parts() {
}

void sCollision::cSbcArrayBP::FUN_0014d5f4(Sbc* sbc, s32 kind) {
    if (!sbc->unk28 && sbc->unk54) {
        u32 no = sbc->unk0C.unk0C;
        cDynamicBVHCollision* tree;
        if (kind == -1) {
            tree = &mDBVTStopSbc[no];
        } else if (kind == 0) {
            tree = &unk1420[no];
        } else if (kind == 1) {
            tree = &unkA20[no];
        } else {
            return;
        }
        sbc->unk28 = tree->FUN_00300c64(sbc->unk54->mHeader.BoundingAABB, sbc);
        sbc->unk24 = kind;
    }
}

void sCollision::cSbcArrayBP::FUN_0014de94() {
    for (u32 i = 0; i < 32; i++) {
        mDBVTStopSbc[i].FUN_00301e90();
        mDBVTStopSbcParts[i].FUN_00301e90();
        mDBVTMoveSbcParts[i].FUN_00301e90();
    }
}

#ifdef NON_MATCHING
// The original moves the stack pointer before it reads the fields, ours after.
void sCollision::cSbcArrayBP::FUN_0014e434(cSbcRegistReserveInfo* info) {
    rCollision* mesh = static_cast<rCollision*>(info->unk04);
    u32* index = info->unk08;
    u32 value = info->unk0C;
    u8 flag = info->unk10;
    u32 added = sCollision::getInstance()->FUN_00152374(mesh, value, flag, 1, 0);
    releaseResource(info->unk04);
    if (index) {
        *index = added;
    }
}
#endif

// Puts element, which is a mesh, at index of the list, if there is room there, and has it remember that index.
void sCollision::cSbcArrayBP::vf18(MtObject* element, u32 index) {
    static_cast<Sbc*>(element)->unk08 = index;
    MtObject** array = mpArray;
    u32 room = unk08;
    if (index < room) {
        array[index] = element;
    }
}

#ifdef NON_MATCHING
// The original tests the leaf before it adds the array's offset to the instance, ours after.
void sCollision::Sbc::FUN_00178930() {
    if (unk54) {
        unk54->FUN_00697960();
        unk54 = 0;
    }
    FUN_00177c88(0);
    mpInstance->mSbcArray.remove(this);
}

// The same difference.
sCollision::Sbc::~Sbc() {
    FUN_00178930();
}
#endif

bool sCollision::Sbc::Parts::FUN_006b97c0(MtAABB& box) const {
    if (!mpOwnerSbc->unk54) {
        return false;
    }
    const rCollision::PartsInfo* info = &mpOwnerSbc->unk54->unkB4[mPartsIndex];
    if (!info) {
        return false;
    }
    box = info->unk00;
    return true;
}
