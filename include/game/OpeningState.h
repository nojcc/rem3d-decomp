#ifndef GAME_OPENING_STATE_H
#define GAME_OPENING_STATE_H

#include "game/StateBase.h"

class uCoord;

namespace mercs {

class uCameraManage;

class OpeningState : public StateBase {
    MT_CLASS(OpeningState)

    virtual ~OpeningState();
    virtual void vf30(uCharaBase* chara);

    u32 unk10;
    uCoord* unk14; // the parent the camera is given back
    uCameraManage* unk18;
};

} // namespace mercs

#endif
