#include "game/uItBulletRlf.h"

extern const mercs::Unk004e8b24Entry DAT_008acf08[4];

namespace mercs {

MT_NEW_INSTANCE(uItBulletRlf)

uItBulletRlf::~uItBulletRlf() {
}

Unk004e8b24List uItBulletRlf::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008acf08);
    return list;
}

} // namespace mercs
