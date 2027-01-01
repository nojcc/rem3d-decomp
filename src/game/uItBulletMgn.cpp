#include "game/uItBulletMgn.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008acf28[4];

namespace mercs {

MT_NEW_INSTANCE(uItBulletMgn)

uItBulletMgn::~uItBulletMgn() {
}

Unk004e8b24List uItBulletMgn::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008acf28;
    list.end = DAT_008acf28 + 4;
    return list;
}

} // namespace mercs
