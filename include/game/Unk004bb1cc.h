#ifndef GAME_UNK004BB1CC_H
#define GAME_UNK004BB1CC_H

#include "types.h"

namespace mercs {

// Functions about the characters and their costumes. A character's number with a costume is the character's, plus 10
// for the second costume.
bool FUN_004bb1cc(s8 chara, s32 skill); // probably whether the character has the skill already
s32 FUN_004bb318(s8 chara, s32 no);
s32 FUN_004bb4c8(s32 skill);             // probably the skill and its level as one number
s32 FUN_004bb73c(s32 chara, s8 costume); // the number with the costume
s32 FUN_004bb868(s8 chara, s32 no);      // probably the level of the skill in a slot
s32 FUN_004bb8dc(s32 level, s32 skill);  // probably the message of the skill at a level
s8 FUN_004bb8c0(s8* chara, s32 value);   // splits a number with a costume, and returns the costume
s32 FUN_004bba2c(s32 chara, s8 costume); // probably the number under which it is unlocked
s32 FUN_004bbb10(s32 weapons);           // probably the number under which a set of weapons is unlocked

} // namespace mercs

#endif
