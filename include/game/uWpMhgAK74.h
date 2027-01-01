#ifndef GAME_U_WP_MHG_AK74_H
#define GAME_U_WP_MHG_AK74_H

#include "game/uWeapon.h"

namespace mercs {

// The AK-74 machine gun.
class uWpMhgAK74 : public uWeapon {
    MT_CLASS(uWpMhgAK74)

    uWpMhgAK74() {
    }
    virtual ~uWpMhgAK74();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
};

} // namespace mercs

#endif
