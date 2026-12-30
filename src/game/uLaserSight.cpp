// The sight of a weapon.
#include "game/uLaserSight.h"
#include "game/cFightCollision.h"
#include "game/cObjectAdjust.h"
#include "game/cStageAdjust.h"
#include "game/classId.h"
#include "engine/MtGeomCapsule.h"
#include "engine/MtIntersect.h"
#include "engine/MtLine.h"
#include "engine/MtMatrix.h"
#include "engine/MtNullptr.h"
#include "engine/MtPropertyList.h"
#include "engine/MtSphere.h"
#include "engine/sCollision.h"
#include "engine/sCamera.h"
#include "engine/uCamera.h"

namespace mercs {

MT_NEW_INSTANCE(uLaserSight)

void uLaserSight::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "LaserSight", MtProperty::TYPE_PAGE_BEGIN));
    // レーザー幅
    list->FUN_002234b8(MtProperty(this, "\x83\x8c\x81[\x83U\x81[\x95\x9d", &DAT_008acfd0));
    // レーザー拡散角度
    list->FUN_002234b8(MtProperty(this, "\x83\x8c\x81[\x83U\x81[\x8ag\x8eU\x8ap\x93x", &DAT_008acfd4));
    // レーザーの届く距離
    list->FUN_002234b8(
        MtProperty(this, "\x83\x8c\x81[\x83U\x81[\x82\xcc\x93\xcd\x82\xad\x8b\x97\x97\xa3", &DAT_008acfd8));
    // 届いてなくても当たっていればドットを書く
    list->FUN_002234b8(MtProperty(this,
                                  "\x93\xcd\x82\xa2\x82\xc4\x82\xc8\x82\xad\x82\xc4\x82\xe0\x93\x96\x82\xbd\x82"
                                  "\xc1\x82\xc4\x82\xa2\x82\xea\x82\xce\x83h\x83"
                                  "b\x83g\x82\xf0\x8f\x91\x82\xad",
                                  &DAT_008acfc8));
    // ドットサイズ
    list->FUN_002234b8(MtProperty(this,
                                  "\x83h\x83"
                                  "b\x83g\x83T\x83"
                                  "C\x83Y",
                                  &DAT_008acfdc));
    // 距離に対するドットのZオフセット％
    list->FUN_002234b8(MtProperty(this,
                                  "\x8b\x97\x97\xa3\x82\xc9\x91\xce\x82\xb7\x82\xe9\x83h\x83"
                                  "b\x83g\x82\xccZ\x83I"
                                  "\x83t\x83Z\x83"
                                  "b\x83g\x81\x93",
                                  &DAT_008acfe0));
    // カラー
    list->FUN_002234b8(MtProperty(this, "\x83J\x83\x89\x81[", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    // レーザー手前カラー
    list->FUN_002234b8(MtProperty(this, "\x83\x8c\x81[\x83U\x81[\x8e\xe8\x91O\x83J\x83\x89\x81[", DAT_008db4cc,
                                  MtProperty::ATTR_ARRAY, 4));
    // レーザー奥カラー
    list->FUN_002234b8(
        MtProperty(this, "\x83\x8c\x81[\x83U\x81[\x89\x9c\x83J\x83\x89\x81[", DAT_008db4dc, MtProperty::ATTR_ARRAY, 4));
    // ドットカラー
    list->FUN_002234b8(MtProperty(this,
                                  "\x83h\x83"
                                  "b\x83g\x83J\x83\x89\x81[",
                                  DAT_008db4ec, MtProperty::ATTR_ARRAY, 4));
    list->FUN_002234b8(MtProperty(this, "UseFarColor", &DAT_008acfe8, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    uWeapon::vf10(list);
}

#ifdef NON_MATCHING
// 4 words of 58 differ: the original keeps the second part of the direction in s5, here it stays in s1.
bool uLaserSight::FUN_004f5d60(const MtVector3& target, f32 radius) {
    bool result = false;
    if (isMove()) {
        MtLine line;
        line.from = unk1020;
        MtVector3 dir = unk1040 - unk1020;
        dir *= 1.0f / dir.length();
        line.dir = dir;
        MtSphere sphere;
        sphere.set(target, radius);
        result = Unk001a0bcc::FUN_001c5324(sphere, line);
    }
    return result;
}
#endif

bool uLaserSight::FUN_004f5e48() {
    return isMove();
}

MtVector3 uLaserSight::FUN_004f5e70() {
    return unk1050;
}

MtVector3 uLaserSight::FUN_004f5ea0() {
    return unk1010;
}

void uLaserSight::FUN_004f5ed0(bool on) {
    putDraw(on);
}

void uLaserSight::FUN_004f5ee8(bool on) {
    if (isDrawOn()) {
        mAttackCollision->FUN_005ed954(on);
    } else {
        mAttackCollision->FUN_005ed954(false);
    }
    putMove(on);
}

// NON_MATCHING: the original builds the two matrices and adds up the rows with other registers, and copies the
// vector fewer times. 239 words against 220, 114 off.
#ifdef NON_MATCHING
MtVector3 uLaserSight::FUN_004f5f3c(f32 spread, f32 angle) {
    MtVector3 dir(0.0f, 0.0f, 0.0f);
    if (unk1008) {
        MtMatrix joint = unk1008->getJoint(0)->unk08;
        dir = unk1008->vfF0() - unk1008->vfF4();
        MtMatrix turn;
        rotationY(spread, turn);
        MtMatrix roll;
        rotationX(angle, roll);
        dir = transform(turn, dir);
        dir = transform(roll, dir);
        dir = rotate(dir, joint);
    }
    return dir;
}
#endif

void uLaserSight::FUN_004f78d4(uCharaBase* owner) {
    unk100C = owner;
}

void uLaserSight::FUN_004f78e0(uWeapon* weapon) {
    if ((weapon->FUN_006fc83c() & ID_CATEGORY_MASK) == ID_CATEGORY_WEAPON) {
        unk1008 = weapon;
    }
}

// NON_MATCHING: the original sets the capsule's ends through two registers more and sets up the call's
// arguments in another order. 33 words of 74 differ.
#ifdef NON_MATCHING
void uLaserSight::vf18() {
    uWeapon::vf18();
    MtVector3 from(0.0f, 0.0f, 0.0f);
    MtVector3 to(0.0f, 1.0f, 0.0f);
    MtGeomCapsule capsule;
    capsule.mCapsule.set(from, to, 1.0f);
    mAttackCollision->FUN_005ed954(true);
    mAttackCollision->FUN_005ed3a0(1, 1, &capsule, 3, 0, 0, mpParent, 0, nullptr, -2, 0, 0);
    Unk005ed758* part = mAttackCollision->FUN_005ed758(0);
    if (part) {
        part->unkF8 = unk100C ? 5 : 0x10e;
    }
    mAttackCollision->FUN_005ed954(false);
    unk1078 = nullptr;
    unk107C = false;
    unk107D = false;
}
#endif

// NON_MATCHING: the original measures the beam from registers where this goes through memory, and puts the two
// ways of making the direction a unit vector in another order. 288 words against 267.
#ifdef NON_MATCHING
void uLaserSight::vf24() {
    uWeapon::vf24();
    if (mAttackCollision->unk18) {
        unk1068 = DAT_008edab0;
        Unk005ed758* part = mAttackCollision->FUN_005ed758(0);
        if (part && part->FUN_005e5688(0)) {
            unk1040 = part->FUN_005e56c0(0);
            unk1060 = (unk1040 - unk1020).length();
            part->FUN_005e592c();
            const uCamera* camera = DAT_008be7a8->getViewport(0).mpCamera;
            if (camera) {
                unk1068 = camera->getTargetPos() - camera->getCameraPos();
                if (camera->getCameraPos() != camera->getTargetPos()) {
                    unk1068 *= 1.0f / unk1068.length();
                } else {
                    unk1068 = unk1068.getNormalized();
                }
            }
        }
    }
    if (unk1078 && !(unk1078->mBeFlag == 2 || unk1078->mBeFlag == 1)) {
        unk1078 = nullptr;
    }
    if (mpParent) {
        uCoord* owner = mpParent->mpParent;
        if (owner != unk1078) {
            unk1078 = owner;
            u32 id = owner->getDTI()->mID;
            unk107C = isPlayerId(id) || isEnemyId(id);
            if (!unk107C) {
                unk107D = false;
                return;
            }
            uCharaBase* chara = static_cast<uCharaBase*>(unk1078);
            if (isPlayerId(chara->FUN_006fc83c())) {
                unk107D = chara->unkCC0 == 1;
            }
        }
        if (unk107C) {
            uCharaBase* chara = static_cast<uCharaBase*>(unk1078);
            if (chara->unkCE8) {
                unk1010 += chara->mObjectAdj->getUnk48() + chara->mStageAdj->getUnk30();
                unk1020 += chara->mObjectAdj->getUnk48() + chara->mStageAdj->getUnk30();
                unk1030 += chara->mObjectAdj->getUnk48() + chara->mStageAdj->getUnk30();
                unk1040 += chara->mObjectAdj->getUnk48() + chara->mStageAdj->getUnk30();
            }
        }
    }
}
#endif

// NON_MATCHING: the original reaches the strength from the start of the sight's values, so they are defined in
// its file; here they are only declared. It also sets up the ray cast's last argument earlier. 4 words of 90
// differ.
#ifdef NON_MATCHING
void uLaserSight::vf8C() {
    FUN_004f5198();
    if (mAttackCollision->unk18) {
        MtVector3 hitPos;
        if (FUN_005f0910(sCollision::getInstance(), unk1020, unk1040, &hitPos, 1, nullptr, 12,
                         sCollision::ATTRIBUTE_BITS)) {
            unk1040 = hitPos;
            unk1060 = (unk1040 - unk1020).length();
        }
        Unk005ed758* part = mAttackCollision->FUN_005ed758(0);
        if (part) {
            part->unk98 = unk1030;
            part->unkA8 = unk1040;
            part->unkC0 = DAT_008acfe4;
            if (unk1008) {
                part->unk90 = unk1008;
            } else if (unk100C) {
                part->unk90 = unk100C;
            }
        }
    }
    uWeapon::vf8C();
}
#endif

uLaserSight::uLaserSight()
    : unk1008(nullptr), unk100C(nullptr), unk1010(DAT_008edab0), unk1020(DAT_008edab0), unk1030(DAT_008edab0),
      unk1040(DAT_008edab0), unk1050(DAT_008edab0), unk1060(0.0f), unk1068(DAT_008edab0) {
    mDrawMode = 1;
}

} // namespace mercs
