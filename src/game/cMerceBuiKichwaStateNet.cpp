#include "game/cMerceBuiKichwaStateNet.h"

namespace mercs {

cMerceBuiKichwaStateBaseNet::NetPosition& cMerceBuiKichwaStateBaseNet::NetPosition::FUN_00548e0c(const MtVector3& v) {
    packVector(*this, v);
    return *this;
}

MtVector3 cMerceBuiKichwaStateBaseNet::NetPosition::FUN_00706454() const {
    MtVector3 v;
    unpackVector(*this, v);
    return v;
}

} // namespace mercs
