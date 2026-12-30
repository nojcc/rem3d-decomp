#include "game/uMercePunisherThink.h"
#include "engine/sCollision.h"
#include "game/FrameTime.h"
#include "game/cCharaStateManager.h"
#include "game/classId.h"
#include "game/getPosition.h"
#include "game/sNetworkManage.h"
#include "game/uPlayer.h"

namespace mercs {

// The DTI of the player's state while the enemy holds them up (cMercePunisherStateAtkHang_PL::DTI).
extern const MtDTI DAT_008daed0;

// NON_MATCHING: the original loads the zero of the constructor's members before it stores the vtable pointer.
#ifdef NON_MATCHING
MT_NEW_INSTANCE(uMercePunisherThink)
#endif

void uMercePunisherThink::vf78() {
    updateEnemy();
}

void uMercePunisherThink::vf58() {
    uCharaBase* target = 0;
    setStep(0);
    vf44(target);
}

void uMercePunisherThink::vf5C() {
    runOpeningSteps();
}

// NON_MATCHING: the original switches through a table of 31 entries, where this compares and branches, and keeps one
// zero in a saved register for both arguments of vf4C(21) and the result after it.
#ifdef NON_MATCHING
bool uMercePunisherThink::FUN_00522acc() {
    unk6C = unk68->mStateManager->unk3C;
    switch (unk6C) {
        case 0:
            return FUN_00523fc0();
        case 1:
        case 2:
            return FUN_00524118();
        case 9:
            if (unk68->getMotion(0)->mSequence[0] & 0x80000000) {
                uCharaBase* target = static_cast<uCharaBase*>(unk68->mpTarget);
                if (target && FUN_004fd278(target->unkCBC) <= 200.0f * 200.0f &&
                    static_cast<uPlayer*>(target)->mActiveStatus != 2 && static_cast<s32>(unk68->unk1224) >= 4 &&
                    !FUN_00524648() && FUN_00524d84(16)) {
                    return false;
                }
            }
        default:
            return FUN_004fd9f4(unk68, 19);
        case 14:
            if (unk68->unk1150) {
                unk9A = 5;
                FUN_00524d84(12);
            }
            return false;
        case 15: {
            uCharaBase* target = static_cast<uCharaBase*>(unk68->mpTarget);
            if (target) {
                switch (target->mStateManager->unk3C) {
                    case 32:
                    case 38:
                    case 39:
                    case 44:
                        unk9B = 1;
                        break;
                }
            }
            if (unk68->unk1150) {
                if (unk9B) {
                    FUN_00524d84(14);
                } else {
                    FUN_00524d84(--unk9A > 0 ? 12 : 13);
                }
            }
            return false;
        }
        case 18:
            if (FUN_004fd21c(unk68, static_cast<uCharaBase*>(unk68->mpTarget), 1) && !FUN_00524648()) {
                vf4C(19, 0, 0);
                return false;
            }
            if (unk68->unk1150) {
                vf40(19);
                return true;
            }
            return false;
        case 19: {
            if (!unk68->unk1150) {
                return false;
            }
            uCharaBase* target = static_cast<uCharaBase*>(unk68->mpTarget);
            if (target && !isPlayerId(target->FUN_006fc83c())) {
                return false;
            }
            target = static_cast<uCharaBase*>(unk68->mpTarget);
            if (target && target->mStateManager->FUN_00700f08() != DAT_008daed0.mID) {
                vf40(19);
                return true;
            }
            vf4C(21, 0, 0);
            return false;
        }
        case 25:
            return FUN_004fd9f4(unk68, 6);
        case 28:
            if (unk68->unk1150) {
                FUN_00524d84(9);
            }
            return false;
        case 29:
        case 30:
        case 0x80000000:
            return false;
    }
}
#endif

// NON_MATCHING: the original copies the angles as a block, though uCoord::getAngle returns them in an MtVector3,
// keeps the zero of the last argument of vf4C in a saved register, and swaps the registers where 30 is added.
#ifdef NON_MATCHING
void uMercePunisherThink::FUN_00523b48() {
    u32 no;
    switch (unk40) {
        case 0:
            no = 0;
            break;
        case 1:
            no = 1;
            break;
        case 19: {
            if (!unk68->mpTarget) {
                no = 0;
                break;
            }
            MtVector3 from = unk68->mPos;
            MtVector3 to = static_cast<uCoord*>(unk68->mpTarget)->mPos;
            UnkAngle angle = unk68->getAngle();
            if (unk68->FUN_004fc714(from, to, angle.y) == 3) {
                from.y += 30.0f;
                to.y += 30.0f;
                MtLineEnds line;
                line.unk00 = from;
                line.unk10 = to;
                if (!sCollision::getInstance()->FUN_007f8288(line, 3, 0x3fffffff)) {
                    no = 3;
                    break;
                }
            }
            no = 1;
            break;
        }
        default:
            no = 0;
            break;
    }
    vf4C(no, 0, 0);
}
#endif

// NON_MATCHING: three words. The original sets the register of turned to zero a second time to store no, and passes
// that register to FUN_004f3bbc.
#ifdef NON_MATCHING
bool uMercePunisherThink::vf80(u32& no) {
    bool turned = false;
    switch (no) {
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
                uCharaBase* other = unk68->FUN_004fab58();
                if (other && static_cast<uCharaBase*>(unk68->mpTarget) != other) {
                    no = 0;
                    unk68->FUN_004f1e90(0x800);
                    unk68->FUN_004f3bbc(0);
                    vf48();
                    turned = true;
                }
            }
            break;
    }
    return turned;
}
#endif

void uMercePunisherThink::vf44(uCharaBase* target) {
}

// NON_MATCHING: the original copies the angles as a block, though uCoord::getAngle returns them in an MtVector3, so
// its frame is 16 bytes larger and it calls FUN_004fd9f4 at the end where this branches to it.
#ifdef NON_MATCHING
bool uMercePunisherThink::FUN_00523fc0() {
    if (unk68->unkD34 & 0x800) {
        unk68->FUN_004f2f6c();
        return false;
    }
    if (!unk68->mpTarget) {
        uCharaBase* other = unk68->FUN_004fab58();
        if (other && sNetworkManage::getInstance()->FUN_005e35cc() && !unk68->FUN_004f3304(other)) {
            return false;
        }
    } else if (unk68->mpTarget != unk44) {
        vf44(static_cast<uCharaBase*>(unk68->mpTarget));
    }
    uCharaBase* target = static_cast<uCharaBase*>(unk68->mpTarget);
    if (!target || target->isFlag(2)) {
        return false;
    }
    unk68->unk1150 = 1;
    if (FUN_00522eac()) {
        return false;
    }
    if (FUN_004fd278(target->unkCBC) < 200.0f * 200.0f) {
        UnkAngle angle = unk68->getAngle();
        if (unk68->FUN_004fc714(unk68->mPos, target->mPos, angle.y) == 0) {
            return false;
        }
    }
    return FUN_004fd9f4(unk68, 19);
}
#endif

// NON_MATCHING: the original copies the angles as a block, though uCoord::getAngle returns them in an MtVector3, and
// keeps a zero in a saved register for the last argument of vf4C. The frame and the registers differ with that.
#ifdef NON_MATCHING
bool uMercePunisherThink::FUN_00524118() {
    if (FUN_00522eac()) {
        return false;
    }
    uCharaBase* target = static_cast<uCharaBase*>(unk68->mpTarget);
    if (target && FUN_004fd278(target->unkCBC) < 200.0f * 200.0f) {
        UnkAngle angle = unk68->getAngle();
        if (unk68->FUN_004fc714(unk68->mPos, target->mPos, angle.y) == 0) {
            vf4C(0, 0, 0);
            return false;
        }
    }
    if (FUN_00523468()) {
        return false;
    }
    if (unk68->mpTarget) {
        MtVector3 from = getPosition(unk68);
        MtVector3 to = getPosition(static_cast<uCoord*>(unk68->mpTarget));
        if (mSearchTimer < 0.0f) {
            mUsesPath = unk68->FUN_004f1ea0(from, to);
            vf4C(unk6C, 0, 0);
            return true;
        }
    }
    return FUN_004fd9f4(unk68, 1);
}
#endif

void uMercePunisherThink::FUN_005242a0(Unk0050ab8c* net) {
    net->unk0C = mUsesPath;
}

// NON_MATCHING: the original keeps the temporaries in three places on the stack, as if nested inline functions added
// the properties, and its constant block starts with three more zero words.
#ifdef NON_MATCHING
void uMercePunisherThink::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "PunisherThink", MtProperty::TYPE_PAGE_BEGIN));
    // Path
    list->FUN_002234b8(MtProperty(this, "\x8co\x98H", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    // Whether the path is used
    list->FUN_002234b8(MtProperty(this, "\x8co\x98H\x8eg\x97p\x83t\x83\x89\x83O", &mUsesPath));
    // Timer until the next search
    list->FUN_002234b8(MtProperty(this, "\x8d\xc4\x8c\x9f\x8d\xf5\x83^\x83\x43\x83}\x81[", &mSearchTimer));
    // Timer while attacks are held back
    list->FUN_002234b8(MtProperty(this, "\x8dU\x8c\x82\x8b\xd6\x8e~\x83^\x83\x43\x83}\x81[", &mNoAttackTimer));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "uMerceThink", MtProperty::TYPE_GROUP));
    uMerceThink::vf10(list);
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}
#endif

// NON_MATCHING: the original loads the offset of unk1187 from its constants, where this adds to the pointer to the
// enemy once for both members.
#ifdef NON_MATCHING
u32 uMercePunisherThink::vf70() {
    if (unk68->unk1187) {
        return 30;
    }
    return unk68->unk1194 & 0x100 ? -1 : 29;
}
#endif

void uMercePunisherThink::vf74() {
    unk68 = static_cast<uMercePunisher*>(unk38);
    FUN_00524e68();
    updateEnemy();
    if (FUN_00522acc()) {
        unk3D = true;
    } else {
        unk3D = false;
    }
    uCharaBase* target = 0;
    if (unk3D) {
        unk3D = false;
        vf44(target);
        unk3C = 1;
        FUN_00523b48();
    }
}

bool uMercePunisherThink::FUN_00524d84(u32 attack) {
    u32 no;
    switch (attack) {
        case 11:
            no = 14;
            break;
        case 12:
            no = 15;
            break;
        case 13:
            no = 16;
            break;
        case 14:
            no = 17;
            break;
        case 7:
            no = 10;
            break;
        case 8:
            no = 11;
            break;
        case 9:
            no = 12;
            break;
        case 10:
            no = 13;
            break;
        case 16:
            no = 18;
            break;
        case 6:
            no = 9;
            break;
        default:
            return false;
    }
    switch (no) {
        case 18:
            if (FUN_004fd298(no)) {
                return true;
            }
            break;
    }
    vf4C(no, 0, 0);
    return true;
}

// NON_MATCHING: four words. At the first addition the original loads 0.0f and the frame rate in another order.
#ifdef NON_MATCHING
void uMercePunisherThink::FUN_00524e68() {
    f32 time = toSeconds(unk68->mDeltaTime);
    unk48 += time;
    if (unk68->mpTarget && isPlayerId(unk68->mpTarget->getDTI()->mID)) {
        if (uPlayer* target = static_cast<uPlayer*>(unk68->mpTarget)) {
            if (target->mActiveStatus != 2) {
                mNoAttackTimer = 0.0f;
            } else {
                mNoAttackTimer += toSeconds(unk68->mDeltaTime);
            }
        }
    }
    f32 rate = unk68->mVitality / unk68->mMaxVitality;
    if (rate > 0.5f) {
        unk99 = 0;
    } else if (rate > 0.25f) {
        unk99 = 1;
    } else {
        unk99 = 2;
    }
    if (mSearchTimer >= 0.0f) {
        mSearchTimer -= toSeconds(unk68->mDeltaTime);
    }
    unk6C = unk68->mStateManager->unk3C;
}
#endif

bool uMercePunisherThink::vf84() {
    bool result = false;
    switch (unk68->mStateManager->unk3C) {
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 17:
        case 18:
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

// NON_MATCHING: the registers that hold the enemy and its two sets of flags differ.
#ifdef NON_MATCHING
u32 uMercePunisherThink::vf6C() {
    u32 no = -1;
    if (unk68->unk1194 & 0x100) {
        return no;
    }
    if (unk68->unk1188 & 1) {
        if (unk68->mStateManager->unk3C == 26 || unk68->mStateManager->unk3C == 27) {
            return 28;
        }
        if (unk68->unk1194 & 0x400) {
            return 25;
        }
        return unk68->unk1138 == 1 ? 26 : 27;
    }
    if (unk68->unk1194 & 1) {
        return no;
    }
    if (unk68->unk1188 & 8) {
        return 22;
    }
    if (unk68->unk1188 & 32) {
        return unk68->unk1138 == 1 ? 23 : 24;
    }
    if (!unk68->unk1186) {
        return no;
    }
    return 22;
}
#endif

u32 uMercePunisherThink::vf7C(u32 no) {
    if (no <= 18) {
        no = 0;
        unk68->FUN_004f3bbc(0);
    }
    return no;
}

// NON_MATCHING: the original keeps the zero of the last argument of vf4C in a saved register, does not make the
// second test of case 29 conditional instructions, and splits the offset of unk1150 in another way.
#ifdef NON_MATCHING
void uMercePunisherThink::vf60() {
    unk6C = unk68->mStateManager->unk3C;
    switch (unk6C) {
        case 29:
            if ((unk68->unk1194 & 0x800000) && (unk68->getMotion(0)->mSequence[0] & 0x800000)) {
                unk68->mDamageCollision->FUN_005ed648();
                if (unk68->FUN_006fcb84()) {
                    vf4C(30, 0, 0);
                }
            }
            break;
        case 30:
        case 0x80000000:
            break;
        default:
            if (unk68->unk1150) {
                vf4C(29, 0, 0);
            }
            break;
    }
    uMerceThink::vf60();
}
#endif

void uMercePunisherThink::vf68() {
    FUN_004fd8d4();
    if (!FUN_004fda6c(unk68)) {
        FUN_004fd31c();
    }
}

// NON_MATCHING: two words. The original puts the temporary at the bottom of the frame, as it would a class aligned
// to 8 bytes; no member of that alignment is known.
#ifdef NON_MATCHING
uMercePunisherThink::uMercePunisherThink(uCharaBase* chara) : unk68(0), unk8C(0.0f), mUsesPath(false) {
    uMercePunisherThink();
    if (chara) {
        unk38 = chara;
        unk34 = chara->unkCC0;
        unk68 = static_cast<uMercePunisher*>(chara);
    }
}
#endif

uMercePunisherThink::~uMercePunisherThink() {
}

} // namespace mercs
