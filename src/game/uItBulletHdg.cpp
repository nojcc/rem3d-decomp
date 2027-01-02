#include "game/uItBulletHdg.h"

extern const mercs::Unk004e8b24Entry DAT_008acea8[4];

namespace mercs {

MT_NEW_INSTANCE(uItBulletHdg)

uItBulletHdg::~uItBulletHdg() {
}

Unk004e8b24List uItBulletHdg::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008acea8);
    return list;
}

} // namespace mercs
