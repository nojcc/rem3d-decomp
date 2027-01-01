#include "game/uItBulletEle.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008acf88[4];

namespace mercs {

MT_NEW_INSTANCE(uItBulletEle)

uItBulletEle::~uItBulletEle() {
}

Unk004e8b24List uItBulletEle::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008acf88;
    list.end = DAT_008acf88 + 4;
    return list;
}

} // namespace mercs
