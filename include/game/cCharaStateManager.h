#ifndef GAME_C_CHARA_STATE_MANAGER_H
#define GAME_C_CHARA_STATE_MANAGER_H

#include "engine/MtObject.h"

namespace mercs {

// Probably holds the state a character is in.
class cCharaStateManager : public MtObject {
    MT_CLASS(cCharaStateManager)

    void FUN_00517a84(u32 no); // called with the number uCharaBase keeps at unkCC0
    void FUN_00518108();
    void FUN_005181e8();
    u32 FUN_00700f08() const;                                           // probably the ID of the state's class
    void FUN_005175e0(const MtDTI* state, u32 arg1, const void* param); // probably requests a state

    void FUN_00518514(u32 state, u32 arg1, const void* param); // probably enters the state of a number

    char unk04[0x38];
    u32 unk3C;
    char unk40[0x34];
};

} // namespace mercs

#endif
