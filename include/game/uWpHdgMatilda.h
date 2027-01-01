#ifndef GAME_U_WP_HDG_MATILDA_H
#define GAME_U_WP_HDG_MATILDA_H

#include "game/uWeapon.h"

namespace mercs {

// The Matilda handgun, going by the class's name.
class uWpHdgMatilda : public uWeapon {
    MT_CLASS(uWpHdgMatilda)

    uWpHdgMatilda() {
    }
    virtual ~uWpHdgMatilda();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
    virtual s32 vf108(u32 arg) const;
};

} // namespace mercs

#endif
