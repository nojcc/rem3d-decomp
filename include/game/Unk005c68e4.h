#ifndef GAME_UNK005C68E4_H
#define GAME_UNK005C68E4_H

#include "engine/MtMatrix.h"

namespace mercs {

// Something made on the stack to hand an effect its place; the class is unknown.
class Unk005c68e4 {
  public:
    Unk005c68e4();
    ~Unk005c68e4();
    void FUN_005c6694(const MtMatrix& matrix);

    u32 unk00[2];
};

} // namespace mercs

#endif
