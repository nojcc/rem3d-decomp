#include "game/uItBulletShg.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008acec8[4];

namespace mercs {

MT_NEW_INSTANCE(uItBulletShg)

uItBulletShg::~uItBulletShg() {
}

Unk004e8b24List uItBulletShg::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008acec8;
    list.end = DAT_008acec8 + 4;
    return list;
}

} // namespace mercs
