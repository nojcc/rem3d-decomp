#include "game/cNetEnemySync.h"
#include "engine/MtNew.h"
#include "engine/MtPropertyList.h"

namespace mercs {

cNetEnemySync::~cNetEnemySync() {
}

#ifdef NON_MATCHING
// The original's constant table, which vf10 reads, starts with a zero word that nothing reads.
void cNetEnemySync::cEnemySyncData::vf10(MtPropertyList* list) {
    cRemoteCall::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mDataSize", &mDataSize, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mSerialID", mSerialID, MtProperty::ATTR_ARRAY, 4));
}
#endif

cNetEnemySync::cEnemySyncData::cEnemySyncData() : mDataSize(0) {
    for (u32 i = 0; i < 6; i++) {
        mSerialID[i] = 0;
    }
}

MT_NEW_INSTANCE(cNetEnemySync::cEnemySyncData)

#ifdef NON_MATCHING
// The original's deleting destructor also stores cRemoteCall's vtable. It would with a body in that class's
// destructor that does nothing, but an empty one leaves the store out. 10 words against 13.
cNetEnemySync::cEnemySyncData::~cEnemySyncData() {
}
#endif

} // namespace mercs
