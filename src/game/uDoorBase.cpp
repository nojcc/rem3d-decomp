#include "game/uDoorBase.h"

namespace mercs {

void uDoorBase::FUN_0059bd5c(bool on) {
    if (on) {
        mDoorFlag |= 1;
    } else {
        mDoorFlag &= ~1;
    }
}

} // namespace mercs
