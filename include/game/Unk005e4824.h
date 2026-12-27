#ifndef GAME_UNK005E4824_H
#define GAME_UNK005E4824_H

#include "types.h"

namespace mercs {

// Probably the version of a file's format.
class Unk005e4824 {
  public:
    Unk005e4824(u32 version);
    Unk005e4824(u16 major, u16 minor);
    ~Unk005e4824();
    bool operator!=(const Unk005e4824& other) const;

    u16 unk00;
    u16 unk02;
};

} // namespace mercs

#endif
