#include "game/uWpHdgRed9.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008ae300;

namespace mercs {

uWpHdgRed9::~uWpHdgRed9() {
}

uWeapon::UnkC4* uWpHdgRed9::vfC4() const {
    return &DAT_008ae300;
}

} // namespace mercs
