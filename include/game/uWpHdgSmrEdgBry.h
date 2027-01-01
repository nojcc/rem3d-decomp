#ifndef GAME_U_WP_HDG_SMR_EDG_BRY_H
#define GAME_U_WP_HDG_SMR_EDG_BRY_H

#include "game/uWeapon.h"

namespace mercs {

// Probably Barry's Samurai Edge handgun.
class uWpHdgSmrEdgBry : public uWeapon {
    MT_CLASS(uWpHdgSmrEdgBry)

    uWpHdgSmrEdgBry() {
    }
    virtual ~uWpHdgSmrEdgBry();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
};

} // namespace mercs

#endif
