#include "game/cMerceGarradorStateNet.h"

namespace mercs {

cMerceGarradorStateBaseNet::NetPosition& cMerceGarradorStateBaseNet::NetPosition::FUN_00544264(const MtVector3& v) {
    packVector(*this, v);
    return *this;
}

cMerceGarradorStateBaseNet::PackedNoise& cMerceGarradorStateBaseNet::PackedNoise::FUN_0054437c(const UnkNoise& noise) {
    unk00 = noise.unk00;
    packVector(*this, noise.unk08);
    return *this;
}

MtVector3 cMerceGarradorStateBaseNet::NetPosition::FUN_007055b8() const {
    MtVector3 v;
    unpackVector(*this, v);
    return v;
}

UnkNoise cMerceGarradorStateBaseNet::PackedNoise::FUN_007056e0() const {
    UnkNoise noise;
    noise.unk00 = unk00;
    unpackVector(*this, noise.unk08);
    return noise;
}

} // namespace mercs
