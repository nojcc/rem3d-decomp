#ifndef ENGINE_UNK_005E4824_H
#define ENGINE_UNK_005E4824_H

#include "types.h"

// Probably the version of a file's format.
class Unk005e4824 {
  public:
    Unk005e4824(u32 version);
    Unk005e4824(u16 major, u16 minor);
    ~Unk005e4824() {
    }
    bool operator!=(const Unk005e4824& other) const;

    u16 unk00;
    u16 unk02;
};

#endif
