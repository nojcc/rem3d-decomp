#ifndef GAME_U_PLAYER_H
#define GAME_U_PLAYER_H

#include "game/Unk005f22e0.h"
#include "game/cActionCommand.h"
#include "game/cBioItemPack.h"
#include "game/uCharaBase.h"

namespace mercs {

class cEventCollision;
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
    bool FUN_0059f15c(s32 id); // probably whether the ID is not one of a certain kind

    char unkD34[0x14];
    u8 unkD48;
    char unkD49[0x1f];
    cEventCollision* unkD68;
    cActionCommand* unkD6C;
    u8 unkD70; // probably who moves the player; 2 is this console
    char unkD71[0xf];
    Unk005f22e0 unkD80;
    Unk005f22e0 unkD90;
    u32 unkDA0;
    u32 unkDA4;
    u8 unkDA8;
    char unkDA9[0xb];
    s32 unkDB4;
    u8 unkDB8;
    char unkDB9[3];
    u32 unkDBC;
    s32 unkDC0;
    u32 unkDC4;
    Unk005f22e0 unkDC8;
    char unkDD8[4];
    cBioItemPack* unkDDC;
    char unkDE0[0x22c];
    Unk005aa11c* unk100C;
};

} // namespace mercs

#endif
