#include "game/uMerceChainSaw.h"
#include "game/classId.h"
#include "game/getPosition.h"
#include "game/uMerceThink.h"

namespace mercs {

// The resources that a uMerceChainSaw loads.
extern const Unk004e8b24Entry DAT_008ac1f8[17];
// The resources that a uMerceChainSawRed loads.
extern const Unk004e8b24Entry DAT_008ac280[17];
// The resources that a uMerceBigChainSaw loads.
extern const Unk004e8b24Entry DAT_008ac308[17];
extern const u8 DAT_0081452c[];
extern const u8 DAT_00814534[];
extern const u8 DAT_0081453c[];
extern const u8 DAT_0081455c[];
extern const u8 DAT_00814554[];
extern const u8 DAT_0081454c[];

MT_NEW_INSTANCE(uMerceChainSaw)
MT_NEW_INSTANCE(uMerceChainSawRed)
MT_NEW_INSTANCE(uMerceBigChainSaw)

uMerceChainSaw::uMerceChainSaw() : unk13A8(1.0f) {
    FUN_004ef214(6500.0f);
    FUN_004ed208(mMaxVitality);
    FUN_0063b1fc(1);
    unk119C = DAT_0081456c;
    unk11A0 = 10;
    unk1384 = 8.0f;
    unk1388 = 2000;
    unk138A = false;
    unk14D8 = 0;
    unk138B = 0;
    unk138C = 0;
    unk138D = 0;
    unk138E = 0;
    unk138F = 1;
    unk1390 = 50;
    unk1394 = 0;
    unk1398.f = 0.0f;
    unk139C = 1.5f;
    unk13A0 = 1.5f;
    unk13A4 = 1.5f;
    unk13AC = 0.0f;
    unk13B0 = 0;
    unk13B1 = 1;
}

uMerceChainSaw::~uMerceChainSaw() {
}

Unk004e8b24List uMerceChainSawRed::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008ac280;
    list.end = DAT_008ac280 + 17;
    return list;
}

Unk004e8b24List uMerceBigChainSaw::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008ac308;
    list.end = DAT_008ac308 + 17;
    return list;
}

void uMerceBigChainSaw::vf78() {
    uMerceChainSaw::vf78();
    unk138B = 1;
}

void uMerceChainSawRed::vf78() {
    uMerceChainSaw::vf78();
    unk138C = 0;
}

const u8* uMerceBigChainSaw::vf114() {
    return DAT_0081454c;
}

const u8* uMerceBigChainSaw::vf118() {
    return DAT_00814554;
}

const u8* uMerceBigChainSaw::vf11C() {
    return DAT_0081455c;
}

#ifdef NON_MATCHING
// The registers of the distance between the two units differ.
bool uMerceChainSaw::vfD0(const Unk00498bf0& hit) {
    if (hit.unk58 & 0x100) {
        unk1187 = 1;
        FUN_004f8f6c(hit, 0);
    }
    if (hit.unk58 & 0x200000) {
        if (hit.unk38 && isPlayerId(hit.unk38->FUN_006fc83c())) {
            switch (hit.unk38->unkCBC) {
                case 0:
                    unk1188 |= 0x40;
                    break;
                case 1:
                    unk1188 |= 0x80;
                    break;
            }
        }
        if (hit.unk5C & 0x600) {
            return false;
        }
        unk1188 |= 1;
        FUN_004f8f6c(hit, 0);
    }
    if (hit.unk58 & 0x2000) {
        unk1188 |= 8;
        unk1186 = true;
    }
    if (hit.unk58 & 0x8000) {
        unk1188 |= 2;
    }
    if (hit.unk58 & 0x20000) {
        unk1188 |= 0x20;
    }
    if (hit.unk3C) {
        if (isPlayerId(hit.unk3C->FUN_006fc83c())) {
            if (hit.unk58 & 0x200) {
                unk1186 = true;
            }
            if (hit.unk58 & 0x400) {
                unk1186 = true;
            }
            if (hit.unk58 & 0x8000) {
                unk1188 |= 2;
                unk1186 = true;
            }
            if ((hit.unk58 & 0x80) && (hit.unk58 & 0x20000)) {
                unk1188 |= 0x10;
                unk1186 = true;
            }
            if ((hit.unk58 & 2) && hit.unk38) {
                MtVector3 offset = getPosition(hit.unk38) - getPosition(this);
                if (offset.lengthSq() <= 22500.0f) {
                    unk1188 |= 0x10;
                    unk1186 = true;
                }
            }
        } else {
            if (hit.unk58 & 0x42000) {
                unk1186 = true;
            }
            if (hit.unk58 & 0x20000) {
                unk1188 |= 0x10;
                unk1186 = true;
            }
            if (hit.unk58 & 0x4000) {
                unk1188 |= 2;
                unk1186 = true;
            }
        }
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
    if (!unk1186 && !(unk1194 & 1) && !(unk1188 & 1)) {
        FUN_004f8f6c(hit, 0);
        return true;
    }
    return false;
}
#endif

#ifdef NON_MATCHING
// The original loads mVitality after it has converted unk1388 and adds the two in the other order; registers and
// the order of the last two loads differ too.
f32 uMerceChainSaw::vfD8(const Unk00498bf0& hit, f32 value) {
    if (hit.unk58 & 0x100) {
        value = mMaxVitality;
    }
    if (unk138C && !unk138B) {
        if (mVitality <= value + unk1388) {
            unk138E = 1;
            value = mVitality - 1.0f;
        }
    }
    return value;
}
#endif

void uMerceChainSaw::vfDC(u32 state, u32 arg1) {
}

const u8* uMerceChainSaw::vf114() {
    return DAT_0081452c;
}

const u8* uMerceChainSaw::vf118() {
    return DAT_00814534;
}

const u8* uMerceChainSaw::vf11C() {
    return DAT_0081453c;
}

Unk004e8b24List uMerceChainSaw::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008ac1f8;
    list.end = DAT_008ac1f8 + 17;
    return list;
}

void uMerceChainSaw::vf3C() {
    uMerceEnemy::vf3C();
    if (unk1220) {
        unk1220->vf3C();
        unk1220 = 0;
    }
}

void uMerceChainSaw::vfB4(const Unk00498bf0& hit, cCharaEffect::Handle& effect) {
    if (hit.unk58 & 0x20000) {
        mCharaEffect->FUN_005c4e58(0, -1, 0);
        FUN_004faa68();
        return;
    }
    uMerceEnemy::vfB4(hit, effect);
    if (hit.unk58 & 0x1000) {
        mMotionSe->FUN_005ac85c(43, getPos());
    } else if (hit.unk58 & 0x7f) {
        mMotionSe->FUN_005ac85c(42, getPos());
    }
}

bool uMerceChainSaw::FUN_00508140(const Unk00508140* from, const Unk00508140* to) {
    u32 flags = *to->unk08;
    if ((flags & 0x50) && to->unk14 - from->unk14 > 50.0f) {
        return false;
    }
    if ((flags & 0x280) && to->unk14 - from->unk14 < -50.0f) {
        return false;
    }
    if (*from->unk08 & 4) {
        return false;
    }
    return true;
}

} // namespace mercs
