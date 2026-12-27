#ifndef GAME_C_SKILL_PACK_H
#define GAME_C_SKILL_PACK_H

#include "engine/MtObject.h"

namespace mercs {

// A set of up to three skills.
class cSkillPack : public MtObject {
    MT_CLASS(cSkillPack)

    // The names are ours.
    struct Entry {
        s8 mId; // -1 when empty
        u32 mLevel;
    };

    cSkillPack();
    virtual ~cSkillPack();
    virtual void vf10(MtPropertyList* list);

    void FUN_005a8b70(u32 no, s8 id, u32 level);
    void FUN_005a8bb0(); // empties the set
    bool FUN_007111e0(u32 no) const;
    const Entry* FUN_00711300(u32 no) const;
    s8 FUN_007113a4(u32 no) const;

    Entry mEntry[3];
};

} // namespace mercs

#endif
