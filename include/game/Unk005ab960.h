#ifndef GAME_UNK005AB960_H
#define GAME_UNK005AB960_H

#include "engine/MtSingleton.h"
#include "types.h"

namespace mercs {

// The single instance whose pointer is at 0x8D58A8.
class Unk005ab960 {
    MT_SINGLETON(Unk005ab960)

  public:
    void FUN_005ab960(f32 value, f32 time);
    void FUN_005ab7fc(s32 no);
};

} // namespace mercs

#endif
