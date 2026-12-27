#ifndef GAME_S_ACHIEVEMENT_H
#define GAME_S_ACHIEVEMENT_H

#include "engine/MtSingleton.h"

namespace mercs {

class sAchievement : public MtSingleton<sAchievement> {
    MT_CLASS(sAchievement)

    void FUN_004975e0(u32 no); // probably counts towards achievement no

    char unk18[0xf8];
};

} // namespace mercs

#endif
