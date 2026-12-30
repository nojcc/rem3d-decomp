#include "game/UnkHalf.h"

namespace mercs {

UnkHalfVector3& UnkHalfVector3::FUN_00548e0c(const MtVector3& v) {
    UnkHalf half;
    x = half.set(v.x);
    y = half.set(v.y);
    z = half.set(v.z);
    return *this;
}

MtVector3 UnkHalfVector3::FUN_007048c8() const {
    MtVector3 v;
    v.x = x.toFloat();
    v.y = y.toFloat();
    v.z = z.toFloat();
    return v;
}

} // namespace mercs
