#ifndef GAME_U_MAJINI_H
#define GAME_U_MAJINI_H

#include "game/uMerceEnemy.h"

namespace mercs {

class Unk00501774 {
  public:
    void FUN_00501774(bool on, f32 value);
};

class uMajini : public uMerceEnemy {
    MT_CLASS(uMajini)

    u32 mDominantArm;
    char unk1388[0x88];
    u32 unk1410; // flags
    char unk1414[0x64];
    Unk00501774 unk1478;
    char unk1479[0x2c7];
};

} // namespace mercs

#endif
