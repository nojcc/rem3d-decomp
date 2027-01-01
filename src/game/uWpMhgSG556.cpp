#include "game/uWpMhgSG556.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008afd68;

namespace mercs {

uWpMhgSG556::~uWpMhgSG556() {
}

uWeapon::UnkC4* uWpMhgSG556::vfC4() const {
    return &DAT_008afd68;
}

s32 uWpMhgSG556::vf108(u32 arg) const {
    return DAT_00815004[arg];
}

} // namespace mercs
