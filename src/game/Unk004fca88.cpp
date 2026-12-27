#include "game/Unk004fca88.h"
#include "game/sPlayer.h"
#include "game/uCharaBase.h"

extern template class MtSingleton<mercs::sPlayer>;

namespace mercs {

MtObject* FUN_004fca88(MtObject* object) {
    if (!object || (static_cast<const uCharaBase*>(object)->FUN_006fc83c() & 0xf00f0000) != 0x80010000 ||
        !sPlayer::getInstance()->FUN_00572fec(object)) {
        return 0;
    }
    return object;
}

} // namespace mercs
