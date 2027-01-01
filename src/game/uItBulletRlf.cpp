#include "game/uItBulletRlf.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008acf08[4];

namespace mercs {

MT_NEW_INSTANCE(uItBulletRlf)

uItBulletRlf::~uItBulletRlf() {
}

Unk004e8b24List uItBulletRlf::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008acf08;
    list.end = DAT_008acf08 + 4;
    return list;
}

} // namespace mercs
