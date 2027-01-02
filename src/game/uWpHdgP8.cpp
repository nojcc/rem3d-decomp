#include "game/uWpHdgP8.h"

extern const mercs::Unk004e8b24Entry DAT_008ad508[7];
extern const mercs::Unk004e8b24Entry DAT_008ad540[8][8];
extern mercs::uWeapon::UnkC4 DAT_008ad740;

namespace mercs {

MT_NEW_INSTANCE(uWpHdgP8)

uWpHdgP8::~uWpHdgP8() {
}

Unk004e8b24List uWpHdgP8::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008ad508);
    return list;
}

Unk004e8b24List uWpHdgP8::vfC0(const MtDTI* dti) const {
    Unk004e8b24List list;
    list.setForCharacter(DAT_008ad540, dti);
    return list;
}

uWeapon::UnkC4* uWpHdgP8::vfC4() const {
    return &DAT_008ad740;
}

s32 uWpHdgP8::vf108(u32 arg) const {
    return DAT_00814fd4[arg];
}

} // namespace mercs
