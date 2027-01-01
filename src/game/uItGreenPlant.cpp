#include "game/uItGreenPlant.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008acc68[4];

namespace mercs {

MT_NEW_INSTANCE(uItGreenPlant)

uItGreenPlant::~uItGreenPlant() {
}

Unk004e8b24List uItGreenPlant::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008acc68;
    list.end = DAT_008acc68 + 4;
    return list;
}

} // namespace mercs
