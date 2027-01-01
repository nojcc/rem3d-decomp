#ifndef GAME_U_WP_HDG_P8_H
#define GAME_U_WP_HDG_P8_H

#include "game/uWeapon.h"

namespace mercs {

// The P8 handgun, going by the class's name.
class uWpHdgP8 : public uWeapon {
    MT_CLASS(uWpHdgP8)

    uWpHdgP8() {
    }
    virtual ~uWpHdgP8();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
};

} // namespace mercs

#endif
