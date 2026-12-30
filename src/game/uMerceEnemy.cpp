#include "game/uMerceEnemy.h"
#include "engine/Unk0066de50.h"
#include "engine/sUnit.h"
#include "game/cCharaStateManager.h"
#include "game/sEnemy.h"
#include "game/sNetworkManage.h"

namespace mercs {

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

bool uMerceEnemy::vfE0() {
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

bool uMerceEnemy::vfD0(const Unk00498bf0& hit) {
    FUN_004f8f6c(hit, 0);
    return true;
}

void uMerceEnemy::FUN_004f8dec() {
    u32 serial = unkCBC;
    sEnemy::getInstance()->FUN_005702b0(serial);
}

#ifdef NON_MATCHING
// The original reads sEnemy's instance pointer after the two serial IDs, not before them.
void uMerceEnemy::FUN_004f8efc() {
    uCharaBase* target = getTargetPlayer();
    if (target) {
        sEnemy::getInstance()->FUN_00570360(target->unkCBC, unkCBC);
    }
}
#endif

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

void uMerceEnemy::vfF8() {
    u32 attackNo = unk136C.unk0C[unk136C.unk00];
    u32 attr = 16;
    if (unk136C.unk04 <= unk136C.unk00) {
        attr = 24;
    }
    unk136C.unk00++;
    vfFC(attackNo, attr);
}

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

} // namespace mercs
