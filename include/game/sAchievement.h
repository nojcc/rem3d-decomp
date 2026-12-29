#ifndef GAME_S_ACHIEVEMENT_H
#define GAME_S_ACHIEVEMENT_H

#include "engine/MtSingleton.h"

namespace mercs {

class sAchievement : public MtSingleton<sAchievement> {
    MT_CLASS(sAchievement)

    void FUN_004975e0(u32 no); // probably counts towards achievement no
    void FUN_00497900(u32 arg);
    void FUN_00497998(u32 id);

    char unk18[3];
    u8 unk1B;
    char unk1C[0xf4];
};

// The pointer of sAchievement's instance, read as a plain pointer: getInstance's volatile read keeps the load before
// the argument in EmotionProvokeState::vf30, where the image has it after.
extern sAchievement* DAT_008d5830;

} // namespace mercs

#endif
