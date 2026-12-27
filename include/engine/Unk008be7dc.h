#ifndef ENGINE_UNK_008BE7DC_H
#define ENGINE_UNK_008BE7DC_H

#include "types.h"

class Unk008be7dc {
  public:
    void* FUN_006a26c8(u32 id); // looks an object up by its number; probably

    char unk00[0x74];
    u32 unk74; // handed to the textures the scene creates
};

extern Unk008be7dc* DAT_008be7dc;

#endif
