#include "game/uWpRlfDragunov.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008b0348;

namespace mercs {

uWpRlfDragunov::~uWpRlfDragunov() {
}

uWeapon::UnkC4* uWpRlfDragunov::vfC4() const {
    return &DAT_008b0348;
}

} // namespace mercs
