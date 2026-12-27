#ifndef GAME_S_GAME_FLAGS_H
#define GAME_S_GAME_FLAGS_H

#include "engine/MtArray.h"
#include "engine/cSystem.h"

namespace mercs {

class sGameFlags : public cSystem {
    MT_CLASS(sGameFlags)

    // The first element whose registration has the ID, else null.
    MtObject* FUN_004947cc(u32 id);

    u32 unk14;
    MtArray mGameFlags;
    char unk2C[8];
};

} // namespace mercs

#endif
