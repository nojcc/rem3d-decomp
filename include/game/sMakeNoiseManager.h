#ifndef GAME_S_MAKE_NOISE_MANAGER_H
#define GAME_S_MAKE_NOISE_MANAGER_H

#include "engine/MtSingleton.h"
#include "engine/MtVector.h"

namespace mercs {

// Only the members used are declared. Its constructor stores itself in the instance's pointer, a second vtable at
// 0x14 and the pointer's index at 0x18, so MtSingleton is not its base. The pointer is a template's static all the
// same: the files that use it set it to zero under a guard, as they do MtSingleton's.
class sMakeNoiseManager : public cSystem {
    MT_CLASS(sMakeNoiseManager)

    static sMakeNoiseManager* getInstance() {
        return MtSingleton<sMakeNoiseManager>::sInstances.mp[0];
    }

    void FUN_005a87cc(const MtVector3& pos, s32 level);

    char unk14[0x594];
};

} // namespace mercs

#endif
