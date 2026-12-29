#include "game/cSkillManager.h"
#include "game/classId.h"

#include "game/sSkill.h"

// This file's static initialiser is not built yet.
extern template class MtSingleton<mercs::sSkill>;

namespace mercs {

MT_NEW_INSTANCE(cSkillManager)

cSkillManager::cSkillManager(MtObject* owner) : mpOwner(owner) {
    unk08.FUN_005a8bb0();
    unk24.FUN_005a8bb0();
    unk40 = 1;
    unk44 = 1;
    unk48 = 0;
    unk4C.FUN_005f2234();
    unk5C.FUN_005f2234();
}

cSkillManager::~cSkillManager() {
}

void cSkillManager::vf10(MtPropertyList* list) {
}

// The value kept between two bounds. The name is ours.
static inline const f32& clamp(const f32& value, const f32& low, const f32& high) {
    return value < low ? low : (value > high ? high : value);
}

// The rate for a percentage, rounded up a little. The name is ours.
static inline f32 toRate(f32 percent) {
    return percent * 0.01f + 0.00001f;
}

// A sum of effects, kept below the most its type allows.
static inline f32 limit(f32 value, s32 type) {
    f32 most = sSkill::getInstance()->FUN_005ab140(type);
    return value > most ? most : value;
}

f32 cSkillManager::FUN_005aa2bc(u32 flags) {
    f32 sum = 0.0f;
    if (getIdKind(flags) == ID_WP_HDG_M92F) {
        sum += FUN_005aa7a8(22, 1);
    }
    if (isWeaponId(flags)) {
        sum += FUN_005aa7a8(23, 1);
    }
    sum *= FUN_005aa4b0();
    return (limit(sum, 23) + 100.0f) * 0.01f;
}

bool cSkillManager::FUN_005aa374() {
    return FUN_005aa7a8(46, 1) != 0.0f;
}

f32 cSkillManager::FUN_005aa3a0() {
    return limit(FUN_005aa7a8(36, 1), 36);
}

f32 cSkillManager::FUN_005aa3e0(f32 value) {
    f32 sum = FUN_005aa7a8(0, 1) + FUN_005aa7a8(1, 1);
    f32 low = sSkill::getInstance()->FUN_005ab140(1);
    f32 high = sSkill::getInstance()->FUN_005ab140(0);
    return (s32)(value * toRate(clamp(sum, low, high) + 100.0f));
}

f32 cSkillManager::FUN_005aa4b0() {
    f32 sum;
    sum = FUN_005aa7a8(30, 1);
    sum = limit(sum, 30);
    sum += 100.0f;
    sum *= 0.01f;
    return sum;
}

f32 cSkillManager::FUN_005aa508() {
    return limit(FUN_005aa7a8(44, 1), 44);
}

f32 cSkillManager::FUN_005aa548() {
    return limit(FUN_005aa7a8(38, 1), 38);
}

f32 cSkillManager::FUN_005aa588() {
    f32 sum = 0.0f;
    sum += FUN_005aa7a8(29, 1);
    sum *= FUN_005aa4b0();
    return (limit(sum, 29) + 100.0f) * 0.01f;
}

f32 cSkillManager::FUN_005aa5f8() {
    return limit(FUN_005aa7a8(39, 1), 39);
}

f32 cSkillManager::FUN_005aa638() {
    return (limit(FUN_005aa7a8(43, 1), 43) + 100.0f) * 0.01f;
}

void cSkillManager::FUN_005aa690(const cSkillPack& pack) {
    unk24 = cSkillPack(pack);
    u32 flags = 0;
    for (s32 i = 0; i < 3; i++) {
        s32 id = unk08.FUN_007113a4(i);
        s32 other = unk24.FUN_007113a4(i);
        for (u32 no = 0; no < 3; no++) {
            if (id != -1) {
                flags |= sSkill::getInstance()->FUN_005aaefc(id, no)->unk02;
            }
            if (other != -1) {
                flags |= sSkill::getInstance()->FUN_005aaefc(other, no)->unk02;
            }
        }
    }
    unk40 = flags;
}

f32 cSkillManager::FUN_005aa768() {
    return limit(FUN_005aa7a8(42, 1), 42);
}

// Right but for the two registers that hold the sums.
#ifdef NON_MATCHING
f32 cSkillManager::FUN_005aa7a8(s32 type, u32 flags) {
    u32 mask = unk44 | flags;
    f32 sum = 0.0f;
    for (s32 i = 0; i < 3; i++) {
        const cSkillPack::Entry* entry = unk08.FUN_00711300(i);
        f32 own = 0.0f;
        for (s32 no = 0; no < 3; no++) {
            const cSkillEffect::Value* effect = sSkill::getEffect(entry->mId, no);
            if (effect && (effect->unk02 & mask) && effect->unk00 == type &&
                (!(effect->unk02 & 0x800) || (unk48 & (2 << entry->mLevel)))) {
                own += effect->unk04[entry->mLevel];
            }
        }
        sum += own;
        if (unk24.FUN_007111e0(i)) {
            entry = unk24.FUN_00711300(i);
            own = 0.0f;
            for (s32 no = 0; no < 3; no++) {
                const cSkillEffect::Value* effect = sSkill::getEffect(entry->mId, no);
                if (effect && (effect->unk02 & mask) && effect->unk00 == type &&
                    (!(effect->unk02 & 0x800) || (unk48 & (2 << entry->mLevel)))) {
                    own += effect->unk04[entry->mLevel];
                }
            }
            sum += own;
        }
    }
    return sum;
}
#endif

bool cSkillManager::FUN_005aa944() {
    return FUN_005aa7a8(47, 1) != 0.0f;
}

f32 cSkillManager::FUN_005aaaf8(u32 flags) {
    f32 sum = 0.0f;
    u32 kind = getIdKind(flags);
    if (kind == ID_WP_HDG_M92F) {
        sum += FUN_005aa7a8(10, 1);
    } else if (kind == ID_WP_SHG_M37) {
        sum += FUN_005aa7a8(11, 1);
    } else if (kind == ID_WP_MHG_MP5) {
        sum += FUN_005aa7a8(12, 1);
    } else if (kind == ID_WP_RLF_S75) {
        sum += FUN_005aa7a8(13, 1);
    } else if (kind == ID_WP_MGN_M29) {
        sum += FUN_005aa7a8(14, 1);
    }
    if (isWeaponId(flags)) {
        sum += FUN_005aa7a8(15, 1);
    }
    sum *= FUN_005aa4b0();
    return (limit(sum, 15) + 100.0f) * 0.01f;
}

f32 cSkillManager::FUN_005aac5c(f32 value, u32 flags) {
    f32 sum = 0.0f;
    if (flags & 0x200800) {
        sum += FUN_005aa7a8(7, 1);
        sum += FUN_005aa7a8(9, 1);
    } else {
        if (flags & 2) {
            sum += FUN_005aa7a8(4, 1);
        } else if (flags & 0x28) {
            sum += FUN_005aa7a8(5, 1);
        } else if (flags & 0x680) {
            sum += FUN_005aa7a8(6, 1);
        }
        flags &= 0x17bf;
        if (flags) {
            sum += FUN_005aa7a8(8, 1);
        }
        sum += FUN_005aa7a8(9, 1);
        if (flags) {
            sum *= FUN_005aa4b0();
        }
    }
    return (s32)(value * toRate(limit(sum, 9) + 100.0f));
}

} // namespace mercs
