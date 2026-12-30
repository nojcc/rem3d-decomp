#ifndef GAME_C_ATTACK_PARAM_H
#define GAME_C_ATTACK_PARAM_H

#include "engine/MtObject.h"

namespace mercs {

class rAttackParam;

// Nothing of it is declared yet but its registered size, 0x8.
class cAttackParam : public MtObject {
    MT_CLASS(cAttackParam)

    virtual ~cAttackParam();

    void FUN_005ad400(rAttackParam* resource); // probably takes its attacks from it

    u8 unk04[0x4];
};

} // namespace mercs

#endif
