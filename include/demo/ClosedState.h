#ifndef DEMO_CLOSED_STATE_H
#define DEMO_CLOSED_STATE_H

#include "demo/cCharaStateBase.h"

namespace app {

class uPlayer;

class StateBase : public cCharaStateBase {
    MT_CLASS(StateBase)

    void FUN_003f39a4(u32 arg);
};

class ClosedState : public StateBase {
    MT_CLASS(ClosedState)

    virtual void vf18(uCharaBase* chara, u32 arg, const void* param);
};

// The single instance whose pointer is at 0x8BE7B0.
class Unk008be7b0 {
  public:
    void FUN_00461768(uPlayer* player, u32 arg);
};

extern Unk008be7b0* DAT_008be7b0;

} // namespace app

#endif
