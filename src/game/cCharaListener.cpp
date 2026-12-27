#include "game/cCharaListener.h"

namespace mercs {

MtVector3 cCharaListener::vf1C() {
    if (unk10) {
        return unk10->mPos;
    }
    return DAT_008edab0;
}

} // namespace mercs
