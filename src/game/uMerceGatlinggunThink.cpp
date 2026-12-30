#include "game/uMerceGatlinggunThink.h"

#include "engine/MtMath.h"
#include "engine/MtNullptr.h"
#include "engine/Unk0066de50.h"
#include "game/FrameTime.h"
#include "game/Unk004e6120.h"
#include "game/cCharaStateManager.h"
#include "game/cFightCollision.h"
#include "game/cGameFlags.h"
#include "game/cMerceGatlinggunStateNet.h"
#include "game/classId.h"
#include "game/getPosition.h"
#include "game/sEnemy.h"
#include "game/uPlayer.h"
#include "nex/Unk0039b810.h"

namespace mercs {

uMerceGatlinggunThink::MyDTI uMerceGatlinggunThink::DTI("uMerceGatlinggunThink", dtiOf<uMerceThink>(),
                                                        sizeof(uMerceGatlinggunThink), 0, 0, 0, 1);

#ifdef NON_MATCHING
// The original makes the zero of unk68 before it stores the address of the table of virtual functions, so the
// zero is in another register.
uMerceGatlinggunThink::uMerceGatlinggunThink(uCharaBase* chara) : unk68(0), unk84(0.0f), unk9C(false) {
    if (chara) {
        unk38 = chara;
        unk34 = chara->unkCC0;
        unk68 = static_cast<uMerceGatlinggun*>(chara);
    }
}
#endif

#ifdef NON_MATCHING
// As in the constructor above, the zero is in another register.
MT_NEW_INSTANCE(uMerceGatlinggunThink)
#endif

uMerceGatlinggunThink::~uMerceGatlinggunThink() {
}

void uMerceGatlinggunThink::vf4C(u32 no, u32 arg, const void* param) {
    unk48 = 0.0f;
    if (Unk008d5820::getInstance()->find(cGameFlags<Enemy>::DTI)->vf28(0)) {
        switch (no) {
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
                break;
            default:
                no = 0;
                break;
        }
    }
    u32 next = FUN_0052ee00(no);
    switch (next) {
        case 0:
        case 1:
            uMerceThink::vf4C(next, 0, nullptr);
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14: {
            cMerceGatlinggunStateBaseNet net;
            MtVector3 pos = unk68->getUnk1128();
            net.unk04.FUN_0054eafc(pos);
            net.unk0A.set(unk68->unk1124);
            net.unk0C = unk9C;
            uMerceThink::vf4C(next, 0, &net);
            break;
        }
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28: {
            cMerceGatlinggunStateDamageNet net;
            net.unk04 = unk68->unk14D0 & 0xf;
            net.unk05 = unk68->unk14D4 & 0xf;
            net.unk06 = unk68->unk14D8;
            uMerceThink::vf4C(next, 0, &net);
            break;
        }
        default:
            uMerceThink::vf4C(next, 0, nullptr);
            break;
    }
}

#ifdef NON_MATCHING
// The original compares unk44 and the target the other way round and keeps the address of the table of virtual
// functions in another register.
void uMerceGatlinggunThink::vf58() {
    setStep(0);
    unk70 = 0.0f;
    unk8C = 0.0f;
    unk90 = 0;
    unk91 = 0;
    unk6C = 1;
    unk74 = 0;
    unk88 = 0.0f;
    unk92 = 0;
    if (unk68->mpTarget != unk44) {
        vf44(static_cast<uCharaBase*>(unk68->mpTarget));
    }
    unk94 = 0;
    unk98 = 0.0f;
    unk9C = false;
    unkA0 = 0.0f;
}
#endif

void uMerceGatlinggunThink::vf5C() {
    runOpeningSteps();
}

void uMerceGatlinggunThink::vf54() {
}

void uMerceGatlinggunThink::FUN_0052f530() {
    u32 no = 0;
    switch (unk40) {
        case 7:
            no = unk68->mStateManager->unk3C;
            break;
        default:
            no = unk40;
            break;
        case 6: {
            if (FUN_0052f058() && unk40 != 6) {
                no = unk40;
                break;
            }
            unk74 = false;
            if (!unk68->mpTarget) {
                break;
            }
            unk74 = !unk68->FUN_004f1ea0(unk68->mPos, static_cast<uCoord*>(unk68->mpTarget)->mPos);
            MtVector3 pos = copyPosition(unk68);
            MtVector3 targetPos = copyPosition(static_cast<uCoord*>(unk68->mpTarget));
            f32 height = fabsf(pos.y - targetPos.y);
            if (unk74 == true && height <= 180.0f) {
                if (unk68->FUN_004fc714(pos, targetPos, unk68->getAngle().y) == 3) {
                    no = 5;
                    break;
                }
                if (unk70 <= 120.0f) {
                    no = 4;
                    break;
                }
                if (unk70 <= 45.0f && DAT_0090dc70.FUN_0066dd6c() & 1) {
                    no = 4;
                    break;
                }
                if (unk70 <= 310.0f) {
                    DAT_0090dc70.FUN_0066dd6c();
                }
            }
            if (unk70 > 630.0f) {
                if (unk70 > 1000.0f) {
                    no = 3;
                    unk91 = 1;
                    break;
                }
                if (FUN_004e6bec(pos, targetPos, static_cast<uCoord*>(unk68->mpTarget)->getAngle().y,
                                 160.0f * MT_DEG_TO_RAD)) {
                    if (unk91) {
                        no = 3;
                        break;
                    }
                    if (!unk90) {
                        unk8C = 240.0f;
                        unk90 = 1;
                    }
                } else {
                    unk90 = 0;
                    unk91 = 0;
                }
            } else {
                unk90 = 0;
                unk91 = 0;
            }
            if (unk70 > 630.0f) {
                no = 3;
                break;
            }
            no = 2;
            break;
        }
    }
    vf4C(no, 0, nullptr);
}

bool uMerceGatlinggunThink::FUN_00530234() {
    if (unk68->unkD34 & 0x40) {
        vf4C(1, 0, nullptr);
        unk68->FUN_004f3bbc(nullptr);
        return false;
    }
    unk94++;
    if (unk94 > 1) {
        unk94 = 0;
    }
    if (unk94 == 0) {
        if (FUN_00530d74()) {
            return true;
        }
    } else if (unk94 == 1) {
        if (FUN_0052f058()) {
            return true;
        }
    }
    if (FUN_0052f7b0()) {
        return false;
    }
    if (unk68->mpTarget && !(unkA0 >= 0.0f)) {
        MtVector3 from = copyPosition(unk68);
        uCharaBase* target = static_cast<uCharaBase*>(unk68->mpTarget);
        MtVector3 to = copyPosition(target);
        unk9C = unk68->FUN_004f1ea0(from, to);
        unkA0 = 5.0f;
        vf4C(2, 0, nullptr);
        return true;
    }
    return FUN_004fd9f4(unk68, 2);
}

bool uMerceGatlinggunThink::vf80(u32& no) {
    bool changed = false;
    switch (no) {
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

bool uMerceGatlinggunThink::FUN_005306e4() {
    if (unk68->unkD34 & 0x40) {
        vf4C(1, 0, nullptr);
        unk68->FUN_004f3bbc(nullptr);
        return false;
    }
    unk94++;
    if (unk94 > 1) {
        unk94 = 0;
    }
    if (unk94 == 0) {
        if (FUN_00530d74()) {
            return true;
        }
    } else if (unk94 == 1) {
        if (FUN_0052f058()) {
            return true;
        }
    }
    if (!FUN_0052f7b0() && unk68->mpTarget && !(unkA0 >= 0.0f)) {
        MtVector3 from = copyPosition(unk68);
        uCharaBase* target = static_cast<uCharaBase*>(unk68->mpTarget);
        MtVector3 to = copyPosition(target);
        unk9C = unk68->FUN_004f1ea0(from, to);
        unkA0 = 5.0f;
        vf4C(2, 0, nullptr);
        return true;
    }
    return false;
}

void uMerceGatlinggunThink::vf10(MtPropertyList* list) {
    uMerceThink::vf10(list);
}

u32 uMerceGatlinggunThink::vf70() {
    u32 no = -1;
    if (unk68->unk1194 & 0x100) {
        return no;
    }
    if (unk68->unk1194 & 0x40000) {
        return no;
    }
    if (unk68->unk1194 & 0x800) {
        return no;
    }
    return 29;
}

#ifdef NON_MATCHING
// The same instructions, with the two registers that hold 0 and 1 swapped.
void uMerceGatlinggunThink::vf74() {
    unk68 = static_cast<uMerceGatlinggun*>(unk38);
    unk6C = unk68->mStateManager->unk3C;
    FUN_005308fc();
    if (FUN_0052e830()) {
        unk3D = true;
    } else {
        unk3D = false;
    }
    if (unk3D == true) {
        unk3D = false;
        unk3C = 1;
        FUN_0052f530();
    }
}
#endif

#ifdef NON_MATCHING
// The same number of instructions: the original loads the 1.0 of toSeconds before the number of frames and uses
// other registers for the two places.
void uMerceGatlinggunThink::FUN_005308fc() {
    f32 frames = unk68->getDeltaTime();
    unk48 += frames;
    unk88 -= frames;
    if (unk88 <= 0.0f) {
        unk88 = 0.0f;
    }
    unk98 -= frames;
    if (unk98 <= 0.0f) {
        unk98 = 0.0f;
    }
    if (unk90 == 1) {
        unk8C -= frames;
        if (unk8C < 0.0f) {
            unk8C = 0.0f;
            unk90 = 0;
            unk91 = 1;
        }
    }
    if (unkA0 >= 0.0f) {
        unkA0 -= toSeconds(unk68->getDeltaTime());
    }
    if (unk68->mpTarget) {
        unk70 = (copyPosition(unk68) - copyPosition(static_cast<uCharaBase*>(unk68->mpTarget))).length();
    }
}
#endif

bool uMerceGatlinggunThink::vf84() {
    bool result = false;
    switch (unk68->mStateManager->unk3C) {
        case 15:
        case 16:
        case 17:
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
            result = true;
            break;
    }
    return result;
}

void uMerceGatlinggunThink::vf78() {
}

u32 uMerceGatlinggunThink::vf7C(u32 no) {
    if (no <= 18) {
        no = 1;
        unk68->FUN_004f3bbc(0);
    }
    return no;
}

bool uMerceGatlinggunThink::FUN_00530c68() {
    if (unk68->unk1150) {
        uCharaBase* target = static_cast<uCharaBase*>(unk68->mpTarget);
        if (target && isPlayerId(target->getDTI()->mID) && static_cast<uPlayer*>(unk68->mpTarget)->mActiveStatus == 2) {
            vf40(15);
            return true;
        }
        if (unk68->unk14E0) {
            unk68->unk14E0 = false;
            if (unk68->FUN_004f8124(7)) {
                vf40(15);
                return true;
            }
            vf40(4);
            return true;
        }
        unk88 = 30.0f;
        vf40(6);
        return true;
    }
    return false;
}

#ifdef NON_MATCHING
// Thirteen instructions short: the original makes each of the tests of the player into a value and then tests
// it, calls on the player something that returns true and was removed, and keeps two zeros apart.
bool uMerceGatlinggunThink::FUN_00530d74() {
    for (s32 i = 0; i < 2; i++) {
        uCharaBase* player = unk68->FUN_004fcd1c(i);
        if (player && player->cUnit::vf0C() && !player->isUnkCB0() && !player->isFlag(2)) {
            MtVector3 from(unk68->unkB0.v[3]);
            MtVector3 to = getPosition(player);
            MtVector3 offset = from - to;
            if (offset.lengthSq() <= 40000.0f && !unk68->FUN_004f1ea0(from, to)) {
                u32 no = 16;
                if (unk68->FUN_004fc714(from, to, unk68->getAngle().y) == 3) {
                    no = 17;
                }
                vf40(no);
                return true;
            }
        }
    }
    return false;
}
#endif

#ifdef NON_MATCHING
// The original sets the zero of the last argument of vf4C before the switch tests for 29, and copies that register
// in case 29.
void uMerceGatlinggunThink::vf60() {
    unk6C = unk68->mStateManager->unk3C;
    switch (unk6C) {
        case 29:
            if (unk68->unk1194 & 0x800000) {
                const MtObject* none = 0;
                if (unk68->getMotion(0)->mSequence[0] & 0x800000) {
                    unk68->mDamageCollision->FUN_005ed648();
                    if (unk68->FUN_006fcb84()) {
                        vf4C(30, 0, none);
                    }
                }
            }
            break;
        case 30:
        case 0x80000000:
            break;
        default:
            if (unk68->unk1150) {
                vf4C(29, 0, nullptr);
            }
            break;
    }
    uMerceThink::vf60();
}
#endif

void uMerceGatlinggunThink::vf68() {
    FUN_004fd8d4();
    if (!FUN_004fda6c(unk68)) {
        FUN_004fd31c();
    }
}

#ifdef NON_MATCHING
// The original tests the flags 0x1000 and 0x2000 one after the other where this tests both at once, keeps the zero
// and the one that it stores in each other's registers, and returns 25 to 27 through one common end.
u32 uMerceGatlinggunThink::vf6C() {
    u32 no = -1;
    if (unk68->unk1194 & 0x100) {
        return no;
    }
    if (unk68->unk1194 & 2) {
        return no;
    }
    if (!(unk68->mVitality > 0.0f)) {
        return no;
    }
    if (unk68->unk1188 & 1) {
        if (unk68->unk1188 & 0x40000) {
            return no;
        }
        if (unk68->unk1188 & 0x1000 || unk68->unk1188 & 0x2000) {
            if (unk68->unk14D0) {
                unk68->unk14D0++;
            }
            return unk68->unk1138 == 2 ? 22 : 21;
        }
        if (unk68->unk14D0) {
            unk68->unk14D0++;
        }
        return 25;
    }
    if (unk68->unk14D0 > 1 && !(unk68->unk1188 & 0x80000)) {
        unk68->unk14D0 = 0;
        unk68->unk14D4 = 0;
        unk68->unk14D8 = 0;
    }
    if (unk68->unk1194 & 0x400000) {
        return no;
    }
    if (unk68->unk1194 & 0x40000) {
        return no;
    }
    if (unk68->unk1188 & 0x20000 && !(unk68->unk1188 & 8) && !(unk68->unk1188 & 0x4000) && !(unk68->unk1188 & 0x20) &&
        !(unk68->unk1188 & 0x10)) {
        unk68->unk14D0 = 1;
        unk68->unk14D8 = 2;
        return 25;
    }
    if (!(unk68->unk1188 & 0x400)) {
        return no;
    }
    if (!(unk68->unk1188 & 0x4000)) {
        if (unk68->unk1188 & 0x20) {
            return unk68->unk1138 == 2 ? 24 : 23;
        }
        if (unk68->unk1188 & 8 || unk68->unk1139 == 5 || unk68->unk1139 == 6) {
            unk68->unk14D0 = 1;
            unk68->unk14D8 = 1;
            return 27;
        }
    }
    unk68->unk14D0 = 1;
    unk68->unk14D8 = 0;
    return 26;
}
#endif

#ifdef NON_MATCHING
// Two instructions more: the original copies where the target is one part at a time, and reads unk1188 and
// unk1140 through registers in another way.
u32 uMerceGatlinggunThink::FUN_0052ee00(u32 no) {
    if (!unk68->mpTarget) {
        unk68->setUnk1124(unk68->getAngle().y);
        return no;
    }
    switch (no) {
        case 0:
            if (unk34 == 1) {
                unk68->FUN_004f87e0(getPosition(static_cast<uCharaBase*>(unk68->mpTarget)), 0);
            } else {
                unk68->setUnk1124(unk68->getAngle().y);
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
            break;
        case 18:
        case 19:
        case 20:
            unk68->FUN_004f87e0(getPosition(static_cast<uCharaBase*>(unk68->mpTarget)), 0);
            unk68->setUnk1128(getPosition(static_cast<uCharaBase*>(unk68->mpTarget)));
            break;
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
            if (unk68->unk1188 & 1) {
                unk68->setUnk1124(static_cast<uCharaBase*>(unk68->mpTarget)->getAngle().y + MT_PI);
            } else {
                const MtVector3& way = unk68->unk1140;
                unk68->setUnk1124(FUN_004e6230(atan2f(way.x, way.z)) + MT_PI);
            }
            break;
    }
    return no;
}
#endif

} // namespace mercs
