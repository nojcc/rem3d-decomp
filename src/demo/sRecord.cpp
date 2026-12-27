#include "demo/cGameRecord.h"
#include "demo/cStageRecord.h"
#include "demo/cUserRecord.h"
#include "engine/MtPropertyList.h"

namespace app {

MT_NEW_INSTANCE(cGameRecord)

void cGameRecord::vf10(MtPropertyList* list) {
}

MT_NEW_INSTANCE(cStageRecord)

// The original's constant table starts with a zero word that nothing reads.
#ifdef NON_MATCHING
void cStageRecord::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mKillCount", mKillCount));
}
#endif

void cStageRecord::vf1C() {
    mKillCount.FUN_00447844();
}

MT_NEW_INSTANCE(cUserRecord)

// The original's constant table starts with a zero word that nothing reads.
#ifdef NON_MATCHING
void cUserRecord::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mStageRecord", mStageRecord));
    list->FUN_002234b8(MtProperty(this, "mGameRecord", mGameRecord));
}
#endif

} // namespace app
