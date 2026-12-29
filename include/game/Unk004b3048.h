#ifndef GAME_UNK_004B3048_H
#define GAME_UNK_004B3048_H

#include "engine/MtSingleton.h"
#include "engine/cUnit.h"

namespace mercs {

// A system the executable does not register: it shows and hides one unit.
class Unk004b3048 : public MtSingleton<Unk004b3048> {
  public:
    void FUN_004b2f70(); // hides the unit
    void FUN_004b3048(); // shows the unit

    cUnit* unk18;
};

} // namespace mercs

#endif
