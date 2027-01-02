#include "game/uLadder.h"

namespace mercs {

uLadder::cPlNetSyncData::cPlayerMoveSyncData::cPlayerMoveSyncData() : mPlayerIdx(-1) {
    mAttribute = 0;
}

MT_NEW_INSTANCE(uLadder::cPlNetSyncData::cPlayerMoveSyncData)

} // namespace mercs
