#include "game/uWpShotGun.h"

namespace mercs {

MT_NEW_INSTANCE(uWpShotGun)

s32 uWpShotGun::vf10C() {
    return DAT_00814fc0[1];
}

} // namespace mercs
