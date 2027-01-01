#include "game/uItBulletMhg.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008acee8[4];

namespace mercs {

MT_NEW_INSTANCE(uItBulletMhg)

uItBulletMhg::~uItBulletMhg() {
}

Unk004e8b24List uItBulletMhg::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008acee8;
    list.end = DAT_008acee8 + 4;
    return list;
}

} // namespace mercs
