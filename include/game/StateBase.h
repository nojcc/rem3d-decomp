#ifndef GAME_STATE_BASE_H
#define GAME_STATE_BASE_H

#include "game/cCharaStateBase.h"

namespace mercs {

class uPlayer;
class uObjModel;

class StateBase : public cCharaStateBase {
    MT_CLASS(StateBase)

    StateBase() : cCharaStateBase(0, 0) {
    }

    static uPlayer* FUN_005a5bf4(); // probably the player of this console
    static void FUN_005a6980(uObjModel* gimmick, bool on);
    static void FUN_005a69d8(uObjModel* gimmick);
    static void FUN_005a6fcc(uObjModel* gimmick, bool on);
};

} // namespace mercs

#endif
