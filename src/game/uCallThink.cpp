#include "game/uEnemyThink.h"

namespace mercs {

MT_ALIGNED_NEW(uCallThink)

MT_NEW_INSTANCE(uCallThink)

uCallThink::uCallThink() : unk30(0), unk34(0) {
}

uCallThink::~uCallThink() {
}

void uCallThink::vf18() {
    cUnit::vf18();
}

void uCallThink::vf3C() {
    if (!isFix() && (mBeFlag == 2 || mBeFlag == 1)) {
        mBeFlag = 3;
    }
    unk30 = 0;
}

} // namespace mercs
