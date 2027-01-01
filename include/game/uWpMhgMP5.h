#ifndef GAME_U_WP_MHG_MP5_H
#define GAME_U_WP_MHG_MP5_H

#include "game/uWeapon.h"

namespace mercs {

// The MP5 machine gun.
class uWpMhgMP5 : public uWeapon {
    MT_CLASS(uWpMhgMP5)

    uWpMhgMP5() {
    }
    virtual ~uWpMhgMP5();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
};

} // namespace mercs

#endif
