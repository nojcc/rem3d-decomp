#include "game/uPlayer.h"

#include "engine/Unk001c4810.h"
#include "engine/MtMath.h"
#include "engine/sMain.h"
#include "engine/Unk0066de50.h"
#include "engine/sPad.h"
#include "game/FrameTime.h"
#include "game/PlayerActionState.h"
#include "game/Unk004e6120.h"
#include "game/Unk0089211c.h"
#include "game/Unk005f205c.h"
#include "game/cAttackParam.h"
#include "game/cMotionBlendProc.h"
#include "game/cDyingControl.h"
#include "game/cFightCollision.h"
#include "game/cGameFlags.h"
#include "game/classId.h"
#include "game/sAchievement.h"
#include "game/sActionCommand.h"
#include "game/sGameCamera.h"
#include "game/sGameEffect.h"
#include "game/sIDCockpit.h"
#include "game/sNetworkManage.h"
#include "game/sPlayer.h"
#include "game/sSoundManager.h"
#include "game/uBioSoundMotionSe.h"
#include "game/uCameraManage.h"
#include "game/uCnsWaistControl.h"
#include "game/uItem.h"
#include "game/sItem.h"
#include "game/sMakeNoiseManager.h"
#include "game/uLaserSight.h"
#include "game/uWeapon.h"
#include "game/uWpShotGun.h"
#include "game/weaponKinds.h"

extern template class MtSingleton<mercs::sAchievement>;
extern template class MtSingleton<mercs::sActionCommand>;
extern template class MtSingleton<mercs::sGameEffect>;
extern template class MtSingleton<mercs::sIDCockpit>;
extern template class MtSingleton<mercs::Unk008d5820>;
extern template class MtSingleton<mercs::sNetworkManage>;
extern template class MtSingleton<mercs::sPlayer>;
extern template class MtSingleton<mercs::sSoundManager>;

extern const char DAT_00815ab8[]; // the path of this file, for the checks
extern const u32 DAT_00812518;    // probably the buttons of an action command

#ifdef NON_MATCHING
// Probably the angles that the pellets of a shot spread by, in degrees: the least and the most off the line, then
// round it from the pellet's place in the ring.
extern const s32 DAT_00815094;
extern const s32 DAT_00815098;
extern const s32 DAT_0081509c;
extern const s32 DAT_008150a0;
#endif

namespace mercs {

extern template class Unk00899720<sItem>;
extern template class Unk00899720<sMakeNoiseManager>;

extern const f32 DAT_008b47f0[]; // probably an offset

MtObject* uPlayer::MyDTI::newInstance() const {
    return 0;
}

uPlayer::uPlayer()
    : mActiveStatus(0), unkD49(0), mLowerStatus(0), mUpperStatus(0), mRotateStatus(0), mInvincibleCount(0),
      mUpperStateManager(1), unkDE0(0), unkE78(0), unkEA0(0), unkF3C(0), unkF40(0.0f), unkF44(-1), unkF48(0), unkF49(0),
      unkF4A(0), unkF4B(0), unkF50(0.0f) {
    unkE58.reset(new (16) cNeckControl);
    unkECC.reset(new (16) cActionCommand);
    mItemPack.reset(new (16) cBioItemPack);
    mWaistControl[0].reset(new (16) uCnsWaistControl);
    mWaistControl[1].reset(new (16) uCnsWaistControl);
    mSkillManager.reset(new (16) cSkillManager(this));
    mDyingControl.reset(new (16) cDyingControl);
    if (!mDyingControl.get()) {
        FUN_005f205c(DAT_00815ab8, 376, "mDyingControl.get() != nullptr");
    }
    mLightGroup = 0x2002;
    unkD34.mpObject = this;
    sPlayer::getInstance()->FUN_0057303c(&unkD34);
    mMoveAnalog = DAT_008be5b0;
    mRotateAnalog = DAT_008be5b0;
    mAimAnalog = DAT_008be5b0;
    mIsRun_Net = false;
    mIsAim_Net = false;
    mWaistRotate = DAT_008be5b0;
    unkE50 = DAT_008be5b0;
    mActiveWaistControlIndex = 0;
    unkEA8 = DAT_008edab0;
    unkEB8 = DAT_008edab0;
    unkED8 = 0;
    unkEE0 = DAT_008edab0;
    unkEF0 = 0.0f;
    unkEF4 = 0;
}

void uPlayer::FUN_005879c8(u32 num) {
}

u32 uPlayer::FUN_005879a0() {
    return 2;
}

uCnsWaistControl* uPlayer::FUN_005884d8(u32 no) {
    return mWaistControl[no].get();
}

void uPlayer::FUN_005884e4(u32 num) {
}

void uPlayer::FUN_005884e8(uCnsWaistControl* control, u32 no) {
}

rCnsWaistControl* uPlayer::FUN_00588520(u32 no) {
    return mWaistParams[no].mp;
}

uCnsWaistControl* uPlayer::FUN_0058911c() {
    return mWaistControl[mActiveWaistControlIndex].get();
}

u32 uPlayer::FUN_0058912c() {
    return 4;
}

void uPlayer::FUN_00589134(uCnsWaistControl* control) {
}

void uPlayer::FUN_00589138(u32 num) {
}

void uPlayer::vf28() {
    uCharaBase::vf28();
}

void uPlayer::vf2C(cDraw* context) {
    uCharaBase::vf2C(context);
}

MT_NEW_INSTANCE(cPlayerDyingSyncData)
MT_NEW_INSTANCE(cPlayerForceReloadSyncData)
MT_NEW_INSTANCE(cPlayerRecoverySyncData)

void cPlayerForceReloadSyncData::vf10(MtPropertyList* list) {
    cRemoteCall::vf10(list);
}

Unk0089211c::Unk0089211c(uPlayer* player, u32 id) : mpPlayer(player) {
    FUN_0025eb64(id, MtString(""));
}

void Unk0089211c::FUN_00582148(u16 value) {
    if (mpPlayer && sNetworkManage::getInstance()->FUN_005e37fc()) {
        cPlayerRecoverySyncData data;
        data.unk08 = value;
        FUN_0025e3c0(unk2C, data, 16);
    }
}

void Unk0089211c::FUN_005821bc(const Unk005861f4& data) {
    if (mpPlayer) {
        mpPlayer->FUN_005861f4(data);
    }
}

void Unk0089211c::FUN_00582374(const Unk00586298& data) {
    if (mpPlayer) {
        mpPlayer->FUN_00586298(data);
    }
}

void Unk0089211c::FUN_00582388() {
    if (mpPlayer && sNetworkManage::getInstance()->FUN_005e37fc()) {
        cPlayerForceReloadSyncData data;
        FUN_0025e3c0(unk2C, data, 16);
    }
}

void Unk0089211c::FUN_005823f0(const Unk00583d28& data) {
    if (mpPlayer) {
        mpPlayer->FUN_00583d28(data);
    }
}

void Unk0089211c::FUN_00582404() {
    if (mpPlayer) {
        mpPlayer->FUN_004febb4();
    }
}

#ifdef NON_MATCHING
// The original also stores to the stack the vectors it forms on the way, among them the ray drawn back by 200 and the
// step along it to the plane. Here those stores are left out, the frame is smaller and the registers differ.
f32 uPlayer::FUN_00582c70(const MtVector3& target) {
    if (!unkDE0) {
        return 0.0f;
    }
    MtVector3 aim = target;
    MtVector3 pos = mPos;
    MtVector3 start = unkDE0->FUN_004f5ea0() + unkDE0->FUN_004f5e70() * -200.0f;
    Unk001c4810 line;
    line.unk00 = start;
    line.unk10 = unkDE0->FUN_004f5e70();
    MtVector3 front(unkB0.v[2].x, 0.0f, unkB0.v[2].z);
    MtVector4 plane(front.x, front.y, front.z, -MtDot(mPos, front));
    f32 t;
    FUN_001c4810(line, plane, &t);
    MtVector3 hit = start + unkDE0->FUN_004f5e70() * t;
    MtVector3 toAim(aim.x - pos.x, 0.0f, aim.z - pos.z);
    f32 distance = toAim.length();
    if (!(distance < FLT_EPSILON)) {
        toAim *= 1.0f / distance;
    }
    f32 toHit = MtVector3(hit.x - pos.x, 0.0f, hit.z - pos.z).length();
    MtVector3 dir = unkDE0->FUN_004f5e70();
    dir.y = 0.0f;
    dir = dir.getNormalized();
    MtVector3 side = MtVector3(unkB0.v[0].x, 0.0f, unkB0.v[0].z).getNormalized();
    f32 a = acosf(MtClamp(MtDot(dir, side), -1.0f, 1.0f));
    f32 b = asinf(sinf(a) / distance * toHit);
    MtVector3 point = hit + dir * (distance / sinf(a) * sinf(MT_PI_3141593 - b - a));
    MtVector3 toPoint = MtVector3(point.x - pos.x, 0.0f, point.z - pos.z).getNormalized();
    f32 angle = acosf(MtClamp(MtDot(toAim, toPoint), -1.0f, 1.0f));
    if (MtDot(DAT_008edaf0, MtCross(toPoint, toAim)) < 0.0f) {
        angle = -angle;
    }
    if (isnan(angle)) {
        angle = 0.0f;
    }
    return angle;
}
#endif

#ifdef NON_MATCHING
// A random number from min to max. The name is ours.
static inline s32 randomRange(s32 min, s32 max) {
    return min + DAT_0090dc70.FUN_0066dd6c() % (max - min + 1);
}

// Probably where shell no leaves the launcher that fires two from, and which way. A member of uWpGndLauncher2Way,
// which is not declared.
void FUN_0051b2b8(uWeapon* launcher, u32 no, MtVector3* pos, MtVector3* dir);

// The noise a shot makes, by its weapon.
static inline void makeShotNoise(const uWeapon* weapon, const MtVector3& pos) {
    struct Noise {
        Noise(bool (*isOfWeapon)(u32 id), s8 level) : isOfWeapon(isOfWeapon), level(level) {
        }

        bool (*isOfWeapon)(u32 id);
        s8 level;
    };
    const Noise noises[] = {
        Noise(FUN_005d9aa8, 2), Noise(FUN_005d9ac4, 2), Noise(FUN_005d9a68, 3), Noise(FUN_005d9a48, 2),
        Noise(FUN_005d9a28, 2), Noise(FUN_005d9a08, 2), Noise(FUN_005d9a88, 3),
    };
    for (const Noise* noise = noises; noise != noises + 7; noise++) {
        if (noise->isOfWeapon(weapon->FUN_006fc83c())) {
            sMakeNoiseManager::getInstance()->FUN_005a87cc(pos, noise->level);
            return;
        }
    }
}

// The original's frame is 8 bytes larger, with the weapon and the vectors elsewhere in it, and registers differ. In
// the loop it reads the least number of each range before the random number is drawn, where here it is read after.
void uPlayer::FUN_005879cc() {
    uWeapon* weapon = static_cast<uWeapon*>(mItemPack->vf18(mItemPack->unk2C));
    MtVector3 muzzle = unkDE0->FUN_004f5ea0();
    MtVector3 pos = muzzle;
    MtVector3 dir = unkDE0->FUN_004f5e70();
    if (getIdCategory(weapon->FUN_006fc83c()) != ID_CATEGORY_WEAPON) {
        return;
    }
    bool isSpread = (weapon->unkE30 & 0x40) != 0;
    u32 flags = weapon->unkD54 ? weapon->unkD54->mFlag : 0;
    if (flags & 0x3a400) {
        if (weapon->FUN_006fc83c() == ID_WP_GND_LAUNCHER_2WAY) {
            MtVector3 pos0;
            MtVector3 pos1;
            MtVector3 dir0;
            MtVector3 dir1;
            FUN_0051b2b8(weapon, 0, &pos0, &dir0);
            sItem::getInstance()->FUN_005607b0(this, weapon, &pos0, &dir0);
            FUN_0051b2b8(weapon, 1, &pos1, &dir1);
            sItem::getInstance()->FUN_005607b0(this, weapon, &pos1, &dir1);
        } else {
            sItem::getInstance()->FUN_005607b0(this, weapon, &pos, &dir);
        }
    } else if (!(flags & 8)) {
        if (flags & 0x1000) {
            sItem::getInstance()->FUN_0055e670(this, weapon);
        } else {
            if (isSpread) {
                pos = muzzle + dir * (1.0f / dir.length() * 100.0f);
            }
            sItem::getInstance()->FUN_00560aa4(this, weapon, &pos, &dir);
        }
    }

    if (isSpread) {
        s32 num = static_cast<uWpShotGun*>(weapon)->vf10C();
        for (s32 i = 0; i < num; i++) {
            f32 off = randomRange(DAT_00815094, DAT_00815098) * MT_DEG_TO_RAD;
            f32 angle = static_cast<s32>(360 * i / num + 360 / num / 2 + randomRange(DAT_0081509c, DAT_008150a0)) *
                        MT_DEG_TO_RAD;
            dir = unkDE0->FUN_004f5f3c(off * (fabsf(cosf(angle) * 0.5f) + 0.7f), angle);
            pos = muzzle + dir * (1.0f / dir.length() * 100.0f);
            sItem::getInstance()->FUN_00560aa4(this, weapon, &pos, &dir);
        }
    }

    u32 shake = 0;
    if (getIdKind(weapon->FUN_006fc83c()) == ID_WP_SHG_M37) {
        shake = 0x2000;
    }
    if (getIdKind(weapon->FUN_006fc83c()) == ID_WP_MGN_M29) {
        shake = 0x2001;
    }
    if (getIdKind(weapon->FUN_006fc83c()) == ID_WP_RKT_LAUNCHER) {
        shake = 0x2002;
    }
    if (getIdKind(weapon->FUN_006fc83c()) == ID_WP_GND_LAUNCHER_EXP) {
        shake = 0x2003;
    }
    if (shake != 0) {
        uCamera* camera = static_cast<sGameCamera*>(DAT_008be7a8)->FUN_005b989c();
        if (camera && camera->getDTI()->mID == uCameraManage::DTI.mID) {
            uCameraManage* manage = static_cast<uCameraManage*>(camera);
            if (manage->FUN_005bdb80()) {
                static_cast<cMotionBlendProc*>(manage->FUN_005bdb80())->vf54(shake, mPos);
            }
        }
    }

    makeShotNoise(weapon, mPos);
}
#endif

void uPlayer::FUN_0058428c(bool on) {
    if (unkDE0) {
        unkDE0->FUN_004f5ee8(on);
    }
}

u32 uPlayer::vf94(const Unk00498bf0& hit) {
    u32 result = 0;
    if (unkCC0 != 1) {
        result = 2;
    } else if (!vfA4()) {
        result = mStateManager->unk14 && mPlayerFlag.test(0) ? 2 : 1;
    }
    return result;
}

uCameraManage* uPlayer::FUN_005861c4() {
    return unkCC0 == 3 ? static_cast<sGameCamera*>(DAT_008be7a8)->unkD90
                       : static_cast<sGameCamera*>(DAT_008be7a8)->unkD8C;
}

void uPlayer::FUN_00581b3c(bool on) {
    if (on) {
        mPlayerFlag.set(0);
    } else {
        mPlayerFlag.reset(0);
    }
}

void uPlayer::FUN_0058a950(bool on) {
    if (on) {
        mPlayerFlag.set(1);
    } else {
        mPlayerFlag.reset(1);
    }
}

u32 uPlayer::FUN_0058a378() {
    return 0;
}

const Unk0058a380* uPlayer::vfC0() {
    return 0;
}

void uPlayer::vfBC(const Unk00498bf0& hit) {
}

f32 uPlayer::vf98(const Unk00498bf0& hit) {
    f32 damage = hit.unk48;
    f32 rate = vfC0() ? vfC0()->unk00 : 1.0f;
    damage += damage * (1.0f - rate);
    damage *= mSkillManager->FUN_005a98f4();
    return mSkillManager->FUN_005a9dbc() * damage;
}

u32 uPlayer::FUN_00588194(const Unk00498bf0* hit) {
    u32 reaction = 0;
    bool flagged = mStateManager->unk14 && mPlayerFlag.test(0);
    u32 armor = 0;
    if (hit) {
        u32 flags = hit->unk58;
        u32 flags2 = hit->unk5C;
        reaction = 1;
        if (flags & 0x10000000) {
            reaction = 2;
            armor = 1;
        } else if (flags & 0x2000) {
            reaction = 2;
            armor = 2;
        } else if (flags & 0x20000000) {
            reaction = 3;
            armor = 1;
        } else if (flags2 & 1) {
            reaction = 4;
            armor = 1;
        } else if (flags & 0x4000) {
            reaction = 5;
        } else if (flags & 0x8000) {
            reaction = 6;
        } else if (flags & 0x20000) {
            reaction = 7;
            armor = 2;
        } else if (flags & 0x40000) {
            reaction = 8;
            armor = 1;
        } else if (flags2 & 8) {
            reaction = 9;
        }
    }
    if (reaction == 0 && !flagged) {
        reaction = 1;
    }
    if (mArmor > armor) {
        reaction = 0;
    }
    return reaction;
}

void uPlayer::FUN_005878ec(cResource* resource, u32 no) {
    setHeldResource(mCameraList, no, resource);
}

void uPlayer::FUN_0058852c(cResource* resource, u32 no) {
    setHeldResource(mWaistParams, no, resource);
}

void uPlayer::FUN_00588dc8(const rAttackParam::AttackParam* attack) {
    if (attack) {
        u32 node = attack->unk54;
        Unk005ed758* part = mAttackCollision->FUN_005ed758(node);
        if (part) {
            part->unkEA = 1;
            part->unkE9 = 1;
            part->unkEC = this;
            part->FUN_005e5a20(attack);
            u32 flags = part->unk2EC;
            if ((flags & 0x200000) && unkF4A) {
                f32 power = mSkillManager->FUN_005aa768();
                u32 num = 0;
                for (s32 i = 0; i < mAttackParam->getNum(); i++) {
                    rAttackParam::AttackParam* other = mAttackParam->FUN_005ad4e4(i);
                    if (other && other->getID() == attack->getID()) {
                        num++;
                    }
                }
                if (num - 1 > 1) {
                    power /= num - 1;
                }
                part->unk2DC = power;
            }
            f32 rate = mSkillManager->FUN_005aac5c(part->unk2DC, flags);
            part->unk2DC = rate < 0.0f ? 0.0f : rate;
            f32 base = part->unk300;
            if (base > 0.0f) {
                f32 bonus = mSkillManager->FUN_005aa170(flags);
                f32 value = base + bonus;
                value = MtClamp(value, 0.0f, 100.0f);
                part->unk300 = value;
            }
            if (mSkillManager->FUN_005a994c()) {
                part->unk2EC = flags | 0x20000;
            }
            if (attack->getID() == 11) {
                part->unk2DC = mSkillManager->FUN_005aa508();
            }
        }
    }
}

void uPlayer::FUN_00588f94(u32 id) {
    s32 num = mAttackCollision->unk10;
    for (s32 i = 0; i < num; i++) {
        Unk005ed758* part = mAttackCollision->FUN_005ed758(i);
        if (part) {
            part->unkEA = 0;
            part->unkE9 = 0;
        }
    }
    if (id == 0) {
        if (getIdKind(mItemPack->vf2C(mItemPack->unk2C)) == ID_WP_KNF_JILL) {
            uWeapon* weapon = static_cast<uWeapon*>(mItemPack->vf18(mItemPack->unk2C));
            if (weapon) {
                for (s32 i = 0; i < weapon->mAttackParam->getNum(); i++) {
                    rAttackParam::AttackParam* attack = weapon->mAttackParam->FUN_005ad4e4(i);
                    if (attack) {
                        FUN_00588dc8(attack);
                    }
                }
                weapon->unkF0C = 1;
            }
        }
    } else {
        for (s32 i = 0; i < mAttackParam->getNum(); i++) {
            rAttackParam::AttackParam* attack = mAttackParam->FUN_005ad4e4(i);
            if (attack && attack->unk04 == id) {
                FUN_00588dc8(attack);
            }
        }
    }
}

void uPlayer::FUN_005839d4(MtObject* user) {
    mInvincibleCount--;
}

bool uPlayer::FUN_005839e4() {
    return unkDE0 ? unkDE0->FUN_004f5e48() : false;
}

s8 uPlayer::FUN_00583d1c() {
    return unkF4B;
}

void uPlayer::FUN_00586108() {
    unkF4B = 1;
}

void uPlayer::FUN_00586180(f32 time) {
    f32 speed = time == 0.0f ? 0.0f : 1.0f / (time / (1.0f / 30.0f));
    mWaistControl[mActiveWaistControlIndex]->FUN_005117d4(0.0f, speed);
}

uCnsWaistControl* uPlayer::FUN_005861e4() {
    return mWaistControl[mActiveWaistControlIndex].get();
}

void uPlayer::FUN_00586568() {
    unkED0 = 0;
    unkED4 = -1;
    unkEE0 = DAT_008edab0;
    unkEF0 = 0.0f;
    unkEF4 = 0;
    unkECC->FUN_0049bebc();
    unkECC->vf1C();
}

void uPlayer::FUN_005865d8() {
    setPos(unkEA8);
    FUN_00639878(unkEB8);
    mStageAdj->putUnk130(true);
}

void uPlayer::FUN_00586630(u8 status) {
    u8 old = mActiveStatus;
    mActiveStatus = status;
    if (old != 1 && old != 2 && (mActiveStatus == 1 || mActiveStatus == 2)) {
        unkE04.FUN_005f22a8(0.0f, true);
    } else {
        unkE04.FUN_005f22c8(false);
    }
}

void uPlayer::FUN_00586700(f32 angle) {
    mWaistRotate.x = angle;
}

void uPlayer::FUN_00587730(f32 time) {
    unkD54.FUN_005f22a8(time, true);
}

void uPlayer::FUN_0058787c() {
    unkF58.mHandle.FUN_005c6668();
    unkF58.unk08 = 0;
}

void uPlayer::FUN_00587930(rMotionList* list, rMotionList* list2) {
    if (list && list2) {
        FUN_0063ceb4(list, 12);
        FUN_0063ceb4(list2, 14);
        FUN_00586630(3);
        mItemPack->vf18(mItemPack->unk2C)->putDraw(false);
    }
}

bool uPlayer::FUN_005879a8(const MtVector3& target, f32 radius) {
    bool hit = false;
    if (unkDE0) {
        hit = unkDE0->FUN_004f5d60(target, radius);
    }
    return hit;
}

void uPlayer::FUN_00588270() {
    FUN_00586630(0);
    mItemPack->vf18(mItemPack->unk2C)->putDraw(true);
    mItemPack->vf18(mItemPack->unk2C)->putMove(true);
}

void uPlayer::FUN_00585524() {
    unkF28.finish();
    unkEF8.finish();
}

void uPlayer::FUN_00583a80(MtObject* user) {
    if (!user) {
        FUN_005f205c(DAT_00815ab8, 2122, "user != nullptr");
    }
    if (user == this) {
        FUN_005f205c(DAT_00815ab8, 2123, "user != this");
    }
    mInvincibleCount++;
}

void uPlayer::FUN_0058670c() {
    if (unkED0 != 1 || unkED4 == -1) {
        return;
    }
    if (unkED4 >= 4 && unkED4 <= 11) {
        MoveActionParam param;
        param.mPosition = unkEE0;
        param.mDirection = unkEF0;
        param.mExParam = unkEF4;
        mStateManager->FUN_00518514(unkED4, 0, &param);
    } else if (unkED4 != 56) {
        mStateManager->FUN_00518514(unkED4, 0, 0);
    }
    unkED0 = 2;
}

#ifdef NON_MATCHING
// The original loads the 0 for FUN_00497708 between the two loads that reach the system; here after both.
bool uPlayer::FUN_00586dec(u32 arg1, u32 serial) {
    Unk005ed758* found = 0;
    for (s32 i = 0; i < mAttackCollision->unk10; i++) {
        Unk005ed758* part = mAttackCollision->FUN_005ed758(i);
        if (part && part->FUN_005e5688(0) && part->unk331) {
            found = part;
            if (unkF49) {
                uPlayer* target = part->FUN_005e5688(0)->unk90;
                if (target && isEnemyId(target->getDTI()->mID)) {
                    if (serial == target->getSerialID()) {
                        sAchievement::getInstance()->FUN_00497708(0);
                        unkF49 = 0;
                        break;
                    }
                }
            }
        }
    }
    if (!found) {
        return false;
    }
    if ((FUN_006fc83c() & ID_CHARACTER_MASK) == ID_PL_REBECCA && (arg1 == 6 || arg1 == 7)) {
        cCharaEffect::Handle effect;
        MtMatrix m;
        translation(found->FUN_005e56c0(0), m);
        mCharaEffect->FUN_005c4e58(30, -1, &effect);
        effect.FUN_005c6694(m);
    }
    return true;
}
#endif

#ifdef NON_MATCHING
// The original clears the bit of mDrawView in the value before it puts the value in, here the mask does both; and it
// tests isOn again for both ways before the call, where here one way goes past the test.
void uPlayer::FUN_00587740(bool isOn, bool arg) {
    if (FUN_005861c4() != static_cast<sGameCamera*>(DAT_008be7a8)->unkD8C) {
        return;
    }
    if (isOn) {
        mDrawView = getDrawView() | 1;
    } else {
        mDrawView = getDrawView() & ~1;
    }
    uWeapon* weapon = static_cast<uWeapon*>(mItemPack->vf18(mItemPack->unk2C));
    if (weapon) {
        u32 kind = getIdKind(weapon->FUN_006fc83c());
        if (kind == ID_WP_RLF_S75 || kind == ID_WP_RKT_LAUNCHER) {
            if (isOn) {
                weapon->mDrawView = weapon->getDrawView() | 1;
            } else {
                weapon->mDrawView = weapon->getDrawView() & ~1;
            }
        }
    }
    sIDCockpit::getInstance()->unk24->FUN_004b66e8(isOn ? 0 : weapon, arg);
}
#endif

#ifdef NON_MATCHING
// The original loads one 0 before it tests the state and uses it for the pad's number too; here each way loads its own.
void uPlayer::FUN_005874b0(s32 state) {
    if (state == -1) {
        FUN_00586568();
        return;
    }
    if (unkED4 != state) {
        u32 button = DAT_00812518;
        u16 no = 0x104;
        if (state == 56) {
            button = sPad::mpInstance->FUN_004d31f4(0) == 2 ? 0x100 : 0x200;
            no = 0x110;
        }
        unkECC->FUN_0049cf98(button, 0x10);
        unkECC->FUN_0049c7e8(no, 0.0f);
        if (state == 11) {
            Unk0049d4ec* mark = unkECC->FUN_0049d4ec(8, 2.0f);
            mark->unk30 = DAT_008b47f0[1] + 10.0f;
            mark->unk20 = unkEE0;
        } else {
            unkECC->FUN_0049d4ec(0, 2.0f);
        }
        unkECC->vf1C();
        uActionIcon* icon = unkECC->unk8C;
        if (icon) {
            s32 id = FUN_00587fb8(state, 0);
            if (id >= 0) {
                icon->FUN_0049ad10(static_cast<s8>(id), true);
            }
        }
    }
    unkED0 = 1;
    unkED4 = state;
}
#endif

#ifdef NON_MATCHING
// The original forms the address of each motion but the first two it stores to; here the offsets are folded into the
// stores.
void uCharaBase::FUN_0058789c() {
    getMotion(0)->mBlend = 1.0f;
    getMotion(2)->mBlend = 0.0f;
    getMotion(3)->mBlend = 0.0f;
    getMotion(1)->mBlend = 0.0f;
    getMotion(4)->mBlend = 0.0f;
    getMotion(5)->mBlend = 0.0f;
}
#endif

u32 uCharaBase::FUN_0070dd3c() const {
    u32 id = getDTI()->mID & ID_CHARACTER_MASK;
    return id != ID_PL_CHRIS && id != ID_PL_HUNK && id != ID_PL_BARRY && id != ID_PL_KRAUSER && id != ID_PL_WESKER;
}

void uPlayer::FUN_00583d3c(f32 value, bool isSound) {
    if (!isUnkCB0() && !mPlayerFlag.test(0)) {
        if (mItemPack->vf2C(0) == ID_WP_HDG_SMR_EDG_WSK) {
            value *= 0.5f;
        }
        FUN_004ed0f8(value);
        if (isSound) {
            if (FUN_006fcb10()) {
                sSoundManager::getInstance()->FUN_005ab734(21, this);
            } else {
                sSoundManager::getInstance()->FUN_005ab734(121, this);
            }
        }
        mDyingControl->FUN_00503b58();
    }
}

#ifdef NON_MATCHING
// The original builds the table with code, making each ID from the one before it and storing it with its number by one
// strd, and keeps the 8 of the search in a saved register; here the table is copied from constant data.
s32 uPlayer::FUN_00587fb8(u32 state, u8 no) {
    s32 result = -1;
    switch (state) {
        case 4:
        case 5:
            result = 0x4a;
            break;
        case 6:
            result = 0x4e;
            break;
        case 7:
            result = 0x50;
            break;
        case 8:
        case 9:
            result = 0x4d;
            break;
        case 10:
            result = 0x51;
            break;
        case 11:
            result = 0x4b;
            break;
        default:
            if (state == 16 || state == 17) {
                struct {
                    s32 base;
                    u32 id;
                } table[8] = { { 0, ID_PL_CHRIS }, { 8, ID_PL_JILL },   { 16, ID_PL_REBECCA }, { 24, ID_PL_CLAIRE },
                               { 32, ID_PL_HUNK }, { 40, ID_PL_BARRY }, { 48, ID_PL_KRAUSER }, { 56, ID_PL_WESKER } };
                u32 id = FUN_006fc83c() & ID_CHARACTER_MASK;
                u32 type = no;
                if (mSkillManager->FUN_005aa234()) {
                    switch (type) {
                        case 1:
                        case 2:
                        case 4:
                            type = 6;
                            break;
                        case 3:
                        case 5:
                            type = 7;
                            break;
                    }
                }
                switch (type) {
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                        for (s32 i = 0; i < 8; i++) {
                            if (table[i].id == id) {
                                result = table[i].base + type - 1;
                                break;
                            }
                        }
                        break;
                    case 9:
                    case 10:
                        result = 0x40;
                        break;
                }
            } else if (state == 56) {
                result = 0x48;
            }
            break;
    }
    return result;
}

// The original keeps the 0 it stores to unkF4A in a saved register from before the last test of FUN_0070db2c; here the
// 0 is made after the stores to unkF44 and unkF48, so one register fewer is saved and arg2 is kept in r8, not r9.
void uPlayer::FUN_00587288(uCharaBase* chara, u32 arg1, u32 arg2) {
    if (chara && FUN_0070db2c()) {
        if (isEnemyId(chara->FUN_006fc83c())) {
            u32 motionNo = arg1;
            if (mSkillManager->FUN_005aa234()) {
                switch (motionNo) {
                    case 1:
                    case 2:
                    case 4:
                        motionNo = 6;
                        break;
                    case 3:
                    case 5:
                        motionNo = 7;
                        break;
                }
            }
            const rMotionList::Motion* motion = FUN_0063ce68(motionNo + 0x100);
            if (motion && motion->mSequence[1].unk24 && (chara->mVitality <= 0.0f || chara->isFlag(1))) {
                return;
            }
        }
        unkF44 = chara->getSerialID();
        unkF48 = arg1;
        unkF49 = arg2;
        unkF4A = false;
    }
}

// The original keeps the 1 it stores to unkF4A and the 0 of the other stores in saved registers from before the first
// test on, reads a half word of the motion's second sequence before the branch on the motion, and tests the address of
// mMotion[1] in one register while it forms the address of its mBlend from this plus one motion's size.
void uPlayer::vf8C() {
    f32 time = 1.0f / sMain::mpInstance->getFps() * getDeltaTime();
    if (unkF40 > 0.0f) {
        unkF40 -= time;
        if (unkF40 <= 0.0f) {
            unkF40 = 0.0f;
            unkF3C = 0;
        }
    }
    if (FUN_006fcb84()) {
        FUN_00585588();
    } else if (unkF48) {
        unkF4A = 0;
        u32 state = unkF48;
        u32 old = state;
        if (mSkillManager->FUN_005aa234()) {
            switch (state) {
                case 1:
                case 2:
                case 4:
                    state = 6;
                    break;
                case 3:
                case 5:
                    state = 7;
                    break;
            }
        }
        unkF48 = state;
        if (unkF48 != old) {
            unkF4A = 1;
        }
        const rMotionList::Motion* motion = FUN_0063ce68(unkF48 + 0x100);
        if (motion) {
            u32 next = motion->mSequence[1].unk24 ? 17 : 16;
            ActionCommandParam param;
            param.mTargetSerialID = unkF44;
            mStateManager->FUN_00518514(next, unkF48, &param);
        }
        unkF44 = -1;
        unkF48 = 0;
    }
    FUN_00586b24();
    uCharaBase::vf8C();
    if (mUpperStatus == 4) {
        if (getMotion(1)) {
            getMotion(1)->mBlend = 1.0f;
        }
        mUpperStatus = 0;
    }
    mUpperStateManager.FUN_005181e8();
}

// The original loads unk2D8 of a part as a signed byte, through an index register; here it is loaded unsigned.
void uPlayer::vf24() {
    uCharaBase::vf24();
    if (mAttackCollision->unk18) {
        u32 num = mAttackCollision->unk10;
        for (u32 i = 0; i < num; i++) {
            Unk005ed758* part = mAttackCollision->FUN_005ed758(i);
            if (part && part->unk2D8 && part->unkEA && part->FUN_005e5688(0) && part->unk331 && part->unk30C >= 0) {
                mMotionSe->FUN_005ac85c(part->unk30C, getPos());
            }
        }
    }
    unkD49 = mActiveStatus;
}

// The original forms the address of mUpperStateManager before it moves the number into r1.
void uPlayer::vfAC(u32 no) {
    uCharaBase::vfAC(no);
    mUpperStateManager.FUN_00517a84(no);
}

// The original copies the three analog inputs through float registers, component by component, and stores
// cRemoteCall's vtable pointer into the call again after the send.
void Unk0089211c::FUN_00581f00() {
    if (mpPlayer && sNetworkManage::getInstance()->FUN_005e37fc() && mpPlayer->unkCC0 != 3 &&
        (sNetworkManage::getInstance()->FUN_005e35cc() || mpPlayer->unkCC0 == 1)) {
        cPlayerPadSyncData data;
        data.mMoveAnalog = mpPlayer->mMoveAnalog;
        data.mRotateAnalog = mpPlayer->mRotateAnalog;
        data.mAimAnalog = mpPlayer->mAimAnalog;
        data.mWaistRotateX = mpPlayer->mWaistRotate.x;
        data.mIsRun = mpPlayer->mIsRun_Net;
        data.mIsAim = mpPlayer->mIsAim_Net;
        FUN_0025e3c0(unk2C, data, 4);
    }
}

// The original stores cRemoteCall's vtable pointer into the call again after the send; here that store is missing,
// which leaves this 3 words short of the 61.
void Unk0089211c::FUN_00582054(u8 state) {
    if (mpPlayer && sNetworkManage::getInstance()->FUN_005e37fc()) {
        switch (state) {
            case 0:
                if (mpPlayer->unkCC0 == 3 || mpPlayer->unkCC0 != 1) {
                    return;
                }
                break;
            case 2:
                if (mpPlayer->unkCC0 == 1) {
                    return;
                }
                break;
            case 3:
                if (mpPlayer->unkCC0 != 1) {
                    return;
                }
                break;
            case 4:
                if (mpPlayer->unkCC0 != 1) {
                    return;
                }
                break;
            default:
                return;
        }
        cPlayerDyingSyncData data;
        data.unk08 = state;
        FUN_0025e3c0(unk2C, data, 16);
    }
}

// The original calls FUN_0070d710 at the end of this; here the compiler inlines it instead.
bool uPlayer::FUN_0058a9e4() {
    if (unkED0 != 2) {
        if (!sPad::mpInstance->FUN_006f85b8() || unkCC0 != 1 || unkED0 == 0 || unkED4 == -1 || !FUN_0070d710()) {
            return false;
        }
    }
    return true;
}

// The original keeps the 0 of unkF58.unk08 in a saved register through both tests of the systems' pointers; here it is
// loaded at the end.
void uPlayer::vf3C() {
    mWaistControl[0]->vf3C();
    mWaistControl[1]->vf3C();
    mUpperStateManager.FUN_00518108();
    uCharaBase::vf3C();
    if (sGameEffect::getInstance()) {
        sGameEffect::getInstance()->FUN_005c29ac();
    }
    if (sActionCommand::getInstance()) {
        sActionCommand::getInstance()->FUN_004a11e0(unkECC.get());
    }
    unkF58.mHandle.FUN_005c6668();
    unkF58.unk08 = 0;
}

// The original stores all the blends but the first through the address of the motion, and keeps copies of 1.0 and 0.0
// in two more registers.
void uPlayer::FUN_005842a0(bool isAim) {
    FUN_00586038(0, 0xffff, 0, 10.0f, 0.0f, 1.0f);
    FUN_00586038(2, 0xffff, 0, 10.0f, 0.0f, 1.0f);
    FUN_00586038(3, 0xffff, 0, 10.0f, 0.0f, 1.0f);
    vf68(1, 0xd01, 0, 10.0f, 0.0f, 1.0f);
    vf68(4, 0xffff, 0, 10.0f, 0.0f, 1.0f);
    vf68(5, 0xffff, 0, 10.0f, 0.0f, 1.0f);
    mMotion[0].mBlend = 1.0f;
    mMotion[2].mBlend = 0.0f;
    mMotion[3].mBlend = 0.0f;
    mMotion[1].mBlend = isAim ? 1.0f : 0.0f;
    mMotion[4].mBlend = 0.0f;
    mMotion[5].mBlend = 0.0f;
    uWeapon* weapon = static_cast<uWeapon*>(mItemPack->vf18(mItemPack->unk2C));
    if (weapon && isWeaponId(weapon->FUN_006fc83c())) {
        weapon->FUN_0058c74c(0, 0, 10.0f, 0.0f, 1.0f);
    }
}

// The original tests the status in both arms and puts 0.0 in the blend where they meet; here the first arm is made of
// conditional instructions and 0.0 is kept in a register.
void uPlayer::FUN_00586114(u8 status) {
    f32 blend = 1.0f;
    if (mUpperStatus == 3) {
        if (status == 3) {
            blend = 0.0f;
        }
    } else if (status == 3) {
        mUpperStateManager.FUN_00518514(0, 0, 0);
        blend = 0.0f;
    }
    Motion* motion = getMotion(1);
    if (motion) {
        motion->mBlend = blend;
    }
    mUpperStatus = status;
}

// The original puts the weapon in r0 before the two other numbers; here it is put there after them.
void uPlayer::FUN_0058667c(u32 arg1, u32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    uWeapon* weapon = static_cast<uWeapon*>(mItemPack->vf18(mItemPack->unk2C));
    if (weapon && isWeaponId(weapon->FUN_006fc83c())) {
        weapon->FUN_0058c74c(arg1, arg2, arg3, arg4, arg5);
    }
}

// The original loads the -1 before it chooses between 8 and 5; here after.
void uPlayer::FUN_005860a4(u8 status) {
    u8 old = mLowerStatus;
    mLowerStatus = status;
    mObjectAdj->FUN_005e8eac(status ? 8 : 5, -1);
    if (mLowerStatus == 3) {
        if (old != 3) {
            unkE14.FUN_005f22a8(0.0f, true);
        }
    } else {
        unkE14.FUN_005f22c8(false);
    }
}

// The original tests the system's pointer by moving it to r1, which it does not use, and keeps the pointer's address
// in r0; here the address is kept in r1.
bool uPlayer::FUN_00586fd4() {
    if (sActionCommand::getInstance()) {
        cActionCommand* command = sActionCommand::getInstance()->FUN_004a0698();
        if (command) {
            u16 no = command->unk0C;
            return no == 0x103 || no == 0x111 || no == 0x100;
        }
    }
    return false;
}

// The original puts one 0 in r3 before the tests and another in r2 after them; here one is put in r3 after them and
// copied.
bool uPlayer::FUN_00587470() {
    if (mStateManager->unk14 && mPlayerFlag.test(1)) {
        mStateManager->FUN_00518514(2, 0, 0);
        return true;
    }
    return false;
}

// The original copies what getAngle returns as a block, keeps the offset's three numbers in registers from before the
// matrix is made, and its frame is 16 bytes larger; the registers differ from there on.
void uPlayer::FUN_005882d4(const MtVector3& target, f32 angle, f32 time, const MtVector3& offset, bool isHeight) {
    MtVector3 current = getPos();
    MtVector3 rotation = getAngle();
    MtMatrix m;
    rotationY(angle + MT_PI_3141593, m);
    MtVector3 to = target + project(m, offset);
    if (!isHeight) {
        to.y = current.y;
    }
    unkEF8.start(current, to, time, FUN_005f2118);
    unkF28.start(rotation.y, angle, time, FUN_005f2118);
}

// The original copies what getAngle returns as a block before it reads the angle about y, here and in
// FUN_00581bfc; here the copy is missing.
void uPlayer::FUN_00581b54(const MtVector3& target, f32 time) {
    MtVector3 angle = getAngle();
    f32 now = angle.y;
    f32 to = now + FUN_004e61c0(FUN_004e6120(mPos, target) - now);
    FUN_00581bfc(to, time);
}

void uPlayer::FUN_00581bfc(f32 angle, f32 time) {
    MtVector3 current = getAngle();
    unkF28.start(current.y, angle, time, FUN_005f2118);
}

// The original loads the 1.0 between the two loads that reach the frame rate; here the delta time is loaded first, and
// it and the rate take each other's registers.
bool uPlayer::FUN_005830fc() {
    if (unkF28.isEnd()) {
        return false;
    }
    unkF28.step(toSeconds(getDeltaTime()));
    MtVector3 angle = getAngle();
    angle.y = unkF28.getValue();
    FUN_00639878(angle);
    return true;
}

// The same difference as in FUN_005830fc, and the three differences of the move take other registers.
bool uPlayer::FUN_0058322c() {
    if (unkEF8.isEnd() && unkF28.isEnd()) {
        return false;
    }
    f32 time = toSeconds(getDeltaTime());
    unkEF8.step(time);
    unkF28.step(time);
    MtVector3 angle = getAngle();
    angle.y = unkF28.getValue();
    setPos(unkEF8.getValue());
    FUN_00639878(angle);
    return true;
}

// The original loads 0.0f before 1.0f, forms another motion's address before it stores mMotion[1] and keeps 0.0f in
// two registers; here 1.0f is loaded first and the three stores follow in order.
void uPlayer::FUN_005884ec() {
    mMotion[1].mBlend = 1.0f;
    mMotion[4].mBlend = 0.0f;
    mMotion[5].mBlend = 0.0f;
}

// The original calls FUN_0070d710; here the compiler inlines it instead.
bool uPlayer::FUN_0058a968() {
    if (unkED0 == 2) {
        return true;
    }
    if (!sPad::mpInstance->FUN_006f85b8()) {
        return false;
    }
    if (unkCC0 != 1) {
        return false;
    }
    if (unkED0 == 0) {
        return false;
    }
    if (unkED4 == -1) {
        return false;
    }
    if (FUN_0070d710()) {
        return true;
    }
    return false;
}

// The original keeps 0 for the pad's number in a saved register across the call to FUN_004ff06c; here it is set
// after the call.
bool uPlayer::FUN_00589400() {
    bool result = false;
    if (mItemPack->FUN_004ff06c()) {
        result = sPad::mpInstance->FUN_006f8930(0);
    }
    return result;
}

// The original also stores the limited angle back to the stack slot of the sum.
void uPlayer::FUN_0058446c(f32 angle) {
    mWaistRotate.x = MtClamp(mWaistRotate.x + angle, -1.2217306f, 1.0471977f);
    uCameraManage* camera = FUN_005861c4();
    if (camera) {
        camera->mCameraPitch = mWaistRotate.x - (camera->isFlag(8) ? camera->mSlopePitch : camera->mSlopePitchBak);
    }
}

// The original stores the first two motions with one strd; here all four are stored with str.
s32 uPlayer::FUN_0070dce8(bool arg) const {
    s32 motions[4];
    motions[0] = 0xd00;
    motions[1] = 0x800;
    motions[2] = 0x900;
    motions[3] = 0xc00;
    s32 no = motions[mActiveStatus];
    if (arg) {
        no = 0xd00;
    }
    return no;
}
#endif

#ifdef NON_MATCHING
// The original reads the ID of an object's class into r1 and the ID looked for into r0; here the registers are the
// other way around.
bool uPlayer::vfA4() const {
    if (uCharaBase::vfA4()) {
        return true;
    }
    if (Unk008d5820::getInstance()->find<Player>()->vf28(0)) {
        return true;
    }
    return false;
}
#endif

bool uPlayer::FUN_0070d710() const {
    if (!sPad::mpInstance->FUN_006f85b8() || mActiveStatus == 2 || mActiveStatus == 3 || unkED0 == 2) {
        return false;
    }
    if (FUN_006fcb84()) {
        return false;
    }
    if ((mUpperStatus == 2 || mLowerStatus == 8) && !isSequence<0x4000000>(this)) {
        return false;
    }
    return true;
}

bool uPlayer::FUN_0070d894(u32 no) const {
    if (!sPad::mpInstance->FUN_006f85b8() || mActiveStatus == 3 || unkED0 == 2) {
        return false;
    }
    if (FUN_006fcb84()) {
        return false;
    }
    if ((mUpperStatus == 2 || mLowerStatus == 8) && !isSequence<0x4000000>(this)) {
        return false;
    }
    bool result = false;
    switch (no) {
        case 0:
            return mActiveStatus != 2 && !unkCB0.test(0);
        case 1:
            result = !unkCB0.test(0);
            break;
    }
    return result;
}

bool uPlayer::FUN_0070d968() const {
    if (!sPad::mpInstance->FUN_006f85b8() || mActiveStatus == 2 || mActiveStatus == 3 || unkED0 == 2) {
        return false;
    }
    if (FUN_006fcb84()) {
        return false;
    }
    if ((mUpperStatus == 2 || mLowerStatus == 8) && !isSequence<0x4000000>(this)) {
        return false;
    }
    return true;
}

f32 uPlayer::FUN_0070d9fc() const {
    f32 value = 0.0f;
    if (FUN_006fc83c() == ID_PL_WESKER) {
        value = 100.0f;
    } else if (FUN_006fc83c() == ID_PL_WESKER_COS2) {
        value = 50.0f;
    }
    value *= mSkillManager->FUN_005a98f4();
    return mSkillManager->FUN_005a9dbc() * value;
}

bool uPlayer::FUN_0070da70(bool arg) const {
    if (!sPad::mpInstance->FUN_006f85b8() || mActiveStatus == 3 || unkED0 == 2) {
        return false;
    }
    if (FUN_006fcb84() && arg) {
        return false;
    }
    if ((mUpperStatus != 2 && mLowerStatus != 8) || isSequence<0x4000000>(this) ||
        (mUpperStatus == 2 && mUpperStateManager.unk3C == 2)) {
        return true;
    }
    return false;
}

rCameraList* uPlayer::FUN_0070db14(u32 no) const {
    return mCameraList[no].mp;
}

s8 uPlayer::FUN_0070db20() const {
    return unkE58->mActive;
}

bool uPlayer::FUN_0070db2c() const {
    if (!sPad::mpInstance->FUN_006f85b8() || mActiveStatus == 2 || mActiveStatus == 3 || unkED0 == 2) {
        return false;
    }
    if (FUN_006fcb84()) {
        return false;
    }
    if (((mUpperStatus == 2 && mUpperStateManager.unk3C != 2) || mLowerStatus == 8) && !isSequence<0x2000000>(this)) {
        return false;
    }
    return true;
}

s32 uPlayer::FUN_0070dbd0() const {
    s32 motions[4];
    motions[0] = 0x400;
    motions[1] = 0x500;
    motions[2] = 0x600;
    motions[3] = 0xe00;
    s32 no = motions[mActiveStatus];
    if (mActiveStatus == 0 || (mActiveStatus == 1 && mIsAim_Net)) {
        u32 kind = mItemPack->vf2C(mItemPack->unk2C);
        if (kind == ID_WP_ARCHERY) {
            no = 0xa00;
        } else if (getIdKind(kind) == ID_WP_KNF_JILL) {
            no = 0x700;
        } else if (kind == ID_WP_SHG_HYDRA) {
            u32 id = getDTI()->mID & ID_CHARACTER_MASK;
            if (id == ID_PL_CHRIS || id == ID_PL_HUNK || id == ID_PL_BARRY || id == ID_PL_KRAUSER ||
                id == ID_PL_WESKER) {
                no = 0xb00;
            }
        }
    }
    return no;
}

u32 uPlayer::FUN_0070dd20() const {
    return 16;
}

} // namespace mercs
