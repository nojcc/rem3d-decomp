#include "game/uItBulletExp.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008acf48[4];

namespace mercs {

MT_NEW_INSTANCE(uItBulletExp)

uItBulletExp::~uItBulletExp() {
}

Unk004e8b24List uItBulletExp::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008acf48;
    list.end = DAT_008acf48 + 4;
    return list;
}

} // namespace mercs
