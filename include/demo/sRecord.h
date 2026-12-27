#ifndef DEMO_S_RECORD_H
#define DEMO_S_RECORD_H

#include "demo/cStageRecord.h"
#include "demo/cUserRecord.h"
#include "engine/MtSingleton.h"

namespace app {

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

} // namespace app

#endif
