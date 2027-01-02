#include "game/uWpMgnLHawk.h"

extern const mercs::Unk004e8b24Entry DAT_008ae9a0[7];
extern const mercs::Unk004e8b24Entry DAT_008ae9d8[8][8];
extern mercs::uWeapon::UnkC4 DAT_008aebd8;

namespace mercs {

MT_NEW_INSTANCE(uWpMgnLHawk)

uWpMgnLHawk::~uWpMgnLHawk() {
}

Unk004e8b24List uWpMgnLHawk::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008ae9a0);
    return list;
}

Unk004e8b24List uWpMgnLHawk::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.setForCharacter(DAT_008ae9d8, dti);
    return list;
}

uWeapon::UnkC4* uWpMgnLHawk::vfC4() const {
    return &DAT_008aebd8;
}

s32 uWpMgnLHawk::vf108(u32 arg) const {
    return DAT_00814fec[arg];
}

} // namespace mercs
