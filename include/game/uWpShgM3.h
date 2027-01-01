#ifndef GAME_U_WP_SHG_M3_H
#define GAME_U_WP_SHG_M3_H

#include "game/uWpShotGun.h"

namespace mercs {

// The M3 shotgun.
class uWpShgM3 : public uWpShotGun {
    MT_CLASS(uWpShgM3)

    uWpShgM3() {
    }
    virtual ~uWpShgM3();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
};

} // namespace mercs

#endif
