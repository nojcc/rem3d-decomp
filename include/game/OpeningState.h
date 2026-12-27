#ifndef GAME_OPENING_STATE_H
#define GAME_OPENING_STATE_H

#include "game/StateBase.h"
#include "game/Unk005bd1e8.h"

namespace mercs {

class OpeningState : public StateBase {
    MT_CLASS(OpeningState)

    virtual ~OpeningState();
    virtual void vf30(uCharaBase* chara);

    u32 unk10;
    u32 unk14;
    Unk005bd1e8* unk18;
};

} // namespace mercs

#endif
