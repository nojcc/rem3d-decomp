#include "game/uWpMgnM29.h"

extern const mercs::Unk004e8b24Entry DAT_008ae3b8[7];
extern const mercs::Unk004e8b24Entry DAT_008ae3f0[8][8];
extern mercs::uWeapon::UnkC4 DAT_008ae5f0;

namespace mercs {

MT_NEW_INSTANCE(uWpMgnM29)

uWpMgnM29::~uWpMgnM29() {
}

Unk004e8b24List uWpMgnM29::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008ae3b8);
    return list;
}

Unk004e8b24List uWpMgnM29::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.setForCharacter(DAT_008ae3f0, dti);
    return list;
}

uWeapon::UnkC4* uWpMgnM29::vfC4() const {
    return &DAT_008ae5f0;
}

s32 uWpMgnM29::vf108(u32 arg) const {
    return DAT_00814fec[arg];
}

} // namespace mercs
