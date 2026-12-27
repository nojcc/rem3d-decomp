#ifndef GAME_STATE_BASE_H
#define GAME_STATE_BASE_H

#include "game/cCharaStateBase.h"

namespace mercs {

class Unk0070d894;
class uPlayer;

class StateBase : public cCharaStateBase {
    MT_CLASS(StateBase)

    StateBase() : cCharaStateBase(0, 0) {
    }

    static Unk0070d894* FUN_005a5bf4();
    static void FUN_005a6980(uPlayer* player, bool on);
    static void FUN_005a69d8(uPlayer* player);
    static void FUN_005a6fcc(uPlayer* player, bool on);
};

} // namespace mercs

#endif
