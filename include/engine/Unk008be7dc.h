#ifndef ENGINE_UNK_008BE7DC_H
#define ENGINE_UNK_008BE7DC_H

#include "types.h"

class Unk008be7dc {
  public:
    char unk00[0x74];
    u32 unk74; // handed to the textures the scene creates
};

extern Unk008be7dc* DAT_008be7dc;

#endif
