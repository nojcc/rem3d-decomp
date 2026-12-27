#include "game/uMerceChickenThink.h"

namespace mercs {

void uMerceChickenThink::vf5C() {
    switch (unk28.unk28_8) {
        case 0:
            unk28.unk28_0 = 1;
            unk28.unk28_8 = 1;
            unk28.unk28_16 = 0;
            unk28.unk28_24 = 0;
            break;
        case 1:
            unk28.unk28_0 = 1;
            unk28.unk28_8 = 2;
            unk28.unk28_16 = 0;
            unk28.unk28_24 = 0;
            break;
        case 2:
            vf68();
            break;
    }
}

} // namespace mercs
