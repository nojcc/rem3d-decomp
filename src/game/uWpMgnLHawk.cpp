#include "game/uWpMgnLHawk.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008aebd8;

namespace mercs {

uWpMgnLHawk::~uWpMgnLHawk() {
}

uWeapon::UnkC4* uWpMgnLHawk::vfC4() const {
    return &DAT_008aebd8;
}

} // namespace mercs
