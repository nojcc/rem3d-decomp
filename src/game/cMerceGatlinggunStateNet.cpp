#include "game/cMerceGatlinggunStateNet.h"

namespace mercs {

cMerceGatlinggunStateBaseNet::NetPosition& cMerceGatlinggunStateBaseNet::NetPosition::FUN_0054eafc(const MtVector3& v) {
    set(v);
    return *this;
}

MtVector3 cMerceGatlinggunStateBaseNet::NetPosition::FUN_00707650() const {
    return toVector();
}

f32 cMerceGatlinggunStateBaseNet::FUN_00707778() const {
    return unk0A.toFloat();
}

} // namespace mercs
