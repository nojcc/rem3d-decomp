#ifndef GAME_U_WP_HDG_RED9_H
#define GAME_U_WP_HDG_RED9_H

#include "game/uWeapon.h"

namespace mercs {

// The Red9 handgun.
class uWpHdgRed9 : public uWeapon {
    MT_CLASS(uWpHdgRed9)

    uWpHdgRed9() {
    }
    virtual ~uWpHdgRed9();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
};

} // namespace mercs

#endif
