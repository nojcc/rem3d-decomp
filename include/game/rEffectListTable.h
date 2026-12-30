#ifndef GAME_R_EFFECT_LIST_TABLE_H
#define GAME_R_EFFECT_LIST_TABLE_H

#include "engine/cResource.h"

namespace mercs {

// Only its registered size is known.
class rEffectListTable : public cResource {
    MT_CLASS(rEffectListTable)

    char unk60[0x18];
};

} // namespace mercs

#endif
