#include "game/uWpKnfJill.h"

extern const mercs::Unk004e8b24Entry DAT_008b1d50[4];
extern const mercs::Unk004e8b24Entry DAT_008b1d70[8][8];
extern mercs::uWeapon::UnkC4 DAT_008b1f70;

namespace mercs {

MT_NEW_INSTANCE(uWpKnfJill)

uWpKnfJill::~uWpKnfJill() {
}

Unk004e8b24List uWpKnfJill::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008b1d50);
    return list;
}

Unk004e8b24List uWpKnfJill::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.setForCharacter(DAT_008b1d70, dti);
    return list;
}

uWeapon::UnkC4* uWpKnfJill::vfC4() const {
    return &DAT_008b1f70;
}

} // namespace mercs
