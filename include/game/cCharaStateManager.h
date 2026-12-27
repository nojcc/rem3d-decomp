#ifndef GAME_C_CHARA_STATE_MANAGER_H
#define GAME_C_CHARA_STATE_MANAGER_H

#include "engine/MtObject.h"

namespace mercs {

// Probably holds the state a character is in.
class cCharaStateManager : public MtObject {
    MT_CLASS(cCharaStateManager)

    char unk04[0x38];
    u32 unk3C;
    char unk40[0x34];
};

} // namespace mercs

#endif
