#include "game/uWpShgHydra.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008af1c0;

namespace mercs {

uWpShgHydra::~uWpShgHydra() {
}

uWeapon::UnkC4* uWpShgHydra::vfC4() const {
    return &DAT_008af1c0;
}

s32 uWpShgHydra::vf108(u32 arg) const {
    return DAT_0081501c[arg];
}

s32 uWpShgHydra::vf10C() {
    return DAT_00814fc0[2];
}

} // namespace mercs
