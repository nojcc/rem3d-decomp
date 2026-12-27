#ifndef GAME_EMOTION_PROVOKE_STATE_H
#define GAME_EMOTION_PROVOKE_STATE_H

#include "game/LowerStateBase.h"

namespace mercs {

class EmotionStateBase : public LowerStateBase {
    MT_CLASS(EmotionStateBase)

    virtual ~EmotionStateBase();
    virtual void vf30(uCharaBase* chara);
};

class EmotionProvokeState : public EmotionStateBase {
    MT_CLASS(EmotionProvokeState)

    virtual ~EmotionProvokeState();
    virtual void vf30(uCharaBase* chara);
};

} // namespace mercs

#endif
