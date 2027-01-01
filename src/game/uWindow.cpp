#include "game/uWindow.h"

namespace mercs {

MT_NEW_INSTANCE(uWindow::cPlNetSyncData::cPlayerClimbOverSyncData)

uWindow::cPlNetSyncData::cPlayerClimbOverSyncData::cPlayerClimbOverSyncData() : mPlayerAction(-1), mPlayerIndex(-1) {
    mAttribute = 0;
}

} // namespace mercs
