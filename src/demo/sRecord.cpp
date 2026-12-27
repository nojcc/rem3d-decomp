#include "demo/sRecord.h"
#include "engine/MtPropertyList.h"

namespace app {

cStageRecord::MyDTI cStageRecord::DTI("cStageRecord", dtiOf<MtObject>(), sizeof(cStageRecord), 0, 0, 0, 2);
cGameRecord::MyDTI cGameRecord::DTI("cGameRecord", dtiOf<MtObject>(), sizeof(cGameRecord), 0, 0, 0, 2);
cUserRecord::MyDTI cUserRecord::DTI("cUserRecord", dtiOf<MtObject>(), sizeof(cUserRecord), 0, 0, 0, 2);
sRecord::MyDTI sRecord::DTI("sRecord", dtiOf<cSystem>(), sizeof(sRecord), 0, 0, 0, 2);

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

MT_NEW_INSTANCE(sRecord)

sRecord::sRecord() {
}

// The original's constant table starts with a zero word that nothing reads.
#ifdef NON_MATCHING
void sRecord::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mStageRecord", mStageRecord));
    list->FUN_002234b8(MtProperty(this, "mUserRecord", mUserRecord));
}
#endif

void sRecord::vf18() {
    mStageRecord.vf1C();
}

void sRecord::vf1C() {
}

} // namespace app
