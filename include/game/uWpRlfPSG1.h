#ifndef GAME_U_WP_RLF_PSG1_H
#define GAME_U_WP_RLF_PSG1_H

#include "game/uWeapon.h"

namespace mercs {

// The PSG-1 rifle.
class uWpRlfPSG1 : public uWeapon {
    MT_CLASS(uWpRlfPSG1)

    uWpRlfPSG1() {
    }
    virtual ~uWpRlfPSG1();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
};

} // namespace mercs

#endif
