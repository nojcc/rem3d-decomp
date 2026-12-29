#ifndef GAME_C_ITEM_PACK_H
#define GAME_C_ITEM_PACK_H

#include "engine/MtObject.h"

namespace mercs {

// What holds a character's items. Its members are unknown.
class cItemPack : public MtObject {
    MT_CLASS(cItemPack)

    char unk04[0x24];
};

} // namespace mercs

#endif
