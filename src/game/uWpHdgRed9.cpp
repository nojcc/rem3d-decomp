#include "game/uWpHdgRed9.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008ae0c8[7];
extern mercs::uWeapon::UnkC4 DAT_008ae300;

namespace mercs {

MT_NEW_INSTANCE(uWpHdgRed9)

uWpHdgRed9::~uWpHdgRed9() {
}

Unk004e8b24List uWpHdgRed9::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008ae0c8;
    list.end = DAT_008ae0c8 + 7;
    return list;
}

uWeapon::UnkC4* uWpHdgRed9::vfC4() const {
    return &DAT_008ae300;
}

s32 uWpHdgRed9::vf108(u32 arg) const {
    return DAT_00814fd4[arg];
}

} // namespace mercs
