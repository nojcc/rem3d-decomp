#ifndef GAME_UNK_005D224C_H
#define GAME_UNK_005D224C_H

#include "engine/MtSingleton.h"
#include "types.h"

namespace mercs {

class uCharaBase;

// Probably what numbers the characters. Its class is not known.
class Unk005d224c {
  public:
    MT_SINGLETON(Unk005d224c)

    // Gives the unit the next free serial number. The second argument is not used.
    void FUN_005d224c(uCharaBase* unit, u32* serial);
};

} // namespace mercs

#endif
