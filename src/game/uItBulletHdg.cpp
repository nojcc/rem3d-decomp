#include "game/uItBulletHdg.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008acea8[4];

namespace mercs {

MT_NEW_INSTANCE(uItBulletHdg)

uItBulletHdg::~uItBulletHdg() {
}

Unk004e8b24List uItBulletHdg::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008acea8;
    list.end = DAT_008acea8 + 4;
    return list;
}

} // namespace mercs
