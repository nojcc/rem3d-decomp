#ifndef ENGINE_UNK_0026A528_H
#define ENGINE_UNK_0026A528_H

#include "types.h"

// The second base of nNetwork::Session: its vtable holds a second table for it. FUN_0026a528 looks its argument up
// among states of type cStateMachineBase::StateBase, so this is probably cStateMachineBase.
class Unk0026a528 {
  public:
    void FUN_0026a528(s32 no, f32 arg1); // probably changes to that state

    u32 unk00; // its vtable's pointer
};

#endif
