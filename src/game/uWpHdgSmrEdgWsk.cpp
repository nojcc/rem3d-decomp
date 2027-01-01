#include "game/uWpHdgSmrEdgWsk.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008adae8[7];
extern const mercs::Unk004e8b24Entry DAT_008adb20[8][8];
extern mercs::uWeapon::UnkC4 DAT_008add20;

namespace mercs {

MT_NEW_INSTANCE(uWpHdgSmrEdgWsk)

uWpHdgSmrEdgWsk::~uWpHdgSmrEdgWsk() {
}

Unk004e8b24List uWpHdgSmrEdgWsk::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008adae8;
    list.end = DAT_008adae8 + 7;
    return list;
}

Unk004e8b24List uWpHdgSmrEdgWsk::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.begin = DAT_008adb20[(dti->getID() & 0xf0) >> 4];
    list.end = list.begin + 8;
    return list;
}

uWeapon::UnkC4* uWpHdgSmrEdgWsk::vfC4() const {
    return &DAT_008add20;
}

s32 uWpHdgSmrEdgWsk::vf108(u32 arg) const {
    return DAT_00814fd4[arg];
}

} // namespace mercs
