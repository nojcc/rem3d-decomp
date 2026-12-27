#ifndef GAME_U_PLAYER_H
#define GAME_U_PLAYER_H

#include "game/Unk005f22e0.h"
#include "game/uCharaBase.h"

namespace mercs {

class Unk004fed24 {
  public:
    void FUN_004fed24(s32 arg);
};

class cEventCollision;

// Probably what is asked whether a sequence has been reached; its class is unknown.
class Unk0070d894 {
  public:
    bool FUN_0070d894(u32 no) const;
    bool FUN_0070d968() const;
};

// What the player points at to play a sound or an effect; its class is unknown.
class Unk0049ad10 {
  public:
    void FUN_0049ad10(u32 id, bool flag);
};

struct Unk0049bebc {
    void FUN_0049bebc();

    char unk00[0xc];
    u16 unk0C;
    char unk0E[0x7e];
    Unk0049ad10* unk8C;

    void setUnk0C(u16 value) { // the name is ours
        unk0C = value;
    }
};

class uPlayer : public uCharaBase {
    MT_CLASS(uPlayer)

    void FUN_00588f94(u32 arg);
    bool FUN_0058322c();
    bool FUN_0059f15c(s32 id); // probably whether the ID is not one of a certain kind

    char unkD38[0x10];
    u8 unkD48;
    char unkD49[0x1f];
    cEventCollision* unkD68;
    Unk0049bebc* unkD6C;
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
    Unk004fed24* unkDDC;
    char unkDE0[0x230];
};

} // namespace mercs

#endif
