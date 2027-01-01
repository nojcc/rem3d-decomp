#ifndef GAME_U_WP_HDG_SMR_EDG_WSK_H
#define GAME_U_WP_HDG_SMR_EDG_WSK_H

#include "game/uWeapon.h"

namespace mercs {

// Probably Wesker's Samurai Edge handgun.
class uWpHdgSmrEdgWsk : public uWeapon {
    MT_CLASS(uWpHdgSmrEdgWsk)

    uWpHdgSmrEdgWsk() {
    }
    virtual ~uWpHdgSmrEdgWsk();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
};

} // namespace mercs

#endif
