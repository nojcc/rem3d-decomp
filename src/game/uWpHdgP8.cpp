#include "game/uWpHdgP8.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008ad508[7];
extern mercs::uWeapon::UnkC4 DAT_008ad740;

namespace mercs {

uWpHdgP8::~uWpHdgP8() {
}

Unk004e8b24List uWpHdgP8::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008ad508;
    list.end = DAT_008ad508 + 7;
    return list;
}

uWeapon::UnkC4* uWpHdgP8::vfC4() const {
    return &DAT_008ad740;
}

s32 uWpHdgP8::vf108(u32 arg) const {
    return DAT_00814fd4[arg];
}

} // namespace mercs
