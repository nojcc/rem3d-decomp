#ifndef GAME_U_OBJ_MODEL_H
#define GAME_U_OBJ_MODEL_H

#include "game/uCharaBase.h"

namespace mercs {

class cActionCommand;
class cEventCollision;

// The base of the gimmicks: ladders, pulleys, doors and the like. Only what the gimmicks' states use is declared.
class uObjModel : public uCharaBase {
    MT_CLASS(uObjModel)

    char unkD34[0x34];
    cEventCollision* unkD68;
    cActionCommand* unkD6C;
    u8 unkD70; // probably who moves it; 2 is this console
    char unkD71[0xf];
};

} // namespace mercs

#endif
