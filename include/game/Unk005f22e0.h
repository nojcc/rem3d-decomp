#ifndef GAME_UNK_005F22E0_H
#define GAME_UNK_005F22E0_H

#include "types.h"

namespace mercs {

// Probably a timer.
class Unk005f22e0 {
  public:
    Unk005f22e0();
    virtual ~Unk005f22e0();

    void FUN_005f2234();        // clears the times and the flags
    void FUN_005f22c8(bool on); // sets or clears the lowest bit of unk0C

    f32 unk04;
    f32 unk08;
    u32 unk0C;

    void FUN_005f22a8(f32 time, bool arg); // probably starts it
    bool FUN_00715d6c() const;             // probably whether it has run out
    bool FUN_00715dd8() const;             // probably whether it is running
    f32 FUN_00715d7c() const;              // probably how much of the time has passed, from 0 to 1
};

class Unk005e535c : public Unk005f22e0 {
  public:
    Unk005e535c();
    virtual ~Unk005e535c();

    bool FUN_005e5334(); // probably lets the frame's time pass and says whether it has run out
};

} // namespace mercs

#endif
