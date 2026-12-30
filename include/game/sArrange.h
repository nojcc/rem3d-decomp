#ifndef GAME_S_ARRANGE_H
#define GAME_S_ARRANGE_H

#include "engine/cSystem.h"
#include "game/Unk00899720.h"

namespace mercs {

class uCharaBase;

// Only the members used are declared.
class sArrange : public cSystem, public Unk00899720<sArrange> {
    MT_CLASS(sArrange)

    // Gives the unit the next free serial number. The second argument is not used.
    void FUN_005d224c(uCharaBase* unit, u32* serial);

    char unk1C[0x3cc];
};

} // namespace mercs

#endif
