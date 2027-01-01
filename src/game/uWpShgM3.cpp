#include "game/uWpShgM3.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008af278[7];
extern const mercs::Unk004e8b24Entry DAT_008af2b0[8][8];
extern mercs::uWeapon::UnkC4 DAT_008af4b0;

namespace mercs {

MT_NEW_INSTANCE(uWpShgM3)

uWpShgM3::~uWpShgM3() {
}

Unk004e8b24List uWpShgM3::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008af278;
    list.end = DAT_008af278 + 7;
    return list;
}

Unk004e8b24List uWpShgM3::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.begin = DAT_008af2b0[(dti->getID() & 0xf0) >> 4];
    list.end = list.begin + 8;
    return list;
}

uWeapon::UnkC4* uWpShgM3::vfC4() const {
    return &DAT_008af4b0;
}

s32 uWpShgM3::vf108(u32 arg) const {
    return DAT_0081501c[arg];
}

} // namespace mercs
