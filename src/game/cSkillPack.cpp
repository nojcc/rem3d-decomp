#include "game/cSkillPack.h"

#include "game/Unk005f205c.h"
#include "game/sSkill.h"

// The path of this file in the original's build, which its assertions pass.
extern const char DAT_0081798c[];

namespace mercs {

MT_NEW_INSTANCE(cSkillPack)

cSkillPack::MyDTI cSkillPack::DTI("cSkillPack", dtiOf<MtObject>(), sizeof(cSkillPack), 0, 0, 0, 1);

cSkillPack::cSkillPack() {
    FUN_005a8bb0();
}

cSkillPack::~cSkillPack() {
}

void cSkillPack::vf10(MtPropertyList* list) {
}

// The original keeps both strings behind one address here.
#ifdef NON_MATCHING
void cSkillPack::FUN_005a8b70(u32 no, s8 id, u32 level) {
    if (no >= 3) {
        FUN_005f205c(DAT_0081798c, 104, "index < MAX_SET_SKILL");
    }
    mEntry[no].mId = id;
    mEntry[no].mLevel = level;
}
#endif

void cSkillPack::FUN_005a8bb0() {
    for (s32 i = 0; i < 3; i++) {
        mEntry[i].mId = -1;
        mEntry[i].mLevel = 0;
    }
}

bool cSkillPack::FUN_007111e0(u32 no) const {
    if (no >= 3) {
        FUN_005f205c(DAT_0081798c, 119, "index < MAX_SET_SKILL");
    }
    const Entry& entry = mEntry[no];
    for (u32 i = 0; i < 3; i++) {
        if (entry.mId != -1) {
            const cSkillEffect::Value* effect = sSkill::getInstance()->FUN_005aaefc(entry.mId, i);
            if (effect->unk00 == 48) {
                for (u32 j = 0; j < entry.mLevel + 1; j++) {
                    if (effect->unk04[j] != 0.0f) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// The original keeps both strings behind one address here.
#ifdef NON_MATCHING
const cSkillPack::Entry* cSkillPack::FUN_00711300(u32 no) const {
    if (no >= 3) {
        FUN_005f205c(DAT_0081798c, 119, "index < MAX_SET_SKILL");
    }
    return &mEntry[no];
}
#endif

s8 cSkillPack::FUN_007113a4(u32 no) const {
    if (no >= 3) {
        FUN_005f205c(DAT_0081798c, 119, "index < MAX_SET_SKILL");
    }
    return mEntry[no].mId;
}

} // namespace mercs
