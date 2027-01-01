#ifndef GAME_S_PLAYER_H
#define GAME_S_PLAYER_H

#include "engine/MtObject.h"
#include "engine/MtSingleton.h"
#include "engine/MtVector.h"
#include "game/Unk00899464.h"

namespace mercs {

class uPlayer;

class sPlayer : public MtSingleton<sPlayer> {
    MT_CLASS(sPlayer)

    sPlayer();
    virtual void vf10(MtPropertyList* list);

    // Probably whether the list holds the object, a player that is alive.
    bool FUN_00572fec(MtObject* object);
    uPlayer* FUN_00572f68(const MtVector3& pos);   // probably the nearest player
    void FUN_0057303c(Unk00899590<uPlayer>* link); // probably adds the link to unk18

    Unk00899464<uPlayer> unk18; // probably the players
};

} // namespace mercs

#endif
