#include "game/uWpHdgMatilda.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008ad7f8[7];
extern mercs::uWeapon::UnkC4 DAT_008ada30;

namespace mercs {

uWpHdgMatilda::~uWpHdgMatilda() {
}

Unk004e8b24List uWpHdgMatilda::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008ad7f8;
    list.end = DAT_008ad7f8 + 7;
    return list;
}

uWeapon::UnkC4* uWpHdgMatilda::vfC4() const {
    return &DAT_008ada30;
}

s32 uWpHdgMatilda::vf108(u32 arg) const {
    return DAT_00814fd4[arg];
}

} // namespace mercs
