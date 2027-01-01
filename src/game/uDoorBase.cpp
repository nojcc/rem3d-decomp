#include "game/uDoorBase.h"

namespace mercs {

void uDoorBase::FUN_0059bd5c(bool on) {
    if (on) {
        mDoorFlag |= 1;
    } else {
        mDoorFlag &= ~1;
    }
}

bool uDoorBase::FUN_0070f1f8(const MtVector3& pos) const {
    // FUN_004e6cb4 is not a const member and changes nothing.
    bool front = true;
    if (MtAbs(const_cast<uDoorBase*>(this)->FUN_004e6cb4(pos)) > 90.0f * MT_DEG_TO_RAD) {
        front = false;
    }
    return front;
}

} // namespace mercs
