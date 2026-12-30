#include "game/cMerceBuiKichwaStateNet.h"

namespace mercs {

cMerceBuiKichwaStateBaseNet::NetPosition& cMerceBuiKichwaStateBaseNet::NetPosition::FUN_00548e0c(const MtVector3& v) {
    set(v);
    return *this;
}

MtVector3 cMerceBuiKichwaStateBaseNet::NetPosition::FUN_00706454() const {
    return toVector();
}

} // namespace mercs
