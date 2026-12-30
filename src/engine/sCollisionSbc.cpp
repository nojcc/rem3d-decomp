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
    static_cast<Sbc*>(element)->mSbcArrayIndex = index;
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
