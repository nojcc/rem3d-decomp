#ifndef GAME_S_SKILL_H
#define GAME_S_SKILL_H

#include "engine/MtSingleton.h"
#include "game/cSkillPack.h"
#include "game/rSkillParam.h"

namespace mercs {

// The table of skills.
class sSkill : public MtSingleton<sSkill> {
    MT_CLASS(sSkill)

    sSkill();
    virtual ~sSkill();

    const cSkillEffect::Value* FUN_005aaefc(s32 id, u32 no);
    f32 FUN_005ab140(s32 type); // the most the effects of a type can add up to
    s8 FUN_005ab16c(s8 id);     // probably whether the skill is had
    u32 FUN_005ab128(s8 id);    // probably its level
    s32 FUN_005aaeb8(s8 id);    // figures of the skill that the menus show
    s32 FUN_005ab0f4(s8 id);

    // An effect of a skill, or null. The name is ours. Of an effect, unk00 is its type, unk02 its flags and unk04
    // its value by the skill's level.
    static const cSkillEffect::Value* getEffect(s32 id, u32 no) {
        if (id == -1 || id > 30 || no > 3) {
            return 0;
        }
        return getInstance()->FUN_005aaefc(id, no);
    }

    char unk18[0x16c];
    cSkillPack unk184; // probably the skills the player has set
    char unk1A0[0x1c];
};

} // namespace mercs

#endif
