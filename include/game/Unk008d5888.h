#ifndef GAME_UNK008D5888_H
#define GAME_UNK008D5888_H

#include "engine/MtSingleton.h"
#include "game/sAchievement.h"

namespace mercs {

// Probably the program's save data.
struct Unk008d5888 {
    MT_SINGLETON(Unk008d5888)

    // The best rank any character has in a stage, the best 0; -1 for none.
    s32 FUN_004e763c(u32 mode, s32 group, s32 no);

    char unk00[0x1e8c];
    Unk00495ad4 unk1E8C; // the achievements
};

} // namespace mercs

#endif
