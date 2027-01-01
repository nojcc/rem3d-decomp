#ifndef GAME_U_WP_MGN_L_HAWK_H
#define GAME_U_WP_MGN_L_HAWK_H

#include "game/uWeapon.h"

namespace mercs {

// The magnum that the class's name calls LHawk.
class uWpMgnLHawk : public uWeapon {
    MT_CLASS(uWpMgnLHawk)

    uWpMgnLHawk() {
    }
    virtual ~uWpMgnLHawk();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
};

} // namespace mercs

#endif
