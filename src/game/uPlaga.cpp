#include "game/uPlaga.h"
#include "game/uMajini.h"

namespace mercs {

MT_NEW_INSTANCE(uPlaga)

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
