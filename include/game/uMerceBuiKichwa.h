#ifndef GAME_U_MERCE_BUI_KICHWA_H
#define GAME_U_MERCE_BUI_KICHWA_H

#include "game/uMerceEnemy.h"

namespace mercs {

// Only what is used is declared.
class uMerceBuiKichwa : public uMerceEnemy {
    MT_CLASS(uMerceBuiKichwa)

    uMerceBuiKichwa();
    virtual ~uMerceBuiKichwa();

    char unk1384[0x131];
    bool unk14B5;
    char unk14B6[0xa];
};

} // namespace mercs

#endif
