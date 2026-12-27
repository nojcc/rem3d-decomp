#ifndef GAME_S_RECORD_H
#define GAME_S_RECORD_H

#include "game/cStageRecord.h"
#include "game/cUserRecord.h"
#include "engine/MtSingleton.h"

namespace mercs {

// 128 bytes.
class sRecord : public MtSingleton<sRecord> {
    MT_CLASS(sRecord)

    sRecord();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // clears the stage record
    virtual void vf1C();

    cStageRecord mStageRecord;
    cUserRecord mUserRecord;
};

} // namespace mercs

#endif
