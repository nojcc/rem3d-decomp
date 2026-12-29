#include "game/uMerceChainSawThink.h"
#include "engine/Unk0066de50.h"
#include "game/FrameTime.h"
#include "game/Unk004e6120.h"
#include "game/Unk004fca88.h"
#include "game/cMerceChainSawStateNet.h"
#include "game/getPosition.h"
#include "game/uMerceChainSaw.h"
#include "game/uPlayer.h"

#include <math.h>

namespace mercs {

MT_NEW_INSTANCE(uMerceChainSawThink)

void uMerceChainSawThink::vf58() {
    unk28.unk28_0 = 1;
    unk28.unk28_8 = 0;
    unk28.unk28_16 = 0;
    unk28.unk28_24 = 0;
}

void uMerceChainSawThink::vf5C() {
    switch (unk28.unk28_8) {
        case 0:
            unk28.unk28_0 = 1;
            unk28.unk28_8 = 1;
            unk28.unk28_16 = 0;
            unk28.unk28_24 = 0;
            break;
        case 1:
            unk28.unk28_0 = 1;
            unk28.unk28_8 = 2;
            unk28.unk28_16 = 0;
            unk28.unk28_24 = 0;
            break;
        case 2:
            vf68();
            break;
    }
}

#ifdef NON_MATCHING
// The original copies the position into a second vector as a block and reads the height from that copy. Here only
// the height is read, and the function comes out short enough to be inlined into the next one.
bool uMerceChainSawThink::FUN_0051e208() {
    uCharaBase* target = static_cast<uCharaBase*>(FUN_004fca88(unk68->mpTarget));
    if (target && unk48 >= 0.5f) {
        MtVector3 pos = getPosition(target);
        if (fabsf(pos.y - unk68->mPos.y) <= 150.0f && !isPlayerBeyond(target->unkCBC, 150.0f) && FUN_0051ef3c(2)) {
            return true;
        }
    }
    return false;
}
#endif

#ifdef NON_MATCHING
// The original calls FUN_0051e208, which is inlined here, and orders a few loads and blocks differently.
void uMerceChainSawThink::FUN_0051e2ec() {
    uCharaBase* target = static_cast<uCharaBase*>(FUN_004fca88(unk68->mpTarget));
    if (target && target->isUnkCB0()) {
        vf4C(1, 0, 0);
        unk68->unk1398.f = 10.0f;
    }
    u32 no;
    switch (unk40) {
        case 5:
            no = 33;
            break;
        case 4: {
            f32 time = 1.0f;
            if (target) {
                FUN_004fda2c(unk68->unk1224, DAT_008145d0, &time);
            }
            unk68->unk1398.f = time;
            no = 1;
            break;
        }
        case 6:
            if (!unk68->unk138B) {
                if (unk68->mpTarget && (DAT_0090dc70.FUN_0066dd6c() & 1)) {
                    MtVector3 from = getPosition(unk68);
                    MtVector3 to = getPosition(static_cast<uCoord*>(unk68->mpTarget));
                    if (FUN_0051e208()) {
                        return;
                    }
                    no = unk68->FUN_004fc714(from, to, unk68->getAngle().y) == 3 ? 5 : 4;
                    break;
                }
                unk68->unk110C.f = 1.5f;
                no = 1;
                break;
            }
        case 3:
            no = 21;
            break;
        case 1:
            no = 4;
            break;
        default:
            unk68->unk110C.f = 1.5f;
            no = 1;
            break;
    }
    vf4C(no, 0, 0);
}
#endif

#ifdef NON_MATCHING
// The original reads unk138E through an offset in a register, moves no in another order and loads the three parts
// of unk1128 before it stores them.
void uMerceChainSawThink::vf4C(u32 no, u32 arg, const void* param) {
    unk48 = 0.0f;
    if (unk68->unk138E) {
        no = 31;
    }
    switch (no) {
        case 5:
        case 6:
            unk68->unk1398.f = unk68->unk13A4;
            break;
        case 16:
        case 17:
        case 19:
            unk68->unk1398.f = unk68->unk139C;
            break;
        case 21:
            unk68->unk1398.f = unk68->unk13A0;
            break;
        // The original switches through a table of 22 entries, which takes more cases than the ones above; which of
        // the values that do nothing were written is not known.
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 18:
        case 20:
            break;
    }
    switch (no) {
        case 1:
            vf48();
            uMerceThink::vf4C(no, 0, 0);
            break;
        case 4:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 21: {
            cMerceChainSawStateBaseNet net;
            net.unk08 = unk68->getUnk1128();
            net.unk18 = unk68->unk1124;
            net.unk1C = unkA9;
            uMerceThink::vf4C(no, 0, &net);
            break;
        }
        case 16:
        case 17:
        case 19: {
            cMerceChainSawStateAttackNet net;
            net.unk08 = unk68->getUnk1128();
            net.unk18 = unk68->unk1124;
            net.unk1D = unk68->unk1394;
            uMerceThink::vf4C(no, 0, &net);
            break;
        }
        case 24:
        case 25:
        case 26:
        case 27: {
            cMerceChainSawStateDamageNet net;
            net.unk04 = unk68->unk1154 & 4 ? true : false;
            uMerceThink::vf4C(no, 0, &net);
            break;
        }
        default:
            uMerceThink::vf4C(no, 0, 0);
            break;
    }
}
#endif

bool uMerceChainSawThink::vf80(u32& no) {
    bool turned = false;
    switch (no) {
        case 18:
        case 20:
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
            break;
        default:
            if (no != unk68->mStateManager->unk3C) {
                uCharaBase* other = unk68->FUN_004fab58();
                if (other && static_cast<uCharaBase*>(unk68->mpTarget) != other) {
                    no = 1;
                    unk68->FUN_004f1e90(0x800);
                    unk68->FUN_004f3bbc(0);
                    vf48();
                    turned = true;
                    unk68->unk110C.f = 1.0f;
                }
            }
            break;
    }
    return turned;
}

void uMerceChainSawThink::vf10(MtPropertyList* list) {
    uMerceThink::vf10(list);
}

u32 uMerceChainSawThink::vf70() {
    return unk68->unk1194 & 0x100 ? -1 : 30;
}

void uMerceChainSawThink::vf74() {
    unk68 = static_cast<uMerceChainSaw*>(unk38);
    unk6C = unk68->mStateManager->unk3C;
    FUN_0051f17c();
    if (FUN_0051d86c()) {
        unk3D = true;
    } else {
        unk3D = false;
    }
    if (unk3D == true) {
        unk3D = false;
        unk3C = 1;
        FUN_0051e2ec();
    }
}

#ifdef NON_MATCHING
// The original copies the angles as a block, though uCoord::getAngle returns them in an MtVector3.
bool uMerceChainSawThink::FUN_0051ef3c(u32 arg) {
    uCharaBase* target = static_cast<uCharaBase*>(FUN_004fca88(unk68->mpTarget));
    if (target && arg == 2) {
        f32 time = 1.0f;
        FUN_004fda2c(6, DAT_008145b8, &time);
        u32 no;
        MtVector3 from = unk68->mPos;
        MtVector3 to = target->mPos;
        if (!FUN_004e6bec(from, to, unk68->getAngle().y, MT_PI * 0.5f)) {
            unk68->unk110C.f = time;
            no = 17;
        } else if (unk68->FUN_004f8518(100) >= unk68->unk1390) {
            no = 16;
            unk68->unk110C.f = time;
        } else {
            no = 19;
        }
        if (no == 16 || no == 17 || no == 19) {
            bool flag = false;
            f32 rate = static_cast<uPlayer*>(target)->unk100C->FUN_005aa11c();
            f32 value = unk68->FUN_004f8518(100) * 0.01f;
            if (rate > 0.0f && value <= rate) {
                flag = true;
            }
            unk68->unk1394 = flag;
            if (FUN_004fd298(no)) {
                return true;
            }
        }
        if ((unkA4 < 12.0f && static_cast<uPlayer*>(target)->unkD48 == 2) || target->isFlag(3)) {
            unk68->unk110C.f = 2.0f;
            no = 1;
        }
        vf4C(no, 0, 0);
        return true;
    }
    return false;
}
#endif

#ifdef NON_MATCHING
// The original copies the angles as a block, though uCoord::getAngle returns them in an MtVector3. The registers of
// the constants and of the difference of the positions and the way the zero vector is stored differ too.
void uMerceChainSawThink::FUN_0051f17c() {
    unk48 += toSeconds(unk68->mDeltaTime);
    if (unk68->mpTarget && (unk68->mpTarget->getDTI()->mID & 0xf00f0000) == 0x80010000) {
        if (uPlayer* target = static_cast<uPlayer*>(unk68->mpTarget)) {
            if (target->unkD48 != 2) {
                unkA4 = 0.0f;
            } else {
                unkA4 += toSeconds(unk68->mDeltaTime);
            }
        }
    }
    if (unk68->mpTarget) {
        unk78 = static_cast<uCoord*>(unk68->mpTarget)->mPos - unk68->mPos;
    } else {
        unk78 = MtVector3(0.0f, 0.0f, 0.0f);
    }
    unk74 = unk70;
    unk70 = unk78.length();
    unk94 = atan2f(unk78.x, unk78.z);
    unk88 = FUN_004e6300(unk94, unk68->getAngle().y);
    unk8C = false;
    if (unk68->mpTarget) {
        MtVector3 from = unk68->mPos;
        MtVector3 to = static_cast<uCoord*>(unk68->mpTarget)->mPos;
        unk8C = !unk68->FUN_004f1ea0(from, to);
    }
    if (unkAC >= 0.0f) {
        unkAC -= toSeconds(unk68->mDeltaTime);
    }
}
#endif

bool uMerceChainSawThink::vf84() {
    bool result = false;
    switch (unk68->mStateManager->unk3C) {
        case 16:
        case 17:
        case 19:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 33:
            result = true;
            break;
    }
    return result;
}

#ifdef NON_MATCHING
// The registers, the way unk138E and unk1186 are read and the order of some blocks differ.
u32 uMerceChainSawThink::vf6C() {
    u32 no = -1;
    if (unk68->unk1194 & 0x100) {
        return no;
    }
    if (unk68->unk138E) {
        return 31;
    }
    if (unk68->unk1194 & 1) {
        if ((unk68->unk1194 & 0x200) && (unk68->unk1188 & 1)) {
            if (unk68->unk1188 & 0x40) {
                unk68->unk1154 |= 2;
                unk68->unk1154 &= ~4;
            } else if (unk68->unk1188 & 0x80) {
                unk68->unk1154 &= ~2;
                unk68->unk1154 |= 4;
            } else if (unk68->unk1188 & 0x100) {
                unk68->unk1154 |= 8;
            } else if (unk68->unk1188 & 0x200) {
                unk68->unk1154 |= 0x10;
            }
            no = unk68->unk1138 == 1 ? 26 : 27;
        }
        if ((unk68->unk1194 & 0x2000) && (unk68->unk1188 & 1)) {
            return unk68->unk1138 == 1 ? 28 : 29;
        }
        return no;
    }
    if (unk68->unk1188 & 8) {
        return 25;
    }
    if (unk68->unk1188 & 0x10) {
        if (unk68->unk1138 == 1) {
            return 22;
        }
        return 23;
    }
    if (!unk68->unk1186) {
        return no;
    }
    if (unk68->unk1188 & 2) {
        return 24;
    }
    if (unk68->unk1188 & 4) {
        return 25;
    }
    if (unk68->unk1138 == 1) {
        return 22;
    }
    return 23;
}
#endif

u32 uMerceChainSawThink::vf7C(u32 no) {
    switch (no) {
        case 0:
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
        case 16:
        case 17:
        case 19:
        case 21:
            no = 1;
            unk68->FUN_004f3bbc(0);
            vf48();
            unk68->unk110C.f = 1.0f;
            break;
    }
    return no;
}

inline void uMerceChainSawThink::updateSight() {
    unkA9 = true;
    if (unk68->mpTarget) {
        MtVector3 from = getPosition(unk68);
        MtVector3 to = getPosition(static_cast<uCoord*>(unk68->mpTarget));
        unkA9 = unk68->FUN_004f1ea0(from, to);
    }
}

#ifdef NON_MATCHING
// The original keeps a zero in a register for the last call and loads the parts of the positions one at a time.
bool uMerceChainSawThink::FUN_0051fb58() {
    switch (unk28.unk28_16) {
        case 0:
            unk28.unk28_16++;
            break;
        case 1: {
            uCharaBase* target = static_cast<uCharaBase*>(FUN_004fca88(unk68->mpTarget));
            if (target && (target->isFlag(1) || target->isFlag(32) || target->isFlag(64))) {
                unk68->unk138D = 1;
            }
            if (FUN_0051e694() || FUN_0051da04()) {
                break;
            }
            if ((unk68->getMotion(0)->mSequence[0] & 0x80000000) && unk48 >= 0.5f && unk68->unk138D) {
                vf40(4);
                return true;
            }
            if (unkAC < 0.0f) {
                updateSight();
                unkAC = 5.0f;
                vf4C(unk6C, 0, 0);
                return true;
            }
            break;
        }
    }
    return false;
}
#endif

void uMerceChainSawThink::vf68() {
    FUN_004fd8d4();
    if (!FUN_004fda6c(unk68)) {
        FUN_004fd31c();
    }
}

uMerceChainSawThink::uMerceChainSawThink(uCharaBase* chara)
    : unk6C(0), unk70(-1.0f), unk74(-1.0f), unk88(0.0f), unk8C(false), unk9C(0.0f), unkA0(0.0f), unkA4(0.0f),
      unkA8(false), unkA9(false) {
    unk78 = MtVector3(0.0f, 0.0f, 0.0f);
    if (chara) {
        unk38 = chara;
        unk34 = chara->unkCC0;
        if (chara->FUN_006fc83c() == 0x80030210 || chara->FUN_006fc83c() == 0x80030220 ||
            chara->FUN_006fc83c() == 0x80030270) {
            unk68 = static_cast<uMerceChainSaw*>(chara);
        }
    }
}

uMerceChainSawThink::~uMerceChainSawThink() {
}

} // namespace mercs
