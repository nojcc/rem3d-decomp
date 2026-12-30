#ifndef GAME_C_SKILL_MANAGER_H
#define GAME_C_SKILL_MANAGER_H

#include "engine/MtObject.h"
#include "game/Unk005f22e0.h"
#include "game/cSkillPack.h"

namespace mercs {

// What the skills of one player add up to.
class cSkillManager : public MtObject {
    MT_CLASS(cSkillManager)

    cSkillManager(MtObject* owner = 0);
    virtual ~cSkillManager();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // probably called once a frame

    f32 FUN_005a98f4();
    bool FUN_005a994c();
    bool FUN_005aa234();
    f32 FUN_005a9a64(u32 weaponId, f32 num); // probably adds to how many a weapon holds
    f32 FUN_005a9dbc();
    f32 FUN_005aa11c(); // probably a chance from 0 to 1
    f32 FUN_005aa170(u32 flags);
    f32 FUN_005aa2bc(u32 flags);
    bool FUN_005aa374();
    f32 FUN_005aa3a0();
    f32 FUN_005aa3e0(f32 value);
    f32 FUN_005aa4b0(); // the rate the other effects are multiplied by
    f32 FUN_005aa508();
    f32 FUN_005aa548();
    f32 FUN_005aa588();
    f32 FUN_005aa5f8();
    f32 FUN_005aa638();
    void FUN_005aa690(const cSkillPack& pack);
    f32 FUN_005aa768();
    f32 FUN_005aa7a8(s32 type, u32 flags); // the sum of the effects of a type
    bool FUN_005aa944();
    f32 FUN_005aaaf8(u32 flags);
    f32 FUN_005aac5c(f32 value, u32 flags);

    MtObject* mpOwner; // probably the player
    cSkillPack unk08;
    cSkillPack unk24;
    u32 unk40; // the effects' flags of both sets
    u32 unk44;
    u32 unk48;
    Unk005e535c unk4C;
    Unk005e535c unk5C;
};

} // namespace mercs

#endif
