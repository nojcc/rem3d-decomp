// The base of the items and weapons.
#include "game/uItem.h"
#include "engine/MtMath.h"
#include "engine/rModel.h"
#include "engine/rMotionList.h"
#include "engine/sResource.h"
#include "game/Unk004e6120.h"
#include "game/Unk005f205c.h"
#include "game/classId.h"
#include "game/cBioItemPack.h"
#include "game/cSkipModel.h"
#include "game/isLineBlocked.h"
#include "game/sActionCommand.h"
#include "game/sCharaBase.h"
#include "game/sIDCockpit.h"
#include "game/sItem.h"
#include "game/sMission.h"
#include "game/sNetworkManage.h"
#include "game/sSoundManager.h"
#include "game/uPlayer.h"

extern template class MtSingleton<mercs::sActionCommand>;
extern template class MtSingleton<mercs::sIDCockpit>;
extern template class MtSingleton<mercs::sMission>;
extern template class MtSingleton<mercs::sSoundManager>;

// The path of this file as the game was built.
extern const char DAT_00814e44[];

namespace mercs {

MT_NEW_INSTANCE(uItem)

uItem::uItem() : unkD54(0), unkD58(0), unkE20(0), unkE24(0) {
    unkD34.mpObject = this;
    unkD5C.FUN_005f2234();
    unkD6C.FUN_005f2234();
    mLightGroup = 0x800;
    cSkipModel* skip = mSkipModel.get();
    skip->unk04 = 2;
    skip->FUN_004ebc30();
    skip->unk10 = false;
    mDrawMode &= ~8;
    FUN_0063b1fc(0);
}

#ifdef NON_MATCHING
// Whether the entry's file is of a class; the name is ours.
static inline bool isKind(const Unk004e8b24Entry* entry, const MtDTI& type) {
    return entry->dti->isKindOf(type);
}
#endif

// NON_MATCHING: the original materializes the result of the kind test on the stack of branches in another order and
// reloads the registration in the loop. 18 words of 59 differ.
#ifdef NON_MATCHING
const char* uItem::FUN_0056113c() {
    Unk004e8b24List list = vf70();
    for (const Unk004e8b24Entry* it = list.begin; it != list.end; it++) {
        if (it->path && it->dti && isKind(it, rModel::DTI)) {
            return it->path;
        }
    }
    return 0;
}
#endif

// NON_MATCHING: the original's empty member pointers for the properties lie after other constants of the file, so
// their offsets differ. 9 words of 127 differ.
#ifdef NON_MATCHING
void uItem::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "Item", unkD48));
    list->FUN_002234b8(MtProperty(this, "param", reinterpret_cast<MtObject**>(&unkD54)));
    list->FUN_002234b8(MtProperty(this, "\x83X\x83e\x81[\x83g", &unkD58)); // ステート
    uCharaBase::vf10(list);
}
#endif

// NON_MATCHING: the original stores the base's vtable into the call when it goes out of scope, as if cRemoteCall's
// destructor had a body; this is 4 bytes short.
#ifdef NON_MATCHING
void uItem::FUN_00561428() {
    if ((getBeFlag() == 2 || getBeFlag() == 1) && unkE24 &&
        (unkE24->FUN_006fc83c() & ID_CATEGORY_MASK) == ID_CATEGORY_PLAYER) {
        uPlayer* player = unkE24;
        sIDCockpit::getInstance()->unk24->FUN_004b6534(this, player);
        if (getDTI()->mID == ID_IT_COMBO_BONUS) {
            sMission::getInstance()->unk9C = unkD54->getValue(0);
            sSoundManager::getInstance()->FUN_005ab734(
                sNetworkManage::getInstance()->FUN_005e2e24() == unkE24->unkCBC ? 0 : 100, this);
        } else {
            player->mItemPack->vf1C(ITEM_SLOT_NUM, this, 0);
            player->FUN_005a9978();
        }
        unkE20 = 0;
        if (sNetworkManage::getInstance()->FUN_005e37fc() && unkE28.get()) {
            cNetSyncData::cGetItemSyncData data;
            unkE28->FUN_0025e3c0(unkE28->unk2C, data, 16);
        }
        if (getDTI()->mID == ID_IT_COMBO_BONUS) {
            sItem::getInstance()->FUN_0055ce98(this);
        }
    }
}
#endif

void uItem::FUN_005615dc() {
    unkD7C.FUN_0049bebc();
    unkD7C.FUN_0049ec64();
}

// NON_MATCHING: the original reads the end of the list from the stack on each turn and keeps true and the registration
// in registers. 93 words against 96, 49 off.
#ifdef NON_MATCHING
void uItem::FUN_005615fc(uCharaBase* owner) {
    Unk004e8b24List list = vfC0(owner->getDTI());
    u32 no = 1;
    for (const Unk004e8b24Entry* it = list.begin; it != list.end; it++) {
        if (it->path && it->dti) {
            if (!isKind(it, rMotionList::DTI)) {
                FUN_005f205c(DAT_00814e44, 844, "*ite->mDTI == rMotionList::DTI");
            }
            cResource* resource = sResource::mpInstance->vf30(*it->dti, it->path, 1);
            if (resource) {
                vf74(resource, no++);
                resource->FUN_00697960();
            }
        }
    }
}
#endif

// NON_MATCHING: as FUN_005615fc. 2 words short.
#ifdef NON_MATCHING
const char* uItem::FUN_0056177c(const MtDTI* dti, s32 no) {
    Unk004e8b24List list = vfC0(dti);
    s32 num = 0;
    for (const Unk004e8b24Entry* it = list.begin; it != list.end; it++) {
        if (it->path && it->dti) {
            if (!isKind(it, rMotionList::DTI)) {
                FUN_005f205c(DAT_00814e44, 868, "*ite->mDTI == rMotionList::DTI");
            }
            if (num == no) {
                return it->path;
            }
            num++;
        }
    }
    return 0;
}
#endif

void uItem::vf2C(cDraw* context) {
    uCharaBase::vf2C(context);
}

void uItem::vf3C() {
    uCharaBase::vf3C();
}

// NON_MATCHING: the original loads the display before it moves the arguments, and moves the argument of the removal
// after it loads the instance. 5 words of 72 differ.
#ifdef NON_MATCHING
void uItem::FUN_005620c4(uCharaBase* owner) {
    if (!owner) {
        return;
    }
    if ((owner->FUN_006fc83c() & ID_CATEGORY_MASK) != ID_CATEGORY_PLAYER) {
        return;
    }
    uPlayer* player = static_cast<uPlayer*>(owner);
    Unk004b6534* display = sIDCockpit::getInstance()->unk24;
    display->FUN_004b6534(this, player);
    if (getDTI()->mID == ID_IT_COMBO_BONUS) {
        sMission::getInstance()->unk9C = unkD54->getValue(0);
        sItem::getInstance()->FUN_0055ce98(this);
        if (sNetworkManage::getInstance()->FUN_005e2e24() == player->unkCBC) {
            sSoundManager::getInstance()->FUN_005ab734(0, this);
        } else {
            sSoundManager::getInstance()->FUN_005ab734(100, this);
        }
    } else {
        player->mItemPack->vf1C(ITEM_SLOT_NUM, this, 0);
        player->FUN_005a9978();
    }
}
#endif

void uItem::FUN_00561424() {
}

bool uItem::FUN_005621e4() {
    return false;
}

// NON_MATCHING: the original gives 0 and the first fraction other registers, orders the operands of a multiply-add and
// some argument loads differently and passes 8 to vf40 last. 144 words against 143, 59 off.
#ifdef NON_MATCHING
void uItem::vf8C() {
    if (unkD58 != 3 && unkD5C.FUN_00715dd8()) {
        const f32 start = 89.0f / 90.0f;
        const f32 rate = 1.0f / (1.0f - start);
        f32 time = unkD5C.FUN_00715d7c();
        if (start < time) {
            if ((start + 1.0f) / 2.0f < time) {
                f32 size = (1.0f - time) * rate;
                size *= 5.0f;
                mScale = MtVector3(size, size, size);
            } else {
                f32 size = (time - start) * rate;
                size = 1.0f + size * 4.0f;
                mScale = MtVector3(size, size, size);
            }
        }
        unkD5C.FUN_005e5334();
        if (unkD5C.FUN_00715d6c()) {
            sItem::getInstance()->FUN_0055ce98(this);
        }
    }
    if (unkD6C.FUN_00715dd8()) {
        MtVector3 angle = getAngle();
        angle.y += 10.0f * MT_DEG_TO_RAD;
        FUN_00639878(angle);
        const f32 turnStart = 5.0f / 6.0f;
        const f32 turnRate = 1.0f / (1.0f - turnStart);
        f32 time = unkD6C.FUN_00715d7c();
        if (turnStart < time) {
            f32 size = (1.0f - time) * turnRate;
            mScale = MtVector3(size, size, size);
        }
        unkD6C.FUN_005e5334();
        if (unkD6C.FUN_00715d6c()) {
            unkD6C.FUN_005f2234();
            mPos = MtVector3(0.0f, 0.0f, 0.0f);
            FUN_00639878(MtVector3(0.0f, 0.0f, 0.0f));
            putMove(false);
            putDraw(false);
            vf40(mpParent, 8);
        }
    }
    uCharaBase::vf8C();
}
#endif

// NON_MATCHING: the original puts the first false return before the state test, which branches back to it.
// 6 words of 12 differ.
#ifdef NON_MATCHING
bool uItem::FUN_00562428() {
    if (!unkE20) {
        return false;
    }
    return unkD58 == 1 || unkD58 == 2 || unkD58 == 4;
}
#endif

bool uItem::FUN_00562458() {
    if (!unkE20 || (unkD58 != 1 && unkD58 != 2 && unkD58 != 4)) {
        return false;
    }
    return true;
}

#ifdef NON_MATCHING
// The turn from an angle about the vertical axis to a direction. The name is ours.
static inline f32 getTurn(f32 direction, MtVector3 angle) {
    return FUN_004e61c0(direction - angle.y);
}
#endif

// NON_MATCHING: the original keeps 1 in a register, copies the angle once more and loads the line in another order.
// 93 words of 196 differ.
#ifdef NON_MATCHING
void uItem::vf24() {
    uCharaBase::vf24();
    if (unkE20 == 2) {
        return;
    }
    unkE20 = 0;
    if (unkD58 != 1 && unkD58 != 2 && unkD58 != 4) {
        return;
    }
    uPlayer* player = sNetworkManage::getInstance()->FUN_005e3894(sNetworkManage::getInstance()->FUN_005e2e24());
    if (!player || !player->FUN_0070d968()) {
        return;
    }
    f32 height;
    if (unkD58 == 1) {
        height = unkD54->mPlacementData[2];
    } else {
        height = unkD54->mDropData[2];
    }
    MtLineEnds line;
    line.unk00 = player->mPos;
    line.unk00.y += height;
    line.unk10 = mPos;
    line.unk10.y += height;
    MtVector3 diff = line.unk10 - line.unk00;
    diff.y = 0.0f;
    f32 distSq = diff.lengthSq();
    if (distSq > 100.0f) {
        f32 direction = FUN_004e6120(player->mPos, mPos);
        f32 turn = getTurn(direction, player->getAngle());
        if (turn >= MT_PI_3141593 || turn <= -MT_PI_3141593) {
            return;
        }
    }
    f32 range = 100.0f;
    if (unkD58 == 1) {
        range += unkD54->mPlacementData[1];
    } else {
        range += unkD54->mDropData[1];
    }
    if (range * range < distSq) {
        return;
    }
    f32 dy = line.unk10.y - line.unk00.y;
    if (dy > 200.0f || dy < -30.0f) {
        return;
    }
    line.unk00.y = line.unk10.y;
    if (isLineBlocked(line, 8)) {
        return;
    }
    unkE24 = player;
    unkE20 = 1;
    unkD7C.unk14 = distSq;
    if (unkD54) {
        u32 flags = unkD54->mFlag;
        if (flags & player->mItemPack->FUN_004fe6d8() & AMMO_FLAGS) {
            return;
        }
        if ((FUN_006fc83c() & ID_KIND_MASK) != ID_WP_GND_HAND && FUN_006fc83c() != ID_IT_GREEN_PLANT &&
            FUN_006fc83c() != ID_IT_COMBO_BONUS) {
            unkD7C.unk08 |= 0x80;
        }
    }
}
#endif

// NON_MATCHING: the original sets the 0 that it compares with first, and stores Unk00899554's vtable into the link,
// as uCharaBase's destructor does. 68 words against 71, 22 off.
#ifdef NON_MATCHING
uItem::~uItem() {
    if (sActionCommand::getInstance()) {
        FUN_005615dc();
        sActionCommand::getInstance()->FUN_004a11e0(&unkD7C);
    }
    if (unkE28.get()) {
        unkE28->FUN_0025ebe8();
        unkE28.reset();
    }
}
#endif

} // namespace mercs
