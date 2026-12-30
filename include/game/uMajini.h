#ifndef GAME_U_MAJINI_H
#define GAME_U_MAJINI_H

#include "game/cNeckControl.h"
#include "game/uMerceEnemy.h"

namespace mercs {

class uMajini : public uMerceEnemy {
    MT_CLASS(uMajini)

    virtual void vf3C();
    virtual bool vf74(cResource* resource, u32 no);
    virtual void vf78();
    virtual void vf8C();
    virtual void vfC0(s32 state);
    virtual void vf88();
    virtual void vf90();
    virtual f32 vf98(const Unk00498bf0& hit);
    virtual void vfDC(u32 state, u32 arg1);
    virtual bool vfE0();
    virtual bool vfF4();

    u32 mDominantArm;
    char unk1388[0x88];
    u32 unk1410; // flags
    char unk1414[0x64];
    cNeckControl unk1478; // turns the neck
    char unk1570[0x1d0];
};

} // namespace mercs

#endif
