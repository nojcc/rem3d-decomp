#include "game/uWpHdgMatilda.h"

extern const mercs::Unk004e8b24Entry DAT_008ad7f8[7];
extern const mercs::Unk004e8b24Entry DAT_008ad830[8][8];
extern mercs::uWeapon::UnkC4 DAT_008ada30;

namespace mercs {

MT_NEW_INSTANCE(uWpHdgMatilda)

uWpHdgMatilda::~uWpHdgMatilda() {
}

Unk004e8b24List uWpHdgMatilda::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008ad7f8);
    return list;
}

Unk004e8b24List uWpHdgMatilda::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.setForCharacter(DAT_008ad830, dti);
    return list;
}

uWeapon::UnkC4* uWpHdgMatilda::vfC4() const {
    return &DAT_008ada30;
}

s32 uWpHdgMatilda::vf108(u32 arg) const {
    return DAT_00814fd4[arg];
}

} // namespace mercs
