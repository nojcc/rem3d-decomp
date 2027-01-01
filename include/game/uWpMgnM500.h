#ifndef GAME_U_WP_MGN_M500_H
#define GAME_U_WP_MGN_M500_H

#include "game/uWeapon.h"

namespace mercs {

// The M500 magnum.
class uWpMgnM500 : public uWeapon {
    MT_CLASS(uWpMgnM500)

    uWpMgnM500() {
    }
    virtual ~uWpMgnM500();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
};

} // namespace mercs

#endif
