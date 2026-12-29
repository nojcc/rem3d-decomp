#ifndef ENGINE_UNK_008BE7A8_H
#define ENGINE_UNK_008BE7A8_H

#include "types.h"

class uCamera;

namespace mercs {
class uCameraManage;
}

// Probably sCamera; only the members used are declared.
struct Unk008be7a8 {
    u8 unk00[0x2c];
    uCamera* mpCamera; // the first view's camera
    u8 unk30[0xd8c - 0x30];
    mercs::uCameraManage* unkD8C;
};

extern Unk008be7a8* DAT_008be7a8;

#endif
