#include "game/uWpShgM37.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008aec90[7];
extern const mercs::Unk004e8b24Entry DAT_008aecc8[8][8];
extern mercs::uWeapon::UnkC4 DAT_008aeec8;

namespace mercs {

MT_NEW_INSTANCE(uWpShgM37)

uWpShgM37::~uWpShgM37() {
}

Unk004e8b24List uWpShgM37::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008aec90;
    list.end = DAT_008aec90 + 7;
    return list;
}

Unk004e8b24List uWpShgM37::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.begin = DAT_008aecc8[(dti->getID() & 0xf0) >> 4];
    list.end = list.begin + 8;
    return list;
}

uWeapon::UnkC4* uWpShgM37::vfC4() const {
    return &DAT_008aeec8;
}

s32 uWpShgM37::vf108(u32 arg) const {
    return DAT_0081501c[arg];
}

} // namespace mercs
