#include "game/uWpHdgM92F.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008ad218[7];
extern mercs::uWeapon::UnkC4 DAT_008ad450;

namespace mercs {

MT_NEW_INSTANCE(uWpHdgM92F)

uWpHdgM92F::~uWpHdgM92F() {
}

Unk004e8b24List uWpHdgM92F::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008ad218;
    list.end = DAT_008ad218 + 7;
    return list;
}

uWeapon::UnkC4* uWpHdgM92F::vfC4() const {
    return &DAT_008ad450;
}

s32 uWpHdgM92F::vf108(u32 arg) const {
    return DAT_00814fd4[arg];
}

} // namespace mercs
