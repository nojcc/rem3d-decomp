#ifndef GAME_S_MAKE_NOISE_MANAGER_H
#define GAME_S_MAKE_NOISE_MANAGER_H

#include "engine/MtVector.h"
#include "engine/cSystem.h"
#include "game/Unk00899720.h"

namespace mercs {

// Only the members used are declared.
class sMakeNoiseManager : public cSystem, public Unk00899720<sMakeNoiseManager> {
    MT_CLASS(sMakeNoiseManager)

    void FUN_005a87cc(const MtVector3& pos, s32 level);

    char unk1C[0x58c];
};

} // namespace mercs

#endif
