#include "game/uWpMgnLHawk.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008aebd8;

namespace mercs {

uWpMgnLHawk::~uWpMgnLHawk() {
}

uWeapon::UnkC4* uWpMgnLHawk::vfC4() const {
    return &DAT_008aebd8;
}

s32 uWpMgnLHawk::vf108(u32 arg) const {
    return DAT_00814fec[arg];
}

} // namespace mercs
