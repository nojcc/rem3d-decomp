#include "game/cMercePunisherStateNet.h"

namespace mercs {

cMercePunisherStateBaseNet::NetPosition& cMercePunisherStateBaseNet::NetPosition::FUN_00545ae0(const MtVector3& v) {
    set(v);
    return *this;
}

MtVector3 cMercePunisherStateBaseNet::NetPosition::FUN_00705ce4() const {
    return toVector();
}

} // namespace mercs
