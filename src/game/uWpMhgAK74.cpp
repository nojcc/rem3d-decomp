#include "game/uWpMhgAK74.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008afa80;

namespace mercs {

uWpMhgAK74::~uWpMhgAK74() {
}

uWeapon::UnkC4* uWpMhgAK74::vfC4() const {
    return &DAT_008afa80;
}

} // namespace mercs
