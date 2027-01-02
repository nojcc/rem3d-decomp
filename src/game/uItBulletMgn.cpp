#include "game/uItBulletMgn.h"

extern const mercs::Unk004e8b24Entry DAT_008acf28[4];

namespace mercs {

MT_NEW_INSTANCE(uItBulletMgn)

uItBulletMgn::~uItBulletMgn() {
}

Unk004e8b24List uItBulletMgn::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008acf28);
    return list;
}

} // namespace mercs
