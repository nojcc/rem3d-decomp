#include "game/uWpKnfJill.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008b1d50[4];
extern mercs::uWeapon::UnkC4 DAT_008b1f70;

namespace mercs {

uWpKnfJill::~uWpKnfJill() {
}

Unk004e8b24List uWpKnfJill::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008b1d50;
    list.end = DAT_008b1d50 + 4;
    return list;
}

uWeapon::UnkC4* uWpKnfJill::vfC4() const {
    return &DAT_008b1f70;
}

} // namespace mercs
