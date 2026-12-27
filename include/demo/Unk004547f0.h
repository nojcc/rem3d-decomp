#ifndef DEMO_UNK004547F0_H
#define DEMO_UNK004547F0_H

#include "types.h"

namespace app {

// Probably the version of a file's format.
class Unk004547f0 {
  public:
    Unk004547f0(u32 version);
    Unk004547f0(u16 major, u16 minor);
    ~Unk004547f0();
    bool operator!=(const Unk004547f0& other) const;

    u16 unk00;
    u16 unk02;
};

} // namespace app

#endif
