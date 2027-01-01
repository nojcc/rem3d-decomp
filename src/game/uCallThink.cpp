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

} // namespace mercs
