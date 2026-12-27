#ifndef GAME_UNK008AB6E8_H
#define GAME_UNK008AB6E8_H

#include "types.h"

namespace mercs {

// Probably plays movies.
class Unk005a8438 {
  public:
    bool FUN_00711108() const; // probably whether it has come to its sixth step
    void FUN_005a8274();       // probably called once a frame
    void FUN_005a82c0(const char* path);
    void FUN_005a8438();
};

// What the pointer at 0x8AB6E8 points to.
struct Unk008ab6e8 {
    char unk00[0x5c];
    Unk005a8438 unk5C;
};

extern Unk008ab6e8* DAT_008ab6e8;

} // namespace mercs

#endif
