#ifndef GAME_U_MERCE_CHICKEN_H
#define GAME_U_MERCE_CHICKEN_H

#include "game/cMerceChickenStateNet.h"
#include "game/uMerceEnemy.h"

namespace mercs {

class uMerceChicken : public uMerceEnemy {
    MT_CLASS(uMerceChicken)

    virtual void vf78();
    virtual void vfC0(s32 state);
    virtual f32 vfD8(const Unk00498bf0& hit, f32 value);

    cMerceChickenStateBaseNet* FUN_005058d8(); // fills the one it keeps
    void FUN_0050524c();                       // probably moves it along the ground
    void FUN_00505410(bool flying);            // the name of the argument is a guess
    void FUN_0050582c(f32 speed);              // probably moves it forward

    char unk1384[0x128];
    f32 unk14ac; // probably its speed
    char unk14B0[8];
    f32 unk14b8; // probably how fast it runs away
    char unk14BC[4];
    MtVector3 unk14c0; // probably a velocity
    MtVector3 unk14d0; // probably what the velocity gains
    char unk14E0[4];
    cMerceChickenStateBaseNet unk14E4;
};

} // namespace mercs

#endif
