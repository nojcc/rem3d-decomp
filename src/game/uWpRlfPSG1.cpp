#include "game/uWpRlfPSG1.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008b0400[7];
extern const mercs::Unk004e8b24Entry DAT_008b0438[8][8];
extern mercs::uWeapon::UnkC4 DAT_008b0638;

namespace mercs {

MT_NEW_INSTANCE(uWpRlfPSG1)

uWpRlfPSG1::~uWpRlfPSG1() {
}

Unk004e8b24List uWpRlfPSG1::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008b0400;
    list.end = DAT_008b0400 + 7;
    return list;
}

Unk004e8b24List uWpRlfPSG1::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.begin = DAT_008b0438[(dti->getID() & 0xf0) >> 4];
    list.end = list.begin + 8;
    return list;
}

uWeapon::UnkC4* uWpRlfPSG1::vfC4() const {
    return &DAT_008b0638;
}

s32 uWpRlfPSG1::vf108(u32 arg) const {
    return DAT_00815034[arg];
}

} // namespace mercs
