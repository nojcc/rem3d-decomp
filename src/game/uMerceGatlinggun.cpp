#include "game/uMerceGatlinggun.h"
#include "game/classId.h"

namespace mercs {

bool uMerceGatlinggun::vfD0(const Unk00498bf0& hit) {
    if (isIgnored(hit)) {
        return false;
    }
    if (hit.unk58 & 0x30000000) {
        unk14CC = 1;
        FUN_004f8f6c(hit, 0);
    }
    if (hit.unk38 && isPlayerId(hit.unk38->FUN_006fc83c())) {
        switch (hit.unk38->unkCBC) {
            case 0:
                unk1188 |= 0x40;
                break;
            case 1:
                unk1188 |= 0x80;
                break;
            case 2:
                unk1188 |= 0x100;
                break;
            case 3:
                unk1188 |= 0x200;
                break;
        }
    }
    bool heavy = false;
    if (hit.unk3C) {
        if (isPlayerId(hit.unk3C->FUN_006fc83c())) {
            if (hit.unk58 & 0x200) {
                heavy = true;
            }
            if (hit.unk58 & 0x400) {
                heavy = true;
            }
            if (hit.unk58 & 0x8000) {
                heavy = true;
            }
        } else {
            if (hit.unk58 & 0x42000) {
                unk1188 |= 8;
                heavy = true;
            }
            if (hit.unk58 & 0x20000) {
                heavy = true;
            }
            if (hit.unk58 & 0x4000) {
                heavy = true;
            }
        }
        if (heavy) {
            unk1188 |= 0x400;
        }
    }
    if (hit.unk58 & 0x1000) {
        unk1188 |= 0x800;
    }
    if (hit.unk5C & 2) {
        unk1188 |= 0x1001;
        if (hit.unk38) {
            unk14D4 = 1 << hit.unk38->unkCBC;
        }
    }
    if (hit.unk58 & 0x200000) {
        unk1188 |= 0x2001;
        if (hit.unk38) {
            unk14D4 = 1 << hit.unk38->unkCBC;
        }
    }
    if (hit.unk5C & 0x600) {
        unk1188 |= 0x40000;
    }
    if (hit.unk48 == 0.0f && (hit.unk5C & 0x10) && (hit.unk5C & 0x800)) {
        unk1188 |= 0x80000;
    }
    if (hit.unk58 & 0x8000) {
        unk1188 |= 0x4000;
    }
    if (hit.unk58 & 0x20000) {
        unk1188 |= 0x20;
    }
    if (hit.unk5C & 0x10) {
        unk1188 |= 0x8000;
    }
    if (hit.unk58 & 0x800) {
        unk1188 |= 0x10000;
    }
    if (hit.unk58 & 0x700) {
        unk1188 |= 8;
    }
    u32 no = hit.getAttackNo();
    if (no < ATTACK_NUM) {
        u32 part = FUN_004fcd9c(no);
        if (part == 1) {
            unk1188 |= 2;
        } else if (part == 5 || part == 6) {
            unk1188 |= 4;
        }
    }
    if (!(unk1194 & 1) && !(unk1188 & 0x30) && !unk1186 && !(unk1188 & 1)) {
        FUN_004f8f6c(hit, 0);
        return true;
    }
    return false;
}

#ifdef NON_MATCHING
// The registers of the distance and of the comparison with 100 differ, and the original reads unk14CC through an
// offset in a register.
void uMerceGatlinggun::vfD4(const Unk00498bf0& hit) {
    u32 no = hit.getAttackNo();
    if (no >= ATTACK_NUM) {
        return;
    }
    u32 part = FUN_004fcd9c(no);
    startDamageCount();
    f32 damage;
    if (hit.unk58 & 2) {
        damage = getRangeDamage(hit.unk38, DAT_00814820);
    } else {
        damage = hit.unk70;
    }
    if (part) {
        damage *= getParasResist(part - 1);
    }
    if (countDamage(damage)) {
        unk1188 |= 0x400;
        if (unk14CC) {
            unk1188 |= 0x20000;
        }
    }
}
#endif

f32 uMerceGatlinggun::vfD8(const Unk00498bf0& hit, f32 value) {
    if (hit.unk58 & 8) {
        value *= 0.25f;
    } else if (!(hit.unk58 & 0x80)) {
        value *= 0.33f;
    }
    if (isIgnored(hit)) {
        value = 0.0f;
    }
    return value;
}

} // namespace mercs
