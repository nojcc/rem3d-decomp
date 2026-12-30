#include "game/cMerceChickenStateNet.h"

namespace mercs {

cMerceChickenStateBaseNet::NetPosition& cMerceChickenStateBaseNet::NetPosition::FUN_00540650(const MtVector3& v) {
    packVector(*this, v);
    return *this;
}

MtVector3 cMerceChickenStateBaseNet::NetPosition::FUN_007048c8() const {
    MtVector3 v;
    unpackVector(*this, v);
    return v;
}

} // namespace mercs
