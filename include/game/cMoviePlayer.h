#ifndef GAME_C_MOVIE_PLAYER_H
#define GAME_C_MOVIE_PLAYER_H

#include "engine/MtObject.h"

namespace mercs {

class cMoviePlayer : public MtObject {
    MT_CLASS(cMoviePlayer)

    virtual ~cMoviePlayer();

    bool FUN_00711108() const; // probably whether it has come to its sixth step
    void FUN_005a8274();       // probably called once a frame
    void FUN_005a82c0(const char* path);
    void FUN_005a8438();

    char unk04[4];
};

} // namespace mercs

#endif
