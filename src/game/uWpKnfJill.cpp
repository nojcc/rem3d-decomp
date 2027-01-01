#include "game/uWpKnfJill.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008b1d50[4];
extern const mercs::Unk004e8b24Entry DAT_008b1d70[8][8];
extern mercs::uWeapon::UnkC4 DAT_008b1f70;

namespace mercs {

MT_NEW_INSTANCE(uWpKnfJill)

uWpKnfJill::~uWpKnfJill() {
}

Unk004e8b24List uWpKnfJill::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008b1d50;
    list.end = DAT_008b1d50 + 4;
    return list;
}

Unk004e8b24List uWpKnfJill::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.begin = DAT_008b1d70[(dti->getID() & 0xf0) >> 4];
    list.end = list.begin + 8;
    return list;
}

uWeapon::UnkC4* uWpKnfJill::vfC4() const {
    return &DAT_008b1f70;
}

} // namespace mercs
