#include "game/uWpHdgSmrEdgBry.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008ae010;

namespace mercs {

uWpHdgSmrEdgBry::~uWpHdgSmrEdgBry() {
}

uWeapon::UnkC4* uWpHdgSmrEdgBry::vfC4() const {
    return &DAT_008ae010;
}

s32 uWpHdgSmrEdgBry::vf108(u32 arg) const {
    return DAT_00814fd4[arg];
}

} // namespace mercs
