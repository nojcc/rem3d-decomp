#include "game/uItGreenPlant.h"

extern const mercs::Unk004e8b24Entry DAT_008acc68[4];

namespace mercs {

MT_NEW_INSTANCE(uItGreenPlant)

uItGreenPlant::~uItGreenPlant() {
}

Unk004e8b24List uItGreenPlant::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008acc68);
    return list;
}

} // namespace mercs
