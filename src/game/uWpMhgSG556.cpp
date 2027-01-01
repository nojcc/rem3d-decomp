#include "game/uWpMhgSG556.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008afb38[6];
extern const mercs::Unk004e8b24Entry DAT_008afb68[8][8];
extern mercs::uWeapon::UnkC4 DAT_008afd68;

namespace mercs {

MT_NEW_INSTANCE(uWpMhgSG556)

uWpMhgSG556::~uWpMhgSG556() {
}

Unk004e8b24List uWpMhgSG556::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008afb38;
    list.end = DAT_008afb38 + 6;
    return list;
}

Unk004e8b24List uWpMhgSG556::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.begin = DAT_008afb68[(dti->getID() & 0xf0) >> 4];
    list.end = list.begin + 8;
    return list;
}

uWeapon::UnkC4* uWpMhgSG556::vfC4() const {
    return &DAT_008afd68;
}

s32 uWpMhgSG556::vf108(u32 arg) const {
    return DAT_00815004[arg];
}

} // namespace mercs
