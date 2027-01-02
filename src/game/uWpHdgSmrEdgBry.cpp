#include "game/uWpHdgSmrEdgBry.h"

extern const mercs::Unk004e8b24Entry DAT_008addd8[7];
extern const mercs::Unk004e8b24Entry DAT_008ade10[8][8];
extern mercs::uWeapon::UnkC4 DAT_008ae010;

namespace mercs {

MT_NEW_INSTANCE(uWpHdgSmrEdgBry)

uWpHdgSmrEdgBry::~uWpHdgSmrEdgBry() {
}

Unk004e8b24List uWpHdgSmrEdgBry::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008addd8);
    return list;
}

Unk004e8b24List uWpHdgSmrEdgBry::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.setForCharacter(DAT_008ade10, dti);
    return list;
}

uWeapon::UnkC4* uWpHdgSmrEdgBry::vfC4() const {
    return &DAT_008ae010;
}

s32 uWpHdgSmrEdgBry::vf108(u32 arg) const {
    return DAT_00814fd4[arg];
}

} // namespace mercs
