#ifndef GAME_A_MERCE_TITLE_H
#define GAME_A_MERCE_TITLE_H

#include "engine/MtSingleton.h"
#include "game/aStageBase.h"
#include "game/cMoviePlayer.h"

namespace mercs {

class aMerceTitle : public cFlowManageArea {
    MT_CLASS(aMerceTitle)
    MT_PLAIN_SINGLETON(aMerceTitle)

    char unk4C[0x10];
    cMoviePlayer mMoviePlayer; // the name is ours
    char unk64[0x1c];
};

} // namespace mercs

#endif
