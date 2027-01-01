#include "game/uItComboBonus.h"

// Only declared: the values are the game's data.
extern const mercs::Unk004e8b24Entry DAT_008acfa8[4];

namespace mercs {

MT_NEW_INSTANCE(uItComboBonus)

uItComboBonus::~uItComboBonus() {
}

Unk004e8b24List uItComboBonus::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008acfa8;
    list.end = DAT_008acfa8 + 4;
    return list;
}

} // namespace mercs
