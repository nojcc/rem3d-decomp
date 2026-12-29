#ifndef GAME_U_MAJINI_H
#define GAME_U_MAJINI_H

#include "game/cNeckControl.h"
#include "game/uMerceEnemy.h"

namespace mercs {

class uMajini : public uMerceEnemy {
    MT_CLASS(uMajini)

    u32 mDominantArm;
    char unk1388[0x88];
    u32 unk1410; // flags
    char unk1414[0x64];
    cNeckControl unk1478; // turns the neck
    char unk1570[0x1d0];
};

} // namespace mercs

#endif
