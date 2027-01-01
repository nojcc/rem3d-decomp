#include "game/uItBulletFlh.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008acf68[4];

namespace mercs {

uItBulletFlh::~uItBulletFlh() {
}

Unk004e8b24List uItBulletFlh::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008acf68;
    list.end = DAT_008acf68 + 4;
    return list;
}

} // namespace mercs
