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
    bool FUN_004e6fa4(s8 skill); // probably whether the skill is marked as new
    void FUN_004e6ee8(s8 skill); // takes that mark away
    bool FUN_004e71e4(s8 weapons);
    void FUN_004e6f60(s8 weapons);
    s32 FUN_004e710c(s8 chara); // probably the set of weapons last taken, or -1
    void FUN_004e745c(s8 chara);
    bool FUN_004e74a0(s8 chara);
    void FUN_004e7228(s8 chara);                      // makes the character and costume the last taken
    void FUN_004e7240(s8 chara, s8 weapons);          // sets the set of weapons last taken
    void FUN_004e77f8(s8 chara, s32 slot, s32 skill); // sets the skill in a slot, -1 for none
    s32 FUN_004e8a48();                               // probably the character and costume last taken

    char unk00[0x1e8c];
    Unk00495ad4 unk1E8C; // the achievements
};

} // namespace mercs

#endif
