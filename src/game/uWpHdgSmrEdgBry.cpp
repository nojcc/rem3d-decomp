#include "game/uWpHdgSmrEdgBry.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008ae010;

namespace mercs {

uWpHdgSmrEdgBry::~uWpHdgSmrEdgBry() {
}

uWeapon::UnkC4* uWpHdgSmrEdgBry::vfC4() const {
    return &DAT_008ae010;
}

} // namespace mercs
