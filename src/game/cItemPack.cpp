// The items a player carries. One original file: one static initialiser registers cItemPack and cBioItemPack
// (parent cItemPack; both program 1). The registrations are not here: the initialiser also sets a date, three
// vectors and the pointers of systems to zero.
#include "game/cBioItemPack.h"
#include "game/sNetworkManage.h"
#include "game/sAchievement.h"
#include "game/uPlayer.h"
#include "game/uWeapon.h"

extern template class MtSingleton<mercs::sAchievement>;

namespace mercs {

// Flags of a weapon's parameters that FUN_004fea44 tests. The name is ours.
static const u32 WEAPON_FLAGS_385C0 = 0x385c0;

extern u32 DAT_008aca90[][ITEM_SLOT_NUM]; // probably the kinds of the items of each set

MT_NEW_INSTANCE(cItemPack)
MT_ALIGNED_NEW(cBioItemPack)

cItemPack::~cItemPack() {
}

void cItemPack::vf10(MtPropertyList* list) {
}

#ifdef NON_MATCHING
// The original makes a second zero after the loop. Its factory, which holds the constructor inline, differs alike.
MT_NEW_INSTANCE(cBioItemPack)

cBioItemPack::cBioItemPack()
    : unk28(0), unk2C(NO_ITEM_SLOT), unk30(NO_ITEM_SLOT), unk34(NO_ITEM_SLOT), unk38(NO_ITEM_SLOT), unk40(false),
      unk41(true) {
}
#endif

cBioItemPack::~cBioItemPack() {
}

#ifdef NON_MATCHING
// The original's constant table starts with a zero word that nothing reads.
void cBioItemPack::vf10(MtPropertyList* list) {
    list->FUN_002234b8(
        MtProperty(this, "slot", reinterpret_cast<MtObject**>(mpItem), MtProperty::ATTR_ARRAY, ITEM_SLOT_NUM));
}
#endif

void cBioItemPack::vf34(u32 slot, s32 num) {
    uItem* item = vf18(slot);
    if (item) {
        item->unkCount()->mValue += num;
    }
}

void cBioItemPack::vf38(u32 slot, s32 num) {
    uItem* item = vf18(slot);
    if (item) {
        item->unkCount()->unkTake(num);
    }
}

s32 cBioItemPack::vf30(u32 slot) const {
    s32 num = 0;
    uItem* item = vf18(slot);
    if (item) {
        num = item->unkCount()->mValue;
    }
    return num;
}

u32 cBioItemPack::vf2C(u32 slot) const {
    u32 id = ID_NONE;
    uItem* item = vf18(slot);
    if (item) {
        id = item->FUN_006fc83c();
    }
    return id;
}

bool cBioItemPack::FUN_004fe54c(u32 id) {
    bool result = false;
    u32 category = getIdCategory(id);
    u32 kind = getIdKind(id);
    if (category == ID_CATEGORY_WEAPON && !unkIs80050a00To0c00(kind)) {
        result = true;
    }
    if (kind == ID_IT_GREEN_PLANT) {
        result = true;
    }
    if (kind == ID_WP_GND_HAND || id == ID_WP_RKT_LAUNCHER || kind == ID_IT_GREEN_PLANT) {
        for (u32 i = 0; i < ITEM_SLOT_NUM; i++) {
            if (vf2C(i) == id) {
                if (vf30(i) == 0) {
                    result = false;
                }
                break;
            }
        }
    }
    return result;
}

bool cBioItemPack::FUN_004fe624() {
    bool result = true;
    unk40 = true;
    if (isWeaponId(vf2C(unk2C))) {
        uWeapon* weapon = static_cast<uWeapon*>(vf18(unk2C));
        if (weapon && weapon->unkE5D) {
            return result;
        }
    }
    if (getIdKind(vf2C(unk2C)) == ID_WP_KNF_JILL) {
        return result;
    }
    vf38(unk2C, 1);
    return result;
}

u32 cBioItemPack::FUN_004fe6d8() {
    u32 flags = 0;
    for (u32 i = 0; i < ITEM_SLOT_NUM; i++) {
        uItem* item = vf18(i);
        if (item && item->unkD54) {
            flags |= getAmmoFlags(item->unkD54);
        }
    }
    return flags;
}

#ifdef NON_MATCHING
// The original calls FUN_004fe54c; here it is inlined.
bool cBioItemPack::FUN_004fe734(u32 slot, bool forward) {
    bool found = false;
    unk34 = NO_ITEM_SLOT;
    if (slot < 6) {
        if (FUN_004fe54c(vf2C(slot)) && vf18(slot)) {
            unk34 = slot;
            found = true;
        }
    } else if (slot == NO_ITEM_SLOT) {
        u32 next = unk2C;
        for (u32 i = 0; i < 5; i++) {
            if (forward) {
                if (next < 3) {
                    next = (next + 1) % 3;
                } else {
                    next = unk38;
                }
            } else if (next == 0) {
                next = 2;
            } else if (next < 3) {
                next--;
            } else {
                next = unk38;
            }
            if (vf18(next) && FUN_004fe54c(vf2C(next))) {
                unk34 = next;
                found = true;
                break;
            }
        }
    }
    return found;
}
#endif

#ifdef NON_MATCHING
// The constant of the first comparison is loaded into another register.
bool cBioItemPack::FUN_004fe864() {
    bool result = false;
    if (unk28 && unk28->FUN_006fc884()) {
        return false;
    }
    if (getIdKind(vf2C(unk2C)) == ID_IT_GREEN_PLANT) {
        return true;
    }
    if (vf30(unk2C) == 0) {
        u32 id = vf2C(unk2C);
        if (getIdKind(id) == ID_WP_GND_HAND || id == ID_WP_RKT_LAUNCHER) {
            result = true;
        }
    }
    return result;
}
#endif

s32 cBioItemPack::FUN_004fe9dc(u32 flags) {
    s32 num = 0;
    for (u32 i = 0; i < ITEM_SLOT_NUM; i++) {
        uItem* item = vf18(i);
        if (item && item->unkD54 && item->unkD54->mType == 2 && (item->unkD54->mFlag & flags)) {
            num += item->unkCount()->mValue;
        }
    }
    return num;
}

#ifdef NON_MATCHING
// The original keeps the results of the tests in the inner loop as flags.
bool cBioItemPack::FUN_004fea44(u32 slot) {
    bool result = false;
    if (slot < ITEM_SLOT_NUM) {
        u32 id = vf2C(slot);
        if (id != ID_NONE) {
            if (isWeaponId(id)) {
                uWeapon* weapon = static_cast<uWeapon*>(vf18(unk2C));
                if (weapon->unkE30 & WEAPON_FLAGS_385C0) {
                    unk30 = unk2C;
                } else if (unk30 == slot) {
                    unk30 = NO_ITEM_SLOT;
                    for (u32 i = 0; i < ITEM_SLOT_NUM; i++) {
                        if (isWeaponId(vf2C(i)) && i != slot && (weapon->unkE30 & WEAPON_FLAGS_385C0)) {
                            unk30 = i;
                            break;
                        }
                    }
                }
            }
            if (unk40 && unk2C != 3 && slot != 3 && unk2C != slot) {
                u32 no = sNetworkManage::getInstance()->FUN_005e2e24();
                if (unk28 && unk28->unkCBC == no) {
                    unk41 = false;
                    sAchievement::getInstance()->unk1B = 0;
                }
            }
            result = true;
            if (unk38 != unk2C && unk2C < 3) {
                unk38 = unk2C;
            }
            unk2C = slot;
        }
    }
    return result;
}
#endif

#ifdef NON_MATCHING
// The kinds of ammunition are combined in the other order, and so are the operands of the first test.
bool cBioItemPack::FUN_004febbc() {
    bool result = false;
    s32 max = 0;
    if (isWeaponId(vf18(unk2C)->FUN_006fc83c())) {
        uWeapon* weapon = static_cast<uWeapon*>(vf18(unk2C));
        if (weapon) {
            max = weapon->FUN_0058b810();
        }
    }
    rItemParam::ItemParam* param = unkParam();
    if (param) {
        for (s32 i = 0; i < ITEM_SLOT_NUM; i++) {
            uItem* item = vf18(i);
            if (item && item->unkD54 && item->unkD54->mType == 2 && (param->mFlag & getAmmoFlags(item->unkD54))) {
                vf28(i, unk2C);
                result = true;
                if (vf30(unk2C) < max) {
                    break;
                }
            }
        }
    }
    return result;
}
#endif

bool cBioItemPack::FUN_004fecfc() {
    bool result = false;
    if (unk34 != NO_ITEM_SLOT) {
        FUN_004fea44(unk34);
        result = true;
    }
    return result;
}

bool cBioItemPack::FUN_004fed24(bool draw) {
    bool result = false;
    if (unk2C != NO_ITEM_SLOT) {
        uItem* item = vf18(unk2C);
        if (item) {
            bool drawn = item->mBeFlag == 2 && (item->unk04_10 & 0x12) == 0x12;
            if (drawn != draw) {
                if (draw) {
                    item->unk04_10 |= 1;
                } else {
                    item->unk04_10 &= ~1;
                }
                if (draw) {
                    item->unk04_10 |= 2;
                } else {
                    item->unk04_10 &= ~2;
                }
                if (isWeaponId(item->FUN_006fc83c())) {
                    uWeapon* weapon = static_cast<uWeapon*>(item);
                    weapon->FUN_0058c74c(0, 0, 10.0f, 0.0f, 1.0f);
                }
                result = true;
            }
        }
    }
    return result;
}

u32 cBioItemPack::FUN_004fedfc(u32 set, u32 slot) {
    return DAT_008aca90[set][slot];
}

u32 cBioItemPack::FUN_004fee14(u32 kind) {
    u32 result = NO_ITEM_SLOT;
    switch (kind) {
        case ID_IT_BULLET_HDG:
            for (u32 i = 0; i < 3; i++) {
                if (getIdKind(vf2C(i)) == ID_WP_HDG_M92F) {
                    result = i;
                    break;
                }
            }
            break;
        case ID_IT_BULLET_SHG:
            for (u32 i = 0; i < 3; i++) {
                if (getIdKind(vf2C(i)) == ID_WP_SHG_M37) {
                    result = i;
                    break;
                }
            }
            break;
        case ID_IT_BULLET_MHG:
            for (u32 i = 0; i < 3; i++) {
                if (getIdKind(vf2C(i)) == ID_WP_MHG_MP5) {
                    result = i;
                    break;
                }
            }
            break;
        case ID_IT_BULLET_RLF:
            for (u32 i = 0; i < 3; i++) {
                if (getIdKind(vf2C(i)) == ID_WP_RLF_S75) {
                    result = i;
                    break;
                }
            }
            break;
        case ID_IT_BULLET_MGN:
            for (u32 i = 0; i < 3; i++) {
                if (getIdKind(vf2C(i)) == ID_WP_MGN_M29) {
                    result = i;
                    break;
                }
            }
            break;
        case ID_IT_BULLET_EXP:
        case ID_IT_BULLET_FLH:
        case ID_IT_BULLET_ELE:
            for (u32 i = 0; i < 3; i++) {
                if (getIdKind(vf2C(i)) == ID_WP_GND_LAUNCHER_EXP) {
                    result = i;
                    break;
                }
            }
            break;
    }
    return result;
}

bool cBioItemPack::FUN_004feff4() {
    bool result = false;
    u32 kind = getIdKind(vf2C(unk2C));
    if (kind == ID_WP_HDG_M92F || kind == ID_WP_MGN_M29 || kind == ID_WP_MHG_MP5 || kind == ID_WP_SHG_M37 ||
        kind == ID_WP_RLF_S75 || kind == ID_WP_GND_LAUNCHER_EXP) {
        result = true;
    }
    return result;
}

bool cBioItemPack::FUN_004ff06c() {
    bool result = false;
    if (isWeaponId(vf2C(unk2C))) {
        result = true;
    }
    return result;
}

bool cBioItemPack::FUN_004ffbc0() {
    bool result = false;
    for (u32 i = 0; i < ITEM_SLOT_NUM; i++) {
        if (getIdKind(vf2C(i)) == ID_IT_GREEN_PLANT) {
            if (vf30(i) > 0) {
                result = true;
            }
            break;
        }
    }
    return result;
}

bool cBioItemPack::FUN_004ffc30() {
    bool result = false;
    if (unk2C != NO_ITEM_SLOT && vf30(unk2C) == 0 && !FUN_004ffe9c()) {
        result = true;
    }
    return result;
}

void cBioItemPack::vf28(u32 from, u32 to) {
    if (from >= ITEM_SLOT_NUM || to >= ITEM_SLOT_NUM) {
        return;
    }
    u32 fromKind = vf2C(from);
    u32 toKind = vf2C(to);
    u32 ammoFlags = 0;
    u32 weaponFlags = 0;
    bool ammo = false;
    bool weapon = false;
    if (getIdKind(fromKind) == ID_IT_BULLET_HDG) {
        ammoFlags = getAmmoFlags(vf18(from)->unkD54);
        ammo = true;
    }
    if (isWeaponId(toKind)) {
        weaponFlags = getAmmoFlags(vf18(to)->unkD54);
        weapon = true;
    }
    if (ammo && weapon && (ammoFlags & weaponFlags)) {
        s32 num = vf30(from);
        s32 room = static_cast<uWeapon*>(vf18(to))->FUN_0058b810() - vf30(to);
        if (room < num) {
            vf34(to, room);
            vf38(from, room);
        } else {
            vf34(to, num);
            vf38(from, num);
        }
    } else {
        uItem* item = mpItem[from];
        mpItem[from] = mpItem[to];
        mpItem[to] = item;
        if (unk2C == from) {
            unk2C = to;
        } else if (unk2C == to) {
            unk2C = from;
        }
        if (unk30 == from) {
            unk30 = to;
        } else if (unk30 == to) {
            unk30 = from;
        }
    }
}

bool cBioItemPack::FUN_004ffe6c() {
    bool result = false;
    if (unk2C != NO_ITEM_SLOT && vf30(unk2C) != 0) {
        result = true;
    }
    return result;
}

bool cBioItemPack::FUN_004ffe9c() {
    bool result = false;
    // isWeaponId gives other bytes here.
    if (unk2C != NO_ITEM_SLOT && (vf2C(unk2C) & ID_CATEGORY_MASK) == ID_CATEGORY_WEAPON) {
        rItemParam::ItemParam* param = unkParam();
        if (param) {
            uWeapon* weapon = static_cast<uWeapon*>(vf18(unk2C));
            u32 flags = getAmmoFlags(param);
            if (vf30(unk2C) < weapon->FUN_0058b810() && !weapon->unkE5D) {
                for (s32 i = 0; i < ITEM_SLOT_NUM; i++) {
                    uItem* item = vf18(i);
                    if (item && item->unkD54 && item->unkD54->mType == 2 && (item->unkD54->mFlag & flags) &&
                        item->unkCount()->mValue) {
                        result = true;
                        break;
                    }
                }
            }
        }
    }
    return result;
}

} // namespace mercs
