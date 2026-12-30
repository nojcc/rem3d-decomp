// The base of the enemies.
#include "game/uEnemyBase.h"
#include "engine/MtNullptr.h"
#include "engine/MtPropertyList.h"
#include "engine/sCollision.h"
#include "engine/sMain.h"
#include "game/cStageAdjust.h"
#include "game/classId.h"
#include "game/getDistanceSq.h"
#include "game/rEnemyParam.h"
#include "game/sEnemy.h"
#include "game/sNetworkManage.h"
#include "game/uWeapon.h"

namespace mercs {

extern template class Unk00899720<sEnemy>;

MtObject* uEnemyBase::MyDTI::newInstance() const {
    return 0;
}

void uEnemyBase::vf24() {
    uCharaBase::vf24();
    unkE64 = 0;
    unkE65 = 0;
}

void uEnemyBase::vf28() {
    uCharaBase::vf28();
}

void uEnemyBase::vf2C(cDraw* context) {
    uCharaBase::vf2C(context);
}

void uEnemyBase::vf3C() {
    uCharaBase::vf3C();
}

void uEnemyBase::vf88() {
    uCharaBase::vf88();
}

void uEnemyBase::vf8C() {
    uCharaBase::vf8C();
}

void uEnemyBase::vf90() {
    uCharaBase::vf90();
}

// NON_MATCHING: 7 words off, in which registers hold the result of the class test and the address of the DTI.
#ifdef NON_MATCHING
bool uEnemyBase::vf74(cResource* resource, u32 no) {
    if (!isA<rEnemyParam>(resource)) {
        return uCharaBase::vf74(resource, no);
    }
    return FUN_004f39f0(resource->mPath);
}
#endif

// NON_MATCHING: 11 words off, all offsets into the file's constant table, which in the original has one more word
// at its start.
#ifdef NON_MATCHING
// The names are Shift-JIS, like the rest of the executable's text.
void uEnemyBase::vf10(MtPropertyList* list) {
    uCharaBase::vf10(list);
    list->FUN_002234b8(MtProperty(this, "EnemyBase", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpTarget", &mpTarget, MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mParamNo", &mParamNo, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mBaseStopInFRange", &mBaseStopInFRange));
    list->FUN_002234b8(MtProperty(this, "mBaseStopOutFRange", &mBaseStopOutFRange));
    list->FUN_002234b8(MtProperty(this, "mBaseStopInBRange", &mBaseStopInBRange));
    list->FUN_002234b8(MtProperty(this, "mBaseStopOutBRange", &mBaseStopOutBRange));
    list->FUN_002234b8(MtProperty(this, "mBaseStopTimer", &mBaseStopTimer));
    list->FUN_002234b8(MtProperty(this, "mBaseNotStopThinkTime", &mBaseNotStopThinkTime));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Lod", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "LodCheck", &unkD34));
    list->FUN_002234b8(MtProperty(this, "NowLOD", MtProperty::TYPE_U32, &uEnemyBase::FUN_006bc758,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP,
                                  static_cast<MtProperty::Func>(0)));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Status", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "\x8f\xf3\x91\xd4", &unkD34)); // state
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "\x93\xc1\x8e\xeaHP", &unkD50)); // special HP
    list->FUN_002234b8(
        MtProperty(this, "\x95\x94\x88\xca\x91\xcf\x8bv\x93x", MtProperty::TYPE_GROUP)); // part durability
    list->FUN_002234b8(MtProperty(this, "PartsHp01", &unkD54[0]));
    list->FUN_002234b8(MtProperty(this, "PartsMaxHp01", &unkD74[0]));
    list->FUN_002234b8(MtProperty(this, "PartsHp02", &unkD54[1]));
    list->FUN_002234b8(MtProperty(this, "PartsMaxHp02", &unkD74[1]));
    list->FUN_002234b8(MtProperty(this, "PartsHp03", &unkD54[2]));
    list->FUN_002234b8(MtProperty(this, "PartsMaxHp03", &unkD74[2]));
    list->FUN_002234b8(MtProperty(this, "PartsHp04", &unkD54[3]));
    list->FUN_002234b8(MtProperty(this, "PartsMaxHp04", &unkD74[3]));
    list->FUN_002234b8(MtProperty(this, "PartsHp05", &unkD54[4]));
    list->FUN_002234b8(MtProperty(this, "PartsMaxHp05", &unkD74[4]));
    list->FUN_002234b8(MtProperty(this, "PartsHp06", &unkD54[5]));
    list->FUN_002234b8(MtProperty(this, "PartsMaxHp06", &unkD74[5]));
    list->FUN_002234b8(MtProperty(this, "PartsHp07", &unkD54[6]));
    list->FUN_002234b8(MtProperty(this, "PartsMaxHp07", &unkD74[6]));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "\x95\x94\x88\xca\x91\xcf\x90\xab", MtProperty::TYPE_GROUP)); // part resistance
    list->FUN_002234b8(MtProperty(this, "ParasResist01", &unkD94[0]));
    list->FUN_002234b8(MtProperty(this, "ParasResist02", &unkD94[1]));
    list->FUN_002234b8(MtProperty(this, "ParasResist03", &unkD94[2]));
    list->FUN_002234b8(MtProperty(this, "ParasResist04", &unkD94[3]));
    list->FUN_002234b8(MtProperty(this, "ParasResist05", &unkD94[4]));
    list->FUN_002234b8(MtProperty(this, "ParasResist06", &unkD94[5]));
    list->FUN_002234b8(MtProperty(this, "ParasResist07", &unkD94[6]));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "mAdjustLodRate", &mAdjustLodRate));
}
#endif

void uEnemyBase::FUN_004f3bbc(uCharaBase* target) {
    mpTarget = target;
    if (target) {
        FUN_004ef9b4(target->unkCBC);
    } else {
        FUN_004ef9b4(sNetworkManage::getInstance()->FUN_005e2de0());
    }
}

void uEnemyBase::FUN_004f1e90(u32 flags) {
    unkD34 |= flags;
}

#ifdef NON_MATCHING
// The original reads unkE65 and unk10D8 as signed bytes and returns them as they are; the callers take a bool. It
// also forms this + 0xe00 on entry for the read of unkE65.
bool uEnemyBase::FUN_004f1ea0(const MtVector3& from, const MtVector3& to) {
    if (!unkE64) {
        MtVector3 a(from);
        MtVector3 b(to);
        a.y += 30.0f;
        b.y += 30.0f;
        unkE68 = a;
        unkE78 = b;
        if (b.y - a.y >= 200.0f || getDistanceSq(a, b) >= 4000000.0f) {
            unkD34 |= 0x10;
            return true;
        }
        if (!(unkD34 & 4)) {
            unkD34 |= 4;
            Unk00899590<uEnemyBase>* link = &unkE3C;
            sEnemy::getInstance()->FUN_005702d0(link);
        }
        if (!(unkD34 & 8)) {
            return unk10D8;
        }
    }
    return unkE65;
}
#endif

#ifdef NON_MATCHING
// The original loads the ray's type and mask before the instance of sCollision, and takes the segment's address
// before it fills it.
void uEnemyBase::FUN_004f1fb8() {
    MtVector3 hitPos;
    s8 blocked;
    if (FUN_005f0910(sCollision::getInstance(), unkE68, unkE78, &hitPos, 1, 0, 3, sCollision::ATTRIBUTE_BITS) &
        0x800003bf) {
        blocked = 1;
    } else {
        MtLineSegment segment;
        segment.p0 = unkE68;
        segment.p1 = unkE78;
        blocked = FUN_005f0b48(sCollision::getInstance(), segment);
    }
    unkE65 = blocked;
    unkE64 = 1;
    unk10D8 = blocked;
    unkD34 |= 0x10;
}
#endif

void uEnemyBase::FUN_004f20a0() {
    FUN_004f1da8(nullptr, nullptr);
    vf3C();
}

void uEnemyBase::FUN_004f20c8(u32 flags) {
    if (!sNetworkManage::getInstance()->FUN_005e35cc()) {
        flags &= ~0x40;
    }
    unkD34 &= ~flags;
}

bool uEnemyBase::FUN_004f20fc() {
    bool result = false;
    uCharaBase* target = static_cast<uCharaBase*>(mpTarget);
    if (target && isPlayerId(target->FUN_006fc83c()) &&
        target->getSerialID() == sNetworkManage::getInstance()->FUN_005e2e24()) {
        result = true;
    }
    return result;
}

// NON_MATCHING: 8 words off besides the two inlined setter calls: the two singletons' addresses are in each
// other's registers.
#ifdef NON_MATCHING
void uEnemyBase::FUN_004f2cfc(uCharaBase* target) {
    if (isPlayerId(target->getDTI()->mID) && !sEnemy::getInstance()->FUN_00571334()) {
        FUN_004f3bbc(target);
        sEnemy::getInstance()->FUN_0057086c(&unkE50);
        unk10F0 = mBaseStopTimer;
        unk10F8 = mBaseNotStopThinkTime;
        u32 flag = 0x40;
        if (!sNetworkManage::getInstance()->FUN_005e35cc()) {
            flag = 0;
        }
        unkD34 &= ~flag;
        if ((unk10FC & 0xff00) >= 0x100) {
            if (!sEnemy::getInstance()->FUN_0057149c()) {
                unkD34 |= 0x100;
                sEnemy::getInstance()->unk94 = unk10FC;
            }
        }
    }
}
#endif

void uEnemyBase::FUN_004f2e04(uCharaBase* target, f32 time) {
    if (!isPlayerId(target->getDTI()->mID)) {
        return;
    }
    if (sEnemy::getInstance()->FUN_00571334()) {
        return;
    }
    FUN_004f3bbc(target);
    sEnemy::getInstance()->FUN_0057086c(&unkE50);
    u32 flag = 0x40;
    if (!sNetworkManage::getInstance()->FUN_005e35cc()) {
        flag = 0;
    }
    unkD34 &= ~flag;
    unk10F0 = time;
    unk10F8 = mBaseNotStopThinkTime;
    if ((unk10FC & 0xff00) >= 0x100) {
        if (!sEnemy::getInstance()->FUN_0057149c()) {
            unkD34 |= 0x100;
            sEnemy::getInstance()->unk94 = unk10FC;
        }
    }
}

void uEnemyBase::FUN_004f2f14() {
    Unk00899590<uEnemyBase>* link = &unkE50;
    sEnemy::getInstance()->FUN_005709c8(link);
    unkD34 |= 0x40;
    sNetworkManage::getInstance()->FUN_005e35cc();
    unkD34 &= ~0x100;
    unk1100 = 0.0f;
}

bool uEnemyBase::FUN_004f3654(uCharaBase* target, f32 time, f32 time2) {
    return sEnemy::getInstance()->FUN_00570f5c(target, this, time, time2);
}

// NON_MATCHING: the offsets into the file's constant table differ as in vf10, and so do the last compares of the
// inner switch.
#ifdef NON_MATCHING
void uEnemyBase::vf78() {
    uCharaBase::vf78();
    unkD38 = mPos;
    unkD34 |= 1;
    mStageAdj->unk138 = static_cast<void (uCharaBase::*)()>(&uEnemyBase::FUN_004f20a0);
    switch (getDTI()->mID) {
        case ID_MERCE_CHAIN_SAW:
            unk10FC = 0x301;
            break;
        case ID_MERCE_CHAIN_SAW_RED:
            unk10FC = 0x300;
            break;
        case ID_MERCE_BIG_CHAIN_SAW:
            unk10FC = 0x306;
            break;
        case ID_MERCE_GARRADOR:
            unk10FC = 0x305;
            break;
        case ID_MERCE_GATLINGGUN:
            unk10FC = 0x303;
            break;
        case ID_MERCE_PUNISHER:
            unk10FC = 0x302;
            break;
        case ID_MERCE_PUNISHER_RED:
            unk10FC = 0x304;
            break;
        case ID_MERCE_POPOKARIMU:
            unk10FC = 0x400;
            break;
        case ID_MAJINI_BIGMAN:
            unk10FC = 0x200;
            break;
        case ID_MERCE_BUI_KICHWA:
            unk10FC = 0;
            break;
        default:
            switch (getDTI()->mID & ID_CHARACTER_MASK) {
                case ID_MAJINI:
                    unk10FC = 1;
                    break;
                case ID_MAJINI_ARMED:
                    unk10FC = 2;
                    break;
                case ID_MAJINI_EVIL_BELIEVER:
                    unk10FC = 3;
                    break;
                default:
                    unk10FC = 1;
                    break;
            }
            break;
    }
}
#endif

} // namespace mercs
