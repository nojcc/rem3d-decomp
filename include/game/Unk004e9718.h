#ifndef GAME_UNK004E9718_H
#define GAME_UNK004E9718_H

#include "engine/MtSingleton.h"
#include "types.h"

namespace mercs {

// The single instance whose pointer is at 0x8D5890. Probably what fades the screen.
class Unk004e9718 : public MtSingleton<Unk004e9718> {
  public:
    void FUN_004e9718(s32 no, f32 time);
    void FUN_004e9770(s32 no, f32 time);
    bool FUN_006fc168(s32 no) const; // probably whether fade no has ended
};

} // namespace mercs

#endif
