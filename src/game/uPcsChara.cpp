#include "game/uPcsChara.h"

#include "game/sPcsManager.h"

extern template class MtSingleton<mercs::sPcsManager>;

namespace mercs {

uPcsPlayerMain::~uPcsPlayerMain() {
}

void uPcsPlayerMain::vf18() {
    uPcsChara::vf18();
    FUN_004d5830(sPcsManager::getInstance()->FUN_004d474c(unk30, 0));
}

uPcsPlayerSub0::~uPcsPlayerSub0() {
}

void uPcsPlayerSub0::vf18() {
    uPcsChara::vf18();
    FUN_004d5830(sPcsManager::getInstance()->FUN_004d474c(unk30, 1));
}

uPcsPlayerSub1::~uPcsPlayerSub1() {
}

void uPcsPlayerSub1::vf18() {
    uPcsChara::vf18();
    FUN_004d5830(sPcsManager::getInstance()->FUN_004d474c(unk30, 2));
}

} // namespace mercs
