#ifndef GAME_U_IT_COMBO_BONUS_H
#define GAME_U_IT_COMBO_BONUS_H

#include "game/uItem.h"

namespace mercs {

// Probably the item that gives a combo more time.
class uItComboBonus : public uItem {
    MT_CLASS(uItComboBonus)

    virtual ~uItComboBonus();
    virtual Unk004e8b24List vf70() const;
};

} // namespace mercs

#endif
