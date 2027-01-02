#include "game/uWpShgHydra.h"

extern const mercs::Unk004e8b24Entry DAT_008aef80[8];
extern const mercs::Unk004e8b24Entry DAT_008aefc0[8][8];
extern mercs::uWeapon::UnkC4 DAT_008af1c0;

namespace mercs {

uWpShgHydra::~uWpShgHydra() {
}

Unk004e8b24List uWpShgHydra::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008aef80);
    return list;
}

Unk004e8b24List uWpShgHydra::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.setForCharacter(DAT_008aefc0, dti);
    return list;
}

uWeapon::UnkC4* uWpShgHydra::vfC4() const {
    return &DAT_008af1c0;
}

s32 uWpShgHydra::vf108(u32 arg) const {
    return DAT_0081501c[arg];
}

s32 uWpShgHydra::vf10C() {
    return DAT_00814fc0[2];
}

} // namespace mercs
