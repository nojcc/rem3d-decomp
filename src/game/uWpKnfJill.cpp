#include "game/uWpKnfJill.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008b1f70;

namespace mercs {

uWpKnfJill::~uWpKnfJill() {
}

uWeapon::UnkC4* uWpKnfJill::vfC4() const {
    return &DAT_008b1f70;
}

} // namespace mercs
