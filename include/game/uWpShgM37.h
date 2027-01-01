#ifndef GAME_U_WP_SHG_M37_H
#define GAME_U_WP_SHG_M37_H

#include "game/uWpShotGun.h"

namespace mercs {

// The M37 shotgun.
class uWpShgM37 : public uWpShotGun {
    MT_CLASS(uWpShgM37)

    uWpShgM37() {
    }
    virtual ~uWpShgM37();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
};

} // namespace mercs

#endif
