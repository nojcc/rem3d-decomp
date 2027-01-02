#include "game/uItComboBonus.h"

extern const mercs::Unk004e8b24Entry DAT_008acfa8[4];

namespace mercs {

MT_NEW_INSTANCE(uItComboBonus)

uItComboBonus::~uItComboBonus() {
}

Unk004e8b24List uItComboBonus::vf70() const {
    Unk004e8b24List list;
    list.set(DAT_008acfa8);
    return list;
}

} // namespace mercs
