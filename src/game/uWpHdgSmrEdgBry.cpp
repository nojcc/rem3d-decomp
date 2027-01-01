#include "game/uWpHdgSmrEdgBry.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008addd8[7];
extern mercs::uWeapon::UnkC4 DAT_008ae010;

namespace mercs {

uWpHdgSmrEdgBry::~uWpHdgSmrEdgBry() {
}

Unk004e8b24List uWpHdgSmrEdgBry::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008addd8;
    list.end = DAT_008addd8 + 7;
    return list;
}

uWeapon::UnkC4* uWpHdgSmrEdgBry::vfC4() const {
    return &DAT_008ae010;
}

s32 uWpHdgSmrEdgBry::vf108(u32 arg) const {
    return DAT_00814fd4[arg];
}

} // namespace mercs
