#include "game/uMerceEnemy.h"
#include "engine/Unk0066de50.h"
#include "game/sEnemy.h"

namespace mercs {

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
    switch (unk12C1) {
        case 2:
            if (unk136C < unk1374) {
                check = true;
            } else {
                result = true;
            }
            after = true;
            break;
        case 3:
            if (unk1380) {
                check = true;
            }
            count = true;
            break;
    }
    if (count || after) {
        u32 limit = after ? 5 : 10;
        if (check && unk137C >= limit) {
            vfF8();
        }
        unk137C++;
    }
    return result;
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

} // namespace mercs
