#include "game/uMerceBuiKichwaThink.h"
#include "engine/MtMath.h"
#include "engine/MtMatrix.h"
#include "engine/MtNullptr.h"
#include "engine/Unk0066de50.h"
#include "game/FrameTime.h"
#include "game/cCharaStateManager.h"
#include "game/cGameFlags.h"
#include "game/cMerceBuiKichwaStateNet.h"
#include "game/classId.h"
#include "game/getDistanceSq.h"
#include "game/getPosition.h"
#include "game/sEnemy.h"
#include "game/sPlayer.h"
#include "game/uPlayer.h"

namespace mercs {

// NON_MATCHING: the same instructions but for the loop over unkA0, where the original adds each member's offset to
// the element's address and this moves the address to the array first.
#ifdef NON_MATCHING
uMerceBuiKichwaThink::uMerceBuiKichwaThink(uCharaBase* chara) {
    init();
    if (chara) {
        unk38 = chara;
        unk34 = chara->unkCC0;
        unk68 = static_cast<uMerceBuiKichwa*>(chara);
    }
}
#endif

MT_NEW_INSTANCE(uMerceBuiKichwaThink)

// NON_MATCHING: the loop differs as above, and the zero for unk68 is stored elsewhere.
#ifdef NON_MATCHING
uMerceBuiKichwaThink::uMerceBuiKichwaThink() : unk95(false) {
    init();
}
#endif

uMerceBuiKichwaThink::~uMerceBuiKichwaThink() {
}

void uMerceBuiKichwaThink::vf10(MtPropertyList* list) {
    uMerceThink::vf10(list);
}

void uMerceBuiKichwaThink::vf5C() {
    runOpeningSteps();
}

void uMerceBuiKichwaThink::FUN_0052aaa8(const MtVector3& from, const MtVector3& to) {
    MtVector3 offset = to - from;
    unk68->setUnk1124(atan2f(offset.x, offset.z));
}

// NON_MATCHING: one instruction short. The original compares the first length with 300 in core registers, and uses
// other registers throughout.
#ifdef NON_MATCHING
// Whether a point is within a range of another on the ground and near its height. The name is ours.
static inline bool isWithin(const MtVector3& to, const MtVector3& from, f32 range, f32 height) {
    MtVector3 offset = to - from;
    f32 rise = offset.y;
    offset.y = 0.0f;
    return sqrtf(offset.lengthSq()) < range && fabsf(rise + 15.0f) < height;
}

bool uMerceBuiKichwaThink::FUN_0052aad8(f32 ahead, f32 range, f32 height) {
    if (unk8C == true) {
        uCharaBase* target = static_cast<uCharaBase*>(unk68->mpTarget);
        if (target && isWithin(getPosition(target), getPosition(unk68), 300.0f, height)) {
            return true;
        }
    }
    return isWithin(unk78, project(unk68->unkB0, MtVector3(0.0f, 0.0f, ahead)), range, height);
}
#endif

// NON_MATCHING: the original's frame is 48 bytes smaller, as it uses the room of the two positions of the height
// test again for those of the last test, and it keeps this and the target in each other's registers.
#ifdef NON_MATCHING
bool uMerceBuiKichwaThink::FUN_0052ac7c(bool now) {
    uPlayer* target = static_cast<uPlayer*>(unk68->mpTarget);
    if (!sPlayer::getInstance()->FUN_00572fec(target) || target->isFlag(1)) {
        return false;
    }
    if (!now) {
        if (unk138 > 0.0f) {
            return false;
        }
        unk138 = 0.5f;
    }
    if (target->mActiveStatus == 2 || target->mActiveStatus == 3 ||
        !sEnemy::getInstance()->FUN_00570b90(target->getSerialID(), unk68->getSerialID(), false)) {
        unk134 = 0.0f;
        return false;
    }
    if (!(unk3C == true && !unk68->mStateManager->unk3C && unk130 >= 4 &&
          !(fabsf(copyPosition(target).y - copyPosition(unk68).y) > 150.0f) &&
          !unk68->FUN_004f1ea0(MtVector3(unk68->mPos), MtVector3(target->mPos)) &&
          !(fabsf(FUN_004e6390(copyPosition(target), copyPosition(unk68), target->getAngle().y)) >
            120.0f * MT_DEG_TO_RAD))) {
        return false;
    }
    return true;
}
#endif

// NON_MATCHING: the same instructions, but the new state and the position packed into it lie in each other's places on
// the stack, and the original loads both times of the last case of the second switch before it stores either.
#ifdef NON_MATCHING
void uMerceBuiKichwaThink::vf4C(u32 no, u32 arg, const void* param) {
    unk160 = false;
    unk161 = false;
    if (Unk008d5820::getInstance()->find(cGameFlags<Enemy>::DTI)->vf28(0)) {
        switch (no) {
            case 0:
            case 1:
            case 11:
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
                break;
            default:
                no = 0;
                break;
        }
    }
    switch (no) {
        case 0:
            unk48 = 0.5f;
            unk70 = 4.0f;
            break;
        case 2:
            unk48 = 0.6f;
            unk70 = 4.0f;
            break;
        default:
            unk48 = 8.0f;
            unk70 = 15.0f;
            if (no == 12) {
                uPlayer* target = static_cast<uPlayer*>(unk68->mpTarget);
                if (sPlayer::getInstance()->FUN_00572fec(target)) {
                    setDestination(copyPosition(target));
                    FUN_0052aaa8(copyPosition(unk68), copyPosition(target));
                }
            }
            break;
    }
    switch (no) {
        case 2:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 12:
        case 29: {
            cMerceBuiKichwaStateBaseNet net;
            net.unk04.FUN_00548e0c(unk68->getUnk1128());
            net.unk0A.set(unk68->unk1124);
            net.unk0C = unk95;
            uMerceThink::vf4C(no, DAT_0090dc70.FUN_0066dd6c(), &net);
            break;
        }
        case 13:
        case 14:
        case 23:
        case 24:
            uMerceThink::vf4C(no, 0, nullptr);
            break;
        default:
            uMerceThink::vf4C(no, 0, nullptr);
            break;
    }
}
#endif

u32 uMerceBuiKichwaThink::FUN_0052aee4() {
    u32 no = 0;
    if (unk3C && unk68->mpTarget) {
        uCharaBase* target = static_cast<uCharaBase*>(unk68->mpTarget);
        setDestination(copyPosition(target));
        FUN_0052aaa8(copyPosition(unk68), copyPosition(target));
        if (isTurnOver(45.0f * MT_DEG_TO_RAD)) {
            no = FUN_0052b164(no);
        }
    }
    return no;
}

u32 uMerceBuiKichwaThink::FUN_0052b00c() {
    u32 no = 2;
    FUN_0052bbe8(false);
    setDestination(getUnk78());
    FUN_0052aaa8(copyPosition(unk68), getUnk78());
    if (isTurnOver(30.0f * MT_DEG_TO_RAD)) {
        unk144 = 0;
        unk140 = no;
        unk148 = MtVector3(unk68->getUnk1128());
        unk158 = unk68->unk1124;
        no = FUN_0052b164(no);
    }
    return no;
}

u32 uMerceBuiKichwaThink::FUN_0052b164(u32 no) {
    f32 turn = getTurn();
    if (fabsf(turn) > 150.0f * MT_DEG_TO_RAD) {
        return 8;
    }
    return turn >= 0.0f ? 6 : 7;
}

void uMerceBuiKichwaThink::vf54(uMerceEnemy* enemy, const Unk00498bf0* hit) {
}

bool uMerceBuiKichwaThink::vf80(u32& no) {
    bool changed = false;
    switch (no) {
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
            break;
        default:
            if (no != unk68->mStateManager->unk3C) {
                no = 1;
                unk68->FUN_004f1e90(0x800);
                unk68->FUN_004f3bbc(0);
                vf48();
                changed = true;
            }
            break;
    }
    return changed;
}

u32 uMerceBuiKichwaThink::FUN_0052b254() {
    uCharaBase* target = static_cast<uCharaBase*>(unk68->mpTarget);
    if (!target || !isPlayerId(target->getDTI()->mID)) {
        return FUN_0052aee4();
    }
    u32 no = 12;
    setDestination(copyPosition(target));
    FUN_0052aaa8(copyPosition(unk68), copyPosition(target));
    if (isTurnOver(30.0f * MT_DEG_TO_RAD)) {
        unk140 = 12;
        unk144 = 1;
        unk148 = MtVector3(unk68->getUnk1128());
        unk158 = unk68->unk1124;
        no = FUN_0052b164(no);
    }
    return no;
}

u32 uMerceBuiKichwaThink::FUN_0052b3fc() {
    unk8C = true;
    FUN_0052bbe8(true);
    u32 no = 2;
    if (!unk3C) {
        return no;
    }
    setDestination(getUnk78());
    FUN_0052aaa8(copyPosition(unk68), getUnk78());
    if (FUN_0052aad8(0.0f, 100.0f, 45.0f)) {
        return FUN_0052aee4();
    }
    if (isTurnOver(30.0f * MT_DEG_TO_RAD)) {
        unk144 = 0;
        unk140 = no;
        unk148 = MtVector3(unk68->getUnk1128());
        unk158 = unk68->unk1124;
        no = FUN_0052b164(no);
    }
    return no;
}

void uMerceBuiKichwaThink::vf58() {
    setStep(0);
    unk3C = 0;
    unk68->FUN_004fab58();
    FUN_0052bbe8(true);
}

// NON_MATCHING: eight instructions long, in how the turned offset is added to the position.
#ifdef NON_MATCHING
void uMerceBuiKichwaThink::FUN_0052bbe8(bool now) {
    if (unk8C) {
        if (now) {
            unk88 = 0.0f;
        } else {
            unk88 -= toSeconds(unk68->mDeltaTime);
        }
        if (unk88 <= 0.0f) {
            unk88 = 4.0f;
            MtVector3 offset = DAT_008edab0;
            MtVector3 pos = unk78;
            uCharaBase* target = static_cast<uCharaBase*>(unk68->mpTarget);
            if (!target) {
                pos = getPosition(unk68);
            } else {
                MtVector3 gap = pos - getPosition(target);
                gap.y = 0.0f;
                if (now || sqrtf(gap.lengthSq()) >= 400.0f) {
                    pos = getPosition(target);
                }
            }
            MtMatrix turn;
            rotationY(0.0f, turn);
            unk78 = pos + rotate(offset, turn);
            unk95 = target && unk68->FUN_004f1ea0(getPosition(unk68), getPosition(target));
        }
    }
}
#endif

bool uMerceBuiKichwaThink::vf84() {
    bool is = false;
    switch (unk68->mStateManager->unk3C) {
        case 11:
        case 17:
        case 18:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 28:
            is = true;
            break;
    }
    return is;
}

// NON_MATCHING: four words short. The original takes the offsets of the enemy's members from the literal pool where
// this adds 0x1000 to the enemy first.
#ifdef NON_MATCHING
u32 uMerceBuiKichwaThink::vf70() {
    u32 no = -1;
    unk140 = -1;
    if (!(unk68->unk1194 & 2)) {
        switch (unk68->mStateManager->unk3C) {
            case 13:
            case 15:
                no = unk68->unk1187 ? 19 : 23;
                break;
            case 14:
            case 16:
                no = unk68->unk1187 ? 19 : 24;
                break;
            case 17:
            case 18:
            case 19:
            case 21:
            case 22:
            case 23:
            case 24:
            case 25:
            case 26:
            case 27:
                break;
            default:
                if (unk68->unk1187) {
                    no = 26;
                } else {
                    // Probably turns toward or away from what hit it.
                    MtVector3 from = unk68->unk1140 * -1.0f;
                    MtVector3 angle = unk68->getAngle();
                    f32 turn = FUN_004e6230(atan2f(from.x, from.z) - angle.y);
                    if (unk68->unk1138 == 1) {
                    } else if (unk68->unk1138 == 2) {
                        turn += MT_PI;
                    }
                    angle.y = FUN_004e6230(angle.y + turn);
                    unk68->FUN_00639878(angle);
                    no = unk68->unk1138 == 2 ? 22 : 21;
                }
                break;
        }
    }
    return no;
}
#endif

void uMerceBuiKichwaThink::vf78() {
}

u32 uMerceBuiKichwaThink::vf7C(u32 no) {
    switch (no) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 29:
            no = 1;
            unk68->FUN_004f3bbc(0);
            unk140 = -1;
            break;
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
            break;
    }
    return no;
}

s32 uMerceBuiKichwaThink::FUN_0052c950(const MtVector3& pos) {
    f32 distance = getDistanceSq(getPosition(unk68), pos);
    for (s32 i = 5; i > 0; i--) {
        if (distance < DAT_008ac130[i]) {
            return i;
        }
    }
    return 0;
}

void uMerceBuiKichwaThink::vf74() {
    if (!unk68->mpTarget) {
        unk3C = 0;
    } else {
        unk3C = 1;
    }
    unk130 = 0;
    uCharaBase* target = static_cast<uCharaBase*>(unk68->mpTarget);
    if (target) {
        unk130 = FUN_0052c950(copyPosition(target));
    }
    unk3D = FUN_0052a3dc();
    if (unk3D) {
        FUN_0052ca04();
    }
}

// NON_MATCHING: the original takes the address of DAT_00814400 as 16 bytes before DAT_00814410, so it had both
// tables in this file. It also keeps the number in r0.
#ifdef NON_MATCHING
void uMerceBuiKichwaThink::FUN_0052ca04() {
    unk3D = false;
    u32 no = 0;
    switch (unk40) {
        case 8: {
            const s32(*table)[2] = DAT_00814410;
            s32 count = 2;
            if (!unk3C) {
                table = DAT_00814400;
            } else {
                switch (unk130) {
                    case 3:
                        table = DAT_00814420;
                        break;
                    case 4:
                        table = DAT_00814430;
                        count = 3;
                        break;
                    case 5:
                        table = DAT_008143f8;
                        count = 1;
                        break;
                }
            }
            s32 value = unk68->FUN_004f8518(100);
            u32 kind = 0;
            s32 total = 0;
            for (s32 i = 0; i < count; i++, table++) {
                total += (*table)[1];
                if (total >= value) {
                    kind = (*table)[0];
                    break;
                }
            }
            switch (kind) {
                case 0:
                    no = FUN_0052aee4();
                    break;
                case 1:
                    no = FUN_0052b3fc();
                    break;
                case 2:
                    if (FUN_0052ac7c(true)) {
                        no = FUN_0052b254();
                    } else {
                        no = FUN_0052b3fc();
                    }
                    break;
            }
            break;
        }
        case 2:
            if (FUN_0052ac7c(true)) {
                no = FUN_0052b254();
                break;
            }
        case 1:
            no = FUN_0052b3fc();
            break;
        case 3:
            no = FUN_0052b00c();
            break;
        case 4:
            if (unk68->mpTarget) {
                no = unk68->FUN_004f8124(7) ? 4 : 3;
                break;
            }
        case 0:
            no = FUN_0052aee4();
            break;
        case 5:
            unk68->unk1128 = unk168;
            unk68->unk1124 = unk178;
            no = 9;
            break;
        case 6:
            unk68->unk1128 = unk168;
            unk68->unk1124 = unk178;
            no = 10;
            break;
        case 7:
            unk68->unk1128 = unk168;
            unk68->unk1124 = unk178;
            no = 29;
            break;
    }
    vf4C(no, 0, nullptr);
}
#endif

void uMerceBuiKichwaThink::FUN_0052cc74() {
    unk68->unk1128 = unk148;
    unk68->setUnk1124(FUN_004e6230(unk158));
    uCharaBase* target = static_cast<uCharaBase*>(unk68->mpTarget);
    switch (unk144) {
        case 0:
            break;
        case 1:
            if (target) {
                setDestination(copyPosition(target));
                FUN_0052aaa8(copyPosition(unk68), copyPosition(target));
            }
            break;
    }
    vf4C(unk140, 0, 0);
    unk140 = -1;
}

void uMerceBuiKichwaThink::vf60() {
    uMerceBuiKichwa* enemy = unk68;
    unk6C = enemy->mStateManager->unk3C;
    switch (unk6C) {
        case 0:
        case 1: {
            u32 no = 25;
            vf4C(no, 0, nullptr);
            break;
        }
        case 17:
        case 18:
        case 19:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
            break;
        default:
            if (enemy->unk1150) {
                unk140 = -1;
                u32 no = vf70();
                if (no == -1) {
                    no = 25;
                }
                vf4C(no, 0, nullptr);
            }
            break;
    }
    uMerceThink::vf60();
}

// NON_MATCHING: two words. The original loads 1.0 before the enemy's address.
#ifdef NON_MATCHING
void uMerceBuiKichwaThink::vf68() {
    FUN_004fd8d4();
    f32 time = toSeconds(unk68->mDeltaTime);
    if (!unk68->FUN_004f20fc()) {
        unk48 = 8.0f;
        unk70 = 15.0f;
        unk134 = 5.0f;
        unk138 = 5.0f;
        unk13C = 5.0f;
    } else {
        if (unk48 > 0.0f) {
            unk48 -= time;
        }
        if (unk70 > 0.0f) {
            unk70 -= time;
        }
        if (unk134 > 0.0f) {
            unk134 -= time;
        }
        if (unk138 > 0.0f) {
            unk138 -= time;
        }
        if (unk13C > 0.0f) {
            unk13C -= time;
        }
    }
    if (!FUN_004fda6c(unk68)) {
        FUN_004fd31c();
    }
}
#endif

} // namespace mercs
