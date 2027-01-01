#include "game/uWpHdgP8.h"

// Only declared: the values are the game's data.
extern mercs::uWeapon::UnkC4 DAT_008ad740;

namespace mercs {

uWpHdgP8::~uWpHdgP8() {
}

uWeapon::UnkC4* uWpHdgP8::vfC4() const {
    return &DAT_008ad740;
}

s32 uWpHdgP8::vf108(u32 arg) const {
    return DAT_00814fd4[arg];
}

} // namespace mercs
