#ifndef GAME_U_WP_MHG_SG556_H
#define GAME_U_WP_MHG_SG556_H

#include "game/uWeapon.h"

namespace mercs {

// The SG556 machine gun.
class uWpMhgSG556 : public uWeapon {
    MT_CLASS(uWpMhgSG556)

    uWpMhgSG556() {
    }
    virtual ~uWpMhgSG556();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
};

} // namespace mercs

#endif
