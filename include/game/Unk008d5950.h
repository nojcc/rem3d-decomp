#ifndef GAME_UNK_008D5950_H
#define GAME_UNK_008D5950_H

#include "engine/MtSingleton.h"
#include "engine/MtVector.h"

namespace mercs {

// A singleton whose class is unknown.
class Unk008d5950 : public MtSingleton<Unk008d5950> {
  public:
    void FUN_005a87cc(const MtVector3& pos, bool arg);
};

} // namespace mercs

#endif
