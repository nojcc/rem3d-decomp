#include "game/uWpMgnLHawk.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008ae9a0[7];
extern mercs::uWeapon::UnkC4 DAT_008aebd8;

namespace mercs {

uWpMgnLHawk::~uWpMgnLHawk() {
}

Unk004e8b24List uWpMgnLHawk::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008ae9a0;
    list.end = DAT_008ae9a0 + 7;
    return list;
}

uWeapon::UnkC4* uWpMgnLHawk::vfC4() const {
    return &DAT_008aebd8;
}

s32 uWpMgnLHawk::vf108(u32 arg) const {
    return DAT_00814fec[arg];
}

} // namespace mercs
