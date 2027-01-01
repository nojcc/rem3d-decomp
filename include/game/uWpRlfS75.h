#ifndef GAME_U_WP_RLF_S75_H
#define GAME_U_WP_RLF_S75_H

#include "game/uWeapon.h"

namespace mercs {

// The S75 rifle.
class uWpRlfS75 : public uWeapon {
    MT_CLASS(uWpRlfS75)

    uWpRlfS75() {
    }
    virtual ~uWpRlfS75();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
};

} // namespace mercs

#endif
