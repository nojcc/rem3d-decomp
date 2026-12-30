// The registered meshes and their array. One static initialiser registers these classes; it is not here yet.
#include "engine/MtPropertyList.h"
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

void sCollision::cSbcArrayBP::cDBVTMaster::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mDBVTStopSbc", mDBVTStopSbc, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mDBVTMoveAllSbc", mDBVTMoveAllSbc, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mDBVTStopAllSbc", mDBVTStopAllSbc, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mDBVTStopSbcParts", mDBVTStopSbcParts, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mDBVTMoveSbcParts", mDBVTMoveSbcParts, MtProperty::ATTR_READ_ONLY));
}

void sCollision::cSbcArrayBP::vf10(MtPropertyList* list) {
    cColArray::vf10(list);
    list->FUN_002234b8(MtProperty(this,
                                  "\x96\xA2\x88\xDA\x93\xAESbc\x97p\x93\xAE\x93IAABB\x83"
                                  "c\x83\x8A\x81[",
                                  MtProperty::TYPE_PAGE_BEGIN)); // 未移動Sbc用動的AABBツリー
    list->FUN_002234b8(MtProperty(this, "TreeGroup", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mDBVTStopSbc", mDBVTStopSbc[0],
                                  MtProperty::ATTR_ARRAY | MtProperty::ATTR_GROUP | MtProperty::ATTR_READ_ONLY, 32));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this,
                                  "\x90\xDD\x92uSbc\x97p\x93\xAE\x93IAABB\x83"
                                  "c\x83\x8A\x81[",
                                  MtProperty::TYPE_PAGE_BEGIN)); // 設置Sbc用動的AABBツリー
    list->FUN_002234b8(MtProperty(this, "TreeGroup", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mDBVTStopSbcParts", mDBVTStopSbcParts[0],
                                  MtProperty::ATTR_ARRAY | MtProperty::ATTR_GROUP | MtProperty::ATTR_READ_ONLY, 32));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this,
                                  "\x88\xDA\x93\xAESbc\x97p\x93\xAE\x93IAABB\x83"
                                  "c\x83\x8A\x81[",
                                  MtProperty::TYPE_PAGE_BEGIN)); // 移動Sbc用動的AABBツリー
    list->FUN_002234b8(MtProperty(this, "TreeGroup", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mDBVTMoveSbcParts", mDBVTMoveSbcParts[0],
                                  MtProperty::ATTR_ARRAY | MtProperty::ATTR_GROUP | MtProperty::ATTR_READ_ONLY, 32));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}

sCollision::cSbcArrayBP::~cSbcArrayBP() {
}

sCollision::Sbc::Parts::~Parts() {
}

void sCollision::cSbcArrayBP::FUN_0014dc3c(Sbc* sbc, u32 before, u32 group) {
    if (group == before || !sbc->unk54) {
        return;
    }
    if (sbc->unk28) {
        s32 kind = sbc->unk24;
        cDynamicBVHCollision* from = &mDBVTStopSbc[before];
        cDynamicBVHCollision* to = &mDBVTStopSbc[group];
        const MtAABB& box = sbc->unk54->mHeader.BoundingAABB;
        from->FUN_00300e80(sbc->unk28);
        sbc->unk28 = to->FUN_00300c64(box, sbc);
        sbc->unk24 = kind;
    }
    u32 num = sbc->unk58.mLength;
    for (u32 i = 0; i < num; i++) {
        Sbc::Parts* parts = i < sbc->unk58.mLength ? static_cast<Sbc::Parts*>(sbc->unk58.mpArray[i]) : 0;
        cDynamicBVHCollision::Node* leaf = parts->unk10;
        cDynamicBVHCollision* from;
        cDynamicBVHCollision* to;
        if (parts->unk14 == 0) {
            from = &mDBVTStopSbcParts[before];
            to = &mDBVTStopSbcParts[group];
        } else if (parts->unk14 == 1) {
            from = &mDBVTMoveSbcParts[before];
            to = &mDBVTMoveSbcParts[group];
        } else {
            continue;
        }
        MtAABB box = leaf->unk10;
        from->FUN_00300e80(leaf);
        to->FUN_00300c64(box, parts);
    }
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

void sCollision::cSbcArrayBP::FUN_0014dd80(Sbc* sbc, s32 kind, s32 before) {
    if (kind == before) {
        return;
    }
    switch (before) {
        case 0:
        case 1:
            if (kind == -1) {
                if (--sbc->mMovePartsNum < sbc->unk58.mLength) {
                    if (!sbc->unk2C.mFlgMoveEnable) {
                        FUN_0014d5f4(sbc, -1);
                    } else if (sbc->unk2C.mFlgMatResetSet) {
                        FUN_0014d5f4(sbc, 0);
                    } else {
                        FUN_0014d5f4(sbc, 1);
                    }
                }
            }
            break;
        case -1:
            if (kind != -1) {
                if (++sbc->mMovePartsNum >= sbc->unk58.mLength) {
                    remove(sbc);
                }
            }
            break;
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
    static_cast<Sbc*>(element)->mSbcArrayIndex = index;
    MtObject** array = mpArray;
    u32 room = unk08;
    if (index < room) {
        array[index] = element;
    }
}

sCollision::Sbc::Sbc() {
    unk54 = 0;
    MtCollisionUtil::MtArrayCustom& parts = unk58;
    parts.mAutoDelete = true;
    MtCollisionUtil::MtDtiObject* type = new (16) MtCollisionUtil::MtDtiObject;
    parts.unk14 = type;
    type->unk04 = &Parts::DTI;
    parts.unk18 = true;
    unk04 = true;
    unk05 = true;
    mRefCount = 0;
    mMovePartsNum = 0;
    unk1C = 0;
    unk74 = 0;
    mpUserPtr = 0;
    mFlgUserPtrAutoDelete = true;
    unk24 = -1;
    unk28 = 0;
}

inline void sCollision::Sbc::releaseMesh() {
    if (unk54) {
        unk54->FUN_00697960();
        unk54 = 0;
    }
}

inline void sCollision::Sbc::leaveTree() {
    FUN_00177c88(0);
    mpInstance->mSbcArray.remove(this);
}

void sCollision::Sbc::FUN_001780d4(u32 group) {
    u8 before = unk0C.unk0C;
    unk0C.FUN_00138498(group);
    mpInstance->mSbcArray.FUN_0014dc3c(this, before, unk0C.unk0C);
}

#ifdef NON_MATCHING
// Only FUN_0014d98c, which does not match yet, uses it.
inline void sCollision::Sbc::setMesh(rCollision* mesh) {
    releaseMesh();
    unk54 = mesh;
    if (!mesh) {
        leaveTree();
    } else {
        mesh->FUN_00697924();
        FUN_00177c88(mesh->mHeader.PartsInfoNum);
    }
    mpInstance->mSbcArray.FUN_0014d5f4(this, -1);
}

// The original keeps group in a register across the call that sets it; ours reads it from the stack again, and the
// group before is in another register. The registers of the search for an empty place differ too.
u32 sCollision::cSbcArrayBP::FUN_0014d98c(rCollision* mesh, u32 type, u8 group, u32 a, u32 b) {
    u32 num = mLength;
    if (!a) {
        u32 i = 0;
        for (; i < num; i++) {
            Sbc* sbc = static_cast<Sbc*>(mpArray[i]);
            if (sbc && sbc->unk54 && sbc->unk54 == mesh) {
                break;
            }
        }
        if (i < num) {
            return i;
        }
    }
    Sbc* sbc = 0;
    u32 no = 0;
    for (; no < num; no++) {
        Sbc* found = static_cast<Sbc*>(mpArray[no]);
        if (!found) {
            break;
        }
        if (!found->unk54) {
            sbc = found;
            break;
        }
    }
    if (no < num) {
        if (!sbc) {
            sbc = new Sbc;
            insert(no, sbc);
        }
    } else {
        sbc = new Sbc;
        FUN_0064d7a4(sbc);
    }
    sbc->mSbcArrayIndex = no;
    sbc->unk0C.mScrType = type;
    sbc->setGroup(group);
    sbc->unk05 = true;
    sbc->mRefCount++;
    sbc->unk74 = b;
    sbc->setMesh(mesh);
    return no;
}

// The original tests the leaf before it adds the array's offset to the instance, ours after.
void sCollision::Sbc::FUN_00178930() {
    releaseMesh();
    leaveTree();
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

void sCollision::Sbc::Parts::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mFlgActive", &mFlgActive));
    list->FUN_002234b8(MtProperty(this, "mpOwnerSbc", reinterpret_cast<MtObject**>(&mpOwnerSbc)));
    list->FUN_002234b8(MtProperty(this, "mPartsIndex", &mPartsIndex, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Resource Info", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "RPartsID", MtProperty::TYPE_U32, &Parts::FUN_00178a7c, &Parts::FUN_00178ab0,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "mMatrixInfo", mMatrixInfo, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "For List UI", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "Move", MtProperty::TYPE_BOOL, &Parts::FUN_006baa68, &Parts::FUN_00178f08,
                                  MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Active", MtProperty::TYPE_BOOL, &Parts::FUN_006baa70, &Parts::FUN_00178f10,
                                  MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "Reset", MtProperty::TYPE_BOOL, &Parts::FUN_006b9838, &Parts::FUN_00178efc,
                                  MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "ID(Resource)", MtProperty::TYPE_U32, &Parts::FUN_00178a7c,
                                  &Parts::FUN_00178ab0, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void sCollision::Sbc::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Sbc Header", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    {
        list->FUN_002234b8(MtProperty(this, "Active", MtProperty::TYPE_BOOL, &Sbc::FUN_006baa84, &Sbc::FUN_00178f68));
        list->FUN_002234b8(
            MtProperty(this, "mSbcArrayIndex", &mSbcArrayIndex, MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
        list->FUN_002234b8(MtProperty(this, "mRefCount", &mRefCount, MtProperty::ATTR_READ_ONLY));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Parts Setting", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    {
        list->FUN_002234b8(
            MtProperty(this, "Enable Parts All", static_cast<MtProperty::Event32>(&Sbc::FUN_00178900), 0, 1));
        list->FUN_002234b8(
            MtProperty(this, "Disable Parts All", static_cast<MtProperty::Event32>(&Sbc::FUN_00178900), 0, 0));
    }
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "mpUserPtr", &mpUserPtr));
    list->FUN_002234b8(MtProperty(this, "mFlgUserPtrAutoDelete", &mFlgUserPtrAutoDelete));
    list->FUN_002234b8(MtProperty(this, "ScrollModel", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&Sbc::FUN_0017878c),
                                  static_cast<MtProperty::SetResource>(&Sbc::FUN_001789d8)));
    list->FUN_002234b8(MtProperty(this, "PartsNum", MtProperty::TYPE_U32, &Sbc::FUN_006b856c, &Sbc::FUN_00177c84,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP));
    list->FUN_002234b8(MtProperty(this, "mMovePartsNum", &mMovePartsNum, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Parts", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Parts List", MtProperty::TYPE_CLASS, &Sbc::FUN_00178f50, &Sbc::FUN_001780d0,
                                  &Sbc::FUN_006b856c, &Sbc::FUN_00177c84));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Parts Array", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "Parts", MtProperty::TYPE_CLASS, &Sbc::FUN_00178f50, &Sbc::FUN_0017810c, 0,
                                  &Sbc::FUN_006b856c, &Sbc::FUN_00178794));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}

void sCollision::Sbc::FUN_00177c84(u32) {
}

void sCollision::Sbc::FUN_001780d0(Parts*, u32) {
}

void sCollision::Sbc::FUN_0017810c(Parts*, u32) {
}

cResource* sCollision::Sbc::FUN_0017878c() {
    return unk54;
}

void sCollision::Sbc::Parts::FUN_00178ab0(u32) {
}

void sCollision::Sbc::Parts::FUN_00178efc(bool set) {
    mMatrixInfo.mFlgMatResetSet = set;
}

void sCollision::Sbc::Parts::FUN_00178f08(bool enable) {
    mMatrixInfo.mFlgMoveEnable = enable;
}

void sCollision::Sbc::Parts::FUN_00178f10(bool active) {
    mFlgActive = active;
}

void sCollision::Sbc::FUN_00178f68(bool active) {
    unk05 = active;
}

bool sCollision::Sbc::FUN_006baa84() const {
    return unk05;
}

u32 sCollision::Sbc::FUN_006b856c() const {
    return unk58.mLength;
}

bool sCollision::Sbc::Parts::FUN_006b9838() const {
    return mMatrixInfo.mFlgMatResetSet;
}

bool sCollision::Sbc::Parts::FUN_006baa68() const {
    return mMatrixInfo.mFlgMoveEnable;
}

bool sCollision::Sbc::Parts::FUN_006baa70() const {
    return mFlgActive;
}

#ifdef NON_MATCHING
// Makes the list of parts again with num of them.
// Not exact: the original stores the new list before the room in it, chooses other registers to suit, and sets up the
// parts' value true before it frees the old list.
void sCollision::Sbc::FUN_00178794(u32 num) {
    unk58.deleteAll();
    if (unk58.unk08 < num) {
        unk58.reserve(num);
    }
    for (u32 i = 0; i < num; i++) {
        unk58.FUN_0064d7a4(new Parts(this, i));
    }
}
#endif
