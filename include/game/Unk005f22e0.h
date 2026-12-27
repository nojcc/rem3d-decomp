#ifndef GAME_UNK_005F22E0_H
#define GAME_UNK_005F22E0_H

#include "types.h"

namespace mercs {

// Probably a timer.
class Unk005f22e0 {
  public:
    Unk005f22e0();
    virtual ~Unk005f22e0();

    void FUN_005f2234(); // clears the times and the flags

    f32 unk04;
    f32 unk08;
    u32 unk0C;

    void FUN_005f22a8(bool arg, f32 time); // probably starts it
    bool FUN_00715d6c() const;             // probably whether it has run out
};

class Unk005e535c : public Unk005f22e0 {
  public:
    Unk005e535c();
};

} // namespace mercs

#endif
