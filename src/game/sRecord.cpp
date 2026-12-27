#include "engine/MtPropertyList.h"
#include "game/cGameRecord.h"
#include "game/cStageRecord.h"
#include "game/cUserRecord.h"

namespace mercs {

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
    mKillCount.FUN_005c8bf8();
}

MT_NEW_INSTANCE(cUserRecord)

// The original's constant table starts with a zero word that nothing reads.
#ifdef NON_MATCHING
void cUserRecord::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mStageRecord", mStageRecord));
    list->FUN_002234b8(MtProperty(this, "mGameRecord", mGameRecord));
}
#endif

} // namespace mercs
