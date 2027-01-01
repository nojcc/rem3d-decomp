#ifndef GAME_U_WP_SHG_HYDRA_H
#define GAME_U_WP_SHG_HYDRA_H

#include "game/uWpShotGun.h"

namespace mercs {

// The Hydra shotgun, going by the class's name.
class uWpShgHydra : public uWpShotGun {
    MT_CLASS(uWpShgHydra)

    uWpShgHydra() {
    }
    virtual ~uWpShgHydra();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
    virtual s32 vf10C();
};

} // namespace mercs

#endif
