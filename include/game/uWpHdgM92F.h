#ifndef GAME_U_WP_HDG_M92F_H
#define GAME_U_WP_HDG_M92F_H

#include "game/uWeapon.h"

namespace mercs {

// The M92F handgun.
class uWpHdgM92F : public uWeapon {
    MT_CLASS(uWpHdgM92F)

    uWpHdgM92F() {
    }
    virtual ~uWpHdgM92F();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
};

} // namespace mercs

#endif
