#include "game/uWpMhgMP5.h"

extern const mercs::Unk004e8b24Entry DAT_008af568[6];
extern const mercs::Unk004e8b24Entry DAT_008af598[8][8];
extern mercs::uWeapon::UnkC4 DAT_008af798;

namespace mercs {

MT_NEW_INSTANCE(uWpMhgMP5)

uWpMhgMP5::~uWpMhgMP5() {
}

Unk004e8b24List uWpMhgMP5::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008af568);
    return list;
}

Unk004e8b24List uWpMhgMP5::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.setForCharacter(DAT_008af598, dti);
    return list;
}

uWeapon::UnkC4* uWpMhgMP5::vfC4() const {
    return &DAT_008af798;
}

s32 uWpMhgMP5::vf108(u32 arg) const {
    return DAT_00815004[arg];
}

} // namespace mercs
