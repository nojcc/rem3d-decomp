#include "game/uWpHdgM92F.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008ad450;

namespace mercs {

uWpHdgM92F::~uWpHdgM92F() {
}

uWeapon::UnkC4* uWpHdgM92F::vfC4() const {
    return &DAT_008ad450;
}

s32 uWpHdgM92F::vf108(u32 arg) const {
    return DAT_00814fd4[arg];
}

} // namespace mercs
