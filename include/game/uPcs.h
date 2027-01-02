#ifndef GAME_U_PCS_H
#define GAME_U_PCS_H

#include "engine/uScheduler.h"

namespace mercs {

// The base of the units that work with the scheduler that holds them.
class uPcs : public cUnit {
    MT_CLASS(uPcs)

    uPcs() : unk30(0), unk34(0), unk38(-1) {
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();

    uScheduler* unk30; // the scheduler with this unit in its unit list
    s32 unk34;
    u32 unk38; // the scheduler's frame as vf20 last read it; -1 after vf18, without one or while it is paused
};

} // namespace mercs

#endif
