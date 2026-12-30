#include "game/cMerceChickenStateNet.h"

namespace mercs {

cMerceChickenStateBaseNet::NetPosition& cMerceChickenStateBaseNet::NetPosition::FUN_00540650(const MtVector3& v) {
    set(v);
    return *this;
}

MtVector3 cMerceChickenStateBaseNet::NetPosition::FUN_007048c8() const {
    return toVector();
}

} // namespace mercs
