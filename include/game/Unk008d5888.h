#ifndef GAME_UNK008D5888_H
#define GAME_UNK008D5888_H

#include "game/sAchievement.h"

namespace mercs {

// Probably the program's save data.
struct Unk008d5888 {
    char unk00[0x1e8c];
    Unk00495ad4 unk1E8C; // the achievements
};

extern Unk008d5888* DAT_008d5888;

} // namespace mercs

#endif
