#include "demo/cCharaListener.h"

namespace app {

MtVector3 cCharaListener::vf1C() {
    if (unk10) {
        return unk10->mPos;
    }
    return DAT_008edab0;
}

} // namespace app
