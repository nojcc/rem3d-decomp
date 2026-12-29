#include "game/uMerceChickenThink.h"

namespace mercs {

void uMerceChickenThink::vf5C() {
    switch (unk28.unk28_8) {
        case 0:
            setStep(1);
            break;
        case 1:
            setStep(2);
            break;
        case 2:
            vf68();
            break;
    }
}

} // namespace mercs
