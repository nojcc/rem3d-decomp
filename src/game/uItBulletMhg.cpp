#include "game/uItBulletMhg.h"

extern const mercs::Unk004e8b24Entry DAT_008acee8[4];

namespace mercs {

MT_NEW_INSTANCE(uItBulletMhg)

uItBulletMhg::~uItBulletMhg() {
}

Unk004e8b24List uItBulletMhg::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008acee8);
    return list;
}

} // namespace mercs
