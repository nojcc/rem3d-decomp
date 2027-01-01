#include "game/uWpRlfDragunov.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008b0110[7];
extern const mercs::Unk004e8b24Entry DAT_008b0148[8][8];
extern mercs::uWeapon::UnkC4 DAT_008b0348;

namespace mercs {

MT_NEW_INSTANCE(uWpRlfDragunov)

uWpRlfDragunov::~uWpRlfDragunov() {
}

Unk004e8b24List uWpRlfDragunov::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008b0110;
    list.end = DAT_008b0110 + 7;
    return list;
}

Unk004e8b24List uWpRlfDragunov::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.begin = DAT_008b0148[(dti->getID() & 0xf0) >> 4];
    list.end = list.begin + 8;
    return list;
}

uWeapon::UnkC4* uWpRlfDragunov::vfC4() const {
    return &DAT_008b0348;
}

s32 uWpRlfDragunov::vf108(u32 arg) const {
    return DAT_00815034[arg];
}

} // namespace mercs
