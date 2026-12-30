#include "game/uMerceGarrador.h"
#include "game/classId.h"
#include "game/sAchievement.h"
#include "game/sNetworkManage.h"
#include "game/uMerceGarradorThink.h"
#include "game/uPlayer.h"

namespace mercs {

#ifdef NON_MATCHING
// The original tests the two bits of unk5C in one register and keeps a zero in a register for the last call; the
// order of the first moves and some registers differ too.
bool uMerceGarrador::vfD0(const Unk00498bf0& hit) {
    bool heavy = false;
    if (hit.unk3C && isA<uPlayer>(hit.unk3C)) {
        unk1220->vf44(hit.unk3C);
    }
    if (hit.unk58 & 0x100) {
        unk1187 = 1;
        heavy = true;
    }
    unk1188 |= 2;
    if (hit.unk58 & 0x200000) {
        bool left = hit.unk5C & 0x200;
        if (!left && !(hit.unk5C & 0x400)) {
            unk1188 |= 1;
            heavy = true;
        }
    }
    if (hit.unk58 & 0x2000) {
        unk1188 |= 0x10;
        heavy = true;
        unk1186 = true;
    }
    if (hit.unk58 & 0x40000) {
        unk1186 = true;
        heavy = true;
    }
    if (hit.unk58 & 0x8000) {
        unk1188 |= 0x80;
    }
    u32 id = getDTI()->mID;
    if (hit.unk3C && isPlayerId(hit.unk3C->FUN_006fc83c())) {
        if (hit.unk58 & 0x400) {
            unk1186 = true;
            heavy = true;
        }
        if ((hit.unk58 & 0x80) && (hit.unk58 & 0x20000)) {
            unk1188 |= 0x40;
            heavy = true;
            unk1186 = true;
        }
        if (heavy) {
            if (FUN_004fcd9c(hit.unk44) == 1) {
                mMotionSe->FUN_005ac7f8(SE_PART_1);
            }
        }
    } else {
        if (hit.unk58 & 0x42000) {
            unk1186 = true;
            heavy = true;
        }
        if (hit.unk58 & 0x20000) {
            unk1188 |= 0x40;
            unk1186 = true;
            heavy = true;
        }
    }
    if (heavy) {
        FUN_004f8f6c(hit, 0);
    } else if (FUN_004fcd9c(hit.unk44) == 1) {
        mMotionSe->FUN_005ac7f8(SE_PART_1);
        return false;
    }
    u32 no = hit.getAttackNo();
    if (no < ATTACK_NUM) {
        u32 part = FUN_004fcd9c(no);
        if (part == 5 || part == 6) {
            unk1188 |= 4;
        } else if (part == 7) {
            unk1188 |= 8;
            uCharaBase* attacker = hit.unk3C;
            u32 own = sNetworkManage::getInstance()->FUN_005e2e24();
            if (attacker && attacker->unkCBC == own) {
                DAT_008d5830->FUN_00497998(id);
            }
        }
    }
    if (hit.unk58 & 0x20000) {
        mCharaEffect->FUN_005c4e58(0, -1, 0);
        FUN_004faa68();
    }
    if (!(unk1194 & 1) && !(unk1188 & 0xe0) && !unk1186 && !(unk1188 & 1)) {
        FUN_004f8f6c(hit, 0);
        return true;
    }
    return false;
}
#endif

#ifdef NON_MATCHING
// The registers of the distance and of the comparison with 100 differ.
void uMerceGarrador::vfD4(const Unk00498bf0& hit) {
    u32 no = hit.getAttackNo();
    if (no >= ATTACK_NUM) {
        return;
    }
    u32 part = FUN_004fcd9c(no);
    startDamageCount();
    f32 damage;
    if (hit.unk58 & 2) {
        damage = getRangeDamage(hit.unk38, DAT_0081470c);
    } else {
        damage = hit.unk70;
    }
    if (mStateManager->unk3C == 5 && (part == 5 || part == 6)) {
        damage *= getParasResist(6);
    } else if (part) {
        damage *= getParasResist(part - 1);
    }
    countDamage(damage);
}
#endif

f32 uMerceGarrador::vfD8(const Unk00498bf0& hit, f32 value) {
    if (hit.unk58 & 0x100) {
        value = mMaxVitality;
    }
    return value;
}

// NON_MATCHING: the original keeps the thinking and the net in each other's registers.
#ifdef NON_MATCHING
cMerceGarradorStateBaseNet* uMerceGarrador::FUN_005095a4() {
    uMerceGarradorThink* think = static_cast<uMerceGarradorThink*>(unk1220);
    MtVector3 pos = getUnk1128();
    cMerceGarradorStateBaseNet* net = &unk14AC;
    net->unk04.FUN_00544264(pos);
    f32 direction = unk1124;
    net->unk0A.set(direction);
    think->FUN_00522464(net);
    return net;
}
#endif

void uMerceGarrador::FUN_00509ac8(cMerceGarradorStateCriticalHitNet* net) {
    uMerceGarradorThink* think = static_cast<uMerceGarradorThink*>(unk1220);
    MtVector3 pos = getUnk1128();
    net->unk04.FUN_00544264(pos);
    f32 direction = unk1124;
    net->unk0A.set(direction);
    MtVector3 look = getUnk1260();
    net->unk0C.FUN_00544264(look);
    think->FUN_00522464(net);
    net->unk24 = think->mpHitTarget->getSerialID();
}

} // namespace mercs
