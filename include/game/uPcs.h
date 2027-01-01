#ifndef GAME_U_PCS_H
#define GAME_U_PCS_H

#include "engine/uScheduler.h"

namespace mercs {

// The base of the units that work with a scheduler. The names here that no registration gives are ours.
class uPcs : public cUnit {
    MT_CLASS(uPcs)

    uPcs() : unk30(0), unk34(0), unk38(-1) {
    }
    virtual ~uPcs();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();

    // Whether there is a scheduler and it is not paused; the name is ours.
    bool isPlay() const {
        return unk30 && !unk30->mPause;
    }

    uScheduler* unk30;
    s32 unk34;
    u32 unk38; // the scheduler's frame at the last update, -1 without one that plays
};

} // namespace mercs

#endif
