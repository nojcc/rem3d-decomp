#include "game/uWpMhgMP5.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008af798;

namespace mercs {

uWpMhgMP5::~uWpMhgMP5() {
}

uWeapon::UnkC4* uWpMhgMP5::vfC4() const {
    return &DAT_008af798;
}

} // namespace mercs
