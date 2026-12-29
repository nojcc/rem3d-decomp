#ifndef GAME_C_STAGE_RECORD_H
#define GAME_C_STAGE_RECORD_H

#include "game/cKillCount.h"
#include "engine/MtObject.h"

namespace mercs {

// 48 bytes.
class cStageRecord : public MtObject {
    MT_CLASS(cStageRecord)

    virtual void vf10(MtPropertyList* list);
    // The original has zero in the slot of vf18: nothing is known of its body.
    virtual void vf18();
    virtual void vf1C(); // clears the kill counts

    cKillCount mKillCount;
};

} // namespace mercs

#endif
