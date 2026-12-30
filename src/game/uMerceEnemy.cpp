#include "game/uMerceEnemy.h"
#include "engine/MtMath.h"
#include "game/Unk004e6120.h"
#include "game/FrameTime.h"
#include "game/getDistanceSq.h"
#include "game/getDistanceXZ.h"
#include "engine/Unk0066de50.h"
#include "engine/sUnit.h"
#include "game/classId.h"
#include "game/cAttackParam.h"
#include "game/cFightCollision.h"
#include "game/cMotionCamera.h"
#include "game/cMotionBlendProc.h"
#include "game/cCharaStateManager.h"
#include "game/sEnemy.h"
#include "game/sGameCamera.h"
#include "game/sNetworkManage.h"
#include "game/sPlayer.h"
#include "game/sSoundManager.h"
#include "game/uActionIcon.h"
#include "game/uCameraManage.h"
#include "game/uPlayer.h"

extern template class MtSingleton<mercs::sPlayer>;
extern template class MtSingleton<mercs::sSoundManager>;

namespace mercs {

extern template class Unk00899720<sEnemy>;

bool uMerceEnemy::vf74(cResource* resource, u32 no) {
    bool isCameraList = isA<rCameraList>(resource);
    if (isCameraList) {
        setHeldResource(mCameraList[unk1298], resource);
        unk1298++;
    }
    return uEnemyBase::vf74(resource, no);
}

s8 uMerceEnemy::FUN_004f8540() {
    uCharaBase* player = FUN_004fcd1c(sNetworkManage::getInstance()->FUN_005e2e24());
    if (player) {
        if (unk12BC.unk05 == 2) {
            return 1;
        }
        if (unk12BC.unk05 != 3 && static_cast<uPlayer*>(player)->FUN_0070db2c() && unk1368) {
            if (!unk1363) {
                unk1363 = 1;
                unk12BC.showIcon(0x40, true);
            }
            return unk1363;
        }
    }
    return 0;
}

#ifdef NON_MATCHING
// The original puts zero in a register at the start and passes and stores it from there; here it is made twice, and
// the registers follow from that.
void uMerceEnemy::FUN_004f8868(const Unk00498bf0* hit) {
    if (!hit) {
        return;
    }
    if (!mpTarget) {
        uCharaBase* other = hit->unk3C;
        if (other && isPlayerId(other->FUN_006fc83c()) && (hit->unk3C->getPos() - getPos()).length() <= 5000.0f) {
            uCharaBase* target = hit->unk3C;
            unk1220->vf44(target);
            FUN_004f3654(target, 15.0f, 10.0f);
        }
    }
    if (unk1220) {
        unk1220->vf54(this, hit);
    }
    if (mVitality <= 0.0f && !unk1121) {
        FUN_004f1da8(hit, 0);
        unk1121 = 1;
    }
    if (!(hit->unk58 & 8) || unk1190 <= 0.0f) {
        if (hit->unk58 & 8) {
            unk1190 = 10.0f / 60.0f;
        }
        unk118C = 1;
    }
    if (vfD0(*hit)) {
        vfD4(*hit);
    }
    if (hit->unk5C & 0x600) {
        FUN_004faac8();
    }
    uCharaBase* from = hit->unk38;
    u8 player = 2;
    if (from && isPlayerId(from->getDTI()->mID) && sPlayer::getInstance()->FUN_00572fec(from)) {
        player = from->getSerialID();
    }
    f32 time = hit->unk84;
    s8 no = player;
    if (unk1178[no] <= 0.0f || unk1178[no] < time) {
        unk1178[no] = time;
    }
}
#endif

s8 uMerceEnemy::FUN_004f8adc() {
    uCharaBase* player = FUN_004fcd1c(sNetworkManage::getInstance()->FUN_005e2e24());
    if (player) {
        if (unk12BC.unk05 == 2) {
            return 1;
        }
        if (unk12BC.unk05 != 3 && unk1368) {
            if (unk1360 != unk1361) {
                u8 no = FUN_004e6bec(mPos, player->mPos, getAngle().y, MT_PI_3141593 / 2.0f) ? unk1360 : unk1361;
                s8 voice = static_cast<uPlayer*>(player)->FUN_00587fb8(16, no);
                unk12BC.showIcon(voice, false);
            }
            return unk1363;
        }
    }
    return 0;
}

void uMerceEnemy::FUN_004f8f6c(const Unk00498bf0& hit, u32 kind) {
    u8 type = 1;
    unk1139 = FUN_004fcd9c(hit.unk44);
    MtVector3 dir = hit.unk18;
    u32 angle = FUN_004e6728(unkB0, dir);
    switch (kind) {
        case 1:
            if (angle >= 0x200 && angle < 0x600) {
                type = 3;
            } else if (angle >= 0x600 && angle < 0xa00) {
                type = 2;
            } else if (angle >= 0xa00 && angle < 0xe00) {
                type = 4;
            }
            break;
        case 2:
            if (angle >= 0x100 && angle < 0x300) {
                type = 5;
            } else if (angle >= 0x300 && angle < 0x500) {
                type = 3;
            } else if (angle >= 0x500 && angle < 0x700) {
                type = 7;
            } else if (angle >= 0x700 && angle < 0x900) {
                type = 2;
            } else if (angle >= 0x900 && angle < 0xb00) {
                type = 8;
            } else if (angle >= 0xb00 && angle < 0xd00) {
                type = 4;
            } else if (angle >= 0xd00 && angle < 0xf00) {
                type = 6;
            }
            break;
        default:
            if (angle >= 0x400 && angle < 0xc00) {
                type = 2;
            }
            break;
    }
    unk1138 = type;
    unk1140 = dir;
}

bool uMerceEnemy::FUN_004f90c4() {
    return unk11A8.unk10 == 1;
}

void uMerceEnemy::FUN_004f90e0() {
    sEnemy::getInstance()->FUN_00570370(getSerialID());
}

void uMerceEnemy::FUN_004f9c58() {
    uCharaBase* target = getTargetPlayer();
    if (target) {
        sEnemy::getInstance()->FUN_00570b00(target->getSerialID(), getSerialID());
    }
}

void uMerceEnemy::FUN_004f9cec(u32 arg1, u32 arg2, bool flag) {
    rAttackParam::AttackParam* attack = mAttackParam->FUN_005ad4e4(arg1);
    if (attack) {
        u32 num = mAttackCollision->unk10;
        for (u32 i = 0; i < num; i++) {
            Unk005ed758* part = mAttackCollision->FUN_005ed758(i);
            if (part) {
                if (i >= attack->unk54 && i < attack->unk54 + arg2) {
                    part->unkEA = 1;
                    part->unkE9 = 1;
                    part->unk90 = this;
                    part->unkEC = this;
                    part->FUN_005e5a20(attack);
                } else if (flag) {
                    part->unkEA = 0;
                    part->unkE9 = 0;
                }
            }
        }
    }
}

uMerceEnemy::AddPlacement* uMerceEnemy::FUN_004f9da0() {
    return &unk11A8;
}

bool uMerceEnemy::FUN_004f9dac() {
    return !unk11A8.unk10;
}

void uMerceEnemy::FUN_004f9dc0(bool flag) {
    if (flag) {
        mStageAdj->unk40 = 3;
    } else {
        mStageAdj->unk40 = 1;
    }
    mStageAdj->putUnk70(flag);
}

// Whether a number is that of the side in force. The name is ours.
static inline bool unkIsOwnSide(u32 side) {
    bool own = false;
    u32 current = sNetworkManage::getInstance()->FUN_005e2e24();
    if (side == current) {
        own = true;
    }
    return own;
}

// Whether a character is the player of this side. The name is ours.
static inline bool unkIsOwnPlayer(MtObject* object) {
    bool own = false;
    uCharaBase* target = static_cast<uCharaBase*>(object);
    if (target && isPlayerId(target->FUN_006fc83c())) {
        own = unkIsOwnSide(target->unkCBC);
    }
    return own;
}

// Whether a character is down. The name is ours.
static inline bool unkIsDown(uCharaBase* chara) {
    bool down = chara->unkCB0.test(0);
    return down;
}

void uMerceEnemy::FUN_004f9e5c() {
    if (unk1194 & 0x200000) {
        if (unkIsOwnPlayer(mpTarget)) {
            uPlayer* player = 0;
            if (isPlayerId(mpTarget->getDTI()->mID)) {
                player = static_cast<uPlayer*>(mpTarget);
            }
            uCameraManage* camera = player->FUN_005861c4();
            if (camera && !(player && unkIsDown(player))) {
                camera->FUN_005bdbf4();
                camera->FUN_005be9a4(6, true);
                camera->FUN_005be9a4(7, false);
                unk1194 &= ~0x200000;
            }
        }
    }
}

bool uMerceEnemy::FUN_004f9f94() {
    return unk12BC.unk05 == 2 || unk12BC.unk05 == 3 || (getMotion(0)->mSequence[0] & 0x100000);
}

#ifdef NON_MATCHING
// The original predicates the clearing of the flag and the read of unk1362 instead of branching.
s8 uMerceEnemy::FUN_004f9fc0() {
    if (getMotion(0)->mSequence[0] & 0x100000) {
        unk1363 = 1;
    } else if (unk1363) {
        unk136C.unk14 = false;
        FUN_004faac8();
    }
    return unk1363;
}
#endif

#ifdef NON_MATCHING
// Differs in a few words: the registers that hold 3 and 1 for the two bytes of the stage adjustment.
void uMerceEnemy::FUN_004fa5fc() {
    if (unk11CC > mPos.y) {
        mPos.y = unk11CC + 10.0f;
        mPos.pad = 0.0f;
        FUN_004f9dc0(true);
        mStageAdj->setUnk04(true);
        mObjectAdj->FUN_005e9270(true, 0.0f);
    }
}
#endif

bool uMerceEnemy::FUN_004faa10() {
    return getDistanceXZ(mPos, unk11A8.unk00) < 80.0f;
}

void uMerceEnemy::FUN_004faa68() {
    sSoundManager::getInstance()->FUN_005ab784(131, this, getPos());
}

void uMerceEnemy::FUN_004faac8() {
    if (unk1362) {
        unk1362 = false;
        cActionCommand& command = unk12BC;
        if (command.isUnk05Below2()) {
            unk136C.unk14 = false;
            command.unk08 |= 0x200;
        }
        command.FUN_0049bebc();
    }
}

u32 uMerceEnemy::FUN_004fab1c(u32 no) {
    Motion& motion = *getMotion(0);
    return motion.FUN_00643aac(no, motion.mFrame, motion.mPrevFrame) & ~motion.mPrevSequence[no];
}

uCharaBase* uMerceEnemy::FUN_004fab58() {
    return sPlayer::getInstance()->FUN_00572f68(getPos());
}

void uMerceEnemy::FUN_004fab6c() {
    for (u32 i = 0; i < 3; i++) {
        if (unk1178[i] > 0.0f) {
            unk116C[i] = unk1178[i];
        }
    }
}

void uMerceEnemy::FUN_004fabac() {
    setMotion(unk11D0, unk11D4[1].no, 2, unk11D4[1].interp, unk11D4[1].speed);
}

void uMerceEnemy::FUN_004fad00() {
    if (unkD34 & 0x400) {
        cancelAddPosition();
        FUN_004f20c8(0x400);
    }
}

#ifdef NON_MATCHING
// The original reads the pointer to sMain once; ours reads it again for each of the three times.
void uMerceEnemy::FUN_004fad28() {
    for (u32 i = 0; i < 3; i++) {
        if ((unk116C[i] -= toSeconds(mDeltaTime)) <= 0.0f) {
            unk116C[i] = 0.0f;
        }
    }
}
#endif

#ifdef NON_MATCHING
// The two z positions are loaded into each other's registers.
bool uMerceEnemy::FUN_004fadcc(const Unk00498bf0* hit) {
    if (!hit) {
        return false;
    }
    if ((hit->unk58 & 2) && hit->unk3C && isPlayerId(hit->unk3C->FUN_006fc83c())) {
        MtVector3 offset(getPosition(hit->unk3C) - getPosition(this));
        if (offset.lengthSq() >= 360000.0f) {
            return false;
        }
    }
    return true;
}
#endif

bool uMerceEnemy::vf110() {
    if (FUN_004fcd1c(sNetworkManage::getInstance()->FUN_005e2e24()) &&
        (unk12BC.unk05 == 2 || unk12BC.unk05 == 3 || (getMotion(0)->mSequence[0] & 0x100000))) {
        return true;
    }
    return false;
}

void uMerceEnemy::FUN_004fae64() {
}

void uMerceEnemy::FUN_004fae68() {
    uCharaBase* player = FUN_004fcd1c(sNetworkManage::getInstance()->FUN_005e2e24());
    if (player) {
        static_cast<uPlayer*>(player)->FUN_00587288(this, 10, 0);
    }
}

void uMerceEnemy::FUN_004faeac() {
    setMotion(unk11D0, unk11D4[0].no, 2, unk11D4[0].interp, unk11D4[0].speed);
}

void uMerceEnemy::FUN_004fb0e0() {
}

#ifdef NON_MATCHING
// The original negates the normal in other registers and keeps the character mask and the effect in each other's.
void uMerceEnemy::FUN_004fb1a8(const Unk00498bf0* hit, cCharaEffect::Handle* effect) {
    if (!hit || !effect) {
        return;
    }
    if (hit->unk38) {
        MtMatrix matrix;
        if ((hit->unk38->FUN_006fc83c() & ID_CHARACTER_MASK) == ID_PL_JILL) {
            matrix = FUN_004e6444(-hit->unk28, hit->unk08);
            mCharaEffect->FUN_005c643c(12, -1, effect);
            effect->FUN_005c6694(matrix);
        } else {
            MtMatrix base = hit->unk38->getJoint(0)->unk08;
            if ((hit->unk38->FUN_006fc83c() & ID_CHARACTER_MASK) == ID_PL_KRAUSER) {
                matrix = FUN_004e6444(-MtVector3(base.v[2]), hit->unk08);
            } else {
                matrix = FUN_004e6444(MtVector3(base.v[2]), hit->unk08);
            }
            mCharaEffect->FUN_005c643c(11, -1, effect);
            effect->FUN_005c6694(matrix);
        }
    }
}
#endif

void uMerceEnemy::FUN_004fb004() {
    if (mpTarget) {
        const MtVector3& pos = static_cast<uCharaBase*>(mpTarget)->getPos();
        if (getMotion(0)->mSequence[1] & 1) {
            FUN_004e6658(pos, mDeltaTime * unk124C * MT_DEG_TO_RAD, 1.0f);
        }
    }
}

void uMerceEnemy::FUN_004fb608(const f32* chances, u32 num) {
    if (chances) {
        for (u32 i = 0; i < 5; i++) {
            if (i < num) {
                unk1228[i] = chances[i];
            } else {
                unk1228[i] = 0.0f;
            }
        }
    }
}

void uMerceEnemy::FUN_004fb674() {
}

void uMerceEnemy::FUN_004fb678() {
}

uCharaBase* uMerceEnemy::FUN_004fb67c() {
    f32 distance = -1.0f;
    uCharaBase* nearest = 0;
    for (cUnit* unit = sUnit::mpInstance->mMoveLine[13].mpTop; unit; unit = unit->mpNext) {
        u32 id = unit->getDTI()->mID;
        if (id == ID_DRUM || id == ID_GAS_CYLINDER) {
            f32 lengthSq = getDistanceSq(mPos, static_cast<uCoord*>(unit)->getPos());
            if (distance < 0.0f || lengthSq < distance) {
                distance = lengthSq;
                nearest = static_cast<uCharaBase*>(unit);
            }
        }
    }
    return nearest;
}

#ifdef NON_MATCHING
// The original adds the number's offset to the object before the array's; 2 of 18 words differ.
void uMerceEnemy::FUN_004fb744(cResource* resource, u32 no) {
    if (no < 3) {
        setHeldResource(mCameraList, no, resource);
    }
}
#endif

bool uMerceEnemy::FUN_004fb78c() {
    return unk12BC.isUnk05Below2();
}

void uMerceEnemy::FUN_004fb7ac() {
    unk136C.unk00 = 0;
}

void uMerceEnemy::FUN_004fb83c() {
    setMotion(unk11D0, unk11D4[4].no, 6, unk11D4[4].interp, unk11D4[4].speed);
}

// Probably shakes the camera of this side's player when that is the one it is after.
bool uMerceEnemy::FUN_004fb868(u32 no, const MtVector3& pos) {
    bool result = false;
    if (unkIsOwnPlayer(mpTarget)) {
        uCameraManage* camera = static_cast<sGameCamera*>(DAT_008be7a8)->FUN_005b9d40();
        if (camera && camera->FUN_005bdb80()) {
            static_cast<cMotionBlendProc*>(camera->FUN_005bdb80())->vf54(no, pos);
        }
    }
    return result;
}

bool uMerceEnemy::FUN_004fb924() {
    return unk12BC.unk05 == 3;
}

bool uMerceEnemy::FUN_004fb93c() {
    u32 no = sNetworkManage::getInstance()->FUN_005e2e24();
    return unk1364 != no;
}

void uMerceEnemy::FUN_004fb96c() {
    setMotion(unk11D0, unk11D4[3].no, 6, unk11D4[3].interp, unk11D4[3].speed);
}

void uMerceEnemy::FUN_004fb998() {
    setMotion(unk11D0, unk11D4[2].no, 6, unk11D4[2].interp, unk11D4[2].speed);
}

bool uMerceEnemy::FUN_004fb9c4() {
    return unk12BC.unk05 == 2;
}

void uMerceEnemy::FUN_004fb9dc(u32 num) {
}

// Probably starts what a hit brings up for this side's player, by which character that is.
void uMerceEnemy::FUN_004fbee4(const u8* table, bool own) {
    if (!FUN_004fb93c() && own) {
        return;
    }
    u32 no = 0;
    switch (FUN_004fcd1c(sNetworkManage::getInstance()->FUN_005e2e24())->getDTI()->mID & ID_CHARACTER_MASK) {
        case ID_PL_CHRIS:
            break;
        case ID_PL_JILL:
            no = 1;
            break;
        case ID_PL_REBECCA:
            no = 2;
            break;
        case ID_PL_CLAIRE:
            no = 3;
            break;
        case ID_PL_HUNK:
            no = 4;
            break;
        case ID_PL_BARRY:
            no = 5;
            break;
        case ID_PL_KRAUSER:
            no = 6;
            break;
        case ID_PL_WESKER:
            no = 7;
            break;
    }
    FUN_004fbbc4(table[no], table[no]);
}

void uMerceEnemy::FUN_004fc1f8() {
    uCharaBase* player = FUN_004fcd1c(sNetworkManage::getInstance()->FUN_005e2e24());
    if (player && unk12BC.unk05 == 2) {
        if (unk136C.unk10 && unk1362 && static_cast<uPlayer*>(player)->FUN_0070db2c() && unk1360 && unk1361) {
            FUN_004fbbc4(unk1360, unk1361);
        }
        unk136C.unk10++;
    }
}

f32 uMerceEnemy::FUN_004fc284(f32 from, f32 to) {
    f32 difference = to - from;
    if (difference < -MT_PI) {
        to += MT_PI * 2.0f;
    } else if (difference > MT_PI) {
        to -= MT_PI * 2.0f;
    }
    return to;
}

void uMerceEnemy::vf78() {
    uEnemyBase::vf78();
    unk1185 = 0;
    unk1186 = false;
    unk1187 = 0;
    unk118C = 1;
    unk116C[0] = 0.0f;
    unk116C[1] = 0.0f;
    unk116C[2] = 0.0f;
    unk1178[0] = 0.0f;
    unk1178[1] = 0.0f;
    unk1178[2] = 0.0f;
    unk1188 = 0;
    unk1190 = 0.0f;
    unk115C = 0.0f;
    unk1160 = 0.0f;
    unk1164 = 0.95f;
}

u32 uMerceEnemy::FUN_004fc714(const MtVector3& from, const MtVector3& to, f32 angle) {
    f32 side = FUN_004e6390(from, to, angle) * MT_RAD_TO_DEG;
    if (side >= -45.0f && side <= 45.0f) {
        return 0;
    }
    if (side >= 45.0f && side <= 135.0f) {
        return 1;
    }
    if (side >= -135.0f && side <= -45.0f) {
        return 2;
    }
    if (side <= -135.0f || side >= 135.0f) {
        return 3;
    }
    return 0;
}

// The original reads mAttackCollision at its offset from the character on each turn of the loops below; here the
// member's address is put in a register first. 8 bytes longer and 24 shorter.
#ifdef NON_MATCHING
// Whether one of what the part has hit is the target. The name is ours.
static inline bool unkHasHit(Unk005ed758* part, uCharaBase* target) {
    if (part) {
        for (u32 i = 0; i < 16; i++) {
            Unk005e5688* hit = part->FUN_005e5688(i);
            if (hit && hit->unk90 == target) {
                return true;
            }
        }
    }
    return false;
}

bool uMerceEnemy::FUN_004fc7c0(uCharaBase* target) {
    bool result = false;
    if (target && isPlayerId(target->FUN_006fc83c())) {
        u32 num = mAttackCollision->unk10;
        for (u32 i = 0; i < num; i++) {
            result = unkHasHit(mAttackCollision->FUN_005ed758(i), target);
            if (result) {
                break;
            }
        }
    }
    return result;
}

bool uMerceEnemy::FUN_004fc878(uCharaBase* target, u32 no, u32 num) {
    if (!target || !isPlayerId(target->FUN_006fc83c())) {
        return false;
    }
    bool result = false;
    rAttackParam::AttackParam* attack = mAttackParam->FUN_005ad4e4(no);
    if (attack) {
        u32 first = attack->unk54;
        u32 count = mAttackCollision->unk10;
        for (u32 i = 0; i < count; i++) {
            if (num == 1) {
                i = first;
            }
            if (i >= first && i < first + num) {
                result = unkHasHit(mAttackCollision->FUN_005ed758(i), target);
                if (result) {
                    break;
                }
            }
            if (num == 1) {
                break;
            }
        }
    }
    return result;
}
#endif

bool uMerceEnemy::FUN_004fc998() {
    bool result = false;
    if (mpTarget && unk12B8 == 0.0f) {
        uPlayer* player = static_cast<uPlayer*>(getTargetPlayer());
        if (player) {
            const uModel::Joint& joint = jointAt(unk129C);
            MtVector3 pos(joint.unk08.v[3]);
            pos += unk12A0;
            if (player->FUN_005879a8(pos, unk12B0)) {
                result = true;
            }
        }
        unk12B8 = unk12B4;
    }
    return result;
}

bool uMerceEnemy::FUN_004fca80() {
    return false;
}

void uMerceEnemy::vf7C() {
    if (mFirstStateNo < 1) {
        FUN_004fad00();
    }
    vfC0(mFirstStateNo);
    if (!unk11A8.unk10) {
        setAddPosition(MtVector3(unkE18));
    }
}

void uMerceEnemy::vf88() {
    uEnemyBase::vf88();
}

f32 uMerceEnemy::vfD8(const Unk00498bf0& hit, f32 value) {
    return value;
}

f32 uMerceEnemy::vf98(const Unk00498bf0& hit) {
    u32 part = FUN_004fcd9c(hit.getAttackNo());
    f32 rate = 1.0f;
    if (part) {
        rate = unkD54[part - 1];
    }
    return vfD8(hit, hit.unk48 * rate);
}

#ifdef NON_MATCHING
// Differs from 0x4f7ae0 in 8 words: registers in the distance to the attacker, and the two operands of the
// test against 100 in countDamage.
void uMerceEnemy::vfD4(const Unk00498bf0& hit) {
    u32 no = hit.getAttackNo();
    if (no >= ATTACK_NUM) {
        return;
    }
    u32 part = FUN_004fcd9c(no);
    startDamageCount();
    f32 damage;
    if (hit.unk58 & 2) {
        damage = getRangeDamage(hit.unk38, DAT_00814314);
    } else {
        damage = hit.unk70;
    }
    if (part) {
        damage *= getParasResist(part - 1);
    }
    countDamage(damage);
}
#endif

void uMerceEnemy::FUN_004f7d8c(u32 layer, u16 no, u32 attr, f32 interp, f32 frame, f32 speed, u32 keep) {
    if (keep && getMotion(static_cast<s8>(layer))->getMotionNo() == no) {
        return;
    }
    vf68(layer, no, attr | 2, interp, frame, speed);
}

void uMerceEnemy::FUN_004f7dd8(u32 layer, u16 no, f32 interp, f32 frame, f32 speed, u32 keep) {
    if (keep && getMotion(static_cast<s8>(layer))->getMotionNo() == no) {
        return;
    }
    vf68(layer, no, 2, interp, frame, speed);
}

void uMerceEnemy::FUN_004f7e14(u32 layer, u16 no, f32 interp, f32 frame, f32 speed, u32 keep) {
    if (keep && getMotion(static_cast<s8>(layer))->getMotionNo() == no) {
        return;
    }
    vf68(layer, no, 6, interp, frame, speed);
}

bool uMerceEnemy::vfF4() {
    return false;
}

bool uMerceEnemy::vfE0(u32 state) {
    return true;
}

bool uMerceEnemy::FUN_004f8124(u32 shift) {
    u32 random = DAT_0090dc70.FUN_0066dd6c();
    if (shift >= 27) {
        shift = 7;
    }
    return (random & (1 << ((random >> shift) & 31))) != 0;
}

u32 uMerceEnemy::FUN_004f8518(u32 range) {
    return (DAT_0090dc70.FUN_0066dd6c() >> 7) % range;
}

#ifdef NON_MATCHING
// As FUN_004faac8, which is inlined here, it lacks a call that the linker removed; and FUN_004fcd1c, which the
// original calls, is inlined here.
s8 uMerceEnemy::vf10C() {
    if (!FUN_004fcd1c(sNetworkManage::getInstance()->FUN_005e2e24())) {
        return 0;
    }
    if (getMotion(0)->mSequence[0] & 0x100000) {
        unk1363 = 1;
    } else if (unk1363) {
        FUN_004faac8();
    }
    return unk1363;
}
#endif

bool uMerceEnemy::vfD0(const Unk00498bf0& hit) {
    FUN_004f8f6c(hit, 0);
    return true;
}

void uMerceEnemy::FUN_004f8dec() {
    u32 serial = unkCBC;
    sEnemy::getInstance()->FUN_005702b0(serial);
}

void uMerceEnemy::FUN_004f8efc() {
    uCharaBase* target = getTargetPlayer();
    if (target) {
        sEnemy::getInstance()->FUN_00570360(target->getSerialID(), getSerialID());
    }
}

bool uMerceEnemy::FUN_004fc3f4() {
    bool check = false;
    bool after = false;
    bool count = false;
    bool result = false;
    switch (unk12BC.unk05) {
        case 2:
            if (unk136C.unk00 < unk136C.unk08) {
                check = true;
            } else {
                result = true;
            }
            after = true;
            break;
        case 3:
            if (unk136C.unk14) {
                check = true;
            }
            count = true;
            break;
    }
    if (count || after) {
        u32 limit = after ? 5 : 10;
        if (check && unk136C.unk10 >= limit) {
            vfF8();
        }
        unk136C.unk10++;
    }
    return result;
}

void uMerceEnemy::vfC0(s32 state) {
    if (!sNetworkManage::getInstance()->FUN_005e35cc()) {
        FUN_004fad00();
        return;
    }
    u32 no;
    u32 arg;
    switch (state) {
        case 3:
        case 15:
            arg = 2;
            no = unk1210[0];
            break;
        case 4:
            arg = 2;
            no = unk1210[1];
            break;
        case 5:
        case 7:
        case 9:
            arg = 3;
            no = unk1210[2];
            break;
        case 6:
        case 8:
        case 10:
            arg = 3;
            no = unk1210[3];
            break;
        case 13:
            arg = 1;
            no = unk1210[0];
            break;
        case 14:
            arg = 1;
            no = unk1210[1];
            break;
        default:
            FUN_004fad00();
            return;
    }
    mStateManager->FUN_00518514(no, arg, 0);
}

#ifdef NON_MATCHING
// Differs from 0x4fc2cc in 20 words: the original puts the default case after the function's return and keeps
// the address of DAT_008d93a0 in another register.
void uMerceEnemy::vf100(u32 type, u32 count) {
    uCharaBase* player = FUN_004fcd1c(sNetworkManage::getInstance()->FUN_005e2e24());
    if (!isPlayerId(mpTarget->getDTI()->mID)) {
        return;
    }
    if (count > 8) {
        count = 8;
    }
    if (player != static_cast<uCharaBase*>(mpTarget)) {
        return;
    }
    u32 row = FUN_004f8518(4);
    switch (row + type * 4) {
        default:
            unk136C.unk08 = 5;
            unk136C.unk0C = DAT_008d93a0[0];
            unk136C.unk04 = 0;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
            unk136C.unk0C = DAT_008d93a0[row];
            unk136C.unk08 = count;
            unk136C.unk04 = 0;
            unk136C.unk14 = false;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            unk136C.unk0C = DAT_008d93a0[row];
            unk136C.unk08 = count;
            unk136C.unk04 = 0;
            unk136C.unk14 = true;
            break;
    }
    unk136C.unk00 = 0;
    vfF8();
    unk1363 = 0;
}
#endif

void uMerceEnemy::vfF8() {
    u32 attackNo = unk136C.unk0C[unk136C.unk00];
    u32 attr = 16;
    if (unk136C.unk04 <= unk136C.unk00) {
        attr = 24;
    }
    unk136C.unk00++;
    vfFC(attackNo, attr);
}

#ifdef NON_MATCHING
// Differs from 0x4fcae4 in 18 words: the original reads the main loop's pointer once for the three times
// toSeconds is used, and loads 0.2f after the last test of unk1160.
void uMerceEnemy::vf8C() {
    unk1184 = 0;
    uEnemyBase::vf8C();
    unk1186 = false;
    unk1187 = 0;
    unk118C = 1;
    unk1188 = 0;
    unk1178[0] = 0.0f;
    unk1178[1] = 0.0f;
    unk1178[2] = 0.0f;
    if ((unk1190 -= toSeconds(mDeltaTime)) <= 0.0f) {
        unk1190 = 0.0f;
    }
    if ((unk12B8 -= toSeconds(mDeltaTime)) <= 0.0f) {
        unk12B8 = 0.0f;
    }
    if (unk115C <= 0.0f) {
        unk115C = 0.0f;
        return;
    }
    unk1160 -= toSeconds(mDeltaTime);
    if (unk1160 > 0.0f) {
        return;
    }
    f32 rate = unk1164;
    for (f32 time = unk1160; time < 0.0f; time += 0.2f) {
        rate *= unk1164;
    }
    unk115C *= rate;
    unk1160 = 0.2f;
}
#endif

void uMerceEnemy::vf3C() {
    uEnemyBase::vf3C();
    if (unk1254) {
        unk1254->vf3C();
        unk1254 = 0;
    }
    if (unk1220) {
        unk1220->vf3C();
        unk1220 = 0;
    }
}

void uMerceEnemy::vf90() {
    uEnemyBase::vf90();
    unk1274 = -1;
}

void uMerceEnemy::FUN_004fcc18(u32 arg, const MtVector3& pos, f32 value1, f32 value2) {
    unk129C = arg;
    unk12A0 = pos;
    unk12B0 = value1;
    unk12B4 = value2;
    unk12B8 = 0.0f;
}

u32 uMerceEnemy::FUN_004fcd9c(u32 no) {
    if (no >= unk11A0) {
        return 0;
    }
    return unk119C[no];
}

uCharaBase* uMerceEnemy::FUN_004fcd1c(u32 no) {
    uCharaBase* player = 0;
    u32 i = 0;
    if (no < 2) {
        for (cUnit* unit = sUnit::mpInstance->mMoveLine[7].mpTop; unit; unit = unit->mpNext, i++) {
            if (i == no && isPlayerId(unit->getDTI()->mID)) {
                player = static_cast<uCharaBase*>(unit);
            }
        }
    }
    return player;
}

void uMerceEnemy::vfDC(u32 state, u32 arg1) {
    mStateManager->FUN_00518514(state, arg1, 0);
}

bool uMerceEnemy::FUN_004fa7a0(u32 type, u32 no, uCharaBase* target) {
    bool result = false;
    uCharaBase* who = target ? target : static_cast<uCharaBase*>(mpTarget);
    Unk00899464<uPlayer>& players = sPlayer::getInstance()->unk18;
    for (Unk00899464<uPlayer>::Iterator it = players.begin(); it != players.end(); ++it) {
        if ((*it)->unkCB0.test(0) || (*it)->unkCB0.test(31)) {
            uCameraManage* camera = static_cast<sGameCamera*>(DAT_008be7a8)->FUN_005b9d40();
            if ((*it)->FUN_005861c4() == camera) {
                if (*it == who) {
                    rCameraList* list = FUN_006fd4a0(type);
                    if (list && camera->FUN_005bdb10()->vf54(list, no, true, 0.0f, 0.0f, 1.0f)) {
                        camera->FUN_005bd1e8(camera->unk154);
                        unk1194 |= 0x200000;
                        result = true;
                    }
                }
                return result;
            }
        }
    }
    bool own = unkIsOwnPlayer(who);
    if (!own) {
        if (who->unkCB0.test(0)) {
            static_cast<sGameCamera*>(DAT_008be7a8)->FUN_005ba050();
        }
        uCameraManage* other = static_cast<sGameCamera*>(DAT_008be7a8)->unkD90;
        if (other) {
            other->vf20();
        }
    }
    sGameCamera* cameras = static_cast<sGameCamera*>(DAT_008be7a8);
    uCameraManage* camera = unkIsOwnPlayer(who) ? cameras->unkD8C : cameras->unkD90;
    if (camera) {
        rCameraList* list = FUN_006fd4a0(type);
        if (list && camera->FUN_005bdb10()->vf54(list, no, true, 0.0f, 0.0f, 1.0f)) {
            camera->FUN_005bd1e8(camera->unk154);
            unk1194 |= 0x200000;
            result = true;
        }
    }
    return result;
}

rCameraList* uMerceEnemy::FUN_006fd4a0(u32 no) const {
    if (no < 3) {
        const cScopedResource<rCameraList>& holder = mCameraList[no];
        return holder.mp;
    }
    return 0;
}

u32 uMerceEnemy::FUN_006fd4b8() const {
    return unk1298;
}

} // namespace mercs
