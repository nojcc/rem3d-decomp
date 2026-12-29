#ifndef GAME_C_BIO_ITEM_PACK_H
#define GAME_C_BIO_ITEM_PACK_H

#include "game/cItemPack.h"

namespace mercs {

// A player's items. Its members are unknown.
class cBioItemPack : public cItemPack {
    MT_CLASS(cBioItemPack)

    bool FUN_004fed24(s32 arg);

    char unk28[0x1c];
};

} // namespace mercs

#endif
