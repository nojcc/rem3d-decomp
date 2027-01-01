#include "game/uWpRlfPSG1.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008b0638;

namespace mercs {

uWpRlfPSG1::~uWpRlfPSG1() {
}

uWeapon::UnkC4* uWpRlfPSG1::vfC4() const {
    return &DAT_008b0638;
}

s32 uWpRlfPSG1::vf108(u32 arg) const {
    return DAT_00815034[arg];
}

} // namespace mercs
