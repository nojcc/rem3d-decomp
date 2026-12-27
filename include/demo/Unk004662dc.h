#ifndef DEMO_UNK_004662DC_H
#define DEMO_UNK_004662DC_H

#include "types.h"

namespace app {

// Probably a timer.
class Unk004662dc {
  public:
    Unk004662dc();
    virtual ~Unk004662dc();

    f32 unk04;
    f32 unk08;
    u32 unk0C;
};

class Unk00455380 : public Unk004662dc {
  public:
    Unk00455380();

    u32 unk10;
    u32 unk14;
};

} // namespace app

#endif
