#include "game/uItGreenHerb.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008acc88[4];

namespace mercs {

MT_NEW_INSTANCE(uItGreenHerb)

uItGreenHerb::~uItGreenHerb() {
}

Unk004e8b24List uItGreenHerb::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008acc88;
    list.end = DAT_008acc88 + 4;
    return list;
}

} // namespace mercs
