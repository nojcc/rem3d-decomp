// The game's items.
#include "game/sItem.h"
#include <new>
#include "game/classId.h"
#include "game/uItGreenHerb.h"
#include "game/uWpArrow.h"
#include "game/uWpBullet.h"
#include "game/uWpGndFlash.h"
#include "game/uWpGndFlashEm.h"
#include "game/uWpGndHand.h"
#include "game/uWpGndHandEm.h"
#include "game/uWpGndHandEmGG.h"
#include "game/uWpMine.h"
#include "game/uLaserSight.h"
#include "game/uCnsWaistControl.h"
#include "game/cStageAdjust.h"
#include "game/cFightCollision.h"
#include "game/cObjectAdjust.h"
#include "game/uPlayer.h"
#include "engine/MtDTI.h"
#include "engine/sUnit.h"
#include "engine/sResource.h"
#include "engine/rArchive.h"
#include "engine/cScopedResource.h"
#include "game/sNetworkManage.h"
#include "game/sArrange.h"

extern template class cScopedResource<cResource>;

namespace mercs {

extern template class Unk00899720<sArrange>;
extern template class Unk00899720<sCharaBase>;
extern template class Unk00899720<sItem>;
extern template Unk00899464<uItem>::Iterator Unk00899464<uItem>::sNone;

enum {
    MINE_LIGHT_GROUP = 0x2002, // what a mine set off by another is given
    NO_MOVE_LINE = 127         // getMoveLine of a unit that is in none
}; // the names are ours

// Which of the two sets of weapons is the owner's. The name is ours.
inline u32 unkSide(uCharaBase* owner) {
    u32 side = 0;
    if (sNetworkManage::getInstance()->FUN_005e37fc()) {
        if ((sNetworkManage::getInstance()->FUN_005e35cc() && owner->FUN_006fc884()) ||
            (!sNetworkManage::getInstance()->FUN_005e35cc() && owner->FUN_006fcb10())) {
            side = 1;
        }
    }
    return side;
}

// Ends a weapon that is out. The name is ours.
inline void unkKill(uWeapon* weapon) {
    if (weapon) {
        u32 line = weapon->getMoveLine();
        if (line != NO_MOVE_LINE) {
            weapon->vf3C();
        }
    }
}

// Takes a weapon that is out from its move line. The name is ours.
inline void unkRemove(uWeapon* weapon) {
    if (weapon) {
        u32 line = weapon->getMoveLine();
        if (line != NO_MOVE_LINE) {
            sUnit::mpInstance->FUN_0060a340(weapon);
        }
    }
}

// Numbers a new weapon; the number is not used here. The name is ours.
inline void unkNumber(uWeapon* weapon) {
    u32 serial;
    sArrange::getInstance()->FUN_005d224c(weapon, &serial);
}

// Gives a weapon the player its owner belongs to on the network. The name is ours.
inline void unkTakeHost(uWeapon* weapon, const uCharaBase* owner) {
    weapon->FUN_004ef9b4(owner->getNetOriginalHostPlayerSerialID());
}

// Puts a weapon where its owner has it. The name is ours.
inline void unkPutOut(uWeapon* weapon, bool draw, bool move) {
    weapon->mLightGroup = ITEM_LIGHT_GROUP;
    MtVector3 pos = weapon->vfE0();
    MtVector3 angle = weapon->vfE4();
    weapon->mPos = pos;
    weapon->FUN_00639878(angle);
    weapon->putDraw(draw);
    weapon->putMove(move);
}

#ifdef NON_MATCHING
// Probably whether a weapon stays in its move line while it is not out. The name is ours.
inline bool unkIsUnkE34(const uWeapon* weapon) {
    return (weapon->unkE34 & 0x20000) != 0;
}

// Makes an arrow of a class and shoots it for an owner. The name is ours.
inline uWeapon* unkShoot(u32 id, uCharaBase* owner, const MtVector3* pos, const MtVector3* dir, u32 arg) {
    uWeapon* item = sItem::getInstance()->FUN_0055e994(id, 0, 0, 0);
    if (item) {
        item->unkCount()->mValue = 0;
        item->putMove(false);
        item->putDraw(false);
        item->mLightGroup = ITEM_LIGHT_GROUP;
        item->unkE34 |= 0x10;
        item->FUN_0058e6c4(owner);
        item->FUN_0058f55c(owner, 0, pos, dir, arg);
    }
    return item;
}
#endif

MT_NEW_INSTANCE(sItem)

sItem::sItem() : unk30(0), unk34(0), unk3C(0), unkE0(0), unk208(false) {
    for (u32 i = 0; i < 30; i++) {
        unk40[i] = nullptr;
    }
    for (u32 i = 0; i < 10; i++) {
        unkB8[i] = nullptr;
    }
    unk34 = 5;
    unk38 = 90.0f;
    unk208.deleteAll();
}

// NON_MATCHING: the original holds the one that the base's destructor stores in a saved register, from the start of
// the array's destructor on. 13 words of 83 differ.
#ifdef NON_MATCHING
sItem::~sItem() {
    FUN_005608a4();
}
#endif

sItem::cNetSyncData::~cNetSyncData() {
}

// NON_MATCHING: the original keeps the 0 it passes first in r5, the bow in r6 and the owner in r7, and negates the
// direction's parts as it copies the matrix. Here they are in r6, r7 and r5. 79 words of 139 differ.
#ifdef NON_MATCHING
uWeapon* sItem::FUN_0055e670(uCharaBase* owner, uWeapon* bow) {
    if (!owner || !bow || bow->FUN_006fc83c() != ID_WP_ARCHERY) {
        return 0;
    }
    uWeapon* arrow = FUN_0055e994(ID_WP_ARCHERY_ARROW, 0, 0, 0);
    if (arrow) {
        arrow->mLightGroup = MINE_LIGHT_GROUP;
        arrow->unkD48.mValue = 0;
        arrow->putMove(true);
        arrow->putDraw(true);
        arrow->FUN_0058e6c4(0);
        MtMatrix matrix = owner->getJoint(8)->unk08;
        MtVector3 pos;
        MtVector3 dir;
        pos = MtVector3(matrix.v[3]);
        dir = -MtVector3(matrix.v[0]);
        if (!owner->FUN_0070dd3c()) {
            pos += MtVector3(-0.9669f, 0.0499f, 0.2778f);
        } else {
            pos += MtVector3(-0.3976f, -0.1367f, 0.2163f);
        }
        arrow->FUN_0058f15c(owner, bow, pos, dir, matrix);
    }
    return arrow;
}
#endif

// NON_MATCHING: the original keeps the 0 it passes in r6, branches round the joint's address where this has it
// conditional and schedules the rotation otherwise. 338 words against 338, 114 off.
#ifdef NON_MATCHING
// The rotation about an axis of length 1 by an angle. The name is ours.
inline void rotationAbout(const MtVector3& axis, f32 angle, MtMatrix& m) {
    f32 half = angle * 0.5f;
    f32 s = sinf(half);
    f32 c = cosf(half);
    f32 x = axis.x * s, y = axis.y * s, z = axis.z * s, w = c;
    m.v[0].x = 1.0f - (y * y + z * z) * 2.0f;
    m.v[0].y = (x * y + w * z) * 2.0f;
    m.v[0].z = (x * z - w * y) * 2.0f;
    m.v[0].w = 0.0f;
    m.v[1].x = (x * y - w * z) * 2.0f;
    m.v[1].y = 1.0f - (x * x + z * z) * 2.0f;
    m.v[1].z = (y * z + w * x) * 2.0f;
    m.v[1].w = 0.0f;
    m.v[2].x = (x * z + w * y) * 2.0f;
    m.v[2].y = (y * z - w * x) * 2.0f;
    m.v[2].z = 1.0f - (x * x + y * y) * 2.0f;
    m.v[2].w = 0.0f;
    m.v[3].x = 0.0f;
    m.v[3].y = 0.0f;
    m.v[3].z = 0.0f;
    m.v[3].w = 1.0f;
}

uWeapon* sItem::FUN_0055ecf8(uCharaBase* owner, uWeapon* weapon) {
    if (!owner || !weapon) {
        return 0;
    }
    u32 id = weapon->FUN_006fc83c();
    if ((id & ID_KIND_MASK) != ID_WP_GND_HAND || id == ID_WP_MINE) {
        return 0;
    }
    uWeapon* item = unkE4.FUN_0055faf8(id, owner, 0, weapon->mParentNo);
    if (!item) {
        return 0;
    }
    MtVector3 pos = weapon->mPos;
    MtMatrix joint = owner->getJoint(item->mParentNo)->unk08;
    pos = MtVector3(pos.x + joint.v[3].x, pos.y + joint.v[3].y, pos.z + joint.v[3].z);
    item->mPos = pos;
    item->FUN_00639878(weapon->getAngle());
    f32 angle = -15.0f * MT_DEG_TO_RAD;
    if (isPlayerId(owner->FUN_006fc83c())) {
        angle += static_cast<uPlayer*>(owner)->FUN_005861e4()->mRotateX;
    }
    MtMatrix world = owner->vf4C(-1);
    MtMatrix turn = MtMatrix::identity();
    MtVector3 dir(world.v[2]);
    MtVector3 axis(world.v[0]);
    rotationAbout(axis, angle, turn);
    dir = rotate(dir, turn);
    MtMatrix hand = owner->getJoint(8)->unk08;
    item->FUN_00590b50(owner, pos, dir, hand);
    item->mLightGroup = MINE_LIGHT_GROUP;
    item->putMove(true);
    item->putDraw(true);
    return item;
}
#endif

#ifdef NON_MATCHING
// The original's frame is 8 bytes larger and keeps the owner and move in each other's register. 14 words of 62 differ.
uWeapon* sItem::FUN_0055e89c(uCharaBase* owner, u32 id, bool move) {
    uWeapon* item = sItem::getInstance()->FUN_0055eb64(id, owner, 13, 1, 0);
    if (item) {
        unkPutOut(item, false, move);
        unkNumber(item);
        unkTakeHost(item, owner);
    }
    return item;
}
#endif

uWeapon* sItem::FUN_0055f574(uCharaBase* owner, u32 id, bool move, s32 level) {
    uWeapon* item = unkE4.FUN_0055faf8(id, owner, owner, level);
    if (!item && (item = sItem::getInstance()->FUN_0055eb64(id, owner, level, 1, 0)) != 0) {
        unkNumber(item);
        unkTakeHost(item, owner);
    }
    if (item) {
        unkPutOut(item, false, move);
        item->unkF98 = owner;
    }
    return item;
}

uWeapon* sItem::FUN_005603ec(uCharaBase* owner) {
    uWeapon* item = unkE4.FUN_0055faf8(ID_WP_GND_HAND_EM_GG, owner, owner, 13);
    if (!item && (item = sItem::getInstance()->FUN_0055eb64(ID_WP_GND_HAND_EM_GG, owner, 13, 1, 0)) != 0) {
        unkNumber(item);
        unkTakeHost(item, owner);
    }
    if (item) {
        unkPutOut(item, true, true);
        item->unkF98 = owner;
    }
    return item;
}

#ifdef NON_MATCHING
// The original's frame is 8 bytes smaller and it copies the place in another order.
uWeapon* sItem::FUN_005605a8(uCharaBase* owner, uWeapon* source, bool create) {
    if (!owner || !source) {
        return 0;
    }
    uWeapon* item;
    if (create) {
        item = FUN_0055eb64(ID_WP_MINE, 0, -1, 1, 0);
        unkNumber(item);
        unkTakeHost(item, owner);
    } else {
        item = unkE4.FUN_0055faf8(ID_WP_MINE, owner, 0, -1);
    }
    if (!item) {
        return 0;
    }
    item->mLightGroup = MINE_LIGHT_GROUP;
    item->mPos = MtVector3(source->unkB0.v[3].x, source->unkB0.v[3].y, source->unkB0.v[3].z);
    item->FUN_00639878(source->getAngle());
    item->unkD58 = 4;
    item->unkCount()->mValue = 1;
    MtVector3 angle = item->getAngle();
    item->FUN_0058d2d8(owner, source, &item->mPos, &angle);
    item->putMove(true);
    item->putDraw(true);
    return item;
}
#endif

#ifdef NON_MATCHING
// The original keeps the kind and the owner in each other's register. 28 words of 158 differ.
uWeapon* sItem::UnkE4::FUN_0055faf8(u32 id, uCharaBase* owner, uCoord* parent, s32 joint) {
    uWeapon* item = 0;
    if (!unk04 || !owner) {
        return item;
    }
    u32 side = unkSide(owner);
    uWeapon** weapons;
    s32 num;
    switch (id) {
        case ID_WP_MINE:
            weapons = unk08[side];
            num = 10;
            break;
        case ID_WP_GND_HAND:
            weapons = unk58[side];
            num = 5;
            break;
        case ID_WP_GND_FLASH:
            weapons = unk80[side];
            num = 5;
            break;
        case ID_WP_GND_HAND_EM:
            weapons = unkA8[side];
            num = 5;
            break;
        case ID_WP_GND_HAND_EM_GG:
            weapons = unkD0[side];
            num = 5;
            break;
        case ID_WP_GND_FLASH_EM:
            weapons = unkF8[side];
            num = 5;
            break;
        default:
            return item;
    }
    if (weapons) {
        for (s32 i = 0; i < num; i++) {
            u32 line = weapons[i]->getMoveLine();
            if (line == NO_MOVE_LINE) {
                item = weapons[i];
                unkTakeHost(item, owner);
                if (item->FUN_006fc83c() == ID_WP_MINE) {
                    item->vfAC(2);
                }
                if (!unkIsUnkE34(item)) {
                    sUnit::mpInstance->FUN_004ea2a0(item);
                }
                item->vf40(parent, joint);
                item->unkCount()->mValue = 1;
                item->mScale = DAT_008edac0;
                if (id == ID_WP_MINE) {
                    item->unkD58 = 4;
                    item->FUN_005615dc();
                    item->mDrawMode &= ~8;
                }
                sUnit::mpInstance->FUN_0060abd4(12, item, 0);
                break;
            }
        }
    }
    return item;
}
#endif

void sItem::FUN_0055e584(uItem* item, s32 num) {
    if (!item) {
        return;
    }
    rItemParam::ItemParam* param = FUN_0055e408(item->FUN_006fc83c());
    if (param) {
        item->unkD54 = param;
        f32 scale = param->mPlacementData[0];
        item->mScale = MtVector3(scale, scale, scale);
        if (item->FUN_006fc83c() == ID_WP_GND_HAND || item->FUN_006fc83c() == ID_WP_GND_FLASH) {
            MtVector3 pos = item->mPos;
            pos.y += item->mScale.y * 5.768f;
            item->mPos = pos;
        }
        item->unkD48.mValue = num;
    }
    item->unkD58 = 1;
    item->mDrawMode &= ~8;
    unk1C.pushBack(&item->unkD34);
}

// NON_MATCHING: the original stores the new bullet's vtable pointer before it forms the address of its link; here the
// address is formed first. It also gives the parts of the zero vector other registers. 10 words of 116 differ.
#ifdef NON_MATCHING
uWeapon* sItem::FUN_0055e994(u32 id, uCoord* parent, s32 joint, u32 unused) {
    uWeapon* item = 0;
    u32 no = id & ID_CLASS_MASK;
    if (unkIsShot(no) || unkIsEnemyShot(no)) {
        MtDTI* dti = FUN_00478c4c(id);
        if (dti) {
            item = static_cast<uWeapon*>(dti->newInstance());
        } else if (id == ID_WP_BULLET) {
            item = new (16) uWpBullet;
        }
        if (item) {
            item->vf40(parent, joint);
            item->mPos = MtVector3(0.0f, 0.0f, 0.0f);
            item->FUN_00639878(MtVector3(0.0f, 0.0f, 0.0f));
            item->putMove(false);
            item->putDraw(false);
            item->unkD54 = FUN_0055e408(id);
            sUnit::mpInstance->FUN_0060abd4(12, item, 0);
        }
    }
    return item;
}
#endif

uWeapon* sItem::FUN_0055eb64(u32 id, uCoord* parent, s32 joint, u32 unused, u32 level) {
    uWeapon* item = 0;
    if (isWeaponId(id) || id == ID_LASER_SIGHT) {
        MtDTI* dti = FUN_00478c4c(id);
        if (dti) {
            item = static_cast<uWeapon*>(dti->newInstance());
        } else if (id == ID_LASER_SIGHT) {
            item = new (16) uLaserSight;
        }
        if (item) {
            item->vf40(parent, joint);
            item->mPos = MtVector3(0.0f, 0.0f, 0.0f);
            item->FUN_00639878(MtVector3(0.0f, 0.0f, 0.0f));
            item->putMove(false);
            item->putDraw(false);
            rItemParam::ItemParam* param = FUN_0055e408(id);
            if (param) {
                item->unkD54 = param;
                item->unkE30 = param->mFlag & 0x387e0;
                if (level < param->mValueNum) {
                    item->unkD48.mValue = static_cast<s32>(param->mpValue[level]);
                }
            }
            sUnit::mpInstance->FUN_0060abd4(12, item, 0);
        }
    }
    return item;
}

s32 sItem::UnkE4::FUN_0055fa24(uCharaBase* owner) {
    if (!unk04 || !owner) {
        return 0;
    }
    u32 side = unkSide(owner);
    s32 num = 0;
    for (s32 i = 0; i < 10; i++) {
        if (unk08[side][i]->getMoveLine() == NO_MOVE_LINE) {
            num++;
        }
    }
    return num;
}

// Loads what the items and weapons are made with, and holds it.
// NON_MATCHING: the original allocates a holder as by an operator new of the holder's class that takes an alignment,
// and tests the resource again as it builds the holder. Under that name the function would not lie where the original
// has it, so it is called here by its address. 48 words differ, of 205 in the original and 207 here.
#ifdef NON_MATCHING
void sItem::FUN_0055f240() {
    MtDTI classes[6] = {
        uItGreenHerb::DTI, uWpBullet::DTI, uWpArrow::DTI, uWpGndHand::DTI, uWpGndFlash::DTI, uWpMine::DTI,
    };
    unk208.deleteAll();
    cScopedResource<cResource>* holder;
    for (u32 i = 0; i < 6; i++) {
        cResource* resource = sResource::getInstance()->FUN_005e5374(classes[i], 1);
        if (resource) {
            holder = ::new (FUN_005e4a9c(sizeof(cScopedResource<cResource>), 16)) cScopedResource<cResource>(resource);
            if (holder) {
                resource->FUN_00697960();
                unk208.push(holder);
            }
        }
    }
    cResource* resource = sResource::getInstance()->vf30(rArchive::DTI, "archive\\WeaponExplode", 1);
    holder = ::new (FUN_005e4a9c(sizeof(cScopedResource<cResource>), 16)) cScopedResource<cResource>(resource);
    resource->FUN_00697960();
    unk208.push(holder);
}
#endif

void sItem::UnkE4::FUN_0055f698() {
    FUN_005601d0();
    for (s32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 10; j++) {
            unk08[i][j] = new (16) uWpMine;
            unk08[i][j]->unkD58 = 4;
            FUN_00560108(unk08[i][j]);
        }
        for (s32 j = 0; j < 5; j++) {
            unk58[i][j] = new (16) uWpGndHand;
            FUN_00560108(unk58[i][j]);
        }
        for (s32 j = 0; j < 5; j++) {
            unk80[i][j] = new (16) uWpGndFlash;
            FUN_00560108(unk80[i][j]);
        }
        for (s32 j = 0; j < 5; j++) {
            unkA8[i][j] = new (16) uWpGndHandEm;
            FUN_00560108(unkA8[i][j]);
        }
        for (s32 j = 0; j < 5; j++) {
            unkD0[i][j] = new (16) uWpGndHandEmGG;
            FUN_00560108(unkD0[i][j]);
        }
        for (s32 j = 0; j < 5; j++) {
            unkF8[i][j] = new (16) uWpGndFlashEm;
            FUN_00560108(unkF8[i][j]);
        }
    }
    unk04 = true;
}

void sItem::UnkE4::FUN_0055f8d8() {
    if (!unk04) {
        return;
    }
    for (s32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 10; j++) {
            unkKill(unk08[i][j]);
        }
        for (s32 j = 0; j < 5; j++) {
            unkKill(unk58[i][j]);
            unkKill(unk80[i][j]);
            unkKill(unkA8[i][j]);
            unkKill(unkD0[i][j]);
            unkKill(unkF8[i][j]);
        }
    }
}

// The deletions are written out: through an inline function that takes the pointer by reference the bytes differ.
void sItem::UnkE4::FUN_005601d0() {
    if (!unk04) {
        return;
    }
    for (s32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 10; j++) {
            unkRemove(unk08[i][j]);
            if (unk08[i][j]) {
                delete unk08[i][j];
                unk08[i][j] = 0;
            }
        }
        for (s32 j = 0; j < 5; j++) {
            unkRemove(unk58[i][j]);
            if (unk58[i][j]) {
                delete unk58[i][j];
                unk58[i][j] = 0;
            }
            unkRemove(unk80[i][j]);
            if (unk80[i][j]) {
                delete unk80[i][j];
                unk80[i][j] = 0;
            }
            unkRemove(unkA8[i][j]);
            if (unkA8[i][j]) {
                delete unkA8[i][j];
                unkA8[i][j] = 0;
            }
            unkRemove(unkD0[i][j]);
            if (unkD0[i][j]) {
                delete unkD0[i][j];
                unkD0[i][j] = 0;
            }
            unkRemove(unkF8[i][j]);
            if (unkF8[i][j]) {
                delete unkF8[i][j];
                unkF8[i][j] = 0;
            }
        }
    }
    unk04 = false;
}

// Takes back a weapon of the sets: ends what it was doing and takes it from its move line.
// The original sets the result to false twice, for the first test and again once the two calls are made; here
// once, before the test. 20 words differ, of 230 in the original and 229 here.
#ifdef NON_MATCHING
bool sItem::UnkE4::FUN_0055fd70(uWeapon* weapon) {
    bool result = false;
    if (unk04 && weapon) {
        u32 id = weapon->FUN_006fc83c();
        u32 serial = weapon->getSerialID();
        switch (id) {
            case ID_WP_MINE:
                for (s32 i = 0; i < 2 && !result; i++) {
                    for (s32 j = 0; j < 10; j++) {
                        if (serial == unk08[i][j]->getSerialID()) {
                            result = true;
                            break;
                        }
                    }
                }
                break;
            case ID_WP_GND_HAND:
                for (s32 i = 0; i < 2 && !result; i++) {
                    for (s32 j = 0; j < 5; j++) {
                        if (serial == unk58[i][j]->getSerialID()) {
                            result = true;
                            break;
                        }
                    }
                }
                break;
            case ID_WP_GND_FLASH:
                for (s32 i = 0; i < 2 && !result; i++) {
                    for (s32 j = 0; j < 5; j++) {
                        if (serial == unk80[i][j]->getSerialID()) {
                            result = true;
                            break;
                        }
                    }
                }
                break;
            case ID_WP_GND_HAND_EM:
                for (s32 i = 0; i < 2 && !result; i++) {
                    for (s32 j = 0; j < 5; j++) {
                        if (serial == unkA8[i][j]->getSerialID()) {
                            result = true;
                            break;
                        }
                    }
                }
                break;
            case ID_WP_GND_HAND_EM_GG:
                for (s32 i = 0; i < 2 && !result; i++) {
                    for (s32 j = 0; j < 5; j++) {
                        if (serial == unkD0[i][j]->getSerialID()) {
                            result = true;
                            break;
                        }
                    }
                }
                break;
            case ID_WP_GND_FLASH_EM:
                for (s32 i = 0; i < 2 && !result; i++) {
                    for (s32 j = 0; j < 5; j++) {
                        if (serial == unkF8[i][j]->getSerialID()) {
                            result = true;
                            break;
                        }
                    }
                }
                break;
        }
        if (result) {
            if (id == ID_WP_MINE) {
                weapon->unkD58 = 0;
            }
            weapon->unkF80.FUN_005c6668();
            weapon->unkF88.FUN_005c6668();
            weapon->mStageAdj->setUnk04(false);
            weapon->mStageAdj->unk6C = 0.0f;
            weapon->mStageAdj->setUnk130(true);
            weapon->mAttackCollision->FUN_005ed954(false);
            weapon->mDamageCollision->FUN_005ed954(false);
            weapon->mObjectAdj->FUN_005e9270(false, 0.0f);
            sUnit::mpInstance->FUN_0060a340(weapon);
        }
    }
    return result;
}
#endif

#ifdef NON_MATCHING
// The original copies the weapon into r0 before the first call.
void sItem::UnkE4::FUN_00560108(uWeapon* weapon) {
    if (!weapon) {
        return;
    }
    weapon->vf40(0, -1);
    weapon->mPos = DAT_008edab0;
    weapon->FUN_00639878(DAT_008edab0);
    weapon->putMove(false);
    weapon->putDraw(false);
    rItemParam::ItemParam* param = sItem::getInstance()->FUN_0055e408(weapon->FUN_006fc83c());
    if (param) {
        weapon->unkD54 = param;
        weapon->unkE30 = getAmmoFlags(param);
    }
    unkNumber(weapon);
}
#endif

#ifdef NON_MATCHING
// The original keeps the zero in a register of its own.
uWeapon* sItem::FUN_00560708(uCharaBase* owner, const MtVector3* pos, const MtVector3* dir, u32 arg) {
    return unkShoot(ID_WP_ARROW, owner, pos, dir, arg);
}
#endif

#ifdef NON_MATCHING
// As FUN_00560708.
uWeapon* sItem::FUN_005609fc(uCharaBase* owner, const MtVector3* pos, const MtVector3* dir, u32 arg) {
    return unkShoot(ID_WP_ARROW2, owner, pos, dir, arg);
}
#endif

#ifdef NON_MATCHING
// The original takes this and the result in other registers and returns from two places.
uWeapon* sItem::FUN_005607b0(uCharaBase* owner, uWeapon* weapon, const MtVector3* pos, const MtVector3* dir) {
    uWeapon* item = 0;
    if (weapon) {
        u32 id;
        switch (weapon->FUN_006fc83c()) {
            case ID_WP_GND_LAUNCHER_EXP:
            case ID_WP_GND_LAUNCHER_2WAY:
                id = ID_WP_GND_LAUNCHER_EXP_SHELL;
                break;
            case ID_WP_GND_LAUNCHER_FLH:
                id = ID_WP_GND_LAUNCHER_FLH_SHELL;
                break;
            case ID_WP_GND_LAUNCHER_ELE:
                id = ID_WP_GND_LAUNCHER_ELE_SHELL;
                break;
            case ID_WP_RKT_LAUNCHER:
                id = ID_WP_RKT_LAUNCHER_SHELL;
                break;
            default:
                return item;
        }
        item = FUN_0055e994(id, 0, 0, 0);
        if (!item) {
            return item;
        }
        item->unkE34 |= 0x10;
        item->FUN_0058e6c4(owner);
        item->FUN_0058d2d8(owner, weapon, pos, dir);
    }
    return item;
}
#endif

void sItem::FUN_005608a4() {
    for (u32 i = 0; i < 30; i++) {
        if (unk40[i]) {
            sUnit::mpInstance->FUN_0060a340(unk40[i]);
            if (unk40[i]) {
                delete unk40[i];
                unk40[i] = 0;
            }
        }
    }
    for (u32 i = 0; i < 10; i++) {
        if (unkB8[i]) {
            sUnit::mpInstance->FUN_0060a340(unkB8[i]);
            if (unkB8[i]) {
                delete unkB8[i];
                unkB8[i] = 0;
            }
        }
    }
    unkE4.FUN_005601d0();
    releaseResource(unk3C);
    if (unk204.get()) {
        unk204->FUN_0025ebe8();
        unk204.reset();
    }
    unk208.deleteAll();
}

#ifdef NON_MATCHING
// The original has two branches to the next word after the call and sets the result earlier.
uWeapon* sItem::FUN_00560aa4(uCharaBase* owner, uWeapon* weapon, const MtVector3* pos, const MtVector3* dir) {
    if (!weapon) {
        return 0;
    }
    uWeapon* item;
    for (u32 i = 0; i < 30; i++) {
        item = vf2C(i);
        if (item && item->unkCount()->mValue == 0) {
            item->FUN_0058d2d8(owner, weapon, pos, dir);
            break;
        }
    }
    return item;
}
#endif

// NON_MATCHING: the original keeps the link in r0 from the start and returns what find gives through memory. 39 words
// against 40, 22 off.
#ifdef NON_MATCHING
void sItem::FUN_00560508(Unk00899590<uItem>* link) {
    if (unk1C.find(link) != unk1C.sNone) {
        unk1C.erase(link);
    }
}
#endif

uWeapon* sItem::vf2C(u32 no) {
    return unk40[no];
}

bool sItem::vf28(u32 no, uWeapon* weapon) {
    bool result = false;
    if (no < 30) {
        unk40[no] = weapon;
        result = true;
    }
    return result;
}

void sItem::vf10(MtPropertyList* list) {
}

} // namespace mercs
