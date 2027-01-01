#ifndef GAME_S_PCS_MANAGER_H
#define GAME_S_PCS_MANAGER_H

#include "engine/MtSingleton.h"

class uScheduler;

namespace mercs {

// Probably looks after the schedulers that the uPcs units play. The names here that no registration gives are ours.
class sPcsManager : public MtSingleton<sPcsManager> {
    MT_CLASS(sPcsManager)

    // Probably the serial number of the character that plays player no of the scheduler, -1 without one.
    s32 FUN_004d474c(uScheduler* scheduler, u32 no);

    char unk18[0x22da0 - 0x18];
};

} // namespace mercs

#endif
