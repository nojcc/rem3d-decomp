#include "game/uWpHdgSmrEdgWsk.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008add20;

namespace mercs {

uWpHdgSmrEdgWsk::~uWpHdgSmrEdgWsk() {
}

uWeapon::UnkC4* uWpHdgSmrEdgWsk::vfC4() const {
    return &DAT_008add20;
}

s32 uWpHdgSmrEdgWsk::vf108(u32 arg) const {
    return DAT_00814fd4[arg];
}

} // namespace mercs
