#ifndef ENGINE_UNK0068D00C_H
#define ENGINE_UNK0068D00C_H

#include "engine/MtObject.h"

// Probably runs and removes tasks: a member function of an object that a thread calls.
class Unk0068d00c {
  public:
    void FUN_0068d00c(MtObject* object, void (MtObject::*task)()); // not written; probably removes it
    void FUN_006893a4(f32 value, bool arg);
};

extern Unk0068d00c* DAT_008be7e0;

#endif
