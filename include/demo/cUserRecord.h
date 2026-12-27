#ifndef DEMO_C_USER_RECORD_H
#define DEMO_C_USER_RECORD_H

#include "demo/cGameRecord.h"
#include "demo/cStageRecord.h"
#include "engine/MtObject.h"

namespace app {

// 56 bytes.
class cUserRecord : public MtObject {
    MT_CLASS(cUserRecord)

    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // arguments not known
    virtual void vf1C(); // arguments not known

    cStageRecord mStageRecord;
    cGameRecord mGameRecord;
};

} // namespace app

#endif
