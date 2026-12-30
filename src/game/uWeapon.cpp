// The weapons.
#include "game/uWeapon.h"
#include "engine/MtGeomSphere.h"
#include "engine/sCollision.h"
#include "game/cAttackParam.h"
#include "game/cHitInfoPool.h"
#include "game/classId.h"
#include "game/cFightCollision.h"
#include "game/sNetworkManage.h"
#include "game/uBioSoundMotionSe.h"
#include "game/cCharaEffect.h"
#include "game/cSkipModel.h"
#include "game/uPlayer.h"

extern f32 DAT_008acff8; // the square of the distance beyond which a mine counts as far
extern u32 DAT_008ad000;

namespace mercs {

MT_NEW_INSTANCE(uWeapon)

uWeapon::uWeapon()
    : unkE30(0), unkE34(0), unkE38(0), unkE39(0), unkE3C(0.0f), unkE40(DAT_008edab0), unkE50(0.0f), unkE54(0),
      unkE58(0), unkE5C(1), unkE5D(0), unkE60(0.0f), unkEA8(0.0f), unkEAC(0), unkEB0(), unkEF8(DAT_008edb20), unkF08(0),
      unkF0C(0), unkF10(DAT_008edb80), unkF98(0), unkF9C(0), unkFA0(0), unkFA4(0), unkFA8(DAT_008edab0),
      unkFB8(DAT_008edab0), unkFC8(DAT_008edb80) {
    mSkipModel->reset();
    mDrawMode |= 8;
    FUN_0063b1fc(1);
}

uWeapon::~uWeapon() {
    unkF94.reset();
}

MT_NEW_INSTANCE(uWeapon::cNetSyncData::cExplodeSyncData)

MT_NEW_INSTANCE(uWeapon::cNetSyncData::cShootDownSyncData)

#ifdef NON_MATCHING
// The original copies the position through a register that holds its address in the call, ours through one that holds
// its address in the weapon.
void uWeapon::cNetSyncData::FUN_0058b208(cExplodeSyncData* call, u32 arg) {
    if (mpWeapon) {
        mpWeapon->setPos(call->mPos);
        mpWeapon->FUN_005937b8(DAT_008edab0, 1);
    }
}
#endif

#ifdef NON_MATCHING
// 3 words of 34 differ: the offsets into the file's constant table, which in the original holds more ahead of what this
// reads. cShootDownSyncData's vf10 (0x58b5d0) does the same.
void uWeapon::cNetSyncData::cExplodeSyncData::vf10(MtPropertyList* list) {
    cRemoteCall::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mPos", &mPos, MtProperty::ATTR_READ_ONLY));
}
#endif

void uWeapon::cNetSyncData::FUN_0058b3ec(cShootDownSyncData* call, u32 arg) {
    if (mpWeapon) {
        cCharaEffect::Handle effect;
        mpWeapon->setPos(call->mPos);
        mpWeapon->FUN_0058e7c4();
        mpWeapon->vf3C();
    }
}

#ifdef NON_MATCHING
// The original loads a taker's member pointer only once the class matches, and holds the true it returns in a register
// from before the first comparison.
bool uWeapon::cNetSyncData::vf28(cRemoteCall* call, u32 arg1, u32 arg2) {
    if (arg1) {
        if (takeCall(call, &cNetSyncData::FUN_0058b208, arg2)) {
            return true;
        }
        if (takeCall(call, &cNetSyncData::FUN_0058b3ec, arg2)) {
            return true;
        }
    }
    if (cRemoteProcedure::vf28(call, arg1, arg2)) {
        return true;
    }
    return vf20(call, arg1, arg2);
}
#endif

uWeapon::cNetSyncData::~cNetSyncData() {
}

void uWeapon::vf2C(cDraw* context) {
    uItem::vf2C(context);
}

#ifdef NON_MATCHING
// Takes the player and unkCC0 of what it is attached to.
// The original reads the player's number through a getter that the linker put inline. With one, 3 words of 28 still
// differ, where the table is read for vfAC; without, as here, 34 do.
void uWeapon::vf88() {
    uCharaBase::vf88();
    uCharaBase* parent = static_cast<uCharaBase*>(mpParent);
    if (parent) {
        if (mNetOriginalHostPlayerSerialID != parent->mNetOriginalHostPlayerSerialID) {
            mNetOriginalHostPlayerSerialID = parent->mNetOriginalHostPlayerSerialID;
        }
        if (unkCC0 != parent->unkCC0) {
            vfAC(parent->unkCC0);
        }
    }
}
#endif

// The names are Shift-JIS, like the rest of the executable's text.
// 23 words of 236 differ: the offsets into the file's constant table, which in the original has one more word at its
// start and holds what other functions of the file use, and where one register is cleared.
#ifdef NON_MATCHING
void uWeapon::vf10(MtPropertyList* list) {
    if (vfC4()) {
        list->FUN_002234b8(MtProperty(this, "Weapon", MtProperty::TYPE_PAGE_BEGIN));
        f32* speed = &vfC4()->unk00;
        list->FUN_002234b8(MtProperty(this,
                                      "\x92"
                                      "e\x91\xAC",
                                      speed)); // 弾速
        f32* radius = &vfC4()->unk04;
        list->FUN_002234b8(MtProperty(this,
                                      "\x93\x96\x82\xBD\x82\xE8\x94\xBC\x8C"
                                      "a",
                                      radius)); // 当たり半径
        f32* life = &vfC4()->unk08;
        list->FUN_002234b8(MtProperty(this, "\x90\xB6\x91\xB6\x8E\x9E\x8A\xD4", life)); // 生存時間
        f32* rate = &vfC4()->unk0C;
        // モーション再生速度
        list->FUN_002234b8(MtProperty(this, "\x83\x82\x81[\x83V\x83\x87\x83\x93\x8D\xC4\x90\xB6\x91\xAC\x93x", rate));
        u32* flags = &vfC4()->unk10;
        list->FUN_002234b8(MtProperty(this, "\x83t\x83\x89\x83O", flags, MtProperty::ATTR_READ_ONLY)); // フラグ
        list->FUN_002234b8(MtProperty(this, "maxBound", &DAT_008ad000));
        list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
        list->FUN_002234b8(MtProperty(this, "mpEventCollision", reinterpret_cast<MtObject**>(&unkF94)));
    }
    uItem::vf10(list);
}
#endif

// Takes an rEventCollision for itself; other resources go to uCharaBase.
// 13 words of 66 differ: the class check keeps the registration and the running program's in each other's register,
// and the last call's two arguments are moved in the other order.
#ifdef NON_MATCHING
bool uWeapon::vf74(cResource* resource, u32 no) {
    if (isA<rEventCollision>(resource)) {
        unkF94.reset(new (16) cEventCollision);
        unkF94->FUN_005e9fd8(static_cast<rEventCollision*>(resource), this);
        return true;
    }
    return uCharaBase::vf74(resource, no);
}
#endif

// Whether a class is one of the shells a launcher fires. The name is ours.
inline bool unkIsLauncherShell(u32 no) {
    switch (no) {
        case ID_WP_GND_LAUNCHER_EXP_SHELL:
        case ID_WP_GND_LAUNCHER_FLH_SHELL:
        case ID_WP_GND_LAUNCHER_ELE_SHELL:
        case ID_WP_RKT_LAUNCHER_SHELL:
            return true;
    }
    return false;
}

// Whether a class is one of the rockets that enemies probably fire. The name is ours.
inline bool unkIsEnemyRocket(u32 no) {
    switch (no) {
        case ID_WP_ROCKET_EM:
        case ID_WP_ROCKET_EM2:
            return true;
    }
    return false;
}

// Either of the two, for an ID without its second and third digits. The name is ours.
inline bool unkIsShellId(u32 id) {
    u32 no = id & ID_CLASS_MASK;
    return unkIsLauncherShell(no) || unkIsEnemyRocket(no);
}

// What vf90 does before uCharaBase's: the timer at unkF60.
void uWeapon::FUN_0058f434() {
    if (unkE34 & 0x10) {
        bool done = false;
        if (unkF60.FUN_005e5334()) {
            unkF60.FUN_005f2234();
            done = true;
        }
        if (unkE34 & 0x10000) {
            if (unkIsShellId(FUN_006fc83c())) {
                mCharaEffect->FUN_005c4e58(0, -1, &unkF80);
            }
            unkE34 &= ~0x10000;
        }
        if (unkE38 && done) {
            FUN_0058f2c4();
            u32 id = FUN_006fc83c();
            if (unkIsShellId(id)) {
                unkE34 |= 0x10000;
            } else if (id == ID_WP_MINE) {
                mCharaEffect->FUN_005c4e58(1, -1, &unkF80);
                FUN_0058bb84(1, -1);
            }
            unkE38 = 0;
        }
    }
}

s32 uWeapon::FUN_0058b810() {
    f32 num = 0.0f;
    if (unkD54) {
        num = unkD54->getValue(0);
        uCoord* parent = mpParent;
        if (parent && isPlayerId(parent->getDTI()->mID)) {
            num = static_cast<uPlayer*>(parent)->mSkillManager->FUN_005a9a64(FUN_006fc83c(), num);
        }
    }
    return static_cast<s32>(num);
}

void uWeapon::FUN_0058b8b8(u32 no) {
    MtVector3 pos(DAT_008edab0);
    uCoord* parent = mpParent;
    if (!parent) {
        return;
    }
    if (sNetworkManage::getInstance()->FUN_005e37fc()) {
        uPlayer* player = sNetworkManage::getInstance()->FUN_005e3894(sNetworkManage::getInstance()->FUN_005e2e24());
        if (player && player != parent) {
            pos = parent->getPos();
            switch (no) {
                case 0:
                    no = 3;
                    break;
                case 1:
                    no = 4;
                    break;
                case 2:
                    no = 5;
                    break;
            }
            s32 id = vf108(no);
            if (id != -1) {
                mMotionSe->FUN_005ace84(id, pos);
            }
            return;
        }
    }
    switch (no) {
        case 3:
            no = 0;
            break;
        case 4:
            no = 1;
            break;
        case 5:
            no = 2;
            break;
    }
    s32 id = vf108(no);
    if (id != -1) {
        mMotionSe->FUN_005acddc(id);
    }
}

void uWeapon::FUN_0058bb84(u32 type, s32 arg2) {
    if (FUN_006fc83c() != ID_WP_MINE) {
        return;
    }
    u32 base = 0;
    bool other = false;
    uCharaBase* player = 0;
    if (arg2 != -1 && (arg2 & 0x8000)) {
        other = true;
    }
    if (sNetworkManage::getInstance()->FUN_005e37fc()) {
        player = sNetworkManage::getInstance()->FUN_005e3894(sNetworkManage::getInstance()->FUN_005e2e24());
        if (player && unkF98 != player) {
            base = 100;
        }
    } else if (unkF98) {
        player = unkF98;
    }
    const MtVector3& pos = mPos;
    s32 id;
    if (type == 0) {
        if (other) {
            id = base + 2;
        } else {
            id = base;
            if (player && (pos - player->getPos()).lengthSq() > DAT_008acff8) {
                id = base + 1;
            }
        }
    } else if (type == 1) {
        id = base + 3;
    } else if (type == 2) {
        id = other ? base + 5 : base + 4;
    } else {
        return;
    }
    if (id != -1) {
        mMotionSe->FUN_005ace84(id, pos);
    }
}

void uWeapon::FUN_0058ccbc(u32 type, s32 arg2) {
    u32 no = FUN_006fc83c();
    if (no != ID_WP_DYNAMITE && no != ID_WP_DYNAMITE2) {
        return;
    }
    bool other = false;
    uCharaBase* player = 0;
    if (arg2 != -1 && (arg2 & 0x8000)) {
        other = true;
    }
    if (sNetworkManage::getInstance()->FUN_005e37fc()) {
        player = sNetworkManage::getInstance()->FUN_005e3894(sNetworkManage::getInstance()->FUN_005e2e24());
    } else if (unkF98) {
        player = unkF98;
    }
    const MtVector3& pos = mPos;
    s32 id;
    if (type == 0) {
        if (other) {
            id = 22;
        } else {
            id = 2;
            if (player && (pos - player->getPos()).lengthSq() > DAT_008acff8) {
                id = 9;
            }
        }
        mMotionSe->FUN_005ad1fc();
    } else if (type == 1) {
        if (unkE58 > 2) {
            return;
        }
        id = 4;
    } else if (type == 2) {
        id = 8;
    } else {
        return;
    }
    if (id != -1) {
        mMotionSe->FUN_005ace84(id, pos);
    }
}

void uWeapon::FUN_0058f15c(uCharaBase* owner, uWeapon* weapon, const MtVector3& pos, const MtVector3& dir,
                           const MtMatrix& matrix) {
    u32 no = FUN_006fc83c();
    switch (no & ID_CLASS_MASK) {
        case ID_WP_ARCHERY_ARROW:
        case ID_WP_ARROW:
        case ID_WP_ARROW2:
            unkF9C = 2;
            break;
        default:
            unkF9C = getIdKind(no) == ID_WP_GND_HAND && no != ID_WP_MINE ? 3 : 1;
            break;
    }
    unkFA0 = owner;
    unkFA4 = weapon;
    unkFA8 = pos;
    unkFB8 = dir;
    unkFC8 = matrix;
}

void uWeapon::vf90() {
    FUN_0058f434();
    uCharaBase::vf90();
}

void uWeapon::FUN_0058cb18(f32 frame) {
    if (frame == 0.0f) {
        frame = vfFC();
    }
    unkF50.FUN_005f22a8(frame, true);
    unkF50.FUN_005f22c8(true);
}

void uWeapon::FUN_0058cb60() {
    if (isWeaponId(FUN_006fc83c())) {
        setPos(vfE0());
        FUN_00639878(vfE4());
    }
}

void uWeapon::FUN_0058ce08(u32 type, s32 arg2) {
    u32 no = FUN_006fc83c();
    if (!unkIsShellId(no)) {
        return;
    }
    bool other = false;
    bool rocket = false;
    uCharaBase* player = 0;
    if (getIdKind(no) == ID_WP_RKT_LAUNCHER || no == ID_WP_ROCKET_EM || no == ID_WP_ROCKET_EM2) {
        rocket = true;
    }
    if (arg2 != -1 && (arg2 & 0x8000)) {
        other = true;
    }
    if (sNetworkManage::getInstance()->FUN_005e37fc()) {
        player = sNetworkManage::getInstance()->FUN_005e3894(sNetworkManage::getInstance()->FUN_005e2e24());
    } else if (unkF98) {
        player = unkF98;
    }
    const MtVector3& pos = mPos;
    s32 id;
    if (type == 0) {
        if (other) {
            id = rocket ? 101 : 102;
        } else {
            id = 100;
            if (!rocket && player && (pos - player->getPos()).lengthSq() > DAT_008acff8) {
                id = 101;
            }
        }
    } else if (type == 1) {
        id = rocket ? 103 : 104;
    } else if (type == 2) {
        id = rocket ? 104 : 105;
    } else {
        return;
    }
    if (id != -1) {
        mMotionSe->FUN_005ace84(id, pos);
    }
}

// Whether the motion has a form of its own for the holders FUN_0070dd3c picks out. The name is ours.
inline bool uWeapon::unkHasOwnForm(u32 motion) {
    switch (motion) {
        case 0:
            if (vfD8() & 1) {
                return true;
            }
            break;
        case 2:
            if (vfD8() & 2) {
                return true;
            }
            break;
        case 4:
            if (vfD8() & 4) {
                return true;
            }
            break;
    }
    return false;
}

// Probably sets a motion, the one that the weapon's kind and its holder call for.
void uWeapon::FUN_0058c74c(u32 motion, u32 attr, f32 interp, f32 frame, f32 speed) {
    if (!isWeaponId(FUN_006fc83c())) {
        return;
    }
    u32 asked = motion;
    u32 offset = 0;
    if (getIdKind(FUN_006fc83c()) == ID_WP_KNF_JILL) {
        if (mpParent && isPlayerId(mpParent->getDTI()->mID)) {
            motion = (mpParent->getDTI()->mID >> 4) & 0xf;
        }
    } else if (FUN_006fc83c() == ID_WP_ARCHERY) {
        switch (motion) {
            case 0:
                motion = 30;
                break;
            case 2:
                motion = 33;
                break;
            case 6:
                motion = 31;
                break;
            case 7:
                motion = 32;
                break;
        }
        uCoord* parent = mpParent;
        if (parent && isPlayerId(parent->getDTI()->mID)) {
            uCharaBase* holder = static_cast<uCharaBase*>(parent);
            if (motion == 33 && holder->FUN_0070dd3c() == 1) {
                offset = 10;
            }
        }
    } else {
        uCoord* parent = mpParent;
        if (motion == 6 || motion == 7) {
            motion = 0;
        }
        if (parent && isPlayerId(parent->getDTI()->mID) && static_cast<uCharaBase*>(parent)->FUN_0070dd3c() == 1) {
            if (unkHasOwnForm(motion)) {
                offset = 10;
            }
        }
    }
    if ((unkE30 & 0x220) && unkD48.mValue == 0) {
        motion++;
    }
    if (mBlendNum) {
        u32 id = FUN_006fc83c();
        u32 kind = getIdKind(id);
        if (kind == ID_WP_HDG_M92F || kind == ID_WP_MGN_M29 || kind == ID_WP_MHG_MP5 ||
            kind == ID_WP_GND_LAUNCHER_EXP || kind == ID_WP_RKT_LAUNCHER || id == ID_WP_SHG_M37) {
            attr |= 0xa1;
        }
        vf64(motion + offset, attr, interp, frame, speed);
    }
    if (getIdKind(FUN_006fc83c()) != ID_WP_GND_HAND) {
        if (motion == 2 || motion == 3 || motion == 33) {
            FUN_0058b8b8(1);
            if (getIdKind(FUN_006fc83c()) == ID_WP_MHG_MP5 && unkD48.mValue == 0) {
                FUN_0058b8b8(2);
            }
        } else if (asked == 7) {
            u32 kind = getIdKind(FUN_006fc83c());
            if (kind == ID_WP_RLF_S75 || kind == ID_WP_RKT_LAUNCHER) {
                FUN_0058b8b8(2);
            }
        }
    }
    if (getIdKind(FUN_006fc83c()) == ID_WP_MHG_MP5) {
        unkF88.FUN_005c6668();
        if (motion == 2) {
            mCharaEffect->FUN_005c4e58(1, -1, &unkF88);
        }
    }
}

void uWeapon::FUN_0058cfb0() {
    if (!mAttackCollision->unk18) {
        return;
    }
    if (unkE34 & 0x200) {
        FUN_005937b8(-unkE40, 0);
    }
    if (unkIsLauncherShell(FUN_006fc83c() & ID_CLASS_MASK) || unkIsEnemyRocket(FUN_006fc83c() & ID_CLASS_MASK)) {
        FUN_0058ce08(2, -1);
    }
    if (FUN_006fc83c() == ID_WP_ARROW || FUN_006fc83c() == ID_WP_ARROW2) {
        mMotionSe->FUN_005ad1fc();
        mMotionSe->FUN_005acddc(7);
    }
    unkF80.FUN_005c6668();
    mAttackCollision->FUN_005ed954(false);
    unkE39 = 0;
    unkE3C = 0.0f;
    unkE40 = DAT_008edab0;
    putMove(false);
    putDraw(false);
    if (unkIsShot(FUN_006fc83c() & ID_CLASS_MASK) || unkIsEnemyShot(FUN_006fc83c() & ID_CLASS_MASK)) {
        unkD48.mValue = 0;
    }
    if (FUN_006fc83c() == ID_WP_ARCHERY_ARROW) {
        vf3C();
    }
    if (FUN_006fc83c() == ID_WP_SCYTHE) {
        vf3C();
    }
    if (FUN_006fc83c() == ID_WP_ARROW || FUN_006fc83c() == ID_WP_ARROW2) {
        vf3C();
    }
}

// NON_MATCHING: the original calls no destructor for the sphere, and keeps 0 in a saved register while it passes the
// last arguments. 66 words against 64, 44 off.
#ifdef NON_MATCHING
void uWeapon::FUN_0058e6c4(uCharaBase* owner) {
    if ((unkE34 & 0x10) && mAttackCollision->unk10 <= 0) {
        MtVector3 center(0.0f, 0.0f, 0.0f);
        MtSphere bounds;
        bounds.set(center, vfCC());
        MtGeomSphere sphere;
        sphere.mSphere = bounds;
        mAttackCollision->FUN_005ed954(true);
        mAttackCollision->FUN_005ed3a0(1, 3, &sphere, 1, 0, 0, this, 0, owner, -1, 0, 0);
        mAttackCollision->FUN_005ed954(false);
    }
}
#endif

void uWeapon::FUN_0058e7c4() {
    cCharaEffect::Handle effect;
    MtMatrix matrix;
    u32 no = FUN_006fc83c();
    if (no == ID_WP_BOTTLE) {
        mCharaEffect->FUN_005c4e58(0, -1, &effect);
        matrix = getJoint(0)->unk08;
    } else if (no == ID_WP_AXE || no == ID_WP_SCYTHE) {
        mCharaEffect->FUN_005c643c(13, -1, &effect);
        translation(getPos(), matrix);
    }
    effect.FUN_005c6694(matrix);
}

// NON_MATCHING: the original keeps the constant 1 and this + 0xe00 in saved registers from the start, and
// stores unkE39 with that register. 170 words against 170, 13 off.
#ifdef NON_MATCHING
inline bool isHandGrenade(u32 id) {
    switch (id) {
        case ID_WP_GND_HAND:
        case ID_WP_GND_FLASH:
        case ID_WP_GND_HAND_EM:
        case ID_WP_GND_FLASH_EM:
            return true;
    }
    return false;
}

void uWeapon::FUN_0058e958() {
    if (unkE34 & 0x10) {
        if (mAttackCollision->unk10 > 0) {
            Unk005ed758* hit = mAttackCollision->FUN_005ed758(0);
            if (hit && !unkE39 && hit->unkE9 == 1) {
                unkE39 = 1;
            }
        }
        if (mAttackCollision->unk10 > 0) {
            Unk005ed758* hit = mAttackCollision->FUN_005ed758(0);
            if (hit && unkE39 == 1 && hit->unkE9 == 0) {
                const MtVector3& pos = getPos();
                if (FUN_006fc83c() == ID_WP_ARCHERY_ARROW) {
                    mMotionSe->FUN_005ace84(100, pos);
                }
                if (FUN_006fc83c() == ID_WP_ARROW || FUN_006fc83c() == ID_WP_ARROW2) {
                    mMotionSe->FUN_005ad1fc();
                    mMotionSe->FUN_005ace84(2, pos);
                    mMotionSe->FUN_005acddc(7);
                }
                if (FUN_006fc83c() != ID_WP_AXE && FUN_006fc83c() != ID_WP_BOTTLE) {
                    FUN_0058cfb0();
                }
            }
            if (unkE34 & 0x200) {
                if (!isHandGrenade(FUN_006fc83c()) && hit) {
                    if (hit->FUN_005e5688(0)) {
                        FUN_005937b8(DAT_008edab0, 0);
                    }
                }
            }
        }
        if (unkE34 & 4) {
            f32 length = unkE40.length();
            if (unkE3C == 0.0f) {
                FUN_0058cfb0();
            } else if (unkE3C < length) {
                unkE40 *= 1.0f / unkE40.length() * unkE3C;
                unkE3C = 0.0f;
            } else {
                unkE3C -= length;
            }
        }
        FUN_004ef5b8(unkE40 * getDeltaTime());
    }
}
#endif

void uWeapon::FUN_0058ed20(u32 type, s32 arg2) {
    u32 no = FUN_006fc83c();
    if (no != ID_WP_GND_HAND && no != ID_WP_GND_FLASH && no != ID_WP_GND_HAND_EM && no != ID_WP_GND_FLASH_EM &&
        no != ID_WP_GND_HAND_EM_GG) {
        return;
    }
    u32 base = 0;
    bool other = false;
    uCharaBase* player = 0;
    if (arg2 != -1 && (arg2 & 0x8000)) {
        other = true;
    }
    if (sNetworkManage::getInstance()->FUN_005e37fc()) {
        player = sNetworkManage::getInstance()->FUN_005e3894(sNetworkManage::getInstance()->FUN_005e2e24());
        if (player && unkF98 != player) {
            base = 100;
        }
    } else if (unkF98) {
        player = unkF98;
    }
    const MtVector3& pos = mPos;
    s32 id;
    if (type == 0) {
        if (other) {
            id = base + 2;
        } else {
            id = base;
            if (player && (pos - player->getPos()).lengthSq() > DAT_008acff8) {
                id = base + 1;
            }
        }
    } else if (type == 1) {
        id = MtMin(2u, unkE58) + base;
        id = other ? id + 7 : id + 4;
    } else {
        return;
    }
    if (id != -1) {
        mMotionSe->FUN_005ace84(id, pos);
    }
}

// NON_MATCHING: the original scales the direction into unkE40 without a copy on the stack, keeps 1 in a saved
// register from the start and calls the last function as a tail call. 144 words against 140, 66 off.
#ifdef NON_MATCHING
void uWeapon::FUN_0058ee88(uCharaBase* owner, const MtVector3* pos, const MtVector3* dir, u32 attackNo) {
    if (!(unkE34 & 0x10) || !owner) {
        return;
    }
    FUN_005911e0(owner, 0, pos, dir);
    unkE34 |= 4;
    unkF08 = owner;
    unkD48.mValue = 1;
    mPos = *pos;
    FUN_00639878(DAT_008edab0);
    unkE40 = *dir * 3000.0f;
    Unk005ed758* hit = mAttackCollision->FUN_005ed758(0);
    if (hit) {
        rAttackParam::AttackParam* attack = owner->mAttackParam->FUN_005ad4e4(attackNo);
        if (attack) {
            hit->unkEC = owner;
            hit->FUN_005e5a20(attack);
            hit->unkC0 = 1.0f;
            hit->unk2CC = 0.5f;
            hit->unkE9 = 0;
        }
    }
    unkE38 = 1;
    unkEAC = 0;
    unkE3C = 10000.0f;
    if (FUN_005f0910(sCollision::getInstance(), *pos, *pos + *dir * unkE3C, &unkEF8, 1, &unkEB0, 12,
                     sCollision::ATTRIBUTE_BITS)) {
        unkE3C = (unkEF8 - *pos).length();
        unkEAC = 1;
    }
    putMove(true);
    putDraw(true);
    unkF98 = owner;
    mHitInfoPool->FUN_00498db0();
}
#endif

f32 uWeapon::vfC8() {
    if (!vfC4()) {
        return 0.0f;
    }
    return vfC4()->unk00;
}

f32 uWeapon::vfCC() {
    if (!vfC4()) {
        return 0.0f;
    }
    return vfC4()->unk04;
}

f32 uWeapon::vfD0() {
    if (!vfC4()) {
        return 0.0f;
    }
    return vfC4()->unk08;
}

f32 uWeapon::vfD4() {
    if (!vfC4()) {
        return 1.0f;
    }
    return vfC4()->unk0C;
}

u32 uWeapon::vfD8() {
    return vfC4() ? vfC4()->unk10 : 0;
}

cCameraControlInfo* uWeapon::vfDC() {
    UnkC4* with = vfC4();
    cCameraControlInfo* info = 0;
    if (with) {
        info = &vfC4()->unk88;
    }
    return info;
}

MtVector3 uWeapon::vfE0() {
    return !vfC4() ? MtVector3(0.0f, 0.0f, 0.0f) : vfC4()->unk18 * 10.0f;
}

#ifdef NON_MATCHING
// The original makes the default vector with the zero that it also puts in the padding, and returns it on a path of
// its own. 9 words of 34 differ.
MtVector3 uWeapon::vfE4() {
    if (!vfC4()) {
        return MtVector3(0.0f, 0.0f, 0.0f);
    }
    return vfC4()->unk28;
}
#endif

#ifdef NON_MATCHING
// The original stores the first of the three ones before it copies the register, which reorders them. 11 words
// differ, of 34 in the original and 36 here.
MtVector3 uWeapon::vfE8() {
    if (!vfC4()) {
        return MtVector3(1.0f, 1.0f, 1.0f);
    }
    return vfC4()->unk38;
}
#endif

MtVector3 uWeapon::vfEC() {
    return !vfC4() ? MtVector3(0.0f, 0.0f, 0.0f) : vfC4()->unk48 * 10.0f;
}

MtVector3 uWeapon::vfF0() {
    return !vfC4() ? MtVector3(0.0f, 0.0f, 0.0f) : vfC4()->unk58 * 10.0f;
}

MtVector3 uWeapon::vfF4() {
    return !vfC4() ? MtVector3(0.0f, 0.0f, 0.0f) : vfC4()->unk68 * 10.0f;
}

MtVector3 uWeapon::vfF8() {
    return !vfC4() ? MtVector3(0.0f, 0.0f, 0.0f) : vfC4()->unk78 * 10.0f;
}

} // namespace mercs
