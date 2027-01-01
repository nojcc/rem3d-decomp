#include "game/uWpRlfDragunov.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008b0348;

namespace mercs {

uWpRlfDragunov::~uWpRlfDragunov() {
}

uWeapon::UnkC4* uWpRlfDragunov::vfC4() const {
    return &DAT_008b0348;
}

s32 uWpRlfDragunov::vf108(u32 arg) const {
    return DAT_00815034[arg];
}

} // namespace mercs
