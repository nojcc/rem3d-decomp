#include "game/uItGreenHerb.h"

extern const mercs::Unk004e8b24Entry DAT_008acc88[4];

namespace mercs {

MT_NEW_INSTANCE(uItGreenHerb)

uItGreenHerb::~uItGreenHerb() {
}

Unk004e8b24List uItGreenHerb::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008acc88);
    return list;
}

} // namespace mercs
