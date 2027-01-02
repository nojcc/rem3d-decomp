#include "game/uWpRlfS75.h"

extern const mercs::Unk004e8b24Entry DAT_008afe20[7];
extern const mercs::Unk004e8b24Entry DAT_008afe58[8][8];
extern mercs::uWeapon::UnkC4 DAT_008b0058;

namespace mercs {

MT_NEW_INSTANCE(uWpRlfS75)

uWpRlfS75::~uWpRlfS75() {
}

Unk004e8b24List uWpRlfS75::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008afe20);
    return list;
}

Unk004e8b24List uWpRlfS75::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.setForCharacter(DAT_008afe58, dti);
    return list;
}

uWeapon::UnkC4* uWpRlfS75::vfC4() const {
    return &DAT_008b0058;
}

s32 uWpRlfS75::vf108(u32 arg) const {
    return DAT_00815034[arg];
}

} // namespace mercs
