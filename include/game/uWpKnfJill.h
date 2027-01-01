#ifndef GAME_U_WP_KNF_JILL_H
#define GAME_U_WP_KNF_JILL_H

#include "game/uWeapon.h"

namespace mercs {

// Jill's knife, going by the class's name.
class uWpKnfJill : public uWeapon {
    MT_CLASS(uWpKnfJill)

    uWpKnfJill() {
    }
    virtual ~uWpKnfJill();
    virtual Unk004e8b24List vf70() const;
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const;
    virtual UnkC4* vfC4() const;
};

} // namespace mercs

#endif
