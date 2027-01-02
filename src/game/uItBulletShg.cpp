#include "game/uItBulletShg.h"

extern const mercs::Unk004e8b24Entry DAT_008acec8[4];

namespace mercs {

MT_NEW_INSTANCE(uItBulletShg)

uItBulletShg::~uItBulletShg() {
}

Unk004e8b24List uItBulletShg::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008acec8);
    return list;
}

} // namespace mercs
