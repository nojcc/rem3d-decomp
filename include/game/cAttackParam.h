#ifndef GAME_C_ATTACK_PARAM_H
#define GAME_C_ATTACK_PARAM_H

#include "engine/MtObject.h"
#include "game/rAttackParam.h"

namespace mercs {

// The attacks of one character or weapon.
class cAttackParam : public MtObject {
    MT_CLASS(cAttackParam)

    virtual ~cAttackParam();

    void FUN_005ad400(rAttackParam* resource); // probably takes its attacks from it

    // The entry of a number, or null.
    rAttackParam::AttackParam* FUN_005ad4e4(u32 no);
    // How many entries there are; the name is ours.
    s32 getNum() const {
        s32 num = 0;
        if (unk04) {
            num = unk04->num;
        }
        return num;
    }

    rAttackParam* unk04;
};

} // namespace mercs

#endif
