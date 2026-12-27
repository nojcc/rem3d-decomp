#ifndef GAME_U_PLAYER_H
#define GAME_U_PLAYER_H

#include "game/uCharaBase.h"

namespace mercs {

class Unk004fed24 {
  public:
    void FUN_004fed24(s32 arg);
};

class uPlayer : public uCharaBase {
    MT_CLASS(uPlayer)

    char unkD38[0x10];
    u8 unkD48;
    char unkD49[0x93];
    Unk004fed24* unkDDC;
    char unkDE0[0x230];
};

} // namespace mercs

#endif
