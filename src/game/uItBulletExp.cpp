#include "game/uItBulletExp.h"

extern const mercs::Unk004e8b24Entry DAT_008acf48[4];

namespace mercs {

MT_NEW_INSTANCE(uItBulletExp)

uItBulletExp::~uItBulletExp() {
}

Unk004e8b24List uItBulletExp::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008acf48);
    return list;
}

} // namespace mercs
