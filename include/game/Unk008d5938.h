#ifndef GAME_UNK_008D5938_H
#define GAME_UNK_008D5938_H

#include "types.h"

namespace mercs {

class uCharaBase;

// The class of the object at this address is unknown.
class Unk008d5938 {
  public:
    uCharaBase* FUN_004ecb48(u32 no); // probably the character of a player's number
};

extern Unk008d5938* DAT_008d5938;

} // namespace mercs

#endif
