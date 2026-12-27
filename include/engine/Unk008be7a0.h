#ifndef ENGINE_UNK_008BE7A0_H
#define ENGINE_UNK_008BE7A0_H

#include "engine/MtPropertyList.h"

// Probably a list of the settings that can be changed while the program runs.
class Unk008be7a0 {
  public:
    // Probably adds a setting with its least and greatest values.
    bool FUN_00470ae8(u32 arg0, const MtProperty& prop, u32 least, u32 most, MtProperty::Func func, u32 arg5);
};

extern Unk008be7a0* DAT_008be7a0;

#endif
