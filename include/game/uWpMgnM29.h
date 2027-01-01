#ifndef GAME_U_WP_MGN_M29_H
#define GAME_U_WP_MGN_M29_H

#include "game/uWeapon.h"

namespace mercs {

// The M29 magnum, going by the class's name.
class uWpMgnM29 : public uWeapon {
    MT_CLASS(uWpMgnM29)

    uWpMgnM29() {
    }
    virtual ~uWpMgnM29();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
};

} // namespace mercs

#endif
