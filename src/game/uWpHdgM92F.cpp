#include "game/uWpHdgM92F.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008ad450;

namespace mercs {

uWpHdgM92F::~uWpHdgM92F() {
}

uWeapon::UnkC4* uWpHdgM92F::vfC4() const {
    return &DAT_008ad450;
}

} // namespace mercs
