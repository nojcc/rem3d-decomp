#include "game/uWpMgnM29.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008ae5f0;

namespace mercs {

uWpMgnM29::~uWpMgnM29() {
}

uWeapon::UnkC4* uWpMgnM29::vfC4() const {
    return &DAT_008ae5f0;
}

s32 uWpMgnM29::vf108(u32 arg) const {
    return DAT_00814fec[arg];
}

} // namespace mercs
