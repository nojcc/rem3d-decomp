#include "game/uItBulletFlh.h"

extern const mercs::Unk004e8b24Entry DAT_008acf68[4];

namespace mercs {

MT_NEW_INSTANCE(uItBulletFlh)

uItBulletFlh::~uItBulletFlh() {
}

Unk004e8b24List uItBulletFlh::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008acf68);
    return list;
}

} // namespace mercs
