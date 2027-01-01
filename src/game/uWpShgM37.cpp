#include "game/uWpShgM37.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008aeec8;

namespace mercs {

uWpShgM37::~uWpShgM37() {
}

uWeapon::UnkC4* uWpShgM37::vfC4() const {
    return &DAT_008aeec8;
}

s32 uWpShgM37::vf108(u32 arg) const {
    return DAT_0081501c[arg];
}

} // namespace mercs
