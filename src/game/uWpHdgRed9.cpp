#include "game/uWpHdgRed9.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008ae300;

namespace mercs {

uWpHdgRed9::~uWpHdgRed9() {
}

uWeapon::UnkC4* uWpHdgRed9::vfC4() const {
    return &DAT_008ae300;
}

s32 uWpHdgRed9::vf108(u32 arg) const {
    return DAT_00814fd4[arg];
}

} // namespace mercs
