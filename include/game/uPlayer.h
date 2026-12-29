#ifndef GAME_U_PLAYER_H
#define GAME_U_PLAYER_H

#include "game/cBioItemPack.h"
#include "game/uCharaBase.h"

namespace mercs {

class uCameraManage;

// Probably what is asked whether a sequence has been reached; its class is unknown.
class Unk0070d894 {
  public:
    bool FUN_0070d894(u32 no) const;
    bool FUN_0070d968() const;
};

// What a player holds at 0x100C; its class is unknown.
class Unk005aa11c {
  public:
    f32 FUN_005aa11c(); // probably a chance from 0 to 1
};

class uPlayer : public uCharaBase {
    MT_CLASS(uPlayer)

    uCameraManage* FUN_005861c4(); // the camera it is seen through
    void FUN_00588f94(u32 arg);
    bool FUN_0058322c();

    char unkD34[0x14];
    u8 unkD48;
    char unkD49[0x93];
    cBioItemPack* unkDDC;
    char unkDE0[0x22c];
    Unk005aa11c* unk100C;
};

} // namespace mercs

#endif
