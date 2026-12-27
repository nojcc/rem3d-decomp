#ifndef DEMO_U_PLAYER_H
#define DEMO_U_PLAYER_H

#include "demo/uCharaBase.h"

namespace app {

// The classes below are named after a function of theirs; only the members used are declared.
class Unk003de218 {
  public:
    void FUN_003de218();

    char unk00[4];
    u8 unk04;
    char unk05[0xb];
    u8 unk10;
};

class Unk0045d9b4 {
  public:
    void FUN_0045d9b4(bool on);
};

class Unk00459334 {
  public:
    void FUN_00459334(bool on, f32 value);
};

class Unk003bd220 {
  public:
    void FUN_003bd220(bool on);
};

// Named after its offset in the player.
struct UnkD60 {
    char unk00[0xc];
    u8 unk0C;
    void setUnk0C(bool on) {
        unk0C = on;
    }
};

class uPlayer : public uCharaBase {
    MT_CLASS(uPlayer)

    void FUN_00429a68();

    char unkD30[0x30];
    UnkD60* unkD60;
    Unk003bd220* unkD64;
    char unkD68[0x308];
};

} // namespace app

#endif
