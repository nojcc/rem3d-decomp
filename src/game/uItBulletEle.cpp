#include "game/uItBulletEle.h"

extern const mercs::Unk004e8b24Entry DAT_008acf88[4];

namespace mercs {

MT_NEW_INSTANCE(uItBulletEle)

uItBulletEle::~uItBulletEle() {
}

Unk004e8b24List uItBulletEle::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008acf88);
    return list;
}

} // namespace mercs
