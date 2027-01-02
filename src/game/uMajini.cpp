#include "game/uMajini.h"
#include "engine/MtMath.h"
#include "engine/MtNullptr.h"
#include "engine/Unk0066de50.h"
#include "engine/rMaterial.h"
#include "engine/rModel.h"
#include "engine/sResource.h"
#include "engine/sUnit.h"
#include "game/FrameTime.h"
#include "game/Unk004e6120.h"
#include "game/cAttackParam.h"
#include "game/cCameraCumberControl.h"
#include "game/cCharaStateManager.h"
#include "game/cFightCollision.h"
#include "game/cGameFlags.h"
#include "game/cHitInfoPool.h"
#include "game/cMajiniStateNet.h"
#include "game/cSwitchParts.h"
#include "game/classId.h"
#include "game/getDistance.h"
#include "game/getDistanceSq.h"
#include "game/rCnsWaistControl.h"
#include "game/sAchievement.h"
#include "game/sItem.h"
#include "game/sNetworkManage.h"
#include "game/uBioSoundMotionSe.h"
#include "game/uLaserSight.h"
#include "game/uCameraManage.h"
#include "game/uMouth.h"
#include "game/uPlaga.h"
#include "game/uCnsWaistControl.h"
#include "game/uWeapon.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

extern template class MtSingleton<mercs::sAchievement>;
extern template class MtSingleton<mercs::Unk008d5820>;

namespace mercs {

extern template class Unk00899720<sItem>;

// Values for each rank.
extern MtVector3 DAT_008d92a8[2];
extern const u32 DAT_00813b7c[];
extern const u32 DAT_00813ba8[];
extern const u32 DAT_00813bd4[];
extern const f32 DAT_00813c00[];
extern const u32 DAT_00813c2c[];
extern const u32 DAT_00813c58[];
extern const u32 DAT_00813c84[];
// The resources that a uMajiniBigman loads.
extern const Unk004e8b24Entry DAT_008abb00[19];
// The resources that a uMouth loads.
extern const Unk004e8b24Entry DAT_008abd10[7];

f32 uMajini::DAT_008abb98 = 1.0f;
f32 uMajini::DAT_008abb9c = 2.0f;
f32 uMajini::DAT_008abba0 = 1.6f;
f32 uMajini::DAT_008abba4 = 1.3f;
f32 uMajini::DAT_008abba8 = 1.2f;
f32 uMajini::DAT_008abbac = 1.3f;
f32 uMajini::DAT_008abbb0 = 1.3f;
f32 uMajini::DAT_008abbb4 = 1.2f;

MT_NEW_INSTANCE(uMajini)
MT_NEW_INSTANCE(uMajiniArmed)
MT_NEW_INSTANCE(uMajiniEvilBeliever)
MT_NEW_INSTANCE(uMajiniBigman)
MT_NEW_INSTANCE(uPlaga)
MT_NEW_INSTANCE(uMouth)

Unk004e8b24List uMajiniBigman::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008abb00);
    return list;
}

void uMajiniBigman::vf78() {
    uMajini::vf78();
    cCameraCumberControl* control = mCameraCumberControl.get();
    control->FUN_0052593c(80.0f, 0);
    control->FUN_0052594c(70.0f, 0);
    control->FUN_0052593c(45.0f, 1);
    control->FUN_0052594c(42.0f, 1);
}

uMajini::uMajini() : mpWeapon(0), unk138C(0), unk1390(0), unk13A0(0), unk1460(0), unk1570(0) {
    mDominantArm = 0;
    unk1394 = 0x80000000;
    unk1398 = 0x80000000;
    unk139C = 0;
    unk1410 = 0;
    unk1414 = 0;
    unk1418 = 0;
    unk141C = 0;
    unk1420 = 0;
    unk1424 = 0;
    memset(unk13A4, 0, sizeof(unk13A4));
    mNotAttackTimer = 0.0f;
    mNotFarAttackTimer = 0.0f;
    unk1430 = 0.0f;
    unk1434 = 0.0f;
    unk1438 = 0.0f;
    unk143C = -1.0f;
    unk1440 = 1.0f;
    unk1444 = 0;
    unk1448 = false;
    unk1449 = false;
    unk1450 = DAT_008edab0;
    unk1464 = 0.0f;
    unk13E4 = 0;
    mForcePlaga = false;
    mpPlaga = 0;
    unk13EC = 0;
    unk13F0 = FUN_004f8124(7);
    unk13F1 = FUN_004f8518(100) > 70;
    mAimOffset = MtVector3(0.0f, 20.0f, 0.0f);
    unk1578 = 0;
    mCheckRetreatRange = 130.0f;
    mCheckTurn180Angle = 140.0f;
    mCheckRunRange = 700.0f;
    mCheckSideModeRange = 500.0f;
    mCheckSideModeAngle = 45.0f;
    mCheckSideModeAngleFront = 60.0f;
    mCheckSideModeRateBack = 100;
    mCheckSideModeRateFront = 30;
    unk15A4 = 0.95f;
    unk15A8 = 0.01f;
    unk15AC = 11;
    unk15B0 = 55.0f;
    unk15B4 = 5.0f;
    unk15B8 = 0.0f;
    unk15BC = 120.0f;
    unk15C0 = 100;
    unk15D4 = 580.0f;
    unk15D8 = 760.0f;
    unk15DC = 30.0f;
    unk15E0 = 30;
    unk15E4 = 25.0f;
    unk15E8 = 400.0f;
    unk15EC = 800.0f;
    unk15F0 = 60.0f;
    unk15F4 = 30;
    unk15F8 = 30.0f;
    unk15C4 = 580.0f;
    unk15C8 = 760.0f;
    unk15CC = 60.0f;
    unk15D0 = 60;
    unk15FC = 0.0f;
    unk1600 = 120.0f;
    unk1604 = 100;
    unk1608 = 500.0f;
    unk160C = 700.0f;
    unk1610 = 60.0f;
    unk1614 = 60;
    unk1624 = 560.0f;
    unk1628 = 780.0f;
    unk1618 = 60.0f;
    unk161C = 40;
    unk1620 = 0.0f;
    unk162C = 50.0f;
    unk1630 = 20.0f;
    unk1634 = 700.0f;
    unk1638 = 60.0f;
    unk163C = 100;
    unk1588 = 500.0f;
    unk158C = 700.0f;
    unk1640 = 220.0f;
    unk1644 = 2000.0f;
    unk1648 = 60.0f;
    unk164C = 80;
    unk1650 = 0.0f;
    unk1654 = 219.0f;
    unk1658 = 120.0f;
    unk165C = 100;
    unk1660 = 50.0f;
    unk1664 = 0.0f;
    unk1668 = 370.0f;
    unk166C = 60.0f;
    unk1670 = 20;
    unk1674 = 0.0f;
    unk1678 = 370.0f;
    unk167C = 60.0f;
    unk1680 = 60;
    unk1684 = 190.0f;
    unk1688 = 1000.0f;
    unk168C = 90.0f;
    unk1690 = 100;
    unk1694 = 600.0f;
    unk1698 = 60.0f;
    unk169C = 0.9f;
    unk16A0 = 50.0f;
    unk16A4 = 250.0f;
    unk16A8 = 120.0f;
    unk16AC = 100;
    unk16B0 = 400.0f;
    unk16B4 = 600.0f;
    unk16B8 = 60.0f;
    unk16BC = 60;
    unk16C0 = 0.0f;
    unk16C4 = 120.0f;
    unk16C8 = 120;
    unk16CC = 100.0f;
    unk16D0 = 0.0f;
    unk16D4 = 200.0f;
    unk16D8 = 45.0f;
    unk16DC = 40;
    unk16E0 = 250.0f;
    unk16E4 = 0.0f;
    unk16E8 = 200.0f;
    unk16EC = 250.0f;
    unk16F0 = 350.0f;
    unk16F4 = 0.0f;
    unk16F8 = 280.0f;
    unk16FC = 70;
    unk1700 = 20;
    unk1704 = 250.0f;
    unk1708 = 150.0f;
    unk170C = 1000.0f;
    unk1710 = 5.0f;
    unk1714 = 160.0f;
    unk1718 = 300.0f;
    unk171C = 420.0f;
    unk1720 = 1.2f;
    unk1724 = 1.0f;
    unk1728 = 1.0f;
    unk172C = 0.9f;
    unk1730 = 1.0f;
    unk1738 = 0.0f;
    unk1734 = 0.0f;
}

uMajini::~uMajini() {
}

u32 uMajini::vf94(const Unk00498bf0& hit) {
    return 2;
}

bool uMajini::vf74(cResource* resource, u32 no) {
    bool isWaist = resource->getDTI()->isKindOf(rCnsWaistControl::DTI);
    if (isWaist) {
        mWaistControl.reset(new (16) uCnsWaistControl);
        mWaistRotate = DAT_008be5b0;
        mWaistControl->FUN_00510db8(static_cast<rCnsWaistControl*>(resource));
    }
    return uMerceEnemy::vf74(resource, no);
}

void uMajini::FUN_00578b24() {
    if (mStageAdj->isUnk88()) {
        rAttackParam::AttackParam* attack = mAttackParam->FUN_005ad4e4(14);
        if ((getDTI()->mID & ID_CHARACTER_MASK) == ID_MAJINI_ARMED ||
            (getDTI()->mID & ID_CHARACTER_MASK) == ID_MAJINI_EVIL_BELIEVER) {
            attack = mAttackParam->FUN_005ad4e4(12);
        }
        FUN_005ec724(getSerialID(), attack, this, this, -1, DAT_008edab0);
        sAchievement::getInstance()->FUN_0049764c();
    }
}

#ifdef NON_MATCHING
// The original asks for the character's ID again for a parasite of kind 2 and masks it, then does not use it: what
// it was compared with is not known. It also keeps 1200 in a register from the start.
void uMajini::FUN_00578d54(f32 damage) {
    unk1168 += damage;
    if ((FUN_006fc83c() & ID_CHARACTER_MASK) == ID_MAJINI_ARMED) {
        if (!mpPlaga && unk1168 > 200.0f) {
            unk1168 = 0.0f;
            unk1410 |= 0x200000;
        }
    } else {
        unk1168 += damage;
    }
    if (mpPlaga) {
        if (unk13E4 == 2) {
            if (unk1168 >= 1200.0f) {
                unk1168 = 0.0f;
                unk1410 |= 0x200000;
            }
        } else if (unk13E4 == 1) {
            if (unk1168 >= 1000.0f) {
                unk1168 = 0.0f;
                unk1410 |= 0x200000;
            }
        }
    } else if (FUN_006fc83c() == ID_MAJINI_BIGMAN && unk1168 >= 1200.0f) {
        unk1168 = 0.0f;
        unk1410 |= 0x200000;
    }
}
#endif

bool uMajini::FUN_00578c80(u32 no, u32 attr, f32 interp, f32 frame, f32 speed) {
    FUN_004f9e5c();
    u32 bank = (no & 0xff00) >> 8;
    if (bank == 7) {
        if ((FUN_006fc83c() & ID_CHARACTER_MASK) == ID_MAJINI_EVIL_BELIEVER) {
            FUN_004fa7a0(1, no & 0xff, nullptr);
        } else {
            FUN_004fa7a0(0, no & 0xff, nullptr);
        }
    } else if (no == 0x518) {
        FUN_004fa7a0(2, 0, nullptr);
    }
    return uCharaBase::vf68(0, no, attr, interp, frame, speed);
}

#ifdef NON_MATCHING
// The original reads the second unit's flags into r1 and keeps the state in r0; here they are the other way round.
void uMajini::vf88() {
    uMerceEnemy::vf88();
    s32 random = DAT_0090dc70.FUN_0066dd6c();
    unk111C = random < 0 ? -random : random;
    if (mpWeapon) {
        if (!mpWeapon->cUnit::vf0C() || mpWeapon->getMoveLine() == 127) {
            if (mpWeapon->FUN_006fc83c() == ID_WP_DYNAMITE || mpWeapon->FUN_006fc83c() == ID_WP_DYNAMITE2) {
                mpWeapon->mMotionSe->FUN_005ad1fc();
            }
            mpWeapon = nullptr;
        }
    }
    if (unk138C) {
        if (!unk138C->cUnit::vf0C() || unk138C->getMoveLine() == 127) {
            unk138C = nullptr;
        }
    }
}
#endif

void uMajini::vf13C() {
    UnkPathList list = vf118();
    if (unk139C) {
        const char* const* paths = list.begin;
        const char* path = paths[unk139C - 1];
        if (path) {
            rMaterial* material = static_cast<rMaterial*>(sResource::mpInstance->vf30(rMaterial::DTI, path, 1));
            for (u32 i = 0; i < material->vf48(); i++) {
                FUN_00182e4c(material->vf44(i), i);
            }
            material->FUN_00697960();
        }
    }
}

#ifdef NON_MATCHING
// The original reads the end of the list of what the model loads again on every pass of the loop, and compares the
// number of materials' paths with an index it works out after reading their two ends.
const char* uMajini::vf114(s32 no) {
    if (!no || !FUN_0057f7b8()) {
        Unk004e8b24List list = vf70();
        const Unk004e8b24Entry* it = list.begin;
        while (it != list.end && it->dti != &rModel::DTI) {
            it++;
        }
        if (it != list.end) {
            return it->path;
        }
    } else {
        return vf118().get(no - 1);
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
// The original reads the number of hits into r0 and reloads the pool after it, swaps two registers in the second
// timer, loads the wait before the division and puts the message's base table back after it is sent.
void uMajini::vf8C() {
    if (unk1414) {
        startNextState();
        if (FUN_004f90c4()) {
            FUN_004fad00();
        }
    }
    if (vfE0(121)) {
        mDamageCollision->FUN_005ed648();
        Unk00498bf0* last = nullptr;
        if (FUN_006fcb10()) {
            if (mHitInfoPool->unk14 > 0) {
                for (Unk00498bf0* hit = mHitInfoPool->FUN_006f20c4(); hit != mHitInfoPool->FUN_006f203c(); hit++) {
                    FUN_0057b900(hit);
                    last = hit;
                }
            }
            if (mVitality <= 0.0f && FUN_0057607c()) {
                if (last && last->unk3C && isPlayerId(last->unk3C->FUN_006fc83c())) {
                    unk1424 = last->unk3C;
                }
                if (unk1414 && !(unk1410 & 0x40000)) {
                    unk1410 |= 0x40000;
                    FUN_004f1da8(last, mpPlaga);
                }
            }
            if (unk1414) {
                FUN_00578718(unk1414);
                startNextState();
                unk1420 = 0;
                if (FUN_004f90c4()) {
                    FUN_004fad00();
                }
            }
        }
    }
    uMerceEnemy::vf8C();
    unk1410 &= ~0x200000;
    if (mNotAttackTimer > 0.0f) {
        mNotAttackTimer -= toSeconds(mDeltaTime);
    }
    if (mNotFarAttackTimer > 0.0f) {
        mNotFarAttackTimer -= toSeconds(mDeltaTime);
    }
    if (unk1430 > 0.0f) {
        unk1430 -= mDeltaTime;
    }
    if (unk1434 > 0.0f) {
        unk1434 -= mDeltaTime;
    }
    if (sNetworkManage::getInstance()->FUN_005e37fc() && sNetworkManage::getInstance()->FUN_005e35cc()) {
        if (!FUN_006fcb10()) {
            sMain* main = sMain::getInstance();
            unk1734 += 1.0f / (main->mFps * main->mDeltaTime);
            if (unk1734 >= 10.0f) {
                unk1734 = 0.0f;
                cRemoteProcedure* sender = unk1574.get();
                if (sender) {
                    cNetSyncData::cCheckOriginalData data;
                    sender->FUN_0025e3c0(sender->unk2C, data, 16);
                }
            }
        } else {
            unk1734 = 0.0f;
        }
    }
}
#endif

void uMajini::vfC0(s32 state) {
    u32 no = 0;
    switch (state) {
        case 1:
            no = 102;
            break;
        case 2:
            no = 103;
            break;
        case 3:
        case 15:
            no = 106;
            break;
        case 4:
            no = 107;
            break;
        case 5:
            no = 108;
            break;
        case 6:
            no = 109;
            break;
        case 7:
            no = 110;
            break;
        case 8:
            no = 111;
            break;
        case 9:
            no = 112;
            break;
        case 10:
            no = 113;
            break;
        case 11:
            no = 114;
            break;
        case 12:
            no = 115;
            break;
        case 13:
            no = 104;
            break;
        case 14:
            no = 105;
            break;
        case 16:
            no = 116;
            break;
        case 17:
            no = 117;
            break;
        case 18:
            no = 118;
            break;
        case 19:
            no = 119;
            break;
        case 20:
            no = 120;
            break;
    }
    vfDC(no, 0);
}

u32 uMajini::vfC4(s32 jointNo) {
    u32 result = 0;
    switch (jointNo) {
        case 11:
        case 12:
            result = 3;
            break;
        case 1:
            result = 1;
            break;
        case 6:
        case 7:
            result = 4;
            break;
        case 16:
        case 17:
            result = 6;
            break;
        case 4:
            result = 2;
            break;
        case 20:
        case 21:
            result = 5;
            break;
    }
    return result;
}

void uMajini::vfDC(u32 state, u32 arg1) {
    if (mStateManager->FUN_00700ef8() != 3) {
        FUN_00577dbc(state, arg1);
    }
}

bool uMajini::vfE0(u32 state) {
    bool result = true;
    if (state != 87 && state != 89) {
        s32 now = mStateManager->unk3C;
        if (now >= 83 && now <= 91) {
            result = false;
        }
    }
    return result;
}

bool uMajini::vfF4() {
    return unk1444 == 2;
}

bool uMajini::vf128() {
    bool result = false;
    if (FUN_004f90c4()) {
        return false;
    }
    if (mpTarget) {
        if (MtAbs(FUN_004e6cb4(static_cast<uCoord*>(mpTarget)->mPos) * MT_RAD_TO_DEG) >= mCheckTurn180Angle) {
            if (!FUN_004f1ea0(mPos, static_cast<uCoord*>(mpTarget)->mPos)) {
                result = true;
            }
        }
    }
    return result;
}

bool uMajini::vf12C() {
    bool result = false;
    MtVector3 point = unk1260;
    if (point != DAT_008edb20 && !FUN_004f90c4() && mpTarget) {
        if (unk1410 & 0x40) {
            f32 distance = getDistance(unk1260, getPos());
            // The angle is in degrees and the limits are in radians.
            f32 angle = static_cast<uCharaBase*>(mpTarget)->FUN_004e6cb4(getPos()) * MT_RAD_TO_DEG;
            if (unk158C <= distance) {
                result = true;
            } else if (MtAbs(angle) >= 150.0f * MT_DEG_TO_RAD) {
                if (distance >= unk1588 && FUN_004f1ea0(getPos(), static_cast<uCoord*>(mpTarget)->mPos) &&
                    !FUN_00580ca0()) {
                    result = true;
                }
            } else if (MtAbs(angle) <= 90.0f * MT_DEG_TO_RAD) {
                if (distance >= unk1588 && FUN_004f1ea0(getPos(), static_cast<uCoord*>(mpTarget)->mPos) &&
                    !FUN_00580ca0()) {
                    result = true;
                }
            }
        } else {
            f32 distance = getDistance(unk1260, getPos());
            if (mCheckRunRange <= distance) {
                f32 angle = static_cast<uCharaBase*>(mpTarget)->FUN_004e6cb4(getPos()) * MT_RAD_TO_DEG;
                if (MtAbs(angle) >= 150.0f * MT_DEG_TO_RAD) {
                    if (!FUN_00580ca0()) {
                        result = true;
                    }
                } else if (MtAbs(angle) <= 90.0f * MT_DEG_TO_RAD) {
                    if (!FUN_00580ca0()) {
                        result = true;
                    }
                }
            }
        }
    }
    return result;
}

#ifdef NON_MATCHING
// The original reads the first two flags from a base address of their own, one instruction more than here.
f32 uMajini::vf98(const Unk00498bf0& hit) {
    if (unk1272) {
        unk1272 = 0;
        if (unk1271 == 1) {
            return 0.0f;
        }
    } else if (FUN_0057daf8(&hit)) {
        return 0.0f;
    }
    if (hit.unk38) {
        u32 id = hit.unk38->getDTI()->mID;
        if (id == ID_MERCE_PUNISHER || id == ID_MERCE_PUNISHER_RED) {
            return 0.0f;
        }
    }
    f32 damage = hit.unk48;
    if ((hit.unk5C & 4) && FUN_006fc83c() != ID_MAJINI_BIGMAN) {
        if (mMaxVitality > damage) {
            damage = mMaxVitality;
        }
    } else {
        if (mpPlaga && unk13E4 == 1 && (hit.unk58 & 0x20000)) {
            damage *= 6.0f;
        }
        u32 no = FUN_004fcd9c(hit.unk44);
        if (no) {
            u32 part = no - 1;
            damage = unkD54[part] * damage;
        }
        FUN_00578d54(damage);
        bool stagger = false;
        if (FUN_006fc83c() == ID_MAJINI_BIGMAN && hit.unk3C) {
            if (isPlayerId(hit.unk3C->FUN_006fc83c())) {
                if (hit.unk58 & 0x200) {
                    stagger = true;
                }
                if (hit.unk58 & 0x400) {
                    stagger = true;
                }
                if (hit.unk58 & 0x8000) {
                    stagger = true;
                }
                if (hit.unk58 & 0x20000) {
                    stagger = true;
                }
            } else {
                if (hit.unk58 & 0x42000) {
                    stagger = true;
                }
                if (hit.unk58 & 0x20000) {
                    stagger = true;
                }
            }
            if (stagger) {
                unk1168 = 0.0f;
                unk1410 |= 0x200000;
            }
        }
    }
    return damage;
}
#endif

#ifdef NON_MATCHING
// The original copies all four words of what getAngle returns to a second place on the stack and reads y from the
// copy. 16 bytes shorter here.
bool uMajini::FUN_0057336c() {
    if (!mpPlaga && !(unk1410 & 0x100)) {
        switch (unk1394) {
            case ID_WP_BOW_GUN:
            case ID_WP_RKT_LAUNCHER_EM:
            case ID_WP_BOW_GUN2:
            case ID_WP_RKT_LAUNCHER_EM2:
                return false;
        }
        uCharaBase* target = FUN_004f9f58();
        if (target && FUN_004fc998() && FUN_004f8518(100) < DAT_00813b7c[unk1224]) {
            MtVector3 from = mPos;
            MtVector3 to = target->mPos;
            if (FUN_004e6bec(from, to, getAngle().y, 80.0f * MT_DEG_TO_RAD)) {
                f32 distanceSq = (to - from).lengthSq();
                if (distanceSq > unk1708 * unk1708 && distanceSq < unk170C * unk170C) {
                    return true;
                }
            }
        }
    }
    return false;
}
#endif

void uMajini::FUN_005734e4() {
    if (mpPlaga && unk13E4 == 1 && mpPlaga->isDrawOn()) {
        mpPlaga->mAttackCollision->FUN_005ed954(false);
        mpPlaga->mDamageCollision->FUN_005ed954(false);
        mpPlaga->putDraw(false);
        mpPlaga->mCharaEffect->FUN_005c4e58(19, -1, 0);
        mpPlaga->mMotionSe->FUN_005ac85c(49, mpPlaga->getPos());
    }
}

void uMajini::FUN_005740cc() {
    if (unk1398 == ID_WP_GND_HAND_EM || unk1398 == ID_WP_GND_FLASH_EM) {
        if (unk138C) {
            if (unk138C->cUnit::vf0C()) {
                unk138C->vf3C();
            }
            unk138C->vf40(nullptr, -1);
            unk138C = nullptr;
        }
    }
}

#ifdef NON_MATCHING
// The original calls FUN_00577bb8. The compiler puts it into this one while few functions of this file call it.
void uMajini::FUN_0057413c() {
    if (unk1394 == ID_WP_DYNAMITE || unk1394 == ID_WP_DYNAMITE2) {
        unk1410 &= ~0x20;
        FUN_0057e2f0(false);
        FUN_00577bb8();
    }
}
#endif

void uMajini::FUN_00575bd4() {
    s32 state = mStateManager->unk3C;
    if (unkCB0.test(1) && static_cast<u32>(state) <= 8) {
        unkCB0.reset(1);
    }
    if (unkCB0.test(0) && unk1414 == 0) {
        if (unk13F0 && (unk1410 & 0x100000) && state != 0 && state != 1) {
            return;
        }
        switch (state) {
            case -1:
            case 9:
            case 58:
            case 59:
            case 83:
            case 84:
            case 85:
            case 86:
            case 87:
            case 88:
            case 89:
            case 90:
            case 91:
                break;
            default:
                unkCB0.reset(0);
                break;
        }
    }
}

f32 uMajini::FUN_005763b4() {
    u32 rank = unk1224;
    return static_cast<f32>(FUN_004f8518(DAT_00813bd4[rank]) + DAT_00813ba8[rank]);
}

bool uMajini::FUN_00576408(u32 no, u32 attr, f32 interp, f32 frame, f32 speed) {
    return uCharaBase::vf68(0, FUN_005788e4(no), attr, interp, frame, speed);
}

#ifdef NON_MATCHING
// The original keeps the part set's name beside the code. The compiler does that here once one more function of
// this file calls this one.
void uMajini::FUN_00577bb8() {
    if (mpWeapon) {
        if (mpWeapon->cUnit::vf0C()) {
            mpWeapon->vf3C();
        }
        mpWeapon->vf40(nullptr, -1);
        mpWeapon = nullptr;
    }
    unk1394 = ID_NONE;
    mSwitchParts->FUN_00501ac8("BareHand", 2);
    unk1410 &= ~1;
    if (unk1410 & 0x20) {
        FUN_0057e2f0(false);
    }
}
#endif

bool uMajini::FUN_005779dc() {
    bool result = false;
    if (FUN_004f90c4()) {
        return false;
    }
    if (mpTarget) {
        f32 distance = (static_cast<uCoord*>(mpTarget)->mPos - getPos()).length();
        if (distance <= mCheckRetreatRange) {
            if (!FUN_004f1ea0(getPos(), static_cast<uCoord*>(mpTarget)->mPos)) {
                result = true;
            }
        } else if (distance > mCheckRetreatRange && distance <= 400.0f && unk1434 < 0.0f) {
            if (DAT_0090dc70.FUN_0066dd6c() % 100 <= 10) {
                result = true;
            } else {
                unk1434 = 40.0f;
            }
        }
    }
    return result;
}

void uMajini::FUN_00577dbc(u32 state, u32 arg1) {
    if (!vfE0(state)) {
        return;
    }
    if (unkCB0.test(0) && unk13F0 && (unk1410 & 0x100000)) {
        if (!isLowUnk1194()) {
            unk13F0 = false;
            switch (state) {
                case 9:
                case 58:
                case 59:
                    break;
                default:
                    arg1 = 0;
                    state = 86;
                    break;
            }
        }
    } else if (Unk008d5820::getInstance()->find<Enemy>()->vf28(0)) {
        switch (state) {
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
            case 25:
            case 26:
            case 27:
            case 28:
            case 29:
            case 30:
            case 31:
            case 32:
            case 33:
            case 34:
            case 35:
            case 36:
            case 37:
            case 38:
            case 39:
            case 40:
            case 41:
            case 92:
            case 93:
            case 94:
            case 95:
            case 96:
            case 97:
                state = 1;
                break;
        }
    }
    if (state == 0 && mVitality <= 0.0f) {
        return;
    }
    switch (state) {
        case 0:
        case 1:
        case 2:
        case 5:
        case 6:
        case 23:
        case 92:
        case 93:
        case 102:
        case 103:
        case 104:
        case 105:
        case 106:
        case 107:
        case 108:
        case 109:
        case 110:
        case 111:
        case 112:
        case 113:
        case 114:
        case 115:
        case 116:
        case 117:
        case 118:
        case 119:
        case 120: {
            cMajiniStateBaseNet param;
            param.unk04 = DAT_0090dc70.FUN_0066dd6c();
            mStateManager->FUN_00518514(state, arg1, &param);
            break;
        }
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 66: {
            cMajiniStateGeoMoveBaseNet param;
            param.unk04 = DAT_0090dc70.FUN_0066dd6c();
            param.unk10 = MtVector3(unk1128);
            param.unk20 = unk1124;
            mStateManager->FUN_00518514(state, arg1, &param);
            break;
        }
        case 3:
        case 4: {
            u32 side = DAT_0090dc70.FUN_0066dd6c() % 3;
            u32 turn = 0;
            if (fabsf(static_cast<uCharaBase*>(mpTarget)->FUN_004e6cb4(getPos()) * MT_RAD_TO_DEG) > 45.0f) {
                if (DAT_0090dc70.FUN_0066dd6c() % 10 == 0) {
                    turn = 1;
                }
            }
            cMajiniStateSideMoveBaseNet param;
            param.unk04 = side;
            param.unk08 = turn;
            mStateManager->FUN_00518514(state, arg1, &param);
            break;
        }
        case 42:
        case 43:
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
        case 49:
        case 50:
        case 51:
        case 53:
        case 54:
        case 55:
        case 67:
        case 69:
        case 80:
        case 85:
        case 86:
        case 89: {
            cMajiniStateDamageBaseNet param;
            param.unk04 = DAT_0090dc70.FUN_0066dd6c();
            param.unk08 = DAT_0090dc70.FUN_0066dd6c() % 3;
            param.FUN_0053eb5c(this);
            mStateManager->FUN_00518514(state, arg1, &param);
            break;
        }
        case 52:
        case 57:
        case 58:
        case 59:
        case 60:
        case 63:
        case 64:
        case 65:
        case 75:
        case 76:
        case 81:
        case 82:
        case 87:
        case 90:
        case 91: {
            cMajiniStateDamageBaseNet param;
            param.unk04 = DAT_0090dc70.FUN_0066dd6c();
            param.unk08 = DAT_0090dc70.FUN_0066dd6c() % 3;
            mStateManager->FUN_00518514(state, arg1, &param);
            break;
        }
        case 73:
        case 74: {
            cMajiniStateDamageBaseNet param;
            param.unk04 = DAT_0090dc70.FUN_0066dd6c();
            param.unk08 = DAT_0090dc70.FUN_0066dd6c() % 3;
            bool on = mStateManager->unk3C != 9;
            if (on) {
                param.unk0C |= 1;
            } else {
                param.unk0C &= ~1;
            }
            mStateManager->FUN_00518514(state, arg1, &param);
            break;
        }
        case 56:
        case 68:
        case 78:
        case 79: {
            cMajiniStateDamageActionNet param;
            param.unk04 = DAT_0090dc70.FUN_0066dd6c();
            param.unk08 = DAT_0090dc70.FUN_0066dd6c() % 3;
            param.FUN_0053eb5c(this);
            param.unk10 = unk1444;
            param.unk15 = unk1449;
            param.unk14 = unk1448;
            mStateManager->FUN_00518514(state, arg1, &param);
            break;
        }
        case 61:
        case 62: {
            cMajiniStateDamageActionNet param;
            param.unk04 = DAT_0090dc70.FUN_0066dd6c();
            param.unk08 = DAT_0090dc70.FUN_0066dd6c() % 3;
            param.unk10 = unk1444;
            param.unk15 = unk1449;
            mStateManager->FUN_00518514(state, arg1, &param);
            break;
        }
        default:
            mStateManager->FUN_00518514(state, arg1, 0);
            break;
    }
}

u32 uMajini::FUN_00578564(u32* kind) {
    u32 result = 0;
    if (mpPlaga || (unk1410 & 0x100)) {
        return result;
    }
    if (FUN_004f90c4()) {
        return 0;
    }
    if (unk1430 > 0.0f || !mpTarget) {
        return result;
    }
    f32 distance = (static_cast<uCoord*>(mpTarget)->mPos - getPos()).length();
    if (distance <= mCheckSideModeRange &&
        MtAbs(FUN_004e6cb4(static_cast<uCoord*>(mpTarget)->mPos) * MT_RAD_TO_DEG) < mCheckSideModeAngle) {
        f32 front = static_cast<uCharaBase*>(mpTarget)->FUN_004e6cb4(getPos()) * MT_RAD_TO_DEG;
        if (MtAbs(front) < mCheckSideModeAngleFront) {
            if (FUN_004f8518(100) < mCheckSideModeRateFront) {
                result = FUN_004f8124(7) ? 1 : 2;
            }
        } else if (FUN_004f8518(100) < mCheckSideModeRateBack) {
            result = front >= 0.0f ? 3 : 4;
        }
    }
    *kind = result;
    return result;
}

// The angle about the y axis that a vector points at. The name is ours.
static inline f32 unkHeading(const MtVector3& way) {
    f32 x = way.x;
    f32 z = way.z;
    return atan2f(x, z);
}

void uMajini::FUN_00578718(u32 state) {
    if (unk141C & 2) {
        return;
    }
    switch (state) {
        case 79: {
            uCharaBase* target = unk1460;
            if ((unk141C & 0x400) && target) {
                FUN_00639fe4(FUN_004e6300(FUN_004e6120(target->mPos, mPos), MT_PI));
            } else {
                FUN_00639fe4(FUN_004e6300(FUN_004e6230(unkHeading(unk1140)), MT_PI));
            }
            break;
        }
        case 42:
        case 43:
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
        case 49:
        case 50:
        case 51:
        case 52:
        case 53:
        case 54:
        case 55:
        case 56:
        case 57:
        case 58:
        case 59:
        case 60:
        case 61:
        case 62:
        case 63:
        case 64:
        case 75:
        case 76:
        case 78:
        case 91: {
            uCharaBase* target = unk1460;
            if ((unk141C & 0x400) && target) {
                f32 angle = FUN_004e6120(target->mPos, mPos);
                FUN_00639fe4(unk141C & 1 ? angle : FUN_004e6300(angle, MT_PI));
            } else {
                f32 angle = FUN_004e6230(unkHeading(unk1140));
                FUN_00639fe4(unk141C & 1 ? angle : FUN_004e6300(angle, MT_PI));
            }
            break;
        }
    }
}

u32 uMajini::FUN_005788e4(u32 no) {
    if ((unk1410 & 0x100) && static_cast<u8>(no >> 8) == 0) {
        no = (no & 0xff) | 0x100;
    }
    if (unk1394 == ID_WP_SCYTHE && static_cast<u8>(no >> 8) == 0) {
        no = (no & 0xff) | 0x200;
    }
    return no;
}

void uMajini::FUN_00578a58(f32 height) {
    if (height - mPos.y >= 250.0f) {
        rAttackParam::AttackParam* attack = mAttackParam->FUN_005ad4e4(13);
        if ((getDTI()->mID & ID_CHARACTER_MASK) == ID_MAJINI_ARMED ||
            (getDTI()->mID & ID_CHARACTER_MASK) == ID_MAJINI_EVIL_BELIEVER) {
            attack = mAttackParam->FUN_005ad4e4(11);
        }
        FUN_005ec724(getSerialID(), attack, this, this, -1, DAT_008edab0);
    }
}

#ifdef NON_MATCHING
// The original returns through ip and reads unk13E4 by adding to this; here the result is in r3 and
// the member's offset is a literal.
bool uMajini::FUN_00578f30() {
    bool near = false;
    if (mpTarget) {
        f32 rangeSq = unk16E0 * unk16E0;
        if (unk13E4 == 2) {
            rangeSq = unk1704 * unk1704;
        }
        if (getDistanceSq(mPos, static_cast<uCharaBase*>(mpTarget)->getPos()) < rangeSq) {
            near = true;
        }
    }
    return near;
}
#endif

void uMajini::FUN_0057d4b8(u32 id) {
    switch (id) {
        case ID_WP_SHIELD_METAL:
            if (unk1394 == ID_WP_STUN_ROD) {
                unk1398 = id;
            }
            break;
        case ID_WP_GND_HAND_EM:
        case ID_WP_GND_FLASH_EM:
            if (unk1394 == ID_WP_STUN_ROD || unk1394 == ID_WP_COMBAT_KNIFE) {
                unk1398 = id;
            }
            break;
        case ID_WP_SHIELD_WOOD:
            if (unk1394 == ID_WP_FLAIL) {
                unk1398 = id;
            }
            break;
        default:
            unk1398 = ID_NONE;
            break;
    }
}

#ifdef NON_MATCHING
// The original places the upper half of each kind's compares after the next kind's test.
void uMajini::FUN_0057e430(u32 id) {
    unk1394 = ID_NONE;
    if ((FUN_006fc83c() & ID_CHARACTER_MASK) == ID_MAJINI) {
        switch (id) {
            case ID_NONE:
            case ID_WP_AXE:
            case ID_WP_BOTTLE:
            case ID_WP_SHOVEL:
            case ID_WP_PICKAXE:
            case ID_WP_DYNAMITE:
            case ID_WP_BOW_GUN:
                unk1394 = id;
                return;
        }
        switch (FUN_004f8518(5)) {
            case 0:
                unk1394 = ID_NONE;
                break;
            case 1:
                unk1394 = ID_WP_AXE;
                break;
            case 2:
                unk1394 = ID_WP_BOTTLE;
                break;
            case 3:
                unk1394 = ID_WP_SHOVEL;
                break;
            case 4:
                unk1394 = ID_WP_PICKAXE;
                break;
        }
    } else if ((FUN_006fc83c() & ID_CHARACTER_MASK) == ID_MAJINI_ARMED) {
        switch (id) {
            case ID_WP_STUN_ROD:
            case ID_WP_COMBAT_KNIFE:
            case ID_WP_RKT_LAUNCHER_EM:
                unk1394 = id;
                return;
        }
        switch (FUN_004f8518(2)) {
            case 0:
                unk1394 = ID_WP_STUN_ROD;
                break;
            case 1:
                unk1394 = ID_WP_COMBAT_KNIFE;
                break;
        }
    } else if ((FUN_006fc83c() & ID_CHARACTER_MASK) == ID_MAJINI_EVIL_BELIEVER) {
        switch (id) {
            case ID_NONE:
            case ID_WP_DYNAMITE2:
            case ID_WP_FLAIL:
            case ID_WP_SCYTHE:
            case ID_WP_BOW_GUN2:
            case ID_WP_RKT_LAUNCHER_EM2:
                unk1394 = id;
                return;
        }
        switch (FUN_004f8518(3)) {
            case 0:
                unk1394 = ID_NONE;
                break;
            case 1:
                unk1394 = ID_WP_FLAIL;
                break;
            case 2:
                unk1394 = ID_WP_SCYTHE;
                break;
        }
    }
}
#endif

// The angle stays within 60 degrees of level and moves by no more than 2 degrees at a time.
void uMajini::FUN_0057e368(const MtVector3& from, const MtVector3& to) {
    f32 limit = 1.0471977f;
    f32 upper = mWaistRotate.x + 0.03490659f;
    f32 lower = mWaistRotate.x - 0.03490659f;
    MtVector3 d = to - from;
    f32 y = d.y;
    d.y = 0.0f;
    f32 angle = -atan2f(y, d.length());
    if (angle > limit) {
        angle = limit;
    }
    if (angle < -limit) {
        angle = -limit;
    }
    if (angle > upper) {
        angle = upper;
    }
    if (angle < lower) {
        angle = lower;
    }
    mWaistRotate.x = angle;
}

void uMajini::vf11C() {
    if (FUN_006fc83c() == ID_MAJINI_BIGMAN) {
        unk1394 = ID_NONE;
        return;
    }
    switch (unk1394) {
        case ID_NONE:
            break;
        case ID_WP_AXE:
        case ID_WP_BOTTLE:
            unk1410 |= 8;
            break;
        case ID_WP_DYNAMITE:
        case ID_WP_DYNAMITE2:
            unk1410 |= 0x20;
            break;
        case ID_WP_STUN_ROD:
        case ID_WP_COMBAT_KNIFE:
        case ID_WP_FLAIL:
            unk1410 |= 4;
            unk1410 |= 8;
            break;
        case ID_WP_SHOVEL:
        case ID_WP_PICKAXE:
        case ID_WP_SCYTHE:
            unk1410 |= 0x10;
            break;
        case ID_WP_BOW_GUN:
        case ID_WP_BOW_GUN2:
            unk1410 |= 0x40;
            break;
        case ID_WP_RKT_LAUNCHER_EM:
        case ID_WP_RKT_LAUNCHER_EM2:
            unk1410 |= 0x80;
            break;
        default:
            unk1410 |= 8;
            break;
    }
    if (unk1398 == ID_WP_SHIELD_WOOD || unk1398 == ID_WP_SHIELD_METAL) {
        FUN_00580f18(true);
    }
    if (unk1394 != ID_NONE) {
        unk1410 |= 1;
    }
    switch (unk1394) {
        case ID_WP_AXE:
        case ID_WP_SHOVEL:
        case ID_WP_PICKAXE:
        case ID_WP_STUN_ROD:
        case ID_WP_COMBAT_KNIFE:
        case ID_WP_FLAIL:
        case ID_WP_SCYTHE:
            mpWeapon = sItem::getInstance()->FUN_0055f574(this, unk1394, false, 8);
            break;
        case ID_WP_BOTTLE:
        case ID_WP_DYNAMITE:
        case ID_WP_DYNAMITE2:
            mpWeapon = sItem::getInstance()->FUN_0055f574(this, unk1394, true, 8);
            break;
        case ID_WP_RKT_LAUNCHER_EM:
        case ID_WP_RKT_LAUNCHER_EM2:
            mpWeapon = sItem::getInstance()->FUN_0055eb64(ID_WP_RKT_LAUNCHER_EM, this, 8, 1, 0);
            if (mpWeapon) {
                mpWeapon->mLightGroup = ITEM_LIGHT_GROUP;
                mpWeapon->putDraw(false);
                mpWeapon->putMove(false);
            }
            break;
    }
    if (unk1394 == ID_WP_RKT_LAUNCHER_EM || unk1394 == ID_WP_RKT_LAUNCHER_EM2) {
        unk1390 = new (16) uLaserSight;
        if (unk1390) {
            unk1390->vf40(this, 8);
            unk1390->FUN_004f78d4(this);
            unk1390->FUN_004f5ee8(false);
            unk1390->FUN_004f5ed0(false);
            sUnit::mpInstance->FUN_0060abd4(12, unk1390, 0);
        }
    }
    switch (unk1398) {
        case ID_WP_SHIELD_METAL:
        case ID_WP_SHIELD_WOOD:
            unk138C = sItem::getInstance()->FUN_0055e89c(this, unk1398, true);
            unk138C->vf40(this, 13);
            break;
    }
}

void uMajini::vf134() {
    if (FUN_006fc83c() == ID_MAJINI_BIGMAN) {
        return;
    }
    switch (unk1394) {
        case ID_WP_BOTTLE:
            if (unk1410 & 0x10000) {
                mSwitchParts->FUN_00501ac8("BrokenBottle", 2);
            } else {
                mSwitchParts->FUN_00501ac8("Bottle", 2);
            }
            break;
        case ID_WP_DYNAMITE:
        case ID_WP_DYNAMITE2:
            mSwitchParts->FUN_00501ac8("Dynamite", 2);
            break;
        case ID_WP_RKT_LAUNCHER_EM2:
            mSwitchParts->FUN_00501ac8("Rocket", 2);
            break;
        case ID_WP_AXE:
            mSwitchParts->FUN_00501ac8("Axe", 2);
            break;
        case ID_WP_SHOVEL:
            mSwitchParts->FUN_00501ac8("Shovel", 2);
            break;
        case ID_WP_PICKAXE:
            mSwitchParts->FUN_00501ac8("Pick", 2);
            break;
        case ID_WP_BOW_GUN:
        case ID_WP_BOW_GUN2:
            mSwitchParts->FUN_00501ac8("Crossbow", 2);
            break;
        case ID_NONE:
            mSwitchParts->FUN_00501ac8("BareHand", 2);
            break;
        case ID_WP_STUN_ROD:
            mSwitchParts->FUN_00501ac8("StunRod", 2);
            if (unk1398 == ID_WP_SHIELD_METAL) {
                mSwitchParts->FUN_00501ac8("Shield", 3);
                FUN_00580f18(true);
            }
            break;
        case ID_WP_COMBAT_KNIFE:
            mSwitchParts->FUN_00501ac8("Knife", 2);
            break;
        case ID_WP_RKT_LAUNCHER_EM:
            mSwitchParts->FUN_00501ac8("RPG", 2);
            break;
        case ID_WP_FLAIL:
            mSwitchParts->FUN_00501ac8("Flail", 2);
            if (unk1398 == ID_WP_SHIELD_WOOD) {
                mSwitchParts->FUN_00501ac8("Shield", 3);
                FUN_00580f18(true);
            }
            break;
        case ID_WP_SCYTHE:
            mSwitchParts->FUN_00501ac8("Scythe", 2);
            break;
    }
}

void uMajini::vf138() {
    switch (unk139C) {
        case 0:
            mSwitchParts->FUN_00501ac8("TypeA0", 1);
            strcpy(unk13A4, "TypeA0");
            break;
        case 1:
            mSwitchParts->FUN_00501ac8("TypeA1", 1);
            strcpy(unk13A4, "TypeA1");
            break;
        case 2:
            mSwitchParts->FUN_00501ac8("TypeA2", 1);
            strcpy(unk13A4, "TypeA2");
            break;
        case 3:
            mSwitchParts->FUN_00501ac8("TypeA3", 1);
            strcpy(unk13A4, "TypeA3");
            break;
        case 4:
            mSwitchParts->FUN_00501ac8("TypeA4", 1);
            strcpy(unk13A4, "TypeA4");
            break;
        case 5:
            mSwitchParts->FUN_00501ac8("TypeA5", 1);
            strcpy(unk13A4, "TypeA5");
            break;
        case 6:
            mSwitchParts->FUN_00501ac8("TypeB0", 1);
            strcpy(unk13A4, "TypeB0");
            break;
        case 7:
            mSwitchParts->FUN_00501ac8("TypeB1", 1);
            strcpy(unk13A4, "TypeB1");
            break;
        case 8:
            mSwitchParts->FUN_00501ac8("TypeB2", 1);
            strcpy(unk13A4, "TypeB2");
            break;
        case 9:
            mSwitchParts->FUN_00501ac8("TypeB3", 1);
            strcpy(unk13A4, "TypeB3");
            break;
        case 10:
            mSwitchParts->FUN_00501ac8("TypeB4", 1);
            strcpy(unk13A4, "TypeB4");
            break;
        case 11:
            mSwitchParts->FUN_00501ac8("TypeB5", 1);
            strcpy(unk13A4, "TypeB5");
            break;
    }
}

void uMajini::FUN_0057d7fc() {
    getDTI();
    if (FUN_0057f7b8()) {
        mSwitchParts->FUN_00501ac8("Cephalo", 0);
    } else {
        char name[256];
        strcpy(name, unk13A4);
        sprintf(name, "%s_Cephalo", name);
        mSwitchParts->FUN_00501ac8(name, 1);
    }
    if (unk13E4 == 1) {
        mSwitchParts->FUN_00501ac8("BareHand", 2);
        mSwitchParts->FUN_00501ac8("", 3);
        unk1410 &= ~0xf9;
        FUN_00580f18(false);
        unk1394 = ID_NONE;
        FUN_0057e2f0(false);
        if (mpWeapon && (mpWeapon->FUN_006fc83c() == ID_WP_DYNAMITE || mpWeapon->FUN_006fc83c() == ID_WP_DYNAMITE2)) {
            mpWeapon->mMotionSe->FUN_005ad1fc();
        }
        FUN_0057e0e8();
    }
}

#ifdef NON_MATCHING
// The original has nops between the calls, where it called empty functions; which ones is not known.
void uMajini::FUN_0057d93c() {
    getDTI();
    unk1410 &= ~0xf9;
    FUN_00580f18(false);
    unk1394 = ID_NONE;
    FUN_0057e2f0(false);
    if (mpWeapon && (mpWeapon->FUN_006fc83c() == ID_WP_DYNAMITE || mpWeapon->FUN_006fc83c() == ID_WP_DYNAMITE2)) {
        mpWeapon->mMotionSe->FUN_005ad1fc();
    }
    FUN_0057e0e8();
    if (FUN_0057f7b8()) {
        mSwitchParts->FUN_00501ac8("Dubaria", 0);
    } else {
        mSwitchParts->FUN_00501ac8(unk139C & 1 ? "Duvalia(A1A3A5B1B3B5)" : "Duvalia(A0A2A4B0B2B4)", 1);
    }
    mSwitchParts->FUN_00501ac8("", 2);
    mSwitchParts->FUN_00501ac8("", 3);
}
#endif

#ifdef NON_MATCHING
// The code is the original's while enough functions of this file call this one and FUN_0057e2f0. Until then the
// compiler puts FUN_0057e2f0 in place here and loads the part sets' names from the literal pool.
void uMajini::FUN_0057e0e8() {
    if (mpWeapon) {
        if (mpWeapon->cUnit::vf0C()) {
            mpWeapon->vf3C();
        }
        mpWeapon->vf40(nullptr, -1);
        mpWeapon = nullptr;
    }
    if (unk138C) {
        if (unk138C->cUnit::vf0C()) {
            unk138C->vf3C();
        }
        unk138C->vf40(nullptr, -1);
        unk138C = nullptr;
    }
    unk1394 = ID_NONE;
    unk1398 = ID_NONE;
    mSwitchParts->FUN_00501ac8("BareHand", 2);
    mSwitchParts->FUN_00501ac8("", 3);
    unk1410 &= ~0x1ff;
    FUN_00580f18(false);
    FUN_0057e2f0(false);
}
#endif

void uMajini::FUN_0057e2f0(bool on) {
    if (on) {
        if (unk1394 == ID_WP_STUN_ROD) {
            mCharaEffect->FUN_005c4e58(21, -1, &unk1408);
        } else if (unk1410 & 0x20) {
            mCharaEffect->FUN_005c4e58(22, -1, &unk1408);
        }
    } else {
        unk1408.FUN_005c6668();
    }
}

u32 uMajini::FUN_0057e424() {
    return unk13E4;
}

void uMajini::FUN_0057e630(u32 type) {
    unk13E4 = type;
}

#ifdef NON_MATCHING
// The code is the original's. Calling sItem::getInstance gives this file a static constructor, and the original's,
// at 0073c228, sets up much more that is not written.
void uMajini::FUN_0057e77c(bool move) {
    unk138C = sItem::getInstance()->FUN_0055f574(this, unk1398, move, 13);
    unk138C->putDraw(true);
}
#endif

f32 uMajini::FUN_0057e8b0() {
    return DAT_00813c00[unk1224];
}

bool uMajini::FUN_0057e8cc() {
    bool result = false;
    u32 state = mStateManager->unk40;
    if (state == 94 || state == 96) {
        result = true;
    }
    return result;
}

f32 uMajini::FUN_0057e9c8() {
    f32 speed = DAT_008abb98;
    switch (mStateManager->unk3C) {
        case 2:
            if (DAT_008abb9c != 1.0f) {
                speed = DAT_008abb9c;
            }
            break;
        case 6:
            if (DAT_008abba0 != 1.0f) {
                speed = DAT_008abba0;
            }
            break;
        case 11:
            if (DAT_008abba4 != 1.0f) {
                speed = DAT_008abba4;
            }
            break;
        case 16:
            if (DAT_008abbac != 1.0f) {
                speed = DAT_008abbac;
            }
            break;
        case 17:
            if (DAT_008abbb0 != 1.0f) {
                speed = DAT_008abbb0;
            }
            break;
        case 13:
            if (DAT_008abba8 != 1.0f) {
                speed = DAT_008abba8;
            }
            break;
        case 18:
            if (DAT_008abbb4 != 1.0f) {
                speed = DAT_008abbb4;
            }
            break;
    }
    return speed;
}

u32 uMajini::FUN_0057ebb0() {
    return DAT_00813c84[unk1224];
}

u32 uMajini::FUN_0057ebc8() {
    u32 rank = unk1224;
    const u32* values = (FUN_006fc83c() & ID_CHARACTER_MASK) == ID_MAJINI_EVIL_BELIEVER ? DAT_00813c58 : DAT_00813c2c;
    return values[rank];
}

void uMajini::vfB4(const Unk00498bf0& hit, cCharaEffect::Handle& effect) {
    if (FUN_0057daf8(&hit)) {
        if (!(hit.unk58 & 0x8000)) {
            cCharaEffect::Handle handle;
            if (hit.unk58 & 0x1000) {
                FUN_004fb1a8(&hit, &handle);
            }
            if ((FUN_006fc83c() & ID_CHARACTER_MASK) == ID_MAJINI_ARMED) {
                if (hit.unk58 & 0x1000) {
                    mMotionSe->FUN_005ac85c(46, getPos());
                } else {
                    FUN_004fa190(24, hit, handle);
                    mMotionSe->FUN_005ac85c(45, getPos());
                }
            } else if ((FUN_006fc83c() & ID_CHARACTER_MASK) == ID_MAJINI_EVIL_BELIEVER) {
                FUN_004fa190(28, hit, handle);
            }
        }
    } else {
        if (hit.unk58 & 0x1000) {
            mMotionSe->FUN_005ac85c(43, getPos());
        } else if (hit.unk58 & 0x7f) {
            mMotionSe->FUN_005ac85c(42, getPos());
        }
        cCharaEffect::Handle* none = 0;
        if (hit.unk58 & 0x20000) {
            mCharaEffect->FUN_005c4e58(0, -1, none);
            FUN_004faa68();
        } else if (hit.unk58 & 0x20107f) {
            if (!(!mpPlaga && unk13E4 == 1 && mVitality <= 0.0f)) {
                uEnemyBase::vfB4(hit, effect);
            }
        }
    }
}

void uMajiniBigman::vfB4(const Unk00498bf0& hit, cCharaEffect::Handle& effect) {
    if (hit.unk58 & 0x20000) {
        mCharaEffect->FUN_005c4e58(0, -1, nullptr);
        mCharaEffect->FUN_005c4e58(1, -1, nullptr);
        FUN_004faa68();
    }
    if (hit.unk58 & 0x1000) {
        mMotionSe->FUN_005ac85c(43, getPos());
    } else if (hit.unk58 & 0x7f) {
        mMotionSe->FUN_005ac85c(42, getPos());
    }
    if (!(hit.unk5C & 0x10)) {
        uCharaBase::vfB4(hit, effect);
    }
}

void uMajini::FUN_0057f4b0(s32 angle) {
    MtMatrix hand = getJoint(8)->unk08;
    MtMatrix other = getJoint(13)->unk08;
    MtVector3 pos(hand.v[3].x, hand.v[3].y, hand.v[3].z);
    MtVector3 axis(hand.v[0]);
    MtVector3 dir = -axis;
    dir.x += angle * MT_DEG_TO_RAD;
    if (unk1410 & 0x40) {
        if (unk1394 == ID_WP_BOW_GUN) {
            sItem::getInstance()->FUN_00560708(this, pos, dir, hand);
        } else {
            sItem::getInstance()->FUN_005609fc(this, pos, dir, hand);
        }
    } else {
        u32 id = unk1394 == ID_WP_RKT_LAUNCHER_EM ? ID_WP_ROCKET_EM : ID_WP_ROCKET_EM2;
        uWeapon* weapon = mpWeapon;
        sItem::getInstance()->FUN_0055cce8(this, weapon, pos, dir, hand, id);
    }
}

#ifdef NON_MATCHING
// The original keeps the block that sets the answer after the test of part 2, not at its first use.
s8 uMajini::FUN_0057daf8(const Unk00498bf0* hit) {
    unk1271 = 0;
    if (!hit) {
        return unk1271;
    }
    u32 id = FUN_006fc83c();
    u32 cuts = (hit->unk58 & 0x8000) != 0;
    if (!(mpPlaga && cuts)) {
        bool blunt = false;
        if ((hit->unk58 & 0x262010) || (hit->unk5C & 0x900)) {
            blunt = true;
        }
        u8 part = vfC4(hit->unk40);
        if ((unk1410 & 0x100) && cuts) {
            unk1271 = 1;
        } else if ((id & ID_CHARACTER_MASK) == ID_MAJINI_ARMED) {
            const char* armor = "Armor00";
            if (FUN_006fc83c() >= ID_MAJINI_ARMED_SET_A) {
                switch (unk139C) {
                    case 0:
                        armor = "Armor00";
                        break;
                    case 1:
                        armor = "Armor01";
                        break;
                    case 2:
                        armor = "Armor02";
                        break;
                    case 3:
                        armor = "Armor03";
                        break;
                    case 4:
                        armor = "Armor04";
                        break;
                    case 5:
                        armor = "Armor05";
                        break;
                    case 6:
                        armor = "Armor06";
                        break;
                    case 7:
                        armor = "Armor07";
                        break;
                    case 8:
                        armor = "Armor08";
                        break;
                    case 9:
                        armor = "Armor09";
                        break;
                    case 10:
                        armor = "Armor10";
                        break;
                    case 11:
                        armor = "Armor11";
                        break;
                }
            }
            if (cuts) {
                if (mSwitchParts->FUN_00501f58(armor, 4)) {
                    unk1271 = 1;
                }
            } else if (mSwitchParts->FUN_00501f58(armor, hit->unk40)) {
                if (blunt) {
                    unk1271 = 0;
                } else if (part == 2) {
                    // the armour of these two only covers the front
                    if (id == ID_MAJINI_ARMED05 || id == ID_MAJINI_ARMED_SET_A) {
                        if (isHitFromFront(hit->unk40, *hit)) {
                            unk1271 = 1;
                        }
                    } else {
                        unk1271 = 1;
                    }
                } else if (part == 5 || part == 6) {
                    if (isHitFromFront(hit->unk40, *hit)) {
                        unk1271 = 1;
                    }
                } else {
                    unk1271 = 1;
                }
            }
        } else if (id == ID_EVIL_BELIEVER04) {
            if (cuts || (part == 2 && !blunt)) {
                unk1271 = 1;
            }
        }
    }
    return unk1271;
}
#endif

// Probably makes its first body shape larger or small again, for the parasite.
void uMajini::FUN_00580f18(bool on) {
    if (mObjectAdj->unk3C > 0 && mObjectAdj->FUN_005e9260(0)->unk8C == 1) {
        MtVector3 start = mObjectAdj->FUN_005e9260(0)->getEnd(0);
        MtVector3 end = mObjectAdj->FUN_005e9260(0)->getEnd(1);
        f32 radius = mObjectAdj->FUN_005e9260(0)->getRadius();
        const MtVector3& startAdd = DAT_008d92a8[0];
        const MtVector3& endAdd = DAT_008d92a8[1];
        if (on) {
            if (!(unk1410 & 0x100)) {
                start += startAdd;
                end += endAdd;
                radius += 20.0f;
            }
        } else if (unk1410 & 0x100) {
            start -= startAdd;
            end -= endAdd;
            radius -= 20.0f;
        }
        mObjectAdj->FUN_005e9260(0)->setEnd(0, start);
        mObjectAdj->FUN_005e9260(0)->setEnd(1, end);
        mObjectAdj->FUN_005e9260(0)->setRadius(radius);
    }
    if (on) {
        unk1410 |= 0x100;
    } else {
        unk1410 &= ~0x100;
    }
}

void uPlaga::vf78() {
    uMerceEnemy::vf78();
    mHitInfoPool->FUN_00498d10(10, FUN_00498b6c);
    for (s32 i = 0; i < mAttackCollision->unk10; i++) {
        Unk005ed758* part = mAttackCollision->FUN_005ed758(i);
        if (part) {
            part->setUnkF8(1);
        }
    }
    if (mpParent) {
        mScale = mpParent->mScale;
        if (mScale.x != 1.0f) {
            mStageAdj->unk4C = mStageAdj->unk4C * mScale.x;
            mStageAdj->unk50 = mStageAdj->unk50 * mScale.x;
        }
    }
    FUN_004f20c8(1);
}

void uPlaga::vfB4(const Unk00498bf0& hit, cCharaEffect::Handle& effect) {
    uMajini* host = FUN_00572dbc();
    if (!host) {
        return;
    }
    if (hit.unk58 & 0x1000) {
        host->FUN_004f98c0(1, 17, &hit, &host->unk1278);
        if (host->mpPlaga) {
            host->mpPlaga->mMotionSe->FUN_005ac85c(43, host->getPos());
        }
    } else if (hit.unk58 & 0x7f) {
        host->FUN_004fa030(17, &hit, &host->unk1278);
        if (host->mpPlaga) {
            host->mpPlaga->mMotionSe->FUN_005ac85c(42, host->getPos());
        }
    }
}

uMajini* uPlaga::FUN_00572dbc() {
    if (!unk1384) {
        unk1384 = static_cast<uMajini*>(mpParent);
    }
    return unk1384;
}

void uPlaga::vf8C() {
    uMerceEnemy::vf8C();
}

Unk004e8b24List uMouth::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008abd10);
    return list;
}

} // namespace mercs
