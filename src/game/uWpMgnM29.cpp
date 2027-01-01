#include "game/uWpMgnM29.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008ae3b8[7];
extern const mercs::Unk004e8b24Entry DAT_008ae3f0[8][8];
extern mercs::uWeapon::UnkC4 DAT_008ae5f0;

namespace mercs {

MT_NEW_INSTANCE(uWpMgnM29)

uWpMgnM29::~uWpMgnM29() {
}

Unk004e8b24List uWpMgnM29::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008ae3b8;
    list.end = DAT_008ae3b8 + 7;
    return list;
}

Unk004e8b24List uWpMgnM29::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.begin = DAT_008ae3f0[(dti->getID() & 0xf0) >> 4];
    list.end = list.begin + 8;
    return list;
}

uWeapon::UnkC4* uWpMgnM29::vfC4() const {
    return &DAT_008ae5f0;
}

s32 uWpMgnM29::vf108(u32 arg) const {
    return DAT_00814fec[arg];
}

} // namespace mercs
