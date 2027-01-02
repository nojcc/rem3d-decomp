#ifndef GAME_U_PLAGA_H
#define GAME_U_PLAGA_H

#include "game/uMerceEnemy.h"

namespace mercs {

class uMajini;

// Probably the parasite that comes out of a Majini.
class uPlaga : public uMerceEnemy {
    MT_CLASS(uPlaga)

    uPlaga();
    virtual void vf78();
    virtual void vf88();
    virtual void vf8C();
    virtual u32 vfA8(const Unk00498bf0& hit);
    virtual void vfB4(const Unk00498bf0& hit, cCharaEffect::Handle& effect);

    // Probably the Majini it came out of: its parent, kept on the first call.
    uMajini* FUN_00572dbc();

    uMajini* unk1384;
};

} // namespace mercs

#endif
