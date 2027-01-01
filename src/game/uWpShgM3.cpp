#include "game/uWpShgM3.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008af4b0;

namespace mercs {

uWpShgM3::~uWpShgM3() {
}

uWeapon::UnkC4* uWpShgM3::vfC4() const {
    return &DAT_008af4b0;
}

} // namespace mercs
