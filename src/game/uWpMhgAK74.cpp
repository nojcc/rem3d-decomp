#include "game/uWpMhgAK74.h"

extern const mercs::Unk004e8b24Entry DAT_008af850[6];
extern const mercs::Unk004e8b24Entry DAT_008af880[8][8];
extern mercs::uWeapon::UnkC4 DAT_008afa80;

namespace mercs {

MT_NEW_INSTANCE(uWpMhgAK74)

uWpMhgAK74::~uWpMhgAK74() {
}

Unk004e8b24List uWpMhgAK74::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008af850);
    return list;
}

Unk004e8b24List uWpMhgAK74::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.setForCharacter(DAT_008af880, dti);
    return list;
}

uWeapon::UnkC4* uWpMhgAK74::vfC4() const {
    return &DAT_008afa80;
}

s32 uWpMhgAK74::vf108(u32 arg) const {
    return DAT_00815004[arg];
}

} // namespace mercs
