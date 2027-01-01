#include "game/uWpMgnM500.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008ae6a8[8];
extern mercs::uWeapon::UnkC4 DAT_008ae8e8;

namespace mercs {

MT_NEW_INSTANCE(uWpMgnM500)

uWpMgnM500::~uWpMgnM500() {
}

Unk004e8b24List uWpMgnM500::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008ae6a8;
    list.end = DAT_008ae6a8 + 8;
    return list;
}

uWeapon::UnkC4* uWpMgnM500::vfC4() const {
    return &DAT_008ae8e8;
}

s32 uWpMgnM500::vf108(u32 arg) const {
    return DAT_00814fec[arg];
}

} // namespace mercs
