#include "game/uWpHdgMatilda.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008ada30;

namespace mercs {

uWpHdgMatilda::~uWpHdgMatilda() {
}

uWeapon::UnkC4* uWpHdgMatilda::vfC4() const {
    return &DAT_008ada30;
}

} // namespace mercs
