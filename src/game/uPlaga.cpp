#include "game/uPlaga.h"
#include "game/uMajini.h"

namespace mercs {

MT_NEW_INSTANCE(uPlaga)

void uPlaga::vfB4(const Unk00498bf0& hit, cCharaEffect::Handle& effect) {
    uMajini* host = FUN_00572dbc();
    if (!host) {
        return;
    }
    if (hit.unk58 & 0x1000) {
        host->FUN_004f98c0(1, 17, &hit, &host->unk1278);
        if (host->mpPlaga) {
            host->mpPlaga->mMotionSe->FUN_005ac85c(43, host->getPos());
        }
    } else if (hit.unk58 & 0x7f) {
        host->FUN_004fa030(17, &hit, &host->unk1278);
        if (host->mpPlaga) {
            host->mpPlaga->mMotionSe->FUN_005ac85c(42, host->getPos());
        }
    }
}

uMajini* uPlaga::FUN_00572dbc() {
    if (!unk1384) {
        unk1384 = static_cast<uMajini*>(mpParent);
    }
    return unk1384;
}

void uPlaga::vf8C() {
    uMerceEnemy::vf8C();
}

} // namespace mercs
