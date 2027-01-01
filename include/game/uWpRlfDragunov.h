#ifndef GAME_U_WP_RLF_DRAGUNOV_H
#define GAME_U_WP_RLF_DRAGUNOV_H

#include "game/uWeapon.h"

namespace mercs {

// The Dragunov rifle.
class uWpRlfDragunov : public uWeapon {
    MT_CLASS(uWpRlfDragunov)

    uWpRlfDragunov() {
    }
    virtual ~uWpRlfDragunov();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
};

} // namespace mercs

#endif
